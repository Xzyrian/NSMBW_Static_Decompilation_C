/* gm_scenes_a.c - the scene classes in d_basesNP, one unit each (linked 0x809160F0-0x80923C1F):
 * dOtasukeInfo_c (OTASUKE_INFO: the Super Guide's notice, a layout class), dScGameSetup_c
 * (GAME_SETUP: the title / file select scene), dScMulti_c (MULTI_PLAY_COURSE_SELECT), dScResult_c
 * (RESULT), dScWorld9DeMo_c (WORLD_9_DEMO), dScAutoSelect_c (AUTO_SELECT), dScCrsin_c (CRSIN: the
 * course-in scene that loads a stage), dScGameOver_c (GAMEOVER), dScMovie_c (MOVIE: the hint
 * movies' and the opening's), dScRestartCrsin_c (RESTART_CRSIN) and dScSelect_c (SELECT): the
 * game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_scenes-a.md).
 * Functions that were in gm_bs_bases.c (the module's transliteration) or recompiled only moved
 * here.
 *
 * The state machines' states come from the StateID names the static inits register (the class
 * names are those names; the ones without states are named from their profiles). Not here: the
 * StateID template copies (gm_state_ids.c). No upstream source: named by the
 * profiles, the vtables, the StateID names and by use (a name whose comment starts "probably" is
 * a reading of its calls and fields, not of every branch).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define OI_SIZE             624         /* dOtasukeInfo_c */
#define GS_SIZE             528         /* dScGameSetup_c */
#define MP_SIZE             476         /* dScMulti_c */
#define RS_SIZE             472         /* dScResult_c */
#define W9_SIZE             472         /* dScWorld9DeMo_c */
#define AS_SIZE             116         /* dScAutoSelect_c */
#define CI_SIZE             968         /* dScCrsin_c */
#define GO_SIZE             204         /* dScGameOver_c */
#define MV_SIZE             420         /* dScMovie_c */
#define RC_SIZE             116         /* dScRestartCrsin_c */
#define SL_SIZE             116         /* dScSelect_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define OI_LAYOUT           112         /* m2d::EmbedLayout_c (dOtasukeInfo_c's) */
#define CI_STATE            116         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define GS_STATE            116         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define MP_STATE            116         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define RS_STATE            116         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define W9_STATE            116         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define CI_STATE_MGR        140         /* its dStateMgr_c */
#define GO_STATE            140         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define GS_STATE_MGR        140         /* its dStateMgr_c */
#define MP_STATE_MGR        140         /* its dStateMgr_c */
#define RS_STATE_MGR        140         /* its dStateMgr_c */
#define W9_STATE_MGR        140         /* its dStateMgr_c */
#define GO_STATE_MGR        164         /* its dStateMgr_c */
#define CI_LAYOUT           176         /* m2d::EmbedLayout_c (dScCrsin_c's) */
#define OI_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define OI_STATE_MGR        544         /* its dStateMgr_c */
/* the constants (r2), addresses and fields the bodies use */
#define ACTIVE_WIIMOTE_ID   0x8042A464u /* ActiveWiimoteID */
#define AS_DATA_C258        0x8098C258u /* (dScAutoSelect_c's data, by use) */
#define CD_P                0x80429E98u /* dCd_c::m_instance */
#define CI_BSS_1BB8         0x809A1BB8u /* (dScCrsin_c's bss, by use) */
#define CI_DATA_C43C        0x8098C43Cu /* (dScCrsin_c's data, by use) */
#define CI_DATA_C4C8        0x8098C4C8u /* (dScCrsin_c's data, by use) */
#define CI_DATA_C4D8        0x8098C4D8u /* (dScCrsin_c's data, by use) */
#define CI_DATA_C4E4        0x8098C4E4u /* (dScCrsin_c's data, by use) */
#define CI_DATA_C988        0x8098C988u /* (dScCrsin_c's data, by use) */
#define CI_PROFILE          0x8098C2A8u /* the profile CRSIN (its build first) and the unit's data after it */
#define CI_SID_CREATEREPLAYHEAPPROC 0x809A1D50u /* dScCrsin_c StateID_createReplayHeapProc (sFStateID_c, its static init) */
#define CI_SID_DISPENDCHECK 0x809A1E10u /* dScCrsin_c StateID_DispEndCheck (sFStateID_c, its static init) */
#define CI_SID_EFFECTRESWAITPROC 0x809A1DD0u /* dScCrsin_c StateID_effectResWaitProc (sFStateID_c, its static init) */
#define CI_SID_INITSOUNDPROC 0x809A1C90u /* dScCrsin_c StateID_initSoundProc (sFStateID_c, its static init) */
#define CI_SID_INITSTAGEPROC 0x809A1BD0u /* dScCrsin_c StateID_initStageProc (sFStateID_c, its static init) */
#define CI_SID_INITSTAGEPROC2 0x809A1CD0u /* dScCrsin_c StateID_initStageProc2 (sFStateID_c, its static init) */
#define CI_SID_LOADCOURSEPROC 0x809A1C50u /* dScCrsin_c StateID_loadCourseProc (sFStateID_c, its static init) */
#define CI_SID_REPLAYRESWAITPROC 0x809A1D90u /* dScCrsin_c StateID_replayResWaitProc (sFStateID_c, its static init) */
#define CI_SID_RESWAITPROC  0x809A1C10u /* dScCrsin_c StateID_resWaitProc (sFStateID_c, its static init) */
#define CI_SID_RESWAITPROC2 0x809A1D10u /* dScCrsin_c StateID_resWaitProc2 (sFStateID_c, its static init) */
#define CI_STATE_FCT_VT     0x8098C5F8u /* sFStateFct_c<dScCrsin_c>'s vtable */
#define CI_STATE_MGR_VT     0x8098C5C8u /* dStateMgr_c<dScCrsin_c>'s vtable */
#define CI_STATE_VT         0x8098C610u /* sFState_c<dScCrsin_c>'s vtable */
#define CI_VTABLE           0x8098C548u /* dScCrsin_c's vtable */
#define CI_VTABLE2          0x8098C598u /* dScCrsin_c's second vtable (its dStateMgr_c forwarders) */
#define DGRAPH_C_MS_INSTANCE 0x80429F58u /* dGraph_c::ms_Instance */
#define DINFO_C_MGAMEFLAG   0x80429F80u /* dInfo_c::mGameFlag */
#define DINFO_C_M_STARTGAMEINFO 0x80315B90u /* dInfo_c::m_startGameInfo */
#define DSCCRSIN_C_M_ISDISPOFF 0x8042A1B0u /* dScCrsin_c::m_isDispOff */
#define DSCRESTARTCRSIN_C_M_STAR 0x80373D60u /* dScRestartCrsin_c::m_startGameInfo */
#define DSCSTAGE_C_MCDARCNAME 0x80373D7Cu /* dScStage_c::mCdArcName */
#define DSCSTAGE_C_M_GAMEMODE 0x8042A204u /* dScStage_c::m_gameMode */
#define DSCSTAGE_C_M_ISSTAFFCRED 0x8042A21Fu /* dScStage_c::m_isStaffCredit */
#define DSCSTAGE_C_M_MINIGAME 0x8042A220u /* dScStage_c::m_miniGame */
#define DWARNINGMANAGER_C_M_WARN 0x8042A2E0u /* dWarningManager_c::m_WarningForbid */
#define D_8031A834          0x8031A834u /* (by use) */
#define D_80350078          0x80350078u /* (by use) */
#define D_80373D88          0x80373D88u /* (by use) */
#define D_80373DC8          0x80373DC8u /* (by use) */
#define D_80374188          0x80374188u /* (by use) */
#define D_803741D0          0x803741D0u /* (by use) */
#define D_8042873C          0x8042873Cu /* (by use) */
#define D_80429FE0          0x80429FE0u /* (by use) */
#define D_80429FE1          0x80429FE1u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042A1B4          0x8042A1B4u /* (by use) */
#define D_8042A20C          0x8042A20Cu /* (by use) */
#define D_8042A210          0x8042A210u /* (by use) */
#define D_8042A224          0x8042A224u /* (by use) */
#define D_8042AE10          0x8042AE10u /* (by use) */
#define FADER_P             0x8042A440u /* mFader_c::mFader */
#define FN_CI_NOOP_1EC50    0x8091EC50u /* ci_noop_1ec50 (a function pointer) */
#define FN_GO_DRAWSCENE     0x809210A0u /* go_drawScene (a function pointer) */
#define FN_GS_GAMESETUPDRAWFUNCV 0x809179A0u /* gs_GameSetupDrawFuncv (a function pointer) */
#define FN_MP_DRAWSCENE     0x8091A330u /* mp_drawScene (a function pointer) */
#define FN_MV_CLEAR         0x80922560u /* mv_clear (a function pointer) */
#define FN_MV_DRAWSCENE     0x809220A0u /* mv_drawScene (a function pointer) */
#define FN_MV_SOUNDHANDLEDTOR 0x80922570u /* mv_soundHandleDtor (a function pointer) */
#define FN_RS_DRAWSCENE     0x8091BA90u /* rs_drawScene (a function pointer) */
#define FN_W9_DRAWSCENE     0x8091CBB0u /* w9_drawScene (a function pointer) */
#define F_0                 0x8093DDC8u /* 0f */
#define F_0_DDF8            0x8093DDF8u /* 0f */
#define F_0_DE24            0x8093DE24u /* 0f */
#define F_0_DE50            0x8093DE50u /* 0f */
#define F_0_DE78            0x8093DE78u /* 0f */
#define F_1                 0x8093DE7Cu /* 1f */
#define GAMEKEY_P           0x80429F50u /* dGameKey_c::m_instance */
#define GO_BSS_1E40         0x809A1E40u /* (dScGameOver_c's bss, by use) */
#define GO_DATA_C9C8        0x8098C9C8u /* (dScGameOver_c's data, by use) */
#define GO_DATA_CD14        0x8098CD14u /* (dScGameOver_c's data, by use) */
#define GO_PROFILE          0x8098C9C0u /* the profile GAMEOVER (its build first) and the unit's data after it */
#define GO_SID_CONTINUEENDWAIT 0x809A1F50u /* dScGameOver_c StateID_ContinueEndWait (sFStateID_c, its static init) */
#define GO_SID_DRAWDISPENDWAIT 0x809A1E90u /* dScGameOver_c StateID_DrawDispEndWait (sFStateID_c, its static init) */
#define GO_SID_GAMEOVERDISPENDWAIT 0x809A1F10u /* dScGameOver_c StateID_GameOverDispEndWait (sFStateID_c, its static init) */
#define GO_SID_LOGOSTARTWAIT 0x809A1E50u /* dScGameOver_c StateID_LoGoStartWait (sFStateID_c, its static init) */
#define GO_SID_MULTICOURSESELECTSCENEWAIT 0x809A1ED0u /* dScGameOver_c StateID_MultiCourseSelectSceneWait (sFStateID_c, its static init) */
#define GO_SID_SAVEENDWAIT  0x809A1F90u /* dScGameOver_c StateID_SaveEndWait (sFStateID_c, its static init) */
#define GO_STATE_FCT_VT     0x8098CA90u /* sFStateFct_c<dScGameOver_c>'s vtable */
#define GO_STATE_MGR_VT     0x8098CA60u /* dStateMgr_c<dScGameOver_c>'s vtable */
#define GO_STATE_VT         0x8098CAA8u /* sFState_c<dScGameOver_c>'s vtable */
#define GO_VTABLE           0x8098C9E0u /* dScGameOver_c's vtable */
#define GO_VTABLE2          0x8098CA30u /* dScGameOver_c's second vtable (its dStateMgr_c forwarders) */
#define GS_BSS_14F8         0x809A14F8u /* (dScGameSetup_c's bss, by use) */
#define GS_DATA_B11C        0x8098B11Cu /* (dScGameSetup_c's data, by use) */
#define GS_DATA_B120        0x8098B120u /* (dScGameSetup_c's data, by use) */
#define GS_DATA_B130        0x8098B130u /* (dScGameSetup_c's data, by use) */
#define GS_DATA_B65C        0x8098B65Cu /* (dScGameSetup_c's data, by use) */
#define GS_PROFILE          0x8098B100u /* the profile GAME_SETUP (its build first) and the unit's data after it */
#define GS_RO_DDB8          0x8093DDB8u /* (dScGameSetup_c's rodata, by use) */
#define GS_SID_CONNECTIONCHECK 0x809A1648u /* dScGameSetup_c StateID_ConnectionCheck (sFStateID_c, its static init) */
#define GS_SID_FADEINENDWAIT 0x809A1508u /* dScGameSetup_c StateID_FadeInEndWait (sFStateID_c, its static init) */
#define GS_SID_FILESELECT   0x809A1548u /* dScGameSetup_c StateID_FileSelect (sFStateID_c, its static init) */
#define GS_SID_NEXTSCENEWAIT 0x809A1788u /* dScGameSetup_c StateID_NextSceneWait (sFStateID_c, its static init) */
#define GS_SID_VOICEENDWAIT 0x809A1748u /* dScGameSetup_c StateID_VoiceEndWait (sFStateID_c, its static init) */
#define GS_STATE_FCT_VT     0x8098B280u /* sFStateFct_c<dScGameSetup_c>'s vtable */
#define GS_STATE_MGR_VT     0x8098B250u /* dStateMgr_c<dScGameSetup_c>'s vtable */
#define GS_STATE_VT         0x8098B298u /* sFState_c<dScGameSetup_c>'s vtable */
#define GS_VTABLE           0x8098B1D0u /* dScGameSetup_c's vtable */
#define GS_VTABLE2          0x8098B220u /* dScGameSetup_c's second vtable (its dStateMgr_c forwarders) */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define MHEAP_ARCHIVEHEAP   0x8042A44Cu /* mHeap::archiveHeap */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define MP_BSS_17B8         0x809A17B8u /* (dScMulti_c's bss, by use) */
#define MP_DATA_B6B0        0x8098B6B0u /* (dScMulti_c's data, by use) */
#define MP_DATA_B6B8        0x8098B6B8u /* (dScMulti_c's data, by use) */
#define MP_DATA_B6C8        0x8098B6C8u /* (dScMulti_c's data, by use) */
#define MP_DATA_B9F4        0x8098B9F4u /* (dScMulti_c's data, by use) */
#define MP_PROFILE          0x8098B690u /* the profile MULTI_PLAY_COURSE_SELECT (its build first) and the unit's data after it */
#define MP_RO_DDF8          0x8093DDF8u /* (dScMulti_c's rodata, by use) */
#define MP_SID_FADEINENDWAIT 0x809A17C8u /* dScMulti_c StateID_FadeInEndWait (sFStateID_c, its static init) */
#define MP_SID_RETURNTITLEHITANIMRENDWAIT 0x809A1888u /* dScMulti_c StateID_ReturnTitleHitAnimrEndWait (sFStateID_c, its static init) */
#define MP_SID_SELECTCOURSE 0x809A1808u /* dScMulti_c StateID_SelectCourse (sFStateID_c, its static init) */
#define MP_STATE_FCT_VT     0x8098B810u /* sFStateFct_c<dScMulti_c>'s vtable */
#define MP_STATE_MGR_VT     0x8098B7E0u /* dStateMgr_c<dScMulti_c>'s vtable */
#define MP_STATE_VT         0x8098B828u /* sFState_c<dScMulti_c>'s vtable */
#define MP_VTABLE           0x8098B760u /* dScMulti_c's vtable */
#define MP_VTABLE2          0x8098B7B0u /* dScMulti_c's second vtable (its dStateMgr_c forwarders) */
#define MV_DATA_D190        0x8098D190u /* (dScMovie_c's data, by use) */
#define MV_DATA_D3D0        0x8098D3D0u /* (dScMovie_c's data, by use) */
#define MV_PROFILE          0x8098CD48u /* the profile MOVIE (its build first) and the unit's data after it */
#define MV_RO_DE78          0x8093DE78u /* (dScMovie_c's rodata, by use) */
#define MV_VTABLE           0x8098D320u /* dScMovie_c's vtable */
#define MV_VTABLE2          0x8098D370u /* dScMovie_c's second vtable (its dStateMgr_c forwarders) */
#define OI_BSS_12F8         0x809A12F8u /* (dOtasukeInfo_c's bss, by use) */
#define OI_DATA_B0C8        0x8098B0C8u /* (dOtasukeInfo_c's data, by use) */
#define OI_PROFILE          0x8098AAB8u /* the profile OTASUKE_INFO (its build first) and the unit's data after it */
#define OI_RO_DD40          0x8093DD40u /* (dOtasukeInfo_c's rodata, by use) */
#define OI_RO_DD70          0x8093DD70u /* (dOtasukeInfo_c's rodata, by use) */
#define OI_SID_CLOUSEANIMEENDWAIT 0x809A1488u /* dOtasukeInfo_c StateID_ClouseAnimeEndWait (sFStateID_c, its static init) */
#define OI_SID_FIRSTBUTTONCHANGEANIMEENDWAIT 0x809A1388u /* dOtasukeInfo_c StateID_FirstButtonChangeAnimeEndWait (sFStateID_c, its static init) */
#define OI_SID_INITIAL      0x809A1308u /* dOtasukeInfo_c StateID_Initial (sFStateID_c, its static init) */
#define OI_SID_OPENANIMEENDWAIT 0x809A1348u /* dOtasukeInfo_c StateID_OpenAnimeEndWait (sFStateID_c, its static init) */
#define OI_SID_OTEHONCOURSEOUTWAIT 0x809A14C8u /* dOtasukeInfo_c StateID_OtehonCourseOutWait (sFStateID_c, its static init) */
#define OI_SID_SELECT       0x809A13C8u /* dOtasukeInfo_c StateID_Select (sFStateID_c, its static init) */
#define OI_STATE_FCT_VT     0x8098ADA0u /* sFStateFct_c<dOtasukeInfo_c>'s vtable */
#define OI_STATE_MGR_VT     0x8098AD70u /* dStateMgr_c<dOtasukeInfo_c>'s vtable */
#define OI_STATE_VT         0x8098ADB8u /* sFState_c<dOtasukeInfo_c>'s vtable */
#define OI_VTABLE           0x8098ACF0u /* dOtasukeInfo_c's vtable */
#define OI_VTABLE2          0x8098AD40u /* dOtasukeInfo_c's second vtable (its dStateMgr_c forwarders) */
#define PY_COIN             0x80354EA0u /* daPyMng_c::mCoin[4] */
#define PY_CREATE_ITEM      0x80354E80u /* daPyMng_c::mCreateItem[4] */
#define PY_PLAYER_ENTRY     0x80354E50u /* daPyMng_c::mPlayerEntry[4] */
#define PY_PLAYER_MODE      0x80354E70u /* daPyMng_c::mPlayerMode[4] */
#define PY_PLAYER_TYPE      0x80354E60u /* daPyMng_c::mPlayerType[4] */
#define PY_REST             0x80354E90u /* daPyMng_c::mRest[4] */
#define PY_SCORE            0x80429CC0u /* (the score, as gm_py_mng.c names it) */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */
#define RC_VTABLE           0x8098D408u /* dScRestartCrsin_c's vtable */
#define REMOCON_MNG_P       0x8042A028u /* dRemoconMng_c::m_instance */
#define RESCUE_ON           0x8042A21Cu /* u8 (as gm_py_mng.c names it: a Toad-rescue course in progress) */
#define RS_BSS_18B8         0x809A18B8u /* (dScResult_c's bss, by use) */
#define RS_DATA_BA30        0x8098BA30u /* (dScResult_c's data, by use) */
#define RS_DATA_BCB4        0x8098BCB4u /* (dScResult_c's data, by use) */
#define RS_PROFILE          0x8098BA28u /* the profile RESULT (its build first) and the unit's data after it */
#define RS_RO_DE20          0x8093DE20u /* (dScResult_c's rodata, by use) */
#define RS_SID_RESULTENDWAIT 0x809A1908u /* dScResult_c StateID_ResultEndWait (sFStateID_c, its static init) */
#define RS_SID_RESULTSTARTWAIT 0x809A18C8u /* dScResult_c StateID_ResultStartWait (sFStateID_c, its static init) */
#define RS_STATE_FCT_VT     0x8098BB70u /* sFStateFct_c<dScResult_c>'s vtable */
#define RS_STATE_MGR_VT     0x8098BB40u /* dStateMgr_c<dScResult_c>'s vtable */
#define RS_STATE_VT         0x8098BB88u /* sFState_c<dScResult_c>'s vtable */
#define RS_VTABLE           0x8098BAC0u /* dScResult_c's vtable */
#define RS_VTABLE2          0x8098BB10u /* dScResult_c's second vtable (its dStateMgr_c forwarders) */
#define SAVE_MNG_P          0x8042A040u /* dSaveMng_c::m_instance */
#define SCENE_HALF          0x80428730u /* u16 beside dScene_c::m_nowScene (by use) */
#define SCMOVIE_P           0x8042A1B8u /* dScMovie_c::m_instance */
#define SL_DATA_D460        0x8098D460u /* (dScSelect_c's data, by use) */
#define SNDSCENEMGR_P       0x8042A4A8u /* SndSceneMgr::sInstance */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define STAGEC4_INSTANCE    0x80429FD8u /* StageC4::instance */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */
#define VIDEO_P             0x8042A480u /* mVideo::m_video */
#define W9_BSS_1938         0x809A1938u /* (dScWorld9DeMo_c's bss, by use) */
#define W9_DATA_BD04        0x8098BD04u /* (dScWorld9DeMo_c's data, by use) */
#define W9_DATA_BD10        0x8098BD10u /* (dScWorld9DeMo_c's data, by use) */
#define W9_DATA_C21C        0x8098C21Cu /* (dScWorld9DeMo_c's data, by use) */
#define W9_PROFILE          0x8098BCE8u /* the profile WORLD_9_DEMO (its build first) and the unit's data after it */
#define W9_RO_DE50          0x8093DE50u /* (dScWorld9DeMo_c's rodata, by use) */
#define W9_SID_FADEINENDWAIT 0x809A1948u /* dScWorld9DeMo_c StateID_FadeInEndWait (sFStateID_c, its static init) */
#define W9_SID_NEXTSCENEWAIT 0x809A1B88u /* dScWorld9DeMo_c StateID_NextSceneWait (sFStateID_c, its static init) */
#define W9_SID_NOWSAVE      0x809A1A88u /* dScWorld9DeMo_c StateID_NowSave (sFStateID_c, its static init) */
#define W9_SID_SAVEBUTTONSELECT 0x809A1A08u /* dScWorld9DeMo_c StateID_SaveButtonSelect (sFStateID_c, its static init) */
#define W9_SID_SAVEENDANIMEWAIT 0x809A1B08u /* dScWorld9DeMo_c StateID_SaveEndAnimeWait (sFStateID_c, its static init) */
#define W9_SID_SAVEENDWINDOWONSTAGE 0x809A1AC8u /* dScWorld9DeMo_c StateID_SaveEndWindowOnStage (sFStateID_c, its static init) */
#define W9_SID_SAVEERROR    0x809A1B48u /* dScWorld9DeMo_c StateID_SaveError (sFStateID_c, its static init) */
#define W9_SID_SAVEWINDOWCLOSE 0x809A1A48u /* dScWorld9DeMo_c StateID_SaveWindowClose (sFStateID_c, its static init) */
#define W9_SID_SAVEWINDOWOPEN 0x809A19C8u /* dScWorld9DeMo_c StateID_SaveWindowOpen (sFStateID_c, its static init) */
#define W9_SID_WORLD9ONSTAGEANIMEENDWAIT 0x809A1988u /* dScWorld9DeMo_c StateID_World9OnStageAnimeEndWait (sFStateID_c, its static init) */
#define W9_STATE_FCT_VT     0x8098BE58u /* sFStateFct_c<dScWorld9DeMo_c>'s vtable */
#define W9_STATE_MGR_VT     0x8098BE28u /* dStateMgr_c<dScWorld9DeMo_c>'s vtable */
#define W9_STATE_VT         0x8098BE70u /* sFState_c<dScWorld9DeMo_c>'s vtable */
#define W9_VTABLE           0x8098BDA8u /* dScWorld9DeMo_c's vtable */
#define W9_VTABLE2          0x8098BDF8u /* dScWorld9DeMo_c's second vtable (its dStateMgr_c forwarders) */
#define WARNINGMANAGER_P    0x8042A2D8u /* dWarningManager_c::m_instance */
#define WARN_CHECK          0x8042A2DCu /* dWarningManager_c::m_WarningCheck */
#define WARN_CREATED        0x8042A2DDu /* dWarningManager_c::m_Created */

/* 0x809160F0: the profile's build (OTASUKE_INFO): new dOtasukeInfo_c */
static void oi_build(GM_CTX) {
    I2_FN(0x809160F0u);
    R(3) = 624;
    BL(0x80916104u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80916110u, hle_fn_2_1A8970);
    }
}

/* 0x80916120: dOtasukeInfo_c::dOtasukeInfo_c (by use: the build's constructor, the vtable 0x8098ACF0) */
static void oi_ctor(GM_CTX) {
    I2_FN(0x80916120u);
    NV_R(30, R(3));
    BL(0x8091613Cu, hle___ct__7dBase_cFv);
    R(3) = R(30) + OI_LAYOUT;
    R(4) = OI_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80916150u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = OI_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = OI_STATE_FCT_VT;
    R(7) = OI_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + OI_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + OI_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = OI_SID_INITIAL;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x809161A4u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 616, (uint8_t)R(31));
    R(3) = OI_VTABLE2;
    gm_set_u32(R(30) + OI_STATE, R(3));
    R(3) = R(30);
}

/* 0x809161D0: sFState_c<dOtasukeInfo_c>'s destructor (this, flags; vtable 0x8098ADB8) (by use) */
static void oi_state_dtor(GM_CTX) {
    I2_FN(0x809161D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x809161F8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80916210: sFStateFct_c<dOtasukeInfo_c>'s destructor (this, flags; vtable 0x8098ADA0) (by use) */
static void oi_stateFct_dtor(GM_CTX) {
    I2_FN(0x80916210u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80916238u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80916250: dStateMgr_c<dOtasukeInfo_c>'s destructor (this, flags; vtable 0x8098AD70) (by use) */
static void oi_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80916250u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80916284u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80916294u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x809162B0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void oi_sw_dtor(GM_CTX) {
    I2_FN(0x809162B0u);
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
            BL(0x809162E8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809162F8u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x80916320: dOtasukeInfo_c::dtor (vtable 0x8098ACF0 + 0x48) */
static void oi_dtor(GM_CTX) {
    I2_FN(0x80916320u);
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
                BL(0x80916360u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + OI_LAYOUT;
    R(4) = -1;
    BL(0x8091636Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80916378u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80916388u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x809163B0: dOtasukeInfo_c::create (vtable 0x8098ACF0 + 0x8) */
static void oi_create(GM_CTX) {
    I2_FN(0x809163B0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 616);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x809163DCu, hle_fn_2_1A8C90);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(7) = gm_u32(R(31) + 580);
    R(5) = 140;
    R(4) = 1;
    R(0) = 0;
    R(6) = gm_u8(R(7) + 187);
    R(3) = 1;
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    gm_set_u8(R(31) + 124, (uint8_t)R(5));
    gm_set_u8(R(31) + 616, (uint8_t)R(4));
    gm_set_u8(R(31) + 617, (uint8_t)R(0));
    gm_set_u8(R(31) + 619, (uint8_t)R(0));
    gm_set_u8(R(31) + 621, (uint8_t)R(0));
}

/* 0x80916440: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void oi_initLayout(GM_CTX) {
    I2_FN(0x80916440u);
    R(5) = 0;
    NV_R(31, OI_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 512;
    R(3) = R(3) + OI_LAYOUT;
    BL(0x80916470u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + OI_LAYOUT;
        R(4) = R(31) + 540;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8091649Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + OI_LAYOUT;
        R(4) = R(31) + 256;
        R(5) = 7;
        BL(0x809164ACu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + OI_LAYOUT;
        R(4) = R(31) + 336;
        R(6) = 12;
        R(5) = OI_RO_DD40;
        BL(0x809164C4u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + OI_LAYOUT;
        BL(0x809164CCu, hle_CBGetBytesAvailableForRead);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + OI_LAYOUT;
        R(4) = R(31) + 416;
        R(5) = R(30) + 608;
        R(6) = 2;
        BL(0x809164E4u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + OI_LAYOUT;
        R(4) = R(31) + 488;
        R(5) = R(30) + 584;
        R(6) = 6;
        BL(0x809164F8u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = R(30);
        BL(0x80916500u, hle_fn_2_1A8F00);
        R(3) = 1;
    }
}

/* 0x80916520: dOtasukeInfo_c::preExecute (vtable 0x8098ACF0 + 0x24) */
static void oi_preExecute(GM_CTX) {
    I2_FN(0x80916520u);
    BL(0x80916530u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    BL(0x80916544u, hle__Z20CheckIfWeCantDoStuffv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(4) = 0;
        R(0) = gm_u8(D_80429FE1);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0x80430000u;
            R(0) = gm_u8(D_80429FE0);
            if (CMPS(R(0), 0) != 0) {
                R(4) = 1;
            }
        }
        if (CMPS(R(4), 0) != 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x809165C0: dOtasukeInfo_c::execute (vtable 0x8098ACF0 + 0x20) */
static void oi_execute(GM_CTX) {
    I2_FN(0x809165C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 617);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x809165F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + OI_LAYOUT;
        BL(0x809165F8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 120);
        R(3) = R(31) + OI_LAYOUT;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8091660Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80916630: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098ACF0 + 0x60) */
static void oi_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80916640: dOtasukeInfo_c::draw (vtable 0x8098ACF0 + 0x2C) */
static void oi_draw(GM_CTX) {
    I2_FN(0x80916640u);
    R(0) = gm_u8(R(3) + 616);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 617);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x8091666Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80916680: dOtasukeInfo_c::doDelete (vtable 0x8098ACF0 + 0x14) */
static void oi_doDelete(GM_CTX) {
    R(3) = R(3) + OI_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80916690: the select cursor put on the notice's button (dGameCom::SelectCursorSetup; + 608, + 618) (by use) */
static void oi_cursor(GM_CTX) {
    R(0) = gm_u8(R(3) + 618);
    R(4) = 0;
    R(5) = 0;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 29) & 0x1FFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 608);
    hle_SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib(ctx, base); return;
}

/* 0x809166B0: the notice's texts (dMessage_c, WriteBMGToTextBox) (by use) */
static void oi_writeTexts(GM_CTX) {
    I2_FN(0x809166B0u);
    NV_R(28, R(3));
    BL(0x809166D4u, hle_getMesRes__10dMessage_cFv);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(4) = gm_u32(R(4) - 24060);
    if (CMPS(R(4), 1) == 0) {
        R(0) = 1;
    } else {
        R(3) = R(4) - 4;
        { uint32_t a_ = R(4); R(0) = 0x4u - a_; ctx->xer_ca = 0x4u >= a_; }
        R(0) = ~(R(3) | R(0));
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (v_ >> 31); }
        R(0) = R(0) & 0x2u;
    }
    R(0) = ((int32_t)R(0) * 24);
    NV_R(29, 0);
    R(3) = OI_RO_DD70;
    NV_R(31, R(3) + R(0));
    for (;;) {
        R(3) = gm_u32(R(28) + 584);
        R(4) = R(30);
        R(6) = gm_u32(R(31) + 0);
        R(5) = 1;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80916734u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        NV_R(29, R(29) + 1);
        NV_R(28, R(28) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 6);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80916770: probably the notice opened: the stage paused (fn_801020F0, + 28 of 0x8042A0E8's), + 620 set and its state changed (by use) */
static void oi_open(GM_CTX) {
    I2_FN(0x80916770u);
    NV_R(31, R(3));
    BL(0x80916788u, hle_fn_801020F0);
    R(3) = 0x80430000u;
    R(5) = gm_u32(STAGEC4_INSTANCE);
    R(0) = 1;
    R(3) = R(31) + OI_STATE;
    R(4) = OI_SID_CLOUSEANIMEENDWAIT;
    gm_set_u8(R(5) + 28, (uint8_t)R(0));
    gm_set_u8(R(31) + 620, (uint8_t)R(0));
    R(12) = gm_u32(R(31) + OI_STATE);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x809167B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x809167D0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098ACF0 + 0x68) */
static void oi_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809167E0: probably the notice closed: its state changed and, by the choice, the course restarted with the Super Guide (dScStage_c::setNextScene) (by use) */
static void oi_close(GM_CTX) {
    I2_FN(0x809167E0u);
    gptr sp = gm_frame_sp;
    R(4) = OI_SID_OTEHONCOURSEOUTWAIT;
    { uint32_t ea_ = R(3) + OI_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80916808u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(8) = 0x80370000u;
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(11) = 1;
    R(0) = gm_u32(R(3) + 4);
    R(7) = R(8) + 15712;
    gm_set_u32(sp + 12, R(0));
    R(10) = 0;
    NV_R(31, gm_u32(R(3) + 0));
    R(9) = 255;
    R(12) = gm_u32(R(3) + 12);
    R(3) = 6;
    R(0) = gm_u8(sp + 12);
    R(4) = 0;
    gm_set_u32(sp + 8, R(31));
    R(5) = 2;
    R(6) = 1;
    gm_set_u32(sp + 20, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u8(sp + 15, (uint8_t)R(11));
    gm_set_u8(sp + 14, (uint8_t)R(10));
    gm_set_u8(sp + 13, (uint8_t)R(9));
    gm_set_u32(DSCRESTARTCRSIN_C_M_STAR, R(31));
    gm_set_u8(R(7) + 4, (uint8_t)R(0));
    gm_set_u8(R(7) + 5, (uint8_t)R(9));
    gm_set_u8(R(7) + 6, (uint8_t)R(10));
    gm_set_u8(R(7) + 7, (uint8_t)R(11));
    gm_set_u32(R(7) + 8, R(11));
    gm_set_u32(R(7) + 12, R(12));
    BL(0x80916880u, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
}

/* 0x809168A0: dOtasukeInfo_c::initializeState_Initial (its StateID's, sinit) */
static void oi_initializeState_Initial(GM_CTX) {
    return;
}

/* 0x809168B0: dOtasukeInfo_c::executeState_Initial (its StateID's, sinit) */
static void oi_executeState_Initial(GM_CTX) {
    I2_FN(0x809168B0u);
    NV_R(31, R(3));
    R(3) = R(3) + OI_LAYOUT;
    BL(0x809168CCu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + OI_LAYOUT;
    R(4) = 1;
    R(5) = 0;
    BL(0x809168DCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + OI_LAYOUT;
    R(4) = 2;
    R(5) = 0;
    BL(0x809168ECu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + OI_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x809168FCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(5) = gm_u32(R(31) + 580);
    R(3) = R(31) + OI_STATE;
    R(0) = gm_u8(R(5) + 187);
    R(4) = OI_SID_OPENANIMEENDWAIT;
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(0));
    R(12) = gm_u32(R(31) + OI_STATE);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091692Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80916940: dOtasukeInfo_c::finalizeState_Initial (its StateID's, sinit) */
static void oi_finalizeState_Initial(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    if (CMPS(R(0), 0) != 0) return;
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 23384);
    hle_fn_8019CA00(ctx, base); return;
}

/* 0x80916960: (empty; no StateID or vtable here refers to it) (by use) */
static void oi_noop_16960(GM_CTX) {
    return;
}

/* 0x80916970: dOtasukeInfo_c::initializeState_OpenAnimeEndWait (its StateID's, sinit) */
static void oi_initializeState_OpenAnimeEndWait(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 621, (uint8_t)R(0));
    }
    R(3) = 0x80430000u;
    R(4) = 127;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    hle_startSystemSe__11SndAudioMgrFUiUl(ctx, base); return;
}

/* 0x809169A0: dOtasukeInfo_c::executeState_OpenAnimeEndWait (its StateID's, sinit) */
static void oi_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x809169A0u);
    NV_R(31, R(3));
    R(3) = R(3) + OI_LAYOUT;
    BL(0x809169BCu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 618, (uint8_t)R(0));
        R(3) = R(31) + OI_LAYOUT;
        R(4) = 4;
        R(5) = 0;
        BL(0x809169DCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(12) = gm_u32(R(31) + OI_STATE);
        R(3) = R(31) + OI_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = OI_SID_FIRSTBUTTONCHANGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809169F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80916A10: dOtasukeInfo_c::finalizeState_OpenAnimeEndWait (its StateID's, sinit) */
static void oi_finalizeState_OpenAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80916A20: dOtasukeInfo_c::initializeState_FirstButtonChangeAnimeEndWait (its StateID's, sinit) */
static void oi_initializeState_FirstButtonChangeAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80916A30: dOtasukeInfo_c::executeState_FirstButtonChangeAnimeEndWait (its StateID's, sinit) */
static void oi_executeState_FirstButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x80916A30u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + OI_LAYOUT;
    BL(0x80916A50u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + OI_STATE);
        R(3) = R(31) + OI_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = OI_SID_SELECT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80916A74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80916A90: dOtasukeInfo_c::finalizeState_FirstButtonChangeAnimeEndWait (its StateID's, sinit) */
static void oi_finalizeState_FirstButtonChangeAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80916AA0: dOtasukeInfo_c::initializeState_Select (its StateID's, sinit) */
static void oi_initializeState_Select(GM_CTX) {
    hle_fn_2_1A8EE0(ctx, base); return;
}

/* 0x80916AB0: dOtasukeInfo_c::executeState_Select (its StateID's, sinit) */
static void oi_executeState_Select(GM_CTX) {
    I2_FN(0x80916AB0u);
    R(4) = 0x80430000u;
    NV_R(31, OI_BSS_12F8);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 619);
    R(4) = gm_u32(R(4) - 24752);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(0) = gm_u8(R(3) + 618);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_1 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(4) + 4);
        R(4) = 8;
        BL(0x80916AFCu, hle_fn_800B63A0);
        if (CMPS(R(3), 0) == 0) {
            skip_1 = 1;
        }
        if (!skip_1) {
            R(0) = 0;
            gm_set_u8(R(30) + 618, (uint8_t)R(0));
            R(3) = R(30) + OI_STATE;
            R(4) = R(31) + 272;
            R(12) = gm_u32(R(30) + OI_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80916B24u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    if (!skip_1) {
        R(3) = gm_u32(R(4) + 4);
        R(4) = 4;
        BL(0x80916B34u, hle_fn_800B63A0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(30) + 618, (uint8_t)R(0));
            R(3) = R(30) + OI_STATE;
            R(4) = R(31) + 272;
            R(12) = gm_u32(R(30) + OI_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80916B5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(3) = 0x80370000u;
    R(4) = 2304;
    R(3) = gm_u32(R(3) + 31880);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80916B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(30) + 618);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0x80430000u;
            R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80430000u;
                R(0) = gm_u32(DINFO_C_MGAMEFLAG);
                R(0) = R(0) & 0x4u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    return;
                }
            }
        }
        R(12) = gm_u32(R(30) + OI_STATE);
        R(3) = R(30) + OI_STATE;
        R(4) = R(31) + 336;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80916BC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0;
    BL(0x80916BD4u, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(30) + 618, (uint8_t)R(0));
        R(3) = 0x80430000u;
        R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
        if (CMPS(R(0), 1) == 0) {
            R(3) = 0x80430000u;
            R(0) = 1;
            R(3) = gm_u32(R(3) - 24616);
            gm_set_u8(R(3) + 28, (uint8_t)R(0));
        }
        R(12) = gm_u32(R(30) + OI_STATE);
        R(3) = R(30) + OI_STATE;
        R(4) = R(31) + 400;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80916C1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80916C40: dOtasukeInfo_c::finalizeState_Select (its StateID's, sinit) */
static void oi_finalizeState_Select(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 23864);
    hle_HideSelectCursor(ctx, base); return;
}

/* 0x80916C50: dOtasukeInfo_c::initializeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void oi_initializeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x80916C50u);
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 120;
    BL(0x80916C78u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = R(31) + OI_LAYOUT;
    BL(0x80916C80u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(0) = gm_u8(R(31) + 618);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + OI_LAYOUT;
        R(4) = 3;
        R(5) = 0;
        BL(0x80916C9Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(31) + OI_LAYOUT;
        R(4) = 10;
        R(5) = 0;
        BL(0x80916CACu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(3) = R(31) + OI_LAYOUT;
        R(4) = 9;
        R(5) = 0;
        BL(0x80916CC0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(31) + OI_LAYOUT;
        R(4) = 4;
        R(5) = 0;
        BL(0x80916CD0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
}

/* 0x80916CF0: dOtasukeInfo_c::executeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void oi_executeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x80916CF0u);
    NV_R(31, R(3));
    R(3) = R(3) + OI_LAYOUT;
    BL(0x80916D0Cu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + OI_STATE);
        R(3) = R(31) + OI_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = OI_SID_SELECT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80916D30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80916D50: dOtasukeInfo_c::finalizeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void oi_finalizeState_ButtonChangeAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80916D60: dOtasukeInfo_c::initializeState_HitAnimeEndWait (its StateID's, sinit) */
static void oi_initializeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x80916D60u);
    R(0) = gm_u8(R(3) + 618);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 7;
        R(5) = 0;
        R(3) = R(3) + 112;
        BL(0x80916D88u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(4) = 8;
        R(5) = 0;
        R(3) = R(3) + 112;
        BL(0x80916D9Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(3) = 0x80430000u;
    R(4) = 121;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x80916DB0u, hle_startSystemSe__11SndAudioMgrFUiUl);
}

/* 0x80916DC0: dOtasukeInfo_c::executeState_HitAnimeEndWait (its StateID's, sinit) */
static void oi_executeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x80916DC0u);
    R(4) = -1;
    NV_R(30, R(3));
    R(3) = R(3) + OI_LAYOUT;
    BL(0x80916DE4u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(0) = gm_u8(R(30) + 618);
    NV_R(31, 0);
    gm_set_u8(R(30) + 620, (uint8_t)R(31));
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
        if (CMPS(R(0), 1) == 0) {
            R(3) = R(30);
            BL(0x80916E18u, hle_fn_2_1A8FC0);
            return;
        }
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            BL(0x80916E2Cu, hle_fn_2_1A9030);
            return;
        }
        if (CMPS(R(0), 4) != 0) {
            return;
        }
        BL(0x80916E3Cu, hle_fn_801018C0);
        gm_set_u8(R(30) + 621, (uint8_t)R(31));
        R(3) = R(30) + OI_STATE;
        R(12) = gm_u32(R(30) + OI_STATE);
        R(4) = OI_SID_OTEHONCOURSEOUTWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80916E5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    if (CMPS(R(0), 1) == 0) {
        R(3) = 0x80430000u;
        R(0) = 1;
        R(3) = gm_u32(R(3) - 24616);
        gm_set_u8(R(3) + 28, (uint8_t)R(0));
    }
    R(12) = gm_u32(R(30) + OI_STATE);
    R(3) = R(30) + OI_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = OI_SID_CLOUSEANIMEENDWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80916E9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80916EC0: dOtasukeInfo_c::finalizeState_HitAnimeEndWait (its StateID's, sinit) */
static void oi_finalizeState_HitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80916ED0: dOtasukeInfo_c::initializeState_ClouseAnimeEndWait (its StateID's, sinit) */
static void oi_initializeState_ClouseAnimeEndWait(GM_CTX) {
    I2_FN(0x80916ED0u);
    NV_R(31, R(3));
    R(3) = R(3) + OI_LAYOUT;
    BL(0x80916EECu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + OI_LAYOUT;
    R(4) = 11;
    R(5) = 0;
    BL(0x80916EFCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = 0x80430000u;
    R(4) = 122;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x80916F10u, hle_startSystemSe__11SndAudioMgrFUiUl);
}

/* 0x80916F30: dOtasukeInfo_c::executeState_ClouseAnimeEndWait (its StateID's, sinit) */
static void oi_executeState_ClouseAnimeEndWait(GM_CTX) {
    I2_FN(0x80916F30u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + OI_LAYOUT;
    BL(0x80916F50u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 617, (uint8_t)R(0));
        R(5) = gm_u32(R(31) + 580);
        R(3) = R(31) + OI_STATE;
        R(0) = gm_u8(R(5) + 187);
        R(4) = OI_SID_INITIAL;
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(5) + 187, (uint8_t)R(0));
        R(12) = gm_u32(R(31) + OI_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80916F8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0x80430000u;
        R(4) = 0;
        R(3) = gm_u32(R(3) - 23864);
        BL(0x80916F9Cu, hle_HideSelectCursor);
        R(0) = gm_u8(R(31) + 620);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x80916FB0u, hle_fn_2_1A8F00);
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23768);
            BL(0x80916FBCu, hle_fn_80159D20);
        }
        R(3) = 0x80430000u;
        R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
        if (CMPS(R(0), 4) == 0) {
            BL(0x80916FD0u, hle_fn_2_1A9840);
        }
    }
}

/* 0x80916FF0: 0x8042A0E0's flag cleared (by use) */
static void oi_clearFlag(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 0;
    gm_set_u8(D_80429FE0, (uint8_t)R(0));
}

/* 0x80917000: dOtasukeInfo_c::finalizeState_ClouseAnimeEndWait (its StateID's, sinit) */
static void oi_finalizeState_ClouseAnimeEndWait(GM_CTX) {
    I2_FN(0x80917000u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x80917030u, hle_fn_8019CC70);
    }
    R(0) = 0;
    gm_set_u8(R(31) + 621, (uint8_t)R(0));
}

/* 0x80917050: dOtasukeInfo_c::initializeState_OtehonCourseOutWait (its StateID's, sinit) */
static void oi_initializeState_OtehonCourseOutWait(GM_CTX) {
    return;
}

/* 0x80917060: dOtasukeInfo_c::executeState_OtehonCourseOutWait (its StateID's, sinit) */
static void oi_executeState_OtehonCourseOutWait(GM_CTX) {
    return;
}

/* 0x80917070: dOtasukeInfo_c::finalizeState_OtehonCourseOutWait (its StateID's, sinit) */
static void oi_finalizeState_OtehonCourseOutWait(GM_CTX) {
    return;
}

/* 0x80917080: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098ACF0 + 0x5C) */
static void oi_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80917090: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098ACF0 + 0x64) */
static void oi_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809170A0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void oi_stateFct_build(GM_CTX) {
    I2_FN(0x809170A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x809170D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80917100: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void oi_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80917110: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void oi_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80917130: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void oi_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80917150: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void oi_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80917170: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098ACF0 + 0x6C) */
static void oi_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80917180: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098ACF0 + 0x70) */
static void oi_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80917190: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098ACF0 + 0x74) */
static void oi_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809171A0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098ACF0 + 0x78) */
static void oi_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809171B0: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098ACF0 + 0x7C) */
static void oi_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80917250: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void oi_sinit(GM_CTX) {
    I2_FN(0x80917250u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    NV_R(29, OI_PROFILE);
    R(3) = R(29) + 920;
    NV_R(27, gm_u32(R(29) + 920));
    R(6) = R(29) + 932;
    R(5) = R(29) + 944;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, OI_BSS_12F8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1208;
    R(10) = gm_u32(R(29) + 932);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 944);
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
    BL(0x809172D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, OI_DATA_B0C8);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x80910000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(31) + 30848;
    R(10) = gm_u32(sp + 272);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x8091733Cu, __register_global_object_8076D820);
    R(3) = R(29) + 956;
    R(6) = R(29) + 968;
    R(5) = R(29) + 980;
    NV_R(27, gm_u32(R(29) + 956));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1240;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 968);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 980);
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
    BL(0x8091739Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 30848;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x809173F8u, __register_global_object_8076D820);
    R(3) = R(29) + 992;
    R(6) = R(29) + 1004;
    R(5) = R(29) + 1016;
    NV_R(27, gm_u32(R(29) + 992));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1284;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1004);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1016);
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
    BL(0x80917458u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 30848;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x809174B4u, __register_global_object_8076D820);
    R(3) = R(29) + 1028;
    R(6) = R(29) + 1040;
    R(5) = R(29) + 1052;
    NV_R(27, gm_u32(R(29) + 1028));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1340;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1040);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1052);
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
    BL(0x80917514u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 30848;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x80917570u, __register_global_object_8076D820);
    R(3) = R(29) + 1064;
    R(6) = R(29) + 1076;
    R(5) = R(29) + 1088;
    NV_R(27, gm_u32(R(29) + 1064));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1372;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1076);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1088);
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
    BL(0x809175D0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 30848;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x8091762Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1100;
    R(6) = R(29) + 1112;
    R(5) = R(29) + 1124;
    NV_R(27, gm_u32(R(29) + 1100));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1424;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1112);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1124);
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
    BL(0x8091768Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 30848;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x809176E8u, __register_global_object_8076D820);
    R(3) = R(29) + 1136;
    R(6) = R(29) + 1148;
    R(5) = R(29) + 1160;
    NV_R(27, gm_u32(R(29) + 1136));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1464;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1148);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1160);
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
    BL(0x80917748u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 30848;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x809177A4u, __register_global_object_8076D820);
    R(3) = R(29) + 1172;
    R(6) = R(29) + 1184;
    R(5) = R(29) + 1196;
    NV_R(27, gm_u32(R(29) + 1172));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1508;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 1184);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1196);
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
    BL(0x80917804u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 30848;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 448;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 464, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80917860u, __register_global_object_8076D820);
    R(11) = sp + 320;
}

/* 0x80917970: the profile's build (GAME_SETUP): new dScGameSetup_c */
static void gs_build(GM_CTX) {
    I2_FN(0x80917970u);
    R(3) = 528;
    BL(0x80917984u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80917990u, hle_fn_2_1AA880);
    }
}

/* 0x809179A0: _Z17GameSetupDrawFuncv (the symbol's name) */
static void gs_GameSetupDrawFuncv(GM_CTX) {
    I2_FN(0x809179A0u);
    BL(0x809179B4u, hle_SetupLYTDrawing__Fv);
    BL(0x809179B8u, hle_fn_800067B0);
    BL(0x809179BCu, GXDrawDone_801C4EA0);
    BL(0x809179C0u, hle_RemoveAllFromScnRoot__Fv);
    BL(0x809179C4u, hle_Reset3DState__Fv);
    R(3) = 1;
    BL(0x809179CCu, hle_SetCurrentCameraID__Fi);
    BL(0x809179D0u, hle_DoSpecialDrawing1__Fv);
    R(3) = 1;
    BL(0x809179D8u, hle_LinkScene__Fi);
    R(3) = 1;
    BL(0x809179E0u, hle_SceneCalcWorld__Fi);
    R(3) = 1;
    BL(0x809179E8u, hle_SceneCameraStuff__Fi);
    BL(0x809179ECu, hle_CalcMaterial__Fv);
    BL(0x809179F0u, hle_DrawOpa__Fv);
    BL(0x809179F4u, hle_DrawXlu__Fv);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24708);
    R(0) = gm_u8(R(3) + 2812);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, 0);
        for (;;) {
            R(4) = R(31) + 11;
            R(3) = 0;
            BL(0x80917A18u, hle_RenderEffects__Fii);
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 4) >= 0) break;
            GM_LOOP();
        }
        NV_R(31, 0);
        for (;;) {
            R(4) = R(31) + 7;
            R(3) = 0;
            BL(0x80917A34u, hle_RenderEffects__Fii);
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = 0;
    R(4) = 2;
    BL(0x80917A4Cu, hle_RenderEffects__Fii);
    BL(0x80917A50u, hle_fn_800067C0);
    BL(0x80917A54u, hle_ClearLayoutDrawList__Fv);
    R(3) = 1;
    BL(0x80917A5Cu, hle_UnlinkScene__Fi);
    R(3) = 0;
    BL(0x80917A64u, hle_SetCurrentCameraID__Fi);
}

/* 0x80917A80: whether the resident resources are in (fn_8008F620) and its layouts' profiles ready (by use) */
static void gs_resReady(GM_CTX) {
    I2_FN(0x80917A80u);
    R(3) = 698;
    BL(0x80917A94u, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 700;
    BL(0x80917AACu, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 694;
    BL(0x80917AC4u, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 697;
    BL(0x80917ADCu, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 721;
    BL(0x80917AF4u, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 724;
    BL(0x80917B0Cu, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 725;
    BL(0x80917B24u, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 718;
    BL(0x80917B3Cu, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 735;
    BL(0x80917B54u, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 736;
    BL(0x80917B6Cu, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 737;
    BL(0x80917B84u, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 738;
    BL(0x80917B9Cu, hle_fn_8008F620);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80917BC0: the scene's sounds loaded (dAudio::loadSceneSnd) (by use) */
static void gs_loadSound(GM_CTX) {
    I2_FN(0x80917BC0u);
    BL(0x80917BD0u, hle_loadSceneSnd__6dAudioFv);
    R(3) = 1;
}

/* 0x80917BF0: the scene's archives queued (QueueArcLoad) (by use) */
static void gs_queueArcs(GM_CTX) {
    I2_FN(0x80917BF0u);
    R(3) = 0x80430000u;
    R(5) = GS_DATA_B11C;
    R(4) = GS_DATA_B120;
    R(3) = gm_u32(R(3) - 24520);
    R(6) = 0;
    R(5) = gm_u32(R(5) + 0);
    BL(0x80917C20u, hle_QueueArcLoad);
    R(3) = 1;
}

/* 0x80917C40: whether its archives and sounds are in (EnsureAllArcsAreLoaded, dAudio::isLoadedSceneSnd) (by use) */
static void gs_arcsLoaded(GM_CTX) {
    I2_FN(0x80917C40u);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(3) = R(3) + 4;
    BL(0x80917C5Cu, hle_EnsureAllArcsAreLoaded);
    if (CMPS(R(3), 0) == 0) {
        BL(0x80917C68u, hle_isLoadedSceneSnd__6dAudioFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80917C90: the scene's children created (fBase_c::createChild) (by use) */
static void gs_createChildren(GM_CTX) {
    I2_FN(0x80917C90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(29, R(3));
    R(3) = 694;
    R(4) = R(29);
    R(5) = 0;
    R(6) = 0;
    BL(0x80917CBCu, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(29) + 184, R(3));
    NV_R(30, R(3));
    NV_R(31, 0);
    for (;;) {
        R(4) = R(29);
        R(5) = R(31);
        R(3) = 735;
        R(6) = 0;
        BL(0x80917CDCu, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(30) + 116, R(3));
        R(4) = R(29);
        R(5) = R(31);
        R(3) = 736;
        R(6) = 0;
        BL(0x80917CF4u, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(30) + 132, R(3));
        R(4) = R(29);
        R(5) = R(31);
        R(3) = 737;
        R(6) = 0;
        BL(0x80917D0Cu, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(30) + 148, R(3));
        R(4) = R(29);
        R(5) = R(31);
        R(3) = 738;
        R(6) = 0;
        BL(0x80917D24u, hle__Z20CreateParentedObjectsPvic);
        NV_R(31, R(31) + 1);
        gm_set_u32(R(30) + 164, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(4) = R(29);
    R(3) = 700;
    R(5) = 0;
    R(6) = 0;
    BL(0x80917D4Cu, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(29) + 208, R(3));
    R(4) = R(29);
    R(3) = 697;
    R(5) = 0;
    R(6) = 0;
    BL(0x80917D64u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(29) + 212, R(3));
    R(4) = R(29);
    R(3) = 721;
    R(5) = 0;
    R(6) = 0;
    BL(0x80917D7Cu, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(29) + 216, R(3));
    R(4) = R(29);
    R(5) = gm_u32(R(29) + FB_PARAM);
    R(3) = 725;
    R(6) = 0;
    BL(0x80917D94u, hle__Z20CreateParentedObjectsPvic);
    NV_R(28, R(3));
    gm_set_u32(R(29) + 232, R(3));
    NV_R(31, R(29));
    NV_R(27, 0);
    NV_R(30, R(28));
    for (;;) {
        R(4) = R(29);
        R(5) = R(27);
        R(3) = 724;
        R(6) = 0;
        BL(0x80917DBCu, hle__Z20CreateParentedObjectsPvic);
        NV_R(27, R(27) + 1);
        gm_set_u32(R(31) + 220, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(27), 3);
        NV_R(31, R(31) + 4);
        gm_set_u32(R(30) + 588, R(3));
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(4) = R(29);
    R(3) = 718;
    R(5) = 0;
    R(6) = 0;
    BL(0x80917DECu, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(29) + 236, R(3));
    R(11) = sp + 32;
    gm_set_u32(R(28) + 600, R(3));
    R(3) = 1;
}

/* 0x80917E10: whether the scene's children (+ 184 .. + 236) have their layouts loaded (by use) */
static void gs_childrenLoaded(GM_CTX) {
    R(4) = gm_u32(R(3) + 184);
    R(5) = gm_u32(R(3) + 208);
    R(0) = gm_u8(R(4) + 1660);
    R(4) = gm_u32(R(3) + 212);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(6) = gm_u32(R(3) + 216);
    R(7) = gm_u32(R(3) + 220);
    R(8) = gm_u32(R(3) + 224);
    R(9) = gm_u32(R(3) + 228);
    R(10) = gm_u32(R(3) + 232);
    R(11) = gm_u32(R(3) + 236);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(5) + 616);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(4) + 632);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(R(6) + 636);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = gm_u8(R(7) + 3656);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = gm_u8(R(8) + 3656);
                        if (CMPS(R(0), 0) != 0) {
                            R(0) = gm_u8(R(9) + 3656);
                            if (CMPS(R(0), 0) != 0) {
                                R(0) = gm_u8(R(10) + 728);
                                if (CMPS(R(0), 0) != 0) {
                                    R(0) = gm_u8(R(11) + 544);
                                    if (CMPS(R(0), 0) != 0) {
                                        R(0) = 0;
                                        gm_set_u32(R(3) + 248, R(0));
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
    R(3) = 0;
}

/* 0x80917EC0: probably the character select (profile 698, fBase_c::createChildren with + 248's parameters) created (by use) */
static void gs_createSelect(GM_CTX) {
    I2_FN(0x80917EC0u);
    R(6) = 0;
    R(7) = 0;
    NV_R(30, R(3));
    R(4) = R(30);
    NV_R(31, gm_u32(R(3) + 248));
    R(3) = 698;
    R(5) = R(31);
    BL(0x80917EF4u, hle__Z17CreateChildObjectsPviii);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(5) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(4) = R(30) + R(5);
    gm_set_u32(R(4) + 192, R(3));
    R(0) = gm_u32(R(30) + 184);
    R(4) = R(0) + R(5);
    gm_set_u32(R(4) + 1612, R(3));
    R(3) = gm_u32(R(30) + 248);
    R(0) = R(3) + 1;
    gm_set_u32(R(30) + 248, R(0));
    if (CMPS(R(0), 4) < 0) {
        R(3) = 0;
        return;
    }
    R(0) = 0;
    gm_set_u32(R(30) + 248, R(0));
    R(3) = 1;
}

/* 0x80917F60: the scene's children created (fBase_c::createChild) (by use) */
static void gs_createChildren2(GM_CTX) {
    I2_FN(0x80917F60u);
    R(5) = 0;
    R(6) = 0;
    NV_R(31, R(3));
    R(3) = 719;
    R(4) = R(31);
    BL(0x80917F88u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 188, R(3));
    R(3) = 1;
}

/* 0x80917FB0: whether its children are all created (fBase_c::hasUninitialisedProcesses) (by use) */
static void gs_childrenReady(GM_CTX) {
    I2_FN(0x80917FB0u);
    BL(0x80917FC0u, hle_hasUninitialisedProcesses__7fBase_cFv);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80917FE0: whether the scene's sounds are in (dAudio::isLoadedSceneSnd) (by use) */
static void gs_soundLoaded(GM_CTX) {
    I2_FN(0x80917FE0u);
    BL(0x80917FF0u, hle_isLoadedSceneSnd__6dAudioFv);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80918010: the scene's draw put in the draw hook (0x8042A058) (by use) */
static void gs_setDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = gm_u32(DGRAPH_C_MS_INSTANCE);
    R(5) = FN_GS_GAMESETUPDRAWFUNCV;
    R(3) = 1;
    gm_set_u32(R(4) + 0, R(5));
}

/* 0x80918030: dScGameSetup_c::dScGameSetup_c (by use: the build's constructor, the vtable 0x8098B1D0) */
static void gs_ctor(GM_CTX) {
    I2_FN(0x80918030u);
    NV_R(31, GS_RO_DDB8);
    NV_R(30, R(3));
    BL(0x80918054u, hle___ct__8dScene_cFv);
    R(3) = GS_VTABLE;
    R(10) = GS_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = GS_STATE_FCT_VT;
    R(7) = GS_STATE_VT;
    R(0) = 0;
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(5) = R(30) + 124;
    R(4) = R(30) + 120;
    R(3) = R(30) + GS_STATE_MGR;
    gm_set_u32(R(30) + GS_STATE, R(10));
    R(6) = GS_SID_FADEINENDWAIT;
    gm_set_u32(R(30) + 120, R(9));
    gm_set_u32(R(30) + 124, R(8));
    gm_set_u32(R(30) + 128, R(7));
    gm_set_u32(R(30) + 132, R(30));
    gm_set_u32(R(30) + 136, R(0));
    BL(0x809180B4u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = GS_VTABLE2;
    gm_set_u32(R(30) + GS_STATE, R(3));
    R(3) = R(30) + 176;
    R(4) = GS_DATA_B130;
    R(5) = 11;
    BL(0x809180D4u, hle_setup__13FunctionChainFPPFPv_bUs);
    R(3) = R(30) + 268;
    BL(0x809180DCu, hle___ct__Q23EGG12ProjectOrthoFv);
    LFS(2, R(31) + 16);
    LFS(1, R(31) + 20);
    R(4) = D_80350078;
    LFS(0, R(31) + 24);
    R(3) = R(30) + 500;
    gm_set_u32(R(30) + 364, R(4));
    STFS(R(30) + 464, 2);
    STFS(R(30) + 468, 1);
    STFS(R(30) + 472, 2);
    STFS(R(30) + 476, 2);
    STFS(R(30) + 480, 2);
    STFS(R(30) + 484, 2);
    STFS(R(30) + 488, 2);
    STFS(R(30) + 492, 0);
    STFS(R(30) + 496, 2);
    BL(0x80918120u, hle_fn_802BFF30);
    LFS(1, R(31) + 28);
    R(0) = R(30) + 176;
    LFS(0, R(31) + 32);
    R(4) = 0x809A0000u;
    STFS(R(30) + 340, 1);
    R(3) = R(30);
    STFS(R(30) + 344, 0);
    gm_set_u32(R(30) + 112, R(0));
    gm_set_u32(GS_BSS_14F8, R(30));
}

/* 0x80918160: sFState_c<dScGameSetup_c>'s destructor (this, flags; vtable 0x8098B298) (by use) */
static void gs_state_dtor(GM_CTX) {
    I2_FN(0x80918160u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80918188u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x809181A0: sFStateFct_c<dScGameSetup_c>'s destructor (this, flags; vtable 0x8098B280) (by use) */
static void gs_stateFct_dtor(GM_CTX) {
    I2_FN(0x809181A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x809181C8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x809181E0: dStateMgr_c<dScGameSetup_c>'s destructor (this, flags; vtable 0x8098B250) (by use) */
static void gs_stateMgr_dtor(GM_CTX) {
    I2_FN(0x809181E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80918214u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80918224u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80918240: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void gs_sw_dtor(GM_CTX) {
    I2_FN(0x80918240u);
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
            BL(0x80918278u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80918288u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x809182B0: dScGameSetup_c::dtor (vtable 0x8098B1D0 + 0x48) */
static void gs_dtor(GM_CTX) {
    I2_FN(0x809182B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(4) = a_ + 0x74u; ctx->xer_ca = R(4) < a_; }
    CR0(ctx, R(4));
    R(3) = 0x809A0000u;
    R(0) = 0;
    gm_set_u32(GS_BSS_14F8, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(4); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x809182FCu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x80918308u, hle___dt__8dScene_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80918318u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80918340: dScGameSetup_c::create (vtable 0x8098B1D0 + 0x8) */
static void gs_create(GM_CTX) {
    I2_FN(0x80918340u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = 0;
    BL(0x8091835Cu, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(0) = 255;
    gm_set_u32(sp + 8, R(0));
    R(3) = sp + 8;
    BL(0x8091836Cu, hle_fn_800E4850);
    R(3) = 0;
    BL(0x80918374u, hle_fn_8016F430);
    BL(0x80918378u, hle_initGame__8dGameComFv);
    R(3) = R(31);
    BL(0x80918380u, hle__Z20GameSetup__LoadScenePv);
    R(3) = 0x80430000u;
    R(0) = 0;
    R(4) = gm_u32(SAVE_MNG_P);
    R(3) = 1;
    R(4) = gm_u8(R(4) + 38);
    R(4) = (int8_t)R(4);
    gm_set_u32(R(31) + 260, R(4));
    gm_set_u32(R(31) + 248, R(0));
    BL(0x809183A4u, VIEnableDimming_801BE2F0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809183C0: dScGameSetup_c::preExecute (vtable 0x8098B1D0 + 0x24) */
static void gs_preExecute(GM_CTX) {
    I2_FN(0x809183C0u);
    BL(0x809183D0u, hle_beforeExecute__8dScene_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x809183E4u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80918400: dScGameSetup_c::execute (vtable 0x8098B1D0 + 0x20) */
static void gs_execute(GM_CTX) {
    I2_FN(0x80918400u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80918418u, hle_fn_2_1ABE30);
    R(3) = R(31);
    BL(0x80918420u, hle_fn_2_1AAE20);
    R(12) = gm_u32(R(31) + GS_STATE);
    R(3) = R(31) + GS_STATE;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80918434u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80918450: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B1D0 + 0x60) */
static void gs_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80918460: probably the players' models placed from the file select's panes (+ 232's + 632) (by use) */
static void gs_placeModels(GM_CTX) {
    GM_FN(0x80918460u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(0) = 3;
    R(6) = R(3);
    R(5) = gm_u32(R(3) + 232);
    R(7) = 0;
    LFS(2, F_0);
    R(5) = gm_u32(R(5) + 632);
    LFS(1, R(5) + 68);
    LFS(0, R(5) + 72);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    ctx->ctr = R(0);
    for (;;) {
        R(4) = gm_u32(R(6) + 220);
        R(0) = gm_u8(R(4) + 3657);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(3) + 232);
            R(5) = gm_u32(R(4) + 3548);
            R(4) = R(0) + R(7);
            STFS(sp + 32, 2);
            R(4) = gm_u32(R(4) + 620);
            LFS(3, R(4) + 160);
            LFS(4, R(4) + 144);
            STFS(R(5) + 44, 4);
            STFS(R(5) + 48, 3);
            STFS(R(5) + 52, 2);
            LFS(0, R(4) + 152);
            LFS(1, R(4) + 132);
            STFS(R(5) + 68, 1);
            STFS(sp + 16, 4);
            STFS(sp + 20, 3);
            STFS(sp + 24, 4);
            STFS(sp + 28, 3);
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            STFS(R(5) + 72, 0);
        }
        R(6) = R(6) + 4;
        R(7) = R(7) + 4;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x80918510: probably a new game's state: the save's world flags (+ 2784 .. of 0x8042A07C's) cleared, the players reset (fn_800CE6A0) (by use) */
static void gs_resetGame(GM_CTX) {
    I2_FN(0x80918510u);
    R(3) = 0x80430000u;
    R(0) = 0;
    NV_R(31, 1);
    NV_R(28, 0);
    NV_R(30, gm_u32(INFO_P));
    R(3) = 0x80430000u;
    gm_set_u8(R(30) + 2784, (uint8_t)R(0));
    gm_set_u8(R(30) + 2785, (uint8_t)R(0));
    gm_set_u8(R(30) + 2786, (uint8_t)R(0));
    gm_set_u8(R(30) + 2787, (uint8_t)R(0));
    gm_set_u8(R(30) + 2788, (uint8_t)R(0));
    gm_set_u8(R(30) + 2789, (uint8_t)R(0));
    gm_set_u8(R(30) + 2790, (uint8_t)R(0));
    gm_set_u8(R(30) + 2791, (uint8_t)R(0));
    gm_set_u8(R(30) + 2792, (uint8_t)R(0));
    gm_set_u8(R(30) + 2793, (uint8_t)R(0));
    gm_set_u8(R(30) + 2794, (uint8_t)R(0));
    R(3) = gm_u32(R(3) - 24512);
    NV_R(29, R(3) + 32);
    for (;;) {
        R(3) = R(29);
        R(4) = R(28);
        BL(0x80918584u, hle_fn_800CE6A0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30) + R(28);
            gm_set_u8(R(3) + 2785, (uint8_t)R(31));
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 8) > 0) break;
        GM_LOOP();
    }
    R(0) = 1;
    gm_set_u8(R(30) + 2784, (uint8_t)R(0));
    gm_set_u8(R(30) + 2794, (uint8_t)R(0));
}

/* 0x809185D0: probably the players who joined (dGameCom::PlayerEnterCheck) set up in the player and remote managers (by use) */
static void gs_setupPlayers(GM_CTX) {
    I2_FN(0x809185D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(4) - 24536);
    NV_R(26, 1);
    R(3) = gm_u32(R(3) - 24708);
    NV_R(29, 0x80370000u);
    NV_R(28, R(4) + 4);
    NV_R(31, 0);
    NV_R(27, R(3) + 4);
    NV_R(30, 1);
    for (;;) {
        R(3) = R(26);
        BL(0x80918614u, hle_PlayerEnterCheck__8dGameComFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u32(R(28) + 4);
            { uint32_t ea_ = R(3) + 92; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80918630u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(29) + 6256;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80918644u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                gm_set_u32(R(27) + 900, R(30));
            } else {
                gm_set_u32(R(27) + 900, R(31));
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

/* 0x80918690: dScGameSetup_c::initializeState_FadeInEndWait (its StateID's, sinit) */
static void gs_initializeState_FadeInEndWait(GM_CTX) {
    return;
}

/* 0x809186A0: dScGameSetup_c::executeState_FadeInEndWait (its StateID's, sinit) */
static void gs_executeState_FadeInEndWait(GM_CTX) {
    I2_FN(0x809186A0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(FADER_P);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x809186CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + GS_STATE);
        R(3) = R(31) + GS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = GS_SID_FILESELECT;
        ctx->ctr = R(12);
        { ctx->lr = 0x809186F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80918710: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B1D0 + 0x68) */
static void gs_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80918720: dScGameSetup_c::finalizeState_FadeInEndWait (its StateID's, sinit) */
static void gs_finalizeState_FadeInEndWait(GM_CTX) {
    return;
}

/* 0x80918730: dScGameSetup_c::initializeState_FileSelect (its StateID's, sinit) */
static void gs_initializeState_FileSelect(GM_CTX) {
    I2_FN(0x80918730u);
    NV_R(31, R(3));
    R(3) = 10;
    BL(0x8091874Cu, hle__Z8WpadShiti);
    R(4) = gm_u32(R(31) + 232);
    R(5) = 1;
    R(0) = 0;
    R(3) = 0x80430000u;
    gm_set_u8(R(4) + 729, (uint8_t)R(5));
    R(4) = 0;
    R(5) = gm_u32(R(31) + 232);
    gm_set_u8(R(5) + 731, (uint8_t)R(0));
    R(3) = gm_u32(R(3) - 23384);
    BL(0x80918774u, hle_fn_8019BA20);
}

/* ---- the addresses the functions below use (names from the symbols; constants by value) */
#define D_809A1588                  0x809A1588u /* (data, by use) */
#define D_809A15C8                  0x809A15C8u /* (data, by use) */
#define D_809A1608                  0x809A1608u /* (data, by use) */

/* 0x80918790: dScGameSetup_c::executeState_FileSelect (its StateID's, sinit) */
static void gs_executeState_FileSelect(GM_CTX) {
    I2_FN(0x80918790u);
    NV_R(31, R(3));
    BL(0x809187B0u, hle_fn_2_1AACB0);
    R(3) = gm_u32(R(31) + 232);
    R(0) = gm_u8(R(3) + 731);
    if (CMPS(R(0), 0) == 0) {
        return;
    } else {
        R(0) = gm_u8(R(3) + 732);
        if (CMPS(R(0), 0) == 0) {
            R(5) = gm_u32(R(3) + 676);
            R(4) = 0;
            R(3) = gm_u32(R(31) + 208);
            R(0) = 1;
            NV_R(29, (uint32_t)(int8_t)R(5));
            gm_set_u32(R(3) + 620, R(4));
            cr_cmp_s(ctx, 0, (int32_t)R(29), 2);
            gm_set_u8(R(31) + 264, R(0));
            if (CR_BIT(ctx, 1)) {
                R(3) = 0x80350000u;
                R(0) = 5;
                { uint32_t ea_ = R(3) + 20112; st32(base, ea_, R(0)); R(3) = ea_; }
                gm_set_u32(R(3) + 4, R(0));
                gm_set_u32(R(3) + 12, R(0));
                gm_set_u32(R(3) + 8, R(0));
                BL(0x8091887Cu, hle_fn_80060EF0);
                R(5) = 0x80430000u;
                R(0) = gm_u32(DINFO_C_MGAMEFLAG);
                R(4) = R(0) | 0x10u;
                gm_set_u32(DINFO_C_MGAMEFLAG, R(4));
                R(3) = gm_u32(R(31) + 232);
                R(0) = gm_u32(R(3) + 676);
                if (CMPS(R(0), 3) != 0) {
                    R(0) = R(4) & 0xFFFFFFDFu;
                    R(0) = R(0) | 0x40u;
                    gm_set_u32(R(5) - 24704, R(0));
                } else {
                    R(0) = R(4) | 0x20u;
                    R(0) = R(0) & 0xFFFFFFBFu;
                    gm_set_u32(R(5) - 24704, R(0));
                }
            } else {
                R(4) = 0x80430000u;
                R(0) = gm_u32(DINFO_C_MGAMEFLAG);
                NV_R(30, gm_u32(SAVE_MNG_P));
                R(0) = R(0) & 0xFFFFFF8Fu;
                gm_set_u32(DINFO_C_MGAMEFLAG, R(0));
                R(3) = gm_u32(R(31) + 232);
                R(0) = gm_u8(R(3) + 733);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(30);
                    R(4) = R(29) & 0xFFu;
                    BL(0x80918850u, hle_fn_800E1940);
                }
                R(3) = R(30);
                R(4) = R(29);
                BL(0x8091885Cu, hle_fn_800E1840);
            }
            R(12) = gm_u32(R(31) + 116);
            R(3) = R(31) + 116;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_809A1588;
            ctx->ctr = R(12);
            { ctx->lr = 0x809188D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        } else {
            R(3) = 0;
            R(4) = 0;
            BL(0x809187D8u, hle_startTitle__17dScRestartCrsin_cFUcb);
            R(12) = gm_u32(R(31) + 116);
            R(3) = R(31) + 116;
            R(12) = gm_u32(R(12) + 24);
            R(4) = GS_SID_NEXTSCENEWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x809187F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
}

/* 0x809188F0: dScGameSetup_c::finalizeState_FileSelect (its StateID's, sinit) */
static void gs_finalizeState_FileSelect(GM_CTX) {
    R(6) = 0x80350000u;
    R(7) = 0;
    R(4) = R(6) + 20064;
    R(5) = 1;
    R(3) = 3;
    R(0) = 2;
    gm_set_u32(PY_PLAYER_TYPE, R(7));
    gm_set_u32(R(4) + 4, R(5));
    gm_set_u32(R(4) + 8, R(3));
    gm_set_u32(R(4) + 12, R(0));
}

/* 0x80918920: dScGameSetup_c::initializeState_FadeOut (its StateID's, sinit) */
static void gs_initializeState_FadeOut(GM_CTX) {
    I2_FN(0x80918920u);
    R(3) = 0x80430000u;
    R(0) = 0;
    gm_set_u8(D_8042873C, (uint8_t)R(0));
    R(3) = 0;
    BL(0x80918940u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(3) = 30;
    BL(0x80918948u, hle_startFadeOut__8dFader_cFUs);
}

/* 0x80918960: dScGameSetup_c::executeState_FadeOut (its StateID's, sinit) */
static void gs_executeState_FadeOut(GM_CTX) {
    I2_FN(0x80918960u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(FADER_P);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091898Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = cntlzw(R(3));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    } else {
        R(12) = gm_u32(R(31) + 116);
        R(3) = R(31) + 116;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_809A15C8;
        ctx->ctr = R(12);
        { ctx->lr = 0x809189B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
}

/* 0x809189D0: dScGameSetup_c::finalizeState_FadeOut (its StateID's, sinit) */
static void gs_finalizeState_FadeOut(GM_CTX) {
    R(4) = gm_u32(R(3) + 232);
    R(5) = 0;
    R(0) = 5;
    gm_set_u8(R(4) + 731, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 220);
    gm_set_u32(R(4) + 3544, R(0));
    R(4) = gm_u32(R(3) + 224);
    gm_set_u32(R(4) + 3544, R(0));
    R(3) = gm_u32(R(3) + 228);
    gm_set_u32(R(3) + 3544, R(0));
}

/* 0x80918A00: dScGameSetup_c::initializeState_FadeIn (its StateID's, sinit) */
static void gs_initializeState_FadeIn(GM_CTX) {
    I2_FN(0x80918A00u);
    R(3) = 0;
    BL(0x80918A14u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(3) = 30;
    BL(0x80918A1Cu, hle_startFadeIn__8dFader_cFUs);
}

/* 0x80918A30: dScGameSetup_c::executeState_FadeIn (its StateID's, sinit) */
static void gs_executeState_FadeIn(GM_CTX) {
    I2_FN(0x80918A30u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(FADER_P);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80918A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    } else {
        R(0) = gm_u8(R(31) + 264);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + 116);
            R(3) = R(31) + 116;
            R(12) = gm_u32(R(12) + 24);
            R(4) = GS_SID_FILESELECT;
            ctx->ctr = R(12);
            { ctx->lr = 0x80918AB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        } else {
            R(12) = gm_u32(R(31) + 116);
            R(3) = R(31) + 116;
            R(12) = gm_u32(R(12) + 24);
            R(4) = D_809A1608;
            ctx->ctr = R(12);
            { ctx->lr = 0x80918A94u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
}

/* 0x80918AD0: dScGameSetup_c::finalizeState_FadeIn (its StateID's, sinit) */
static void gs_finalizeState_FadeIn(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 1;
    gm_set_u8(D_8042873C, (uint8_t)R(0));
}

/* 0x80918AE0: dScGameSetup_c::initializeState_StartMember (its StateID's, sinit) */
static void gs_initializeState_StartMember(GM_CTX) {
    R(6) = gm_u32(R(3) + 208);
    R(0) = 1;
    R(5) = 0x80430000u;
    R(4) = 1;
    gm_set_u8(R(6) + 617, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 208);
    gm_set_u8(R(3) + 618, (uint8_t)R(0));
    R(3) = gm_u32(SNDSCENEMGR_P);
    hle_fn_8019BA20(ctx, base); return;
}

/* 0x80918B10: dScGameSetup_c::executeState_StartMember (its StateID's, sinit) */
static void gs_executeState_StartMember(GM_CTX) {
    R(4) = gm_u32(R(3) + 208);
    R(6) = GS_BSS_14F8;
    R(0) = gm_u8(R(4) + 619);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u32(R(4) + 624);
    if (CMPS(R(0), 1) == 0) {
        R(4) = 0x80430000u;
        R(0) = 3;
        R(4) = gm_u32(R(4) - 24708);
        R(8) = 0;
        gm_set_u32(R(4) + 900, R(0));
        gm_set_u32(R(4) + 904, R(8));
        gm_set_u32(R(4) + 908, R(8));
        gm_set_u32(R(4) + 912, R(8));
        R(4) = gm_u32(R(3) + 208);
        R(0) = gm_u32(R(4) + 620);
        if (CMPS(R(0), 0) != 0) {
            R(5) = gm_u32(R(3) + 184);
            R(0) = 1;
            R(4) = R(6) + 336;
            gm_set_u8(R(5) + 1662, (uint8_t)R(0));
            R(6) = gm_u32(R(3) + 208);
            R(5) = gm_u32(R(3) + 184);
            R(6) = gm_u32(R(6) + 620);
            R(0) = R(6) + 1;
            gm_set_u32(R(5) + 1732, R(0));
            { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ppc_call_indirect(ctx, base, ctx->ctr); return; }
        }
        R(4) = 0x80430000u;
        R(5) = 0x80430000u;
        R(7) = gm_u32(REMOCON_MNG_P);
        R(4) = R(6) + 464;
        R(0) = 1;
        R(6) = gm_u32(R(7) + 8);
        gm_set_u8(R(6) + 84, (uint8_t)R(8));
        R(6) = gm_u32(R(7) + 12);
        gm_set_u8(R(6) + 84, (uint8_t)R(8));
        R(6) = gm_u32(R(7) + 16);
        gm_set_u8(R(6) + 84, (uint8_t)R(8));
        R(5) = gm_u32(R(5) - 23848);
        gm_set_u8(R(5) + 2957, (uint8_t)R(0));
        { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    if (CMPS(R(0), -1) != 0) return;
    R(0) = 0;
    gm_set_u8(R(3) + 264, (uint8_t)R(0));
    R(4) = R(6) + 144;
    { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80918C00: (empty; no StateID or vtable here refers to it) (by use) */
static void gs_noop_18c00(GM_CTX) {
    return;
}

/* 0x80918C10: dScGameSetup_c::finalizeState_StartMember (its StateID's, sinit) */
static void gs_finalizeState_StartMember(GM_CTX) {
    return;
}

/* 0x80918C20: dScGameSetup_c::initializeState_ConnectionCheck (its StateID's, sinit) */
static void gs_initializeState_ConnectionCheck(GM_CTX) {
    I2_FN(0x80918C20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(28, R(3));
        NV_R(29, PY_PLAYER_TYPE);
        NV_R(31, PY_PLAYER_MODE);
        NV_R(26, PY_CREATE_ITEM);
        NV_R(27, 0);
        NV_R(30, 0);
        for (;;) {
            R(0) = gm_u32(R(29) + 0);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            gm_set_u32(R(31) + R(0), R(30));
            R(3) = gm_u32(R(28) + 192);
            R(3) = gm_u32(R(3) + 296);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 380);
            R(0) = R(0) & 0x100u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 68);
                ctx->ctr = R(12);
                { ctx->lr = 0x80918C9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = gm_u32(R(28) + 192);
            R(3) = gm_u32(R(3) + 296);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 380);
            R(0) = R(0) & 0x200u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 76);
                ctx->ctr = R(12);
                { ctx->lr = 0x80918CC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(0) = gm_u32(R(29) + 0);
            R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = gm_u32(R(26) + R(4));
            R(0) = R(3) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(3) & 0xFFFFFFFEu;
                gm_set_u32(R(26) + R(4), R(0));
            }
            NV_R(27, R(27) + 1);
            NV_R(28, R(28) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
            NV_R(29, R(29) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(3) = 0x80430000u;
    R(4) = 2;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x80918D04u, hle_fn_8019BA20);
    R(11) = sp + 32;
}

/* 0x80918D20: dScGameSetup_c::executeState_ConnectionCheck (its StateID's, sinit) */
static void gs_executeState_ConnectionCheck(GM_CTX) {
    R(4) = gm_u32(R(3) + 184);
    R(6) = GS_BSS_14F8;
    R(0) = gm_u8(R(4) + 1664);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(4) + 1662);
        if (CMPS(R(0), 0) != 0) {
            return;
        } else {
            R(0) = gm_u32(R(4) + 1736);
            if (CMPS(R(0), 0) != 0) {
                { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(4) = R(6) + 272;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                ppc_call_indirect(ctx, base, ctx->ctr);
                return;
            } else {
                { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(4) = R(6) + 464;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                ppc_call_indirect(ctx, base, ctx->ctr);
                return;
            }
        }
    } else {
        R(5) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(4) = gm_u32(GAMEKEY_P);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(4) + R(0);
        R(4) = gm_u32(R(4) + 4);
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        } else {
            { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(6) + 400;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            ppc_call_indirect(ctx, base, ctx->ctr);
            return;
        }
    }
}

/* 0x80918DB8: (empty; no StateID or vtable here refers to it) (by use) */
static void gs_noop_18db8(GM_CTX) {
    return;
}

/* 0x80918DC0: dScGameSetup_c::finalizeState_ConnectionCheck (its StateID's, sinit) */
static void gs_finalizeState_ConnectionCheck(GM_CTX) {
    return;
}

/* 0x80918DD0: dScGameSetup_c::initializeState_EasyPairingWait (its StateID's, sinit) */
static void gs_initializeState_EasyPairingWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 184);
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
    R(4) = gm_u32(R(3) + 192);
    gm_set_u8(R(4) + 612, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 196);
    gm_set_u8(R(4) + 612, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 200);
    gm_set_u8(R(4) + 612, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 204);
    gm_set_u8(R(4) + 612, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 212);
    gm_set_u8(R(3) + 633, (uint8_t)R(0));
}

/* 0x80918E50: dScGameSetup_c::executeState_EasyPairingWait (its StateID's, sinit) */
static void gs_executeState_EasyPairingWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 212);
    R(0) = gm_u8(R(4) + 633);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + GS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = GS_SID_CONNECTIONCHECK;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80918E78: (empty; no StateID or vtable here refers to it) (by use) */
static void gs_noop_18e78(GM_CTX) {
    return;
}

/* 0x80918E80: dScGameSetup_c::finalizeState_EasyPairingWait (its StateID's, sinit) */
static void gs_finalizeState_EasyPairingWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 184);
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
    R(4) = gm_u32(R(3) + 192);
    gm_set_u8(R(4) + 612, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 196);
    gm_set_u8(R(4) + 612, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 200);
    gm_set_u8(R(4) + 612, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 204);
    gm_set_u8(R(3) + 612, (uint8_t)R(0));
}

/* 0x80918EF0: dScGameSetup_c::initializeState_LowBatteryCheck (its StateID's, sinit) */
static void gs_initializeState_LowBatteryCheck(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 240, R(0));
}

/* 0x80918F00: dScGameSetup_c::executeState_LowBatteryCheck (its StateID's, sinit) */
static void gs_executeState_LowBatteryCheck(GM_CTX) {
    R(4) = gm_u32(R(3) + 240);
    R(6) = GS_BSS_14F8;
    if (CMPS(R(4), 4) < 0) {
        R(0) = R(4) + 1;
        gm_set_u32(R(3) + 240, R(0));
        return;
    }
    R(4) = 0x80430000u;
    R(0) = 0;
    R(5) = gm_u32(WARNINGMANAGER_P);
    R(4) = 0x80430000u;
    gm_set_u8(R(5) + 2957, (uint8_t)R(0));
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(6) + 656;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    R(4) = gm_u32(R(3) + 232);
    R(0) = gm_u8(R(4) + 733);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(6) + 528;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(6) + 592;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80918F8C: (empty; no StateID or vtable here refers to it) (by use) */
static void gs_noop_18f8c(GM_CTX) {
    return;
}

/* 0x80918F90: dScGameSetup_c::finalizeState_LowBatteryCheck (its StateID's, sinit) */
static void gs_finalizeState_LowBatteryCheck(GM_CTX) {
    I2_FN(0x80918F90u);
    R(4) = 0x80430000u;
    R(5) = 0;
    NV_R(31, R(3));
    R(6) = gm_u32(INFO_P);
    R(4) = 0x80430000u;
    gm_set_u8(R(6) + 2813, (uint8_t)R(5));
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(6) + 996, R(5));
        R(3) = 0;
        gm_set_u32(R(6) + 1000, R(5));
        BL(0x80918FD4u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
        R(3) = R(31);
        BL(0x80918FDCu, hle_fn_2_1AAD60);
        R(3) = 11;
        R(4) = 0;
        R(5) = 0;
        BL(0x80918FECu, hle_DoSceneChange__FUsUiUi);
    }
}

/* 0x80919000: dScGameSetup_c::initializeState_NandAccess (its StateID's, sinit) */
static void gs_initializeState_NandAccess(GM_CTX) {
    I2_FN(0x80919000u);
    R(4) = 0x80430000u;
    R(3) = gm_u32(R(3) + 232);
    NV_R(31, gm_u32(SAVE_MNG_P));
    R(0) = gm_u32(R(3) + 676);
    R(3) = R(31);
    R(4) = (int8_t)R(0);
    BL(0x8091902Cu, hle_getTempGame__10dSaveMng_cFSc);
    BL(0x80919030u, hle_fn_800CDED0);
    R(3) = R(31);
    BL(0x80919038u, hle_calcCRC__10dSaveMng_cFv);
    R(3) = R(31);
    BL(0x80919040u, hle_fn_800E11D0);
}

/* 0x80919060: dScGameSetup_c::executeState_NandAccess (its StateID's, sinit) */
static void gs_executeState_NandAccess(GM_CTX) {
    I2_FN(0x80919060u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    BL(0x80919080u, hle_isNandBusy__10dSaveMng_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24648);
        R(4) = gm_u32(R(3) + 120);
        if (CMPS(R(4), 0) != 0) {
            R(3) = 0x80430000u;
            R(0) = 1;
            R(3) = gm_u32(R(3) - 23848);
            gm_set_u8(R(3) + 2959, (uint8_t)R(0));
            gm_set_u32(R(3) + 2896, R(4));
        } else {
            R(12) = gm_u32(R(31) + GS_STATE);
            R(3) = R(31) + GS_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = GS_SID_VOICEENDWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x809190D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x809190F0: dScGameSetup_c::finalizeState_NandAccess (its StateID's, sinit) */
static void gs_finalizeState_NandAccess(GM_CTX) {
    I2_FN(0x809190F0u);
    BL(0x80919100u, hle_GetInstance__Q24dHbm8Manage_cFv);
    R(0) = gm_u32(R(3) + 472);
    R(0) = R(0) & 0xFFFFFFDFu;
    gm_set_u32(R(3) + 472, R(0));
    BL(0x80919110u, hle_GetInstance__Q26dReset8Manage_cFv);
    R(4) = 0;
    BL(0x80919118u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
}

/* 0x80919130: dScGameSetup_c::initializeState_VoiceEndWait (its StateID's, sinit) */
static void gs_initializeState_VoiceEndWait(GM_CTX) {
    return;
}

/* 0x80919140: dScGameSetup_c::executeState_VoiceEndWait (its StateID's, sinit) */
static void gs_executeState_VoiceEndWait(GM_CTX) {
    I2_FN(0x80919140u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 803;
    BL(0x80919164u, hle_CheckIfPlayingSound);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + GS_STATE);
        R(3) = R(31) + GS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = GS_SID_NEXTSCENEWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80919188u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x809191A0: dScGameSetup_c::finalizeState_VoiceEndWait (its StateID's, sinit) */
static void gs_finalizeState_VoiceEndWait(GM_CTX) {
    I2_FN(0x809191A0u);
    R(3) = 0x80430000u;
    R(4) = -1;
    R(3) = gm_u32(R(3) - 24512);
    BL(0x809191C0u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(31, R(3));
    R(3) = 0;
    BL(0x809191CCu, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(0) = gm_u8(R(31) + 2);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 8;
        R(4) = 0;
        R(5) = 0;
        BL(0x809191E8u, hle_DoSceneChange__FUsUiUi);
    } else {
        BL(0x809191F0u, hle_fn_80102A40);
        R(4) = R(3);
        R(3) = 3;
        R(5) = 0;
        BL(0x80919200u, hle_DoSceneChange__FUsUiUi);
    }
}

/* 0x80919220: dScGameSetup_c::initializeState_NextSceneWait (its StateID's, sinit) */
static void gs_initializeState_NextSceneWait(GM_CTX) {
    return;
}

/* 0x80919230: dScGameSetup_c::executeState_NextSceneWait (its StateID's, sinit) */
static void gs_executeState_NextSceneWait(GM_CTX) {
    return;
}

/* 0x80919240: dScGameSetup_c::finalizeState_NextSceneWait (its StateID's, sinit) */
static void gs_finalizeState_NextSceneWait(GM_CTX) {
    return;
}

/* 0x80919250: dScGameSetup_c::draw (vtable 0x8098B1D0 + 0x2C) */
static void gs_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80919260: the draw hook (0x8042A058) cleared (by use) */
static void gs_clearDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 0;
    R(3) = gm_u32(R(3) - 24744);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x80919280: dScGameSetup_c::doDelete (vtable 0x8098B1D0 + 0x14) */
static void gs_doDelete(GM_CTX) {
    I2_FN(0x80919280u);
    R(4) = 1;
    BL(0x80919294u, hle_fn_2_1ABE20);
    R(3) = 698;
    BL(0x8091929Cu, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 700;
    BL(0x809192B4u, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 694;
    BL(0x809192CCu, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 697;
    BL(0x809192E4u, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 721;
    BL(0x809192FCu, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 724;
    BL(0x80919314u, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 725;
    BL(0x8091932Cu, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 718;
    BL(0x80919344u, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 735;
    BL(0x8091935Cu, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 736;
    BL(0x80919374u, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 737;
    BL(0x8091938Cu, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 738;
    BL(0x809193A4u, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(4) = GS_DATA_B11C;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = gm_u32(R(4) + 0);
    R(3) = R(3) + 4;
    BL(0x809193D0u, hle_DVD_FreeFile__FPvPc);
    R(3) = 1;
}

/* 0x809193F0: the scene's light (GetSceneLightInfo; its blight / blmap from the arc) (by use) */
static void gs_loadLight(GM_CTX) {
    I2_FN(0x809193F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(3) = 0x80430000u;
    NV_R(31, GS_PROFILE);
    NV_R(25, R(4));
    NV_R(30, gm_u32(D_8042A038));
    R(3) = R(25);
    NV_R(29, R(31) + 92);
    NV_R(28, R(31) + 116);
    NV_R(27, R(31) + 140);
    BL(0x8091942Cu, hle_GetSceneLightInfo);
    NV_R(26, R(3));
    R(5) = R(29);
    R(4) = R(31) + 160;
    R(3) = R(30) + 4;
    BL(0x80919440u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(26);
    BL(0x8091944Cu, hle_LoadBlight);
    NV_R(29, gm_u32(R(26) + 20));
    R(5) = R(28);
    R(4) = R(31) + 160;
    R(3) = R(30) + 4;
    BL(0x80919460u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(29);
    BL(0x8091946Cu, hle_LoadBlmap);
    R(3) = R(25);
    BL(0x80919474u, hle_VMBASEGetVirtualAddrFromPageInMRAM);
    NV_R(26, R(3));
    R(5) = R(27);
    R(4) = R(31) + 160;
    R(3) = R(30) + 4;
    BL(0x80919488u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(26);
    BL(0x80919494u, hle_fn_2_1AC160);
    R(11) = sp + 48;
}

/* 0x809194B0: the scene's light animation (GetAnmScn, BindAnmScn, AssignAnmScnToLightInfo) (by use) */
static void gs_loadLightAnim(GM_CTX) {
    I2_FN(0x809194B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80430000u;
    NV_R(28, R(4));
    NV_R(30, gm_u32(D_8042A038));
    NV_R(27, R(3));
    NV_R(31, GS_PROFILE);
    R(3) = R(28);
    BL(0x809194E4u, hle_GetSceneLightInfo);
    NV_R(29, R(3));
    R(5) = R(31) + 172;
    R(4) = R(31) + 160;
    R(3) = R(30) + 4;
    BL(0x809194F8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 20, R(3));
    R(4) = R(31) + 192;
    R(3) = sp + 20;
    BL(0x80919508u, hle_GetAnmScn);
    gm_set_u32(sp + 16, R(3));
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 16;
    BL(0x8091951Cu, hle_BindAnmScn);
    R(0) = gm_u32(sp + 16);
    R(4) = 0x80940000u;
    LFS(1, F_0);
    R(3) = R(29);
    gm_set_u32(sp + 8, R(0));
    R(4) = sp + 8;
    R(5) = -1;
    R(6) = 3;
    BL(0x80919540u, hle_AssignAnmScnToLightInfo);
    if (CMPS(R(28), 1) == 0) {
        R(3) = R(27);
        R(4) = R(28);
        BL(0x80919554u, hle_fn_2_1ABC40);
    }
    R(11) = sp + 48;
}

/* 0x80919570: _Z20GameSetup__LoadScenePv (the symbol's name) */
static void gs_GameSetup__LoadScenePv(GM_CTX) {
    I2_FN(0x80919570u);
    R(4) = 0x80430000u;
    R(5) = 8;
    R(6) = 2;
    R(7) = 1;
    R(8) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(D_8042AE10);
    R(4) = 36;
    BL(0x809195A4u, hle_MakeScene);
    R(3) = R(31);
    R(4) = 1;
    BL(0x809195B0u, hle_fn_2_1ABD00);
}

/* 0x809195D0: the 3D scene freed (FreeScene) (by use) */
static void gs_freeScene(GM_CTX) {
    R(3) = R(4);
    hle__Z9FreeScenei(ctx, base); return;
}

/* 0x809195E0: the scene's cameras set up (GetCameraByID, the projections, EGG::LookAtCamera) (by use) */
static void gs_setupCamera(GM_CTX) {
    I2_FN(0x809195E0u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, GS_RO_DDB8);
    NV_R(30, R(3));
    R(3) = 1;
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 24, R(0));
    BL(0x80919628u, hle_GetCameraByID__Fi);
    NV_R(29, 0x80430000u);
    gm_set_u32(sp + 8, R(3));
    R(3) = gm_u32(VIDEO_P);
    { uint32_t ea_ = (R(31) + 40); FU(1) = ld64(base, ea_); }
    R(3) = gm_u32(R(3) + 0);
    LFS(30, R(31) + 16);
    R(0) = ld16(base, (R(3) + 6));
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    BL(0x80919654u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(29) - 23424);
        { uint32_t ea_ = (R(31) + 40); FU(1) = ld64(base, ea_); }
        R(3) = gm_u32(R(3) + 0);
        R(0) = ld16(base, (R(3) + 4));
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(4, F(0) - F(1));
    } else {
        R(3) = gm_u32(R(29) - 23424);
        R(4) = 0x80430000u;
        { uint32_t ea_ = (R(31) + 40); FU(1) = ld64(base, ea_); }
        R(3) = gm_u32(R(3) + 0);
        LFS(2, R(4) - 30896);
        R(0) = ld16(base, (R(3) + 4));
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        FS(1, F(0) * F(2));
        BL(0x809196A8u, __cvt_fp2unsigned_802DCC4C);
        gm_set_u32(sp + 28, R(3));
        { uint32_t ea_ = (R(31) + 40); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(4, F(0) - F(1));
    }
    FU(1) = FU(31);
    R(3) = R(30) + 268;
    FU(2) = FU(30);
    FU(3) = FU(30);
    BL(0x809196CCu, hle_setVolume__Q23EGG12ProjectOrthoFffff);
    R(3) = 0x80430000u;
    LFS(1, R(31) + 16);
    R(4) = gm_u32(VIDEO_P);
    R(3) = R(30) + 500;
    { uint32_t ea_ = (R(31) + 40); FU(4) = ld64(base, ea_); }
    FU(2) = FU(1);
    R(5) = gm_u32(R(4) + 0);
    R(4) = ld16(base, (R(5) + 4));
    R(0) = ld16(base, (R(5) + 6));
    gm_set_u32(sp + 20, R(4));
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 16; FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(3, F(3) - F(4));
    FS(4, F(0) - F(4));
    BL(0x8091970Cu, hle_fn_802BFFF0);
    LFS(2, R(31) + 16);
    R(3) = R(30) + 500;
    LFS(1, R(31) + 36);
    R(4) = sp + 8;
    LFS(0, R(31) + 24);
    STFS(R(30) + 464, 2);
    STFS(R(30) + 468, 2);
    STFS(R(30) + 472, 1);
    STFS(R(30) + 476, 2);
    STFS(R(30) + 480, 2);
    STFS(R(30) + 484, 2);
    STFS(R(30) + 488, 2);
    STFS(R(30) + 492, 0);
    STFS(R(30) + 496, 2);
    BL(0x80919748u, hle_fn_802C0150);
    R(12) = gm_u32(R(30) + 268);
    R(3) = R(30) + 268;
    R(4) = sp + 8;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80919760u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 364);
    R(3) = R(30) + 364;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80919774u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 364;
    R(4) = sp + 8;
    BL(0x80919780u, hle_assignToNW4RCamera__Q23EGG12LookAtCameraFRQ34nw4r3g3d6Camera);
}

/* 0x809197B0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void gs_stateFct_build(GM_CTX) {
    I2_FN(0x809197B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x809197E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80919810: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void gs_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80919820: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void gs_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80919840: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void gs_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80919860: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void gs_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80919880: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B1D0 + 0x5C) */
static void gs_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80919890: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B1D0 + 0x64) */
static void gs_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809198A0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B1D0 + 0x6C) */
static void gs_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809198B0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B1D0 + 0x70) */
static void gs_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809198C0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B1D0 + 0x74) */
static void gs_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809198D0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B1D0 + 0x78) */
static void gs_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809198E0: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B1D0 + 0x7C) */
static void gs_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809198F0: a member's create (its vtable + 8) (by use) */
static void gs_memberCreate(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80919900: a member's create (its vtable + 8) (by use) */
static void gs_memberCreate2(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80919910: a member's create (its vtable + 8) (by use) */
static void gs_memberCreate3(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809199B0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void gs_sinit(GM_CTX) {
    I2_FN(0x809199B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 432;
    NV_R(28, GS_PROFILE);
    R(3) = R(28) + 560;
    NV_R(27, gm_u32(R(28) + 560));
    R(6) = R(28) + 572;
    R(5) = R(28) + 584;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, GS_BSS_14F8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 956;
    R(10) = gm_u32(R(28) + 572);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 584);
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
    BL(0x80919A34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 392));
    NV_R(30, GS_DATA_B65C);
    R(12) = gm_u32(sp + 396);
    NV_R(31, 0x80920000u);
    R(11) = gm_u32(sp + 400);
    R(4) = R(31) - 24048;
    R(10) = gm_u32(sp + 380);
    R(5) = R(29) + 4;
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(29) + 16, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80919A9Cu, __register_global_object_8076D820);
    R(3) = R(28) + 596;
    R(6) = R(28) + 608;
    R(5) = R(28) + 620;
    NV_R(27, gm_u32(R(28) + 596));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 996;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 608);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 620);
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
    BL(0x80919AFCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) - 24048;
    R(11) = gm_u32(sp + 364);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(29) + 80, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80919B58u, __register_global_object_8076D820);
    R(3) = R(28) + 632;
    R(6) = R(28) + 644;
    R(5) = R(28) + 656;
    NV_R(27, gm_u32(R(28) + 632));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1032;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 644);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 656);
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
    BL(0x80919BB8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 24048;
    R(11) = gm_u32(sp + 328);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(29) + 144, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80919C14u, __register_global_object_8076D820);
    R(3) = R(28) + 668;
    R(6) = R(28) + 680;
    R(5) = R(28) + 692;
    NV_R(27, gm_u32(R(28) + 668));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1064;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 680);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 692);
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
    BL(0x80919C74u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 24048;
    R(11) = gm_u32(sp + 292);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(29) + 208, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80919CD0u, __register_global_object_8076D820);
    R(3) = R(28) + 704;
    R(6) = R(28) + 716;
    R(5) = R(28) + 728;
    NV_R(27, gm_u32(R(28) + 704));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1096;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 716);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 728);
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
    BL(0x80919D30u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 24048;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(29) + 272, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80919D8Cu, __register_global_object_8076D820);
    R(3) = R(28) + 740;
    R(6) = R(28) + 752;
    R(5) = R(28) + 764;
    NV_R(27, gm_u32(R(28) + 740));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1136;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 752);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 764);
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
    BL(0x80919DECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 24048;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 320;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(29) + 336, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80919E48u, __register_global_object_8076D820);
    R(3) = R(28) + 776;
    R(6) = R(28) + 788;
    R(5) = R(28) + 800;
    NV_R(27, gm_u32(R(28) + 776));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1176;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 400;
    R(10) = gm_u32(R(28) + 788);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 800);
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
    BL(0x80919EA8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 400;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 24048;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 384;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(29) + 400, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80919F04u, __register_global_object_8076D820);
    R(3) = R(28) + 812;
    R(6) = R(28) + 824;
    R(5) = R(28) + 836;
    NV_R(27, gm_u32(R(28) + 812));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1216;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 464;
    R(10) = gm_u32(R(28) + 824);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 836);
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
    BL(0x80919F64u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 464;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 24048;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 448;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(29) + 464, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80919FC0u, __register_global_object_8076D820);
    R(3) = R(28) + 848;
    R(6) = R(28) + 860;
    R(5) = R(28) + 872;
    NV_R(27, gm_u32(R(28) + 848));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1256;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 528;
    R(10) = gm_u32(R(28) + 860);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 872);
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
    BL(0x8091A020u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 528;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 24048;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 512;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 528, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8091A07Cu, __register_global_object_8076D820);
    R(3) = R(28) + 884;
    R(6) = R(28) + 896;
    R(5) = R(28) + 908;
    NV_R(27, gm_u32(R(28) + 884));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1292;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 592;
    R(10) = gm_u32(R(28) + 896);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 908);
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
    BL(0x8091A0DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 592;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 24048;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 576;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 592, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8091A138u, __register_global_object_8076D820);
    R(3) = R(28) + 920;
    R(6) = R(28) + 932;
    R(5) = R(28) + 944;
    NV_R(27, gm_u32(R(28) + 920));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1332;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 656;
    R(10) = gm_u32(R(28) + 932);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 944);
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
    BL(0x8091A198u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 656;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 24048;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 640;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 656, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8091A1F4u, __register_global_object_8076D820);
    R(11) = sp + 432;
}

/* 0x8091A300: the profile's build (MULTI_PLAY_COURSE_SELECT): new dScMulti_c */
static void mp_build(GM_CTX) {
    I2_FN(0x8091A300u);
    R(3) = 476;
    BL(0x8091A314u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8091A320u, hle_fn_2_1ACEE0);
    }
}

/* 0x8091A330: the scene's draw (set as the draw hook): its layouts, 3D scene and effects (by use) */
static void mp_drawScene(GM_CTX) {
    I2_FN(0x8091A330u);
    BL(0x8091A340u, hle_SetupLYTDrawing__Fv);
    BL(0x8091A344u, hle_fn_800067B0);
    BL(0x8091A348u, GXDrawDone_801C4EA0);
    BL(0x8091A34Cu, hle_RemoveAllFromScnRoot__Fv);
    BL(0x8091A350u, hle_Reset3DState__Fv);
    R(3) = 1;
    BL(0x8091A358u, hle_SetCurrentCameraID__Fi);
    BL(0x8091A35Cu, hle_DoSpecialDrawing1__Fv);
    R(3) = 1;
    BL(0x8091A364u, hle_LinkScene__Fi);
    R(3) = 1;
    BL(0x8091A36Cu, hle_SceneCalcWorld__Fi);
    R(3) = 1;
    BL(0x8091A374u, hle_SceneCameraStuff__Fi);
    BL(0x8091A378u, hle_CalcMaterial__Fv);
    BL(0x8091A37Cu, hle_DrawOpa__Fv);
    BL(0x8091A380u, hle_DrawXlu__Fv);
    BL(0x8091A384u, hle_fn_800067C0);
    BL(0x8091A388u, hle_ClearLayoutDrawList__Fv);
    R(3) = 0;
    R(4) = 3;
    BL(0x8091A394u, hle_RenderEffects__Fii);
    R(3) = 0;
    R(4) = 2;
    BL(0x8091A3A0u, hle_RenderEffects__Fii);
    R(3) = 1;
    BL(0x8091A3A8u, hle_UnlinkScene__Fi);
    R(3) = 0;
    BL(0x8091A3B0u, hle_SetCurrentCameraID__Fi);
}

/* 0x8091A3C0: whether the resident resources are in (fn_8008F620) and its layouts' profiles ready (by use) */
static void mp_resReady(GM_CTX) {
    I2_FN(0x8091A3C0u);
    R(3) = 701;
    BL(0x8091A3D4u, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 739;
    BL(0x8091A3ECu, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 704;
    BL(0x8091A404u, hle_fn_8008F620);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8091A420: the scene's sounds loaded (dAudio::loadSceneSnd) (by use) */
static void mp_loadSound(GM_CTX) {
    I2_FN(0x8091A420u);
    BL(0x8091A430u, hle_loadSceneSnd__6dAudioFv);
    R(3) = 1;
}

/* 0x8091A450: the scene's archives queued (QueueArcLoad) (by use) */
static void mp_queueArcs(GM_CTX) {
    I2_FN(0x8091A450u);
    R(3) = 0x80430000u;
    R(5) = MP_DATA_B6B0;
    R(4) = MP_DATA_B6B8;
    R(3) = gm_u32(R(3) - 24520);
    R(6) = 0;
    R(5) = gm_u32(R(5) + 0);
    BL(0x8091A480u, hle_QueueArcLoad);
    R(3) = 1;
}

/* 0x8091A4A0: whether its archives and sounds are in (EnsureAllArcsAreLoaded, dAudio::isLoadedSceneSnd) (by use) */
static void mp_arcsLoaded(GM_CTX) {
    I2_FN(0x8091A4A0u);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(3) = R(3) + 4;
    BL(0x8091A4BCu, hle_EnsureAllArcsAreLoaded);
    if (CMPS(R(3), 0) == 0) {
        BL(0x8091A4C8u, hle_isLoadedSceneSnd__6dAudioFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x8091A4F0: the scene's children created (fBase_c::createChild) (by use) */
static void mp_createChildren(GM_CTX) {
    I2_FN(0x8091A4F0u);
    R(5) = 0;
    R(6) = 0;
    NV_R(30, R(3));
    R(3) = 701;
    R(4) = R(30);
    BL(0x8091A520u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(30) + 188, R(3));
    NV_R(31, R(3));
    NV_R(29, 0);
    for (;;) {
        R(4) = R(30);
        R(5) = R(29);
        R(3) = 739;
        R(6) = 0;
        BL(0x8091A540u, hle__Z20CreateParentedObjectsPvic);
        NV_R(29, R(29) + 1);
        gm_set_u32(R(31) + 732, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(29), 20);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(4) = R(30);
    R(3) = 704;
    R(5) = 0;
    R(6) = 0;
    BL(0x8091A568u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(30) + 192, R(3));
    R(3) = 1;
}

/* 0x8091A590: whether the course select (+ 188; its + 1292) and the yes / no window (+ 192; + 660) are loaded (by use) */
static void mp_childrenLoaded(GM_CTX) {
    R(4) = gm_u32(R(3) + 188);
    R(3) = gm_u32(R(3) + 192);
    R(0) = gm_u8(R(4) + 1292);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 660);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x8091A5C0: the scene's children created (fBase_c::createChild) (by use) */
static void mp_createChildren2(GM_CTX) {
    I2_FN(0x8091A5C0u);
    R(5) = 0;
    R(6) = 0;
    NV_R(31, R(3));
    R(3) = 719;
    R(4) = R(31);
    BL(0x8091A5E8u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 184, R(3));
    R(3) = 1;
}

/* 0x8091A610: whether its children are all created (fBase_c::hasUninitialisedProcesses) (by use) */
static void mp_childrenReady(GM_CTX) {
    I2_FN(0x8091A610u);
    BL(0x8091A620u, hle_hasUninitialisedProcesses__7fBase_cFv);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8091A640: whether the scene's sounds are in (dAudio::isLoadedSceneSnd) (by use) */
static void mp_soundLoaded(GM_CTX) {
    I2_FN(0x8091A640u);
    BL(0x8091A650u, hle_isLoadedSceneSnd__6dAudioFv);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8091A670: the scene's draw put in the draw hook (0x8042A058) (by use) */
static void mp_setDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = gm_u32(DGRAPH_C_MS_INSTANCE);
    R(5) = FN_MP_DRAWSCENE;
    R(3) = 1;
    gm_set_u32(R(4) + 0, R(5));
}

/* 0x8091A690: dScMulti_c::dScMulti_c (by use: the build's constructor, the vtable 0x8098B760) */
static void mp_ctor(GM_CTX) {
    I2_FN(0x8091A690u);
    NV_R(31, MP_RO_DDF8);
    NV_R(30, R(3));
    BL(0x8091A6B4u, hle___ct__8dScene_cFv);
    R(3) = MP_VTABLE;
    R(10) = MP_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = MP_STATE_FCT_VT;
    R(7) = MP_STATE_VT;
    R(0) = 0;
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(5) = R(30) + 124;
    R(4) = R(30) + 120;
    R(3) = R(30) + MP_STATE_MGR;
    gm_set_u32(R(30) + MP_STATE, R(10));
    R(6) = MP_SID_FADEINENDWAIT;
    gm_set_u32(R(30) + 120, R(9));
    gm_set_u32(R(30) + 124, R(8));
    gm_set_u32(R(30) + 128, R(7));
    gm_set_u32(R(30) + 132, R(30));
    gm_set_u32(R(30) + 136, R(0));
    BL(0x8091A714u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = MP_VTABLE2;
    gm_set_u32(R(30) + MP_STATE, R(3));
    R(3) = R(30) + 176;
    R(4) = MP_DATA_B6C8;
    R(5) = 10;
    BL(0x8091A734u, hle_setup__13FunctionChainFPPFPv_bUs);
    R(3) = R(30) + 216;
    BL(0x8091A73Cu, hle___ct__Q23EGG12ProjectOrthoFv);
    LFS(2, R(31) + 0);
    LFS(1, R(31) + 4);
    R(4) = D_80350078;
    LFS(0, R(31) + 8);
    R(3) = R(30) + 448;
    gm_set_u32(R(30) + 312, R(4));
    STFS(R(30) + 412, 2);
    STFS(R(30) + 416, 1);
    STFS(R(30) + 420, 2);
    STFS(R(30) + 424, 2);
    STFS(R(30) + 428, 2);
    STFS(R(30) + 432, 2);
    STFS(R(30) + 436, 2);
    STFS(R(30) + 440, 0);
    STFS(R(30) + 444, 2);
    BL(0x8091A780u, hle_fn_802BFF30);
    LFS(1, R(31) + 12);
    R(0) = R(30) + 176;
    LFS(0, R(31) + 16);
    R(4) = 0x809A0000u;
    STFS(R(30) + 288, 1);
    R(3) = R(30);
    STFS(R(30) + 292, 0);
    gm_set_u32(R(30) + 112, R(0));
    gm_set_u32(MP_BSS_17B8, R(30));
}

/* 0x8091A7C0: sFState_c<dScMulti_c>'s destructor (this, flags; vtable 0x8098B828) (by use) */
static void mp_state_dtor(GM_CTX) {
    I2_FN(0x8091A7C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8091A7E8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8091A800: sFStateFct_c<dScMulti_c>'s destructor (this, flags; vtable 0x8098B810) (by use) */
static void mp_stateFct_dtor(GM_CTX) {
    I2_FN(0x8091A800u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8091A828u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8091A840: dStateMgr_c<dScMulti_c>'s destructor (this, flags; vtable 0x8098B7E0) (by use) */
static void mp_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8091A840u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8091A874u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8091A884u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8091A8A0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void mp_sw_dtor(GM_CTX) {
    I2_FN(0x8091A8A0u);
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
            BL(0x8091A8D8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8091A8E8u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x8091A910: dScMulti_c::dtor (vtable 0x8098B760 + 0x48) */
static void mp_dtor(GM_CTX) {
    I2_FN(0x8091A910u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(4) = a_ + 0x74u; ctx->xer_ca = R(4) < a_; }
    CR0(ctx, R(4));
    R(3) = 0x809A0000u;
    R(0) = 0;
    gm_set_u32(MP_BSS_17B8, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(4); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8091A95Cu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x8091A968u, hle___dt__8dScene_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8091A978u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8091A9A0: dScMulti_c::create (vtable 0x8098B760 + 0x8) */
static void mp_create(GM_CTX) {
    I2_FN(0x8091A9A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = 0;
    BL(0x8091A9BCu, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(0) = 255;
    gm_set_u32(sp + 8, R(0));
    R(3) = sp + 8;
    BL(0x8091A9CCu, hle_fn_800E4850);
    R(3) = 0;
    BL(0x8091A9D4u, hle_fn_8016F430);
    R(3) = R(31);
    BL(0x8091A9DCu, hle_fn_2_1ADA70);
    R(4) = 0x80430000u;
    R(3) = 1;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x7FFFFFFFu;
    gm_set_u32(DINFO_C_MGAMEFLAG, R(0));
    BL(0x8091A9F4u, VIEnableDimming_801BE2F0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8091AA10: dScMulti_c::preExecute (vtable 0x8098B760 + 0x24) */
static void mp_preExecute(GM_CTX) {
    I2_FN(0x8091AA10u);
    BL(0x8091AA20u, hle_beforeExecute__8dScene_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8091AA34u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8091AA50: dScMulti_c::execute (vtable 0x8098B760 + 0x20) */
static void mp_execute(GM_CTX) {
    I2_FN(0x8091AA50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8091AA68u, hle_fn_2_1ADAE0);
    R(12) = gm_u32(R(31) + MP_STATE);
    R(3) = R(31) + MP_STATE;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091AA7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8091AAA0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B760 + 0x60) */
static void mp_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091AAB0: dScMulti_c::initializeState_FadeInEndWait (its StateID's, sinit) */
static void mp_initializeState_FadeInEndWait(GM_CTX) {
    I2_FN(0x8091AAB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = gm_u32(R(3) + 188);
    R(5) = 0x80430000u;
    NV_R(27, gm_u32(INFO_P));
    NV_R(24, R(3));
    NV_R(29, gm_u32(R(4) + 1280));
    NV_R(26, 0);
    NV_R(31, 0);
    NV_R(30, 0x80430000u);
    for (;;) {
        R(3) = gm_u32(R(24) + 188);
        NV_R(28, R(27) + R(31));
        NV_R(25, 0);
        gm_set_u32(R(3) + 1280, R(26));
        for (;;) {
            R(3) = gm_u32(R(24) + 188);
            R(6) = R(25);
            R(4) = sp + 9;
            R(5) = sp + 8;
            BL(0x8091AB08u, hle_fn_2_2ECA0);
            R(0) = gm_u32(R(30) - 24704);
            R(0) = R(0) & 0x40u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(sp + 9);
                gm_set_u8(R(28) + 1024, (uint8_t)R(0));
                R(0) = gm_u8(sp + 8);
                gm_set_u8(R(28) + 1025, (uint8_t)R(0));
            } else {
                R(0) = gm_u8(sp + 9);
                gm_set_u8(R(28) + 1904, (uint8_t)R(0));
                R(0) = gm_u8(sp + 8);
                gm_set_u8(R(28) + 1905, (uint8_t)R(0));
            }
            NV_R(25, R(25) + 1);
            NV_R(28, R(28) + 8);
            if (CMPS(R(25), 10) >= 0) break;
            GM_LOOP();
        }
        NV_R(26, R(26) + 1);
        NV_R(31, R(31) + 80);
        if (CMPS(R(26), 9) > 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(24) + 188);
    R(11) = sp + 48;
    gm_set_u32(R(3) + 1280, R(29));
}

/* 0x8091AB80: dScMulti_c::executeState_FadeInEndWait (its StateID's, sinit) */
static void mp_executeState_FadeInEndWait(GM_CTX) {
    I2_FN(0x8091AB80u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(FADER_P);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091ABACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + MP_STATE);
        R(3) = R(31) + MP_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MP_SID_SELECTCOURSE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8091ABD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8091ABF0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B760 + 0x68) */
static void mp_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091AC00: dScMulti_c::finalizeState_FadeInEndWait (its StateID's, sinit) */
static void mp_finalizeState_FadeInEndWait(GM_CTX) {
    return;
}

/* 0x8091AC10: dScMulti_c::initializeState_SelectCourse (its StateID's, sinit) */
static void mp_initializeState_SelectCourse(GM_CTX) {
    R(3) = gm_u32(R(3) + 188);
    R(0) = 1;
    gm_set_u8(R(3) + 1293, (uint8_t)R(0));
}

/* 0x8091AC20: dScMulti_c::executeState_SelectCourse (its StateID's, sinit) */
static void mp_executeState_SelectCourse(GM_CTX) {
    I2_FN(0x8091AC20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = gm_u32(R(3) + 188);
    R(0) = gm_u8(R(4) + 1296);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(3) + 212, R(0));
        R(4) = 0x809A0000u;
        { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(4) + 6216;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8091AC64u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 64;
        return;
    }
    R(0) = gm_u8(R(4) + 1295);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        R(6) = gm_u32(R(4) + 1268);
        NV_R(27, gm_u32(INFO_P));
        R(3) = R(4);
        R(4) = sp + 9;
        R(5) = sp + 8;
        BL(0x8091AC90u, hle_fn_2_2ECA0);
        R(3) = gm_u8(sp + 9);
        NV_R(28, 0);
        R(4) = gm_u8(sp + 8);
        R(0) = 255;
        gm_set_u32(sp + 24, R(28));
        NV_R(26, PY_PLAYER_ENTRY);
        NV_R(25, PY_PLAYER_TYPE);
        NV_R(30, PY_PLAYER_MODE);
        gm_set_u8(sp + 23, (uint8_t)R(28));
        NV_R(31, PY_CREATE_ITEM);
        NV_R(24, 0);
        NV_R(29, 1);
        gm_set_u8(sp + 22, (uint8_t)R(28));
        gm_set_u8(sp + 21, (uint8_t)R(0));
        gm_set_u8(sp + 28, (uint8_t)R(3));
        gm_set_u8(sp + 29, (uint8_t)R(4));
        gm_set_u8(sp + 30, (uint8_t)R(3));
        gm_set_u8(sp + 31, (uint8_t)R(4));
        for (;;) {
            R(3) = R(24);
            BL(0x8091ACF0u, hle_PlayerEnterCheck__8dGameComFi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(25) + 0);
                gm_set_u32(R(26) + 0, R(29));
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                gm_set_u32(R(30) + R(0), R(28));
                gm_set_u32(R(31) + R(0), R(28));
            } else {
                gm_set_u32(R(26) + 0, R(28));
            }
            NV_R(24, R(24) + 1);
            NV_R(25, R(25) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(24), 4);
            NV_R(26, R(26) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(3) = R(27);
        R(4) = sp + 16;
        BL(0x8091AD34u, hle_startGame__7dInfo_cFRCQ27dInfo_c15StartGameInfo_s);
    }
    R(11) = sp + 64;
}

/* 0x8091AD50: dScMulti_c::finalizeState_SelectCourse (its StateID's, sinit) */
static void mp_finalizeState_SelectCourse(GM_CTX) {
    return;
}

/* 0x8091AD60: dScMulti_c::initializeState_ReturnTitleFinalConfirm (its StateID's, sinit) */
static void mp_initializeState_ReturnTitleFinalConfirm(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 208, R(0));
    R(4) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 192);
        R(0) = 3;
        gm_set_u32(R(4) + 652, R(0));
    } else {
        R(4) = gm_u32(R(3) + 192);
        R(0) = 25;
        gm_set_u32(R(4) + 652, R(0));
    }
    R(5) = gm_u32(R(3) + 192);
    R(0) = 1;
    R(3) = 0x80430000u;
    R(4) = 7;
    gm_set_u8(R(5) + 661, (uint8_t)R(0));
    R(3) = gm_u32(R(3) - 23384);
    hle_fn_8019CA00(ctx, base); return;
}

/* 0x8091ADB0: dScMulti_c::executeState_ReturnTitleFinalConfirm (its StateID's, sinit) */
static void mp_executeState_ReturnTitleFinalConfirm(GM_CTX) {
    I2_FN(0x8091ADB0u);
    NV_R(31, R(3));
    R(6) = gm_u32(R(3) + 192);
    R(0) = gm_u8(R(6) + 661);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(6) + 663);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(7) = gm_u32(R(3) + 208);
        R(4) = 0x80430000u;
        R(5) = gm_u32(GAMEKEY_P);
        if (CMPS(R(7), 1) == 0) {
            R(4) = 0x80430000u;
            R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(5) + R(0);
            R(4) = gm_u32(R(4) + 4);
            R(0) = gm_u32(R(4) + 28);
            R(0) = R(0) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u32(R(3) + 208, R(0));
                gm_set_u32(R(6) + 644, R(0));
                return;
            }
        }
        if (CMPS(R(7), 0) == 0) {
            R(4) = 0x80430000u;
            R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(5) + R(0);
            R(4) = gm_u32(R(4) + 4);
            R(0) = gm_u32(R(4) + 28);
            R(0) = R(0) & 0x8u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(3) + 192);
                R(0) = 1;
                gm_set_u32(R(3) + 208, R(0));
                gm_set_u32(R(4) + 644, R(0));
                return;
            }
        }
        R(3) = 0x80430000u;
        R(4) = 2304;
        R(3) = gm_u32(R(3) - 23448);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x8091AE7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(31) + 192);
            R(6) = 1;
            gm_set_u8(R(3) + 662, (uint8_t)R(6));
            R(0) = gm_u32(R(31) + 208);
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(5) = gm_u32(R(31) + 192);
            R(3) = R(31) + MP_STATE;
            gm_set_u8(R(5) + 664, (uint8_t)R(6));
            R(4) = MP_SID_RETURNTITLEHITANIMRENDWAIT;
            R(12) = gm_u32(R(31) + MP_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8091AEC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(3) = 0;
        BL(0x8091AECCu, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = gm_u32(R(31) + 192);
        R(0) = 1;
        gm_set_u8(R(3) + 665, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 192);
        gm_set_u32(R(3) + 644, R(0));
        return;
    }
    R(5) = gm_u32(R(3) + 188);
    R(0) = 0;
    gm_set_u8(R(5) + 1296, (uint8_t)R(0));
    R(4) = MP_SID_SELECTCOURSE;
    { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091AF10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x8091AF1Cu, hle_fn_8019CC70);
}

/* 0x8091AF30: dScMulti_c::finalizeState_ReturnTitleFinalConfirm (its StateID's, sinit) */
static void mp_finalizeState_ReturnTitleFinalConfirm(GM_CTX) {
    return;
}

/* 0x8091AF40: dScMulti_c::initializeState_ReturnTitleHitAnimrEndWait (its StateID's, sinit) */
static void mp_initializeState_ReturnTitleHitAnimrEndWait(GM_CTX) {
    return;
}

/* 0x8091AF50: dScMulti_c::executeState_ReturnTitleHitAnimrEndWait (its StateID's, sinit) */
static void mp_executeState_ReturnTitleHitAnimrEndWait(GM_CTX) {
    I2_FN(0x8091AF50u);
    R(3) = gm_u32(R(3) + 192);
    R(0) = gm_u8(R(3) + 663);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 16;
        BL(0x8091AF74u, hle_fn_2_14C50);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24708);
        BL(0x8091AF80u, hle_fn_800BB560);
        R(3) = 0;
        BL(0x8091AF88u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
        R(3) = 0x80430000u;
        R(0) = gm_u32(DINFO_C_MGAMEFLAG);
        R(0) = R(0) & 0x20u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 10;
            R(4) = 1;
            R(5) = 0;
            BL(0x8091AFA8u, hle_DoSceneChange__FUsUiUi);
        } else {
            R(3) = 10;
            R(4) = 2;
            R(5) = 0;
            BL(0x8091AFBCu, hle_DoSceneChange__FUsUiUi);
        }
    }
}

/* 0x8091AFD0: dScMulti_c::finalizeState_ReturnTitleHitAnimrEndWait (its StateID's, sinit) */
static void mp_finalizeState_ReturnTitleHitAnimrEndWait(GM_CTX) {
    return;
}

/* 0x8091AFE0: dScMulti_c::draw (vtable 0x8098B760 + 0x2C) */
static void mp_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x8091AFF0: the draw hook (0x8042A058) cleared (by use) */
static void mp_clearDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 0;
    R(3) = gm_u32(R(3) - 24744);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x8091B010: dScMulti_c::doDelete (vtable 0x8098B760 + 0x14) */
static void mp_doDelete(GM_CTX) {
    I2_FN(0x8091B010u);
    R(4) = 1;
    BL(0x8091B024u, hle_fn_2_1ADAD0);
    R(3) = 701;
    BL(0x8091B02Cu, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 739;
    BL(0x8091B044u, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 704;
    BL(0x8091B05Cu, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(4) = MP_DATA_B6B0;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = gm_u32(R(4) + 0);
    R(3) = R(3) + 4;
    BL(0x8091B088u, hle_DVD_FreeFile__FPvPc);
    R(3) = 1;
}

/* 0x8091B0A0: the scene's light (GetSceneLightInfo; its blight / blmap from the arc) (by use) */
static void mp_loadLight(GM_CTX) {
    I2_FN(0x8091B0A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(3) = 0x80430000u;
    NV_R(31, MP_PROFILE);
    NV_R(25, R(4));
    NV_R(30, gm_u32(D_8042A038));
    R(3) = R(25);
    NV_R(29, R(31) + 96);
    NV_R(28, R(31) + 120);
    NV_R(27, R(31) + 144);
    BL(0x8091B0DCu, hle_GetSceneLightInfo);
    NV_R(26, R(3));
    R(5) = R(29);
    R(4) = R(31) + 164;
    R(3) = R(30) + 4;
    BL(0x8091B0F0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(26);
    BL(0x8091B0FCu, hle_LoadBlight);
    NV_R(29, gm_u32(R(26) + 20));
    R(5) = R(28);
    R(4) = R(31) + 164;
    R(3) = R(30) + 4;
    BL(0x8091B110u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(29);
    BL(0x8091B11Cu, hle_LoadBlmap);
    R(3) = R(25);
    BL(0x8091B124u, hle_VMBASEGetVirtualAddrFromPageInMRAM);
    NV_R(26, R(3));
    R(5) = R(27);
    R(4) = R(31) + 164;
    R(3) = R(30) + 4;
    BL(0x8091B138u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(26);
    BL(0x8091B144u, hle_fn_2_1AC160);
    R(11) = sp + 48;
}

/* 0x8091B160: the scene's light animation (GetAnmScn, BindAnmScn, AssignAnmScnToLightInfo) (by use) */
static void mp_loadLightAnim(GM_CTX) {
    I2_FN(0x8091B160u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80430000u;
    NV_R(28, R(4));
    NV_R(30, gm_u32(D_8042A038));
    NV_R(27, R(3));
    NV_R(31, MP_PROFILE);
    R(3) = R(28);
    BL(0x8091B194u, hle_GetSceneLightInfo);
    NV_R(29, R(3));
    R(5) = R(31) + 176;
    R(4) = R(31) + 164;
    R(3) = R(30) + 4;
    BL(0x8091B1A8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 20, R(3));
    R(4) = R(31) + 196;
    R(3) = sp + 20;
    BL(0x8091B1B8u, hle_GetAnmScn);
    gm_set_u32(sp + 16, R(3));
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 16;
    BL(0x8091B1CCu, hle_BindAnmScn);
    R(0) = gm_u32(sp + 16);
    R(4) = 0x80940000u;
    LFS(1, F_0_DDF8);
    R(3) = R(29);
    gm_set_u32(sp + 8, R(0));
    R(4) = sp + 8;
    R(5) = -1;
    R(6) = 3;
    BL(0x8091B1F0u, hle_AssignAnmScnToLightInfo);
    if (CMPS(R(28), 1) == 0) {
        R(3) = R(27);
        R(4) = R(28);
        BL(0x8091B204u, hle_fn_2_1AD8F0);
    }
    R(11) = sp + 48;
}

/* 0x8091B220: the 3D scene made (MakeScene), its light set up (by use) */
static void mp_makeScene(GM_CTX) {
    I2_FN(0x8091B220u);
    R(4) = 0x80430000u;
    R(5) = 8;
    R(6) = 2;
    R(7) = 1;
    R(8) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(D_8042AE10);
    R(4) = 36;
    BL(0x8091B254u, hle_MakeScene);
    R(3) = R(31);
    R(4) = 1;
    BL(0x8091B260u, hle_fn_2_1AD9B0);
}

/* 0x8091B280: the 3D scene freed (FreeScene) (by use) */
static void mp_freeScene(GM_CTX) {
    R(3) = R(4);
    hle__Z9FreeScenei(ctx, base); return;
}

/* 0x8091B290: the scene's cameras set up (GetCameraByID, the projections, EGG::LookAtCamera) (by use) */
static void mp_setupCamera(GM_CTX) {
    I2_FN(0x8091B290u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, MP_RO_DDF8);
    NV_R(30, R(3));
    R(3) = 1;
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 24, R(0));
    BL(0x8091B2D8u, hle_GetCameraByID__Fi);
    NV_R(29, 0x80430000u);
    gm_set_u32(sp + 8, R(3));
    R(3) = gm_u32(VIDEO_P);
    { uint32_t ea_ = (R(31) + 24); FU(1) = ld64(base, ea_); }
    R(3) = gm_u32(R(3) + 0);
    LFS(30, R(31) + 0);
    R(0) = ld16(base, (R(3) + 6));
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    BL(0x8091B304u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(29) - 23424);
        { uint32_t ea_ = (R(31) + 24); FU(1) = ld64(base, ea_); }
        R(3) = gm_u32(R(3) + 0);
        R(0) = ld16(base, (R(3) + 4));
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(4, F(0) - F(1));
    } else {
        R(3) = gm_u32(R(29) - 23424);
        R(4) = 0x80430000u;
        { uint32_t ea_ = (R(31) + 24); FU(1) = ld64(base, ea_); }
        R(3) = gm_u32(R(3) + 0);
        LFS(2, R(4) - 30896);
        R(0) = ld16(base, (R(3) + 4));
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        FS(1, F(0) * F(2));
        BL(0x8091B358u, __cvt_fp2unsigned_802DCC4C);
        gm_set_u32(sp + 28, R(3));
        { uint32_t ea_ = (R(31) + 24); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(4, F(0) - F(1));
    }
    FU(1) = FU(31);
    R(3) = R(30) + 216;
    FU(2) = FU(30);
    FU(3) = FU(30);
    BL(0x8091B37Cu, hle_setVolume__Q23EGG12ProjectOrthoFffff);
    R(3) = 0x80430000u;
    LFS(1, R(31) + 0);
    R(4) = gm_u32(VIDEO_P);
    R(3) = R(30) + 448;
    { uint32_t ea_ = (R(31) + 24); FU(4) = ld64(base, ea_); }
    FU(2) = FU(1);
    R(5) = gm_u32(R(4) + 0);
    R(4) = ld16(base, (R(5) + 4));
    R(0) = ld16(base, (R(5) + 6));
    gm_set_u32(sp + 20, R(4));
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 16; FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(3, F(3) - F(4));
    FS(4, F(0) - F(4));
    BL(0x8091B3BCu, hle_fn_802BFFF0);
    LFS(2, R(31) + 0);
    R(3) = R(30) + 448;
    LFS(1, R(31) + 20);
    R(4) = sp + 8;
    LFS(0, R(31) + 8);
    STFS(R(30) + 412, 2);
    STFS(R(30) + 416, 2);
    STFS(R(30) + 420, 1);
    STFS(R(30) + 424, 2);
    STFS(R(30) + 428, 2);
    STFS(R(30) + 432, 2);
    STFS(R(30) + 436, 2);
    STFS(R(30) + 440, 0);
    STFS(R(30) + 444, 2);
    BL(0x8091B3F8u, hle_fn_802C0150);
    R(12) = gm_u32(R(30) + 216);
    R(3) = R(30) + 216;
    R(4) = sp + 8;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091B410u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 312);
    R(3) = R(30) + 312;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091B424u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 312;
    R(4) = sp + 8;
    BL(0x8091B430u, hle_assignToNW4RCamera__Q23EGG12LookAtCameraFRQ34nw4r3g3d6Camera);
}

/* 0x8091B460: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void mp_stateFct_build(GM_CTX) {
    I2_FN(0x8091B460u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091B490u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8091B4C0: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void mp_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8091B4D0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void mp_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091B4F0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void mp_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091B510: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void mp_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091B530: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B760 + 0x5C) */
static void mp_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091B540: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B760 + 0x64) */
static void mp_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091B550: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B760 + 0x6C) */
static void mp_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091B560: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B760 + 0x70) */
static void mp_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091B570: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B760 + 0x74) */
static void mp_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091B580: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B760 + 0x78) */
static void mp_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091B590: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098B760 + 0x7C) */
static void mp_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091B630: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void mp_sinit(GM_CTX) {
    I2_FN(0x8091B630u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, MP_PROFILE);
    R(3) = R(29) + 560;
    NV_R(27, gm_u32(R(29) + 560));
    R(6) = R(29) + 572;
    R(5) = R(29) + 584;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, MP_BSS_17B8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 704;
    R(10) = gm_u32(R(29) + 572);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 584);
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
    BL(0x8091B6B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, MP_DATA_B9F4);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80920000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 18064;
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
    BL(0x8091B71Cu, __register_global_object_8076D820);
    R(3) = R(29) + 596;
    R(6) = R(29) + 608;
    R(5) = R(29) + 620;
    NV_R(27, gm_u32(R(29) + 596));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 740;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 608);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 620);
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
    BL(0x8091B77Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 18064;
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
    BL(0x8091B7D8u, __register_global_object_8076D820);
    R(3) = R(29) + 632;
    R(6) = R(29) + 644;
    R(5) = R(29) + 656;
    NV_R(27, gm_u32(R(29) + 632));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 776;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 644);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 656);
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
    BL(0x8091B838u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 18064;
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
    BL(0x8091B894u, __register_global_object_8076D820);
    R(3) = R(29) + 668;
    R(6) = R(29) + 680;
    R(5) = R(29) + 692;
    NV_R(27, gm_u32(R(29) + 668));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 820;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 680);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 692);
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
    BL(0x8091B8F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 18064;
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
    BL(0x8091B950u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x8091BA60: the profile's build (RESULT): new dScResult_c */
static void rs_build(GM_CTX) {
    I2_FN(0x8091BA60u);
    R(3) = 472;
    BL(0x8091BA74u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8091BA80u, hle_fn_2_1AE600);
    }
}

/* 0x8091BA90: the scene's draw (set as the draw hook): its layouts, 3D scene and effects (by use) */
static void rs_drawScene(GM_CTX) {
    I2_FN(0x8091BA90u);
    BL(0x8091BAA0u, hle_SetupLYTDrawing__Fv);
    BL(0x8091BAA4u, hle_fn_800067B0);
    BL(0x8091BAA8u, GXDrawDone_801C4EA0);
    BL(0x8091BAACu, hle_RemoveAllFromScnRoot__Fv);
    BL(0x8091BAB0u, hle_Reset3DState__Fv);
    R(3) = 1;
    BL(0x8091BAB8u, hle_SetCurrentCameraID__Fi);
    BL(0x8091BABCu, hle_DoSpecialDrawing1__Fv);
    R(3) = 1;
    BL(0x8091BAC4u, hle_LinkScene__Fi);
    R(3) = 1;
    BL(0x8091BACCu, hle_SceneCalcWorld__Fi);
    R(3) = 1;
    BL(0x8091BAD4u, hle_SceneCameraStuff__Fi);
    BL(0x8091BAD8u, hle_CalcMaterial__Fv);
    BL(0x8091BADCu, hle_DrawOpa__Fv);
    BL(0x8091BAE0u, hle_DrawXlu__Fv);
    R(3) = 128;
    R(4) = 146;
    BL(0x8091BAECu, hle_fn_800067D0);
    R(3) = 0;
    R(4) = 3;
    BL(0x8091BAF8u, hle_RenderEffects__Fii);
    R(3) = 0;
    R(4) = 2;
    BL(0x8091BB04u, hle_RenderEffects__Fii);
    R(3) = 146;
    R(4) = 255;
    BL(0x8091BB10u, hle_fn_800067D0);
    BL(0x8091BB14u, hle_ClearLayoutDrawList__Fv);
    R(3) = 1;
    BL(0x8091BB1Cu, hle_UnlinkScene__Fi);
    R(3) = 0;
    BL(0x8091BB24u, hle_SetCurrentCameraID__Fi);
}

/* 0x8091BB40: whether the resident resources are in (fn_8008F620) and its layouts' profiles ready (by use) */
static void rs_resReady(GM_CTX) {
    I2_FN(0x8091BB40u);
    R(3) = 712;
    BL(0x8091BB54u, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 714;
        BL(0x8091BB7Cu, hle_fn_8008F620);
        if (CMPS(R(3), 1) == 0) {
            R(3) = 1;
            return;
        }
        R(3) = 0;
        return;
    }
    R(3) = 713;
    BL(0x8091BB94u, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x8091BBC0: the scene's sounds loaded (dAudio::loadSceneSnd) (by use) */
static void rs_loadSound(GM_CTX) {
    I2_FN(0x8091BBC0u);
    BL(0x8091BBD0u, hle_loadSceneSnd__6dAudioFv);
    R(3) = 1;
}

/* 0x8091BBF0: the scene's children created (fBase_c::createChild) (by use) */
static void rs_createChildren(GM_CTX) {
    I2_FN(0x8091BBF0u);
    R(5) = 0;
    R(6) = 0;
    NV_R(30, R(3));
    R(3) = 712;
    R(4) = R(30);
    BL(0x8091BC24u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(30) + 184, R(3));
    NV_R(31, R(3));
    R(4) = R(30);
    R(3) = 719;
    R(5) = 0;
    R(6) = 0;
    BL(0x8091BC40u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(30) + 188, R(3));
    R(3) = 0x80430000u;
    NV_R(29, 0);
    NV_R(28, 0);
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(30);
        R(3) = 714;
        R(5) = 0;
        R(6) = 0;
        BL(0x8091BC70u, hle__Z20CreateParentedObjectsPvic);
        NV_R(28, R(3));
    } else {
        R(4) = R(30);
        R(3) = 713;
        R(5) = 0;
        R(6) = 0;
        BL(0x8091BC8Cu, hle__Z20CreateParentedObjectsPvic);
        NV_R(29, R(3));
    }
    gm_set_u32(R(30) + 196, R(28));
    R(3) = 1;
    gm_set_u32(R(30) + 192, R(29));
    gm_set_u32(R(31) + 580, R(29));
    gm_set_u32(R(31) + 584, R(28));
}

/* 0x8091BCD0: whether the results screen (+ 184; its + 2332) and the card it shows (+ 192 / + 196) are loaded (by use) */
static void rs_childrenLoaded(GM_CTX) {
    R(4) = gm_u32(R(3) + 184);
    R(5) = gm_u32(R(3) + 192);
    R(0) = gm_u8(R(4) + 2332);
    R(3) = gm_u32(R(3) + 196);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u8(R(5) + 2220);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 828);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x8091BD30: whether its children are all created (fBase_c::hasUninitialisedProcesses) (by use) */
static void rs_childrenReady(GM_CTX) {
    I2_FN(0x8091BD30u);
    BL(0x8091BD40u, hle_hasUninitialisedProcesses__7fBase_cFv);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8091BD60: whether the scene's sounds are in (dAudio::isLoadedSceneSnd) (by use) */
static void rs_soundLoaded(GM_CTX) {
    I2_FN(0x8091BD60u);
    BL(0x8091BD70u, hle_isLoadedSceneSnd__6dAudioFv);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8091BD90: the scene's draw put in the draw hook (0x8042A058) (by use) */
static void rs_setDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = gm_u32(DGRAPH_C_MS_INSTANCE);
    R(5) = FN_RS_DRAWSCENE;
    R(3) = 1;
    gm_set_u32(R(4) + 0, R(5));
}

/* 0x8091BDB0: dScResult_c::dScResult_c (by use: the build's constructor, the vtable 0x8098BAC0) */
static void rs_ctor(GM_CTX) {
    I2_FN(0x8091BDB0u);
    NV_R(30, RS_RO_DE20);
    NV_R(29, R(3));
    BL(0x8091BDD8u, hle___ct__8dScene_cFv);
    R(3) = RS_VTABLE;
    R(10) = RS_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = RS_STATE_FCT_VT;
    R(7) = RS_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(29) + FB_VTABLE, R(3));
    R(5) = R(29) + 124;
    R(4) = R(29) + 120;
    R(3) = R(29) + RS_STATE_MGR;
    gm_set_u32(R(29) + RS_STATE, R(10));
    R(6) = RS_SID_RESULTSTARTWAIT;
    gm_set_u32(R(29) + 120, R(9));
    gm_set_u32(R(29) + 124, R(8));
    gm_set_u32(R(29) + 128, R(7));
    gm_set_u32(R(29) + 132, R(29));
    gm_set_u32(R(29) + 136, R(31));
    BL(0x8091BE38u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = RS_VTABLE2;
    gm_set_u32(R(29) + RS_STATE, R(3));
    R(3) = R(29) + 176;
    R(4) = RS_DATA_BA30;
    R(5) = 7;
    BL(0x8091BE58u, hle_setup__13FunctionChainFPPFPv_bUs);
    R(3) = R(29) + 212;
    BL(0x8091BE60u, hle___ct__Q23EGG12ProjectOrthoFv);
    LFS(2, R(30) + 4);
    LFS(1, R(30) + 8);
    R(4) = D_80350078;
    LFS(0, R(30) + 12);
    R(3) = R(29) + 444;
    gm_set_u32(R(29) + 308, R(4));
    STFS(R(29) + 408, 2);
    STFS(R(29) + 412, 1);
    STFS(R(29) + 416, 2);
    STFS(R(29) + 420, 2);
    STFS(R(29) + 424, 2);
    STFS(R(29) + 428, 2);
    STFS(R(29) + 432, 2);
    STFS(R(29) + 436, 0);
    STFS(R(29) + 440, 2);
    BL(0x8091BEA4u, hle_fn_802BFF30);
    LFS(1, R(30) + 16);
    R(0) = R(29) + 176;
    LFS(0, R(30) + 20);
    R(4) = 0x809A0000u;
    STFS(R(29) + 284, 1);
    R(3) = R(29);
    STFS(R(29) + 288, 0);
    gm_set_u32(R(29) + 112, R(0));
    gm_set_u32(RS_BSS_18B8, R(29));
    gm_set_u32(R(29) + 192, R(31));
    gm_set_u32(R(29) + 196, R(31));
}

/* 0x8091BEF0: sFState_c<dScResult_c>'s destructor (this, flags; vtable 0x8098BB88) (by use) */
static void rs_state_dtor(GM_CTX) {
    I2_FN(0x8091BEF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8091BF18u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8091BF30: sFStateFct_c<dScResult_c>'s destructor (this, flags; vtable 0x8098BB70) (by use) */
static void rs_stateFct_dtor(GM_CTX) {
    I2_FN(0x8091BF30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8091BF58u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8091BF70: dStateMgr_c<dScResult_c>'s destructor (this, flags; vtable 0x8098BB40) (by use) */
static void rs_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8091BF70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8091BFA4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8091BFB4u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8091BFD0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void rs_sw_dtor(GM_CTX) {
    I2_FN(0x8091BFD0u);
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
            BL(0x8091C008u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8091C018u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x8091C040: dScResult_c::dtor (vtable 0x8098BAC0 + 0x48) */
static void rs_dtor(GM_CTX) {
    I2_FN(0x8091C040u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(4) = a_ + 0x74u; ctx->xer_ca = R(4) < a_; }
    CR0(ctx, R(4));
    R(3) = 0x809A0000u;
    R(0) = 0;
    gm_set_u32(RS_BSS_18B8, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(4); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8091C08Cu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x8091C098u, hle___dt__8dScene_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8091C0A8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8091C0D0: dScResult_c::create (vtable 0x8098BAC0 + 0x8) */
static void rs_create(GM_CTX) {
    I2_FN(0x8091C0D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = 0;
    BL(0x8091C0ECu, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(0) = 255;
    gm_set_u32(sp + 8, R(0));
    R(3) = sp + 8;
    BL(0x8091C0FCu, hle_fn_800E4850);
    R(3) = 0;
    BL(0x8091C104u, hle_fn_8016F430);
    R(3) = R(31);
    BL(0x8091C10Cu, hle_fn_2_1AED10);
    R(3) = 1;
    BL(0x8091C114u, VIEnableDimming_801BE2F0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8091C130: dScResult_c::preExecute (vtable 0x8098BAC0 + 0x24) */
static void rs_preExecute(GM_CTX) {
    I2_FN(0x8091C130u);
    BL(0x8091C140u, hle_beforeExecute__8dScene_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8091C154u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8091C170: dScResult_c::execute (vtable 0x8098BAC0 + 0x20) */
static void rs_execute(GM_CTX) {
    I2_FN(0x8091C170u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8091C188u, hle_fn_2_1AED80);
    R(12) = gm_u32(R(31) + RS_STATE);
    R(3) = R(31) + RS_STATE;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091C19Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8091C1C0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BAC0 + 0x60) */
static void rs_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091C1D0: dScResult_c::draw (vtable 0x8098BAC0 + 0x2C) */
static void rs_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x8091C1E0: the draw hook (0x8042A058) cleared (by use) */
static void rs_clearDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 0;
    R(3) = gm_u32(R(3) - 24744);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x8091C200: dScResult_c::doDelete (vtable 0x8098BAC0 + 0x14) */
static void rs_doDelete(GM_CTX) {
    I2_FN(0x8091C200u);
    R(4) = 1;
    NV_R(31, R(3));
    BL(0x8091C21Cu, hle_fn_2_1AED70);
    R(3) = 712;
    BL(0x8091C224u, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(31) + 192);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 713;
        BL(0x8091C248u, hle_fn_8008F610);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = 0;
        gm_set_u32(R(31) + 192, R(0));
    }
    R(0) = gm_u32(R(31) + 196);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 714;
        BL(0x8091C274u, hle_fn_8008F610);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = 0;
        gm_set_u32(R(31) + 196, R(0));
    }
    R(3) = 1;
}

/* 0x8091C2B0: dScResult_c::initializeState_ResultStartWait (its StateID's, sinit) */
static void rs_initializeState_ResultStartWait(GM_CTX) {
    return;
}

/* 0x8091C2C0: dScResult_c::executeState_ResultStartWait (its StateID's, sinit) */
static void rs_executeState_ResultStartWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 184);
    R(0) = 1;
    gm_set_u8(R(5) + 2333, (uint8_t)R(0));
    R(4) = RS_SID_RESULTENDWAIT;
    { uint32_t ea_ = R(3) + RS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091C2F0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BAC0 + 0x68) */
static void rs_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091C300: dScResult_c::finalizeState_ResultStartWait (its StateID's, sinit) */
static void rs_finalizeState_ResultStartWait(GM_CTX) {
    return;
}

/* 0x8091C310: dScResult_c::initializeState_ResultEndWait (its StateID's, sinit) */
static void rs_initializeState_ResultEndWait(GM_CTX) {
    return;
}

/* 0x8091C320: dScResult_c::executeState_ResultEndWait (its StateID's, sinit) */
static void rs_executeState_ResultEndWait(GM_CTX) {
    return;
}

/* 0x8091C330: dScResult_c::finalizeState_ResultEndWait (its StateID's, sinit) */
static void rs_finalizeState_ResultEndWait(GM_CTX) {
    return;
}

/* 0x8091C340: the scene's light (GetSceneLightInfo; its blight / blmap from the arc) (by use) */
static void rs_loadLight(GM_CTX) {
    I2_FN(0x8091C340u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(3) = 0x80430000u;
    NV_R(31, RS_PROFILE);
    NV_R(25, R(4));
    NV_R(30, gm_u32(D_8042A038));
    R(3) = R(25);
    NV_R(29, R(31) + 36);
    NV_R(28, R(31) + 60);
    NV_R(27, R(31) + 84);
    BL(0x8091C37Cu, hle_GetSceneLightInfo);
    NV_R(26, R(3));
    R(5) = R(29);
    R(4) = R(31) + 104;
    R(3) = R(30) + 4;
    BL(0x8091C390u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(26);
    BL(0x8091C39Cu, hle_LoadBlight);
    NV_R(29, gm_u32(R(26) + 20));
    R(5) = R(28);
    R(4) = R(31) + 104;
    R(3) = R(30) + 4;
    BL(0x8091C3B0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(29);
    BL(0x8091C3BCu, hle_LoadBlmap);
    R(3) = R(25);
    BL(0x8091C3C4u, hle_VMBASEGetVirtualAddrFromPageInMRAM);
    NV_R(26, R(3));
    R(5) = R(27);
    R(4) = R(31) + 104;
    R(3) = R(30) + 4;
    BL(0x8091C3D8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(26);
    BL(0x8091C3E4u, hle_fn_2_1AC160);
    R(11) = sp + 48;
}

/* 0x8091C400: the scene's light animation (GetAnmScn, BindAnmScn, AssignAnmScnToLightInfo) (by use) */
static void rs_loadLightAnim(GM_CTX) {
    I2_FN(0x8091C400u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80430000u;
    NV_R(28, R(4));
    NV_R(30, gm_u32(D_8042A038));
    NV_R(27, R(3));
    NV_R(31, RS_PROFILE);
    R(3) = R(28);
    BL(0x8091C434u, hle_GetSceneLightInfo);
    NV_R(29, R(3));
    R(5) = R(31) + 116;
    R(4) = R(31) + 104;
    R(3) = R(30) + 4;
    BL(0x8091C448u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 20, R(3));
    R(4) = R(31) + 136;
    R(3) = sp + 20;
    BL(0x8091C458u, hle_GetAnmScn);
    gm_set_u32(sp + 16, R(3));
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 16;
    BL(0x8091C46Cu, hle_BindAnmScn);
    R(0) = gm_u32(sp + 16);
    R(4) = 0x80940000u;
    LFS(1, F_0_DE24);
    R(3) = R(29);
    gm_set_u32(sp + 8, R(0));
    R(4) = sp + 8;
    R(5) = -1;
    R(6) = 3;
    BL(0x8091C490u, hle_AssignAnmScnToLightInfo);
    if (CMPS(R(28), 1) == 0) {
        R(3) = R(27);
        R(4) = R(28);
        BL(0x8091C4A4u, hle_fn_2_1AEB90);
    }
    R(11) = sp + 48;
}

/* 0x8091C4C0: the 3D scene made (MakeScene), its light set up (by use) */
static void rs_makeScene(GM_CTX) {
    I2_FN(0x8091C4C0u);
    R(4) = 0x80430000u;
    R(5) = 8;
    R(6) = 2;
    R(7) = 1;
    R(8) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(D_8042AE10);
    R(4) = 36;
    BL(0x8091C4F4u, hle_MakeScene);
    R(3) = R(31);
    R(4) = 1;
    BL(0x8091C500u, hle_fn_2_1AEC50);
}

/* 0x8091C520: the 3D scene freed (FreeScene) (by use) */
static void rs_freeScene(GM_CTX) {
    R(3) = R(4);
    hle__Z9FreeScenei(ctx, base); return;
}

/* 0x8091C530: the scene's cameras set up (GetCameraByID, the projections, EGG::LookAtCamera) (by use) */
static void rs_setupCamera(GM_CTX) {
    I2_FN(0x8091C530u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, RS_RO_DE20);
    NV_R(30, R(3));
    R(3) = 1;
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 24, R(0));
    BL(0x8091C578u, hle_GetCameraByID__Fi);
    NV_R(29, 0x80430000u);
    gm_set_u32(sp + 8, R(3));
    R(3) = gm_u32(VIDEO_P);
    { uint32_t ea_ = (R(31) + 32); FU(1) = ld64(base, ea_); }
    R(3) = gm_u32(R(3) + 0);
    LFS(30, R(31) + 4);
    R(0) = ld16(base, (R(3) + 6));
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    BL(0x8091C5A4u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(29) - 23424);
        { uint32_t ea_ = (R(31) + 32); FU(1) = ld64(base, ea_); }
        R(3) = gm_u32(R(3) + 0);
        R(0) = ld16(base, (R(3) + 4));
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(4, F(0) - F(1));
    } else {
        R(3) = gm_u32(R(29) - 23424);
        R(4) = 0x80430000u;
        { uint32_t ea_ = (R(31) + 32); FU(1) = ld64(base, ea_); }
        R(3) = gm_u32(R(3) + 0);
        LFS(2, R(4) - 30896);
        R(0) = ld16(base, (R(3) + 4));
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        FS(1, F(0) * F(2));
        BL(0x8091C5F8u, __cvt_fp2unsigned_802DCC4C);
        gm_set_u32(sp + 28, R(3));
        { uint32_t ea_ = (R(31) + 32); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(4, F(0) - F(1));
    }
    FU(1) = FU(31);
    R(3) = R(30) + 212;
    FU(2) = FU(30);
    FU(3) = FU(30);
    BL(0x8091C61Cu, hle_setVolume__Q23EGG12ProjectOrthoFffff);
    R(3) = 0x80430000u;
    LFS(1, R(31) + 4);
    R(4) = gm_u32(VIDEO_P);
    R(3) = R(30) + 444;
    { uint32_t ea_ = (R(31) + 32); FU(4) = ld64(base, ea_); }
    FU(2) = FU(1);
    R(5) = gm_u32(R(4) + 0);
    R(4) = ld16(base, (R(5) + 4));
    R(0) = ld16(base, (R(5) + 6));
    gm_set_u32(sp + 20, R(4));
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 16; FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(3, F(3) - F(4));
    FS(4, F(0) - F(4));
    BL(0x8091C65Cu, hle_fn_802BFFF0);
    LFS(2, R(31) + 4);
    R(3) = R(30) + 444;
    LFS(1, R(31) + 24);
    R(4) = sp + 8;
    LFS(0, R(31) + 12);
    STFS(R(30) + 408, 2);
    STFS(R(30) + 412, 2);
    STFS(R(30) + 416, 1);
    STFS(R(30) + 420, 2);
    STFS(R(30) + 424, 2);
    STFS(R(30) + 428, 2);
    STFS(R(30) + 432, 2);
    STFS(R(30) + 436, 0);
    STFS(R(30) + 440, 2);
    BL(0x8091C698u, hle_fn_802C0150);
    R(12) = gm_u32(R(30) + 212);
    R(3) = R(30) + 212;
    R(4) = sp + 8;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091C6B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 308);
    R(3) = R(30) + 308;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091C6C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 308;
    R(4) = sp + 8;
    BL(0x8091C6D0u, hle_assignToNW4RCamera__Q23EGG12LookAtCameraFRQ34nw4r3g3d6Camera);
}

/* 0x8091C700: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void rs_stateFct_build(GM_CTX) {
    I2_FN(0x8091C700u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091C730u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8091C760: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void rs_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8091C770: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void rs_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091C790: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void rs_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091C7B0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void rs_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091C7D0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BAC0 + 0x5C) */
static void rs_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091C7E0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BAC0 + 0x64) */
static void rs_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091C7F0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BAC0 + 0x6C) */
static void rs_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091C800: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BAC0 + 0x70) */
static void rs_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091C810: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BAC0 + 0x74) */
static void rs_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091C820: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BAC0 + 0x78) */
static void rs_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091C830: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BAC0 + 0x7C) */
static void rs_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091C8D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void rs_sinit(GM_CTX) {
    I2_FN(0x8091C8D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, RS_PROFILE);
    R(3) = R(29) + 504;
    NV_R(27, gm_u32(R(29) + 504));
    R(6) = R(29) + 516;
    R(5) = R(29) + 528;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, RS_BSS_18B8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 576;
    R(10) = gm_u32(R(29) + 516);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 528);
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
    BL(0x8091C954u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, RS_DATA_BCB4);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80920000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 13680;
    R(10) = gm_u32(sp + 56);
    R(5) = R(28) + 4;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x8091C9BCu, __register_global_object_8076D820);
    R(3) = R(29) + 540;
    R(6) = R(29) + 552;
    R(5) = R(29) + 564;
    NV_R(27, gm_u32(R(29) + 540));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 616;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 552);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 564);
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
    BL(0x8091CA1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 13680;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 64;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8091CA78u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x8091CB80: the profile's build (WORLD_9_DEMO): new dScWorld9DeMo_c */
static void w9_build(GM_CTX) {
    I2_FN(0x8091CB80u);
    R(3) = 472;
    BL(0x8091CB94u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8091CBA0u, hle_fn_2_1AF8A0);
    }
}

/* 0x8091CBB0: the scene's draw (set as the draw hook): its layouts, 3D scene and effects (by use) */
static void w9_drawScene(GM_CTX) {
    I2_FN(0x8091CBB0u);
    BL(0x8091CBC4u, hle_SetupLYTDrawing__Fv);
    BL(0x8091CBC8u, hle_fn_800067B0);
    BL(0x8091CBCCu, GXDrawDone_801C4EA0);
    BL(0x8091CBD0u, hle_RemoveAllFromScnRoot__Fv);
    BL(0x8091CBD4u, hle_Reset3DState__Fv);
    R(3) = 1;
    BL(0x8091CBDCu, hle_SetCurrentCameraID__Fi);
    BL(0x8091CBE0u, hle_DoSpecialDrawing1__Fv);
    R(3) = 1;
    BL(0x8091CBE8u, hle_LinkScene__Fi);
    R(3) = 1;
    BL(0x8091CBF0u, hle_SceneCalcWorld__Fi);
    R(3) = 1;
    BL(0x8091CBF8u, hle_SceneCameraStuff__Fi);
    BL(0x8091CBFCu, hle_CalcMaterial__Fv);
    BL(0x8091CC00u, hle_DrawOpa__Fv);
    BL(0x8091CC04u, hle_DrawXlu__Fv);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24708);
    R(0) = gm_u8(R(3) + 2812);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, 0);
        for (;;) {
            R(4) = R(31) + 11;
            R(3) = 0;
            BL(0x8091CC28u, hle_RenderEffects__Fii);
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 4) >= 0) break;
            GM_LOOP();
        }
        NV_R(31, 0);
        for (;;) {
            R(4) = R(31) + 7;
            R(3) = 0;
            BL(0x8091CC44u, hle_RenderEffects__Fii);
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 4) >= 0) break;
            GM_LOOP();
        }
    }
    BL(0x8091CC54u, hle_fn_800067C0);
    BL(0x8091CC58u, hle_ClearLayoutDrawList__Fv);
    R(3) = 1;
    BL(0x8091CC60u, hle_UnlinkScene__Fi);
    R(3) = 0;
    BL(0x8091CC68u, hle_SetCurrentCameraID__Fi);
}

/* 0x8091CC80: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8098BD08) (by use) */
static void w9_stateIfBD08_dtor(GM_CTX) {
    I2_FN(0x8091CC80u);
    R(3) = 666;
    BL(0x8091CC94u, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 689;
    BL(0x8091CCACu, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 690;
    BL(0x8091CCC4u, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 704;
    BL(0x8091CCDCu, hle_fn_8008F620);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8091CD00: the scene's sounds loaded (dAudio::loadSceneSnd) (by use) */
static void w9_loadSound(GM_CTX) {
    I2_FN(0x8091CD00u);
    BL(0x8091CD10u, hle_loadSceneSnd__6dAudioFv);
    R(3) = 1;
}

/* 0x8091CD30: probably the scene's effect resources loaded (fn_80092FD0 ..) (by use) */
static void w9_loadEffects(GM_CTX) {
    I2_FN(0x8091CD30u);
    R(3) = 1;
    R(4) = 0;
    NV_R(31, 0x80430000u);
    R(5) = gm_u32(MHEAP_ARCHIVEHEAP);
    BL(0x8091CD58u, hle_fn_80092FD0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(5) = gm_u32(R(31) - 23476);
    R(3) = 1;
    R(4) = 0;
    BL(0x8091CD7Cu, hle_fn_800930A0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(5) = R(3);
    R(4) = R(30);
    R(3) = 1;
    BL(0x8091CD9Cu, hle_fn_80093440);
    R(3) = 1;
}

/* 0x8091CDC0: the scene's archives queued (QueueArcLoad) (by use) */
static void w9_queueArcs(GM_CTX) {
    I2_FN(0x8091CDC0u);
    gptr sp = gm_frame_sp;
    R(3) = 0x80430000u;
    NV_R(31, W9_PROFILE);
    NV_R(29, 0);
    NV_R(30, gm_u32(D_8042A038));
    for (;;) {
        R(3) = sp + 8;
        R(5) = R(31) + 8;
        R(6) = R(29) + 1;
        R(4) = 6;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8091CE04u, snprintf_802E16E8);
        R(3) = R(30);
        R(4) = R(31) + 16;
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x8091CE18u, hle_QueueArcLoad);
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 8) > 0) break;
        GM_LOOP();
    }
    R(3) = R(30);
    R(4) = R(31) + 16;
    R(5) = R(31) + 28;
    R(6) = 0;
    BL(0x8091CE38u, hle_QueueArcLoad);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8091CE60: whether its archives and sounds are in (EnsureAllArcsAreLoaded, dAudio::isLoadedSceneSnd) (by use) */
static void w9_arcsLoaded(GM_CTX) {
    I2_FN(0x8091CE60u);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(3) = R(3) + 4;
    BL(0x8091CE7Cu, hle_EnsureAllArcsAreLoaded);
    if (CMPS(R(3), 0) == 0) {
        BL(0x8091CE88u, hle_isLoadedSceneSnd__6dAudioFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x8091CEB0: the scene's children created (fBase_c::createChild) (by use) */
static void w9_createChildren(GM_CTX) {
    I2_FN(0x8091CEB0u);
    R(5) = 0;
    R(6) = 0;
    NV_R(31, R(3));
    R(3) = 689;
    R(4) = R(31);
    BL(0x8091CEE0u, hle__Z20CreateParentedObjectsPvic);
    NV_R(30, R(3));
    R(4) = R(31);
    R(3) = 690;
    R(5) = 0;
    R(6) = 0;
    BL(0x8091CEF8u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 184, R(30));
    NV_R(29, 0);
    gm_set_u32(R(31) + 188, R(3));
    gm_set_u32(R(30) + 620, R(3));
    for (;;) {
        R(4) = R(31);
        R(5) = R(29);
        R(3) = 666;
        R(6) = 0;
        R(7) = 0;
        BL(0x8091CF20u, hle__Z17CreateChildObjectsPviii);
        NV_R(29, R(29) + 1);
        gm_set_u32(R(30) + 584, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(29), 8);
        NV_R(30, R(30) + 4);
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    R(4) = R(31);
    R(3) = 704;
    R(5) = 0;
    R(6) = 0;
    BL(0x8091CF48u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 192, R(3));
    R(4) = R(31);
    R(3) = 719;
    R(5) = 0;
    R(6) = 0;
    BL(0x8091CF60u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 196, R(3));
    R(3) = 1;
}

/* 0x8091CF90: whether the scene's children (+ 184 .. + 192) are loaded (by use) */
static void w9_childrenLoaded(GM_CTX) {
    R(4) = gm_u32(R(3) + 184);
    R(5) = gm_u32(R(3) + 188);
    R(0) = gm_u8(R(4) + 690);
    R(3) = gm_u32(R(3) + 192);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(5) + 552);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(3) + 660);
            if (CMPS(R(0), 0) != 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x8091CFD0: whether its children are all created (fBase_c::hasUninitialisedProcesses) (by use) */
static void w9_childrenReady(GM_CTX) {
    I2_FN(0x8091CFD0u);
    BL(0x8091CFE0u, hle_hasUninitialisedProcesses__7fBase_cFv);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8091D000: whether the scene's sounds are in (dAudio::isLoadedSceneSnd) (by use) */
static void w9_soundLoaded(GM_CTX) {
    I2_FN(0x8091D000u);
    BL(0x8091D010u, hle_isLoadedSceneSnd__6dAudioFv);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8091D030: the scene's draw put in the draw hook (0x8042A058) (by use) */
static void w9_setDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = gm_u32(DGRAPH_C_MS_INSTANCE);
    R(5) = FN_W9_DRAWSCENE;
    R(3) = 1;
    gm_set_u32(R(4) + 0, R(5));
}

/* 0x8091D050: dScWorld9DeMo_c::dScWorld9DeMo_c (by use: the build's constructor, the vtable 0x8098BDA8) */
static void w9_ctor(GM_CTX) {
    I2_FN(0x8091D050u);
    NV_R(31, W9_RO_DE50);
    NV_R(30, R(3));
    BL(0x8091D074u, hle___ct__8dScene_cFv);
    R(3) = W9_VTABLE;
    R(10) = W9_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = W9_STATE_FCT_VT;
    R(7) = W9_STATE_VT;
    R(0) = 0;
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(5) = R(30) + 124;
    R(4) = R(30) + 120;
    R(3) = R(30) + W9_STATE_MGR;
    gm_set_u32(R(30) + W9_STATE, R(10));
    R(6) = W9_SID_FADEINENDWAIT;
    gm_set_u32(R(30) + 120, R(9));
    gm_set_u32(R(30) + 124, R(8));
    gm_set_u32(R(30) + 128, R(7));
    gm_set_u32(R(30) + 132, R(30));
    gm_set_u32(R(30) + 136, R(0));
    BL(0x8091D0D4u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = W9_VTABLE2;
    gm_set_u32(R(30) + W9_STATE, R(3));
    R(3) = R(30) + 176;
    R(4) = W9_DATA_BD10;
    R(5) = 10;
    BL(0x8091D0F4u, hle_setup__13FunctionChainFPPFPv_bUs);
    R(3) = R(30) + 212;
    BL(0x8091D0FCu, hle___ct__Q23EGG12ProjectOrthoFv);
    LFS(2, R(31) + 0);
    LFS(1, R(31) + 4);
    R(4) = D_80350078;
    LFS(0, R(31) + 8);
    R(3) = R(30) + 444;
    gm_set_u32(R(30) + 308, R(4));
    STFS(R(30) + 408, 2);
    STFS(R(30) + 412, 1);
    STFS(R(30) + 416, 2);
    STFS(R(30) + 420, 2);
    STFS(R(30) + 424, 2);
    STFS(R(30) + 428, 2);
    STFS(R(30) + 432, 2);
    STFS(R(30) + 436, 0);
    STFS(R(30) + 440, 2);
    BL(0x8091D140u, hle_fn_802BFF30);
    LFS(1, R(31) + 12);
    R(0) = R(30) + 176;
    LFS(0, R(31) + 16);
    R(4) = 0x809A0000u;
    STFS(R(30) + 284, 1);
    R(3) = R(30);
    STFS(R(30) + 288, 0);
    gm_set_u32(R(30) + 112, R(0));
    gm_set_u32(W9_BSS_1938, R(30));
}

/* 0x8091D180: sFState_c<dScWorld9DeMo_c>'s destructor (this, flags; vtable 0x8098BE70) (by use) */
static void w9_state_dtor(GM_CTX) {
    I2_FN(0x8091D180u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8091D1A8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8091D1C0: sFStateFct_c<dScWorld9DeMo_c>'s destructor (this, flags; vtable 0x8098BE58) (by use) */
static void w9_stateFct_dtor(GM_CTX) {
    I2_FN(0x8091D1C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8091D1E8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8091D200: dStateMgr_c<dScWorld9DeMo_c>'s destructor (this, flags; vtable 0x8098BE28) (by use) */
static void w9_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8091D200u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8091D234u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8091D244u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8091D260: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void w9_sw_dtor(GM_CTX) {
    I2_FN(0x8091D260u);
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
            BL(0x8091D298u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8091D2A8u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x8091D2D0: dScWorld9DeMo_c::dtor (vtable 0x8098BDA8 + 0x48) */
static void w9_dtor(GM_CTX) {
    I2_FN(0x8091D2D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(4) = a_ + 0x74u; ctx->xer_ca = R(4) < a_; }
    CR0(ctx, R(4));
    R(3) = 0x809A0000u;
    R(0) = 0;
    gm_set_u32(W9_BSS_1938, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(4); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8091D31Cu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x8091D328u, hle___dt__8dScene_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8091D338u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8091D360: dScWorld9DeMo_c::create (vtable 0x8098BDA8 + 0x8) */
static void w9_create(GM_CTX) {
    I2_FN(0x8091D360u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(3) = 0;
    BL(0x8091D384u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(0) = 255;
    gm_set_u32(sp + 8, R(0));
    R(3) = sp + 8;
    BL(0x8091D394u, hle_fn_800E4850);
    R(3) = 0;
    BL(0x8091D39Cu, hle_fn_8016F430);
    R(3) = R(29);
    BL(0x8091D3A4u, hle_fn_2_1B0720);
    R(3) = 0x80430000u;
    NV_R(31, 0);
    R(3) = gm_u32(R(3) - 24708);
    gm_set_u8(R(3) + 2812, (uint8_t)R(31));
    BL(0x8091D3B8u, hle_fn_80102F10);
    R(3) = 0x80430000u;
    R(4) = -1;
    R(3) = gm_u32(R(3) - 24512);
    BL(0x8091D3C8u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(30, R(3));
    R(4) = 8;
    R(5) = 1;
    BL(0x8091D3D8u, hle_fn_800CE350);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(29) + 208, (uint8_t)R(0));
    } else {
        gm_set_u8(R(29) + 208, (uint8_t)R(31));
    }
    R(3) = R(30);
    R(4) = 8;
    R(5) = 1;
    BL(0x8091D400u, hle_fn_800CE360);
    R(6) = 0x80350000u;
    { uint32_t ea_ = R(6) + 20064; R(3) = ld32(base, ea_); R(6) = ea_; }
    R(0) = 5;
    R(4) = PY_REST;
    R(5) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = gm_u32(R(4) + R(5));
    if (CMPS(R(3), 5) < 0) {
        gm_set_u32(R(4) + R(5), R(0));
    }
    R(3) = gm_u32(R(6) + 4);
    R(5) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = gm_u32(R(4) + R(5));
    if (CMPS(R(3), 5) < 0) {
        gm_set_u32(R(4) + R(5), R(0));
    }
    R(3) = gm_u32(R(6) + 8);
    R(5) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = gm_u32(R(4) + R(5));
    if (CMPS(R(3), 5) < 0) {
        gm_set_u32(R(4) + R(5), R(0));
    }
    R(3) = gm_u32(R(6) + 12);
    R(5) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = gm_u32(R(4) + R(5));
    if (CMPS(R(3), 5) < 0) {
        gm_set_u32(R(4) + R(5), R(0));
    }
    R(3) = 1;
    BL(0x8091D478u, VIEnableDimming_801BE2F0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8091D4A0: dScWorld9DeMo_c::preExecute (vtable 0x8098BDA8 + 0x24) */
static void w9_preExecute(GM_CTX) {
    I2_FN(0x8091D4A0u);
    BL(0x8091D4B0u, hle_beforeExecute__8dScene_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8091D4C4u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8091D4E0: dScWorld9DeMo_c::execute (vtable 0x8098BDA8 + 0x20) */
static void w9_execute(GM_CTX) {
    I2_FN(0x8091D4E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8091D4F8u, hle_fn_2_1B0790);
    R(12) = gm_u32(R(31) + W9_STATE);
    R(3) = R(31) + W9_STATE;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091D50Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23956);
    BL(0x8091D518u, hle_fn_801031B0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8091D530: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BDA8 + 0x60) */
static void w9_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091D540: dScWorld9DeMo_c::initializeState_FadeInEndWait (its StateID's, sinit) */
static void w9_initializeState_FadeInEndWait(GM_CTX) {
    R(5) = 0x80430000u;
    R(7) = gm_u32(INFO_P);
    R(6) = 1;
    R(5) = gm_u32(R(3) + 184);
    R(4) = DINFO_C_M_STARTGAMEINFO;
    gm_set_u8(R(5) + 691, (uint8_t)R(6));
    R(5) = gm_u32(R(5) + 620);
    gm_set_u8(R(5) + 553, (uint8_t)R(6));
    R(5) = gm_u32(R(3) + 184);
    gm_set_u8(R(5) + 695, (uint8_t)R(6));
    R(3) = gm_u32(R(3) + 184);
    R(0) = gm_u8(R(4) + 12);
    gm_set_u32(R(3) + 636, R(0));
    gm_set_u8(R(7) + 2812, (uint8_t)R(6));
}

/* 0x8091D580: dScWorld9DeMo_c::executeState_FadeInEndWait (its StateID's, sinit) */
static void w9_executeState_FadeInEndWait(GM_CTX) {
    I2_FN(0x8091D580u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(FADER_P);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091D5ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + W9_STATE);
        R(3) = R(31) + W9_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = W9_SID_WORLD9ONSTAGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8091D5D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8091D5F0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BDA8 + 0x68) */
static void w9_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091D600: dScWorld9DeMo_c::finalizeState_FadeInEndWait (its StateID's, sinit) */
static void w9_finalizeState_FadeInEndWait(GM_CTX) {
    return;
}

/* 0x8091D610: dScWorld9DeMo_c::initializeState_World9OnStageAnimeEndWait (its StateID's, sinit) */
static void w9_initializeState_World9OnStageAnimeEndWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 184);
    R(0) = 1;
    gm_set_u8(R(3) + 696, (uint8_t)R(0));
}

/* 0x8091D620: dScWorld9DeMo_c::executeState_World9OnStageAnimeEndWait (its StateID's, sinit) */
static void w9_executeState_World9OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x8091D620u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 184);
    R(0) = gm_u8(R(4) + 696);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 208);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = W9_SID_SAVEWINDOWOPEN;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8091D668u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            BL(0x8091D670u, hle_GetInstance__Q24dHbm8Manage_cFv);
            R(0) = gm_u32(R(3) + 472);
            R(0) = R(0) | 0x20u;
            gm_set_u32(R(3) + 472, R(0));
            BL(0x8091D680u, hle_GetInstance__Q26dReset8Manage_cFv);
            R(4) = 1;
            BL(0x8091D688u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
            R(12) = gm_u32(R(31) + W9_STATE);
            R(3) = R(31) + W9_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = W9_SID_NOWSAVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x8091D6A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x8091D6C0: dScWorld9DeMo_c::finalizeState_World9OnStageAnimeEndWait (its StateID's, sinit) */
static void w9_finalizeState_World9OnStageAnimeEndWait(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 0;
    R(3) = gm_u32(R(3) - 24708);
    gm_set_u8(R(3) + 2812, (uint8_t)R(0));
}

/* 0x8091D6E0: dScWorld9DeMo_c::initializeState_SaveWindowOpen (its StateID's, sinit) */
static void w9_initializeState_SaveWindowOpen(GM_CTX) {
    R(4) = gm_u32(R(3) + 192);
    R(0) = 1;
    gm_set_u32(R(4) + 652, R(0));
    R(3) = gm_u32(R(3) + 192);
    gm_set_u8(R(3) + 661, (uint8_t)R(0));
}

/* 0x8091D700: dScWorld9DeMo_c::executeState_SaveWindowOpen (its StateID's, sinit) */
static void w9_executeState_SaveWindowOpen(GM_CTX) {
    R(4) = gm_u32(R(3) + 192);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + W9_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = W9_SID_SAVEBUTTONSELECT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091D728: (empty; no StateID or vtable here refers to it) (by use) */
static void w9_noop_1d728(GM_CTX) {
    return;
}

/* 0x8091D730: dScWorld9DeMo_c::finalizeState_SaveWindowOpen (its StateID's, sinit) */
static void w9_finalizeState_SaveWindowOpen(GM_CTX) {
    return;
}

/* 0x8091D740: dScWorld9DeMo_c::initializeState_SaveButtonSelect (its StateID's, sinit) */
static void w9_initializeState_SaveButtonSelect(GM_CTX) {
    return;
}

/* 0x8091D750: dScWorld9DeMo_c::executeState_SaveButtonSelect (its StateID's, sinit) */
static void w9_executeState_SaveButtonSelect(GM_CTX) {
    I2_FN(0x8091D750u);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 192);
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
                { ctx->lr = 0x8091D7D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(31) + 192);
                    R(4) = 1;
                    gm_set_u8(R(3) + 662, (uint8_t)R(4));
                    R(3) = gm_u32(R(31) + 192);
                    R(0) = gm_u32(R(3) + 644);
                    if (CMPS(R(0), 1) != 0) {
                        gm_set_u8(R(3) + 666, (uint8_t)R(4));
                        BL(0x8091D804u, hle_GetInstance__Q24dHbm8Manage_cFv);
                        R(0) = gm_u32(R(3) + 472);
                        R(0) = R(0) | 0x20u;
                        gm_set_u32(R(3) + 472, R(0));
                        BL(0x8091D814u, hle_GetInstance__Q26dReset8Manage_cFv);
                        R(4) = 1;
                        BL(0x8091D81Cu, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
                    }
                    R(12) = gm_u32(R(31) + W9_STATE);
                    R(3) = R(31) + W9_STATE;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = W9_SID_SAVEWINDOWCLOSE;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8091D838u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(3) = 0;
                    BL(0x8091D844u, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
                    if (CMPS(R(3), 0) != 0) {
                        R(5) = gm_u32(R(31) + 192);
                        R(0) = 1;
                        R(3) = R(31) + W9_STATE;
                        gm_set_u8(R(5) + 665, (uint8_t)R(0));
                        R(4) = W9_SID_SAVEWINDOWCLOSE;
                        R(5) = gm_u32(R(31) + 192);
                        gm_set_u32(R(5) + 644, R(0));
                        R(12) = gm_u32(R(31) + W9_STATE);
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8091D87Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x8091D890: dScWorld9DeMo_c::finalizeState_SaveButtonSelect (its StateID's, sinit) */
static void w9_finalizeState_SaveButtonSelect(GM_CTX) {
    return;
}

/* 0x8091D8A0: dScWorld9DeMo_c::initializeState_SaveWindowClose (its StateID's, sinit) */
static void w9_initializeState_SaveWindowClose(GM_CTX) {
    return;
}

/* 0x8091D8B0: dScWorld9DeMo_c::executeState_SaveWindowClose (its StateID's, sinit) */
static void w9_executeState_SaveWindowClose(GM_CTX) {
    R(4) = gm_u32(R(3) + 192);
    R(0) = gm_u8(R(4) + 661);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(4) + 644);
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = W9_SID_NEXTSCENEWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = W9_SID_NOWSAVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091D8FC: (empty; no StateID or vtable here refers to it) (by use) */
static void w9_noop_1d8fc(GM_CTX) {
    return;
}

/* 0x8091D900: dScWorld9DeMo_c::finalizeState_SaveWindowClose (its StateID's, sinit) */
static void w9_finalizeState_SaveWindowClose(GM_CTX) {
    return;
}

/* 0x8091D910: dScWorld9DeMo_c::initializeState_NowSave (its StateID's, sinit) */
static void w9_initializeState_NowSave(GM_CTX) {
    I2_FN(0x8091D910u);
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(SAVE_MNG_P));
    R(3) = R(31);
    BL(0x8091D930u, hle_fn_800E1690);
    R(3) = R(31);
    BL(0x8091D938u, hle_calcCRC__10dSaveMng_cFv);
    R(3) = R(31);
    BL(0x8091D940u, hle_startNandSave__10dSaveMng_cFv);
}

/* 0x8091D960: dScWorld9DeMo_c::executeState_NowSave (its StateID's, sinit) */
static void w9_executeState_NowSave(GM_CTX) {
    I2_FN(0x8091D960u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    BL(0x8091D980u, hle_isNandBusy__10dSaveMng_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24648);
        R(0) = gm_u32(R(3) + 120);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + W9_STATE);
            R(3) = R(31) + W9_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = W9_SID_SAVEERROR;
            ctx->ctr = R(12);
            { ctx->lr = 0x8091D9B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + W9_STATE);
            R(3) = R(31) + W9_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = W9_SID_SAVEENDWINDOWONSTAGE;
            ctx->ctr = R(12);
            { ctx->lr = 0x8091D9D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x8091D9F0: dScWorld9DeMo_c::finalizeState_NowSave (its StateID's, sinit) */
static void w9_finalizeState_NowSave(GM_CTX) {
    return;
}

/* 0x8091DA00: dScWorld9DeMo_c::initializeState_SaveEndWindowOnStage (its StateID's, sinit) */
static void w9_initializeState_SaveEndWindowOnStage(GM_CTX) {
    R(0) = gm_u8(R(3) + 208);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(3) + 192);
        R(0) = 2;
        gm_set_u32(R(4) + 652, R(0));
    } else {
        R(4) = gm_u32(R(3) + 192);
        R(0) = 22;
        gm_set_u32(R(4) + 652, R(0));
    }
    R(3) = gm_u32(R(3) + 192);
    R(0) = 1;
    gm_set_u8(R(3) + 661, (uint8_t)R(0));
}

/* 0x8091DA40: dScWorld9DeMo_c::executeState_SaveEndWindowOnStage (its StateID's, sinit) */
static void w9_executeState_SaveEndWindowOnStage(GM_CTX) {
    I2_FN(0x8091DA40u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 192);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) == 0) {
        BL(0x8091DA68u, hle_GetInstance__Q24dHbm8Manage_cFv);
        R(0) = gm_u32(R(3) + 472);
        R(0) = R(0) & 0xFFFFFFDFu;
        gm_set_u32(R(3) + 472, R(0));
        BL(0x8091DA78u, hle_GetInstance__Q26dReset8Manage_cFv);
        R(4) = 0;
        BL(0x8091DA80u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
        R(3) = 0x80430000u;
        R(4) = 2304;
        R(3) = gm_u32(R(3) - 23448);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x8091DA9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + W9_STATE);
            R(3) = R(31) + W9_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = W9_SID_SAVEENDANIMEWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x8091DAC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x8091DAE0: dScWorld9DeMo_c::finalizeState_SaveEndWindowOnStage (its StateID's, sinit) */
static void w9_finalizeState_SaveEndWindowOnStage(GM_CTX) {
    return;
}

/* 0x8091DAF0: dScWorld9DeMo_c::initializeState_SaveEndAnimeWait (its StateID's, sinit) */
static void w9_initializeState_SaveEndAnimeWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 192);
    R(0) = 1;
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x8091DB00: dScWorld9DeMo_c::executeState_SaveEndAnimeWait (its StateID's, sinit) */
static void w9_executeState_SaveEndAnimeWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 192);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + W9_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = W9_SID_NEXTSCENEWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091DB28: (empty; no StateID or vtable here refers to it) (by use) */
static void w9_noop_1db28(GM_CTX) {
    return;
}

/* 0x8091DB30: dScWorld9DeMo_c::finalizeState_SaveEndAnimeWait (its StateID's, sinit) */
static void w9_finalizeState_SaveEndAnimeWait(GM_CTX) {
    return;
}

/* 0x8091DB40: dScWorld9DeMo_c::initializeState_SaveError (its StateID's, sinit) */
static void w9_initializeState_SaveError(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24648);
    R(0) = 1;
    R(4) = gm_u32(R(4) - 23848);
    R(3) = gm_u32(R(3) + 120);
    gm_set_u8(R(4) + 2959, (uint8_t)R(0));
    gm_set_u32(R(4) + 2896, R(3));
}

/* 0x8091DB70: dScWorld9DeMo_c::executeState_SaveError (its StateID's, sinit) */
static void w9_executeState_SaveError(GM_CTX) {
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
    { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = W9_SID_NEXTSCENEWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091DBCC: (empty; no StateID or vtable here refers to it) (by use) */
static void w9_noop_1dbcc(GM_CTX) {
    return;
}

/* 0x8091DBD0: dScWorld9DeMo_c::finalizeState_SaveError (its StateID's, sinit) */
static void w9_finalizeState_SaveError(GM_CTX) {
    return;
}

/* 0x8091DBE0: dScWorld9DeMo_c::initializeState_NextSceneWait (its StateID's, sinit) */
static void w9_initializeState_NextSceneWait(GM_CTX) {
    R(3) = 0;
    R(4) = 0;
    hle_startTitle__17dScRestartCrsin_cFUcb(ctx, base); return;
}

/* 0x8091DBF0: dScWorld9DeMo_c::executeState_NextSceneWait (its StateID's, sinit) */
static void w9_executeState_NextSceneWait(GM_CTX) {
    return;
}

/* 0x8091DC00: dScWorld9DeMo_c::finalizeState_NextSceneWait (its StateID's, sinit) */
static void w9_finalizeState_NextSceneWait(GM_CTX) {
    return;
}

/* 0x8091DC10: dScWorld9DeMo_c::draw (vtable 0x8098BDA8 + 0x2C) */
static void w9_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x8091DC20: the draw hook (0x8042A058) cleared (by use) */
static void w9_clearDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 0;
    R(3) = gm_u32(R(3) - 24744);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x8091DC40: dScWorld9DeMo_c::doDelete (vtable 0x8098BDA8 + 0x14) */
static void w9_doDelete(GM_CTX) {
    I2_FN(0x8091DC40u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(4) = 1;
    NV_R(30, gm_u32(D_8042A038));
    BL(0x8091DC68u, hle_fn_2_1B0780);
    R(3) = 666;
    BL(0x8091DC70u, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 689;
    BL(0x8091DC88u, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 690;
    BL(0x8091DCA0u, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 704;
    BL(0x8091DCB8u, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    BL(0x8091DCCCu, hle_CleanUpEffectThings__Fv);
    R(3) = 1;
    BL(0x8091DCD4u, hle_FreeEffects__Fi);
    R(3) = 1;
    BL(0x8091DCDCu, hle_FreeBreff__Fi);
    R(3) = 1;
    BL(0x8091DCE4u, hle_FreeBreft__Fi);
    NV_R(29, 0);
    NV_R(31, 0x80990000u);
    for (;;) {
        R(3) = sp + 8;
        R(5) = R(31) - 17168;
        R(6) = R(29) + 1;
        R(4) = 6;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8091DD04u, snprintf_802E16E8);
        R(3) = R(30) + 4;
        R(4) = sp + 8;
        BL(0x8091DD10u, hle_DVD_FreeFile__FPvPc);
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 8) > 0) break;
        GM_LOOP();
    }
    R(3) = R(30) + 4;
    R(4) = W9_DATA_BD04;
    BL(0x8091DD2Cu, hle_DVD_FreeFile__FPvPc);
    BL(0x8091DD30u, hle_fn_80103090);
    R(3) = 1;
}

/* 0x8091DD50: the scene's light (GetSceneLightInfo; its blight / blmap from the arc) (by use) */
static void w9_loadLight(GM_CTX) {
    I2_FN(0x8091DD50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(3) = 0x80430000u;
    NV_R(31, W9_PROFILE);
    NV_R(25, R(4));
    NV_R(30, gm_u32(D_8042A038));
    R(3) = R(25);
    NV_R(29, R(31) + 80);
    NV_R(28, R(31) + 104);
    NV_R(27, R(31) + 128);
    BL(0x8091DD8Cu, hle_GetSceneLightInfo);
    NV_R(26, R(3));
    R(5) = R(29);
    R(4) = R(31) + 148;
    R(3) = R(30) + 4;
    BL(0x8091DDA0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(26);
    BL(0x8091DDACu, hle_LoadBlight);
    NV_R(29, gm_u32(R(26) + 20));
    R(5) = R(28);
    R(4) = R(31) + 148;
    R(3) = R(30) + 4;
    BL(0x8091DDC0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(29);
    BL(0x8091DDCCu, hle_LoadBlmap);
    R(3) = R(25);
    BL(0x8091DDD4u, hle_VMBASEGetVirtualAddrFromPageInMRAM);
    NV_R(26, R(3));
    R(5) = R(27);
    R(4) = R(31) + 148;
    R(3) = R(30) + 4;
    BL(0x8091DDE8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(26);
    BL(0x8091DDF4u, hle_fn_2_1AC160);
    R(11) = sp + 48;
}

/* 0x8091DE10: the scene's light animation (GetAnmScn, BindAnmScn, AssignAnmScnToLightInfo) (by use) */
static void w9_loadLightAnim(GM_CTX) {
    I2_FN(0x8091DE10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80430000u;
    NV_R(28, R(4));
    NV_R(30, gm_u32(D_8042A038));
    NV_R(27, R(3));
    NV_R(31, W9_PROFILE);
    R(3) = R(28);
    BL(0x8091DE44u, hle_GetSceneLightInfo);
    NV_R(29, R(3));
    R(5) = R(31) + 160;
    R(4) = R(31) + 148;
    R(3) = R(30) + 4;
    BL(0x8091DE58u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 20, R(3));
    R(4) = R(31) + 180;
    R(3) = sp + 20;
    BL(0x8091DE68u, hle_GetAnmScn);
    gm_set_u32(sp + 16, R(3));
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 16;
    BL(0x8091DE7Cu, hle_BindAnmScn);
    R(0) = gm_u32(sp + 16);
    R(4) = 0x80940000u;
    LFS(1, F_0_DE50);
    R(3) = R(29);
    gm_set_u32(sp + 8, R(0));
    R(4) = sp + 8;
    R(5) = -1;
    R(6) = 3;
    BL(0x8091DEA0u, hle_AssignAnmScnToLightInfo);
    if (CMPS(R(28), 1) == 0) {
        R(3) = R(27);
        R(4) = R(28);
        BL(0x8091DEB4u, hle_fn_2_1B05A0);
    }
    R(11) = sp + 48;
}

/* 0x8091DED0: the 3D scene made (MakeScene), its light set up (by use) */
static void w9_makeScene(GM_CTX) {
    I2_FN(0x8091DED0u);
    R(4) = 0x80430000u;
    R(5) = 8;
    R(6) = 2;
    R(7) = 1;
    R(8) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(D_8042AE10);
    R(4) = 36;
    BL(0x8091DF04u, hle_MakeScene);
    R(3) = R(31);
    R(4) = 1;
    BL(0x8091DF10u, hle_fn_2_1B0660);
}

/* 0x8091DF30: the 3D scene freed (FreeScene) (by use) */
static void w9_freeScene(GM_CTX) {
    R(3) = R(4);
    hle__Z9FreeScenei(ctx, base); return;
}

/* 0x8091DF40: the scene's cameras set up (GetCameraByID, the projections, EGG::LookAtCamera) (by use) */
static void w9_setupCamera(GM_CTX) {
    I2_FN(0x8091DF40u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, W9_RO_DE50);
    NV_R(30, R(3));
    R(3) = 1;
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 24, R(0));
    BL(0x8091DF88u, hle_GetCameraByID__Fi);
    NV_R(29, 0x80430000u);
    gm_set_u32(sp + 8, R(3));
    R(3) = gm_u32(VIDEO_P);
    { uint32_t ea_ = (R(31) + 24); FU(1) = ld64(base, ea_); }
    R(3) = gm_u32(R(3) + 0);
    LFS(30, R(31) + 0);
    R(0) = ld16(base, (R(3) + 6));
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    BL(0x8091DFB4u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(29) - 23424);
        { uint32_t ea_ = (R(31) + 24); FU(1) = ld64(base, ea_); }
        R(3) = gm_u32(R(3) + 0);
        R(0) = ld16(base, (R(3) + 4));
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(4, F(0) - F(1));
    } else {
        R(3) = gm_u32(R(29) - 23424);
        R(4) = 0x80430000u;
        { uint32_t ea_ = (R(31) + 24); FU(1) = ld64(base, ea_); }
        R(3) = gm_u32(R(3) + 0);
        LFS(2, R(4) - 30896);
        R(0) = ld16(base, (R(3) + 4));
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        FS(1, F(0) * F(2));
        BL(0x8091E008u, __cvt_fp2unsigned_802DCC4C);
        gm_set_u32(sp + 28, R(3));
        { uint32_t ea_ = (R(31) + 24); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(4, F(0) - F(1));
    }
    FU(1) = FU(31);
    R(3) = R(30) + 212;
    FU(2) = FU(30);
    FU(3) = FU(30);
    BL(0x8091E02Cu, hle_setVolume__Q23EGG12ProjectOrthoFffff);
    R(3) = 0x80430000u;
    LFS(1, R(31) + 0);
    R(4) = gm_u32(VIDEO_P);
    R(3) = R(30) + 444;
    { uint32_t ea_ = (R(31) + 24); FU(4) = ld64(base, ea_); }
    FU(2) = FU(1);
    R(5) = gm_u32(R(4) + 0);
    R(4) = ld16(base, (R(5) + 4));
    R(0) = ld16(base, (R(5) + 6));
    gm_set_u32(sp + 20, R(4));
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 16; FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(3, F(3) - F(4));
    FS(4, F(0) - F(4));
    BL(0x8091E06Cu, hle_fn_802BFFF0);
    LFS(2, R(31) + 0);
    R(3) = R(30) + 444;
    LFS(1, R(31) + 20);
    R(4) = sp + 8;
    LFS(0, R(31) + 8);
    STFS(R(30) + 408, 2);
    STFS(R(30) + 412, 2);
    STFS(R(30) + 416, 1);
    STFS(R(30) + 420, 2);
    STFS(R(30) + 424, 2);
    STFS(R(30) + 428, 2);
    STFS(R(30) + 432, 2);
    STFS(R(30) + 436, 0);
    STFS(R(30) + 440, 2);
    BL(0x8091E0A8u, hle_fn_802C0150);
    R(12) = gm_u32(R(30) + 212);
    R(3) = R(30) + 212;
    R(4) = sp + 8;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091E0C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 308);
    R(3) = R(30) + 308;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091E0D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 308;
    R(4) = sp + 8;
    BL(0x8091E0E0u, hle_assignToNW4RCamera__Q23EGG12LookAtCameraFRQ34nw4r3g3d6Camera);
}

/* 0x8091E110: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void w9_stateFct_build(GM_CTX) {
    I2_FN(0x8091E110u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091E140u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8091E170: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void w9_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8091E180: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void w9_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091E1A0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void w9_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091E1C0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void w9_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091E1E0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BDA8 + 0x5C) */
static void w9_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091E1F0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BDA8 + 0x64) */
static void w9_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091E200: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BDA8 + 0x6C) */
static void w9_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091E210: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BDA8 + 0x70) */
static void w9_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091E220: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BDA8 + 0x74) */
static void w9_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091E230: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BDA8 + 0x78) */
static void w9_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091E240: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098BDA8 + 0x7C) */
static void w9_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091E2E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void w9_sinit(GM_CTX) {
    I2_FN(0x8091E2E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 400;
    NV_R(29, W9_PROFILE);
    R(3) = R(29) + 544;
    NV_R(27, gm_u32(R(29) + 544));
    R(6) = R(29) + 556;
    R(5) = R(29) + 568;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, W9_BSS_1938);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 904;
    R(10) = gm_u32(R(29) + 556);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 568);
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
    BL(0x8091E364u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 356));
    NV_R(30, W9_DATA_C21C);
    R(12) = gm_u32(sp + 360);
    NV_R(31, 0x80920000u);
    R(11) = gm_u32(sp + 364);
    R(4) = R(31) - 5504;
    R(10) = gm_u32(sp + 344);
    R(5) = R(28) + 4;
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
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
    BL(0x8091E3CCu, __register_global_object_8076D820);
    R(3) = R(29) + 580;
    R(6) = R(29) + 592;
    R(5) = R(29) + 604;
    NV_R(27, gm_u32(R(29) + 580));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 944;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 592);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 604);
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
    BL(0x8091E42Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 5504;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x8091E488u, __register_global_object_8076D820);
    R(3) = R(29) + 616;
    R(6) = R(29) + 628;
    R(5) = R(29) + 640;
    NV_R(27, gm_u32(R(29) + 616));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1000;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 628);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 640);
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
    BL(0x8091E4E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 5504;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x8091E544u, __register_global_object_8076D820);
    R(3) = R(29) + 652;
    R(6) = R(29) + 664;
    R(5) = R(29) + 676;
    NV_R(27, gm_u32(R(29) + 652));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1040;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 664);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 676);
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
    BL(0x8091E5A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 5504;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x8091E600u, __register_global_object_8076D820);
    R(3) = R(29) + 688;
    R(6) = R(29) + 700;
    R(5) = R(29) + 712;
    NV_R(27, gm_u32(R(29) + 688));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1084;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 700);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 712);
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
    BL(0x8091E660u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 5504;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x8091E6BCu, __register_global_object_8076D820);
    R(3) = R(29) + 724;
    R(6) = R(29) + 736;
    R(5) = R(29) + 748;
    NV_R(27, gm_u32(R(29) + 724));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1128;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 736);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 748);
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
    BL(0x8091E71Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 5504;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x8091E778u, __register_global_object_8076D820);
    R(3) = R(29) + 760;
    R(6) = R(29) + 772;
    R(5) = R(29) + 784;
    NV_R(27, gm_u32(R(29) + 760));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1164;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 772);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 784);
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
    BL(0x8091E7D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 5504;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x8091E834u, __register_global_object_8076D820);
    R(3) = R(29) + 796;
    R(6) = R(29) + 808;
    R(5) = R(29) + 820;
    NV_R(27, gm_u32(R(29) + 796));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1212;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 808);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 820);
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
    BL(0x8091E894u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 5504;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x8091E8F0u, __register_global_object_8076D820);
    R(3) = R(29) + 832;
    R(6) = R(29) + 844;
    R(5) = R(29) + 856;
    NV_R(27, gm_u32(R(29) + 832));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1256;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(29) + 844);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 856);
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
    BL(0x8091E950u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 5504;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x8091E9ACu, __register_global_object_8076D820);
    R(3) = R(29) + 868;
    R(6) = R(29) + 880;
    R(5) = R(29) + 892;
    NV_R(27, gm_u32(R(29) + 868));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1292;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 592;
    R(10) = gm_u32(R(29) + 880);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 892);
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
    BL(0x8091EA0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 592;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 5504;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 576;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 592, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8091EA68u, __register_global_object_8076D820);
    R(11) = sp + 400;
}

/* 0x8091EB70: the profile's build (AUTO_SELECT): new dScAutoSelect_c */
static void as_build(GM_CTX) {
    I2_FN(0x8091EB70u);
    R(3) = 116;
    BL(0x8091EB88u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8091EB98u, hle___ct__8dScene_cFv);
        R(3) = AS_DATA_C258;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x8091EBC0: the scene's deleting destructor (dScene_c's, then operator delete) (by use) */
static void as_dtor(GM_CTX) {
    I2_FN(0x8091EBC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8091EBECu, hle___dt__8dScene_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8091EBFCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8091EC20: the profile's build (CRSIN): new dScCrsin_c */
static void ci_build(GM_CTX) {
    I2_FN(0x8091EC20u);
    R(3) = 968;
    BL(0x8091EC34u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8091EC40u, hle_fn_2_1B15E0);
    }
}

/* 0x8091EC50: (empty; no StateID or vtable here refers to it) (by use) */
static void ci_noop_1ec50(GM_CTX) {
    hle_RenderAllLayouts__Fv(ctx, base); return;
}

/* 0x8091EC60: probably the stage's archives queued (fn_800DF7D0 with the scene's list, 35 entries) (by use) */
static void ci_queueStage(GM_CTX) {
    I2_FN(0x8091EC60u);
    R(3) = 0x80430000u;
    R(4) = CI_DATA_C4C8;
    R(6) = 35;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = CI_DATA_C43C;
    R(7) = 0;
    BL(0x8091EC90u, hle_fn_800DF7D0);
    R(3) = 1;
}

/* 0x8091ECB0: whether the stage's archives are in (EnsureAllArcsAreLoaded), then hle_fn_800E52D0 (by use) */
static void ci_stageLoaded(GM_CTX) {
    I2_FN(0x8091ECB0u);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(3) = R(3) + 4;
    BL(0x8091ECCCu, hle_EnsureAllArcsAreLoaded);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        BL(0x8091ECE0u, hle_fn_800E52D0);
        R(3) = 1;
    }
}

/* 0x8091ED00: probably whether the stage's sound archive (fn_8015F620 on 0x809A1BB8) is at state 2 (by use) */
static void ci_soundReady(GM_CTX) {
    I2_FN(0x8091ED00u);
    R(4) = 0;
    R(3) = CI_BSS_1BB8;
    BL(0x8091ED1Cu, hle_fn_8015F620);
    R(0) = R(3) - 2;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8091ED40: whether + 176 (fn_4_4F630) is ready (by use) */
static void ci_childReady(GM_CTX) {
    I2_FN(0x8091ED40u);
    R(3) = R(3) + CI_LAYOUT;
    BL(0x8091ED54u, hle_fn_4_4F630);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8091ED70: the scene's draw put in the draw hook (0x8042A058) (by use) */
static void ci_setDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = gm_u32(DGRAPH_C_MS_INSTANCE);
    R(5) = FN_CI_NOOP_1EC50;
    R(3) = 1;
    gm_set_u32(R(4) + 0, R(5));
}

/* 0x8091ED90: dScCrsin_c::dScCrsin_c (by use: the build's constructor, the vtable 0x8098C548) */
static void ci_ctor(GM_CTX) {
    I2_FN(0x8091ED90u);
    NV_R(31, R(3));
    BL(0x8091EDA8u, hle___ct__8dScene_cFv);
    R(3) = CI_VTABLE;
    R(10) = CI_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = CI_STATE_FCT_VT;
    R(7) = CI_STATE_VT;
    R(0) = 0;
    gm_set_u32(R(31) + FB_VTABLE, R(3));
    R(5) = R(31) + 124;
    R(4) = R(31) + 120;
    R(3) = R(31) + CI_STATE_MGR;
    gm_set_u32(R(31) + CI_STATE, R(10));
    R(6) = CI_SID_INITSTAGEPROC;
    gm_set_u32(R(31) + 120, R(9));
    gm_set_u32(R(31) + 124, R(8));
    gm_set_u32(R(31) + 128, R(7));
    gm_set_u32(R(31) + 132, R(31));
    gm_set_u32(R(31) + 136, R(0));
    BL(0x8091EE08u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = R(31) + CI_LAYOUT;
    R(4) = CI_VTABLE2;
    gm_set_u32(R(31) + CI_STATE, R(4));
    BL(0x8091EE1Cu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + 956;
    R(4) = CI_DATA_C4D8;
    R(5) = 3;
    BL(0x8091EE30u, hle_setup__13FunctionChainFPPFPv_bUs);
    R(6) = 0x80370000u;
    R(5) = 14;
    { uint32_t ea_ = R(6) + 16776; st32(base, ea_, R(5)); R(6) = ea_; }
    R(0) = R(31) + 956;
    R(4) = 0x80430000u;
    R(3) = 10;
    gm_set_u32(R(6) + 4, R(5));
    gm_set_u32(R(6) + 8, R(5));
    gm_set_u32(R(6) + 12, R(5));
    gm_set_u32(R(6) + 16, R(5));
    gm_set_u32(R(6) + 20, R(5));
    gm_set_u32(R(6) + 24, R(5));
    gm_set_u32(R(6) + 28, R(5));
    gm_set_u32(R(6) + 32, R(5));
    gm_set_u32(R(6) + 36, R(5));
    gm_set_u32(R(31) + 112, R(0));
    gm_set_u32(D_8042A1B4, R(31));
    BL(0x8091EE78u, hle__Z8WpadShiti);
    R(3) = R(31);
}

/* 0x8091EE90: sFState_c<dScCrsin_c>'s destructor (this, flags; vtable 0x8098C610) (by use) */
static void ci_state_dtor(GM_CTX) {
    I2_FN(0x8091EE90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8091EEB8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8091EED0: sFStateFct_c<dScCrsin_c>'s destructor (this, flags; vtable 0x8098C5F8) (by use) */
static void ci_stateFct_dtor(GM_CTX) {
    I2_FN(0x8091EED0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8091EEF8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8091EF10: dStateMgr_c<dScCrsin_c>'s destructor (this, flags; vtable 0x8098C5C8) (by use) */
static void ci_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8091EF10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8091EF44u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8091EF54u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8091EF70: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void ci_sw_dtor(GM_CTX) {
    I2_FN(0x8091EF70u);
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
            BL(0x8091EFA8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8091EFB8u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x8091EFE0: dScCrsin_c::dtor (vtable 0x8098C548 + 0x48) */
static void ci_dtor(GM_CTX) {
    I2_FN(0x8091EFE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0xB0u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    R(4) = 0x80430000u;
    R(0) = 0;
    gm_set_u32(D_8042A1B4, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        BL(0x8091F020u, hle___dt__Q23m2d13EmbedLayout_cFv);
    }
    { uint32_t a_ = R(30); R(0) = a_ + 0x74u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8091F03Cu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x8091F048u, hle___dt__8dScene_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8091F058u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8091F080: dScCrsin_c::create (vtable 0x8098C548 + 0x8) */
static void ci_create(GM_CTX) {
    I2_FN(0x8091F080u);
    gptr sp = gm_frame_sp;
    R(4) = DINFO_C_M_STARTGAMEINFO;
    NV_R(31, R(3));
    R(0) = gm_u32(R(4) + 8);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        BL(0x8091F0B4u, VIEnableDimming_801BE2F0);
    } else {
        R(4) = 0x80430000u;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        R(3) = gm_u32(DWARNINGMANAGER_C_M_WARN);
        R(0) = R(3) + 1;
        gm_set_u32(DWARNINGMANAGER_C_M_WARN, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 24536);
            BL(0x8091F0DCu, hle_fn_800DBEE0);
        }
        R(3) = 0;
        BL(0x8091F0E4u, VIEnableDimming_801BE2F0);
    }
    R(4) = DINFO_C_M_STARTGAMEINFO;
    R(3) = gm_u8(R(4) + 14);
    R(5) = DSCSTAGE_C_MCDARCNAME;
    R(4) = gm_u8(R(4) + 15);
    BL(0x8091F100u, hle_fn_8008EC90);
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    NV_R(30, 1);
    gm_set_u8(RESCUE_ON, (uint8_t)R(30));
    R(3) = gm_u32(R(3) - 24752);
    BL(0x8091F118u, hle_fn_800B5A60);
    R(3) = 0x80430000u;
    R(0) = 0;
    gm_set_u32(DSCSTAGE_C_M_MINIGAME, R(0));
    R(3) = 0;
    BL(0x8091F12Cu, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(0) = 255;
    gm_set_u32(sp + 8, R(0));
    R(3) = sp + 8;
    BL(0x8091F13Cu, hle_fn_800E4850);
    R(3) = 0x80430000u;
    R(0) = gm_u8(DSCCRSIN_C_M_ISDISPOFF);
    if (CMPS(R(0), 0) != 0) {
        gm_set_u32(R(31) + 952, R(30));
    } else {
        R(0) = 120;
        gm_set_u32(R(31) + 952, R(0));
    }
    R(0) = 0;
    gm_set_u8(R(31) + 912, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x8091F180: dScCrsin_c::preExecute (vtable 0x8098C548 + 0x24) */
static void ci_preExecute(GM_CTX) {
    I2_FN(0x8091F180u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8091F198u, hle__Z20CheckIfWeCantDoStuffv);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(31) + 912);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(31) + 948);
            if (CMPS(R(3), 0) != 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(31) + 948, R(0));
            }
            R(3) = R(31) + CI_LAYOUT;
            BL(0x8091F1C8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 184);
            R(3) = R(31) + CI_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8091F1DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(31);
    BL(0x8091F1E4u, hle_beforeExecute__8dScene_cFv);
    R(0) = (uint32_t)-(int32_t)R(3);
    NV_R(31, gm_u32(sp + 12));
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8091F210: dScCrsin_c::execute (vtable 0x8098C548 + 0x20) */
static void ci_execute(GM_CTX) {
    I2_FN(0x8091F210u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 952);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 952, R(0));
        gm_set_u32(R(3) + 924, R(0));
    }
    { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091F24Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    BL(0x8091F250u, hle__Z20CheckIfWeCantDoStuffv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + CI_LAYOUT;
        BL(0x8091F260u, hle_fn_4_4FA80);
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8091F280: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C548 + 0x60) */
static void ci_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091F290: the draw hook (0x8042A058) cleared (by use) */
static void ci_clearDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 0;
    R(3) = gm_u32(R(3) - 24744);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x8091F2B0: probably the stage's resources freed: its effects (FreeEffects, FreeBreff, FreeBreft), the players' and the course's files (DVD_FreeFile ..) (by use) */
static void ci_freeStage(GM_CTX) {
    I2_FN(0x8091F2B0u);
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_MINIGAME);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 2;
        BL(0x8091F2E4u, hle_FreeEffects__Fi);
        R(3) = 2;
        BL(0x8091F2ECu, hle_FreeBreff__Fi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = 2;
        BL(0x8091F304u, hle_FreeBreft__Fi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    NV_R(29, 0);
    NV_R(30, D_80374188);
    NV_R(31, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(31) - 24040);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        NV_R(28, gm_u32(R(30) + 0));
        R(3) = R(28);
        BL(0x8091F334u, hle_FreeEffects__Fi);
        R(3) = R(28);
        BL(0x8091F33Cu, hle_FreeBreff__Fi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = R(28);
        BL(0x8091F354u, hle_FreeBreft__Fi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        NV_R(30, R(30) + 4);
        NV_R(29, R(29) + 1);
    }
    BL(0x8091F37Cu, hle_fn_80101F50);
    BL(0x8091F380u, hle_getEntryNum__9daPyMng_cFv);
    R(0) = R(3) ^ 0x1u;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(4) = (v_ >> 1); }
    R(0) = R(0) & R(3);
    R(0) = R(4) - R(0);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        BL(0x8091F3A0u, hle_FreeEffects__Fi);
        R(3) = 0;
        BL(0x8091F3A8u, hle_FreeBreff__Fi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = 0;
        BL(0x8091F3C0u, hle_FreeBreft__Fi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    BL(0x8091F3D4u, hle_fn_801020F0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    NV_R(29, gm_u32(D_8042A038));
    R(4) = DSCSTAGE_C_MCDARCNAME;
    R(3) = R(29) + 4;
    BL(0x8091F3FCu, hle_DVD_FreeFile__FPvPc);
    NV_R(28, 0);
    NV_R(30, D_80373DC8);
    NV_R(31, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(31) - 24048);
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(30) + 0);
        R(3) = R(29) + 4;
        BL(0x8091F41Cu, hle_DVD_FreeFile__FPvPc);
        NV_R(30, R(30) + 4);
        NV_R(28, R(28) + 1);
    }
    BL(0x8091F434u, hle_fn_80101DC0);
    NV_R(28, 0);
    NV_R(30, D_80373D88);
    NV_R(31, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(31) - 24052);
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(30) + 0);
        R(3) = R(29) + 4;
        BL(0x8091F454u, hle_DVD_FreeFile__FPvPc);
        NV_R(30, R(30) + 4);
        NV_R(28, R(28) + 1);
    }
    BL(0x8091F46Cu, hle_fn_80101CE0);
    BL(0x8091F470u, hle_fn_8008EBE0);
    R(3) = 1;
}

/* 0x8091F4A0: dScCrsin_c::doDelete (vtable 0x8098C548 + 0x14) */
static void ci_doDelete(GM_CTX) {
    I2_FN(0x8091F4A0u);
    NV_R(31, R(3));
    R(3) = R(3) + CI_LAYOUT;
    BL(0x8091F4BCu, hle_fn_4_4FB70);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(0) = ld16(base, (SCENE_HALF));
    if (CMPU(R(0), 0x5u) != 0) {
        R(3) = R(31);
        BL(0x8091F4E4u, hle_fn_2_1B1DC0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        BL(0x8091F4F8u, hle_fn_2_1B1B00);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = 0x80430000u;
        R(0) = 0;
        gm_set_u32(DSCSTAGE_C_M_GAMEMODE, R(0));
    } else {
        R(3) = 0x80430000u;
        R(0) = 0;
        gm_set_u8(DSCCRSIN_C_M_ISDISPOFF, (uint8_t)R(0));
    }
    R(3) = 1;
}

/* 0x8091F540: dScCrsin_c::draw (vtable 0x8098C548 + 0x2C) */
static void ci_draw(GM_CTX) {
    I2_FN(0x8091F540u);
    R(3) = R(3) + CI_LAYOUT;
    BL(0x8091F554u, hle_fn_4_4FB50);
    R(3) = 1;
}

/* 0x8091F570: whether the archives are all in (EnsureAllArcsAreLoaded) (by use) */
static void ci_arcsLoaded(GM_CTX) {
    I2_FN(0x8091F570u);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(3) = R(3) + 4;
    BL(0x8091F58Cu, hle_EnsureAllArcsAreLoaded);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8091F5B0: dScCrsin_c::initializeState_initStageProc (its StateID's, sinit) */
static void ci_initializeState_initStageProc(GM_CTX) {
    return;
}

/* 0x8091F5C0: dScCrsin_c::finalizeState_initStageProc (its StateID's, sinit) */
static void ci_finalizeState_initStageProc(GM_CTX) {
    return;
}

/* 0x8091F5D0: dScCrsin_c::executeState_initStageProc (its StateID's, sinit) */
static void ci_executeState_initStageProc(GM_CTX) {
    I2_FN(0x8091F5D0u);
    R(6) = 0x80430000u;
    R(4) = CI_DATA_C4E4;
    R(5) = DSCSTAGE_C_MCDARCNAME;
    NV_R(31, R(3));
    R(3) = gm_u32(D_8042A038);
    R(6) = 0;
    BL(0x8091F604u, hle_QueueArcLoad);
    R(12) = gm_u32(R(31) + CI_STATE);
    R(3) = R(31) + CI_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = CI_SID_RESWAITPROC;
    ctx->ctr = R(12);
    { ctx->lr = 0x8091F620u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8091F640: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C548 + 0x68) */
static void ci_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8091F650: dScCrsin_c::initializeState_resWaitProc (its StateID's, sinit) */
static void ci_initializeState_resWaitProc(GM_CTX) {
    return;
}

/* 0x8091F660: dScCrsin_c::finalizeState_resWaitProc (its StateID's, sinit) */
static void ci_finalizeState_resWaitProc(GM_CTX) {
    return;
}

/* 0x8091F670: dScCrsin_c::executeState_resWaitProc (its StateID's, sinit) */
static void ci_executeState_resWaitProc(GM_CTX) {
    I2_FN(0x8091F670u);
    NV_R(31, R(3));
    BL(0x8091F688u, hle_fn_2_1B1DC0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + CI_STATE);
        R(3) = R(31) + CI_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CI_SID_LOADCOURSEPROC;
        ctx->ctr = R(12);
        { ctx->lr = 0x8091F6ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8091F6C0: dScCrsin_c::initializeState_replayResWaitProc (its StateID's, sinit) */
static void ci_initializeState_replayResWaitProc(GM_CTX) {
    return;
}

/* 0x8091F6D0: dScCrsin_c::finalizeState_replayResWaitProc (its StateID's, sinit) */
static void ci_finalizeState_replayResWaitProc(GM_CTX) {
    return;
}

/* 0x8091F6E0: dScCrsin_c::executeState_replayResWaitProc (its StateID's, sinit) */
static void ci_executeState_replayResWaitProc(GM_CTX) {
    I2_FN(0x8091F6E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(4) = 0x80310000u;
    NV_R(24, R(3));
    NV_R(21, R(4) + 23440);
    R(0) = gm_u8(R(21) + 7);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80370000u;
        NV_R(25, 0);
        NV_R(20, R(3) + 16848);
        NV_R(23, 0);
        NV_R(19, 0x80370000u);
        NV_R(18, 0x80370000u);
        NV_R(17, 0x80430000u);
        for (;;) {
            R(3) = R(24) + R(25);
            R(0) = gm_u8(R(3) + 964);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u32(R(20) + R(23));
                if (CMPS(R(0), 0) == 0) {
                    R(3) = gm_u32(R(19) + 31816);
                    R(4) = R(25);
                    BL(0x8091F750u, hle_fn_80101FF0);
                }
                NV_R(22, gm_u32(R(20) + R(23)));
                R(7) = R(25);
                R(5) = gm_u32(R(21) + 8);
                R(3) = sp + 8;
                R(6) = gm_u8(R(21) + 4);
                R(4) = R(18) + 15740;
                BL(0x8091F76Cu, hle_fn_801024A0);
                R(4) = gm_u32(R(17) - 24020);
                R(3) = R(22);
                R(5) = sp + 8;
                BL(0x8091F77Cu, hle_fn_800DDEA0);
                if (CMPS(R(3), 0) == 0) {
                    R(11) = sp + 112;
                    return;
                }
            }
            NV_R(25, R(25) + 1);
            NV_R(23, R(23) + 4);
            if (CMPS(R(25), 4) >= 0) break;
            GM_LOOP();
        }
    }
    NV_R(30, PY_PLAYER_ENTRY);
    NV_R(31, PY_PLAYER_TYPE);
    NV_R(17, PY_PLAYER_MODE);
    NV_R(18, PY_CREATE_ITEM);
    NV_R(20, PY_REST);
    NV_R(27, D_803741D0);
    NV_R(22, PY_COIN);
    NV_R(25, 0);
    NV_R(23, 0);
    NV_R(28, 0x80430000u);
    NV_R(29, 1);
    NV_R(19, 5);
    NV_R(21, 0);
    for (;;) {
        NV_R(26, gm_u32(R(27) + R(23)));
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        int skip_2 = 0;
        if (CR_BIT(ctx, 2)) {
            skip_2 = 1;
        }
        int skip_3 = 0;
        if (!skip_2) {
            R(3) = R(26);
            BL(0x8091F7F8u, hle_fn_800DDF00);
            if (CMPS(R(25), 0) == 0) {
                R(3) = gm_u32(R(26) + 176);
                BL(0x8091F808u, hle_fn_800B2EB0);
                R(4) = gm_u8(R(26) + 205);
                R(3) = gm_u32(R(28) - 24708);
                R(0) = (uint32_t)-(int32_t)R(4);
                R(0) = R(0) | R(4);
                R(0) = rotl32(R(0), 1) & 0x1u;
                gm_set_u8(R(3) + 896, (uint8_t)R(0));
            }
            R(0) = gm_u32(R(26) + 188);
            if (CMPS(R(0), 0) < 0) {
                R(6) = rotl32(R(25), 2) & 0xFFFFFFFCu;
                gm_set_u32(R(30) + R(6), R(21));
                skip_3 = 1;
            }
            if (!skip_3) {
                R(6) = rotl32(R(25), 2) & 0xFFFFFFFCu;
                R(0) = 0;
                gm_set_u32(R(30) + R(6), R(29));
                cr_cmp_s(ctx, 0, (int32_t)R(25), (int32_t)R(0));
                R(4) = gm_u32(R(31) + R(6));
                R(0) = gm_u32(R(26) + 188);
                gm_set_u32(R(31) + R(6), R(0));
                R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(0) = gm_u32(R(26) + 192);
                gm_set_u32(R(17) + R(3), R(0));
                R(5) = gm_u32(R(31) + R(6));
                R(0) = gm_u32(R(26) + 196);
                gm_set_u32(R(18) + R(3), R(0));
                gm_set_u32(R(20) + R(3), R(19));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(31) + 0);
                    if (CMPS(R(0), R(5)) == 0) {
                        gm_set_u32(R(31) + 0, R(4));
                        skip_3 = 1;
                    }
                }
                if (!skip_3) {
                    R(0) = 1;
                    if (CMPS(R(25), R(0)) != 0) {
                        R(0) = gm_u32(R(31) + 4);
                        if (CMPS(R(0), R(5)) == 0) {
                            gm_set_u32(R(31) + 4, R(4));
                            skip_3 = 1;
                        }
                    }
                    if (!skip_3) {
                        R(0) = 2;
                        if (CMPS(R(25), R(0)) != 0) {
                            R(0) = gm_u32(R(31) + 8);
                            if (CMPS(R(0), R(5)) == 0) {
                                gm_set_u32(R(31) + 8, R(4));
                                skip_3 = 1;
                            }
                        }
                        if (!skip_3) {
                            R(0) = 3;
                            if (CMPS(R(25), R(0)) == 0) {
                                skip_3 = 1;
                            }
                            if (!skip_3) {
                                R(0) = gm_u32(R(31) + 12);
                                if (CMPS(R(0), R(5)) != 0) {
                                    skip_3 = 1;
                                }
                                if (!skip_3) {
                                    gm_set_u32(R(31) + 12, R(4));
                                    skip_3 = 1;
                                    if (!skip_3) {
                                        skip_3 = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (!skip_3) {
            R(6) = R(23);
            gm_set_u32(R(30) + R(23), R(21));
        }
        R(0) = gm_u32(R(31) + R(6));
        NV_R(25, R(25) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
        NV_R(23, R(23) + 4);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(22) + R(0), R(21));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 0x80430000u;
    R(0) = 0;
    gm_set_u32(PY_SCORE, R(0));
    R(3) = R(24) + CI_STATE;
    R(12) = gm_u32(R(24) + CI_STATE);
    R(4) = CI_SID_EFFECTRESWAITPROC;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8091F938u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 112;
}

/* 0x8091F950: dScCrsin_c::initializeState_loadCourseProc (its StateID's, sinit) */
static void ci_initializeState_loadCourseProc(GM_CTX) {
    return;
}

/* 0x8091F960: dScCrsin_c::finalizeState_loadCourseProc (its StateID's, sinit) */
static void ci_finalizeState_loadCourseProc(GM_CTX) {
    return;
}

/* 0x8091F970: dScCrsin_c::executeState_loadCourseProc (its StateID's, sinit) */
static void ci_executeState_loadCourseProc(GM_CTX) {
    I2_FN(0x8091F970u);
    R(4) = 0x80370000u;
    NV_R(30, R(3));
    R(3) = gm_u32(MHEAP_GAMEHEAPS);
    BL(0x8091F994u, hle_fn_8008EB20);
    NV_R(31, 0x80430000u);
    R(3) = gm_u32(CD_P);
    BL(0x8091F9A0u, hle_fn_8008EC40);
    R(6) = gm_u32(R(31) - 24936);
    R(0) = gm_u32(R(6) + 44);
    if (CMPS(R(0), 0) == 0) {
        R(6) = 0;
    }
    if (CMPS(R(6), 0) != 0) {
        R(5) = gm_u32(R(6) + 12);
        R(4) = 0x80430000u;
        R(3) = 0x80430000u;
        R(0) = gm_u8(R(5) + 18);
        gm_set_u32(DSCSTAGE_C_M_MINIGAME, R(0));
        R(4) = gm_u32(R(6) + 12);
        R(4) = gm_u8(R(4) + 12);
        R(0) = (uint32_t)-(int32_t)R(4);
        R(0) = R(0) | R(4);
        R(0) = rotl32(R(0), 1) & 0x1u;
        gm_set_u8(DSCSTAGE_C_M_ISSTAFFCRED, (uint8_t)R(0));
    }
    R(12) = gm_u32(R(30) + CI_STATE);
    R(3) = R(30) + CI_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = CI_SID_INITSOUNDPROC;
    ctx->ctr = R(12);
    { ctx->lr = 0x8091FA08u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8091FA20: dScCrsin_c::initializeState_initSoundProc (its StateID's, sinit) */
static void ci_initializeState_initSoundProc(GM_CTX) {
    return;
}

/* 0x8091FA30: dScCrsin_c::finalizeState_initSoundProc (its StateID's, sinit) */
static void ci_finalizeState_initSoundProc(GM_CTX) {
    return;
}

/* 0x8091FA40: dScCrsin_c::executeState_initSoundProc (its StateID's, sinit) */
static void ci_executeState_initSoundProc(GM_CTX) {
    I2_FN(0x8091FA40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80430000u;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(5) = gm_u32(INFO_P);
    NV_R(31, R(3));
    R(3) = rotl32(R(0), 24) & 0xFu;
    R(4) = R(0) & 0xFFu;
    R(0) = gm_u32(R(5) + 2804);
    if (CMPS(R(0), 0) >= 0) {
        R(3) = gm_u8(R(5) + 34);
        R(4) = gm_u8(R(5) + 35);
    }
    R(0) = R(3) & 0xFFu;
    R(3) = 0x80430000u;
    R(0) = ((int32_t)R(0) * 944);
    R(3) = gm_u32(R(3) - 24936);
    NV_R(29, R(3) + R(0));
    R(0) = gm_u32(R(29) + 44);
    if (CMPS(R(0), 0) == 0) {
        NV_R(29, 0);
    }
    if (CMPU(R(4), 0xFFu) == 0) {
        R(3) = gm_u32(R(29) + 12);
        R(4) = gm_u8(R(3) + 16);
    }
    R(3) = R(29);
    BL(0x8091FAC0u, hle_getNextGotoByID__9dCourse_cFUc);
    NV_R(30, R(3));
    R(3) = R(29);
    R(4) = gm_u8(R(30) + 13);
    BL(0x8091FAD0u, hle_fn_8008E5C0);
    R(3) = R(3) & 0xFFu;
    BL(0x8091FAD8u, hle_setMainBgmNo__6dAudioFi);
    R(4) = gm_u8(R(30) + 13);
    R(3) = R(29);
    BL(0x8091FAE4u, hle_fn_8008E5F0);
    NV_R(28, R(3) & 0xFFu);
    R(3) = R(3) & 0xFu;
    BL(0x8091FAF0u, hle_setBgmMode__6dAudioFi);
    R(3) = 0x80430000u;
    R(4) = rotl32(R(28), 28) & 0xFu;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x8091FB00u, hle_FUN_8019d5b0__11SndSceneMgrFUc);
    BL(0x8091FB04u, hle_fn_8006A250);
    R(4) = 0;
    BL(0x8091FB0Cu, hle_fn_8006A730);
    BL(0x8091FB10u, hle_loadSceneSnd__6dAudioFv);
    NV_R(27, 0);
    NV_R(28, 0);
    NV_R(30, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(30) - 24936);
        NV_R(29, R(0) + R(28));
        R(0) = gm_u32(R(29) + 44);
        if (CMPS(R(0), 0) == 0) {
            NV_R(29, 0);
        }
        if (CMPS(R(29), 0) != 0) {
            NV_R(26, gm_u32(R(29) + 44));
            if (CMPS(R(26), 0) != 0) {
                NV_R(25, 0);
                for (;;) {
                    R(0) = gm_u32(R(29) + 156);
                    if (CMPU(R(25), R(0)) >= 0) break;
                    GM_LOOP();
                    R(3) = gm_u8(R(26) + 22);
                    BL(0x8091FB5Cu, hle_fn_8006A750);
                    NV_R(26, R(26) + 24);
                    NV_R(25, R(25) + 1);
                }
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 944);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(31) + CI_STATE);
    R(3) = R(31) + CI_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = CI_SID_INITSTAGEPROC2;
    ctx->ctr = R(12);
    { ctx->lr = 0x8091FB9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 48;
}

/* 0x8091FBC0: dScCrsin_c::initializeState_initStageProc2 (its StateID's, sinit) */
static void ci_initializeState_initStageProc2(GM_CTX) {
    return;
}

/* 0x8091FBD0: dScCrsin_c::finalizeState_initStageProc2 (its StateID's, sinit) */
static void ci_finalizeState_initStageProc2(GM_CTX) {
    return;
}

/* 0x8091FBE0: dScCrsin_c::executeState_initStageProc2 (its StateID's, sinit) */
static void ci_executeState_initStageProc2(GM_CTX) {
    I2_FN(0x8091FBE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    R(4) = 0x80430000u;
    NV_R(29, gm_u32(D_8042A038));
    NV_R(26, R(3));
    NV_R(30, CI_PROFILE);
    NV_R(25, D_8031A834);
    NV_R(27, 0);
    NV_R(28, 0);
    NV_R(31, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(31) - 24936);
        NV_R(24, R(0) + R(28));
        R(0) = gm_u32(R(24) + 44);
        if (CMPS(R(0), 0) == 0) {
            NV_R(24, 0);
        }
        if (CMPS(R(24), 0) != 0) {
            NV_R(23, gm_u32(R(24) + 8));
            R(0) = gm_u8(R(23) + 0);
            R(0) = (int8_t)R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(23);
                R(3) = sp + 8;
                R(5) = 32;
                BL(0x8091FC60u, strncpy_802E19F8);
                R(3) = sp + 8;
                BL(0x8091FC68u, hle_fn_80101C60);
            }
            R(0) = gm_u8(R(23) + 32);
            R(0) = (int8_t)R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = sp + 8;
                R(4) = R(23) + 32;
                R(5) = 32;
                BL(0x8091FC84u, strncpy_802E19F8);
                R(3) = sp + 8;
                BL(0x8091FC8Cu, hle_fn_80101C60);
            }
            R(0) = gm_u8(R(23) + 64);
            R(0) = (int8_t)R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = sp + 8;
                R(4) = R(23) + 64;
                R(5) = 32;
                BL(0x8091FCA8u, strncpy_802E19F8);
                R(3) = sp + 8;
                BL(0x8091FCB0u, hle_fn_80101C60);
            }
            R(0) = gm_u8(R(23) + 96);
            R(0) = (int8_t)R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = sp + 8;
                R(4) = R(23) + 96;
                R(5) = 32;
                BL(0x8091FCCCu, strncpy_802E19F8);
                R(3) = sp + 8;
                BL(0x8091FCD4u, hle_fn_80101C60);
            }
            R(3) = R(23) + 96;
            R(4) = R(30) + 580;
            BL(0x8091FCE0u, hle_strcmp);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            int skip_4 = 0;
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(23) + 96;
                R(4) = R(30) + 592;
                BL(0x8091FCF4u, hle_strcmp);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(23) + 96;
                    R(4) = R(30) + 608;
                    BL(0x8091FD08u, hle_strcmp);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(23) + 96;
                        R(4) = R(30) + 624;
                        BL(0x8091FD1Cu, hle_strcmp);
                        if (CMPS(R(3), 0) != 0) skip_4 = 1;
                    }
                }
            }
            if (!skip_4) {
                R(3) = R(30) + 648;
                BL(0x8091FD2Cu, hle_fn_80101D40);
            }
            NV_R(23, gm_u32(R(24) + 152));
            if (CMPS(R(23), 0) != 0) {
                NV_R(24, gm_u32(R(24) + 40));
                NV_R(22, 0);
                for (;;) {
                    if (CMPS(R(22), R(23)) >= 0) break;
                    GM_LOOP();
                    R(0) = ld16(base, (R(24) + 0));
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    NV_R(21, gm_u32(R(25) + R(0)));
                    if (CMPS(R(21), 0) != 0) {
                        for (;;) {
                            R(3) = gm_u32(R(21) + 0);
                            if (CMPS(R(3), 0) == 0) break;
                            GM_LOOP();
                            BL(0x8091FD60u, hle_fn_80101D40);
                            NV_R(21, R(21) + 4);
                        }
                    }
                    NV_R(24, R(24) + 4);
                    NV_R(22, R(22) + 1);
                }
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 944);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0x80430000u;
    R(6) = gm_u32(D_8042A20C);
    R(3) = R(29);
    R(4) = R(30) + 656;
    R(5) = D_80373D88;
    R(7) = 0;
    BL(0x8091FDB0u, hle_fn_800DF7D0);
    R(3) = 0x80430000u;
    R(6) = gm_u32(D_8042A210);
    R(3) = R(29);
    R(4) = R(30) + 544;
    R(5) = D_80373DC8;
    R(7) = 0;
    BL(0x8091FDD0u, hle_fn_800DF7D0);
    R(12) = gm_u32(R(26) + CI_STATE);
    R(3) = R(26) + CI_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = CI_SID_RESWAITPROC2;
    ctx->ctr = R(12);
    { ctx->lr = 0x8091FDECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 96;
}

/* 0x8091FE10: dScCrsin_c::initializeState_resWaitProc2 (its StateID's, sinit) */
static void ci_initializeState_resWaitProc2(GM_CTX) {
    return;
}

/* 0x8091FE20: dScCrsin_c::finalizeState_resWaitProc2 (its StateID's, sinit) */
static void ci_finalizeState_resWaitProc2(GM_CTX) {
    return;
}

/* 0x8091FE30: dScCrsin_c::executeState_resWaitProc2 (its StateID's, sinit) */
static void ci_executeState_resWaitProc2(GM_CTX) {
    I2_FN(0x8091FE30u);
    NV_R(31, R(3));
    BL(0x8091FE50u, hle_fn_2_1B1DC0);
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 2) == 0) {
        R(7) = 0x80350000u;
        R(11) = 1;
        R(10) = 0x80350000u;
        { uint32_t ea_ = R(7) + 20080; st32(base, ea_, R(11)); R(7) = ea_; }
        R(5) = R(10) + 20048;
        R(8) = 0x80350000u;
        R(9) = 0;
        R(6) = 0x80350000u;
        { uint32_t ea_ = R(6) + 20096; st32(base, ea_, R(9)); R(6) = ea_; }
        R(4) = R(8) + 20064;
        R(3) = 3;
        R(0) = 2;
        gm_set_u32(R(7) + 4, R(11));
        gm_set_u32(R(6) + 4, R(9));
        gm_set_u32(R(7) + 12, R(11));
        gm_set_u32(R(6) + 12, R(9));
        gm_set_u32(R(10) + 20048, R(11));
        gm_set_u32(R(8) + 20064, R(9));
        gm_set_u32(R(5) + 4, R(11));
        gm_set_u32(R(4) + 4, R(11));
        gm_set_u32(R(5) + 8, R(11));
        gm_set_u32(R(4) + 8, R(3));
        gm_set_u32(R(5) + 12, R(11));
        gm_set_u32(R(4) + 12, R(0));
        gm_set_u32(R(7) + 8, R(11));
        gm_set_u32(R(6) + 8, R(9));
    } else {
        R(3) = 0x80430000u;
        R(0) = gm_u8(DSCSTAGE_C_M_ISSTAFFCRED);
        if (CMPS(R(0), 0) != 0) {
            R(0) = 2;
            R(11) = PY_PLAYER_ENTRY;
            NV_R(30, PY_PLAYER_TYPE);
            R(7) = PY_PLAYER_MODE;
            R(6) = PY_REST;
            R(3) = PY_CREATE_ITEM;
            NV_R(29, 0);
            R(12) = 0;
            R(5) = 5;
            R(10) = 1;
            R(9) = 0x80430000u;
            R(4) = 0;
            ctx->ctr = R(0);
            for (;;) {
                R(8) = gm_u32(R(9) - 24536);
                gm_set_u32(R(11) + 0, R(10));
                R(8) = R(8) + R(12);
                R(8) = gm_u32(R(8) + 4);
                gm_set_u8(R(8) + 84, (uint8_t)R(10));
                R(0) = gm_u32(R(30) + 0);
                R(8) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(0) = gm_u32(R(6) + R(8));
                gm_set_u32(R(7) + R(8), R(10));
                if (CMPS(R(0), 5) < 0) {
                    gm_set_u32(R(6) + R(8), R(5));
                }
                R(0) = gm_u32(R(30) + 0);
                R(12) = R(12) + 4;
                R(8) = gm_u32(R(9) - 24536);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                gm_set_u32(R(11) + 4, R(10));
                R(8) = R(8) + R(12);
                gm_set_u32(R(3) + R(0), R(4));
                R(8) = gm_u32(R(8) + 4);
                gm_set_u8(R(8) + 84, (uint8_t)R(10));
                R(0) = gm_u32(R(30) + 4);
                R(8) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(0) = gm_u32(R(6) + R(8));
                gm_set_u32(R(7) + R(8), R(10));
                if (CMPS(R(0), 5) < 0) {
                    gm_set_u32(R(6) + R(8), R(5));
                }
                R(0) = gm_u32(R(30) + 4);
                R(11) = R(11) + 8;
                R(12) = R(12) + 4;
                NV_R(30, R(30) + 8);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                NV_R(29, R(29) + 1);
                gm_set_u32(R(3) + R(0), R(4));
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
    R(12) = gm_u32(R(31) + CI_STATE);
    R(3) = R(31) + CI_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = CI_SID_CREATEREPLAYHEAPPROC;
    ctx->ctr = R(12);
    { ctx->lr = 0x8091FFDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80920000: dScCrsin_c::initializeState_createReplayHeapProc (its StateID's, sinit) */
static void ci_initializeState_createReplayHeapProc(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 964, (uint8_t)R(0));
    gm_set_u8(R(3) + 965, (uint8_t)R(0));
    gm_set_u8(R(3) + 966, (uint8_t)R(0));
    gm_set_u8(R(3) + 967, (uint8_t)R(0));
}

/* 0x80920020: dScCrsin_c::finalizeState_createReplayHeapProc (its StateID's, sinit) */
static void ci_finalizeState_createReplayHeapProc(GM_CTX) {
    return;
}

/* 0x80920030: dScCrsin_c::executeState_createReplayHeapProc (its StateID's, sinit) */
static void ci_executeState_createReplayHeapProc(GM_CTX) {
    I2_FN(0x80920030u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = 0x80310000u;
    NV_R(31, R(3));
    NV_R(28, R(4) + 23440);
    R(0) = gm_u8(R(28) + 7);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(27, 0);
        NV_R(29, 0x80370000u);
        NV_R(30, 1);
        for (;;) {
            R(5) = gm_u32(R(28) + 8);
            R(7) = R(27);
            R(6) = gm_u8(R(28) + 4);
            R(3) = sp + 8;
            R(4) = R(29) + 15740;
            BL(0x80920080u, hle_fn_801024A0);
            R(3) = sp + 8;
            BL(0x80920088u, hle_fn_8016B410);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31) + R(27);
                gm_set_u8(R(3) + 964, (uint8_t)R(30));
            }
            NV_R(27, R(27) + 1);
            if (CMPS(R(27), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) == 0) {
        R(6) = gm_u8(R(3) + 4);
        R(3) = sp + 8;
        R(5) = 1;
        R(4) = DSCSTAGE_C_MCDARCNAME;
        R(7) = 0;
        BL(0x809200D4u, hle_fn_801024A0);
        R(3) = sp + 8;
        BL(0x809200DCu, hle_fn_8016B410);
        R(4) = 0x80430000u;
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(0) = gm_u32(DINFO_C_MGAMEFLAG);
        R(4) = R(0) & 0xFFFFFFFBu;
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(0) | 0x4u;
        }
        R(3) = 0x80430000u;
        gm_set_u32(DINFO_C_MGAMEFLAG, R(4));
    }
    R(3) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u8(R(3) + 7);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 964);
        if (CMPS(R(0), 0) == 0) {
            R(5) = 0x80430000u;
            R(0) = 0;
            gm_set_u32(R(3) + 8, R(0));
            R(3) = R(31) + CI_STATE;
            gm_set_u8(D_8042A224, (uint8_t)R(0));
            R(4) = CI_SID_EFFECTRESWAITPROC;
            R(12) = gm_u32(R(31) + CI_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80920148u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 64;
            return;
        }
        R(12) = gm_u32(R(31) + CI_STATE);
        R(3) = R(31) + CI_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CI_SID_REPLAYRESWAITPROC;
        ctx->ctr = R(12);
        { ctx->lr = 0x80920168u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 64;
        return;
    }
    R(12) = gm_u32(R(31) + CI_STATE);
    R(3) = R(31) + CI_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = CI_SID_EFFECTRESWAITPROC;
    ctx->ctr = R(12);
    { ctx->lr = 0x80920188u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 64;
}

/* 0x809201A0: dScCrsin_c::initializeState_effectResWaitProc (its StateID's, sinit) */
static void ci_initializeState_effectResWaitProc(GM_CTX) {
    I2_FN(0x809201A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(29, 0);
    NV_R(30, 0);
    NV_R(31, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(31) - 24936);
        R(3) = R(0) + R(30);
        R(0) = gm_u32(R(3) + 44);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        }
        if (CMPS(R(3), 0) != 0) {
            NV_R(28, gm_u32(R(3) + 152));
            if (CMPS(R(28), 0) != 0) {
                NV_R(27, gm_u32(R(3) + 40));
                NV_R(26, 0);
                for (;;) {
                    if (CMPS(R(26), R(28)) >= 0) break;
                    GM_LOOP();
                    R(0) = ld16(base, (R(27) + 0));
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 364);
                    int skip_9 = 0;
                    if (CR_BIT(ctx, 2)) {
                        skip_9 = 1;
                    }
                    int skip_10 = 0;
                    int skip_11 = 0;
                    int skip_12 = 0;
                    int skip_13 = 0;
                    int skip_14 = 0;
                    int skip_15 = 0;
                    int skip_16 = 0;
                    int skip_17 = 0;
                    int skip_18 = 0;
                    int skip_19 = 0;
                    if (!skip_9) {
                        int skip_6 = 0;
                        if (!CR_BIT(ctx, 0)) {
                            skip_6 = 1;
                        }
                        int skip_8 = 0;
                        if (!skip_6) {
                            if (CMPS(R(0), 337) == 0) {
                                skip_11 = 1;
                            }
                            if (!skip_11) {
                                if (CR_BIT(ctx, 0)) {
                                    if (CMPS(R(0), 192) == 0) {
                                        skip_8 = 1;
                                    }
                                    if (!skip_8) {
                                        if (CR_BIT(ctx, 0)) {
                                            if (CMPS(R(0), 189) == 0) {
                                                skip_8 = 1;
                                            }
                                            if (!skip_8) {
                                                skip_19 = 1;
                                            }
                                        }
                                        if (!skip_19) {
                                            if (!skip_8) {
                                                if (CMPS(R(0), 211) == 0) {
                                                    skip_16 = 1;
                                                }
                                                if (!skip_16) {
                                                    if (CR_BIT(ctx, 0)) {
                                                        skip_19 = 1;
                                                    }
                                                    if (!skip_19) {
                                                        if (CMPS(R(0), 336) >= 0) {
                                                            skip_10 = 1;
                                                        }
                                                        if (!skip_10) {
                                                            skip_19 = 1;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                if (!skip_19) {
                                    if (!skip_16) {
                                        if (!skip_10) {
                                            if (!skip_8) {
                                                if (CMPS(R(0), 347) == 0) {
                                                    skip_9 = 1;
                                                }
                                                if (!skip_9) {
                                                    if (CR_BIT(ctx, 0)) {
                                                        if (CMPS(R(0), 344) == 0) {
                                                            skip_13 = 1;
                                                        }
                                                        if (!skip_13) {
                                                            if (!CR_BIT(ctx, 0)) {
                                                                skip_19 = 1;
                                                            }
                                                            if (!skip_19) {
                                                                if (CMPS(R(0), 340) == 0) {
                                                                    skip_12 = 1;
                                                                }
                                                                if (!skip_12) {
                                                                    skip_19 = 1;
                                                                }
                                                            }
                                                        }
                                                    }
                                                    if (!skip_19) {
                                                        if (!skip_13) {
                                                            if (!skip_12) {
                                                                if (CMPS(R(0), 349) == 0) {
                                                                    skip_13 = 1;
                                                                }
                                                                if (!skip_13) {
                                                                    if (!CR_BIT(ctx, 0)) {
                                                                        skip_19 = 1;
                                                                    }
                                                                    if (!skip_19) {
                                                                        skip_14 = 1;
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
                        if (!skip_19) {
                            if (!skip_16) {
                                if (!skip_14) {
                                    if (!skip_13) {
                                        if (!skip_12) {
                                            if (!skip_11) {
                                                if (!skip_10) {
                                                    if (!skip_9) {
                                                        if (!skip_8) {
                                                            if (CMPS(R(0), 383) == 0) {
                                                                skip_15 = 1;
                                                            }
                                                            if (!skip_15) {
                                                                if (CR_BIT(ctx, 0)) {
                                                                    if (CMPS(R(0), 375) == 0) {
                                                                        skip_10 = 1;
                                                                    }
                                                                    if (!skip_10) {
                                                                        if (CR_BIT(ctx, 0)) {
                                                                            if (CMPS(R(0), 372) == 0) {
                                                                                skip_11 = 1;
                                                                            }
                                                                            if (!skip_11) {
                                                                                if (!CR_BIT(ctx, 0)) {
                                                                                    skip_19 = 1;
                                                                                }
                                                                                if (!skip_19) {
                                                                                    if (CMPS(R(0), 366) >= 0) {
                                                                                        skip_19 = 1;
                                                                                    }
                                                                                    if (!skip_19) {
                                                                                        skip_14 = 1;
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                        if (!skip_19) {
                                                                            if (!skip_14) {
                                                                                if (!skip_11) {
                                                                                    if (CMPS(R(0), 381) == 0) {
                                                                                        skip_12 = 1;
                                                                                    }
                                                                                    if (!skip_12) {
                                                                                        skip_19 = 1;
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                                if (!skip_19) {
                                                                    if (!skip_14) {
                                                                        if (!skip_12) {
                                                                            if (!skip_11) {
                                                                                if (!skip_10) {
                                                                                    if (CMPS(R(0), 407) == 0) {
                                                                                        skip_19 = 1;
                                                                                    }
                                                                                    if (!skip_19) {
                                                                                        if (CR_BIT(ctx, 0)) {
                                                                                            if (CMPS(R(0), 392) == 0) {
                                                                                                skip_18 = 1;
                                                                                            }
                                                                                            if (!skip_18) {
                                                                                                if (CR_BIT(ctx, 0)) {
                                                                                                    skip_19 = 1;
                                                                                                }
                                                                                                if (!skip_19) {
                                                                                                    if (CMPS(R(0), 405) >= 0) {
                                                                                                        skip_16 = 1;
                                                                                                    }
                                                                                                    if (!skip_16) {
                                                                                                        skip_19 = 1;
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                        if (!skip_19) {
                                                                                            if (!skip_18) {
                                                                                                if (!skip_16) {
                                                                                                    if (CMPS(R(0), 419) == 0) {
                                                                                                        skip_17 = 1;
                                                                                                    }
                                                                                                    if (!skip_17) {
                                                                                                        if (!CR_BIT(ctx, 0)) {
                                                                                                            skip_19 = 1;
                                                                                                        }
                                                                                                        if (!skip_19) {
                                                                                                            if (CMPS(R(0), 409) >= 0) {
                                                                                                                skip_19 = 1;
                                                                                                            }
                                                                                                            if (!skip_19) {
                                                                                                                skip_16 = 1;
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
                                                            }
                                                        }
                                                        if (!skip_19) {
                                                            if (!skip_18) {
                                                                if (!skip_17) {
                                                                    if (!skip_16) {
                                                                        if (!skip_15) {
                                                                            if (!skip_14) {
                                                                                if (!skip_12) {
                                                                                    if (!skip_11) {
                                                                                        if (!skip_10) {
                                                                                            R(3) = 3;
                                                                                            BL(0x809202FCu, hle_fn_80101F00);
                                                                                            skip_19 = 1;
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
                                        }
                                    }
                                }
                            }
                        }
                    }
                    if (!skip_19) {
                        if (!skip_18) {
                            if (!skip_17) {
                                if (!skip_16) {
                                    if (!skip_15) {
                                        if (!skip_14) {
                                            if (!skip_13) {
                                                if (!skip_12) {
                                                    if (!skip_11) {
                                                        if (!skip_10) {
                                                            R(3) = 4;
                                                            BL(0x80920308u, hle_fn_80101F00);
                                                            skip_19 = 1;
                                                        }
                                                        if (!skip_19) {
                                                            R(3) = 5;
                                                            BL(0x80920314u, hle_fn_80101F00);
                                                            skip_19 = 1;
                                                        }
                                                    }
                                                    if (!skip_19) {
                                                        R(3) = 6;
                                                        BL(0x80920320u, hle_fn_80101F00);
                                                        skip_19 = 1;
                                                    }
                                                }
                                                if (!skip_19) {
                                                    R(3) = 7;
                                                    BL(0x8092032Cu, hle_fn_80101F00);
                                                    skip_19 = 1;
                                                }
                                            }
                                            if (!skip_19) {
                                                R(3) = 8;
                                                BL(0x80920338u, hle_fn_80101F00);
                                                skip_19 = 1;
                                            }
                                        }
                                        if (!skip_19) {
                                            R(3) = 9;
                                            BL(0x80920344u, hle_fn_80101F00);
                                            skip_19 = 1;
                                        }
                                    }
                                    if (!skip_19) {
                                        R(3) = 10;
                                        BL(0x80920350u, hle_fn_80101F00);
                                        skip_19 = 1;
                                    }
                                }
                                if (!skip_19) {
                                    R(3) = 11;
                                    BL(0x8092035Cu, hle_fn_80101F00);
                                    skip_19 = 1;
                                }
                            }
                            if (!skip_19) {
                                R(3) = 12;
                                BL(0x80920368u, hle_fn_80101F00);
                                skip_19 = 1;
                            }
                        }
                        if (!skip_19) {
                            R(3) = 3;
                            BL(0x80920374u, hle_fn_80101F00);
                            R(3) = 4;
                            BL(0x8092037Cu, hle_fn_80101F00);
                            R(3) = 6;
                            BL(0x80920384u, hle_fn_80101F00);
                        }
                    }
                    NV_R(27, R(27) + 4);
                    NV_R(26, R(26) + 1);
                }
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 944);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x809203C0: dScCrsin_c::finalizeState_effectResWaitProc (its StateID's, sinit) */
static void ci_finalizeState_effectResWaitProc(GM_CTX) {
    return;
}

/* 0x809203D0: dScCrsin_c::executeState_effectResWaitProc (its StateID's, sinit) */
static void ci_executeState_effectResWaitProc(GM_CTX) {
    I2_FN(0x809203D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(25, R(3));
    NV_R(29, D_80374188);
    NV_R(27, 0);
    NV_R(30, 0x80430000u);
    NV_R(31, 0x80430000u);
    for (;;) {
        R(0) = gm_u32(R(31) - 24040);
        if (CMPS(R(27), R(0)) >= 0) break;
        GM_LOOP();
        NV_R(26, gm_u32(R(29) + 0));
        R(4) = 0;
        R(5) = gm_u32(R(30) - 23476);
        R(3) = R(26);
        BL(0x80920414u, hle_fn_80092FD0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(28, R(3));
        if (CR_BIT(ctx, 2)) {
            R(11) = sp + 48;
            return;
        }
        R(5) = gm_u32(R(30) - 23476);
        R(3) = R(26);
        R(4) = 0;
        BL(0x80920430u, hle_fn_800930A0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(5) = R(3);
        if (CR_BIT(ctx, 2)) {
            R(11) = sp + 48;
            return;
        }
        R(3) = R(26);
        R(4) = R(28);
        BL(0x80920448u, hle_fn_80093440);
        NV_R(29, R(29) + 4);
        NV_R(27, R(27) + 1);
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_MINIGAME);
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, 0x80430000u);
        R(3) = 2;
        R(5) = gm_u32(MHEAP_ARCHIVEHEAP);
        R(4) = 0;
        BL(0x80920480u, hle_fn_80092FD0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(29, R(3));
        if (CR_BIT(ctx, 2)) {
            R(11) = sp + 48;
            return;
        }
        R(5) = gm_u32(R(31) - 23476);
        R(3) = 2;
        R(4) = 0;
        BL(0x8092049Cu, hle_fn_800930A0);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 48;
            return;
        }
        R(5) = R(3);
        R(4) = R(29);
        R(3) = 2;
        BL(0x809204B4u, hle_fn_80093440);
    }
    BL(0x809204B8u, hle_getEntryNum__9daPyMng_cFv);
    if (CMPS(R(3), 1) != 0) {
        NV_R(31, 0x80430000u);
        R(3) = 0;
        R(5) = gm_u32(MHEAP_ARCHIVEHEAP);
        R(4) = 0;
        BL(0x809204D4u, hle_fn_80092FD0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(29, R(3));
        if (CR_BIT(ctx, 2)) {
            R(11) = sp + 48;
            return;
        }
        R(5) = gm_u32(R(31) - 23476);
        R(3) = 0;
        R(4) = 0;
        BL(0x809204F0u, hle_fn_800930A0);
        if (CMPS(R(3), 0) == 0) {
            R(11) = sp + 48;
            return;
        }
        R(5) = R(3);
        R(4) = R(29);
        R(3) = 0;
        BL(0x80920508u, hle_fn_80093440);
    }
    R(12) = gm_u32(R(25) + CI_STATE);
    R(3) = R(25) + CI_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = CI_SID_DISPENDCHECK;
    ctx->ctr = R(12);
    { ctx->lr = 0x80920524u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 48;
}

/* 0x80920540: dScCrsin_c::initializeState_DispEndCheck (its StateID's, sinit) */
static void ci_initializeState_DispEndCheck(GM_CTX) {
    return;
}

/* 0x80920550: dScCrsin_c::finalizeState_DispEndCheck (its StateID's, sinit) */
static void ci_finalizeState_DispEndCheck(GM_CTX) {
    return;
}

/* 0x80920560: dScCrsin_c::executeState_DispEndCheck (its StateID's, sinit) */
static void ci_executeState_DispEndCheck(GM_CTX) {
    I2_FN(0x80920560u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 913);
    if (CMPS(R(0), 0) == 0) {
        BL(0x80920584u, hle__Z20CheckIfWeCantDoStuffv);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 23848);
            R(0) = gm_u8(R(3) + 2958);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u32(R(31) + 952);
                R(3) = 0x80430000u;
                R(4) = gm_u32(GAMEKEY_P);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = 0x80430000u;
                    R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(3) = R(4) + R(0);
                    R(3) = gm_u32(R(3) + 4);
                    R(0) = gm_u32(R(3) + 28);
                    R(0) = R(0) & 0xF0Fu;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        return;
                    }
                }
                R(4) = gm_u32(R(31) + FB_PARAM);
                R(3) = 0;
                BL(0x809205E4u, hle_fn_800E37D0);
            }
        }
    }
}

/* 0x80920600: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void ci_stateFct_build(GM_CTX) {
    I2_FN(0x80920600u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80920630u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80920660: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void ci_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80920670: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void ci_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80920690: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void ci_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809206B0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void ci_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809206D0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C548 + 0x5C) */
static void ci_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809206E0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C548 + 0x64) */
static void ci_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809206F0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C548 + 0x6C) */
static void ci_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80920700: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C548 + 0x70) */
static void ci_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80920710: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C548 + 0x74) */
static void ci_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80920720: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C548 + 0x78) */
static void ci_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80920730: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C548 + 0x7C) */
static void ci_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809207D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ci_sinit(GM_CTX) {
    I2_FN(0x809207D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 400;
    NV_R(28, CI_BSS_1BB8);
    R(5) = 2;
    NV_R(29, CI_PROFILE);
    R(3) = R(28) + 0;
    R(4) = R(29) + 552;
    BL(0x80920804u, hle_setup__13FunctionChainFPPFPv_bUs);
    R(3) = R(29) + 1024;
    R(6) = R(29) + 1036;
    R(5) = R(29) + 1048;
    NV_R(27, gm_u32(R(29) + 1024));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1384;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 24;
    R(10) = gm_u32(R(29) + 1036);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1048);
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
    BL(0x80920864u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 24;
    NV_R(27, gm_u32(sp + 356));
    NV_R(30, CI_DATA_C988);
    R(12) = gm_u32(sp + 360);
    NV_R(31, 0x80920000u);
    R(11) = gm_u32(sp + 364);
    R(4) = R(31) + 3968;
    R(10) = gm_u32(sp + 344);
    R(5) = R(28) + 8;
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(28) + 24, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x809208CCu, __register_global_object_8076D820);
    R(3) = R(29) + 1060;
    R(6) = R(29) + 1072;
    R(5) = R(29) + 1084;
    NV_R(27, gm_u32(R(29) + 1060));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1424;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 88;
    R(10) = gm_u32(R(29) + 1072);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1084);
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
    BL(0x8092092Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 88;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) + 3968;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 72;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(28) + 88, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80920988u, __register_global_object_8076D820);
    R(3) = R(29) + 1096;
    R(6) = R(29) + 1108;
    R(5) = R(29) + 1120;
    NV_R(27, gm_u32(R(29) + 1096));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1456;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 152;
    R(10) = gm_u32(R(29) + 1108);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1120);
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
    BL(0x809209E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 152;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 3968;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 136;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(28) + 152, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80920A44u, __register_global_object_8076D820);
    R(3) = R(29) + 1132;
    R(6) = R(29) + 1144;
    R(5) = R(29) + 1156;
    NV_R(27, gm_u32(R(29) + 1132));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1492;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 216;
    R(10) = gm_u32(R(29) + 1144);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1156);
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
    BL(0x80920AA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 216;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 3968;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 200;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(28) + 216, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80920B00u, __register_global_object_8076D820);
    R(3) = R(29) + 1168;
    R(6) = R(29) + 1180;
    R(5) = R(29) + 1192;
    NV_R(27, gm_u32(R(29) + 1168));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1528;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 280;
    R(10) = gm_u32(R(29) + 1180);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1192);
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
    BL(0x80920B60u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 280;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 3968;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 264;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 280, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80920BBCu, __register_global_object_8076D820);
    R(3) = R(29) + 1204;
    R(6) = R(29) + 1216;
    R(5) = R(29) + 1228;
    NV_R(27, gm_u32(R(29) + 1204));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1564;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 344;
    R(10) = gm_u32(R(29) + 1216);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1228);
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
    BL(0x80920C1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 344;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 3968;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 328;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 344, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80920C78u, __register_global_object_8076D820);
    R(3) = R(29) + 1240;
    R(6) = R(29) + 1252;
    R(5) = R(29) + 1264;
    NV_R(27, gm_u32(R(29) + 1240));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1600;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 408;
    R(10) = gm_u32(R(29) + 1252);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1264);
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
    BL(0x80920CD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 408;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 3968;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 392;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 408, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80920D34u, __register_global_object_8076D820);
    R(3) = R(29) + 1276;
    R(6) = R(29) + 1288;
    R(5) = R(29) + 1300;
    NV_R(27, gm_u32(R(29) + 1276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1644;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 472;
    R(10) = gm_u32(R(29) + 1288);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1300);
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
    BL(0x80920D94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 472;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 3968;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 456;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 472, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80920DF0u, __register_global_object_8076D820);
    R(3) = R(29) + 1312;
    R(6) = R(29) + 1324;
    R(5) = R(29) + 1336;
    NV_R(27, gm_u32(R(29) + 1312));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1684;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 536;
    R(10) = gm_u32(R(29) + 1324);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1336);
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
    BL(0x80920E50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 536;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 3968;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 520;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 536, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80920EACu, __register_global_object_8076D820);
    R(3) = R(29) + 1348;
    R(6) = R(29) + 1360;
    R(5) = R(29) + 1372;
    NV_R(27, gm_u32(R(29) + 1348));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1724;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 600;
    R(10) = gm_u32(R(29) + 1360);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1372);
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
    BL(0x80920F0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 600;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 3968;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 584;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 600, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80920F68u, __register_global_object_8076D820);
    R(11) = sp + 400;
}

/* 0x80921070: the profile's build (GAMEOVER): new dScGameOver_c */
static void go_build(GM_CTX) {
    I2_FN(0x80921070u);
    R(3) = 204;
    BL(0x80921084u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80921090u, hle_fn_2_1B3B50);
    }
}

/* 0x809210A0: the scene's draw (set as the draw hook): its layouts, 3D scene and effects (by use) */
static void go_drawScene(GM_CTX) {
    I2_FN(0x809210A0u);
    BL(0x809210B0u, hle_RenderAllLayouts__Fv);
    R(3) = 0;
    R(4) = 3;
    BL(0x809210BCu, hle_RenderEffects__Fii);
    R(3) = 0;
    R(4) = 2;
    BL(0x809210C8u, hle_RenderEffects__Fii);
}

/* 0x809210E0: whether the resident resources are in (fn_8008F620) and its layouts' profiles ready (by use) */
static void go_resReady(GM_CTX) {
    I2_FN(0x809210E0u);
    R(3) = 722;
    BL(0x809210F4u, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 726;
    BL(0x8092110Cu, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 742;
    BL(0x80921124u, hle_fn_8008F620);
    if (CMPS(R(3), 1) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 712;
        BL(0x8092114Cu, hle_fn_8008F620);
        if (CMPS(R(3), 1) != 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x80921170: the scene's sounds loaded (dAudio::loadSceneSnd) (by use) */
static void go_loadSound(GM_CTX) {
    I2_FN(0x80921170u);
    BL(0x80921180u, hle_loadSceneSnd__6dAudioFv);
    R(3) = 1;
}

/* 0x809211A0: the scene's children created (fBase_c::createChild) (by use) */
static void go_createChildren(GM_CTX) {
    I2_FN(0x809211A0u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(6) = 0;
    NV_R(31, R(3));
    R(3) = 722;
    R(4) = R(31);
    BL(0x809211C8u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 116, R(3));
    R(4) = R(31);
    R(3) = 726;
    R(5) = 0;
    R(6) = 0;
    BL(0x809211E0u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 120, R(3));
    R(4) = R(31);
    R(3) = 742;
    R(5) = 0;
    R(6) = 0;
    BL(0x809211F8u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 124, R(3));
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = R(31);
        R(3) = 712;
        R(5) = 0;
        R(6) = 0;
        BL(0x80921220u, hle__Z20CreateParentedObjectsPvic);
        gm_set_u32(R(31) + 128, R(3));
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80921240: whether the game over's layouts (+ 116 .. + 128) are loaded, by the mode (0x8042A080 & 0x10) (by use) */
static void go_childrenLoaded(GM_CTX) {
    R(4) = 0x80430000u;
    R(5) = gm_u32(R(3) + 116);
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(4) = gm_u32(R(3) + 120);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    R(6) = gm_u32(R(3) + 124);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 128);
        R(0) = gm_u8(R(3) + 2332);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    R(0) = gm_u8(R(5) + 884);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(4) + 724);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(6) + 588);
            if (CMPS(R(0), 0) != 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x809212B0: whether the scene's sounds are in (dAudio::isLoadedSceneSnd) (by use) */
static void go_soundLoaded(GM_CTX) {
    I2_FN(0x809212B0u);
    BL(0x809212C0u, hle_isLoadedSceneSnd__6dAudioFv);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x809212E0: the scene's draw put in the draw hook (0x8042A058) (by use) */
static void go_setDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = gm_u32(DGRAPH_C_MS_INSTANCE);
    R(5) = FN_GO_DRAWSCENE;
    R(3) = 1;
    gm_set_u32(R(4) + 0, R(5));
}

/* 0x80921300: dScGameOver_c::dScGameOver_c (by use: the build's constructor, the vtable 0x8098C9E0) */
static void go_ctor(GM_CTX) {
    I2_FN(0x80921300u);
    NV_R(31, R(3));
    BL(0x80921318u, hle___ct__8dScene_cFv);
    R(3) = GO_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(3));
    R(3) = R(31) + 132;
    R(4) = GO_DATA_C9C8;
    R(5) = 6;
    BL(0x80921338u, hle_setup__13FunctionChainFPPFPv_bUs);
    R(3) = GO_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = GO_STATE_FCT_VT;
    R(7) = GO_STATE_VT;
    R(0) = 0;
    gm_set_u32(R(31) + GO_STATE, R(3));
    R(5) = R(31) + 148;
    R(4) = R(31) + 144;
    R(3) = R(31) + GO_STATE_MGR;
    gm_set_u32(R(31) + 144, R(9));
    R(6) = GO_SID_LOGOSTARTWAIT;
    gm_set_u32(R(31) + 148, R(8));
    gm_set_u32(R(31) + 152, R(7));
    gm_set_u32(R(31) + 156, R(31));
    gm_set_u32(R(31) + 160, R(0));
    BL(0x8092138Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(0) = R(31) + 132;
    R(3) = GO_VTABLE2;
    gm_set_u32(R(31) + GO_STATE, R(3));
    R(3) = R(31);
    gm_set_u32(R(31) + 112, R(0));
}

/* 0x809213C0: sFState_c<dScGameOver_c>'s destructor (this, flags; vtable 0x8098CAA8) (by use) */
static void go_state_dtor(GM_CTX) {
    I2_FN(0x809213C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x809213E8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80921400: sFStateFct_c<dScGameOver_c>'s destructor (this, flags; vtable 0x8098CA90) (by use) */
static void go_stateFct_dtor(GM_CTX) {
    I2_FN(0x80921400u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80921428u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80921440: dStateMgr_c<dScGameOver_c>'s destructor (this, flags; vtable 0x8098CA60) (by use) */
static void go_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80921440u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80921474u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80921484u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x809214A0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void go_sw_dtor(GM_CTX) {
    I2_FN(0x809214A0u);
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
            BL(0x809214D8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x809214E8u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x80921510: dScGameOver_c::dtor (vtable 0x8098C9E0 + 0x48) */
static void go_dtor(GM_CTX) {
    I2_FN(0x80921510u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x8Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80921550u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x8092155Cu, hle___dt__8dScene_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8092156Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80921590: dScGameOver_c::create (vtable 0x8098C9E0 + 0x8) */
static void go_create(GM_CTX) {
    I2_FN(0x80921590u);
    gptr sp = gm_frame_sp;
    R(0) = 255;
    R(3) = sp + 8;
    gm_set_u32(sp + 8, R(0));
    BL(0x809215ACu, hle_fn_800E4850);
    R(3) = 0;
    BL(0x809215B4u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(5) = 0x80430000u;
    R(3) = 1;
    R(4) = gm_u32(DWARNINGMANAGER_C_M_WARN);
    R(0) = R(4) + 1;
    gm_set_u32(DWARNINGMANAGER_C_M_WARN, R(0));
    BL(0x809215CCu, VIEnableDimming_801BE2F0);
    R(3) = 1;
}

/* 0x809215E0: dScGameOver_c::preExecute (vtable 0x8098C9E0 + 0x24) */
static void go_preExecute(GM_CTX) {
    I2_FN(0x809215E0u);
    BL(0x809215F0u, hle_beforeExecute__8dScene_cFv);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80921610: dScGameOver_c::execute (vtable 0x8098C9E0 + 0x20) */
static void go_execute(GM_CTX) {
    I2_FN(0x80921610u);
    { uint32_t ea_ = R(3) + GO_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8092162Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80921640: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C9E0 + 0x60) */
static void go_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80921650: the draw hook (0x8042A058) cleared (by use) */
static void go_clearDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 0;
    R(3) = gm_u32(R(3) - 24744);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x80921670: dScGameOver_c::doDelete (vtable 0x8098C9E0 + 0x14) */
static void go_doDelete(GM_CTX) {
    I2_FN(0x80921670u);
    R(3) = 722;
    BL(0x80921684u, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 726;
    BL(0x8092169Cu, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 742;
    BL(0x809216B4u, hle_fn_8008F610);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 712;
        BL(0x809216DCu, hle_fn_8008F610);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x80921700: dScGameOver_c::draw (vtable 0x8098C9E0 + 0x2C) */
static void go_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80921710: dScGameOver_c::initializeState_LoGoStartWait (its StateID's, sinit) */
static void go_initializeState_LoGoStartWait(GM_CTX) {
    return;
}

/* 0x80921720: dScGameOver_c::executeState_LoGoStartWait (its StateID's, sinit) */
static void go_executeState_LoGoStartWait(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 140; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = GO_SID_DRAWDISPENDWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    { uint32_t ea_ = R(3) + 140; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = GO_SID_GAMEOVERDISPENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80921760: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C9E0 + 0x68) */
static void go_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80921770: dScGameOver_c::finalizeState_LoGoStartWait (its StateID's, sinit) */
static void go_finalizeState_LoGoStartWait(GM_CTX) {
    return;
}

/* 0x80921780: dScGameOver_c::initializeState_DrawDispEndWait (its StateID's, sinit) */
static void go_initializeState_DrawDispEndWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(0) = 1;
    gm_set_u8(R(3) + 590, (uint8_t)R(0));
}

/* 0x80921790: dScGameOver_c::executeState_DrawDispEndWait (its StateID's, sinit) */
static void go_executeState_DrawDispEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 124);
    R(0) = gm_u8(R(4) + 589);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + GO_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = GO_SID_MULTICOURSESELECTSCENEWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809217B8: (empty; no StateID or vtable here refers to it) (by use) */
static void go_noop_217b8(GM_CTX) {
    return;
}

/* 0x809217C0: dScGameOver_c::finalizeState_DrawDispEndWait (its StateID's, sinit) */
static void go_finalizeState_DrawDispEndWait(GM_CTX) {
    return;
}

/* 0x809217D0: dScGameOver_c::initializeState_MultiCourseSelectSceneWait (its StateID's, sinit) */
static void go_initializeState_MultiCourseSelectSceneWait(GM_CTX) {
    R(3) = 11;
    R(4) = 0;
    R(5) = 0;
    hle_DoSceneChange__FUsUiUi(ctx, base); return;
}

/* 0x809217E0: dScGameOver_c::executeState_MultiCourseSelectSceneWait (its StateID's, sinit) */
static void go_executeState_MultiCourseSelectSceneWait(GM_CTX) {
    return;
}

/* 0x809217F0: dScGameOver_c::finalizeState_MultiCourseSelectSceneWait (its StateID's, sinit) */
static void go_finalizeState_MultiCourseSelectSceneWait(GM_CTX) {
    return;
}

/* 0x80921800: dScGameOver_c::initializeState_GameOverDispEndWait (its StateID's, sinit) */
static void go_initializeState_GameOverDispEndWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 116);
    R(0) = 1;
    gm_set_u8(R(3) + 886, (uint8_t)R(0));
}

/* 0x80921810: dScGameOver_c::executeState_GameOverDispEndWait (its StateID's, sinit) */
static void go_executeState_GameOverDispEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 116);
    R(0) = gm_u8(R(4) + 885);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + GO_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = GO_SID_CONTINUEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80921838: (empty; no StateID or vtable here refers to it) (by use) */
static void go_noop_21838(GM_CTX) {
    return;
}

/* 0x80921840: dScGameOver_c::finalizeState_GameOverDispEndWait (its StateID's, sinit) */
static void go_finalizeState_GameOverDispEndWait(GM_CTX) {
    return;
}

/* 0x80921850: dScGameOver_c::initializeState_ContinueEndWait (its StateID's, sinit) */
static void go_initializeState_ContinueEndWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 120);
    R(0) = 1;
    gm_set_u8(R(3) + 725, (uint8_t)R(0));
    gm_set_u8(R(3) + 726, (uint8_t)R(0));
    gm_set_u8(R(3) + 736, (uint8_t)R(0));
}

/* 0x80921870: dScGameOver_c::executeState_ContinueEndWait (its StateID's, sinit) */
static void go_executeState_ContinueEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 120);
    R(0) = gm_u8(R(4) + 727);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + GO_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = GO_SID_SAVEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80921898: (empty; no StateID or vtable here refers to it) (by use) */
static void go_noop_21898(GM_CTX) {
    return;
}

/* 0x809218A0: dScGameOver_c::finalizeState_ContinueEndWait (its StateID's, sinit) */
static void go_finalizeState_ContinueEndWait(GM_CTX) {
    return;
}

/* 0x809218B0: dScGameOver_c::initializeState_SaveEndWait (its StateID's, sinit) */
static void go_initializeState_SaveEndWait(GM_CTX) {
    return;
}

/* 0x809218C0: dScGameOver_c::executeState_SaveEndWait (its StateID's, sinit) */
static void go_executeState_SaveEndWait(GM_CTX) {
    I2_FN(0x809218C0u);
    BL(0x809218D0u, hle_fn_80102A40);
    R(4) = R(3);
    R(3) = 3;
    R(5) = 0;
    BL(0x809218E0u, hle_DoSceneChange__FUsUiUi);
}

/* 0x809218F0: dScGameOver_c::finalizeState_SaveEndWait (its StateID's, sinit) */
static void go_finalizeState_SaveEndWait(GM_CTX) {
    return;
}

/* 0x80921900: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void go_stateFct_build(GM_CTX) {
    I2_FN(0x80921900u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80921930u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80921960: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void go_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80921970: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void go_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80921990: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void go_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809219B0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void go_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809219D0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C9E0 + 0x5C) */
static void go_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809219E0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C9E0 + 0x64) */
static void go_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x809219F0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C9E0 + 0x6C) */
static void go_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80921A00: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C9E0 + 0x70) */
static void go_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80921A10: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C9E0 + 0x74) */
static void go_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80921A20: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C9E0 + 0x78) */
static void go_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80921A30: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098C9E0 + 0x7C) */
static void go_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80921AD0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void go_sinit(GM_CTX) {
    I2_FN(0x80921AD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    NV_R(29, GO_PROFILE);
    R(3) = R(29) + 384;
    NV_R(27, gm_u32(R(29) + 384));
    R(6) = R(29) + 396;
    R(5) = R(29) + 408;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, GO_BSS_1E40);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 600;
    R(10) = gm_u32(R(29) + 396);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 408);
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
    BL(0x80921B54u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, GO_DATA_CD14);
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80920000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(31) + 8064;
    R(10) = gm_u32(sp + 200);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x80921BBCu, __register_global_object_8076D820);
    R(3) = R(29) + 420;
    R(6) = R(29) + 432;
    R(5) = R(29) + 444;
    NV_R(27, gm_u32(R(29) + 420));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 640;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 432);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 444);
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
    BL(0x80921C1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 8064;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x80921C78u, __register_global_object_8076D820);
    R(3) = R(29) + 456;
    R(6) = R(29) + 468;
    R(5) = R(29) + 480;
    NV_R(27, gm_u32(R(29) + 456));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 680;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 468);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 480);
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
    BL(0x80921CD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 8064;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x80921D34u, __register_global_object_8076D820);
    R(3) = R(29) + 492;
    R(6) = R(29) + 504;
    R(5) = R(29) + 516;
    NV_R(27, gm_u32(R(29) + 492));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 732;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 504);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 516);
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
    BL(0x80921D94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 8064;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x80921DF0u, __register_global_object_8076D820);
    R(3) = R(29) + 528;
    R(6) = R(29) + 540;
    R(5) = R(29) + 552;
    NV_R(27, gm_u32(R(29) + 528));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 776;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 540);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 552);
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
    BL(0x80921E50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 8064;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x80921EACu, __register_global_object_8076D820);
    R(3) = R(29) + 564;
    R(6) = R(29) + 576;
    R(5) = R(29) + 588;
    NV_R(27, gm_u32(R(29) + 564));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 816;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 576);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 588);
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
    BL(0x80921F0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 8064;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 320;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 336, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80921F68u, __register_global_object_8076D820);
    R(11) = sp + 256;
}

/* 0x80922070: the profile's build (MOVIE): new dScMovie_c */
static void mv_build(GM_CTX) {
    I2_FN(0x80922070u);
    R(3) = 420;
    BL(0x80922084u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80922090u, hle_fn_2_1B4CC0);
    }
}

/* 0x809220A0: the scene's draw (set as the draw hook): its layouts, 3D scene and effects (by use) */
static void mv_drawScene(GM_CTX) {
    I2_FN(0x809220A0u);
    R(3) = 0;
    BL(0x809220B4u, hle_LinkScene__Fi);
    R(3) = 0;
    BL(0x809220BCu, hle_SceneCalcWorld__Fi);
    R(3) = 0;
    BL(0x809220C4u, hle_SceneCameraStuff__Fi);
    R(3) = 0;
    BL(0x809220CCu, hle_ChangeAlphaUpdate__Fb);
    BL(0x809220D0u, hle_DrawOpa__Fv);
    BL(0x809220D4u, hle_DrawXlu__Fv);
    R(3) = 0;
    R(4) = 1;
    BL(0x809220E0u, hle_RenderEffects__Fii);
    R(3) = 0;
    R(4) = 0;
    BL(0x809220ECu, hle_RenderEffects__Fii);
    R(3) = 0;
    R(4) = 4;
    BL(0x809220F8u, hle_RenderEffects__Fii);
    BL(0x809220FCu, hle_RenderAllLayouts__Fv);
    R(3) = 0;
    BL(0x80922104u, hle_UnlinkScene__Fi);
}

/* 0x80922120: the scene's archives queued (QueueArcLoad) (by use) */
static void mv_queueArcs(GM_CTX) {
    I2_FN(0x80922120u);
    gptr sp = gm_frame_sp;
    NV_R(31, MV_PROFILE);
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(3) = 0x80430000u;
    NV_R(29, gm_u32(D_8042A038));
    R(0) = R(0) & 0x3u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_20 = 0;
    if (!CR_BIT(ctx, 1)) {
        NV_R(30, R(31) + 284);
        NV_R(28, 0);
        for (;;) {
            R(5) = gm_u32(R(30) + 0);
            R(3) = R(29);
            R(4) = R(31) + 1056;
            R(6) = 0;
            BL(0x80922178u, hle_QueueArcLoad);
            NV_R(28, R(28) + 1);
            NV_R(30, R(30) + 4);
            if (CMPU(R(28), 0x19u) >= 0) break;
            GM_LOOP();
        }
        skip_20 = 1;
    }
    if (!skip_20) {
        if (CMPS(R(0), 2) == 0) {
            NV_R(30, R(31) + 416);
            NV_R(28, 0);
            for (;;) {
                R(5) = gm_u32(R(30) + 0);
                R(3) = R(29);
                R(4) = R(31) + 1056;
                R(6) = 0;
                BL(0x809221B0u, hle_QueueArcLoad);
                NV_R(28, R(28) + 1);
                NV_R(30, R(30) + 4);
                if (CMPU(R(28), 0x7u) >= 0) break;
                GM_LOOP();
            }
            skip_20 = 1;
        }
        if (!skip_20) {
            NV_R(30, R(31) + 480);
            NV_R(28, 0);
            for (;;) {
                R(5) = gm_u32(R(30) + 0);
                R(3) = R(29);
                R(4) = R(31) + 1056;
                R(6) = 0;
                BL(0x809221E0u, hle_QueueArcLoad);
                NV_R(28, R(28) + 1);
                NV_R(30, R(30) + 4);
                if (CMPU(R(28), 0xCu) >= 0) break;
                GM_LOOP();
            }
        }
    }
    R(3) = R(29);
    R(4) = R(31) + 1056;
    R(5) = R(31) + 1068;
    R(6) = 0;
    BL(0x80922204u, hle_QueueArcLoad);
    R(3) = R(29);
    R(4) = R(31) + 1056;
    R(5) = R(31) + 1080;
    R(6) = 0;
    BL(0x80922218u, hle_QueueArcLoad);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80922240: whether the archives are all in (EnsureAllArcsAreLoaded) (by use) */
static void mv_arcsLoaded(GM_CTX) {
    I2_FN(0x80922240u);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(3) = R(3) + 4;
    BL(0x8092225Cu, hle_EnsureAllArcsAreLoaded);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80922280: the movie's children created (hle_fn_800CD9C0 for profiles 395 / 394, fBase_c::createChild) (by use) */
static void mv_createChildren(GM_CTX) {
    I2_FN(0x80922280u);
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    NV_R(31, R(3));
    R(3) = 395;
    R(4) = R(31);
    BL(0x809222ACu, hle_fn_800CD9C0);
    R(4) = R(31);
    R(3) = 394;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x809222C4u, hle_fn_800CD9C0);
    R(4) = R(31);
    R(3) = 745;
    R(5) = 0;
    R(6) = 0;
    BL(0x809222D8u, hle__Z20CreateParentedObjectsPvic);
    gm_set_u32(R(31) + 200, R(3));
    R(3) = 1;
}

/* 0x80922300: whether its children are all created (fBase_c::hasUninitialisedProcesses) (by use) */
static void mv_childrenReady(GM_CTX) {
    I2_FN(0x80922300u);
    NV_R(31, R(3));
    BL(0x80922318u, hle_hasUninitialisedProcesses__7fBase_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 200);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(3) + 600);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x80922360: probably the scene's effect resources loaded (fn_80092FD0 ..) (by use) */
static void mv_loadEffects(GM_CTX) {
    I2_FN(0x80922360u);
    R(3) = 13;
    R(4) = 0;
    NV_R(31, 0x80430000u);
    R(5) = gm_u32(MHEAP_ARCHIVEHEAP);
    BL(0x80922388u, hle_fn_80092FD0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(5) = gm_u32(R(31) - 23476);
    R(3) = 13;
    R(4) = 0;
    BL(0x809223ACu, hle_fn_800930A0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(5) = R(3);
    R(4) = R(30);
    R(3) = 13;
    BL(0x809223CCu, hle_fn_80093440);
    R(3) = 1;
}

/* 0x809223F0: the scene's sounds loaded (dAudio::loadSceneSnd) (by use) */
static void mv_loadSound(GM_CTX) {
    I2_FN(0x809223F0u);
    BL(0x80922400u, hle_loadSceneSnd__6dAudioFv);
    R(3) = 1;
}

/* 0x80922420: whether the scene's sounds are in (dAudio::isLoadedSceneSnd) (by use) */
static void mv_soundLoaded(GM_CTX) {
    I2_FN(0x80922420u);
    BL(0x80922430u, hle_isLoadedSceneSnd__6dAudioFv);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80922450: the scene's draw put in the draw hook (0x8042A058) (by use) */
static void mv_setDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = gm_u32(DGRAPH_C_MS_INSTANCE);
    R(5) = FN_MV_DRAWSCENE;
    R(3) = 1;
    gm_set_u32(R(4) + 0, R(5));
}

/* 0x80922470: dScMovie_c::dScMovie_c (by use: the build's constructor, the vtable 0x8098D320) */
static void mv_ctor(GM_CTX) {
    I2_FN(0x80922470u);
    NV_R(30, R(3));
    BL(0x8092248Cu, hle___ct__8dScene_cFv);
    R(3) = MV_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(3) = R(30) + 116;
    R(4) = MV_DATA_D190;
    R(5) = 8;
    BL(0x809224ACu, hle_setup__13FunctionChainFPPFPv_bUs);
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(0) = R(30) + 124;
    gm_set_u32(QUAKE_P, R(0));
    R(3) = gm_u32(R(3) - 23416);
    NV_R(31, R(30) + 204);
    R(4) = 1;
    R(5) = gm_u32(R(3) + 1468);
    R(3) = R(31);
    BL(0x809224D4u, hle___ct__15NMSndObjectBaseFQ215NMSndObjectBase8OBJ_TYPERQ34nw4r3snd18SoundArchivePlayer);
    R(3) = MV_DATA_D3D0;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(31) + 100;
    R(4) = FN_MV_CLEAR;
    R(5) = FN_MV_SOUNDHANDLEDTOR;
    R(6) = 4;
    R(7) = 7;
    BL(0x80922500u, __construct_array_802DC9A0);
    R(3) = R(31);
    R(4) = 0;
    R(5) = 5;
    BL(0x80922510u, hle_SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii);
    R(0) = 7;
    R(5) = MV_VTABLE2;
    R(6) = 1;
    gm_set_u32(R(31) + 84, R(0));
    R(4) = 0x80430000u;
    R(0) = R(30) + 116;
    R(3) = R(30);
    gm_set_u32(R(31) + 88, R(6));
    gm_set_u32(R(31) + 0, R(5));
    gm_set_u32(SCMOVIE_P, R(30));
    gm_set_u32(R(30) + 112, R(0));
}

/* 0x80922560: the word at this cleared (by use) */
static void mv_clear(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x80922570: (this, flags): a sound handle's destructor (SoundHandle::DetachSound, then operator delete) (by use) */
static void mv_soundHandleDtor(GM_CTX) {
    I2_FN(0x80922570u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            BL(0x8092259Cu, hle_DetachSound__Q34nw4r3snd11SoundHandleFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809225ACu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x809225D0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8098D3D0) (by use) */
static void mv_stateIfD3D0_dtor(GM_CTX) {
    I2_FN(0x809225D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 4;
        R(4) = FN_MV_SOUNDHANDLEDTOR;
        R(6) = 7;
        R(3) = R(3) + 100;
        BL(0x8092260Cu, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80922618u, hle___dt__15NMSndObjectBaseFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80922628u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80922650: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8098D3A0) (by use) */
static void mv_stateIfD3A0_dtor(GM_CTX) {
    I2_FN(0x80922650u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(5) = 4;
            R(4) = FN_MV_SOUNDHANDLEDTOR;
            R(6) = 7;
            R(3) = R(3) + 100;
            BL(0x80922690u, __destroy_arr_802DCA98);
            R(3) = R(30);
            R(4) = 0;
            BL(0x8092269Cu, hle___dt__15NMSndObjectBaseFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x809226ACu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x809226D0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void mv_sw_dtor(GM_CTX) {
    I2_FN(0x809226D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(5) = 4;
            R(4) = FN_MV_SOUNDHANDLEDTOR;
            R(6) = 7;
            R(3) = R(3) + 100;
            BL(0x80922714u, __destroy_arr_802DCA98);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80922720u, hle___dt__15NMSndObjectBaseFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80922730u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x80922750: dScMovie_c::dtor (vtable 0x8098D320 + 0x48) */
static void mv_dtor(GM_CTX) {
    I2_FN(0x80922750u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0xCCu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    R(3) = 0x80430000u;
    R(0) = 0;
    gm_set_u32(SCMOVIE_P, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31) + 100;
                R(4) = FN_MV_SOUNDHANDLEDTOR;
                R(5) = 4;
                R(6) = 7;
                BL(0x809227ACu, __destroy_arr_802DCA98);
                R(3) = R(31);
                R(4) = 0;
                BL(0x809227B8u, hle___dt__15NMSndObjectBaseFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(0) = a_ + 0x7Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(0) = 0;
        gm_set_u32(QUAKE_P, R(0));
    }
    R(3) = R(29);
    R(4) = 0;
    BL(0x809227D8u, hle___dt__8dScene_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x809227E8u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80922810: dScMovie_c::create (vtable 0x8098D320 + 0x8) */
static void mv_create(GM_CTX) {
    I2_FN(0x80922810u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 1;
    R(0) = 255;
    NV_R(31, R(3));
    R(6) = gm_u32(R(3) + FB_PARAM);
    R(6) = R(6) & 0x3u;
    gm_set_u32(R(3) + 408, R(6));
    R(3) = sp + 8;
    R(4) = gm_u32(R(4) - 23848);
    gm_set_u8(R(4) + 2960, (uint8_t)R(5));
    gm_set_u32(sp + 8, R(0));
    BL(0x80922850u, hle_fn_800E4850);
    R(3) = 0;
    BL(0x80922858u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(3) = R(31);
    BL(0x80922860u, hle_fn_2_1B5AD0);
    R(3) = 1;
    BL(0x80922868u, hle_fn_800E4830);
    R(4) = 0x80940000u;
    R(3) = 0x80940000u;
    LFS(1, F_0_DE78);
    R(4) = 0;
    LFS(0, F_1);
    R(0) = -1;
    gm_set_u32(R(31) + 192, R(4));
    R(3) = 0;
    gm_set_u32(R(31) + 196, R(4));
    gm_set_u32(R(31) + 332, R(4));
    gm_set_u32(R(31) + 356, R(4));
    gm_set_u32(R(31) + 336, R(4));
    gm_set_u32(R(31) + 340, R(4));
    gm_set_u32(R(31) + 344, R(4));
    gm_set_u32(R(31) + 348, R(4));
    gm_set_u32(R(31) + 352, R(4));
    gm_set_u32(R(31) + 360, R(4));
    STFS(R(31) + 388, 1);
    STFS(R(31) + 392, 1);
    STFS(R(31) + 396, 0);
    gm_set_u32(R(31) + 404, R(0));
    gm_set_u8(R(31) + 412, (uint8_t)R(4));
    gm_set_u8(R(31) + 413, (uint8_t)R(4));
    gm_set_u8(R(31) + 414, (uint8_t)R(4));
    STFS(R(31) + 416, 1);
    BL(0x809228D0u, VIEnableDimming_801BE2F0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x809228F0: dScMovie_c::preExecute (vtable 0x8098D320 + 0x24) */
static void mv_preExecute(GM_CTX) {
    I2_FN(0x809228F0u);
    BL(0x80922900u, hle_beforeExecute__8dScene_cFv);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80922920: dScMovie_c::execute (vtable 0x8098D320 + 0x20) */
static void mv_execute(GM_CTX) {
    I2_FN(0x80922920u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = gm_u32(R(3) + 408);
    R(4) = 0x80430000u;
    NV_R(29, gm_u32(SAVE_MNG_P));
    R(4) = 0x43300000u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    NV_R(28, 0);
    gm_set_u32(sp + 24, R(4));
    NV_R(27, R(3));
    NV_R(30, MV_RO_DE78);
    NV_R(31, MV_PROFILE);
    gm_set_u32(sp + 32, R(4));
    gm_set_u8(R(3) + 413, (uint8_t)R(28));
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(3) + 332);
        if (CMPS(R(0), 60) == 0) {
            R(3) = 1;
            BL(0x80922984u, hle_fn_800B5280);
        }
        R(0) = gm_u32(R(27) + 332);
        if (CMPS(R(0), 500) == 0) {
            BL(0x80922994u, hle_fn_800B52C0);
        }
    }
    R(0) = gm_u32(R(27) + 408);
    if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u32(R(27) + 332);
        if (CMPS(R(0), 3100) == 0) {
            R(3) = 0x80430000u;
            R(4) = -1;
            R(3) = gm_u32(R(3) - 24512);
            BL(0x809229BCu, hle_getSaveGame__10dSaveMng_cFSc);
            R(4) = 8;
            R(5) = 1;
            BL(0x809229C8u, hle_fn_800CE350);
            R(0) = R(3) & 0xFFu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 3;
                BL(0x809229D8u, hle_fn_800B5280);
            } else {
                R(3) = 2;
                BL(0x809229E4u, hle_fn_800B5280);
            }
        }
        R(0) = gm_u32(R(27) + 332);
        if (CMPS(R(0), 3400) == 0) {
            BL(0x809229F4u, hle_fn_800B52C0);
        }
    }
    R(3) = R(27) + 124;
    BL(0x809229FCu, hle_fn_800D8EA0);
    R(0) = gm_u32(R(27) + 356);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_22 = 0;
    int skip_25 = 0;
    int skip_26 = 0;
    int skip_27 = 0;
    int skip_28 = 0;
    int skip_29 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_22 = 1;
        }
        if (!skip_22) {
            if (CMPS(R(0), 10) == 0) {
                skip_25 = 1;
            }
            if (!skip_25) {
                if (CMPS(R(0), 11) == 0) {
                    skip_26 = 1;
                }
                if (!skip_26) {
                    if (CMPS(R(0), 12) == 0) {
                        skip_27 = 1;
                    }
                    if (!skip_27) {
                        if (CMPS(R(0), 13) == 0) {
                            skip_28 = 1;
                        }
                        if (!skip_28) {
                            skip_29 = 1;
                        }
                    }
                }
            }
        }
    }
    if (!skip_29) {
        if (!skip_28) {
            if (!skip_27) {
                if (!skip_26) {
                    if (!skip_25) {
                        if (!skip_22) {
                            R(0) = gm_u32(R(27) + 408);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                            int skip_21 = 0;
                            if (!CR_BIT(ctx, 1)) {
                                NV_R(26, 0x80430000u);
                                R(5) = R(31) + 1128;
                                R(3) = gm_u32(D_8042A038);
                                R(4) = R(31) + 1068;
                                R(3) = R(3) + 4;
                                BL(0x80922A58u, hle__Z19RetrieveFileFromArcPvPcS0_);
                                R(6) = gm_u32(R(26) - 24520);
                                NV_R(26, R(3));
                                R(5) = R(31) + 1152;
                                R(4) = R(31) + 1080;
                                R(3) = R(6) + 4;
                                BL(0x80922A70u, hle__Z19RetrieveFileFromArcPvPcS0_);
                                skip_21 = 1;
                            }
                            if (!skip_21) {
                                if (CMPS(R(0), 2) == 0) {
                                    NV_R(26, 0x80430000u);
                                    R(5) = R(31) + 1180;
                                    R(3) = gm_u32(D_8042A038);
                                    R(4) = R(31) + 1068;
                                    R(3) = R(3) + 4;
                                    BL(0x80922A94u, hle__Z19RetrieveFileFromArcPvPcS0_);
                                    R(6) = gm_u32(R(26) - 24520);
                                    NV_R(26, R(3));
                                    R(5) = R(31) + 1208;
                                    R(4) = R(31) + 1080;
                                    R(3) = R(6) + 4;
                                    BL(0x80922AACu, hle__Z19RetrieveFileFromArcPvPcS0_);
                                    skip_21 = 1;
                                }
                                if (!skip_21) {
                                    NV_R(26, 0x80430000u);
                                    R(5) = R(31) + 1236;
                                    R(3) = gm_u32(D_8042A038);
                                    R(4) = R(31) + 1068;
                                    R(3) = R(3) + 4;
                                    BL(0x80922AC8u, hle__Z19RetrieveFileFromArcPvPcS0_);
                                    R(6) = gm_u32(R(26) - 24520);
                                    NV_R(26, R(3));
                                    R(5) = R(31) + 1268;
                                    R(4) = R(31) + 1080;
                                    R(3) = R(6) + 4;
                                    BL(0x80922AE0u, hle__Z19RetrieveFileFromArcPvPcS0_);
                                }
                            }
                            R(4) = gm_u32(R(27) + 356);
                            gm_set_u32(R(27) + 192, R(26));
                            R(0) = R(4) + 1;
                            gm_set_u32(R(27) + 196, R(3));
                            gm_set_u32(R(27) + 356, R(0));
                        }
                        R(0) = gm_u32(R(27) + 336);
                        R(5) = gm_u32(R(27) + 192);
                        R(4) = ((int32_t)R(0) * 36);
                        R(3) = gm_u32(R(27) + 332);
                        R(0) = gm_u32(R(5) + R(4));
                        if (CMPS(R(3), R(0)) >= 0) {
                            R(3) = R(5) + R(4);
                            R(0) = gm_u32(R(3) + 4);
                            if (CMPS(R(0), 1) == 0) {
                                R(0) = gm_u32(R(3) + 8);
                                gm_set_u32(R(27) + 360, R(0));
                            }
                            R(0) = gm_u32(R(27) + 336);
                            R(3) = gm_u32(R(27) + 192);
                            R(0) = ((int32_t)R(0) * 36);
                            R(3) = R(3) + R(0);
                            R(0) = gm_u32(R(3) + 4);
                            if (CMPS(R(0), 5) == 0) {
                                R(0) = gm_u32(R(27) + 408);
                                if (CMPS(R(0), 0) == 0) {
                                    R(0) = -1;
                                    gm_set_u32(R(27) + 404, R(0));
                                }
                                NV_R(28, 1);
                            }
                            R(3) = gm_u32(R(27) + 336);
                            if (CMPS(R(3), 500) <= 0) {
                                R(0) = R(3) + 1;
                                gm_set_u32(R(27) + 336, R(0));
                            }
                        }
                        R(0) = gm_u32(R(27) + 344);
                        R(3) = gm_u32(R(27) + 192);
                        R(0) = ((int32_t)R(0) * 36);
                        R(5) = gm_u32(R(27) + 332);
                        R(4) = gm_u32(R(3) + R(0));
                        cr_cmp_s(ctx, 1, (int32_t)R(5), (int32_t)R(4));
                        if (!CR_BIT(ctx, 4)) {
                            R(8) = R(3) + R(0);
                            R(0) = gm_u32(R(8) + 4);
                            if (CMPS(R(0), 4) == 0) {
                                if (CR_BIT(ctx, 6)) {
                                    R(0) = gm_u32(R(8) + 12);
                                    R(3) = R(31) + 968;
                                    { uint32_t ea_ = (R(30) + 16); FU(1) = ld64(base, ea_); }
                                    R(5) = sp + 8;
                                    R(0) = R(0) ^ 0x80000000u;
                                    gm_set_u32(sp + 28, R(0));
                                    R(4) = 0;
                                    R(6) = 0;
                                    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
                                    R(7) = 0;
                                    FS(0, F(0) - F(1));
                                    STFS(sp + 8, 0);
                                    R(0) = gm_u32(R(8) + 16);
                                    R(0) = R(0) ^ 0x80000000u;
                                    gm_set_u32(sp + 36, R(0));
                                    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
                                    FS(0, F(0) - F(1));
                                    STFS(sp + 12, 0);
                                    R(0) = gm_u32(R(8) + 20);
                                    R(0) = R(0) ^ 0x80000000u;
                                    gm_set_u32(sp + 28, R(0));
                                    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
                                    FS(0, F(0) - F(1));
                                    STFS(sp + 16, 0);
                                    R(0) = gm_u32(R(8) + 8);
                                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                                    R(3) = gm_u32(R(3) + R(0));
                                    BL(0x80922C10u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                                    R(0) = 1;
                                    gm_set_u8(R(27) + 413, (uint8_t)R(0));
                                }
                            }
                            R(3) = gm_u32(R(27) + 344);
                            if (CMPS(R(3), 500) <= 0) {
                                R(0) = R(3) + 1;
                                gm_set_u32(R(27) + 344, R(0));
                            }
                        }
                        R(0) = gm_u32(R(27) + 352);
                        R(3) = gm_u32(R(27) + 192);
                        R(0) = ((int32_t)R(0) * 36);
                        R(5) = gm_u32(R(27) + 332);
                        R(4) = gm_u32(R(3) + R(0));
                        cr_cmp_s(ctx, 1, (int32_t)R(5), (int32_t)R(4));
                        if (!CR_BIT(ctx, 4)) {
                            R(4) = R(3) + R(0);
                            R(0) = gm_u32(R(4) + 4);
                            if (CMPS(R(0), 6) == 0) {
                                if (CR_BIT(ctx, 6)) {
                                    R(3) = 0x80430000u;
                                    R(5) = gm_u32(R(4) + 8);
                                    R(3) = gm_u32(R(3) - 24568);
                                    R(4) = -1;
                                    R(6) = 0;
                                    BL(0x80922C74u, hle_fn_800D8E40);
                                }
                            }
                            R(3) = gm_u32(R(27) + 352);
                            if (CMPS(R(3), 500) <= 0) {
                                R(0) = R(3) + 1;
                                gm_set_u32(R(27) + 352, R(0));
                            }
                        }
                        R(0) = gm_u32(R(27) + 340);
                        R(5) = gm_u32(R(27) + 192);
                        R(4) = ((int32_t)R(0) * 36);
                        R(3) = gm_u32(R(27) + 332);
                        R(0) = gm_u32(R(5) + R(4));
                        if (CMPS(R(3), R(0)) > 0) {
                            R(3) = R(5) + R(4);
                            R(0) = gm_u32(R(3) + 4);
                            if (CMPS(R(0), 2) == 0) {
                                R(0) = gm_u32(R(3) + 8);
                                { uint32_t ea_ = (R(30) + 16); FU(1) = ld64(base, ea_); }
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(sp + 36, R(0));
                                { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
                                FS(0, F(0) - F(1));
                                STFS(R(27) + 364, 0);
                                R(0) = gm_u32(R(3) + 12);
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(sp + 28, R(0));
                                { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
                                FS(0, F(0) - F(1));
                                STFS(R(27) + 368, 0);
                                R(0) = gm_u32(R(3) + 16);
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(sp + 36, R(0));
                                { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
                                FS(0, F(0) - F(1));
                                STFS(R(27) + 372, 0);
                                R(0) = gm_u32(R(3) + 20);
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(sp + 28, R(0));
                                { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
                                FS(0, F(0) - F(1));
                                STFS(R(27) + 376, 0);
                                R(0) = gm_u32(R(3) + 24);
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(sp + 36, R(0));
                                { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
                                FS(0, F(0) - F(1));
                                STFS(R(27) + 380, 0);
                                R(0) = gm_u32(R(3) + 28);
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(sp + 28, R(0));
                                { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
                                FS(0, F(0) - F(1));
                                STFS(R(27) + 384, 0);
                                R(0) = gm_u32(R(3) + 32);
                                gm_set_u32(R(27) + 400, R(0));
                                gm_set_u32(R(27) + 404, R(0));
                            }
                            R(3) = gm_u32(R(27) + 340);
                            if (CMPS(R(3), 500) <= 0) {
                                R(0) = R(3) + 1;
                                gm_set_u32(R(27) + 340, R(0));
                            }
                        }
                        for (;;) {
                            R(0) = gm_u32(R(27) + 348);
                            R(4) = gm_u32(R(27) + 196);
                            R(0) = ((int32_t)R(0) * 36);
                            R(3) = gm_u32(R(27) + 332);
                            { uint32_t ea_ = R(4) + R(0); R(0) = ld32(base, ea_); R(4) = ea_; }
                            if (CMPS(R(3), R(0)) == 0) {
                                R(0) = gm_u32(R(4) + 4);
                                if (CMPS(R(0), 3) == 0) {
                                    R(4) = gm_u32(R(4) + 8);
                                    R(3) = R(27) + 204;
                                    R(5) = 0;
                                    BL(0x80922DA0u, hle_fn_80199E90);
                                }
                                R(3) = gm_u32(R(27) + 348);
                                if (CMPS(R(3), 500) <= 0) {
                                    R(0) = R(3) + 1;
                                    gm_set_u32(R(27) + 348, R(0));
                                    GM_LOOP(); continue;
                                }
                            }
                            break;
                        }
                        R(0) = gm_u32(R(27) + 408);
                        if (CMPS(R(0), 2) >= 0) {
                            R(3) = R(29);
                            R(4) = -1;
                            BL(0x80922DD0u, hle_getSaveGame__10dSaveMng_cFSc);
                            R(4) = 8;
                            R(5) = 1;
                            BL(0x80922DDCu, hle_fn_800CE350);
                            R(0) = R(3) & 0xFFu;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 0x80430000u;
                                R(3) = gm_u32(R(3) - 24752);
                                R(3) = gm_u32(R(3) + 4);
                                R(0) = gm_u32(R(3) + 28);
                                R(0) = R(0) & 0x10u;
                                CR0(ctx, R(0));
                                if (!CR_BIT(ctx, 2)) {
                                    NV_R(28, 1);
                                }
                            }
                        }
                        if (CMPS(R(28), 0) != 0) {
                            R(3) = gm_u32(R(27) + 408);
                            R(0) = 1;
                            gm_set_u8(R(27) + 412, (uint8_t)R(0));
                            if (CMPS(R(3), 0) == 0) {
                                R(0) = 10;
                                gm_set_u32(R(27) + 356, R(0));
                                skip_29 = 1;
                            }
                            if (!skip_29) {
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                int skip_23 = 0;
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = 0;
                                    R(4) = 0;
                                    BL(0x80922E3Cu, hle_startTitle__17dScRestartCrsin_cFUcb);
                                    skip_23 = 1;
                                }
                                if (!skip_23) {
                                    if (CMPS(R(3), 2) == 0) {
                                        R(3) = 0x80430000u;
                                        R(3) = gm_u32(R(3) - 24708);
                                        BL(0x80922E54u, hle_fn_800BB880);
                                        skip_23 = 1;
                                    }
                                    if (!skip_23) {
                                        if (CMPS(R(3), 3) == 0) {
                                            R(3) = R(29);
                                            R(4) = -1;
                                            BL(0x80922E6Cu, hle_getSaveGame__10dSaveMng_cFSc);
                                            R(4) = 8;
                                            R(5) = 1;
                                            BL(0x80922E78u, hle_fn_800CE350);
                                            R(0) = R(3) & 0xFFu;
                                            CR0(ctx, R(0));
                                            if (CR_BIT(ctx, 2)) {
                                                R(3) = 0;
                                                BL(0x80922E88u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
                                                R(3) = 4;
                                                R(4) = 0;
                                                R(5) = 0;
                                                BL(0x80922E98u, hle_DoSceneChange__FUsUiUi);
                                            } else {
                                                R(3) = 0;
                                                BL(0x80922EA4u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
                                                BL(0x80922EA8u, hle_fn_80102A40);
                                                R(4) = R(3);
                                                R(3) = 3;
                                                R(5) = 0;
                                                BL(0x80922EB8u, hle_DoSceneChange__FUsUiUi);
                                            }
                                        }
                                    }
                                }
                                R(3) = gm_u32(R(27) + 356);
                                R(0) = R(3) + 1;
                                gm_set_u32(R(27) + 356, R(0));
                            }
                        }
                        if (!skip_29) {
                            R(0) = gm_u8(R(27) + 412);
                            if (CMPS(R(0), 0) != 0) {
                                skip_29 = 1;
                            }
                            if (!skip_29) {
                                R(3) = gm_u32(R(27) + 332);
                                R(0) = R(3) + 1;
                                gm_set_u32(R(27) + 332, R(0));
                                skip_29 = 1;
                            }
                        }
                    }
                    if (!skip_29) {
                        R(3) = R(29);
                        R(4) = -1;
                        BL(0x80922EECu, hle_getSaveGame__10dSaveMng_cFSc);
                        R(4) = 0;
                        R(5) = 1;
                        BL(0x80922EF8u, hle_fn_800CE360);
                        R(3) = R(29);
                        BL(0x80922F00u, hle_fn_800E1690);
                        R(3) = R(29);
                        BL(0x80922F08u, hle_calcCRC__10dSaveMng_cFv);
                        R(3) = R(29);
                        BL(0x80922F10u, hle_startNandSave__10dSaveMng_cFv);
                        R(3) = gm_u32(R(27) + 356);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(27) + 356, R(0));
                        skip_29 = 1;
                    }
                }
                if (!skip_29) {
                    R(3) = R(29);
                    BL(0x80922F28u, hle_fn_800E0430);
                    if (CMPS(R(3), 0) != 0) {
                        skip_29 = 1;
                    }
                    if (!skip_29) {
                        R(3) = 0x80430000u;
                        R(3) = gm_u32(R(3) - 24648);
                        R(4) = gm_u32(R(3) + 120);
                        if (CMPS(R(4), 0) != 0) {
                            R(3) = 0x80430000u;
                            R(0) = 1;
                            R(3) = gm_u32(R(3) - 23848);
                            gm_set_u8(R(3) + 2959, (uint8_t)R(0));
                            gm_set_u32(R(3) + 2896, R(4));
                            R(3) = gm_u32(R(27) + 356);
                            R(0) = R(3) + 1;
                            gm_set_u32(R(27) + 356, R(0));
                            skip_29 = 1;
                        }
                        if (!skip_29) {
                            R(0) = 13;
                            gm_set_u32(R(27) + 356, R(0));
                            skip_29 = 1;
                        }
                    }
                }
            }
            if (!skip_29) {
                BL(0x80922F78u, hle__Z20CheckIfWeCantDoStuffv);
                if (CMPS(R(3), 0) != 0) {
                    skip_29 = 1;
                }
                if (!skip_29) {
                    R(3) = gm_u32(R(27) + 356);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(27) + 356, R(0));
                    skip_29 = 1;
                }
            }
        }
        if (!skip_29) {
            R(3) = R(29);
            R(4) = -1;
            BL(0x80922F9Cu, hle_getSaveGame__10dSaveMng_cFSc);
            R(4) = 0;
            R(5) = 1;
            BL(0x80922FA8u, hle_fn_800CE380);
            R(3) = 0;
            BL(0x80922FB0u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
            BL(0x80922FB4u, hle_fn_80102A40);
            R(4) = R(3);
            R(3) = 3;
            R(5) = 0;
            BL(0x80922FC4u, hle_DoSceneChange__FUsUiUi);
            R(3) = gm_u32(R(27) + 356);
            R(0) = R(3) + 1;
            gm_set_u32(R(27) + 356, R(0));
        }
    }
    R(0) = gm_u8(R(27) + 412);
    if (CMPS(R(0), 0) != 0) {
        R(11) = sp + 64;
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(27) + 404);
    if (CMPS(R(0), 0) >= 0) {
        R(4) = gm_u32(R(27) + 400);
        R(3) = R(0) ^ 0x80000000u;
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(0) = R(4) ^ 0x80000000u;
        if (!CR_BIT(ctx, 1)) {
            LFS(0, R(30) + 0);
            STFS(R(27) + 416, 0);
        } else {
            gm_set_u32(sp + 36, R(3));
            { uint32_t ea_ = (R(30) + 16); FU(3) = ld64(base, ea_); }
            gm_set_u32(sp + 28, R(0));
            { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
            FS(2, F(0) - F(3));
            LFS(0, R(30) + 4);
            FS(1, F(1) - F(3));
            FS(1, F(2) / F(1));
            FS(0, F(0) - F(1));
            STFS(R(27) + 416, 0);
        }
        LFS(0, R(27) + 384);
        LFS(2, R(27) + 372);
        R(0) = gm_u8(R(27) + 412);
        FS(1, F(0) - F(2));
        LFS(5, R(27) + 416);
        LFS(0, R(30) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        LFS(6, R(27) + 376);
        FS(1, F(5) * F(1));
        LFS(7, R(27) + 364);
        LFS(4, R(27) + 380);
        FS(1, F(2) + F(1));
        LFS(3, R(27) + 368);
        FS(6, F(6) - F(7));
        FS(2, F(4) - F(3));
        FS(0, F(1) / F(0));
        STFS(R(27) + 396, 0);
        FS(1, F(5) * F(6));
        FS(0, F(5) * F(2));
        FS(1, F(7) + F(1));
        FS(0, F(3) + F(0));
        STFS(R(27) + 388, 1);
        STFS(R(27) + 392, 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(27) + 404);
            if (CMPS(R(3), 0) != 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(27) + 404, R(0));
            }
        }
    }
    R(0) = gm_u32(R(27) + 332);
    if (CMPS(R(0), 20) > 0) {
        R(0) = gm_u32(R(27) + 408);
        if (CMPS(R(0), 1) == 0) {
            R(4) = 0x80430000u;
            R(3) = 0x80430000u;
            R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
            R(3) = gm_u32(R(3) - 24752);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(3) + R(0);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 28);
            R(0) = R(0) & 0xF0Fu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0;
                R(4) = 0;
                BL(0x809230F4u, hle_startTitle__17dScRestartCrsin_cFUcb);
                R(0) = 1;
                gm_set_u8(R(27) + 412, (uint8_t)R(0));
            }
        }
    }
    R(11) = sp + 64;
    R(3) = 1;
}

/* 0x80923120: the draw hook (0x8042A058) cleared (by use) */
static void mv_clearDraw(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 0;
    R(3) = gm_u32(R(3) - 24744);
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x80923140: dScMovie_c::doDelete (vtable 0x8098D320 + 0x14) */
static void mv_doDelete(GM_CTX) {
    I2_FN(0x80923140u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(0) = 0;
    NV_R(31, MV_PROFILE);
    NV_R(29, R(3));
    R(4) = gm_u32(R(4) - 23848);
    gm_set_u8(R(4) + 2960, (uint8_t)R(0));
    BL(0x80923178u, hle_CleanUpEffectThings__Fv);
    R(3) = 13;
    BL(0x80923180u, hle_FreeEffects__Fi);
    R(3) = 13;
    BL(0x80923188u, hle_FreeBreff__Fi);
    R(3) = 13;
    BL(0x80923190u, hle_FreeBreft__Fi);
    R(4) = 0x80430000u;
    R(3) = R(29);
    NV_R(30, gm_u32(D_8042A038));
    R(4) = 0;
    BL(0x809231A4u, hle_fn_2_1B5B30);
    R(4) = R(31) + 1080;
    R(3) = R(30) + 4;
    BL(0x809231B0u, hle_DVD_FreeFile__FPvPc);
    R(4) = R(31) + 1068;
    R(3) = R(30) + 4;
    BL(0x809231BCu, hle_DVD_FreeFile__FPvPc);
    R(0) = gm_u32(R(29) + 408);
    if (CMPS(R(0), 1) <= 0) {
        NV_R(31, R(31) + 284);
        NV_R(29, 0);
        for (;;) {
            R(4) = gm_u32(R(31) + 0);
            R(3) = R(30) + 4;
            BL(0x809231DCu, hle_DVD_FreeFile__FPvPc);
            NV_R(29, R(29) + 1);
            NV_R(31, R(31) + 4);
            if (CMPU(R(29), 0x19u) >= 0) break;
            GM_LOOP();
        }
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        NV_R(31, R(31) + 416);
        NV_R(29, 0);
        for (;;) {
            R(4) = gm_u32(R(31) + 0);
            R(3) = R(30) + 4;
            BL(0x8092320Cu, hle_DVD_FreeFile__FPvPc);
            NV_R(29, R(29) + 1);
            NV_R(31, R(31) + 4);
            if (CMPU(R(29), 0x7u) >= 0) break;
            GM_LOOP();
        }
        NV_R(31, gm_u32(sp + 28));
        R(3) = 1;
        return;
    }
    NV_R(31, R(31) + 480);
    NV_R(29, 0);
    for (;;) {
        R(4) = gm_u32(R(31) + 0);
        R(3) = R(30) + 4;
        BL(0x80923234u, hle_DVD_FreeFile__FPvPc);
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        if (CMPU(R(29), 0xCu) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80923270: dScMovie_c::draw (vtable 0x8098D320 + 0x2C) */
static void mv_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80923280: the 3D scene made (MakeScene), its light set up (by use) */
static void mv_makeScene(GM_CTX) {
    I2_FN(0x80923280u);
    R(4) = 0x80430000u;
    R(5) = 8;
    R(6) = 2;
    R(7) = 1;
    R(8) = 0;
    NV_R(31, R(3));
    R(3) = gm_u32(D_8042AE10);
    R(4) = 36;
    BL(0x809232B4u, hle_MakeScene);
    R(3) = R(31);
    R(4) = 0;
    BL(0x809232C0u, hle_fn_2_1B5B40);
}

/* 0x809232E0: the 3D scene freed (FreeScene) (by use) */
static void mv_freeScene(GM_CTX) {
    R(3) = R(4);
    hle__Z9FreeScenei(ctx, base); return;
}

/* 0x809232F0: the scene's light animation (GetAnmScn, BindAnmScn, AssignAnmScnToLightInfo) (by use) */
static void mv_loadLightAnim(GM_CTX) {
    I2_FN(0x809232F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80430000u;
    NV_R(28, R(4));
    NV_R(30, gm_u32(D_8042A038));
    NV_R(27, R(3));
    NV_R(31, MV_PROFILE);
    R(3) = R(28);
    BL(0x80923324u, hle_GetSceneLightInfo);
    NV_R(29, R(3));
    R(3) = R(28);
    BL(0x80923330u, hle_VMBASEGetVirtualAddrFromPageInMRAM);
    R(5) = R(31) + 1300;
    R(4) = R(31) + 1320;
    R(3) = R(30) + 4;
    BL(0x80923340u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 20, R(3));
    R(4) = R(31) + 1332;
    R(3) = sp + 20;
    BL(0x80923350u, hle_GetAnmScn);
    gm_set_u32(sp + 16, R(3));
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 16;
    BL(0x80923364u, hle_BindAnmScn);
    R(0) = gm_u32(sp + 16);
    R(4) = 0x80940000u;
    LFS(1, F_0_DE78);
    R(3) = R(29);
    gm_set_u32(sp + 8, R(0));
    R(4) = sp + 8;
    R(5) = -1;
    R(6) = 3;
    BL(0x80923388u, hle_AssignAnmScnToLightInfo);
    R(3) = R(27);
    R(4) = R(28);
    BL(0x80923394u, hle_fn_2_1B5C00);
    R(11) = sp + 48;
}

/* 0x809233B0: the scene's light (GetSceneLightInfo; its blight / blmap from the arc) (by use) */
static void mv_loadLight(GM_CTX) {
    I2_FN(0x809233B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    R(3) = gm_u32(R(3) + 408);
    NV_R(31, MV_PROFILE);
    NV_R(27, R(4));
    R(0) = R(3) - 2;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    NV_R(28, R(31) + 1344);
    if (!CR_BIT(ctx, 1)) {
        R(3) = sp + 72;
        R(4) = R(31) + 1364;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x809233F4u, sprintf_802E17DC);
        R(3) = sp + 8;
        R(4) = R(31) + 1392;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80923404u, sprintf_802E17DC);
        NV_R(28, R(31) + 1420);
    } else {
        R(3) = sp + 72;
        R(4) = R(31) + 1444;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8092341Cu, sprintf_802E17DC);
        R(3) = sp + 8;
        R(4) = R(31) + 1468;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8092342Cu, sprintf_802E17DC);
    }
    R(4) = 0x80430000u;
    R(3) = R(27);
    NV_R(30, gm_u32(D_8042A038));
    BL(0x8092343Cu, hle_GetSceneLightInfo);
    NV_R(29, R(3));
    R(4) = R(31) + 1320;
    R(3) = R(30) + 4;
    R(5) = sp + 72;
    BL(0x80923450u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(29);
    BL(0x8092345Cu, hle_LoadBlight);
    NV_R(29, gm_u32(R(29) + 20));
    R(4) = R(31) + 1320;
    R(3) = R(30) + 4;
    R(5) = sp + 8;
    BL(0x80923470u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(29);
    BL(0x8092347Cu, hle_LoadBlmap);
    R(3) = R(27);
    BL(0x80923484u, hle_VMBASEGetVirtualAddrFromPageInMRAM);
    NV_R(29, R(3));
    R(5) = R(28);
    R(4) = R(31) + 1320;
    R(3) = R(30) + 4;
    BL(0x80923498u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = R(29);
    BL(0x809234A4u, hle_fn_2_1AC160);
    R(11) = sp + 160;
}

/* 0x809234C0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098D320 + 0x70) */
static void mv_sw_getState(GM_CTX) {
    I2_FN(0x809234C0u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(4) = 0;
    NV_R(28, R(3));
    R(5) = R(28);
    R(0) = gm_u32(R(3) + 84);
    ctx->ctr = R(0);
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    int skip_30 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_30 = 1;
    }
    int skip_31 = 0;
    if (!skip_30) {
        for (;;) {
            R(0) = gm_u32(R(5) + 100);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + R(0);
                NV_R(31, R(3) + 100);
                skip_31 = 1;
                break;
            }
            if (skip_31) break;
            R(5) = R(5) + 4;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_31) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x80923548u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = R(30);
        BL(0x80923570u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        R(3) = R(31);
        return;
    }
    R(3) = 0;
}

/* 0x809235A0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098D320 + 0x74) */
static void mv_sw_getNewStateID(GM_CTX) {
    I2_FN(0x809235A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u32(R(3) + 84);
    NV_R(28, R(4));
    NV_R(27, R(3));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(4) = 0;
    R(5) = R(27);
    ctx->ctr = R(0);
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    int skip_32 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_32 = 1;
    }
    int skip_33 = 0;
    if (!skip_32) {
        for (;;) {
            R(0) = gm_u32(R(5) + 100);
            if (CMPS(R(0), 0) == 0) {
                R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + R(0);
                NV_R(31, R(3) + 100);
                skip_33 = 1;
                break;
            }
            if (skip_33) break;
            R(5) = R(5) + 4;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_33) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = 0;
        BL(0x80923628u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 48;
            return;
        }
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = R(30);
        BL(0x80923650u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        R(3) = 0x80430000u;
        R(4) = R(28);
        R(3) = gm_u32(R(3) - 23416);
        R(3) = gm_u32(R(3) + 256);
        BL(0x80923664u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
        if (CMPS(R(3), 1) == 0) {
            R(4) = R(31);
            R(3) = sp + 8;
            BL(0x80923678u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
            R(3) = gm_u32(sp + 8);
            if (CMPS(R(3), 0) != 0) {
                R(5) = R(29);
                R(4) = 0;
                BL(0x80923690u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
            }
            R(3) = sp + 8;
            BL(0x80923698u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
        }
        R(3) = R(31);
        R(11) = sp + 48;
        return;
    }
    R(3) = 0;
    R(11) = sp + 48;
}

/* 0x809236C0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098D320 + 0x78) */
static void mv_sw_getStateID(GM_CTX) {
    I2_FN(0x809236C0u);
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(6) = R(28);
    R(8) = gm_u32(R(3) + 84);
    ctx->ctr = R(8);
    cr_cmp_u(ctx, 0, R(8), 0x0u);
    int skip_34 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_34 = 1;
    }
    int skip_35 = 0;
    if (!skip_34) {
        for (;;) {
            R(7) = gm_u32(R(6) + 100);
            if (CMPS(R(7), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(7) + 156);
                } else {
                    R(0) = -1;
                }
                if (CMPU(R(4), R(0)) == 0) {
                    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                    R(4) = R(3) + R(0);
                    NV_R(31, R(4) + 100);
                    skip_35 = 1;
                    break;
                }
                if (skip_35) break;
            }
            if (skip_35) break;
            R(6) = R(6) + 4;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_35) {
        NV_R(31, 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    int skip_37 = 0;
    if (CR_BIT(ctx, 2)) {
        R(5) = R(28);
        R(4) = 0;
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            for (;;) {
                R(0) = gm_u32(R(5) + 100);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    R(3) = R(3) + R(0);
                    NV_R(31, R(3) + 100);
                    skip_37 = 1;
                    break;
                }
                if (skip_37) break;
                R(5) = R(5) + 4;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
        if (!skip_37) {
            NV_R(31, 0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = 0;
        BL(0x809237A8u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(31) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = R(30);
        BL(0x809237D0u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        R(3) = R(31);
        return;
    }
    R(3) = 0;
}

/* 0x80923800: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8098D320 + 0x7C) */
static void mv_sw_getOldStateID(GM_CTX) {
    I2_FN(0x80923800u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(8) = gm_u32(R(3) + 84);
    NV_R(30, R(5));
    NV_R(28, R(3));
    NV_R(31, R(6));
    NV_R(29, R(4));
    R(5) = 0;
    R(6) = R(28);
    ctx->ctr = R(8);
    cr_cmp_u(ctx, 0, R(8), 0x0u);
    int skip_38 = 0;
    if (!CR_BIT(ctx, 1)) {
        skip_38 = 1;
    }
    int skip_39 = 0;
    if (!skip_38) {
        for (;;) {
            R(7) = gm_u32(R(6) + 100);
            if (CMPS(R(7), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(7) + 156);
                } else {
                    R(0) = -1;
                }
                if (CMPU(R(4), R(0)) == 0) {
                    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                    R(4) = R(3) + R(0);
                    NV_R(27, R(4) + 100);
                    skip_39 = 1;
                    break;
                }
                if (skip_39) break;
            }
            if (skip_39) break;
            R(6) = R(6) + 4;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    if (!skip_39) {
        NV_R(27, 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    int skip_41 = 0;
    if (CR_BIT(ctx, 2)) {
        R(5) = R(28);
        R(4) = 0;
        ctx->ctr = R(8);
        if (CMPU(R(8), 0x0u) > 0) {
            for (;;) {
                R(0) = gm_u32(R(5) + 100);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    R(3) = R(3) + R(0);
                    NV_R(27, R(3) + 100);
                    skip_41 = 1;
                    break;
                }
                if (skip_41) break;
                R(5) = R(5) + 4;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
        if (!skip_41) {
            NV_R(27, 0);
        }
    }
    if (CMPS(R(27), 0) != 0) {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = 0;
        BL(0x809238E8u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
        R(0) = gm_u32(R(27) + 0);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            R(11) = sp + 48;
            return;
        }
        R(3) = 0x80430000u;
        R(4) = R(29);
        R(3) = gm_u32(R(3) - 23416);
        R(3) = gm_u32(R(3) + 256);
        BL(0x80923910u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
        if (CMPS(R(3), 1) == 0) {
            R(4) = R(27);
            R(3) = sp + 8;
            BL(0x80923924u, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
            R(3) = gm_u32(sp + 8);
            if (CMPS(R(3), 0) != 0) {
                R(5) = R(30);
                R(4) = 0;
                BL(0x8092393Cu, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
            }
            R(3) = sp + 8;
            BL(0x80923944u, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
        }
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = R(31);
        BL(0x80923958u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        R(3) = R(27);
        R(11) = sp + 48;
        return;
    }
    R(3) = 0;
    R(11) = sp + 48;
}

/* 0x80923980: the profile's build (RESTART_CRSIN): new dScRestartCrsin_c */
static void rc_build(GM_CTX) {
    I2_FN(0x80923980u);
    R(3) = 116;
    BL(0x80923994u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x809239A0u, hle_fn_2_1B6200);
    }
}

/* 0x809239B0: dScRestartCrsin_c::dScRestartCrsin_c (by use: the build's constructor, the vtable 0x8098D408) */
static void rc_ctor(GM_CTX) {
    I2_FN(0x809239B0u);
    NV_R(31, R(3));
    BL(0x809239C8u, hle___ct__8dScene_cFv);
    R(3) = R(31);
    R(4) = RC_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
}

/* 0x809239F0: dScRestartCrsin_c::dtor (vtable 0x8098D408 + 0x48) */
static void rc_dtor(GM_CTX) {
    I2_FN(0x809239F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80923A1Cu, hle___dt__8dScene_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80923A2Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80923A50: dScRestartCrsin_c::create (vtable 0x8098D408 + 0x8) */
static void rc_create(GM_CTX) {
    I2_FN(0x80923A50u);
    gptr sp = gm_frame_sp;
    R(3) = DSCRESTARTCRSIN_C_M_STAR;
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 2) == 0) {
        BL(0x80923A74u, hle_initGame__8dGameComFv);
    }
    R(5) = 0x80430000u;
    R(3) = 0;
    R(4) = gm_u32(DWARNINGMANAGER_C_M_WARN);
    R(0) = R(4) + 1;
    gm_set_u32(DWARNINGMANAGER_C_M_WARN, R(0));
    BL(0x80923A8Cu, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
    R(3) = 1;
    BL(0x80923A94u, hle_fn_800E1F70);
    R(0) = 255;
    gm_set_u32(sp + 8, R(0));
    R(3) = sp + 8;
    BL(0x80923AA4u, hle_fn_800E4850);
    R(3) = 1;
}

/* 0x80923AC0: dScRestartCrsin_c::preExecute (vtable 0x8098D408 + 0x24) */
static void rc_preExecute(GM_CTX) {
    I2_FN(0x80923AC0u);
    BL(0x80923AD0u, hle_beforeExecute__8dScene_cFv);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80923AF0: dScRestartCrsin_c::execute (vtable 0x8098D408 + 0x20) */
static void rc_execute(GM_CTX) {
    I2_FN(0x80923AF0u);
    R(3) = 0x80430000u;
    R(4) = DSCRESTARTCRSIN_C_M_STAR;
    R(3) = gm_u32(R(3) - 24708);
    BL(0x80923B10u, hle_startGame__7dInfo_cFRCQ27dInfo_c15StartGameInfo_s);
    R(3) = 1;
}

/* 0x80923B30: dScRestartCrsin_c::doDelete (vtable 0x8098D408 + 0x14) */
static void rc_doDelete(GM_CTX) {
    I2_FN(0x80923B30u);
    R(3) = 30;
    BL(0x80923B44u, hle_AXSetAuxCReturnVolume);
    R(3) = 30;
    BL(0x80923B4Cu, hle_fn_800E1F60);
    R(3) = 1;
}

/* 0x80923B60: dScRestartCrsin_c::draw (vtable 0x8098D408 + 0x2C) */
static void rc_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80923B70: the profile's build (SELECT): new dScSelect_c */
static void sl_build(GM_CTX) {
    I2_FN(0x80923B70u);
    R(3) = 116;
    BL(0x80923B88u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80923B98u, hle___ct__8dScene_cFv);
        R(3) = SL_DATA_D460;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80923BC0: the scene's deleting destructor (dScene_c's, then operator delete) (by use) */
static void sl_dtor(GM_CTX) {
    I2_FN(0x80923BC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80923BECu, hle___dt__8dScene_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80923BFCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void sa_test_scene(GM_CTX);   /* (below: RT_TEST_SCENE) */
static void sa_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=scenes) */
GM_HLE_VOID(fn_2_1A8940, A(0), OI_SIZE) { oi_build(GM_PASS); }
GM_HLE_INT (fn_2_1A8970, A(0), OI_SIZE) { oi_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1A8A20, A(0), OI_SIZE) { oi_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1A8A60, A(0), OI_SIZE) { oi_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1A8AA0, A(0), OI_SIZE) { oi_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1A8B00, A(0), OI_SIZE) { oi_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1A8B70, A(0), OI_SIZE) { oi_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1A8C00, A(0), OI_SIZE) { oi_create(GM_PASS); }
GM_HLE_INT (fn_2_1A8C90, A(0), OI_SIZE) { oi_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_1A8D70, A(0), OI_SIZE) { oi_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1A8E10, A(0), OI_SIZE) { oi_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1A8E80, A(0), OI_SIZE) { oi_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_1A8E90, A(0), OI_SIZE) { oi_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1A8ED0, A(0), OI_SIZE) { oi_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1A8EE0, A(0), OI_SIZE) { oi_cursor(GM_PASS); }
GM_HLE_VOID(fn_2_1A8F00, A(0), OI_SIZE) { oi_writeTexts(GM_PASS); }
GM_HLE_VOID(fn_2_1A8FC0, A(0), OI_SIZE) { oi_open(GM_PASS); }
GM_HLE_VOID(fn_2_1A9020, A(0), OI_SIZE) { oi_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_1A9030, A(0), OI_SIZE) { oi_close(GM_PASS); }
GM_HLE_VOID(fn_2_1A90F0, A(0), OI_SIZE) { oi_initializeState_Initial(GM_PASS); }
GM_HLE_VOID(fn_2_1A9100, A(0), OI_SIZE) { oi_executeState_Initial(GM_PASS); }
GM_HLE_VOID(fn_2_1A9190, A(0), OI_SIZE) { oi_finalizeState_Initial(GM_PASS); }
GM_HLE_VOID(fn_2_1A91B0, A(0), OI_SIZE) { oi_noop_16960(GM_PASS); }
GM_HLE_VOID(fn_2_1A91C0, A(0), OI_SIZE) { oi_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A91F0, A(0), OI_SIZE) { oi_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A9260, A(0), OI_SIZE) { oi_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A9270, A(0), OI_SIZE) { oi_initializeState_FirstButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A9280, A(0), OI_SIZE) { oi_executeState_FirstButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A92E0, A(0), OI_SIZE) { oi_finalizeState_FirstButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A92F0, A(0), OI_SIZE) { oi_initializeState_Select(GM_PASS); }
GM_HLE_VOID(fn_2_1A9300, A(0), OI_SIZE) { oi_executeState_Select(GM_PASS); }
GM_HLE_VOID(fn_2_1A9490, A(0), OI_SIZE) { oi_finalizeState_Select(GM_PASS); }
GM_HLE_VOID(fn_2_1A94A0, A(0), OI_SIZE) { oi_initializeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A9540, A(0), OI_SIZE) { oi_executeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A95A0, A(0), OI_SIZE) { oi_finalizeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A95B0, A(0), OI_SIZE) { oi_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A9610, A(0), OI_SIZE) { oi_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A9710, A(0), OI_SIZE) { oi_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A9720, A(0), OI_SIZE) { oi_initializeState_ClouseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A9780, A(0), OI_SIZE) { oi_executeState_ClouseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A9840, A(0), OI_SIZE) { oi_clearFlag(GM_PASS); }
GM_HLE_VOID(fn_2_1A9850, A(0), OI_SIZE) { oi_finalizeState_ClouseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A98A0, A(0), OI_SIZE) { oi_initializeState_OtehonCourseOutWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A98B0, A(0), OI_SIZE) { oi_executeState_OtehonCourseOutWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A98C0, A(0), OI_SIZE) { oi_finalizeState_OtehonCourseOutWait(GM_PASS); }
GM_HLE_VOID(fn_2_1A98D0, A(0), OI_SIZE) { oi_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_1A98E0, A(0), OI_SIZE) { oi_sw_finalizeState(GM_PASS); }
GM_HLE_INT (fn_2_1A98F0, A(0), OI_SIZE) { oi_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_1A9950, A(0), OI_SIZE) { oi_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_1A9960, A(0), OI_SIZE) { oi_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_1A9980, A(0), OI_SIZE) { oi_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1A99A0, A(0), OI_SIZE) { oi_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_1A99C0, A(0), OI_SIZE) { oi_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_1A99D0, A(0), OI_SIZE) { oi_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1A99E0, A(0), OI_SIZE) { oi_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1A99F0, A(0), OI_SIZE) { oi_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1A9A00, A(0), OI_SIZE) { oi_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1A9AA0, A(0), OI_SIZE) { oi_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1AA1C0, A(0), GS_SIZE) { gs_build(GM_PASS); }
GM_HLE_VOID(_Z17GameSetupDrawFuncv, A(0), GS_SIZE) { gs_GameSetupDrawFuncv(GM_PASS); }
GM_HLE_INT (fn_2_1AA2D0, A(0), GS_SIZE) { gs_resReady(GM_PASS); }
GM_HLE_INT (fn_2_1AA410, A(0), GS_SIZE) { gs_loadSound(GM_PASS); }
GM_HLE_INT (fn_2_1AA440, A(0), GS_SIZE) { gs_queueArcs(GM_PASS); }
GM_HLE_INT (fn_2_1AA490, A(0), GS_SIZE) { gs_arcsLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1AA4E0, A(0), GS_SIZE) { gs_createChildren(GM_PASS); }
GM_HLE_INT (fn_2_1AA660, A(0), GS_SIZE) { gs_childrenLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1AA710, A(0), GS_SIZE) { gs_createSelect(GM_PASS); }
GM_HLE_INT (fn_2_1AA7B0, A(0), GS_SIZE) { gs_createChildren2(GM_PASS); }
GM_HLE_INT (fn_2_1AA800, A(0), GS_SIZE) { gs_childrenReady(GM_PASS); }
GM_HLE_INT (fn_2_1AA830, A(0), GS_SIZE) { gs_soundLoaded(GM_PASS); }
GM_HLE_VOID(fn_2_1AA860, A(0), GS_SIZE) { gs_setDraw(GM_PASS); }
GM_HLE_VOID(fn_2_1AA880, A(0), GS_SIZE) { gs_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1AA9B0, A(0), GS_SIZE) { gs_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AA9F0, A(0), GS_SIZE) { gs_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AAA30, A(0), GS_SIZE) { gs_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AAA90, A(0), GS_SIZE) { gs_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AAB00, A(0), GS_SIZE) { gs_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AAB90, A(0), GS_SIZE) { gs_create(GM_PASS); }
GM_HLE_INT (fn_2_1AAC10, A(0), GS_SIZE) { gs_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1AAC50, A(0), GS_SIZE) { sa_selftest(GM_PASS); sa_test_scene(GM_PASS); gs_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1AACA0, A(0), GS_SIZE) { gs_sw_executeState(GM_PASS); }
GM_HLE_VOID(fn_2_1AACB0, A(0), GS_SIZE) { gs_placeModels(GM_PASS); }
GM_HLE_VOID(fn_2_1AAD60, A(0), GS_SIZE) { gs_resetGame(GM_PASS); }
GM_HLE_VOID(fn_2_1AAE20, A(0), GS_SIZE) { gs_setupPlayers(GM_PASS); }
GM_HLE_VOID(fn_2_1AAEE0, A(0), GS_SIZE) { gs_initializeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AAEF0, A(0), GS_SIZE) { gs_executeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AAF60, A(0), GS_SIZE) { gs_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_1AAF70, A(0), GS_SIZE) { gs_finalizeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AAF80, A(0), GS_SIZE) { gs_initializeState_FileSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1AB140, A(0), GS_SIZE) { gs_finalizeState_FileSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1AB170, A(0), GS_SIZE) { gs_initializeState_FadeOut(GM_PASS); }
GM_HLE_VOID(fn_2_1AB220, A(0), GS_SIZE) { gs_finalizeState_FadeOut(GM_PASS); }
GM_HLE_VOID(fn_2_1AB250, A(0), GS_SIZE) { gs_initializeState_FadeIn(GM_PASS); }
GM_HLE_VOID(fn_2_1AB320, A(0), GS_SIZE) { gs_finalizeState_FadeIn(GM_PASS); }
GM_HLE_VOID(fn_2_1AB330, A(0), GS_SIZE) { gs_initializeState_StartMember(GM_PASS); }
GM_HLE_VOID(fn_2_1AB360, A(0), GS_SIZE) { gs_executeState_StartMember(GM_PASS); }
GM_HLE_VOID(fn_2_1AB450, A(0), GS_SIZE) { gs_noop_18c00(GM_PASS); }
GM_HLE_VOID(fn_2_1AB460, A(0), GS_SIZE) { gs_finalizeState_StartMember(GM_PASS); }
GM_HLE_VOID(fn_2_1AB470, A(0), GS_SIZE) { gs_initializeState_ConnectionCheck(GM_PASS); }
GM_HLE_VOID(fn_2_1AB608, A(0), GS_SIZE) { gs_noop_18db8(GM_PASS); }
GM_HLE_VOID(fn_2_1AB610, A(0), GS_SIZE) { gs_finalizeState_ConnectionCheck(GM_PASS); }
GM_HLE_VOID(fn_2_1AB620, A(0), GS_SIZE) { gs_initializeState_EasyPairingWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AB6A0, A(0), GS_SIZE) { gs_executeState_EasyPairingWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AB6C8, A(0), GS_SIZE) { gs_noop_18e78(GM_PASS); }
GM_HLE_VOID(fn_2_1AB6D0, A(0), GS_SIZE) { gs_finalizeState_EasyPairingWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AB740, A(0), GS_SIZE) { gs_initializeState_LowBatteryCheck(GM_PASS); }
GM_HLE_VOID(fn_2_1AB750, A(0), GS_SIZE) { gs_executeState_LowBatteryCheck(GM_PASS); }
GM_HLE_VOID(fn_2_1AB7DC, A(0), GS_SIZE) { gs_noop_18f8c(GM_PASS); }
GM_HLE_VOID(fn_2_1AB7E0, A(0), GS_SIZE) { gs_finalizeState_LowBatteryCheck(GM_PASS); }
GM_HLE_VOID(fn_2_1AB850, A(0), GS_SIZE) { gs_initializeState_NandAccess(GM_PASS); }
GM_HLE_VOID(fn_2_1AB8B0, A(0), GS_SIZE) { gs_executeState_NandAccess(GM_PASS); }
GM_HLE_VOID(fn_2_1AB940, A(0), GS_SIZE) { gs_finalizeState_NandAccess(GM_PASS); }
GM_HLE_VOID(fn_2_1AB980, A(0), GS_SIZE) { gs_initializeState_VoiceEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AB990, A(0), GS_SIZE) { gs_executeState_VoiceEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AB9F0, A(0), GS_SIZE) { gs_finalizeState_VoiceEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1ABA70, A(0), GS_SIZE) { gs_initializeState_NextSceneWait(GM_PASS); }
GM_HLE_VOID(fn_2_1ABA80, A(0), GS_SIZE) { gs_executeState_NextSceneWait(GM_PASS); }
GM_HLE_VOID(fn_2_1ABA90, A(0), GS_SIZE) { gs_finalizeState_NextSceneWait(GM_PASS); }
GM_HLE_INT (fn_2_1ABAA0, A(0), GS_SIZE) { gs_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1ABAB0, A(0), GS_SIZE) { gs_clearDraw(GM_PASS); }
GM_HLE_INT (fn_2_1ABAD0, A(0), GS_SIZE) { gs_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1ABC40, A(0), GS_SIZE) { gs_loadLight(GM_PASS); }
GM_HLE_VOID(fn_2_1ABD00, A(0), GS_SIZE) { gs_loadLightAnim(GM_PASS); }
GM_HLE_VOID(_Z20GameSetup__LoadScenePv, A(0), GS_SIZE) { gs_GameSetup__LoadScenePv(GM_PASS); }
GM_HLE_VOID(fn_2_1ABE20, A(0), GS_SIZE) { gs_freeScene(GM_PASS); }
GM_HLE_VOID(fn_2_1ABE30, A(0), GS_SIZE) { gs_setupCamera(GM_PASS); }
GM_HLE_INT (fn_2_1AC000, A(0), GS_SIZE) { gs_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_1AC060, A(0), GS_SIZE) { gs_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_1AC070, A(0), GS_SIZE) { gs_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_1AC090, A(0), GS_SIZE) { gs_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1AC0B0, A(0), GS_SIZE) { gs_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_1AC0D0, A(0), GS_SIZE) { gs_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_1AC0E0, A(0), GS_SIZE) { gs_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_1AC0F0, A(0), GS_SIZE) { gs_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_1AC100, A(0), GS_SIZE) { gs_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1AC110, A(0), GS_SIZE) { gs_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1AC120, A(0), GS_SIZE) { gs_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1AC130, A(0), GS_SIZE) { gs_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(LoadBlmap, A(0), GS_SIZE) { gs_memberCreate(GM_PASS); }
GM_HLE_VOID(LoadBlight, A(0), GS_SIZE) { gs_memberCreate2(GM_PASS); }
GM_HLE_VOID(fn_2_1AC160, A(0), GS_SIZE) { gs_memberCreate3(GM_PASS); }
GM_HLE_VOID(fn_2_1AC200, A(0), GS_SIZE) { gs_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1ACB50, A(0), MP_SIZE) { mp_build(GM_PASS); }
GM_HLE_VOID(fn_2_1ACB80, A(0), MP_SIZE) { mp_drawScene(GM_PASS); }
GM_HLE_INT (fn_2_1ACC10, A(0), MP_SIZE) { mp_resReady(GM_PASS); }
GM_HLE_INT (fn_2_1ACC70, A(0), MP_SIZE) { mp_loadSound(GM_PASS); }
GM_HLE_INT (fn_2_1ACCA0, A(0), MP_SIZE) { mp_queueArcs(GM_PASS); }
GM_HLE_INT (fn_2_1ACCF0, A(0), MP_SIZE) { mp_arcsLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1ACD40, A(0), MP_SIZE) { mp_createChildren(GM_PASS); }
GM_HLE_INT (fn_2_1ACDE0, A(0), MP_SIZE) { mp_childrenLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1ACE10, A(0), MP_SIZE) { mp_createChildren2(GM_PASS); }
GM_HLE_INT (fn_2_1ACE60, A(0), MP_SIZE) { mp_childrenReady(GM_PASS); }
GM_HLE_INT (fn_2_1ACE90, A(0), MP_SIZE) { mp_soundLoaded(GM_PASS); }
GM_HLE_VOID(fn_2_1ACEC0, A(0), MP_SIZE) { mp_setDraw(GM_PASS); }
GM_HLE_VOID(fn_2_1ACEE0, A(0), MP_SIZE) { mp_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1AD010, A(0), MP_SIZE) { mp_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AD050, A(0), MP_SIZE) { mp_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AD090, A(0), MP_SIZE) { mp_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AD0F0, A(0), MP_SIZE) { mp_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AD160, A(0), MP_SIZE) { mp_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AD1F0, A(0), MP_SIZE) { mp_create(GM_PASS); }
GM_HLE_INT (fn_2_1AD260, A(0), MP_SIZE) { mp_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1AD2A0, A(0), MP_SIZE) { mp_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1AD2F0, A(0), MP_SIZE) { mp_sw_executeState(GM_PASS); }
GM_HLE_VOID(fn_2_1AD300, A(0), MP_SIZE) { mp_initializeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AD3D0, A(0), MP_SIZE) { mp_executeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AD440, A(0), MP_SIZE) { mp_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_1AD450, A(0), MP_SIZE) { mp_finalizeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AD460, A(0), MP_SIZE) { mp_initializeState_SelectCourse(GM_PASS); }
GM_HLE_VOID(fn_2_1AD470, A(0), MP_SIZE) { mp_executeState_SelectCourse(GM_PASS); }
GM_HLE_VOID(fn_2_1AD5A0, A(0), MP_SIZE) { mp_finalizeState_SelectCourse(GM_PASS); }
GM_HLE_VOID(fn_2_1AD5B0, A(0), MP_SIZE) { mp_initializeState_ReturnTitleFinalConfirm(GM_PASS); }
GM_HLE_VOID(fn_2_1AD600, A(0), MP_SIZE) { mp_executeState_ReturnTitleFinalConfirm(GM_PASS); }
GM_HLE_VOID(fn_2_1AD780, A(0), MP_SIZE) { mp_finalizeState_ReturnTitleFinalConfirm(GM_PASS); }
GM_HLE_VOID(fn_2_1AD790, A(0), MP_SIZE) { mp_initializeState_ReturnTitleHitAnimrEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AD7A0, A(0), MP_SIZE) { mp_executeState_ReturnTitleHitAnimrEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AD820, A(0), MP_SIZE) { mp_finalizeState_ReturnTitleHitAnimrEndWait(GM_PASS); }
GM_HLE_INT (fn_2_1AD830, A(0), MP_SIZE) { mp_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1AD840, A(0), MP_SIZE) { mp_clearDraw(GM_PASS); }
GM_HLE_INT (fn_2_1AD860, A(0), MP_SIZE) { mp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1AD8F0, A(0), MP_SIZE) { mp_loadLight(GM_PASS); }
GM_HLE_VOID(fn_2_1AD9B0, A(0), MP_SIZE) { mp_loadLightAnim(GM_PASS); }
GM_HLE_VOID(fn_2_1ADA70, A(0), MP_SIZE) { mp_makeScene(GM_PASS); }
GM_HLE_VOID(fn_2_1ADAD0, A(0), MP_SIZE) { mp_freeScene(GM_PASS); }
GM_HLE_VOID(fn_2_1ADAE0, A(0), MP_SIZE) { mp_setupCamera(GM_PASS); }
GM_HLE_INT (fn_2_1ADCB0, A(0), MP_SIZE) { mp_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_1ADD10, A(0), MP_SIZE) { mp_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_1ADD20, A(0), MP_SIZE) { mp_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_1ADD40, A(0), MP_SIZE) { mp_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1ADD60, A(0), MP_SIZE) { mp_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_1ADD80, A(0), MP_SIZE) { mp_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_1ADD90, A(0), MP_SIZE) { mp_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_1ADDA0, A(0), MP_SIZE) { mp_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_1ADDB0, A(0), MP_SIZE) { mp_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1ADDC0, A(0), MP_SIZE) { mp_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1ADDD0, A(0), MP_SIZE) { mp_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1ADDE0, A(0), MP_SIZE) { mp_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1ADE80, A(0), MP_SIZE) { mp_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1AE2B0, A(0), RS_SIZE) { rs_build(GM_PASS); }
GM_HLE_VOID(fn_2_1AE2E0, A(0), RS_SIZE) { rs_drawScene(GM_PASS); }
GM_HLE_INT (fn_2_1AE390, A(0), RS_SIZE) { rs_resReady(GM_PASS); }
GM_HLE_INT (fn_2_1AE410, A(0), RS_SIZE) { rs_loadSound(GM_PASS); }
GM_HLE_VOID(fn_2_1AE440, A(0), RS_SIZE) { rs_createChildren(GM_PASS); }
GM_HLE_INT (fn_2_1AE520, A(0), RS_SIZE) { rs_childrenLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1AE580, A(0), RS_SIZE) { rs_childrenReady(GM_PASS); }
GM_HLE_INT (fn_2_1AE5B0, A(0), RS_SIZE) { rs_soundLoaded(GM_PASS); }
GM_HLE_VOID(fn_2_1AE5E0, A(0), RS_SIZE) { rs_setDraw(GM_PASS); }
GM_HLE_VOID(fn_2_1AE600, A(0), RS_SIZE) { rs_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1AE740, A(0), RS_SIZE) { rs_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AE780, A(0), RS_SIZE) { rs_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AE7C0, A(0), RS_SIZE) { rs_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AE820, A(0), RS_SIZE) { rs_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AE890, A(0), RS_SIZE) { rs_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AE920, A(0), RS_SIZE) { rs_create(GM_PASS); }
GM_HLE_INT (fn_2_1AE980, A(0), RS_SIZE) { rs_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1AE9C0, A(0), RS_SIZE) { rs_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1AEA10, A(0), RS_SIZE) { rs_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_1AEA20, A(0), RS_SIZE) { rs_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1AEA30, A(0), RS_SIZE) { rs_clearDraw(GM_PASS); }
GM_HLE_INT (fn_2_1AEA50, A(0), RS_SIZE) { rs_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1AEB00, A(0), RS_SIZE) { rs_initializeState_ResultStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AEB10, A(0), RS_SIZE) { rs_executeState_ResultStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AEB40, A(0), RS_SIZE) { rs_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_1AEB50, A(0), RS_SIZE) { rs_finalizeState_ResultStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AEB60, A(0), RS_SIZE) { rs_initializeState_ResultEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AEB70, A(0), RS_SIZE) { rs_executeState_ResultEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AEB80, A(0), RS_SIZE) { rs_finalizeState_ResultEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AEB90, A(0), RS_SIZE) { rs_loadLight(GM_PASS); }
GM_HLE_VOID(fn_2_1AEC50, A(0), RS_SIZE) { rs_loadLightAnim(GM_PASS); }
GM_HLE_VOID(fn_2_1AED10, A(0), RS_SIZE) { rs_makeScene(GM_PASS); }
GM_HLE_VOID(fn_2_1AED70, A(0), RS_SIZE) { rs_freeScene(GM_PASS); }
GM_HLE_VOID(fn_2_1AED80, A(0), RS_SIZE) { rs_setupCamera(GM_PASS); }
GM_HLE_INT (fn_2_1AEF50, A(0), RS_SIZE) { rs_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_1AEFB0, A(0), RS_SIZE) { rs_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_1AEFC0, A(0), RS_SIZE) { rs_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_1AEFE0, A(0), RS_SIZE) { rs_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1AF000, A(0), RS_SIZE) { rs_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_1AF020, A(0), RS_SIZE) { rs_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_1AF030, A(0), RS_SIZE) { rs_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_1AF040, A(0), RS_SIZE) { rs_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_1AF050, A(0), RS_SIZE) { rs_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1AF060, A(0), RS_SIZE) { rs_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1AF070, A(0), RS_SIZE) { rs_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1AF080, A(0), RS_SIZE) { rs_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1AF120, A(0), RS_SIZE) { rs_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1AF3D0, A(0), W9_SIZE) { w9_build(GM_PASS); }
GM_HLE_VOID(fn_2_1AF400, A(0), W9_SIZE) { w9_drawScene(GM_PASS); }
GM_HLE_INT (fn_2_1AF4D0, A(0), W9_SIZE) { w9_stateIfBD08_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AF550, A(0), W9_SIZE) { w9_loadSound(GM_PASS); }
GM_HLE_INT (fn_2_1AF580, A(0), W9_SIZE) { w9_loadEffects(GM_PASS); }
GM_HLE_INT (fn_2_1AF610, A(0), W9_SIZE) { w9_queueArcs(GM_PASS); }
GM_HLE_INT (fn_2_1AF6B0, A(0), W9_SIZE) { w9_arcsLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1AF700, A(0), W9_SIZE) { w9_createChildren(GM_PASS); }
GM_HLE_INT (fn_2_1AF7E0, A(0), W9_SIZE) { w9_childrenLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1AF820, A(0), W9_SIZE) { w9_childrenReady(GM_PASS); }
GM_HLE_INT (fn_2_1AF850, A(0), W9_SIZE) { w9_soundLoaded(GM_PASS); }
GM_HLE_VOID(fn_2_1AF880, A(0), W9_SIZE) { w9_setDraw(GM_PASS); }
GM_HLE_VOID(fn_2_1AF8A0, A(0), W9_SIZE) { w9_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1AF9D0, A(0), W9_SIZE) { w9_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AFA10, A(0), W9_SIZE) { w9_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AFA50, A(0), W9_SIZE) { w9_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AFAB0, A(0), W9_SIZE) { w9_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AFB20, A(0), W9_SIZE) { w9_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AFBB0, A(0), W9_SIZE) { w9_create(GM_PASS); }
GM_HLE_INT (fn_2_1AFCF0, A(0), W9_SIZE) { w9_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1AFD30, A(0), W9_SIZE) { w9_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1AFD80, A(0), W9_SIZE) { w9_sw_executeState(GM_PASS); }
GM_HLE_VOID(fn_2_1AFD90, A(0), W9_SIZE) { w9_initializeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AFDD0, A(0), W9_SIZE) { w9_executeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AFE40, A(0), W9_SIZE) { w9_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_1AFE50, A(0), W9_SIZE) { w9_finalizeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AFE60, A(0), W9_SIZE) { w9_initializeState_World9OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AFE70, A(0), W9_SIZE) { w9_executeState_World9OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AFF10, A(0), W9_SIZE) { w9_finalizeState_World9OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1AFF30, A(0), W9_SIZE) { w9_initializeState_SaveWindowOpen(GM_PASS); }
GM_HLE_VOID(fn_2_1AFF50, A(0), W9_SIZE) { w9_executeState_SaveWindowOpen(GM_PASS); }
GM_HLE_VOID(fn_2_1AFF78, A(0), W9_SIZE) { w9_noop_1d728(GM_PASS); }
GM_HLE_VOID(fn_2_1AFF80, A(0), W9_SIZE) { w9_finalizeState_SaveWindowOpen(GM_PASS); }
GM_HLE_VOID(fn_2_1AFF90, A(0), W9_SIZE) { w9_initializeState_SaveButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1AFFA0, A(0), W9_SIZE) { w9_executeState_SaveButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1B00E0, A(0), W9_SIZE) { w9_finalizeState_SaveButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_1B00F0, A(0), W9_SIZE) { w9_initializeState_SaveWindowClose(GM_PASS); }
GM_HLE_VOID(fn_2_1B0100, A(0), W9_SIZE) { w9_executeState_SaveWindowClose(GM_PASS); }
GM_HLE_VOID(fn_2_1B014C, A(0), W9_SIZE) { w9_noop_1d8fc(GM_PASS); }
GM_HLE_VOID(fn_2_1B0150, A(0), W9_SIZE) { w9_finalizeState_SaveWindowClose(GM_PASS); }
GM_HLE_VOID(fn_2_1B0160, A(0), W9_SIZE) { w9_initializeState_NowSave(GM_PASS); }
GM_HLE_VOID(fn_2_1B01B0, A(0), W9_SIZE) { w9_executeState_NowSave(GM_PASS); }
GM_HLE_VOID(fn_2_1B0240, A(0), W9_SIZE) { w9_finalizeState_NowSave(GM_PASS); }
GM_HLE_VOID(fn_2_1B0250, A(0), W9_SIZE) { w9_initializeState_SaveEndWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_1B0290, A(0), W9_SIZE) { w9_executeState_SaveEndWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_1B0330, A(0), W9_SIZE) { w9_finalizeState_SaveEndWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_1B0340, A(0), W9_SIZE) { w9_initializeState_SaveEndAnimeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B0350, A(0), W9_SIZE) { w9_executeState_SaveEndAnimeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B0378, A(0), W9_SIZE) { w9_noop_1db28(GM_PASS); }
GM_HLE_VOID(fn_2_1B0380, A(0), W9_SIZE) { w9_finalizeState_SaveEndAnimeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B0390, A(0), W9_SIZE) { w9_initializeState_SaveError(GM_PASS); }
GM_HLE_VOID(fn_2_1B03C0, A(0), W9_SIZE) { w9_executeState_SaveError(GM_PASS); }
GM_HLE_VOID(fn_2_1B041C, A(0), W9_SIZE) { w9_noop_1dbcc(GM_PASS); }
GM_HLE_VOID(fn_2_1B0420, A(0), W9_SIZE) { w9_finalizeState_SaveError(GM_PASS); }
GM_HLE_VOID(fn_2_1B0430, A(0), W9_SIZE) { w9_initializeState_NextSceneWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B0440, A(0), W9_SIZE) { w9_executeState_NextSceneWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B0450, A(0), W9_SIZE) { w9_finalizeState_NextSceneWait(GM_PASS); }
GM_HLE_INT (fn_2_1B0460, A(0), W9_SIZE) { w9_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1B0470, A(0), W9_SIZE) { w9_clearDraw(GM_PASS); }
GM_HLE_INT (fn_2_1B0490, A(0), W9_SIZE) { w9_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1B05A0, A(0), W9_SIZE) { w9_loadLight(GM_PASS); }
GM_HLE_VOID(fn_2_1B0660, A(0), W9_SIZE) { w9_loadLightAnim(GM_PASS); }
GM_HLE_VOID(fn_2_1B0720, A(0), W9_SIZE) { w9_makeScene(GM_PASS); }
GM_HLE_VOID(fn_2_1B0780, A(0), W9_SIZE) { w9_freeScene(GM_PASS); }
GM_HLE_VOID(fn_2_1B0790, A(0), W9_SIZE) { w9_setupCamera(GM_PASS); }
GM_HLE_INT (fn_2_1B0960, A(0), W9_SIZE) { w9_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_1B09C0, A(0), W9_SIZE) { w9_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_1B09D0, A(0), W9_SIZE) { w9_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_1B09F0, A(0), W9_SIZE) { w9_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1B0A10, A(0), W9_SIZE) { w9_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_1B0A30, A(0), W9_SIZE) { w9_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_1B0A40, A(0), W9_SIZE) { w9_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_1B0A50, A(0), W9_SIZE) { w9_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_1B0A60, A(0), W9_SIZE) { w9_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1B0A70, A(0), W9_SIZE) { w9_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1B0A80, A(0), W9_SIZE) { w9_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1B0A90, A(0), W9_SIZE) { w9_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1B0B30, A(0), W9_SIZE) { w9_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1B13C0, A(0), AS_SIZE) { as_build(GM_PASS); }
GM_HLE_INT (fn_2_1B1410, A(0), AS_SIZE) { as_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_1B1470, A(0), CI_SIZE) { ci_build(GM_PASS); }
GM_HLE_VOID(fn_2_1B14A0, A(0), CI_SIZE) { ci_noop_1ec50(GM_PASS); }
GM_HLE_INT (fn_2_1B14B0, A(0), CI_SIZE) { ci_queueStage(GM_PASS); }
GM_HLE_INT (fn_2_1B1500, A(0), CI_SIZE) { ci_stageLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1B1550, A(0), CI_SIZE) { ci_soundReady(GM_PASS); }
GM_HLE_INT (fn_2_1B1590, A(0), CI_SIZE) { ci_childReady(GM_PASS); }
GM_HLE_VOID(fn_2_1B15C0, A(0), CI_SIZE) { ci_setDraw(GM_PASS); }
GM_HLE_INT (fn_2_1B15E0, A(0), CI_SIZE) { ci_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1B16E0, A(0), CI_SIZE) { ci_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B1720, A(0), CI_SIZE) { ci_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B1760, A(0), CI_SIZE) { ci_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B17C0, A(0), CI_SIZE) { ci_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B1830, A(0), CI_SIZE) { ci_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B18D0, A(0), CI_SIZE) { ci_create(GM_PASS); }
GM_HLE_INT (fn_2_1B19D0, A(0), CI_SIZE) { ci_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1B1A60, A(0), CI_SIZE) { ci_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1B1AD0, A(0), CI_SIZE) { ci_sw_executeState(GM_PASS); }
GM_HLE_VOID(fn_2_1B1AE0, A(0), CI_SIZE) { ci_clearDraw(GM_PASS); }
GM_HLE_INT (fn_2_1B1B00, A(0), CI_SIZE) { ci_freeStage(GM_PASS); }
GM_HLE_INT (fn_2_1B1CF0, A(0), CI_SIZE) { ci_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1B1D90, A(0), CI_SIZE) { ci_draw(GM_PASS); }
GM_HLE_INT (fn_2_1B1DC0, A(0), CI_SIZE) { ci_arcsLoaded(GM_PASS); }
GM_HLE_VOID(fn_2_1B1E00, A(0), CI_SIZE) { ci_initializeState_initStageProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B1E10, A(0), CI_SIZE) { ci_finalizeState_initStageProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B1E20, A(0), CI_SIZE) { ci_executeState_initStageProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B1E90, A(0), CI_SIZE) { ci_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_1B1EA0, A(0), CI_SIZE) { ci_initializeState_resWaitProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B1EB0, A(0), CI_SIZE) { ci_finalizeState_resWaitProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B1EC0, A(0), CI_SIZE) { ci_executeState_resWaitProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B1F10, A(0), CI_SIZE) { ci_initializeState_replayResWaitProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B1F20, A(0), CI_SIZE) { ci_finalizeState_replayResWaitProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B1F30, A(0), CI_SIZE) { ci_executeState_replayResWaitProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B21A0, A(0), CI_SIZE) { ci_initializeState_loadCourseProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B21B0, A(0), CI_SIZE) { ci_finalizeState_loadCourseProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B21C0, A(0), CI_SIZE) { ci_executeState_loadCourseProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B2270, A(0), CI_SIZE) { ci_initializeState_initSoundProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B2280, A(0), CI_SIZE) { ci_finalizeState_initSoundProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B2290, A(0), CI_SIZE) { ci_executeState_initSoundProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B2410, A(0), CI_SIZE) { ci_initializeState_initStageProc2(GM_PASS); }
GM_HLE_VOID(fn_2_1B2420, A(0), CI_SIZE) { ci_finalizeState_initStageProc2(GM_PASS); }
GM_HLE_VOID(fn_2_1B2430, A(0), CI_SIZE) { ci_executeState_initStageProc2(GM_PASS); }
GM_HLE_VOID(fn_2_1B2660, A(0), CI_SIZE) { ci_initializeState_resWaitProc2(GM_PASS); }
GM_HLE_VOID(fn_2_1B2670, A(0), CI_SIZE) { ci_finalizeState_resWaitProc2(GM_PASS); }
GM_HLE_VOID(fn_2_1B2680, A(0), CI_SIZE) { ci_executeState_resWaitProc2(GM_PASS); }
GM_HLE_VOID(fn_2_1B2850, A(0), CI_SIZE) { ci_initializeState_createReplayHeapProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B2870, A(0), CI_SIZE) { ci_finalizeState_createReplayHeapProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B2880, A(0), CI_SIZE) { ci_executeState_createReplayHeapProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B29F0, A(0), CI_SIZE) { ci_initializeState_effectResWaitProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B2C10, A(0), CI_SIZE) { ci_finalizeState_effectResWaitProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B2C20, A(0), CI_SIZE) { ci_executeState_effectResWaitProc(GM_PASS); }
GM_HLE_VOID(fn_2_1B2D90, A(0), CI_SIZE) { ci_initializeState_DispEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_1B2DA0, A(0), CI_SIZE) { ci_finalizeState_DispEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_1B2DB0, A(0), CI_SIZE) { ci_executeState_DispEndCheck(GM_PASS); }
GM_HLE_INT (fn_2_1B2E50, A(0), CI_SIZE) { ci_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_1B2EB0, A(0), CI_SIZE) { ci_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_1B2EC0, A(0), CI_SIZE) { ci_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_1B2EE0, A(0), CI_SIZE) { ci_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1B2F00, A(0), CI_SIZE) { ci_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_1B2F20, A(0), CI_SIZE) { ci_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_1B2F30, A(0), CI_SIZE) { ci_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_1B2F40, A(0), CI_SIZE) { ci_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_1B2F50, A(0), CI_SIZE) { ci_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1B2F60, A(0), CI_SIZE) { ci_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1B2F70, A(0), CI_SIZE) { ci_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1B2F80, A(0), CI_SIZE) { ci_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1B3020, A(0), CI_SIZE) { ci_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1B38C0, A(0), GO_SIZE) { go_build(GM_PASS); }
GM_HLE_VOID(fn_2_1B38F0, A(0), GO_SIZE) { go_drawScene(GM_PASS); }
GM_HLE_INT (fn_2_1B3930, A(0), GO_SIZE) { go_resReady(GM_PASS); }
GM_HLE_INT (fn_2_1B39C0, A(0), GO_SIZE) { go_loadSound(GM_PASS); }
GM_HLE_INT (fn_2_1B39F0, A(0), GO_SIZE) { go_createChildren(GM_PASS); }
GM_HLE_INT (fn_2_1B3A90, A(0), GO_SIZE) { go_childrenLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1B3B00, A(0), GO_SIZE) { go_soundLoaded(GM_PASS); }
GM_HLE_VOID(fn_2_1B3B30, A(0), GO_SIZE) { go_setDraw(GM_PASS); }
GM_HLE_VOID(fn_2_1B3B50, A(0), GO_SIZE) { go_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1B3C10, A(0), GO_SIZE) { go_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B3C50, A(0), GO_SIZE) { go_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B3C90, A(0), GO_SIZE) { go_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B3CF0, A(0), GO_SIZE) { go_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B3D60, A(0), GO_SIZE) { go_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B3DE0, A(0), GO_SIZE) { go_create(GM_PASS); }
GM_HLE_INT (fn_2_1B3E30, A(0), GO_SIZE) { go_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1B3E60, A(0), GO_SIZE) { go_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1B3E90, A(0), GO_SIZE) { go_sw_executeState(GM_PASS); }
GM_HLE_VOID(fn_2_1B3EA0, A(0), GO_SIZE) { go_clearDraw(GM_PASS); }
GM_HLE_INT (fn_2_1B3EC0, A(0), GO_SIZE) { go_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1B3F50, A(0), GO_SIZE) { go_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1B3F60, A(0), GO_SIZE) { go_initializeState_LoGoStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B3F70, A(0), GO_SIZE) { go_executeState_LoGoStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B3FB0, A(0), GO_SIZE) { go_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_1B3FC0, A(0), GO_SIZE) { go_finalizeState_LoGoStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B3FD0, A(0), GO_SIZE) { go_initializeState_DrawDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B3FE0, A(0), GO_SIZE) { go_executeState_DrawDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B4008, A(0), GO_SIZE) { go_noop_217b8(GM_PASS); }
GM_HLE_VOID(fn_2_1B4010, A(0), GO_SIZE) { go_finalizeState_DrawDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B4020, A(0), GO_SIZE) { go_initializeState_MultiCourseSelectSceneWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B4030, A(0), GO_SIZE) { go_executeState_MultiCourseSelectSceneWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B4040, A(0), GO_SIZE) { go_finalizeState_MultiCourseSelectSceneWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B4050, A(0), GO_SIZE) { go_initializeState_GameOverDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B4060, A(0), GO_SIZE) { go_executeState_GameOverDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B4088, A(0), GO_SIZE) { go_noop_21838(GM_PASS); }
GM_HLE_VOID(fn_2_1B4090, A(0), GO_SIZE) { go_finalizeState_GameOverDispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B40A0, A(0), GO_SIZE) { go_initializeState_ContinueEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B40C0, A(0), GO_SIZE) { go_executeState_ContinueEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B40E8, A(0), GO_SIZE) { go_noop_21898(GM_PASS); }
GM_HLE_VOID(fn_2_1B40F0, A(0), GO_SIZE) { go_finalizeState_ContinueEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B4100, A(0), GO_SIZE) { go_initializeState_SaveEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B4110, A(0), GO_SIZE) { go_executeState_SaveEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B4140, A(0), GO_SIZE) { go_finalizeState_SaveEndWait(GM_PASS); }
GM_HLE_INT (fn_2_1B4150, A(0), GO_SIZE) { go_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_1B41B0, A(0), GO_SIZE) { go_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_1B41C0, A(0), GO_SIZE) { go_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_1B41E0, A(0), GO_SIZE) { go_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1B4200, A(0), GO_SIZE) { go_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_1B4220, A(0), GO_SIZE) { go_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_1B4230, A(0), GO_SIZE) { go_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_1B4240, A(0), GO_SIZE) { go_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_1B4250, A(0), GO_SIZE) { go_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1B4260, A(0), GO_SIZE) { go_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1B4270, A(0), GO_SIZE) { go_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1B4280, A(0), GO_SIZE) { go_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1B4320, A(0), GO_SIZE) { go_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1B48C0, A(0), MV_SIZE) { mv_build(GM_PASS); }
GM_HLE_VOID(fn_2_1B48F0, A(0), MV_SIZE) { mv_drawScene(GM_PASS); }
GM_HLE_INT (fn_2_1B4970, A(0), MV_SIZE) { mv_queueArcs(GM_PASS); }
GM_HLE_INT (fn_2_1B4A90, A(0), MV_SIZE) { mv_arcsLoaded(GM_PASS); }
GM_HLE_INT (fn_2_1B4AD0, A(0), MV_SIZE) { mv_createChildren(GM_PASS); }
GM_HLE_INT (fn_2_1B4B50, A(0), MV_SIZE) { mv_childrenReady(GM_PASS); }
GM_HLE_INT (fn_2_1B4BB0, A(0), MV_SIZE) { mv_loadEffects(GM_PASS); }
GM_HLE_INT (fn_2_1B4C40, A(0), MV_SIZE) { mv_loadSound(GM_PASS); }
GM_HLE_INT (fn_2_1B4C70, A(0), MV_SIZE) { mv_soundLoaded(GM_PASS); }
GM_HLE_VOID(fn_2_1B4CA0, A(0), MV_SIZE) { mv_setDraw(GM_PASS); }
GM_HLE_VOID(fn_2_1B4CC0, A(0), MV_SIZE) { mv_ctor(GM_PASS); }
GM_HLE_VOID(fn_2_1B4DB0, A(0), MV_SIZE) { mv_clear(GM_PASS); }
GM_HLE_INT (fn_2_1B4DC0, A(0), MV_SIZE) { mv_soundHandleDtor(GM_PASS); }
GM_HLE_INT (fn_2_1B4E20, A(0), MV_SIZE) { mv_stateIfD3D0_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B4EA0, A(0), MV_SIZE) { mv_stateIfD3A0_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B4F20, A(0), MV_SIZE) { mv_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B4FA0, A(0), MV_SIZE) { mv_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B5060, A(0), MV_SIZE) { mv_create(GM_PASS); }
GM_HLE_INT (fn_2_1B5140, A(0), MV_SIZE) { mv_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1B5170, A(0), MV_SIZE) { mv_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1B5970, A(0), MV_SIZE) { mv_clearDraw(GM_PASS); }
GM_HLE_INT (fn_2_1B5990, A(0), MV_SIZE) { mv_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1B5AC0, A(0), MV_SIZE) { mv_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1B5AD0, A(0), MV_SIZE) { mv_makeScene(GM_PASS); }
GM_HLE_VOID(fn_2_1B5B30, A(0), MV_SIZE) { mv_freeScene(GM_PASS); }
GM_HLE_VOID(fn_2_1B5B40, A(0), MV_SIZE) { mv_loadLightAnim(GM_PASS); }
GM_HLE_VOID(fn_2_1B5C00, A(0), MV_SIZE) { mv_loadLight(GM_PASS); }
GM_HLE_INT (fn_2_1B5D10, A(0), MV_SIZE) { mv_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1B5DF0, A(0), MV_SIZE) { mv_sw_getNewStateID(GM_PASS); }
GM_HLE_INT (fn_2_1B5F10, A(0), MV_SIZE) { mv_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1B6050, A(0), MV_SIZE) { mv_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1B61D0, A(0), RC_SIZE) { rc_build(GM_PASS); }
GM_HLE_VOID(fn_2_1B6200, A(0), RC_SIZE) { rc_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1B6240, A(0), RC_SIZE) { rc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B62A0, A(0), RC_SIZE) { rc_create(GM_PASS); }
GM_HLE_INT (fn_2_1B6310, A(0), RC_SIZE) { rc_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1B6340, A(0), RC_SIZE) { rc_execute(GM_PASS); }
GM_HLE_INT (fn_2_1B6380, A(0), RC_SIZE) { rc_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1B63B0, A(0), RC_SIZE) { rc_draw(GM_PASS); }
GM_HLE_INT (fn_2_1B63C0, A(0), SL_SIZE) { sl_build(GM_PASS); }
GM_HLE_INT (fn_2_1B6410, A(0), SL_SIZE) { sl_dtor(GM_PASS); }
GM_HLE_INT(fn_2_1AAFE0, A(0), GS_SIZE) { gs_executeState_FileSelect(GM_PASS); }
GM_HLE_INT(fn_2_1AB1B0, A(0), GS_SIZE) { gs_executeState_FadeOut(GM_PASS); }
GM_HLE_INT(fn_2_1AB280, A(0), GS_SIZE) { gs_executeState_FadeIn(GM_PASS); }
GM_HLE_INT(fn_2_1AB570, A(0), GS_SIZE) { gs_executeState_ConnectionCheck(GM_PASS); }

/* ================================================================== directed test (RT_TEST_SCENE)
   RT_TEST_SCENE=<profile>[,<at>[,<param>]] (inert without the variable - scenes-a, HANDOFF_scenes-a.md):
   the stock inputs go from the title (GAME_SETUP) to the courses (CRSIN, STAGE) and never reach
   most of these scenes. With the variable, once, at the title scene's <at>th execute (600), the
   game is sent to scene <profile> (DoSceneChange(profile, param, 1) - dScene_c::setNextScene, as
   the scenes themselves do; rt_lyt.c logs it): MULTI_PLAY_COURSE_SELECT (11), RESULT (711),
   WORLD_9_DEMO (4), GAMEOVER (9), MOVIE (8) ... A test of the code, not a game. */
#define DO_SCENE_CHANGE     0x800E1E60u /* DoSceneChange(profile, param, force): dScene_c::setNextScene */
#define SA_TEST_AT          600
static void sa_test_scene(GM_CTX) {
    static int prof = -1, at = SA_TEST_AT, done;
    static uint32_t param, frames;
    if (prof < 0) {
        const char *e = getenv("RT_TEST_SCENE"), *c = e ? strchr(e, ',') : 0;
        prof = e && *e ? atoi(e) : 0;
        if (c && atoi(c + 1) > 0) at = atoi(c + 1);
        if (c && (c = strchr(c + 1, ','))) param = (uint32_t)strtoul(c + 1, 0, 0);
    }
    if (prof <= 0 || done || ++frames < (uint32_t)at) return;
    done = 1;
    rt_log("test", "RT_TEST_SCENE: to scene %d (param %08X)", prof, param);
    rt_gcall(ctx, base, DO_SCENE_CHANGE, 3, (uint32_t)prof, param, 1u);
}

/* ================================================================== self-test (RT_GM_SELFTEST=scenes)
   The functions that work on the object and the pointers in it alone - the empty ones, the states'
   initializes and finalizes that only set the scene's flags and counters, the state templates'
   disposes, the children-loaded checks, the draws that only test a flag - over a scratch object
   whose words are small numbers or pointers into the scratch (the low 128 KB, where a small number
   used as a pointer lands, compared and put back too); run once from the title scene's execute.
   Not here: what needs the scene's resources, the draw hook and the globals (the setDraw /
   clearDraw pairs, the save's and the game's flags), the state machines' calls. */
#define SA_SCRATCH          0x80380000u
#define SA_SCRATCH_LEN      0x2000
#define SA_S_PTR            (SA_SCRATCH + 0x1FF0)
#define SA_S_PANES          0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define SA_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define SA_LOWMEM_LEN       0x20000
static const gm_test_t sa_tests[] = {
    GM_TEST(fn_2_1A90F0, 0, ""), GM_TEST(fn_2_1A91B0, 0, ""), GM_TEST(fn_2_1A9260, 0, ""), GM_TEST(fn_2_1A9270, 0, ""),
    GM_TEST(fn_2_1A92E0, 0, ""), GM_TEST(fn_2_1A95A0, 0, ""), GM_TEST(fn_2_1A9710, 0, ""), GM_TEST(fn_2_1A98A0, 0, ""),
    GM_TEST(fn_2_1A98B0, 0, ""), GM_TEST(fn_2_1A98C0, 0, ""), GM_TEST(fn_2_1A9950, 0, "P"), GM_TEST(fn_2_1AA660, 0, ""),
    GM_TEST(fn_2_1AACB0, 0, ""), GM_TEST(fn_2_1AAEE0, 0, ""), GM_TEST(fn_2_1AAF70, 0, ""), GM_TEST(fn_2_1AB220, 0, ""),
    GM_TEST(fn_2_1AB450, 0, ""), GM_TEST(fn_2_1AB460, 0, ""), GM_TEST(fn_2_1AB608, 0, ""), GM_TEST(fn_2_1AB610, 0, ""),
    GM_TEST(fn_2_1AB620, 0, ""), GM_TEST(fn_2_1AB6C8, 0, ""), GM_TEST(fn_2_1AB6D0, 0, ""), GM_TEST(fn_2_1AB740, 0, ""),
    GM_TEST(fn_2_1AB7DC, 0, ""), GM_TEST(fn_2_1AB980, 0, ""), GM_TEST(fn_2_1ABA70, 0, ""), GM_TEST(fn_2_1ABA80, 0, ""),
    GM_TEST(fn_2_1ABA90, 0, ""), GM_TEST(fn_2_1ABAA0, 0, ""), GM_TEST(fn_2_1AC060, 0, "P"), GM_TEST(fn_2_1ACDE0, 0, ""),
    GM_TEST(fn_2_1AD450, 0, ""), GM_TEST(fn_2_1AD460, 0, ""), GM_TEST(fn_2_1AD5A0, 0, ""), GM_TEST(fn_2_1AD780, 0, ""),
    GM_TEST(fn_2_1AD790, 0, ""), GM_TEST(fn_2_1AD820, 0, ""), GM_TEST(fn_2_1AD830, 0, ""), GM_TEST(fn_2_1ADD10, 0, "P"),
    GM_TEST(fn_2_1AE520, 0, ""), GM_TEST(fn_2_1AEA20, 0, ""), GM_TEST(fn_2_1AEB00, 0, ""), GM_TEST(fn_2_1AEB50, 0, ""),
    GM_TEST(fn_2_1AEB60, 0, ""), GM_TEST(fn_2_1AEB70, 0, ""), GM_TEST(fn_2_1AEB80, 0, ""), GM_TEST(fn_2_1AEFB0, 0, "P"),
    GM_TEST(fn_2_1AF7E0, 0, ""), GM_TEST(fn_2_1AFE50, 0, ""), GM_TEST(fn_2_1AFE60, 0, ""), GM_TEST(fn_2_1AFF30, 0, ""),
    GM_TEST(fn_2_1AFF78, 0, ""), GM_TEST(fn_2_1AFF80, 0, ""), GM_TEST(fn_2_1AFF90, 0, ""), GM_TEST(fn_2_1B00E0, 0, ""),
    GM_TEST(fn_2_1B00F0, 0, ""), GM_TEST(fn_2_1B014C, 0, ""), GM_TEST(fn_2_1B0150, 0, ""), GM_TEST(fn_2_1B0240, 0, ""),
    GM_TEST(fn_2_1B0250, 0, ""), GM_TEST(fn_2_1B0330, 0, ""), GM_TEST(fn_2_1B0340, 0, ""), GM_TEST(fn_2_1B0378, 0, ""),
    GM_TEST(fn_2_1B0380, 0, ""), GM_TEST(fn_2_1B041C, 0, ""), GM_TEST(fn_2_1B0420, 0, ""), GM_TEST(fn_2_1B0440, 0, ""),
    GM_TEST(fn_2_1B0450, 0, ""), GM_TEST(fn_2_1B0460, 0, ""), GM_TEST(fn_2_1B09C0, 0, "P"), GM_TEST(fn_2_1B1E00, 0, ""),
    GM_TEST(fn_2_1B1E10, 0, ""), GM_TEST(fn_2_1B1EA0, 0, ""), GM_TEST(fn_2_1B1EB0, 0, ""), GM_TEST(fn_2_1B1F10, 0, ""),
    GM_TEST(fn_2_1B1F20, 0, ""), GM_TEST(fn_2_1B21A0, 0, ""), GM_TEST(fn_2_1B21B0, 0, ""), GM_TEST(fn_2_1B2270, 0, ""),
    GM_TEST(fn_2_1B2280, 0, ""), GM_TEST(fn_2_1B2410, 0, ""), GM_TEST(fn_2_1B2420, 0, ""), GM_TEST(fn_2_1B2660, 0, ""),
    GM_TEST(fn_2_1B2670, 0, ""), GM_TEST(fn_2_1B2850, 0, ""), GM_TEST(fn_2_1B2870, 0, ""), GM_TEST(fn_2_1B2C10, 0, ""),
    GM_TEST(fn_2_1B2D90, 0, ""), GM_TEST(fn_2_1B2DA0, 0, ""), GM_TEST(fn_2_1B2EB0, 0, "P"), GM_TEST(fn_2_1B3F50, 0, ""),
    GM_TEST(fn_2_1B3F60, 0, ""), GM_TEST(fn_2_1B3FC0, 0, ""), GM_TEST(fn_2_1B3FD0, 0, ""), GM_TEST(fn_2_1B4008, 0, ""),
    GM_TEST(fn_2_1B4010, 0, ""), GM_TEST(fn_2_1B4030, 0, ""), GM_TEST(fn_2_1B4040, 0, ""), GM_TEST(fn_2_1B4050, 0, ""),
    GM_TEST(fn_2_1B4088, 0, ""), GM_TEST(fn_2_1B4090, 0, ""), GM_TEST(fn_2_1B40A0, 0, ""), GM_TEST(fn_2_1B40E8, 0, ""),
    GM_TEST(fn_2_1B40F0, 0, ""), GM_TEST(fn_2_1B4100, 0, ""), GM_TEST(fn_2_1B4140, 0, ""), GM_TEST(fn_2_1B41B0, 0, "P"),
    GM_TEST(fn_2_1B4DB0, 0, ""), GM_TEST(fn_2_1B5AC0, 0, ""), GM_TEST(fn_2_1B63B0, 0, ""),
};
static void sa_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < SA_SCRATCH_LEN; a += 4)
        gm_set_u32(SA_SCRATCH + a, gm_rand() % 2 ? SA_SCRATCH + (gm_rand() % SA_S_PANES & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t sa_arg(char k) {
    if (k == 'P') return SA_S_PTR;
    return 0xDEADBEEFu;
}
static void sa_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("scenes")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { SA_SCRATCH, SA_SCRATCH_LEN, SA_LOWMEM, SA_LOWMEM_LEN };
    const gm_selftest_t t = { "scenes", sa_tests, (int)(sizeof sa_tests / sizeof *sa_tests), 300, r, 2, sa_randomize, sa_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
