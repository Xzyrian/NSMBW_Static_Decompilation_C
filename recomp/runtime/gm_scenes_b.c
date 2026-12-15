/* gm_scenes_b.c - d_basesNP's units of the stage and world-map scenes (linked 0x80923C20-0x80932F6F):
 * dScStage_c's and dScWMap_c's REL parts (STAGE, WORLD_MAP - their DOL parts are gm_sc_stage.c /
 * gm_wm_scene.c), dWorldSelect_c (WORLD_SELECT: the world map's world choice), dWorldSelectGuide_c
 * (WORLD_SELECT_GUIDE), dWorldCamera_c (WORLD_CAMERA: the world map's camera) and
 * dCourseSelectManager_c (COURSE_SELECT_MANAGER: the world map's menus): the game's own code
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_scenes-b.md). Functions that were in
 * gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * The state machines' states come from the StateID names the static inits register (the class
 * names are those names, the others' from their profiles and the DOL parts'). Not here: the StateID
 * template copies (gm_state_ids.c). No upstream source: named by the profiles, the vtables, the
 * StateID names and by use (a name whose comment starts "probably" is a reading of its calls and
 * fields, not of every branch).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define ST_SIZE             4632        /* dScStage_c */
#define SW_SIZE             236         /* dScWMap_c */
#define WS_SIZE             700         /* dWorldSelect_c */
#define WG_SIZE             568         /* dWorldSelectGuide_c */
#define WC_SIZE             1864        /* dWorldCamera_c */
#define CS_SIZE             1392        /* dCourseSelectManager_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define CS_STATE            112         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define WG_LAYOUT           112         /* m2d::EmbedLayout_c (dWorldSelectGuide_c's) */
#define WS_LAYOUT           116         /* m2d::EmbedLayout_c (dWorldSelect_c's) */
#define CS_STATE_MGR        136         /* its dStateMgr_c */
#define WS_STATE            524         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define WS_STATE_MGR        548         /* its dStateMgr_c */
/* the constants (r2), addresses and fields the bodies use */
#define WS_SID_ISLANDSIZEDOWN 0x809A2120u /* dWorldSelect_c StateID_IsLandSizeDown (sFStateID_c, its static init) */
#define WS_SID_EXITANIMEENDWAIT 0x809A21E0u /* dWorldSelect_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define CS_SID_CONTINUECHECK 0x809A23E8u /* dCourseSelectManager_c StateID_ContinueCheck (sFStateID_c, its static init) */
#define CS_SID_STOCKITEMSELECTWAIT 0x809A2528u /* dCourseSelectManager_c StateID_StockItemSelectWait (sFStateID_c, its static init) */
#define CS_SID_COLLECTIONCOINWAIT 0x809A2568u /* dCourseSelectManager_c StateID_CollectionCoinWait (sFStateID_c, its static init) */
#define CS_SID_SAVEWINDOWOPEN 0x809A25E8u /* dCourseSelectManager_c StateID_SaveWindowOpen (sFStateID_c, its static init) */
#define CS_SID_INTERRUPTSAVEWINDOWOPEN 0x809A2768u /* dCourseSelectManager_c StateID_InterruptSaveWindowOpen (sFStateID_c, its static init) */
#define CS_SID_WORLDSELECT  0x809A28E8u /* dCourseSelectManager_c StateID_WorldSelect (sFStateID_c, its static init) */
#define CS_SID_TITLECONFIRMATIONWINDOWOPEN 0x809A29A8u /* dCourseSelectManager_c StateID_TitleConfirmationWindowOpen (sFStateID_c, its static init) */
#define CS_SID_MSGOPENANIMEENDWAIT 0x809A2AA8u /* dCourseSelectManager_c StateID_MsgOpenAnimeEndWait (sFStateID_c, its static init) */
#define CS_SID_YESNOWINDOWOPENANIMEENDWAIT 0x809A2B68u /* dCourseSelectManager_c StateID_YesNoWindowOpenAnimeEndWait (sFStateID_c, its static init) */
#define CS_SID_LETTERWINDOWWAIT 0x809A2C28u /* dCourseSelectManager_c StateID_LetterWindowWait (sFStateID_c, its static init) */
#define ACTIVE_WIIMOTE_ID   0x8042A464u /* ActiveWiimoteID */
#define ACTORGROUPIDMNG_P   0x80429D30u /* dActorGroupIdMng_c::m_instance */
#define AWMMAP_P            0x8042A18Cu /* daWmMap_c::m_instance */
#define AWMPLAYER_P         0x8042A1A0u /* daWmPlayer_c::ms_instance */
#define BALLOONRELATEDCLASS_INST 0x80429D88u /* BalloonRelatedClass::instance */
#define BASICCOLLIDER_GLOBALLIST 0x8042A01Cu /* BasicCollider::globalListHead */
#define CD_P                0x80429E98u /* dCd_c::m_instance */
#define CSSEQMNG_P          0x8042A1ACu /* dCsSeqMng_c::ms_instance */
#define CS_BSS_2388         0x809A2388u /* (dCourseSelectManager_c's bss, by use) */
#define CS_BSS_2398         0x809A2398u /* (dCourseSelectManager_c's bss, by use) */
#define CS_DATA_EFD8        0x8098EFD8u /* (dCourseSelectManager_c's data, by use) */
#define CS_DATA_EFE8        0x8098EFE8u /* (dCourseSelectManager_c's data, by use) */
#define CS_DATA_FDA0        0x8098FDA0u /* (dCourseSelectManager_c's data, by use) */
#define CS_RO_E218          0x8093E218u /* (dCourseSelectManager_c's rodata, by use) */
#define CS_SID_CHARACTERCHANGEWAIT 0x809A25A8u /* dCourseSelectManager_c StateID_CharacterChangeWait (sFStateID_c, its static init) */
#define CS_SID_CONTINUEENDWAIT 0x809A2428u /* dCourseSelectManager_c StateID_ContinueEndWait (sFStateID_c, its static init) */
#define CS_SID_EASYPAIRINGWAIT 0x809A2928u /* dCourseSelectManager_c StateID_EasyPairingWait (sFStateID_c, its static init) */
#define CS_SID_FADEENDWAIT  0x809A23A8u /* dCourseSelectManager_c StateID_FadeEndWait (sFStateID_c, its static init) */
#define CS_SID_INTERRUPTNOWSAVE 0x809A2828u /* dCourseSelectManager_c StateID_InterruptNowSave (sFStateID_c, its static init) */
#define CS_SID_INTERRUPTSAVEBUTTONSELECT 0x809A27A8u /* dCourseSelectManager_c StateID_InterruptSaveButtonSelect (sFStateID_c, its static init) */
#define CS_SID_INTERRUPTSAVEENDANIMEWAIT 0x809A28A8u /* dCourseSelectManager_c StateID_InterruptSaveEndAnimeWait (sFStateID_c, its static init) */
#define CS_SID_INTERRUPTSAVEENDWINDOWONSTAGE 0x809A2868u /* dCourseSelectManager_c StateID_InterruptSaveEndWindowOnStage (sFStateID_c, its static init) */
#define CS_SID_INTERRUPTSAVEWINDOWCLOSE 0x809A27E8u /* dCourseSelectManager_c StateID_InterruptSaveWindowClose (sFStateID_c, its static init) */
#define CS_SID_KEYWAIT      0x809A2468u /* dCourseSelectManager_c StateID_KeyWait (sFStateID_c, its static init) */
#define CS_SID_MENUSELECT   0x809A24A8u /* dCourseSelectManager_c StateID_MenuSelect (sFStateID_c, its static init) */
#define CS_SID_MSGDISPENDWAIT 0x809A2AE8u /* dCourseSelectManager_c StateID_MsgDispEndWait (sFStateID_c, its static init) */
#define CS_SID_MSGEXITANIMEENDWAIT 0x809A2B28u /* dCourseSelectManager_c StateID_MsgExitAnimeEndWait (sFStateID_c, its static init) */
#define CS_SID_NOWSAVE      0x809A26A8u /* dCourseSelectManager_c StateID_NowSave (sFStateID_c, its static init) */
#define CS_SID_PUSHANIMEENDWAIT 0x809A24E8u /* dCourseSelectManager_c StateID_PushAnimeEndWait (sFStateID_c, its static init) */
#define CS_SID_SAVEBUTTONSELECT 0x809A2628u /* dCourseSelectManager_c StateID_SaveButtonSelect (sFStateID_c, its static init) */
#define CS_SID_SAVEENDANIMEWAIT 0x809A2728u /* dCourseSelectManager_c StateID_SaveEndAnimeWait (sFStateID_c, its static init) */
#define CS_SID_SAVEENDWINDOWONSTAGE 0x809A26E8u /* dCourseSelectManager_c StateID_SaveEndWindowOnStage (sFStateID_c, its static init) */
#define CS_SID_SAVEERROR    0x809A2968u /* dCourseSelectManager_c StateID_SaveError (sFStateID_c, its static init) */
#define CS_SID_SAVEWINDOWCLOSE 0x809A2668u /* dCourseSelectManager_c StateID_SaveWindowClose (sFStateID_c, its static init) */
#define CS_SID_TITLECONFIRMATIONBUTTONSELECT 0x809A29E8u /* dCourseSelectManager_c StateID_TitleConfirmationButtonSelect (sFStateID_c, its static init) */
#define CS_SID_TITLECONFIRMATIONHITANIMEENDWA 0x809A2A28u /* dCourseSelectManager_c StateID_TitleConfirmationHitAnimeEndWait (sFStateID_c, its static init) */
#define CS_SID_TITLESCENECHANGEWAIT 0x809A2A68u /* dCourseSelectManager_c StateID_TitleSceneChangeWait (sFStateID_c, its static init) */
#define CS_SID_YESNOWINDOWDISPENDWAIT 0x809A2BA8u /* dCourseSelectManager_c StateID_YesNoWindowDispEndWait (sFStateID_c, its static init) */
#define CS_SID_YESNOWINDOWEXITANIMEENDWAIT 0x809A2BE8u /* dCourseSelectManager_c StateID_YesNoWindowExitAnimeEndWait (sFStateID_c, its static init) */
#define CS_STATE_FCT_VT     0x8098F0C8u /* sFStateFct_c<dCourseSelectManager_c>'s vtable */
#define CS_STATE_MGR_VT     0x8098F098u /* dStateMgr_c<dCourseSelectManager_c>'s vtable */
#define CS_STATE_VT         0x8098F0E0u /* sFState_c<dCourseSelectManager_c>'s vtable */
#define CS_VTABLE           0x8098F018u /* dCourseSelectManager_c's vtable */
#define CS_VTABLE2          0x8098F068u /* dCourseSelectManager_c's second vtable (its dStateMgr_c forwarders) */
#define DBGPARAMETER_C_MS_INSTAN 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DBG_C_M_BG_P        0x80429DD0u /* dBg_c::m_bg_p */
#define DGRAPH_C_MS_INSTANCE 0x80429F58u /* dGraph_c::ms_Instance */
#define DINFO_C_MGAMEFLAG   0x80429F80u /* dInfo_c::mGameFlag */
#define DINFO_C_M_STARTGAMEINFO 0x80315B90u /* dInfo_c::m_startGameInfo */
#define DSCSTAGE_C_MCDARCNAME 0x80373D7Cu /* dScStage_c::mCdArcName */
#define DSCSTAGE_C_MCOLLECTIONCO 0x803741B0u /* dScStage_c::mCollectionCoin */
#define DSCSTAGE_C_M_EXEFRAME 0x8042A200u /* dScStage_c::m_exeFrame */
#define DSCSTAGE_C_M_EXITMODE 0x8042900Cu /* dScStage_c::m_exitMode */
#define DSCSTAGE_C_M_GAMEMODE 0x8042A204u /* dScStage_c::m_gameMode */
#define DSCSTAGE_C_M_ISCOURSEOUT 0x8042A21Du /* dScStage_c::m_isCourseOut */
#define DSCSTAGE_C_M_ISSTAFFCRED 0x8042A21Fu /* dScStage_c::m_isStaffCredit */
#define DSCSTAGE_C_M_KOOPAJRESCA 0x8042A227u /* dScStage_c::m_KoopaJrEscape */
#define DSCSTAGE_C_M_LOOPTYPE 0x8042A208u /* dScStage_c::m_loopType */
#define DSCSTAGE_C_M_MINIGAME 0x8042A220u /* dScStage_c::m_miniGame */
#define DSCSTAGE_C_M_OTEHONCLEAR 0x8042A1F0u /* dScStage_c::m_OtehonClear_p */
#define DSCWMAP_C_M_PREVSCENENO 0x80429046u /* dScWMap_c::m_PrevSceneNo */
#define DSCWMAP_C_M_PREVWORLDNO 0x80429045u /* dScWMap_c::m_PrevWorldNo */
#define DSCWMAP_C_M_SCENENO 0x8042A24Eu /* dScWMap_c::m_SceneNo */
#define DSCWMAP_C_M_WORLDNO 0x8042A24Du /* dScWMap_c::m_WorldNo */
#define DSTAGEACTORMGR_C_INSTANC 0x80429D48u /* dStageActorMgr_c::instance */
#define DWARNINGMANAGER_C_M_WARN 0x8042A2E0u /* dWarningManager_c::m_WarningForbid */
#define D_8031BE20          0x8031BE20u /* (by use) */
#define D_80350078          0x80350078u /* (by use) */
#define D_803504E0          0x803504E0u /* (by use) */
#define D_80358D54          0x80358D54u /* (by use) */
#define D_803740E8          0x803740E8u /* (by use) */
#define D_803741D0          0x803741D0u /* (by use) */
#define D_803748A8          0x803748A8u /* (by use) */
#define D_80377DC8          0x80377DC8u /* (by use) */
#define D_80429008          0x80429008u /* (by use) */
#define D_80429010          0x80429010u /* (by use) */
#define D_80429DC0          0x80429DC0u /* (by use) */
#define D_80429E18          0x80429E18u /* (by use) */
#define D_80429EA0          0x80429EA0u /* (by use) */
#define D_80429F30          0x80429F30u /* (by use) */
#define D_80429FC0          0x80429FC0u /* (by use) */
#define D_80429FDC          0x80429FDCu /* (by use) */
#define D_8042A020          0x8042A020u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042A0F4          0x8042A0F4u /* (by use) */
#define D_8042A178          0x8042A178u /* (by use) */
#define D_8042A179          0x8042A179u /* (by use) */
#define D_8042A180          0x8042A180u /* (by use) */
#define D_8042A181          0x8042A181u /* (by use) */
#define D_8042A1CC          0x8042A1CCu /* (by use) */
#define D_8042A1D0          0x8042A1D0u /* (by use) */
#define D_8042A1D4          0x8042A1D4u /* (by use) */
#define D_8042A1D8          0x8042A1D8u /* (by use) */
#define D_8042A1DC          0x8042A1DCu /* (by use) */
#define D_8042A1E0          0x8042A1E0u /* (by use) */
#define D_8042A1E4          0x8042A1E4u /* (by use) */
#define D_8042A1E8          0x8042A1E8u /* (by use) */
#define D_8042A1EC          0x8042A1ECu /* (by use) */
#define D_8042A214          0x8042A214u /* (by use) */
#define D_8042A224          0x8042A224u /* (by use) */
#define D_8042A225          0x8042A225u /* (by use) */
#define D_8042A226          0x8042A226u /* (by use) */
#define D_8042A234          0x8042A234u /* (by use) */
#define D_8042A240          0x8042A240u /* (by use) */
#define D_8042A24F          0x8042A24Fu /* (by use) */
#define D_8042A250          0x8042A250u /* (by use) */
#define D_8042A254          0x8042A254u /* (by use) */
#define D_8042A259          0x8042A259u /* (by use) */
#define D_8042AE10          0x8042AE10u /* (by use) */
#define D_8042AF08          0x8042AF08u /* (by use) */
#define D_8042B150          0x8042B150u /* (by use) */
#define D_8076F390          0x8076F390u /* (by use) */
#define D_8076F520          0x8076F520u /* (by use) */
#define ENEMYMNG_P          0x80429F10u /* dEnemyMng_c::m_instance */
#define FN_CS_DESTROYFORCELIST 0x80932E60u /* cs_destroyForceList (a function pointer) */
#define FN_ST_23C50         0x80923C50u /* st_23c50 (a function pointer) */
#define FN_ST_23CF0         0x80923CF0u /* st_23cf0 (a function pointer) */
#define FN_ST_DELETETHIS    0x80924B90u /* st_deleteThis (a function pointer) */
#define FN_ST_DESTROYFORCELIST 0x80926730u /* st_destroyForceList (a function pointer) */
#define FN_ST_DRAWSCENE     0x80923D90u /* st_drawScene (a function pointer) */
#define FN_ST_NOOP_24B80    0x80924B80u /* st_noop_24b80 (a function pointer) */
#define FN_SW_DESTROYFORCELIST 0x80928800u /* sw_destroyForceList (a function pointer) */
#define FN_SW_WORLDMAPDRAWFUNCV 0x80926780u /* sw_WorldMapDrawFuncv (a function pointer) */
#define FN_WC_DESTROYFORCELIST 0x8092F010u /* wc_destroyForceList (a function pointer) */
#define FORCE_LIST_DTOR     0x80776060u /* dWmLib::ForceInCourseList_t::~ForceInCourseList_t, the COLLECTION_COIN unit's copy (gm_coin_course.c) */
#define F_0                 0x8093DE98u /* 0f */
#define F_0_1               0x8093E180u /* 0.1f */
#define F_0_2               0x8093E0A8u /* 0.2f */
#define F_0_711111          0x8093E198u /* 0.711111f */
#define F_0_DFE0            0x8093DFE0u /* 0f */
#define F_0_E0FC            0x8093E0FCu /* 0f */
#define F_1                 0x8093DE9Cu /* 1f */
#define F_138               0x8093E0B8u /* 138f */
#define F_1_19209eM07       0x8093E1A0u /* 1.19209e-07f */
#define F_1_6               0x8093E0A4u /* 1.6f */
#define F_1_E0A0            0x8093E0A0u /* 1f */
#define F_1_E158            0x8093E158u /* 1f */
#define F_2                 0x8093E154u /* 2f */
#define F_20000             0x8093E16Cu /* 20000f */
#define F_2400              0x8098EBD0u /* 2400f */
#define F_4                 0x8093E184u /* 4f */
#define F_500               0x8093E09Cu /* 500f */
#define GAMEKEY_P           0x80429F50u /* dGameKey_c::m_instance */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define MHEAP_ARCHIVEHEAP   0x8042A44Cu /* mHeap::archiveHeap */
#define MPAD_G_CURRENTCORE  0x8042A468u /* mPad::g_currentCore */
#define OBJ_INIT_12         0x8042CF6Cu /* (the static init's constant, as gm_py_demo.c names it) */
#define OBJ_INIT_G          0x8042CF84u /* (the static init's constant, as gm_py_demo.c names it) */
#define PAD_CORES           0x80377C88u /* mPad::g_core[4] */
#define PY_COIN             0x80354EA0u /* daPyMng_c::mCoin[4] */
#define PY_CREATE_ITEM      0x80354E80u /* daPyMng_c::mCreateItem[4] */
#define PY_PLAYER_ENTRY     0x80354E50u /* daPyMng_c::mPlayerEntry[4] */
#define PY_PLAYER_MODE      0x80354E70u /* daPyMng_c::mPlayerMode[4] */
#define PY_PLAYER_TYPE      0x80354E60u /* daPyMng_c::mPlayerType[4] */
#define PY_REST             0x80354E90u /* daPyMng_c::mRest[4] */
#define PY_SCORE            0x80429CC0u /* (the score, as gm_py_mng.c names it) */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */
#define RESCUE_ON           0x8042A21Cu /* u8 (as gm_py_mng.c names it: a Toad-rescue course in progress) */
#define SAVE_MNG_P          0x8042A040u /* dSaveMng_c::m_instance */
#define SCENE_HALF          0x80428730u /* u16 beside dScene_c::m_nowScene (by use) */
#define SCOREMNG_P          0x8042A050u /* dScoreMng_c::m_instance */
#define SCSTAGE_P           0x8042A1C8u /* dScStage_c::m_instance */
#define SNDSCENEMGR_P       0x8042A4A8u /* SndSceneMgr::sInstance */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define STAGE_FLAG_21E      0x8042A21Eu /* u8, dScStage_c's, between m_isCourseOut and m_isStaffCredit (by use) */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */
#define ST_BSS_1FC0         0x809A1FC0u /* (dScStage_c's bss, by use) */
#define ST_BSS_1FCC         0x809A1FCCu /* (dScStage_c's bss, by use) */
#define ST_DATA_D4B0        0x8098D4B0u /* (dScStage_c's data, by use) */
#define ST_DATA_D4C0        0x8098D4C0u /* (dScStage_c's data, by use) */
#define ST_DATA_D4F0        0x8098D4F0u /* (dScStage_c's data, by use) */
#define ST_DATA_D538        0x8098D538u /* (dScStage_c's data, by use) */
#define ST_RO_DE98          0x8093DE98u /* (dScStage_c's rodata, by use) */
#define ST_RO_DEA0          0x8093DEA0u /* (dScStage_c's rodata, by use) */
#define ST_RO_DEA4          0x8093DEA4u /* (dScStage_c's rodata, by use) */
#define ST_VTABLE           0x8098DC58u /* dScStage_c's vtable */
#define SWITCHFLAGMNG_P     0x8042A078u /* dSwitchFlagMng_c::m_instance */
#define SW_BSS_0DD8         0x809A0DD8u /* (dScWMap_c's bss, by use) */
#define SW_BSS_1FF8         0x809A1FF8u /* (dScWMap_c's bss, by use) */
#define SW_BSS_2004         0x809A2004u /* (dScWMap_c's bss, by use) */
#define SW_BSS_2008         0x809A2008u /* (dScWMap_c's bss, by use) */
#define SW_BSS_200C         0x809A200Cu /* (dScWMap_c's bss, by use) */
#define SW_BSS_2398         0x809A2398u /* (dScWMap_c's bss, by use) */
#define SW_DATA_DCA8        0x8098DCA8u /* (dScWMap_c's data, by use) */
#define SW_DATA_DCF8        0x8098DCF8u /* (dScWMap_c's data, by use) */
#define SW_DATA_E0E0        0x8098E0E0u /* (dScWMap_c's data, by use) */
#define SW_DATA_E104        0x8098E104u /* (dScWMap_c's data, by use) */
#define SW_DATA_E14C        0x8098E14Cu /* (dScWMap_c's data, by use) */
#define SW_DATA_E218        0x8098E218u /* (dScWMap_c's data, by use) */
#define SW_RO_DFE0          0x8093DFE0u /* (dScWMap_c's rodata, by use) */
#define SW_VTABLE           0x8098E258u /* dScWMap_c's vtable */
#define VIDEO_P             0x8042A480u /* mVideo::m_video */
#define WARN_CHECK          0x8042A2DCu /* dWarningManager_c::m_WarningCheck */
#define WARN_CREATED        0x8042A2DDu /* dWarningManager_c::m_Created */
#define WATERENTRYMNG_P     0x8042A100u /* dWaterEntryMng_c::m_instance */
#define WCAMERA_P           0x8042A284u /* dWCamera_c::m_instance */
#define WC_BSS_2358         0x809A2358u /* (dWorldCamera_c's bss, by use) */
#define WC_BSS_2368         0x809A2368u /* (dWorldCamera_c's bss, by use) */
#define WC_BSS_2398         0x809A2398u /* (dWorldCamera_c's bss, by use) */
#define WC_DATA_EB70        0x8098EB70u /* (dWorldCamera_c's data, by use) */
#define WC_DATA_EB80        0x8098EB80u /* (dWorldCamera_c's data, by use) */
#define WC_DATA_EBBC        0x8098EBBCu /* (dWorldCamera_c's data, by use) */
#define WC_DATA_EBD0        0x8098EBD0u /* (dWorldCamera_c's data, by use) */
#define WC_DATA_EF0C        0x8098EF0Cu /* (dWorldCamera_c's data, by use) */
#define WC_DATA_EF34        0x8098EF34u /* (dWorldCamera_c's data, by use) */
#define WC_DATA_EFC8        0x8098EFC8u /* (dWorldCamera_c's data, by use) */
#define WC_RO_E0F8          0x8093E0F8u /* (dWorldCamera_c's rodata, by use) */
#define WC_VTABLE           0x8098EF58u /* dWorldCamera_c's vtable */
#define WG_PROFILE          0x8098E978u /* the profile WORLD_SELECT_GUIDE (its build first) and the unit's data after it */
#define WG_RO_E0D8          0x8093E0D8u /* (dWorldSelectGuide_c's rodata, by use) */
#define WG_RO_E0E0          0x8093E0E0u /* (dWorldSelectGuide_c's rodata, by use) */
#define WG_RO_E0F8          0x8093E0F8u /* (dWorldSelectGuide_c's rodata, by use) */
#define WG_VTABLE           0x8098EB20u /* dWorldSelectGuide_c's vtable */
#define WMSEMANAGER_P       0x8042A27Cu /* dWmSeManager_c::m_pInstance */
#define WS_BSS_2010         0x809A2010u /* (dWorldSelect_c's bss, by use) */
#define WS_DATA_E3D8        0x8098E3D8u /* (dWorldSelect_c's data, by use) */
#define WS_DATA_E940        0x8098E940u /* (dWorldSelect_c's data, by use) */
#define WS_PROFILE          0x8098E2A8u /* the profile WORLD_SELECT (its build first) and the unit's data after it */
#define WS_RO_E010          0x8093E010u /* (dWorldSelect_c's rodata, by use) */
#define WS_RO_E080          0x8093E080u /* (dWorldSelect_c's rodata, by use) */
#define WS_SID_ISLANDAGAINMOVEWAIT 0x809A21A0u /* dWorldSelect_c StateID_IslandAgainMoveWait (sFStateID_c, its static init) */
#define WS_SID_ISLANDMOVE   0x809A2160u /* dWorldSelect_c StateID_IslandMove (sFStateID_c, its static init) */
#define WS_SID_ONSTAGEWAIT  0x809A2020u /* dWorldSelect_c StateID_OnStageWait (sFStateID_c, its static init) */
#define WS_SID_OPENANIMEENDWAIT 0x809A2060u /* dWorldSelect_c StateID_OpenAnimeEndWait (sFStateID_c, its static init) */
#define WS_SID_SCENECHANGEWAIT 0x809A2260u /* dWorldSelect_c StateID_SceneChangeWait (sFStateID_c, its static init) */
#define WS_SID_SELECT       0x809A20E0u /* dWorldSelect_c StateID_Select (sFStateID_c, its static init) */
#define WS_SID_SELECTEXPAND 0x809A20A0u /* dWorldSelect_c StateID_SelectExpand (sFStateID_c, its static init) */
#define WS_SID_WORLD9DEMOENDWAIT 0x809A2320u /* dWorldSelect_c StateID_World9DeMoEndWait (sFStateID_c, its static init) */
#define WS_SID_WORLD9ONSTAGEANIMEENDWAIT 0x809A22E0u /* dWorldSelect_c StateID_World9OnStageAnimeEndWait (sFStateID_c, its static init) */
#define WS_SID_WORLD9ONSTAGESTARTWAIT 0x809A22A0u /* dWorldSelect_c StateID_World9OnStageStartWait (sFStateID_c, its static init) */
#define WS_STATE_FCT_VT     0x8098E498u /* sFStateFct_c<dWorldSelect_c>'s vtable */
#define WS_STATE_MGR_VT     0x8098E468u /* dStateMgr_c<dWorldSelect_c>'s vtable */
#define WS_STATE_VT         0x8098E4B0u /* sFState_c<dWorldSelect_c>'s vtable */
#define WS_VTABLE           0x8098E3E8u /* dWorldSelect_c's vtable */
#define WS_VTABLE2          0x8098E438u /* dWorldSelect_c's second vtable (its dStateMgr_c forwarders) */

/* 0x80923C20: the profile's build (STAGE): new dScStage_c */
static void st_build(GM_CTX) {
    I2_FN(0x80923C20u);
    R(3) = 4632;
    BL(0x80923C34u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80923C40u, hle_fn_2_1B72B0);
    }
}

/* 0x80923C50: not read further (by use): no calls; fields + 0, + 208, + 209 */
static void st_23c50(GM_CTX) {
    I2_FN(0x80923C50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 208);
    R(3) = gm_u8(R(3) + 209);
    if (CMPS(R(0), 19) != 0) {
        if (CMPS(R(0), 21) != 0) {
            if (CMPS(R(3), 0) != 0) {
                if (CMPS(R(3), 1) != 0) {
                    R(0) = R(3) - 3;
                    if (CMPU(R(0), 0x1u) > 0) {
                        NV_R(31, gm_u32(sp + 12));
                        R(3) = 0;
                        return;
                    }
                }
            }
        }
    }
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(4) = 6;
    R(5) = 1;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80923CB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(4) = 7;
    R(5) = 1;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80923CD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 0;
}

/* 0x80923CF0: not read further (by use): no calls; fields + 0, + 208, + 209 */
static void st_23cf0(GM_CTX) {
    I2_FN(0x80923CF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 208);
    R(3) = gm_u8(R(3) + 209);
    if (CMPS(R(0), 19) != 0) {
        if (CMPS(R(0), 21) != 0) {
            if (CMPS(R(3), 0) != 0) {
                if (CMPS(R(3), 1) != 0) {
                    R(0) = R(3) - 3;
                    if (CMPU(R(0), 0x1u) > 0) {
                        NV_R(31, gm_u32(sp + 12));
                        R(3) = 0;
                        return;
                    }
                }
            }
        }
    }
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(4) = 6;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80923D54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(4) = 7;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80923D70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 0;
}

/* 0x80923D90: the stage's draw (set as the draw hook): its cameras, the 3D scene's opaque and translucent passes, the effects, the layouts (by use) */
static void st_drawScene(GM_CTX) {
    I2_FN(0x80923D90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 512;
    R(3) = ST_BSS_1FC0;
    R(0) = gm_u8(R(3) + 16);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 16, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(3) + 21);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 21, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(3) + 25);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 25, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(3) + 29);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 29, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(3) + 33);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 33, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(3) + 37);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 37, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(3) + 41);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 41, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(3) + 45);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 45, (uint8_t)R(0));
    }
    R(3) = 0;
    BL(0x80923E5Cu, hle_fn_80101950);
    NV_R(14, R(3));
    BL(0x80923E64u, hle_GetCurrentCameraID__Fv);
    R(4) = R(14) + 112;
    BL(0x80923E6Cu, DoSomethingCameraRelatedWithEGGScreen__FiPQ23EGG6Screen_80169220);
    R(3) = 0;
    BL(0x80923E74u, hle_LinkScene__Fi);
    R(3) = 0;
    BL(0x80923E7Cu, hle_ChangeAlphaUpdate__Fb);
    R(3) = 0;
    BL(0x80923E84u, hle_SceneCalcWorld__Fi);
    R(3) = 0;
    BL(0x80923E8Cu, hle_SceneCameraStuff__Fi);
    BL(0x80923E90u, hle_DrawOpa__Fv);
    BL(0x80923E94u, hle_DrawXlu__Fv);
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_LOOPTYPE);
    if (CMPS(R(0), 2) == 0) {
        BL(0x80923EA8u, hle_fn_80164B30);
        gm_set_u32(sp + 12, R(3));
        R(3) = sp + 12;
        R(4) = sp + 224;
        BL(0x80923EB8u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
        LFS(0, sp + 224);
        R(3) = 0x80430000u;
        LFS(5, sp + 228);
        NV_R(14, 0x80430000u);
        LFS(4, sp + 232);
        LFS(3, sp + 236);
        LFS(2, sp + 240);
        LFS(1, sp + 244);
        STFS(sp + 176, 0);
        LFS(0, sp + 248);
        STFS(sp + 180, 5);
        LFS(5, sp + 252);
        STFS(sp + 184, 4);
        LFS(4, sp + 256);
        STFS(sp + 188, 3);
        LFS(3, sp + 260);
        STFS(sp + 192, 2);
        LFS(2, sp + 264);
        STFS(sp + 196, 1);
        LFS(1, sp + 268);
        R(4) = gm_u32(DBGPARAMETER_C_MS_INSTAN);
        STFS(sp + 200, 0);
        R(3) = gm_u32(DBG_C_M_BG_P);
        STFS(sp + 204, 5);
        STFS(sp + 208, 4);
        STFS(sp + 212, 3);
        STFS(sp + 216, 2);
        STFS(sp + 220, 1);
        LFS(31, R(4) + 56);
        BL(0x80923F30u, hle_fn_800789A0);
        cr_fcmp(ctx, 0, F(31), F(1));
        if (CR_BIT(ctx, 0)) {
            R(4) = gm_u32(R(14) - 25136);
            R(3) = 0x80940000u;
            LFS(2, F_0);
            R(3) = sp + 64;
            R(4) = R(4) + 0x90000u;
            LFS(0, R(4) - 352);
            FU(3) = FU(2);
            FU(1) = FU(0) ^ 0x8000000000000000ull;
            BL(0x80923F5Cu, PSMTXTrans_801C0BD0);
            R(3) = sp + 224;
            R(4) = sp + 64;
            R(5) = R(3);
            BL(0x80923F6Cu, PSMTXConcat_801C0540);
        } else {
            R(3) = 0x80940000u;
            R(4) = gm_u32(R(14) - 25136);
            LFS(2, F_0);
            R(3) = sp + 16;
            R(4) = R(4) + 0x90000u;
            FU(3) = FU(2);
            LFS(1, R(4) - 352);
            BL(0x80923F90u, PSMTXTrans_801C0BD0);
            R(3) = sp + 224;
            R(4) = sp + 16;
            R(5) = R(3);
            BL(0x80923FA0u, PSMTXConcat_801C0540);
        }
        R(4) = 0x80430000u;
        R(3) = 0x80430000u;
        R(4) = gm_u32(R(4) - 25088);
        R(3) = gm_u32(R(3) - 25136);
        LFS(31, R(4) + 56);
        BL(0x80923FB8u, hle_fn_800789A0);
        cr_fcmp(ctx, 0, F(31), F(1));
        if (CR_BIT(ctx, 0)) {
            R(3) = sp + 12;
            R(4) = sp + 224;
            BL(0x80923FCCu, hle_SetCameraMtxDirectly__Q34nw4r3g3d6CameraFRA3_A4_Cf);
            BL(0x80923FD0u, GXDrawDone_801C4EA0);
            BL(0x80923FD4u, hle_fn_80164B10);
            R(12) = gm_u32(R(3) + 0);
            R(4) = FN_ST_23C50;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 28);
            R(6) = 1;
            ctx->ctr = R(12);
            { ctx->lr = 0x80923FF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 0;
            BL(0x80923FFCu, hle_SceneCameraStuff__Fi);
            BL(0x80924000u, hle_DrawOpa__Fv);
            BL(0x80924004u, hle_DrawXlu__Fv);
            BL(0x80924008u, hle_fn_80164B10);
            R(12) = gm_u32(R(3) + 0);
            R(4) = FN_ST_23CF0;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 28);
            R(6) = 1;
            ctx->ctr = R(12);
            { ctx->lr = 0x80924028u; ppc_call_indirect(ctx, base, ctx->ctr); }
            BL(0x8092402Cu, GXDrawDone_801C4EA0);
            R(3) = 0;
            BL(0x80924034u, hle_SceneCameraStuff__Fi);
        }
        R(3) = sp + 12;
        R(4) = sp + 112;
        BL(0x80924040u, hle_fn_80254110);
        R(3) = sp + 272;
        BL(0x80924048u, PSMTXIdentity_801C04D0);
        R(3) = sp + 320;
        BL(0x80924050u, PSMTXIdentity_801C04D0);
        NV_R(15, gm_u32(sp + 156));
        NV_R(16, 0);
        gm_set_u32(sp + 432, R(15));
        NV_R(17, 255);
        R(4) = 0x80940000u;
        R(3) = 0x80940000u;
        LFS(1, F_0);
        NV_R(15, 1);
        LFS(0, F_1);
        R(3) = sp + 272;
        R(0) = gm_u32(sp + 148);
        R(4) = 0;
        NV_R(18, gm_u32(sp + 224));
        R(5) = 1;
        NV_R(19, gm_u32(sp + 228));
        NV_R(20, gm_u32(sp + 232));
        NV_R(21, gm_u32(sp + 236));
        NV_R(22, gm_u32(sp + 240));
        NV_R(23, gm_u32(sp + 244));
        NV_R(24, gm_u32(sp + 248));
        NV_R(25, gm_u32(sp + 252));
        NV_R(26, gm_u32(sp + 256));
        NV_R(27, gm_u32(sp + 260));
        NV_R(28, gm_u32(sp + 264));
        NV_R(29, gm_u32(sp + 268));
        NV_R(30, gm_u32(sp + 112));
        NV_R(31, gm_u32(sp + 116));
        R(12) = gm_u32(sp + 120);
        R(11) = gm_u32(sp + 124);
        R(10) = gm_u32(sp + 128);
        R(9) = gm_u32(sp + 132);
        R(8) = gm_u32(sp + 136);
        R(7) = gm_u32(sp + 140);
        R(6) = gm_u32(sp + 144);
        NV_R(14, gm_u32(sp + 152));
        gm_set_u32(sp + 356, R(0));
        R(0) = gm_u32(sp + 432);
        gm_set_u8(sp + 368, (uint8_t)R(16));
        gm_set_u32(sp + 372, R(16));
        gm_set_u32(sp + 376, R(16));
        gm_set_u8(sp + 380, (uint8_t)R(15));
        gm_set_u32(sp + 384, R(16));
        STFS(sp + 388, 1);
        STFS(sp + 392, 0);
        STFS(sp + 396, 1);
        STFS(sp + 400, 0);
        STFS(sp + 408, 1);
        STFS(sp + 412, 1);
        STFS(sp + 416, 1);
        STFS(sp + 420, 1);
        gm_set_u8(sp + 426, (uint8_t)R(17));
        gm_set_u8(sp + 425, (uint8_t)R(17));
        gm_set_u8(sp + 424, (uint8_t)R(17));
        gm_set_u8(sp + 427, (uint8_t)R(17));
        gm_set_u8(sp + 430, (uint8_t)R(16));
        gm_set_u8(sp + 429, (uint8_t)R(16));
        gm_set_u8(sp + 428, (uint8_t)R(16));
        gm_set_u8(sp + 431, (uint8_t)R(17));
        gm_set_u32(sp + 272, R(18));
        gm_set_u32(sp + 276, R(19));
        gm_set_u32(sp + 280, R(20));
        gm_set_u32(sp + 284, R(21));
        gm_set_u32(sp + 288, R(22));
        gm_set_u32(sp + 292, R(23));
        gm_set_u32(sp + 296, R(24));
        gm_set_u32(sp + 300, R(25));
        gm_set_u32(sp + 304, R(26));
        gm_set_u32(sp + 308, R(27));
        gm_set_u32(sp + 312, R(28));
        gm_set_u32(sp + 316, R(29));
        gm_set_u32(sp + 320, R(30));
        gm_set_u32(sp + 324, R(31));
        gm_set_u32(sp + 328, R(12));
        gm_set_u32(sp + 332, R(11));
        gm_set_u32(sp + 336, R(10));
        gm_set_u32(sp + 340, R(9));
        gm_set_u32(sp + 344, R(8));
        gm_set_u32(sp + 348, R(7));
        gm_set_u32(sp + 352, R(6));
        gm_set_u32(sp + 360, R(14));
        gm_set_u32(sp + 364, R(0));
        BL(0x80924198u, fn_80093E50);
        R(3) = sp + 272;
        R(4) = 0;
        R(5) = 0;
        BL(0x809241A8u, fn_80093E50);
        R(3) = sp + 12;
        R(4) = sp + 176;
        BL(0x809241B4u, hle_SetCameraMtxDirectly__Q34nw4r3g3d6CameraFRA3_A4_Cf);
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24120);
    BL(0x809241C0u, hle_fn_2_1B8A70);
    BL(0x809241C4u, hle_fn_80164B30);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    BL(0x809241D0u, hle_fn_80254340);
    R(3) = sp + 8;
    BL(0x809241D8u, hle_fn_802544A0);
    R(3) = 0;
    R(4) = 6;
    BL(0x809241E4u, RenderEffects__Fii_80093F10);
    BL(0x809241E8u, hle_SetupLYTDrawing__Fv);
    BL(0x809241ECu, hle_fn_800067B0);
    R(3) = 0;
    R(4) = 3;
    BL(0x809241F8u, RenderEffects__Fii_80093F10);
    R(3) = 0;
    R(4) = 2;
    BL(0x80924204u, RenderEffects__Fii_80093F10);
    BL(0x80924208u, hle_fn_800067C0);
    BL(0x8092420Cu, hle_ClearLayoutDrawList__Fv);
    R(3) = 0;
    BL(0x80924214u, hle_UnlinkScene__Fi);
    R(11) = sp + 512;
}

/* 0x80924240: whether the scene's sounds are in (dAudio::isLoadedSceneSnd) (by use) */
static void st_soundLoaded(GM_CTX) {
    I2_FN(0x80924240u);
    BL(0x80924250u, hle_isLoadedSceneSnd__6dAudioFv);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80924270: probably whether the stage's resident resources (fn_8008F620) and its parts are ready (by use) */
static void st_resReady(GM_CTX) {
    I2_FN(0x80924270u);
    BL(0x80924280u, fn_800E3660);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_MINIGAME);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 727;
        BL(0x809242A8u, hle_fn_8008F620);
        if (CMPS(R(3), 1) != 0) {
            R(3) = 0;
            return;
        }
        R(3) = 728;
        BL(0x809242C0u, hle_fn_8008F620);
        if (CMPS(R(3), 1) != 0) {
            R(3) = 0;
            return;
        }
        R(3) = 734;
        BL(0x809242D8u, hle_fn_8008F620);
        if (CMPS(R(3), 1) != 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u8(R(3) + 13);
    if (CMPU(R(0), 0x28u) == 0) {
        R(3) = 729;
        BL(0x80924304u, hle_fn_8008F620);
        if (CMPS(R(3), 1) != 0) {
            R(3) = 0;
            return;
        }
        R(3) = 730;
        BL(0x8092431Cu, hle_fn_8008F620);
        if (CMPS(R(3), 1) != 0) {
            R(3) = 0;
            return;
        }
        R(3) = 731;
        BL(0x80924334u, hle_fn_8008F620);
        if (CMPS(R(3), 1) != 0) {
            R(3) = 0;
            return;
        }
        R(3) = 732;
        BL(0x8092434Cu, hle_fn_8008F620);
        if (CMPS(R(3), 1) != 0) {
            R(3) = 0;
            return;
        }
        R(3) = 734;
        BL(0x80924364u, hle_fn_8008F620);
        if (CMPS(R(3), 1) != 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    if (CMPS(R(0), 4) == 0) {
        R(3) = 733;
        BL(0x8092438Cu, hle_fn_8008F620);
        if (CMPS(R(3), 1) != 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 0x80430000u;
    R(0) = gm_u8(DSCSTAGE_C_M_ISSTAFFCRED);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 743;
        BL(0x809243B4u, hle_fn_8008F620);
        if (CMPS(R(3), 1) != 0) {
            R(3) = 0;
            return;
        }
        R(3) = 744;
        BL(0x809243CCu, hle_fn_8008F620);
        if (CMPS(R(3), 1) != 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x809243F0: not read further (by use): calls sprintf_802E17DC, fn_8016B410, fn_80101E20 */
static void st_243f0(GM_CTX) {
    I2_FN(0x809243F0u);
    gptr sp = gm_frame_sp;
    R(4) = ST_DATA_D4F0;
    NV_R(31, R(3));
    R(5) = R(31);
    R(3) = sp + 8;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8092441Cu, sprintf_802E17DC);
    R(3) = sp + 8;
    BL(0x80924424u, fn_8016B410);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80924434u, hle_fn_80101E20);
    }
}

/* 0x80924450: probably the course's archives queued (its name sprintf'd; fn_800DF7D0 with the list) (by use) */
static void st_queueArcs(GM_CTX) {
    I2_FN(0x80924450u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = gm_u8(R(3) + 4622);
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(0) = ((int32_t)R(0) * 944);
    R(3) = gm_u32(R(3) - 24936);
    NV_R(29, gm_u32(D_8042A038));
    NV_R(31, ST_DATA_D4B0);
    NV_R(30, R(3) + R(0));
    R(0) = gm_u32(R(30) + 44);
    if (CMPS(R(0), 0) == 0) {
        NV_R(30, 0);
    }
    if (CMPS(R(30), 0) != 0) {
        NV_R(28, gm_u32(R(30) + 24));
        NV_R(27, 0);
        for (;;) {
            R(0) = gm_u32(R(30) + 136);
            if (CMPU(R(27), R(0)) >= 0) break;
            GM_LOOP();
            R(5) = ld16(base, (R(28) + 10));
            if (CMPS(R(5), 0) != 0) {
                R(3) = sp + 8;
                R(4) = R(31) + 80;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x809244CCu, sprintf_802E17DC);
                R(3) = sp + 8;
                BL(0x809244D4u, hle_fn_2_1B6C40);
            }
            R(5) = ld16(base, (R(28) + 12));
            if (CMPS(R(5), 0) != 0) {
                R(3) = sp + 8;
                R(4) = R(31) + 80;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x809244F0u, sprintf_802E17DC);
                R(3) = sp + 8;
                BL(0x809244F8u, hle_fn_2_1B6C40);
            }
            R(5) = ld16(base, (R(28) + 14));
            if (CMPS(R(5), 0) != 0) {
                R(3) = sp + 8;
                R(4) = R(31) + 80;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80924514u, sprintf_802E17DC);
                R(3) = sp + 8;
                BL(0x8092451Cu, hle_fn_2_1B6C40);
            }
            NV_R(28, R(28) + 24);
            NV_R(27, R(27) + 1);
        }
        NV_R(27, gm_u32(R(30) + 28));
        NV_R(28, 0);
        for (;;) {
            R(0) = gm_u32(R(30) + 140);
            if (CMPU(R(28), R(0)) >= 0) break;
            GM_LOOP();
            R(5) = ld16(base, (R(27) + 10));
            if (CMPS(R(5), 0) != 0) {
                R(3) = sp + 8;
                R(4) = R(31) + 92;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x80924558u, sprintf_802E17DC);
                R(3) = sp + 8;
                BL(0x80924560u, hle_fn_2_1B6C40);
            }
            R(5) = ld16(base, (R(27) + 12));
            if (CMPS(R(5), 0) != 0) {
                R(3) = sp + 8;
                R(4) = R(31) + 92;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x8092457Cu, sprintf_802E17DC);
                R(3) = sp + 8;
                BL(0x80924584u, hle_fn_2_1B6C40);
            }
            R(5) = ld16(base, (R(27) + 14));
            if (CMPS(R(5), 0) != 0) {
                R(3) = sp + 8;
                R(4) = R(31) + 92;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x809245A0u, sprintf_802E17DC);
                R(3) = sp + 8;
                BL(0x809245A8u, hle_fn_2_1B6C40);
            }
            NV_R(27, R(27) + 24);
            NV_R(28, R(28) + 1);
        }
    }
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u8(R(3) + 12);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 13);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(3) + 6);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31) + 104;
                BL(0x809245F0u, hle_fn_2_1B6C40);
                R(3) = R(31) + 116;
                BL(0x809245F8u, hle_fn_2_1B6C40);
            }
        }
    }
    R(3) = 0x80430000u;
    R(6) = gm_u32(D_8042A214);
    R(3) = R(29);
    R(4) = R(31) + 128;
    R(5) = D_803740E8;
    R(7) = 0;
    BL(0x80924618u, hle_fn_800DF7D0);
    R(11) = sp + 64;
    R(3) = 1;
}

/* 0x80924640: whether the archives are all in (EnsureAllArcsAreLoaded) (by use) */
static void st_arcsLoaded(GM_CTX) {
    I2_FN(0x80924640u);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(3) = R(3) + 4;
    BL(0x8092465Cu, hle_EnsureAllArcsAreLoaded);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80924680: not read further (by use): calls fn_801021B0, fn_800DDF80 */
static void st_24680(GM_CTX) {
    I2_FN(0x80924680u);
    R(3) = 0x80430000u;
    R(0) = gm_u8(RESCUE_ON);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        return;
    }
    BL(0x809246B4u, hle_fn_801021B0);
    if (CMPS(R(3), 0) != 0) {
        NV_R(29, 0);
        NV_R(30, D_803741D0);
        NV_R(31, 0);
        for (;;) {
            R(3) = gm_u32(R(30) + R(31));
            if (CMPS(R(3), 0) != 0) {
                R(4) = 1;
                BL(0x809246E0u, fn_800DDF80);
            }
            NV_R(29, R(29) + 1);
            NV_R(31, R(31) + 4);
            if (CMPS(R(29), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = 1;
}

/* 0x80924710: probably the stage's children created (fBase_c::createChild; fn_8006C6B0) and their pointers kept (+ 4584 ..) (by use) */
static void st_createChildren(GM_CTX) {
    I2_FN(0x80924710u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, R(3));
    BL(0x8092472Cu, hle_fn_2_1B86D0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24060);
    R(0) = R(3) - 2;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(4) = R(31);
        R(3) = 699;
        R(5) = 0;
        R(6) = 0;
        BL(0x80924754u, hle_fn_8006C6B0);
    }
    R(4) = R(31);
    R(3) = 717;
    R(5) = 0;
    R(6) = 0;
    BL(0x80924768u, hle__Z20CreateParentedObjectsPvic);
    NV_R(30, 0x80430000u);
    R(4) = R(31);
    gm_set_u32(DSCSTAGE_C_M_OTEHONCLEAR, R(3));
    R(3) = 704;
    R(5) = 0;
    R(6) = 0;
    BL(0x80924784u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 4612, R(3));
    R(5) = 0;
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    R(6) = gm_u32(R(30) - 24080);
    gm_set_u32(R(6) + 172, R(3));
    gm_set_u32(R(31) + 4596, R(5));
    R(0) = gm_u32(DSCSTAGE_C_M_MINIGAME);
    if (CMPS(R(0), 0) != 0) {
        R(4) = R(31);
        R(3) = 727;
        R(5) = 0;
        R(6) = 0;
        BL(0x809247C0u, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(31) + 4584, R(3));
        R(4) = R(31);
        R(3) = 728;
        R(5) = 0;
        R(6) = 0;
        BL(0x809247D8u, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(31) + 4588, R(3));
        R(4) = R(31);
        R(3) = 734;
        R(5) = 0;
        R(6) = 0;
        BL(0x809247F0u, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(31) + 4596, R(3));
    } else {
        gm_set_u32(R(31) + 4584, R(5));
        gm_set_u32(R(31) + 4588, R(5));
    }
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u8(R(3) + 13);
    if (CMPU(R(0), 0x28u) == 0) {
        R(4) = R(31);
        R(3) = 729;
        R(5) = 0;
        R(6) = 0;
        BL(0x80924828u, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(31) + 4592, R(3));
        NV_R(28, R(3));
        R(4) = R(31);
        R(3) = 730;
        R(5) = 0;
        R(6) = 0;
        BL(0x80924844u, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(28) + 176, R(3));
        NV_R(30, R(28));
        NV_R(27, 0);
        for (;;) {
            R(4) = R(31);
            R(3) = 731;
            R(5) = 0;
            R(6) = 0;
            BL(0x80924864u, hle__Z20CreateParentedObjectsPvic);
            NV_R(27, R(27) + 1);
            gm_set_u32(R(30) + 180, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(27), 10);
            NV_R(30, R(30) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(4) = R(31);
        R(3) = 732;
        R(5) = 0;
        R(6) = 0;
        BL(0x8092488Cu, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(28) + 220, R(3));
        R(4) = R(31);
        R(3) = 734;
        R(5) = 0;
        gm_set_u32(R(28) + 224, R(29));
        R(6) = 0;
        BL(0x809248A8u, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(31) + 4596, R(3));
    } else {
        R(0) = 0;
        gm_set_u32(R(31) + 4592, R(0));
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    if (CMPS(R(0), 4) == 0) {
        R(4) = R(31);
        R(3) = 733;
        R(5) = 0;
        R(6) = 0;
        BL(0x809248DCu, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(31) + 4600, R(3));
    } else {
        R(0) = 0;
        gm_set_u32(R(31) + 4600, R(0));
    }
    R(3) = 0x80430000u;
    R(0) = gm_u8(DSCSTAGE_C_M_ISSTAFFCRED);
    if (CMPS(R(0), 0) != 0) {
        R(4) = R(31);
        R(3) = 743;
        R(5) = 0;
        R(6) = 0;
        BL(0x80924910u, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(31) + 4604, R(3));
        R(4) = R(31);
        R(3) = 744;
        R(5) = 0;
        R(6) = 0;
        BL(0x80924928u, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(31) + 4608, R(3));
    } else {
        R(0) = 0;
        gm_set_u32(R(31) + 4604, R(0));
        gm_set_u32(R(31) + 4608, R(0));
    }
    R(11) = sp + 32;
    R(3) = 1;
}

/* 0x80924960: whether the stage's menus and windows (+ 4584 .. : their loaded flags + 596 / + 632 / + 728 / + 888 / + 2684 ..) are loaded (by use) */
static void st_childrenLoaded(GM_CTX) {
    I2_FN(0x80924960u);
    NV_R(31, R(3));
    BL(0x80924978u, hle_hasUninitialisedProcesses__7fBase_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 4584);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 728);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = gm_u32(R(31) + 4588);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 888);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = gm_u32(R(31) + 4592);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 2684);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = gm_u32(R(31) + 4596);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 596);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = gm_u32(R(31) + 4604);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 632);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x80924A40: the scene's draw put in the draw hook (0x8042A058) (by use) */
static void st_setDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = gm_u32(DGRAPH_C_MS_INSTANCE);
    R(5) = FN_ST_DRAWSCENE;
    R(3) = 1;
    gm_set_u32(R(4) + 0, R(5));
}

/* 0x80924A60: dScStage_c::dScStage_c (by use: the build's constructor, the vtable 0x8098DC58) */
static void st_ctor(GM_CTX) {
    I2_FN(0x80924A60u);
    NV_R(31, R(3));
    BL(0x80924A80u, hle___ct__8dScene_cFv);
    R(3) = ST_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(3));
    R(3) = R(31) + 120;
    R(4) = ST_DATA_D538;
    R(5) = 8;
    BL(0x80924AA0u, hle_setup__13FunctionChainFPPFPv_bUs);
    R(3) = 0x80430000u;
    R(0) = R(31) + 128;
    gm_set_u32(QUAKE_P, R(0));
    R(3) = R(31) + 196;
    BL(0x80924AB4u, fn_800D09A0);
    R(3) = R(31) + 228;
    BL(0x80924ABCu, hle_fn_80066380);
    NV_R(30, 0);
    gm_set_u32(R(31) + 1172, R(30));
    R(3) = 0x80430000u;
    R(6) = 0x80430000u;
    R(7) = R(31) + 812;
    R(0) = R(31) + 1188;
    gm_set_u32(ENEMYMNG_P, R(7));
    NV_R(29, R(31) + 1700);
    R(3) = R(29);
    R(4) = FN_ST_NOOP_24B80;
    gm_set_u32(D_80429DC0, R(0));
    R(5) = FN_ST_DELETETHIS;
    R(6) = 28;
    R(7) = 80;
    BL(0x80924B00u, __construct_array_802DC9A0);
    R(4) = 0x80430000u;
    R(3) = R(31) + 3944;
    gm_set_u32(WATERENTRYMNG_P, R(29));
    BL(0x80924B10u, fn_80092300);
    R(3) = R(31) + 3946;
    BL(0x80924B18u, fn_800E74C0);
    R(3) = 0x80430000u;
    R(0) = R(31) + 3948;
    gm_set_u32(D_80429E18, R(0));
    R(3) = 0x80430000u;
    R(6) = 0x80430000u;
    R(4) = R(31) + 3952;
    gm_set_u32(R(31) + 3948, R(30));
    R(7) = R(31) + 3956;
    R(0) = R(31) + 120;
    R(5) = 0x80430000u;
    gm_set_u32(SCOREMNG_P, R(4));
    R(4) = 0x80430000u;
    R(3) = R(31);
    gm_set_u32(D_80429EA0, R(7));
    gm_set_u32(R(31) + 112, R(0));
    gm_set_u32(SCSTAGE_P, R(31));
    gm_set_u32(R(31) + 4580, R(30));
    gm_set_u32(DSCSTAGE_C_M_OTEHONCLEAR, R(30));
}

/* 0x80924B80: (empty; no StateID or vtable here refers to it) (by use) */
static void st_noop_24b80(GM_CTX) {
    return;
}

/* 0x80924B90: (this, flags): operator delete when flags > 0 (a deleting destructor's tail) (by use) */
static void st_deleteThis(GM_CTX) {
    I2_FN(0x80924B90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80924BB8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80924BD0: probably the stage's exit: the next area or course (dCourse_c::getNextGotoByID) and the fader (dFader_c::setFader) (by use) */
static void st_exitTo(GM_CTX) {
    I2_FN(0x80924BD0u);
    NV_R(31, R(3));
    NV_R(30, 0x80430000u);
    R(0) = gm_u32(D_80429010);
    if (CMPS(R(0), 6) != 0) {
        R(3) = R(0);
        BL(0x80924C00u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
        R(0) = 6;
        gm_set_u32(R(30) - 28656, R(0));
        return;
    }
    R(4) = 0x80430000u;
    R(6) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    R(0) = R(6) - 2;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    int skip_2 = 0;
    if (CR_BIT(ctx, 1)) {
        R(4) = 0x80430000u;
        R(0) = gm_u8(DSCSTAGE_C_M_ISSTAFFCRED);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 0x80430000u;
            R(5) = gm_u8(R(3) + 4621);
            R(0) = gm_u8(RESCUE_ON);
            if (CMPS(R(0), 0) == 0) {
                skip_2 = 1;
            }
            if (!skip_2) {
                R(0) = R(5) + 235;
                R(0) = R(0) & 0xFFu;
                if (CMPU(R(0), 0x3u) > 0) {
                    if (CMPU(R(5), 0x25u) != 0) {
                        if (CMPS(R(6), 4) == 0) {
                            R(3) = 1;
                            BL(0x80924C84u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
                            return;
                        }
                        R(3) = 4;
                        BL(0x80924C90u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
                        return;
                    }
                }
                R(3) = 2;
                BL(0x80924C70u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
                return;
            }
        }
    }
    if (!skip_2) {
        R(3) = 1;
        BL(0x80924C38u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
        return;
    }
    R(0) = gm_u8(R(3) + 4622);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24936);
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(0) = R(5) + 235;
    R(0) = R(0) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    int skip_3 = 0;
    if (CR_BIT(ctx, 1)) {
        if (CMPU(R(5), 0x25u) != 0) {
            skip_3 = 1;
        }
    }
    if (!skip_3) {
        R(4) = gm_u8(R(31) + 4623);
        R(5) = 0;
        BL(0x80924CE0u, hle_fn_8008E410);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(3) + 22);
            cr_cmp_u(ctx, 0, R(0), 0xDu);
            int skip_1 = 0;
            if (!CR_BIT(ctx, 0)) {
                if (CMPU(R(0), 0xFu) <= 0) skip_1 = 1;
            }
            if (!skip_1) {
                if (CMPU(R(0), 0x11u) != 0) {
                    skip_3 = 1;
                }
            }
            if (!skip_3) {
                R(3) = 2;
                BL(0x80924D0Cu, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
                return;
            }
        }
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_MINIGAME);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 4;
        BL(0x80924D28u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
        return;
    }
    R(0) = gm_u8(R(31) + 4622);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24936);
    R(0) = ((int32_t)R(0) * 944);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    R(4) = gm_u8(R(31) + 4625);
    BL(0x80924D5Cu, hle_getNextGotoByID__9dCourse_cFUc);
    R(0) = gm_u8(R(3) + 11);
    if (CMPU(R(0), 0x2u) >= 0) {
        if (CMPU(R(0), 0x6u) <= 0) {
            R(3) = 5;
            BL(0x80924DA0u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
            return;
        }
    }
    if (CMPU(R(0), 0xEu) >= 0) {
        if (CMPU(R(0), 0x13u) <= 0) {
            R(3) = 5;
            BL(0x80924DA0u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
            return;
        }
    }
    if (CMPU(R(0), 0x1Bu) != 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u8(DSCSTAGE_C_M_KOOPAJRESCA);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 3;
            BL(0x80924DACu, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
            return;
        }
    }
    R(3) = 5;
    BL(0x80924DA0u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
}

/* 0x80924DD0: dScStage_c::create (vtable 0x8098DC58 + 0x8) */
static void st_create(GM_CTX) {
    I2_FN(0x80924DD0u);
    NV_R(31, R(3));
    BL(0x80924DE8u, hle_fn_2_1B8970);
    R(3) = 0x80430000u;
    R(0) = gm_u8(RESCUE_ON);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x80924E00u, hle_fn_2_1B83A0);
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        BL(0x80924E18u, VIEnableDimming_801BE2F0);
    } else {
        R(5) = 0x80430000u;
        R(3) = 0;
        R(4) = gm_u32(DWARNINGMANAGER_C_M_WARN);
        R(0) = R(4) + 1;
        gm_set_u32(DWARNINGMANAGER_C_M_WARN, R(0));
        BL(0x80924E34u, VIEnableDimming_801BE2F0);
    }
    BL(0x80924E38u, hle_fn_8006A810);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24640);
    BL(0x80924E44u, hle_fn_800CFC80);
    R(3) = R(31);
    BL(0x80924E4Cu, hle_fn_2_1B7420);
    R(0) = 0;
    gm_set_u32(R(31) + 4628, R(0));
    R(3) = 1;
}

/* 0x80924E70: not read further (by use): calls fn_2_1B1B00, fn_800E38E0, fn_800CFC60, fn_2_1B8DA0; fields + 0, + 4, + 8, + 12, + 16 */
static void st_24e70(GM_CTX) {
    I2_FN(0x80924E70u);
    NV_R(29, R(3));
    BL(0x80924E90u, hle_fn_2_1B1B00);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    BL(0x80924EA4u, fn_800E38E0);
    BL(0x80924EA8u, fn_800CFC60);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80924EB4u, hle_fn_2_1B8DA0);
    BL(0x80924EB8u, hle_fn_8005ECA0);
    R(3) = R(29);
    BL(0x80924EC0u, hle_fn_2_1B7A20);
    R(3) = 0x80430000u;
    R(0) = gm_u8(DSCSTAGE_C_M_ISSTAFFCRED);
    if (CMPS(R(0), 0) != 0) {
        R(6) = 0x80350000u;
        { uint32_t ea_ = R(6) + 20048; R(3) = ld32(base, ea_); R(6) = ea_; }
        R(0) = 0;
        R(4) = 0x80430000u;
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(5) = 1;
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(4) - 24536);
            R(3) = gm_u32(R(3) + 4);
            gm_set_u8(R(3) + 84, (uint8_t)R(5));
        } else {
            R(3) = gm_u32(R(4) - 24536);
            R(3) = gm_u32(R(3) + 4);
            gm_set_u8(R(3) + 84, (uint8_t)R(0));
        }
        R(3) = gm_u32(R(6) + 4);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(4) - 24536);
            R(3) = gm_u32(R(3) + 8);
            gm_set_u8(R(3) + 84, (uint8_t)R(5));
        } else {
            R(3) = gm_u32(R(4) - 24536);
            R(3) = gm_u32(R(3) + 8);
            gm_set_u8(R(3) + 84, (uint8_t)R(0));
        }
        R(3) = gm_u32(R(6) + 8);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(4) - 24536);
            R(3) = gm_u32(R(3) + 12);
            gm_set_u8(R(3) + 84, (uint8_t)R(5));
        } else {
            R(3) = gm_u32(R(4) - 24536);
            R(3) = gm_u32(R(3) + 12);
            gm_set_u8(R(3) + 84, (uint8_t)R(0));
        }
        R(3) = gm_u32(R(6) + 12);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(4) - 24536);
            R(3) = gm_u32(R(3) + 16);
            gm_set_u8(R(3) + 84, (uint8_t)R(5));
        } else {
            R(3) = gm_u32(R(4) - 24536);
            R(3) = gm_u32(R(3) + 16);
            gm_set_u8(R(3) + 84, (uint8_t)R(0));
        }
    }
    R(3) = 0x80430000u;
    R(4) = DINFO_C_M_STARTGAMEINFO;
    NV_R(29, 0);
    R(4) = gm_u32(R(4) + 8);
    NV_R(30, 0);
    NV_R(31, 0x80430000u);
    R(0) = R(4) - 4;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    gm_set_u8(STAGE_FLAG_21E, (uint8_t)R(0));
    for (;;) {
        R(0) = gm_u32(R(31) - 24536);
        R(3) = R(0) + R(30);
        R(3) = gm_u32(R(3) + 4);
        BL(0x80924FBCu, fn_800DC9A0);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    BL(0x80924FD0u, hle_fn_80069510);
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    int skip_4 = 0;
    int skip_5 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 3) == 0) {
            skip_4 = 1;
        }
        if (!skip_4) {
            skip_5 = 1;
        }
    }
    if (!skip_5) {
        if (!skip_4) {
            BL(0x80924FF0u, hle_fn_80102580);
            skip_5 = 1;
        }
        if (!skip_5) {
            BL(0x80924FF8u, hle_fn_801025A0);
        }
    }
    R(3) = 0x80430000u;
    R(6) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24112);
    R(0) = 0;
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(DSCSTAGE_C_M_GAMEMODE, R(0));
    gm_set_u32(DSCSTAGE_C_M_MINIGAME, R(0));
    gm_set_u8(DSCSTAGE_C_M_ISSTAFFCRED, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            gm_set_u32(D_80429F30, R(0));
            BL(0x80925034u, __dl__FPv_802B9280);
        }
        R(3) = 0x80430000u;
        R(0) = 0;
        gm_set_u32(D_8042A1D0, R(0));
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24108);
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 0);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x80925068u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = 0x80430000u;
        R(0) = 0;
        gm_set_u32(D_8042A1D4, R(0));
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24104);
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(0) = 0;
            gm_set_u32(SWITCHFLAGMNG_P, R(0));
            BL(0x80925098u, __dl__FPv_802B9280);
        }
        R(3) = 0x80430000u;
        R(0) = 0;
        gm_set_u32(D_8042A1D8, R(0));
    }
    NV_R(31, 0x80430000u);
    R(3) = gm_u32(ACTORGROUPIDMNG_P);
    BL(0x809250B0u, hle_fn_800660C0);
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(D_8042A1DC));
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x809250CCu, hle_fn_800660C0);
            R(0) = 0;
            gm_set_u32(R(31) - 25296, R(0));
            R(3) = R(30);
            BL(0x809250DCu, __dl__FPv_802B9280);
        }
        R(3) = 0x80430000u;
        R(0) = 0;
        gm_set_u32(D_8042A1DC, R(0));
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24096);
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(0) = 0;
            gm_set_u32(DSTAGEACTORMGR_C_INSTANC, R(0));
            BL(0x8092510Cu, __dl__FPv_802B9280);
        }
        R(3) = 0x80430000u;
        R(0) = 0;
        gm_set_u32(D_8042A1E0, R(0));
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24632);
    BL(0x80925124u, fn_800D0340);
    NV_R(31, 0x80430000u);
    R(3) = gm_u32(D_8042A1E4);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 1;
        BL(0x8092513Cu, fn_800D02E0);
        R(0) = 0;
        gm_set_u32(R(31) - 24092, R(0));
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24088);
    if (CMPS(R(3), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(0) = 0;
            gm_set_u32(BALLOONRELATEDCLASS_INST, R(0));
            BL(0x80925168u, __dl__FPv_802B9280);
        }
        R(3) = 0x80430000u;
        R(0) = 0;
        gm_set_u32(D_8042A1E8, R(0));
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24976);
    BL(0x80925180u, fn_8008DCF0);
    NV_R(31, 0x80430000u);
    R(3) = gm_u32(D_8042A1EC);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 1;
        BL(0x80925198u, fn_8008DC90);
        R(0) = 0;
        gm_set_u32(R(31) - 24084, R(0));
    }
    BL(0x809251A4u, hle_fn_8006A010);
    R(3) = 1;
}

/* 0x809251D0: not read further (by use): calls fn_2_1B7E10_809255C0, fn_2_1B7C40_809253F0, fn_2_1B7A50_80925200 */
static void st_251d0(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_EXITMODE);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            hle_fn_2_1B7E10(ctx, base); return;
            hle_fn_2_1B7C40(ctx, base);
            return;
        }
        hle_fn_2_1B7C40(ctx, base);
        return;
    }
    hle_fn_2_1B7A50(ctx, base); return;
    hle_fn_2_1B7E10(ctx, base); return;
    hle_fn_2_1B7C40(ctx, base); return;
}

/* 0x80925200: not read further (by use): calls getSaveGame__10dSaveMng_cFSc, fn_8008EDB0, getEntryNum__9daPyMng_cFv, fn_800CE260; fields + 8, + 4620, + 4621 */
static void st_25200(GM_CTX) {
    I2_FN(0x80925200u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    R(3) = gm_u32(SCSTAGE_P);
    NV_R(30, gm_u8(R(3) + 4620));
    NV_R(31, gm_u8(R(3) + 4621));
    if (CMPU(R(30), 0xAu) >= 0) {
        R(11) = sp + 48;
        return;
    }
    if (CMPU(R(31), 0x2Au) >= 0) {
        R(11) = sp + 48;
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_MINIGAME);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80350000u;
        R(5) = D_80358D54;
        R(6) = gm_u32(R(5) + 140);
        R(3) = R(4) + 20096;
        R(8) = gm_u32(R(5) + 144);
        R(7) = gm_u32(R(5) + 148);
        R(0) = gm_u32(R(5) + 152);
        gm_set_u32(PY_CREATE_ITEM, R(6));
        gm_set_u32(R(3) + 4, R(8));
        gm_set_u32(R(3) + 8, R(7));
        gm_set_u32(R(3) + 12, R(0));
    }
    R(3) = 0x80430000u;
    R(4) = -1;
    R(3) = gm_u32(R(3) - 24512);
    BL(0x8092528Cu, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(26, R(3));
    R(4) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u32(R(4) + 8);
    if (CMPS(R(0), 0) == 0) {
        cr_cmp_u(ctx, 0, R(31), 0x19u);
        int skip_6 = 0;
        if (!CR_BIT(ctx, 0)) {
            if (CMPU(R(31), 0x1Fu) <= 0) skip_6 = 1;
        }
        if (!skip_6) {
            if (CMPU(R(31), 0x28u) != 0) {
                R(3) = 0x80430000u;
                R(3) = gm_u32(R(3) - 24708);
                R(3) = R(3) + 8;
                BL(0x809252CCu, hle_fn_8008EDB0);
            }
        }
        BL(0x809252D0u, hle_getEntryNum__9daPyMng_cFv);
        R(0) = R(3) - 1;
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = R(26);
            R(6) = gm_u32(INFO_P);
            R(4) = R(30);
            R(5) = R(31);
            R(7) = 0;
            R(6) = gm_u8(R(6) + 896);
            BL(0x80925300u, hle_fn_800CE260);
        }
        NV_R(28, DSCSTAGE_C_MCOLLECTIONCO);
        NV_R(25, 0);
        NV_R(27, ST_RO_DEA0);
        for (;;) {
            R(0) = gm_u32(R(28) + 0);
            if (CMPS(R(0), 4) != 0) {
                R(6) = gm_u8(R(27) + 0);
                R(3) = R(26);
                R(4) = R(30);
                R(5) = R(31);
                BL(0x80925334u, hle_fn_800CE180);
            }
            NV_R(25, R(25) + 1);
            NV_R(27, R(27) + 1);
            cr_cmp_u(ctx, 0, R(25), 0x3u);
            NV_R(28, R(28) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(4) = 0x80430000u;
        R(3) = 0x80430000u;
        R(0) = 0;
        gm_set_u8(D_8042A178, (uint8_t)R(0));
        gm_set_u8(D_8042A180, (uint8_t)R(0));
    }
    R(4) = 0x80430000u;
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(4) = gm_u32(R(4) - 24068);
    R(5) = gm_u32(R(3) + 8);
    R(0) = R(4) - 1;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    int skip_7 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(30), 0x2u) == 0) {
            if (CMPU(R(31), 0x3u) == 0) {
                skip_7 = 1;
            }
        }
        if (!skip_7) {
            R(3) = 0;
        }
    }
    R(0) = R(5) - 1;
    R(5) = R(30);
    R(0) = cntlzw(R(0));
    R(6) = R(31);
    R(4) = rotl32(R(0), 27) & 0x7FFFFFFu;
    BL(0x809253B0u, hle_fn_800FB9E0);
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(29);
        BL(0x809253CCu, hle_fn_2_1B7C40);
    }
    R(11) = sp + 48;
}

/* 0x809253F0: not read further (by use): no calls; fields + 72, + 76, + 88, + 92, + 104, + 108 */
static void st_253f0(GM_CTX) {
    I2_FN(0x809253F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 0x80430000u;
    R(8) = D_80358D54;
    R(12) = gm_u32(INFO_P);
    R(0) = gm_u32(R(8) + 4);
    gm_set_u32(R(12) + 12, R(0));
    R(9) = gm_u32(R(8) + 12);
    R(0) = gm_u32(R(8) + 8);
    gm_set_u32(R(12) + 16, R(0));
    R(0) = 2;
    R(3) = R(8);
    R(4) = PY_PLAYER_MODE;
    gm_set_u32(R(12) + 20, R(9));
    R(5) = PY_REST;
    R(6) = PY_CREATE_ITEM;
    R(7) = PY_COIN;
    R(9) = gm_u32(R(8) + 16);
    NV_R(28, PY_PLAYER_TYPE);
    gm_set_u32(R(12) + 24, R(9));
    NV_R(31, PY_PLAYER_ENTRY);
    R(9) = 0;
    R(10) = gm_u32(R(8) + 20);
    gm_set_u32(R(12) + 28, R(10));
    R(10) = gm_u8(R(8) + 24);
    gm_set_u8(R(12) + 32, (uint8_t)R(10));
    R(10) = gm_u8(R(8) + 25);
    gm_set_u8(R(12) + 33, (uint8_t)R(10));
    R(10) = gm_u8(R(8) + 26);
    gm_set_u8(R(12) + 34, (uint8_t)R(10));
    R(10) = gm_u8(R(8) + 27);
    gm_set_u8(R(12) + 35, (uint8_t)R(10));
    R(10) = gm_u8(R(8) + 28);
    gm_set_u8(R(12) + 36, (uint8_t)R(10));
    R(10) = gm_u32(R(8) + 36);
    R(11) = gm_u32(R(8) + 32);
    gm_set_u32(R(12) + 40, R(11));
    gm_set_u32(R(12) + 44, R(10));
    R(10) = gm_u32(R(8) + 40);
    gm_set_u32(R(12) + 48, R(10));
    R(10) = gm_u32(R(8) + 48);
    R(11) = gm_u32(R(8) + 44);
    gm_set_u32(R(12) + 52, R(11));
    gm_set_u32(R(12) + 56, R(10));
    R(10) = gm_u8(R(8) + 52);
    gm_set_u8(R(12) + 896, (uint8_t)R(10));
    ctx->ctr = R(0);
    for (;;) {
        NV_R(27, gm_u32(R(3) + 72));
        NV_R(29, R(8) + R(9));
        R(12) = gm_u32(R(3) + 88);
        NV_R(27, rotl32(R(27), 2) & 0xFFFFFFFCu);
        NV_R(30, gm_u8(R(29) + 104));
        gm_set_u32(R(28) + R(27), R(9));
        R(9) = R(9) + 1;
        R(11) = gm_u32(R(3) + 124);
        NV_R(29, R(8) + R(9));
        gm_set_u32(R(31) + R(27), R(30));
        NV_R(27, gm_u32(R(3) + 76));
        R(10) = gm_u32(R(3) + 140);
        R(0) = gm_u32(R(3) + 108);
        NV_R(27, rotl32(R(27), 2) & 0xFFFFFFFCu);
        gm_set_u32(R(4) + 0, R(12));
        NV_R(30, gm_u8(R(29) + 104));
        gm_set_u32(R(5) + 0, R(11));
        R(12) = gm_u32(R(3) + 92);
        gm_set_u32(R(6) + 0, R(10));
        R(11) = gm_u32(R(3) + 128);
        gm_set_u32(R(7) + 0, R(0));
        R(10) = gm_u32(R(3) + 144);
        R(0) = gm_u32(R(3) + 112);
        R(3) = R(3) + 8;
        gm_set_u32(R(28) + R(27), R(9));
        R(9) = R(9) + 1;
        gm_set_u32(R(4) + 4, R(12));
        R(4) = R(4) + 8;
        gm_set_u32(R(5) + 4, R(11));
        R(5) = R(5) + 8;
        gm_set_u32(R(6) + 4, R(10));
        R(6) = R(6) + 8;
        gm_set_u32(R(7) + 4, R(0));
        R(7) = R(7) + 8;
        gm_set_u32(R(31) + R(27), R(30));
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    R(7) = gm_u8(D_8042A179);
    R(6) = 0x80430000u;
    R(5) = gm_u8(D_8042A181);
    R(4) = 0x80430000u;
    R(0) = gm_u32(R(8) + 68);
    R(8) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24708);
    gm_set_u32(PY_SCORE, R(0));
    R(0) = 0;
    R(11) = sp + 32;
    gm_set_u8(D_8042A178, (uint8_t)R(7));
    gm_set_u8(D_8042A180, (uint8_t)R(5));
    gm_set_u8(R(3) + 108, (uint8_t)R(0));
}

/* 0x809255C0: not read further (by use): calls fn_800FB9E0, fn_2_1B7C40_809253F0, getEntryNum__9daPyMng_cFv, getSaveGame__10dSaveMng_cFSc; fields + 8 */
static void st_255c0(GM_CTX) {
    I2_FN(0x809255C0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(29, DINFO_C_M_STARTGAMEINFO);
    R(0) = gm_u32(R(29) + 8);
    R(4) = gm_u32(R(4) - 24120);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(31, gm_u8(R(4) + 4620));
    NV_R(28, gm_u8(R(4) + 4621));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
        if (CMPS(R(0), 1) == 0) {
            if (CMPU(R(31), 0xAu) < 0) {
                if (CMPU(R(28), 0x2Au) < 0) {
                    R(5) = R(31);
                    R(6) = R(28);
                    R(3) = 0;
                    R(4) = 1;
                    BL(0x80925638u, hle_fn_800FB9E0);
                }
            }
        }
        R(3) = R(30);
        BL(0x80925640u, hle_fn_2_1B7C40);
        return;
    }
    NV_R(30, 0x80430000u);
    R(0) = 1;
    R(3) = gm_u32(INFO_P);
    gm_set_u32(R(3) + 96, R(0));
    BL(0x80925658u, hle_getEntryNum__9daPyMng_cFv);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 8);
        if (CMPS(R(0), 0) == 0) {
            if (CMPU(R(31), 0xAu) < 0) {
                if (CMPU(R(28), 0x2Au) < 0) {
                    R(3) = 0x80430000u;
                    R(4) = -1;
                    R(3) = gm_u32(R(3) - 24512);
                    BL(0x80925694u, hle_getSaveGame__10dSaveMng_cFSc);
                    R(6) = gm_u32(R(30) - 24708);
                    NV_R(29, R(3));
                    R(4) = R(31);
                    R(5) = R(28);
                    R(6) = gm_u8(R(6) + 896);
                    BL(0x809256ACu, fn_800CE260_entry_800CE2C0);
                    R(4) = R(3) & 0xFFu;
                    R(0) = R(3);
                    if (CMPU(R(4), 0x8u) < 0) {
                        R(0) = R(4) + 1;
                        R(0) = R(0) & 0xFFu;
                    }
                    R(4) = 0x80430000u;
                    R(3) = R(29);
                    R(6) = gm_u32(INFO_P);
                    R(4) = R(31);
                    R(5) = R(28);
                    R(7) = R(0) & 0xFFu;
                    R(6) = gm_u8(R(6) + 896);
                    BL(0x809256E4u, hle_fn_800CE260);
                }
            }
        }
    }
    R(3) = 0x80430000u;
    R(0) = ld16(base, (SCENE_HALF));
    if (CMPU(R(0), 0x9u) == 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24708);
        R(3) = R(3) + 8;
        BL(0x80925704u, hle_fn_8008EDB0);
        R(3) = 0;
        BL(0x8092570Cu, hle_fn_800FBD30);
        R(4) = 0x80430000u;
        R(3) = 0x80430000u;
        R(0) = 0;
        gm_set_u8(D_8042A178, (uint8_t)R(0));
        gm_set_u8(D_8042A180, (uint8_t)R(0));
        return;
    }
    BL(0x80925728u, hle_fn_800FFE70);
    BL(0x8092572Cu, hle_fn_800FFF90);
}

/* 0x80925750: dScStage_c::doDelete (vtable 0x8098DC58 + 0x14) */
static void st_doDelete(GM_CTX) {
    I2_FN(0x80925750u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, R(3));
    BL(0x8092576Cu, fn_800E3710);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        R(11) = sp + 32;
        return;
    }
    BL(0x80925780u, fn_800E37C0);
    R(0) = gm_u32(R(31) + 4584);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 727;
        BL(0x80925794u, hle_fn_8008F610);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(0) = 0;
        gm_set_u32(R(31) + 4584, R(0));
    }
    R(0) = gm_u32(R(31) + 4588);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 728;
        BL(0x809257C0u, hle_fn_8008F610);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(0) = 0;
        gm_set_u32(R(31) + 4588, R(0));
    }
    R(0) = gm_u32(R(31) + 4592);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 732;
        BL(0x809257ECu, hle_fn_8008F610);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(3) = 731;
        BL(0x80925804u, hle_fn_8008F610);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(3) = 730;
        BL(0x8092581Cu, hle_fn_8008F610);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(3) = 729;
        BL(0x80925834u, hle_fn_8008F610);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(0) = 0;
        gm_set_u32(R(31) + 4592, R(0));
    }
    R(0) = gm_u32(R(31) + 4600);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 733;
        BL(0x80925860u, hle_fn_8008F610);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(0) = 0;
        gm_set_u32(R(31) + 4600, R(0));
    }
    R(0) = gm_u32(R(31) + 4596);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 734;
        BL(0x8092588Cu, hle_fn_8008F610);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(0) = 0;
        gm_set_u32(R(31) + 4596, R(0));
    }
    R(0) = gm_u32(R(31) + 4604);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 743;
        BL(0x809258B8u, hle_fn_8008F610);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(0) = 0;
        gm_set_u32(R(31) + 4604, R(0));
    }
    R(0) = gm_u32(R(31) + 4608);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 744;
        BL(0x809258E4u, hle_fn_8008F610);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(0) = 0;
        gm_set_u32(R(31) + 4608, R(0));
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_OTEHONCLEAR);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(3) - 24080, R(0));
    }
    R(3) = 0x80430000u;
    R(0) = gm_u8(DSCSTAGE_C_M_ISCOURSEOUT);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31);
        BL(0x8092592Cu, hle_fn_2_1B76C0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
    }
    NV_R(27, 0);
    NV_R(30, PAD_CORES);
    NV_R(28, 0);
    NV_R(29, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(29) - 24536);
        R(3) = R(0) + R(28);
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(30) + R(0));
        BL(0x8092596Cu, fn_802BC9C0);
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 4);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
    BL(0x80925984u, hle__Z9FreeScenei);
    BL(0x80925988u, CleanUpEffectThings__Fv_80093520);
    R(3) = 0x80430000u;
    R(0) = 0;
    gm_set_u8(RESCUE_ON, (uint8_t)R(0));
    R(3) = 0x80430000u;
    NV_R(28, 0);
    gm_set_u32(R(31) + 4580, R(0));
    NV_R(29, D_803740E8);
    NV_R(31, 0x80430000u);
    NV_R(27, gm_u32(D_8042A038));
    for (;;) {
        R(0) = gm_u32(R(31) - 24044);
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(29) + 0);
        R(3) = R(27) + 4;
        BL(0x809259C0u, hle_DVD_FreeFile__FPvPc);
        NV_R(29, R(29) + 4);
        NV_R(28, R(28) + 1);
    }
    BL(0x809259D8u, hle_fn_80101EA0);
    R(3) = 1;
    R(11) = sp + 32;
}

/* 0x80925A00: probably the pause: when the game is not stopped (dGameCom::isGameStop), the pause menu's check (fn_800D8EA0 on + 128) (by use) */
static void st_pauseCheck(GM_CTX) {
    I2_FN(0x80925A00u);
    NV_R(31, R(3));
    R(3) = -1;
    BL(0x80925A1Cu, isGameStop__8dGameComFUl_800B3B50);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + 128;
        BL(0x80925A2Cu, fn_800D8EA0);
    }
}

/* 0x80925A40: dScStage_c::preExecute (vtable 0x8098DC58 + 0x24) */
static void st_preExecute(GM_CTX) {
    I2_FN(0x80925A40u);
    BL(0x80925A50u, hle_beforeExecute__8dScene_cFv);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80925A70: dScStage_c::execute (vtable 0x8098DC58 + 0x20) */
static void st_execute(GM_CTX) {
    I2_FN(0x80925A70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 116);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 116, R(0));
    R(3) = R(3) + 196;
    BL(0x80925A98u, fn_800D0A70);
    R(0) = gm_u32(R(31) + 4628);
    R(4) = ST_RO_DEA4;
    R(3) = R(31);
    R(0) = ((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x80925AB4u, __ptmf_scall_802DCBFC);
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    if (CMPS(R(0), 4) == 0) {
        R(3) = -1;
        BL(0x80925AD0u, isGameStop__8dGameComFUl_800B3B50);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0x80430000u;
            R(0) = gm_u32(D_80429008);
            R(3) = R(3) - 28664;
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u32(R(3) + 0);
                { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                gm_set_u32(R(3) + 0, R(0));
                if (CR_BIT(ctx, 2)) {
                    BL(0x80925B00u, hle_fn_801018C0);
                }
            }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80925B20: dScStage_c::draw (vtable 0x8098DC58 + 0x2C) */
static void st_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80925B30: the draw hook (0x8042A058) cleared (by use) */
static void st_clearDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 0;
    R(3) = gm_u32(R(3) - 24744);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x80925B50: probably the stage's set-up: the flag manager (dFlagMgr_c), the players, the course's managers (by use) */
static void st_initStage(GM_CTX) {
    I2_FN(0x80925B50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u8(R(3) + 4622);
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24936);
    NV_R(30, R(3));
    R(0) = ((int32_t)R(0) * 944);
    NV_R(31, R(4) + R(0));
    R(0) = gm_u32(R(31) + 44);
    if (CMPS(R(0), 0) == 0) {
        NV_R(31, 0);
    }
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) == 0) {
        NV_R(29, 0);
        NV_R(28, 0);
        NV_R(27, 0x80430000u);
        for (;;) {
            R(0) = gm_u32(R(27) - 24536);
            R(3) = R(0) + R(28);
            R(3) = gm_u32(R(3) + 4);
            BL(0x80925BC0u, fn_800DC990);
            NV_R(29, R(29) + 1);
            NV_R(28, R(28) + 4);
            if (CMPS(R(29), 4) >= 0) break;
            GM_LOOP();
        }
    } else {
        NV_R(29, 0);
        NV_R(28, 0);
        NV_R(27, 0x80430000u);
        for (;;) {
            R(0) = gm_u32(R(27) - 24536);
            R(3) = R(0) + R(28);
            R(3) = gm_u32(R(3) + 4);
            BL(0x80925BF0u, fn_800DC9A0);
            NV_R(29, R(29) + 1);
            NV_R(28, R(28) + 4);
            if (CMPS(R(29), 4) >= 0) break;
            GM_LOOP();
        }
        BL(0x80925C04u, hle_fn_80069500);
    }
    R(4) = 0x80310000u;
    NV_R(28, 0x80430000u);
    R(3) = R(4) + 23440;
    R(0) = gm_u32(DINFO_C_M_STARTGAMEINFO);
    R(5) = 0x80430000u;
    R(9) = gm_u32(R(3) + 8);
    R(8) = 0x80430000u;
    R(7) = gm_u8(R(3) + 7);
    R(6) = 0x80430000u;
    NV_R(27, 6);
    R(12) = 0x80430000u;
    NV_R(29, 2);
    R(10) = 0x80430000u;
    R(11) = 0;
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    gm_set_u32(D_80429010, R(27));
    gm_set_u32(DSCSTAGE_C_M_EXITMODE, R(29));
    gm_set_u32(DSCSTAGE_C_M_EXEFRAME, R(11));
    gm_set_u32(DSCSTAGE_C_M_GAMEMODE, R(9));
    gm_set_u8(D_8042A224, (uint8_t)R(7));
    gm_set_u32(D_80429008, R(0));
    gm_set_u8(D_8042A226, (uint8_t)R(11));
    gm_set_u8(DSCSTAGE_C_M_ISCOURSEOUT, (uint8_t)R(11));
    BL(0x80925C68u, hle_fn_8005EB10);
    R(3) = 0x80370000u;
    R(3) = gm_u32(R(3) + 31816);
    BL(0x80925C74u, hle_fn_800CFC10);
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(31) + 12);
    R(3) = gm_u32(R(3) - 24708);
    NV_R(27, (int16_t)ld16(base, (R(4) + 10)));
    R(0) = gm_u32(R(3) + 2804);
    NV_R(31, gm_u8(R(30) + 4621));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_8 = 0;
    if (CR_BIT(ctx, 0)) {
        if (CMPU(R(31), 0x20u) >= 0) {
            if (CMPU(R(31), 0x23u) <= 0) {
                skip_8 = 1;
            }
        }
        if (!skip_8) {
            NV_R(27, R(27) + 200);
            BL(0x80925CACu, hle_getEntryNum__9daPyMng_cFv);
            R(0) = R(3) ^ 0x1u;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(4) = (v_ >> 1); }
            R(0) = R(0) & R(3);
            R(0) = R(4) - R(0);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                R(0) = gm_u32(DINFO_C_MGAMEFLAG);
                R(0) = R(0) & 0x40u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(27) + 100;
                    NV_R(27, (int16_t)R(0));
                }
            }
        }
    }
    R(3) = 0x80370000u;
    R(4) = (int16_t)R(27);
    R(3) = gm_u32(R(3) + 31816);
    BL(0x80925CECu, fn_800E3870);
    if (CMPU(R(31), 0x20u) >= 0) {
        if (CMPU(R(31), 0x22u) <= 0) {
            R(3) = 0x80430000u;
            R(0) = 1;
            R(3) = gm_u32(R(3) - 24464);
            gm_set_u8(R(3) + 10, (uint8_t)R(0));
        }
    }
    R(3) = 256;
    BL(0x80925D14u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        gm_set_u32(D_80429F30, R(3));
    }
    R(4) = 0x80430000u;
    gm_set_u32(D_8042A1D0, R(3));
    BL(0x80925D30u, fn_800B0EA0);
    R(3) = 152;
    BL(0x80925D38u, __nw__FUl_802B9210);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = R(3);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80925D48u, hle_fn_80081D20);
        R(0) = R(3);
    }
    R(4) = 0x80430000u;
    R(3) = 1744;
    gm_set_u32(D_8042A1D4, R(0));
    BL(0x80925D5Cu, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        gm_set_u32(SWITCHFLAGMNG_P, R(3));
    }
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    gm_set_u32(D_8042A1D8, R(3));
    R(3) = gm_u32(SWITCHFLAGMNG_P);
    BL(0x80925D80u, __ct__10dFlagMgr_c_800E3AE0);
    R(3) = 768;
    BL(0x80925D88u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        gm_set_u32(ACTORGROUPIDMNG_P, R(3));
    }
    R(4) = 0x80430000u;
    gm_set_u32(D_8042A1DC, R(3));
    R(3) = 3036;
    BL(0x80925DA8u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        gm_set_u32(DSTAGEACTORMGR_C_INSTANC, R(3));
    }
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    gm_set_u32(D_8042A1E0, R(3));
    R(3) = gm_u32(DSTAGEACTORMGR_C_INSTANC);
    BL(0x80925DCCu, hle_fn_80068040);
    R(3) = 1;
    BL(0x80925DD4u, __nw__FUl_802B9210);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = R(3);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80925DE4u, fn_800D02D0);
        R(0) = R(3);
    }
    R(4) = 0x80430000u;
    R(3) = 36;
    gm_set_u32(D_8042A1E4, R(0));
    BL(0x80925DF8u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0x80430000u;
        gm_set_u32(BALLOONRELATEDCLASS_INST, R(3));
    }
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    gm_set_u32(D_8042A1E8, R(3));
    R(3) = gm_u32(BALLOONRELATEDCLASS_INST);
    BL(0x80925E1Cu, hle_fn_8006C0B0);
    R(3) = 1;
    BL(0x80925E24u, __nw__FUl_802B9210);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = R(3);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80925E34u, fn_8008DC80);
        R(0) = R(3);
    }
    R(4) = 0x80430000u;
    R(3) = R(30) + 196;
    gm_set_u32(D_8042A1EC, R(0));
    BL(0x80925E48u, fn_800D0A20);
    R(3) = 0x80430000u;
    R(0) = 0;
    R(4) = gm_u32(INFO_P);
    R(3) = 0x80430000u;
    gm_set_u8(R(4) + 2906, (uint8_t)R(0));
    gm_set_u8(DSCSTAGE_C_M_KOOPAJRESCA, (uint8_t)R(0));
    BL(0x80925E64u, hle_fn_80069E50);
    R(11) = sp + 32;
}

/* 0x80925E80: probably the stage's actors and managers created (dStageActor_c::create, fBase_c::createChild ..) (by use) */
static void st_createActors(GM_CTX) {
    I2_FN(0x80925E80u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    NV_R(30, gm_u32(D_80429FC0));
    BL(0x80925EA8u, hle_fn_2_1B8B30);
    R(3) = R(29) + 196;
    BL(0x80925EB0u, fn_800D0A40);
    R(3) = R(29) + 196;
    R(4) = 0;
    BL(0x80925EBCu, fn_800D0B20);
    BL(0x80925EC0u, hle_fn_80101990);
    NV_R(31, 0x80430000u);
    R(3) = gm_u32(DSCSTAGE_C_M_LOOPTYPE);
    BL(0x80925ECCu, hle_fn_80064B10);
    R(3) = gm_u32(R(31) - 24056);
    BL(0x80925ED4u, fn_800D9B30);
    R(3) = gm_u32(R(31) - 24056);
    BL(0x80925EDCu, fn_80072D00);
    BL(0x80925EE0u, hle_fn_8008C480);
    BL(0x80925EE4u, hle_fn_8007F880);
    R(3) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, 0);
    gm_set_u32(BASICCOLLIDER_GLOBALLIST, R(31));
    R(4) = R(29);
    R(3) = 17;
    gm_set_u32(D_8042A020, R(31));
    R(5) = 0;
    R(6) = 0;
    BL(0x80925F0Cu, hle__Z20CreateParentedObjectsPvic);
    R(4) = R(29);
    R(3) = 706;
    R(5) = 0;
    R(6) = 0;
    BL(0x80925F20u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(29) + 4576, R(3));
    BL(0x80925F28u, hle_fn_8005ECB0);
    BL(0x80925F2Cu, fn_800CD1A0);
    R(4) = R(29);
    R(3) = 18;
    R(5) = 0;
    R(6) = 0;
    BL(0x80925F40u, hle__Z20CreateParentedObjectsPvic);
    R(3) = 747;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80925F58u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(5) = 0x80430000u;
    R(4) = R(29);
    gm_set_u32(D_8042A1CC, R(3));
    R(3) = 748;
    R(5) = 0;
    R(6) = 0;
    BL(0x80925F74u, hle__Z20CreateParentedObjectsPvic);
    R(4) = R(29);
    R(3) = 710;
    R(5) = 0;
    R(6) = 0;
    BL(0x80925F88u, hle__Z20CreateParentedObjectsPvic);
    R(4) = R(29);
    R(3) = 719;
    R(5) = 0;
    R(6) = 0;
    BL(0x80925F9Cu, hle__Z20CreateParentedObjectsPvic);
    R(4) = R(29);
    R(3) = 708;
    R(5) = 0;
    R(6) = 0;
    BL(0x80925FB0u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(29) + 4564, R(3));
    R(4) = R(29);
    R(3) = 707;
    R(5) = 0;
    R(6) = 0;
    BL(0x80925FC8u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(29) + 4572, R(3));
    R(4) = R(29);
    R(3) = 715;
    R(5) = 0;
    R(6) = 0;
    BL(0x80925FE0u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(29) + 4568, R(3));
    R(4) = R(29);
    R(3) = 716;
    R(5) = 0;
    R(6) = 0;
    BL(0x80925FF8u, hle__Z20CreateParentedObjectsPvic);
    R(7) = gm_u32(R(29) + 4568);
    R(4) = R(29);
    R(5) = 0;
    R(6) = 0;
    gm_set_u32(R(7) + 176, R(3));
    R(3) = 709;
    BL(0x80926014u, hle__Z20CreateParentedObjectsPvic);
    R(5) = 0x80430000u;
    R(4) = R(29);
    gm_set_u32(D_80429FDC, R(3));
    R(3) = 703;
    R(5) = 0;
    R(6) = 0;
    BL(0x80926030u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(29) + 4580, R(3));
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25264);
    BL(0x80926040u, hle_fn_80069150);
    R(3) = 1;
    BL(0x80926048u, hle_fn_800E4830);
    gm_set_u32(sp + 8, R(31));
    R(3) = sp + 8;
    BL(0x80926054u, hle_fn_800E4850);
    R(3) = 0x80430000u;
    NV_R(31, 0x80430000u);
    R(3) = gm_u32(R(3) - 24456);
    R(4) = gm_u8(RESCUE_ON);
    BL(0x80926068u, setup__10dFlagMgr_cFb_800E3BA0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25152);
    BL(0x80926074u, hle_fn_80076BF0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24320);
    BL(0x80926080u, fn_800EB4C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25280);
    BL(0x8092608Cu, hle_fn_80066490);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24816);
    BL(0x80926098u, fn_800A7450);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24928);
    BL(0x809260A4u, hle_fn_8008ECC0);
    R(0) = gm_u8(R(31) - 24036);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25272);
        BL(0x809260BCu, hle_fn_800680B0);
        BL(0x809260F8u, hle_fn_800FFFE0);
        return;
    }
    R(0) = gm_u32(R(30) + 20);
    if (CMPS(R(0), 2) == 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25272);
        BL(0x809260D8u, hle_fn_80068140);
        BL(0x809260F8u, hle_fn_800FFFE0);
        return;
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25272);
    BL(0x809260E8u, hle_fn_800680B0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24632);
    BL(0x809260F4u, fn_800D0590);
    BL(0x809260F8u, hle_fn_800FFFE0);
}

/* 0x80926120: not read further (by use): calls getNextGotoByID__9dCourse_cFUc; fields + 4, + 13, + 14, + 44 */
static void st_26120(GM_CTX) {
    I2_FN(0x80926120u);
    R(5) = 0x80430000u;
    R(4) = DINFO_C_M_STARTGAMEINFO;
    NV_R(31, R(3));
    R(7) = gm_u8(R(4) + 13);
    R(0) = gm_u8(R(4) + 12);
    gm_set_u8(R(3) + 4620, (uint8_t)R(0));
    R(6) = gm_u32(R(3) + FB_PARAM);
    gm_set_u8(R(3) + 4621, (uint8_t)R(7));
    R(8) = rotl32(R(6), 24) & 0xFu;
    R(4) = R(6) & 0xFFu;
    R(0) = gm_u8(RESCUE_ON);
    if (CMPS(R(0), 0) != 0) {
        R(5) = 0x80430000u;
        R(5) = gm_u32(R(5) - 24708);
        R(0) = gm_u32(R(5) + 2804);
        if (CMPS(R(0), 0) >= 0) {
            R(8) = gm_u8(R(5) + 34);
            R(4) = gm_u8(R(5) + 35);
        }
        if (CMPU(R(4), 0xFFu) == 0) {
            R(0) = R(8) & 0xFFu;
            R(4) = 0x80430000u;
            R(0) = ((int32_t)R(0) * 944);
            R(4) = gm_u32(R(4) - 24936);
            R(4) = R(4) + R(0);
            R(0) = gm_u32(R(4) + 44);
            if (CMPS(R(0), 0) == 0) {
                R(4) = 0;
            }
            R(4) = gm_u32(R(4) + 12);
            R(4) = gm_u8(R(4) + 16);
        }
    }
    R(0) = R(8) & 0xFFu;
    gm_set_u8(R(3) + 4622, (uint8_t)R(8));
    R(0) = ((int32_t)R(0) * 944);
    R(5) = 0x80430000u;
    gm_set_u8(R(3) + 4625, (uint8_t)R(4));
    R(3) = gm_u32(CD_P);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    }
    BL(0x809261F0u, hle_getNextGotoByID__9dCourse_cFUc);
    R(0) = gm_u8(R(3) + 13);
    gm_set_u8(R(31) + 4623, (uint8_t)R(0));
    R(0) = gm_u8(R(3) + 14);
    gm_set_u8(R(31) + 4624, (uint8_t)R(0));
}

/* 0x80926220: the viewport and scissor for the scene's camera (GXSetViewport, GXSetScissor) (by use) */
static void st_setViewport(GM_CTX) {
    I2_FN(0x80926220u);
    gptr sp = gm_frame_sp;
    BL(0x80926234u, hle_fn_80164B30);
    gm_set_u32(sp + 16, R(3));
    R(3) = sp + 16;
    R(8) = sp + 12;
    R(9) = sp + 8;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80926258u, hle_fn_80253E60);
    NV_R(31, 0x80430000u);
    R(3) = 0x43300000u;
    R(6) = gm_u32(VIDEO_P);
    R(5) = 0x80940000u;
    LFS(1, F_0);
    R(4) = 0x80940000u;
    R(6) = gm_u32(R(6) + 0);
    gm_set_u32(sp + 24, R(3));
    FU(2) = FU(1);
    R(5) = ld16(base, (R(6) + 4));
    gm_set_u32(sp + 28, R(5));
    R(0) = ld16(base, (R(6) + 6));
    { uint32_t ea_ = (R(4) - 8528); FU(4) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 36, R(0));
    FS(3, F(0) - F(4));
    LFS(5, sp + 12);
    gm_set_u32(sp + 32, R(3));
    LFS(6, sp + 8);
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(4, F(0) - F(4));
    BL(0x809262B0u, hle_GXSetViewport);
    R(5) = gm_u32(R(31) - 23424);
    R(3) = 0;
    R(4) = 0;
    R(6) = gm_u32(R(5) + 0);
    R(5) = ld16(base, (R(6) + 4));
    R(6) = ld16(base, (R(6) + 6));
    BL(0x809262CCu, hle_GXSetScissor);
}

/* 0x809262E0: the 3D scene made (MakeScene), its light set up (by use) */
static void st_makeScene(GM_CTX) {
    I2_FN(0x809262E0u);
    R(4) = 0x80430000u;
    R(5) = 8;
    R(6) = 2;
    R(7) = 1;
    R(8) = 0;
    NV_R(31, R(3));
    R(3) = gm_u32(D_8042AE10);
    R(4) = 36;
    BL(0x80926314u, MakeScene_80007610);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80926320u, hle_fn_2_1B8B90);
}

/* 0x80926340: the stage's light and its animation (GetSceneLightInfo, LoadBlight / LoadBlmap, GetAnmScn / BindAnmScn) (by use) */
static void st_loadLight(GM_CTX) {
    I2_FN(0x80926340u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 336;
    NV_R(30, ST_RO_DE98);
    R(0) = 11;
    R(3) = R(30) + 32;
    NV_R(29, R(4));
    NV_R(31, ST_DATA_D4B0);
    R(5) = sp + 204;
    R(4) = R(3) - 4;
    ctx->ctr = R(0);
    for (;;) {
        R(3) = gm_u32(R(4) + 4);
        { uint32_t ea_ = R(4) + 8; R(0) = ld32(base, ea_); R(4) = ea_; }
        gm_set_u32(R(5) + 4, R(3));
        { uint32_t ea_ = R(5) + 8; st32(base, ea_, R(0)); R(5) = ea_; }
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(4) + 4);
    R(3) = R(30) + 124;
    gm_set_u32(R(5) + 4, R(4));
    R(0) = 11;
    R(5) = sp + 112;
    R(4) = R(3) - 4;
    ctx->ctr = R(0);
    for (;;) {
        R(3) = gm_u32(R(4) + 4);
        { uint32_t ea_ = R(4) + 8; R(0) = ld32(base, ea_); R(4) = ea_; }
        gm_set_u32(R(5) + 4, R(3));
        { uint32_t ea_ = R(5) + 8; st32(base, ea_, R(0)); R(5) = ea_; }
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(4) + 4);
    R(3) = R(30) + 216;
    gm_set_u32(R(5) + 4, R(4));
    R(0) = 11;
    R(5) = sp + 20;
    R(4) = R(3) - 4;
    ctx->ctr = R(0);
    for (;;) {
        R(3) = gm_u32(R(4) + 4);
        { uint32_t ea_ = R(4) + 8; R(0) = ld32(base, ea_); R(4) = ea_; }
        gm_set_u32(R(5) + 4, R(3));
        { uint32_t ea_ = R(5) + 8; st32(base, ea_, R(0)); R(5) = ea_; }
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(4) + 4);
    R(4) = 0x80430000u;
    gm_set_u32(R(5) + 4, R(0));
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24120);
    R(3) = gm_u32(R(3) - 24936);
    R(0) = gm_u8(R(4) + 4622);
    NV_R(28, gm_u8(R(4) + 4623));
    R(0) = ((int32_t)R(0) * 944);
    NV_R(27, R(3) + R(0));
    R(0) = gm_u32(R(27) + 44);
    if (CMPS(R(0), 0) == 0) {
        NV_R(27, 0);
    }
    R(3) = 0x80430000u;
    R(5) = R(31) + 1912;
    NV_R(26, gm_u32(D_8042A038));
    R(4) = R(31) + 1932;
    R(3) = R(26) + 4;
    BL(0x80926448u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 20, R(3));
    R(4) = R(31) + 1944;
    R(3) = sp + 20;
    BL(0x80926458u, hle_GetAnmScn);
    gm_set_u32(sp + 16, R(3));
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 16;
    BL(0x8092646Cu, hle_BindAnmScn);
    R(3) = R(29);
    BL(0x80926474u, hle_GetSceneLightInfo);
    R(0) = gm_u32(sp + 16);
    NV_R(25, R(3));
    gm_set_u32(sp + 8, R(0));
    R(4) = sp + 8;
    LFS(1, R(30) + 0);
    R(5) = -1;
    R(6) = 3;
    BL(0x80926494u, hle_AssignAnmScnToLightInfo);
    R(3) = R(27);
    R(4) = R(28);
    BL(0x809264A0u, hle_fn_8008E6B0);
    NV_R(30, R(3) & 0xFFFFu);
    R(3) = R(27);
    R(4) = R(28);
    BL(0x809264B0u, hle_fn_8008E6E0);
    R(5) = 0x80430000u;
    NV_R(28, rotl32(R(30), 2) & 0xFFFFFFFCu);
    gm_set_u8(D_8042A225, (uint8_t)R(3));
    R(4) = sp + 208;
    R(5) = gm_u32(R(4) + R(28));
    R(4) = R(31) + 1932;
    R(3) = R(26) + 4;
    BL(0x809264D0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(25);
    BL(0x809264DCu, hle_LoadBlight);
    R(3) = sp + 116;
    NV_R(27, gm_u32(R(25) + 20));
    R(5) = gm_u32(R(3) + R(28));
    R(4) = R(31) + 1932;
    R(3) = R(26) + 4;
    BL(0x809264F4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(27);
    BL(0x80926500u, hle_LoadBlmap);
    R(3) = R(29);
    BL(0x80926508u, hle_VMBASEGetVirtualAddrFromPageInMRAM);
    R(4) = sp + 24;
    NV_R(25, R(3));
    R(5) = gm_u32(R(4) + R(28));
    R(4) = R(31) + 1932;
    R(3) = R(26) + 4;
    BL(0x80926520u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(25);
    BL(0x8092652Cu, hle_fn_2_1AC160);
    R(11) = sp + 336;
}

/* 0x80926550: the 3D scene freed (FreeScene) (by use) */
static void st_freeScene(GM_CTX) {
    R(3) = R(4);
    hle__Z9FreeScenei(ctx, base); return;
}

/* 0x80926560: dScStage_c::dtor (vtable 0x8098DC58 + 0x48) */
static void st_dtor(GM_CTX) {
    I2_FN(0x80926560u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(0) = a_ + 0xF74u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        R(4) = 0x80430000u;
        R(0) = 0;
        gm_set_u32(SCSTAGE_P, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            gm_set_u32(D_80429EA0, R(0));
        }
        { uint32_t a_ = R(3); R(0) = a_ + 0xF70u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(0) = 0;
            gm_set_u32(SCOREMNG_P, R(0));
        }
        { uint32_t a_ = R(3); R(0) = a_ + 0xF6Cu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(0) = 0;
            gm_set_u32(D_80429E18, R(0));
        }
        R(4) = -1;
        R(3) = R(3) + 3946;
        BL(0x809265D4u, fn_800E74D0);
        R(3) = R(30) + 3944;
        R(4) = -1;
        BL(0x809265E0u, fn_80092310);
        { uint32_t a_ = R(30); R(3) = a_ + 0x6A4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(5) = 0x80430000u;
            R(0) = 0;
            gm_set_u32(WATERENTRYMNG_P, R(0));
            R(5) = 28;
            R(6) = 80;
            R(4) = FN_ST_DELETETHIS;
            BL(0x80926608u, __destroy_arr_802DCA98);
        }
        { uint32_t a_ = R(30); R(0) = a_ + 0x4A4u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(0) = 0;
            gm_set_u32(D_80429DC0, R(0));
        }
        { uint32_t a_ = R(30); R(0) = a_ + 0x32Cu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(0) = 0;
            gm_set_u32(ENEMYMNG_P, R(0));
        }
        R(3) = R(30) + 228;
        R(4) = -1;
        BL(0x8092663Cu, hle_fn_80066420);
        R(3) = R(30) + 196;
        R(4) = -1;
        BL(0x80926648u, fn_800D09D0);
        { uint32_t a_ = R(30); R(0) = a_ + 0x80u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(0) = 0;
            gm_set_u32(QUAKE_P, R(0));
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x80926668u, hle___dt__8dScene_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80926678u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809266A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void st_sinit(GM_CTX) {
    I2_FN(0x809266A0u);
    gptr sp = gm_frame_sp;
    R(5) = ST_RO_DE98;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 308);
    R(6) = ST_DATA_D4C0;
    LFS(1, R(5) + 312);
    LFS(0, R(5) + 316);
    R(0) = gm_u32(OBJ_INIT_12);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_ST_DESTROYFORCELIST;
    R(5) = ST_BSS_1FC0;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80926704u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(OBJ_INIT_G);
    gm_set_u32(ST_BSS_1FCC, R(0));
}

/* 0x80926730: the unit's static dWmLib::ForceInCourseList_t array (36 bytes each) destroyed with gm_coin_course.c's unit's destructor (__destroy_arr; the static init registers it) (by use) */
static void st_destroyForceList(GM_CTX) {
    R(3) = ST_DATA_D4C0;
    R(5) = 36;
    R(4) = FORCE_LIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x80926750: the profile's build (WORLD_MAP): new dScWMap_c */
static void sw_build(GM_CTX) {
    I2_FN(0x80926750u);
    R(3) = 236;
    BL(0x80926764u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80926770u, hle_fn_2_1B9D20);
    }
}

/* 0x80926780: _Z16WorldMapDrawFuncv (the symbol's name) */
static void sw_WorldMapDrawFuncv(GM_CTX) {
    I2_FN(0x80926780u);
    BL(0x80926794u, hle_GetCurrentCameraID__Fv);
    R(4) = 0x80430000u;
    R(4) = gm_u32(R(4) - 23932);
    R(4) = R(4) + 524;
    BL(0x809267A4u, DoSomethingCameraRelatedWithEGGScreen__FiPQ23EGG6Screen_80169220);
    R(3) = 0;
    BL(0x809267ACu, hle_LinkScene__Fi);
    R(3) = 0;
    BL(0x809267B4u, hle_SceneCalcWorld__Fi);
    R(3) = 0;
    BL(0x809267BCu, hle_SceneCameraStuff__Fi);
    R(3) = 0;
    BL(0x809267C4u, hle_ChangeAlphaUpdate__Fb);
    BL(0x809267C8u, hle_DrawOpa__Fv);
    BL(0x809267CCu, hle_DrawXlu__Fv);
    R(3) = 0;
    BL(0x809267D4u, hle_UnlinkScene__Fi);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24012);
    BL(0x809267E0u, hle_fn_2_1BA630);
    BL(0x809267E4u, hle_SetupLYTDrawing__Fv);
    BL(0x809267E8u, hle_fn_800067B0);
    R(3) = 0;
    R(4) = 3;
    BL(0x809267F4u, RenderEffects__Fii_80093F10);
    R(3) = 0;
    R(4) = 2;
    BL(0x80926800u, RenderEffects__Fii_80093F10);
    NV_R(31, 0x80430000u);
    R(3) = gm_u32(INFO_P);
    R(0) = gm_u8(R(3) + 916);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80926818u, GXDrawDone_801C4EA0);
        BL(0x8092681Cu, hle_RemoveAllFromScnRoot__Fv);
        BL(0x80926820u, hle_Reset3DState__Fv);
        R(3) = 1;
        BL(0x80926828u, hle_SetCurrentCameraID__Fi);
        BL(0x8092682Cu, hle_DoSpecialDrawing1__Fv);
        R(3) = 1;
        BL(0x80926834u, hle_LinkScene__Fi);
        R(3) = 1;
        BL(0x8092683Cu, hle_SceneCalcWorld__Fi);
        R(3) = 1;
        BL(0x80926844u, hle_SceneCameraStuff__Fi);
        BL(0x80926848u, hle_CalcMaterial__Fv);
        BL(0x8092684Cu, hle_DrawOpa__Fv);
        BL(0x80926850u, hle_DrawXlu__Fv);
        R(3) = 1;
        BL(0x80926858u, hle_UnlinkScene__Fi);
        BL(0x8092685Cu, GXDrawDone_801C4EA0);
        BL(0x80926860u, hle_RemoveAllFromScnRoot__Fv);
        BL(0x80926864u, hle_Reset3DState__Fv);
        R(3) = 0;
        R(4) = 7;
        R(5) = 0;
        BL(0x80926874u, GXSetZMode_801C8E70);
        R(3) = 128;
        R(4) = 146;
        BL(0x80926880u, fn_800067D0);
        R(3) = 1;
        BL(0x80926888u, hle_SetCurrentCameraID__Fi);
        BL(0x8092688Cu, hle_DoSpecialDrawing2__Fv);
        R(3) = 1;
        BL(0x80926894u, hle_LinkScene__Fi);
        R(3) = 1;
        BL(0x8092689Cu, hle_SceneCalcWorld__Fi);
        R(3) = 1;
        BL(0x809268A4u, hle_SceneCameraStuff__Fi);
        BL(0x809268A8u, hle_CalcMaterial__Fv);
        BL(0x809268ACu, hle_DrawOpa__Fv);
        BL(0x809268B0u, hle_DrawXlu__Fv);
        R(3) = 1;
        BL(0x809268B8u, hle_UnlinkScene__Fi);
        R(3) = gm_u32(R(31) - 24708);
        R(0) = gm_u8(R(3) + 2812);
        if (CMPS(R(0), 0) != 0) {
            NV_R(31, 0);
            for (;;) {
                R(4) = R(31) + 11;
                R(3) = 0;
                BL(0x809268D8u, RenderEffects__Fii_80093F10);
                NV_R(31, R(31) + 1);
                if (CMPS(R(31), 4) >= 0) break;
                GM_LOOP();
            }
            NV_R(31, 0);
            for (;;) {
                R(4) = R(31) + 7;
                R(3) = 0;
                BL(0x809268F4u, RenderEffects__Fii_80093F10);
                NV_R(31, R(31) + 1);
                if (CMPS(R(31), 4) >= 0) break;
                GM_LOOP();
            }
        }
        BL(0x80926904u, GXDrawDone_801C4EA0);
        BL(0x80926908u, hle_RemoveAllFromScnRoot__Fv);
        BL(0x8092690Cu, hle_Reset3DState__Fv);
        R(3) = 146;
        R(4) = 255;
        BL(0x80926918u, fn_800067D0);
        BL(0x8092691Cu, hle_ClearLayoutDrawList__Fv);
        R(3) = 0;
        BL(0x80926924u, hle_SetCurrentCameraID__Fi);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24012);
        BL(0x80926930u, hle_fn_2_1BA630);
    }
}

/* 0x80926950: not read further (by use): no calls */
static void sw_26950(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u8(DSCWMAP_C_M_WORLDNO);
    R(5) = SW_DATA_DCA8;
    if (CMPU(R(0), 0x8u) > 0) {
        R(3) = R(4);
        return;
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = SW_DATA_E0E0;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(4);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x80926980u: {
        R(0) = 2;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 512;
        R(3) = R(4);
        return;
    }
    case 0x80926990u: {
        R(0) = 2;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 560;
        R(3) = R(4);
        return;
    }
    case 0x809269A0u: {
        R(0) = 2;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 608;
        R(3) = R(4);
        return;
    }
    case 0x809269B0u: {
        R(0) = 3;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 656;
        R(3) = R(4);
        return;
    }
    case 0x809269C0u: {
        R(0) = 4;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 720;
        R(3) = R(4);
        return;
    }
    case 0x809269D0u: {
        R(0) = 4;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 816;
        R(3) = R(4);
        return;
    }
    case 0x809269E0u: {
        R(0) = 2;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 872;
        R(3) = R(4);
        return;
    }
    case 0x809269F0u: {
        R(0) = 3;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 944;
        R(3) = R(4);
        return;
    }
    case 0x80926A00u: {
        R(0) = 1;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = SW_BSS_200C;
        R(3) = R(4);
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x80926A20: not read further (by use): no calls */
static void sw_26a20(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u8(DSCWMAP_C_M_WORLDNO);
    R(5) = SW_DATA_DCA8;
    if (CMPU(R(0), 0x8u) > 0) {
        R(3) = R(4);
        return;
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = SW_DATA_E104;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(4);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x80926A50u: {
        R(0) = 1;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 488;
        R(3) = R(4);
        return;
    }
    case 0x80926A60u: {
        R(0) = 2;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 536;
        R(3) = R(4);
        return;
    }
    case 0x80926A70u: {
        R(0) = 1;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 584;
        R(3) = R(4);
        return;
    }
    case 0x80926A80u: {
        R(0) = 1;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 628;
        R(3) = R(4);
        return;
    }
    case 0x80926A90u: {
        R(0) = 1;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = SW_BSS_2008;
        R(3) = R(4);
        return;
    }
    case 0x80926AA4u: {
        R(0) = 3;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 776;
        R(3) = R(4);
        return;
    }
    case 0x80926AB4u: {
        R(0) = 2;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 848;
        R(3) = R(4);
        return;
    }
    case 0x80926AC4u: {
        R(0) = 2;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 912;
        R(3) = R(4);
        return;
    }
    case 0x80926AD4u: {
        R(0) = 1;
        gm_set_u32(R(3) + 0, R(0));
        R(4) = R(5) + 968;
        R(3) = R(4);
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x80926AF0: the scene's sounds loaded (dAudio::loadSceneSnd) (by use) */
static void sw_loadSound(GM_CTX) {
    I2_FN(0x80926AF0u);
    BL(0x80926B00u, hle_loadSceneSnd__6dAudioFv);
    R(3) = 1;
}

/* 0x80926B20: StockWMInit_LoadEffects__FPv (the symbol's name) */
static void sw_StockWMInit_LoadEffects__FPv(GM_CTX) {
    I2_FN(0x80926B20u);
    R(3) = 1;
    R(4) = 0;
    NV_R(31, 0x80430000u);
    R(5) = gm_u32(MHEAP_ARCHIVEHEAP);
    BL(0x80926B48u, fn_80092FD0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(5) = gm_u32(R(31) - 23476);
    R(3) = 1;
    R(4) = 0;
    BL(0x80926B6Cu, fn_800930A0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(5) = R(3);
    R(4) = R(30);
    R(3) = 1;
    BL(0x80926B8Cu, fn_80093440);
    R(3) = 1;
}

/* 0x80926BB0: the world map's archives queued (QueueArcLoad; the world's names) (by use) */
static void sw_queueArcs(GM_CTX) {
    I2_FN(0x80926BB0u);
    gptr sp = gm_frame_sp;
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    NV_R(31, 0x80430000u);
    NV_R(30, SW_DATA_DCA8);
    R(3) = gm_u32(R(3) - 24012);
    NV_R(29, gm_u32(D_8042A038));
    R(4) = R(31) - 24000;
    R(0) = gm_u32(R(3) + 4);
    R(3) = R(0) & 0xFu;
    BL(0x80926BF8u, hle_fn_80102670);
    R(3) = R(29);
    R(4) = R(30) + 1152;
    R(5) = R(31) - 24000;
    R(6) = 0;
    BL(0x80926C0Cu, hle_QueueArcLoad);
    NV_R(31, R(30) + 408);
    NV_R(28, 0);
    for (;;) {
        R(5) = gm_u32(R(31) + 0);
        R(3) = R(29);
        R(4) = R(30) + 1152;
        R(6) = 0;
        BL(0x80926C28u, hle_QueueArcLoad);
        NV_R(28, R(28) + 1);
        NV_R(31, R(31) + 4);
        if (CMPU(R(28), 0x10u) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, R(30) + 208);
    NV_R(28, 0);
    for (;;) {
        R(5) = gm_u32(R(31) + 0);
        R(3) = R(29);
        R(4) = R(30) + 1164;
        R(6) = 0;
        BL(0x80926C54u, hle_QueueArcLoad);
        NV_R(28, R(28) + 1);
        NV_R(31, R(31) + 4);
        if (CMPU(R(28), 0x7u) >= 0) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u32(sp + 8, R(0));
    R(3) = sp + 8;
    BL(0x80926C74u, hle_fn_2_1B9270);
    NV_R(28, R(3));
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(sp + 8);
        if (CMPS(R(31), R(0)) >= 0) break;
        GM_LOOP();
        R(5) = gm_u32(R(28) + 0);
        if (CMPS(R(5), 0) == 0) break;
        R(3) = R(29);
        R(4) = R(30) + 1152;
        R(6) = 0;
        BL(0x80926C9Cu, hle_QueueArcLoad);
        NV_R(28, R(28) + 4);
        NV_R(31, R(31) + 1);
    }
    R(3) = sp + 8;
    BL(0x80926CB8u, hle_fn_2_1B91A0);
    NV_R(31, R(3));
    NV_R(28, 0);
    for (;;) {
        R(0) = gm_u32(sp + 8);
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        R(5) = gm_u32(R(31) + 0);
        if (CMPS(R(5), 0) == 0) break;
        R(3) = R(29);
        R(4) = R(30) + 1164;
        R(6) = 0;
        BL(0x80926CE0u, hle_QueueArcLoad);
        NV_R(31, R(31) + 4);
        NV_R(28, R(28) + 1);
    }
    NV_R(28, 0);
    for (;;) {
        R(3) = sp + 12;
        R(5) = R(30) + 1172;
        R(6) = R(28) + 1;
        R(4) = 6;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80926D10u, snprintf_802E16E8);
        R(3) = R(29);
        R(4) = R(30) + 1152;
        R(5) = sp + 12;
        R(6) = 0;
        BL(0x80926D24u, hle_QueueArcLoad);
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 8) > 0) break;
        GM_LOOP();
    }
    R(3) = R(29);
    R(4) = R(30) + 1152;
    R(5) = R(30) + 1180;
    R(6) = 0;
    BL(0x80926D44u, hle_QueueArcLoad);
    NV_R(28, R(30) + 1056);
    NV_R(31, 0);
    for (;;) {
        R(5) = gm_u32(R(28) + 0);
        R(3) = R(29);
        R(4) = R(30) + 1152;
        R(6) = 0;
        BL(0x80926D60u, hle_QueueArcLoad);
        NV_R(31, R(31) + 1);
        NV_R(28, R(28) + 4);
        if (CMPU(R(31), 0x6u) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80926DA0: whether its archives and sounds are in (EnsureAllArcsAreLoaded, dAudio::isLoadedSceneSnd) (by use) */
static void sw_arcsLoaded(GM_CTX) {
    I2_FN(0x80926DA0u);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(3) = R(3) + 4;
    BL(0x80926DBCu, hle_EnsureAllArcsAreLoaded);
    if (CMPS(R(3), 0) == 0) {
        BL(0x80926DC8u, hle_isLoadedSceneSnd__6dAudioFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80926DF0: whether the scene's sounds are in (dAudio::isLoadedSceneSnd) (by use) */
static void sw_soundLoaded(GM_CTX) {
    I2_FN(0x80926DF0u);
    BL(0x80926E00u, hle_isLoadedSceneSnd__6dAudioFv);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80926E20: the world map's children created (fBase_c::createChild; + 180 / + 192 ..) (by use) */
static void sw_createChildren(GM_CTX) {
    I2_FN(0x80926E20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(29, R(3));
    R(3) = 719;
    R(4) = R(29);
    R(5) = 0;
    R(6) = 0;
    BL(0x80926E4Cu, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(29) + 124, R(3));
    R(4) = R(29);
    R(3) = 705;
    R(5) = 0;
    R(6) = 0;
    BL(0x80926E64u, hle__Z20CreateParentedObjectsPvic);
    NV_R(31, R(3));
    R(4) = R(29);
    R(3) = 689;
    R(5) = 0;
    R(6) = 0;
    BL(0x80926E7Cu, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 192, R(3));
    R(4) = R(29);
    R(3) = 690;
    R(5) = 0;
    R(6) = 0;
    BL(0x80926E94u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 196, R(3));
    R(4) = R(29);
    R(5) = 0;
    R(6) = 0;
    R(7) = gm_u32(R(31) + 192);
    gm_set_u32(R(7) + 620, R(3));
    R(3) = 692;
    BL(0x80926EB4u, hle__Z20CreateParentedObjectsPvic);
    NV_R(28, R(3));
    gm_set_u32(R(31) + 188, R(3));
    NV_R(30, R(28));
    NV_R(27, 0);
    for (;;) {
        R(4) = R(29);
        R(3) = 691;
        R(5) = 0;
        R(6) = 0;
        BL(0x80926ED8u, hle__Z20CreateParentedObjectsPvic);
        NV_R(27, R(27) + 1);
        gm_set_u32(R(30) + 116, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(27), 2);
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(30, R(28));
    NV_R(27, 0);
    for (;;) {
        R(4) = R(29);
        R(3) = 740;
        R(5) = 0;
        R(6) = 0;
        BL(0x80926F08u, hle__Z20CreateParentedObjectsPvic);
        NV_R(27, R(27) + 1);
        gm_set_u32(R(30) + 124, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(27), 24);
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(4) = R(29);
    R(3) = 732;
    R(5) = 0;
    R(6) = 0;
    BL(0x80926F30u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(28) + 220, R(3));
    R(4) = R(29);
    R(3) = 693;
    R(5) = 0;
    R(6) = 0;
    BL(0x80926F48u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 172, R(3));
    R(4) = R(29);
    R(3) = 694;
    R(5) = 0;
    R(6) = 0;
    BL(0x80926F60u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 176, R(3));
    NV_R(30, R(3));
    NV_R(27, 0);
    for (;;) {
        R(4) = R(29);
        R(5) = R(27);
        R(3) = 735;
        R(6) = 0;
        BL(0x80926F80u, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(30) + 116, R(3));
        R(4) = R(29);
        R(5) = R(27);
        R(3) = 736;
        R(6) = 0;
        BL(0x80926F98u, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(30) + 132, R(3));
        R(4) = R(29);
        R(5) = R(27);
        R(3) = 737;
        R(6) = 0;
        BL(0x80926FB0u, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(30) + 148, R(3));
        R(4) = R(29);
        R(5) = R(27);
        R(3) = 738;
        R(6) = 0;
        BL(0x80926FC8u, hle__Z20CreateParentedObjectsPvic);
        NV_R(27, R(27) + 1);
        gm_set_u32(R(30) + 164, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(4) = R(29);
    R(3) = 695;
    R(5) = 0;
    R(6) = 0;
    BL(0x80926FF0u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 180, R(3));
    R(4) = R(29);
    R(3) = 696;
    R(5) = 0;
    R(6) = 0;
    BL(0x80927008u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 184, R(3));
    R(4) = R(29);
    R(5) = 0;
    R(6) = 0;
    R(7) = gm_u32(R(31) + 180);
    gm_set_u32(R(7) + 784, R(3));
    R(3) = 697;
    BL(0x80927028u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 1320, R(3));
    R(4) = R(29);
    R(3) = 726;
    R(5) = 0;
    R(6) = 0;
    BL(0x80927040u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 1324, R(3));
    R(4) = R(29);
    R(3) = 704;
    R(5) = 0;
    R(6) = 0;
    BL(0x80927058u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 1328, R(3));
    R(4) = R(29);
    R(3) = 734;
    R(5) = 0;
    R(6) = 0;
    BL(0x80927070u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 1332, R(3));
    R(4) = R(29);
    R(3) = 746;
    R(5) = 0;
    R(6) = 0;
    BL(0x80927088u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 1336, R(3));
    R(11) = sp + 32;
    R(3) = 1;
}

/* 0x809270B0: whether the world map's menus and windows (+ 172 .. + 196) are loaded (by use) */
static void sw_childrenLoaded(GM_CTX) {
    GM_FN(0x809270B0u); GM_NV_KEEP;
    R(4) = 0x809A0000u;
    R(3) = gm_u32(R(3) + 124);
    NV_R(31, gm_u32(SW_BSS_2398));
    R(0) = gm_u8(R(3) + 3384);
    R(3) = gm_u32(R(31) + 192);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(4) = gm_u32(R(31) + 196);
    R(5) = gm_u32(R(31) + 188);
    R(6) = gm_u32(R(31) + 172);
    R(7) = gm_u32(R(31) + 176);
    R(8) = gm_u32(R(31) + 180);
    R(9) = gm_u32(R(31) + 184);
    R(10) = gm_u32(R(31) + 1320);
    R(11) = gm_u32(R(31) + 1324);
    R(12) = gm_u32(R(31) + 1328);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 1340);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(3) + 690);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(R(4) + 552);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = gm_u8(R(5) + 2892);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = gm_u8(R(6) + 624);
                        if (CMPS(R(0), 0) != 0) {
                            R(0) = gm_u8(R(8) + 2268);
                            if (CMPS(R(0), 0) != 0) {
                                R(0) = gm_u8(R(9) + 608);
                                if (CMPS(R(0), 0) != 0) {
                                    R(0) = gm_u8(R(7) + 1660);
                                    if (CMPS(R(0), 0) != 0) {
                                        R(0) = gm_u8(R(10) + 632);
                                        if (CMPS(R(0), 0) != 0) {
                                            R(0) = gm_u8(R(11) + 724);
                                            if (CMPS(R(0), 0) != 0) {
                                                R(0) = gm_u8(R(12) + 660);
                                                if (CMPS(R(0), 0) != 0) {
                                                    R(3) = 1;
                                                    return;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x809271A0: whether fn_800FE060 (the map's) is set (by use) */
static void sw_mapReady(GM_CTX) {
    I2_FN(0x809271A0u);
    BL(0x809271B0u, hle_fn_800FE060);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x809271D0: not read further (by use): calls fn_800F2A00, fn_2_173FB0, fn_2_1726B0, fn_2_170A00_808DE1B0; fields + 9112 */
static void sw_271d0(GM_CTX) {
    I2_FN(0x809271D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, R(3));
    R(3) = 623;
    R(4) = R(27);
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80927200u, hle_fn_800F2A00);
    R(4) = R(27);
    R(3) = 621;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80927218u, hle_fn_800F2A00);
    R(4) = R(27);
    R(3) = 660;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80927230u, hle_fn_800F2A00);
    R(4) = R(27);
    R(3) = 622;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80927248u, hle_fn_800F2A00);
    R(3) = 0x80430000u;
    NV_R(29, gm_u32(AWMMAP_P));
    R(3) = R(29);
    BL(0x80927258u, hle_fn_2_173FB0);
    R(3) = R(29);
    BL(0x80927260u, hle_fn_2_1726B0);
    BL(0x80927264u, hle_fn_2_170A00);
    R(3) = 0x809A0000u;
    NV_R(25, 0);
    NV_R(28, gm_u32(SW_BSS_2398));
    NV_R(26, gm_u32(R(28) + 180));
    NV_R(31, R(28));
    NV_R(30, gm_u32(R(28) + 176));
    NV_R(29, R(26));
    for (;;) {
        R(4) = R(27);
        R(5) = R(25);
        R(3) = 698;
        R(6) = 0;
        R(7) = 0;
        BL(0x80927298u, hle__Z17CreateChildObjectsPviii);
        gm_set_u32(R(31) + 1304, R(3));
        NV_R(25, R(25) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
        NV_R(31, R(31) + 4);
        gm_set_u32(R(30) + 1612, R(3));
        NV_R(30, R(30) + 4);
        gm_set_u32(R(29) + 740, R(3));
        NV_R(29, R(29) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(25, 0);
    for (;;) {
        R(4) = R(27);
        R(5) = R(25);
        R(3) = 667;
        R(6) = 0;
        R(7) = 0;
        BL(0x809272D8u, hle__Z17CreateChildObjectsPviii);
        NV_R(25, R(25) + 1);
        gm_set_u32(R(26) + 756, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(25), 7);
        NV_R(26, R(26) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(R(28) + 192));
    NV_R(25, 0);
    for (;;) {
        R(4) = R(27);
        R(5) = R(25);
        R(3) = 666;
        R(6) = 0;
        R(7) = 0;
        BL(0x8092730Cu, hle__Z17CreateChildObjectsPviii);
        NV_R(25, R(25) + 1);
        gm_set_u32(R(31) + 584, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(25), 8);
        NV_R(31, R(31) + 4);
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
    R(3) = 1;
}

/* 0x80927340: whether its children are all created (fBase_c::hasUninitialisedProcesses) (by use) */
static void sw_childrenReady(GM_CTX) {
    I2_FN(0x80927340u);
    gptr sp = gm_frame_sp;
    BL(0x80927350u, hle_hasUninitialisedProcesses__7fBase_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(4) = gm_u32(AWMPLAYER_P);
    if (CMPS(R(4), 0) != 0) {
        R(3) = sp + 8;
        BL(0x80927378u, hle_fn_80100D90);
        R(3) = 0x80430000u;
        LFS(0, sp + 8);
        R(3) = gm_u32(R(3) - 25552);
        R(0) = 1;
        STFS(R(3) + 436, 0);
        LFS(0, sp + 12);
        STFS(R(3) + 440, 0);
        gm_set_u8(R(3) + 450, (uint8_t)R(0));
    }
    R(3) = 1;
}

/* 0x809273B0: not read further (by use): calls fn_2_1BA740, fn_2_1BA910 */
static void sw_273b0(GM_CTX) {
    I2_FN(0x809273B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x809273D0u, hle_fn_2_1BA740);
    NV_R(30, 0);
    for (;;) {
        NV_R(29, 0);
        for (;;) {
            R(3) = R(31);
            R(4) = R(30);
            R(5) = R(29);
            R(6) = 1;
            BL(0x809273ECu, hle_fn_2_1BA910);
            NV_R(29, R(29) + 1);
            if (CMPS(R(29), 42) >= 0) break;
            GM_LOOP();
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 8) > 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80927430: not read further (by use): calls EnsureAllArcsAreLoaded, fn_8008EB20, fn_2_1BA800, fn_8008EBE0; fields + 31816 */
static void sw_27430(GM_CTX) {
    I2_FN(0x80927430u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(D_8042A038);
    R(3) = R(3) + 4;
    BL(0x80927454u, hle_EnsureAllArcsAreLoaded);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        R(3) = 0x80370000u;
        R(3) = gm_u32(R(3) + 31816);
        BL(0x80927470u, hle_fn_8008EB20);
        R(3) = R(31);
        BL(0x80927478u, hle_fn_2_1BA800);
        BL(0x8092747Cu, hle_fn_8008EBE0);
        BL(0x80927480u, hle_fn_2_1BAE30);
        R(3) = 0x80430000u;
        R(0) = 1;
        gm_set_u8(D_8042A24F, (uint8_t)R(0));
        R(3) = 1;
    }
}

/* 0x809274B0: the scene's draw put in the draw hook (0x8042A058) (by use) */
static void sw_setDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = gm_u32(DGRAPH_C_MS_INSTANCE);
    R(5) = FN_SW_WORLDMAPDRAWFUNCV;
    R(3) = 1;
    gm_set_u32(R(4) + 0, R(5));
}

/* 0x809274D0: dScWMap_c::dScWMap_c (by use: the build's constructor, the vtable 0x8098E258) */
static void sw_ctor(GM_CTX) {
    I2_FN(0x809274D0u);
    NV_R(31, R(3));
    BL(0x809274E8u, hle___ct__8dScene_cFv);
    R(3) = SW_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(3));
    R(3) = R(31) + 116;
    R(4) = SW_DATA_E14C;
    R(5) = 13;
    BL(0x80927508u, hle_setup__13FunctionChainFPPFPv_bUs);
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(5) = 0;
    gm_set_u32(D_8042A234, R(31));
    R(0) = R(31) + 116;
    R(3) = R(31);
    gm_set_u32(D_8042A254, R(5));
    gm_set_u32(R(31) + 112, R(0));
}

/* 0x80927540: dScWMap_c::dtor (vtable 0x8098E258 + 0x48) */
static void sw_dtor(GM_CTX) {
    I2_FN(0x80927540u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0x80430000u;
        R(4) = SW_VTABLE;
        gm_set_u32(R(3) + 96, R(4));
        R(4) = 0x80430000u;
        R(8) = 0x80430000u;
        R(9) = gm_u8(DSCWMAP_C_M_WORLDNO);
        R(6) = 0x80430000u;
        R(7) = gm_u8(DSCWMAP_C_M_SCENENO);
        R(5) = 0x80430000u;
        R(0) = 0;
        gm_set_u8(DSCWMAP_C_M_PREVWORLDNO, (uint8_t)R(9));
        R(4) = 0;
        gm_set_u8(DSCWMAP_C_M_PREVSCENENO, (uint8_t)R(7));
        gm_set_u32(D_8042A234, R(0));
        BL(0x809275A4u, hle___dt__8dScene_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809275B4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x809275D0: dScWMap_c::create (vtable 0x8098E258 + 0x8) */
static void sw_create(GM_CTX) {
    I2_FN(0x809275D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80430000u;
    R(7) = gm_u32(R(3) + FB_PARAM);
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    NV_R(30, R(3));
    NV_R(29, 0x80430000u);
    R(5) = 0x80430000u;
    R(3) = R(7) & 0xFu;
    R(6) = rotl32(R(7), 28) & 0xFu;
    R(0) = R(0) & 0x7FFFFFFFu;
    gm_set_u8(DSCWMAP_C_M_WORLDNO, (uint8_t)R(3));
    R(3) = rotl32(R(7), 24) & 0xFu;
    gm_set_u8(DSCWMAP_C_M_SCENENO, (uint8_t)R(6));
    gm_set_u32(DINFO_C_MGAMEFLAG, R(0));
    BL(0x8092761Cu, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(3) = gm_u8(R(3) - 28603);
    R(0) = gm_u8(R(29) - 23987);
    NV_R(31, gm_u32(INFO_P));
    if (CMPU(R(0), R(3)) != 0) {
        if (CMPU(R(3), 0xFFu) != 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 64, R(0));
            gm_set_u32(R(31) + 68, R(0));
        }
        BL(0x80927650u, hle_fn_800FCDB0);
        R(0) = gm_u32(R(31) + 72);
        if (CMPS(R(0), 0) >= 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 72, R(0));
        }
        NV_R(29, 0);
        gm_set_u32(R(31) + 96, R(29));
        R(0) = 255;
        R(3) = 0x809A0000u;
        gm_set_u32(R(31) + 80, R(0));
        gm_set_u32(R(31) + 84, R(0));
        gm_set_u32(SW_BSS_0DD8, R(29));
        gm_set_u8(R(31) + 108, (uint8_t)R(29));
        BL(0x80927688u, hle_fn_2_1BADF0);
        gm_set_u8(R(31) + 109, (uint8_t)R(29));
    }
    R(3) = 0x80430000u;
    R(6) = 0;
    R(5) = gm_u32(INFO_P);
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    gm_set_u32(R(5) + 92, R(6));
    gm_set_u8(R(31) + 947, (uint8_t)R(6));
    R(4) = gm_u8(R(4) - 23986);
    R(0) = gm_u8(DSCWMAP_C_M_PREVSCENENO);
    if (CMPU(R(4), R(0)) != 0) {
        R(3) = 0x809A0000u;
        gm_set_u32(SW_BSS_0DD8, R(6));
    }
    NV_R(27, 0);
    NV_R(28, 0);
    NV_R(29, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(29) - 24536);
        R(3) = R(0) + R(28);
        R(3) = gm_u32(R(3) + 4);
        BL(0x809276DCu, fn_800DC990);
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 4);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    NV_R(29, 0);
    gm_set_u8(R(31) + 2812, (uint8_t)R(29));
    BL(0x809276F8u, hle_fn_800FBDE0);
    R(4) = 0x80430000u;
    gm_set_u8(D_8042A259, (uint8_t)R(3));
    R(3) = R(30);
    BL(0x80927708u, hle_fn_2_1BA4B0);
    R(3) = 1;
    BL(0x80927710u, hle_fn_800E4830);
    gm_set_u32(sp + 8, R(29));
    R(3) = sp + 8;
    BL(0x8092771Cu, hle_fn_800E4850);
    BL(0x80927720u, hle_fn_80102F10);
    BL(0x80927724u, hle_fn_80103E40);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x80927730u, somethingAboutSound__FPv_8019C9F0);
    BL(0x80927734u, hle_fn_80060EF0);
    R(3) = 1;
    BL(0x8092773Cu, VIEnableDimming_801BE2F0);
    R(11) = sp + 48;
    R(3) = 1;
}

/* 0x80927760: dScWMap_c::preExecute (vtable 0x8098E258 + 0x24) */
static void sw_preExecute(GM_CTX) {
    I2_FN(0x80927760u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(30, R(3));
    R(4) = gm_u32(R(4) - 23956);
    R(3) = gm_u32(INFO_P);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    int skip_10 = 0;
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_9 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 916);
            if (CMPS(R(0), 0) == 0) skip_9 = 1;
        }
        if (!skip_9) {
            if (CMPS(R(3), 0) != 0) {
                skip_10 = 1;
            }
        }
        if (!skip_10) {
            R(3) = R(4);
            BL(0x809277B4u, hle_fn_801031B0);
        }
    }
    R(3) = R(30);
    BL(0x809277BCu, hle_beforeExecute__8dScene_cFv);
    R(0) = (uint32_t)-(int32_t)R(3);
    NV_R(30, 1);
    R(0) = R(0) | R(3);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    CR0(ctx, R(31));
    if (CR_BIT(ctx, 2)) {
        NV_R(30, 0);
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(D_8042A254);
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(31), 0) != 0) {
            BL(0x809277F0u, hle_fn_2_1BAFB0);
        }
    }
    R(4) = 0x80430000u;
    R(3) = R(30);
    gm_set_u32(D_8042A254, R(31));
}

/* 0x80927820: dScWMap_c::execute (vtable 0x8098E258 + 0x20) */
static void sw_execute(GM_CTX) {
    I2_FN(0x80927820u);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23940);
    BL(0x80927838u, hle_fn_801045A0);
    R(3) = 1;
}

/* 0x80927850: dScWMap_c::draw (vtable 0x8098E258 + 0x2C) */
static void sw_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80927860: the draw hook (0x8042A058) cleared (by use) */
static void sw_clearDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 0;
    R(3) = gm_u32(R(3) - 24744);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x80927880: dScWMap_c::doDelete (vtable 0x8098E258 + 0x14) */
static void sw_doDelete(GM_CTX) {
    I2_FN(0x80927880u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80430000u;
    NV_R(25, gm_u32(D_8042A038));
    NV_R(31, R(3));
    NV_R(28, SW_DATA_DCA8);
    BL(0x809278ACu, hle_fn_800FE110);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        R(11) = sp + 64;
        return;
    }
    BL(0x809278C0u, CleanUpEffectThings__Fv_80093520);
    R(3) = 1;
    BL(0x809278C8u, FreeEffects__Fi_800934D0);
    R(3) = 1;
    BL(0x809278D0u, FreeBreff__Fi_80093170);
    R(3) = 1;
    BL(0x809278D8u, FreeBreft__Fi_800931B0);
    BL(0x809278DCu, hle_fn_800FE1C0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x809278E8u, hle_fn_2_1BA620);
    R(3) = R(31);
    R(4) = 1;
    BL(0x809278F4u, hle_fn_2_1BA620);
    R(3) = R(25) + 4;
    R(4) = D_8042A240;
    BL(0x80927904u, hle_DVD_FreeFile__FPvPc);
    NV_R(26, R(28) + 408);
    NV_R(27, 0);
    for (;;) {
        R(4) = gm_u32(R(26) + 0);
        R(3) = R(25) + 4;
        BL(0x80927918u, hle_DVD_FreeFile__FPvPc);
        NV_R(27, R(27) + 1);
        NV_R(26, R(26) + 4);
        if (CMPU(R(27), 0x10u) >= 0) break;
        GM_LOOP();
    }
    NV_R(26, R(28) + 208);
    NV_R(27, 0);
    for (;;) {
        R(4) = gm_u32(R(26) + 0);
        R(3) = R(25) + 4;
        BL(0x8092793Cu, hle_DVD_FreeFile__FPvPc);
        NV_R(27, R(27) + 1);
        NV_R(26, R(26) + 4);
        if (CMPU(R(27), 0x7u) >= 0) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u32(sp + 8, R(0));
    R(3) = sp + 8;
    BL(0x8092795Cu, hle_fn_2_1B9270);
    NV_R(26, R(3));
    NV_R(27, 0);
    for (;;) {
        R(0) = gm_u32(sp + 8);
        if (CMPS(R(27), R(0)) >= 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(26) + 0);
        if (CMPS(R(4), 0) == 0) break;
        R(3) = R(25) + 4;
        BL(0x8092797Cu, hle_DVD_FreeFile__FPvPc);
        NV_R(26, R(26) + 4);
        NV_R(27, R(27) + 1);
    }
    R(3) = sp + 8;
    BL(0x80927998u, hle_fn_2_1B91A0);
    NV_R(26, R(3));
    NV_R(27, 0);
    for (;;) {
        R(0) = gm_u32(sp + 8);
        if (CMPS(R(27), R(0)) >= 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(26) + 0);
        if (CMPS(R(4), 0) == 0) break;
        R(3) = R(25) + 4;
        BL(0x809279B8u, hle_DVD_FreeFile__FPvPc);
        NV_R(26, R(26) + 4);
        NV_R(27, R(27) + 1);
    }
    NV_R(24, 0);
    NV_R(29, R(24));
    NV_R(30, 0);
    NV_R(27, D_803748A8);
    for (;;) {
        NV_R(26, R(31) + R(30));
        NV_R(23, 0);
        for (;;) {
            R(0) = gm_u32(R(27) + 0);
            if (CMPS(R(23), R(0)) >= 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(26) + 128);
            if (CMPS(R(3), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = 1;
                    R(12) = gm_u32(R(12) + 8);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80927A10u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                gm_set_u32(R(26) + 128, R(29));
            }
            NV_R(26, R(26) + 4);
            NV_R(23, R(23) + 1);
        }
        NV_R(24, R(24) + 1);
        NV_R(27, R(27) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(24), 9);
        NV_R(30, R(30) + 12);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(23, 0);
    for (;;) {
        R(3) = sp + 12;
        R(5) = R(28) + 1172;
        R(6) = R(23) + 1;
        R(4) = 6;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80927A58u, snprintf_802E16E8);
        R(3) = R(25) + 4;
        R(4) = sp + 12;
        BL(0x80927A64u, hle_DVD_FreeFile__FPvPc);
        NV_R(23, R(23) + 1);
        if (CMPS(R(23), 8) > 0) break;
        GM_LOOP();
    }
    R(4) = R(28) + 1180;
    R(3) = R(25) + 4;
    BL(0x80927A7Cu, hle_DVD_FreeFile__FPvPc);
    NV_R(28, R(28) + 1056);
    NV_R(23, 0);
    for (;;) {
        R(4) = gm_u32(R(28) + 0);
        R(3) = R(25) + 4;
        BL(0x80927A90u, hle_DVD_FreeFile__FPvPc);
        NV_R(23, R(23) + 1);
        NV_R(28, R(28) + 4);
        if (CMPU(R(23), 0x6u) >= 0) break;
        GM_LOOP();
    }
    BL(0x80927AA4u, hle_fn_80103090);
    BL(0x80927AA8u, hle_fn_80103F10);
    BL(0x80927AACu, CleanUpEffectThings__Fv_80093520);
    R(3) = 1;
    R(11) = sp + 64;
}

/* 0x80927AD0: the world's light (GetSceneLightInfo; its blight / blmap by the world's name) (by use) */
static void sw_loadLight2(GM_CTX) {
    I2_FN(0x80927AD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80430000u);
    NV_R(30, SW_DATA_DCA8);
    NV_R(29, R(4));
    R(5) = gm_u8(DSCWMAP_C_M_WORLDNO);
    if (CMPU(R(5), 0x8u) <= 0) {
        R(3) = sp + 72;
        R(4) = R(30) + 1240;
        R(5) = R(5) + 1;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80927B18u, sprintf_802E17DC);
        R(5) = gm_u8(R(31) - 23987);
        R(3) = sp + 8;
        R(4) = R(30) + 1264;
        R(5) = R(5) + 1;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80927B30u, sprintf_802E17DC);
    }
    R(4) = 0x80430000u;
    R(3) = R(29);
    NV_R(31, gm_u32(D_8042A038));
    BL(0x80927B40u, hle_GetSceneLightInfo);
    NV_R(29, R(3));
    R(4) = R(30) + 1280;
    R(3) = R(31) + 4;
    R(5) = sp + 72;
    BL(0x80927B54u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(29);
    BL(0x80927B60u, hle_LoadBlight);
    NV_R(29, gm_u32(R(29) + 20));
    R(4) = R(30) + 1280;
    R(3) = R(31) + 4;
    R(5) = sp + 8;
    BL(0x80927B74u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(29);
    BL(0x80927B80u, hle_LoadBlmap);
}

/* 0x80927BA0: the scene's light (GetSceneLightInfo; its blight / blmap from the arc) (by use) */
static void sw_loadLight(GM_CTX) {
    I2_FN(0x80927BA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(3) = 0x80430000u;
    NV_R(31, SW_DATA_DCA8);
    NV_R(25, R(4));
    NV_R(30, gm_u32(D_8042A038));
    R(3) = R(25);
    NV_R(29, R(31) + 1292);
    NV_R(28, R(31) + 1316);
    NV_R(27, R(31) + 1340);
    BL(0x80927BDCu, hle_GetSceneLightInfo);
    NV_R(26, R(3));
    R(5) = R(29);
    R(4) = R(31) + 1280;
    R(3) = R(30) + 4;
    BL(0x80927BF0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(26);
    BL(0x80927BFCu, hle_LoadBlight);
    NV_R(29, gm_u32(R(26) + 20));
    R(5) = R(28);
    R(4) = R(31) + 1280;
    R(3) = R(30) + 4;
    BL(0x80927C10u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(29);
    BL(0x80927C1Cu, hle_LoadBlmap);
    R(3) = R(25);
    BL(0x80927C24u, hle_VMBASEGetVirtualAddrFromPageInMRAM);
    NV_R(26, R(3));
    R(5) = R(27);
    R(4) = R(31) + 1280;
    R(3) = R(30) + 4;
    BL(0x80927C38u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(26);
    BL(0x80927C44u, hle_fn_2_1AC160);
    R(11) = sp + 48;
}

/* 0x80927C60: the 3D scene made (MakeScene), its light set up (by use) */
static void sw_makeScene(GM_CTX) {
    I2_FN(0x80927C60u);
    R(4) = 36;
    R(5) = 8;
    R(6) = 2;
    R(7) = 0;
    R(8) = 0;
    NV_R(31, 0x80430000u);
    NV_R(30, R(3));
    R(3) = gm_u32(D_8042AE10);
    BL(0x80927C98u, MakeScene_80007610);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80927CA4u, hle_fn_2_1BA540);
    R(3) = gm_u32(R(31) - 20976);
    R(4) = 36;
    R(5) = 8;
    R(6) = 2;
    R(7) = 1;
    R(8) = 1;
    BL(0x80927CC0u, MakeScene_80007610);
    R(3) = R(30);
    R(4) = 1;
    BL(0x80927CCCu, hle_fn_2_1BA540);
}

/* 0x80927CF0: the scene's light animation (GetAnmScn, BindAnmScn, AssignAnmScnToLightInfo) (by use) */
static void sw_loadLightAnim(GM_CTX) {
    I2_FN(0x80927CF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80430000u;
    NV_R(28, R(4));
    NV_R(30, gm_u32(D_8042A038));
    NV_R(27, R(3));
    NV_R(31, SW_DATA_DCA8);
    R(3) = R(28);
    BL(0x80927D24u, hle_GetSceneLightInfo);
    NV_R(29, R(3));
    R(5) = R(31) + 1360;
    R(4) = R(31) + 1280;
    R(3) = R(30) + 4;
    BL(0x80927D38u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 20, R(3));
    R(4) = R(31) + 1380;
    R(3) = sp + 20;
    BL(0x80927D48u, hle_GetAnmScn);
    gm_set_u32(sp + 16, R(3));
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 16;
    BL(0x80927D5Cu, hle_BindAnmScn);
    R(0) = gm_u32(sp + 16);
    R(4) = 0x80940000u;
    LFS(1, F_0_DFE0);
    R(3) = R(29);
    gm_set_u32(sp + 8, R(0));
    R(4) = sp + 8;
    R(5) = -1;
    R(6) = 3;
    BL(0x80927D80u, hle_AssignAnmScnToLightInfo);
    if (CMPS(R(28), 0) != 0) {
        if (CMPS(R(28), 1) == 0) {
            R(3) = R(27);
            R(4) = R(28);
            BL(0x80927DB0u, hle_fn_2_1BA3F0);
            R(11) = sp + 48;
            return;
        }
        R(11) = sp + 48;
        return;
    }
    R(3) = R(27);
    R(4) = R(28);
    BL(0x80927DA0u, hle_fn_2_1BA320);
    R(11) = sp + 48;
}

/* 0x80927DD0: the 3D scene freed (FreeScene) (by use) */
static void sw_freeScene(GM_CTX) {
    R(3) = R(4);
    hle__Z9FreeScenei(ctx, base); return;
}

/* 0x80927DE0: the viewport and scissor for the scene's camera (GXSetViewport, GXSetScissor) (by use) */
static void sw_setViewport(GM_CTX) {
    I2_FN(0x80927DE0u);
    gptr sp = gm_frame_sp;
    BL(0x80927DF4u, hle_fn_80164B30);
    gm_set_u32(sp + 16, R(3));
    R(3) = sp + 16;
    R(8) = sp + 12;
    R(9) = sp + 8;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80927E18u, hle_fn_80253E60);
    NV_R(31, 0x80430000u);
    R(3) = 0x43300000u;
    R(6) = gm_u32(VIDEO_P);
    R(5) = 0x80940000u;
    LFS(1, F_0_DFE0);
    R(4) = 0x80940000u;
    R(6) = gm_u32(R(6) + 0);
    gm_set_u32(sp + 24, R(3));
    FU(2) = FU(1);
    R(5) = ld16(base, (R(6) + 4));
    gm_set_u32(sp + 28, R(5));
    R(0) = ld16(base, (R(6) + 6));
    { uint32_t ea_ = (R(4) - 8216); FU(4) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 36, R(0));
    FS(3, F(0) - F(4));
    LFS(5, sp + 12);
    gm_set_u32(sp + 32, R(3));
    LFS(6, sp + 8);
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(4, F(0) - F(4));
    BL(0x80927E70u, hle_GXSetViewport);
    R(5) = gm_u32(R(31) - 23424);
    R(3) = 0;
    R(4) = 0;
    R(6) = gm_u32(R(5) + 0);
    R(5) = ld16(base, (R(6) + 4));
    R(6) = ld16(base, (R(6) + 6));
    BL(0x80927E8Cu, hle_GXSetScissor);
}

/* 0x80927EA0: returns 0 (by use) */
static void sw_noReturn(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 1;
    R(3) = gm_u32(R(3) - 24708);
    gm_set_u8(R(3) + 896, (uint8_t)R(0));
}

/* 0x80927EC0: not read further (by use): no calls */
static void sw_27ec0(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 0;
    R(3) = gm_u32(R(3) - 24708);
    gm_set_u8(R(3) + 896, (uint8_t)R(0));
}

/* 0x80927EE0: 0x8042A07C's + 896 (by use) */
static void sw_flag896(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24708);
    R(3) = gm_u8(R(3) + 896);
}

/* 0x80927EF0: not read further (by use): calls fn_2_1BAB20 */
static void sw_27ef0(GM_CTX) {
    I2_FN(0x80927EF0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(0) = gm_u8(D_8042A24F);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80370000u;
        R(0) = 0;
        R(4) = 0x80370000u;
        { uint32_t ea_ = R(3) + 18560; st32(base, ea_, R(0)); R(3) = ea_; }
        NV_R(31, 0);
        { uint32_t ea_ = R(4) + 18600; st32(base, ea_, R(0)); R(4) = ea_; }
        gm_set_u32(R(3) + 4, R(0));
        gm_set_u32(R(4) + 4, R(0));
        gm_set_u32(R(3) + 8, R(0));
        gm_set_u32(R(4) + 8, R(0));
        gm_set_u32(R(3) + 12, R(0));
        gm_set_u32(R(4) + 12, R(0));
        gm_set_u32(R(3) + 16, R(0));
        gm_set_u32(R(4) + 16, R(0));
        gm_set_u32(R(3) + 20, R(0));
        gm_set_u32(R(4) + 20, R(0));
        gm_set_u32(R(3) + 24, R(0));
        gm_set_u32(R(4) + 24, R(0));
        gm_set_u32(R(3) + 28, R(0));
        gm_set_u32(R(4) + 28, R(0));
        gm_set_u32(R(3) + 32, R(0));
        gm_set_u32(R(4) + 32, R(0));
        gm_set_u32(R(3) + 36, R(0));
        gm_set_u32(R(4) + 36, R(0));
        for (;;) {
            R(3) = R(30);
            R(4) = R(31);
            BL(0x80927F84u, hle_fn_2_1BAB20);
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 10) >= 0) break;
            GM_LOOP();
        }
    }
}

/* 0x80927FB0: not read further (by use): calls fn_800F9930, fn_2_1BAA00, _Z20SetSomeConditionShitiij, IsCourseType__9dScWMap_cFiiQ29 */
static void sw_27fb0(GM_CTX) {
    I2_FN(0x80927FB0u);
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    R(0) = gm_u8(D_8042A24F);
    if (CMPS(R(0), 0) == 0) {
        NV_R(31, 0);
        for (;;) {
            NV_R(30, 0);
            for (;;) {
                R(3) = R(30);
                BL(0x80927FECu, hle_fn_800F9930);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(29);
                    R(4) = R(31);
                    R(5) = R(30);
                    BL(0x80928004u, hle_fn_2_1BAA00);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(31);
                        R(4) = R(30);
                        R(5) = 1;
                        BL(0x8092801Cu, hle__Z20SetSomeConditionShitiij);
                    }
                }
                NV_R(30, R(30) + 1);
                if (CMPS(R(30), 42) >= 0) break;
                GM_LOOP();
            }
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 8) > 0) break;
            GM_LOOP();
        }
        NV_R(30, 0);
        for (;;) {
            NV_R(31, 0);
            for (;;) {
                R(3) = R(30);
                R(4) = R(31);
                R(5) = 1;
                BL(0x8092804Cu, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
                NV_R(31, R(31) + 1);
                if (CMPS(R(31), 42) >= 0) break;
                GM_LOOP();
            }
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 10) >= 0) break;
            GM_LOOP();
        }
        NV_R(30, 0);
        for (;;) {
            NV_R(31, 0);
            for (;;) {
                R(3) = R(29);
                R(4) = R(30);
                R(5) = R(31);
                R(6) = 0;
                BL(0x80928080u, hle_fn_2_1BA910);
                NV_R(31, R(31) + 1);
                if (CMPS(R(31), 42) >= 0) break;
                GM_LOOP();
            }
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 8) > 0) break;
            GM_LOOP();
        }
    }
}

/* 0x809280C0: not read further (by use): calls fn_800F9930, IsCourseType__9dScWMap_cFiiQ29, fn_800FD120, fn_8008EC90 */
static void sw_280c0(GM_CTX) {
    I2_FN(0x809280C0u);
    gptr sp = gm_frame_sp;
    R(3) = 0x80430000u;
    NV_R(31, R(5));
    NV_R(30, R(6));
    NV_R(29, R(4));
    R(0) = gm_u8(D_8042A24F);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x809280FCu, hle_fn_800F9930);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(29);
            R(4) = R(31);
            R(5) = 2;
            BL(0x80928114u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(29);
                R(4) = R(31);
                R(5) = sp + 9;
                R(6) = sp + 8;
                BL(0x80928134u, hle_fn_800FD120);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(31, 0x80370000u);
                    R(3) = gm_u8(sp + 9);
                    R(4) = gm_u8(sp + 8);
                    R(5) = R(31) + 15740;
                    BL(0x80928150u, hle_fn_8008EC90);
                    if (CMPS(R(30), 0) != 0) {
                        R(3) = 0x80430000u;
                        R(3) = gm_u32(R(3) - 24520);
                        R(4) = SW_DATA_E218;
                        R(5) = R(31) + 15740;
                        R(6) = 0;
                        BL(0x80928174u, hle_QueueArcLoad);
                    } else {
                        R(3) = 0x80430000u;
                        R(4) = R(31) + 15740;
                        R(3) = gm_u32(R(3) - 24520);
                        R(3) = R(3) + 4;
                        BL(0x8092818Cu, hle_DVD_FreeFile__FPvPc);
                    }
                }
            }
        }
    }
}

/* 0x809281B0: not read further (by use): calls fn_800FD120, fn_800F9930, IsCourseType__9dScWMap_cFiiQ29, fn_8008EC90 */
static void sw_281b0(GM_CTX) {
    I2_FN(0x809281B0u);
    gptr sp = gm_frame_sp;
    R(6) = sp + 8;
    NV_R(31, R(5));
    R(5) = sp + 9;
    NV_R(30, R(4));
    R(3) = R(30);
    R(4) = R(31);
    BL(0x809281E0u, hle_fn_800FD120);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31);
    BL(0x809281F8u, hle_fn_800F9930);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 2;
        BL(0x80928210u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u8(sp + 9);
            R(4) = gm_u8(sp + 8);
            R(5) = DSCSTAGE_C_MCDARCNAME;
            BL(0x80928234u, hle_fn_8008EC90);
            NV_R(31, 0x80430000u);
            R(3) = gm_u32(CD_P);
            BL(0x80928240u, hle_fn_8008EC40);
            R(5) = gm_u32(R(31) - 24936);
            R(3) = 0;
            R(6) = 0;
            for (;;) {
                R(0) = gm_u32(R(5) + 44);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = R(5);
                } else {
                    R(4) = 0;
                }
                if (CMPS(R(4), 0) != 0) {
                    R(0) = gm_u32(R(4) + 152);
                    if (CMPS(R(0), 0) != 0) {
                        R(4) = gm_u32(R(4) + 40);
                        ctx->ctr = R(0);
                        if (CR_BIT(ctx, 1)) {
                            for (;;) {
                                R(0) = ld16(base, (R(4) + 0));
                                if (CMPS(R(0), 422) == 0) {
                                    R(3) = 1;
                                }
                                R(4) = R(4) + 4;
                                ctx->ctr--;
                                if (!(ctx->ctr != 0)) break;
                                GM_LOOP();
                            }
                        }
                    }
                }
                R(6) = R(6) + 1;
                R(5) = R(5) + 944;
                if (CMPS(R(6), 4) >= 0) break;
                GM_LOOP();
            }
            return;
        }
    }
    R(3) = 0;
}

/* 0x809282D0: not read further (by use): calls snprintf_802E16E8, fn_800DF440, DVD_GetFile__FPvPCcPCcPUi, strncpy_802E19F8; fields + 0 */
static void sw_282d0(GM_CTX) {
    I2_FN(0x809282D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(21, R(4));
    R(4) = 0x80430000u;
    NV_R(20, R(3));
    NV_R(28, SW_DATA_DCA8);
    R(6) = R(21) + 1;
    NV_R(27, gm_u32(D_8042A038));
    R(7) = R(6);
    R(3) = sp + 24;
    R(5) = R(28) + 1400;
    R(4) = 32;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80928318u, snprintf_802E16E8);
    R(4) = R(28) + 1420;
    R(3) = R(27) + 4;
    R(5) = sp + 24;
    R(6) = sp + 8;
    BL(0x8092832Cu, hle_fn_800DF440);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(26, R(3));
    if (CR_BIT(ctx, 2)) {
        R(6) = R(21) + 1;
        R(3) = sp + 24;
        R(7) = R(6);
        R(5) = R(28) + 1432;
        R(4) = 32;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80928354u, snprintf_802E16E8);
        R(4) = R(28) + 1420;
        R(3) = R(27) + 4;
        R(5) = sp + 24;
        R(6) = sp + 8;
        BL(0x80928368u, hle_DVD_GetFile__FPvPCcPCcPUi);
        NV_R(26, R(3));
    }
    if (CMPS(R(26), 0) != 0) {
        NV_R(29, rotl32(R(21), 2) & 0xFFFFFFFCu);
        NV_R(30, D_803748A8);
        NV_R(25, 0);
        NV_R(23, 0);
        NV_R(31, 0);
        for (;;) {
            if (CMPS(R(26), 0) == 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(30) + R(29));
            NV_R(22, 0);
            NV_R(24, 0);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + R(29), R(0));
            for (;;) {
                if (CMPS(R(22), 0) != 0) break;
                GM_LOOP();
                R(4) = gm_u32(sp + 8);
                R(3) = R(26) + R(24);
                int skip_11 = 0;
                for (;;) {
                    if (CMPU(R(24), R(4)) >= 0) {
                        NV_R(22, 1);
                        skip_11 = 1;
                        break;
                    }
                    if (skip_11) break;
                    R(0) = gm_u8(R(3) + 0);
                    if (CMPS(R(0), 44) == 0) {
                        NV_R(24, R(24) + 1);
                        skip_11 = 1;
                        break;
                    }
                    if (skip_11) break;
                    NV_R(24, R(24) + 1);
                    R(3) = R(3) + 1;
                    GM_LOOP(); continue;
                    break;
                }
                if (CMPS(R(22), 0) != 0) break;
                R(3) = sp + 12;
                R(4) = R(26) + R(24);
                R(5) = 4;
                BL(0x809283F8u, strncpy_802E19F8);
                gm_set_u8(sp + 16, (uint8_t)R(31));
                R(3) = sp + 12;
                BL(0x80928404u, hle_fn_800F9970);
                if (CMPS(R(3), 3) == 0) {
                    NV_R(25, R(25) + 1);
                }
                R(0) = gm_u8(sp + 12);
                if (CMPS(R(0), 87) == 0) {
                    R(0) = gm_u8(sp + 14);
                    if (CMPS(R(0), 87) == 0) {
                        R(3) = R(21);
                        R(4) = 35;
                        R(5) = 64;
                        BL(0x80928438u, hle__Z20SetSomeConditionShitiij);
                    }
                }
                R(3) = R(20);
                R(4) = sp + 12;
                BL(0x80928444u, hle_fn_2_1BAD70);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 42);
                R(4) = R(3);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(21);
                    R(5) = 2;
                    BL(0x8092845Cu, hle__Z20SetSomeConditionShitiij);
                }
                R(4) = gm_u32(sp + 8);
                R(3) = R(26) + R(24);
                for (;;) {
                    R(0) = gm_u8(R(3) + 0);
                    if (CMPS(R(0), 10) == 0) break;
                    GM_LOOP();
                    NV_R(24, R(24) + 1);
                    R(3) = R(3) + 1;
                    if (CMPU(R(24), R(4)) >= 0) {
                        NV_R(22, 1);
                    }
                }
                NV_R(24, R(24) + 1);
            }
            NV_R(23, R(23) + 1);
            R(3) = sp + 24;
            BL(0x809284A0u, strlen_802DC69C);
            if (CMPS(R(3), 14) == 0) break;
            R(6) = R(21) + 1;
            R(3) = sp + 24;
            R(7) = R(6);
            R(5) = R(28) + 1432;
            R(4) = 32;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x809284C4u, snprintf_802E16E8);
            R(5) = gm_u8(sp + 34);
            R(0) = (int8_t)R(23);
            R(4) = R(28) + 1420;
            R(3) = R(27) + 4;
            R(0) = R(5) + R(0);
            gm_set_u8(sp + 34, (uint8_t)R(0));
            R(5) = sp + 24;
            R(6) = sp + 8;
            BL(0x809284E8u, hle_DVD_GetFile__FPvPCcPCcPUi);
            NV_R(26, R(3));
        }
        R(3) = R(21);
        R(4) = R(25);
        BL(0x80928500u, hle_fn_80102730);
    }
    R(11) = sp + 112;
}

/* 0x80928520: not read further (by use): no calls */
static void sw_28520(GM_CTX) {
    R(0) = gm_u8(R(4) + 0);
    R(3) = 42;
    if (CMPS(R(0), 87) != 0) return;
    R(5) = gm_u8(R(4) + 2);
    R(0) = R(5) - 48;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x9u) <= 0) {
        R(0) = gm_u8(R(4) + 3);
        R(3) = (int8_t)R(0);
        R(3) = R(3) - 49;
        return;
    }
    R(0) = (int8_t)R(5);
    if (CMPS(R(0), 84) == 0) {
        R(3) = 21;
        return;
    }
    if (CMPS(R(0), 67) == 0) {
        R(3) = 23;
        return;
    }
    if (CMPS(R(0), 65) == 0) {
        R(3) = 37;
        return;
    }
    if (CMPS(R(0), 71) != 0) return;
    R(3) = 20;
}

/* 0x809285A0: the save's count for the current world (fn_800CE190, 0x8042A24D) (by use) */
static void sw_worldCount(GM_CTX) {
    I2_FN(0x809285A0u);
    R(3) = 0x80430000u;
    R(4) = -1;
    R(3) = gm_u32(R(3) - 24512);
    BL(0x809285BCu, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = 0x80430000u;
    R(4) = gm_u8(R(4) - 23987);
    BL(0x809285C8u, hle_fn_800CE190);
    R(4) = 0x80430000u;
    gm_set_u32(D_8042A250, R(3));
}

/* 0x809285E0: not read further (by use): calls __nw__FUl_802B9210, fn_800F35A0, fn_800F56B0, fn_800F9970 */
static void sw_285e0(GM_CTX) {
    I2_FN(0x809285E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(0) = gm_u8(D_8042A24F);
    NV_R(25, gm_u32(D_8042A234));
    if (CMPS(R(0), 0) == 0) {
        NV_R(27, D_803748A8);
        NV_R(24, 0);
        NV_R(30, D_8031BE20);
        NV_R(28, 0);
        NV_R(29, 0x10000u);
        NV_R(31, 0);
        for (;;) {
            NV_R(23, 0);
            for (;;) {
                R(0) = gm_u32(R(27) + 0);
                if (CMPS(R(23), R(0)) >= 0) break;
                GM_LOOP();
                NV_R(26, R(23) + R(28));
                R(3) = R(29) + 25880;
                BL(0x80928640u, __nw__FUl_802B9210);
                if (CMPS(R(3), 0) != 0) {
                    gm_set_u32(R(3) + 0, R(30));
                    gm_set_u32(R(3) + 12, R(31));
                    gm_set_u32(R(3) + 16, R(31));
                    gm_set_u32(R(3) + 20, R(31));
                }
                R(0) = rotl32(R(26), 2) & 0xFFFFFFFCu;
                R(4) = R(24);
                NV_R(26, R(25) + R(0));
                R(5) = R(23);
                gm_set_u32(R(26) + 128, R(3));
                BL(0x80928670u, hle_fn_800F35A0);
                NV_R(26, gm_u32(R(26) + 128));
                NV_R(22, 0);
                for (;;) {
                    R(0) = gm_u32(R(26) + 12);
                    if (CMPS(R(22), R(0)) >= 0) break;
                    GM_LOOP();
                    R(3) = R(26);
                    R(4) = R(22);
                    BL(0x80928688u, hle_fn_800F56B0);
                    BL(0x8092868Cu, hle_fn_800F9970);
                    if (CMPS(R(3), 3) == 0) {
                        R(3) = R(26);
                        R(4) = R(22);
                        BL(0x809286A0u, hle_fn_800F56B0);
                        BL(0x809286A4u, hle_GetCourseNoFromPointName__6dWmLibFPCc);
                        NV_R(21, R(3));
                        R(3) = R(26);
                        R(5) = R(22);
                        R(4) = 1;
                        BL(0x809286B8u, hle_fn_800F5770);
                        if (CMPS(R(3), 0) > 0) {
                            R(3) = R(24);
                            R(4) = R(21);
                            R(5) = 16;
                            BL(0x809286D0u, hle__Z20SetSomeConditionShitiij);
                        }
                        R(3) = R(26);
                        R(5) = R(22);
                        R(4) = 0;
                        BL(0x809286E0u, hle_fn_800F5770);
                        if (CMPS(R(3), 0) > 0) {
                            R(3) = R(24);
                            R(4) = R(21);
                            R(5) = 32;
                            BL(0x809286F8u, hle__Z20SetSomeConditionShitiij);
                        }
                    }
                    NV_R(22, R(22) + 1);
                }
                NV_R(23, R(23) + 1);
            }
            NV_R(24, R(24) + 1);
            NV_R(27, R(27) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(24), 9);
            NV_R(28, R(28) + 3);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 64;
}

/* 0x80928750: returns 0 (by use) */
static void sw_zero(GM_CTX) {
    R(3) = 0;
}

/* 0x80928760: (empty; no StateID or vtable here refers to it) (by use) */
static void sw_noop_28760(GM_CTX) {
    return;
}

/* 0x80928770: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void sw_sinit(GM_CTX) {
    I2_FN(0x80928770u);
    gptr sp = gm_frame_sp;
    R(5) = SW_RO_DFE0;
    R(3) = 0x80430000u;
    LFS(2, R(5) + 16);
    R(6) = SW_DATA_DCF8;
    LFS(1, R(5) + 20);
    LFS(0, R(5) + 24);
    R(0) = gm_u32(OBJ_INIT_12);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_SW_DESTROYFORCELIST;
    R(5) = SW_BSS_1FF8;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x809287D4u, __register_global_object_8076D820);
    R(4) = 0x80430000u;
    R(3) = 0x809A0000u;
    R(0) = gm_u32(OBJ_INIT_G);
    gm_set_u32(SW_BSS_2004, R(0));
}

/* 0x80928800: the unit's static dWmLib::ForceInCourseList_t array (36 bytes each) destroyed with gm_coin_course.c's unit's destructor (__destroy_arr; the static init registers it) (by use) */
static void sw_destroyForceList(GM_CTX) {
    R(3) = SW_DATA_DCF8;
    R(5) = 36;
    R(4) = FORCE_LIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x80928820: the profile's build (WORLD_SELECT): new dWorldSelect_c */
static void ws_build(GM_CTX) {
    I2_FN(0x80928820u);
    R(3) = 700;
    BL(0x80928834u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80928840u, hle_fn_2_1BB0A0);
    }
}

/* 0x80928850: dWorldSelect_c::dWorldSelect_c (by use: the build's constructor, the vtable 0x8098E3E8) */
static void ws_ctor(GM_CTX) {
    I2_FN(0x80928850u);
    NV_R(30, R(3));
    BL(0x8092886Cu, hle___ct__7dBase_cFv);
    R(3) = R(30) + WS_LAYOUT;
    R(4) = WS_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80928880u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = WS_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = WS_STATE_FCT_VT;
    R(7) = WS_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + WS_STATE, R(3));
    R(5) = R(30) + 532;
    R(4) = R(30) + 528;
    R(3) = R(30) + WS_STATE_MGR;
    gm_set_u32(R(30) + 528, R(9));
    R(6) = WS_SID_ONSTAGEWAIT;
    gm_set_u32(R(30) + 532, R(8));
    gm_set_u32(R(30) + 536, R(7));
    gm_set_u32(R(30) + 540, R(30));
    gm_set_u32(R(30) + 544, R(31));
    BL(0x809288D4u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 690, (uint8_t)R(31));
    R(3) = WS_VTABLE2;
    gm_set_u32(R(30) + WS_STATE, R(3));
    R(3) = R(30);
}

/* 0x80928900: sFState_c<dWorldSelect_c>'s destructor (this, flags; vtable 0x8098E4B0) (by use) */
static void ws_state_dtor(GM_CTX) {
    I2_FN(0x80928900u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80928928u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80928940: sFStateFct_c<dWorldSelect_c>'s destructor (this, flags; vtable 0x8098E498) (by use) */
static void ws_stateFct_dtor(GM_CTX) {
    I2_FN(0x80928940u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80928968u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80928980: dStateMgr_c<dWorldSelect_c>'s destructor (this, flags; vtable 0x8098E468) (by use) */
static void ws_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80928980u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x809289B4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809289C4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x809289E0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void ws_sw_dtor(GM_CTX) {
    I2_FN(0x809289E0u);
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
            BL(0x80928A18u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80928A28u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80928A50: dWorldSelect_c::dtor (vtable 0x8098E3E8 + 0x48) */
static void ws_dtor(GM_CTX) {
    I2_FN(0x80928A50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x20Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80928A90u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + WS_LAYOUT;
    R(4) = -1;
    BL(0x80928A9Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80928AA8u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80928AB8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80928AE0: dWorldSelect_c::create (vtable 0x8098E3E8 + 0x8) */
static void ws_create(GM_CTX) {
    I2_FN(0x80928AE0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 690);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x80928B0Cu, hle_fn_2_1BB3F0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = 16;
    gm_set_u8(R(31) + 128, (uint8_t)R(0));
    R(7) = gm_u32(R(31) + 624);
    R(5) = 0;
    R(4) = 1;
    R(0) = 8;
    R(6) = gm_u8(R(7) + 187);
    R(3) = 1;
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    gm_set_u8(R(31) + 681, (uint8_t)R(5));
    gm_set_u8(R(31) + 682, (uint8_t)R(5));
    gm_set_u8(R(31) + 683, (uint8_t)R(5));
    gm_set_u8(R(31) + 684, (uint8_t)R(5));
    gm_set_u8(R(31) + 685, (uint8_t)R(5));
    gm_set_u8(R(31) + 686, (uint8_t)R(5));
    gm_set_u8(R(31) + 687, (uint8_t)R(5));
    gm_set_u8(R(31) + 688, (uint8_t)R(5));
    gm_set_u8(R(31) + 689, (uint8_t)R(5));
    gm_set_u8(R(31) + 680, (uint8_t)R(4));
    gm_set_u32(R(31) + 636, R(5));
    gm_set_u8(R(31) + 690, (uint8_t)R(4));
    gm_set_u32(R(31) + 660, R(0));
    gm_set_u8(R(31) + 695, (uint8_t)R(5));
    gm_set_u8(R(31) + 696, (uint8_t)R(5));
    gm_set_u32(R(31) + 672, R(5));
}

/* 0x80928BA0: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void ws_initLayout(GM_CTX) {
    I2_FN(0x80928BA0u);
    R(5) = 0;
    NV_R(31, WS_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 244;
    R(3) = R(3) + WS_LAYOUT;
    BL(0x80928BD0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 124);
        R(3) = R(30) + WS_LAYOUT;
        R(4) = R(31) + 280;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80928BFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + WS_LAYOUT;
        R(4) = R(31) + 184;
        R(5) = 2;
        BL(0x80928C0Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + WS_LAYOUT;
        R(4) = R(31) + 208;
        R(6) = 2;
        R(5) = WS_RO_E080;
        BL(0x80928C24u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + WS_LAYOUT;
        BL(0x80928C2Cu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 624, R(3));
        R(3) = R(30) + WS_LAYOUT;
        R(4) = R(31) + 228;
        R(5) = R(30) + 628;
        R(6) = 1;
        BL(0x80928C44u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(30) + WS_LAYOUT;
        R(4) = R(31) + 240;
        R(5) = R(30) + 632;
        R(6) = 1;
        BL(0x80928C58u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = 1;
    }
}

/* 0x80928C80: dWorldSelect_c::preExecute (vtable 0x8098E3E8 + 0x24) */
static void ws_preExecute(GM_CTX) {
    I2_FN(0x80928C80u);
    BL(0x80928C90u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = -1;
        BL(0x80928CA8u, isGameStop__8dGameComFUl_800B3B50);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80928CC0: dWorldSelect_c::execute (vtable 0x8098E3E8 + 0x20) */
static void ws_execute(GM_CTX) {
    I2_FN(0x80928CC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 691);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80928CF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + WS_LAYOUT;
        BL(0x80928CF8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 124);
        R(3) = R(31) + WS_LAYOUT;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80928D0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80928D14u, hle_fn_2_1BB920);
        R(3) = R(31);
        BL(0x80928D1Cu, hle_fn_2_1BB5F0);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80928D40: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098E3E8 + 0x60) */
static void ws_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80928D50: dWorldSelect_c::draw (vtable 0x8098E3E8 + 0x2C) */
static void ws_draw(GM_CTX) {
    I2_FN(0x80928D50u);
    R(0) = gm_u8(R(3) + 690);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 691);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 116;
            BL(0x80928D7Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80928D90: dWorldSelect_c::doDelete (vtable 0x8098E3E8 + 0x14) */
static void ws_doDelete(GM_CTX) {
    R(3) = R(3) + WS_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80928DA0: not read further (by use): no calls; fields + 184, + 520, + 620, + 628, + 632, + 695 */
static void ws_28da0(GM_CTX) {
    GM_FN(0x80928DA0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    NV_R(28, gm_u32(R(3) + 628));
    NV_R(29, gm_u32(R(3) + 620));
    NV_R(30, gm_u32(R(3) + 632));
    R(0) = gm_u32(R(28) + 132);
    gm_set_u32(sp + 40, R(0));
    NV_R(31, gm_u32(R(28) + 136));
    R(12) = gm_u32(R(28) + 140);
    R(11) = gm_u32(R(28) + 144);
    R(10) = gm_u32(R(28) + 148);
    R(0) = gm_u32(R(28) + 152);
    R(9) = gm_u32(R(28) + 156);
    R(8) = gm_u32(R(28) + 160);
    R(7) = gm_u32(R(28) + 164);
    R(6) = gm_u32(R(28) + 168);
    R(5) = gm_u32(R(28) + 172);
    R(4) = gm_u32(R(28) + 176);
    gm_set_u32(sp + 60, R(0));
    LFS(1, sp + 40);
    LFS(0, sp + 60);
    NV_R(29, gm_u32(R(29) + 520));
    NV_R(30, gm_u8(R(30) + 184));
    gm_set_u32(sp + 44, R(31));
    STFS(R(29) + 68, 1);
    STFS(R(29) + 72, 0);
    R(0) = gm_u8(R(3) + 695);
    gm_set_u32(sp + 48, R(12));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 64, R(9));
    gm_set_u32(sp + 68, R(8));
    gm_set_u32(sp + 72, R(7));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(5));
    gm_set_u32(sp + 84, R(4));
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, 0);
    }
    R(4) = gm_u32(R(3) + 620);
    R(4) = gm_u32(R(4) + 544);
    gm_set_u8(R(4) + 184, (uint8_t)R(30));
    R(7) = gm_u32(R(3) + 620);
    R(0) = gm_u32(R(28) + 48);
    R(6) = gm_u32(R(7) + 548);
    gm_set_u32(sp + 32, R(0));
    R(0) = gm_u32(R(6) + 44);
    gm_set_u32(sp + 16, R(0));
    R(5) = gm_u32(R(28) + 44);
    R(4) = gm_u32(R(28) + 52);
    R(3) = gm_u32(R(6) + 48);
    R(0) = gm_u32(R(6) + 52);
    LFS(2, R(7) + 564);
    LFS(1, sp + 32);
    LFS(0, sp + 16);
    STFS(R(6) + 44, 0);
    FS(1, F(1) + F(2));
    gm_set_u32(sp + 24, R(0));
    gm_set_u32(sp + 20, R(3));
    LFS(0, sp + 24);
    STFS(R(6) + 48, 1);
    STFS(R(6) + 52, 0);
    NV_R(31, gm_u32(sp + 108));
    NV_R(30, gm_u32(sp + 104));
    NV_R(29, gm_u32(sp + 100));
    gm_set_u32(sp + 28, R(5));
    NV_R(28, gm_u32(sp + 96));
    gm_set_u32(sp + 36, R(4));
    STFS(sp + 20, 1);
}

/* 0x80928ED0: not read further (by use): no calls; fields + 660 */
static void ws_28ed0(GM_CTX) {
    R(0) = gm_u32(R(3) + 660);
    if (CMPS(R(4), R(0)) >= 0) {
        R(3) = 0;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(3) = 7;
    if ((CR_BIT(ctx, 0))) return;
    R(3) = R(4);
}

/* 0x80928F00: not read further (by use): no calls; fields + 584, + 588, + 708 */
static void ws_28f00(GM_CTX) {
    GM_FN(0x80928F00u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x43300000u;
    R(5) = 0x80940000u;
    R(6) = gm_u32(R(3) + 584);
    R(3) = gm_u32(R(3) + 588);
    R(6) = (int16_t)ld16(base, (R(6) + 708));
    R(0) = (int16_t)ld16(base, (R(3) + 708));
    R(3) = R(6) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(3));
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = (R(5) - 8056); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(4));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(0));
    FS(1, F(0) - F(2));
    gm_set_u32(sp + 16, R(4));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(1, F(1) - F(0));
}

/* 0x80928F60: not read further (by use): calls fn_2_1BB720_80928ED0, fn_2_1BB750_80928F00; fields + 636, + 644, + 676, + 678, + 680 */
static void ws_28f60(GM_CTX) {
    I2_FN(0x80928F60u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(0) = R(4) - 1;
    NV_R(31, R(3));
    NV_R(30, R(5));
    gm_set_u8(R(3) + 692, (uint8_t)R(5));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) + 1;
    }
    R(4) = R(0);
    R(3) = R(31);
    BL(0x80928F9Cu, hle_fn_2_1BB720);
    R(0) = 0;
    gm_set_u32(R(31) + 644, R(0));
    R(5) = R(3);
    for (;;) {
        R(3) = R(31) + R(5);
        R(0) = gm_u8(R(3) + 680);
        if (CMPS(R(0), 0) != 0) break;
        GM_LOOP();
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        R(4) = R(5) - 1;
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(5) + 1;
        }
        R(3) = R(31);
        BL(0x80928FC4u, hle_fn_2_1BB720);
        R(4) = gm_u32(R(31) + 644);
        R(5) = R(3);
        R(0) = R(4) + 1;
        gm_set_u32(R(31) + 644, R(0));
    }
    R(0) = gm_u32(R(31) + 636);
    if (CMPS(R(5), R(0)) != 0) {
        R(4) = gm_u32(R(31) + 644);
        R(3) = R(31);
        gm_set_u32(R(31) + 640, R(5));
        R(0) = R(4) + 1;
        gm_set_u32(R(31) + 644, R(0));
        BL(0x80929008u, hle_fn_2_1BB750);
        FU(0) = fctiw_bits(F(1), 1);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 12);
        st16(base, (R(31) + 676), R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = (int16_t)R(0);
            R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
            R(0) = R(3) - R(0);
            st16(base, (R(31) + 676), R(0));
        }
        R(3) = 0x66660000u;
        R(0) = (int16_t)ld16(base, (R(31) + 676));
        R(4) = R(3) + 26215;
        R(0) = (((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32);
        R(3) = 1;
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
        R(4) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(0) + R(4);
        st16(base, (R(31) + 678), R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x80929080: probably (this, w): the index of world w among the open ones (+ 660 ..) (by use) */
static void ws_worldIndex(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions, which
                                    leave r1 alone: gm_prologue.c has no entry size for it, so GM_FN(0x80929080) made
                                    none and the locals at sp + 8 .. landed in the caller's frame) */
    gptr sp = gm_frame_sp;
    FU(0) = fctiw_bits(F(1), 1);
    R(5) = R(3);
    R(6) = 0;
    for (;;) {
        R(0) = gm_u32(R(3) + 660);
        if (CMPS(R(6), R(0)) >= 0) break;
        GM_LOOP();
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(6) = R(6) + 1;
        R(4) = gm_u32(R(5) + 584);
        R(5) = R(5) + 4;
        R(0) = gm_u32(sp + 12);
        st16(base, (R(4) + 710), R(0));
    }
}

/* 0x809290D0: not read further (by use): calls CrapUpPositions__FP7Point3dPC7; fields + 616, + 628, + 660 */
static void ws_290d0(GM_CTX) {
    I2_FN(0x809290D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    R(4) = gm_u32(R(3) + 616);
    NV_R(28, gm_u32(R(3) + 628));
    NV_R(27, WS_RO_E010);
    R(0) = gm_u8(R(4) + 629);
    LFS(25, R(27) + 128);
    NV_R(29, gm_u32(R(28) + 132));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(30, gm_u32(R(28) + 136));
    NV_R(31, gm_u32(R(28) + 140));
    R(12) = gm_u32(R(28) + 144);
    R(11) = gm_u32(R(28) + 148);
    R(10) = gm_u32(R(28) + 152);
    R(9) = gm_u32(R(28) + 156);
    R(8) = gm_u32(R(28) + 160);
    R(7) = gm_u32(R(28) + 164);
    R(6) = gm_u32(R(28) + 168);
    R(5) = gm_u32(R(28) + 172);
    R(0) = gm_u32(R(28) + 176);
    LFS(0, R(27) + 132);
    R(4) = gm_u32(R(3) + 660);
    gm_set_u32(sp + 56, R(29));
    NV_R(29, R(4) + 1);
    gm_set_u32(sp + 60, R(30));
    gm_set_u32(sp + 64, R(31));
    gm_set_u32(sp + 68, R(12));
    gm_set_u32(sp + 72, R(11));
    gm_set_u32(sp + 76, R(10));
    gm_set_u32(sp + 80, R(9));
    gm_set_u32(sp + 84, R(8));
    gm_set_u32(sp + 88, R(7));
    gm_set_u32(sp + 92, R(6));
    gm_set_u32(sp + 96, R(5));
    gm_set_u32(sp + 100, R(0));
    STFS(sp + 32, 25);
    STFS(sp + 36, 0);
    STFS(sp + 40, 25);
    if (CR_BIT(ctx, 2)) {
        LFS(25, R(27) + 136);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    NV_R(30, 0);
    if (CR_BIT(ctx, 1)) {
        LFS(29, sp + 68);
        NV_R(28, R(3));
        LFS(30, sp + 84);
        LFS(31, R(27) + 128);
        LFS(28, sp + 40);
        LFS(27, sp + 36);
        LFS(26, sp + 32);
        for (;;) {
            if (CMPS(R(30), R(29)) >= 0) break;
            GM_LOOP();
            STFS(sp + 44, 29);
            R(3) = sp + 20;
            R(4) = sp + 44;
            STFS(sp + 48, 30);
            STFS(sp + 52, 31);
            BL(0x80929200u, CrapUpPositions__FP7Point3dPC7Point3d_800B32E0);
            LFS(2, sp + 20);
            NV_R(30, R(30) + 1);
            LFS(1, sp + 24);
            LFS(0, sp + 28);
            STFS(sp + 44, 2);
            STFS(sp + 48, 1);
            STFS(sp + 52, 0);
            R(3) = gm_u32(R(28) + 584);
            STFS(sp + 8, 26);
            STFS(R(3) + 172, 2);
            LFS(0, sp + 48);
            STFS(R(3) + 176, 0);
            LFS(0, sp + 52);
            STFS(R(3) + 180, 0);
            R(3) = gm_u32(R(28) + 584);
            STFS(sp + 12, 27);
            STFS(R(3) + 704, 25);
            R(3) = gm_u32(R(28) + 584);
            NV_R(28, R(28) + 4);
            STFS(sp + 16, 28);
            STFS(R(3) + 580, 26);
            STFS(R(3) + 584, 27);
            STFS(R(3) + 588, 28);
        }
    }
    R(11) = sp + 128;
}

/* 0x809292C0: not read further (by use): calls fn_2_166E00_808D45B0; fields + 584, + 660 */
static void ws_292c0(GM_CTX) {
    I2_FN(0x809292C0u);
    NV_R(31, R(3));
    NV_R(29, 0);
    NV_R(28, R(4));
    R(5) = gm_u32(R(3) + 660);
    NV_R(30, R(5) + 1);
    for (;;) {
        if (CMPS(R(29), R(30)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 584);
        gm_set_u8(R(3) + 629, (uint8_t)R(28));
        BL(0x80929300u, hle_fn_2_166E00);
        NV_R(31, R(31) + 4);
        NV_R(29, R(29) + 1);
    }
}

/* 0x80929330: not read further (by use): calls fn_2_1BB7B0_80928F60; fields + 524, + 636, + 656, + 692 */
static void ws_29330(GM_CTX) {
    I2_FN(0x80929330u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 656);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 656, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(4) = gm_u32(R(3) + 636);
        R(5) = gm_u8(R(3) + 692);
        BL(0x80929360u, hle_fn_2_1BB7B0);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + WS_STATE);
            R(3) = R(31) + WS_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = WS_SID_ISLANDMOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x80929384u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 1;
            gm_set_u8(R(31) + 693, (uint8_t)R(0));
        }
    }
}

/* 0x809293A0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098E3E8 + 0x68) */
static void ws_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809293B0: a player effect at the world's pane (+ 616; dEf::createPlayerEffect) (by use) */
static void ws_playerEffect(GM_CTX) {
    I2_FN(0x809293B0u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = WS_DATA_E3D8;
    R(6) = sp + 8;
    R(8) = 0;
    R(7) = gm_u32(R(3) + 616);
    R(3) = 0;
    LFS(0, R(7) + 180);
    LFS(1, R(7) + 176);
    LFS(2, R(7) + 172);
    R(7) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x809293F8u, hle_createPlayerEffect__3dEfFiPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80929410: dWorldSelect_c::initializeState_OnStageWait (its StateID's, sinit) */
static void ws_initializeState_OnStageWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 584);
    R(5) = 80;
    R(0) = 3;
    st16(base, (R(4) + 714), R(5));
    R(4) = gm_u32(R(3) + 584);
    gm_set_u32(R(4) + 720, R(0));
    R(4) = gm_u32(R(3) + 588);
    st16(base, (R(4) + 714), R(5));
    R(4) = gm_u32(R(3) + 588);
    gm_set_u32(R(4) + 720, R(0));
    R(4) = gm_u32(R(3) + 592);
    st16(base, (R(4) + 714), R(5));
    R(4) = gm_u32(R(3) + 592);
    gm_set_u32(R(4) + 720, R(0));
    R(4) = gm_u32(R(3) + 596);
    st16(base, (R(4) + 714), R(5));
    R(4) = gm_u32(R(3) + 596);
    gm_set_u32(R(4) + 720, R(0));
    R(4) = gm_u32(R(3) + 600);
    st16(base, (R(4) + 714), R(5));
    R(4) = gm_u32(R(3) + 600);
    gm_set_u32(R(4) + 720, R(0));
    R(4) = gm_u32(R(3) + 604);
    st16(base, (R(4) + 714), R(5));
    R(4) = gm_u32(R(3) + 604);
    gm_set_u32(R(4) + 720, R(0));
    R(4) = gm_u32(R(3) + 608);
    st16(base, (R(4) + 714), R(5));
    R(4) = gm_u32(R(3) + 608);
    gm_set_u32(R(4) + 720, R(0));
    R(4) = gm_u32(R(3) + 612);
    st16(base, (R(4) + 714), R(5));
    R(4) = gm_u32(R(3) + 612);
    gm_set_u32(R(4) + 720, R(0));
    R(4) = gm_u32(R(3) + 616);
    st16(base, (R(4) + 714), R(5));
    R(4) = gm_u32(R(3) + 616);
    gm_set_u32(R(4) + 720, R(0));
}

/* 0x809294B0: dWorldSelect_c::executeState_OnStageWait (its StateID's, sinit) */
static void ws_executeState_OnStageWait(GM_CTX) {
    I2_FN(0x809294B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    R(4) = -1;
    BL(0x809294D8u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(28, R(3));
    NV_R(27, 0);
    NV_R(30, 0);
    NV_R(29, 1);
    for (;;) {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = 1;
        BL(0x809294F8u, hle_fn_800CE350);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + R(27);
            gm_set_u8(R(3) + 680, (uint8_t)R(29));
        } else {
            R(3) = R(31) + R(27);
            gm_set_u8(R(3) + 680, (uint8_t)R(30));
        }
        NV_R(27, R(27) + 1);
        if (CMPS(R(27), 10) >= 0) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(31) + 624);
    R(3) = 0x80430000u;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(3) - 23384);
    BL(0x80929540u, fn_8019C9E0);
    R(3) = R(31);
    BL(0x80929548u, hle_fn_2_1BB750);
    NV_R(27, gm_u32(R(31) + 636));
    if (CMPS(R(27), 8) >= 0) {
        NV_R(27, 0);
    }
    R(3) = R(27) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    R(4) = 0x80940000u;
    { uint32_t ea_ = (R(4) - 8056); FU(2) = ld64(base, ea_); }
    R(3) = R(31);
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(1, F(1) * F(0));
    BL(0x80929584u, hle_fn_2_1BB8D0);
    R(3) = R(31);
    R(4) = 1;
    BL(0x80929590u, hle_fn_2_1BBB10);
    R(0) = gm_u8(R(31) + 695);
    R(5) = 0;
    gm_set_u32(R(31) + 664, R(5));
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(31) + 628);
        R(4) = 4;
        R(0) = 1;
        gm_set_u8(R(3) + 184, (uint8_t)R(5));
        R(3) = gm_u32(R(31) + 616);
        gm_set_u32(R(3) + 620, R(4));
        R(3) = gm_u32(R(31) + 616);
        gm_set_u8(R(3) + 629, (uint8_t)R(0));
        BL(0x809295C8u, hle_fn_2_166E00);
        R(4) = 0x80940000u;
        R(3) = gm_u32(R(31) + 616);
        LFS(0, F_500);
        STFS(R(3) + 676, 0);
    } else {
        R(3) = gm_u32(R(31) + 616);
        R(0) = gm_u8(R(31) + 688);
        gm_set_u8(R(3) + 629, (uint8_t)R(0));
        BL(0x809295ECu, hle_fn_2_166E00);
    }
    R(4) = gm_u32(R(31) + 660);
    R(0) = rotl32(R(27), 2) & 0xFFFFFFFCu;
    R(5) = R(31) + R(0);
    R(3) = 0x80940000u;
    { uint32_t a_ = R(4); R(0) = a_ + 0x1u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    R(5) = gm_u32(R(5) + 584);
    R(4) = R(31);
    LFS(0, R(3) - 8032);
    LFS(1, R(5) + 660);
    R(5) = 0;
    ctx->ctr = R(0);
    if (CR_BIT(ctx, 1)) {
        for (;;) {
            R(0) = gm_u32(R(31) + 636);
            cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
            int skip_12 = 0;
            if (!CR_BIT(ctx, 2)) {
                skip_12 = 1;
            }
            int skip_13 = 0;
            if (!skip_12) {
                R(0) = gm_u8(R(31) + 695);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = 3;
                    skip_13 = 1;
                }
                if (!skip_13) {
                    R(0) = 0;
                    skip_13 = 1;
                }
            }
            if (!skip_13) {
                R(3) = R(31) + R(5);
                R(3) = gm_u8(R(3) + 680);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(3) = rotl32(R(0), 1) & 0x1u;
                R(0) = R(3) + 2;
            }
            R(3) = gm_u32(R(4) + 584);
            R(5) = R(5) + 1;
            gm_set_u32(R(3) + 644, R(0));
            R(3) = gm_u32(R(4) + 584);
            STFS(R(3) + 664, 1);
            R(3) = gm_u32(R(4) + 584);
            R(4) = R(4) + 4;
            STFS(R(3) + 672, 0);
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(0) = gm_u8(R(31) + 695);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(31) + 616);
        R(0) = 0;
        gm_set_u32(R(3) + 644, R(0));
    }
    R(3) = 0x80940000u;
    R(4) = gm_u32(R(31) + 616);
    LFS(0, F_1_E0A0);
    R(3) = R(31) + WS_LAYOUT;
    STFS(R(4) + 672, 0);
    R(5) = gm_u32(R(31) + 636);
    R(4) = gm_u32(R(31) + 620);
    R(0) = R(5) + 1;
    gm_set_u32(R(4) + 560, R(0));
    BL(0x809296C4u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + WS_STATE);
    R(3) = R(31) + WS_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = WS_SID_OPENANIMEENDWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x809296E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 48;
}

/* 0x80929700: dWorldSelect_c::finalizeState_OnStageWait (its StateID's, sinit) */
static void ws_finalizeState_OnStageWait(GM_CTX) {
    R(4) = gm_u8(R(3) + 688);
    R(0) = 1;
    R(3) = gm_u32(R(3) + 620);
    gm_set_u8(R(3) + 554, (uint8_t)R(0));
    gm_set_u8(R(3) + 555, (uint8_t)R(4));
}

/* 0x80929720: dWorldSelect_c::initializeState_OpenAnimeEndWait (its StateID's, sinit) */
static void ws_initializeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x80929720u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 695);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 1;
        R(5) = 0;
        R(3) = R(3) + 116;
        BL(0x80929750u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(4) = 0;
        R(5) = 0;
        R(3) = R(3) + 116;
        BL(0x80929764u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = gm_u32(R(31) + 620);
        R(4) = 0;
        R(5) = 0;
        R(3) = R(3) + 112;
        BL(0x80929778u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = gm_u8(R(31) + 695);
    R(3) = 0;
    gm_set_u8(R(31) + 693, (uint8_t)R(3));
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(31) + 636);
        R(3) = 0x80940000u;
        LFS(0, F_1_6);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + R(0);
        R(3) = gm_u32(R(3) + 584);
        STFS(R(3) + 672, 0);
    }
    R(0) = gm_u32(R(31) + 636);
    if (CMPS(R(0), 8) != 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = 1;
        R(3) = R(31) + R(0);
        R(3) = gm_u32(R(3) + 584);
        gm_set_u8(R(3) + 631, (uint8_t)R(4));
    }
    R(0) = 0;
    gm_set_u32(R(31) + 672, R(0));
}

/* 0x809297F0: dWorldSelect_c::executeState_OpenAnimeEndWait (its StateID's, sinit) */
static void ws_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x809297F0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 695);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(3) + 672);
        R(0) = R(4) + 1;
        gm_set_u32(R(3) + 672, R(0));
        if (CMPS(R(0), 20) < 0) {
            return;
        }
        { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = WS_SID_SELECTEXPAND;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092983Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31) + WS_LAYOUT;
    R(4) = -1;
    BL(0x80929848u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + WS_STATE);
        R(3) = R(31) + WS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WS_SID_WORLD9ONSTAGESTARTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8092986Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80929880: dWorldSelect_c::finalizeState_OpenAnimeEndWait (its StateID's, sinit) */
static void ws_finalizeState_OpenAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80929890: dWorldSelect_c::initializeState_SelectExpand (its StateID's, sinit) */
static void ws_initializeState_SelectExpand(GM_CTX) {
    R(0) = gm_u32(R(3) + 636);
    R(4) = 0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 584);
    gm_set_u32(R(3) + 644, R(4));
}

/* 0x809298B0: dWorldSelect_c::executeState_SelectExpand (its StateID's, sinit) */
static void ws_executeState_SelectExpand(GM_CTX) {
    I2_FN(0x809298B0u);
    R(4) = 0x80940000u;
    R(5) = 0x80940000u;
    LFS(0, F_0_2);
    LFS(2, F_1_6);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 636);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 584);
    LFS(1, R(4) + 672);
    FS(31, F(1) + F(0));
    if (wm_fge(GM_PASS, 31, 2)) {
        { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
        FU(31) = FU(2);
        R(4) = WS_SID_SELECT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092991Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(31) + 636);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    R(3) = gm_u32(R(3) + 584);
    STFS(R(3) + 672, 31);
}

/* 0x80929950: dWorldSelect_c::finalizeState_SelectExpand (its StateID's, sinit) */
static void ws_finalizeState_SelectExpand(GM_CTX) {
    R(0) = gm_u32(R(3) + 636);
    R(4) = 1;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 584);
    gm_set_u32(R(3) + 620, R(4));
}

/* 0x80929970: dWorldSelect_c::initializeState_Select (its StateID's, sinit) */
static void ws_initializeState_Select(GM_CTX) {
    R(0) = gm_u32(R(3) + 636);
    if (CMPS(R(0), 8) == 0) return;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = 1;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 584);
    gm_set_u8(R(3) + 631, (uint8_t)R(4));
}

/* 0x809299A0: dWorldSelect_c::executeState_Select (its StateID's, sinit) */
static void ws_executeState_Select(GM_CTX) {
    I2_FN(0x809299A0u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(0) = 0;
    NV_R(31, WS_BSS_2010);
    NV_R(28, R(3));
    NV_R(30, gm_u32(GAMEKEY_P));
    R(4) = 2304;
    NV_R(29, gm_u32(R(3) + 636));
    gm_set_u8(R(3) + 694, (uint8_t)R(0));
    R(3) = gm_u32(MPAD_G_CURRENTCORE);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x809299F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        BL(0x80929A04u, hle_fn_2_1713D0);
        R(3) = R(3) & 0xFFu;
        R(0) = R(29) & 0xFFu;
        if (CMPU(R(0), R(3)) != 0) {
            R(12) = gm_u32(R(28) + WS_STATE);
            R(3) = R(28) + WS_STATE;
            R(4) = R(31) + 528;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80929A2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 0x80430000u;
            R(4) = 1631;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x80929A40u, hle_startSystemSe__11SndAudioMgrFUiUl);
            return;
        }
        R(3) = 0x80430000u;
        R(4) = 122;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x80929A58u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(12) = gm_u32(R(28) + WS_STATE);
        R(3) = R(28) + WS_STATE;
        R(4) = R(31) + 464;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80929A70u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0;
    BL(0x80929A7Cu, _Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei_800B53A0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(4) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(3) = R(30) + R(0);
        R(3) = gm_u32(R(3) + 4);
        R(3) = gm_u32(R(3) + 28);
        R(0) = R(3) & 0x1000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(29), 8) == 0) {
                R(0) = R(3) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    return;
                }
                R(3) = gm_u32(R(28) + 664);
                R(0) = 1;
                gm_set_u32(R(28) + 640, R(3));
                R(3) = R(28) + WS_STATE;
                R(4) = R(31) + 272;
                gm_set_u8(R(28) + 694, (uint8_t)R(0));
                R(12) = gm_u32(R(28) + WS_STATE);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80929B0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
            R(0) = R(3) & 0x2u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(28) + 688);
                if (CMPS(R(0), 0) != 0) {
                    R(5) = 8;
                    R(0) = 1;
                    gm_set_u32(R(28) + 664, R(29));
                    R(3) = R(28) + WS_STATE;
                    R(4) = R(31) + 272;
                    gm_set_u32(R(28) + 640, R(5));
                    gm_set_u8(R(28) + 694, (uint8_t)R(0));
                    R(12) = gm_u32(R(28) + WS_STATE);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80929B50u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = R(30) + R(0);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 28);
            R(0) = R(0) & 0x8u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                R(4) = R(29);
                R(5) = 0;
                BL(0x80929B7Cu, hle_fn_2_1BB7B0);
                if (CMPS(R(3), 0) != 0) {
                    R(6) = gm_u32(R(28) + 644);
                    R(3) = R(28) + WS_STATE;
                    R(4) = R(31) + 272;
                    R(0) = R(6) ^ 0x1u;
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(5) = (v_ >> 1); }
                    R(0) = R(0) & R(6);
                    R(0) = R(5) - R(0);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    gm_set_u8(R(28) + 693, (uint8_t)R(0));
                    R(12) = gm_u32(R(28) + WS_STATE);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80929BB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
                NV_R(29, gm_u32(R(28) + 636));
            }
            R(3) = 0x80430000u;
            R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(30) + R(0);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 28);
            R(0) = R(0) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                R(4) = R(29);
                R(5) = 1;
                BL(0x80929BF0u, hle_fn_2_1BB7B0);
                if (CMPS(R(3), 0) != 0) {
                    R(6) = gm_u32(R(28) + 644);
                    R(3) = R(28) + WS_STATE;
                    R(4) = R(31) + 272;
                    R(0) = R(6) ^ 0x1u;
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(5) = (v_ >> 1); }
                    R(0) = R(0) & R(6);
                    R(0) = R(5) - R(0);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    gm_set_u8(R(28) + 693, (uint8_t)R(0));
                    R(12) = gm_u32(R(28) + WS_STATE);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80929C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
    }
    R(3) = 0x80430000u;
    R(4) = 122;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x80929AB8u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(12) = gm_u32(R(28) + WS_STATE);
    R(3) = R(28) + WS_STATE;
    R(4) = R(31) + 464;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80929AD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80929C50: dWorldSelect_c::finalizeState_Select (its StateID's, sinit) */
static void ws_finalizeState_Select(GM_CTX) {
    return;
}

/* 0x80929C60: dWorldSelect_c::initializeState_IsLandSizeDown (its StateID's, sinit) */
static void ws_initializeState_IsLandSizeDown(GM_CTX) {
    I2_FN(0x80929C60u);
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 120;
    BL(0x80929C88u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = gm_u32(R(31) + 584);
    R(0) = 0;
    gm_set_u8(R(3) + 631, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 588);
    gm_set_u8(R(3) + 631, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 592);
    gm_set_u8(R(3) + 631, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 596);
    gm_set_u8(R(3) + 631, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 600);
    gm_set_u8(R(3) + 631, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 604);
    gm_set_u8(R(3) + 631, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 608);
    gm_set_u8(R(3) + 631, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 612);
    gm_set_u8(R(3) + 631, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 616);
    gm_set_u8(R(3) + 631, (uint8_t)R(0));
}

/* 0x80929CF0: dWorldSelect_c::executeState_IsLandSizeDown (its StateID's, sinit) */
static void ws_executeState_IsLandSizeDown(GM_CTX) {
    I2_FN(0x80929CF0u);
    R(4) = 0x80940000u;
    R(5) = 0x80940000u;
    LFS(0, F_1_E0A0);
    LFS(1, F_0_2);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 636);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 584);
    LFS(2, R(4) + 672);
    FS(31, F(2) - F(1));
    if (wm_fle(GM_PASS, 31, 0)) {
        R(0) = gm_u8(R(3) + 694);
        FU(31) = FU(0);
        if (CMPS(R(0), 0) != 0) {
            STFS(R(4) + 672, 0);
            R(4) = WS_SID_SELECTEXPAND;
            R(6) = gm_u32(R(3) + 640);
            gm_set_u32(R(3) + 636, R(6));
            R(5) = gm_u32(R(3) + 620);
            R(0) = R(6) + 1;
            gm_set_u32(R(5) + 560, R(0));
            { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80929D80u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = WS_SID_ISLANDMOVE;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80929D9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(31) + 636);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    R(3) = gm_u32(R(3) + 584);
    STFS(R(3) + 672, 31);
}

/* 0x80929DD0: dWorldSelect_c::finalizeState_IsLandSizeDown (its StateID's, sinit) */
static void ws_finalizeState_IsLandSizeDown(GM_CTX) {
    R(9) = R(3);
    R(10) = 0;
    R(8) = 0;
    R(5) = 2;
    R(6) = 3;
    for (;;) {
        R(4) = gm_u32(R(3) + 660);
        R(0) = R(4) + 1;
        if (CMPS(R(10), R(0)) >= 0) break;
        GM_LOOP();
        R(7) = gm_u32(R(9) + 584);
        R(4) = R(3) + R(10);
        gm_set_u32(R(7) + 620, R(8));
        R(0) = gm_u8(R(4) + 680);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(R(9) + 584);
            gm_set_u32(R(4) + 644, R(6));
        } else {
            R(4) = gm_u32(R(9) + 584);
            gm_set_u32(R(4) + 644, R(5));
        }
        R(9) = R(9) + 4;
        R(10) = R(10) + 1;
    }
    R(4) = gm_u8(R(3) + 688);
    R(0) = 1;
    R(3) = gm_u32(R(3) + 620);
    gm_set_u8(R(3) + 554, (uint8_t)R(0));
    gm_set_u8(R(3) + 555, (uint8_t)R(4));
}

/* 0x80929E50: dWorldSelect_c::initializeState_IslandMove (its StateID's, sinit) */
static void ws_initializeState_IslandMove(GM_CTX) {
    R(0) = gm_u32(R(3) + 636);
    R(4) = 0;
    gm_set_u32(R(3) + 652, R(4));
    gm_set_u32(R(3) + 648, R(0));
}

/* 0x80929E70: dWorldSelect_c::executeState_IslandMove (its StateID's, sinit) */
static void ws_executeState_IslandMove(GM_CTX) {
    I2_FN(0x80929E70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 693);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 1632;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x80929EA4u, fn_801953A0);
    }
    R(4) = R(31);
    R(5) = 0;
    for (;;) {
        R(0) = gm_u32(R(31) + 660);
        if (CMPS(R(5), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(4) + 584);
        R(4) = R(4) + 4;
        R(0) = (int16_t)ld16(base, (R(31) + 678));
        R(5) = R(5) + 1;
        R(6) = (int16_t)ld16(base, (R(3) + 710));
        R(6) = R(6) + R(0);
        st16(base, (R(3) + 710), R(6));
    }
    R(3) = gm_u32(R(31) + 652);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 652, R(0));
    if (CMPS(R(0), 5) < 0) {
        return;
    }
    R(0) = (int16_t)ld16(base, (R(31) + 678));
    R(4) = 0;
    R(3) = gm_u32(R(31) + 644);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(R(31) + 652, R(4));
    R(0) = R(3) - 1;
    gm_set_u32(R(31) + 644, R(0));
    if (CR_BIT(ctx, 0)) {
        R(4) = gm_u32(R(31) + 648);
        R(3) = R(31);
        R(4) = R(4) + 1;
        gm_set_u32(R(31) + 648, R(4));
        BL(0x80929F20u, hle_fn_2_1BB720);
        R(0) = (int16_t)ld16(base, (R(31) + 676));
        gm_set_u32(R(31) + 648, R(3));
        R(0) = ((int32_t)R(0) * (int32_t)R(3));
        R(0) = (int16_t)R(0);
    } else {
        R(4) = gm_u32(R(31) + 648);
        R(3) = R(31);
        R(4) = R(4) - 1;
        gm_set_u32(R(31) + 648, R(4));
        BL(0x80929F48u, hle_fn_2_1BB720);
        R(0) = (int16_t)ld16(base, (R(31) + 676));
        gm_set_u32(R(31) + 648, R(3));
        R(0) = ((int32_t)R(0) * (int32_t)R(3));
        R(0) = (uint32_t)-(int32_t)R(0);
        R(0) = (int16_t)R(0);
    }
    R(3) = R(0) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(3));
    R(4) = 0x80940000u;
    { uint32_t ea_ = (R(4) - 8056); FU(1) = ld64(base, ea_); }
    R(3) = R(31);
    gm_set_u32(sp + 8, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80929F84u, hle_fn_2_1BB8D0);
    R(0) = gm_u32(R(31) + 644);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(0) = gm_u8(R(31) + 693);
    R(3) = gm_u32(R(31) + 640);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(R(31) + 636, R(3));
    int skip_14 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 692);
        R(4) = 0;
        gm_set_u8(R(31) + 693, (uint8_t)R(4));
        R(3) = 0x80430000u;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        gm_set_u32(R(31) + 656, R(4));
        R(4) = gm_u32(GAMEKEY_P);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(4) + R(0);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 20);
            R(0) = R(0) & 0x4u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                skip_14 = 1;
            }
            if (!skip_14) {
                R(3) = R(31);
                BL(0x80929FECu, hle_fn_2_1BBB80);
                return;
            }
        }
        if (!skip_14) {
            R(3) = 0x80430000u;
            R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(4) + R(0);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 20);
            R(0) = R(0) & 0x8u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x8092A018u, hle_fn_2_1BBB80);
                return;
            }
        }
    }
    R(0) = 4;
    gm_set_u32(R(31) + 656, R(0));
    R(3) = R(31) + WS_STATE;
    R(12) = gm_u32(R(31) + WS_STATE);
    R(4) = WS_SID_ISLANDAGAINMOVEWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8092A040u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8092A060: dWorldSelect_c::finalizeState_IslandMove (its StateID's, sinit) */
static void ws_finalizeState_IslandMove(GM_CTX) {
    R(4) = gm_u32(R(3) + 636);
    R(3) = gm_u32(R(3) + 620);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 560, R(0));
}

/* 0x8092A080: dWorldSelect_c::initializeState_IslandAgainMoveWait (its StateID's, sinit) */
static void ws_initializeState_IslandAgainMoveWait(GM_CTX) {
    return;
}

/* 0x8092A090: dWorldSelect_c::executeState_IslandAgainMoveWait (its StateID's, sinit) */
static void ws_executeState_IslandAgainMoveWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 692);
    R(4) = 0x80430000u;
    R(5) = gm_u32(GAMEKEY_P);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_15 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(5) + R(0);
        R(4) = gm_u32(R(4) + 4);
        R(0) = gm_u32(R(4) + 20);
        R(0) = R(0) & 0x4u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            skip_15 = 1;
        }
        if (!skip_15) {
            hle_fn_2_1BBB80(ctx, base); return;
        }
    }
    if (!skip_15) {
        R(4) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(5) + R(0);
        R(4) = gm_u32(R(4) + 4);
        R(0) = gm_u32(R(4) + 20);
        R(0) = R(0) & 0x8u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            hle_fn_2_1BBB80(ctx, base); return;
        }
    }
    { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = WS_SID_SELECTEXPAND;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092A110: dWorldSelect_c::finalizeState_IslandAgainMoveWait (its StateID's, sinit) */
static void ws_finalizeState_IslandAgainMoveWait(GM_CTX) {
    return;
}

/* 0x8092A120: dWorldSelect_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ws_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8092A120u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(SNDSCENEMGR_P);
    BL(0x8092A140u, somethingAboutSound__FPv_8019C9F0);
    R(3) = R(31) + WS_LAYOUT;
    R(4) = 1;
    R(5) = 0;
    BL(0x8092A150u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(R(31) + 620);
    R(4) = 1;
    R(5) = 0;
    R(3) = R(3) + 112;
    BL(0x8092A164u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x8092A180: dWorldSelect_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ws_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8092A180u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + WS_LAYOUT;
    BL(0x8092A1A0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(31) + 620);
        R(0) = 0;
        gm_set_u8(R(31) + 691, (uint8_t)R(0));
        R(3) = R(31);
        R(4) = 0;
        gm_set_u8(R(5) + 553, (uint8_t)R(0));
        R(5) = gm_u32(R(31) + 624);
        R(0) = gm_u8(R(5) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(5) + 187, (uint8_t)R(0));
        BL(0x8092A1D4u, hle_fn_2_1BBB10);
        R(12) = gm_u32(R(31) + WS_STATE);
        R(3) = R(31) + WS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WS_SID_ONSTAGEWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8092A1F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8092A210: dWorldSelect_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ws_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(6) = R(3);
    R(7) = 0;
    R(5) = 0;
    for (;;) {
        R(4) = gm_u32(R(3) + 660);
        R(0) = R(4) + 1;
        if (CMPS(R(7), R(0)) >= 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(6) + 584);
        R(6) = R(6) + 4;
        R(7) = R(7) + 1;
        gm_set_u32(R(4) + 620, R(5));
    }
    R(4) = gm_u32(R(3) + 584);
    R(0) = 0;
    gm_set_u8(R(4) + 631, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 588);
    gm_set_u8(R(4) + 631, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 592);
    gm_set_u8(R(4) + 631, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 596);
    gm_set_u8(R(4) + 631, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 600);
    gm_set_u8(R(4) + 631, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 604);
    gm_set_u8(R(4) + 631, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 608);
    gm_set_u8(R(4) + 631, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 612);
    gm_set_u8(R(4) + 631, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 616);
    gm_set_u8(R(4) + 631, (uint8_t)R(0));
}

/* 0x8092A290: dWorldSelect_c::initializeState_DecisionAnimeEndWait (its StateID's, sinit) */
static void ws_initializeState_DecisionAnimeEndWait(GM_CTX) {
    GM_FN(0x8092A290u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(8) = R(3);
    R(10) = 0;
    R(9) = gm_u32(R(3) + 636);
    R(7) = WS_RO_E010;
    R(5) = 2;
    R(6) = 3;
    for (;;) {
        R(4) = gm_u32(R(3) + 660);
        R(0) = R(4) + 1;
        if (CMPS(R(10), R(0)) >= 0) break;
        GM_LOOP();
        if (CMPS(R(10), R(9)) == 0) {
            R(4) = gm_u32(R(8) + 584);
            gm_set_u32(R(4) + 620, R(6));
        } else {
            R(4) = gm_u32(R(8) + 584);
            gm_set_u32(R(4) + 620, R(5));
        }
        R(8) = R(8) + 4;
        R(10) = R(10) + 1;
    }
    R(0) = gm_u32(R(3) + 636);
    R(4) = 60;
    gm_set_u32(R(3) + 668, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
    int skip_16 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_16 = 1;
    }
    int skip_17 = 0;
    if (!skip_16) {
        R(4) = gm_u32(R(3) + 616);
        R(0) = gm_u8(R(4) + 629);
        if (CMPS(R(0), 0) != 0) {
            LFS(2, R(7) + 156);
            R(0) = 25;
            skip_17 = 1;
        }
        if (!skip_17) {
            LFS(2, R(7) + 160);
            R(0) = 25;
            skip_17 = 1;
        }
    }
    if (!skip_17) {
        LFS(2, R(7) + 164);
        R(0) = 25;
    }
    R(4) = R(0) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 12, R(4));
    R(4) = rotl32(R(9), 2) & 0xFFFFFFFCu;
    { uint32_t ea_ = (R(7) + 120); FU(1) = ld64(base, ea_); }
    R(4) = R(3) + R(4);
    gm_set_u32(sp + 8, R(0));
    R(3) = gm_u32(R(4) + 584);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    STFS(R(3) + 688, 2);
    FS(0, F(0) - F(1));
    R(3) = gm_u32(R(4) + 584);
    FS(2, F(2) / F(0));
    STFS(R(3) + 680, 2);
}

/* 0x8092A370: dWorldSelect_c::executeState_DecisionAnimeEndWait (its StateID's, sinit) */
static void ws_executeState_DecisionAnimeEndWait(GM_CTX) {
    I2_FN(0x8092A370u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 668);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 668, R(0));
    } else {
        R(3) = 4;
        BL(0x8092A3A4u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
        R(0) = gm_u32(R(31) + 636);
        R(4) = 0;
        R(5) = 0;
        R(3) = R(0) & 0xFFu;
        BL(0x8092A3B8u, hle_setNextWorldScene__9dScWMap_cFUcUcUc);
        R(12) = gm_u32(R(31) + WS_STATE);
        R(3) = R(31) + WS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WS_SID_SCENECHANGEWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8092A3D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8092A3F0: dWorldSelect_c::finalizeState_DecisionAnimeEndWait (its StateID's, sinit) */
static void ws_finalizeState_DecisionAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8092A400: dWorldSelect_c::initializeState_SceneChangeWait (its StateID's, sinit) */
static void ws_initializeState_SceneChangeWait(GM_CTX) {
    return;
}

/* 0x8092A410: dWorldSelect_c::executeState_SceneChangeWait (its StateID's, sinit) */
static void ws_executeState_SceneChangeWait(GM_CTX) {
    return;
}

/* 0x8092A420: dWorldSelect_c::finalizeState_SceneChangeWait (its StateID's, sinit) */
static void ws_finalizeState_SceneChangeWait(GM_CTX) {
    return;
}

/* 0x8092A430: dWorldSelect_c::initializeState_World9OnStageStartWait (its StateID's, sinit) */
static void ws_initializeState_World9OnStageStartWait(GM_CTX) {
    R(0) = 30;
    gm_set_u32(R(3) + 656, R(0));
}

/* 0x8092A440: dWorldSelect_c::executeState_World9OnStageStartWait (its StateID's, sinit) */
static void ws_executeState_World9OnStageStartWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 696);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = gm_u32(R(3) + 656);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 656, R(0));
        return;
    }
    { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = WS_SID_WORLD9ONSTAGEANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092A47C: (empty; no StateID or vtable here refers to it) (by use) */
static void ws_noop_2a47c(GM_CTX) {
    return;
}

/* 0x8092A480: dWorldSelect_c::finalizeState_World9OnStageStartWait (its StateID's, sinit) */
static void ws_finalizeState_World9OnStageStartWait(GM_CTX) {
    return;
}

/* 0x8092A490: dWorldSelect_c::initializeState_World9OnStageAnimeEndWait (its StateID's, sinit) */
static void ws_initializeState_World9OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x8092A490u);
    R(4) = 0x80940000u;
    LFS(0, F_138);
    R(4) = 0x80940000u;
    NV_R(31, R(3));
    LFS(1, F_1_E0A0);
    R(5) = gm_u32(R(3) + 616);
    STFS(R(5) + 676, 0);
    R(3) = gm_u32(R(3) + 616);
    R(3) = R(3) + 388;
    BL(0x8092A4C8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = 0x80430000u;
    R(4) = 1634;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x8092A4DCu, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = R(31);
    BL(0x8092A4E4u, hle_fn_2_1BBC00);
}

/* 0x8092A500: dWorldSelect_c::executeState_World9OnStageAnimeEndWait (its StateID's, sinit) */
static void ws_executeState_World9OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x8092A500u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 616);
    R(3) = R(4) + 388;
    BL(0x8092A520u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + WS_STATE);
        R(3) = R(31) + WS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = WS_SID_WORLD9DEMOENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8092A544u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8092A560: dWorldSelect_c::finalizeState_World9OnStageAnimeEndWait (its StateID's, sinit) */
static void ws_finalizeState_World9OnStageAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8092A570: dWorldSelect_c::initializeState_World9DeMoEndWait (its StateID's, sinit) */
static void ws_initializeState_World9DeMoEndWait(GM_CTX) {
    R(0) = 180;
    gm_set_u32(R(3) + 656, R(0));
}

/* 0x8092A580: dWorldSelect_c::executeState_World9DeMoEndWait (its StateID's, sinit) */
static void ws_executeState_World9DeMoEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 656);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 656, R(0));
        return;
    }
    { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = WS_SID_SCENECHANGEWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092A5B0: (empty; no StateID or vtable here refers to it) (by use) */
static void ws_noop_2a5b0(GM_CTX) {
    return;
}

/* 0x8092A5C0: dWorldSelect_c::finalizeState_World9DeMoEndWait (its StateID's, sinit) */
static void ws_finalizeState_World9DeMoEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 696, (uint8_t)R(0));
}

/* 0x8092A5D0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098E3E8 + 0x5C) */
static void ws_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092A5E0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098E3E8 + 0x64) */
static void ws_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092A5F0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void ws_stateFct_build(GM_CTX) {
    I2_FN(0x8092A5F0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8092A620u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8092A650: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void ws_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8092A660: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void ws_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092A680: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void ws_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092A6A0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void ws_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092A6C0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098E3E8 + 0x6C) */
static void ws_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092A6D0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098E3E8 + 0x70) */
static void ws_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092A6E0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098E3E8 + 0x74) */
static void ws_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092A6F0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098E3E8 + 0x78) */
static void ws_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092A700: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098E3E8 + 0x7C) */
static void ws_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092A7A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ws_sinit(GM_CTX) {
    I2_FN(0x8092A7A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 528;
    NV_R(28, WS_BSS_2010);
    R(0) = gm_u8(R(28) + 832);
    NV_R(30, WS_RO_E010);
    NV_R(29, WS_PROFILE);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 3500;
        NV_R(27, 0x43300000u);
        R(11) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 492, R(11));
        R(4) = 5300;
        R(0) = 5;
        R(10) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 488, R(27));
        R(4) = R(4) ^ 0x80000000u;
        { uint32_t ea_ = (R(30) + 120); FU(28) = ld64(base, ea_); }
        gm_set_u32(sp + 484, R(4));
        R(0) = 1;
        LFS(30, R(30) + 172);
        R(12) = R(29) + 8;
        gm_set_u32(sp + 480, R(27));
        R(7) = 25;
        LFS(13, R(30) + 4);
        R(9) = 4;
        { uint32_t ea_ = sp + 480; FU(0) = ld64(base, ea_); }
        R(8) = 60;
        FS(31, F(30) * F(13));
        LFS(10, R(30) + 8);
        FS(29, F(0) - F(28));
        LFS(27, R(30) + 0);
        FS(13, F(30) * F(10));
        { uint32_t ea_ = sp + 488; FU(6) = ld64(base, ea_); }
        FS(10, F(6) - F(28));
        LFS(12, R(30) + 24);
        LFS(11, R(30) + 28);
        R(6) = 80;
        LFS(9, R(30) + 12);
        R(5) = 3;
        LFS(8, R(30) + 16);
        R(4) = 30;
        LFS(7, R(30) + 20);
        R(3) = 180;
        LFS(5, R(30) + 32);
        LFS(4, R(30) + 36);
        LFS(3, R(30) + 40);
        LFS(2, R(30) + 44);
        LFS(1, R(30) + 48);
        LFS(0, R(30) + 52);
        gm_set_u32(sp + 500, R(10));
        gm_set_u32(sp + 496, R(27));
        { uint32_t ea_ = sp + 496; FU(6) = ld64(base, ea_); }
        STFS(R(29) + 8, 27);
        FS(6, F(6) - F(28));
        STFS(R(12) + 4, 29);
        STFS(R(12) + 8, 31);
        STFS(R(12) + 12, 13);
        STFS(R(12) + 16, 12);
        STFS(R(12) + 20, 11);
        STFS(R(12) + 24, 10);
        STFS(R(12) + 28, 9);
        STFS(R(12) + 32, 8);
        STFS(R(12) + 36, 7);
        STFS(R(12) + 40, 6);
        STFS(R(12) + 44, 5);
        STFS(R(12) + 48, 4);
        STFS(R(12) + 52, 3);
        STFS(R(12) + 56, 2);
        STFS(R(12) + 60, 1);
        STFS(R(12) + 64, 0);
        st16(base, (R(12) + 68), R(9));
        st16(base, (R(12) + 70), R(8));
        st16(base, (R(12) + 72), R(7));
        st16(base, (R(12) + 74), R(7));
        st16(base, (R(12) + 76), R(7));
        st16(base, (R(12) + 78), R(6));
        st16(base, (R(12) + 80), R(5));
        st16(base, (R(12) + 82), R(4));
        st16(base, (R(12) + 84), R(3));
        gm_set_u8(R(28) + 832, (uint8_t)R(0));
    }
    R(3) = R(29) + 672;
    R(6) = R(29) + 684;
    R(5) = R(29) + 696;
    NV_R(27, gm_u32(R(29) + 672));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1140;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 16;
    R(10) = gm_u32(R(29) + 684);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 696);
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
    BL(0x8092A984u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 464));
    NV_R(30, WS_DATA_E940);
    R(12) = gm_u32(sp + 468);
    NV_R(31, 0x80930000u);
    R(11) = gm_u32(sp + 472);
    R(4) = R(31) - 19712;
    R(10) = gm_u32(sp + 452);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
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
    BL(0x8092A9ECu, __register_global_object_8076D820);
    R(3) = R(29) + 708;
    R(6) = R(29) + 720;
    R(5) = R(29) + 732;
    NV_R(27, gm_u32(R(29) + 708));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1176;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 720);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 732);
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
    BL(0x8092AA4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) - 19712;
    R(11) = gm_u32(sp + 436);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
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
    BL(0x8092AAA8u, __register_global_object_8076D820);
    R(3) = R(29) + 744;
    R(6) = R(29) + 756;
    R(5) = R(29) + 768;
    NV_R(27, gm_u32(R(29) + 744));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1220;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 756);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 768);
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
    BL(0x8092AB08u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) - 19712;
    R(11) = gm_u32(sp + 400);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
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
    BL(0x8092AB64u, __register_global_object_8076D820);
    R(3) = R(29) + 780;
    R(6) = R(29) + 792;
    R(5) = R(29) + 804;
    NV_R(27, gm_u32(R(29) + 780));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1260;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 792);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 804);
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
    BL(0x8092ABC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) - 19712;
    R(11) = gm_u32(sp + 364);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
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
    BL(0x8092AC20u, __register_global_object_8076D820);
    R(3) = R(29) + 816;
    R(6) = R(29) + 828;
    R(5) = R(29) + 840;
    NV_R(27, gm_u32(R(29) + 816));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1292;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 828);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 840);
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
    BL(0x8092AC80u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 19712;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x8092ACDCu, __register_global_object_8076D820);
    R(3) = R(29) + 852;
    R(6) = R(29) + 864;
    R(5) = R(29) + 876;
    NV_R(27, gm_u32(R(29) + 852));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1332;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 864);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 876);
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
    BL(0x8092AD3Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 19712;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x8092AD98u, __register_global_object_8076D820);
    R(3) = R(29) + 888;
    R(6) = R(29) + 900;
    R(5) = R(29) + 912;
    NV_R(27, gm_u32(R(29) + 888));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1368;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 900);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 912);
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
    BL(0x8092ADF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 19712;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x8092AE54u, __register_global_object_8076D820);
    R(3) = R(29) + 924;
    R(6) = R(29) + 936;
    R(5) = R(29) + 948;
    NV_R(27, gm_u32(R(29) + 924));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1412;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 936);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 948);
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
    BL(0x8092AEB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 19712;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x8092AF10u, __register_global_object_8076D820);
    R(3) = R(29) + 960;
    R(6) = R(29) + 972;
    R(5) = R(29) + 984;
    NV_R(27, gm_u32(R(29) + 960));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1456;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(29) + 972);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 984);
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
    BL(0x8092AF70u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 19712;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x8092AFCCu, __register_global_object_8076D820);
    R(3) = R(29) + 996;
    R(6) = R(29) + 1008;
    R(5) = R(29) + 1020;
    NV_R(27, gm_u32(R(29) + 996));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1504;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 592;
    R(10) = gm_u32(R(29) + 1008);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1020);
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
    BL(0x8092B02Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 592;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 19712;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 576;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x8092B088u, __register_global_object_8076D820);
    R(3) = R(29) + 1032;
    R(6) = R(29) + 1044;
    R(5) = R(29) + 1056;
    NV_R(27, gm_u32(R(29) + 1032));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1544;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 656;
    R(10) = gm_u32(R(29) + 1044);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1056);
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
    BL(0x8092B0E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 656;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 19712;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 640;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x8092B144u, __register_global_object_8076D820);
    R(3) = R(29) + 1068;
    R(6) = R(29) + 1080;
    R(5) = R(29) + 1092;
    NV_R(27, gm_u32(R(29) + 1068));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1592;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 720;
    R(10) = gm_u32(R(29) + 1080);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1092);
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
    BL(0x8092B1A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 720;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 19712;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 704;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x8092B200u, __register_global_object_8076D820);
    R(3) = R(29) + 1104;
    R(6) = R(29) + 1116;
    R(5) = R(29) + 1128;
    NV_R(27, gm_u32(R(29) + 1104));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1644;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 784;
    R(10) = gm_u32(R(29) + 1116);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1128);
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
    BL(0x8092B260u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 784;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 19712;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 768;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 784, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8092B2BCu, __register_global_object_8076D820);
    R(11) = sp + 528;
}

/* 0x8092B3F0: the profile's build (WORLD_SELECT_GUIDE): new dWorldSelectGuide_c */
static void wg_build(GM_CTX) {
    I2_FN(0x8092B3F0u);
    R(3) = 568;
    BL(0x8092B404u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8092B410u, hle_fn_2_1BDC70);
    }
}

/* 0x8092B420: dWorldSelectGuide_c::dWorldSelectGuide_c (by use: the build's constructor, the vtable 0x8098EB20) */
static void wg_ctor(GM_CTX) {
    I2_FN(0x8092B420u);
    NV_R(31, R(3));
    BL(0x8092B438u, hle___ct__7dBase_cFv);
    R(3) = R(31) + WG_LAYOUT;
    R(4) = WG_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x8092B44Cu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 552, (uint8_t)R(0));
    R(3) = R(31);
}

/* 0x8092B470: dWorldSelectGuide_c::dtor (vtable 0x8098EB20 + 0x48) */
static void wg_dtor(GM_CTX) {
    I2_FN(0x8092B470u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 112;
        BL(0x8092B4A0u, hle___dt__Q23m2d13EmbedLayout_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8092B4ACu, hle___dt__7dBase_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8092B4BCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8092B4E0: dWorldSelectGuide_c::create (vtable 0x8098EB20 + 0x8) */
static void wg_create(GM_CTX) {
    I2_FN(0x8092B4E0u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 552);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8092B510u, hle_fn_2_1BDE00);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(7) = gm_u32(R(30) + 520);
    R(0) = 138;
    NV_R(31, 0);
    R(3) = R(30) + WG_LAYOUT;
    R(6) = gm_u8(R(7) + 187);
    R(4) = 1;
    R(5) = 0;
    R(6) = R(6) & 0xFEu;
    R(6) = R(6) | 0x1u;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    gm_set_u8(R(30) + 124, (uint8_t)R(0));
    R(6) = gm_u32(R(30) + 544);
    gm_set_u8(R(6) + 184, (uint8_t)R(31));
    BL(0x8092B558u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(30) + WG_LAYOUT;
    BL(0x8092B560u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(30) + 120);
    R(3) = R(30) + WG_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8092B574u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(30) + 548);
    R(0) = 1;
    R(3) = 1;
    LFS(0, R(4) + 48);
    STFS(R(30) + 564, 0);
    gm_set_u8(R(30) + 552, (uint8_t)R(0));
    gm_set_u8(R(30) + 553, (uint8_t)R(31));
    gm_set_u8(R(30) + 554, (uint8_t)R(31));
    gm_set_u8(R(30) + 555, (uint8_t)R(31));
}

/* 0x8092B5B0: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void wg_initLayout(GM_CTX) {
    I2_FN(0x8092B5B0u);
    R(5) = 0;
    NV_R(31, WG_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 344;
    R(3) = R(3) + WG_LAYOUT;
    BL(0x8092B5E0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + WG_LAYOUT;
        R(4) = R(31) + 388;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092B60Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + WG_LAYOUT;
        R(4) = R(31) + 88;
        R(5) = 2;
        BL(0x8092B61Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + WG_LAYOUT;
        R(4) = R(31) + 112;
        R(6) = 2;
        R(5) = WG_RO_E0D8;
        BL(0x8092B634u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + WG_LAYOUT;
        BL(0x8092B63Cu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 520, R(3));
        R(3) = R(30) + WG_LAYOUT;
        R(4) = R(31) + 136;
        R(5) = R(30) + 524;
        R(6) = 1;
        BL(0x8092B654u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = R(30) + WG_LAYOUT;
        R(4) = R(31) + 192;
        R(5) = R(30) + 528;
        R(6) = 4;
        BL(0x8092B668u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + WG_LAYOUT;
        R(4) = R(31) + 232;
        R(5) = R(30) + 544;
        R(6) = 2;
        BL(0x8092B67Cu, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(30) + WG_LAYOUT;
        R(4) = R(31) + 320;
        R(6) = 3;
        R(5) = WG_RO_E0E0;
        R(7) = 6;
        BL(0x8092B698u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = 1;
    }
}

/* 0x8092B6C0: dWorldSelectGuide_c::preExecute (vtable 0x8098EB20 + 0x24) */
static void wg_preExecute(GM_CTX) {
    I2_FN(0x8092B6C0u);
    BL(0x8092B6D0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = -1;
        BL(0x8092B6E8u, isGameStop__8dGameComFUl_800B3B50);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8092B700: dWorldSelectGuide_c::execute (vtable 0x8098EB20 + 0x20) */
static void wg_execute(GM_CTX) {
    I2_FN(0x8092B700u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 552);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 553);
        if (CMPS(R(0), 0) != 0) {
            BL(0x8092B730u, hle_fn_2_1BE010);
            R(3) = R(31);
            BL(0x8092B738u, hle_fn_2_1BE040);
            R(3) = R(31) + WG_LAYOUT;
            BL(0x8092B740u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + WG_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8092B754u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8092B770: dWorldSelectGuide_c::draw (vtable 0x8098EB20 + 0x2C) */
static void wg_draw(GM_CTX) {
    I2_FN(0x8092B770u);
    R(0) = gm_u8(R(3) + 552);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 553);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x8092B79Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x8092B7B0: dWorldSelectGuide_c::doDelete (vtable 0x8098EB20 + 0x14) */
static void wg_doDelete(GM_CTX) {
    R(3) = R(3) + WG_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8092B7C0: the number + 556 / + 560 into the text box + 524 (InsertIntIntoTextBox) (by use) */
static void wg_dispNumber(GM_CTX) {
    R(4) = gm_u32(R(3) + 560);
    R(0) = gm_u32(R(3) + 556);
    if (CMPS(R(0), R(4)) == 0) return;
    gm_set_u32(R(3) + 556, R(4));
    R(5) = 0;
    R(4) = gm_u32(R(3) + 524);
    R(3) = R(3) + 556;
    InsertIntIntoTextBox1_800B3BE0(ctx, base); return;
}

/* 0x8092B7E4: (empty; no StateID or vtable here refers to it) (by use) */
static void wg_noop_2b7e4(GM_CTX) {
    return;
}

/* 0x8092B7F0: not read further (by use): no calls; fields + 187, + 528, + 532, + 536, + 540, + 554 */
static void wg_2b7f0(GM_CTX) {
    R(0) = gm_u8(R(3) + 554);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0;
    gm_set_u8(R(3) + 554, (uint8_t)R(0));
    R(5) = gm_u32(R(3) + 528);
    R(4) = gm_u32(R(3) + 556);
    R(0) = gm_u8(R(5) + 187);
    R(4) = R(4) - 1;
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 8);
    R(4) = gm_u32(R(3) + 532);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 536);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 540);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 540);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        return;
    }
    R(4) = gm_u32(R(3) + 528);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 532);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(0) = gm_u8(R(3) + 555);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = gm_u32(R(3) + 536);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x8092B8C0: not read further (by use): calls fn_802E8868, fn_2_1BE110_8092B8C0; fields + 4, + 8, + 16, + 24, + 32, + 40 */
static void wg_2b8c0(GM_CTX) {
    I2_FN(0x8092B8C0u);
    gptr sp = gm_frame_sp;
    FU(30) = FU(2);
    FU(29) = FU(1);
    NV_R(31, WG_RO_E0F8);
    LFS(0, R(31) + 4);
    if (wm_fge(GM_PASS, 1, 0)) {
        { uint32_t ea_ = (R(31) + 8); FU(31) = ld64(base, ea_); }
    } else {
        { uint32_t ea_ = (R(31) + 16); FU(31) = ld64(base, ea_); }
        FU(29) = FU(1) ^ 0x8000000000000000ull;
    }
    { uint32_t ea_ = (R(31) + 24); FU(4) = ld64(base, ea_); }
    { uint32_t ea_ = (R(31) + 8); FU(3) = ld64(base, ea_); }
    F(5) = F(4) * F(29);
    { uint32_t ea_ = (R(31) + 32); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = (R(31) + 48); FU(0) = ld64(base, ea_); }
    F(4) = F(4) * F(2);
    F(2) = F(5) * F(2);
    F(2) = F(2) - F(5);
    F(28) = F(2) - F(4);
    FU(4) = FU(28) ^ 0x8000000000000000ull;
    F(2) = F(28) * F(28);
    F(27) = F(4) - F(3);
    F(1) = F(1) * F(27);
    F(1) = F(1) * F(29);
    F(1) = F(2) - F(1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        BL(0x8092B970u, hle_fn_802E8868);
    } else {
        { uint32_t ea_ = (R(31) + 40); FU(1) = ld64(base, ea_); }
    }
    { uint32_t ea_ = (R(31) + 24); FU(2) = ld64(base, ea_); }
    FU(3) = FU(28) ^ 0x8000000000000000ull;
    { uint32_t ea_ = (R(31) + 56); FU(0) = ld64(base, ea_); }
    F(2) = F(2) * F(27);
    F(1) = F(3) - F(1);
    cr_fcmp(ctx, 0, F(2), F(0));
    int skip_18 = 0;
    if (!CR_BIT(ctx, 1)) {
        { uint32_t ea_ = (R(31) + 48); FU(0) = ld64(base, ea_); }
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 0)) skip_18 = 1;
    }
    int skip_19 = 0;
    if (!skip_18) {
        F(3) = F(1) / F(2);
        { uint32_t ea_ = (R(31) + 8); FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = (R(31) + 24); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = (R(31) + 64); FU(0) = ld64(base, ea_); }
        F(2) = F(2) - F(3);
        F(4) = F(3) * F(3);
        F(1) = F(1) * F(2);
        F(2) = F(2) * F(2);
        F(1) = F(1) * F(3);
        F(1) = F(30) * F(1);
        F(1) = F(2) + F(1);
        F(1) = F(4) + F(1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            F(0) = F(4) / F(1);
            skip_19 = 1;
        }
        if (!skip_19) {
            { uint32_t ea_ = (R(31) + 40); FU(0) = ld64(base, ea_); }
            skip_19 = 1;
        }
    }
    if (!skip_19) {
        LFS(0, R(31) + 72);
        FU(2) = FU(30);
        FS(1, F(29) - F(0));
        BL(0x8092B9F8u, hle_fn_2_1BE110);
        LFS(0, R(31) + 72);
        FU(28) = FU(1);
        FU(2) = FU(30);
        FS(1, F(0) + F(29));
        BL(0x8092BA0Cu, hle_fn_2_1BE110);
        FS(1, F(28) + F(1));
        { uint32_t ea_ = (R(31) + 80); FU(0) = ld64(base, ea_); }
        F(0) = F(0) * F(1);
    }
    F(1) = F(0) * F(31);
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[29].u = ld64(base, ea_); }
    F(1) = frsp(F(1));
}

/* 0x8092BA60: not read further (by use): calls fn_2_1BE110_8092B8C0; fields + 88, + 92, + 96 */
static void wg_2ba60(GM_CTX) {
    I2_FN(0x8092BA60u);
    gptr sp = gm_frame_sp;
    FU(30) = FU(1);
    NV_R(31, WG_RO_E0F8);
    LFS(0, R(31) + 88);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(31) + 92);
        FS(31, F(0) * F(1));
        FU(1) = FU(31);
        BL(0x8092BAA8u, hle_fn_2_1BE110);
        LFS(0, R(31) + 88);
        FS(2, F(0) * F(1));
    } else {
        LFS(3, R(31) + 96);
        LFS(0, R(31) + 92);
        FS(1, F(3) - F(1));
        FS(31, F(0) * F(1));
        FU(1) = FU(31);
        BL(0x8092BACCu, hle_fn_2_1BE110);
        LFS(0, R(31) + 96);
        LFS(2, R(31) + 88);
        FS(0, F(0) - F(1));
        FS(0, F(2) * F(0));
        FS(2, F(2) + F(0));
    }
    LFS(1, R(31) + 96);
    FS(0, F(30) * F(31));
    FS(1, F(1) - F(31));
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 32; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 24; psq_l(ctx, base, 30, ea_, 0, 0); }
    FS(1, F(2) * F(1));
    { uint32_t ea_ = (uint32_t)sp + 16; ctx->f[30].u = ld64(base, ea_); }
    NV_R(31, gm_u32(sp + 12));
    FS(1, F(1) + F(0));
}

/* 0x8092BB20: the profile's build (WORLD_CAMERA): new dWorldCamera_c */
static void wc_build(GM_CTX) {
    I2_FN(0x8092BB20u);
    R(3) = 1864;
    BL(0x8092BB34u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8092BB40u, hle_fn_2_1BE3A0);
    }
}

/* 0x8092BB50: dWorldCamera_c::dWorldCamera_c (by use: the build's constructor, the vtable 0x8098EF58) */
static void wc_ctor(GM_CTX) {
    I2_FN(0x8092BB50u);
    NV_R(30, WC_RO_E0F8);
    NV_R(29, R(3));
    BL(0x8092BB78u, hle_fn_800F5FD0);
    LFS(2, R(30) + 4);
    LFS(1, R(30) + 100);
    LFS(0, R(30) + 96);
    R(3) = WC_VTABLE;
    NV_R(31, D_80350078);
    gm_set_u32(R(29) + FB_VTABLE, R(3));
    R(3) = R(29) + 524;
    gm_set_u32(R(29) + 388, R(31));
    STFS(R(29) + 488, 2);
    STFS(R(29) + 492, 1);
    STFS(R(29) + 496, 2);
    STFS(R(29) + 500, 2);
    STFS(R(29) + 504, 2);
    STFS(R(29) + 508, 2);
    STFS(R(29) + 512, 2);
    STFS(R(29) + 516, 0);
    STFS(R(29) + 520, 2);
    BL(0x8092BBC8u, hle___ct__Q23EGG6ScreenFv);
    LFS(2, R(30) + 4);
    R(3) = R(29) + 796;
    LFS(1, R(30) + 100);
    LFS(0, R(30) + 96);
    gm_set_u32(R(29) + 660, R(31));
    STFS(R(29) + 760, 2);
    STFS(R(29) + 764, 1);
    STFS(R(29) + 768, 2);
    STFS(R(29) + 772, 2);
    STFS(R(29) + 776, 2);
    STFS(R(29) + 780, 2);
    STFS(R(29) + 784, 2);
    STFS(R(29) + 788, 0);
    STFS(R(29) + 792, 2);
    BL(0x8092BC04u, hle___ct__Q23EGG6ScreenFv);
    R(3) = R(29) + 932;
    BL(0x8092BC0Cu, hle___ct__Q23EGG12ProjectOrthoFv);
    LFS(2, R(30) + 4);
    R(3) = R(29) + 1164;
    LFS(1, R(30) + 100);
    LFS(0, R(30) + 96);
    gm_set_u32(R(29) + 1028, R(31));
    STFS(R(29) + 1128, 2);
    STFS(R(29) + 1132, 1);
    STFS(R(29) + 1136, 2);
    STFS(R(29) + 1140, 2);
    STFS(R(29) + 1144, 2);
    STFS(R(29) + 1148, 2);
    STFS(R(29) + 1152, 2);
    STFS(R(29) + 1156, 0);
    STFS(R(29) + 1160, 2);
    BL(0x8092BC48u, hle_fn_802BFF30);
    LFS(0, R(30) + 4);
    R(9) = 0x809A0000u;
    LFS(1, R(30) + 96);
    STFS(R(29) + 1200, 0);
    R(7) = R(9) + 9064;
    STFS(R(29) + 1204, 0);
    R(8) = WC_DATA_EFC8;
    LFS(0, R(30) + 104);
    R(0) = 0;
    STFS(R(29) + 1208, 1);
    R(3) = R(29) + 1736;
    R(4) = D_8076F520;
    R(5) = D_8076F390;
    LFS(1, R(7) + 8);
    R(6) = 12;
    LFS(2, R(7) + 4);
    R(7) = 4;
    LFS(3, WC_BSS_2368);
    STFS(R(29) + 1224, 3);
    STFS(R(29) + 1228, 2);
    STFS(R(29) + 1232, 1);
    gm_set_u32(R(29) + 1272, R(8));
    STFS(R(29) + 1516, 0);
    gm_set_u8(R(29) + 1728, (uint8_t)R(0));
    gm_set_u32(R(29) + 1732, R(0));
    BL(0x8092BCBCu, __construct_array_802DC9A0);
    LFS(1, R(30) + 108);
    R(0) = -1;
    LFS(0, R(30) + 112);
    R(4) = 0x80430000u;
    gm_set_u32(R(29) + 1856, R(0));
    R(3) = R(29);
    STFS(R(29) + 1004, 1);
    STFS(R(29) + 1008, 0);
    gm_set_u32(WCAMERA_P, R(29));
}

/* 0x8092BD00: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8098EFC8) (by use) */
static void wc_stateIfEFC8_dtor(GM_CTX) {
    I2_FN(0x8092BD00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8092BD28u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8092BD40: dWorldCamera_c::dtor (vtable 0x8098EF58 + 0x48) */
static void wc_dtor(GM_CTX) {
    I2_FN(0x8092BD40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0x80430000u;
        R(0) = 0;
        gm_set_u32(WCAMERA_P, R(0));
        R(4) = D_8076F390;
        R(5) = 12;
        R(6) = 4;
        R(3) = R(3) + 1736;
        BL(0x8092BD88u, __destroy_arr_802DCA98);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 344;
            R(4) = -1;
            BL(0x8092BD9Cu, hle_fn_8016A340);
            R(3) = R(30) + 316;
            R(4) = -1;
            BL(0x8092BDA8u, hle_fn_8016A780);
            R(3) = R(30);
            R(4) = 0;
            BL(0x8092BDB4u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8092BDC4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8092BDE0: dWorldCamera_c::create (vtable 0x8098EF58 + 0x8) */
static void wc_create(GM_CTX) {
    I2_FN(0x8092BDE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(5) = 0x43300000u;
    gm_set_u32(sp + 56, R(5));
    R(4) = R(0) & 0xFu;
    R(0) = rotl32(R(0), 28) & 0xFu;
    gm_set_u32(sp + 64, R(5));
    NV_R(29, R(3));
    NV_R(31, WC_RO_E0F8);
    gm_set_u32(R(3) + 1192, R(4));
    gm_set_u32(R(3) + 1196, R(0));
    BL(0x8092BE34u, hle_fn_2_1BE9D0);
    R(3) = R(29);
    BL(0x8092BE3Cu, hle_fn_2_1BEE40);
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(29) + 1192);
    R(3) = gm_u32(R(3) - 24012);
    R(5) = R(29);
    BL(0x8092BE50u, hle_fn_80102660);
    R(12) = 1;
    gm_set_u32(R(29) + 524, R(12));
    R(11) = 0x80430000u;
    R(4) = gm_u32(D_8042AF08);
    R(3) = 0x80990000u;
    R(0) = ld16(base, (R(29) + 576));
    R(10) = D_803504E0;
    R(7) = ((int32_t)R(4) * 12);
    { uint32_t ea_ = (R(31) + 128); FU(4) = ld64(base, ea_); }
    R(8) = R(0) | 0x1u;
    LFS(3, R(31) + 96);
    LFS(2, R(31) + 116);
    R(0) = 0;
    R(5) = R(10) + R(7);
    R(9) = ld16(base, (R(10) + R(7)));
    R(5) = ld16(base, (R(5) + 2));
    R(6) = 0x80370000u;
    gm_set_u32(sp + 60, R(5));
    R(5) = R(6) + 32200;
    R(4) = ld16(base, (R(29) + 848));
    NV_R(28, 2);
    gm_set_u32(sp + 68, R(9));
    R(3) = R(3) - 5168;
    { uint32_t ea_ = sp + 56; FU(1) = ld64(base, ea_); }
    R(7) = R(4) | 0x1u;
    { uint32_t ea_ = sp + 64; FU(0) = ld64(base, ea_); }
    R(4) = 0x80430000u;
    FS(1, F(1) - F(4));
    st16(base, (R(29) + 576), R(8));
    FS(0, F(0) - F(4));
    LFS(30, R(31) + 4);
    STFS(R(29) + 536, 1);
    NV_R(30, 0);
    STFS(R(29) + 532, 0);
    LFS(31, R(31) + 88);
    STFS(R(29) + 548, 3);
    STFS(R(29) + 552, 2);
    gm_set_u32(R(29) + 796, R(12));
    R(8) = gm_u32(R(11) - 20728);
    R(8) = ((int32_t)R(8) * 12);
    R(9) = R(10) + R(8);
    R(8) = ld16(base, (R(10) + R(8)));
    R(9) = ld16(base, (R(9) + 2));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 68, R(8));
    { uint32_t ea_ = sp + 56; FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 64; FU(0) = ld64(base, ea_); }
    FS(1, F(1) - F(4));
    st16(base, (R(29) + 848), R(7));
    FS(0, F(0) - F(4));
    STFS(R(29) + 808, 1);
    STFS(R(29) + 804, 0);
    STFS(R(29) + 820, 3);
    STFS(R(29) + 824, 2);
    gm_set_u32(R(29) + 1820, R(0));
    LFS(0, R(6) + 32200);
    STFS(R(29) + 1840, 0);
    LFS(0, R(5) + 4);
    STFS(R(29) + 1844, 0);
    LFS(0, R(5) + 8);
    STFS(R(29) + 1848, 0);
    gm_set_u32(R(29) + 1824, R(0));
    STFS(R(29) + 1828, 30);
    STFS(R(29) + 1832, 30);
    gm_set_u32(R(29) + 1836, R(28));
    STFS(R(29) + 1784, 30);
    STFS(R(29) + 1788, 30);
    R(0) = gm_u8(R(4) - 23987);
    R(0) = rotl32(R(0), 6) & 0xFFFFFFC0u;
    NV_R(27, R(3) + R(0));
    NV_R(26, R(27) + 176);
    for (;;) {
        R(3) = R(30) + 5;
        BL(0x8092BF78u, hle_GetCameraByID__Fi);
        LFS(0, R(27) + 168);
        gm_set_u32(sp + 8, R(3));
        R(3) = sp + 8;
        FS(1, F(31) * F(0));
        LFS(0, R(27) + 172);
        LFS(5, R(31) + 96);
        LFS(6, R(31) + 120);
        FS(4, F(1) * F(0));
        FU(2) = FU(1) ^ 0x8000000000000000ull;
        FU(3) = FU(4) ^ 0x8000000000000000ull;
        BL(0x8092BFA4u, hle_SetOrtho__Q34nw4r3g3d6CameraFffffff);
        R(4) = R(26);
        R(3) = sp + 8;
        BL(0x8092BFB0u, hle_SetPosition__Q34nw4r3g3d6CameraFRC7Point3d);
        LFS(2, R(27) + 188);
        R(3) = sp + 8;
        LFS(1, R(27) + 192);
        R(4) = sp + 12;
        LFS(0, R(27) + 196);
        gm_set_u32(sp + 12, R(28));
        STFS(sp + 28, 2);
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        STFS(sp + 52, 30);
        BL(0x8092BFDCu, hle_SetPosture__Q34nw4r3g3d6CameraFRCQ44nw4r3g3d6Camera11PostureInfo);
        NV_R(30, R(30) + 1);
        NV_R(26, R(26) + 32);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
        NV_R(27, R(27) + 32);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = -1;
    gm_set_u32(R(29) + 1856, R(0));
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 120; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 112; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 96;
}

/* 0x8092C030: dWorldCamera_c::doDelete (vtable 0x8098EF58 + 0x14) */
static void wc_doDelete(GM_CTX) {
    I2_FN(0x8092C030u);
    R(4) = 0;
    R(3) = gm_u32(R(3) + 1192);
    BL(0x8092C048u, hle_fn_80101940);
    R(3) = 1;
}

/* 0x8092C060: dWorldCamera_c::execute (vtable 0x8098EF58 + 0x20) */
static void wc_execute(GM_CTX) {
    I2_FN(0x8092C060u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(CSSEQMNG_P));
    R(3) = R(31);
    BL(0x8092C088u, hle_GetCutName__11dCsSeqMng_cFv);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = gm_u8(R(31) + 356);
    R(12) = gm_u32(R(12) + 96);
    ctx->ctr = R(12);
    { ctx->lr = 0x8092C0A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8092C0ACu, hle_fn_2_1BE9D0);
    R(3) = R(30);
    BL(0x8092C0B4u, hle_fn_2_1BEE40);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8092C0D0: dWorldCamera_c::draw (vtable 0x8098EF58 + 0x2C) */
static void wc_draw(GM_CTX) {
    I2_FN(0x8092C0D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1192);
    BL(0x8092C0ECu, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 12, R(3));
    R(3) = 1;
    BL(0x8092C0F8u, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 8, R(3));
    BL(0x8092C100u, hle_GetRenderModeObj__Q34nw4r3g3d8G3DStateFv);
    R(0) = gm_u8(R(3) + 24);
    if (CMPS(R(0), 0) != 0) {
        BL(0x8092C110u, hle_VIGetNextField);
        R(4) = R(3);
        R(3) = sp + 12;
        BL(0x8092C11Cu, SetViewportJitter__Q34nw4r3g3d6CameraFUi_80253E20);
        BL(0x8092C120u, hle_VIGetNextField);
        R(4) = R(3);
        R(3) = sp + 8;
        BL(0x8092C12Cu, SetViewportJitter__Q34nw4r3g3d6CameraFUi_80253E20);
    }
    R(3) = sp + 12;
    R(4) = sp + 16;
    BL(0x8092C138u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    R(3) = 0x80430000u;
    LFS(2, D_8042A0F4);
    R(5) = WC_DATA_EBD0;
    R(3) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(3, F_1_E158);
    R(3) = R(31) + 1272;
    LFS(4, F_20000);
    R(4) = sp + 16;
    LFS(1, R(5) + 8);
    BL(0x8092C168u, hle_fn_800FE030);
    NV_R(31, gm_u32(sp + 76));
    R(3) = 1;
}

/* 0x8092C180: not read further (by use): calls fn_2_1BF590, fn_2_1BF640_8092CDF0, fn_2_1BF740_8092CEF0, fn_2_1BF810_8092CFC0; fields + 1540, + 1728 */
static void wc_2c180(GM_CTX) {
    I2_FN(0x8092C180u);
    NV_R(31, WC_DATA_EB70);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1540);
    if (CMPU(R(0), 0x9u) <= 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = WC_DATA_EF0C;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
        case 0x8092C1C4u: {
            BL(0x8092C1C8u, hle_fn_2_1BF590);
            break;
        }
        case 0x8092C1CCu: {
            BL(0x8092C1D0u, hle_fn_2_1BF640);
            break;
        }
        case 0x8092C1D4u: {
            BL(0x8092C1D8u, hle_fn_2_1BF740);
            break;
        }
        case 0x8092C1DCu: {
            BL(0x8092C1E0u, hle_fn_2_1BF810);
            break;
        }
        case 0x8092C1E4u: {
            BL(0x8092C1E8u, hle_fn_2_1BFA00);
            break;
        }
        case 0x8092C1ECu: {
            BL(0x8092C1F0u, hle_fn_2_1BFAC0);
            break;
        }
        case 0x8092C1F4u: {
            BL(0x8092C1F8u, hle_fn_2_1BFB00);
            break;
        }
        case 0x8092C1FCu: {
            BL(0x8092C200u, hle_fn_2_1BFBE0);
            break;
        }
        case 0x8092C204u: {
            BL(0x8092C208u, hle_fn_2_1BFD00);
            break;
        }
        case 0x8092C20Cu: {
            BL(0x8092C210u, hle_fn_2_1BF590);
            R(3) = R(30);
            R(4) = R(31) + 912;
            BL(0x8092C21Cu, hle_fn_2_1BEAF0);
            break;                                  /* (the original runs on into the code after the table) */
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    }
    R(3) = R(30);
    BL(0x8092C224u, hle_fn_2_1C1100);
    R(0) = gm_u8(R(30) + 1728);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        R(4) = R(31) + 916;
        BL(0x8092C23Cu, hle_fn_2_1BEAF0);
        R(0) = 1;
        gm_set_u8(R(30) + 1728, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(30) + 1728);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30);
        BL(0x8092C258u, hle_fn_2_1C1260);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(31) + 96;
            R(3) = R(30);
            R(4) = R(4) + 24;
            BL(0x8092C270u, hle_fn_2_1BEAF0);
        } else {
            R(3) = R(30);
            R(4) = R(31) + 920;
            BL(0x8092C280u, hle_fn_2_1BEAF0);
        }
    }
}

/* 0x8092C2A0: not read further (by use): calls fn_801C1650, sqrt__Q23EGG7Math_f_Ff_802BE47, fn_2_1C1350, endSound__14dWmSeManager_cFi; fields + 1200, + 1204, + 1208, + 1212, + 1216, + 1220 */
static void wc_2c2a0(GM_CTX) {
    I2_FN(0x8092C2A0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80940000u;
    R(5) = WC_DATA_EBD0;
    LFS(9, R(4) + 0);
    NV_R(31, R(3));
    LFS(12, R(3) + 1248);
    LFS(11, R(3) + 1252);
    LFS(10, R(3) + 1256);
    STFS(R(3) + 1260, 12);
    LFS(5, R(3) + 1208);
    STFS(R(3) + 1264, 11);
    LFS(3, R(3) + 1204);
    STFS(R(3) + 1268, 10);
    LFS(1, R(3) + 1200);
    LFS(4, R(5) + 20);
    LFS(2, R(5) + 16);
    FS(31, F(5) + F(4));
    LFS(0, R(5) + 12);
    FS(30, F(3) + F(2));
    LFS(8, R(3) + 1708);
    FS(29, F(1) + F(0));
    LFS(7, R(3) + 1704);
    LFS(6, R(3) + 1700);
    FS(28, F(31) + F(8));
    FS(27, F(30) + F(7));
    LFS(5, R(3) + 1848);
    FS(26, F(29) + F(6));
    LFS(4, R(3) + 1844);
    FS(25, F(28) + F(5));
    FS(24, F(27) + F(4));
    LFS(3, R(3) + 1840);
    LFS(0, F_1_E158);
    FS(22, F(25) * F(9));
    FS(23, F(26) + F(3));
    STFS(sp + 128, 29);
    FS(13, F(0) - F(9));
    LFS(2, R(3) + 1244);
    LFS(1, R(3) + 1240);
    LFS(0, R(3) + 1236);
    FS(2, F(2) * F(13));
    STFS(sp + 132, 30);
    FS(21, F(24) * F(9));
    FS(1, F(1) * F(13));
    STFS(sp + 148, 2);
    FS(20, F(2) + F(22));
    FS(0, F(0) * F(13));
    STFS(sp + 144, 1);
    FS(1, F(1) + F(21));
    FS(29, F(23) * F(9));
    STFS(sp + 140, 0);
    FS(10, F(10) * F(13));
    FS(11, F(11) * F(13));
    STFS(sp + 136, 31);
    FS(0, F(0) + F(29));
    FS(12, F(12) * F(13));
    STFS(sp + 116, 26);
    STFS(sp + 120, 27);
    STFS(sp + 124, 28);
    STFS(sp + 104, 23);
    STFS(sp + 108, 24);
    STFS(sp + 112, 25);
    STFS(sp + 92, 29);
    STFS(sp + 96, 21);
    STFS(sp + 100, 22);
    STFS(sp + 80, 0);
    STFS(sp + 84, 1);
    STFS(sp + 88, 20);
    STFS(R(3) + 1236, 0);
    STFS(R(3) + 1240, 1);
    STFS(R(3) + 1244, 20);
    LFS(1, R(3) + 1220);
    R(4) = R(31) + 1248;
    LFS(0, R(5) + 20);
    LFS(2, R(3) + 1216);
    FS(13, F(1) + F(0));
    LFS(0, R(5) + 16);
    LFS(1, R(3) + 1212);
    FS(2, F(2) + F(0));
    LFS(0, R(5) + 12);
    FS(8, F(13) + F(8));
    FS(0, F(1) + F(0));
    STFS(sp + 60, 2);
    FS(1, F(2) + F(7));
    FS(7, F(8) + F(5));
    STFS(sp + 56, 0);
    FS(5, F(0) + F(6));
    FS(4, F(1) + F(4));
    STFS(sp + 72, 11);
    FS(6, F(7) * F(9));
    FS(3, F(5) + F(3));
    STFS(sp + 76, 10);
    FS(0, F(4) * F(9));
    FS(10, F(10) + F(6));
    STFS(sp + 68, 12);
    FS(2, F(3) * F(9));
    FS(9, F(11) + F(0));
    STFS(sp + 64, 13);
    FS(11, F(12) + F(2));
    STFS(sp + 44, 5);
    STFS(sp + 48, 1);
    STFS(sp + 52, 8);
    STFS(sp + 32, 3);
    STFS(sp + 36, 4);
    STFS(sp + 40, 7);
    STFS(sp + 20, 2);
    STFS(sp + 24, 0);
    STFS(sp + 28, 6);
    STFS(sp + 8, 11);
    STFS(sp + 12, 9);
    STFS(sp + 16, 10);
    STFS(R(3) + 1248, 11);
    STFS(R(3) + 1252, 9);
    STFS(R(3) + 1256, 10);
    R(3) = R(3) + 1260;
    BL(0x8092C4DCu, fn_801C1650);
    BL(0x8092C4E0u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    R(3) = 0x80940000u;
    LFS(0, F_0_1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(2, R(31) + 1260);
        R(3) = R(31);
        LFS(1, R(31) + 1264);
        LFS(0, R(31) + 1268);
        STFS(R(31) + 1248, 2);
        STFS(R(31) + 1252, 1);
        STFS(R(31) + 1256, 0);
        BL(0x8092C510u, hle_fn_2_1C1350);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(4) = gm_u32(R(31) + 1856);
        if (CMPS(R(4), 0) < 0) {
            return;
        }
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23940);
        BL(0x8092C530u, hle_endSound__14dWmSeManager_cFi);
        R(0) = -1;
        gm_set_u32(R(31) + 1856, R(0));
        return;
    }
    R(3) = R(31);
    BL(0x8092C544u, hle_fn_2_1C1350);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1856);
        if (CMPS(R(0), 0) < 0) {
            R(3) = 0x80430000u;
            R(6) = R(31) + 1200;
            R(3) = gm_u32(R(3) - 23940);
            R(4) = 109;
            R(5) = 0;
            R(7) = 1;
            R(8) = 1;
            BL(0x8092C578u, hle_playSound__14dWmSeManager_cFiiRC7mVec3_cii);
            gm_set_u32(R(31) + 1856, R(3));
        }
    }
}

/* 0x8092C5F0: the world map's camera set up (GetCameraByID, EGG::LookAtCamera, the projection) (by use) */
static void wc_setupCamera(GM_CTX) {
    I2_FN(0x8092C5F0u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, WC_RO_E0F8);
    NV_R(30, R(3));
    LFS(8, R(3) + 1224);
    LFS(7, R(3) + 1228);
    LFS(6, R(3) + 1232);
    LFS(31, R(3) + 1236);
    LFS(13, R(3) + 1240);
    LFS(12, R(3) + 1244);
    LFS(11, R(3) + 1248);
    LFS(10, R(3) + 1252);
    LFS(9, R(3) + 1256);
    LFS(5, R(3) + 1576);
    LFS(4, R(3) + 1580);
    LFS(3, R(3) + 1584);
    LFS(2, R(3) + 1588);
    LFS(1, R(3) + 1592);
    LFS(0, R(3) + 1596);
    gm_set_u32(sp + 40, R(0));
    gm_set_u32(sp + 48, R(0));
    STFS(R(3) + 488, 31);
    STFS(R(3) + 492, 13);
    STFS(R(3) + 496, 12);
    STFS(R(3) + 500, 11);
    STFS(R(3) + 504, 10);
    STFS(R(3) + 508, 9);
    STFS(R(3) + 512, 8);
    STFS(R(3) + 516, 7);
    STFS(R(3) + 520, 6);
    STFS(R(3) + 760, 5);
    STFS(R(3) + 764, 4);
    STFS(R(3) + 768, 3);
    STFS(R(3) + 772, 2);
    STFS(R(3) + 776, 1);
    STFS(R(3) + 780, 0);
    STFS(R(3) + 784, 8);
    STFS(R(3) + 788, 7);
    STFS(R(3) + 792, 6);
    R(3) = gm_u32(R(3) + 1192);
    BL(0x8092C6BCu, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(30) + 388;
    R(12) = gm_u32(R(30) + 388);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8092C6D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 388;
    R(4) = sp + 20;
    BL(0x8092C6E0u, hle_assignToNW4RCamera__Q23EGG12LookAtCameraFRQ34nw4r3g3d6Camera);
    R(3) = 0x80350000u;
    { uint32_t ea_ = (R(31) + 128); FU(4) = ld64(base, ea_); }
    R(5) = R(3) + 1248;
    R(3) = ld16(base, (R(3) + 1248));
    R(0) = ld16(base, (R(5) + 12));
    gm_set_u32(sp + 44, R(0));
    R(4) = ld16(base, (R(5) + 14));
    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 52, R(4));
    FS(3, F(0) - F(4));
    R(0) = ld16(base, (R(5) + 2));
    { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 44, R(3));
    FS(2, F(0) - F(4));
    gm_set_u32(sp + 52, R(0));
    { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
    FS(1, F(1) - F(4));
    STFS(sp + 32, 3);
    FS(0, F(0) - F(4));
    STFS(sp + 36, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    BL(0x8092C740u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, sp + 36);
        R(5) = 0x80430000u;
        LFS(0, sp + 32);
        R(3) = R(30) + 524;
        R(5) = gm_u32(R(5) - 23424);
        R(4) = 1;
        FS(0, F(1) / F(0));
        LFS(3, sp + 24);
        R(5) = gm_u32(R(5) + 0);
        { uint32_t ea_ = (R(31) + 152); FU(6) = ld64(base, ea_); }
        R(0) = ld16(base, (R(5) + 6));
        gm_set_u32(sp + 52, R(0));
        FS(2, F(3) * F(0));
        LFS(4, R(31) + 140);
        { uint32_t ea_ = (R(31) + 128); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
        FU(5) = fctiw_bits(F(2), 1);
        FS(2, F(0) - F(1));
        LFS(0, R(31) + 88);
        { uint32_t ea_ = sp + 56; st64(base, ea_, FU(5)); }
        LFS(1, R(31) + 4);
        R(0) = gm_u32(sp + 60);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (v_ >> 2); }
        { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 44, R(0));
        { uint32_t ea_ = sp + 40; FU(5) = ld64(base, ea_); }
        FS(5, F(5) - F(6));
        FS(31, F(4) * F(5));
        FS(2, F(2) - F(31));
        FU(4) = FU(31);
        FS(30, F(0) * F(2));
        FU(2) = FU(30);
        BL(0x8092C7D0u, hle_fn_802D1210);
        FU(2) = FU(30);
        LFS(1, R(31) + 4);
        FU(4) = FU(31);
        LFS(3, sp + 24);
        R(3) = R(30) + 796;
        R(4) = 1;
        BL(0x8092C7ECu, hle_fn_802D1210);
    } else {
        R(0) = ld16(base, (R(30) + 576));
        LFS(1, sp + 36);
        R(3) = R(0) | 0x1u;
        R(0) = ld16(base, (R(30) + 848));
        LFS(0, sp + 32);
        R(0) = R(0) | 0x1u;
        STFS(R(30) + 532, 0);
        st16(base, (R(30) + 576), R(3));
        STFS(R(30) + 536, 1);
        STFS(R(30) + 804, 0);
        st16(base, (R(30) + 848), R(0));
        STFS(R(30) + 808, 1);
    }
    R(3) = R(30) + 524;
    NV_R(29, WC_DATA_EBD0);
    LFS(1, R(29) + 8);
    BL(0x8092C834u, hle_fn_802C6C70);
    R(0) = gm_u32(sp + 20);
    R(3) = R(30) + 524;
    gm_set_u32(sp + 12, R(0));
    R(4) = sp + 12;
    R(12) = gm_u32(R(30) + 580);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8092C854u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 3;
    BL(0x8092C85Cu, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(30) + 660;
    R(12) = gm_u32(R(30) + 660);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8092C874u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 660;
    R(4) = sp + 20;
    BL(0x8092C880u, hle_assignToNW4RCamera__Q23EGG12LookAtCameraFRQ34nw4r3g3d6Camera);
    LFS(1, R(29) + 8);
    R(3) = R(30) + 796;
    BL(0x8092C88Cu, hle_fn_802C6C70);
    R(0) = gm_u32(sp + 20);
    R(3) = R(30) + 796;
    gm_set_u32(sp + 8, R(0));
    R(4) = sp + 8;
    R(12) = gm_u32(R(30) + 852);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8092C8ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
    BL(0x8092C8B4u, hle_GetCameraByID__Fi);
    NV_R(29, 0x80430000u);
    gm_set_u32(sp + 16, R(3));
    R(3) = gm_u32(VIDEO_P);
    { uint32_t ea_ = (R(31) + 128); FU(1) = ld64(base, ea_); }
    R(3) = gm_u32(R(3) + 0);
    LFS(31, R(31) + 4);
    R(0) = ld16(base, (R(3) + 6));
    gm_set_u32(sp + 44, R(0));
    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
    FS(30, F(0) - F(1));
    BL(0x8092C8E0u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(29) - 23424);
        { uint32_t ea_ = (R(31) + 128); FU(1) = ld64(base, ea_); }
        R(3) = gm_u32(R(3) + 0);
        R(0) = ld16(base, (R(3) + 4));
        gm_set_u32(sp + 52, R(0));
        { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
        FS(4, F(0) - F(1));
    } else {
        R(3) = gm_u32(R(29) - 23424);
        R(4) = 0x80430000u;
        { uint32_t ea_ = (R(31) + 128); FU(1) = ld64(base, ea_); }
        R(3) = gm_u32(R(3) + 0);
        LFS(2, R(4) - 30896);
        R(0) = ld16(base, (R(3) + 4));
        gm_set_u32(sp + 44, R(0));
        { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        FS(1, F(0) * F(2));
        BL(0x8092C934u, __cvt_fp2unsigned_802DCC4C);
        gm_set_u32(sp + 52, R(3));
        { uint32_t ea_ = (R(31) + 128); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
        FS(4, F(0) - F(1));
    }
    FU(1) = FU(30);
    R(3) = R(30) + 932;
    FU(2) = FU(31);
    FU(3) = FU(31);
    BL(0x8092C958u, hle_setVolume__Q23EGG12ProjectOrthoFffff);
    R(3) = 0x80430000u;
    LFS(1, R(31) + 4);
    R(4) = gm_u32(VIDEO_P);
    R(3) = R(30) + 1164;
    { uint32_t ea_ = (R(31) + 128); FU(4) = ld64(base, ea_); }
    FU(2) = FU(1);
    R(5) = gm_u32(R(4) + 0);
    R(4) = ld16(base, (R(5) + 4));
    R(0) = ld16(base, (R(5) + 6));
    gm_set_u32(sp + 44, R(4));
    gm_set_u32(sp + 52, R(0));
    { uint32_t ea_ = sp + 40; FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
    FS(3, F(3) - F(4));
    FS(4, F(0) - F(4));
    BL(0x8092C998u, hle_fn_802BFFF0);
    LFS(2, R(31) + 4);
    R(3) = R(30) + 1164;
    LFS(1, R(31) + 144);
    R(4) = sp + 16;
    LFS(0, R(31) + 96);
    STFS(R(30) + 1128, 2);
    STFS(R(30) + 1132, 2);
    STFS(R(30) + 1136, 1);
    STFS(R(30) + 1140, 2);
    STFS(R(30) + 1144, 2);
    STFS(R(30) + 1148, 2);
    STFS(R(30) + 1152, 2);
    STFS(R(30) + 1156, 0);
    STFS(R(30) + 1160, 2);
    BL(0x8092C9D4u, hle_fn_802C0150);
    R(12) = gm_u32(R(30) + 932);
    R(3) = R(30) + 932;
    R(4) = sp + 16;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8092C9ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1028);
    R(3) = R(30) + 1028;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8092CA00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1028;
    R(4) = sp + 16;
    BL(0x8092CA0Cu, hle_assignToNW4RCamera__Q23EGG12LookAtCameraFRQ34nw4r3g3d6Camera);
}

/* 0x8092CA40: not read further (by use): calls fn_2_1BFE80_8092D630, fn_2_1C10E0_8092E890, playSound__14dWmSeManager_cFii, fn_2_1C1210_8092E9C0; fields + 96, + 1248, + 1252, + 1256, + 1260, + 1264 */
static void wc_2ca40(GM_CTX) {
    I2_FN(0x8092CA40u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    int skip_22 = 0;
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 56);
        int skip_20 = 0;
        int skip_21 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(4), 102) == 0) {
                skip_20 = 1;
            }
            if (!skip_20) {
                if (CMPS(R(4), 103) == 0) {
                    skip_21 = 1;
                }
                if (!skip_21) {
                    skip_22 = 1;
                }
            }
        }
        if (!skip_22) {
            if (!skip_21) {
                if (!skip_20) {
                    BL(0x8092CA8Cu, hle_fn_2_1BFE80);
                } else {
                    BL(0x8092CA94u, hle_fn_2_1C10E0);
                    R(3) = 0x80430000u;
                    R(4) = 58;
                    R(3) = gm_u32(R(3) - 23940);
                    R(5) = 0;
                    R(6) = 0;
                    R(7) = 1;
                    R(8) = 1;
                    BL(0x8092CAB4u, hle_playSound__14dWmSeManager_cFiiRC7mVec3_cii);
                    gm_set_u32(R(30) + 1856, R(3));
                    R(3) = R(30);
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 104);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8092CACCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            } else {
                BL(0x8092CAD4u, hle_fn_2_1C1210);
            }
        }
    }
    if (CMPS(R(31), 81) != 0) {
        if (CMPS(R(31), 56) == 0) {
            R(3) = R(30);
            BL(0x8092CB24u, hle_fn_2_1C02E0);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(0) = 1;
            gm_set_u8(R(30) + 313, (uint8_t)R(0));
            return;
        }
        if (CMPS(R(31), 103) == 0) {
            R(3) = R(30);
            BL(0x8092CB40u, hle_fn_2_1C1260);
            if (CMPS(R(3), 0) == 0) {
                return;
            }
            R(3) = 0x80430000u;
            R(4) = gm_u32(R(30) + 1856);
            R(3) = gm_u32(R(3) - 23940);
            BL(0x8092CB58u, hle_endSound__14dWmSeManager_cFi);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x8092CB6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        if (CMPS(R(31), 126) == 0) {
            LFS(1, R(30) + 1260);
            R(0) = 0;
            LFS(0, R(30) + 1248);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(30) + 1264);
                LFS(0, R(30) + 1252);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(30) + 1268);
                    LFS(0, R(30) + 1256);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 1;
                    }
                }
            }
            if (CMPS(R(0), 0) == 0) {
                return;
            }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x8092CBC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(0) = 1;
        gm_set_u8(R(30) + 313, (uint8_t)R(0));
        return;
    }
    R(0) = gm_u32(R(30) + 1524);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 104);
    ctx->ctr = R(12);
    { ctx->lr = 0x8092CB18u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8092CBF0: not read further (by use): no calls; fields + 1212, + 1216, + 1220, + 1516 */
static void wc_2cbf0(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(3, R(3) + 1212);
    LFS(4, F_0_E0FC);
    R(0) = 1;
    LFS(2, R(3) + 1216);
    LFS(1, R(3) + 1220);
    LFS(0, R(3) + 1516);
    STFS(R(3) + 1548, 4);
    STFS(R(3) + 1568, 4);
    STFS(R(3) + 1552, 3);
    STFS(R(3) + 1556, 2);
    STFS(R(3) + 1560, 1);
    STFS(R(3) + 1564, 0);
    gm_set_u32(R(3) + 1544, R(0));
}

/* 0x8092CC30: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 1212, + 1216, + 1220, + 1588, + 1592, + 1596 */
static void wc_2cc30(GM_CTX) {
    I2_FN(0x8092CC30u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80990000u;
    R(4) = R(5) - 5168;
    NV_R(31, 0x80940000u);
    LFS(0, F_0_711111);
    NV_R(30, R(3));
    LFS(2, R(3) + 1788);
    LFS(1, F_2400);
    LFS(30, R(4) + 4);
    FS(31, F(2) + F(1));
    FS(1, F(0) * F(30));
    BL(0x8092CC80u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) - 7784);
    FS(2, F(31) * F(1));
    FS(1, F(0) * F(30));
    STFS(sp + 40, 2);
    BL(0x8092CC94u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(4, F(31) * F(1));
    R(3) = 0x80940000u;
    LFS(3, F_0_E0FC);
    LFS(1, R(30) + 1216);
    LFS(0, R(30) + 1212);
    FS(5, F(1) + F(4));
    LFS(1, R(30) + 1592);
    FS(6, F(0) + F(3));
    LFS(0, R(30) + 1588);
    FS(7, F(1) + F(4));
    LFS(2, R(30) + 1220);
    FS(8, F(0) + F(3));
    LFS(1, sp + 40);
    LFS(0, R(30) + 1596);
    FS(2, F(2) + F(1));
    STFS(R(30) + 1200, 6);
    FS(0, F(0) + F(1));
    STFS(R(30) + 1204, 5);
    STFS(R(30) + 1208, 2);
    STFS(R(30) + 1576, 8);
    STFS(R(30) + 1580, 7);
    STFS(R(30) + 1584, 0);
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[30].u = ld64(base, ea_); }
    NV_R(31, gm_u32(sp + 60));
    NV_R(30, gm_u32(sp + 56));
    STFS(sp + 36, 4);
    STFS(sp + 32, 3);
    STFS(sp + 20, 6);
    STFS(sp + 24, 5);
    STFS(sp + 28, 2);
    STFS(sp + 8, 8);
    STFS(sp + 12, 7);
    STFS(sp + 16, 0);
}

/* 0x8092CD40: not read further (by use): calls fn_2_1BF480, fn_2_1BF440, fn_2_19A1F0, fn_2_19A210; fields + 1544 */
static void wc_2cd40(GM_CTX) {
    I2_FN(0x8092CD40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1544);
    NV_R(31, gm_u32(AWMPLAYER_P));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_23 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_23 = 1;
        }
        if (!skip_23) {
            R(3) = R(30);
            BL(0x8092CDCCu, hle_fn_2_1BF480);
            return;
        }
    }
    if (!skip_23) {
        BL(0x8092CD7Cu, hle_fn_2_1BF440);
    }
    R(4) = R(31);
    R(3) = sp + 20;
    BL(0x8092CD88u, hle_fn_2_19A1F0);
    LFS(0, sp + 20);
    R(4) = R(31);
    STFS(R(30) + 1212, 0);
    R(3) = sp + 8;
    LFS(0, sp + 24);
    STFS(R(30) + 1216, 0);
    LFS(0, sp + 28);
    STFS(R(30) + 1220, 0);
    BL(0x8092CDACu, hle_fn_2_19A210);
    LFS(0, sp + 8);
    STFS(R(30) + 1588, 0);
    LFS(0, sp + 12);
    STFS(R(30) + 1592, 0);
    LFS(0, sp + 16);
    STFS(R(30) + 1596, 0);
    R(3) = R(30);
    BL(0x8092CDCCu, hle_fn_2_1BF480);
}

/* 0x8092CDF0: not read further (by use): calls fn_2_1BF480, fn_2_1BF440, search__7fBase_cFUi, fn_80160AE0; fields + 0, + 4, + 8, + 96, + 136, + 164 */
static void wc_2cdf0(GM_CTX) {
    I2_FN(0x8092CDF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, WC_RO_E0F8);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1544);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_24 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_24 = 1;
        }
        if (!skip_24) {
            R(3) = R(30);
            BL(0x8092CECCu, hle_fn_2_1BF480);
            return;
        }
    }
    if (!skip_24) {
        BL(0x8092CE2Cu, hle_fn_2_1BF440);
    }
    R(3) = gm_u32(R(30) + 1520);
    BL(0x8092CE34u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        LFS(3, R(3) + 172);
        STFS(sp + 8, 3);
        LFS(2, R(3) + 176);
        STFS(sp + 12, 2);
        LFS(1, R(3) + 180);
        STFS(sp + 16, 1);
        R(3) = gm_u32(R(30) + 1524);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(3) + 0);
            FS(0, F(3) + F(0));
            STFS(sp + 8, 0);
            LFS(0, R(3) + 4);
            FS(0, F(2) + F(0));
            STFS(sp + 12, 0);
            LFS(0, R(3) + 8);
            FS(0, F(1) + F(0));
            STFS(sp + 16, 0);
        }
        R(0) = gm_u8(R(30) + 1572);
        if (CMPS(R(0), 0) == 0) {
            LFS(1, R(31) + 136);
            R(3) = R(30) + 1212;
            LFS(2, R(31) + 164);
            R(4) = sp + 8;
            LFS(3, R(31) + 96);
            BL(0x8092CEA8u, hle_fn_80160AE0);
        } else {
            LFS(0, sp + 8);
            STFS(R(30) + 1212, 0);
            LFS(0, sp + 12);
            STFS(R(30) + 1216, 0);
            LFS(0, sp + 16);
            STFS(R(30) + 1220, 0);
        }
    }
    R(3) = R(30);
    BL(0x8092CECCu, hle_fn_2_1BF480);
}

/* 0x8092CEF0: not read further (by use): calls fn_2_1BF480, fn_2_1BF440, fn_80160AE0; fields + 1524, + 1544, + 1820 */
static void wc_2cef0(GM_CTX) {
    I2_FN(0x8092CEF0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1544);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_25 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_25 = 1;
        }
        if (!skip_25) {
            R(3) = R(31);
            BL(0x8092CFA4u, hle_fn_2_1BF480);
            return;
        }
    }
    if (!skip_25) {
        BL(0x8092CF20u, hle_fn_2_1BF440);
    }
    R(4) = gm_u32(R(31) + 1524);
    if (CMPS(R(4), 0) != 0) {
        R(5) = gm_u32(R(31) + 1820);
        if (CMPS(R(5), 0) == 0) {
            R(3) = R(31) + 1212;
            R(5) = WC_DATA_EBD0;
            LFS(1, R(5) + 116);
            LFS(2, R(5) + 120);
            LFS(3, R(5) + 124);
            BL(0x8092CF54u, hle_fn_80160AE0);
        } else {
            LFS(1, R(5) + 0);
            R(3) = R(31) + 1212;
            LFS(2, R(5) + 4);
            LFS(3, R(5) + 8);
            BL(0x8092CF6Cu, hle_fn_80160AE0);
        }
        FU(1) = FU(1) & ~0x8000000000000000ull;
        R(3) = 0x80940000u;
        LFS(0, F_1_19209eM07);
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(31) + 1524, R(0));
            gm_set_u32(R(31) + 1820, R(0));
        }
    }
    R(3) = R(31);
    BL(0x8092CFA4u, hle_fn_2_1BF480);
}

/* 0x8092CFC0: not read further (by use): calls fn_2_1BE2B0_8092BA60, fn_8015F140, fn_801610B0, fn_2_1BF480; fields + 28, + 96, + 152, + 168, + 172, + 176 */
static void wc_2cfc0(GM_CTX) {
    I2_FN(0x8092CFC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, WC_RO_E0F8);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1544);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_26 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_26 = 1;
        }
        if (!skip_26) {
            if (CMPS(R(0), 2) == 0) {
                R(0) = gm_u32(R(3) + 1524);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = WC_DATA_EBD0;
                    R(0) = gm_u8(R(4) + 40);
                    if (CMPS(R(0), 0) != 0) {
                        LFS(0, R(4) + 44);
                        R(0) = 0x43300000u;
                        gm_set_u32(sp + 16, R(0));
                        FU(0) = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = (R(31) + 152); FU(4) = ld64(base, ea_); }
                        LFS(1, R(31) + 96);
                        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
                        LFS(0, R(3) + 1568);
                        R(0) = gm_u32(sp + 12);
                        LFS(2, R(31) + 184);
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(sp + 20, R(0));
                        { uint32_t ea_ = sp + 16; FU(3) = ld64(base, ea_); }
                        FS(3, F(3) - F(4));
                        FS(1, F(1) / F(3));
                        FS(1, F(0) + F(1));
                        STFS(R(3) + 1568, 1);
                        BL(0x8092D100u, hle_fn_2_1BE2B0);
                        STFS(R(30) + 1548, 1);
                    } else {
                        LFS(1, R(31) + 96);
                        R(3) = R(3) + 1548;
                        LFS(2, R(31) + 188);
                        LFS(3, R(31) + 192);
                        LFS(4, R(31) + 172);
                        BL(0x8092D120u, hle_fn_8015F140);
                    }
                    R(4) = gm_u32(R(30) + 1524);
                    R(3) = R(30) + 1552;
                    LFS(1, R(30) + 1548);
                    R(5) = R(30) + 1212;
                    BL(0x8092D134u, fn_801610B0);
                    LFS(1, R(30) + 1548);
                    LFS(0, R(31) + 96);
                    R(3) = WC_DATA_EBD0;
                    LFS(2, R(3) + 28);
                    FS(4, F(1) - F(0));
                    LFS(3, R(30) + 1564);
                    LFS(0, R(31) + 168);
                    FS(2, F(2) - F(3));
                    FU(4) = FU(4) & ~0x8000000000000000ull;
                    FS(1, F(1) * F(2));
                    F(2) = frsp(F(4));
                    FS(1, F(3) + F(1));
                    cr_fcmp(ctx, 0, F(2), F(0));
                    STFS(R(30) + 1516, 1);
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    R(0) = ctx->cr;
                    R(0) = rotl32(R(0), 3) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = 0;
                        gm_set_u32(R(30) + 1524, R(0));
                    }
                }
                R(3) = R(30);
                BL(0x8092D190u, hle_fn_2_1BF480);
                return;
            }
            R(3) = R(30);
            BL(0x8092D190u, hle_fn_2_1BF480);
            return;
        }
    }
    if (!skip_26) {
        BL(0x8092D004u, hle_fn_2_1BF440);
        LFS(1, R(30) + 1516);
        R(3) = WC_DATA_EBD0;
        LFS(0, R(3) + 28);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 2;
            gm_set_u32(R(30) + 1544, R(0));
            R(3) = R(30);
            BL(0x8092D190u, hle_fn_2_1BF480);
            return;
        }
    }
    R(0) = gm_u32(R(30) + 1524);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        BL(0x8092D190u, hle_fn_2_1BF480);
        return;
    }
    LFS(1, R(31) + 96);
    R(3) = R(30) + 1548;
    LFS(2, R(31) + 172);
    LFS(3, R(31) + 176);
    LFS(4, R(31) + 180);
    BL(0x8092D04Cu, hle_fn_8015F140);
    R(4) = gm_u32(R(30) + 1524);
    R(3) = R(30) + 1552;
    LFS(1, R(30) + 1548);
    R(5) = R(30) + 1212;
    BL(0x8092D060u, fn_801610B0);
    LFS(2, R(30) + 1548);
    LFS(1, R(31) + 96);
    LFS(0, R(31) + 168);
    FS(1, F(2) - F(1));
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 3) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x8092D190u, hle_fn_2_1BF480);
        return;
    }
    R(0) = 0;
    gm_set_u32(R(30) + 1524, R(0));
    R(3) = R(30);
    BL(0x8092D190u, hle_fn_2_1BF480);
}

/* 0x8092D1B0: not read further (by use): calls fn_2_1BF440; fields + 4, + 8, + 1200, + 1204, + 1208, + 1212 */
static void wc_2d1b0(GM_CTX) {
    I2_FN(0x8092D1B0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1544);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_27 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_27 = 1;
        }
        if (!skip_27) {
            return;
        }
    }
    if (!skip_27) {
        BL(0x8092D1E0u, hle_fn_2_1BF440);
    }
    LFS(1, R(31) + 1200);
    R(4) = 0x80370000u;
    LFS(2, R(31) + 1528);
    R(3) = R(4) + 32200;
    LFS(0, R(31) + 1212);
    FS(6, F(1) + F(2));
    LFS(3, R(31) + 1204);
    FS(2, F(0) + F(2));
    LFS(1, R(31) + 1532);
    LFS(0, R(31) + 1216);
    FS(5, F(3) + F(1));
    FS(1, F(0) + F(1));
    LFS(3, R(31) + 1208);
    LFS(4, R(31) + 1536);
    LFS(0, R(31) + 1220);
    FS(3, F(3) + F(4));
    STFS(R(31) + 1200, 6);
    FS(0, F(0) + F(4));
    STFS(R(31) + 1204, 5);
    STFS(R(31) + 1208, 3);
    STFS(R(31) + 1212, 2);
    STFS(R(31) + 1216, 1);
    STFS(R(31) + 1220, 0);
    LFS(0, D_80377DC8);
    STFS(R(31) + 1528, 0);
    LFS(0, R(3) + 4);
    STFS(R(31) + 1532, 0);
    LFS(0, R(3) + 8);
    STFS(R(31) + 1536, 0);
}

/* 0x8092D270: not read further (by use): calls fn_2_1BF440, fn_2_1BF480; fields + 1544 */
static void wc_2d270(GM_CTX) {
    I2_FN(0x8092D270u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1544);
    if (CMPS(R(0), 0) == 0) {
        BL(0x8092D294u, hle_fn_2_1BF440);
    }
    R(3) = R(31);
    BL(0x8092D29Cu, hle_fn_2_1BF480);
}

/* 0x8092D2B0: not read further (by use): calls fn_2_1BF480, fn_2_1BF440, search__7fBase_cFUi, fn_80160AE0; fields + 96, + 136, + 164, + 168, + 196, + 268 */
static void wc_2d2b0(GM_CTX) {
    I2_FN(0x8092D2B0u);
    NV_R(31, WC_RO_E0F8);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1544);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_28 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_28 = 1;
        }
        if (!skip_28) {
            R(3) = R(30);
            BL(0x8092D374u, hle_fn_2_1BF480);
            return;
        }
    }
    if (!skip_28) {
        BL(0x8092D2ECu, hle_fn_2_1BF440);
    }
    R(3) = gm_u32(R(30) + 1520);
    BL(0x8092D2F4u, hle_search__7fBase_cFUi);
    R(4) = gm_u32(R(30) + 1524);
    if (CMPS(R(4), 0) != 0) {
        LFS(2, R(3) + 268);
        LFS(0, R(31) + 168);
        FU(1) = FU(2) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(2, R(31) + 164);
            LFS(3, R(31) + 96);
        } else {
            LFS(0, R(31) + 136);
            FS(3, F(0) * F(2));
        }
        LFS(1, R(31) + 196);
        R(3) = R(30) + 1212;
        BL(0x8092D344u, hle_fn_80160AE0);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        LFS(0, R(31) + 168);
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(30) + 1524, R(0));
        }
    }
    R(3) = R(30);
    BL(0x8092D374u, hle_fn_2_1BF480);
}

/* 0x8092D390: not read further (by use): calls fn_2_1BF480, fn_80160AE0; fields + 1524, + 1544, + 1552, + 1556, + 1560, + 1820 */
static void wc_2d390(GM_CTX) {
    I2_FN(0x8092D390u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1544);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_29 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_29 = 1;
        }
        if (!skip_29) {
            R(3) = R(31);
            BL(0x8092D490u, hle_fn_2_1BF480);
            return;
        }
    }
    if (!skip_29) {
        R(0) = 1;
        gm_set_u32(R(3) + 1544, R(0));
    }
    R(0) = gm_u32(R(3) + 1524);
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(3) + 1820);
        if (CMPS(R(5), 0) == 0) {
            LFS(0, R(3) + 1560);
            R(5) = WC_DATA_EBD0;
            LFS(2, R(3) + 1556);
            LFS(1, R(3) + 1552);
            R(4) = sp + 20;
            STFS(sp + 20, 1);
            R(3) = R(3) + 1212;
            LFS(1, R(5) + 128);
            STFS(sp + 24, 2);
            LFS(2, R(5) + 132);
            STFS(sp + 28, 0);
            LFS(3, R(5) + 136);
            BL(0x8092D414u, hle_fn_80160AE0);
        } else {
            LFS(0, R(3) + 1560);
            R(4) = sp + 8;
            LFS(1, R(3) + 1556);
            LFS(2, R(3) + 1552);
            R(3) = R(3) + 1212;
            STFS(sp + 8, 2);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            LFS(1, R(5) + 0);
            LFS(2, R(5) + 4);
            LFS(3, R(5) + 8);
            BL(0x8092D448u, hle_fn_80160AE0);
        }
        FU(1) = FU(1) & ~0x8000000000000000ull;
        R(3) = 0x80940000u;
        LFS(0, F_1_19209eM07);
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(31) + 1820, R(0));
            gm_set_u32(R(31) + 1540, R(0));
            gm_set_u32(R(31) + 1524, R(0));
            gm_set_u32(R(31) + 1520, R(0));
            gm_set_u8(R(31) + 1572, (uint8_t)R(0));
            gm_set_u32(R(31) + 1544, R(0));
        }
    }
    R(3) = R(31);
    BL(0x8092D490u, hle_fn_2_1BF480);
}

/* 0x8092D4B0: not read further (by use): calls fn_2_1BF480, fn_2_1BF440, fn_2_1BE2B0_8092BA60, fn_8015F140; fields + 40, + 44, + 96, + 152, + 168, + 172 */
static void wc_2d4b0(GM_CTX) {
    I2_FN(0x8092D4B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, WC_RO_E0F8);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1544);
    NV_R(30, gm_u32(AWMPLAYER_P));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_30 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_30 = 1;
        }
        if (!skip_30) {
            R(3) = R(29);
            BL(0x8092D608u, hle_fn_2_1BF480);
            return;
        }
    }
    if (!skip_30) {
        BL(0x8092D4F8u, hle_fn_2_1BF440);
    }
    R(0) = gm_u32(R(29) + 1524);
    if (CMPS(R(0), 0) != 0) {
        R(3) = WC_DATA_EBD0;
        R(0) = gm_u8(R(3) + 40);
        if (CMPS(R(0), 0) != 0) {
            LFS(0, R(3) + 44);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 32, R(0));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = (R(31) + 152); FU(4) = ld64(base, ea_); }
            LFS(1, R(31) + 96);
            { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
            LFS(0, R(29) + 1568);
            R(0) = gm_u32(sp + 28);
            LFS(2, R(31) + 184);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 36, R(0));
            { uint32_t ea_ = sp + 32; FU(3) = ld64(base, ea_); }
            FS(3, F(3) - F(4));
            FS(1, F(1) / F(3));
            FS(1, F(0) + F(1));
            STFS(R(29) + 1568, 1);
            BL(0x8092D560u, hle_fn_2_1BE2B0);
            STFS(R(29) + 1548, 1);
        } else {
            LFS(1, R(31) + 96);
            R(3) = R(29) + 1548;
            LFS(2, R(31) + 188);
            LFS(3, R(31) + 192);
            LFS(4, R(31) + 172);
            BL(0x8092D580u, hle_fn_8015F140);
        }
        R(4) = R(30);
        R(3) = sp + 8;
        BL(0x8092D58Cu, hle_fn_2_19A1F0);
        LFS(1, R(29) + 1548);
        R(3) = R(29) + 1552;
        R(4) = sp + 8;
        R(5) = R(29) + 1212;
        BL(0x8092D5A0u, fn_801610B0);
        LFS(1, R(29) + 1548);
        R(3) = 0x80990000u;
        LFS(0, R(31) + 96);
        LFS(2, F_2400);
        FS(4, F(1) - F(0));
        LFS(3, R(29) + 1564);
        LFS(0, R(31) + 168);
        FS(2, F(2) - F(3));
        FU(4) = FU(4) & ~0x8000000000000000ull;
        FS(1, F(1) * F(2));
        F(2) = frsp(F(4));
        FS(1, F(3) + F(1));
        cr_fcmp(ctx, 0, F(2), F(0));
        STFS(R(29) + 1516, 1);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(29) + 1540, R(0));
            gm_set_u32(R(29) + 1524, R(0));
            gm_set_u32(R(29) + 1520, R(0));
            gm_set_u8(R(29) + 1572, (uint8_t)R(0));
            gm_set_u32(R(29) + 1544, R(0));
        }
    }
    R(3) = R(29);
    BL(0x8092D608u, hle_fn_2_1BF480);
}

/* 0x8092D630: not read further (by use): calls fn_2_1C0A00_8092E1B0, fn_80100200, fn_2_1C0210_8092D9C0, fn_2_1C1280_8092EA30; fields + 4, + 8, + 76, + 80, + 156, + 160 */
static void wc_2d630(GM_CTX) {
    I2_FN(0x8092D630u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    R(5) = 0x80430000u;
    R(4) = 0x10000u;
    NV_R(27, gm_u32(AWMMAP_P));
    NV_R(31, WC_RO_E0F8);
    R(6) = 0x80430000u;
    R(5) = gm_u32(R(27) + 13196);
    R(0) = R(4) + 25880;
    LFS(2, R(31) + 200);
    NV_R(30, R(3));
    R(0) = ((int32_t)R(5) * (int32_t)R(0));
    NV_R(28, gm_u32(AWMPLAYER_P));
    LFS(1, R(31) + 204);
    NV_R(26, 0);
    LFS(0, R(31) + 4);
    STFS(sp + 56, 2);
    STFS(sp + 60, 2);
    NV_R(29, R(27) + R(0));
    STFS(sp + 64, 1);
    STFS(R(3) + 1624, 2);
    STFS(R(3) + 1628, 2);
    STFS(R(3) + 1632, 1);
    STFS(sp + 44, 1);
    STFS(sp + 48, 1);
    STFS(sp + 52, 2);
    STFS(R(3) + 1636, 1);
    STFS(R(3) + 1640, 1);
    STFS(R(3) + 1644, 2);
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    STFS(R(3) + 1672, 2);
    STFS(R(3) + 1676, 1);
    STFS(R(3) + 1680, 0);
    STFS(sp + 20, 1);
    STFS(sp + 24, 2);
    STFS(sp + 28, 0);
    STFS(R(3) + 1684, 1);
    STFS(R(3) + 1688, 2);
    STFS(R(3) + 1692, 0);
    for (;;) {
        R(0) = gm_u32(R(29) + 13216);
        if (CMPS(R(26), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(30);
        R(4) = R(26);
        BL(0x8092D6F4u, hle_fn_2_1C0A00);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(27);
            R(5) = R(26);
            R(3) = sp + 8;
            BL(0x8092D70Cu, hle_fn_80100200);
            LFS(0, sp + 16);
            R(3) = R(30);
            LFS(1, sp + 12);
            R(4) = sp + 92;
            LFS(2, sp + 8);
            STFS(sp + 92, 2);
            STFS(sp + 96, 1);
            STFS(sp + 100, 0);
            BL(0x8092D730u, hle_fn_2_1C0210);
        }
        NV_R(26, R(26) + 1);
    }
    R(3) = R(30);
    BL(0x8092D748u, hle_fn_2_1C1280);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_31 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(27) + 13196);
        R(4) = sp + 68;
        R(0) = ((int32_t)R(0) * 3064);
        R(3) = R(27) + R(0);
        R(3) = R(3) + 416;
        BL(0x8092D768u, fn_800F1040);
        R(0) = gm_u32(R(27) + 13196);
        R(4) = sp + 80;
        R(0) = ((int32_t)R(0) * 3064);
        R(3) = R(27) + R(0);
        R(3) = R(3) + 416;
        BL(0x8092D780u, fn_800F1160);
        R(3) = R(30);
        R(4) = sp + 80;
        BL(0x8092D78Cu, hle_fn_2_1C0210);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24160);
        R(3) = gm_u32(R(3) + 668);
        R(0) = gm_u32(R(3) + 8);
        if (CMPS(R(0), 2) != 0) {
            if (CMPS(R(0), 4) != 0) {
                skip_31 = 1;
            }
        }
        if (!skip_31) {
            LFS(0, sp + 84);
            STFS(R(30) + 1640, 0);
            LFS(0, sp + 72);
            STFS(R(30) + 1628, 0);
        }
    }
    R(3) = R(30);
    BL(0x8092D7C4u, hle_fn_2_1C12F0);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 4);
        STFS(R(30) + 1640, 0);
        STFS(R(30) + 1628, 0);
    }
    LFS(5, R(30) + 1624);
    LFS(4, R(30) + 1628);
    NV_R(29, WC_DATA_EBD0);
    LFS(3, R(30) + 1632);
    R(4) = R(30) + 1624;
    LFS(2, R(30) + 1636);
    R(5) = R(30) + 1636;
    LFS(1, R(30) + 1640);
    LFS(0, R(30) + 1644);
    STFS(R(30) + 1648, 5);
    STFS(R(30) + 1652, 4);
    STFS(R(30) + 1656, 3);
    STFS(R(30) + 1660, 2);
    STFS(R(30) + 1664, 1);
    STFS(R(30) + 1668, 0);
    R(3) = gm_u32(R(28) + 668);
    LFS(1, R(29) + 76);
    R(12) = gm_u32(R(3) + 4);
    LFS(2, R(29) + 80);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8092D834u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u32(R(30) + 1696, R(0));
    R(4) = 0x80370000u;
    R(3) = R(30);
    LFS(0, D_80377DC8);
    R(4) = R(4) + 32200;
    STFS(R(30) + 1700, 0);
    LFS(0, R(4) + 4);
    STFS(R(30) + 1704, 0);
    LFS(0, R(4) + 8);
    STFS(R(30) + 1708, 0);
    BL(0x8092D864u, hle_fn_2_1C0AF0);
    LFS(0, R(31) + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(30) + 1644);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(29) + 160);
            FS(0, F(1) - F(0));
            STFS(R(30) + 1644, 0);
        }
    }
    LFS(0, R(31) + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        LFS(0, R(30) + 1632);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 0)) {
            R(3) = WC_DATA_EBD0;
            LFS(0, R(3) + 160);
            FS(0, F(1) + F(0));
            STFS(R(30) + 1632, 0);
        }
    }
    LFS(1, R(30) + 1624);
    LFS(0, R(31) + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(30) + 1624, 0);
    }
    LFS(1, R(30) + 1636);
    LFS(0, R(31) + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + 1636, 0);
    }
    LFS(1, R(30) + 1628);
    LFS(0, R(31) + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(30) + 1628, 0);
    }
    LFS(1, R(30) + 1640);
    LFS(0, R(31) + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + 1640, 0);
    }
    LFS(1, R(30) + 1636);
    R(3) = WC_DATA_EBD0;
    LFS(0, R(3) + 156);
    if (wm_fle(GM_PASS, 1, 0)) {
        STFS(R(30) + 1636, 0);
    }
    LFS(1, R(30) + 1624);
    R(3) = WC_DATA_EBD0;
    LFS(0, R(3) + 156);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(R(30) + 1624, 0);
    }
    LFS(1, R(30) + 1644);
    R(3) = WC_DATA_EBD0;
    LFS(0, R(3) + 160);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    if (wm_fge(GM_PASS, 1, 0)) {
        STFS(R(30) + 1644, 0);
    }
    LFS(1, R(30) + 1632);
    R(3) = WC_DATA_EBD0;
    LFS(0, R(3) + 160);
    if (wm_fle(GM_PASS, 1, 0)) {
        STFS(R(30) + 1632, 0);
    }
    R(3) = 0x80430000u;
    R(4) = 6;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x8092D99Cu, fn_8019CA00);
    R(11) = sp + 128;
    R(3) = 1;
}

/* 0x8092D9C0: not read further (by use): calls fn_800F9CD0, fn_80238540; fields + 0, + 4, + 8, + 1624, + 1632, + 1636 */
static void wc_2d9c0(GM_CTX) {
    I2_FN(0x8092D9C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = sp + 8;
    BL(0x8092D9E4u, hle_fn_800F9CD0);
    R(4) = 0x80940000u;
    R(3) = R(31);
    LFS(0, F_0_E0FC);
    R(4) = 1;
    STFS(sp + 16, 0);
    R(5) = 0;
    BL(0x8092DA00u, fn_80238540);
    R(3) = sp + 8;
    R(4) = 1;
    R(5) = 0;
    BL(0x8092DA10u, fn_80238540);
    LFS(1, R(30) + 1624);
    LFS(0, R(31) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(30) + 1624, 0);
    }
    LFS(1, R(30) + 1632);
    LFS(0, R(31) + 8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + 1632, 0);
        LFS(0, R(31) + 4);
        STFS(R(30) + 1628, 0);
    }
    LFS(1, R(30) + 1636);
    LFS(0, R(31) + 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + 1636, 0);
    }
    LFS(1, R(30) + 1644);
    LFS(0, R(31) + 8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(30) + 1644, 0);
        LFS(0, R(31) + 4);
        STFS(R(30) + 1640, 0);
    }
}

/* 0x8092DA90: not read further (by use): calls fn_2_1C0C10_8092E3C0, fn_2_1C0D90_8092E540, fn_2_1C04E0_8092DC90, fn_2_1C0EB0_8092E660; fields + 164, + 1696, + 1788, + 1824, + 9112 */
static void wc_2da90(GM_CTX) {
    I2_FN(0x8092DA90u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1696);
    if (CMPU(R(0), 0x7u) > 0) {
        R(3) = 0;
        return;
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = WC_DATA_EF34;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(4);
    switch (ctx->ctr) {                    /* (the jump table: CTR = the case's address) */
    case 0x8092DACCu: {
        R(4) = 0x80370000u;
        LFS(0, D_80377DC8);
        R(4) = R(4) + 32200;
        STFS(R(3) + 1712, 0);
        LFS(0, R(4) + 4);
        STFS(R(3) + 1716, 0);
        LFS(0, R(4) + 8);
        STFS(R(3) + 1720, 0);
        BL(0x8092DAF0u, hle_fn_2_1C0C10);
        R(0) = 1;
        gm_set_u32(R(31) + 1696, R(0));
        R(3) = 0;
        return;
    }
    case 0x8092DAFCu: {
        BL(0x8092DB00u, hle_fn_2_1C0D90);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = 2;
        gm_set_u32(R(31) + 1696, R(0));
        R(3) = 0;
        return;
    }
    case 0x8092DB14u: {
        R(4) = 0x809A0000u;
        R(7) = gm_u32(WC_BSS_2398);
        R(0) = gm_u8(R(7) + 1297);
        if (CMPS(R(0), 0) == 0) {
            R(6) = gm_u8(R(7) + 1301);
            R(5) = gm_u8(R(7) + 1300);
            R(4) = gm_u8(R(7) + 1298);
            R(0) = gm_u8(R(7) + 1299);
            R(5) = R(6) | R(5);
            R(0) = R(4) | R(0);
            R(0) = R(5) | R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 3;
                gm_set_u32(R(3) + 1696, R(0));
            }
        }
        R(3) = 0x809A0000u;
        R(0) = 15;
        R(3) = gm_u32(R(3) + 9112);
        gm_set_u8(R(3) + 1276, (uint8_t)R(0));
        R(3) = 0;
        return;
    }
    case 0x8092DB64u: {
        R(0) = 0;
        gm_set_u32(R(3) + 1540, R(0));
        BL(0x8092DB70u, hle_fn_2_1C04E0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = 4;
        gm_set_u32(R(31) + 1696, R(0));
        R(3) = R(31);
        BL(0x8092DB88u, hle_fn_2_1C0EB0);
        R(3) = 0;
        return;
    }
    case 0x8092DB8Cu: {
        BL(0x8092DB90u, hle_fn_2_1C0F80);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = R(31) + 1700;
        BL(0x8092DBA0u, PSVECMag_801C14C0);
        R(4) = 0x80940000u;
        LFS(2, F_2);
        R(3) = WC_DATA_EBD0;
        LFS(0, R(31) + 1788);
        FS(0, F(2) * F(0));
        FS(0, F(0) / F(1));
        FU(0) = FU(0) & ~0x8000000000000000ull;
        F(0) = frsp(F(0));
        STFS(R(31) + 1852, 0);
        R(0) = gm_u8(R(3) + 164);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0x80940000u;
            LFS(0, F_0_E0FC);
            STFS(R(31) + 1852, 0);
        }
        NV_R(30, 0x809A0000u);
        R(3) = gm_u32(WC_BSS_2398);
        BL(0x8092DBECu, hle_fn_2_1C38F0);
        R(3) = gm_u32(R(30) + 9112);
        BL(0x8092DBF4u, hle_fn_2_1C3970);
        R(0) = 5;
        gm_set_u32(R(31) + 1696, R(0));
        R(3) = 0;
        return;
    }
    case 0x8092DC00u: {
        BL(0x8092DC04u, hle_fn_2_1C0680);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = 20;
        R(0) = 6;
        gm_set_u32(R(31) + 1824, R(3));
        gm_set_u32(R(31) + 1696, R(0));
        R(3) = 0;
        return;
    }
    case 0x8092DC20u: {
        R(4) = gm_u32(R(3) + 1824);
        if (CMPS(R(4), 0) > 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 1824, R(0));
        }
        R(0) = gm_u32(R(3) + 1824);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0;
            return;
        }
        R(4) = 0x809A0000u;
        R(4) = gm_u32(R(4) + 9112);
        R(0) = gm_u8(R(4) + 1297);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0;
            return;
        }
        R(0) = 7;
        gm_set_u32(R(3) + 1696, R(0));
        R(3) = 0;
        return;
    }
    case 0x8092DC60u: {
        R(3) = 1;
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
}

/* 0x8092DC90: not read further (by use): calls fn_2_1C1010_8092E7C0, fn_2_1C0790_8092DF40, fn_8019CC70; fields + 1632, + 1644, + 1700, + 1704, + 1708 */
static void wc_2dc90(GM_CTX) {
    I2_FN(0x8092DC90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    R(6) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(0) = gm_u32(GAMEKEY_P);
    R(4) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(4) = R(0) + R(4);
    R(4) = gm_u32(R(4) + 4);
    R(5) = gm_u32(R(4) + 28);
    R(4) = R(5) & 0x800u;
    CR0(ctx, R(4));
    if (CR_BIT(ctx, 2)) {
        R(4) = R(5) & 0x200u;
        CR0(ctx, R(4));
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(4) = gm_u8(R(4) - 23987);
            R(5) = WC_DATA_EBD0;
            LFS(0, R(3) + 1708);
            LFS(1, R(3) + 1704);
            cr_cmp_u(ctx, 0, R(4), 0x6u);
            LFS(2, R(3) + 1700);
            STFS(sp + 32, 2);
            LFS(2, R(5) + 112);
            STFS(sp + 12, 1);
            STFS(sp + 28, 0);
            if (CR_BIT(ctx, 2)) {
                R(4) = 0x80940000u;
                LFS(2, F_4);
            }
            R(4) = rotl32(R(6), 2) & 0xFFFFFFFCu;
            R(4) = R(0) + R(4);
            R(4) = gm_u32(R(4) + 4);
            R(4) = gm_u32(R(4) + 20);
            R(4) = R(4) & 0x2u;
            CR0(ctx, R(4));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(3) + 1708);
                FS(0, F(0) - F(2));
                STFS(R(3) + 1708, 0);
            }
            R(4) = 0x80430000u;
            R(4) = gm_u32(R(4) - 23452);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(0) + R(4);
            R(4) = gm_u32(R(4) + 4);
            R(4) = gm_u32(R(4) + 20);
            R(4) = R(4) & 0x1u;
            CR0(ctx, R(4));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(3) + 1708);
                FS(0, F(0) + F(2));
                STFS(R(3) + 1708, 0);
            }
            R(4) = 0x80430000u;
            R(4) = gm_u32(R(4) - 23452);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(0) + R(4);
            R(4) = gm_u32(R(4) + 4);
            R(4) = gm_u32(R(4) + 20);
            R(4) = R(4) & 0x8u;
            CR0(ctx, R(4));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(3) + 1700);
                R(4) = WC_DATA_EBD0;
                LFS(0, R(4) + 108);
                FS(0, F(1) - F(0));
                STFS(R(3) + 1700, 0);
            }
            R(4) = 0x80430000u;
            R(4) = gm_u32(R(4) - 23452);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(4) = R(0) + R(4);
            R(4) = gm_u32(R(4) + 4);
            R(0) = gm_u32(R(4) + 20);
            R(0) = R(0) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(3) + 1700);
                R(4) = WC_DATA_EBD0;
                LFS(0, R(4) + 108);
                FS(0, F(1) + F(0));
                STFS(R(3) + 1700, 0);
            }
            LFS(1, R(3) + 1644);
            LFS(0, R(3) + 1632);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x8092DDFCu, hle_fn_2_1C1010);
                STFS(R(31) + 1704, 1);
            }
            R(3) = R(31);
            R(4) = 15;
            BL(0x8092DE0Cu, hle_fn_2_1C0790);
            R(4) = 0x809A0000u;
            R(4) = gm_u32(R(4) + 9112);
            gm_set_u8(R(4) + 1276, (uint8_t)R(3));
            R(3) = 0;
            return;
        }
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x8092DCE0u, hle_fn_8019CC70);
    R(3) = 1;
}

/* 0x8092DE30: not read further (by use): calls PSVECMag_801C14C0; fields + 4, + 8, + 92, + 1700, + 1704, + 1708 */
static void wc_2de30(GM_CTX) {
    I2_FN(0x8092DE30u);
    gptr sp = gm_frame_sp;
    R(4) = WC_DATA_EBD0;
    NV_R(31, WC_RO_E0F8);
    NV_R(30, R(3));
    { uint32_t ea_ = (R(31) + 8); FU(4) = ld64(base, ea_); }
    LFS(0, R(4) + 104);
    LFS(3, R(3) + 1708);
    F(5) = F(4) - F(0);
    LFS(2, R(3) + 1704);
    LFS(0, R(3) + 1700);
    LFS(1, R(3) + 1784);
    F(5) = frsp(F(5));
    FS(3, F(3) * F(5));
    FS(2, F(2) * F(5));
    FS(5, F(0) * F(5));
    STFS(R(3) + 1708, 3);
    STFS(R(3) + 1700, 5);
    STFS(R(3) + 1704, 2);
    LFS(0, R(4) + 104);
    STFS(sp + 8, 5);
    F(0) = F(4) - F(0);
    STFS(sp + 12, 2);
    F(0) = F(1) * F(0);
    STFS(sp + 16, 3);
    F(0) = frsp(F(0));
    STFS(R(3) + 1788, 0);
    R(3) = R(3) + 1700;
    BL(0x8092DEB8u, PSVECMag_801C14C0);
    LFS(0, R(31) + 92);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        LFS(2, R(30) + 1784);
        LFS(1, R(30) + 1788);
        LFS(0, R(30) + 1852);
        FS(1, F(2) - F(1));
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        if (wm_fle(GM_PASS, 1, 0)) {
            R(3) = 0x80370000u;
            LFS(0, R(31) + 4);
            LFS(1, D_80377DC8);
            R(4) = R(3) + 32200;
            STFS(R(30) + 1700, 1);
            R(3) = 1;
            LFS(1, R(4) + 4);
            STFS(R(30) + 1704, 1);
            LFS(1, R(4) + 8);
            STFS(R(30) + 1708, 1);
            STFS(R(30) + 1788, 0);
            return;
        }
    }
    R(3) = 0;
}

/* 0x8092DF40: not read further (by use): no calls; fields + 1624, + 1628, + 1632, + 1636, + 1640, + 1644 */
static void wc_2df40(GM_CTX) {
    GM_FN(0x8092DF40u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    LFS(3, R(3) + 1700);
    LFS(0, R(3) + 1636);
    LFS(1, R(3) + 1708);
    LFS(2, R(3) + 1704);
    cr_fcmp(ctx, 0, F(3), F(0));
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    if (CR_BIT(ctx, 1)) {
        STFS(R(3) + 1700, 0);
    }
    LFS(1, sp + 8);
    LFS(0, R(3) + 1624);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 1700, 0);
    }
    LFS(1, sp + 16);
    LFS(0, R(3) + 1644);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 1708, 0);
    }
    LFS(1, sp + 16);
    LFS(0, R(3) + 1632);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(3) + 1708, 0);
    }
    LFS(1, R(3) + 1700);
    LFS(0, R(3) + 1636);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = R(4) & 0xF7u;
        CR0(ctx, R(4));
    }
    LFS(1, R(3) + 1700);
    LFS(0, R(3) + 1624);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = R(4) & 0xFBu;
        CR0(ctx, R(4));
    }
    LFS(1, R(3) + 1708);
    LFS(0, R(3) + 1632);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = R(4) & 0xFDu;
        CR0(ctx, R(4));
    }
    LFS(1, R(3) + 1708);
    LFS(0, R(3) + 1644);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = R(4) & 0xFEu;
    }
    LFS(1, R(3) + 1632);
    LFS(0, R(3) + 1644);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, sp + 12);
        LFS(0, R(3) + 1640);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(3) + 1704, 0);
        }
        LFS(1, sp + 12);
        LFS(0, R(3) + 1628);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(3) + 1704, 0);
        }
    }
    R(3) = R(4);
}

/* 0x8092E040: not read further (by use): calls fn_800F56B0, strncmp, GetCourseNoFromPointName__6dWm, IsCourseOpened__6dWmLibFii */
static void wc_2e040(GM_CTX) {
    I2_FN(0x8092E040u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(5) = 0x80430000u;
    R(3) = 0x10000u;
    R(5) = gm_u32(R(5) - 24180);
    R(0) = R(3) + 25880;
    R(3) = gm_u32(R(5) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(5) + R(0);
    R(3) = R(3) + 13204;
    BL(0x8092E078u, hle_fn_800F56B0);
    NV_R(29, R(3));
    NV_R(28, WC_DATA_EBBC);
    NV_R(26, 0);
    NV_R(30, 0x80430000u);
    NV_R(31, 0x80990000u);
    for (;;) {
        R(0) = gm_u32(R(31) - 5176);
        if (CMPS(R(26), R(0)) >= 0) break;
        GM_LOOP();
        NV_R(27, gm_u32(R(28) + 0));
        R(3) = R(29);
        R(5) = 4;
        R(4) = R(27);
        BL(0x8092E0A8u, hle_strncmp);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(27);
            BL(0x8092E0B8u, hle_GetCourseNoFromPointName__6dWmLibFPCc);
            R(4) = R(3);
            R(3) = gm_u8(R(30) - 23987);
            BL(0x8092E0C4u, hle_IsCourseOpened__6dWmLibFii);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 1;
                R(11) = sp + 32;
                return;
            }
        }
        NV_R(28, R(28) + 4);
        NV_R(26, R(26) + 1);
    }
    R(3) = 0;
    R(11) = sp + 32;
}

/* 0x8092E110: not read further (by use): calls fn_2_1C0890_8092E040; fields + 13216 */
static void wc_2e110(GM_CTX) {
    I2_FN(0x8092E110u);
    R(5) = 0x80430000u;
    R(4) = 0x10000u;
    R(0) = R(4) + 25880;
    NV_R(30, 0);
    NV_R(29, 0);
    NV_R(28, R(3));
    R(5) = gm_u32(R(5) - 24180);
    R(3) = gm_u32(R(5) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    NV_R(31, R(5) + R(0));
    for (;;) {
        R(0) = gm_u32(R(31) + 13216);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(28);
        R(4) = R(29);
        BL(0x8092E164u, hle_fn_2_1C0890);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
            break;
        }
        NV_R(29, R(29) + 1);
    }
    R(3) = R(30);
}

/* 0x8092E1B0: not read further (by use): calls fn_800F56B0, fn_2_1C0890_8092E040, fn_800F9970, fn_800F57A0; fields + 13196 */
static void wc_2e1b0(GM_CTX) {
    I2_FN(0x8092E1B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(5) = 0x80430000u;
    NV_R(31, 0x10000u);
    NV_R(29, gm_u32(AWMMAP_P));
    NV_R(27, R(3));
    R(0) = R(31) + 25880;
    NV_R(28, R(4));
    R(3) = gm_u32(R(29) + 13196);
    R(0) = ((int32_t)R(3) * (int32_t)R(0));
    R(3) = R(29) + R(0);
    R(3) = R(3) + 13204;
    BL(0x8092E1F0u, hle_fn_800F56B0);
    NV_R(30, R(3));
    R(3) = R(27);
    R(4) = R(28);
    BL(0x8092E200u, hle_fn_2_1C0890);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        R(11) = sp + 32;
        return;
    }
    R(3) = R(30);
    BL(0x8092E218u, hle_fn_800F9970);
    R(0) = R(3) - 2;
    if (CMPU(R(0), 0x2u) > 0) {
        R(3) = gm_u32(R(29) + 13196);
        R(0) = R(31) + 25880;
        R(4) = R(28);
        R(5) = 1024;
        R(0) = ((int32_t)R(3) * (int32_t)R(0));
        R(3) = R(29) + R(0);
        R(3) = R(3) + 13204;
        BL(0x8092E244u, hle_fn_800F57A0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u32(R(29) + 13196);
            R(0) = R(31) + 25880;
            R(4) = R(28);
            R(5) = 2048;
            R(0) = ((int32_t)R(3) * (int32_t)R(0));
            R(3) = R(29) + R(0);
            R(3) = R(3) + 13204;
            BL(0x8092E26Cu, hle_fn_800F57A0);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0;
                R(11) = sp + 32;
                return;
            }
        }
    }
    R(3) = 1;
    R(11) = sp + 32;
}

/* 0x8092E2A0: not read further (by use): calls fn_2_1C1070_8092E820; fields + 1200, + 1204, + 1208, + 1216, + 1220, + 1628 */
static void wc_2e2a0(GM_CTX) {
    I2_FN(0x8092E2A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + 1644);
    LFS(0, R(3) + 1632);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        LFS(1, F_0_E0FC);
    } else {
        FS(1, F(1) - F(0));
        LFS(6, R(3) + 1216);
        LFS(2, R(3) + 1204);
        R(4) = 0;
        LFS(4, R(3) + 1220);
        LFS(0, R(3) + 1208);
        FS(5, F(6) - F(2));
        LFS(2, R(3) + 1640);
        FS(3, F(4) - F(0));
        LFS(0, R(3) + 1628);
        FS(2, F(2) - F(0));
        FS(31, F(5) / F(3));
        FS(0, F(31) * F(4));
        FS(30, F(2) / F(1));
        FS(29, F(6) - F(0));
        BL(0x8092E328u, hle_fn_2_1C1070);
        R(3) = R(31);
        R(4) = 0;
        BL(0x8092E334u, hle_fn_2_1C1070);
        LFS(3, R(31) + 1204);
        FS(0, F(31) - F(30));
        LFS(2, R(31) + 1208);
        FS(3, F(3) + F(1));
        LFS(4, R(31) + 1200);
        FS(1, F(30) * F(2));
        STFS(sp + 20, 4);
        STFS(sp + 8, 4);
        FS(1, F(3) - F(1));
        STFS(R(31) + 1808, 4);
        FS(1, F(1) - F(29));
        FS(3, F(1) / F(0));
        STFS(sp + 28, 3);
        FS(0, F(31) * F(3));
        FS(1, F(3) - F(2));
        STFS(sp + 16, 3);
        FS(0, F(29) + F(0));
        STFS(R(31) + 1816, 3);
        STFS(sp + 24, 0);
        STFS(sp + 12, 0);
        STFS(R(31) + 1812, 0);
    }
}

/* 0x8092E3C0: not read further (by use): calls playSound__14dWmSeManager_cFiR, fn_2_1C0AF0_8092E2A0, fn_801C1650, sqrt__Q23EGG7Math_f_Ff_802BE47; fields + 4, + 84, + 96, + 164, + 208, + 1200 */
static void wc_2e3c0(GM_CTX) {
    I2_FN(0x8092E3C0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80430000u;
    R(4) = 107;
    R(5) = sp + 8;
    NV_R(31, WC_RO_E0F8);
    NV_R(30, R(3));
    LFS(0, R(31) + 4);
    R(3) = gm_u32(WMSEMANAGER_P);
    R(6) = 1;
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x8092E418u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
    R(3) = WC_DATA_EBD0;
    R(0) = gm_u8(R(3) + 164);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(3) + 84);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + 1784, 0);
    }
    LFS(1, R(30) + 1644);
    R(0) = 0;
    LFS(0, R(30) + 1632);
    LFS(3, R(31) + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(30) + 1788, 3);
    gm_set_u8(R(30) + 1792, (uint8_t)R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(30) + 1200);
        LFS(1, R(30) + 1204);
        LFS(0, R(30) + 1208);
        STFS(R(30) + 1808, 2);
        STFS(R(30) + 1812, 1);
        STFS(R(30) + 1816, 0);
        STFS(R(30) + 1720, 3);
        return;
    }
    R(3) = R(30);
    BL(0x8092E480u, hle_fn_2_1C0AF0);
    STFS(R(30) + 1720, 1);
    R(3) = WC_DATA_EBD0;
    R(0) = gm_u8(R(3) + 164);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30) + 1808;
        R(4) = R(30) + 1212;
        BL(0x8092E4A4u, fn_801C1650);
        BL(0x8092E4A8u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        FU(30) = FU(1);
        R(3) = R(30) + 1200;
        R(4) = R(30) + 1212;
        BL(0x8092E4B8u, fn_801C1650);
        BL(0x8092E4BCu, sqrt__Q23EGG7Math_f_Ff_802BE470);
        FU(31) = FU(1);
        R(3) = R(30) + 1808;
        R(4) = R(30) + 1200;
        BL(0x8092E4CCu, fn_801C1650);
        BL(0x8092E4D0u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        cr_fcmp(ctx, 0, F(30), F(31));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(31) + 96);
        } else {
            LFS(0, R(31) + 208);
        }
        FS(0, F(0) * F(1));
        R(0) = 1;
        gm_set_u8(R(30) + 1792, (uint8_t)R(0));
        STFS(R(30) + 1784, 0);
    }
    NV_R(31, 0x809A0000u);
    R(3) = gm_u32(WC_BSS_2398);
    BL(0x8092E500u, hle_fn_2_1C3950);
    R(3) = gm_u32(R(31) + 9112);
    BL(0x8092E508u, hle_fn_2_1C39E0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 9112);
        BL(0x8092E518u, hle_fn_2_1C39D0);
    }
}

/* 0x8092E540: not read further (by use): calls fn_8015F140, fn_2_1C39F0_809311A0, fn_2_1C1070_8092E820, fn_801C1650; fields + 88, + 92, + 96, + 164, + 1720, + 1784 */
static void wc_2e540(GM_CTX) {
    I2_FN(0x8092E540u);
    gptr sp = gm_frame_sp;
    NV_R(31, WC_DATA_EBD0);
    NV_R(30, R(3));
    LFS(1, R(3) + 1784);
    R(3) = R(3) + 1788;
    LFS(2, R(31) + 88);
    LFS(3, R(31) + 92);
    LFS(4, R(31) + 96);
    BL(0x8092E578u, hle_fn_8015F140);
    LFS(1, R(30) + 1788);
    LFS(0, R(30) + 1784);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 164);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0x809A0000u;
            R(3) = gm_u32(R(3) + 9112);
            BL(0x8092E5A0u, hle_fn_2_1C39F0);
        }
        R(0) = gm_u8(R(30) + 1792);
        if (CMPS(R(0), 0) != 0) {
            LFS(0, R(30) + 1720);
            R(3) = R(30);
            STFS(R(30) + 1708, 0);
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 12);
            BL(0x8092E5C8u, hle_fn_2_1C1070);
            R(3) = 0x80940000u;
            R(5) = 9;
            LFS(0, F_0_E0FC);
            R(4) = 0x809A0000u;
            STFS(R(30) + 1704, 1);
            R(0) = 15;
            R(3) = 1;
            STFS(R(30) + 1788, 0);
            gm_set_u32(R(30) + 1540, R(5));
            R(4) = gm_u32(R(4) + 9112);
            gm_set_u8(R(4) + 1276, (uint8_t)R(0));
            return;
        }
        R(3) = R(30) + 1808;
        R(4) = R(30) + 1200;
        BL(0x8092E604u, fn_801C1650);
        BL(0x8092E608u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        LFS(0, R(30) + 1784);
        R(0) = 1;
        gm_set_u8(R(30) + 1792, (uint8_t)R(0));
        R(3) = 0x809A0000u;
        FS(0, F(0) + F(1));
        STFS(R(30) + 1784, 0);
        R(3) = gm_u32(R(3) + 9112);
        BL(0x8092E628u, hle_fn_2_1C39F0);
    }
    R(0) = gm_u8(R(30) + 1792);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x809A0000u;
        R(0) = 15;
        R(3) = gm_u32(R(3) + 9112);
        gm_set_u8(R(3) + 1276, (uint8_t)R(0));
    }
    R(3) = 0;
}

/* 0x8092E660: not read further (by use): calls playSound__14dWmSeManager_cFiR, endSound__14dWmSeManager_cFi, fn_2_1C3A10_809311C0; fields + 84, + 164, + 1856, + 9112 */
static void wc_2e660(GM_CTX) {
    I2_FN(0x8092E660u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(6) = 1;
    R(5) = sp + 8;
    NV_R(31, 0x80940000u);
    LFS(0, F_0_E0FC);
    NV_R(30, R(3));
    R(3) = gm_u32(WMSEMANAGER_P);
    R(4) = 108;
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x8092E6A4u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
    R(3) = WC_DATA_EBD0;
    R(0) = gm_u8(R(3) + 164);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(3) + 84);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + 1784, 0);
    } else {
        LFS(0, R(31) - 7940);
        STFS(R(30) + 1784, 0);
    }
    R(4) = gm_u32(R(30) + 1856);
    if (CMPS(R(4), 0) >= 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23940);
        BL(0x8092E6E8u, hle_endSound__14dWmSeManager_cFi);
        R(0) = -1;
        gm_set_u32(R(30) + 1856, R(0));
    }
    R(3) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_0_E0FC);
    R(3) = 0x809A0000u;
    STFS(R(30) + 1788, 0);
    gm_set_u8(R(30) + 1792, (uint8_t)R(0));
    gm_set_u32(R(30) + 1540, R(0));
    R(3) = gm_u32(R(3) + 9112);
    BL(0x8092E714u, hle_fn_2_1C3A10);
}

/* 0x8092E730: not read further (by use): calls fn_8015F140; fields + 1784, + 1788 */
static void wc_2e730(GM_CTX) {
    I2_FN(0x8092E730u);
    R(4) = WC_DATA_EBD0;
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 164);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        return;
    }
    LFS(1, R(3) + 1784);
    R(3) = R(3) + 1788;
    LFS(2, R(4) + 88);
    LFS(3, R(4) + 92);
    LFS(4, R(4) + 96);
    BL(0x8092E778u, hle_fn_8015F140);
    LFS(1, R(31) + 1788);
    LFS(0, R(31) + 1784);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80940000u;
        R(3) = 1;
        LFS(0, F_0_E0FC);
        STFS(R(31) + 1784, 0);
        return;
    }
    R(3) = 0;
}

/* 0x8092E7C0: not read further (by use): calls fn_2_1C1070_8092E820; fields + 1708 */
static void wc_2e7c0(GM_CTX) {
    I2_FN(0x8092E7C0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = 0x80430000u;
    LFS(1, F_0_E0FC);
    R(4) = gm_u32(R(4) - 24160);
    R(4) = gm_u32(R(4) + 668);
    R(0) = gm_u32(R(4) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_32 = 0;
    if (!CR_BIT(ctx, 0)) {
        if (CMPS(R(0), 2) <= 0) skip_32 = 1;
    }
    if (!skip_32) {
        if (CMPS(R(0), 4) != 0) {
            return;
        }
    }
    LFS(0, R(3) + 1708);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(4) = gm_u32(sp + 12);
    BL(0x8092E810u, hle_fn_2_1C1070);
}

/* 0x8092E820: not read further (by use): no calls; fields + 1628, + 1632, + 1640, + 1644 */
static void wc_2e820(GM_CTX) {
    GM_FN(0x8092E820u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    LFS(1, F_0_E0FC);
    LFS(0, R(3) + 1644);
    LFS(4, R(3) + 1632);
    FS(5, F(0) - F(4));
    cr_fcmp(ctx, 0, F(1), F(5));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) ^ 0x80000000u;
        R(0) = 0x43300000u;
        R(5) = 0x80940000u;
        gm_set_u32(sp + 12, R(4));
        { uint32_t ea_ = (R(5) - 7792); FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(0, R(3) + 1640);
        { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
        LFS(1, R(3) + 1628);
        FS(2, F(2) - F(3));
        FS(0, F(0) - F(1));
        FS(2, F(2) - F(4));
        FS(2, F(2) / F(5));
        FS(0, F(2) * F(0));
        FS(1, F(1) + F(0));
    }
}

/* 0x8092E890: + 1824 / + 1836 cleared and + 1828 set to the rodata float (by use) */
static void wc_resetShake(GM_CTX) {
    R(4) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_1_E158);
    gm_set_u32(R(3) + 1824, R(0));
    STFS(R(3) + 1828, 0);
    gm_set_u32(R(3) + 1836, R(0));
}

/* 0x8092E8B0: not read further (by use): calls rnd__8dGameComFv_800B2F00; fields + 1824, + 1828, + 1832, + 1836 */
static void wc_2e8b0(GM_CTX) {
    I2_FN(0x8092E8B0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1836);
    if (CMPS(R(0), 2) == 0) {
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_33 = 0;
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(3) + 1824);
        R(4) = WC_DATA_EBD0;
        R(5) = R(5) + 1;
        gm_set_u32(R(3) + 1824, R(5));
        R(0) = (int16_t)ld16(base, (R(4) + 140));
        if (CMPS(R(5), R(0)) <= 0) {
            skip_33 = 1;
        }
        if (!skip_33) {
            LFS(1, R(3) + 1828);
            LFS(0, R(4) + 144);
            FS(0, F(1) + F(0));
            STFS(R(3) + 1828, 0);
            LFS(1, R(4) + 148);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 1)) {
                FU(1) = FU(0);
            }
            STFS(R(3) + 1828, 1);
            R(4) = WC_DATA_EBD0;
            R(0) = gm_u32(R(3) + 1824);
            R(4) = (int16_t)ld16(base, (R(4) + 140));
            R(0) = R(0) - R(4);
            gm_set_u32(R(3) + 1824, R(0));
            skip_33 = 1;
        }
    }
    if (!skip_33) {
        R(4) = 0x80940000u;
        LFS(1, R(3) + 1828);
        LFS(2, F_0_E0FC);
        cr_fcmp(ctx, 0, F(1), F(2));
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(3) + 1832);
            FS(0, F(1) - F(0));
            STFS(R(3) + 1828, 0);
            cr_fcmp(ctx, 0, F(0), F(2));
            if (!CR_BIT(ctx, 0)) {
                FU(2) = FU(0);
            }
            STFS(R(3) + 1828, 2);
        }
    }
    BL(0x8092E974u, rnd__8dGameComFv_800B2F00);
    LFS(0, R(31) + 1828);
    FS(0, F(0) * F(1));
    STFS(R(31) + 1840, 0);
    BL(0x8092E984u, rnd__8dGameComFv_800B2F00);
    LFS(0, R(31) + 1828);
    FS(0, F(0) * F(1));
    STFS(R(31) + 1844, 0);
    BL(0x8092E994u, rnd__8dGameComFv_800B2F00);
    LFS(0, R(31) + 1828);
    FS(0, F(0) * F(1));
    STFS(R(31) + 1848, 0);
}

/* 0x8092E9C0: not read further (by use): no calls; fields + 1828 */
static void wc_2e9c0(GM_CTX) {
    GM_FN(0x8092E9C0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = WC_DATA_EBD0;
    R(4) = 0x43300000u;
    R(6) = (int16_t)ld16(base, (R(6) + 152));
    R(5) = 0x80940000u;
    gm_set_u32(sp + 8, R(4));
    R(0) = 1;
    R(4) = R(6) ^ 0x80000000u;
    { uint32_t ea_ = (R(5) - 7792); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(4));
    LFS(0, R(3) + 1828);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    gm_set_u32(R(3) + 1836, R(0));
    FS(1, F(1) - F(2));
    FS(0, F(0) / F(1));
    STFS(R(3) + 1832, 0);
}

/* 0x8092EA10: whether + 1828 is past the rodata limit (by use) */
static void wc_shakeDone(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(0, R(3) + 1828);
    LFS(1, F_0_E0FC);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 3) & 0x1u;
}

/* 0x8092EA30: not read further (by use): calls fn_2_1C0960_8092E110 */
static void wc_2ea30(GM_CTX) {
    I2_FN(0x8092EA30u);
    NV_R(31, 0);
    BL(0x8092EA48u, hle_fn_2_1C0960);
    if (CMPS(R(3), 0) == 0) {
        NV_R(31, 1);
        R(3) = R(31);
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 0x80940000u;
    R(3) = gm_u8(R(3) - 23987);
    { uint32_t ea_ = R(4) - 7728; R(0) = ld32(base, ea_); R(4) = ea_; }
    if (CMPS(R(0), R(3)) == 0) {
        NV_R(31, 1);
        R(3) = R(31);
        return;
    }
    R(0) = gm_u32(R(4) + 4);
    if (CMPS(R(0), R(3)) == 0) {
        NV_R(31, 1);
    }
    R(3) = R(31);
}

/* 0x8092EAA0: not read further (by use): no calls */
static void wc_2eaa0(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 0x80940000u;
    R(5) = gm_u8(DSCWMAP_C_M_WORLDNO);
    R(3) = 0;
    { uint32_t ea_ = R(4) - 7720; R(0) = ld32(base, ea_); R(4) = ea_; }
    if (CMPS(R(5), R(0)) == 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(4) + 4);
    if (CMPS(R(5), R(0)) == 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(4) + 8);
    if (CMPS(R(5), R(0)) == 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(4) + 12);
    if (CMPS(R(5), R(0)) != 0) return;
    R(3) = 1;
}

/* 0x8092EB00: whether + 1696 is 3 (by use) */
static void wc_isMode3(GM_CTX) {
    R(3) = gm_u32(R(3) + 1696);
    R(0) = R(3) - 3;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8092EB20: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void wc_sinit(GM_CTX) {
    I2_FN(0x8092EB20u);
    gptr sp = gm_frame_sp;
    R(3) = 0x80430000u;
    R(0) = gm_u32(OBJ_INIT_12);
    R(6) = WC_DATA_EB80;
    NV_R(31, WC_RO_E0F8);
    R(4) = FN_WC_DESTROYFORCELIST;
    LFS(2, R(31) + 240);
    NV_R(30, WC_BSS_2358);
    LFS(1, R(31) + 244);
    R(5) = R(30) + 0;
    LFS(0, R(31) + 248);
    R(3) = 0;
    gm_set_u32(R(6) + 12, R(0));
    STFS(sp + 488, 2);
    STFS(sp + 492, 1);
    STFS(sp + 496, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x8092EB90u, __register_global_object_8076D820);
    R(0) = gm_u8(R(30) + 40);
    R(5) = 0x80430000u;
    LFS(8, R(31) + 4);
    R(3) = R(30) + 28;
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    R(4) = R(30) + 16;
    R(0) = gm_u32(OBJ_INIT_G);
    LFS(0, R(31) + 96);
    gm_set_u32(R(30) + 12, R(0));
    STFS(R(30) + 16, 8);
    STFS(R(4) + 4, 0);
    STFS(R(4) + 8, 8);
    STFS(R(30) + 28, 8);
    STFS(R(3) + 4, 8);
    STFS(R(3) + 8, 8);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80370000u;
        LFS(6, R(31) + 256);
        R(3) = R(4) + 32200;
        R(5) = WC_DATA_EBD0;
        LFS(4, R(31) + 264);
        LFS(7, R(31) + 252);
        LFS(5, R(31) + 260);
        LFS(3, R(31) + 268);
        LFS(2, R(31) + 272);
        LFS(0, R(3) + 8);
        LFS(1, R(3) + 4);
        LFS(9, D_80377DC8);
        STFS(R(5) + 12, 8);
        STFS(R(5) + 16, 8);
        STFS(R(5) + 20, 8);
        STFS(R(5) + 60, 9);
        STFS(R(5) + 64, 1);
        STFS(R(5) + 68, 0);
        STFS(sp + 476, 8);
        STFS(sp + 480, 7);
        STFS(sp + 484, 6);
        STFS(R(5) + 176, 8);
        STFS(R(5) + 180, 7);
        STFS(R(5) + 184, 6);
        STFS(sp + 464, 8);
        STFS(sp + 468, 5);
        STFS(sp + 472, 4);
        STFS(R(5) + 188, 8);
        STFS(R(5) + 192, 5);
        STFS(R(5) + 196, 4);
        STFS(sp + 452, 8);
        STFS(sp + 456, 3);
        STFS(sp + 460, 6);
        STFS(R(5) + 208, 8);
        STFS(R(5) + 212, 3);
        STFS(R(5) + 216, 6);
        STFS(sp + 440, 8);
        STFS(sp + 444, 2);
        STFS(sp + 448, 4);
        STFS(R(5) + 220, 8);
        STFS(R(5) + 224, 2);
        STFS(R(5) + 228, 4);
        STFS(sp + 428, 8);
        STFS(sp + 432, 7);
        STFS(sp + 436, 6);
        STFS(R(5) + 240, 8);
        STFS(R(5) + 244, 7);
        STFS(R(5) + 248, 6);
        STFS(sp + 416, 8);
        STFS(sp + 420, 5);
        STFS(sp + 424, 4);
        STFS(R(5) + 252, 8);
        STFS(R(5) + 256, 5);
        STFS(R(5) + 260, 4);
        STFS(sp + 404, 8);
        STFS(sp + 408, 3);
        STFS(sp + 412, 6);
        STFS(R(5) + 272, 8);
        STFS(R(5) + 276, 3);
        STFS(R(5) + 280, 6);
        STFS(sp + 392, 8);
        STFS(sp + 396, 2);
        STFS(sp + 400, 4);
        STFS(R(5) + 284, 8);
        STFS(R(5) + 288, 2);
        STFS(R(5) + 292, 4);
        STFS(sp + 380, 8);
        STFS(sp + 384, 7);
        STFS(sp + 388, 6);
        STFS(R(5) + 304, 8);
        STFS(R(5) + 308, 7);
        STFS(R(5) + 312, 6);
        STFS(sp + 368, 8);
        STFS(sp + 372, 5);
        STFS(sp + 376, 4);
        STFS(R(5) + 316, 8);
        STFS(R(5) + 320, 5);
        STFS(R(5) + 324, 4);
        STFS(sp + 356, 8);
        STFS(sp + 360, 3);
        STFS(sp + 364, 6);
        STFS(R(5) + 336, 8);
        STFS(R(5) + 340, 3);
        STFS(R(5) + 344, 6);
        STFS(sp + 344, 8);
        STFS(sp + 348, 2);
        STFS(sp + 352, 4);
        STFS(R(5) + 348, 8);
        LFS(1, R(31) + 276);
        LFS(0, R(31) + 280);
        STFS(R(5) + 352, 2);
        STFS(R(5) + 356, 4);
        STFS(sp + 332, 8);
        STFS(sp + 336, 7);
        STFS(sp + 340, 6);
        STFS(R(5) + 368, 8);
        STFS(R(5) + 372, 7);
        STFS(R(5) + 376, 6);
        STFS(sp + 320, 8);
        STFS(sp + 324, 5);
        STFS(sp + 328, 4);
        STFS(R(5) + 380, 8);
        STFS(R(5) + 384, 5);
        STFS(R(5) + 388, 4);
        STFS(sp + 308, 8);
        STFS(sp + 312, 3);
        STFS(sp + 316, 6);
        STFS(R(5) + 400, 8);
        STFS(R(5) + 404, 3);
        STFS(R(5) + 408, 6);
        STFS(sp + 296, 8);
        STFS(sp + 300, 2);
        STFS(sp + 304, 4);
        STFS(R(5) + 412, 8);
        STFS(R(5) + 416, 2);
        STFS(R(5) + 420, 4);
        STFS(sp + 284, 8);
        STFS(sp + 288, 7);
        STFS(sp + 292, 6);
        STFS(R(5) + 432, 8);
        STFS(R(5) + 436, 7);
        STFS(R(5) + 440, 6);
        STFS(sp + 272, 8);
        STFS(sp + 276, 5);
        STFS(sp + 280, 4);
        STFS(R(5) + 444, 8);
        STFS(R(5) + 448, 5);
        STFS(R(5) + 452, 4);
        STFS(sp + 260, 8);
        STFS(sp + 264, 3);
        STFS(sp + 268, 6);
        STFS(R(5) + 464, 8);
        STFS(R(5) + 468, 3);
        STFS(R(5) + 472, 6);
        STFS(sp + 248, 8);
        STFS(sp + 252, 2);
        STFS(sp + 256, 4);
        STFS(R(5) + 476, 8);
        STFS(R(5) + 480, 2);
        STFS(R(5) + 484, 4);
        STFS(sp + 236, 8);
        STFS(sp + 240, 1);
        STFS(sp + 244, 0);
        STFS(R(5) + 496, 8);
        STFS(R(5) + 500, 1);
        STFS(R(5) + 504, 0);
        STFS(sp + 224, 8);
        STFS(sp + 228, 3);
        STFS(sp + 232, 5);
        STFS(R(5) + 508, 8);
        STFS(R(5) + 512, 3);
        STFS(R(5) + 516, 5);
        STFS(sp + 212, 8);
        STFS(sp + 216, 3);
        STFS(sp + 220, 6);
        STFS(R(5) + 528, 8);
        STFS(R(5) + 532, 3);
        STFS(R(5) + 536, 6);
        STFS(sp + 200, 8);
        STFS(sp + 204, 2);
        STFS(sp + 208, 4);
        STFS(R(5) + 540, 8);
        STFS(R(5) + 544, 2);
        STFS(R(5) + 548, 4);
        STFS(sp + 188, 8);
        STFS(sp + 192, 7);
        STFS(sp + 196, 6);
        STFS(R(5) + 560, 8);
        STFS(R(5) + 564, 7);
        STFS(R(5) + 568, 6);
        STFS(sp + 176, 8);
        STFS(sp + 180, 5);
        STFS(sp + 184, 4);
        R(0) = 1;
        STFS(R(5) + 572, 8);
        STFS(R(5) + 576, 5);
        STFS(R(5) + 580, 4);
        STFS(sp + 164, 8);
        STFS(sp + 168, 3);
        STFS(sp + 172, 6);
        STFS(R(5) + 592, 8);
        STFS(R(5) + 596, 3);
        STFS(R(5) + 600, 6);
        STFS(sp + 152, 8);
        STFS(sp + 156, 2);
        STFS(sp + 160, 4);
        STFS(R(5) + 604, 8);
        STFS(R(5) + 608, 2);
        STFS(R(5) + 612, 4);
        STFS(sp + 140, 8);
        STFS(sp + 144, 7);
        STFS(sp + 148, 6);
        STFS(R(5) + 624, 8);
        STFS(R(5) + 628, 7);
        STFS(R(5) + 632, 6);
        STFS(sp + 128, 8);
        STFS(sp + 132, 5);
        STFS(sp + 136, 4);
        STFS(R(5) + 636, 8);
        STFS(R(5) + 640, 5);
        STFS(R(5) + 644, 4);
        STFS(sp + 116, 8);
        STFS(sp + 120, 3);
        STFS(sp + 124, 6);
        STFS(R(5) + 656, 8);
        STFS(R(5) + 660, 3);
        STFS(R(5) + 664, 6);
        STFS(sp + 104, 8);
        STFS(sp + 108, 2);
        STFS(sp + 112, 4);
        STFS(R(5) + 668, 8);
        STFS(R(5) + 672, 2);
        STFS(R(5) + 676, 4);
        STFS(sp + 92, 8);
        STFS(sp + 96, 7);
        STFS(sp + 100, 6);
        STFS(R(5) + 688, 8);
        STFS(R(5) + 692, 7);
        STFS(R(5) + 696, 6);
        STFS(sp + 80, 8);
        STFS(sp + 84, 5);
        STFS(sp + 88, 4);
        STFS(R(5) + 700, 8);
        STFS(R(5) + 704, 5);
        STFS(R(5) + 708, 4);
        STFS(sp + 68, 8);
        STFS(sp + 72, 3);
        STFS(sp + 76, 6);
        STFS(R(5) + 720, 8);
        STFS(R(5) + 724, 3);
        STFS(R(5) + 728, 6);
        STFS(sp + 56, 8);
        STFS(sp + 60, 2);
        STFS(sp + 64, 4);
        STFS(R(5) + 732, 8);
        STFS(R(5) + 736, 2);
        STFS(R(5) + 740, 4);
        STFS(sp + 44, 8);
        STFS(sp + 48, 7);
        STFS(sp + 52, 6);
        STFS(R(5) + 752, 8);
        STFS(R(5) + 756, 7);
        STFS(R(5) + 760, 6);
        STFS(sp + 32, 8);
        STFS(sp + 36, 5);
        STFS(sp + 40, 4);
        STFS(R(5) + 764, 8);
        STFS(R(5) + 768, 5);
        STFS(R(5) + 772, 4);
        STFS(sp + 20, 8);
        STFS(sp + 24, 3);
        STFS(sp + 28, 6);
        STFS(R(5) + 784, 8);
        STFS(R(5) + 788, 3);
        STFS(R(5) + 792, 6);
        STFS(sp + 8, 8);
        STFS(sp + 12, 2);
        STFS(sp + 16, 4);
        STFS(R(5) + 796, 8);
        STFS(R(5) + 800, 2);
        STFS(R(5) + 804, 4);
        gm_set_u8(R(30) + 40, (uint8_t)R(0));
    }
}

/* 0x8092F010: the unit's static dWmLib::ForceInCourseList_t array (36 bytes each) destroyed with gm_coin_course.c's unit's destructor (__destroy_arr; the static init registers it) (by use) */
static void wc_destroyForceList(GM_CTX) {
    R(3) = WC_DATA_EB80;
    R(5) = 36;
    R(4) = FORCE_LIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x8092F030: the profile's build (COURSE_SELECT_MANAGER): new dCourseSelectManager_c */
static void cs_build(GM_CTX) {
    I2_FN(0x8092F030u);
    R(3) = 1392;
    BL(0x8092F044u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8092F050u, hle_fn_2_1C18B0);
    }
}

/* 0x8092F060: dCourseSelectManager_c::dCourseSelectManager_c (by use: the build's constructor, the vtable 0x8098F018) */
static void cs_ctor(GM_CTX) {
    I2_FN(0x8092F060u);
    NV_R(30, R(3));
    BL(0x8092F07Cu, hle___ct__7dBase_cFv);
    R(3) = CS_VTABLE;
    R(10) = CS_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = CS_STATE_FCT_VT;
    R(7) = CS_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(5) = R(30) + 120;
    R(4) = R(30) + 116;
    R(3) = R(30) + CS_STATE_MGR;
    gm_set_u32(R(30) + CS_STATE, R(10));
    R(6) = CS_SID_FADEENDWAIT;
    gm_set_u32(R(30) + 116, R(9));
    gm_set_u32(R(30) + 120, R(8));
    gm_set_u32(R(30) + 124, R(7));
    gm_set_u32(R(30) + 128, R(30));
    gm_set_u32(R(30) + 132, R(31));
    BL(0x8092F0DCu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = R(30) + 200;
    R(4) = CS_VTABLE2;
    gm_set_u32(R(30) + CS_STATE, R(4));
    BL(0x8092F0F0u, fn_8000FC30);
    R(3) = 0x809A0000u;
    gm_set_u32(CS_BSS_2398, R(30));
    R(3) = R(30);
    gm_set_u32(R(30) + 1304, R(31));
    gm_set_u32(R(30) + 1308, R(31));
    gm_set_u32(R(30) + 1312, R(31));
    gm_set_u32(R(30) + 1316, R(31));
    gm_set_u8(R(30) + 1340, (uint8_t)R(31));
}

/* 0x8092F130: sFState_c<dCourseSelectManager_c>'s destructor (this, flags; vtable 0x8098F0E0) (by use) */
static void cs_state_dtor(GM_CTX) {
    I2_FN(0x8092F130u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8092F158u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8092F170: sFStateFct_c<dCourseSelectManager_c>'s destructor (this, flags; vtable 0x8098F0C8) (by use) */
static void cs_stateFct_dtor(GM_CTX) {
    I2_FN(0x8092F170u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8092F198u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8092F1B0: dStateMgr_c<dCourseSelectManager_c>'s destructor (this, flags; vtable 0x8098F098) (by use) */
static void cs_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8092F1B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8092F1E4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8092F1F4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8092F210: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void cs_sw_dtor(GM_CTX) {
    I2_FN(0x8092F210u);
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
            BL(0x8092F248u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8092F258u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x8092F280: dCourseSelectManager_c::dtor (vtable 0x8098F018 + 0x48) */
static void cs_dtor(GM_CTX) {
    I2_FN(0x8092F280u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = 0x809A0000u;
    R(0) = 0;
    gm_set_u32(CS_BSS_2398, R(0));
    R(4) = -1;
    R(3) = R(3) + 200;
    BL(0x8092F2BCu, fn_80010140);
    { uint32_t a_ = R(30); R(0) = a_ + 0x70u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8092F2D8u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x8092F2E4u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8092F2F4u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8092F310: dCourseSelectManager_c::create (vtable 0x8098F018 + 0x8) */
static void cs_create(GM_CTX) {
    I2_FN(0x8092F310u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1340);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(3) = R(3) + 200;
    BL(0x8092F340u, fn_80010290);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = 0;
    R(3) = 1;
    gm_set_u8(R(31) + 1340, (uint8_t)R(3));
    R(4) = 0x80430000u;
    R(3) = 1;
    gm_set_u32(R(31) + 1360, R(0));
    gm_set_u32(R(31) + 1364, R(0));
    gm_set_u8(R(31) + 1341, (uint8_t)R(0));
    gm_set_u8(R(31) + 1342, (uint8_t)R(0));
    gm_set_u8(R(31) + 1343, (uint8_t)R(0));
    gm_set_u8(R(31) + 1344, (uint8_t)R(0));
    gm_set_u32(R(31) + 1368, R(0));
    gm_set_u8(R(31) + 1345, (uint8_t)R(0));
    gm_set_u8(R(31) + 1346, (uint8_t)R(0));
    gm_set_u8(R(31) + 1347, (uint8_t)R(0));
    gm_set_u8(R(31) + 1348, (uint8_t)R(0));
    gm_set_u8(R(31) + 1349, (uint8_t)R(0));
    gm_set_u8(R(31) + 1350, (uint8_t)R(0));
    gm_set_u8(R(31) + 1351, (uint8_t)R(0));
    gm_set_u8(R(31) + 1352, (uint8_t)R(0));
    gm_set_u8(R(31) + 1353, (uint8_t)R(0));
    gm_set_u8(R(31) + 1354, (uint8_t)R(0));
    gm_set_u8(R(31) + 1355, (uint8_t)R(0));
    gm_set_u8(R(31) + 1356, (uint8_t)R(0));
    gm_set_u8(R(31) + 1357, (uint8_t)R(0));
    R(4) = gm_u32(R(4) - 24708);
    gm_set_u32(R(4) + 2796, R(0));
    gm_set_u32(R(4) + 2800, R(0));
}

/* 0x8092F3E0: dCourseSelectManager_c::preExecute (vtable 0x8098F018 + 0x24) */
static void cs_preExecute(GM_CTX) {
    I2_FN(0x8092F3E0u);
    NV_R(31, R(3));
    BL(0x8092F3F8u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(AWMPLAYER_P);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 1304);
    R(0) = gm_u8(R(3) + 608);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 1308);
    R(0) = gm_u8(R(3) + 608);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 1312);
    R(4) = R(31) + 8;
    R(0) = gm_u8(R(3) + 608);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(4) + 1308);
    R(0) = gm_u8(R(3) + 608);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = -1;
    BL(0x8092F48Cu, isGameStop__8dGameComFUl_800B3B50);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8092F4B0: dCourseSelectManager_c::execute (vtable 0x8098F018 + 0x20) */
static void cs_execute(GM_CTX) {
    I2_FN(0x8092F4B0u);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 1340);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
    } else {
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092F4F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0x80430000u;
        NV_R(30, gm_u32(AWMPLAYER_P));
        R(3) = R(30);
        BL(0x8092F500u, hle_fn_2_199630);
        NV_R(31, R(3));
        R(3) = R(30);
        BL(0x8092F50Cu, hle_fn_2_199480);
        R(4) = R(3);
        R(5) = R(31);
        R(3) = R(29) + 200;
        BL(0x8092F51Cu, fn_800125C0);
        R(3) = R(29) + 200;
        BL(0x8092F524u, fn_80010950);
        R(3) = 1;
    }
}

/* 0x8092F550: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098F018 + 0x60) */
static void cs_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092F560: dCourseSelectManager_c::draw (vtable 0x8098F018 + 0x2C) */
static void cs_draw(GM_CTX) {
    I2_FN(0x8092F560u);
    R(0) = gm_u8(R(3) + 1340);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
    } else {
        R(3) = R(3) + 200;
        BL(0x8092F588u, fn_80010B10);
        R(3) = 1;
    }
}

/* 0x8092F5A0: dCourseSelectManager_c::doDelete (vtable 0x8098F018 + 0x14) */
static void cs_doDelete(GM_CTX) {
    I2_FN(0x8092F5A0u);
    NV_R(31, R(3));
    R(3) = R(3) + 200;
    BL(0x8092F5BCu, fn_80010B40);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = 0;
        gm_set_u32(R(31) + 1304, R(0));
        R(3) = 1;
        gm_set_u32(R(31) + 1308, R(0));
        gm_set_u32(R(31) + 1312, R(0));
        gm_set_u32(R(31) + 1316, R(0));
    }
}

/* 0x8092F600: _Z8SaveGamePvb (the symbol's name) */
static void cs_SaveGamePvb(GM_CTX) {
    I2_FN(0x8092F600u);
    R(3) = 0x80430000u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(30, R(4));
    NV_R(31, gm_u32(SAVE_MNG_P));
    if (CR_BIT(ctx, 2)) {
        BL(0x8092F62Cu, fn_800B5400);
    }
    R(3) = R(31);
    BL(0x8092F634u, hle_fn_800E1690);
    R(3) = R(31);
    BL(0x8092F63Cu, hle_calcCRC__10dSaveMng_cFv);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(31);
        BL(0x8092F64Cu, hle_fn_800E0D20);
    } else {
        R(3) = R(31);
        BL(0x8092F658u, hle_startNandSave__10dSaveMng_cFv);
    }
}

/* 0x8092F670: not read further (by use): calls fn_2_1C38F0, fn_2_1C3970, fn_8019CC70; fields + 112 */
static void cs_2f670(GM_CTX) {
    I2_FN(0x8092F670u);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 1342, (uint8_t)R(0));
    BL(0x8092F690u, hle_fn_2_1C38F0);
    R(3) = R(31);
    BL(0x8092F698u, hle_fn_2_1C3970);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x8092F6A4u, hle_fn_8019CC70);
    R(12) = gm_u32(R(31) + CS_STATE);
    R(3) = R(31) + CS_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = CS_SID_KEYWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8092F6C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8092F6E0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098F018 + 0x68) */
static void cs_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092F6F0: dCourseSelectManager_c::initializeState_FadeEndWait (its StateID's, sinit) */
static void cs_initializeState_FadeEndWait(GM_CTX) {
    return;
}

/* 0x8092F700: dCourseSelectManager_c::executeState_FadeEndWait (its StateID's, sinit) */
static void cs_executeState_FadeEndWait(GM_CTX) {
    I2_FN(0x8092F700u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(INFO_P));
    BL(0x8092F724u, hle_fn_2_1BAFA0);
    gm_set_u8(R(31) + 2813, (uint8_t)R(3));
    R(3) = R(30) + CS_STATE;
    R(12) = gm_u32(R(30) + CS_STATE);
    R(4) = CS_SID_KEYWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8092F744u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8092F760: dCourseSelectManager_c::finalizeState_FadeEndWait (its StateID's, sinit) */
static void cs_finalizeState_FadeEndWait(GM_CTX) {
    return;
}

/* 0x8092F770: dCourseSelectManager_c::initializeState_ContinueCheck (its StateID's, sinit) */
static void cs_initializeState_ContinueCheck(GM_CTX) {
    return;
}

/* 0x8092F780: dCourseSelectManager_c::executeState_ContinueCheck (its StateID's, sinit) */
static void cs_executeState_ContinueCheck(GM_CTX) {
    R(6) = PY_PLAYER_TYPE;
    R(0) = 4;
    R(4) = PY_REST;
    R(5) = R(6);
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(6) + 0);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(0) = gm_u32(R(5) + R(0));
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(0) = gm_u32(R(4) + R(0));
        if (CMPS(R(0), 0) == 0) {
            { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = CS_SID_CONTINUEENDWAIT;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ppc_call_indirect(ctx, base, ctx->ctr); return; }
        }
        R(6) = R(6) + 4;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u8(R(3) + 1345, (uint8_t)R(0));
    R(4) = 0x809A0000u;
    { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 9320;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092F800: dCourseSelectManager_c::finalizeState_ContinueCheck (its StateID's, sinit) */
static void cs_finalizeState_ContinueCheck(GM_CTX) {
    return;
}

/* 0x8092F810: dCourseSelectManager_c::initializeState_ContinueEndWait (its StateID's, sinit) */
static void cs_initializeState_ContinueEndWait(GM_CTX) {
    R(4) = 0x80430000u;
    R(5) = 1;
    R(4) = gm_u32(R(4) - 24708);
    R(0) = 0;
    gm_set_u8(R(4) + 2812, (uint8_t)R(5));
    R(3) = gm_u32(R(3) + 1324);
    gm_set_u8(R(3) + 725, (uint8_t)R(5));
    gm_set_u8(R(3) + 726, (uint8_t)R(5));
    gm_set_u8(R(3) + 736, (uint8_t)R(0));
}

/* 0x8092F840: dCourseSelectManager_c::executeState_ContinueEndWait (its StateID's, sinit) */
static void cs_executeState_ContinueEndWait(GM_CTX) {
    I2_FN(0x8092F840u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(6) = gm_u32(R(3) + 1324);
    NV_R(26, R(3));
    R(0) = gm_u8(R(6) + 727);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(6) + 725, (uint8_t)R(0));
        R(3) = R(6) + 112;
        R(4) = 0;
        gm_set_u8(R(6) + 726, (uint8_t)R(0));
        R(5) = 0;
        gm_set_u8(R(6) + 736, (uint8_t)R(0));
        BL(0x8092F888u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        NV_R(27, 0);
        NV_R(29, CS_RO_E218);
        NV_R(30, PY_PLAYER_TYPE);
        NV_R(31, PY_REST);
        NV_R(28, 0);
        for (;;) {
            R(3) = gm_u32(R(29) + 0);
            BL(0x8092F8B0u, hle_getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e);
            R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(0) = gm_u32(R(26) + 1324);
            R(4) = gm_u32(R(30) + R(3));
            NV_R(27, R(27) + 1);
            R(3) = R(0) + R(28);
            NV_R(29, R(29) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = gm_u32(R(3) + 696);
            NV_R(28, R(28) + 4);
            gm_set_u32(R(31) + R(0), R(3));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(12) = gm_u32(R(26) + CS_STATE);
        R(3) = R(26) + CS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CS_SID_KEYWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8092F8FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 1;
        gm_set_u8(R(26) + 1302, (uint8_t)R(0));
    }
    R(11) = sp + 32;
}

/* 0x8092F920: dCourseSelectManager_c::finalizeState_ContinueEndWait (its StateID's, sinit) */
static void cs_finalizeState_ContinueEndWait(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = 0;
    R(4) = gm_u32(R(4) - 24708);
    gm_set_u8(R(4) + 2812, (uint8_t)R(0));
    gm_set_u8(R(3) + 1345, (uint8_t)R(0));
}

/* 0x8092F940: dCourseSelectManager_c::initializeState_KeyWait (its StateID's, sinit) */
static void cs_initializeState_KeyWait(GM_CTX) {
    return;
}

/* 0x8092F950: dCourseSelectManager_c::executeState_KeyWait (its StateID's, sinit) */
static void cs_executeState_KeyWait(GM_CTX) {
    I2_FN(0x8092F950u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u8(R(3) + 1345);
    NV_R(30, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(31, CS_BSS_2388);
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(31) + 96;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092F990u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 32;
        return;
    }
    R(0) = gm_u8(R(3) + 1346);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 1341, (uint8_t)R(0));
        R(3) = 0x80430000u;
        R(4) = 1;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x8092F9B8u, fn_8019CA00);
        R(12) = gm_u32(R(30) + CS_STATE);
        R(3) = R(30) + CS_STATE;
        R(4) = R(31) + 608;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092F9D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 32;
        return;
    }
    R(0) = gm_u8(R(3) + 1348);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(31) + 1824;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092F9F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 32;
        return;
    }
    R(0) = gm_u8(R(3) + 1342);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(3) + 172);
        R(5) = 1;
        R(0) = 0;
        R(6) = 0x80430000u;
        gm_set_u8(R(4) + 625, (uint8_t)R(5));
        R(4) = 124;
        R(5) = 1;
        R(7) = gm_u32(R(3) + 172);
        R(8) = gm_u32(R(3) + 1360);
        gm_set_u32(R(7) + 616, R(8));
        R(3) = gm_u32(R(3) + 172);
        gm_set_u8(R(3) + 627, (uint8_t)R(0));
        R(3) = gm_u32(SND_AUDIO_MGR_P);
        BL(0x8092FA3Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(3) = 0x80430000u;
        R(4) = 2;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x8092FA4Cu, fn_8019CA00);
        R(3) = R(30);
        BL(0x8092FA54u, hle_fn_2_1C39D0);
        R(3) = R(30);
        BL(0x8092FA5Cu, hle_fn_2_1C3950);
        R(12) = gm_u32(R(30) + CS_STATE);
        R(3) = R(30) + CS_STATE;
        R(4) = R(31) + 288;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092FA74u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 32;
        return;
    }
    R(0) = gm_u8(R(3) + 1343);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(31) + 1376;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092FA98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 32;
        return;
    }
    R(0) = gm_u8(R(3) + 1351);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(31) + 2016;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092FABCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 32;
        return;
    }
    R(0) = gm_u8(R(3) + 1352);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(31) + 416;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092FAE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 32;
        return;
    }
    R(0) = gm_u8(R(3) + 1357);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(31) + 2208;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092FB04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 32;
        return;
    }
    NV_R(27, R(30));
    NV_R(26, 0);
    NV_R(28, PY_PLAYER_TYPE);
    NV_R(31, PY_PLAYER_MODE);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(30) + R(26);
        R(0) = gm_u8(R(3) + 1353);
        if (CMPS(R(0), 0) != 0) {
            gm_set_u8(R(3) + 1353, (uint8_t)R(29));
            R(3) = R(26);
            BL(0x8092FB40u, PlayerEnterCheck__8dGameComFi_800B4710);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(28) + 0);
                R(4) = gm_u32(R(27) + 1376);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                gm_set_u32(R(31) + R(0), R(4));
                R(3) = R(30) + R(0);
                R(3) = gm_u32(R(3) + 1304);
                BL(0x8092FB64u, hle_fn_2_159650);
            }
        }
        NV_R(26, R(26) + 1);
        NV_R(27, R(27) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
        NV_R(28, R(28) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x8092FB90: dCourseSelectManager_c::finalizeState_KeyWait (its StateID's, sinit) */
static void cs_finalizeState_KeyWait(GM_CTX) {
    return;
}

/* 0x8092FBA0: dCourseSelectManager_c::initializeState_MenuSelect (its StateID's, sinit) */
static void cs_initializeState_MenuSelect(GM_CTX) {
    return;
}

/* 0x8092FBB0: dCourseSelectManager_c::executeState_MenuSelect (its StateID's, sinit) */
static void cs_executeState_MenuSelect(GM_CTX) {
    R(4) = gm_u32(R(3) + 1368);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1368, R(0));
        R(4) = 0x80430000u;
        R(4) = gm_u32(R(4) - 23848);
        R(0) = 0;
        gm_set_u8(R(4) + 2957, (uint8_t)R(0));
    }
    R(4) = gm_u32(R(3) + 172);
    R(0) = gm_u8(R(4) + 625);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(4) + 626);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(4) + 616);
        gm_set_u32(R(3) + 1360, R(0));
        R(4) = CS_SID_PUSHANIMEENDWAIT;
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    hle_fn_2_1C1EC0(ctx, base); return;
}

/* 0x8092FC14: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_2fc14(GM_CTX) {
    return;
}

/* 0x8092FC20: dCourseSelectManager_c::finalizeState_MenuSelect (its StateID's, sinit) */
static void cs_finalizeState_MenuSelect(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1289, (uint8_t)R(0));
}

/* 0x8092FC30: dCourseSelectManager_c::initializeState_PushAnimeEndWait (its StateID's, sinit) */
static void cs_initializeState_PushAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8092FC40: dCourseSelectManager_c::executeState_PushAnimeEndWait (its StateID's, sinit) */
static void cs_executeState_PushAnimeEndWait(GM_CTX) {
    I2_FN(0x8092FC40u);
    NV_R(31, CS_BSS_2388);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1360);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(4) = 127;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x8092FC80u, hle_startSystemSe__11SndAudioMgrFUiUl);
        BL(0x8092FC84u, hle_fn_2_1713D0);
        R(5) = gm_u32(R(30) + 188);
        R(4) = R(3) & 0xFFu;
        R(0) = 1;
        R(3) = R(30) + CS_STATE;
        gm_set_u32(R(5) + 2884, R(4));
        R(4) = R(31) + 480;
        gm_set_u8(R(5) + 2893, (uint8_t)R(0));
        R(12) = gm_u32(R(30) + CS_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092FCB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(3) = 0x80430000u;
        R(4) = 127;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x8092FCD0u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(5) = gm_u32(R(30) + 176);
        R(0) = 1;
        R(3) = R(30) + CS_STATE;
        R(4) = R(31) + 544;
        gm_set_u8(R(5) + 1662, (uint8_t)R(0));
        R(12) = gm_u32(R(30) + CS_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092FCF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        R(3) = 0x80430000u;
        R(4) = -1;
        R(3) = gm_u32(R(3) - 24512);
        BL(0x8092FD10u, hle_getSaveGame__10dSaveMng_cFSc);
        R(0) = gm_u8(R(3) + 2);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + CS_STATE);
            R(3) = R(30) + CS_STATE;
            R(4) = R(31) + 608;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8092FD34u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(30) + CS_STATE);
        R(3) = R(30) + CS_STATE;
        R(4) = R(31) + 992;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092FD50u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (CMPS(R(0), 3) == 0) {
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(31) + 1568;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092FD70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8092FD90: dCourseSelectManager_c::finalizeState_PushAnimeEndWait (its StateID's, sinit) */
static void cs_finalizeState_PushAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8092FDA0: dCourseSelectManager_c::initializeState_StockItemSelectWait (its StateID's, sinit) */
static void cs_initializeState_StockItemSelectWait(GM_CTX) {
    I2_FN(0x8092FDA0u);
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 121;
    BL(0x8092FDC8u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = R(31);
    BL(0x8092FDD0u, hle_fn_2_1C39D0);
    R(3) = R(31);
    BL(0x8092FDD8u, hle_fn_2_1C3950);
    R(3) = gm_u32(R(31) + 180);
    R(0) = 1;
    gm_set_u8(R(3) + 2269, (uint8_t)R(0));
}

/* 0x8092FE00: dCourseSelectManager_c::executeState_StockItemSelectWait (its StateID's, sinit) */
static void cs_executeState_StockItemSelectWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 180);
    R(0) = gm_u8(R(4) + 2269);
    if (CMPS(R(0), 0) != 0) return;
    R(6) = 0x80350000u;
    R(5) = gm_u32(PY_PLAYER_TYPE);
    R(7) = 1;
    R(6) = R(6) + 20064;
    R(0) = 0;
    R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = CS_SID_KEYWAIT;
    R(5) = R(3) + R(5);
    R(5) = gm_u32(R(5) + 1304);
    gm_set_u8(R(5) + 617, (uint8_t)R(7));
    R(5) = gm_u32(R(6) + 4);
    R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(5) = R(3) + R(5);
    R(5) = gm_u32(R(5) + 1304);
    gm_set_u8(R(5) + 617, (uint8_t)R(7));
    R(5) = gm_u32(R(6) + 8);
    R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(5) = R(3) + R(5);
    R(5) = gm_u32(R(5) + 1304);
    gm_set_u8(R(5) + 617, (uint8_t)R(7));
    R(5) = gm_u32(R(6) + 12);
    R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(5) = R(3) + R(5);
    R(5) = gm_u32(R(5) + 1304);
    gm_set_u8(R(5) + 617, (uint8_t)R(7));
    R(5) = gm_u32(R(3) + 172);
    gm_set_u8(R(5) + 627, (uint8_t)R(0));
    { uint32_t ea_ = R(3) + CS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8092FE90: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_2fe90(GM_CTX) {
    return;
}

/* 0x8092FEA0: dCourseSelectManager_c::finalizeState_StockItemSelectWait (its StateID's, sinit) */
static void cs_finalizeState_StockItemSelectWait(GM_CTX) {
    I2_FN(0x8092FEA0u);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 1352, (uint8_t)R(0));
    BL(0x8092FEC0u, hle_fn_2_1C38F0);
    R(3) = R(31);
    BL(0x8092FEC8u, hle_fn_2_1C3970);
}

/* 0x8092FEE0: dCourseSelectManager_c::initializeState_CollectionCoinWait (its StateID's, sinit) */
static void cs_initializeState_CollectionCoinWait(GM_CTX) {
    return;
}

/* 0x8092FEF0: dCourseSelectManager_c::executeState_CollectionCoinWait (its StateID's, sinit) */
static void cs_executeState_CollectionCoinWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 188);
    R(0) = gm_u8(R(4) + 2893);
    if (CMPS(R(0), 0) != 0) return;
    hle_fn_2_1C1EC0(ctx, base); return;
}

/* 0x8092FF04: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_2ff04(GM_CTX) {
    return;
}

/* 0x8092FF10: dCourseSelectManager_c::finalizeState_CollectionCoinWait (its StateID's, sinit) */
static void cs_finalizeState_CollectionCoinWait(GM_CTX) {
    return;
}

/* 0x8092FF20: dCourseSelectManager_c::initializeState_CharacterChangeWait (its StateID's, sinit) */
static void cs_initializeState_CharacterChangeWait(GM_CTX) {
    R(3) = 10;
    _Z8WpadShiti_8016F640(ctx, base); return;
}

/* 0x8092FF30: dCourseSelectManager_c::executeState_CharacterChangeWait (its StateID's, sinit) */
static void cs_executeState_CharacterChangeWait(GM_CTX) {
    I2_FN(0x8092FF30u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 176);
    R(0) = gm_u8(R(4) + 1664);
    if (CMPS(R(0), 0) != 0) {
        R(5) = 0x80430000u;
        R(4) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(4) = gm_u32(R(4) - 24752);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(4) + R(0);
        R(4) = gm_u32(R(4) + 4);
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = CS_SID_EASYPAIRINGWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8092FF98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u8(R(4) + 1662);
    if (CMPS(R(0), 0) == 0) {
        NV_R(31, 0);
        for (;;) {
            R(3) = R(31);
            BL(0x8092FFB4u, PlayerEnterCheck__8dGameComFi_800B4710);
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 4) >= 0) break;
            GM_LOOP();
        }
        R(0) = 4;
        gm_set_u32(R(30) + 1368, R(0));
        R(3) = R(30);
        BL(0x8092FFD0u, hle_fn_2_1C1EC0);
        R(0) = -10;
        gm_set_u32(R(30) + 1236, R(0));
    }
}

/* 0x8092FFF0: dCourseSelectManager_c::finalizeState_CharacterChangeWait (its StateID's, sinit) */
static void cs_finalizeState_CharacterChangeWait(GM_CTX) {
    return;
}

/* 0x80930000: dCourseSelectManager_c::initializeState_SaveWindowOpen (its StateID's, sinit) */
static void cs_initializeState_SaveWindowOpen(GM_CTX) {
    I2_FN(0x80930000u);
    NV_R(31, R(3));
    BL(0x80930018u, hle_fn_800FD1F0);
    R(3) = gm_u32(R(31) + 1328);
    R(0) = 1;
    gm_set_u32(R(3) + 652, R(0));
    R(3) = gm_u32(R(31) + 1328);
    gm_set_u8(R(3) + 661, (uint8_t)R(0));
}

/* 0x80930040: dCourseSelectManager_c::executeState_SaveWindowOpen (its StateID's, sinit) */
static void cs_executeState_SaveWindowOpen(GM_CTX) {
    R(4) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + CS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CS_SID_SAVEBUTTONSELECT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80930068: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_30068(GM_CTX) {
    return;
}

/* 0x80930070: dCourseSelectManager_c::finalizeState_SaveWindowOpen (its StateID's, sinit) */
static void cs_finalizeState_SaveWindowOpen(GM_CTX) {
    return;
}

/* 0x80930080: dCourseSelectManager_c::initializeState_SaveButtonSelect (its StateID's, sinit) */
static void cs_initializeState_SaveButtonSelect(GM_CTX) {
    return;
}

/* 0x80930090: dCourseSelectManager_c::executeState_SaveButtonSelect (its StateID's, sinit) */
static void cs_executeState_SaveButtonSelect(GM_CTX) {
    I2_FN(0x80930090u);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(5) + 663);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(4) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(3) = gm_u32(GAMEKEY_P);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 4);
        R(3) = gm_u32(R(3) + 28);
        R(0) = R(3) & 0x8u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u32(R(5) + 644, R(0));
        } else {
            R(0) = R(3) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u32(R(5) + 644, R(0));
            } else {
                R(3) = 0x80430000u;
                R(4) = 2304;
                R(3) = gm_u32(R(3) - 23448);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 32);
                ctx->ctr = R(12);
                { ctx->lr = 0x8093011Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(5) = gm_u32(R(31) + 1328);
                    NV_R(30, 1);
                    R(3) = R(31) + CS_STATE;
                    gm_set_u8(R(5) + 662, (uint8_t)R(30));
                    R(4) = CS_SID_SAVEWINDOWCLOSE;
                    R(12) = gm_u32(R(31) + CS_STATE);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8093014Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = gm_u32(R(31) + 1328);
                    R(0) = gm_u32(R(3) + 644);
                    if (CMPS(R(0), 1) != 0) {
                        gm_set_u8(R(3) + 666, (uint8_t)R(30));
                        BL(0x80930164u, GetInstance__Q24dHbm8Manage_cFv_80109340);
                        R(0) = gm_u32(R(3) + 472);
                        R(0) = R(0) | 0x20u;
                        gm_set_u32(R(3) + 472, R(0));
                        BL(0x80930174u, GetInstance__Q26dReset8Manage_cFv_80107F10);
                        R(4) = 1;
                        BL(0x8093017Cu, ActiveSaveWindow__Q26dReset8Manage_cFb_80108160);
                    }
                } else {
                    R(3) = 0;
                    BL(0x80930188u, _Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei_800B53A0);
                    if (CMPS(R(3), 0) != 0) {
                        R(5) = gm_u32(R(31) + 1328);
                        R(0) = 1;
                        R(3) = R(31) + CS_STATE;
                        gm_set_u8(R(5) + 665, (uint8_t)R(0));
                        R(4) = CS_SID_SAVEWINDOWCLOSE;
                        R(5) = gm_u32(R(31) + 1328);
                        gm_set_u32(R(5) + 644, R(0));
                        R(12) = gm_u32(R(31) + CS_STATE);
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x809301C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x809301E0: dCourseSelectManager_c::finalizeState_SaveButtonSelect (its StateID's, sinit) */
static void cs_finalizeState_SaveButtonSelect(GM_CTX) {
    return;
}

/* 0x809301F0: dCourseSelectManager_c::initializeState_SaveWindowClose (its StateID's, sinit) */
static void cs_initializeState_SaveWindowClose(GM_CTX) {
    return;
}

/* 0x80930200: dCourseSelectManager_c::executeState_SaveWindowClose (its StateID's, sinit) */
static void cs_executeState_SaveWindowClose(GM_CTX) {
    I2_FN(0x80930200u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(4) + 661);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(4) + 644);
        if (CMPS(R(0), 1) == 0) {
            BL(0x80930234u, hle_fn_2_1C1EC0);
            R(0) = 0;
            gm_set_u8(R(31) + 1346, (uint8_t)R(0));
        } else {
            { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = CS_SID_NOWSAVE;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80930258u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80930270: dCourseSelectManager_c::finalizeState_SaveWindowClose (its StateID's, sinit) */
static void cs_finalizeState_SaveWindowClose(GM_CTX) {
    return;
}

/* 0x80930280: dCourseSelectManager_c::initializeState_NowSave (its StateID's, sinit) */
static void cs_initializeState_NowSave(GM_CTX) {
    R(4) = 0;
    hle__Z8SaveGamePvb(ctx, base); return;
}

/* 0x80930290: dCourseSelectManager_c::executeState_NowSave (its StateID's, sinit) */
static void cs_executeState_NowSave(GM_CTX) {
    I2_FN(0x80930290u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    BL(0x809302B0u, hle_isNandBusy__10dSaveMng_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24648);
        R(0) = gm_u32(R(3) + 120);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + CS_STATE);
            R(3) = R(31) + CS_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CS_SID_SAVEERROR;
            ctx->ctr = R(12);
            { ctx->lr = 0x809302E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + CS_STATE);
            R(3) = R(31) + CS_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CS_SID_SAVEENDWINDOWONSTAGE;
            ctx->ctr = R(12);
            { ctx->lr = 0x80930308u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80930320: dCourseSelectManager_c::finalizeState_NowSave (its StateID's, sinit) */
static void cs_finalizeState_NowSave(GM_CTX) {
    return;
}

/* 0x80930330: dCourseSelectManager_c::initializeState_SaveEndWindowOnStage (its StateID's, sinit) */
static void cs_initializeState_SaveEndWindowOnStage(GM_CTX) {
    R(4) = gm_u32(R(3) + 1328);
    R(5) = 2;
    R(0) = 1;
    gm_set_u32(R(4) + 652, R(5));
    R(3) = gm_u32(R(3) + 1328);
    gm_set_u8(R(3) + 661, (uint8_t)R(0));
}

/* 0x80930350: dCourseSelectManager_c::executeState_SaveEndWindowOnStage (its StateID's, sinit) */
static void cs_executeState_SaveEndWindowOnStage(GM_CTX) {
    I2_FN(0x80930350u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) == 0) {
        BL(0x80930378u, GetInstance__Q24dHbm8Manage_cFv_80109340);
        R(0) = gm_u32(R(3) + 472);
        R(0) = R(0) & 0xFFFFFFDFu;
        gm_set_u32(R(3) + 472, R(0));
        BL(0x80930388u, GetInstance__Q26dReset8Manage_cFv_80107F10);
        R(4) = 0;
        BL(0x80930390u, ActiveSaveWindow__Q26dReset8Manage_cFb_80108160);
        R(3) = 0x80430000u;
        R(4) = 2304;
        R(3) = gm_u32(R(3) - 23448);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x809303ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + CS_STATE);
            R(3) = R(31) + CS_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CS_SID_SAVEENDANIMEWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x809303D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809303F0: dCourseSelectManager_c::finalizeState_SaveEndWindowOnStage (its StateID's, sinit) */
static void cs_finalizeState_SaveEndWindowOnStage(GM_CTX) {
    return;
}

/* 0x80930400: dCourseSelectManager_c::initializeState_SaveEndAnimeWait (its StateID's, sinit) */
static void cs_initializeState_SaveEndAnimeWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 1328);
    R(0) = 1;
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x80930410: dCourseSelectManager_c::executeState_SaveEndAnimeWait (its StateID's, sinit) */
static void cs_executeState_SaveEndAnimeWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    hle_fn_2_1C1EC0(ctx, base); return;
}

/* 0x80930424: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_30424(GM_CTX) {
    return;
}

/* 0x80930430: dCourseSelectManager_c::finalizeState_SaveEndAnimeWait (its StateID's, sinit) */
static void cs_finalizeState_SaveEndAnimeWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1346, (uint8_t)R(0));
}

/* 0x80930440: dCourseSelectManager_c::initializeState_InterruptSaveWindowOpen (its StateID's, sinit) */
static void cs_initializeState_InterruptSaveWindowOpen(GM_CTX) {
    I2_FN(0x80930440u);
    NV_R(31, R(3));
    BL(0x80930458u, hle_fn_800FD1F0);
    R(3) = gm_u32(R(31) + 1328);
    R(4) = 15;
    R(0) = 1;
    gm_set_u32(R(3) + 652, R(4));
    R(3) = gm_u32(R(31) + 1328);
    gm_set_u8(R(3) + 661, (uint8_t)R(0));
}

/* 0x80930490: dCourseSelectManager_c::executeState_InterruptSaveWindowOpen (its StateID's, sinit) */
static void cs_executeState_InterruptSaveWindowOpen(GM_CTX) {
    R(4) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + CS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CS_SID_INTERRUPTSAVEBUTTONSELECT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809304B8: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_304b8(GM_CTX) {
    return;
}

/* 0x809304C0: dCourseSelectManager_c::finalizeState_InterruptSaveWindowOpen (its StateID's, sinit) */
static void cs_finalizeState_InterruptSaveWindowOpen(GM_CTX) {
    return;
}

/* 0x809304D0: dCourseSelectManager_c::initializeState_InterruptSaveButtonSelect (its StateID's, sinit) */
static void cs_initializeState_InterruptSaveButtonSelect(GM_CTX) {
    return;
}

/* 0x809304E0: dCourseSelectManager_c::executeState_InterruptSaveButtonSelect (its StateID's, sinit) */
static void cs_executeState_InterruptSaveButtonSelect(GM_CTX) {
    I2_FN(0x809304E0u);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(5) + 663);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(4) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(3) = gm_u32(GAMEKEY_P);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 4);
        R(3) = gm_u32(R(3) + 28);
        R(0) = R(3) & 0x8u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u32(R(5) + 644, R(0));
        } else {
            R(0) = R(3) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u32(R(5) + 644, R(0));
            } else {
                R(3) = 0x80430000u;
                R(4) = 2304;
                R(3) = gm_u32(R(3) - 23448);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 32);
                ctx->ctr = R(12);
                { ctx->lr = 0x8093056Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(5) = gm_u32(R(31) + 1328);
                    NV_R(30, 1);
                    R(3) = R(31) + CS_STATE;
                    gm_set_u8(R(5) + 662, (uint8_t)R(30));
                    R(4) = CS_SID_INTERRUPTSAVEWINDOWCLOSE;
                    R(12) = gm_u32(R(31) + CS_STATE);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8093059Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = gm_u32(R(31) + 1328);
                    R(0) = gm_u32(R(3) + 644);
                    if (CMPS(R(0), 1) != 0) {
                        gm_set_u8(R(3) + 666, (uint8_t)R(30));
                        BL(0x809305B4u, GetInstance__Q24dHbm8Manage_cFv_80109340);
                        R(0) = gm_u32(R(3) + 472);
                        R(0) = R(0) | 0x20u;
                        gm_set_u32(R(3) + 472, R(0));
                        BL(0x809305C4u, GetInstance__Q26dReset8Manage_cFv_80107F10);
                        R(4) = 1;
                        BL(0x809305CCu, ActiveSaveWindow__Q26dReset8Manage_cFb_80108160);
                    }
                } else {
                    R(3) = 0;
                    BL(0x809305D8u, _Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei_800B53A0);
                    if (CMPS(R(3), 0) != 0) {
                        R(5) = gm_u32(R(31) + 1328);
                        R(0) = 1;
                        R(3) = R(31) + CS_STATE;
                        gm_set_u8(R(5) + 665, (uint8_t)R(0));
                        R(4) = CS_SID_INTERRUPTSAVEWINDOWCLOSE;
                        R(5) = gm_u32(R(31) + 1328);
                        gm_set_u32(R(5) + 644, R(0));
                        R(12) = gm_u32(R(31) + CS_STATE);
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80930610u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x80930630: dCourseSelectManager_c::finalizeState_InterruptSaveButtonSelect (its StateID's, sinit) */
static void cs_finalizeState_InterruptSaveButtonSelect(GM_CTX) {
    return;
}

/* 0x80930640: dCourseSelectManager_c::initializeState_InterruptSaveWindowClose (its StateID's, sinit) */
static void cs_initializeState_InterruptSaveWindowClose(GM_CTX) {
    return;
}

/* 0x80930650: dCourseSelectManager_c::executeState_InterruptSaveWindowClose (its StateID's, sinit) */
static void cs_executeState_InterruptSaveWindowClose(GM_CTX) {
    R(4) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(4) + 661);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(4) + 644);
    if (CMPS(R(0), 1) == 0) {
        hle_fn_2_1C1EC0(ctx, base); return;
    }
    { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CS_SID_INTERRUPTNOWSAVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80930688: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_30688(GM_CTX) {
    return;
}

/* 0x80930690: dCourseSelectManager_c::finalizeState_InterruptSaveWindowClose (its StateID's, sinit) */
static void cs_finalizeState_InterruptSaveWindowClose(GM_CTX) {
    return;
}

/* 0x809306A0: dCourseSelectManager_c::initializeState_InterruptNowSave (its StateID's, sinit) */
static void cs_initializeState_InterruptNowSave(GM_CTX) {
    R(4) = 1;
    hle__Z8SaveGamePvb(ctx, base); return;
}

/* 0x809306B0: dCourseSelectManager_c::executeState_InterruptNowSave (its StateID's, sinit) */
static void cs_executeState_InterruptNowSave(GM_CTX) {
    I2_FN(0x809306B0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    BL(0x809306D0u, hle_isNandBusy__10dSaveMng_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24648);
        R(0) = gm_u32(R(3) + 120);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + CS_STATE);
            R(3) = R(31) + CS_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CS_SID_SAVEERROR;
            ctx->ctr = R(12);
            { ctx->lr = 0x80930708u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + CS_STATE);
            R(3) = R(31) + CS_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CS_SID_INTERRUPTSAVEENDWINDOWONSTAGE;
            ctx->ctr = R(12);
            { ctx->lr = 0x80930728u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80930740: dCourseSelectManager_c::finalizeState_InterruptNowSave (its StateID's, sinit) */
static void cs_finalizeState_InterruptNowSave(GM_CTX) {
    return;
}

/* 0x80930750: dCourseSelectManager_c::initializeState_InterruptSaveEndWindowOnStage (its StateID's, sinit) */
static void cs_initializeState_InterruptSaveEndWindowOnStage(GM_CTX) {
    R(4) = gm_u32(R(3) + 1328);
    R(5) = 16;
    R(0) = 1;
    gm_set_u32(R(4) + 652, R(5));
    R(3) = gm_u32(R(3) + 1328);
    gm_set_u8(R(3) + 661, (uint8_t)R(0));
}

/* 0x80930770: dCourseSelectManager_c::executeState_InterruptSaveEndWindowOnStage (its StateID's, sinit) */
static void cs_executeState_InterruptSaveEndWindowOnStage(GM_CTX) {
    I2_FN(0x80930770u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) == 0) {
        BL(0x80930798u, GetInstance__Q24dHbm8Manage_cFv_80109340);
        R(0) = gm_u32(R(3) + 472);
        R(0) = R(0) & 0xFFFFFFDFu;
        gm_set_u32(R(3) + 472, R(0));
        BL(0x809307A8u, GetInstance__Q26dReset8Manage_cFv_80107F10);
        R(4) = 0;
        BL(0x809307B0u, ActiveSaveWindow__Q26dReset8Manage_cFb_80108160);
        R(3) = 0x80430000u;
        R(4) = 2304;
        R(3) = gm_u32(R(3) - 23448);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x809307CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + CS_STATE);
            R(3) = R(31) + CS_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CS_SID_INTERRUPTSAVEENDANIMEWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x809307F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80930810: dCourseSelectManager_c::finalizeState_InterruptSaveEndWindowOnStage (its StateID's, sinit) */
static void cs_finalizeState_InterruptSaveEndWindowOnStage(GM_CTX) {
    return;
}

/* 0x80930820: dCourseSelectManager_c::initializeState_InterruptSaveEndAnimeWait (its StateID's, sinit) */
static void cs_initializeState_InterruptSaveEndAnimeWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1328);
    R(0) = 1;
    gm_set_u8(R(4) + 662, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 1328);
    gm_set_u8(R(3) + 664, (uint8_t)R(0));
}

/* 0x80930840: dCourseSelectManager_c::executeState_InterruptSaveEndAnimeWait (its StateID's, sinit) */
static void cs_executeState_InterruptSaveEndAnimeWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + CS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CS_SID_TITLESCENECHANGEWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80930868: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_30868(GM_CTX) {
    return;
}

/* 0x80930870: dCourseSelectManager_c::finalizeState_InterruptSaveEndAnimeWait (its StateID's, sinit) */
static void cs_finalizeState_InterruptSaveEndAnimeWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 172);
    R(0) = 0;
    gm_set_u8(R(3) + 627, (uint8_t)R(0));
}

/* 0x80930880: dCourseSelectManager_c::initializeState_WorldSelect (its StateID's, sinit) */
static void cs_initializeState_WorldSelect(GM_CTX) {
    I2_FN(0x80930880u);
    R(0) = 1;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 192);
    gm_set_u8(R(4) + 691, (uint8_t)R(0));
    R(3) = gm_u32(R(4) + 620);
    gm_set_u8(R(3) + 553, (uint8_t)R(0));
    BL(0x809308ACu, hle_fn_2_1713D0);
    R(4) = gm_u32(R(31) + 192);
    R(0) = R(3) & 0xFFu;
    R(3) = R(31);
    gm_set_u32(R(4) + 636, R(0));
    BL(0x809308C0u, hle_fn_2_1C39D0);
    R(3) = R(31);
    BL(0x809308C8u, hle_fn_2_1C3950);
    R(3) = 0x80430000u;
    R(4) = 121;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x809308DCu, hle_startSystemSe__11SndAudioMgrFUiUl);
}

/* 0x809308F0: dCourseSelectManager_c::executeState_WorldSelect (its StateID's, sinit) */
static void cs_executeState_WorldSelect(GM_CTX) {
    I2_FN(0x809308F0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 192);
    R(0) = gm_u8(R(4) + 691);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 1343, (uint8_t)R(0));
        BL(0x80930920u, hle_fn_2_1C3970);
        R(3) = R(31);
        BL(0x80930928u, hle_fn_2_1C38F0);
        R(12) = gm_u32(R(31) + CS_STATE);
        R(3) = R(31) + CS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CS_SID_KEYWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80930944u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80930960: dCourseSelectManager_c::finalizeState_WorldSelect (its StateID's, sinit) */
static void cs_finalizeState_WorldSelect(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1289, (uint8_t)R(0));
}

/* 0x80930970: dCourseSelectManager_c::initializeState_EasyPairingWait (its StateID's, sinit) */
static void cs_initializeState_EasyPairingWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 176);
    R(0) = 1;
    gm_set_u8(R(5) + 1663, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 116);
    gm_set_u8(R(4) + 668, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 132);
    gm_set_u8(R(4) + 673, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 120);
    gm_set_u8(R(4) + 668, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 136);
    gm_set_u8(R(4) + 673, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 124);
    gm_set_u8(R(4) + 668, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 140);
    gm_set_u8(R(4) + 673, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 128);
    gm_set_u8(R(4) + 668, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 144);
    gm_set_u8(R(4) + 673, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 1304);
    gm_set_u8(R(4) + 612, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 1308);
    gm_set_u8(R(4) + 612, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 1312);
    gm_set_u8(R(4) + 612, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 1316);
    gm_set_u8(R(4) + 612, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 1320);
    gm_set_u8(R(3) + 633, (uint8_t)R(0));
}

/* 0x809309F0: dCourseSelectManager_c::executeState_EasyPairingWait (its StateID's, sinit) */
static void cs_executeState_EasyPairingWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1320);
    R(0) = gm_u8(R(4) + 633);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + CS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CS_SID_CHARACTERCHANGEWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80930A18: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_30a18(GM_CTX) {
    return;
}

/* 0x80930A20: dCourseSelectManager_c::finalizeState_EasyPairingWait (its StateID's, sinit) */
static void cs_finalizeState_EasyPairingWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 176);
    R(0) = 0;
    gm_set_u8(R(5) + 1663, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 116);
    gm_set_u8(R(4) + 668, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 132);
    gm_set_u8(R(4) + 673, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 120);
    gm_set_u8(R(4) + 668, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 136);
    gm_set_u8(R(4) + 673, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 124);
    gm_set_u8(R(4) + 668, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 140);
    gm_set_u8(R(4) + 673, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 128);
    gm_set_u8(R(4) + 668, (uint8_t)R(0));
    R(4) = gm_u32(R(5) + 144);
    gm_set_u8(R(4) + 673, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 1304);
    gm_set_u8(R(4) + 612, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 1308);
    gm_set_u8(R(4) + 612, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 1312);
    gm_set_u8(R(4) + 612, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 1316);
    gm_set_u8(R(3) + 612, (uint8_t)R(0));
}

/* 0x80930A90: dCourseSelectManager_c::initializeState_SaveError (its StateID's, sinit) */
static void cs_initializeState_SaveError(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24648);
    R(0) = 1;
    R(4) = gm_u32(R(4) - 23848);
    R(3) = gm_u32(R(3) + 120);
    gm_set_u8(R(4) + 2959, (uint8_t)R(0));
    gm_set_u32(R(4) + 2896, R(3));
}

/* 0x80930AC0: dCourseSelectManager_c::executeState_SaveError (its StateID's, sinit) */
static void cs_executeState_SaveError(GM_CTX) {
    R(4) = 0x80430000u;
    R(6) = 0x80430000u;
    R(0) = gm_u8(WARN_CREATED);
    R(5) = 0;
    R(6) = gm_u32(R(6) - 23848);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80430000u;
        R(0) = gm_u8(WARN_CHECK);
        if (CMPS(R(0), 0) != 0) {
            R(5) = 1;
        }
    }
    if (CMPS(R(5), 0) != 0) return;
    R(0) = gm_u32(R(6) + 2816);
    if (CMPS(R(0), 1) >= 0) return;
    R(0) = gm_u8(R(3) + 1346);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = CS_SID_MENUSELECT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CS_SID_KEYWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80930B40: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_30b40(GM_CTX) {
    return;
}

/* 0x80930B50: dCourseSelectManager_c::finalizeState_SaveError (its StateID's, sinit) */
static void cs_finalizeState_SaveError(GM_CTX) {
    return;
}

/* 0x80930B60: dCourseSelectManager_c::initializeState_TitleConfirmationWindowOpen (its StateID's, sinit) */
static void cs_initializeState_TitleConfirmationWindowOpen(GM_CTX) {
    R(4) = gm_u32(R(3) + 1328);
    R(5) = 10;
    R(0) = 1;
    gm_set_u32(R(4) + 652, R(5));
    R(3) = gm_u32(R(3) + 1328);
    gm_set_u8(R(3) + 661, (uint8_t)R(0));
}

/* 0x80930B80: dCourseSelectManager_c::executeState_TitleConfirmationWindowOpen (its StateID's, sinit) */
static void cs_executeState_TitleConfirmationWindowOpen(GM_CTX) {
    R(4) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + CS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CS_SID_TITLECONFIRMATIONBUTTONSELECT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80930BA8: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_30ba8(GM_CTX) {
    return;
}

/* 0x80930BB0: dCourseSelectManager_c::finalizeState_TitleConfirmationWindowOpen (its StateID's, sinit) */
static void cs_finalizeState_TitleConfirmationWindowOpen(GM_CTX) {
    return;
}

/* 0x80930BC0: dCourseSelectManager_c::initializeState_TitleConfirmationButtonSelect (its StateID's, sinit) */
static void cs_initializeState_TitleConfirmationButtonSelect(GM_CTX) {
    return;
}

/* 0x80930BD0: dCourseSelectManager_c::executeState_TitleConfirmationButtonSelect (its StateID's, sinit) */
static void cs_executeState_TitleConfirmationButtonSelect(GM_CTX) {
    I2_FN(0x80930BD0u);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(5) + 663);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(4) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(3) = gm_u32(GAMEKEY_P);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 4);
        R(3) = gm_u32(R(3) + 28);
        R(0) = R(3) & 0x8u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u32(R(5) + 644, R(0));
        } else {
            R(0) = R(3) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u32(R(5) + 644, R(0));
            } else {
                R(3) = 0x80430000u;
                R(4) = 2304;
                R(3) = gm_u32(R(3) - 23448);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 32);
                ctx->ctr = R(12);
                { ctx->lr = 0x80930C58u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(31) + 1328);
                    R(4) = 1;
                    gm_set_u8(R(3) + 662, (uint8_t)R(4));
                    R(3) = gm_u32(R(31) + 1328);
                    R(0) = gm_u32(R(3) + 644);
                    if (CMPS(R(0), 1) != 0) {
                        gm_set_u8(R(3) + 664, (uint8_t)R(4));
                    }
                    R(12) = gm_u32(R(31) + CS_STATE);
                    R(3) = R(31) + CS_STATE;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = CS_SID_TITLECONFIRMATIONHITANIMEENDWA;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80930C9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(3) = 0;
                    BL(0x80930CA8u, _Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei_800B53A0);
                    if (CMPS(R(3), 0) != 0) {
                        R(5) = gm_u32(R(31) + 1328);
                        R(0) = 1;
                        R(3) = R(31) + CS_STATE;
                        gm_set_u8(R(5) + 665, (uint8_t)R(0));
                        R(4) = CS_SID_TITLECONFIRMATIONHITANIMEENDWA;
                        R(5) = gm_u32(R(31) + 1328);
                        gm_set_u32(R(5) + 644, R(0));
                        R(12) = gm_u32(R(31) + CS_STATE);
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80930CE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x80930D00: dCourseSelectManager_c::finalizeState_TitleConfirmationButtonSelect (its StateID's, sinit) */
static void cs_finalizeState_TitleConfirmationButtonSelect(GM_CTX) {
    return;
}

/* 0x80930D10: dCourseSelectManager_c::initializeState_TitleConfirmationHitAnimeEndWait (its StateID's, sinit) */
static void cs_initializeState_TitleConfirmationHitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80930D20: dCourseSelectManager_c::executeState_TitleConfirmationHitAnimeEndWait (its StateID's, sinit) */
static void cs_executeState_TitleConfirmationHitAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(4) + 644);
    if (CMPS(R(0), 1) == 0) {
        hle_fn_2_1C1EC0(ctx, base); return;
    }
    { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CS_SID_TITLESCENECHANGEWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80930D58: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_30d58(GM_CTX) {
    return;
}

/* 0x80930D60: dCourseSelectManager_c::finalizeState_TitleConfirmationHitAnimeEndWait (its StateID's, sinit) */
static void cs_finalizeState_TitleConfirmationHitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80930D70: dCourseSelectManager_c::initializeState_TitleSceneChangeWait (its StateID's, sinit) */
static void cs_initializeState_TitleSceneChangeWait(GM_CTX) {
    R(3) = 0;
    R(4) = 0;
    hle_startTitle__17dScRestartCrsin_cFUcb(ctx, base); return;
}

/* 0x80930D80: dCourseSelectManager_c::executeState_TitleSceneChangeWait (its StateID's, sinit) */
static void cs_executeState_TitleSceneChangeWait(GM_CTX) {
    return;
}

/* 0x80930D90: dCourseSelectManager_c::finalizeState_TitleSceneChangeWait (its StateID's, sinit) */
static void cs_finalizeState_TitleSceneChangeWait(GM_CTX) {
    return;
}

/* 0x80930DA0: dCourseSelectManager_c::initializeState_MsgOpenAnimeEndWait (its StateID's, sinit) */
static void cs_initializeState_MsgOpenAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1348, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 1372);
    R(0) = 1;
    R(3) = gm_u32(R(3) + 1332);
    gm_set_u8(R(3) + 597, (uint8_t)R(0));
    gm_set_u8(R(3) + 598, (uint8_t)R(0));
    gm_set_u32(R(3) + 604, R(4));
}

/* 0x80930DD0: dCourseSelectManager_c::executeState_MsgOpenAnimeEndWait (its StateID's, sinit) */
static void cs_executeState_MsgOpenAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1332);
    R(0) = gm_u8(R(4) + 600);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + CS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CS_SID_MSGDISPENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80930DF8: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_30df8(GM_CTX) {
    return;
}

/* 0x80930E00: dCourseSelectManager_c::finalizeState_MsgOpenAnimeEndWait (its StateID's, sinit) */
static void cs_finalizeState_MsgOpenAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80930E10: dCourseSelectManager_c::initializeState_MsgDispEndWait (its StateID's, sinit) */
static void cs_initializeState_MsgDispEndWait(GM_CTX) {
    return;
}

/* 0x80930E20: dCourseSelectManager_c::executeState_MsgDispEndWait (its StateID's, sinit) */
static void cs_executeState_MsgDispEndWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 1349);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + CS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CS_SID_MSGEXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80930E44: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_30e44(GM_CTX) {
    return;
}

/* 0x80930E50: dCourseSelectManager_c::finalizeState_MsgDispEndWait (its StateID's, sinit) */
static void cs_finalizeState_MsgDispEndWait(GM_CTX) {
    return;
}

/* 0x80930E60: dCourseSelectManager_c::initializeState_MsgExitAnimeEndWait (its StateID's, sinit) */
static void cs_initializeState_MsgExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1349, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 1332);
    R(0) = 1;
    gm_set_u8(R(3) + 599, (uint8_t)R(0));
}

/* 0x80930E80: dCourseSelectManager_c::executeState_MsgExitAnimeEndWait (its StateID's, sinit) */
static void cs_executeState_MsgExitAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1332);
    R(0) = gm_u8(R(4) + 600);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + CS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CS_SID_KEYWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80930EA8: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_30ea8(GM_CTX) {
    return;
}

/* 0x80930EB0: dCourseSelectManager_c::finalizeState_MsgExitAnimeEndWait (its StateID's, sinit) */
static void cs_finalizeState_MsgExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1350, (uint8_t)R(0));
}

/* 0x80930EC0: dCourseSelectManager_c::initializeState_YesNoWindowOpenAnimeEndWait (its StateID's, sinit) */
static void cs_initializeState_YesNoWindowOpenAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1328);
    R(0) = 1;
    R(5) = gm_u32(R(3) + 1372);
    gm_set_u32(R(4) + 652, R(5));
    R(3) = gm_u32(R(3) + 1328);
    gm_set_u8(R(3) + 661, (uint8_t)R(0));
}

/* 0x80930EE0: dCourseSelectManager_c::executeState_YesNoWindowOpenAnimeEndWait (its StateID's, sinit) */
static void cs_executeState_YesNoWindowOpenAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + CS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CS_SID_YESNOWINDOWDISPENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80930F08: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_30f08(GM_CTX) {
    return;
}

/* 0x80930F10: dCourseSelectManager_c::finalizeState_YesNoWindowOpenAnimeEndWait (its StateID's, sinit) */
static void cs_finalizeState_YesNoWindowOpenAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80930F20: dCourseSelectManager_c::initializeState_YesNoWindowDispEndWait (its StateID's, sinit) */
static void cs_initializeState_YesNoWindowDispEndWait(GM_CTX) {
    return;
}

/* 0x80930F30: dCourseSelectManager_c::executeState_YesNoWindowDispEndWait (its StateID's, sinit) */
static void cs_executeState_YesNoWindowDispEndWait(GM_CTX) {
    I2_FN(0x80930F30u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(MPAD_G_CURRENTCORE);
    R(4) = 2304;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80930F60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + CS_STATE);
        R(3) = R(31) + CS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CS_SID_YESNOWINDOWEXITANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80930F84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80930FA0: dCourseSelectManager_c::finalizeState_YesNoWindowDispEndWait (its StateID's, sinit) */
static void cs_finalizeState_YesNoWindowDispEndWait(GM_CTX) {
    return;
}

/* 0x80930FB0: dCourseSelectManager_c::initializeState_YesNoWindowExitAnimeEndWait (its StateID's, sinit) */
static void cs_initializeState_YesNoWindowExitAnimeEndWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 1328);
    R(0) = 1;
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x80930FC0: dCourseSelectManager_c::executeState_YesNoWindowExitAnimeEndWait (its StateID's, sinit) */
static void cs_executeState_YesNoWindowExitAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1328);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + CS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CS_SID_KEYWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80930FE8: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_30fe8(GM_CTX) {
    return;
}

/* 0x80930FF0: dCourseSelectManager_c::finalizeState_YesNoWindowExitAnimeEndWait (its StateID's, sinit) */
static void cs_finalizeState_YesNoWindowExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1351, (uint8_t)R(0));
}

/* 0x80931000: dCourseSelectManager_c::initializeState_LetterWindowWait (its StateID's, sinit) */
static void cs_initializeState_LetterWindowWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 1336);
    R(0) = 1;
    gm_set_u8(R(3) + 593, (uint8_t)R(0));
    gm_set_u32(R(3) + 596, R(0));
}

/* 0x80931020: dCourseSelectManager_c::executeState_LetterWindowWait (its StateID's, sinit) */
static void cs_executeState_LetterWindowWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1336);
    R(0) = gm_u8(R(4) + 593);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + CS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CS_SID_KEYWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80931048: (empty; no StateID or vtable here refers to it) (by use) */
static void cs_noop_31048(GM_CTX) {
    return;
}

/* 0x80931050: dCourseSelectManager_c::finalizeState_LetterWindowWait (its StateID's, sinit) */
static void cs_finalizeState_LetterWindowWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1357, (uint8_t)R(0));
}

/* 0x80931060: not read further (by use): no calls; fields + 1282 */
static void cs_31060(GM_CTX) {
    R(0) = gm_u8(R(3) + 1282);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = 0x80430000u;
    R(5) = 1;
    R(0) = gm_u32(D_8042B150);
    R(4) = 0;
    gm_set_u8(R(3) + 1282, (uint8_t)R(5));
    gm_set_u8(R(3) + 1284, (uint8_t)R(5));
    gm_set_u8(R(3) + 1283, (uint8_t)R(4));
    gm_set_u32(R(3) + 1264, R(0));
    gm_set_u8(R(3) + 1285, (uint8_t)R(4));
}

/* 0x809310A0: not read further (by use): no calls; fields + 1282 */
static void cs_310a0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1282);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 0;
    R(4) = 1;
    gm_set_u8(R(3) + 1282, (uint8_t)R(4));
    gm_set_u8(R(3) + 1284, (uint8_t)R(4));
    gm_set_u8(R(3) + 1283, (uint8_t)R(0));
    gm_set_u8(R(3) + 1285, (uint8_t)R(0));
    gm_set_u32(R(3) + 1264, R(0));
}

/* 0x809310D0: not read further (by use): no calls; fields + 1282 */
static void cs_310d0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1282);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = 1;
    R(0) = 0;
    gm_set_u8(R(3) + 1282, (uint8_t)R(4));
    gm_set_u8(R(3) + 1284, (uint8_t)R(4));
    gm_set_u8(R(3) + 1283, (uint8_t)R(0));
    gm_set_u32(R(3) + 1264, R(0));
    gm_set_u8(R(3) + 1285, (uint8_t)R(4));
}

/* 0x80931100: + 1283 set, + 1285 / + 1282 cleared (by use) */
static void cs_close(GM_CTX) {
    R(0) = 0;
    R(4) = 1;
    gm_set_u8(R(3) + 1283, (uint8_t)R(4));
    gm_set_u8(R(3) + 1285, (uint8_t)R(0));
    gm_set_u8(R(3) + 1282, (uint8_t)R(0));
}

/* 0x80931120: not read further (by use): no calls; fields + 1278 */
static void cs_31120(GM_CTX) {
    R(0) = gm_u8(R(3) + 1278);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 0;
    R(4) = 1;
    gm_set_u8(R(3) + 1278, (uint8_t)R(4));
    gm_set_u8(R(3) + 1280, (uint8_t)R(4));
    gm_set_u8(R(3) + 1279, (uint8_t)R(0));
    gm_set_u8(R(3) + 1281, (uint8_t)R(0));
    gm_set_u32(R(3) + 1260, R(0));
}

/* 0x80931150: not read further (by use): no calls; fields + 1278 */
static void cs_31150(GM_CTX) {
    R(0) = gm_u8(R(3) + 1278);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = 1;
    R(0) = 0;
    gm_set_u8(R(3) + 1278, (uint8_t)R(4));
    gm_set_u8(R(3) + 1280, (uint8_t)R(4));
    gm_set_u8(R(3) + 1279, (uint8_t)R(0));
    gm_set_u32(R(3) + 1260, R(0));
    gm_set_u8(R(3) + 1281, (uint8_t)R(4));
}

/* 0x80931180: + 1279 set (by use) */
static void cs_setFlag1279(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1279, (uint8_t)R(0));
}

/* 0x80931190: + 1280 (by use) */
static void cs_flag1280(GM_CTX) {
    R(3) = gm_u8(R(3) + 1280);
}

/* 0x809311A0: not read further (by use): no calls */
static void cs_311a0(GM_CTX) {
    R(4) = 1;
    R(0) = 0;
    gm_set_u8(R(3) + 1286, (uint8_t)R(4));
    gm_set_u8(R(3) + 1288, (uint8_t)R(4));
    gm_set_u8(R(3) + 1287, (uint8_t)R(0));
    gm_set_u8(R(3) + 1294, (uint8_t)R(4));
    gm_set_u8(R(3) + 1295, (uint8_t)R(0));
}

/* 0x809311C0: not read further (by use): no calls */
static void cs_311c0(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1287, (uint8_t)R(0));
    gm_set_u8(R(3) + 1295, (uint8_t)R(0));
}

/* 0x809311D0: not read further (by use): no calls */
static void cs_311d0(GM_CTX) {
    R(4) = 1;
    R(0) = 0;
    gm_set_u8(R(3) + 1341, (uint8_t)R(4));
    gm_set_u8(R(3) + 1344, (uint8_t)R(0));
}

/* 0x809311F0: not read further (by use): no calls; fields + 568, + 1304 */
static void cs_311f0(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(5) = PY_PLAYER_TYPE;
    R(0) = gm_u32(R(5) + R(0));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 1304);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(3) + 568);
}

/* 0x80931230: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void cs_stateFct_build(GM_CTX) {
    I2_FN(0x80931230u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80931260u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80931290: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void cs_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x809312A0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void cs_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809312C0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void cs_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809312E0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void cs_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80931300: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098F018 + 0x5C) */
static void cs_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80931310: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098F018 + 0x64) */
static void cs_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80931320: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098F018 + 0x6C) */
static void cs_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80931330: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098F018 + 0x70) */
static void cs_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80931340: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098F018 + 0x74) */
static void cs_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80931350: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098F018 + 0x78) */
static void cs_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80931360: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098F018 + 0x7C) */
static void cs_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80931400: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void cs_sinit(GM_CTX) {
    I2_FN(0x80931400u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 1312;
    R(4) = CS_RO_E218;
    R(3) = 0x80430000u;
    NV_R(28, CS_DATA_EFD8);
    LFS(2, R(4) + 20);
    R(6) = R(28) + 16;
    LFS(1, R(4) + 24);
    LFS(0, R(4) + 28);
    R(0) = gm_u32(OBJ_INIT_12);
    NV_R(29, CS_BSS_2388);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_CS_DESTROYFORCELIST;
    R(5) = R(29) + 0;
    STFS(sp + 1268, 2);
    R(3) = 0;
    STFS(sp + 1272, 1);
    STFS(sp + 1276, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80931474u, __register_global_object_8076D820);
    R(7) = R(28) + 416;
    R(6) = R(28) + 428;
    R(5) = R(28) + 440;
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(OBJ_INIT_G));
    R(4) = R(28) + 1676;
    NV_R(27, gm_u32(R(28) + 416));
    R(3) = R(29) + 32;
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(28) + 428);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 440);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(29) + 12, R(30));
    gm_set_u32(sp + 1232, R(27));
    gm_set_u32(sp + 1236, R(12));
    gm_set_u32(sp + 1240, R(11));
    gm_set_u32(sp + 1244, R(10));
    gm_set_u32(sp + 1248, R(9));
    gm_set_u32(sp + 1252, R(8));
    gm_set_u32(sp + 1256, R(7));
    gm_set_u32(sp + 1260, R(6));
    gm_set_u32(sp + 1264, R(0));
    BL(0x809314E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 32;
    NV_R(27, gm_u32(sp + 1256));
    NV_R(30, CS_DATA_FDA0);
    R(12) = gm_u32(sp + 1260);
    NV_R(31, 0x80930000u);
    R(11) = gm_u32(sp + 1264);
    R(4) = R(31) + 11904;
    R(10) = gm_u32(sp + 1244);
    R(5) = R(29) + 20;
    R(9) = gm_u32(sp + 1248);
    R(8) = gm_u32(sp + 1252);
    R(7) = gm_u32(sp + 1232);
    R(6) = gm_u32(sp + 1236);
    R(0) = gm_u32(sp + 1240);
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
    BL(0x80931548u, __register_global_object_8076D820);
    R(3) = R(28) + 452;
    R(6) = R(28) + 464;
    R(5) = R(28) + 476;
    NV_R(27, gm_u32(R(28) + 452));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1720;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 96;
    R(10) = gm_u32(R(28) + 464);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 476);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1196, R(27));
    gm_set_u32(sp + 1200, R(12));
    gm_set_u32(sp + 1204, R(11));
    gm_set_u32(sp + 1208, R(10));
    gm_set_u32(sp + 1212, R(9));
    gm_set_u32(sp + 1216, R(8));
    gm_set_u32(sp + 1220, R(7));
    gm_set_u32(sp + 1224, R(6));
    gm_set_u32(sp + 1228, R(0));
    BL(0x809315A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 96;
    NV_R(27, gm_u32(sp + 1220));
    R(12) = gm_u32(sp + 1224);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 1228);
    R(5) = R(29) + 80;
    R(10) = gm_u32(sp + 1208);
    R(9) = gm_u32(sp + 1212);
    R(8) = gm_u32(sp + 1216);
    R(7) = gm_u32(sp + 1196);
    R(6) = gm_u32(sp + 1200);
    R(0) = gm_u32(sp + 1204);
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
    BL(0x80931604u, __register_global_object_8076D820);
    R(3) = R(28) + 488;
    R(6) = R(28) + 500;
    R(5) = R(28) + 512;
    NV_R(27, gm_u32(R(28) + 488));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1768;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 160;
    R(10) = gm_u32(R(28) + 500);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 512);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1160, R(27));
    gm_set_u32(sp + 1164, R(12));
    gm_set_u32(sp + 1168, R(11));
    gm_set_u32(sp + 1172, R(10));
    gm_set_u32(sp + 1176, R(9));
    gm_set_u32(sp + 1180, R(8));
    gm_set_u32(sp + 1184, R(7));
    gm_set_u32(sp + 1188, R(6));
    gm_set_u32(sp + 1192, R(0));
    BL(0x80931664u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 160;
    NV_R(27, gm_u32(sp + 1184));
    R(12) = gm_u32(sp + 1188);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 1192);
    R(5) = R(29) + 144;
    R(10) = gm_u32(sp + 1172);
    R(9) = gm_u32(sp + 1176);
    R(8) = gm_u32(sp + 1180);
    R(7) = gm_u32(sp + 1160);
    R(6) = gm_u32(sp + 1164);
    R(0) = gm_u32(sp + 1168);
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
    BL(0x809316C0u, __register_global_object_8076D820);
    R(3) = R(28) + 524;
    R(6) = R(28) + 536;
    R(5) = R(28) + 548;
    NV_R(27, gm_u32(R(28) + 524));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1816;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 224;
    R(10) = gm_u32(R(28) + 536);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 548);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1124, R(27));
    gm_set_u32(sp + 1128, R(12));
    gm_set_u32(sp + 1132, R(11));
    gm_set_u32(sp + 1136, R(10));
    gm_set_u32(sp + 1140, R(9));
    gm_set_u32(sp + 1144, R(8));
    gm_set_u32(sp + 1148, R(7));
    gm_set_u32(sp + 1152, R(6));
    gm_set_u32(sp + 1156, R(0));
    BL(0x80931720u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 224;
    NV_R(27, gm_u32(sp + 1148));
    R(12) = gm_u32(sp + 1152);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 1156);
    R(5) = R(29) + 208;
    R(10) = gm_u32(sp + 1136);
    R(9) = gm_u32(sp + 1140);
    R(8) = gm_u32(sp + 1144);
    R(7) = gm_u32(sp + 1124);
    R(6) = gm_u32(sp + 1128);
    R(0) = gm_u32(sp + 1132);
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
    BL(0x8093177Cu, __register_global_object_8076D820);
    R(3) = R(28) + 560;
    R(6) = R(28) + 572;
    R(5) = R(28) + 584;
    NV_R(27, gm_u32(R(28) + 560));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1856;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 288;
    R(10) = gm_u32(R(28) + 572);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 584);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1088, R(27));
    gm_set_u32(sp + 1092, R(12));
    gm_set_u32(sp + 1096, R(11));
    gm_set_u32(sp + 1100, R(10));
    gm_set_u32(sp + 1104, R(9));
    gm_set_u32(sp + 1108, R(8));
    gm_set_u32(sp + 1112, R(7));
    gm_set_u32(sp + 1116, R(6));
    gm_set_u32(sp + 1120, R(0));
    BL(0x809317DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 288;
    NV_R(27, gm_u32(sp + 1112));
    R(12) = gm_u32(sp + 1116);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 1120);
    R(5) = R(29) + 272;
    R(10) = gm_u32(sp + 1100);
    R(9) = gm_u32(sp + 1104);
    R(8) = gm_u32(sp + 1108);
    R(7) = gm_u32(sp + 1088);
    R(6) = gm_u32(sp + 1092);
    R(0) = gm_u32(sp + 1096);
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
    BL(0x80931838u, __register_global_object_8076D820);
    R(3) = R(28) + 596;
    R(6) = R(28) + 608;
    R(5) = R(28) + 620;
    NV_R(27, gm_u32(R(28) + 596));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1900;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 352;
    R(10) = gm_u32(R(28) + 608);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 620);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1052, R(27));
    gm_set_u32(sp + 1056, R(12));
    gm_set_u32(sp + 1060, R(11));
    gm_set_u32(sp + 1064, R(10));
    gm_set_u32(sp + 1068, R(9));
    gm_set_u32(sp + 1072, R(8));
    gm_set_u32(sp + 1076, R(7));
    gm_set_u32(sp + 1080, R(6));
    gm_set_u32(sp + 1084, R(0));
    BL(0x80931898u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 352;
    NV_R(27, gm_u32(sp + 1076));
    R(12) = gm_u32(sp + 1080);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 1084);
    R(5) = R(29) + 336;
    R(10) = gm_u32(sp + 1064);
    R(9) = gm_u32(sp + 1068);
    R(8) = gm_u32(sp + 1072);
    R(7) = gm_u32(sp + 1052);
    R(6) = gm_u32(sp + 1056);
    R(0) = gm_u32(sp + 1060);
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
    BL(0x809318F4u, __register_global_object_8076D820);
    R(3) = R(28) + 632;
    R(6) = R(28) + 644;
    R(5) = R(28) + 656;
    NV_R(27, gm_u32(R(28) + 632));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1952;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 416;
    R(10) = gm_u32(R(28) + 644);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 656);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1016, R(27));
    gm_set_u32(sp + 1020, R(12));
    gm_set_u32(sp + 1024, R(11));
    gm_set_u32(sp + 1028, R(10));
    gm_set_u32(sp + 1032, R(9));
    gm_set_u32(sp + 1036, R(8));
    gm_set_u32(sp + 1040, R(7));
    gm_set_u32(sp + 1044, R(6));
    gm_set_u32(sp + 1048, R(0));
    BL(0x80931954u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 416;
    NV_R(27, gm_u32(sp + 1040));
    R(12) = gm_u32(sp + 1044);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 1048);
    R(5) = R(29) + 400;
    R(10) = gm_u32(sp + 1028);
    R(9) = gm_u32(sp + 1032);
    R(8) = gm_u32(sp + 1036);
    R(7) = gm_u32(sp + 1016);
    R(6) = gm_u32(sp + 1020);
    R(0) = gm_u32(sp + 1024);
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
    BL(0x809319B0u, __register_global_object_8076D820);
    R(3) = R(28) + 668;
    R(6) = R(28) + 680;
    R(5) = R(28) + 692;
    NV_R(27, gm_u32(R(28) + 668));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2004;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 480;
    R(10) = gm_u32(R(28) + 680);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 692);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 980, R(27));
    gm_set_u32(sp + 984, R(12));
    gm_set_u32(sp + 988, R(11));
    gm_set_u32(sp + 992, R(10));
    gm_set_u32(sp + 996, R(9));
    gm_set_u32(sp + 1000, R(8));
    gm_set_u32(sp + 1004, R(7));
    gm_set_u32(sp + 1008, R(6));
    gm_set_u32(sp + 1012, R(0));
    BL(0x80931A10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 480;
    NV_R(27, gm_u32(sp + 1004));
    R(12) = gm_u32(sp + 1008);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 1012);
    R(5) = R(29) + 464;
    R(10) = gm_u32(sp + 992);
    R(9) = gm_u32(sp + 996);
    R(8) = gm_u32(sp + 1000);
    R(7) = gm_u32(sp + 980);
    R(6) = gm_u32(sp + 984);
    R(0) = gm_u32(sp + 988);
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
    BL(0x80931A6Cu, __register_global_object_8076D820);
    R(3) = R(28) + 704;
    R(6) = R(28) + 716;
    R(5) = R(28) + 728;
    NV_R(27, gm_u32(R(28) + 704));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2056;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 544;
    R(10) = gm_u32(R(28) + 716);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 728);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 944, R(27));
    gm_set_u32(sp + 948, R(12));
    gm_set_u32(sp + 952, R(11));
    gm_set_u32(sp + 956, R(10));
    gm_set_u32(sp + 960, R(9));
    gm_set_u32(sp + 964, R(8));
    gm_set_u32(sp + 968, R(7));
    gm_set_u32(sp + 972, R(6));
    gm_set_u32(sp + 976, R(0));
    BL(0x80931ACCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 544;
    NV_R(27, gm_u32(sp + 968));
    R(12) = gm_u32(sp + 972);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 976);
    R(5) = R(29) + 528;
    R(10) = gm_u32(sp + 956);
    R(9) = gm_u32(sp + 960);
    R(8) = gm_u32(sp + 964);
    R(7) = gm_u32(sp + 944);
    R(6) = gm_u32(sp + 948);
    R(0) = gm_u32(sp + 952);
    gm_set_u32(R(29) + 544, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80931B28u, __register_global_object_8076D820);
    R(3) = R(28) + 740;
    R(6) = R(28) + 752;
    R(5) = R(28) + 764;
    NV_R(27, gm_u32(R(28) + 740));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2108;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 608;
    R(10) = gm_u32(R(28) + 752);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 764);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 908, R(27));
    gm_set_u32(sp + 912, R(12));
    gm_set_u32(sp + 916, R(11));
    gm_set_u32(sp + 920, R(10));
    gm_set_u32(sp + 924, R(9));
    gm_set_u32(sp + 928, R(8));
    gm_set_u32(sp + 932, R(7));
    gm_set_u32(sp + 936, R(6));
    gm_set_u32(sp + 940, R(0));
    BL(0x80931B88u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 608;
    NV_R(27, gm_u32(sp + 932));
    R(12) = gm_u32(sp + 936);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 940);
    R(5) = R(29) + 592;
    R(10) = gm_u32(sp + 920);
    R(9) = gm_u32(sp + 924);
    R(8) = gm_u32(sp + 928);
    R(7) = gm_u32(sp + 908);
    R(6) = gm_u32(sp + 912);
    R(0) = gm_u32(sp + 916);
    gm_set_u32(R(29) + 608, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80931BE4u, __register_global_object_8076D820);
    R(3) = R(28) + 776;
    R(6) = R(28) + 788;
    R(5) = R(28) + 800;
    NV_R(27, gm_u32(R(28) + 776));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2156;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 672;
    R(10) = gm_u32(R(28) + 788);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 800);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 872, R(27));
    gm_set_u32(sp + 876, R(12));
    gm_set_u32(sp + 880, R(11));
    gm_set_u32(sp + 884, R(10));
    gm_set_u32(sp + 888, R(9));
    gm_set_u32(sp + 892, R(8));
    gm_set_u32(sp + 896, R(7));
    gm_set_u32(sp + 900, R(6));
    gm_set_u32(sp + 904, R(0));
    BL(0x80931C44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 672;
    NV_R(27, gm_u32(sp + 896));
    R(12) = gm_u32(sp + 900);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 904);
    R(5) = R(29) + 656;
    R(10) = gm_u32(sp + 884);
    R(9) = gm_u32(sp + 888);
    R(8) = gm_u32(sp + 892);
    R(7) = gm_u32(sp + 872);
    R(6) = gm_u32(sp + 876);
    R(0) = gm_u32(sp + 880);
    gm_set_u32(R(29) + 672, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80931CA0u, __register_global_object_8076D820);
    R(3) = R(28) + 812;
    R(6) = R(28) + 824;
    R(5) = R(28) + 836;
    NV_R(27, gm_u32(R(28) + 812));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2208;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 736;
    R(10) = gm_u32(R(28) + 824);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 836);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 836, R(27));
    gm_set_u32(sp + 840, R(12));
    gm_set_u32(sp + 844, R(11));
    gm_set_u32(sp + 848, R(10));
    gm_set_u32(sp + 852, R(9));
    gm_set_u32(sp + 856, R(8));
    gm_set_u32(sp + 860, R(7));
    gm_set_u32(sp + 864, R(6));
    gm_set_u32(sp + 868, R(0));
    BL(0x80931D00u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 736;
    NV_R(27, gm_u32(sp + 860));
    R(12) = gm_u32(sp + 864);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 868);
    R(5) = R(29) + 720;
    R(10) = gm_u32(sp + 848);
    R(9) = gm_u32(sp + 852);
    R(8) = gm_u32(sp + 856);
    R(7) = gm_u32(sp + 836);
    R(6) = gm_u32(sp + 840);
    R(0) = gm_u32(sp + 844);
    gm_set_u32(R(29) + 736, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80931D5Cu, __register_global_object_8076D820);
    R(3) = R(28) + 848;
    R(6) = R(28) + 860;
    R(5) = R(28) + 872;
    NV_R(27, gm_u32(R(28) + 848));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2256;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 800;
    R(10) = gm_u32(R(28) + 860);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 872);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 800, R(27));
    gm_set_u32(sp + 804, R(12));
    gm_set_u32(sp + 808, R(11));
    gm_set_u32(sp + 812, R(10));
    gm_set_u32(sp + 816, R(9));
    gm_set_u32(sp + 820, R(8));
    gm_set_u32(sp + 824, R(7));
    gm_set_u32(sp + 828, R(6));
    gm_set_u32(sp + 832, R(0));
    BL(0x80931DBCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 800;
    NV_R(27, gm_u32(sp + 824));
    R(12) = gm_u32(sp + 828);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 832);
    R(5) = R(29) + 784;
    R(10) = gm_u32(sp + 812);
    R(9) = gm_u32(sp + 816);
    R(8) = gm_u32(sp + 820);
    R(7) = gm_u32(sp + 800);
    R(6) = gm_u32(sp + 804);
    R(0) = gm_u32(sp + 808);
    gm_set_u32(R(29) + 800, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80931E18u, __register_global_object_8076D820);
    R(3) = R(28) + 884;
    R(6) = R(28) + 896;
    R(5) = R(28) + 908;
    NV_R(27, gm_u32(R(28) + 884));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2296;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 864;
    R(10) = gm_u32(R(28) + 896);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 908);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 764, R(27));
    gm_set_u32(sp + 768, R(12));
    gm_set_u32(sp + 772, R(11));
    gm_set_u32(sp + 776, R(10));
    gm_set_u32(sp + 780, R(9));
    gm_set_u32(sp + 784, R(8));
    gm_set_u32(sp + 788, R(7));
    gm_set_u32(sp + 792, R(6));
    gm_set_u32(sp + 796, R(0));
    BL(0x80931E78u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 864;
    NV_R(27, gm_u32(sp + 788));
    R(12) = gm_u32(sp + 792);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 796);
    R(5) = R(29) + 848;
    R(10) = gm_u32(sp + 776);
    R(9) = gm_u32(sp + 780);
    R(8) = gm_u32(sp + 784);
    R(7) = gm_u32(sp + 764);
    R(6) = gm_u32(sp + 768);
    R(0) = gm_u32(sp + 772);
    gm_set_u32(R(29) + 864, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80931ED4u, __register_global_object_8076D820);
    R(3) = R(28) + 920;
    R(6) = R(28) + 932;
    R(5) = R(28) + 944;
    NV_R(27, gm_u32(R(28) + 920));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2352;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 928;
    R(10) = gm_u32(R(28) + 932);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 944);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 728, R(27));
    gm_set_u32(sp + 732, R(12));
    gm_set_u32(sp + 736, R(11));
    gm_set_u32(sp + 740, R(10));
    gm_set_u32(sp + 744, R(9));
    gm_set_u32(sp + 748, R(8));
    gm_set_u32(sp + 752, R(7));
    gm_set_u32(sp + 756, R(6));
    gm_set_u32(sp + 760, R(0));
    BL(0x80931F34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 928;
    NV_R(27, gm_u32(sp + 752));
    R(12) = gm_u32(sp + 756);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 760);
    R(5) = R(29) + 912;
    R(10) = gm_u32(sp + 740);
    R(9) = gm_u32(sp + 744);
    R(8) = gm_u32(sp + 748);
    R(7) = gm_u32(sp + 728);
    R(6) = gm_u32(sp + 732);
    R(0) = gm_u32(sp + 736);
    gm_set_u32(R(29) + 928, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80931F90u, __register_global_object_8076D820);
    R(3) = R(28) + 956;
    R(6) = R(28) + 968;
    R(5) = R(28) + 980;
    NV_R(27, gm_u32(R(28) + 956));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2408;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 992;
    R(10) = gm_u32(R(28) + 968);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 980);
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
    BL(0x80931FF0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 992;
    NV_R(27, gm_u32(sp + 716));
    R(12) = gm_u32(sp + 720);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 724);
    R(5) = R(29) + 976;
    R(10) = gm_u32(sp + 704);
    R(9) = gm_u32(sp + 708);
    R(8) = gm_u32(sp + 712);
    R(7) = gm_u32(sp + 692);
    R(6) = gm_u32(sp + 696);
    R(0) = gm_u32(sp + 700);
    gm_set_u32(R(29) + 992, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8093204Cu, __register_global_object_8076D820);
    R(3) = R(28) + 992;
    R(6) = R(28) + 1004;
    R(5) = R(28) + 1016;
    NV_R(27, gm_u32(R(28) + 992));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2464;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1056;
    R(10) = gm_u32(R(28) + 1004);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1016);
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
    BL(0x809320ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1056;
    NV_R(27, gm_u32(sp + 680));
    R(12) = gm_u32(sp + 684);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 688);
    R(5) = R(29) + 1040;
    R(10) = gm_u32(sp + 668);
    R(9) = gm_u32(sp + 672);
    R(8) = gm_u32(sp + 676);
    R(7) = gm_u32(sp + 656);
    R(6) = gm_u32(sp + 660);
    R(0) = gm_u32(sp + 664);
    gm_set_u32(R(29) + 1056, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80932108u, __register_global_object_8076D820);
    R(3) = R(28) + 1028;
    R(6) = R(28) + 1040;
    R(5) = R(28) + 1052;
    NV_R(27, gm_u32(R(28) + 1028));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2524;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1120;
    R(10) = gm_u32(R(28) + 1040);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1052);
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
    BL(0x80932168u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1120;
    NV_R(27, gm_u32(sp + 644));
    R(12) = gm_u32(sp + 648);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 652);
    R(5) = R(29) + 1104;
    R(10) = gm_u32(sp + 632);
    R(9) = gm_u32(sp + 636);
    R(8) = gm_u32(sp + 640);
    R(7) = gm_u32(sp + 620);
    R(6) = gm_u32(sp + 624);
    R(0) = gm_u32(sp + 628);
    gm_set_u32(R(29) + 1120, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809321C4u, __register_global_object_8076D820);
    R(3) = R(28) + 1064;
    R(6) = R(28) + 1076;
    R(5) = R(28) + 1088;
    NV_R(27, gm_u32(R(28) + 1064));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2584;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1184;
    R(10) = gm_u32(R(28) + 1076);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1088);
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
    BL(0x80932224u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1184;
    NV_R(27, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 616);
    R(5) = R(29) + 1168;
    R(10) = gm_u32(sp + 596);
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
    gm_set_u32(R(29) + 1184, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80932280u, __register_global_object_8076D820);
    R(3) = R(28) + 1100;
    R(6) = R(28) + 1112;
    R(5) = R(28) + 1124;
    NV_R(27, gm_u32(R(28) + 1100));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2636;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1248;
    R(10) = gm_u32(R(28) + 1112);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1124);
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
    BL(0x809322E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1248;
    NV_R(27, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 580);
    R(5) = R(29) + 1232;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
    gm_set_u32(R(29) + 1248, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8093233Cu, __register_global_object_8076D820);
    R(3) = R(28) + 1136;
    R(6) = R(28) + 1148;
    R(5) = R(28) + 1160;
    NV_R(27, gm_u32(R(28) + 1136));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2700;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1312;
    R(10) = gm_u32(R(28) + 1148);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1160);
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
    BL(0x8093239Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1312;
    NV_R(27, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 544);
    R(5) = R(29) + 1296;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
    gm_set_u32(R(29) + 1312, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809323F8u, __register_global_object_8076D820);
    R(3) = R(28) + 1172;
    R(6) = R(28) + 1184;
    R(5) = R(28) + 1196;
    NV_R(27, gm_u32(R(28) + 1172));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2760;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1376;
    R(10) = gm_u32(R(28) + 1184);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1196);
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
    BL(0x80932458u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1376;
    NV_R(27, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 508);
    R(5) = R(29) + 1360;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(R(29) + 1376, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809324B4u, __register_global_object_8076D820);
    R(3) = R(28) + 1208;
    R(6) = R(28) + 1220;
    R(5) = R(28) + 1232;
    NV_R(27, gm_u32(R(28) + 1208));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2808;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1440;
    R(10) = gm_u32(R(28) + 1220);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1232);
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
    BL(0x80932514u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1440;
    NV_R(27, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 472);
    R(5) = R(29) + 1424;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(R(29) + 1440, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80932570u, __register_global_object_8076D820);
    R(3) = R(28) + 1244;
    R(6) = R(28) + 1256;
    R(5) = R(28) + 1268;
    NV_R(27, gm_u32(R(28) + 1244));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2856;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1504;
    R(10) = gm_u32(R(28) + 1256);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1268);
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
    BL(0x809325D0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1504;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 436);
    R(5) = R(29) + 1488;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32(R(29) + 1504, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8093262Cu, __register_global_object_8076D820);
    R(3) = R(28) + 1280;
    R(6) = R(28) + 1292;
    R(5) = R(28) + 1304;
    NV_R(27, gm_u32(R(28) + 1280));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2900;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1568;
    R(10) = gm_u32(R(28) + 1292);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1304);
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
    BL(0x8093268Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1568;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 400);
    R(5) = R(29) + 1552;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(29) + 1568, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809326E8u, __register_global_object_8076D820);
    R(3) = R(28) + 1316;
    R(6) = R(28) + 1328;
    R(5) = R(28) + 1340;
    NV_R(27, gm_u32(R(28) + 1316));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2960;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1632;
    R(10) = gm_u32(R(28) + 1328);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1340);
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
    BL(0x80932748u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1632;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 364);
    R(5) = R(29) + 1616;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(29) + 1632, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809327A4u, __register_global_object_8076D820);
    R(3) = R(28) + 1352;
    R(6) = R(28) + 1364;
    R(5) = R(28) + 1376;
    NV_R(27, gm_u32(R(28) + 1352));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3024;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1696;
    R(10) = gm_u32(R(28) + 1364);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1376);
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
    BL(0x80932804u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1696;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 328);
    R(5) = R(29) + 1680;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(29) + 1696, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80932860u, __register_global_object_8076D820);
    R(3) = R(28) + 1388;
    R(6) = R(28) + 1400;
    R(5) = R(28) + 1412;
    NV_R(27, gm_u32(R(28) + 1388));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3092;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1760;
    R(10) = gm_u32(R(28) + 1400);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1412);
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
    BL(0x809328C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1760;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 292);
    R(5) = R(29) + 1744;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(29) + 1760, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8093291Cu, __register_global_object_8076D820);
    R(3) = R(28) + 1424;
    R(6) = R(28) + 1436;
    R(5) = R(28) + 1448;
    NV_R(27, gm_u32(R(28) + 1424));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3148;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1824;
    R(10) = gm_u32(R(28) + 1436);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1448);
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
    BL(0x8093297Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1824;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 1808;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(29) + 1824, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809329D8u, __register_global_object_8076D820);
    R(3) = R(28) + 1460;
    R(6) = R(28) + 1472;
    R(5) = R(28) + 1484;
    NV_R(27, gm_u32(R(28) + 1460));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3200;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1888;
    R(10) = gm_u32(R(28) + 1472);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1484);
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
    BL(0x80932A38u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1888;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 1872;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(29) + 1888, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80932A94u, __register_global_object_8076D820);
    R(3) = R(28) + 1496;
    R(6) = R(28) + 1508;
    R(5) = R(28) + 1520;
    NV_R(27, gm_u32(R(28) + 1496));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3248;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1952;
    R(10) = gm_u32(R(28) + 1508);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1520);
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
    BL(0x80932AF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1952;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 1936;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(29) + 1952, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80932B50u, __register_global_object_8076D820);
    R(3) = R(28) + 1532;
    R(6) = R(28) + 1544;
    R(5) = R(28) + 1556;
    NV_R(27, gm_u32(R(28) + 1532));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3300;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 2016;
    R(10) = gm_u32(R(28) + 1544);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1556);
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
    BL(0x80932BB0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 2016;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 2000;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(29) + 2016, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80932C0Cu, __register_global_object_8076D820);
    R(3) = R(28) + 1568;
    R(6) = R(28) + 1580;
    R(5) = R(28) + 1592;
    NV_R(27, gm_u32(R(28) + 1568));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3360;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 2080;
    R(10) = gm_u32(R(28) + 1580);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1592);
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
    BL(0x80932C6Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 2080;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 2064;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 2080, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80932CC8u, __register_global_object_8076D820);
    R(3) = R(28) + 1604;
    R(6) = R(28) + 1616;
    R(5) = R(28) + 1628;
    NV_R(27, gm_u32(R(28) + 1604));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3416;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 2144;
    R(10) = gm_u32(R(28) + 1616);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1628);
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
    BL(0x80932D28u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 2144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 11904;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 2128;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 2144, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80932D84u, __register_global_object_8076D820);
    R(3) = R(28) + 1640;
    R(6) = R(28) + 1652;
    R(5) = R(28) + 1664;
    NV_R(27, gm_u32(R(28) + 1640));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3476;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 2208;
    R(10) = gm_u32(R(28) + 1652);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1664);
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
    BL(0x80932DE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 2208;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 11904;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 2192;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 2208, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80932E40u, __register_global_object_8076D820);
    R(11) = sp + 1312;
}

/* 0x80932E60: the unit's static dWmLib::ForceInCourseList_t array (36 bytes each) destroyed with gm_coin_course.c's unit's destructor (__destroy_arr; the static init registers it) (by use) */
static void cs_destroyForceList(GM_CTX) {
    R(3) = CS_DATA_EFE8;
    R(5) = 36;
    R(4) = FORCE_LIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void sw_test_world(GM_CTX);   /* (below: RT_TEST_WORLD) */
static void sw_test_players(void);   /* (below: RT_TEST_PLAYERS) */
static void sb_test_walk(GM_CTX, int which);   /* (below: RT_TEST_WMMENU) */
static void sb_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=scenesb) */
static void sw_test_progress(GM_CTX);   /* (below: RT_TEST_PROGRESS) */
void obj_test_spawn(GM_CTX);            /* (gm_obj_01.c: RT_TEST_SPAWN) */
GM_HLE_VOID(fn_2_1B6470, A(0), ST_SIZE) { st_build(GM_PASS); }
GM_HLE_INT (fn_2_1B64A0, A(0), ST_SIZE) { st_23c50(GM_PASS); }
GM_HLE_INT (fn_2_1B6540, A(0), ST_SIZE) { st_23cf0(GM_PASS); }
GM_HLE_VOID(fn_2_1B65E0, A(0), ST_SIZE) { st_drawScene(GM_PASS); }
GM_HLE_INT (fn_2_1B6A90, A(0), ST_SIZE) { st_soundLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1B6AC0, A(0), ST_SIZE) { st_resReady(GM_PASS); }
GM_HLE_VOID(fn_2_1B6C40, A(0), ST_SIZE) { st_243f0(GM_PASS); }
GM_HLE_INT (fn_2_1B6CA0, A(0), ST_SIZE) { st_queueArcs(GM_PASS); }
GM_HLE_INT (fn_2_1B6E90, A(0), ST_SIZE) { st_arcsLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1B6ED0, A(0), ST_SIZE) { st_24680(GM_PASS); }
GM_HLE_INT (fn_2_1B6F60, A(0), ST_SIZE) { st_createChildren(GM_PASS); }
GM_HLE_INT (fn_2_1B71B0, A(0), ST_SIZE) { st_childrenLoaded(GM_PASS); }
GM_HLE_VOID(fn_2_1B7290, A(0), ST_SIZE) { st_setDraw(GM_PASS); }
GM_HLE_VOID(fn_2_1B72B0, A(0), ST_SIZE) { st_ctor(GM_PASS); }
GM_HLE_VOID(fn_2_1B73D0, A(0), ST_SIZE) { st_noop_24b80(GM_PASS); }
GM_HLE_INT (fn_2_1B73E0, A(0), ST_SIZE) { st_deleteThis(GM_PASS); }
GM_HLE_VOID(fn_2_1B7420, A(0), ST_SIZE) { st_exitTo(GM_PASS); }
GM_HLE_INT (fn_2_1B7620, A(0), ST_SIZE) { st_create(GM_PASS); }
GM_HLE_INT (fn_2_1B76C0, A(0), ST_SIZE) { st_24e70(GM_PASS); }
GM_HLE_VOID(fn_2_1B7A20, A(0), ST_SIZE) { st_251d0(GM_PASS); }
GM_HLE_VOID(fn_2_1B7A50, A(0), ST_SIZE) { st_25200(GM_PASS); }
GM_HLE_VOID(fn_2_1B7C40, A(0), ST_SIZE) { st_253f0(GM_PASS); }
GM_HLE_VOID(fn_2_1B7E10, A(0), ST_SIZE) { st_255c0(GM_PASS); }
GM_HLE_VOID(fn_2_1B7FA0, A(0), ST_SIZE) { st_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1B8250, A(0), ST_SIZE) { st_pauseCheck(GM_PASS); }
GM_HLE_INT (fn_2_1B8290, A(0), ST_SIZE) { st_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1B82C0, A(0), ST_SIZE) { obj_test_spawn(GM_PASS); st_execute(GM_PASS); }
GM_HLE_INT (fn_2_1B8370, A(0), ST_SIZE) { st_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1B8380, A(0), ST_SIZE) { st_clearDraw(GM_PASS); }
GM_HLE_VOID(fn_2_1B83A0, A(0), ST_SIZE) { st_initStage(GM_PASS); }
GM_HLE_VOID(fn_2_1B86D0, A(0), ST_SIZE) { st_createActors(GM_PASS); }
GM_HLE_VOID(fn_2_1B8970, A(0), ST_SIZE) { st_26120(GM_PASS); }
GM_HLE_VOID(fn_2_1B8A70, A(0), ST_SIZE) { st_setViewport(GM_PASS); }
GM_HLE_VOID(fn_2_1B8B30, A(0), ST_SIZE) { st_makeScene(GM_PASS); }
GM_HLE_VOID(fn_2_1B8B90, A(0), ST_SIZE) { st_loadLight(GM_PASS); }
GM_HLE_VOID(fn_2_1B8DA0, A(0), ST_SIZE) { st_freeScene(GM_PASS); }
GM_HLE_INT (fn_2_1B8DB0, A(0), ST_SIZE) { st_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1B8EF0, A(0), ST_SIZE) { st_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1B8F80, A(0), ST_SIZE) { st_destroyForceList(GM_PASS); }
GM_HLE_VOID(fn_2_1B8FA0, A(0), SW_SIZE) { sw_build(GM_PASS); }
GM_HLE_VOID(_Z16WorldMapDrawFuncv, A(0), SW_SIZE) { sw_WorldMapDrawFuncv(GM_PASS); }
GM_HLE_INT (fn_2_1B91A0, A(0), SW_SIZE) { sw_26950(GM_PASS); }
GM_HLE_INT (fn_2_1B9270, A(0), SW_SIZE) { sw_26a20(GM_PASS); }
GM_HLE_INT (fn_2_1B9340, A(0), SW_SIZE) { sw_loadSound(GM_PASS); }
GM_HLE_INT (StockWMInit_LoadEffects__FPv, A(0), SW_SIZE) { sw_StockWMInit_LoadEffects__FPv(GM_PASS); }
GM_HLE_INT (fn_2_1B9400, A(0), SW_SIZE) { sw_queueArcs(GM_PASS); }
GM_HLE_INT (fn_2_1B95F0, A(0), SW_SIZE) { sw_arcsLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1B9640, A(0), SW_SIZE) { sw_soundLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1B9670, A(0), SW_SIZE) { sw_createChildren(GM_PASS); }
GM_HLE_INT (fn_2_1B9900, A(0), SW_SIZE) { sw_childrenLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1B99F0, A(0), SW_SIZE) { sw_mapReady(GM_PASS); }
GM_HLE_INT (fn_2_1B9A20, A(0), SW_SIZE) { sw_271d0(GM_PASS); }
GM_HLE_INT (fn_2_1B9B90, A(0), SW_SIZE) { sw_childrenReady(GM_PASS); }
GM_HLE_INT (fn_2_1B9C00, A(0), SW_SIZE) { sw_273b0(GM_PASS); }
GM_HLE_INT (fn_2_1B9C80, A(0), SW_SIZE) { sw_27430(GM_PASS); }
GM_HLE_VOID(fn_2_1B9D00, A(0), SW_SIZE) { sw_setDraw(GM_PASS); }
GM_HLE_VOID(fn_2_1B9D20, A(0), SW_SIZE) { sw_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1B9D90, A(0), SW_SIZE) { sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B9E20, A(0), SW_SIZE) { sb_selftest(GM_PASS); sw_test_progress(GM_PASS); sw_test_world(GM_PASS); sw_test_players(); sw_create(GM_PASS); }
GM_HLE_VOID(fn_2_1B9FB0, A(0), SW_SIZE) { sw_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1BA070, A(0), SW_SIZE) { sw_execute(GM_PASS); }
GM_HLE_INT (fn_2_1BA0A0, A(0), SW_SIZE) { sw_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1BA0B0, A(0), SW_SIZE) { sw_clearDraw(GM_PASS); }
GM_HLE_VOID(fn_2_1BA0D0, A(0), SW_SIZE) { sw_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1BA320, A(0), SW_SIZE) { sw_loadLight2(GM_PASS); }
GM_HLE_VOID(fn_2_1BA3F0, A(0), SW_SIZE) { sw_loadLight(GM_PASS); }
GM_HLE_VOID(fn_2_1BA4B0, A(0), SW_SIZE) { sw_makeScene(GM_PASS); }
GM_HLE_VOID(fn_2_1BA540, A(0), SW_SIZE) { sw_loadLightAnim(GM_PASS); }
GM_HLE_VOID(fn_2_1BA620, A(0), SW_SIZE) { sw_freeScene(GM_PASS); }
GM_HLE_VOID(fn_2_1BA630, A(0), SW_SIZE) { sw_setViewport(GM_PASS); }
GM_HLE_VOID(fn_2_1BA6F0, A(0), SW_SIZE) { sw_noReturn(GM_PASS); }
GM_HLE_VOID(fn_2_1BA710, A(0), SW_SIZE) { sw_27ec0(GM_PASS); }
GM_HLE_INT (fn_2_1BA730, A(0), SW_SIZE) { sw_flag896(GM_PASS); }
GM_HLE_VOID(fn_2_1BA740, A(0), SW_SIZE) { sw_27ef0(GM_PASS); }
GM_HLE_VOID(fn_2_1BA800, A(0), SW_SIZE) { sw_27fb0(GM_PASS); }
GM_HLE_VOID(fn_2_1BA910, A(0), SW_SIZE) { sw_280c0(GM_PASS); }
GM_HLE_INT (fn_2_1BAA00, A(0), SW_SIZE) { sw_281b0(GM_PASS); }
GM_HLE_VOID(fn_2_1BAB20, A(0), SW_SIZE) { sw_282d0(GM_PASS); }
GM_HLE_INT (fn_2_1BAD70, A(0), SW_SIZE) { sw_28520(GM_PASS); }
GM_HLE_VOID(fn_2_1BADF0, A(0), SW_SIZE) { sw_worldCount(GM_PASS); }
GM_HLE_VOID(fn_2_1BAE30, A(0), SW_SIZE) { sw_285e0(GM_PASS); }
GM_HLE_INT (fn_2_1BAFA0, A(0), SW_SIZE) { sw_zero(GM_PASS); }
GM_HLE_VOID(fn_2_1BAFB0, A(0), SW_SIZE) { sw_noop_28760(GM_PASS); }
GM_HLE_VOID(fn_2_1BAFC0, A(0), SW_SIZE) { sw_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1BB050, A(0), SW_SIZE) { sw_destroyForceList(GM_PASS); }
GM_HLE_VOID(fn_2_1BB070, A(0), WS_SIZE) { ws_build(GM_PASS); }
GM_HLE_INT (fn_2_1BB0A0, A(0), WS_SIZE) { ws_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1BB150, A(0), WS_SIZE) { ws_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1BB190, A(0), WS_SIZE) { ws_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1BB1D0, A(0), WS_SIZE) { ws_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1BB230, A(0), WS_SIZE) { ws_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1BB2A0, A(0), WS_SIZE) { ws_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1BB330, A(0), WS_SIZE) { ws_create(GM_PASS); }
GM_HLE_INT (fn_2_1BB3F0, A(0), WS_SIZE) { ws_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_1BB4D0, A(0), WS_SIZE) { sb_test_walk(GM_PASS, 0); ws_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1BB510, A(0), WS_SIZE) { ws_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1BB590, A(0), WS_SIZE) { ws_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_1BB5A0, A(0), WS_SIZE) { ws_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1BB5E0, A(0), WS_SIZE) { ws_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1BB5F0, A(0), WS_SIZE) { ws_28da0(GM_PASS); }
GM_HLE_INT (fn_2_1BB720, A(0), WS_SIZE) { ws_28ed0(GM_PASS); }
GM_HLE_VOID(fn_2_1BB750, A(0), WS_SIZE) { ws_28f00(GM_PASS); }
GM_HLE_INT (fn_2_1BB7B0, A(0), WS_SIZE) { ws_28f60(GM_PASS); }
GM_HLE_VOID(fn_2_1BB8D0, A(0), WS_SIZE) { ws_worldIndex(GM_PASS); }
GM_HLE_VOID(fn_2_1BB920, A(0), WS_SIZE) { ws_290d0(GM_PASS); }
GM_HLE_VOID(fn_2_1BBB10, A(0), WS_SIZE) { ws_292c0(GM_PASS); }
GM_HLE_VOID(fn_2_1BBB80, A(0), WS_SIZE) { ws_29330(GM_PASS); }
GM_HLE_VOID(fn_2_1BBBF0, A(0), WS_SIZE) { ws_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_1BBC00, A(0), WS_SIZE) { ws_playerEffect(GM_PASS); }
GM_HLE_VOID(fn_2_1BBC60, A(0), WS_SIZE) { ws_initializeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BBD00, A(0), WS_SIZE) { ws_executeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BBF50, A(0), WS_SIZE) { ws_finalizeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BBF70, A(0), WS_SIZE) { ws_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BC040, A(0), WS_SIZE) { ws_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BC0D0, A(0), WS_SIZE) { ws_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BC0E0, A(0), WS_SIZE) { ws_initializeState_SelectExpand(GM_PASS); }
GM_HLE_VOID(fn_2_1BC100, A(0), WS_SIZE) { ws_executeState_SelectExpand(GM_PASS); }
GM_HLE_VOID(fn_2_1BC1A0, A(0), WS_SIZE) { ws_finalizeState_SelectExpand(GM_PASS); }
GM_HLE_VOID(fn_2_1BC1C0, A(0), WS_SIZE) { ws_initializeState_Select(GM_PASS); }
GM_HLE_VOID(fn_2_1BC1F0, A(0), WS_SIZE) { ws_executeState_Select(GM_PASS); }
GM_HLE_VOID(fn_2_1BC4A0, A(0), WS_SIZE) { ws_finalizeState_Select(GM_PASS); }
GM_HLE_VOID(fn_2_1BC4B0, A(0), WS_SIZE) { ws_initializeState_IsLandSizeDown(GM_PASS); }
GM_HLE_VOID(fn_2_1BC540, A(0), WS_SIZE) { ws_executeState_IsLandSizeDown(GM_PASS); }
GM_HLE_VOID(fn_2_1BC620, A(0), WS_SIZE) { ws_finalizeState_IsLandSizeDown(GM_PASS); }
GM_HLE_VOID(fn_2_1BC6A0, A(0), WS_SIZE) { ws_initializeState_IslandMove(GM_PASS); }
GM_HLE_VOID(fn_2_1BC6C0, A(0), WS_SIZE) { ws_executeState_IslandMove(GM_PASS); }
GM_HLE_VOID(fn_2_1BC8B0, A(0), WS_SIZE) { ws_finalizeState_IslandMove(GM_PASS); }
GM_HLE_VOID(fn_2_1BC8D0, A(0), WS_SIZE) { ws_initializeState_IslandAgainMoveWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BC8E0, A(0), WS_SIZE) { ws_executeState_IslandAgainMoveWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BC960, A(0), WS_SIZE) { ws_finalizeState_IslandAgainMoveWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BC970, A(0), WS_SIZE) { ws_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BC9D0, A(0), WS_SIZE) { ws_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCA60, A(0), WS_SIZE) { ws_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCAE0, A(0), WS_SIZE) { ws_initializeState_DecisionAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCBC0, A(0), WS_SIZE) { ws_executeState_DecisionAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCC40, A(0), WS_SIZE) { ws_finalizeState_DecisionAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCC50, A(0), WS_SIZE) { ws_initializeState_SceneChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCC60, A(0), WS_SIZE) { ws_executeState_SceneChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCC70, A(0), WS_SIZE) { ws_finalizeState_SceneChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCC80, A(0), WS_SIZE) { ws_initializeState_World9OnStageStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCC90, A(0), WS_SIZE) { ws_executeState_World9OnStageStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCCCC, A(0), WS_SIZE) { ws_noop_2a47c(GM_PASS); }
GM_HLE_VOID(fn_2_1BCCD0, A(0), WS_SIZE) { ws_finalizeState_World9OnStageStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCCE0, A(0), WS_SIZE) { ws_initializeState_World9OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCD50, A(0), WS_SIZE) { ws_executeState_World9OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCDB0, A(0), WS_SIZE) { ws_finalizeState_World9OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCDC0, A(0), WS_SIZE) { ws_initializeState_World9DeMoEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCDD0, A(0), WS_SIZE) { ws_executeState_World9DeMoEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCE00, A(0), WS_SIZE) { ws_noop_2a5b0(GM_PASS); }
GM_HLE_VOID(fn_2_1BCE10, A(0), WS_SIZE) { ws_finalizeState_World9DeMoEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1BCE20, A(0), WS_SIZE) { ws_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_1BCE30, A(0), WS_SIZE) { ws_sw_finalizeState(GM_PASS); }
GM_HLE_INT (fn_2_1BCE40, A(0), WS_SIZE) { ws_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_1BCEA0, A(0), WS_SIZE) { ws_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_1BCEB0, A(0), WS_SIZE) { ws_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_1BCED0, A(0), WS_SIZE) { ws_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1BCEF0, A(0), WS_SIZE) { ws_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_1BCF10, A(0), WS_SIZE) { ws_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_1BCF20, A(0), WS_SIZE) { ws_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1BCF30, A(0), WS_SIZE) { ws_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1BCF40, A(0), WS_SIZE) { ws_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1BCF50, A(0), WS_SIZE) { ws_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1BCFF0, A(0), WS_SIZE) { ws_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1BDC40, A(0), WG_SIZE) { wg_build(GM_PASS); }
GM_HLE_INT (fn_2_1BDC70, A(0), WG_SIZE) { wg_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1BDCC0, A(0), WG_SIZE) { wg_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1BDD30, A(0), WG_SIZE) { wg_create(GM_PASS); }
GM_HLE_INT (fn_2_1BDE00, A(0), WG_SIZE) { wg_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_1BDF10, A(0), WG_SIZE) { wg_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1BDF50, A(0), WG_SIZE) { wg_execute(GM_PASS); }
GM_HLE_INT (fn_2_1BDFC0, A(0), WG_SIZE) { wg_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1BE000, A(0), WG_SIZE) { wg_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1BE010, A(0), WG_SIZE) { wg_dispNumber(GM_PASS); }
GM_HLE_VOID(fn_2_1BE034, A(0), WG_SIZE) { wg_noop_2b7e4(GM_PASS); }
GM_HLE_VOID(fn_2_1BE040, A(0), WG_SIZE) { wg_2b7f0(GM_PASS); }
GM_HLE_VOID(fn_2_1BE110, A(0), WG_SIZE) { wg_2b8c0(GM_PASS); }
GM_HLE_VOID(fn_2_1BE2B0, A(0), WG_SIZE) { wg_2ba60(GM_PASS); }
GM_HLE_VOID(fn_2_1BE370, A(0), WC_SIZE) { wc_build(GM_PASS); }
GM_HLE_VOID(fn_2_1BE3A0, A(0), WC_SIZE) { wc_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1BE550, A(0), WC_SIZE) { wc_stateIfEFC8_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1BE590, A(0), WC_SIZE) { wc_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1BE630, A(0), WC_SIZE) { wc_create(GM_PASS); }
GM_HLE_INT (fn_2_1BE880, A(0), WC_SIZE) { wc_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1BE8B0, A(0), WC_SIZE) { wc_execute(GM_PASS); }
GM_HLE_INT (fn_2_1BE920, A(0), WC_SIZE) { wc_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1BE9D0, A(0), WC_SIZE) { wc_2c180(GM_PASS); }
GM_HLE_VOID(fn_2_1BEAF0, A(0), WC_SIZE) { wc_2c2a0(GM_PASS); }
GM_HLE_VOID(fn_2_1BEE40, A(0), WC_SIZE) { wc_setupCamera(GM_PASS); }
GM_HLE_VOID(fn_2_1BF290, A(0), WC_SIZE) { wc_2ca40(GM_PASS); }
GM_HLE_VOID(fn_2_1BF440, A(0), WC_SIZE) { wc_2cbf0(GM_PASS); }
GM_HLE_VOID(fn_2_1BF480, A(0), WC_SIZE) { wc_2cc30(GM_PASS); }
GM_HLE_VOID(fn_2_1BF590, A(0), WC_SIZE) { wc_2cd40(GM_PASS); }
GM_HLE_VOID(fn_2_1BF640, A(0), WC_SIZE) { wc_2cdf0(GM_PASS); }
GM_HLE_VOID(fn_2_1BF740, A(0), WC_SIZE) { wc_2cef0(GM_PASS); }
GM_HLE_VOID(fn_2_1BF810, A(0), WC_SIZE) { wc_2cfc0(GM_PASS); }
GM_HLE_VOID(fn_2_1BFA00, A(0), WC_SIZE) { wc_2d1b0(GM_PASS); }
GM_HLE_VOID(fn_2_1BFAC0, A(0), WC_SIZE) { wc_2d270(GM_PASS); }
GM_HLE_VOID(fn_2_1BFB00, A(0), WC_SIZE) { wc_2d2b0(GM_PASS); }
GM_HLE_VOID(fn_2_1BFBE0, A(0), WC_SIZE) { wc_2d390(GM_PASS); }
GM_HLE_VOID(fn_2_1BFD00, A(0), WC_SIZE) { wc_2d4b0(GM_PASS); }
GM_HLE_INT (fn_2_1BFE80, A(0), WC_SIZE) { wc_2d630(GM_PASS); }
GM_HLE_VOID(fn_2_1C0210, A(0), WC_SIZE) { wc_2d9c0(GM_PASS); }
GM_HLE_INT (fn_2_1C02E0, A(0), WC_SIZE) { wc_2da90(GM_PASS); }
GM_HLE_INT (fn_2_1C04E0, A(0), WC_SIZE) { wc_2dc90(GM_PASS); }
GM_HLE_INT (fn_2_1C0680, A(0), WC_SIZE) { wc_2de30(GM_PASS); }
GM_HLE_INT (fn_2_1C0790, A(0), WC_SIZE) { wc_2df40(GM_PASS); }
GM_HLE_VOID(fn_2_1C0890, A(0), WC_SIZE) { wc_2e040(GM_PASS); }
GM_HLE_INT (fn_2_1C0960, A(0), WC_SIZE) { wc_2e110(GM_PASS); }
GM_HLE_VOID(fn_2_1C0A00, A(0), WC_SIZE) { wc_2e1b0(GM_PASS); }
GM_HLE_VOID(fn_2_1C0AF0, A(0), WC_SIZE) { wc_2e2a0(GM_PASS); }
GM_HLE_VOID(fn_2_1C0C10, A(0), WC_SIZE) { wc_2e3c0(GM_PASS); }
GM_HLE_INT (fn_2_1C0D90, A(0), WC_SIZE) { wc_2e540(GM_PASS); }
GM_HLE_VOID(fn_2_1C0EB0, A(0), WC_SIZE) { wc_2e660(GM_PASS); }
GM_HLE_INT (fn_2_1C0F80, A(0), WC_SIZE) { wc_2e730(GM_PASS); }
GM_HLE_VOID(fn_2_1C1010, A(0), WC_SIZE) { wc_2e7c0(GM_PASS); }
GM_HLE_VOID(fn_2_1C1070, A(0), WC_SIZE) { wc_2e820(GM_PASS); }
GM_HLE_VOID(fn_2_1C10E0, A(0), WC_SIZE) { wc_resetShake(GM_PASS); }
GM_HLE_VOID(fn_2_1C1100, A(0), WC_SIZE) { wc_2e8b0(GM_PASS); }
GM_HLE_VOID(fn_2_1C1210, A(0), WC_SIZE) { wc_2e9c0(GM_PASS); }
GM_HLE_INT (fn_2_1C1260, A(0), WC_SIZE) { wc_shakeDone(GM_PASS); }
GM_HLE_INT (fn_2_1C1280, A(0), WC_SIZE) { wc_2ea30(GM_PASS); }
GM_HLE_INT (fn_2_1C12F0, A(0), WC_SIZE) { wc_2eaa0(GM_PASS); }
GM_HLE_INT (fn_2_1C1350, A(0), WC_SIZE) { wc_isMode3(GM_PASS); }
GM_HLE_VOID(fn_2_1C1370, A(0), WC_SIZE) { wc_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1C1860, A(0), WC_SIZE) { wc_destroyForceList(GM_PASS); }
GM_HLE_VOID(fn_2_1C1880, A(0), CS_SIZE) { cs_build(GM_PASS); }
GM_HLE_VOID(fn_2_1C18B0, A(0), CS_SIZE) { cs_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1C1980, A(0), CS_SIZE) { cs_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1C19C0, A(0), CS_SIZE) { cs_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1C1A00, A(0), CS_SIZE) { cs_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1C1A60, A(0), CS_SIZE) { cs_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1C1AD0, A(0), CS_SIZE) { cs_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1C1B60, A(0), CS_SIZE) { cs_create(GM_PASS); }
GM_HLE_INT (fn_2_1C1C30, A(0), CS_SIZE) { sb_test_walk(GM_PASS, 1); cs_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1C1D00, A(0), CS_SIZE) { cs_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1C1DA0, A(0), CS_SIZE) { cs_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_1C1DB0, A(0), CS_SIZE) { cs_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1C1DF0, A(0), CS_SIZE) { cs_doDelete(GM_PASS); }
GM_HLE_VOID(_Z8SaveGamePvb, A(0), CS_SIZE) { cs_SaveGamePvb(GM_PASS); }
GM_HLE_VOID(fn_2_1C1EC0, A(0), CS_SIZE) { cs_2f670(GM_PASS); }
GM_HLE_VOID(fn_2_1C1F30, A(0), CS_SIZE) { cs_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_1C1F40, A(0), CS_SIZE) { cs_initializeState_FadeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C1F50, A(0), CS_SIZE) { cs_executeState_FadeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C1FB0, A(0), CS_SIZE) { cs_finalizeState_FadeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C1FC0, A(0), CS_SIZE) { cs_initializeState_ContinueCheck(GM_PASS); }
GM_HLE_VOID(fn_2_1C1FD0, A(0), CS_SIZE) { cs_executeState_ContinueCheck(GM_PASS); }
GM_HLE_VOID(fn_2_1C2050, A(0), CS_SIZE) { cs_finalizeState_ContinueCheck(GM_PASS); }
GM_HLE_VOID(fn_2_1C2060, A(0), CS_SIZE) { cs_initializeState_ContinueEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2090, A(0), CS_SIZE) { cs_executeState_ContinueEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2170, A(0), CS_SIZE) { cs_finalizeState_ContinueEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2190, A(0), CS_SIZE) { cs_initializeState_KeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C21A0, A(0), CS_SIZE) { cs_executeState_KeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C23E0, A(0), CS_SIZE) { cs_finalizeState_KeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C23F0, A(0), CS_SIZE) { cs_initializeState_MenuSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C2400, A(0), CS_SIZE) { cs_executeState_MenuSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C2464, A(0), CS_SIZE) { cs_noop_2fc14(GM_PASS); }
GM_HLE_VOID(fn_2_1C2470, A(0), CS_SIZE) { cs_finalizeState_MenuSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C2480, A(0), CS_SIZE) { cs_initializeState_PushAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2490, A(0), CS_SIZE) { cs_executeState_PushAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C25E0, A(0), CS_SIZE) { cs_finalizeState_PushAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C25F0, A(0), CS_SIZE) { cs_initializeState_StockItemSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2650, A(0), CS_SIZE) { cs_executeState_StockItemSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C26E0, A(0), CS_SIZE) { cs_noop_2fe90(GM_PASS); }
GM_HLE_VOID(fn_2_1C26F0, A(0), CS_SIZE) { cs_finalizeState_StockItemSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2730, A(0), CS_SIZE) { cs_initializeState_CollectionCoinWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2740, A(0), CS_SIZE) { cs_executeState_CollectionCoinWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2754, A(0), CS_SIZE) { cs_noop_2ff04(GM_PASS); }
GM_HLE_VOID(fn_2_1C2760, A(0), CS_SIZE) { cs_finalizeState_CollectionCoinWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2770, A(0), CS_SIZE) { cs_initializeState_CharacterChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2780, A(0), CS_SIZE) { cs_executeState_CharacterChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2840, A(0), CS_SIZE) { cs_finalizeState_CharacterChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2850, A(0), CS_SIZE) { cs_initializeState_SaveWindowOpen(GM_PASS); }
GM_HLE_VOID(fn_2_1C2890, A(0), CS_SIZE) { cs_executeState_SaveWindowOpen(GM_PASS); }
GM_HLE_VOID(fn_2_1C28B8, A(0), CS_SIZE) { cs_noop_30068(GM_PASS); }
GM_HLE_VOID(fn_2_1C28C0, A(0), CS_SIZE) { cs_finalizeState_SaveWindowOpen(GM_PASS); }
GM_HLE_VOID(fn_2_1C28D0, A(0), CS_SIZE) { cs_initializeState_SaveButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C28E0, A(0), CS_SIZE) { cs_executeState_SaveButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C2A30, A(0), CS_SIZE) { cs_finalizeState_SaveButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C2A40, A(0), CS_SIZE) { cs_initializeState_SaveWindowClose(GM_PASS); }
GM_HLE_VOID(fn_2_1C2A50, A(0), CS_SIZE) { cs_executeState_SaveWindowClose(GM_PASS); }
GM_HLE_VOID(fn_2_1C2AC0, A(0), CS_SIZE) { cs_finalizeState_SaveWindowClose(GM_PASS); }
GM_HLE_VOID(fn_2_1C2AD0, A(0), CS_SIZE) { cs_initializeState_NowSave(GM_PASS); }
GM_HLE_VOID(fn_2_1C2AE0, A(0), CS_SIZE) { cs_executeState_NowSave(GM_PASS); }
GM_HLE_VOID(fn_2_1C2B70, A(0), CS_SIZE) { cs_finalizeState_NowSave(GM_PASS); }
GM_HLE_VOID(fn_2_1C2B80, A(0), CS_SIZE) { cs_initializeState_SaveEndWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_1C2BA0, A(0), CS_SIZE) { cs_executeState_SaveEndWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_1C2C40, A(0), CS_SIZE) { cs_finalizeState_SaveEndWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_1C2C50, A(0), CS_SIZE) { cs_initializeState_SaveEndAnimeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2C60, A(0), CS_SIZE) { cs_executeState_SaveEndAnimeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2C74, A(0), CS_SIZE) { cs_noop_30424(GM_PASS); }
GM_HLE_VOID(fn_2_1C2C80, A(0), CS_SIZE) { cs_finalizeState_SaveEndAnimeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C2C90, A(0), CS_SIZE) { cs_initializeState_InterruptSaveWindowOpen(GM_PASS); }
GM_HLE_VOID(fn_2_1C2CE0, A(0), CS_SIZE) { cs_executeState_InterruptSaveWindowOpen(GM_PASS); }
GM_HLE_VOID(fn_2_1C2D08, A(0), CS_SIZE) { cs_noop_304b8(GM_PASS); }
GM_HLE_VOID(fn_2_1C2D10, A(0), CS_SIZE) { cs_finalizeState_InterruptSaveWindowOpen(GM_PASS); }
GM_HLE_VOID(fn_2_1C2D20, A(0), CS_SIZE) { cs_initializeState_InterruptSaveButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C2D30, A(0), CS_SIZE) { cs_executeState_InterruptSaveButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C2E80, A(0), CS_SIZE) { cs_finalizeState_InterruptSaveButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C2E90, A(0), CS_SIZE) { cs_initializeState_InterruptSaveWindowClose(GM_PASS); }
GM_HLE_VOID(fn_2_1C2EA0, A(0), CS_SIZE) { cs_executeState_InterruptSaveWindowClose(GM_PASS); }
GM_HLE_VOID(fn_2_1C2ED8, A(0), CS_SIZE) { cs_noop_30688(GM_PASS); }
GM_HLE_VOID(fn_2_1C2EE0, A(0), CS_SIZE) { cs_finalizeState_InterruptSaveWindowClose(GM_PASS); }
GM_HLE_VOID(fn_2_1C2EF0, A(0), CS_SIZE) { cs_initializeState_InterruptNowSave(GM_PASS); }
GM_HLE_VOID(fn_2_1C2F00, A(0), CS_SIZE) { cs_executeState_InterruptNowSave(GM_PASS); }
GM_HLE_VOID(fn_2_1C2F90, A(0), CS_SIZE) { cs_finalizeState_InterruptNowSave(GM_PASS); }
GM_HLE_VOID(fn_2_1C2FA0, A(0), CS_SIZE) { cs_initializeState_InterruptSaveEndWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_1C2FC0, A(0), CS_SIZE) { cs_executeState_InterruptSaveEndWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_1C3060, A(0), CS_SIZE) { cs_finalizeState_InterruptSaveEndWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_1C3070, A(0), CS_SIZE) { cs_initializeState_InterruptSaveEndAnimeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3090, A(0), CS_SIZE) { cs_executeState_InterruptSaveEndAnimeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C30B8, A(0), CS_SIZE) { cs_noop_30868(GM_PASS); }
GM_HLE_VOID(fn_2_1C30C0, A(0), CS_SIZE) { cs_finalizeState_InterruptSaveEndAnimeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C30D0, A(0), CS_SIZE) { cs_initializeState_WorldSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C3140, A(0), CS_SIZE) { cs_executeState_WorldSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C31B0, A(0), CS_SIZE) { cs_finalizeState_WorldSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C31C0, A(0), CS_SIZE) { cs_initializeState_EasyPairingWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3240, A(0), CS_SIZE) { cs_executeState_EasyPairingWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3268, A(0), CS_SIZE) { cs_noop_30a18(GM_PASS); }
GM_HLE_VOID(fn_2_1C3270, A(0), CS_SIZE) { cs_finalizeState_EasyPairingWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C32E0, A(0), CS_SIZE) { cs_initializeState_SaveError(GM_PASS); }
GM_HLE_VOID(fn_2_1C3310, A(0), CS_SIZE) { cs_executeState_SaveError(GM_PASS); }
GM_HLE_VOID(fn_2_1C3390, A(0), CS_SIZE) { cs_noop_30b40(GM_PASS); }
GM_HLE_VOID(fn_2_1C33A0, A(0), CS_SIZE) { cs_finalizeState_SaveError(GM_PASS); }
GM_HLE_VOID(fn_2_1C33B0, A(0), CS_SIZE) { cs_initializeState_TitleConfirmationWindowOpen(GM_PASS); }
GM_HLE_VOID(fn_2_1C33D0, A(0), CS_SIZE) { cs_executeState_TitleConfirmationWindowOpen(GM_PASS); }
GM_HLE_VOID(fn_2_1C33F8, A(0), CS_SIZE) { cs_noop_30ba8(GM_PASS); }
GM_HLE_VOID(fn_2_1C3400, A(0), CS_SIZE) { cs_finalizeState_TitleConfirmationWindowOpen(GM_PASS); }
GM_HLE_VOID(fn_2_1C3410, A(0), CS_SIZE) { cs_initializeState_TitleConfirmationButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C3420, A(0), CS_SIZE) { cs_executeState_TitleConfirmationButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C3550, A(0), CS_SIZE) { cs_finalizeState_TitleConfirmationButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1C3560, A(0), CS_SIZE) { cs_initializeState_TitleConfirmationHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3570, A(0), CS_SIZE) { cs_executeState_TitleConfirmationHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C35A8, A(0), CS_SIZE) { cs_noop_30d58(GM_PASS); }
GM_HLE_VOID(fn_2_1C35B0, A(0), CS_SIZE) { cs_finalizeState_TitleConfirmationHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C35C0, A(0), CS_SIZE) { cs_initializeState_TitleSceneChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C35D0, A(0), CS_SIZE) { cs_executeState_TitleSceneChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C35E0, A(0), CS_SIZE) { cs_finalizeState_TitleSceneChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C35F0, A(0), CS_SIZE) { cs_initializeState_MsgOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3620, A(0), CS_SIZE) { cs_executeState_MsgOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3648, A(0), CS_SIZE) { cs_noop_30df8(GM_PASS); }
GM_HLE_VOID(fn_2_1C3650, A(0), CS_SIZE) { cs_finalizeState_MsgOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3660, A(0), CS_SIZE) { cs_initializeState_MsgDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3670, A(0), CS_SIZE) { cs_executeState_MsgDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3694, A(0), CS_SIZE) { cs_noop_30e44(GM_PASS); }
GM_HLE_VOID(fn_2_1C36A0, A(0), CS_SIZE) { cs_finalizeState_MsgDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C36B0, A(0), CS_SIZE) { cs_initializeState_MsgExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C36D0, A(0), CS_SIZE) { cs_executeState_MsgExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C36F8, A(0), CS_SIZE) { cs_noop_30ea8(GM_PASS); }
GM_HLE_VOID(fn_2_1C3700, A(0), CS_SIZE) { cs_finalizeState_MsgExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3710, A(0), CS_SIZE) { cs_initializeState_YesNoWindowOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3730, A(0), CS_SIZE) { cs_executeState_YesNoWindowOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3758, A(0), CS_SIZE) { cs_noop_30f08(GM_PASS); }
GM_HLE_VOID(fn_2_1C3760, A(0), CS_SIZE) { cs_finalizeState_YesNoWindowOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3770, A(0), CS_SIZE) { cs_initializeState_YesNoWindowDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3780, A(0), CS_SIZE) { cs_executeState_YesNoWindowDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C37F0, A(0), CS_SIZE) { cs_finalizeState_YesNoWindowDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3800, A(0), CS_SIZE) { cs_initializeState_YesNoWindowExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3810, A(0), CS_SIZE) { cs_executeState_YesNoWindowExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3838, A(0), CS_SIZE) { cs_noop_30fe8(GM_PASS); }
GM_HLE_VOID(fn_2_1C3840, A(0), CS_SIZE) { cs_finalizeState_YesNoWindowExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3850, A(0), CS_SIZE) { cs_initializeState_LetterWindowWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3870, A(0), CS_SIZE) { cs_executeState_LetterWindowWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C3898, A(0), CS_SIZE) { cs_noop_31048(GM_PASS); }
GM_HLE_VOID(fn_2_1C38A0, A(0), CS_SIZE) { cs_finalizeState_LetterWindowWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C38B0, A(0), CS_SIZE) { cs_31060(GM_PASS); }
GM_HLE_VOID(fn_2_1C38F0, A(0), CS_SIZE) { cs_310a0(GM_PASS); }
GM_HLE_VOID(fn_2_1C3920, A(0), CS_SIZE) { cs_310d0(GM_PASS); }
GM_HLE_VOID(fn_2_1C3950, A(0), CS_SIZE) { cs_close(GM_PASS); }
GM_HLE_VOID(fn_2_1C3970, A(0), CS_SIZE) { cs_31120(GM_PASS); }
GM_HLE_VOID(fn_2_1C39A0, A(0), CS_SIZE) { cs_31150(GM_PASS); }
GM_HLE_VOID(fn_2_1C39D0, A(0), CS_SIZE) { cs_setFlag1279(GM_PASS); }
GM_HLE_INT (fn_2_1C39E0, A(0), CS_SIZE) { cs_flag1280(GM_PASS); }
GM_HLE_VOID(fn_2_1C39F0, A(0), CS_SIZE) { cs_311a0(GM_PASS); }
GM_HLE_VOID(fn_2_1C3A10, A(0), CS_SIZE) { cs_311c0(GM_PASS); }
GM_HLE_VOID(fn_2_1C3A20, A(0), CS_SIZE) { cs_311d0(GM_PASS); }
GM_HLE_INT (fn_2_1C3A40, A(0), CS_SIZE) { cs_311f0(GM_PASS); }
GM_HLE_INT (fn_2_1C3A80, A(0), CS_SIZE) { cs_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_1C3AE0, A(0), CS_SIZE) { cs_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_1C3AF0, A(0), CS_SIZE) { cs_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_1C3B10, A(0), CS_SIZE) { cs_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1C3B30, A(0), CS_SIZE) { cs_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_1C3B50, A(0), CS_SIZE) { cs_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_1C3B60, A(0), CS_SIZE) { cs_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_1C3B70, A(0), CS_SIZE) { cs_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_1C3B80, A(0), CS_SIZE) { cs_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1C3B90, A(0), CS_SIZE) { cs_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1C3BA0, A(0), CS_SIZE) { cs_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1C3BB0, A(0), CS_SIZE) { cs_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1C3C50, A(0), CS_SIZE) { cs_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1C56B0, A(0), CS_SIZE) { cs_destroyForceList(GM_PASS); }

/* ================================================================== directed tests (wm-coverage's, in dScWMap_c's create wrapper) */
/* RT_TEST_WORLD=<1-9> (a directed test, inert without the variable - wm-coverage,
   HANDOFF_wm-coverage.md; moved here from gm_bs_bases.c with dScWMap_c's create, scenes-b):
   the world map scene opens that world's map (its first sub-map) whatever the save says - the
   scene's parameter (bits 0-3 the world, 4-7 the sub-map) set before dScWMap_c's create reads it -
   so the World 2+ code runs (the map enemies' modes, the objects of later maps, ...). */
static void sw_test_world(GM_CTX) {
    static int w = -1;
    if (w < 0) { const char *e = getenv("RT_TEST_WORLD"); w = e && *e ? atoi(e) : 0; }
    if (w < 1 || w > 9) return;
    const uint32_t param = gm_u32(R(3) + 4);
    gm_set_u32(R(3) + 4, (param & ~0xFFu) | (uint32_t)(w - 1));
    rt_log("test", "RT_TEST_WORLD: the world map opens World %d (scene parameter %08X, was %08X)", w, gm_u32(R(3) + 4), param);
}
/* RT_TEST_PLAYERS=<2-4> (the same): players 2..n are in the game when the world map opens - their
   dInfo_c state 3 (a remote in the game, as pl_rumble reads it; the inputs drive the first remote
   only) - so daWmPlayer_c turns its sub players on and their code runs. */
#define INFO_P_TEST         0x80429F7Cu /* dInfo_c::m_instance */
#define INFO_PLAYER_STATE   900         /* dInfo_c + 900: s32 [4], a player's remote state (3 in the game, by use) */
#define PLAYER_IN_GAME      3u
static void sw_test_players(void) {
    static int n = -1;
    if (n < 0) { const char *e = getenv("RT_TEST_PLAYERS"); n = e && *e ? atoi(e) : 0; }
    if (n < 2 || n > 4) return;
    for (int i = 1; i < n; i++) gm_set_u32(gm_u32(INFO_P_TEST) + INFO_PLAYER_STATE + 4 * i, PLAYER_IN_GAME);
    rt_log("test", "RT_TEST_PLAYERS: %d players in the game", n);
}

/* ================================================================== directed test (RT_TEST_WMMENU)
   RT_TEST_WMMENU=<frames> (inert without the variable - scenes-b, HANDOFF_scenes-b.md): on the
   world map the stock inputs leave the course select manager (the map's menus: the stock, the
   collection, the save, the title question ...) and the world select in their first states. With
   the variable, in their preExecute wrappers, each once loaded goes every <frames> frames to the
   next of its states - each once - through its state machine's changeState (as rt_gamesetup.c's
   change_state does); never to the ones that save (NowSave, InterruptNowSave, SaveError: they
   write the nand) or hand over to a scene change (TitleSceneChangeWait; the world select's
   SceneChangeWait, DecisionAnimeEndWait, World9DeMoEndWait). A test of the code, not a game. */
static const uint32_t sb_test_ws[] = { WS_SID_ONSTAGEWAIT, WS_SID_OPENANIMEENDWAIT, WS_SID_SELECTEXPAND, WS_SID_SELECT, WS_SID_ISLANDSIZEDOWN, WS_SID_ISLANDMOVE, WS_SID_ISLANDAGAINMOVEWAIT, WS_SID_EXITANIMEENDWAIT, WS_SID_WORLD9ONSTAGESTARTWAIT, WS_SID_WORLD9ONSTAGEANIMEENDWAIT };
static const uint32_t sb_test_cs[] = { CS_SID_FADEENDWAIT, CS_SID_CONTINUECHECK, CS_SID_CONTINUEENDWAIT, CS_SID_KEYWAIT, CS_SID_MENUSELECT, CS_SID_PUSHANIMEENDWAIT, CS_SID_STOCKITEMSELECTWAIT, CS_SID_COLLECTIONCOINWAIT, CS_SID_CHARACTERCHANGEWAIT, CS_SID_SAVEWINDOWOPEN, CS_SID_SAVEBUTTONSELECT, CS_SID_SAVEWINDOWCLOSE, CS_SID_SAVEENDWINDOWONSTAGE, CS_SID_SAVEENDANIMEWAIT, CS_SID_INTERRUPTSAVEWINDOWOPEN, CS_SID_INTERRUPTSAVEBUTTONSELECT, CS_SID_INTERRUPTSAVEWINDOWCLOSE, CS_SID_INTERRUPTSAVEENDWINDOWONSTAGE, CS_SID_INTERRUPTSAVEENDANIMEWAIT, CS_SID_WORLDSELECT, CS_SID_EASYPAIRINGWAIT, CS_SID_TITLECONFIRMATIONWINDOWOPEN, CS_SID_TITLECONFIRMATIONBUTTONSELECT, CS_SID_TITLECONFIRMATIONHITANIMEENDWA, CS_SID_MSGOPENANIMEENDWAIT, CS_SID_MSGDISPENDWAIT, CS_SID_MSGEXITANIMEENDWAIT, CS_SID_YESNOWINDOWOPENANIMEENDWAIT, CS_SID_YESNOWINDOWDISPENDWAIT, CS_SID_YESNOWINDOWEXITANIMEENDWAIT, CS_SID_LETTERWINDOWWAIT };
#define STATE_MGR_VT_CHANGE 0x18        /* the state machine's changeState (its vtable + 0x18) */
#define CS_LOADED           1340        /* (dCourseSelectManager_c: its execute runs the states, by use) */
#define WS_LOADED           691         /* (dWorldSelect_c: the same) */
typedef struct { uint32_t loaded, state; const uint32_t *sids; int n; } sb_test_t;
static const sb_test_t sb_test_cls[2] = {
    { WS_LOADED, WS_STATE, sb_test_ws, (int)(sizeof sb_test_ws / sizeof *sb_test_ws) },
    { CS_LOADED, CS_STATE, sb_test_cs, (int)(sizeof sb_test_cs / sizeof *sb_test_cs) },
};
static void sb_test_walk(GM_CTX, int which) {
    static int every = -1;
    static uint32_t obj[2], frames[2], next[2];
    if (every < 0) { const char *e = getenv("RT_TEST_WMMENU"); every = e && *e ? atoi(e) : 0; }
    if (every <= 0) return;
    const uint32_t self = R(3);
    if (obj[which] != self) { obj[which] = self; frames[which] = next[which] = 0; }   /* (each map's own) */
    const sb_test_t *t = &sb_test_cls[which];
    ++frames[which];
    if (!gm_u8(self + t->loaded) || frames[which] % (uint32_t)every || next[which] >= (uint32_t)t->n) return;
    const uint32_t sid = t->sids[next[which]++];
    const uint32_t mgr = self + t->state;
    rt_log("test", "RT_TEST_WMMENU: %d %08X -> state %08X", which, self, sid);
    rt_gcall(ctx, base, gm_u32(gm_u32(mgr) + STATE_MGR_VT_CHANGE), 2, mgr, sid);
}

/* ================================================================== self-test (RT_GM_SELFTEST=scenesb)
   The functions that work on the object and the pointers in it alone - the empty ones, the states'
   initializes and finalizes that only show / hide panes and set the object's flags, the state
   templates' disposes, the small helpers and flag accessors (the world select's + 660 count kept
   to ten) - over a scratch object whose words are small numbers or pointers into the scratch (the
   low 128 KB, where a small number used as a pointer lands, compared and put back too); run once
   from the world map scene's create wrapper. Not here: what needs the scenes' resources, the
   layouts, the animations, the sounds, the save and the globals, the state machines' calls. */
#define SB_SCRATCH          0x80380000u
#define SB_SCRATCH_LEN      0x2000
#define SB_S_PTR            (SB_SCRATCH + 0x1FF0)
#define SB_S_PANES          0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define SB_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define SB_LOWMEM_LEN       0x20000
#define WS_NWORLDS          660         /* (dWorldSelect_c: how many worlds, by use - its loops' count) */
static const gm_test_t sb_tests[] = {
    GM_TEST(fn_2_1B73D0, 0, ""), GM_TEST(fn_2_1B8370, 0, ""), GM_TEST(fn_2_1B9900, 0, ""), GM_TEST(fn_2_1BA0A0, 0, ""),
    GM_TEST(fn_2_1BAD70, 0, ""), GM_TEST(fn_2_1BAFA0, 0, ""), GM_TEST(fn_2_1BAFB0, 0, ""), GM_TEST(fn_2_1BB5F0, 0, ""),
    GM_TEST(fn_2_1BB720, 0, ""), GM_TEST(fn_2_1BB750, 0, ""), GM_TEST(fn_2_1BB8D0, 0, ""), GM_TEST(fn_2_1BBC60, 0, ""),
    GM_TEST(fn_2_1BBF50, 0, ""), GM_TEST(fn_2_1BC0D0, 0, ""), GM_TEST(fn_2_1BC0E0, 0, ""), GM_TEST(fn_2_1BC1A0, 0, ""),
    GM_TEST(fn_2_1BC1C0, 0, ""), GM_TEST(fn_2_1BC4A0, 0, ""), GM_TEST(fn_2_1BC620, 0, ""), GM_TEST(fn_2_1BC6A0, 0, ""),
    GM_TEST(fn_2_1BC8B0, 0, ""), GM_TEST(fn_2_1BC8D0, 0, ""), GM_TEST(fn_2_1BC960, 0, ""), GM_TEST(fn_2_1BCA60, 0, ""),
    GM_TEST(fn_2_1BCAE0, 0, ""), GM_TEST(fn_2_1BCC40, 0, ""), GM_TEST(fn_2_1BCC50, 0, ""), GM_TEST(fn_2_1BCC60, 0, ""),
    GM_TEST(fn_2_1BCC70, 0, ""), GM_TEST(fn_2_1BCC80, 0, ""), GM_TEST(fn_2_1BCCCC, 0, ""), GM_TEST(fn_2_1BCCD0, 0, ""),
    GM_TEST(fn_2_1BCDB0, 0, ""), GM_TEST(fn_2_1BCDC0, 0, ""), GM_TEST(fn_2_1BCE00, 0, ""), GM_TEST(fn_2_1BCE10, 0, ""),
    GM_TEST(fn_2_1BCEA0, 0, "P"), GM_TEST(fn_2_1BE034, 0, ""), GM_TEST(fn_2_1BE040, 0, ""), GM_TEST(fn_2_1BF440, 0, ""),
    GM_TEST(fn_2_1C0790, 0, ""), GM_TEST(fn_2_1C1070, 0, ""), GM_TEST(fn_2_1C10E0, 0, ""), GM_TEST(fn_2_1C1210, 0, ""),
    GM_TEST(fn_2_1C1260, 0, ""), GM_TEST(fn_2_1C1350, 0, ""), GM_TEST(fn_2_1C1F40, 0, ""), GM_TEST(fn_2_1C1FB0, 0, ""),
    GM_TEST(fn_2_1C1FC0, 0, ""), GM_TEST(fn_2_1C2050, 0, ""), GM_TEST(fn_2_1C2190, 0, ""), GM_TEST(fn_2_1C23E0, 0, ""),
    GM_TEST(fn_2_1C23F0, 0, ""), GM_TEST(fn_2_1C2464, 0, ""), GM_TEST(fn_2_1C2470, 0, ""), GM_TEST(fn_2_1C2480, 0, ""),
    GM_TEST(fn_2_1C25E0, 0, ""), GM_TEST(fn_2_1C26E0, 0, ""), GM_TEST(fn_2_1C2730, 0, ""), GM_TEST(fn_2_1C2754, 0, ""),
    GM_TEST(fn_2_1C2760, 0, ""), GM_TEST(fn_2_1C2840, 0, ""), GM_TEST(fn_2_1C28B8, 0, ""), GM_TEST(fn_2_1C28C0, 0, ""),
    GM_TEST(fn_2_1C28D0, 0, ""), GM_TEST(fn_2_1C2A30, 0, ""), GM_TEST(fn_2_1C2A40, 0, ""), GM_TEST(fn_2_1C2AC0, 0, ""),
    GM_TEST(fn_2_1C2B70, 0, ""), GM_TEST(fn_2_1C2B80, 0, ""), GM_TEST(fn_2_1C2C40, 0, ""), GM_TEST(fn_2_1C2C50, 0, ""),
    GM_TEST(fn_2_1C2C74, 0, ""), GM_TEST(fn_2_1C2C80, 0, ""), GM_TEST(fn_2_1C2D08, 0, ""), GM_TEST(fn_2_1C2D10, 0, ""),
    GM_TEST(fn_2_1C2D20, 0, ""), GM_TEST(fn_2_1C2E80, 0, ""), GM_TEST(fn_2_1C2E90, 0, ""), GM_TEST(fn_2_1C2ED8, 0, ""),
    GM_TEST(fn_2_1C2EE0, 0, ""), GM_TEST(fn_2_1C2F90, 0, ""), GM_TEST(fn_2_1C2FA0, 0, ""), GM_TEST(fn_2_1C3060, 0, ""),
    GM_TEST(fn_2_1C3070, 0, ""), GM_TEST(fn_2_1C30B8, 0, ""), GM_TEST(fn_2_1C30C0, 0, ""), GM_TEST(fn_2_1C31B0, 0, ""),
    GM_TEST(fn_2_1C31C0, 0, ""), GM_TEST(fn_2_1C3268, 0, ""), GM_TEST(fn_2_1C3270, 0, ""), GM_TEST(fn_2_1C3390, 0, ""),
    GM_TEST(fn_2_1C33A0, 0, ""), GM_TEST(fn_2_1C33B0, 0, ""), GM_TEST(fn_2_1C33F8, 0, ""), GM_TEST(fn_2_1C3400, 0, ""),
    GM_TEST(fn_2_1C3410, 0, ""), GM_TEST(fn_2_1C3550, 0, ""), GM_TEST(fn_2_1C3560, 0, ""), GM_TEST(fn_2_1C35A8, 0, ""),
    GM_TEST(fn_2_1C35B0, 0, ""), GM_TEST(fn_2_1C35D0, 0, ""), GM_TEST(fn_2_1C35E0, 0, ""), GM_TEST(fn_2_1C35F0, 0, ""),
    GM_TEST(fn_2_1C3648, 0, ""), GM_TEST(fn_2_1C3650, 0, ""), GM_TEST(fn_2_1C3660, 0, ""), GM_TEST(fn_2_1C3694, 0, ""),
    GM_TEST(fn_2_1C36A0, 0, ""), GM_TEST(fn_2_1C36B0, 0, ""), GM_TEST(fn_2_1C36F8, 0, ""), GM_TEST(fn_2_1C3700, 0, ""),
    GM_TEST(fn_2_1C3710, 0, ""), GM_TEST(fn_2_1C3758, 0, ""), GM_TEST(fn_2_1C3760, 0, ""), GM_TEST(fn_2_1C3770, 0, ""),
    GM_TEST(fn_2_1C37F0, 0, ""), GM_TEST(fn_2_1C3800, 0, ""), GM_TEST(fn_2_1C3838, 0, ""), GM_TEST(fn_2_1C3840, 0, ""),
    GM_TEST(fn_2_1C3850, 0, ""), GM_TEST(fn_2_1C3898, 0, ""), GM_TEST(fn_2_1C38A0, 0, ""), GM_TEST(fn_2_1C38F0, 0, ""),
    GM_TEST(fn_2_1C3920, 0, ""), GM_TEST(fn_2_1C3950, 0, ""), GM_TEST(fn_2_1C3970, 0, ""), GM_TEST(fn_2_1C39A0, 0, ""),
    GM_TEST(fn_2_1C39D0, 0, ""), GM_TEST(fn_2_1C39E0, 0, ""), GM_TEST(fn_2_1C39F0, 0, ""), GM_TEST(fn_2_1C3A10, 0, ""),
    GM_TEST(fn_2_1C3A20, 0, ""), GM_TEST(fn_2_1C3AE0, 0, "P"),
};
static void sb_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < SB_SCRATCH_LEN; a += 4)
        gm_set_u32(SB_SCRATCH + a, gm_rand() % 2 ? SB_SCRATCH + (gm_rand() % SB_S_PANES & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
    gm_set_u32(SB_SCRATCH + WS_NWORLDS, gm_rand() % 10);
}
static uint32_t sb_arg(char k) {
    if (k == 'P') return SB_S_PTR;
    return 0xDEADBEEFu;
}
static void sb_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("scenesb")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { SB_SCRATCH, SB_SCRATCH_LEN, SB_LOWMEM, SB_LOWMEM_LEN };
    const gm_selftest_t t = { "scenesb", sb_tests, (int)(sizeof sb_tests / sizeof *sb_tests), 300, r, 2, sb_randomize, sb_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

/* RT_TEST_PROGRESS=<1-9> (a directed test, inert without the variable - wm-progress,
   HANDOFF_wm-progress.md): the save has played up to that world - before dScWMap_c's create reads
   it, the current save (dSaveMng_c::getSaveGame(-1), a dMj2dGame_c) gets worlds 1 .. n unlocked
   (WORLD_COMPLETION_e WORLD_UNLOCKED) and every course of worlds 1 .. n - 1 cleared by both exits
   (COURSE_COMPLETION_e GOAL_NORMAL | GOAL_SECRET), world n's left as it was. With RT_TEST_WORLD=n
   the map of a world reached in play opens. RT_TEST_PROGRESS=<n>:<point> (wm-progress-2) also
   starts the map player at that map point (dInfo_c + 68), so a press of 2 enters its course: on
   World 1, point 7 the tower and 8 the castle (dScCrsin_c's boss effects, 0x80101F00). With
   n = the world + 1 (the world cleared) the random course (dWmLib 0x800FCCA0) runs on Worlds 1, 3
   and 5. The save is the run's own nand copy. HANDOFF_wm-progress-2.md. */
#define SAVE_MNG_P          0x8042A040u /* (dSaveMng_c's instance) */
#define GET_SAVE_GAME       0x800E0380u /* dSaveMng_c::getSaveGame(slot): -1 the current */
#define MJ_WORLD_COMPLETION 50          /* dMj2dGame_c: u8 [10] WORLD_COMPLETION_e (gm_mj2d.c) */
#define MJ_COURSE           108         /* .. u32 [10][42] COURSE_COMPLETION_e */
#define MJ_COURSES          42
#define WORLD_UNLOCKED      0x01u
#define GOAL_NORMAL         0x10u
#define GOAL_SECRET         0x20u
#define INFO_MAP_POINT      68          /* dInfo_c + 68: the map player's point (wm_load: the save's byte 5, by use) */
static void sw_test_progress(GM_CTX) {
    static int n = -1, point = -1;
    if (n < 0) {
        const char *e = getenv("RT_TEST_PROGRESS"); n = e && *e ? atoi(e) : 0;
        const char *c = e ? strchr(e, ':') : NULL;
        if (c) point = atoi(c + 1);
    }
    if (n < 1 || n > 9) return;
    if (point >= 0) {                           /* (":<point>": the map player starts at that point) */
        gm_set_u32(gm_u32(INFO_P_TEST) + INFO_MAP_POINT, (uint32_t)point);
        rt_log("test", "RT_TEST_PROGRESS: the map player starts at point %d", point);
    }
    const uint32_t save = rt_gcall(ctx, base, GET_SAVE_GAME, 2, gm_u32(SAVE_MNG_P), 0xFFFFFFFFu);
    if (!save) return;
    for (int w = 0; w < n; w++) {
        gm_set_u8(save + MJ_WORLD_COMPLETION + w, gm_u8(save + MJ_WORLD_COMPLETION + w) | WORLD_UNLOCKED);
        if (w == n - 1) break;
        for (int c = 0; c < MJ_COURSES; c++) {
            const uint32_t a = save + MJ_COURSE + 4 * (MJ_COURSES * w + c);
            gm_set_u32(a, gm_u32(a) | GOAL_NORMAL | GOAL_SECRET);
        }
    }
    rt_log("test", "RT_TEST_PROGRESS: the save (%08X) has worlds 1-%d unlocked, 1-%d cleared", save, n, n - 1);
}
