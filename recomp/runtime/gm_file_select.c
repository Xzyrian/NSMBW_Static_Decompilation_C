/* gm_file_select.c - layout classes in d_basesNP, one unit each (linked 0x8077CB20-0x8078984F):
 * dDateFile_c (DATE_FILE: a save file's card), dDemoMessage_c (DEMO_MESSAGE), dDrawGame_c
 * (DRAW_GAME), dEasyPairing_c (EASY_PAIRING: the remote pairing screen), dEventOpeningTitle_c
 * (EVENT_OPENING_TITLE), dFileSelect_c (FILE_SELECT) and dGameOver_c (GAME_OVER): the game's own
 * code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_menu-file.md). Functions that were
 * in gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * Each class is a dBase_c with an m2d::EmbedLayout_c and a state machine (their states from the
 * StateID names the static inits register; the class names are those names). Not here: the
 * StateID template copies (gm_state_ids.c). No upstream source: named by the profiles, the
 * vtables, the StateID names and by use (a name whose comment starts "probably" is a reading of
 * its calls and fields, not of every branch).
 *
 * No input copies or deletes a file or reaches the pairing screen's key wait or a game over:
 * RT_TEST_FILESEL=<frames> (at the end, inert without it) walks the file select's and the pairing
 * screen's states; RT_TEST_LIVES=<n> (gm_py_mng.c) makes a death a game over.
 * RT_GM_SELFTEST=filesel tests the functions that need no layout.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define DF_SIZE             3668        /* dDateFile_c */
#define DM_SIZE             612         /* dDemoMessage_c */
#define DG_SIZE             596         /* dDrawGame_c */
#define EP_SIZE             684         /* dEasyPairing_c */
#define EO_SIZE             632         /* dEventOpeningTitle_c */
#define FS_SIZE             736         /* dFileSelect_c */
#define GO_SIZE             892         /* dGameOver_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define DG_LAYOUT           112         /* m2d::EmbedLayout_c (dDrawGame_c's) */
#define EO_LAYOUT           112         /* m2d::EmbedLayout_c (dEventOpeningTitle_c's) */
#define EP_LAYOUT           112         /* m2d::EmbedLayout_c (dEasyPairing_c's) */
#define GO_LAYOUT           112         /* m2d::EmbedLayout_c (dGameOver_c's) */
#define DF_LAYOUT           116         /* m2d::EmbedLayout_c (dDateFile_c's) */
#define DM_STATE            116         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define FS_LAYOUT           116         /* m2d::EmbedLayout_c (dFileSelect_c's) */
#define DM_STATE_MGR        140         /* its dStateMgr_c */
#define DM_LAYOUT           176         /* m2d::EmbedLayout_c (dDemoMessage_c's) */
#define DG_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define EO_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define EP_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define FS_STATE            524         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define DG_STATE_MGR        544         /* its dStateMgr_c */
#define EO_STATE_MGR        544         /* its dStateMgr_c */
#define EP_STATE_MGR        544         /* its dStateMgr_c */
#define FS_STATE_MGR        548         /* its dStateMgr_c */
#define GO_STATE            816         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define GO_STATE_MGR        840         /* its dStateMgr_c */
#define DF_STATE            3484        /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define DF_STATE_MGR        3508        /* its dStateMgr_c */
/* the constants (r2), addresses and fields the bodies use */
#define FS_SID_BUTTONHITANIMEENDWAIT 0x80992098u /* dFileSelect_c StateID_ButtonHitAnimeEndWait (sFStateID_c, its static init) */
#define FS_SID_FROMCOPYORDELETEBEFOREBUTTONRE 0x80992158u /* dFileSelect_c StateID_FromCopyOrDeleteBeforeButtonReturn (sFStateID_c, its static init) */
#define FS_SID_FROMCOPYORDELETEBUTTONRETURN 0x80992298u /* dFileSelect_c StateID_FromCopyOrDeleteButtonReturn (sFStateID_c, its static init) */
#define FS_SID_FROMCOPYDECISIONINFOWINDOWEXIT 0x80992318u /* dFileSelect_c StateID_FromCopyDecisionInfoWindowExit (sFStateID_c, its static init) */
#define FS_SID_TOCOPYBUTTONRETURN 0x80992418u /* dFileSelect_c StateID_ToCopyButtonReturn (sFStateID_c, its static init) */
#define FS_SID_COPYDECISIONWINDOWEXIT 0x809924D8u /* dFileSelect_c StateID_CopyDecisionWindowExit (sFStateID_c, its static init) */
#define FS_SID_CONFIRMATIONBUTTONHITANIMEENDW 0x80992698u /* dFileSelect_c StateID_ConfirmationButtonHitAnimeEndWait (sFStateID_c, its static init) */
#define FS_SID_DELETEDECISIONINFOWINDOWEXIT 0x809928D8u /* dFileSelect_c StateID_DeleteDecisionInfoWindowExit (sFStateID_c, its static init) */
#define ACTIVE_WIIMOTE_ID   0x8042A464u /* ActiveWiimoteID */
#define DF_BSS_1870         0x80991870u /* (dDateFile_c's bss, by use) */
#define DF_DATA_2064        0x80942064u /* (dDateFile_c's data, by use) */
#define DF_DATA_23D8        0x809423D8u /* (dDateFile_c's data, by use) */
#define DF_PROFILE          0x80941D28u /* the profile DATE_FILE (its build first) and the unit's data after it */
#define DF_RO_408C          0x8093408Cu /* (dDateFile_c's rodata, by use) */
#define DF_SID_ACTIONWAIT   0x809918C0u /* dDateFile_c StateID_ActionWait (sFStateID_c, its static init) */
#define DF_SID_INITIALSETUP 0x80991880u /* dDateFile_c StateID_InitialSetup (sFStateID_c, its static init) */
#define DF_SID_INTERRUPTSAVEMARKEXIT 0x80991980u /* dDateFile_c StateID_InterruptSaveMarkExit (sFStateID_c, its static init) */
#define DF_SID_ONANIMEENDWAIT 0x80991900u /* dDateFile_c StateID_OnAnimeEndWait (sFStateID_c, its static init) */
#define DF_STATE_FCT_VT     0x80942118u /* sFStateFct_c<dDateFile_c>'s vtable */
#define DF_STATE_MGR_VT     0x809420E8u /* dStateMgr_c<dDateFile_c>'s vtable */
#define DF_STATE_VT         0x80942130u /* sFState_c<dDateFile_c>'s vtable */
#define DF_VTABLE           0x80942068u /* dDateFile_c's vtable */
#define DF_VTABLE2          0x809420B8u /* dDateFile_c's second vtable (its dStateMgr_c forwarders) */
#define DG_BSS_1B48         0x80991B48u /* (dDrawGame_c's bss, by use) */
#define DG_DATA_2B14        0x80942B14u /* (dDrawGame_c's data, by use) */
#define DG_PROFILE          0x809427C0u /* the profile DRAW_GAME (its build first) and the unit's data after it */
#define DG_RO_40F0          0x809340F0u /* (dDrawGame_c's rodata, by use) */
#define DG_RO_4100          0x80934100u /* (dDrawGame_c's rodata, by use) */
#define DG_SID_DISPENDWAIT  0x80991BD8u /* dDrawGame_c StateID_DispEndWait (sFStateID_c, its static init) */
#define DG_SID_EXITANIMEENDWAIT 0x80991C18u /* dDrawGame_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define DG_SID_FADEINENDWAIT 0x80991B58u /* dDrawGame_c StateID_FadeInEndWait (sFStateID_c, its static init) */
#define DG_SID_ONSTAGEANIMEENDWAIT 0x80991B98u /* dDrawGame_c StateID_OnStageAnimeEndWait (sFStateID_c, its static init) */
#define DG_STATE_FCT_VT     0x80942938u /* sFStateFct_c<dDrawGame_c>'s vtable */
#define DG_STATE_MGR_VT     0x80942908u /* dStateMgr_c<dDrawGame_c>'s vtable */
#define DG_STATE_VT         0x80942950u /* sFState_c<dDrawGame_c>'s vtable */
#define DG_VTABLE           0x80942888u /* dDrawGame_c's vtable */
#define DG_VTABLE2          0x809428D8u /* dDrawGame_c's second vtable (its dStateMgr_c forwarders) */
#define DINFO_C_MGAMEFLAG   0x80429F80u /* dInfo_c::mGameFlag */
#define DM_BSS_1A30         0x80991A30u /* (dDemoMessage_c's bss, by use) */
#define DM_DATA_2788        0x80942788u /* (dDemoMessage_c's data, by use) */
#define DM_PROFILE          0x80942410u /* the profile DEMO_MESSAGE (its build first) and the unit's data after it */
#define DM_RO_40B0          0x809340B0u /* (dDemoMessage_c's rodata, by use) */
#define DM_RO_40C4          0x809340C4u /* (dDemoMessage_c's rodata, by use) */
#define DM_SID_EXITANIMEENDWAIT 0x80991B10u /* dDemoMessage_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define DM_SID_EXITWAIT     0x80991AD0u /* dDemoMessage_c StateID_ExitWait (sFStateID_c, its static init) */
#define DM_SID_STARTANIMEENDWAIT 0x80991A90u /* dDemoMessage_c StateID_StartAnimeEndWait (sFStateID_c, its static init) */
#define DM_SID_STARTWAIT    0x80991A50u /* dDemoMessage_c StateID_StartWait (sFStateID_c, its static init) */
#define DM_STATE_FCT_VT     0x809425A8u /* sFStateFct_c<dDemoMessage_c>'s vtable */
#define DM_STATE_MGR_VT     0x80942578u /* dStateMgr_c<dDemoMessage_c>'s vtable */
#define DM_STATE_VT         0x809425C0u /* sFState_c<dDemoMessage_c>'s vtable */
#define DM_VTABLE           0x809424F8u /* dDemoMessage_c's vtable */
#define DM_VTABLE2          0x80942548u /* dDemoMessage_c's second vtable (its dStateMgr_c forwarders) */
#define DSCSTAGE_C_M_GAMEMODE 0x8042A204u /* dScStage_c::m_gameMode */
#define EO_BSS_1E08         0x80991E08u /* (dEventOpeningTitle_c's bss, by use) */
#define EO_DATA_35E8        0x809435E8u /* (dEventOpeningTitle_c's data, by use) */
#define EO_PROFILE          0x80943170u /* the profile EVENT_OPENING_TITLE (its build first) and the unit's data after it */
#define EO_RO_4170          0x80934170u /* (dEventOpeningTitle_c's rodata, by use) */
#define EO_SID_OPENANIMEENDWAIT 0x80991E58u /* dEventOpeningTitle_c StateID_OpenAnimeEndWait (sFStateID_c, its static init) */
#define EO_SID_PRESSBUTTONDISPWAIT 0x80991E98u /* dEventOpeningTitle_c StateID_PressButtonDispWait (sFStateID_c, its static init) */
#define EO_SID_PRESSBUTTONEXITANIMEENDWAIT 0x80991F18u /* dEventOpeningTitle_c StateID_PressButtonExitAnimeEndWait (sFStateID_c, its static init) */
#define EO_SID_PRESSBUTTONEXITWAIT 0x80991ED8u /* dEventOpeningTitle_c StateID_PressButtonExitWait (sFStateID_c, its static init) */
#define EO_SID_WIPEOUTENDWAIT 0x80991E18u /* dEventOpeningTitle_c StateID_WipeOutEndWait (sFStateID_c, its static init) */
#define EO_STATE_FCT_VT     0x80943380u /* sFStateFct_c<dEventOpeningTitle_c>'s vtable */
#define EO_STATE_MGR_VT     0x80943350u /* dStateMgr_c<dEventOpeningTitle_c>'s vtable */
#define EO_STATE_VT         0x80943398u /* sFState_c<dEventOpeningTitle_c>'s vtable */
#define EO_VTABLE           0x809432D0u /* dEventOpeningTitle_c's vtable */
#define EO_VTABLE2          0x80943320u /* dEventOpeningTitle_c's second vtable (its dStateMgr_c forwarders) */
#define EP_BSS_1C48         0x80991C48u /* (dEasyPairing_c's bss, by use) */
#define EP_DATA_3138        0x80943138u /* (dEasyPairing_c's data, by use) */
#define EP_PROFILE          0x80942B48u /* the profile EASY_PAIRING (its build first) and the unit's data after it */
#define EP_RO_4108          0x80934108u /* (dEasyPairing_c's rodata, by use) */
#define EP_RO_4130          0x80934130u /* (dEasyPairing_c's rodata, by use) */
#define EP_RO_4148          0x80934148u /* (dEasyPairing_c's rodata, by use) */
#define EP_RO_4160          0x80934160u /* (dEasyPairing_c's rodata, by use) */
#define EP_SID_DISPWAIT     0x80991C58u /* dEasyPairing_c StateID_DispWait (sFStateID_c, its static init) */
#define EP_SID_EXITANIMEENDWAIT 0x80991DD8u /* dEasyPairing_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define EP_SID_KEYWAIT      0x80991D18u /* dEasyPairing_c StateID_keyWait (sFStateID_c, its static init) */
#define EP_SID_OPENANIMEENDWAIT 0x80991C98u /* dEasyPairing_c StateID_OpenAnimeEndWait (sFStateID_c, its static init) */
#define EP_SID_STARTWAIT    0x80991CD8u /* dEasyPairing_c StateID_StartWait (sFStateID_c, its static init) */
#define EP_SID_STOPENDWAIT  0x80991D98u /* dEasyPairing_c StateID_StopEndWait (sFStateID_c, its static init) */
#define EP_SID_STOPSTARTWAIT 0x80991D58u /* dEasyPairing_c StateID_StopStartWait (sFStateID_c, its static init) */
#define EP_STATE_FCT_VT     0x80942E80u /* sFStateFct_c<dEasyPairing_c>'s vtable */
#define EP_STATE_MGR_VT     0x80942E50u /* dStateMgr_c<dEasyPairing_c>'s vtable */
#define EP_STATE_VT         0x80942E98u /* sFState_c<dEasyPairing_c>'s vtable */
#define EP_VTABLE           0x80942DD0u /* dEasyPairing_c's vtable */
#define EP_VTABLE2          0x80942E20u /* dEasyPairing_c's second vtable (its dStateMgr_c forwarders) */
#define FADER_P             0x8042A440u /* mFader_c::mFader */
#define FN_GO_DESTROYFORCELIST 0x80789740u /* go_destroyForceList (a function pointer) */
#define FORCE_LIST_DTOR     0x80776060u /* dWmLib::ForceInCourseList_t::~ForceInCourseList_t, the COLLECTION_COIN unit's copy (gm_coin_course.c) */
#define FS_BSS_1F48         0x80991F48u /* (dFileSelect_c's bss, by use) */
#define FS_DATA_3E60        0x80943E60u /* (dFileSelect_c's data, by use) */
#define FS_DATA_3E90        0x80943E90u /* (dFileSelect_c's data, by use) */
#define FS_DATA_3EA8        0x80943EA8u /* (dFileSelect_c's data, by use) */
#define FS_DATA_4E10        0x80944E10u /* (dFileSelect_c's data, by use) */
#define FS_PROFILE          0x80943620u /* the profile FILE_SELECT (its build first) and the unit's data after it */
#define FS_RO_4194          0x80934194u /* (dFileSelect_c's rodata, by use) */
#define FS_RO_4248          0x80934248u /* (dFileSelect_c's rodata, by use) */
#define FS_RO_4278          0x80934278u /* (dFileSelect_c's rodata, by use) */
#define FS_RO_429C          0x8093429Cu /* (dFileSelect_c's rodata, by use) */
#define FS_RO_42A8          0x809342A8u /* (dFileSelect_c's rodata, by use) */
#define FS_RO_42B8          0x809342B8u /* (dFileSelect_c's rodata, by use) */
#define FS_RO_42C4          0x809342C4u /* (dFileSelect_c's rodata, by use) */
#define FS_SID_BUTTONSELECTANIMEENDWAIT 0x80992018u /* dFileSelect_c StateID_ButtonSelectAnimeEndWait (sFStateID_c, its static init) */
#define FS_SID_CONFIRMATIONBUTTONANIMEENDWAIT 0x80992618u /* dFileSelect_c StateID_ConfirmationButtonAnimeEndWait (sFStateID_c, its static init) */
#define FS_SID_CONFIRMATIONBUTTONEXIT 0x809926D8u /* dFileSelect_c StateID_ConfirmationButtonExit (sFStateID_c, its static init) */
#define FS_SID_CONFIRMATIONBUTTONSELECT 0x80992658u /* dFileSelect_c StateID_ConfirmationButtonSelect (sFStateID_c, its static init) */
#define FS_SID_CONFIRMATIONWINDOWEXIT 0x80992718u /* dFileSelect_c StateID_ConfirmationWindowExit (sFStateID_c, its static init) */
#define FS_SID_CONFIRMATIONWINDOWOSSTAGE 0x809925D8u /* dFileSelect_c StateID_ConfirmationWindowOsStage (sFStateID_c, its static init) */
#define FS_SID_COPYARROWCONFIRMATIONBUTTONONS 0x80992598u /* dFileSelect_c StateID_CopyArrowConfirmationButtonOnStage (sFStateID_c, its static init) */
#define FS_SID_COPYBUTTONMOVEENDWAIT 0x80992558u /* dFileSelect_c StateID_CopyButtonMoveEndWait (sFStateID_c, its static init) */
#define FS_SID_COPYCONFIRMATIONBUTTONRETURN 0x80992758u /* dFileSelect_c StateID_CopyConfirmationButtonReturn (sFStateID_c, its static init) */
#define FS_SID_COPYCONFIRMATIONOFFBUTTONRETUR 0x80992798u /* dFileSelect_c StateID_CopyConfirmationOffButtonReturn (sFStateID_c, its static init) */
#define FS_SID_COPYNOSELECTBUTTONOFF 0x80992518u /* dFileSelect_c StateID_CopyNoSelectButtonOff (sFStateID_c, its static init) */
#define FS_SID_COPYORDELETEENDDISPWAIT 0x80992858u /* dFileSelect_c StateID_CopyOrDeleteEndDispWait (sFStateID_c, its static init) */
#define FS_SID_COPYORDELETEENDMESSAGEWINDOWEX 0x80992898u /* dFileSelect_c StateID_CopyOrDeleteEndMessageWindowExitAnimeEndWait (sFStateID_c, its static init) */
#define FS_SID_DELETECONFIRMATIONBUTTONONSTAG 0x80992998u /* dFileSelect_c StateID_DeleteConfirmationButtonOnStage (sFStateID_c, its static init) */
#define FS_SID_DELETEFILECENTERMOVE 0x80992958u /* dFileSelect_c StateID_DeleteFileCenterMove (sFStateID_c, its static init) */
#define FS_SID_DELETEFILECENTERTOBACK 0x809929D8u /* dFileSelect_c StateID_DeleteFileCenterToBack (sFStateID_c, its static init) */
#define FS_SID_DELETEOTHERDISPOFF 0x80992918u /* dFileSelect_c StateID_DeleteOtherDispOff (sFStateID_c, its static init) */
#define FS_SID_DELETEOTHERDISPON 0x80992A18u /* dFileSelect_c StateID_DeleteOtherDispOn (sFStateID_c, its static init) */
#define FS_SID_FROMCOPYINFOWINDOWONSTAGE 0x80992498u /* dFileSelect_c StateID_FromCopyInfoWindowOnStage (sFStateID_c, its static init) */
#define FS_SID_FROMCOPYORDELETEBUTTONSELECTAN 0x80992218u /* dFileSelect_c StateID_FromCopyOrDeleteButtonSelectAnimeEndWait (sFStateID_c, its static init) */
#define FS_SID_FROMCOPYORDELETEFILESELECT 0x80992258u /* dFileSelect_c StateID_FromCopyOrDeleteFileSelect (sFStateID_c, its static init) */
#define FS_SID_GAMESTARTWAIT 0x80992118u /* dFileSelect_c StateID_GameStartWait (sFStateID_c, its static init) */
#define FS_SID_INFOWINDOWEXITANIMEENDWAIT 0x809922D8u /* dFileSelect_c StateID_InfoWindowExitAnimeEndWait (sFStateID_c, its static init) */
#define FS_SID_INFOWINDOWONSTAGEANIMEENDWAIT 0x809921D8u /* dFileSelect_c StateID_InfoWindowOnStageAnimeEndWait (sFStateID_c, its static init) */
#define FS_SID_MULTIBUTTNONSTAGEANIMEENDWAIT 0x80991FD8u /* dFileSelect_c StateID_MultiButtnOnStageAnimeEndWait (sFStateID_c, its static init) */
#define FS_SID_MULTIBUTTONEXITANIMEENDWAIT 0x80992198u /* dFileSelect_c StateID_MultiButtonExitAnimeEndWait (sFStateID_c, its static init) */
#define FS_SID_NOWCOPYORDELETEDISPEXITANIMEEN 0x80992818u /* dFileSelect_c StateID_NowCopyOrDeleteDispExitAnimeEndWait (sFStateID_c, its static init) */
#define FS_SID_NOWCOPYORDELETEDISPWAIT 0x809927D8u /* dFileSelect_c StateID_NowCopyOrDeleteDispWait (sFStateID_c, its static init) */
#define FS_SID_OPENWAIT     0x80991F98u /* dFileSelect_c StateID_OpenWait (sFStateID_c, its static init) */
#define FS_SID_SELECTWAIT   0x80992058u /* dFileSelect_c StateID_SelectWait (sFStateID_c, its static init) */
#define FS_SID_STARTWAIT    0x80991F58u /* dFileSelect_c StateID_StartWait (sFStateID_c, its static init) */
#define FS_SID_TOCOPYBUTTONSELECTANIMEENDWAIT 0x80992398u /* dFileSelect_c StateID_ToCopyButtonSelectAnimeEndWait (sFStateID_c, its static init) */
#define FS_SID_TOCOPYCANCELWINDOWEXIT 0x80992458u /* dFileSelect_c StateID_ToCopyCancelWindowExit (sFStateID_c, its static init) */
#define FS_SID_TOCOPYFILESELECT 0x809923D8u /* dFileSelect_c StateID_ToCopyFileSelect (sFStateID_c, its static init) */
#define FS_SID_TOCOPYINFOWINDOWONSTAGE 0x80992358u /* dFileSelect_c StateID_ToCopyInfoWindowOnStage (sFStateID_c, its static init) */
#define FS_VTABLE           0x80943DE0u /* dFileSelect_c's vtable */
#define FS_VTABLE2          0x80943E30u /* dFileSelect_c's second vtable (its dStateMgr_c forwarders) */
#define F_0                 0x80934088u /* 0f */
#define F_0_01              0x809340ACu /* 0.01f */
#define F_0_01_42D4         0x809342D4u /* 0.01f */
#define F_0_4158            0x80934158u /* 0f */
#define F_0_4190            0x80934190u /* 0f */
#define F_0_42E8            0x809342E8u /* 0f */
#define F_1                 0x809340A8u /* 1f */
#define F_1_42D0            0x809342D0u /* 1f */
#define GAMEKEY_P           0x80429F50u /* dGameKey_c::m_instance */
#define GO_BSS_2A48         0x80992A48u /* (dGameOver_c's bss, by use) */
#define GO_DATA_4E48        0x80944E48u /* (dGameOver_c's data, by use) */
#define GO_DATA_4E58        0x80944E58u /* (dGameOver_c's data, by use) */
#define GO_DATA_5154        0x80945154u /* (dGameOver_c's data, by use) */
#define GO_DATA_53F4        0x809453F4u /* (dGameOver_c's data, by use) */
#define GO_RO_42D8          0x809342D8u /* (dGameOver_c's rodata, by use) */
#define GO_RO_42DC          0x809342DCu /* (dGameOver_c's rodata, by use) */
#define GO_SID_DISPENDWAIT  0x80992AE8u /* dGameOver_c StateID_DispEndWait (sFStateID_c, its static init) */
#define GO_SID_EXITANIMEENDWAIT 0x80992B28u /* dGameOver_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define GO_SID_FADEINENDWAIT 0x80992A68u /* dGameOver_c StateID_FadeInEndWait (sFStateID_c, its static init) */
#define GO_SID_ONSTAGEANIMEENDWAIT 0x80992AA8u /* dGameOver_c StateID_OnStageAnimeEndWait (sFStateID_c, its static init) */
#define GO_STATE_FCT_VT     0x80945218u /* sFStateFct_c<dGameOver_c>'s vtable */
#define GO_STATE_MGR_VT     0x809451E8u /* dStateMgr_c<dGameOver_c>'s vtable */
#define GO_STATE_VT         0x80945230u /* sFState_c<dGameOver_c>'s vtable */
#define GO_VTABLE           0x80945168u /* dGameOver_c's vtable */
#define GO_VTABLE2          0x809451B8u /* dGameOver_c's second vtable (its dStateMgr_c forwarders) */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define OBJ_INIT_12         0x8042CF6Cu /* (the static init's constant, as gm_py_demo.c names it) */
#define OBJ_INIT_G          0x8042CF84u /* (the static init's constant, as gm_py_demo.c names it) */
#define PY_COIN             0x80354EA0u /* daPyMng_c::mCoin[4] */
#define PY_CREATE_ITEM      0x80354E80u /* daPyMng_c::mCreateItem[4] */
#define PY_PLAYER_MODE      0x80354E70u /* daPyMng_c::mPlayerMode[4] */
#define PY_PLAYER_TYPE      0x80354E60u /* daPyMng_c::mPlayerType[4] */
#define PY_REST             0x80354E90u /* daPyMng_c::mRest[4] */
#define PY_SCORE            0x80429CC0u /* (the score, as gm_py_mng.c names it) */
#define SAVE_MNG_P          0x8042A040u /* dSaveMng_c::m_instance */
#define SCENE_HALF          0x80428730u /* u16 beside dScene_c::m_nowScene (by use) */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */
#define WARNINGMANAGER_P    0x8042A2D8u /* dWarningManager_c::m_instance */

/* 0x8077CB20: the profile's build (DATE_FILE): new dDateFile_c */
static void df_build(GM_CTX) {
    I2_FN(0x8077CB20u);
    R(3) = 3668;
    BL(0x8077CB34u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8077CB40u, hle_fn_2_F3A0);
    }
}

/* 0x8077CB50: dDateFile_c::dDateFile_c (by use: the build's constructor, the vtable 0x80942068) */
static void df_ctor(GM_CTX) {
    I2_FN(0x8077CB50u);
    NV_R(29, R(3));
    BL(0x8077CB70u, hle___ct__7dBase_cFv);
    R(3) = R(29) + DF_LAYOUT;
    R(4) = DF_VTABLE;
    gm_set_u32(R(29) + FB_VTABLE, R(4));
    BL(0x8077CB84u, hle___ct__Q23m2d13EmbedLayout_cFv);
    NV_R(30, 0x80780000u);
    NV_R(31, 0x80780000u);
    R(3) = R(29) + 524;
    R(6) = 296;
    R(4) = R(30) - 13232;
    R(5) = R(31) - 26704;
    R(7) = 5;
    BL(0x8077CBA4u, __construct_array_802DC9A0);
    R(3) = R(29) + 2004;
    R(4) = R(30) - 13232;
    R(5) = R(31) - 26704;
    R(6) = 296;
    R(7) = 5;
    BL(0x8077CBBCu, __construct_array_802DC9A0);
    R(3) = DF_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = DF_STATE_FCT_VT;
    R(7) = DF_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(29) + DF_STATE, R(3));
    R(5) = R(29) + 3492;
    R(4) = R(29) + 3488;
    R(3) = R(29) + DF_STATE_MGR;
    gm_set_u32(R(29) + 3488, R(9));
    R(6) = DF_SID_INITIALSETUP;
    gm_set_u32(R(29) + 3492, R(8));
    gm_set_u32(R(29) + 3496, R(7));
    gm_set_u32(R(29) + 3500, R(29));
    gm_set_u32(R(29) + 3504, R(31));
    BL(0x8077CC10u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(0) = gm_u32(R(29) + FB_PARAM);
    R(3) = DF_VTABLE2;
    gm_set_u32(R(29) + DF_STATE, R(3));
    R(0) = R(0) & 0xFu;
    gm_set_u8(R(29) + 3656, (uint8_t)R(31));
    R(3) = R(29);
    gm_set_u32(R(29) + 3652, R(0));
}

/* 0x8077CC50: an mEf::levelEffect_c's constructor (EGG::Effect, its vtable, + 276 .. + 292 cleared) (by use) */
static void df_levelEffect_ctor(GM_CTX) {
    I2_FN(0x8077CC50u);
    NV_R(31, R(3));
    BL(0x8077CC68u, hle___ct__Q23EGG6EffectFv);
    R(0) = 0;
    R(3) = LEVEL_EFFECT_VT;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(31);
    gm_set_u32(R(31) + 276, R(0));
    gm_set_u32(R(31) + 280, R(0));
    gm_set_u8(R(31) + 284, (uint8_t)R(0));
    gm_set_u8(R(31) + 285, (uint8_t)R(0));
    gm_set_u32(R(31) + 288, R(0));
    gm_set_u32(R(31) + 292, R(0));
}

/* 0x8077CCB0: sFState_c<dDateFile_c>'s destructor (this, flags; vtable 0x80942130) (by use) */
static void df_state_dtor(GM_CTX) {
    I2_FN(0x8077CCB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8077CCD8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8077CCF0: sFStateFct_c<dDateFile_c>'s destructor (this, flags; vtable 0x80942118) (by use) */
static void df_stateFct_dtor(GM_CTX) {
    I2_FN(0x8077CCF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8077CD18u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8077CD30: dStateMgr_c<dDateFile_c>'s destructor (this, flags; vtable 0x809420E8) (by use) */
static void df_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8077CD30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8077CD64u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8077CD74u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8077CD90: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void df_sw_dtor(GM_CTX) {
    I2_FN(0x8077CD90u);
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
            BL(0x8077CDC8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8077CDD8u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x8077CE00: dDateFile_c::dtor (vtable 0x80942068 + 0x48) */
static void df_dtor(GM_CTX) {
    I2_FN(0x8077CE00u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0xD9Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8077CE44u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    NV_R(31, 0x80780000u);
    R(3) = R(29) + 2004;
    R(4) = R(31) - 26704;
    R(5) = 296;
    R(6) = 5;
    BL(0x8077CE5Cu, __destroy_arr_802DCA98);
    R(3) = R(29) + 524;
    R(4) = R(31) - 26704;
    R(5) = 296;
    R(6) = 5;
    BL(0x8077CE70u, __destroy_arr_802DCA98);
    R(3) = R(29) + DF_LAYOUT;
    R(4) = -1;
    BL(0x8077CE7Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(29);
    R(4) = 0;
    BL(0x8077CE88u, hle___dt__7dBase_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x8077CE98u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8077CEC0: dDateFile_c::create (vtable 0x80942068 + 0x8) */
static void df_create(GM_CTX) {
    I2_FN(0x8077CEC0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 3656);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8077CEECu, hle_fn_2_F7C0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80930000u;
    R(0) = 0;
    LFS(0, F_0);
    R(5) = 1;
    R(3) = 9;
    gm_set_u8(R(31) + 128, (uint8_t)R(3));
    R(4) = gm_u32(R(31) + 3548);
    R(3) = R(31) + DF_LAYOUT;
    gm_set_u8(R(31) + 3656, (uint8_t)R(5));
    gm_set_u8(R(31) + 3657, (uint8_t)R(0));
    gm_set_u8(R(31) + 3658, (uint8_t)R(0));
    gm_set_u8(R(31) + 3659, (uint8_t)R(0));
    gm_set_u8(R(31) + 3660, (uint8_t)R(0));
    STFS(R(31) + 3648, 0);
    gm_set_u8(R(31) + 3663, (uint8_t)R(0));
    gm_set_u8(R(31) + 3664, (uint8_t)R(5));
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(12) = gm_u32(R(31) + 124);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8077CF58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8077CF70: the layout: its archive, animations, groups, panes, text boxes .. (EmbedLayout_c) (by use) */
static void df_initLayout(GM_CTX) {
    I2_FN(0x8077CF70u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    NV_R(31, DF_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 744;
    R(3) = R(3) + DF_LAYOUT;
    BL(0x8077CFA0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 124);
        R(3) = R(30) + DF_LAYOUT;
        R(4) = R(31) + 768;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077CFCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + DF_LAYOUT;
        R(4) = R(31) + 228;
        R(5) = 7;
        BL(0x8077CFDCu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + DF_LAYOUT;
        R(4) = R(31) + 284;
        R(6) = 7;
        R(5) = DF_RO_408C;
        BL(0x8077CFF4u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + DF_LAYOUT;
        BL(0x8077CFFCu, hle_CBGetBytesAvailableForRead);
        gm_set_u32(R(30) + 3548, R(3));
        R(3) = R(30) + DF_LAYOUT;
        R(4) = R(31) + 368;
        R(5) = R(30) + 3552;
        R(6) = 4;
        BL(0x8077D014u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(30) + DF_LAYOUT;
        R(4) = R(31) + 408;
        R(5) = R(30) + 3568;
        R(6) = 2;
        BL(0x8077D028u, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
        R(3) = R(30) + DF_LAYOUT;
        R(4) = R(31) + 552;
        R(5) = R(30) + 3576;
        R(6) = 8;
        BL(0x8077D03Cu, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = R(30) + DF_LAYOUT;
        R(4) = R(31) + 704;
        R(5) = R(30) + 3608;
        R(6) = 10;
        BL(0x8077D050u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(4) = gm_u32(R(30) + 3652);
        R(3) = sp + 12;
        R(5) = 0;
        R(0) = R(4) + 1;
        gm_set_u32(sp + 12, R(0));
        R(4) = gm_u32(R(30) + 3592);
        BL(0x8077D06Cu, hle_InsertIntIntoTextBox1);
        R(4) = gm_u32(R(30) + 3652);
        R(3) = sp + 8;
        R(5) = 0;
        R(0) = R(4) + 1;
        gm_set_u32(sp + 8, R(0));
        R(4) = gm_u32(R(30) + 3596);
        BL(0x8077D088u, hle_InsertIntIntoTextBox1);
        R(3) = 1;
    }
}

/* 0x8077D0B0: dDateFile_c::preExecute (vtable 0x80942068 + 0x24) */
static void df_preExecute(GM_CTX) {
    I2_FN(0x8077D0B0u);
    BL(0x8077D0C0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = -1;
    BL(0x8077D0D8u, hle_isGameStop__8dGameComFUl);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    BL(0x8077D0ECu, hle__Z20CheckIfWeCantDoStuffv);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8077D110: dDateFile_c::execute (vtable 0x80942068 + 0x20) */
static void df_execute(GM_CTX) {
    I2_FN(0x8077D110u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 3660);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 3660, (uint8_t)R(0));
        BL(0x8077D13Cu, hle_fn_2_10420);
    }
    R(0) = gm_u8(R(31) + 3656);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 3657);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + DF_STATE);
            R(3) = R(31) + DF_STATE;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8077D168u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + DF_LAYOUT;
            BL(0x8077D170u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 124);
            R(3) = R(31) + DF_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8077D184u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x8077D18Cu, hle_fn_2_FA60);
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8077D1B0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942068 + 0x60) */
static void df_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077D1C0: dDateFile_c::draw (vtable 0x80942068 + 0x2C) */
static void df_draw(GM_CTX) {
    I2_FN(0x8077D1C0u);
    R(0) = gm_u8(R(3) + 3656);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 3657);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 116;
            BL(0x8077D1ECu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x8077D200: dDateFile_c::doDelete (vtable 0x80942068 + 0x14) */
static void df_doDelete(GM_CTX) {
    R(3) = R(3) + DF_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8077D210: probably each frame: the card's effects at their panes (GetPosForLayoutEffect; + 3608 / + 3628) (by use) */
static void df_effects(GM_CTX) {
    I2_FN(0x8077D210u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(0) = gm_u8(R(3) + 3663);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 3664);
        if (CMPS(R(0), 0) == 0) {
            R(5) = gm_u32(R(3) + 3548);
            R(4) = 0x80930000u;
            LFS(0, F_1);
            LFS(1, R(5) + 72);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                R(4) = 0x80930000u;
                NV_R(31, R(3));
                LFS(31, F_0);
                NV_R(30, R(3) + 524);
                NV_R(29, R(3) + 2004);
                NV_R(28, 0);
                NV_R(26, 0x80940000u);
                NV_R(27, 0x80940000u);
                for (;;) {
                    R(3) = gm_u32(R(31) + 3608);
                    R(0) = gm_u8(R(3) + 187);
                    R(0) = R(0) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        NV_R(24, gm_u32(R(31) + 3628));
                        R(3) = sp + 8;
                        R(4) = 0;
                        R(5) = gm_u32(R(24) + 144);
                        gm_set_u32(sp + 36, R(5));
                        R(0) = gm_u32(R(24) + 160);
                        gm_set_u32(sp + 52, R(0));
                        NV_R(25, gm_u32(R(24) + 132));
                        R(12) = gm_u32(R(24) + 136);
                        R(11) = gm_u32(R(24) + 140);
                        R(10) = gm_u32(R(24) + 148);
                        R(9) = gm_u32(R(24) + 152);
                        R(8) = gm_u32(R(24) + 156);
                        R(7) = gm_u32(R(24) + 164);
                        R(6) = gm_u32(R(24) + 168);
                        R(5) = gm_u32(R(24) + 172);
                        R(0) = gm_u32(R(24) + 176);
                        LFS(1, sp + 36);
                        LFS(0, sp + 52);
                        gm_set_u32(sp + 24, R(25));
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
                        BL(0x8077D314u, hle_GetPosForLayoutEffect__FP7Point3db);
                        R(12) = gm_u32(R(30) + 0);
                        R(3) = R(30);
                        R(4) = R(26) + 8252;
                        R(6) = sp + 8;
                        R(12) = gm_u32(R(12) + 160);
                        R(5) = 0;
                        R(7) = 0;
                        R(8) = 0;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8077D33Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(12) = gm_u32(R(29) + 0);
                        R(3) = R(29);
                        R(4) = R(27) + 8272;
                        R(6) = sp + 8;
                        R(12) = gm_u32(R(12) + 160);
                        R(5) = 0;
                        R(7) = 0;
                        R(8) = 0;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8077D364u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    NV_R(28, R(28) + 1);
                    NV_R(30, R(30) + 296);
                    cr_cmp_s(ctx, 0, (int32_t)R(28), 5);
                    NV_R(29, R(29) + 296);
                    NV_R(31, R(31) + 4);
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                }
            }
        }
    }
    R(11) = sp + 112;
}

/* 0x8077D3A0: dDateFile_c::initializeState_InitialSetup (its StateID's, sinit) */
static void df_initializeState_InitialSetup(GM_CTX) {
    I2_FN(0x8077D3A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    R(0) = 0;
    LFS(1, F_1);
    R(4) = 0x80930000u;
    LFS(0, F_0_01);
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 3548);
    STFS(sp + 8, 1);
    STFS(R(5) + 68, 1);
    STFS(R(5) + 72, 0);
    gm_set_u8(R(3) + 3662, (uint8_t)R(0));
    R(3) = R(3) + DF_LAYOUT;
    STFS(sp + 12, 0);
    BL(0x8077D3ECu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(0) = gm_u8(R(30) + 3659);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + DF_LAYOUT;
        R(4) = 5;
        BL(0x8077D404u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        NV_R(31, gm_u32(R(30) + 504));
        LFS(1, R(30) + 3648);
        { uint32_t ea_ = R(31) + 200; R(3) = ld32(base, ea_); R(31) = ea_; }
        BL(0x8077D414u, hle_fn_801637D0);
        R(3) = R(31);
        BL(0x8077D41Cu, hle_fn_801644D0);
    }
    R(3) = R(30) + DF_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8077D42Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x8077D450: dDateFile_c::executeState_InitialSetup (its StateID's, sinit) */
static void df_executeState_InitialSetup(GM_CTX) {
    { uint32_t ea_ = R(3) + DF_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = DF_SID_ACTIONWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077D470: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942068 + 0x68) */
static void df_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077D480: dDateFile_c::finalizeState_InitialSetup (its StateID's, sinit) */
static void df_finalizeState_InitialSetup(GM_CTX) {
    GM_FN(0x8077D480u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(1, F_1);
    R(4) = 0x80930000u;
    R(5) = gm_u32(R(3) + 3548);
    LFS(0, F_0_01);
    STFS(R(5) + 68, 1);
    STFS(R(5) + 72, 0);
    R(3) = gm_u32(R(3) + 3548);
    STFS(sp + 8, 1);
    R(0) = gm_u8(R(3) + 187);
    STFS(sp + 12, 0);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x8077D4D0: dDateFile_c::initializeState_ActionWait (its StateID's, sinit) */
static void df_initializeState_ActionWait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 3544, R(0));
    gm_set_u8(R(3) + 3661, (uint8_t)R(0));
}

/* 0x8077D4E0: dDateFile_c::executeState_ActionWait (its StateID's, sinit) */
static void df_executeState_ActionWait(GM_CTX) {
    I2_FN(0x8077D4E0u);
    R(4) = DF_BSS_1870;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 3544);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            { uint32_t ea_ = R(3) + 3484; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(4) + 208;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8077D568u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            { uint32_t ea_ = R(3) + 3484; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(4) + 336;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8077D580u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        if (CMPS(R(0), 4) == 0) {
            { uint32_t ea_ = R(3) + 3484; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(4) + 400;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8077D598u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        if (CMPS(R(0), 5) == 0) {
            { uint32_t ea_ = R(3) + 3484; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(4) + 16;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8077D5B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            gm_set_u8(R(31) + 3657, (uint8_t)R(0));
            return;
        }
        if (CMPS(R(0), 6) == 0) {
            R(4) = 4;
            R(5) = 0;
            R(3) = R(3) + 116;
            BL(0x8077D5CCu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
            R(3) = gm_u32(R(31) + 3552);
            R(4) = 1;
            R(5) = 0;
            BL(0x8077D5DCu, hle_SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib);
            R(0) = 0;
            gm_set_u32(R(31) + 3544, R(0));
            return;
        }
        if (CMPS(R(0), 7) == 0) {
            R(3) = 0x80430000u;
            R(4) = 1;
            R(3) = gm_u32(R(3) - 23864);
            BL(0x8077D5F8u, hle_HideSelectCursor);
            R(0) = 0;
            gm_set_u32(R(31) + 3544, R(0));
            return;
        }
        return;
    }
    { uint32_t ea_ = R(3) + 3484; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 144;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8077D550u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8077D620: dDateFile_c::finalizeState_ActionWait (its StateID's, sinit) */
static void df_finalizeState_ActionWait(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 23864);
    hle_HideSelectCursor(ctx, base); return;
}

/* 0x8077D630: dDateFile_c::initializeState_OnAnimeEndWait (its StateID's, sinit) */
static void df_initializeState_OnAnimeEndWait(GM_CTX) {
    I2_FN(0x8077D630u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + DF_LAYOUT;
    BL(0x8077D654u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 3661, (uint8_t)R(0));
}

/* 0x8077D670: dDateFile_c::executeState_OnAnimeEndWait (its StateID's, sinit) */
static void df_executeState_OnAnimeEndWait(GM_CTX) {
    I2_FN(0x8077D670u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + DF_LAYOUT;
    BL(0x8077D690u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + DF_STATE);
        R(3) = R(31) + DF_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = DF_SID_ACTIONWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8077D6B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8077D6D0: dDateFile_c::finalizeState_OnAnimeEndWait (its StateID's, sinit) */
static void df_finalizeState_OnAnimeEndWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 3552);
    R(4) = 1;
    R(5) = 0;
    hle_SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib(ctx, base); return;
}

/* 0x8077D6E0: dDateFile_c::initializeState_HitAnimeEndWait (its StateID's, sinit) */
static void df_initializeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x8077D6E0u);
    R(4) = 2;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + DF_LAYOUT;
    BL(0x8077D704u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 3661, (uint8_t)R(0));
}

/* 0x8077D720: dDateFile_c::executeState_HitAnimeEndWait (its StateID's, sinit) */
static void df_executeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x8077D720u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + DF_LAYOUT;
    BL(0x8077D740u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(0) = gm_u8(R(31) + 3659);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 3662);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + DF_STATE);
            R(3) = R(31) + DF_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = DF_SID_INTERRUPTSAVEMARKEXIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x8077D77Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(12) = gm_u32(R(31) + DF_STATE);
    R(3) = R(31) + DF_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = DF_SID_ACTIONWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8077D79Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8077D7B0: dDateFile_c::finalizeState_HitAnimeEndWait (its StateID's, sinit) */
static void df_finalizeState_HitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 3661, (uint8_t)R(0));
}

/* 0x8077D7C0: dDateFile_c::initializeState_InterruptSaveMarkExit (its StateID's, sinit) */
static void df_initializeState_InterruptSaveMarkExit(GM_CTX) {
    I2_FN(0x8077D7C0u);
    R(4) = 5;
    NV_R(31, R(3));
    R(3) = R(3) + DF_LAYOUT;
    BL(0x8077D7E0u, hle_fn_800C9490);
    R(3) = R(31) + DF_LAYOUT;
    R(4) = 6;
    R(5) = 0;
    BL(0x8077D7F0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 3661, (uint8_t)R(0));
}

/* 0x8077D810: dDateFile_c::executeState_InterruptSaveMarkExit (its StateID's, sinit) */
static void df_executeState_InterruptSaveMarkExit(GM_CTX) {
    I2_FN(0x8077D810u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + DF_LAYOUT;
    BL(0x8077D830u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + DF_STATE);
        R(3) = R(31) + DF_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = DF_SID_ACTIONWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8077D854u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8077D870: dDateFile_c::finalizeState_InterruptSaveMarkExit (its StateID's, sinit) */
static void df_finalizeState_InterruptSaveMarkExit(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 3661, (uint8_t)R(0));
}

/* 0x8077D880: dDateFile_c::initializeState_SelectCopyFileAnimeStart (its StateID's, sinit) */
static void df_initializeState_SelectCopyFileAnimeStart(GM_CTX) {
    I2_FN(0x8077D880u);
    R(4) = 3;
    NV_R(31, R(3));
    R(3) = R(3) + DF_LAYOUT;
    BL(0x8077D8A0u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    R(0) = 1;
    gm_set_u8(R(31) + 3661, (uint8_t)R(0));
}

/* 0x8077D8C0: dDateFile_c::executeState_SelectCopyFileAnimeStart (its StateID's, sinit) */
static void df_executeState_SelectCopyFileAnimeStart(GM_CTX) {
    { uint32_t ea_ = R(3) + DF_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = DF_SID_ACTIONWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077D8E0: dDateFile_c::finalizeState_SelectCopyFileAnimeStart (its StateID's, sinit) */
static void df_finalizeState_SelectCopyFileAnimeStart(GM_CTX) {
    return;
}

/* 0x8077D8F0: dDateFile_c::initializeState_OffAnimeEndWait (its StateID's, sinit) */
static void df_initializeState_OffAnimeEndWait(GM_CTX) {
    I2_FN(0x8077D8F0u);
    R(4) = 3;
    NV_R(31, R(3));
    R(3) = R(3) + DF_LAYOUT;
    BL(0x8077D910u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + DF_LAYOUT;
        R(4) = 3;
        BL(0x8077D924u, hle_fn_800C9490);
    }
    R(3) = R(31) + DF_LAYOUT;
    R(4) = 4;
    R(5) = 0;
    BL(0x8077D934u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 3661, (uint8_t)R(0));
}

/* 0x8077D950: dDateFile_c::executeState_OffAnimeEndWait (its StateID's, sinit) */
static void df_executeState_OffAnimeEndWait(GM_CTX) {
    I2_FN(0x8077D950u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 3544);
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 3484; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = DF_SID_ONANIMEENDWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077D988u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 116;
    BL(0x8077D998u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + DF_STATE);
        R(3) = R(31) + DF_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = DF_SID_ACTIONWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8077D9BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8077D9D0: dDateFile_c::finalizeState_OffAnimeEndWait (its StateID's, sinit) */
static void df_finalizeState_OffAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8077D9E0: probably the file's numbers into the text boxes - the world, the lives, the coins, the stars (InsertIntIntoTextBox1, LayoutDispNumber, the save's flags) (by use) */
static void df_dispFileInfo(GM_CTX) {
    I2_FN(0x8077D9E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8077DA08u, hle_getMesRes__10dMessage_cFv);
    R(0) = 9;
    gm_set_u32(sp + 12, R(0));
    NV_R(29, R(3));
    NV_R(28, 8);
    for (;;) {
        R(3) = R(31);
        R(4) = R(28);
        R(5) = 1;
        BL(0x8077DA28u, hle_fn_800CE350);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(sp + 12);
            { uint32_t a_ = R(28); R(28) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(28) < a_; }
            CR0(ctx, R(28));
            R(0) = R(3) - 1;
            gm_set_u32(sp + 12, R(0));
            if ((!CR_BIT(ctx, 0))) { GM_LOOP(); continue; }
        }
        R(4) = gm_u32(R(30) + 3580);
        R(3) = sp + 12;
        R(5) = 1;
        BL(0x8077DA54u, hle_InsertIntIntoTextBox1);
        R(3) = gm_u32(R(30) + 3576);
        R(4) = R(29);
        R(5) = 50;
        R(6) = 15;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8077DA70u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = R(31);
        R(4) = 0;
        BL(0x8077DA7Cu, hle_fn_800CE0B0);
        R(0) = R(3) & 0xFFu;
        gm_set_u32(sp + 8, R(0));
        R(3) = sp + 8;
        R(5) = gm_u32(R(30) + 3588);
        R(4) = DF_DATA_2064;
        R(6) = 1;
        BL(0x8077DA9Cu, hle_LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb);
        R(3) = gm_u32(R(30) + 3584);
        R(4) = R(29);
        R(5) = 50;
        R(6) = 18;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8077DAB8u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = gm_u32(R(30) + 3608);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 3612);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 3616);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 3620);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 3624);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(0) = gm_u8(R(31) + 2);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 3608);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        }
        R(0) = gm_u8(R(31) + 2);
        R(0) = R(0) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 3612);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        }
        R(0) = gm_u8(R(31) + 2);
        R(0) = R(0) & 0x8u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 3616);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        }
        R(0) = gm_u8(R(31) + 2);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 3620);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        }
        R(0) = gm_u8(R(31) + 2);
        R(0) = R(0) & 0x20u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 3624);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        }
        return;
    }
}

/* 0x8077DBD0: probably the card from its save file (dSaveMng_c::getSaveGame / getTempGame): new or not, its animations, its messages (by use) */
static void df_updateFile(GM_CTX) {
    I2_FN(0x8077DBD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(26, R(3));
    R(3) = 0x80430000u;
    NV_R(25, gm_u32(SAVE_MNG_P));
    NV_R(31, 0);
    R(0) = gm_u32(R(26) + 3652);
    NV_R(30, 0);
    R(3) = R(25);
    R(4) = (int8_t)R(0);
    BL(0x8077DC08u, hle_getSaveGame__10dSaveMng_cFSc);
    R(0) = gm_u32(R(26) + 3652);
    NV_R(29, R(3));
    R(3) = R(25);
    R(4) = (int8_t)R(0);
    BL(0x8077DC1Cu, hle_getTempGame__10dSaveMng_cFSc);
    NV_R(28, R(3));
    BL(0x8077DC24u, hle_getMesRes__10dMessage_cFv);
    R(0) = 0;
    gm_set_u8(R(26) + 3663, (uint8_t)R(0));
    NV_R(27, R(3));
    R(0) = gm_u8(R(28) + 2);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        NV_R(30, 1);
    } else {
        R(0) = gm_u8(R(29) + 2);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(31, 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    gm_set_u8(R(26) + 3658, (uint8_t)R(31));
    gm_set_u8(R(26) + 3659, (uint8_t)R(30));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(26) + DF_LAYOUT;
        R(4) = 5;
        BL(0x8077DC70u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        NV_R(25, gm_u32(R(26) + 504));
        LFS(1, R(26) + 3648);
        { uint32_t ea_ = R(25) + 200; R(3) = ld32(base, ea_); R(25) = ea_; }
        BL(0x8077DC80u, hle_fn_801637D0);
        R(3) = R(25);
        BL(0x8077DC88u, hle_fn_801644D0);
        R(3) = R(26) + DF_LAYOUT;
        R(4) = 6;
        R(5) = 0;
        BL(0x8077DC98u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = gm_u32(R(26) + 3564);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    } else {
        R(3) = gm_u32(R(26) + 3564);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = gm_u32(R(26) + 3556);
        R(4) = R(27);
        R(5) = 50;
        R(6) = 17;
        R(0) = gm_u8(R(3) + 187);
        R(7) = 0;
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(26) + 3560);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(26) + 3600);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8077DD08u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = gm_u32(R(26) + 3604);
        R(4) = R(27);
        R(5) = 50;
        R(6) = 17;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8077DD24u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(11) = sp + 48;
        return;
    }
    R(3) = gm_u32(R(26) + 3556);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(26) + 3560);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(26);
        R(4) = R(28);
        BL(0x8077DD60u, hle_fn_2_10230);
        R(11) = sp + 48;
        return;
    }
    R(0) = gm_u8(R(29) + 2);
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(26) + 3663, (uint8_t)R(0));
    }
    R(3) = R(26);
    R(4) = R(29);
    BL(0x8077DD84u, hle_fn_2_10230);
    R(11) = sp + 48;
}

/* 0x8077DDA0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void df_stateFct_build(GM_CTX) {
    I2_FN(0x8077DDA0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8077DDD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8077DE00: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void df_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8077DE10: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void df_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077DE30: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void df_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077DE50: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void df_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077DE70: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942068 + 0x5C) */
static void df_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077DE80: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942068 + 0x64) */
static void df_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077DE90: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942068 + 0x6C) */
static void df_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077DEA0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942068 + 0x70) */
static void df_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077DEB0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942068 + 0x74) */
static void df_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077DEC0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942068 + 0x78) */
static void df_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077DED0: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942068 + 0x7C) */
static void df_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077DF70: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void df_sinit(GM_CTX) {
    I2_FN(0x8077DF70u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    NV_R(29, DF_PROFILE);
    R(3) = R(29) + 1184;
    NV_R(27, gm_u32(R(29) + 1184));
    R(6) = R(29) + 1196;
    R(5) = R(29) + 1208;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, DF_BSS_1870);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1436;
    R(10) = gm_u32(R(29) + 1196);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1208);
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
    BL(0x8077DFF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, DF_DATA_23D8);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x80780000u);
    R(11) = gm_u32(sp + 256);
    R(4) = R(31) - 6944;
    R(10) = gm_u32(sp + 236);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x8077E05Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1220;
    R(6) = R(29) + 1232;
    R(5) = R(29) + 1244;
    NV_R(27, gm_u32(R(29) + 1220));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1472;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1232);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1244);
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
    BL(0x8077E0BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 6944;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x8077E118u, __register_global_object_8076D820);
    R(3) = R(29) + 1256;
    R(6) = R(29) + 1268;
    R(5) = R(29) + 1280;
    NV_R(27, gm_u32(R(29) + 1256));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1504;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1268);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1280);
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
    BL(0x8077E178u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 6944;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x8077E1D4u, __register_global_object_8076D820);
    R(3) = R(29) + 1292;
    R(6) = R(29) + 1304;
    R(5) = R(29) + 1316;
    NV_R(27, gm_u32(R(29) + 1292));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1540;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1304);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1316);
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
    BL(0x8077E234u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 6944;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x8077E290u, __register_global_object_8076D820);
    R(3) = R(29) + 1328;
    R(6) = R(29) + 1340;
    R(5) = R(29) + 1352;
    NV_R(27, gm_u32(R(29) + 1328));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1580;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1340);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1352);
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
    BL(0x8077E2F0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 6944;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x8077E34Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1364;
    R(6) = R(29) + 1376;
    R(5) = R(29) + 1388;
    NV_R(27, gm_u32(R(29) + 1364));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1624;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1376);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1388);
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
    BL(0x8077E3ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 6944;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x8077E408u, __register_global_object_8076D820);
    R(3) = R(29) + 1400;
    R(6) = R(29) + 1412;
    R(5) = R(29) + 1424;
    NV_R(27, gm_u32(R(29) + 1400));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1672;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1412);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1424);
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
    BL(0x8077E468u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 6944;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 384;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 400, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8077E4C4u, __register_global_object_8076D820);
    R(11) = sp + 288;
}

/* 0x8077E5D0: the profile's build (DEMO_MESSAGE): new dDemoMessage_c */
static void dm_build(GM_CTX) {
    I2_FN(0x8077E5D0u);
    R(3) = 612;
    BL(0x8077E5E4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8077E5F0u, hle_fn_2_10E50);
    }
}

/* 0x8077E600: dDemoMessage_c::dDemoMessage_c (by use: the build's constructor, the vtable 0x809424F8) */
static void dm_ctor(GM_CTX) {
    I2_FN(0x8077E600u);
    NV_R(30, R(3));
    BL(0x8077E61Cu, hle___ct__7dBase_cFv);
    R(3) = DM_VTABLE;
    R(10) = DM_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = DM_STATE_FCT_VT;
    R(7) = DM_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(5) = R(30) + 124;
    R(4) = R(30) + 120;
    R(3) = R(30) + DM_STATE_MGR;
    gm_set_u32(R(30) + DM_STATE, R(10));
    R(6) = DM_SID_STARTWAIT;
    gm_set_u32(R(30) + 120, R(9));
    gm_set_u32(R(30) + 124, R(8));
    gm_set_u32(R(30) + 128, R(7));
    gm_set_u32(R(30) + 132, R(30));
    gm_set_u32(R(30) + 136, R(31));
    BL(0x8077E67Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = R(30) + DM_LAYOUT;
    R(4) = DM_VTABLE2;
    gm_set_u32(R(30) + DM_STATE, R(4));
    BL(0x8077E690u, hle___ct__Q23m2d13EmbedLayout_cFv);
    gm_set_u8(R(30) + 600, (uint8_t)R(31));
    R(3) = R(30);
}

/* 0x8077E6B0: sFState_c<dDemoMessage_c>'s destructor (this, flags; vtable 0x809425C0) (by use) */
static void dm_state_dtor(GM_CTX) {
    I2_FN(0x8077E6B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8077E6D8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8077E6F0: sFStateFct_c<dDemoMessage_c>'s destructor (this, flags; vtable 0x809425A8) (by use) */
static void dm_stateFct_dtor(GM_CTX) {
    I2_FN(0x8077E6F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8077E718u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8077E730: dStateMgr_c<dDemoMessage_c>'s destructor (this, flags; vtable 0x80942578) (by use) */
static void dm_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8077E730u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8077E764u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8077E774u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8077E790: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void dm_sw_dtor(GM_CTX) {
    I2_FN(0x8077E790u);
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
            BL(0x8077E7C8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8077E7D8u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x8077E800: dDemoMessage_c::dtor (vtable 0x809424F8 + 0x48) */
static void dm_dtor(GM_CTX) {
    I2_FN(0x8077E800u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 176;
    BL(0x8077E830u, hle___dt__Q23m2d13EmbedLayout_cFv);
    { uint32_t a_ = R(30); R(0) = a_ + 0x74u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8077E84Cu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x8077E858u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8077E868u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8077E890: dDemoMessage_c::create (vtable 0x809424F8 + 0x8) */
static void dm_create(GM_CTX) {
    I2_FN(0x8077E890u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 600);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8077E8BCu, hle_fn_2_11180);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = 0;
    R(3) = 1;
    gm_set_u8(R(31) + 600, (uint8_t)R(3));
    R(3) = sp + 8;
    gm_set_u8(R(31) + 601, (uint8_t)R(0));
    gm_set_u8(R(31) + 603, (uint8_t)R(0));
    BL(0x8077E8E8u, hle_DispSizeScale__8dGameComFRQ34nw4r4math4VEC2);
    R(3) = R(31) + DM_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8077E8F8u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 135;
    gm_set_u8(R(31) + 188, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 584);
    R(3) = 1;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x8077E930: the layout: its archive, animations, groups and text boxes (EmbedLayout_c) (by use) */
static void dm_initLayout(GM_CTX) {
    I2_FN(0x8077E930u);
    R(5) = 0;
    NV_R(31, DM_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 176;
    R(3) = R(3) + DM_LAYOUT;
    BL(0x8077E960u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 184);
        R(3) = R(30) + DM_LAYOUT;
        R(4) = R(31) + 204;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077E98Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + DM_LAYOUT;
        R(4) = R(31) + 104;
        R(5) = 3;
        BL(0x8077E99Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + DM_LAYOUT;
        R(4) = R(31) + 128;
        R(6) = 3;
        R(5) = DM_RO_40C4;
        BL(0x8077E9B4u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + DM_LAYOUT;
        BL(0x8077E9BCu, hle_CBGetBytesAvailableForRead);
        gm_set_u32(R(30) + 584, R(3));
        R(3) = R(30) + DM_LAYOUT;
        R(4) = R(31) + 168;
        R(5) = R(30) + 588;
        R(6) = 2;
        BL(0x8077E9D4u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = 1;
    }
}

/* 0x8077E9F0: dDemoMessage_c::preExecute (vtable 0x809424F8 + 0x24) */
static void dm_preExecute(GM_CTX) {
    I2_FN(0x8077E9F0u);
    BL(0x8077EA00u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8077EA14u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8077EA30: dDemoMessage_c::execute (vtable 0x809424F8 + 0x20) */
static void dm_execute(GM_CTX) {
    I2_FN(0x8077EA30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 600);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 601);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8077EA6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + DM_LAYOUT;
            BL(0x8077EA74u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 184);
            R(3) = R(31) + DM_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8077EA88u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8077EAA0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809424F8 + 0x60) */
static void dm_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077EAB0: dDemoMessage_c::draw (vtable 0x809424F8 + 0x2C) */
static void dm_draw(GM_CTX) {
    I2_FN(0x8077EAB0u);
    R(0) = gm_u8(R(3) + 600);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 601);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 176;
            BL(0x8077EADCu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x8077EAF0: dDemoMessage_c::doDelete (vtable 0x809424F8 + 0x14) */
static void dm_doDelete(GM_CTX) {
    R(3) = R(3) + DM_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8077EB00: dDemoMessage_c::initializeState_StartWait (its StateID's, sinit) */
static void dm_initializeState_StartWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 603, (uint8_t)R(0));
    gm_set_u8(R(3) + 604, (uint8_t)R(0));
}

/* 0x8077EB10: dDemoMessage_c::executeState_StartWait (its StateID's, sinit) */
static void dm_executeState_StartWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 602);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + DM_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = DM_SID_STARTANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077EB34: (empty; no StateID or vtable here refers to it) (by use) */
static void dm_noop_7eb34(GM_CTX) {
    return;
}

/* 0x8077EB40: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809424F8 + 0x68) */
static void dm_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077EB50: dDemoMessage_c::finalizeState_StartWait (its StateID's, sinit) */
static void dm_finalizeState_StartWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 602, (uint8_t)R(0));
}

/* 0x8077EB60: dDemoMessage_c::initializeState_StartAnimeEndWait (its StateID's, sinit) */
static void dm_initializeState_StartAnimeEndWait(GM_CTX) {
    I2_FN(0x8077EB60u);
    gptr sp = gm_frame_sp;
    NV_R(31, DM_RO_40B0);
    NV_R(28, R(3));
    BL(0x8077EB8Cu, hle_getMesRes__10dMessage_cFv);
    R(0) = gm_u32(R(28) + 608);
    NV_R(30, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_1 = 0;
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 44);
        NV_R(29, 304);
        LFS(0, R(31) + 48);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(sp + 16, 1);
        skip_1 = 1;
    }
    if (!skip_1) {
        NV_R(29, 305);
        BL(0x8077EBC0u, hle_GetAspectRatio__8dGameComFv);
        R(0) = R(3) & 0xFFu;
        if (CMPU(R(0), 0x1u) == 0) {
            LFS(1, R(31) + 44);
            LFS(0, R(31) + 52);
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            STFS(sp + 16, 1);
            skip_1 = 1;
        }
        if (!skip_1) {
            LFS(1, R(31) + 44);
            LFS(0, R(31) + 56);
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            STFS(sp + 16, 1);
        }
    }
    R(5) = gm_u32(R(28) + 608);
    R(6) = R(31) + 32;
    R(3) = gm_u32(R(28) + 588);
    R(4) = R(30);
    R(0) = R(5) - 1;
    R(5) = R(29);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(7) = 0;
    NV_R(31, gm_u32(R(6) + R(0)));
    R(6) = R(31);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8077EC28u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(28) + 592);
    R(4) = R(30);
    R(5) = R(29);
    R(6) = R(31);
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8077EC44u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = R(28) + DM_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8077EC54u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(R(28) + 584);
    R(0) = 1;
    LFS(0, sp + 8);
    STFS(R(3) + 44, 0);
    LFS(0, sp + 12);
    STFS(R(3) + 48, 0);
    LFS(0, sp + 16);
    STFS(R(3) + 52, 0);
    R(4) = gm_u32(R(28) + 584);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    R(3) = R(3) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(3));
    gm_set_u8(R(28) + 604, (uint8_t)R(0));
}

/* 0x8077ECB0: dDemoMessage_c::executeState_StartAnimeEndWait (its StateID's, sinit) */
static void dm_executeState_StartAnimeEndWait(GM_CTX) {
    I2_FN(0x8077ECB0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + DM_LAYOUT;
    BL(0x8077ECD0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + DM_STATE);
        R(3) = R(31) + DM_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = DM_SID_EXITWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8077ECF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8077ED10: dDemoMessage_c::finalizeState_StartAnimeEndWait (its StateID's, sinit) */
static void dm_finalizeState_StartAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 604, (uint8_t)R(0));
    R(4) = 1;
    R(3) = R(3) + DM_LAYOUT;
    hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(ctx, base); return;
}

/* 0x8077ED30: dDemoMessage_c::initializeState_ExitWait (its StateID's, sinit) */
static void dm_initializeState_ExitWait(GM_CTX) {
    return;
}

/* 0x8077ED40: dDemoMessage_c::executeState_ExitWait (its StateID's, sinit) */
static void dm_executeState_ExitWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 603);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + DM_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = DM_SID_EXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077ED64: (empty; no StateID or vtable here refers to it) (by use) */
static void dm_noop_7ed64(GM_CTX) {
    return;
}

/* 0x8077ED70: dDemoMessage_c::finalizeState_ExitWait (its StateID's, sinit) */
static void dm_finalizeState_ExitWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 603, (uint8_t)R(0));
}

/* 0x8077ED80: dDemoMessage_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void dm_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8077ED80u);
    R(4) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + DM_LAYOUT;
    BL(0x8077EDA0u, hle_fn_800C9490);
    R(3) = R(31) + DM_LAYOUT;
    R(4) = 2;
    R(5) = 0;
    BL(0x8077EDB0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 604, (uint8_t)R(0));
}

/* 0x8077EDD0: dDemoMessage_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void dm_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8077EDD0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + DM_LAYOUT;
    BL(0x8077EDF0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + DM_STATE);
        R(3) = R(31) + DM_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = DM_SID_STARTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8077EE14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8077EE30: dDemoMessage_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void dm_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 604, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 584);
    gm_set_u8(R(3) + 601, (uint8_t)R(0));
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x8077EE50: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void dm_stateFct_build(GM_CTX) {
    I2_FN(0x8077EE50u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8077EE80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8077EEB0: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void dm_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8077EEC0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void dm_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077EEE0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void dm_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077EF00: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void dm_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077EF20: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809424F8 + 0x5C) */
static void dm_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077EF30: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809424F8 + 0x64) */
static void dm_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077EF40: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809424F8 + 0x6C) */
static void dm_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077EF50: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809424F8 + 0x70) */
static void dm_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077EF60: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809424F8 + 0x74) */
static void dm_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077EF70: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809424F8 + 0x78) */
static void dm_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077EF80: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809424F8 + 0x7C) */
static void dm_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077F020: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void dm_sinit(GM_CTX) {
    I2_FN(0x8077F020u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(28, DM_BSS_1A30);
    R(0) = gm_u8(R(28) + 272);
    R(4) = DM_RO_40B0;
    NV_R(29, DM_PROFILE);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(4, R(4) + 0);
        R(3) = R(28) + 0;
        LFS(3, R(4) + 4);
        R(0) = 1;
        LFS(2, R(4) + 8);
        LFS(1, R(4) + 12);
        LFS(0, R(4) + 16);
        STFS(R(28) + 0, 4);
        STFS(R(3) + 4, 3);
        STFS(R(3) + 8, 2);
        STFS(R(3) + 12, 1);
        STFS(R(3) + 16, 0);
        gm_set_u8(R(28) + 272, (uint8_t)R(0));
    }
    R(3) = R(29) + 584;
    R(6) = R(29) + 596;
    R(5) = R(29) + 608;
    NV_R(27, gm_u32(R(29) + 584));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 728;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 32;
    R(10) = gm_u32(R(29) + 596);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 608);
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
    BL(0x8077F0ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 32;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, DM_DATA_2788);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80780000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 3168;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28) + 20;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x8077F154u, __register_global_object_8076D820);
    R(3) = R(29) + 620;
    R(6) = R(29) + 632;
    R(5) = R(29) + 644;
    NV_R(27, gm_u32(R(29) + 620));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 764;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 96;
    R(10) = gm_u32(R(29) + 632);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 644);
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
    BL(0x8077F1B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 96;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 3168;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 80;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x8077F210u, __register_global_object_8076D820);
    R(3) = R(29) + 656;
    R(6) = R(29) + 668;
    R(5) = R(29) + 680;
    NV_R(27, gm_u32(R(29) + 656));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 808;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 160;
    R(10) = gm_u32(R(29) + 668);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 680);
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
    BL(0x8077F270u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 160;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 3168;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 144;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x8077F2CCu, __register_global_object_8076D820);
    R(3) = R(29) + 692;
    R(6) = R(29) + 704;
    R(5) = R(29) + 716;
    NV_R(27, gm_u32(R(29) + 692));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 844;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 224;
    R(10) = gm_u32(R(29) + 704);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 716);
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
    BL(0x8077F32Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 224;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 3168;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 208;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 224, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8077F388u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x8077F490: the profile's build (DRAW_GAME): new dDrawGame_c */
static void dg_build(GM_CTX) {
    I2_FN(0x8077F490u);
    R(3) = 596;
    BL(0x8077F4A4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8077F4B0u, hle_fn_2_11D10);
    }
}

/* 0x8077F4C0: dDrawGame_c::dDrawGame_c (by use: the build's constructor, the vtable 0x80942888) */
static void dg_ctor(GM_CTX) {
    I2_FN(0x8077F4C0u);
    NV_R(30, R(3));
    BL(0x8077F4DCu, hle___ct__7dBase_cFv);
    R(3) = R(30) + DG_LAYOUT;
    R(4) = DG_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x8077F4F0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = DG_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = DG_STATE_FCT_VT;
    R(7) = DG_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + DG_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + DG_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = DG_SID_FADEINENDWAIT;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x8077F544u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 588, (uint8_t)R(31));
    R(3) = DG_VTABLE2;
    gm_set_u32(R(30) + DG_STATE, R(3));
    R(3) = R(30);
}

/* 0x8077F570: sFState_c<dDrawGame_c>'s destructor (this, flags; vtable 0x80942950) (by use) */
static void dg_state_dtor(GM_CTX) {
    I2_FN(0x8077F570u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8077F598u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8077F5B0: sFStateFct_c<dDrawGame_c>'s destructor (this, flags; vtable 0x80942938) (by use) */
static void dg_stateFct_dtor(GM_CTX) {
    I2_FN(0x8077F5B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8077F5D8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8077F5F0: dStateMgr_c<dDrawGame_c>'s destructor (this, flags; vtable 0x80942908) (by use) */
static void dg_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8077F5F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8077F624u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8077F634u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8077F650: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void dg_sw_dtor(GM_CTX) {
    I2_FN(0x8077F650u);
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
            BL(0x8077F688u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8077F698u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x8077F6C0: dDrawGame_c::dtor (vtable 0x80942888 + 0x48) */
static void dg_dtor(GM_CTX) {
    I2_FN(0x8077F6C0u);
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
                BL(0x8077F700u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + DG_LAYOUT;
    R(4) = -1;
    BL(0x8077F70Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8077F718u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8077F728u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8077F750: dDrawGame_c::create (vtable 0x80942888 + 0x8) */
static void dg_create(GM_CTX) {
    I2_FN(0x8077F750u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 588);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8077F77Cu, hle_fn_2_12040);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = 149;
    gm_set_u8(R(31) + 124, (uint8_t)R(0));
    R(3) = R(31) + DG_LAYOUT;
    BL(0x8077F79Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + DG_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8077F7ACu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(6) = gm_u32(R(31) + 580);
    R(4) = 1;
    R(0) = 0;
    R(3) = 1;
    R(5) = gm_u8(R(6) + 187);
    R(5) = R(5) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(5));
    gm_set_u8(R(31) + 588, (uint8_t)R(4));
    gm_set_u8(R(31) + 589, (uint8_t)R(0));
    gm_set_u8(R(31) + 590, (uint8_t)R(0));
}

/* 0x8077F7F0: the layout: its archive, animations, groups and panes (EmbedLayout_c) (by use) */
static void dg_initLayout(GM_CTX) {
    I2_FN(0x8077F7F0u);
    R(5) = 0;
    NV_R(31, DG_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 168;
    R(3) = R(3) + DG_LAYOUT;
    BL(0x8077F820u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + DG_LAYOUT;
        R(4) = R(31) + 184;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077F84Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + DG_LAYOUT;
        R(4) = R(31) + 80;
        R(5) = 3;
        BL(0x8077F85Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + DG_LAYOUT;
        R(4) = R(31) + 104;
        R(6) = 3;
        R(5) = DG_RO_40F0;
        BL(0x8077F874u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + DG_LAYOUT;
        BL(0x8077F87Cu, hle_CBGetBytesAvailableForRead);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + DG_LAYOUT;
        R(4) = R(31) + 128;
        R(5) = R(30) + 584;
        R(6) = 1;
        BL(0x8077F894u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(30) + DG_LAYOUT;
        R(4) = R(31) + 160;
        R(6) = 102;
        R(5) = DG_RO_4100;
        R(7) = 2;
        BL(0x8077F8B0u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = 1;
    }
}

/* 0x8077F8D0: dDrawGame_c::execute (vtable 0x80942888 + 0x20) */
static void dg_execute(GM_CTX) {
    I2_FN(0x8077F8D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 588);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 590);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8077F90Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + DG_LAYOUT;
            BL(0x8077F914u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + DG_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8077F928u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x8077F930u, hle_fn_2_12200);
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8077F950: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942888 + 0x60) */
static void dg_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077F960: dDrawGame_c::draw (vtable 0x80942888 + 0x2C) */
static void dg_draw(GM_CTX) {
    I2_FN(0x8077F960u);
    R(0) = gm_u8(R(3) + 588);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 590);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x8077F98Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x8077F9A0: dDrawGame_c::doDelete (vtable 0x80942888 + 0x14) */
static void dg_doDelete(GM_CTX) {
    R(3) = R(3) + DG_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8077F9B0: (empty; the execute calls it) (by use) */
static void dg_noopExec(GM_CTX) {
    return;
}

/* 0x8077F9C0: dDrawGame_c::initializeState_FadeInEndWait (its StateID's, sinit) */
static void dg_initializeState_FadeInEndWait(GM_CTX) {
    return;
}

/* 0x8077F9D0: dDrawGame_c::executeState_FadeInEndWait (its StateID's, sinit) */
static void dg_executeState_FadeInEndWait(GM_CTX) {
    I2_FN(0x8077F9D0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(FADER_P);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8077F9FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + DG_STATE);
        R(3) = R(31) + DG_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = DG_SID_ONSTAGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8077FA28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8077FA40: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942888 + 0x68) */
static void dg_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077FA50: dDrawGame_c::finalizeState_FadeInEndWait (its StateID's, sinit) */
static void dg_finalizeState_FadeInEndWait(GM_CTX) {
    return;
}

/* 0x8077FA60: dDrawGame_c::initializeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void dg_initializeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x8077FA60u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + DG_LAYOUT;
    BL(0x8077FA84u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(R(31) + 580);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x8077FAB0: dDrawGame_c::executeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void dg_executeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x8077FAB0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + DG_LAYOUT;
    BL(0x8077FAD0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + DG_STATE);
        R(3) = R(31) + DG_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = DG_SID_DISPENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8077FAF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8077FB10: dDrawGame_c::finalizeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void dg_finalizeState_OnStageAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8077FB20: dDrawGame_c::initializeState_DispEndWait (its StateID's, sinit) */
static void dg_initializeState_DispEndWait(GM_CTX) {
    I2_FN(0x8077FB20u);
    R(4) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + DG_LAYOUT;
    BL(0x8077FB40u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    R(0) = 0;
    gm_set_u32(R(31) + 592, R(0));
}

/* 0x8077FB60: dDrawGame_c::executeState_DispEndWait (its StateID's, sinit) */
static void dg_executeState_DispEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 592);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 592, R(0));
    if (CMPS(R(0), 180) < 0) return;
    { uint32_t ea_ = R(3) + DG_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = DG_SID_EXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077FB8C: (empty; no StateID or vtable here refers to it) (by use) */
static void dg_noop_7fb8c(GM_CTX) {
    return;
}

/* 0x8077FB90: dDrawGame_c::finalizeState_DispEndWait (its StateID's, sinit) */
static void dg_finalizeState_DispEndWait(GM_CTX) {
    R(4) = 1;
    R(3) = R(3) + DG_LAYOUT;
    hle_fn_800C9490(ctx, base); return;
}

/* 0x8077FBA0: dDrawGame_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void dg_initializeState_ExitAnimeEndWait(GM_CTX) {
    R(4) = 2;
    R(5) = 0;
    R(3) = R(3) + DG_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x8077FBB0: dDrawGame_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void dg_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8077FBB0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + DG_LAYOUT;
    BL(0x8077FBD0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + DG_STATE);
        R(3) = R(31) + DG_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = DG_SID_ONSTAGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8077FBF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        R(0) = 0;
        gm_set_u8(R(31) + 589, (uint8_t)R(3));
        gm_set_u8(R(31) + 590, (uint8_t)R(0));
    }
}

/* 0x8077FC20: dDrawGame_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void dg_finalizeState_ExitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8077FC30: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void dg_stateFct_build(GM_CTX) {
    I2_FN(0x8077FC30u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8077FC60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8077FC90: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void dg_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8077FCA0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void dg_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077FCC0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void dg_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077FCE0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void dg_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077FD00: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942888 + 0x5C) */
static void dg_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077FD10: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942888 + 0x64) */
static void dg_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077FD20: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942888 + 0x6C) */
static void dg_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077FD30: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942888 + 0x70) */
static void dg_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077FD40: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942888 + 0x74) */
static void dg_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077FD50: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942888 + 0x78) */
static void dg_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077FD60: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942888 + 0x7C) */
static void dg_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8077FE00: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void dg_sinit(GM_CTX) {
    I2_FN(0x8077FE00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, DG_PROFILE);
    R(3) = R(29) + 552;
    NV_R(27, gm_u32(R(29) + 552));
    R(6) = R(29) + 564;
    R(5) = R(29) + 576;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, DG_BSS_1B48);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 696;
    R(10) = gm_u32(R(29) + 564);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 576);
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
    BL(0x8077FE84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, DG_DATA_2B14);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80780000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 320;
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
    BL(0x8077FEECu, __register_global_object_8076D820);
    R(3) = R(29) + 588;
    R(6) = R(29) + 600;
    R(5) = R(29) + 612;
    NV_R(27, gm_u32(R(29) + 588));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 732;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 600);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 612);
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
    BL(0x8077FF4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 320;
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
    BL(0x8077FFA8u, __register_global_object_8076D820);
    R(3) = R(29) + 624;
    R(6) = R(29) + 636;
    R(5) = R(29) + 648;
    NV_R(27, gm_u32(R(29) + 624));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 776;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 636);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 648);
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
    BL(0x80780008u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 320;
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
    BL(0x80780064u, __register_global_object_8076D820);
    R(3) = R(29) + 660;
    R(6) = R(29) + 672;
    R(5) = R(29) + 684;
    NV_R(27, gm_u32(R(29) + 660));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 812;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 672);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 684);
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
    BL(0x807800C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 320;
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
    BL(0x80780120u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x80780230: the profile's build (EASY_PAIRING): new dEasyPairing_c */
static void ep_build(GM_CTX) {
    I2_FN(0x80780230u);
    R(3) = 684;
    BL(0x80780244u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80780250u, hle_fn_2_12AB0);
    }
}

/* 0x80780260: dEasyPairing_c::dEasyPairing_c (by use: the build's constructor, the vtable 0x80942DD0) */
static void ep_ctor(GM_CTX) {
    I2_FN(0x80780260u);
    NV_R(30, R(3));
    BL(0x8078027Cu, hle___ct__7dBase_cFv);
    R(3) = R(30) + EP_LAYOUT;
    R(4) = EP_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80780290u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = EP_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = EP_STATE_FCT_VT;
    R(7) = EP_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + EP_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + EP_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = EP_SID_DISPWAIT;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x807802E4u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 632, (uint8_t)R(31));
    R(3) = EP_VTABLE2;
    gm_set_u32(R(30) + EP_STATE, R(3));
    R(3) = R(30);
}

/* 0x80780310: sFState_c<dEasyPairing_c>'s destructor (this, flags; vtable 0x80942E98) (by use) */
static void ep_state_dtor(GM_CTX) {
    I2_FN(0x80780310u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80780338u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80780350: sFStateFct_c<dEasyPairing_c>'s destructor (this, flags; vtable 0x80942E80) (by use) */
static void ep_stateFct_dtor(GM_CTX) {
    I2_FN(0x80780350u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80780378u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80780390: dStateMgr_c<dEasyPairing_c>'s destructor (this, flags; vtable 0x80942E50) (by use) */
static void ep_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80780390u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807803C4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807803D4u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x807803F0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void ep_sw_dtor(GM_CTX) {
    I2_FN(0x807803F0u);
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
            BL(0x80780428u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80780438u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x80780460: dEasyPairing_c::dtor (vtable 0x80942DD0 + 0x48) */
static void ep_dtor(GM_CTX) {
    I2_FN(0x80780460u);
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
                BL(0x807804A0u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + EP_LAYOUT;
    R(4) = -1;
    BL(0x807804ACu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x807804B8u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807804C8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807804F0: dEasyPairing_c::create (vtable 0x80942DD0 + 0x8) */
static void ep_create(GM_CTX) {
    I2_FN(0x807804F0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8078051Cu, hle_fn_2_12DD0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(7) = gm_u32(R(31) + 580);
    R(5) = 150;
    R(4) = 1;
    R(0) = 0;
    R(6) = gm_u8(R(7) + 187);
    R(3) = 1;
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    gm_set_u8(R(31) + 124, (uint8_t)R(5));
    gm_set_u8(R(31) + 632, (uint8_t)R(4));
    gm_set_u8(R(31) + 633, (uint8_t)R(0));
    gm_set_u8(R(31) + 634, (uint8_t)R(0));
    gm_set_u8(R(31) + 635, (uint8_t)R(0));
}

/* 0x80780580: the layout: its archive, animations, groups and pictures (EmbedLayout_c) (by use) */
static void ep_initLayout(GM_CTX) {
    I2_FN(0x80780580u);
    R(5) = 0;
    NV_R(31, EP_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 592;
    R(3) = R(3) + EP_LAYOUT;
    BL(0x807805B0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + EP_LAYOUT;
        R(4) = R(31) + 620;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807805DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + EP_LAYOUT;
        R(4) = R(31) + 136;
        R(5) = 4;
        BL(0x807805ECu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + EP_LAYOUT;
        R(4) = R(31) + 280;
        R(6) = 10;
        R(5) = EP_RO_4108;
        BL(0x80780604u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + EP_LAYOUT;
        BL(0x8078060Cu, hle_CBGetBytesAvailableForRead);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + EP_LAYOUT;
        R(4) = R(31) + 464;
        R(5) = R(30) + 584;
        R(6) = 12;
        BL(0x80780624u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + EP_LAYOUT;
        R(4) = R(31) + 572;
        R(6) = 2;
        R(5) = EP_RO_4130;
        R(7) = 5;
        BL(0x80780640u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = 1;
    }
}

/* 0x80780660: dEasyPairing_c::preExecute (vtable 0x80942DD0 + 0x24) */
static void ep_preExecute(GM_CTX) {
    I2_FN(0x80780660u);
    BL(0x80780670u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = -1;
    BL(0x80780688u, hle_isGameStop__8dGameComFUl);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    BL(0x8078069Cu, hle__Z20CheckIfWeCantDoStuffv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    BL(0x807806B0u, hle_GetInstance__Q26dReset8Manage_cFv);
    R(6) = gm_u32(R(3) + 12);
    R(5) = 1;
    R(4) = 1;
    if (CMPS(R(6), 1) != 0) {
        R(0) = gm_u32(R(3) + 8);
        if (CMPS(R(0), 1) != 0) {
            R(4) = 0;
        }
    }
    if (CMPS(R(4), 0) == 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 5);
        R(4) = 0;
        int skip_2 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 8);
            if (CMPS(R(0), 5) != 0) skip_2 = 1;
        }
        if (!skip_2) {
            R(4) = 1;
        }
        if (CMPS(R(4), 0) == 0) {
            R(5) = 0;
        }
    }
    if (CMPS(R(5), 0) == 0) {
        BL(0x80780710u, hle_GetInstance__Q26dReset8Manage_cFv);
        BL(0x80780714u, hle_IsFaderBlank__Q26dReset8Manage_cCFv);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80780740: dEasyPairing_c::execute (vtable 0x80942DD0 + 0x20) */
static void ep_execute(GM_CTX) {
    I2_FN(0x80780740u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 633);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 635);
        if (CMPS(R(0), 0) != 0) {
            R(0) = 0;
            gm_set_u8(R(3) + 635, (uint8_t)R(0));
            R(4) = 0x80990000u;
            { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(4) + 7384;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8078078Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(12) = gm_u32(R(31) + EP_STATE);
        R(3) = R(31) + EP_STATE;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807807A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + EP_LAYOUT;
        BL(0x807807A8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 120);
        R(3) = R(31) + EP_LAYOUT;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807807BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807807E0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942DD0 + 0x68) */
static void ep_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807807F0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942DD0 + 0x60) */
static void ep_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80780800: dEasyPairing_c::draw (vtable 0x80942DD0 + 0x2C) */
static void ep_draw(GM_CTX) {
    I2_FN(0x80780800u);
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 633);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x8078082Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80780840: dEasyPairing_c::doDelete (vtable 0x80942DD0 + 0x14) */
static void ep_doDelete(GM_CTX) {
    I2_FN(0x80780840u);
    R(3) = R(3) + EP_LAYOUT;
    BL(0x80780854u, hle_free__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80780868u, hle_GetInstance__Q24dHbm8Manage_cFv);
        R(0) = gm_u32(R(3) + 472);
        R(0) = R(0) & 0xFFFFFFBFu;
        gm_set_u32(R(3) + 472, R(0));
        R(3) = 1;
    }
}

/* 0x80780890: probably the remotes (dRemoconMng_c's four, their vtable + 40): which are connected (by use) */
static void ep_checkRemotes(GM_CTX) {
    I2_FN(0x80780890u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(26, R(3));
    NV_R(25, 0);
    NV_R(27, 0);
    NV_R(28, 0x80430000u);
    NV_R(29, 0x80370000u);
    NV_R(31, 3);
    NV_R(30, 1);
    for (;;) {
        R(0) = gm_u32(R(28) - 24536);
        R(3) = R(0) + R(27);
        R(3) = gm_u32(R(3) + 4);
        { uint32_t ea_ = R(3) + 92; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807808DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(29) + 6256;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807808F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_3 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(26) + 636);
            if (CMPS(R(0), 0) != 0) {
                skip_3 = 1;
            }
            if (!skip_3) {
                gm_set_u32(R(26) + 636, R(30));
                skip_3 = 1;
            }
        }
        if (!skip_3) {
            R(0) = gm_u32(R(26) + 636);
            if (CMPS(R(0), 2) == 0) {
                gm_set_u32(R(26) + 636, R(31));
            }
        }
        NV_R(25, R(25) + 1);
        NV_R(26, R(26) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
        NV_R(27, R(27) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80780950: probably the remotes' pictures' animations by their state (+ 500) (by use) */
static void ep_setRemoteAnms(GM_CTX) {
    I2_FN(0x80780950u);
    R(6) = 0x80930000u;
    R(7) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(5) = EP_RO_4148;
    R(0) = 4;
    LFS(31, F_0_4158);
    R(6) = 0;
    NV_R(31, R(3));
    R(4) = R(31);
    NV_R(30, gm_u32(R(5) + R(7)));
    ctx->ctr = R(0);
    for (;;) {
        R(5) = gm_u32(R(4) + 668);
        R(0) = R(5) - 1;
        if (CMPU(R(0), 0x3u) <= 0) {
            R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
            R(5) = gm_u32(R(3) + 500);
            R(4) = R(3) + R(0);
            R(0) = gm_u32(R(4) + 668);
            R(0) = ((int32_t)R(0) * 40);
            R(4) = gm_u32(R(5) + R(0));
            LFS(31, R(4) + 8);
        } else {
            R(4) = R(4) + 4;
            R(6) = R(6) + 1;
            ctx->ctr--;
            if ((ctx->ctr != 0)) { GM_LOOP(); continue; }
        }
        R(5) = R(3) + R(7);
        R(4) = R(30);
        gm_set_u32(R(5) + 668, R(30));
        R(3) = R(3) + 112;
        BL(0x807809E8u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        R(0) = ((int32_t)R(30) * 40);
        R(3) = gm_u32(R(31) + 500);
        FU(1) = FU(31);
        NV_R(31, R(3) + R(0));
        R(3) = gm_u32(R(3) + R(0));
        BL(0x80780A00u, hle_fn_801637D0);
        R(3) = R(31);
        BL(0x80780A08u, hle_fn_801644D0);
        return;
    }
}

/* 0x80780A30: dEasyPairing_c::initializeState_DispWait (its StateID's, sinit) */
static void ep_initializeState_DispWait(GM_CTX) {
    return;
}

/* 0x80780A40: dEasyPairing_c::executeState_DispWait (its StateID's, sinit) */
static void ep_executeState_DispWait(GM_CTX) {
    I2_FN(0x80780A40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, R(3));
    BL(0x80780A5Cu, hle_GetInstance__Q24dHbm8Manage_cFv);
    R(0) = gm_u32(R(3) + 472);
    R(0) = R(0) | 0x40u;
    gm_set_u32(R(3) + 472, R(0));
    R(3) = R(31) + EP_LAYOUT;
    BL(0x80780A70u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + EP_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x80780A80u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(5) = gm_u32(R(31) + 580);
    NV_R(28, 0);
    R(0) = 10;
    R(3) = R(31);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    gm_set_u32(R(31) + 636, R(28));
    gm_set_u32(R(31) + 652, R(0));
    gm_set_u32(R(31) + 668, R(0));
    gm_set_u32(R(31) + 640, R(28));
    gm_set_u32(R(31) + 656, R(0));
    gm_set_u32(R(31) + 672, R(0));
    gm_set_u32(R(31) + 644, R(28));
    gm_set_u32(R(31) + 660, R(0));
    gm_set_u32(R(31) + 676, R(0));
    gm_set_u32(R(31) + 648, R(28));
    gm_set_u32(R(31) + 664, R(0));
    gm_set_u32(R(31) + 680, R(0));
    BL(0x80780AD4u, hle_fn_2_130E0);
    NV_R(27, R(31));
    NV_R(26, 0);
    NV_R(29, 2);
    NV_R(30, 255);
    for (;;) {
        R(0) = gm_u32(R(27) + 636);
        if (CMPS(R(0), 1) == 0) {
            gm_set_u32(R(27) + 636, R(29));
            R(3) = R(31) + EP_LAYOUT;
            R(4) = R(26) + 1;
            R(5) = 0;
            R(6) = gm_u32(R(27) + 584);
            R(0) = gm_u8(R(6) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(6) + 187, (uint8_t)R(0));
            R(6) = gm_u32(R(27) + 600);
            gm_set_u8(R(6) + 184, (uint8_t)R(30));
            BL(0x80780B1Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        } else {
            gm_set_u32(R(27) + 636, R(28));
            R(3) = R(31) + EP_LAYOUT;
            R(4) = R(26) + 1;
            R(5) = gm_u32(R(27) + 584);
            R(0) = gm_u8(R(5) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(5) + 187, (uint8_t)R(0));
            R(5) = gm_u32(R(27) + 600);
            gm_set_u8(R(5) + 184, (uint8_t)R(28));
            BL(0x80780B4Cu, hle_fn_800C9490);
            R(3) = R(31) + EP_LAYOUT;
            R(4) = R(26) + 5;
            R(5) = 0;
            BL(0x80780B5Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        }
        NV_R(26, R(26) + 1);
        NV_R(27, R(27) + 4);
        if (CMPS(R(26), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u8(R(31) + 634, (uint8_t)R(0));
    R(3) = 0x80430000u;
    R(4) = 131;
    gm_set_u8(R(31) + 635, (uint8_t)R(0));
    R(5) = 1;
    R(3) = gm_u32(R(3) - 23416);
    BL(0x80780B8Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(12) = gm_u32(R(31) + EP_STATE);
    R(3) = R(31) + EP_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = EP_SID_OPENANIMEENDWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80780BA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 32;
}

/* 0x80780BC0: dEasyPairing_c::finalizeState_DispWait (its StateID's, sinit) */
static void ep_finalizeState_DispWait(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 1;
    R(3) = gm_u32(R(3) - 24708);
    gm_set_u8(R(3) + 2907, (uint8_t)R(0));
}

/* 0x80780BE0: dEasyPairing_c::initializeState_OpenAnimeEndWait (its StateID's, sinit) */
static void ep_initializeState_OpenAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80780BF0: dEasyPairing_c::executeState_OpenAnimeEndWait (its StateID's, sinit) */
static void ep_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x80780BF0u);
    NV_R(29, R(3));
    BL(0x80780C10u, hle_fn_2_130E0);
    R(3) = R(29) + EP_LAYOUT;
    R(4) = -1;
    BL(0x80780C1Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        NV_R(31, R(29));
        NV_R(30, 0);
        for (;;) {
            R(0) = gm_u32(R(31) + 636);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(29);
                R(4) = R(30);
                BL(0x80780C44u, hle_fn_2_131A0);
            }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 4);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
        R(12) = gm_u32(R(29) + EP_STATE);
        R(3) = R(29) + EP_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = EP_SID_STARTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80780C70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80780C90: dEasyPairing_c::finalizeState_OpenAnimeEndWait (its StateID's, sinit) */
static void ep_finalizeState_OpenAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80780CA0: dEasyPairing_c::initializeState_StartWait (its StateID's, sinit) */
static void ep_initializeState_StartWait(GM_CTX) {
    return;
}

/* 0x80780CB0: dEasyPairing_c::executeState_StartWait (its StateID's, sinit) */
static void ep_executeState_StartWait(GM_CTX) {
    I2_FN(0x80780CB0u);
    NV_R(31, R(3));
    BL(0x80780CC8u, fn_801DFAC0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        R(0) = 0;
        gm_set_u8(R(31) + 634, (uint8_t)R(3));
        R(3) = R(31) + EP_STATE;
        gm_set_u8(R(31) + 635, (uint8_t)R(0));
        R(4) = EP_SID_KEYWAIT;
        R(12) = gm_u32(R(31) + EP_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80780CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80780D10: dEasyPairing_c::finalizeState_StartWait (its StateID's, sinit) */
static void ep_finalizeState_StartWait(GM_CTX) {
    return;
}

/* 0x80780D20: dEasyPairing_c::initializeState_keyWait (its StateID's, sinit) */
static void ep_initializeState_keyWait(GM_CTX) {
    return;
}

/* 0x80780D30: dEasyPairing_c::finalizeState_keyWait (its StateID's, sinit) */
static void ep_finalizeState_keyWait(GM_CTX) {
    return;
}

/* 0x80780D40: dEasyPairing_c::executeState_keyWait (its StateID's, sinit) */
static void ep_executeState_keyWait(GM_CTX) {
    I2_FN(0x80780D40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(30, R(3));
    BL(0x80780D5Cu, hle_fn_2_130E0);
    NV_R(25, R(30));
    NV_R(24, EP_RO_4160);
    NV_R(23, 0);
    NV_R(31, 0);
    NV_R(29, 0x80430000u);
    NV_R(27, 10);
    NV_R(26, 2);
    NV_R(28, 0);
    for (;;) {
        R(0) = gm_u32(R(25) + 636);
        if (CMPS(R(0), 1) == 0) {
            gm_set_u32(R(25) + 636, R(26));
            R(4) = gm_u32(R(25) + 668);
            if (CMPS(R(4), 10) != 0) {
                R(3) = R(30) + EP_LAYOUT;
                BL(0x80780DA4u, hle_fn_800C9490);
                gm_set_u32(R(25) + 668, R(27));
            }
            R(3) = gm_u32(R(25) + 616);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            R(0) = gm_u32(R(24) + 0);
            gm_set_u8(R(3) + 184, (uint8_t)R(28));
            gm_set_u32(R(25) + 652, R(0));
            int skip_4 = 0;
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(29) - 23416);
                R(4) = 134;
                R(5) = 1;
                BL(0x80780DD0u, hle_startSystemSe__11SndAudioMgrFUiUl);
                R(3) = R(31);
                BL(0x80780DD8u, hle_getRemotePlayer__6dAudioFi);
                R(5) = R(3);
                R(3) = gm_u32(R(29) - 23416);
                R(4) = 135;
                BL(0x80780DE8u, hle_startSystemSe__11SndAudioMgrFUiUl);
                skip_4 = 1;
            }
            if (!skip_4) {
                if (CMPS(R(31), 1) == 0) {
                    R(3) = gm_u32(R(29) - 23416);
                    R(4) = 136;
                    R(5) = 1;
                    BL(0x80780E04u, hle_startSystemSe__11SndAudioMgrFUiUl);
                    R(3) = R(31);
                    BL(0x80780E0Cu, hle_getRemotePlayer__6dAudioFi);
                    R(5) = R(3);
                    R(3) = gm_u32(R(29) - 23416);
                    R(4) = 137;
                    BL(0x80780E1Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
                    skip_4 = 1;
                }
                if (!skip_4) {
                    if (CMPS(R(31), 2) == 0) {
                        R(3) = gm_u32(R(29) - 23416);
                        R(4) = 138;
                        R(5) = 1;
                        BL(0x80780E38u, hle_startSystemSe__11SndAudioMgrFUiUl);
                        R(3) = R(31);
                        BL(0x80780E40u, hle_getRemotePlayer__6dAudioFi);
                        R(5) = R(3);
                        R(3) = gm_u32(R(29) - 23416);
                        R(4) = 139;
                        BL(0x80780E50u, hle_startSystemSe__11SndAudioMgrFUiUl);
                        skip_4 = 1;
                    }
                    if (!skip_4) {
                        R(3) = gm_u32(R(29) - 23416);
                        R(4) = 140;
                        R(5) = 1;
                        BL(0x80780E64u, hle_startSystemSe__11SndAudioMgrFUiUl);
                        R(3) = R(31);
                        BL(0x80780E6Cu, hle_getRemotePlayer__6dAudioFi);
                        R(5) = R(3);
                        R(3) = gm_u32(R(29) - 23416);
                        R(4) = 141;
                        BL(0x80780E7Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
                    }
                }
            }
            R(4) = gm_u32(R(25) + 652);
            R(3) = R(30) + EP_LAYOUT;
            R(5) = 0;
            BL(0x80780E8Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            NV_R(23, 1);
        } else {
            R(4) = gm_u32(R(25) + 652);
            R(0) = R(4) - 5;
            if (CMPU(R(0), 0x3u) <= 0) {
                R(3) = R(30) + EP_LAYOUT;
                BL(0x80780EACu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(23, 1);
                } else {
                    gm_set_u32(R(25) + 652, R(27));
                }
            }
            R(0) = gm_u32(R(25) + 636);
            if (CMPS(R(0), 3) == 0) {
                R(4) = gm_u32(R(25) + 652);
                if (CMPS(R(4), 10) != 0) {
                    R(3) = R(30) + EP_LAYOUT;
                    BL(0x80780EE0u, hle_fn_800C9490);
                }
                gm_set_u32(R(25) + 636, R(28));
                R(3) = R(30);
                R(4) = R(31);
                BL(0x80780EF0u, hle_fn_2_131A0);
                R(4) = gm_u32(R(24) + 0);
                R(3) = R(30) + EP_LAYOUT;
                gm_set_u32(R(25) + 652, R(4));
                R(5) = 1;
                BL(0x80780F04u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
                R(3) = gm_u32(R(25) + 584);
                NV_R(23, 1);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
            }
        }
        NV_R(31, R(31) + 1);
        NV_R(24, R(24) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
        NV_R(25, R(25) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    if (CMPS(R(23), 0) == 0) {
        R(4) = 0x80430000u;
        R(3) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(3) = gm_u32(R(3) - 24752);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u32(R(3) + 28);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + EP_STATE);
            R(3) = R(30) + EP_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = EP_SID_STOPSTARTWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x80780F7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(11) = sp + 48;
}

/* 0x80780FA0: dEasyPairing_c::initializeState_StopStartWait (its StateID's, sinit) */
static void ep_initializeState_StopStartWait(GM_CTX) {
    return;
}

/* 0x80780FB0: dEasyPairing_c::executeState_StopStartWait (its StateID's, sinit) */
static void ep_executeState_StopStartWait(GM_CTX) {
    I2_FN(0x80780FB0u);
    NV_R(31, R(3));
    BL(0x80780FC8u, fn_801DFAD0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + EP_STATE);
        R(3) = R(31) + EP_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = EP_SID_STOPENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80780FECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80781000: dEasyPairing_c::finalizeState_StopStartWait (its StateID's, sinit) */
static void ep_finalizeState_StopStartWait(GM_CTX) {
    return;
}

/* 0x80781010: dEasyPairing_c::initializeState_StopEndWait (its StateID's, sinit) */
static void ep_initializeState_StopEndWait(GM_CTX) {
    return;
}

/* 0x80781020: dEasyPairing_c::executeState_StopEndWait (its StateID's, sinit) */
static void ep_executeState_StopEndWait(GM_CTX) {
    I2_FN(0x80781020u);
    NV_R(31, R(3));
    BL(0x80781038u, fn_801DFB30);
    if (CMPS(R(3), 3) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 634, (uint8_t)R(0));
        R(3) = R(31) + EP_STATE;
        R(12) = gm_u32(R(31) + EP_STATE);
        R(4) = EP_SID_EXITANIMEENDWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80781064u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80781080: dEasyPairing_c::finalizeState_StopEndWait (its StateID's, sinit) */
static void ep_finalizeState_StopEndWait(GM_CTX) {
    return;
}

/* 0x80781090: dEasyPairing_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ep_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80781090u);
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 132;
    BL(0x807810B8u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = R(31) + EP_LAYOUT;
    BL(0x807810C0u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + EP_LAYOUT;
    R(4) = 9;
    R(5) = 0;
    BL(0x807810D0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x807810F0: dEasyPairing_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ep_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x807810F0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + EP_LAYOUT;
    BL(0x80781110u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        BL(0x8078111Cu, hle_GetInstance__Q24dHbm8Manage_cFv);
        R(5) = gm_u32(R(3) + 472);
        R(0) = 0;
        R(5) = R(5) & 0xFFFFFFBFu;
        gm_set_u32(R(3) + 472, R(5));
        R(3) = R(31) + EP_STATE;
        R(4) = EP_SID_DISPWAIT;
        gm_set_u8(R(31) + 633, (uint8_t)R(0));
        R(5) = gm_u32(R(31) + 580);
        R(0) = gm_u8(R(5) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(5) + 187, (uint8_t)R(0));
        R(12) = gm_u32(R(31) + EP_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8078115Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80781170: dEasyPairing_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ep_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 0;
    R(3) = gm_u32(R(3) - 24708);
    gm_set_u8(R(3) + 2907, (uint8_t)R(0));
}

/* 0x80781190: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942DD0 + 0x5C) */
static void ep_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807811A0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942DD0 + 0x64) */
static void ep_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807811B0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void ep_stateFct_build(GM_CTX) {
    I2_FN(0x807811B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807811E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80781210: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void ep_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80781220: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void ep_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80781240: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void ep_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80781260: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void ep_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80781280: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942DD0 + 0x6C) */
static void ep_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80781290: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942DD0 + 0x70) */
static void ep_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807812A0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942DD0 + 0x74) */
static void ep_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807812B0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942DD0 + 0x78) */
static void ep_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807812C0: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80942DD0 + 0x7C) */
static void ep_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80781360: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ep_sinit(GM_CTX) {
    I2_FN(0x80781360u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    NV_R(29, EP_PROFILE);
    R(3) = R(29) + 1000;
    NV_R(27, gm_u32(R(29) + 1000));
    R(6) = R(29) + 1012;
    R(5) = R(29) + 1024;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EP_BSS_1C48);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1252;
    R(10) = gm_u32(R(29) + 1012);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1024);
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
    BL(0x807813E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, EP_DATA_3138);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x80780000u);
    R(11) = gm_u32(sp + 256);
    R(4) = R(31) + 6352;
    R(10) = gm_u32(sp + 236);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x8078144Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1036;
    R(6) = R(29) + 1048;
    R(5) = R(29) + 1060;
    NV_R(27, gm_u32(R(29) + 1036));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1288;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1048);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1060);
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
    BL(0x807814ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 6352;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x80781508u, __register_global_object_8076D820);
    R(3) = R(29) + 1072;
    R(6) = R(29) + 1084;
    R(5) = R(29) + 1096;
    NV_R(27, gm_u32(R(29) + 1072));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1332;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1084);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1096);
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
    BL(0x80781568u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 6352;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x807815C4u, __register_global_object_8076D820);
    R(3) = R(29) + 1108;
    R(6) = R(29) + 1120;
    R(5) = R(29) + 1132;
    NV_R(27, gm_u32(R(29) + 1108));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1368;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1120);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1132);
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
    BL(0x80781624u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 6352;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x80781680u, __register_global_object_8076D820);
    R(3) = R(29) + 1144;
    R(6) = R(29) + 1156;
    R(5) = R(29) + 1168;
    NV_R(27, gm_u32(R(29) + 1144));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1400;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1156);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1168);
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
    BL(0x807816E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 6352;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x8078173Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1180;
    R(6) = R(29) + 1192;
    R(5) = R(29) + 1204;
    NV_R(27, gm_u32(R(29) + 1180));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1440;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1192);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1204);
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
    BL(0x8078179Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 6352;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x807817F8u, __register_global_object_8076D820);
    R(3) = R(29) + 1216;
    R(6) = R(29) + 1228;
    R(5) = R(29) + 1240;
    NV_R(27, gm_u32(R(29) + 1216));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1476;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1228);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1240);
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
    BL(0x80781858u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 6352;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 384;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 400, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807818B4u, __register_global_object_8076D820);
    R(11) = sp + 288;
}

/* 0x807819C0: the profile's build (EVENT_OPENING_TITLE): new dEventOpeningTitle_c */
static void eo_build(GM_CTX) {
    I2_FN(0x807819C0u);
    R(3) = 632;
    BL(0x807819D4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807819E0u, hle_fn_2_14240);
    }
}

/* 0x807819F0: dEventOpeningTitle_c::dEventOpeningTitle_c (by use: the build's constructor, the vtable 0x809432D0) */
static void eo_ctor(GM_CTX) {
    I2_FN(0x807819F0u);
    NV_R(30, R(3));
    BL(0x80781A0Cu, hle___ct__7dBase_cFv);
    R(3) = R(30) + EO_LAYOUT;
    R(4) = EO_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80781A20u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = EO_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = EO_STATE_FCT_VT;
    R(7) = EO_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + EO_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + EO_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = EO_SID_WIPEOUTENDWAIT;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x80781A74u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 628, (uint8_t)R(31));
    R(3) = EO_VTABLE2;
    gm_set_u32(R(30) + EO_STATE, R(3));
    R(3) = R(30);
    gm_set_u8(R(30) + 630, (uint8_t)R(31));
}

/* 0x80781AB0: sFState_c<dEventOpeningTitle_c>'s destructor (this, flags; vtable 0x80943398) (by use) */
static void eo_state_dtor(GM_CTX) {
    I2_FN(0x80781AB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80781AD8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80781AF0: sFStateFct_c<dEventOpeningTitle_c>'s destructor (this, flags; vtable 0x80943380) (by use) */
static void eo_stateFct_dtor(GM_CTX) {
    I2_FN(0x80781AF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80781B18u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80781B30: dStateMgr_c<dEventOpeningTitle_c>'s destructor (this, flags; vtable 0x80943350) (by use) */
static void eo_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80781B30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80781B64u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80781B74u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80781B90: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void eo_sw_dtor(GM_CTX) {
    I2_FN(0x80781B90u);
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
            BL(0x80781BC8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80781BD8u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x80781C00: dEventOpeningTitle_c::dtor (vtable 0x809432D0 + 0x48) */
static void eo_dtor(GM_CTX) {
    I2_FN(0x80781C00u);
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
                BL(0x80781C40u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + EO_LAYOUT;
    R(4) = -1;
    BL(0x80781C4Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80781C58u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80781C68u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80781C90: dEventOpeningTitle_c::create (vtable 0x809432D0 + 0x8) */
static void eo_create(GM_CTX) {
    I2_FN(0x80781C90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 628);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x80781CBCu, hle_fn_2_14590);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(7) = gm_u32(R(31) + 584);
    R(5) = 148;
    R(4) = 1;
    R(0) = 0;
    R(6) = gm_u8(R(7) + 187);
    R(3) = sp + 8;
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    R(7) = gm_u32(R(31) + 580);
    R(6) = gm_u8(R(7) + 187);
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    gm_set_u8(R(31) + 124, (uint8_t)R(5));
    gm_set_u8(R(31) + 628, (uint8_t)R(4));
    gm_set_u8(R(31) + 629, (uint8_t)R(0));
    BL(0x80781D0Cu, hle_DispSizeScale__8dGameComFRQ34nw4r4math4VEC2);
    R(4) = gm_u32(R(31) + 588);
    R(3) = 1;
    LFS(0, sp + 8);
    STFS(R(4) + 68, 0);
    LFS(0, sp + 12);
    STFS(R(4) + 72, 0);
}

/* 0x80781D40: the layout: its animations, groups, text boxes and language strings (EmbedLayout_c) (by use) */
static void eo_initLayout(GM_CTX) {
    I2_FN(0x80781D40u);
    NV_R(31, EO_PROFILE);
    NV_R(30, EO_RO_4170);
    R(4) = R(31) + 288;
    NV_R(29, R(3));
    R(3) = R(3) + EO_LAYOUT;
    BL(0x80781D78u, hle_fn_800C8CC0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(29) + 120);
        R(3) = R(29) + EO_LAYOUT;
        R(4) = R(31) + 320;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80781DA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(29) + EO_LAYOUT;
        R(4) = R(31) + 152;
        R(5) = 4;
        BL(0x80781DB4u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(29) + EO_LAYOUT;
        R(4) = R(31) + 192;
        R(5) = R(30) + 0;
        R(6) = 4;
        BL(0x80781DC8u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(29) + EO_LAYOUT;
        BL(0x80781DD0u, hle_CBGetBytesAvailableForRead);
        gm_set_u32(R(29) + 580, R(3));
        R(3) = R(29) + EO_LAYOUT;
        R(4) = R(31) + 224;
        R(5) = R(29) + 584;
        R(6) = 1;
        BL(0x80781DE8u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = R(29) + EO_LAYOUT;
        R(4) = R(31) + 244;
        R(5) = R(30) + 16;
        R(6) = 1001;
        R(7) = 1;
        BL(0x80781E00u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(29) + EO_LAYOUT;
        R(4) = R(31) + 260;
        R(5) = R(30) + 20;
        R(6) = 50;
        R(7) = 1;
        BL(0x80781E18u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(29) + EO_LAYOUT;
        R(4) = R(31) + 284;
        R(5) = R(29) + 588;
        R(6) = 1;
        BL(0x80781E2Cu, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = 1;
    }
}

/* 0x80781E50: dEventOpeningTitle_c::execute (vtable 0x809432D0 + 0x20) */
static void eo_execute(GM_CTX) {
    I2_FN(0x80781E50u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(FADER_P);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80781E7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(31) + 628);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    if (CMPS(R(0), 3) == 0) {
        R(3) = 0x80430000u;
        R(4) = 32543;
        R(3) = gm_u32(R(3) - 23448);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x80781ECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x80781F20u, hle_fn_2_14800);
            R(3) = 1;
            return;
        }
        R(0) = 1;
        gm_set_u8(R(31) + 630, (uint8_t)R(0));
        R(3) = R(31);
        BL(0x80781EE4u, hle_fn_2_14BD0);
        R(3) = R(31);
        BL(0x80781F20u, hle_fn_2_14800);
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(31) + EO_STATE);
    R(3) = R(31) + EO_STATE;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80781EFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + EO_LAYOUT;
    BL(0x80781F04u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + 120);
    R(3) = R(31) + EO_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80781F18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80781F20u, hle_fn_2_14800);
    R(3) = 1;
}

/* 0x80781F40: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809432D0 + 0x60) */
static void eo_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80781F50: dEventOpeningTitle_c::draw (vtable 0x809432D0 + 0x2C) */
static void eo_draw(GM_CTX) {
    I2_FN(0x80781F50u);
    R(0) = gm_u8(R(3) + 628);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 629);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 0x80430000u;
            R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
            if (CMPS(R(0), 2) == 0) {
                R(3) = R(3) + 112;
                BL(0x80781F8Cu, hle_fn_80006EA0);
            }
        }
    }
    R(3) = 1;
}

/* 0x80781FA0: dEventOpeningTitle_c::doDelete (vtable 0x809432D0 + 0x14) */
static void eo_doDelete(GM_CTX) {
    R(3) = R(3) + EO_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* ---- the addresses the functions below use (names from the symbols; constants by value) */
#define DSCSTAGE_C_M_EXEFRAME       0x8042A200u /* m_exeFrame__10dScStage_c */
#define D_8042A1F4                  0x8042A1F4u /* (sbss, by use) */

/* 0x80781FB0: dEventOpeningTitle_c: (by use) the title left alone: after 900 frames (mode 2) the demo or a restart of the title, after 2400 (mode 3) the title again */
static void eot_titleTimeout(GM_CTX) {
    R(0) = gm_u8(R(3) + 630);
    if (CMPS(R(0), 0) != 0) {
        return;
    } else {
        R(3) = 0x80430000u;
        R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
        if (CMPS(R(0), 2) != 0) {
            if (CMPS(R(0), 3) != 0) {
                return;
            } else {
                R(3) = 0x80430000u;
                R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
                cr_cmp_u(ctx, 0, R(0), 0x960u);
                if (!CR_BIT(ctx, 1)) {
                    return;
                } else {
                    R(3) = 0;
                    R(4) = 0;
                    hle_startTitle__17dScRestartCrsin_cFUcb(ctx, base);
                    return;
                }
            }
        } else {
            R(3) = 0x80430000u;
            R(0) = gm_u32(DSCSTAGE_C_M_EXEFRAME);
            cr_cmp_u(ctx, 0, R(0), 0x384u);
            if (!CR_BIT(ctx, 1)) {
                return;
            } else {
                R(3) = gm_u32(D_8042A1F4);
                R(0) = rotl32(R(3), 30) & 0xC0000000u;
                R(3) = rotl32(R(3), 1) & 0x1u;
                R(0) = R(0) - R(3);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFFu;
                R(0) = R(0) + R(3);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 8;
                    R(4) = 1;
                    R(5) = 2;
                    R(6) = 0;
                    hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e(ctx, base);
                    return;
                } else {
                    R(3) = 1;
                    R(4) = 0;
                    hle_startTitle__17dScRestartCrsin_cFUcb(ctx, base);
                    return;
                }
            }
        }
    }
}

/* 0x80782040: (empty; no StateID or vtable here refers to it) (by use) */
static void eo_noop_82040(GM_CTX) {
    return;
}

/* 0x80782050: dEventOpeningTitle_c::initializeState_WipeOutEndWait (its StateID's, sinit) */
static void eo_initializeState_WipeOutEndWait(GM_CTX) {
    R(3) = R(3) + EO_LAYOUT;
    hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80782060: dEventOpeningTitle_c::executeState_WipeOutEndWait (its StateID's, sinit) */
static void eo_executeState_WipeOutEndWait(GM_CTX) {
    I2_FN(0x80782060u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(FADER_P);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8078208Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + EO_STATE);
        R(3) = R(31) + EO_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = EO_SID_OPENANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807820B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807820D0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809432D0 + 0x68) */
static void eo_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807820E0: dEventOpeningTitle_c::finalizeState_WipeOutEndWait (its StateID's, sinit) */
static void eo_finalizeState_WipeOutEndWait(GM_CTX) {
    return;
}

/* 0x807820F0: dEventOpeningTitle_c::initializeState_OpenAnimeEndWait (its StateID's, sinit) */
static void eo_initializeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x807820F0u);
    R(4) = 3;
    R(5) = 0;
    R(0) = 1;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 629, (uint8_t)R(0));
    R(6) = gm_u32(R(3) + 580);
    R(3) = R(3) + EO_LAYOUT;
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    BL(0x80782130u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + EO_LAYOUT;
    BL(0x80782138u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + 120);
    R(3) = R(31) + EO_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8078214Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + EO_LAYOUT;
    R(4) = 1;
    R(5) = 0;
    BL(0x8078215Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + EO_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8078216Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80782180: dEventOpeningTitle_c::executeState_OpenAnimeEndWait (its StateID's, sinit) */
static void eo_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x80782180u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + EO_LAYOUT;
    BL(0x807821A0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + EO_STATE);
        R(3) = R(31) + EO_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = EO_SID_PRESSBUTTONDISPWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807821C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807821E0: dEventOpeningTitle_c::finalizeState_OpenAnimeEndWait (its StateID's, sinit) */
static void eo_finalizeState_OpenAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807821F0: dEventOpeningTitle_c::initializeState_PressButtonDispWait (its StateID's, sinit) */
static void eo_initializeState_PressButtonDispWait(GM_CTX) {
    R(4) = 1;
    R(5) = 0;
    R(3) = R(3) + EO_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80782200: dEventOpeningTitle_c::executeState_PressButtonDispWait (its StateID's, sinit) */
static void eo_executeState_PressButtonDispWait(GM_CTX) {
    I2_FN(0x80782200u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + EO_LAYOUT;
    BL(0x80782220u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + EO_STATE);
        R(3) = R(31) + EO_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = EO_SID_PRESSBUTTONEXITWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80782244u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80782260: dEventOpeningTitle_c::finalizeState_PressButtonDispWait (its StateID's, sinit) */
static void eo_finalizeState_PressButtonDispWait(GM_CTX) {
    return;
}

/* 0x80782270: dEventOpeningTitle_c::initializeState_PressButtonExitWait (its StateID's, sinit) */
static void eo_initializeState_PressButtonExitWait(GM_CTX) {
    R(4) = 2;
    R(3) = R(3) + EO_LAYOUT;
    hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(ctx, base); return;
}

/* 0x80782280: dEventOpeningTitle_c::executeState_PressButtonExitWait (its StateID's, sinit) */
static void eo_executeState_PressButtonExitWait(GM_CTX) {
    I2_FN(0x80782280u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = ld16(base, (SCENE_HALF));
    if (CMPU(R(0), 0x2EEu) == 0) {
        R(3) = 0x80430000u;
        R(4) = 32543;
        R(3) = gm_u32(R(3) - 23448);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x807822C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + EO_STATE);
            R(3) = R(31) + EO_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = EO_SID_PRESSBUTTONEXITANIMEENDWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807822E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80782300: dEventOpeningTitle_c::finalizeState_PressButtonExitWait (its StateID's, sinit) */
static void eo_finalizeState_PressButtonExitWait(GM_CTX) {
    return;
}

/* 0x80782310: dEventOpeningTitle_c::initializeState_PressButtonExitAnimeEndWait (its StateID's, sinit) */
static void eo_initializeState_PressButtonExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80782310u);
    R(4) = 0x80430000u;
    R(5) = 1;
    R(0) = 1;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 630, (uint8_t)R(0));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 119;
    BL(0x80782340u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = R(31) + EO_LAYOUT;
    R(4) = 2;
    BL(0x8078234Cu, hle_fn_800C9490);
    R(3) = R(31) + EO_LAYOUT;
    R(4) = 3;
    R(5) = 0;
    BL(0x8078235Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = 0;
    BL(0x80782364u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
}

/* 0x80782380: dEventOpeningTitle_c::executeState_PressButtonExitAnimeEndWait (its StateID's, sinit) */
static void eo_executeState_PressButtonExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80782380u);
    R(4) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    if (CMPS(R(0), 2) == 0) {
        R(4) = -1;
        R(3) = R(3) + 112;
        BL(0x807823A8u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    if (CMPS(R(0), 2) == 0) {
        R(3) = 10;
        R(4) = 0;
        R(5) = 2;
        R(6) = 5;
        BL(0x807823D4u, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
        return;
    }
    R(3) = 16;
    BL(0x807823E0u, hle_fn_2_14C50);
    R(3) = 0;
    R(4) = 0;
    BL(0x807823ECu, hle_startTitle__17dScRestartCrsin_cFUcb);
}

/* 0x80782400: (flags): dInfo_c::mGameFlag &= ~flags (by use) */
static void eo_clearGameFlag(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & ~R(3);
    gm_set_u32(DINFO_C_MGAMEFLAG, R(0));
}

/* 0x80782420: dEventOpeningTitle_c::finalizeState_PressButtonExitAnimeEndWait (its StateID's, sinit) */
static void eo_finalizeState_PressButtonExitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80782430: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809432D0 + 0x5C) */
static void eo_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80782440: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809432D0 + 0x64) */
static void eo_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80782450: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void eo_stateFct_build(GM_CTX) {
    I2_FN(0x80782450u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80782480u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807824B0: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void eo_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807824C0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void eo_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807824E0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void eo_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80782500: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void eo_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80782520: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809432D0 + 0x6C) */
static void eo_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80782530: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809432D0 + 0x70) */
static void eo_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80782540: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809432D0 + 0x74) */
static void eo_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80782550: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809432D0 + 0x78) */
static void eo_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80782560: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809432D0 + 0x7C) */
static void eo_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80782600: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void eo_sinit(GM_CTX) {
    I2_FN(0x80782600u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, EO_PROFILE);
    R(3) = R(29) + 704;
    NV_R(27, gm_u32(R(29) + 704));
    R(6) = R(29) + 716;
    R(5) = R(29) + 728;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, EO_BSS_1E08);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 884;
    R(10) = gm_u32(R(29) + 716);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 728);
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
    BL(0x80782684u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, EO_DATA_35E8);
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80780000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(31) + 10752;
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
    BL(0x807826ECu, __register_global_object_8076D820);
    R(3) = R(29) + 740;
    R(6) = R(29) + 752;
    R(5) = R(29) + 764;
    NV_R(27, gm_u32(R(29) + 740));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 932;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 752);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 764);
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
    BL(0x8078274Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 10752;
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
    BL(0x807827A8u, __register_global_object_8076D820);
    R(3) = R(29) + 776;
    R(6) = R(29) + 788;
    R(5) = R(29) + 800;
    NV_R(27, gm_u32(R(29) + 776));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 980;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 788);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 800);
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
    BL(0x80782808u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 10752;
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
    BL(0x80782864u, __register_global_object_8076D820);
    R(3) = R(29) + 812;
    R(6) = R(29) + 824;
    R(5) = R(29) + 836;
    NV_R(27, gm_u32(R(29) + 812));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1032;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 824);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 836);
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
    BL(0x807828C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 10752;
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
    BL(0x80782920u, __register_global_object_8076D820);
    R(3) = R(29) + 848;
    R(6) = R(29) + 860;
    R(5) = R(29) + 872;
    NV_R(27, gm_u32(R(29) + 848));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1084;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 860);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 872);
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
    BL(0x80782980u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 10752;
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
    BL(0x807829DCu, __register_global_object_8076D820);
    R(11) = sp + 224;
}

/* 0x80782AF0: the profile's build (FILE_SELECT): new dFileSelect_c */
static void fs_build(GM_CTX) {
    I2_FN(0x80782AF0u);
    R(3) = 736;
    BL(0x80782B04u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80782B10u, hle_fn_2_15370);
    }
}

/* 0x80782B20: dFileSelect_c::dFileSelect_c (by use: the build's constructor, the vtable 0x80943DE0) */
static void fs_ctor(GM_CTX) {
    I2_FN(0x80782B20u);
    NV_R(30, R(3));
    BL(0x80782B3Cu, hle___ct__7dBase_cFv);
    R(3) = R(30) + FS_LAYOUT;
    R(4) = FS_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80782B50u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = FS_DATA_3E60;
    R(9) = STATE_ID_CHK_VT;
    R(8) = FS_DATA_3E90;
    R(7) = FS_DATA_3EA8;
    NV_R(31, 0);
    gm_set_u32(R(30) + FS_STATE, R(3));
    R(5) = R(30) + 532;
    R(4) = R(30) + 528;
    R(3) = R(30) + FS_STATE_MGR;
    gm_set_u32(R(30) + 528, R(9));
    R(6) = FS_SID_STARTWAIT;
    gm_set_u32(R(30) + 532, R(8));
    gm_set_u32(R(30) + 536, R(7));
    gm_set_u32(R(30) + 540, R(30));
    gm_set_u32(R(30) + 544, R(31));
    BL(0x80782BA4u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = FS_VTABLE2;
    gm_set_u32(R(30) + FS_STATE, R(3));
    R(0) = R(0) & 0xFu;
    gm_set_u8(R(30) + 728, (uint8_t)R(31));
    R(3) = R(30);
    gm_set_u32(R(30) + 724, R(0));
}

/* 0x80782BE0: a state template's destructor (this, flags; sFState_c / sFStateFct_c<dFileSelect_c>) (by use) */
static void fs_stateTmpl_dtor0(GM_CTX) {
    I2_FN(0x80782BE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80782C08u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80782C20: a state template's destructor (this, flags; the other of the two) (by use) */
static void fs_stateTmpl_dtor1(GM_CTX) {
    I2_FN(0x80782C20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80782C48u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80782C60: dStateMgr_c<dFileSelect_c>'s destructor (this, flags): its dStateMgrBase_c (+ 24) (by use) */
static void fs_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80782C60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80782C94u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80782CA4u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80782CC0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void fs_sw_dtor(GM_CTX) {
    I2_FN(0x80782CC0u);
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
            BL(0x80782CF8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80782D08u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x80782D30: dFileSelect_c::dtor (vtable 0x80943DE0 + 0x48) */
static void fs_dtor(GM_CTX) {
    I2_FN(0x80782D30u);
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
                BL(0x80782D70u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + FS_LAYOUT;
    R(4) = -1;
    BL(0x80782D7Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80782D88u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80782D98u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80782DC0: dFileSelect_c::create (vtable 0x80943DE0 + 0x8) */
static void fs_create(GM_CTX) {
    I2_FN(0x80782DC0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 728);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x80782DECu, hle_fn_2_15710);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(5) = gm_u32(R(31) + 724);
    R(0) = 0;
    R(3) = 0x80930000u;
    R(4) = 8;
    LFS(0, F_0_4190);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
    R(3) = 1;
    gm_set_u8(R(31) + 128, (uint8_t)R(4));
    gm_set_u8(R(31) + 728, (uint8_t)R(3));
    gm_set_u8(R(31) + 729, (uint8_t)R(0));
    gm_set_u8(R(31) + 731, (uint8_t)R(0));
    gm_set_u8(R(31) + 732, (uint8_t)R(0));
    STFS(R(31) + 668, 0);
    int skip_5 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = 3;
        gm_set_u32(R(31) + 676, R(0));
        skip_5 = 1;
    }
    if (!skip_5) {
        if (CMPS(R(5), 2) == 0) {
            R(0) = 4;
            gm_set_u32(R(31) + 676, R(0));
            skip_5 = 1;
        }
        if (!skip_5) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 24512);
            R(0) = gm_u8(R(3) + 38);
            R(0) = (int8_t)R(0);
            gm_set_u32(R(31) + 676, R(0));
        }
    }
    R(5) = gm_u32(R(31) + 676);
    R(3) = -1;
    R(0) = 3;
    gm_set_u32(R(31) + 680, R(3));
    R(4) = gm_u32(R(31) + 616);
    R(3) = R(31) + FS_LAYOUT;
    gm_set_u32(R(31) + 716, R(5));
    gm_set_u32(R(31) + 720, R(0));
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(12) = gm_u32(R(31) + 124);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80782EA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80782EC0: the layout: its archive, animations, groups, panes, text boxes .. (EmbedLayout_c) (by use) */
static void fs_initLayout(GM_CTX) {
    I2_FN(0x80782EC0u);
    R(5) = 0;
    NV_R(31, FS_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 1920;
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80782EF0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 124);
        R(3) = R(30) + FS_LAYOUT;
        R(4) = R(31) + 1960;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80782F1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + FS_LAYOUT;
        R(4) = R(31) + 1096;
        R(5) = 29;
        BL(0x80782F2Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + FS_LAYOUT;
        R(4) = R(31) + 1348;
        R(6) = 45;
        R(5) = FS_RO_4194;
        BL(0x80782F44u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + FS_LAYOUT;
        BL(0x80782F4Cu, hle_CBGetBytesAvailableForRead);
        gm_set_u32(R(30) + 616, R(3));
        R(3) = R(30) + FS_LAYOUT;
        R(4) = R(31) + 1596;
        R(5) = R(30) + 620;
        R(6) = 5;
        BL(0x80782F64u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(30) + FS_LAYOUT;
        R(4) = R(31) + 1744;
        R(6) = 50;
        R(5) = FS_RO_4248;
        R(7) = 11;
        BL(0x80782F80u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(30) + FS_LAYOUT;
        R(4) = R(31) + 1824;
        R(5) = R(30) + 640;
        R(6) = 3;
        BL(0x80782F94u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        BL(0x80782F98u, hle_getMesRes__10dMessage_cFv);
        R(4) = R(3);
        R(3) = gm_u32(R(30) + 648);
        R(5) = 2;
        R(6) = 29;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80782FB4u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = R(30) + FS_LAYOUT;
        R(4) = R(31) + 1864;
        R(5) = R(30) + 652;
        R(6) = 2;
        BL(0x80782FC8u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + FS_LAYOUT;
        R(4) = R(31) + 1912;
        R(5) = R(30) + 660;
        R(6) = 2;
        BL(0x80782FDCu, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
        R(3) = 1;
    }
}

/* 0x80783000: dFileSelect_c::preExecute (vtable 0x80943DE0 + 0x24) */
static void fs_preExecute(GM_CTX) {
    I2_FN(0x80783000u);
    BL(0x80783010u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = -1;
    BL(0x80783028u, hle_isGameStop__8dGameComFUl);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    BL(0x8078303Cu, hle__Z20CheckIfWeCantDoStuffv);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80783060: dFileSelect_c::execute (vtable 0x80943DE0 + 0x20) */
static void fs_execute(GM_CTX) {
    I2_FN(0x80783060u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 728);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 729);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8078309Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + FS_LAYOUT;
            BL(0x807830A4u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 124);
            R(3) = R(31) + FS_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807830B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x807830C0u, hle_fn_2_15990);
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807830E0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80943DE0 + 0x60) */
static void fs_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807830F0: dFileSelect_c::draw (vtable 0x80943DE0 + 0x2C) */
static void fs_draw(GM_CTX) {
    I2_FN(0x807830F0u);
    R(0) = gm_u8(R(3) + 728);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 729);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 116;
            BL(0x8078311Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80783130: dFileSelect_c::doDelete (vtable 0x80943DE0 + 0x14) */
static void fs_doDelete(GM_CTX) {
    R(3) = R(3) + FS_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80783140: probably each frame: the three file cards (+ 588 ..) by their animations (their layouts + 116, anim 5), the scale (+ 668) (by use) */
static void fs_calcCards(GM_CTX) {
    I2_FN(0x80783140u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80930000u;
    NV_R(27, R(3));
    LFS(31, F_0_4190);
    NV_R(29, R(27));
    STFS(R(3) + 668, 31);
    NV_R(28, 0);
    NV_R(31, 0x80930000u);
    for (;;) {
        NV_R(30, gm_u32(R(29) + 588));
        R(4) = 5;
        R(3) = R(30) + 116;
        BL(0x80783188u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(30) + 504);
            R(3) = gm_u32(R(3) + 200);
            LFS(0, R(3) + 8);
        } else {
            LFS(0, R(31) + 17012);
        }
        if (wm_fge(GM_PASS, 0, 31)) {
            STFS(R(27) + 668, 0);
        } else {
            NV_R(28, R(28) + 1);
            NV_R(29, R(29) + 4);
            if (CMPS(R(28), 3) < 0) { GM_LOOP(); continue; }
        }
        R(3) = gm_u32(R(27) + 588);
        LFS(0, R(27) + 668);
        STFS(R(3) + 3648, 0);
        R(3) = gm_u32(R(27) + 592);
        LFS(0, R(27) + 668);
        STFS(R(3) + 3648, 0);
        R(3) = gm_u32(R(27) + 596);
        LFS(0, R(27) + 668);
        STFS(R(3) + 3648, 0);
        { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
        { uint32_t ea_ = (uint32_t)sp + 32; ctx->f[31].u = ld64(base, ea_); }
        R(11) = sp + 32;
        return;
    }
}

/* 0x80783210: the card to go to (+ 676 if below 3 and its card's + 3658 is clear, else the first free one) (by use) */
static void fs_nextFreeCard(GM_CTX) {
    R(5) = gm_u32(R(3) + 676);
    if (CMPS(R(5), 3) < 0) {
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(4) = R(3) + R(0);
        R(4) = gm_u32(R(4) + 588);
        R(0) = gm_u8(R(4) + 3658);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(5);
            return;
        }
    }
    R(4) = gm_u32(R(3) + 588);
    R(0) = gm_u8(R(4) + 3658);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(4) = gm_u32(R(3) + 592);
    R(0) = gm_u8(R(4) + 3658);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        return;
    }
    R(4) = gm_u32(R(3) + 596);
    R(0) = gm_u8(R(4) + 3658);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 2;
        return;
    }
    R(3) = 3;
}

/* 0x80783290: the info window's message by the state (+ 600 ..) into its text box (dMessage_c, WriteBMGToTextBox) (by use) */
static void fs_writeWindowMessage(GM_CTX) {
    I2_FN(0x80783290u);
    NV_R(31, R(3));
    NV_R(30, R(4));
    BL(0x807832B4u, hle_getMesRes__10dMessage_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 5);
    NV_R(29, R(3));
    if (CR_BIT(ctx, 0)) {
        R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        R(4) = FS_RO_4278;
        R(3) = gm_u32(R(31) + 640);
        NV_R(30, gm_u32(R(4) + R(0)));
        R(4) = R(29);
        R(5) = 50;
        R(7) = 0;
        R(6) = R(30);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x807832ECu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = gm_u32(R(31) + 644);
        R(4) = R(29);
        R(6) = R(30);
        R(5) = 50;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80783308u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    } else {
        NV_R(31, gm_u32(R(31) + 600));
        R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        R(4) = R(29);
        R(5) = FS_RO_4278;
        R(3) = gm_u32(R(31) + 528);
        NV_R(30, gm_u32(R(5) + R(0)));
        R(5) = 50;
        R(7) = 0;
        R(6) = R(30);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8078333Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = gm_u32(R(31) + 532);
        R(4) = R(29);
        R(6) = R(30);
        R(5) = 50;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80783358u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    }
}

/* 0x80783380: the copy button's animation by the choice (+ 692; the table at 0x8093429C) started, kept at + 672 (by use) */
static void fs_copyButtonAnm(GM_CTX) {
    R(0) = gm_u32(R(3) + 692);
    R(4) = FS_RO_429C;
    R(5) = 0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    gm_set_u32(R(3) + 672, R(4));
    R(3) = R(3) + FS_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x807833B0: the same with the second table (by use) */
static void fs_copyButtonAnm2(GM_CTX) {
    R(0) = gm_u32(R(3) + 696);
    R(4) = FS_RO_42A8;
    R(5) = 0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    gm_set_u32(R(3) + 672, R(4));
    R(3) = R(3) + FS_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x807833E0: probably the copy's source and target (+ 692 / + 696) taken out of the three, the button left (by use) */
static void fs_copyNoSelect(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions, which
                                    leave r1 alone: gm_prologue.c has no entry size for it, so GM_FN(0x807833E0) made
                                    none and the locals at sp + 8 .. landed in the caller's frame) */
    gptr sp = gm_frame_sp;
    R(6) = 0x80930000u;
    { uint32_t ea_ = R(6) + 17076; R(0) = ld16(base, ea_); R(6) = ea_; }
    R(7) = 0;
    R(6) = gm_u8(R(6) + 2);
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    R(5) = gm_u32(R(3) + 692);
    gm_set_u8(sp + 10, (uint8_t)R(6));
    R(0) = gm_u32(R(3) + 696);
    gm_set_u8(R(4) + R(5), (uint8_t)R(7));
    gm_set_u8(R(4) + R(0), (uint8_t)R(7));
    R(0) = gm_u8(sp + 8);
    if (CMPS(R(0), 0) != 0) {
        R(7) = 0;
    }
    R(0) = gm_u8(sp + 9);
    if (CMPS(R(0), 0) != 0) {
        R(7) = 1;
    }
    R(0) = gm_u8(R(4) + 2);
    if (CMPS(R(0), 0) != 0) {
        R(7) = 2;
    }
    R(3) = R(7);
}

/* 0x80783450: (this, i, on): the card i's other-files animation (the tables at 0x809342B8 ..), the pane + 636 shown (by use) */
static void fs_otherCardsAnm(GM_CTX) {
    if (CMPS(R(5), 0) != 0) {
        R(7) = gm_u32(R(3) + 636);
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + 116;
        R(6) = gm_u8(R(7) + 187);
        R(5) = FS_RO_42B8;
        R(4) = gm_u32(R(5) + R(0));
        R(5) = 0;
        R(0) = R(6) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(7) + 187, (uint8_t)R(0));
        hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
    }
    R(7) = gm_u32(R(3) + 636);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + 116;
    R(6) = gm_u8(R(7) + 187);
    R(5) = FS_RO_42C4;
    R(4) = gm_u32(R(5) + R(0));
    R(5) = 0;
    R(0) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(0));
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x807834C0: fs_copyButtonAnm, then the animation + 672 reset (by use) */
static void fs_copyButtonReturn(GM_CTX) {
    I2_FN(0x807834C0u);
    NV_R(31, R(3));
    BL(0x807834D8u, hle_fn_2_15BD0);
    R(4) = gm_u32(R(31) + 672);
    R(3) = R(31) + FS_LAYOUT;
    R(5) = 1;
    BL(0x807834E8u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80783500: fs_copyButtonAnm2, then the animation reset (by use) */
static void fs_copyButtonReturn2(GM_CTX) {
    I2_FN(0x80783500u);
    NV_R(31, R(3));
    BL(0x80783518u, hle_fn_2_15C00);
    R(4) = gm_u32(R(31) + 672);
    R(3) = R(31) + FS_LAYOUT;
    R(5) = 1;
    BL(0x80783528u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80783540: (this, p, step): the choice *p moved by step, kept in 0 .. 2, skipping the cards that can't be chosen (by use) */
static void fs_moveChoice(GM_CTX) {
    R(8) = gm_u32(R(4) + 0);
    R(9) = R(8) + R(5);
    CR0(ctx, R(9));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u32(R(4) + 0, R(0));
        return;
    }
    if (CMPS(R(9), 2) > 0) {
        R(0) = 2;
        gm_set_u32(R(4) + 0, R(0));
        return;
    }
    R(0) = rotl32(R(9), 2) & 0xFFFFFFFCu;
    R(7) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(6) = R(3) + R(0);
    for (;;) {
        if (CMPS(R(9), R(8)) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(6) + 588);
        R(0) = gm_u8(R(3) + 3658);
        if (CMPS(R(0), 0) == 0) {
            gm_set_u32(R(4) + 0, R(9));
            return;
        }
        R(9) = R(9) + R(5);
        R(6) = R(6) + R(7);
        if (CMPU(R(9), 0x2u) > 0) return;
    }
}

/* 0x807835C0: dFileSelect_c::initializeState_StartWait (its StateID's, sinit) */
static void fs_initializeState_StartWait(GM_CTX) {
    I2_FN(0x807835C0u);
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x807835DCu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 31;
    R(5) = 0;
    BL(0x807835ECu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 32;
    R(5) = 0;
    BL(0x807835FCu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 33;
    R(5) = 0;
    BL(0x8078360Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 2;
    R(5) = 0;
    BL(0x8078361Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 1;
    R(5) = 0;
    BL(0x8078362Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 15;
    R(5) = 0;
    BL(0x8078363Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 13;
    R(5) = 0;
    BL(0x8078364Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 14;
    R(5) = 0;
    BL(0x8078365Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8078366Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(R(31) + 588);
    R(6) = 0;
    R(5) = 1;
    R(0) = 2;
    gm_set_u8(R(3) + 3657, (uint8_t)R(6));
    R(3) = R(31) + FS_LAYOUT;
    R(4) = gm_u32(R(31) + 588);
    gm_set_u8(R(4) + 3660, (uint8_t)R(5));
    R(4) = gm_u32(R(31) + 588);
    gm_set_u8(R(4) + 3664, (uint8_t)R(5));
    R(4) = gm_u32(R(31) + 592);
    gm_set_u8(R(4) + 3657, (uint8_t)R(6));
    R(4) = gm_u32(R(31) + 592);
    gm_set_u8(R(4) + 3660, (uint8_t)R(5));
    R(4) = gm_u32(R(31) + 592);
    gm_set_u8(R(4) + 3664, (uint8_t)R(5));
    R(4) = gm_u32(R(31) + 596);
    gm_set_u8(R(4) + 3657, (uint8_t)R(6));
    R(4) = gm_u32(R(31) + 596);
    gm_set_u8(R(4) + 3660, (uint8_t)R(5));
    R(4) = gm_u32(R(31) + 596);
    gm_set_u8(R(4) + 3664, (uint8_t)R(5));
    gm_set_u8(R(31) + 731, (uint8_t)R(6));
    R(4) = gm_u32(R(31) + 616);
    gm_set_u8(R(31) + 732, (uint8_t)R(6));
    gm_set_u32(R(31) + 708, R(0));
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    BL(0x807836E8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + 124);
    R(3) = R(31) + FS_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807836FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80783710: dFileSelect_c::executeState_StartWait (its StateID's, sinit) */
static void fs_executeState_StartWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 708);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 708, R(0));
        return;
    }
    { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = FS_SID_OPENWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80783740: (empty; no StateID or vtable here refers to it) (by use) */
static void fs_noop_83740(GM_CTX) {
    return;
}

/* 0x80783750: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80943DE0 + 0x68) */
static void fs_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80783760: dFileSelect_c::finalizeState_StartWait (its StateID's, sinit) */
static void fs_finalizeState_StartWait(GM_CTX) {
    GM_FN(0x80783760u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = 0x80930000u;
    LFS(1, F_1_42D0);
    R(5) = 0x80930000u;
    R(4) = gm_u32(R(3) + 588);
    R(0) = 1;
    LFS(0, F_0_01_42D4);
    gm_set_u8(R(4) + 3657, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 588);
    STFS(sp + 8, 1);
    R(4) = gm_u32(R(4) + 3548);
    STFS(sp + 12, 0);
    STFS(R(4) + 68, 1);
    STFS(R(4) + 72, 0);
    R(4) = gm_u32(R(3) + 592);
    gm_set_u8(R(4) + 3657, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 592);
    R(4) = gm_u32(R(4) + 3548);
    STFS(R(4) + 68, 1);
    STFS(R(4) + 72, 0);
    R(4) = gm_u32(R(3) + 596);
    gm_set_u8(R(4) + 3657, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 596);
    R(3) = gm_u32(R(3) + 3548);
    STFS(R(3) + 68, 1);
    STFS(R(3) + 72, 0);
}

/* 0x807837D0: dFileSelect_c::initializeState_OpenWait (its StateID's, sinit) */
static void fs_initializeState_OpenWait(GM_CTX) {
    I2_FN(0x807837D0u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x807837F4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(6) = gm_u32(R(31) + 588);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 13;
    R(5) = 0;
    R(6) = gm_u32(R(6) + 3572);
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    R(6) = gm_u32(R(31) + 592);
    R(6) = gm_u32(R(6) + 3572);
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    R(6) = gm_u32(R(31) + 596);
    R(6) = gm_u32(R(6) + 3572);
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    BL(0x80783840u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 14;
    R(5) = 0;
    BL(0x80783850u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80783870: dFileSelect_c::executeState_OpenWait (its StateID's, sinit) */
static void fs_executeState_OpenWait(GM_CTX) {
    I2_FN(0x80783870u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80783890u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + FS_LAYOUT;
        R(4) = 13;
        BL(0x807838A4u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31) + FS_LAYOUT;
            R(4) = 14;
            BL(0x807838B8u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(31) + FS_STATE);
                R(3) = R(31) + FS_STATE;
                R(12) = gm_u32(R(12) + 24);
                R(4) = FS_SID_BUTTONSELECTANIMEENDWAIT;
                ctx->ctr = R(12);
                { ctx->lr = 0x807838E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80783900: dFileSelect_c::finalizeState_OpenWait (its StateID's, sinit) */
static void fs_finalizeState_OpenWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 588);
    R(0) = -1;
    gm_set_u32(R(3) + 680, R(0));
    R(0) = 0;
    gm_set_u8(R(4) + 3664, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 592);
    gm_set_u8(R(4) + 3664, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 596);
    gm_set_u8(R(3) + 3664, (uint8_t)R(0));
}

/* 0x80783930: dFileSelect_c::initializeState_MultiButtnOnStageAnimeEndWait (its StateID's, sinit) */
static void fs_initializeState_MultiButtnOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x80783930u);
    R(4) = 13;
    R(5) = 0;
    NV_R(31, R(3));
    R(6) = gm_u32(R(3) + 588);
    R(6) = gm_u32(R(6) + 3572);
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    R(6) = gm_u32(R(3) + 592);
    R(6) = gm_u32(R(6) + 3572);
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    R(6) = gm_u32(R(3) + 596);
    R(3) = R(3) + FS_LAYOUT;
    R(6) = gm_u32(R(6) + 3572);
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    BL(0x80783990u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 14;
    R(5) = 0;
    BL(0x807839A0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x807839C0: dFileSelect_c::executeState_MultiButtnOnStageAnimeEndWait (its StateID's, sinit) */
static void fs_executeState_MultiButtnOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807839C0u);
    R(4) = 13;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x807839E0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + FS_LAYOUT;
        R(4) = 14;
        BL(0x807839F4u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + FS_STATE);
            R(3) = R(31) + FS_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = FS_SID_BUTTONSELECTANIMEENDWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x80783A1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80783A30: dFileSelect_c::finalizeState_MultiButtnOnStageAnimeEndWait (its StateID's, sinit) */
static void fs_finalizeState_MultiButtnOnStageAnimeEndWait(GM_CTX) {
    R(0) = -1;
    gm_set_u32(R(3) + 680, R(0));
}

/* 0x80783A40: dFileSelect_c::initializeState_ButtonSelectAnimeEndWait (its StateID's, sinit) */
static void fs_initializeState_ButtonSelectAnimeEndWait(GM_CTX) {
    I2_FN(0x80783A40u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 680);
    if (CMPS(R(0), 0) >= 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        int skip_6 = 0;
        if (CR_BIT(ctx, 0)) {
            skip_6 = 1;
        }
        int skip_7 = 0;
        if (!skip_6) {
            R(3) = R(3) + 116;
            BL(0x80783A78u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
            R(0) = gm_u32(R(30) + 680);
            NV_R(31, 1);
            if (CMPS(R(0), 3) == 0) {
                R(3) = R(30) + FS_LAYOUT;
                R(4) = 40;
                R(5) = 0;
                BL(0x80783A98u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
                skip_7 = 1;
            }
            if (!skip_7) {
                R(3) = R(30) + FS_LAYOUT;
                R(4) = 41;
                R(5) = 0;
                BL(0x80783AACu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
                skip_7 = 1;
            }
        }
        if (!skip_7) {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = 4;
            R(3) = R(3) + R(0);
            R(3) = gm_u32(R(3) + 588);
            gm_set_u32(R(3) + 3544, R(4));
        }
        R(3) = 0x80430000u;
        R(4) = 120;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x80783AD8u, hle_startSystemSe__11SndAudioMgrFUiUl);
    }
    R(0) = gm_u32(R(30) + 676);
    if (CMPS(R(0), 3) >= 0) {
        if (CMPS(R(31), 0) == 0) {
            R(3) = R(30) + FS_LAYOUT;
            BL(0x80783AF4u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
        }
        R(0) = gm_u32(R(30) + 676);
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(30) + FS_LAYOUT;
            R(4) = 34;
            R(5) = 0;
            BL(0x80783B10u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        } else {
            R(3) = R(30) + FS_LAYOUT;
            R(4) = 35;
            R(5) = 0;
            BL(0x80783B24u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        }
        R(0) = gm_u32(R(30) + 680);
        if (CMPS(R(0), 0) >= 0) {
            return;
        }
        R(0) = 0;
        gm_set_u32(R(30) + 680, R(0));
        return;
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = 1;
    R(3) = R(30) + R(0);
    R(3) = gm_u32(R(3) + 588);
    gm_set_u32(R(3) + 3544, R(4));
}

/* 0x80783B70: dFileSelect_c::executeState_ButtonSelectAnimeEndWait (its StateID's, sinit) */
static void fs_executeState_ButtonSelectAnimeEndWait(GM_CTX) {
    I2_FN(0x80783B70u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 676);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    int skip_8 = 0;
    if (!CR_BIT(ctx, 0)) {
        R(4) = -1;
        R(3) = R(3) + 116;
        BL(0x80783B9Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            skip_8 = 1;
        }
        if (!skip_8) {
            return;
        }
    }
    if (!skip_8) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 588);
        R(0) = gm_u8(R(3) + 3661);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(31) + FS_STATE);
    R(3) = R(31) + FS_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = FS_SID_SELECTWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80783BDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80783BF0: dFileSelect_c::finalizeState_ButtonSelectAnimeEndWait (its StateID's, sinit) */
static void fs_finalizeState_ButtonSelectAnimeEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 676);
    if (CMPS(R(0), 3) < 0) return;
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 660);
        R(4) = 1;
        R(5) = 0;
        hle_SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib(ctx, base); return;
    }
    R(3) = gm_u32(R(3) + 664);
    R(4) = 1;
    R(5) = 0;
    hle_SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib(ctx, base); return;
}

/* 0x80783C20: (empty; no StateID or vtable here refers to it) (by use) */
static void fs_noop_83c20(GM_CTX) {
    return;
}

/* 0x80783C30: dFileSelect_c::initializeState_SelectWait (its StateID's, sinit) */
static void fs_initializeState_SelectWait(GM_CTX) {
    R(4) = 0;
    R(0) = 2;
    gm_set_u8(R(3) + 733, (uint8_t)R(4));
    gm_set_u32(R(3) + 604, R(0));
}

/* 0x80783C50: dFileSelect_c::executeState_SelectWait (its StateID's, sinit) */
static void fs_executeState_SelectWait(GM_CTX) {
    I2_FN(0x80783C50u);
    R(4) = 0x80430000u;
    NV_R(31, FS_BSS_1F48);
    NV_R(28, R(3));
    NV_R(29, gm_u32(R(3) + 676));
    NV_R(30, gm_u32(GAMEKEY_P));
    cr_cmp_s(ctx, 1, (int32_t)R(29), 3);
    int skip_11 = 0;
    if (CR_BIT(ctx, 4)) {
        skip_11 = 1;
    }
    int skip_13 = 0;
    if (!skip_11) {
        R(4) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(30) + R(0);
        R(4) = gm_u32(R(4) + 4);
        R(4) = gm_u32(R(4) + 28);
        R(0) = R(4) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(3) + 680, R(29));
            int skip_9 = 0;
            if (!CR_BIT(ctx, 6)) {
                skip_9 = 1;
            }
            int skip_10 = 0;
            if (!skip_9) {
                R(0) = gm_u32(R(3) + 716);
                if (CMPS(R(0), 1) <= 0) {
                    gm_set_u32(R(3) + 676, R(0));
                    skip_10 = 1;
                }
                if (!skip_10) {
                    R(0) = 0;
                    gm_set_u32(R(3) + 676, R(0));
                    skip_10 = 1;
                }
            }
            if (!skip_10) {
                R(0) = 2;
                gm_set_u32(R(3) + 676, R(0));
            }
            { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(31) + 208;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80783CF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        if (CMPS(R(29), 4) == 0) {
            R(0) = R(4) & 0x8u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                skip_13 = 1;
            }
            if (!skip_13) {
                NV_R(29, 3);
                gm_set_u32(R(3) + 720, R(29));
                skip_13 = 1;
            }
        }
        if (!skip_13) {
            if (!CR_BIT(ctx, 6)) {
                skip_13 = 1;
            }
            if (!skip_13) {
                R(0) = R(4) & 0x4u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    skip_13 = 1;
                }
                if (!skip_13) {
                    NV_R(29, 4);
                    gm_set_u32(R(3) + 720, R(29));
                    skip_13 = 1;
                }
            }
        }
    }
    if (!skip_13) {
        R(4) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(30) + R(0);
        R(4) = gm_u32(R(4) + 4);
        R(4) = gm_u32(R(4) + 28);
        R(0) = R(4) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(29), 1) <= 0) {
                NV_R(29, 3);
                skip_13 = 1;
            }
            if (!skip_13) {
                NV_R(29, 4);
                skip_13 = 1;
            }
        }
        if (!skip_13) {
            R(0) = R(4) & 0x8u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(29), 0) <= 0) {
                    skip_13 = 1;
                }
                if (!skip_13) {
                    NV_R(29, R(29) - 1);
                    gm_set_u32(R(3) + 716, R(29));
                    skip_13 = 1;
                }
            }
            if (!skip_13) {
                R(0) = R(4) & 0x4u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (CMPS(R(29), 2) < 0) {
                        NV_R(29, R(29) + 1);
                        gm_set_u32(R(3) + 716, R(29));
                    }
                }
            }
        }
    }
    R(0) = gm_u32(R(3) + 676);
    if (CMPS(R(29), R(0)) != 0) {
        gm_set_u32(R(3) + 680, R(0));
        R(4) = R(31) + 208;
        gm_set_u32(R(3) + 676, R(29));
        { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80783DBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0;
    BL(0x80783DC8u, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 122;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x80783DE4u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(12) = gm_u32(R(28) + FS_STATE);
        R(3) = R(28) + FS_STATE;
        R(4) = R(31) + 400;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80783DFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 2304;
    R(3) = gm_u32(R(3) - 23448);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80783E1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(28) + 676);
        if (CMPS(R(0), 3) < 0) {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = 1;
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + 588);
            gm_set_u8(R(3) + 3662, (uint8_t)R(4));
        }
        R(12) = gm_u32(R(28) + FS_STATE);
        R(3) = R(28) + FS_STATE;
        R(4) = R(31) + 336;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80783E5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(30) + R(0);
    R(3) = gm_u32(R(3) + 4);
    R(3) = gm_u32(R(3) + 28);
    R(0) = R(3) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        BL(0x80783E88u, hle_fn_2_15A60);
        if (CMPS(R(3), 3) != 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(29), 3);
            R(0) = 0;
            gm_set_u8(R(28) + 730, (uint8_t)R(0));
            gm_set_u32(R(28) + 604, R(0));
            gm_set_u32(R(28) + 684, R(3));
            if (!CR_BIT(ctx, 0)) {
                R(12) = gm_u32(R(28) + FS_STATE);
                R(3) = R(28) + FS_STATE;
                R(4) = R(31) + 592;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80783EC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(28) + FS_STATE);
                R(3) = R(28) + FS_STATE;
                R(4) = R(31) + 528;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80783EDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = 0x80430000u;
            R(4) = 160;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x80783EF0u, hle_startSystemSe__11SndAudioMgrFUiUl);
            return;
        }
        R(3) = 0x80430000u;
        R(4) = 123;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x80783F08u, hle_startSystemSe__11SndAudioMgrFUiUl);
        return;
    }
    R(0) = R(3) & 0x1000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        BL(0x80783F1Cu, hle_fn_2_15A60);
        if (CMPS(R(3), 3) != 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(29), 3);
            R(0) = 1;
            gm_set_u32(R(28) + 604, R(0));
            gm_set_u32(R(28) + 684, R(3));
            if (!CR_BIT(ctx, 0)) {
                R(12) = gm_u32(R(28) + FS_STATE);
                R(3) = R(28) + FS_STATE;
                R(4) = R(31) + 592;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80783F50u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(28) + FS_STATE);
                R(3) = R(28) + FS_STATE;
                R(4) = R(31) + 528;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80783F6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = 0x80430000u;
            R(4) = 161;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x80783F80u, hle_startSystemSe__11SndAudioMgrFUiUl);
        } else {
            R(3) = 0x80430000u;
            R(4) = 123;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x80783F98u, hle_startSystemSe__11SndAudioMgrFUiUl);
        }
    }
}

/* 0x80783FC0: dFileSelect_c::finalizeState_SelectWait (its StateID's, sinit) */
static void fs_finalizeState_SelectWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 676);
    if (CMPS(R(0), 3) < 0) {
        R(0) = gm_u32(R(3) + 680);
        if (CMPS(R(0), 3) < 0) return;
    }
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 23864);
    hle_HideSelectCursor(ctx, base); return;
}

/* 0x80783FE8: (empty; no StateID or vtable here refers to it) (by use) */
static void fs_noop_83fe8(GM_CTX) {
    return;
}

/* 0x80783FF0: dFileSelect_c::initializeState_ButtonHitAnimeEndWait (its StateID's, sinit) */
static void fs_initializeState_ButtonHitAnimeEndWait(GM_CTX) {
    I2_FN(0x80783FF0u);
    R(0) = gm_u32(R(3) + 676);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    int skip_14 = 0;
    if (CR_BIT(ctx, 0)) {
        skip_14 = 1;
    }
    int skip_15 = 0;
    if (!skip_14) {
        if (CR_BIT(ctx, 2)) {
            R(4) = 38;
            R(5) = 0;
            R(3) = R(3) + 116;
            BL(0x8078401Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            skip_15 = 1;
        }
        if (!skip_15) {
            R(4) = 39;
            R(5) = 0;
            R(3) = R(3) + 116;
            BL(0x80784030u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            skip_15 = 1;
        }
    }
    if (!skip_15) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = 2;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 588);
        gm_set_u32(R(3) + 3544, R(4));
    }
    R(3) = 0x80430000u;
    R(4) = 121;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x8078405Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
}

/* 0x80784070: dFileSelect_c::executeState_ButtonHitAnimeEndWait (its StateID's, sinit) */
static void fs_executeState_ButtonHitAnimeEndWait(GM_CTX) {
    I2_FN(0x80784070u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 676);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    int skip_16 = 0;
    if (!CR_BIT(ctx, 0)) {
        R(4) = -1;
        R(3) = R(3) + 116;
        BL(0x8078409Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            skip_16 = 1;
        }
        if (!skip_16) {
            return;
        }
    }
    if (!skip_16) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 588);
        R(0) = gm_u8(R(3) + 3661);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
    }
    R(12) = gm_u32(R(31) + FS_STATE);
    R(3) = R(31) + FS_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = FS_SID_GAMESTARTWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x807840DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807840F0: dFileSelect_c::finalizeState_ButtonHitAnimeEndWait (its StateID's, sinit) */
static void fs_finalizeState_ButtonHitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80784100: dFileSelect_c::initializeState_ReturnTitle (its StateID's, sinit) */
static void fs_initializeState_ReturnTitle(GM_CTX) {
    R(4) = gm_u32(R(3) + 588);
    R(5) = 0;
    R(0) = 1;
    gm_set_u8(R(4) + 3664, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 592);
    gm_set_u8(R(4) + 3664, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 596);
    gm_set_u8(R(4) + 3664, (uint8_t)R(5));
    gm_set_u8(R(3) + 731, (uint8_t)R(0));
    gm_set_u8(R(3) + 732, (uint8_t)R(0));
}

/* 0x80784130: dFileSelect_c::executeState_ReturnTitle (its StateID's, sinit) */
static void fs_executeState_ReturnTitle(GM_CTX) {
    return;
}

/* 0x80784140: dFileSelect_c::finalizeState_ReturnTitle (its StateID's, sinit) */
static void fs_finalizeState_ReturnTitle(GM_CTX) {
    return;
}

/* 0x80784150: dFileSelect_c::initializeState_GameStartWait (its StateID's, sinit) */
static void fs_initializeState_GameStartWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 676);
    if (CMPS(R(0), 3) >= 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 733, (uint8_t)R(0));
    } else {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(3) + R(0);
        R(4) = gm_u32(R(4) + 588);
        R(0) = gm_u8(R(4) + 3659);
        gm_set_u8(R(3) + 733, (uint8_t)R(0));
    }
    R(0) = 1;
    gm_set_u8(R(3) + 731, (uint8_t)R(0));
}

/* 0x80784190: dFileSelect_c::executeState_GameStartWait (its StateID's, sinit) */
static void fs_executeState_GameStartWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 731);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 0;
    gm_set_u8(R(3) + 729, (uint8_t)R(0));
    R(4) = 0x80990000u;
    { uint32_t ea_ = R(3) + FS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 8024;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807841BC: (empty; no StateID or vtable here refers to it) (by use) */
static void fs_noop_841bc(GM_CTX) {
    return;
}

/* 0x807841C0: dFileSelect_c::finalizeState_GameStartWait (its StateID's, sinit) */
static void fs_finalizeState_GameStartWait(GM_CTX) {
    return;
}

/* 0x807841D0: dFileSelect_c::initializeState_FromCopyOrDeleteBeforeButtonReturn (its StateID's, sinit) */
static void fs_initializeState_FromCopyOrDeleteBeforeButtonReturn(GM_CTX) {
    R(0) = gm_u32(R(3) + 676);
    R(4) = 4;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 588);
    gm_set_u32(R(3) + 3544, R(4));
}

/* 0x807841F0: dFileSelect_c::executeState_FromCopyOrDeleteBeforeButtonReturn (its StateID's, sinit) */
static void fs_executeState_FromCopyOrDeleteBeforeButtonReturn(GM_CTX) {
    R(0) = gm_u32(R(3) + 676);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 588);
    R(0) = gm_u8(R(4) + 3661);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + FS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = FS_SID_MULTIBUTTONEXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80784224: (empty; no StateID or vtable here refers to it) (by use) */
static void fs_noop_84224(GM_CTX) {
    return;
}

/* 0x80784230: dFileSelect_c::finalizeState_FromCopyOrDeleteBeforeButtonReturn (its StateID's, sinit) */
static void fs_finalizeState_FromCopyOrDeleteBeforeButtonReturn(GM_CTX) {
    return;
}

/* 0x80784240: dFileSelect_c::initializeState_MultiButtonExitAnimeEndWait (its StateID's, sinit) */
static void fs_initializeState_MultiButtonExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80784240u);
    R(4) = 42;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80784264u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 43;
    R(5) = 0;
    BL(0x80784274u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80784290: dFileSelect_c::executeState_MultiButtonExitAnimeEndWait (its StateID's, sinit) */
static void fs_executeState_MultiButtonExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80784290u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x807842B0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_INFOWINDOWONSTAGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807842D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807842F0: dFileSelect_c::finalizeState_MultiButtonExitAnimeEndWait (its StateID's, sinit) */
static void fs_finalizeState_MultiButtonExitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80784300: dFileSelect_c::initializeState_InfoWindowOnStageAnimeEndWait (its StateID's, sinit) */
static void fs_initializeState_InfoWindowOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x80784300u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 604);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0;
        BL(0x80784328u, hle_fn_2_15AE0);
    } else {
        R(4) = 3;
        BL(0x80784334u, hle_fn_2_15AE0);
    }
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 15;
    R(5) = 0;
    BL(0x80784344u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80784360: dFileSelect_c::executeState_InfoWindowOnStageAnimeEndWait (its StateID's, sinit) */
static void fs_executeState_InfoWindowOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x80784360u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80784380u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_FROMCOPYORDELETEBUTTONSELECTAN;
        ctx->ctr = R(12);
        { ctx->lr = 0x807843A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807843C0: dFileSelect_c::finalizeState_InfoWindowOnStageAnimeEndWait (its StateID's, sinit) */
static void fs_finalizeState_InfoWindowOnStageAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 588);
    R(0) = gm_u8(R(4) + 3658);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(4) + 3572);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    } else {
        R(4) = gm_u32(R(4) + 3572);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    }
    R(4) = gm_u32(R(3) + 592);
    R(0) = gm_u8(R(4) + 3658);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(4) + 3572);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    } else {
        R(4) = gm_u32(R(4) + 3572);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    }
    R(4) = gm_u32(R(3) + 596);
    R(0) = gm_u8(R(4) + 3658);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(4) + 3572);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    } else {
        R(4) = gm_u32(R(4) + 3572);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    }
    R(0) = -1;
    gm_set_u32(R(3) + 688, R(0));
}

/* 0x80784480: dFileSelect_c::initializeState_FromCopyOrDeleteButtonSelectAnimeEndWait (its StateID's, sinit) */
static void fs_initializeState_FromCopyOrDeleteButtonSelectAnimeEndWait(GM_CTX) {
    I2_FN(0x80784480u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 688);
    if (CMPS(R(0), 0) >= 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(7) = 4;
        R(4) = R(3) + R(0);
        R(3) = 0x80430000u;
        R(6) = gm_u32(R(4) + 588);
        R(4) = 120;
        R(5) = 1;
        gm_set_u32(R(6) + 3544, R(7));
        R(3) = gm_u32(R(3) - 23416);
        BL(0x807844C8u, hle_startSystemSe__11SndAudioMgrFUiUl);
    }
    R(0) = gm_u32(R(31) + 684);
    R(4) = 1;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    R(3) = gm_u32(R(3) + 588);
    gm_set_u32(R(3) + 3544, R(4));
}

/* 0x80784500: dFileSelect_c::executeState_FromCopyOrDeleteButtonSelectAnimeEndWait (its StateID's, sinit) */
static void fs_executeState_FromCopyOrDeleteButtonSelectAnimeEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 684);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 588);
    R(0) = gm_u8(R(4) + 3661);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + FS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = FS_SID_FROMCOPYORDELETEFILESELECT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80784534: (empty; no StateID or vtable here refers to it) (by use) */
static void fs_noop_84534(GM_CTX) {
    return;
}

/* 0x80784540: dFileSelect_c::finalizeState_FromCopyOrDeleteButtonSelectAnimeEndWait (its StateID's, sinit) */
static void fs_finalizeState_FromCopyOrDeleteButtonSelectAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80784550: dFileSelect_c::initializeState_FromCopyOrDeleteFileSelect (its StateID's, sinit) */
static void fs_initializeState_FromCopyOrDeleteFileSelect(GM_CTX) {
    return;
}

/* 0x80784560: dFileSelect_c::executeState_FromCopyOrDeleteFileSelect (its StateID's, sinit) */
static void fs_executeState_FromCopyOrDeleteFileSelect(GM_CTX) {
    I2_FN(0x80784560u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, FS_BSS_1F48);
    NV_R(30, R(3));
    R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(4) = gm_u32(R(3) + 684);
    NV_R(29, gm_u32(GAMEKEY_P));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    gm_set_u32(sp + 8, R(4));
    R(4) = R(29) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u32(R(4) + 28);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = sp + 8;
        R(5) = -1;
        BL(0x807845C0u, hle_fn_2_15D90);
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(29) + R(0);
    R(3) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 28);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = sp + 8;
        R(5) = 1;
        BL(0x807845F0u, hle_fn_2_15D90);
    }
    R(3) = gm_u32(R(30) + 684);
    R(0) = gm_u32(sp + 8);
    if (CMPS(R(0), R(3)) != 0) {
        gm_set_u32(R(30) + 688, R(3));
        R(3) = R(30) + FS_STATE;
        R(4) = R(31) + 720;
        R(0) = gm_u32(sp + 8);
        gm_set_u32(R(30) + 684, R(0));
        R(12) = gm_u32(R(30) + FS_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80784624u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0;
    BL(0x80784630u, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 122;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x8078464Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(12) = gm_u32(R(30) + FS_STATE);
        R(3) = R(30) + FS_STATE;
        R(4) = R(31) + 848;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80784664u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 2304;
    R(3) = gm_u32(R(3) - 23448);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80784684u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 121;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x807846A0u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(0) = gm_u32(R(30) + 604);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(sp + 8);
            R(6) = 2;
            gm_set_u32(R(30) + 692, R(0));
            R(3) = R(30) + FS_STATE;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(31) + 976;
            R(5) = R(30) + R(0);
            R(5) = gm_u32(R(5) + 588);
            gm_set_u32(R(5) + 3544, R(6));
            R(12) = gm_u32(R(30) + FS_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807846E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = gm_u32(sp + 8);
            R(6) = 2;
            gm_set_u32(R(30) + 712, R(0));
            R(3) = R(30) + FS_STATE;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(31) + 2448;
            R(5) = R(30) + R(0);
            R(5) = gm_u32(R(5) + 588);
            gm_set_u32(R(5) + 3544, R(6));
            R(12) = gm_u32(R(30) + FS_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80784718u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80784740: dFileSelect_c::finalizeState_FromCopyOrDeleteFileSelect (its StateID's, sinit) */
static void fs_finalizeState_FromCopyOrDeleteFileSelect(GM_CTX) {
    return;
}

/* 0x80784750: dFileSelect_c::initializeState_FromCopyOrDeleteButtonReturn (its StateID's, sinit) */
static void fs_initializeState_FromCopyOrDeleteButtonReturn(GM_CTX) {
    R(0) = gm_u32(R(3) + 684);
    R(4) = 4;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 588);
    gm_set_u32(R(3) + 3544, R(4));
}

/* 0x80784770: dFileSelect_c::executeState_FromCopyOrDeleteButtonReturn (its StateID's, sinit) */
static void fs_executeState_FromCopyOrDeleteButtonReturn(GM_CTX) {
    R(0) = gm_u32(R(3) + 684);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 588);
    R(0) = gm_u8(R(4) + 3661);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + FS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = FS_SID_INFOWINDOWEXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807847A4: (empty; no StateID or vtable here refers to it) (by use) */
static void fs_noop_847a4(GM_CTX) {
    return;
}

/* 0x807847B0: dFileSelect_c::finalizeState_FromCopyOrDeleteButtonReturn (its StateID's, sinit) */
static void fs_finalizeState_FromCopyOrDeleteButtonReturn(GM_CTX) {
    return;
}

/* 0x807847C0: dFileSelect_c::initializeState_InfoWindowExitAnimeEndWait (its StateID's, sinit) */
static void fs_initializeState_InfoWindowExitAnimeEndWait(GM_CTX) {
    R(4) = 44;
    R(5) = 0;
    R(3) = R(3) + FS_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x807847D0: dFileSelect_c::executeState_InfoWindowExitAnimeEndWait (its StateID's, sinit) */
static void fs_executeState_InfoWindowExitAnimeEndWait(GM_CTX) {
    I2_FN(0x807847D0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x807847F0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_MULTIBUTTNONSTAGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80784814u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80784830: dFileSelect_c::finalizeState_InfoWindowExitAnimeEndWait (its StateID's, sinit) */
static void fs_finalizeState_InfoWindowExitAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 588);
    R(4) = gm_u32(R(4) + 3572);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 592);
    R(4) = gm_u32(R(4) + 3572);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 596);
    R(3) = gm_u32(R(3) + 3572);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x80784870: dFileSelect_c::initializeState_FromCopyDecisionInfoWindowExit (its StateID's, sinit) */
static void fs_initializeState_FromCopyDecisionInfoWindowExit(GM_CTX) {
    R(4) = 44;
    R(5) = 0;
    R(3) = R(3) + FS_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80784880: dFileSelect_c::executeState_FromCopyDecisionInfoWindowExit (its StateID's, sinit) */
static void fs_executeState_FromCopyDecisionInfoWindowExit(GM_CTX) {
    I2_FN(0x80784880u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x807848A0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_TOCOPYINFOWINDOWONSTAGE;
        ctx->ctr = R(12);
        { ctx->lr = 0x807848C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807848E0: dFileSelect_c::finalizeState_FromCopyDecisionInfoWindowExit (its StateID's, sinit) */
static void fs_finalizeState_FromCopyDecisionInfoWindowExit(GM_CTX) {
    return;
}

/* 0x807848F0: dFileSelect_c::initializeState_ToCopyInfoWindowOnStage (its StateID's, sinit) */
static void fs_initializeState_ToCopyInfoWindowOnStage(GM_CTX) {
    I2_FN(0x807848F0u);
    R(4) = 1;
    NV_R(31, R(3));
    BL(0x8078490Cu, hle_fn_2_15AE0);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 15;
    R(5) = 0;
    BL(0x8078491Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80784930: dFileSelect_c::executeState_ToCopyInfoWindowOnStage (its StateID's, sinit) */
static void fs_executeState_ToCopyInfoWindowOnStage(GM_CTX) {
    I2_FN(0x80784930u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80784950u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_TOCOPYBUTTONSELECTANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80784974u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80784990: dFileSelect_c::finalizeState_ToCopyInfoWindowOnStage (its StateID's, sinit) */
static void fs_finalizeState_ToCopyInfoWindowOnStage(GM_CTX) {
    R(4) = gm_u32(R(3) + 588);
    R(0) = 0;
    R(5) = gm_u32(R(4) + 3572);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(4) = gm_u32(R(3) + 592);
    R(5) = gm_u32(R(4) + 3572);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(4) = gm_u32(R(3) + 596);
    R(5) = gm_u32(R(4) + 3572);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    gm_set_u32(R(3) + 696, R(0));
    for (;;) {
        R(4) = gm_u32(R(3) + 696);
        R(0) = gm_u32(R(3) + 692);
        if (CMPS(R(4), R(0)) != 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(3) + 696);
        R(0) = R(4) + 1;
        gm_set_u32(R(3) + 696, R(0));
    }
    R(4) = -1;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(3) + 700, R(4));
    R(3) = R(3) + R(0);
    R(0) = 3;
    R(3) = gm_u32(R(3) + 588);
    gm_set_u32(R(3) + 3544, R(0));
}

/* 0x80784A20: dFileSelect_c::initializeState_ToCopyButtonSelectAnimeEndWait (its StateID's, sinit) */
static void fs_initializeState_ToCopyButtonSelectAnimeEndWait(GM_CTX) {
    I2_FN(0x80784A20u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 700);
    if (CMPS(R(0), 0) >= 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(7) = 4;
        R(4) = R(3) + R(0);
        R(3) = 0x80430000u;
        R(6) = gm_u32(R(4) + 588);
        R(4) = 120;
        R(5) = 1;
        gm_set_u32(R(6) + 3544, R(7));
        R(3) = gm_u32(R(3) - 23416);
        BL(0x80784A68u, hle_startSystemSe__11SndAudioMgrFUiUl);
    }
    R(0) = gm_u32(R(31) + 696);
    R(4) = 1;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    R(3) = gm_u32(R(3) + 588);
    gm_set_u32(R(3) + 3544, R(4));
}

/* 0x80784AA0: dFileSelect_c::executeState_ToCopyButtonSelectAnimeEndWait (its StateID's, sinit) */
static void fs_executeState_ToCopyButtonSelectAnimeEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 696);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 588);
    R(0) = gm_u8(R(4) + 3661);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + FS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = FS_SID_TOCOPYFILESELECT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80784AD4: (empty; no StateID or vtable here refers to it) (by use) */
static void fs_noop_84ad4(GM_CTX) {
    return;
}

/* 0x80784AE0: dFileSelect_c::finalizeState_ToCopyButtonSelectAnimeEndWait (its StateID's, sinit) */
static void fs_finalizeState_ToCopyButtonSelectAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80784AF0: dFileSelect_c::initializeState_ToCopyFileSelect (its StateID's, sinit) */
static void fs_initializeState_ToCopyFileSelect(GM_CTX) {
    return;
}

/* 0x80784B00: dFileSelect_c::executeState_ToCopyFileSelect (its StateID's, sinit) */
static void fs_executeState_ToCopyFileSelect(GM_CTX) {
    I2_FN(0x80784B00u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, FS_BSS_1F48);
    NV_R(30, R(3));
    R(6) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(7) = gm_u32(GAMEKEY_P);
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(3) + 696);
    R(4) = R(7) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(8) = R(5);
    R(0) = gm_u32(R(4) + 28);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 1) >= 0) {
            R(0) = gm_u32(R(3) + 692);
            R(8) = R(5) - 1;
            if (CMPS(R(8), R(0)) == 0) {
                { uint32_t a_ = R(8); R(8) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(8) < a_; }
                CR0(ctx, R(8));
                if (CR_BIT(ctx, 0)) {
                    return;
                }
            }
        }
    }
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(4) = R(7) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u32(R(4) + 28);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(8), 1) <= 0) {
            R(0) = gm_u32(R(3) + 692);
            R(8) = R(8) + 1;
            if (CMPS(R(8), R(0)) == 0) {
                R(8) = R(8) + 1;
                if (CMPS(R(8), 2) > 0) {
                    return;
                }
            }
        }
    }
    if (CMPS(R(8), R(5)) != 0) {
        gm_set_u32(R(3) + 700, R(5));
        R(4) = R(31) + 1104;
        gm_set_u32(R(3) + 696, R(8));
        { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80784BD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0;
    BL(0x80784BDCu, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 122;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x80784BF8u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(12) = gm_u32(R(30) + FS_STATE);
        R(3) = R(30) + FS_STATE;
        R(4) = R(31) + 1232;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80784C10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 2304;
    R(3) = gm_u32(R(3) - 23448);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80784C30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 121;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x80784C4Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(12) = gm_u32(R(30) + FS_STATE);
        R(3) = R(30) + FS_STATE;
        R(4) = R(31) + 1424;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80784C64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80784C80: dFileSelect_c::finalizeState_ToCopyFileSelect (its StateID's, sinit) */
static void fs_finalizeState_ToCopyFileSelect(GM_CTX) {
    return;
}

/* 0x80784C90: dFileSelect_c::initializeState_ToCopyButtonReturn (its StateID's, sinit) */
static void fs_initializeState_ToCopyButtonReturn(GM_CTX) {
    R(0) = gm_u32(R(3) + 696);
    R(4) = 4;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 588);
    gm_set_u32(R(3) + 3544, R(4));
}

/* 0x80784CB0: dFileSelect_c::executeState_ToCopyButtonReturn (its StateID's, sinit) */
static void fs_executeState_ToCopyButtonReturn(GM_CTX) {
    R(0) = gm_u32(R(3) + 696);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 588);
    R(0) = gm_u8(R(4) + 3661);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + FS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = FS_SID_TOCOPYCANCELWINDOWEXIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80784CE4: (empty; no StateID or vtable here refers to it) (by use) */
static void fs_noop_84ce4(GM_CTX) {
    return;
}

/* 0x80784CF0: dFileSelect_c::finalizeState_ToCopyButtonReturn (its StateID's, sinit) */
static void fs_finalizeState_ToCopyButtonReturn(GM_CTX) {
    return;
}

/* 0x80784D00: dFileSelect_c::initializeState_ToCopyCancelWindowExit (its StateID's, sinit) */
static void fs_initializeState_ToCopyCancelWindowExit(GM_CTX) {
    R(4) = 44;
    R(5) = 0;
    R(3) = R(3) + FS_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80784D10: dFileSelect_c::executeState_ToCopyCancelWindowExit (its StateID's, sinit) */
static void fs_executeState_ToCopyCancelWindowExit(GM_CTX) {
    I2_FN(0x80784D10u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80784D30u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_FROMCOPYINFOWINDOWONSTAGE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80784D54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80784D70: dFileSelect_c::finalizeState_ToCopyCancelWindowExit (its StateID's, sinit) */
static void fs_finalizeState_ToCopyCancelWindowExit(GM_CTX) {
    return;
}

/* 0x80784D80: dFileSelect_c::initializeState_FromCopyInfoWindowOnStage (its StateID's, sinit) */
static void fs_initializeState_FromCopyInfoWindowOnStage(GM_CTX) {
    I2_FN(0x80784D80u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80784D9Cu, hle_fn_2_15AE0);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 15;
    R(5) = 0;
    BL(0x80784DACu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80784DC0: dFileSelect_c::executeState_FromCopyInfoWindowOnStage (its StateID's, sinit) */
static void fs_executeState_FromCopyInfoWindowOnStage(GM_CTX) {
    I2_FN(0x80784DC0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80784DE0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_FROMCOPYORDELETEFILESELECT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80784E04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80784E20: dFileSelect_c::finalizeState_FromCopyInfoWindowOnStage (its StateID's, sinit) */
static void fs_finalizeState_FromCopyInfoWindowOnStage(GM_CTX) {
    R(4) = gm_u32(R(3) + 588);
    R(0) = gm_u8(R(4) + 3658);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(4) + 3572);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    } else {
        R(4) = gm_u32(R(4) + 3572);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    }
    R(4) = gm_u32(R(3) + 592);
    R(0) = gm_u8(R(4) + 3658);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(4) + 3572);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    } else {
        R(4) = gm_u32(R(4) + 3572);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    }
    R(4) = gm_u32(R(3) + 596);
    R(0) = gm_u8(R(4) + 3658);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(4) + 3572);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    } else {
        R(4) = gm_u32(R(4) + 3572);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    }
    R(0) = gm_u32(R(3) + 684);
    R(4) = -1;
    gm_set_u32(R(3) + 688, R(4));
    R(4) = 6;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 588);
    gm_set_u32(R(3) + 3544, R(4));
}

/* 0x80784EF0: dFileSelect_c::initializeState_CopyDecisionWindowExit (its StateID's, sinit) */
static void fs_initializeState_CopyDecisionWindowExit(GM_CTX) {
    R(0) = gm_u32(R(3) + 696);
    R(7) = 2;
    R(4) = 44;
    R(5) = 0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(6) = R(3) + R(0);
    R(3) = R(3) + FS_LAYOUT;
    R(6) = gm_u32(R(6) + 588);
    gm_set_u32(R(6) + 3544, R(7));
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80784F20: dFileSelect_c::executeState_CopyDecisionWindowExit (its StateID's, sinit) */
static void fs_executeState_CopyDecisionWindowExit(GM_CTX) {
    I2_FN(0x80784F20u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80784F40u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_COPYNOSELECTBUTTONOFF;
        ctx->ctr = R(12);
        { ctx->lr = 0x80784F64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80784F80: dFileSelect_c::finalizeState_CopyDecisionWindowExit (its StateID's, sinit) */
static void fs_finalizeState_CopyDecisionWindowExit(GM_CTX) {
    return;
}

/* 0x80784F90: dFileSelect_c::initializeState_CopyNoSelectButtonOff (its StateID's, sinit) */
static void fs_initializeState_CopyNoSelectButtonOff(GM_CTX) {
    I2_FN(0x80784F90u);
    NV_R(31, R(3));
    BL(0x80784FA8u, hle_fn_2_15C30);
    gm_set_u32(R(31) + 704, R(3));
    R(4) = R(3);
    R(3) = R(31);
    R(5) = 0;
    BL(0x80784FBCu, hle_fn_2_15CA0);
}

/* 0x80784FD0: dFileSelect_c::executeState_CopyNoSelectButtonOff (its StateID's, sinit) */
static void fs_executeState_CopyNoSelectButtonOff(GM_CTX) {
    I2_FN(0x80784FD0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80784FF0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_COPYBUTTONMOVEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80785014u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80785030: dFileSelect_c::finalizeState_CopyNoSelectButtonOff (its StateID's, sinit) */
static void fs_finalizeState_CopyNoSelectButtonOff(GM_CTX) {
    return;
}

/* 0x80785040: dFileSelect_c::initializeState_CopyButtonMoveEndWait (its StateID's, sinit) */
static void fs_initializeState_CopyButtonMoveEndWait(GM_CTX) {
    I2_FN(0x80785040u);
    NV_R(31, R(3));
    BL(0x80785058u, hle_fn_2_15BD0);
    R(3) = R(31);
    BL(0x80785060u, hle_fn_2_15C00);
}

/* 0x80785080: dFileSelect_c::executeState_CopyButtonMoveEndWait (its StateID's, sinit) */
static void fs_executeState_CopyButtonMoveEndWait(GM_CTX) {
    I2_FN(0x80785080u);
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x8078509Cu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_COPYARROWCONFIRMATIONBUTTONONS;
        ctx->ctr = R(12);
        { ctx->lr = 0x807850C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807850E0: dFileSelect_c::finalizeState_CopyButtonMoveEndWait (its StateID's, sinit) */
static void fs_finalizeState_CopyButtonMoveEndWait(GM_CTX) {
    return;
}

/* 0x807850F0: dFileSelect_c::initializeState_CopyArrowConfirmationButtonOnStage (its StateID's, sinit) */
static void fs_initializeState_CopyArrowConfirmationButtonOnStage(GM_CTX) {
    I2_FN(0x807850F0u);
    R(4) = 22;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80785114u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 1;
    R(5) = 0;
    BL(0x80785124u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 2;
    R(5) = 0;
    BL(0x80785134u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80785150: dFileSelect_c::executeState_CopyArrowConfirmationButtonOnStage (its StateID's, sinit) */
static void fs_executeState_CopyArrowConfirmationButtonOnStage(GM_CTX) {
    I2_FN(0x80785150u);
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x8078516Cu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_CONFIRMATIONWINDOWOSSTAGE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80785190u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807851B0: dFileSelect_c::finalizeState_CopyArrowConfirmationButtonOnStage (its StateID's, sinit) */
static void fs_finalizeState_CopyArrowConfirmationButtonOnStage(GM_CTX) {
    return;
}

/* 0x807851C0: dFileSelect_c::initializeState_ConfirmationWindowOsStage (its StateID's, sinit) */
static void fs_initializeState_ConfirmationWindowOsStage(GM_CTX) {
    I2_FN(0x807851C0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 604);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 2;
        BL(0x807851E8u, hle_fn_2_15AE0);
    } else {
        R(4) = 4;
        BL(0x807851F4u, hle_fn_2_15AE0);
    }
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 23;
    BL(0x80785200u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 15;
    R(5) = 0;
    BL(0x80785210u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80785230: dFileSelect_c::executeState_ConfirmationWindowOsStage (its StateID's, sinit) */
static void fs_executeState_ConfirmationWindowOsStage(GM_CTX) {
    I2_FN(0x80785230u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80785250u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_CONFIRMATIONBUTTONANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80785274u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80785290: dFileSelect_c::finalizeState_ConfirmationWindowOsStage (its StateID's, sinit) */
static void fs_finalizeState_ConfirmationWindowOsStage(GM_CTX) {
    R(4) = 0;
    R(0) = 1;
    gm_set_u32(R(3) + 612, R(4));
    gm_set_u32(R(3) + 608, R(0));
}

/* 0x807852B0: dFileSelect_c::initializeState_ConfirmationButtonAnimeEndWait (its StateID's, sinit) */
static void fs_initializeState_ConfirmationButtonAnimeEndWait(GM_CTX) {
    I2_FN(0x807852B0u);
    R(4) = 9;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x807852D0u, hle_fn_800C9490);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 10;
    BL(0x807852DCu, hle_fn_800C9490);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 3;
    BL(0x807852E8u, hle_fn_800C9490);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 4;
    BL(0x807852F4u, hle_fn_800C9490);
    R(0) = gm_u32(R(31) + 612);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(3) = R(31) + FS_LAYOUT;
            R(4) = 9;
            R(5) = 0;
            BL(0x80785318u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        } else {
            R(3) = R(31) + FS_LAYOUT;
            R(4) = 10;
            R(5) = 0;
            BL(0x8078532Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        }
        R(3) = 0x80430000u;
        R(4) = 120;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x80785340u, hle_startSystemSe__11SndAudioMgrFUiUl);
    }
    R(0) = gm_u32(R(31) + 608);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31) + FS_LAYOUT;
        R(4) = 3;
        R(5) = 0;
        BL(0x8078535Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(3) = R(31) + FS_LAYOUT;
        R(4) = 4;
        R(5) = 0;
        BL(0x80785370u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
}

/* 0x80785390: dFileSelect_c::executeState_ConfirmationButtonAnimeEndWait (its StateID's, sinit) */
static void fs_executeState_ConfirmationButtonAnimeEndWait(GM_CTX) {
    I2_FN(0x80785390u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x807853B0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_CONFIRMATIONBUTTONSELECT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807853D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807853F0: dFileSelect_c::finalizeState_ConfirmationButtonAnimeEndWait (its StateID's, sinit) */
static void fs_finalizeState_ConfirmationButtonAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80785400: dFileSelect_c::initializeState_ConfirmationButtonSelect (its StateID's, sinit) */
static void fs_initializeState_ConfirmationButtonSelect(GM_CTX) {
    R(0) = gm_u32(R(3) + 608);
    if (CMPS(R(0), 1) == 0) {
        R(3) = gm_u32(R(3) + 652);
        R(4) = 1;
        R(5) = 0;
        hle_SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib(ctx, base); return;
    }
    R(3) = gm_u32(R(3) + 656);
    R(4) = 1;
    R(5) = 0;
    hle_SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib(ctx, base); return;
}

/* 0x80785430: dFileSelect_c::executeState_ConfirmationButtonSelect (its StateID's, sinit) */
static void fs_executeState_ConfirmationButtonSelect(GM_CTX) {
    I2_FN(0x80785430u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, FS_BSS_1F48);
    NV_R(30, R(3));
    R(6) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(7) = gm_u32(GAMEKEY_P);
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(3) + 608);
    R(4) = R(7) + R(0);
    R(4) = gm_u32(R(4) + 4);
    NV_R(29, R(5));
    R(0) = gm_u32(R(4) + 28);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 1) != 0) {
            NV_R(29, 1);
        }
    }
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(4) = R(7) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u32(R(4) + 28);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(29), 2) != 0) {
            NV_R(29, 2);
        }
    }
    R(0) = gm_u32(R(3) + 608);
    if (CMPS(R(29), R(0)) != 0) {
        gm_set_u32(R(3) + 612, R(5));
        R(4) = R(31) + 1744;
        gm_set_u32(R(3) + 608, R(29));
        { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807854DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 2304;
    R(3) = gm_u32(R(3) - 23448);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x807854FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(29), 2) == 0) {
            BL(0x80785510u, hle_GetInstance__Q24dHbm8Manage_cFv);
            R(0) = gm_u32(R(3) + 472);
            R(0) = R(0) | 0x20u;
            gm_set_u32(R(3) + 472, R(0));
            BL(0x80785520u, hle_GetInstance__Q26dReset8Manage_cFv);
            R(4) = 1;
            BL(0x80785528u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
            R(3) = 0x80430000u;
            R(0) = 1;
            R(3) = gm_u32(R(3) - 23848);
            gm_set_u8(R(3) + 2960, (uint8_t)R(0));
        }
        R(12) = gm_u32(R(30) + FS_STATE);
        R(3) = R(30) + FS_STATE;
        R(4) = R(31) + 1872;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80785550u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0;
    BL(0x8078555Cu, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(30) + 608, R(0));
        R(3) = 0x80430000u;
        R(4) = 122;
        gm_set_u8(R(30) + 730, (uint8_t)R(0));
        R(5) = 1;
        R(3) = gm_u32(R(3) - 23416);
        BL(0x80785584u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(12) = gm_u32(R(30) + FS_STATE);
        R(3) = R(30) + FS_STATE;
        R(4) = R(31) + 1936;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8078559Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807855C0: dFileSelect_c::finalizeState_ConfirmationButtonSelect (its StateID's, sinit) */
static void fs_finalizeState_ConfirmationButtonSelect(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 1;
    R(3) = gm_u32(R(3) - 23864);
    hle_HideSelectCursor(ctx, base); return;
}

/* 0x807855D0: dFileSelect_c::initializeState_ConfirmationButtonHitAnimeEndWait (its StateID's, sinit) */
static void fs_initializeState_ConfirmationButtonHitAnimeEndWait(GM_CTX) {
    I2_FN(0x807855D0u);
    R(0) = gm_u32(R(3) + 608);
    if (CMPS(R(0), 1) == 0) {
        R(4) = 7;
        R(5) = 0;
        R(3) = R(3) + 116;
        BL(0x807855F8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(4) = 8;
        R(5) = 0;
        R(3) = R(3) + 116;
        BL(0x8078560Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(3) = 0x80430000u;
    R(4) = 121;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x80785620u, hle_startSystemSe__11SndAudioMgrFUiUl);
}

/* 0x80785630: dFileSelect_c::executeState_ConfirmationButtonHitAnimeEndWait (its StateID's, sinit) */
static void fs_executeState_ConfirmationButtonHitAnimeEndWait(GM_CTX) {
    I2_FN(0x80785630u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80785650u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 608);
        if (CMPS(R(0), 1) == 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 730, (uint8_t)R(0));
            R(3) = R(31) + FS_STATE;
            R(12) = gm_u32(R(31) + FS_STATE);
            R(4) = FS_SID_CONFIRMATIONBUTTONEXIT;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80785688u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + FS_STATE);
            R(3) = R(31) + FS_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = FS_SID_NOWCOPYORDELETEDISPWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807856A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807856C0: dFileSelect_c::finalizeState_ConfirmationButtonHitAnimeEndWait (its StateID's, sinit) */
static void fs_finalizeState_ConfirmationButtonHitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807856D0: dFileSelect_c::initializeState_ConfirmationButtonExit (its StateID's, sinit) */
static void fs_initializeState_ConfirmationButtonExit(GM_CTX) {
    I2_FN(0x807856D0u);
    R(4) = 23;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x807856F0u, hle_fn_800C9490);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 24;
    R(5) = 0;
    BL(0x80785700u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 11;
    R(5) = 0;
    BL(0x80785710u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 12;
    R(5) = 0;
    BL(0x80785720u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80785740: dFileSelect_c::executeState_ConfirmationButtonExit (its StateID's, sinit) */
static void fs_executeState_ConfirmationButtonExit(GM_CTX) {
    I2_FN(0x80785740u);
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x8078575Cu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_CONFIRMATIONWINDOWEXIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80785780u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807857A0: dFileSelect_c::finalizeState_ConfirmationButtonExit (its StateID's, sinit) */
static void fs_finalizeState_ConfirmationButtonExit(GM_CTX) {
    return;
}

/* 0x807857B0: dFileSelect_c::initializeState_ConfirmationWindowExit (its StateID's, sinit) */
static void fs_initializeState_ConfirmationWindowExit(GM_CTX) {
    R(4) = 44;
    R(5) = 0;
    R(3) = R(3) + FS_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x807857C0: dFileSelect_c::executeState_ConfirmationWindowExit (its StateID's, sinit) */
static void fs_executeState_ConfirmationWindowExit(GM_CTX) {
    I2_FN(0x807857C0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x807857E0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 604);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + FS_STATE);
            R(3) = R(31) + FS_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = FS_SID_COPYCONFIRMATIONBUTTONRETURN;
            ctx->ctr = R(12);
            { ctx->lr = 0x80785810u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = gm_u32(R(31) + 712);
            R(6) = 4;
            R(3) = R(31) + FS_STATE;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = FS_SID_DELETEFILECENTERTOBACK;
            R(5) = R(31) + R(0);
            R(5) = gm_u32(R(5) + 588);
            gm_set_u32(R(5) + 3544, R(6));
            R(12) = gm_u32(R(31) + FS_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80785848u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80785860: dFileSelect_c::finalizeState_ConfirmationWindowExit (its StateID's, sinit) */
static void fs_finalizeState_ConfirmationWindowExit(GM_CTX) {
    return;
}

/* 0x80785870: dFileSelect_c::initializeState_CopyConfirmationButtonReturn (its StateID's, sinit) */
static void fs_initializeState_CopyConfirmationButtonReturn(GM_CTX) {
    I2_FN(0x80785870u);
    NV_R(31, R(3));
    BL(0x80785888u, hle_fn_2_15D10);
    R(3) = R(31);
    BL(0x80785890u, hle_fn_2_15D50);
}

/* 0x807858B0: dFileSelect_c::executeState_CopyConfirmationButtonReturn (its StateID's, sinit) */
static void fs_executeState_CopyConfirmationButtonReturn(GM_CTX) {
    I2_FN(0x807858B0u);
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x807858CCu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_COPYCONFIRMATIONOFFBUTTONRETUR;
        ctx->ctr = R(12);
        { ctx->lr = 0x807858F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80785910: dFileSelect_c::finalizeState_CopyConfirmationButtonReturn (its StateID's, sinit) */
static void fs_finalizeState_CopyConfirmationButtonReturn(GM_CTX) {
    R(0) = gm_u32(R(3) + 696);
    R(4) = 4;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 588);
    gm_set_u32(R(3) + 3544, R(4));
}

/* 0x80785930: dFileSelect_c::initializeState_CopyConfirmationOffButtonReturn (its StateID's, sinit) */
static void fs_initializeState_CopyConfirmationOffButtonReturn(GM_CTX) {
    R(4) = gm_u32(R(3) + 704);
    R(5) = 1;
    hle_fn_2_15CA0(ctx, base); return;
}

/* 0x80785940: dFileSelect_c::executeState_CopyConfirmationOffButtonReturn (its StateID's, sinit) */
static void fs_executeState_CopyConfirmationOffButtonReturn(GM_CTX) {
    I2_FN(0x80785940u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80785960u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(31) + 730);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(31) + 692);
            R(6) = 4;
            R(3) = R(31) + FS_STATE;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = FS_SID_MULTIBUTTNONSTAGEANIMEENDWAIT;
            R(5) = R(31) + R(0);
            R(5) = gm_u32(R(5) + 588);
            gm_set_u32(R(5) + 3544, R(6));
            R(12) = gm_u32(R(31) + FS_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807859A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + FS_STATE);
            R(3) = R(31) + FS_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = FS_SID_TOCOPYINFOWINDOWONSTAGE;
            ctx->ctr = R(12);
            { ctx->lr = 0x807859C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807859E0: dFileSelect_c::finalizeState_CopyConfirmationOffButtonReturn (its StateID's, sinit) */
static void fs_finalizeState_CopyConfirmationOffButtonReturn(GM_CTX) {
    return;
}

/* 0x807859F0: dFileSelect_c::initializeState_NowCopyOrDeleteDispWait (its StateID's, sinit) */
static void fs_initializeState_NowCopyOrDeleteDispWait(GM_CTX) {
    I2_FN(0x807859F0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, gm_u32(SAVE_MNG_P));
    R(3) = R(31);
    BL(0x80785A18u, hle_fn_800E02D0);
    R(0) = gm_u32(R(30) + 604);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(30) + 696);
        R(3) = R(31);
        R(0) = gm_u32(R(30) + 692);
        R(4) = (int8_t)R(4);
        R(5) = (int8_t)R(0);
        BL(0x80785A3Cu, hle_fn_800E03E0);
        R(3) = R(30);
        R(4) = 5;
        BL(0x80785A48u, hle_fn_2_15AE0);
    } else {
        R(0) = gm_u32(R(30) + 712);
        R(3) = R(31);
        R(4) = (int8_t)R(0);
        BL(0x80785A5Cu, hle_getSaveGame__10dSaveMng_cFSc);
        BL(0x80785A60u, hle_fn_800CDED0);
        R(0) = gm_u32(R(30) + 712);
        R(3) = R(31);
        R(4) = (int8_t)R(0);
        BL(0x80785A70u, hle_getTempGame__10dSaveMng_cFSc);
        BL(0x80785A74u, hle_fn_800CDED0);
        R(3) = R(30);
        R(4) = 7;
        BL(0x80785A80u, hle_fn_2_15AE0);
    }
    R(3) = R(31);
    BL(0x80785A88u, hle_calcCRC__10dSaveMng_cFv);
    R(3) = R(31);
    BL(0x80785A90u, hle_startNandSave__10dSaveMng_cFv);
    R(0) = 180;
    gm_set_u32(R(30) + 708, R(0));
    R(5) = gm_u32(R(30) + 600);
    R(4) = 1;
    R(0) = 0;
    R(3) = 0x80430000u;
    gm_set_u8(R(5) + 545, (uint8_t)R(4));
    R(4) = 1;
    gm_set_u32(R(5) + 536, R(0));
    R(3) = gm_u32(R(3) - 23384);
    BL(0x80785ABCu, hle_fn_8019CA00);
}

/* 0x80785AE0: dFileSelect_c::executeState_NowCopyOrDeleteDispWait (its StateID's, sinit) */
static void fs_executeState_NowCopyOrDeleteDispWait(GM_CTX) {
    I2_FN(0x80785AE0u);
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 162;
    BL(0x80785B08u, hle_fn_801953A0);
    R(4) = gm_u32(R(31) + 708);
    R(3) = 0x80430000u;
    R(0) = R(4) - 1;
    gm_set_u32(R(31) + 708, R(0));
    R(3) = gm_u32(R(3) - 24512);
    BL(0x80785B20u, hle_isNandBusy__10dSaveMng_cFv);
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
            R(3) = gm_u32(R(31) + 600);
            R(0) = gm_u8(R(3) + 546);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u32(R(31) + 708);
                if (CMPS(R(0), 0) < 0) {
                    R(12) = gm_u32(R(31) + FS_STATE);
                    R(3) = R(31) + FS_STATE;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = FS_SID_NOWCOPYORDELETEDISPEXITANIMEEN;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80785B8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x80785BA0: dFileSelect_c::finalizeState_NowCopyOrDeleteDispWait (its StateID's, sinit) */
static void fs_finalizeState_NowCopyOrDeleteDispWait(GM_CTX) {
    return;
}

/* 0x80785BB0: dFileSelect_c::initializeState_NowCopyOrDeleteDispExitAnimeEndWait (its StateID's, sinit) */
static void fs_initializeState_NowCopyOrDeleteDispExitAnimeEndWait(GM_CTX) {
    R(6) = gm_u32(R(3) + 600);
    R(4) = 1;
    R(0) = 2;
    R(3) = 0x80430000u;
    gm_set_u8(R(6) + 545, (uint8_t)R(4));
    R(4) = 163;
    R(5) = 1;
    gm_set_u32(R(6) + 536, R(0));
    R(3) = gm_u32(R(3) - 23416);
    hle_startSystemSe__11SndAudioMgrFUiUl(ctx, base); return;
}

/* 0x80785BE0: dFileSelect_c::executeState_NowCopyOrDeleteDispExitAnimeEndWait (its StateID's, sinit) */
static void fs_executeState_NowCopyOrDeleteDispExitAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 600);
    R(0) = gm_u8(R(4) + 546);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + FS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = FS_SID_COPYORDELETEENDDISPWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80785C08: (empty; no StateID or vtable here refers to it) (by use) */
static void fs_noop_85c08(GM_CTX) {
    return;
}

/* 0x80785C10: dFileSelect_c::finalizeState_NowCopyOrDeleteDispExitAnimeEndWait (its StateID's, sinit) */
static void fs_finalizeState_NowCopyOrDeleteDispExitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80785C20: dFileSelect_c::initializeState_CopyOrDeleteEndDispWait (its StateID's, sinit) */
static void fs_initializeState_CopyOrDeleteEndDispWait(GM_CTX) {
    I2_FN(0x80785C20u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 604);
    if (CMPS(R(0), 1) == 0) {
        R(4) = 8;
        BL(0x80785C48u, hle_fn_2_15AE0);
        R(0) = gm_u32(R(31) + 712);
        R(4) = 1;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + R(0);
        R(3) = gm_u32(R(3) + 588);
        gm_set_u8(R(3) + 3660, (uint8_t)R(4));
    } else {
        R(4) = 6;
        BL(0x80785C6Cu, hle_fn_2_15AE0);
        R(0) = gm_u32(R(31) + 696);
        R(4) = 1;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + R(0);
        R(3) = gm_u32(R(3) + 588);
        gm_set_u8(R(3) + 3660, (uint8_t)R(4));
    }
    R(5) = gm_u32(R(31) + 600);
    R(4) = 1;
    R(3) = 0;
    R(0) = 120;
    gm_set_u8(R(5) + 545, (uint8_t)R(4));
    gm_set_u32(R(5) + 536, R(3));
    gm_set_u32(R(31) + 708, R(0));
}

/* 0x80785CC0: dFileSelect_c::executeState_CopyOrDeleteEndDispWait (its StateID's, sinit) */
static void fs_executeState_CopyOrDeleteEndDispWait(GM_CTX) {
    I2_FN(0x80785CC0u);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 708);
    R(4) = gm_u32(R(3) + 600);
    R(5) = R(5) - 1;
    gm_set_u32(R(3) + 708, R(5));
    R(0) = gm_u8(R(4) + 546);
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(5), 0) < 0) {
            BL(0x80785CFCu, hle_GetInstance__Q24dHbm8Manage_cFv);
            R(0) = gm_u32(R(3) + 472);
            R(0) = R(0) & 0xFFFFFFDFu;
            gm_set_u32(R(3) + 472, R(0));
            BL(0x80785D0Cu, hle_GetInstance__Q26dReset8Manage_cFv);
            R(4) = 0;
            BL(0x80785D14u, hle_ActiveSaveWindow__Q26dReset8Manage_cFb);
            R(3) = 0x80430000u;
            R(5) = gm_u32(WARNINGMANAGER_P);
            R(0) = 0;
            R(3) = R(31) + FS_STATE;
            R(4) = FS_SID_COPYORDELETEENDMESSAGEWINDOWEX;
            gm_set_u8(R(5) + 2960, (uint8_t)R(0));
            R(12) = gm_u32(R(31) + FS_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80785D40u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80785D60: dFileSelect_c::finalizeState_CopyOrDeleteEndDispWait (its StateID's, sinit) */
static void fs_finalizeState_CopyOrDeleteEndDispWait(GM_CTX) {
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23384);
    hle_fn_8019CC70(ctx, base); return;
}

/* 0x80785D70: dFileSelect_c::initializeState_CopyOrDeleteEndMessageWindowExitAnimeEndWait (its StateID's, sinit) */
static void fs_initializeState_CopyOrDeleteEndMessageWindowExitAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 600);
    R(3) = 1;
    R(0) = 2;
    gm_set_u8(R(4) + 545, (uint8_t)R(3));
    gm_set_u32(R(4) + 536, R(0));
}

/* 0x80785D90: dFileSelect_c::executeState_CopyOrDeleteEndMessageWindowExitAnimeEndWait (its StateID's, sinit) */
static void fs_executeState_CopyOrDeleteEndMessageWindowExitAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 600);
    R(0) = gm_u8(R(4) + 546);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(3) + 604);
    if (CMPS(R(0), 1) == 0) {
        R(0) = 0;
        gm_set_u32(R(3) + 676, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(3) + 730, (uint8_t)R(0));
    }
    { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = FS_SID_CONFIRMATIONBUTTONEXIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80785DD8: (empty; no StateID or vtable here refers to it) (by use) */
static void fs_noop_85dd8(GM_CTX) {
    return;
}

/* 0x80785DE0: dFileSelect_c::finalizeState_CopyOrDeleteEndMessageWindowExitAnimeEndWait (its StateID's, sinit) */
static void fs_finalizeState_CopyOrDeleteEndMessageWindowExitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80785DF0: dFileSelect_c::initializeState_DeleteDecisionInfoWindowExit (its StateID's, sinit) */
static void fs_initializeState_DeleteDecisionInfoWindowExit(GM_CTX) {
    R(4) = 44;
    R(5) = 0;
    R(3) = R(3) + FS_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80785E00: dFileSelect_c::executeState_DeleteDecisionInfoWindowExit (its StateID's, sinit) */
static void fs_executeState_DeleteDecisionInfoWindowExit(GM_CTX) {
    I2_FN(0x80785E00u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80785E20u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_DELETEOTHERDISPOFF;
        ctx->ctr = R(12);
        { ctx->lr = 0x80785E44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80785E60: dFileSelect_c::finalizeState_DeleteDecisionInfoWindowExit (its StateID's, sinit) */
static void fs_finalizeState_DeleteDecisionInfoWindowExit(GM_CTX) {
    return;
}

/* 0x80785E70: dFileSelect_c::initializeState_DeleteOtherDispOff (its StateID's, sinit) */
static void fs_initializeState_DeleteOtherDispOff(GM_CTX) {
    I2_FN(0x80785E70u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(0) = gm_u32(R(30) + 712);
        if (CMPS(R(31), R(0)) != 0) {
            R(3) = R(30);
            R(4) = R(31);
            R(5) = 0;
            BL(0x80785EA8u, hle_fn_2_15CA0);
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 2) > 0) break;
        GM_LOOP();
    }
}

/* 0x80785ED0: dFileSelect_c::executeState_DeleteOtherDispOff (its StateID's, sinit) */
static void fs_executeState_DeleteOtherDispOff(GM_CTX) {
    I2_FN(0x80785ED0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80785EF0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_DELETEFILECENTERMOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80785F14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80785F30: dFileSelect_c::finalizeState_DeleteOtherDispOff (its StateID's, sinit) */
static void fs_finalizeState_DeleteOtherDispOff(GM_CTX) {
    return;
}

/* 0x80785F40: dFileSelect_c::initializeState_DeleteFileCenterMove (its StateID's, sinit) */
static void fs_initializeState_DeleteFileCenterMove(GM_CTX) {
    R(4) = gm_u32(R(3) + 712);
    R(5) = 0;
    R(3) = R(3) + FS_LAYOUT;
    R(4) = R(4) + 31;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80785F60: dFileSelect_c::executeState_DeleteFileCenterMove (its StateID's, sinit) */
static void fs_executeState_DeleteFileCenterMove(GM_CTX) {
    I2_FN(0x80785F60u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80785F80u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_DELETECONFIRMATIONBUTTONONSTAG;
        ctx->ctr = R(12);
        { ctx->lr = 0x80785FA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80785FC0: dFileSelect_c::finalizeState_DeleteFileCenterMove (its StateID's, sinit) */
static void fs_finalizeState_DeleteFileCenterMove(GM_CTX) {
    return;
}

/* 0x80785FD0: dFileSelect_c::initializeState_DeleteConfirmationButtonOnStage (its StateID's, sinit) */
static void fs_initializeState_DeleteConfirmationButtonOnStage(GM_CTX) {
    I2_FN(0x80785FD0u);
    R(4) = 1;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x80785FF4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + FS_LAYOUT;
    R(4) = 2;
    R(5) = 0;
    BL(0x80786004u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80786020: dFileSelect_c::executeState_DeleteConfirmationButtonOnStage (its StateID's, sinit) */
static void fs_executeState_DeleteConfirmationButtonOnStage(GM_CTX) {
    I2_FN(0x80786020u);
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x8078603Cu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_CONFIRMATIONWINDOWOSSTAGE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80786060u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80786080: dFileSelect_c::finalizeState_DeleteConfirmationButtonOnStage (its StateID's, sinit) */
static void fs_finalizeState_DeleteConfirmationButtonOnStage(GM_CTX) {
    return;
}

/* 0x80786090: dFileSelect_c::initializeState_DeleteFileCenterToBack (its StateID's, sinit) */
static void fs_initializeState_DeleteFileCenterToBack(GM_CTX) {
    R(4) = gm_u32(R(3) + 712);
    R(5) = 1;
    R(3) = R(3) + FS_LAYOUT;
    R(4) = R(4) + 31;
    hle_resetAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x807860B0: dFileSelect_c::executeState_DeleteFileCenterToBack (its StateID's, sinit) */
static void fs_executeState_DeleteFileCenterToBack(GM_CTX) {
    I2_FN(0x807860B0u);
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x807860CCu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_DELETEOTHERDISPON;
        ctx->ctr = R(12);
        { ctx->lr = 0x807860F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80786110: dFileSelect_c::finalizeState_DeleteFileCenterToBack (its StateID's, sinit) */
static void fs_finalizeState_DeleteFileCenterToBack(GM_CTX) {
    return;
}

/* 0x80786120: dFileSelect_c::initializeState_DeleteOtherDispOn (its StateID's, sinit) */
static void fs_initializeState_DeleteOtherDispOn(GM_CTX) {
    I2_FN(0x80786120u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(0) = gm_u32(R(30) + 712);
        if (CMPS(R(31), R(0)) != 0) {
            R(3) = R(30);
            R(4) = R(31);
            R(5) = 1;
            BL(0x80786158u, hle_fn_2_15CA0);
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 2) > 0) break;
        GM_LOOP();
    }
}

/* 0x80786180: dFileSelect_c::executeState_DeleteOtherDispOn (its StateID's, sinit) */
static void fs_executeState_DeleteOtherDispOn(GM_CTX) {
    I2_FN(0x80786180u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + FS_LAYOUT;
    BL(0x807861A0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + FS_STATE);
        R(3) = R(31) + FS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = FS_SID_MULTIBUTTNONSTAGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807861C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807861E0: dFileSelect_c::finalizeState_DeleteOtherDispOn (its StateID's, sinit) */
static void fs_finalizeState_DeleteOtherDispOn(GM_CTX) {
    return;
}

/* 0x807861F0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80943DE0 + 0x78) */
static void fs_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80786200: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void fs_stateFct_build(GM_CTX) {
    I2_FN(0x80786200u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80786230u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80786260: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void fs_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80786270: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void fs_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80786290: sFState_c::execute (by use) */
static void fs_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807862B0: sFState_c::finalize (by use) */
static void fs_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807862D0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80943DE0 + 0x5C) */
static void fs_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807862E0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80943DE0 + 0x64) */
static void fs_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807862F0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80943DE0 + 0x6C) */
static void fs_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80786300: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80943DE0 + 0x70) */
static void fs_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80786310: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80943DE0 + 0x74) */
static void fs_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80786320: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80943DE0 + 0x7C) */
static void fs_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807863C0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void fs_sinit(GM_CTX) {
    I2_FN(0x807863C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 1616;
    NV_R(29, FS_PROFILE);
    R(3) = R(29) + 2336;
    NV_R(27, gm_u32(R(29) + 2336));
    R(6) = R(29) + 2348;
    R(5) = R(29) + 2360;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, FS_BSS_1F48);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 3920;
    R(10) = gm_u32(R(29) + 2348);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2360);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1556, R(27));
    gm_set_u32(sp + 1560, R(12));
    gm_set_u32(sp + 1564, R(11));
    gm_set_u32(sp + 1568, R(10));
    gm_set_u32(sp + 1572, R(9));
    gm_set_u32(sp + 1576, R(8));
    gm_set_u32(sp + 1580, R(7));
    gm_set_u32(sp + 1584, R(6));
    gm_set_u32(sp + 1588, R(0));
    BL(0x80786444u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 1580));
    NV_R(30, FS_DATA_4E10);
    R(12) = gm_u32(sp + 1584);
    NV_R(31, 0x80790000u);
    R(11) = gm_u32(sp + 1588);
    R(4) = R(31) - 31648;
    R(10) = gm_u32(sp + 1568);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 1572);
    R(8) = gm_u32(sp + 1576);
    R(7) = gm_u32(sp + 1556);
    R(6) = gm_u32(sp + 1560);
    R(0) = gm_u32(sp + 1564);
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
    BL(0x807864ACu, __register_global_object_8076D820);
    R(3) = R(29) + 2372;
    R(6) = R(29) + 2384;
    R(5) = R(29) + 2396;
    NV_R(27, gm_u32(R(29) + 2372));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3960;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 2384);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2396);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1520, R(27));
    gm_set_u32(sp + 1524, R(12));
    gm_set_u32(sp + 1528, R(11));
    gm_set_u32(sp + 1532, R(10));
    gm_set_u32(sp + 1536, R(9));
    gm_set_u32(sp + 1540, R(8));
    gm_set_u32(sp + 1544, R(7));
    gm_set_u32(sp + 1548, R(6));
    gm_set_u32(sp + 1552, R(0));
    BL(0x8078650Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 1544));
    R(12) = gm_u32(sp + 1548);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1552);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 1532);
    R(9) = gm_u32(sp + 1536);
    R(8) = gm_u32(sp + 1540);
    R(7) = gm_u32(sp + 1520);
    R(6) = gm_u32(sp + 1524);
    R(0) = gm_u32(sp + 1528);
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
    BL(0x80786568u, __register_global_object_8076D820);
    R(3) = R(29) + 2408;
    R(6) = R(29) + 2420;
    R(5) = R(29) + 2432;
    NV_R(27, gm_u32(R(29) + 2408));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3992;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 2420);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2432);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1484, R(27));
    gm_set_u32(sp + 1488, R(12));
    gm_set_u32(sp + 1492, R(11));
    gm_set_u32(sp + 1496, R(10));
    gm_set_u32(sp + 1500, R(9));
    gm_set_u32(sp + 1504, R(8));
    gm_set_u32(sp + 1508, R(7));
    gm_set_u32(sp + 1512, R(6));
    gm_set_u32(sp + 1516, R(0));
    BL(0x807865C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 1508));
    R(12) = gm_u32(sp + 1512);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1516);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 1496);
    R(9) = gm_u32(sp + 1500);
    R(8) = gm_u32(sp + 1504);
    R(7) = gm_u32(sp + 1484);
    R(6) = gm_u32(sp + 1488);
    R(0) = gm_u32(sp + 1492);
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
    BL(0x80786624u, __register_global_object_8076D820);
    R(3) = R(29) + 2444;
    R(6) = R(29) + 2456;
    R(5) = R(29) + 2468;
    NV_R(27, gm_u32(R(29) + 2444));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4048;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 2456);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2468);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1448, R(27));
    gm_set_u32(sp + 1452, R(12));
    gm_set_u32(sp + 1456, R(11));
    gm_set_u32(sp + 1460, R(10));
    gm_set_u32(sp + 1464, R(9));
    gm_set_u32(sp + 1468, R(8));
    gm_set_u32(sp + 1472, R(7));
    gm_set_u32(sp + 1476, R(6));
    gm_set_u32(sp + 1480, R(0));
    BL(0x80786684u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 1472));
    R(12) = gm_u32(sp + 1476);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1480);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 1460);
    R(9) = gm_u32(sp + 1464);
    R(8) = gm_u32(sp + 1468);
    R(7) = gm_u32(sp + 1448);
    R(6) = gm_u32(sp + 1452);
    R(0) = gm_u32(sp + 1456);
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
    BL(0x807866E0u, __register_global_object_8076D820);
    R(3) = R(29) + 2480;
    R(6) = R(29) + 2492;
    R(5) = R(29) + 2504;
    NV_R(27, gm_u32(R(29) + 2480));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4096;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 2492);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2504);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1412, R(27));
    gm_set_u32(sp + 1416, R(12));
    gm_set_u32(sp + 1420, R(11));
    gm_set_u32(sp + 1424, R(10));
    gm_set_u32(sp + 1428, R(9));
    gm_set_u32(sp + 1432, R(8));
    gm_set_u32(sp + 1436, R(7));
    gm_set_u32(sp + 1440, R(6));
    gm_set_u32(sp + 1444, R(0));
    BL(0x80786740u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 1436));
    R(12) = gm_u32(sp + 1440);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1444);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 1424);
    R(9) = gm_u32(sp + 1428);
    R(8) = gm_u32(sp + 1432);
    R(7) = gm_u32(sp + 1412);
    R(6) = gm_u32(sp + 1416);
    R(0) = gm_u32(sp + 1420);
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
    BL(0x8078679Cu, __register_global_object_8076D820);
    R(3) = R(29) + 2516;
    R(6) = R(29) + 2528;
    R(5) = R(29) + 2540;
    NV_R(27, gm_u32(R(29) + 2516));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4132;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 2528);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2540);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1376, R(27));
    gm_set_u32(sp + 1380, R(12));
    gm_set_u32(sp + 1384, R(11));
    gm_set_u32(sp + 1388, R(10));
    gm_set_u32(sp + 1392, R(9));
    gm_set_u32(sp + 1396, R(8));
    gm_set_u32(sp + 1400, R(7));
    gm_set_u32(sp + 1404, R(6));
    gm_set_u32(sp + 1408, R(0));
    BL(0x807867FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 1400));
    R(12) = gm_u32(sp + 1404);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1408);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 1388);
    R(9) = gm_u32(sp + 1392);
    R(8) = gm_u32(sp + 1396);
    R(7) = gm_u32(sp + 1376);
    R(6) = gm_u32(sp + 1380);
    R(0) = gm_u32(sp + 1384);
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
    BL(0x80786858u, __register_global_object_8076D820);
    R(3) = R(29) + 2552;
    R(6) = R(29) + 2564;
    R(5) = R(29) + 2576;
    NV_R(27, gm_u32(R(29) + 2552));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4180;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 2564);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2576);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1340, R(27));
    gm_set_u32(sp + 1344, R(12));
    gm_set_u32(sp + 1348, R(11));
    gm_set_u32(sp + 1352, R(10));
    gm_set_u32(sp + 1356, R(9));
    gm_set_u32(sp + 1360, R(8));
    gm_set_u32(sp + 1364, R(7));
    gm_set_u32(sp + 1368, R(6));
    gm_set_u32(sp + 1372, R(0));
    BL(0x807868B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 1364));
    R(12) = gm_u32(sp + 1368);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1372);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 1352);
    R(9) = gm_u32(sp + 1356);
    R(8) = gm_u32(sp + 1360);
    R(7) = gm_u32(sp + 1340);
    R(6) = gm_u32(sp + 1344);
    R(0) = gm_u32(sp + 1348);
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
    BL(0x80786914u, __register_global_object_8076D820);
    R(3) = R(29) + 2588;
    R(6) = R(29) + 2600;
    R(5) = R(29) + 2612;
    NV_R(27, gm_u32(R(29) + 2588));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4216;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 2600);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2612);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1304, R(27));
    gm_set_u32(sp + 1308, R(12));
    gm_set_u32(sp + 1312, R(11));
    gm_set_u32(sp + 1316, R(10));
    gm_set_u32(sp + 1320, R(9));
    gm_set_u32(sp + 1324, R(8));
    gm_set_u32(sp + 1328, R(7));
    gm_set_u32(sp + 1332, R(6));
    gm_set_u32(sp + 1336, R(0));
    BL(0x80786974u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(27, gm_u32(sp + 1328));
    R(12) = gm_u32(sp + 1332);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1336);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 1316);
    R(9) = gm_u32(sp + 1320);
    R(8) = gm_u32(sp + 1324);
    R(7) = gm_u32(sp + 1304);
    R(6) = gm_u32(sp + 1308);
    R(0) = gm_u32(sp + 1312);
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
    BL(0x807869D0u, __register_global_object_8076D820);
    R(3) = R(29) + 2624;
    R(6) = R(29) + 2636;
    R(5) = R(29) + 2648;
    NV_R(27, gm_u32(R(29) + 2624));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4256;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(29) + 2636);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2648);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1268, R(27));
    gm_set_u32(sp + 1272, R(12));
    gm_set_u32(sp + 1276, R(11));
    gm_set_u32(sp + 1280, R(10));
    gm_set_u32(sp + 1284, R(9));
    gm_set_u32(sp + 1288, R(8));
    gm_set_u32(sp + 1292, R(7));
    gm_set_u32(sp + 1296, R(6));
    gm_set_u32(sp + 1300, R(0));
    BL(0x80786A30u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(27, gm_u32(sp + 1292));
    R(12) = gm_u32(sp + 1296);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1300);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 1280);
    R(9) = gm_u32(sp + 1284);
    R(8) = gm_u32(sp + 1288);
    R(7) = gm_u32(sp + 1268);
    R(6) = gm_u32(sp + 1272);
    R(0) = gm_u32(sp + 1276);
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
    BL(0x80786A8Cu, __register_global_object_8076D820);
    R(3) = R(29) + 2660;
    R(6) = R(29) + 2672;
    R(5) = R(29) + 2684;
    NV_R(27, gm_u32(R(29) + 2660));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4316;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 592;
    R(10) = gm_u32(R(29) + 2672);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2684);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 1232, R(27));
    gm_set_u32(sp + 1236, R(12));
    gm_set_u32(sp + 1240, R(11));
    gm_set_u32(sp + 1244, R(10));
    gm_set_u32(sp + 1248, R(9));
    gm_set_u32(sp + 1252, R(8));
    gm_set_u32(sp + 1256, R(7));
    gm_set_u32(sp + 1260, R(6));
    gm_set_u32(sp + 1264, R(0));
    BL(0x80786AECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 592;
    NV_R(27, gm_u32(sp + 1256));
    R(12) = gm_u32(sp + 1260);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1264);
    R(5) = R(28) + 576;
    R(10) = gm_u32(sp + 1244);
    R(9) = gm_u32(sp + 1248);
    R(8) = gm_u32(sp + 1252);
    R(7) = gm_u32(sp + 1232);
    R(6) = gm_u32(sp + 1236);
    R(0) = gm_u32(sp + 1240);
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
    BL(0x80786B48u, __register_global_object_8076D820);
    R(3) = R(29) + 2696;
    R(6) = R(29) + 2708;
    R(5) = R(29) + 2720;
    NV_R(27, gm_u32(R(29) + 2696));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4368;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 656;
    R(10) = gm_u32(R(29) + 2708);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2720);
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
    BL(0x80786BA8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 656;
    NV_R(27, gm_u32(sp + 1220));
    R(12) = gm_u32(sp + 1224);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1228);
    R(5) = R(28) + 640;
    R(10) = gm_u32(sp + 1208);
    R(9) = gm_u32(sp + 1212);
    R(8) = gm_u32(sp + 1216);
    R(7) = gm_u32(sp + 1196);
    R(6) = gm_u32(sp + 1200);
    R(0) = gm_u32(sp + 1204);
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
    BL(0x80786C04u, __register_global_object_8076D820);
    R(3) = R(29) + 2732;
    R(6) = R(29) + 2744;
    R(5) = R(29) + 2756;
    NV_R(27, gm_u32(R(29) + 2732));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4424;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 720;
    R(10) = gm_u32(R(29) + 2744);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2756);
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
    BL(0x80786C64u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 720;
    NV_R(27, gm_u32(sp + 1184));
    R(12) = gm_u32(sp + 1188);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1192);
    R(5) = R(28) + 704;
    R(10) = gm_u32(sp + 1172);
    R(9) = gm_u32(sp + 1176);
    R(8) = gm_u32(sp + 1180);
    R(7) = gm_u32(sp + 1160);
    R(6) = gm_u32(sp + 1164);
    R(0) = gm_u32(sp + 1168);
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
    BL(0x80786CC0u, __register_global_object_8076D820);
    R(3) = R(29) + 2768;
    R(6) = R(29) + 2780;
    R(5) = R(29) + 2792;
    NV_R(27, gm_u32(R(29) + 2768));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4488;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 784;
    R(10) = gm_u32(R(29) + 2780);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2792);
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
    BL(0x80786D20u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 784;
    NV_R(27, gm_u32(sp + 1148));
    R(12) = gm_u32(sp + 1152);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1156);
    R(5) = R(28) + 768;
    R(10) = gm_u32(sp + 1136);
    R(9) = gm_u32(sp + 1140);
    R(8) = gm_u32(sp + 1144);
    R(7) = gm_u32(sp + 1124);
    R(6) = gm_u32(sp + 1128);
    R(0) = gm_u32(sp + 1132);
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
    BL(0x80786D7Cu, __register_global_object_8076D820);
    R(3) = R(29) + 2804;
    R(6) = R(29) + 2816;
    R(5) = R(29) + 2828;
    NV_R(27, gm_u32(R(29) + 2804));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4540;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 848;
    R(10) = gm_u32(R(29) + 2816);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2828);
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
    BL(0x80786DDCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 848;
    NV_R(27, gm_u32(sp + 1112));
    R(12) = gm_u32(sp + 1116);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1120);
    R(5) = R(28) + 832;
    R(10) = gm_u32(sp + 1100);
    R(9) = gm_u32(sp + 1104);
    R(8) = gm_u32(sp + 1108);
    R(7) = gm_u32(sp + 1088);
    R(6) = gm_u32(sp + 1092);
    R(0) = gm_u32(sp + 1096);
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
    BL(0x80786E38u, __register_global_object_8076D820);
    R(3) = R(29) + 2840;
    R(6) = R(29) + 2852;
    R(5) = R(29) + 2864;
    NV_R(27, gm_u32(R(29) + 2840));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4592;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 912;
    R(10) = gm_u32(R(29) + 2852);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2864);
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
    BL(0x80786E98u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 912;
    NV_R(27, gm_u32(sp + 1076));
    R(12) = gm_u32(sp + 1080);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1084);
    R(5) = R(28) + 896;
    R(10) = gm_u32(sp + 1064);
    R(9) = gm_u32(sp + 1068);
    R(8) = gm_u32(sp + 1072);
    R(7) = gm_u32(sp + 1052);
    R(6) = gm_u32(sp + 1056);
    R(0) = gm_u32(sp + 1060);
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
    BL(0x80786EF4u, __register_global_object_8076D820);
    R(3) = R(29) + 2876;
    R(6) = R(29) + 2888;
    R(5) = R(29) + 2900;
    NV_R(27, gm_u32(R(29) + 2876));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4644;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 976;
    R(10) = gm_u32(R(29) + 2888);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2900);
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
    BL(0x80786F54u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 976;
    NV_R(27, gm_u32(sp + 1040));
    R(12) = gm_u32(sp + 1044);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1048);
    R(5) = R(28) + 960;
    R(10) = gm_u32(sp + 1028);
    R(9) = gm_u32(sp + 1032);
    R(8) = gm_u32(sp + 1036);
    R(7) = gm_u32(sp + 1016);
    R(6) = gm_u32(sp + 1020);
    R(0) = gm_u32(sp + 1024);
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
    BL(0x80786FB0u, __register_global_object_8076D820);
    R(3) = R(29) + 2912;
    R(6) = R(29) + 2924;
    R(5) = R(29) + 2936;
    NV_R(27, gm_u32(R(29) + 2912));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4700;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1040;
    R(10) = gm_u32(R(29) + 2924);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2936);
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
    BL(0x80787010u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1040;
    NV_R(27, gm_u32(sp + 1004));
    R(12) = gm_u32(sp + 1008);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 1012);
    R(5) = R(28) + 1024;
    R(10) = gm_u32(sp + 992);
    R(9) = gm_u32(sp + 996);
    R(8) = gm_u32(sp + 1000);
    R(7) = gm_u32(sp + 980);
    R(6) = gm_u32(sp + 984);
    R(0) = gm_u32(sp + 988);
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
    BL(0x8078706Cu, __register_global_object_8076D820);
    R(3) = R(29) + 2948;
    R(6) = R(29) + 2960;
    R(5) = R(29) + 2972;
    NV_R(27, gm_u32(R(29) + 2948));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4748;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1104;
    R(10) = gm_u32(R(29) + 2960);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2972);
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
    BL(0x807870CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1104;
    NV_R(27, gm_u32(sp + 968));
    R(12) = gm_u32(sp + 972);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 976);
    R(5) = R(28) + 1088;
    R(10) = gm_u32(sp + 956);
    R(9) = gm_u32(sp + 960);
    R(8) = gm_u32(sp + 964);
    R(7) = gm_u32(sp + 944);
    R(6) = gm_u32(sp + 948);
    R(0) = gm_u32(sp + 952);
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
    BL(0x80787128u, __register_global_object_8076D820);
    R(3) = R(29) + 2984;
    R(6) = R(29) + 2996;
    R(5) = R(29) + 3008;
    NV_R(27, gm_u32(R(29) + 2984));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4808;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1168;
    R(10) = gm_u32(R(29) + 2996);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3008);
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
    BL(0x80787188u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1168;
    NV_R(27, gm_u32(sp + 932));
    R(12) = gm_u32(sp + 936);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 940);
    R(5) = R(28) + 1152;
    R(10) = gm_u32(sp + 920);
    R(9) = gm_u32(sp + 924);
    R(8) = gm_u32(sp + 928);
    R(7) = gm_u32(sp + 908);
    R(6) = gm_u32(sp + 912);
    R(0) = gm_u32(sp + 916);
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
    BL(0x807871E4u, __register_global_object_8076D820);
    R(3) = R(29) + 3020;
    R(6) = R(29) + 3032;
    R(5) = R(29) + 3044;
    NV_R(27, gm_u32(R(29) + 3020));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4848;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1232;
    R(10) = gm_u32(R(29) + 3032);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3044);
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
    BL(0x80787244u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1232;
    NV_R(27, gm_u32(sp + 896));
    R(12) = gm_u32(sp + 900);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 904);
    R(5) = R(28) + 1216;
    R(10) = gm_u32(sp + 884);
    R(9) = gm_u32(sp + 888);
    R(8) = gm_u32(sp + 892);
    R(7) = gm_u32(sp + 872);
    R(6) = gm_u32(sp + 876);
    R(0) = gm_u32(sp + 880);
    gm_set_u32(R(28) + 1232, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807872A0u, __register_global_object_8076D820);
    R(3) = R(29) + 3056;
    R(6) = R(29) + 3068;
    R(5) = R(29) + 3080;
    NV_R(27, gm_u32(R(29) + 3056));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4892;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1296;
    R(10) = gm_u32(R(29) + 3068);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3080);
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
    BL(0x80787300u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1296;
    NV_R(27, gm_u32(sp + 860));
    R(12) = gm_u32(sp + 864);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 868);
    R(5) = R(28) + 1280;
    R(10) = gm_u32(sp + 848);
    R(9) = gm_u32(sp + 852);
    R(8) = gm_u32(sp + 856);
    R(7) = gm_u32(sp + 836);
    R(6) = gm_u32(sp + 840);
    R(0) = gm_u32(sp + 844);
    gm_set_u32(R(28) + 1296, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8078735Cu, __register_global_object_8076D820);
    R(3) = R(29) + 3092;
    R(6) = R(29) + 3104;
    R(5) = R(29) + 3116;
    NV_R(27, gm_u32(R(29) + 3092));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4940;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1360;
    R(10) = gm_u32(R(29) + 3104);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3116);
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
    BL(0x807873BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1360;
    NV_R(27, gm_u32(sp + 824));
    R(12) = gm_u32(sp + 828);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 832);
    R(5) = R(28) + 1344;
    R(10) = gm_u32(sp + 812);
    R(9) = gm_u32(sp + 816);
    R(8) = gm_u32(sp + 820);
    R(7) = gm_u32(sp + 800);
    R(6) = gm_u32(sp + 804);
    R(0) = gm_u32(sp + 808);
    gm_set_u32(R(28) + 1360, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80787418u, __register_global_object_8076D820);
    R(3) = R(29) + 3128;
    R(6) = R(29) + 3140;
    R(5) = R(29) + 3152;
    NV_R(27, gm_u32(R(29) + 3128));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 4992;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1424;
    R(10) = gm_u32(R(29) + 3140);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3152);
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
    BL(0x80787478u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1424;
    NV_R(27, gm_u32(sp + 788));
    R(12) = gm_u32(sp + 792);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 796);
    R(5) = R(28) + 1408;
    R(10) = gm_u32(sp + 776);
    R(9) = gm_u32(sp + 780);
    R(8) = gm_u32(sp + 784);
    R(7) = gm_u32(sp + 764);
    R(6) = gm_u32(sp + 768);
    R(0) = gm_u32(sp + 772);
    gm_set_u32(R(28) + 1424, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807874D4u, __register_global_object_8076D820);
    R(3) = R(29) + 3164;
    R(6) = R(29) + 3176;
    R(5) = R(29) + 3188;
    NV_R(27, gm_u32(R(29) + 3164));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5040;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1488;
    R(10) = gm_u32(R(29) + 3176);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3188);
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
    BL(0x80787534u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1488;
    NV_R(27, gm_u32(sp + 752));
    R(12) = gm_u32(sp + 756);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 760);
    R(5) = R(28) + 1472;
    R(10) = gm_u32(sp + 740);
    R(9) = gm_u32(sp + 744);
    R(8) = gm_u32(sp + 748);
    R(7) = gm_u32(sp + 728);
    R(6) = gm_u32(sp + 732);
    R(0) = gm_u32(sp + 736);
    gm_set_u32(R(28) + 1488, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80787590u, __register_global_object_8076D820);
    R(3) = R(29) + 3200;
    R(6) = R(29) + 3212;
    R(5) = R(29) + 3224;
    NV_R(27, gm_u32(R(29) + 3200));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5088;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1552;
    R(10) = gm_u32(R(29) + 3212);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3224);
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
    BL(0x807875F0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1552;
    NV_R(27, gm_u32(sp + 716));
    R(12) = gm_u32(sp + 720);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 724);
    R(5) = R(28) + 1536;
    R(10) = gm_u32(sp + 704);
    R(9) = gm_u32(sp + 708);
    R(8) = gm_u32(sp + 712);
    R(7) = gm_u32(sp + 692);
    R(6) = gm_u32(sp + 696);
    R(0) = gm_u32(sp + 700);
    gm_set_u32(R(28) + 1552, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8078764Cu, __register_global_object_8076D820);
    R(3) = R(29) + 3236;
    R(6) = R(29) + 3248;
    R(5) = R(29) + 3260;
    NV_R(27, gm_u32(R(29) + 3236));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5136;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1616;
    R(10) = gm_u32(R(29) + 3248);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3260);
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
    BL(0x807876ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1616;
    NV_R(27, gm_u32(sp + 680));
    R(12) = gm_u32(sp + 684);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 688);
    R(5) = R(28) + 1600;
    R(10) = gm_u32(sp + 668);
    R(9) = gm_u32(sp + 672);
    R(8) = gm_u32(sp + 676);
    R(7) = gm_u32(sp + 656);
    R(6) = gm_u32(sp + 660);
    R(0) = gm_u32(sp + 664);
    gm_set_u32(R(28) + 1616, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80787708u, __register_global_object_8076D820);
    R(3) = R(29) + 3272;
    R(6) = R(29) + 3284;
    R(5) = R(29) + 3296;
    NV_R(27, gm_u32(R(29) + 3272));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5196;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1680;
    R(10) = gm_u32(R(29) + 3284);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3296);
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
    BL(0x80787768u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1680;
    NV_R(27, gm_u32(sp + 644));
    R(12) = gm_u32(sp + 648);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 652);
    R(5) = R(28) + 1664;
    R(10) = gm_u32(sp + 632);
    R(9) = gm_u32(sp + 636);
    R(8) = gm_u32(sp + 640);
    R(7) = gm_u32(sp + 620);
    R(6) = gm_u32(sp + 624);
    R(0) = gm_u32(sp + 628);
    gm_set_u32(R(28) + 1680, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807877C4u, __register_global_object_8076D820);
    R(3) = R(29) + 3308;
    R(6) = R(29) + 3320;
    R(5) = R(29) + 3332;
    NV_R(27, gm_u32(R(29) + 3308));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5248;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1744;
    R(10) = gm_u32(R(29) + 3320);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3332);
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
    BL(0x80787824u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1744;
    NV_R(27, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 616);
    R(5) = R(28) + 1728;
    R(10) = gm_u32(sp + 596);
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
    gm_set_u32(R(28) + 1744, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80787880u, __register_global_object_8076D820);
    R(3) = R(29) + 3344;
    R(6) = R(29) + 3356;
    R(5) = R(29) + 3368;
    NV_R(27, gm_u32(R(29) + 3344));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5304;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1808;
    R(10) = gm_u32(R(29) + 3356);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3368);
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
    BL(0x807878E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1808;
    NV_R(27, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 580);
    R(5) = R(28) + 1792;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
    gm_set_u32(R(28) + 1808, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8078793Cu, __register_global_object_8076D820);
    R(3) = R(29) + 3380;
    R(6) = R(29) + 3392;
    R(5) = R(29) + 3404;
    NV_R(27, gm_u32(R(29) + 3380));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5352;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1872;
    R(10) = gm_u32(R(29) + 3392);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3404);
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
    BL(0x8078799Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1872;
    NV_R(27, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 544);
    R(5) = R(28) + 1856;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
    gm_set_u32(R(28) + 1872, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807879F8u, __register_global_object_8076D820);
    R(3) = R(29) + 3416;
    R(6) = R(29) + 3428;
    R(5) = R(29) + 3440;
    NV_R(27, gm_u32(R(29) + 3416));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5412;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1936;
    R(10) = gm_u32(R(29) + 3428);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3440);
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
    BL(0x80787A58u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1936;
    NV_R(27, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 508);
    R(5) = R(28) + 1920;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(R(28) + 1936, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80787AB4u, __register_global_object_8076D820);
    R(3) = R(29) + 3452;
    R(6) = R(29) + 3464;
    R(5) = R(29) + 3476;
    NV_R(27, gm_u32(R(29) + 3452));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5460;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 2000;
    R(10) = gm_u32(R(29) + 3464);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3476);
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
    BL(0x80787B14u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 2000;
    NV_R(27, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 472);
    R(5) = R(28) + 1984;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(R(28) + 2000, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80787B70u, __register_global_object_8076D820);
    R(3) = R(29) + 3488;
    R(6) = R(29) + 3500;
    R(5) = R(29) + 3512;
    NV_R(27, gm_u32(R(29) + 3488));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5508;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 2064;
    R(10) = gm_u32(R(29) + 3500);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3512);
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
    BL(0x80787BD0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 2064;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 436);
    R(5) = R(28) + 2048;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32(R(28) + 2064, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80787C2Cu, __register_global_object_8076D820);
    R(3) = R(29) + 3524;
    R(6) = R(29) + 3536;
    R(5) = R(29) + 3548;
    NV_R(27, gm_u32(R(29) + 3524));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5560;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 2128;
    R(10) = gm_u32(R(29) + 3536);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3548);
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
    BL(0x80787C8Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 2128;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 400);
    R(5) = R(28) + 2112;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(28) + 2128, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80787CE8u, __register_global_object_8076D820);
    R(3) = R(29) + 3560;
    R(6) = R(29) + 3572;
    R(5) = R(29) + 3584;
    NV_R(27, gm_u32(R(29) + 3560));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5616;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 2192;
    R(10) = gm_u32(R(29) + 3572);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3584);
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
    BL(0x80787D48u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 2192;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 364);
    R(5) = R(28) + 2176;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(28) + 2192, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80787DA4u, __register_global_object_8076D820);
    R(3) = R(29) + 3596;
    R(6) = R(29) + 3608;
    R(5) = R(29) + 3620;
    NV_R(27, gm_u32(R(29) + 3596));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5664;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 2256;
    R(10) = gm_u32(R(29) + 3608);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3620);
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
    BL(0x80787E04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 2256;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 2240;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(28) + 2256, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80787E60u, __register_global_object_8076D820);
    R(3) = R(29) + 3632;
    R(6) = R(29) + 3644;
    R(5) = R(29) + 3656;
    NV_R(27, gm_u32(R(29) + 3632));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5724;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 2320;
    R(10) = gm_u32(R(29) + 3644);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3656);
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
    BL(0x80787EC0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 2320;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 2304;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(28) + 2320, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80787F1Cu, __register_global_object_8076D820);
    R(3) = R(29) + 3668;
    R(6) = R(29) + 3680;
    R(5) = R(29) + 3692;
    NV_R(27, gm_u32(R(29) + 3668));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5772;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 2384;
    R(10) = gm_u32(R(29) + 3680);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3692);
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
    BL(0x80787F7Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 2384;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 2368;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(28) + 2384, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80787FD8u, __register_global_object_8076D820);
    R(3) = R(29) + 3704;
    R(6) = R(29) + 3716;
    R(5) = R(29) + 3728;
    NV_R(27, gm_u32(R(29) + 3704));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5840;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 2448;
    R(10) = gm_u32(R(29) + 3716);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3728);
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
    BL(0x80788038u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 2448;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 2432;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 2448, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80788094u, __register_global_object_8076D820);
    R(3) = R(29) + 3740;
    R(6) = R(29) + 3752;
    R(5) = R(29) + 3764;
    NV_R(27, gm_u32(R(29) + 3740));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5892;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 2512;
    R(10) = gm_u32(R(29) + 3752);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3764);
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
    BL(0x807880F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 2512;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 2496;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 2512, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80788150u, __register_global_object_8076D820);
    R(3) = R(29) + 3776;
    R(6) = R(29) + 3788;
    R(5) = R(29) + 3800;
    NV_R(27, gm_u32(R(29) + 3776));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5936;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 2576;
    R(10) = gm_u32(R(29) + 3788);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3800);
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
    BL(0x807881B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 2576;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 2560;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 2576, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8078820Cu, __register_global_object_8076D820);
    R(3) = R(29) + 3812;
    R(6) = R(29) + 3824;
    R(5) = R(29) + 3836;
    NV_R(27, gm_u32(R(29) + 3812));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 5980;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 2640;
    R(10) = gm_u32(R(29) + 3824);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3836);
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
    BL(0x8078826Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 2640;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 2624;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 2640, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807882C8u, __register_global_object_8076D820);
    R(3) = R(29) + 3848;
    R(6) = R(29) + 3860;
    R(5) = R(29) + 3872;
    NV_R(27, gm_u32(R(29) + 3848));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 6036;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 2704;
    R(10) = gm_u32(R(29) + 3860);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3872);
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
    BL(0x80788328u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 2704;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 31648;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 2688;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 2704, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80788384u, __register_global_object_8076D820);
    R(3) = R(29) + 3884;
    R(6) = R(29) + 3896;
    R(5) = R(29) + 3908;
    NV_R(27, gm_u32(R(29) + 3884));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 6084;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 2768;
    R(10) = gm_u32(R(29) + 3896);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3908);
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
    BL(0x807883E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 2768;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 31648;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 2752;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 2768, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80788440u, __register_global_object_8076D820);
    R(11) = sp + 1616;
}

/* 0x80788550: the profile's build (GAME_OVER): new dGameOver_c */
static void go_build(GM_CTX) {
    I2_FN(0x80788550u);
    R(3) = 892;
    BL(0x80788564u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80788570u, hle_fn_2_1ADD0);
    }
}

/* 0x80788580: dGameOver_c::dGameOver_c (by use: the build's constructor, the vtable 0x80945168) */
static void go_ctor(GM_CTX) {
    I2_FN(0x80788580u);
    NV_R(29, R(3));
    BL(0x807885A0u, hle___ct__7dBase_cFv);
    R(3) = R(29) + GO_LAYOUT;
    R(4) = GO_VTABLE;
    gm_set_u32(R(29) + FB_VTABLE, R(4));
    BL(0x807885B4u, hle___ct__Q23m2d13EmbedLayout_cFv);
    NV_R(30, R(29) + 520);
    R(3) = R(30);
    BL(0x807885C0u, hle___ct__Q23EGG6EffectFv);
    NV_R(31, 0);
    R(3) = LEVEL_EFFECT_VT;
    R(10) = GO_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = GO_STATE_FCT_VT;
    R(7) = GO_STATE_VT;
    gm_set_u32(R(30) + 0, R(3));
    R(5) = R(29) + 824;
    R(4) = R(29) + 820;
    R(3) = R(29) + GO_STATE_MGR;
    gm_set_u32(R(30) + 276, R(31));
    R(6) = GO_SID_FADEINENDWAIT;
    gm_set_u32(R(30) + 280, R(31));
    gm_set_u8(R(30) + 284, (uint8_t)R(31));
    gm_set_u8(R(30) + 285, (uint8_t)R(31));
    gm_set_u32(R(30) + 288, R(31));
    gm_set_u32(R(30) + 292, R(31));
    gm_set_u32(R(29) + GO_STATE, R(10));
    gm_set_u32(R(29) + 820, R(9));
    gm_set_u32(R(29) + 824, R(8));
    gm_set_u32(R(29) + 828, R(7));
    gm_set_u32(R(29) + 832, R(29));
    gm_set_u32(R(29) + 836, R(31));
    BL(0x80788638u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(29) + 884, (uint8_t)R(31));
    R(3) = GO_VTABLE2;
    gm_set_u32(R(29) + GO_STATE, R(3));
    R(3) = R(29);
}

/* 0x80788670: sFState_c<dGameOver_c>'s destructor (this, flags; vtable 0x80945230) (by use) */
static void go_state_dtor(GM_CTX) {
    I2_FN(0x80788670u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80788698u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x807886B0: sFStateFct_c<dGameOver_c>'s destructor (this, flags; vtable 0x80945218) (by use) */
static void go_stateFct_dtor(GM_CTX) {
    I2_FN(0x807886B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807886D8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x807886F0: dStateMgr_c<dGameOver_c>'s destructor (this, flags; vtable 0x809451E8) (by use) */
static void go_stateMgr_dtor(GM_CTX) {
    I2_FN(0x807886F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80788724u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80788734u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80788750: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void go_sw_dtor(GM_CTX) {
    I2_FN(0x80788750u);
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
            BL(0x80788788u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80788798u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x807887C0: dGameOver_c::dtor (vtable 0x80945168 + 0x48) */
static void go_dtor(GM_CTX) {
    I2_FN(0x807887C0u);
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
                BL(0x80788804u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    { uint32_t a_ = R(29); R(31) = a_ + 0x208u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = LEVEL_EFFECT_VT;
        gm_set_u32(R(31) + 0, R(4));
        BL(0x80788820u, hle_cleanup__Q23mEf13levelEffect_cFv);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80788834u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(29) + GO_LAYOUT;
    R(4) = -1;
    BL(0x80788840u, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(29);
    R(4) = 0;
    BL(0x8078884Cu, hle___dt__7dBase_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x8078885Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80788880: dGameOver_c::create (vtable 0x80945168 + 0x8) */
static void go_create(GM_CTX) {
    I2_FN(0x80788880u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 884);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x807888ACu, hle_fn_2_1B170);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = 144;
    gm_set_u8(R(31) + 124, (uint8_t)R(0));
    R(3) = R(31) + GO_LAYOUT;
    BL(0x807888CCu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + GO_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x807888DCu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(6) = gm_u32(R(31) + 876);
    R(4) = 1;
    R(0) = 0;
    R(3) = 1;
    R(5) = gm_u8(R(6) + 187);
    R(5) = R(5) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(5));
    gm_set_u8(R(31) + 884, (uint8_t)R(4));
    gm_set_u8(R(31) + 885, (uint8_t)R(0));
    gm_set_u8(R(31) + 886, (uint8_t)R(0));
}

/* 0x80788920: the layout: its archive (the name built with strncat), animations, groups, panes .. (EmbedLayout_c) (by use) */
static void go_initLayout(GM_CTX) {
    I2_FN(0x80788920u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    NV_R(31, GO_DATA_4E48);
    NV_R(30, R(3));
    R(4) = R(31) + 676;
    R(3) = R(3) + GO_LAYOUT;
    BL(0x80788950u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = sp + 8;
    R(4) = 0;
    R(5) = 100;
    BL(0x80788970u, memset_800046B4);
    R(3) = sp + 8;
    R(4) = R(31) + 700;
    R(5) = 99;
    BL(0x80788980u, strncat_802E1A68);
    BL(0x80788984u, hle_fn_800B4600);
    R(0) = R(3) & 0xFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    int skip_17 = 0;
    int skip_18 = 0;
    int skip_19 = 0;
    int skip_20 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_17 = 1;
        }
        if (!skip_17) {
            if (CMPS(R(0), 5) == 0) {
                skip_18 = 1;
            }
            if (!skip_18) {
                if (CMPS(R(0), 4) == 0) {
                    skip_19 = 1;
                }
                if (!skip_19) {
                    R(3) = sp + 8;
                    R(4) = R(31) + 712;
                    R(5) = 99;
                    BL(0x807889B8u, strncat_802E1A68);
                    skip_20 = 1;
                }
            }
        }
    }
    if (!skip_20) {
        if (!skip_19) {
            if (!skip_18) {
                if (!skip_17) {
                    R(3) = sp + 8;
                    R(4) = R(31) + 724;
                    R(5) = 99;
                    BL(0x807889CCu, strncat_802E1A68);
                    skip_20 = 1;
                }
                if (!skip_20) {
                    R(3) = sp + 8;
                    R(4) = R(31) + 736;
                    R(5) = 99;
                    BL(0x807889E0u, strncat_802E1A68);
                    skip_20 = 1;
                }
            }
            if (!skip_20) {
                R(3) = sp + 8;
                R(4) = R(31) + 748;
                R(5) = 99;
                BL(0x807889F4u, strncat_802E1A68);
                skip_20 = 1;
            }
        }
        if (!skip_20) {
            R(3) = sp + 8;
            R(4) = R(31) + 760;
            R(5) = 99;
            BL(0x80788A08u, strncat_802E1A68);
        }
    }
    R(3) = sp + 8;
    R(4) = R(31) + 772;
    R(5) = 99;
    BL(0x80788A18u, strncat_802E1A68);
    R(12) = gm_u32(R(30) + 120);
    R(3) = R(30) + GO_LAYOUT;
    R(4) = sp + 8;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80788A34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    BL(0x80788A38u, hle_fn_800B4600);
    R(0) = R(3) & 0xFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    int skip_21 = 0;
    int skip_22 = 0;
    int skip_23 = 0;
    int skip_24 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_21 = 1;
        }
        if (!skip_21) {
            if (CMPS(R(0), 5) == 0) {
                skip_22 = 1;
            }
            if (!skip_22) {
                if (CMPS(R(0), 4) == 0) {
                    skip_23 = 1;
                }
                if (!skip_23) {
                    R(3) = R(30) + GO_LAYOUT;
                    R(4) = R(31) + 168;
                    R(5) = 3;
                    BL(0x80788A6Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
                    skip_24 = 1;
                }
            }
        }
    }
    if (!skip_24) {
        if (!skip_23) {
            if (!skip_22) {
                if (!skip_21) {
                    R(3) = R(30) + GO_LAYOUT;
                    R(4) = R(31) + 280;
                    R(5) = 3;
                    BL(0x80788A80u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
                    skip_24 = 1;
                }
                if (!skip_24) {
                    R(3) = R(30) + GO_LAYOUT;
                    R(4) = R(31) + 392;
                    R(5) = 3;
                    BL(0x80788A94u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
                    skip_24 = 1;
                }
            }
            if (!skip_24) {
                R(3) = R(30) + GO_LAYOUT;
                R(4) = R(31) + 504;
                R(5) = 3;
                BL(0x80788AA8u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
                skip_24 = 1;
            }
        }
        if (!skip_24) {
            R(3) = R(30) + GO_LAYOUT;
            R(4) = R(31) + 616;
            R(5) = 3;
            BL(0x80788ABCu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        }
    }
    R(3) = R(30) + GO_LAYOUT;
    R(4) = R(31) + 640;
    R(6) = 3;
    R(5) = GO_RO_42DC;
    BL(0x80788AD4u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
    R(3) = R(30) + GO_LAYOUT;
    BL(0x80788ADCu, hle_CBGetBytesAvailableForRead);
    gm_set_u32(R(30) + 876, R(3));
    R(3) = R(30) + GO_LAYOUT;
    R(4) = R(31) + 672;
    R(5) = R(30) + 880;
    R(6) = 1;
    BL(0x80788AF4u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
    R(3) = 1;
}

/* 0x80788B10: dGameOver_c::execute (vtable 0x80945168 + 0x20) */
static void go_execute(GM_CTX) {
    I2_FN(0x80788B10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 884);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 886);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 816; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80788B4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + GO_LAYOUT;
            BL(0x80788B54u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + GO_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80788B68u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x80788B70u, hle_fn_2_1B440);
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80788B90: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945168 + 0x60) */
static void go_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80788BA0: dGameOver_c::draw (vtable 0x80945168 + 0x2C) */
static void go_draw(GM_CTX) {
    I2_FN(0x80788BA0u);
    R(0) = gm_u8(R(3) + 884);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 886);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x80788BCCu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80788BE0: dGameOver_c::doDelete (vtable 0x80945168 + 0x14) */
static void go_doDelete(GM_CTX) {
    R(3) = R(3) + GO_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80788BF0: probably the effect's position from a pane (GetPosForLayoutEffect) (by use) */
static void go_effectPos(GM_CTX) {
    I2_FN(0x80788BF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(0, F_0_42E8);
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
    BL(0x80788C98u, hle_GetPosForLayoutEffect__FP7Point3db);
    R(12) = gm_u32(R(29) + 520);
    R(3) = R(29) + 520;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = GO_DATA_5154;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80788CC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80788CE0: dGameOver_c::initializeState_FadeInEndWait (its StateID's, sinit) */
static void go_initializeState_FadeInEndWait(GM_CTX) {
    return;
}

/* 0x80788CF0: dGameOver_c::executeState_FadeInEndWait (its StateID's, sinit) */
static void go_executeState_FadeInEndWait(GM_CTX) {
    I2_FN(0x80788CF0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(FADER_P);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80788D1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + GO_STATE);
        R(3) = R(31) + GO_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = GO_SID_ONSTAGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80788D48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80788D60: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945168 + 0x68) */
static void go_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80788D70: dGameOver_c::finalizeState_FadeInEndWait (its StateID's, sinit) */
static void go_finalizeState_FadeInEndWait(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 816;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    hle_startSystemSe__11SndAudioMgrFUiUl(ctx, base); return;
}

/* 0x80788D90: dGameOver_c::initializeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void go_initializeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x80788D90u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + GO_LAYOUT;
    BL(0x80788DB4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(R(31) + 876);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x80788DE0: dGameOver_c::executeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void go_executeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x80788DE0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + GO_LAYOUT;
    BL(0x80788E00u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + GO_STATE);
        R(3) = R(31) + GO_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = GO_SID_DISPENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80788E24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80788E40: dGameOver_c::finalizeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void go_finalizeState_OnStageAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80788E50: dGameOver_c::initializeState_DispEndWait (its StateID's, sinit) */
static void go_initializeState_DispEndWait(GM_CTX) {
    I2_FN(0x80788E50u);
    R(4) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + GO_LAYOUT;
    BL(0x80788E70u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    R(0) = 0;
    gm_set_u32(R(31) + 888, R(0));
}

/* 0x80788E90: dGameOver_c::executeState_DispEndWait (its StateID's, sinit) */
static void go_executeState_DispEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 888);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 888, R(0));
    if (CMPS(R(0), 60) < 0) return;
    { uint32_t ea_ = R(3) + GO_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = GO_SID_EXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80788EBC: (empty; no StateID or vtable here refers to it) (by use) */
static void go_noop_88ebc(GM_CTX) {
    return;
}

/* 0x80788EC0: dGameOver_c::finalizeState_DispEndWait (its StateID's, sinit) */
static void go_finalizeState_DispEndWait(GM_CTX) {
    R(4) = 1;
    R(3) = R(3) + GO_LAYOUT;
    hle_fn_800C9490(ctx, base); return;
}

/* 0x80788ED0: dGameOver_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void go_initializeState_ExitAnimeEndWait(GM_CTX) {
    R(4) = 2;
    R(5) = 0;
    R(3) = R(3) + GO_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80788EE0: dGameOver_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void go_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80788EE0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + GO_LAYOUT;
    BL(0x80788F00u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + GO_STATE);
        R(3) = R(31) + GO_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = GO_SID_ONSTAGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80788F24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        R(0) = 0;
        gm_set_u8(R(31) + 885, (uint8_t)R(3));
        gm_set_u8(R(31) + 886, (uint8_t)R(0));
    }
}

/* 0x80788F50: dGameOver_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void go_finalizeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80788F50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 496;
    R(3) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(23, gm_u32(SAVE_MNG_P));
    R(4) = -1;
    NV_R(19, gm_u32(INFO_P));
    R(3) = R(23);
    BL(0x80788F80u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(17, gm_u8(R(23) + 38));
    NV_R(18, R(3));
    NV_R(20, sp + 8);
    NV_R(21, 0);
    NV_R(17, (int8_t)R(17));
    for (;;) {
        R(3) = R(18);
        R(4) = R(21);
        BL(0x80788FA0u, hle_fn_800CE320);
        NV_R(21, R(21) + 1);
        gm_set_u8(R(20) + 0, (uint8_t)R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(21), 4);
        NV_R(20, R(20) + 1);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 0x80430000u;
    NV_R(21, sp + 12);
    NV_R(28, gm_u32(PY_SCORE));
    NV_R(22, 0);
    for (;;) {
        NV_R(20, R(21));
        NV_R(24, 0);
        for (;;) {
            R(3) = R(18);
            R(4) = R(22);
            R(5) = R(24);
            R(6) = 0;
            BL(0x80788FE0u, hle_fn_800CE260_entry);
            NV_R(24, R(24) + 1);
            gm_set_u8(R(20) + 0, (uint8_t)R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(24), 42);
            NV_R(20, R(20) + 1);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        NV_R(22, R(22) + 1);
        NV_R(21, R(21) + 42);
        if (CMPS(R(22), 10) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(18);
    R(4) = 2;
    R(5) = 3;
    R(6) = 1;
    BL(0x80789018u, hle_fn_800CE260_entry);
    R(4) = 0x80350000u;
    NV_R(30, R(4) + 20064);
    NV_R(22, gm_u32(PY_PLAYER_TYPE));
    NV_R(26, gm_u32(R(30) + 4));
    R(6) = PY_REST;
    NV_R(25, gm_u32(R(30) + 8));
    R(0) = rotl32(R(22), 2) & 0xFFFFFFFCu;
    R(5) = rotl32(R(26), 2) & 0xFFFFFFFCu;
    NV_R(24, gm_u32(R(30) + 12));
    R(4) = rotl32(R(25), 2) & 0xFFFFFFFCu;
    NV_R(27, gm_u32(R(6) + R(0)));
    R(0) = rotl32(R(24), 2) & 0xFFFFFFFCu;
    NV_R(20, gm_u32(R(6) + R(5)));
    NV_R(21, gm_u32(R(6) + R(4)));
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(6) + R(0)));
    BL(0x80789060u, hle_initGame__8dGameComFv);
    R(3) = R(23);
    R(4) = R(17);
    BL(0x8078906Cu, hle_fn_800E1840);
    NV_R(17, 0);
    for (;;) {
        R(3) = R(19);
        R(4) = R(17);
        BL(0x8078907Cu, hle_fn_800BB3C0);
        NV_R(17, R(17) + 1);
        if (CMPS(R(17), 7) >= 0) break;
        GM_LOOP();
    }
    R(11) = rotl32(R(22), 2) & 0xFFFFFFFCu;
    R(10) = PY_REST;
    gm_set_u32(R(10) + R(11), R(27));
    R(5) = rotl32(R(26), 2) & 0xFFFFFFFCu;
    R(8) = PY_COIN;
    R(7) = PY_PLAYER_MODE;
    R(9) = 0;
    R(6) = PY_CREATE_ITEM;
    gm_set_u32(R(8) + R(11), R(9));
    R(4) = rotl32(R(25), 2) & 0xFFFFFFFCu;
    R(12) = 0x80350000u;
    R(3) = 0x80430000u;
    gm_set_u32(R(10) + R(5), R(20));
    R(0) = rotl32(R(24), 2) & 0xFFFFFFFCu;
    NV_R(27, sp + 8);
    NV_R(17, 0);
    gm_set_u32(R(7) + R(11), R(9));
    gm_set_u32(R(6) + R(11), R(9));
    gm_set_u32(R(8) + R(5), R(9));
    gm_set_u32(R(7) + R(5), R(9));
    gm_set_u32(R(6) + R(5), R(9));
    gm_set_u32(R(10) + R(4), R(21));
    gm_set_u32(R(8) + R(4), R(9));
    gm_set_u32(R(7) + R(4), R(9));
    gm_set_u32(R(6) + R(4), R(9));
    gm_set_u32(PY_PLAYER_TYPE, R(22));
    gm_set_u32(R(30) + 4, R(26));
    gm_set_u32(R(30) + 8, R(25));
    gm_set_u32(R(30) + 12, R(24));
    gm_set_u32(R(10) + R(0), R(31));
    gm_set_u32(R(8) + R(0), R(9));
    gm_set_u32(R(7) + R(0), R(9));
    gm_set_u32(R(6) + R(0), R(9));
    gm_set_u32(PY_SCORE, R(28));
    for (;;) {
        R(0) = gm_u8(R(27) + 0);
        R(3) = R(18);
        R(4) = R(17);
        R(5) = (int8_t)R(0);
        BL(0x80789134u, hle_fn_800CE310);
        NV_R(17, R(17) + 1);
        NV_R(27, R(27) + 1);
        if (CMPS(R(17), 4) >= 0) break;
        GM_LOOP();
    }
    NV_R(19, sp + 12);
    NV_R(20, 0);
    for (;;) {
        NV_R(17, R(19));
        NV_R(21, 0);
        for (;;) {
            R(7) = gm_u8(R(17) + 0);
            R(3) = R(18);
            R(4) = R(20);
            R(5) = R(21);
            R(6) = 0;
            BL(0x8078916Cu, hle_fn_800CE260);
            NV_R(21, R(21) + 1);
            NV_R(17, R(17) + 1);
            if (CMPS(R(21), 42) >= 0) break;
            GM_LOOP();
        }
        NV_R(20, R(20) + 1);
        NV_R(19, R(19) + 42);
        if (CMPS(R(20), 10) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(18);
    R(7) = R(29) & 0xFFu;
    R(4) = 2;
    R(5) = 3;
    R(6) = 1;
    BL(0x807891A4u, hle_fn_800CE260);
    R(3) = 1;
    BL(0x807891ACu, hle_fn_800FBD30);
    R(11) = sp + 496;
}

/* 0x807891D0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void go_stateFct_build(GM_CTX) {
    I2_FN(0x807891D0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80789200u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80789230: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void go_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80789240: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void go_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80789260: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void go_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80789280: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void go_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807892A0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945168 + 0x5C) */
static void go_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807892B0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945168 + 0x64) */
static void go_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807892C0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945168 + 0x6C) */
static void go_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807892D0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945168 + 0x70) */
static void go_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807892E0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945168 + 0x74) */
static void go_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807892F0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945168 + 0x78) */
static void go_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80789300: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945168 + 0x7C) */
static void go_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807893A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void go_sinit(GM_CTX) {
    I2_FN(0x807893A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    R(4) = GO_RO_42D8;
    R(3) = 0x80430000u;
    NV_R(29, GO_DATA_4E48);
    LFS(2, R(4) + 20);
    R(6) = R(29) + 16;
    LFS(1, R(4) + 24);
    LFS(0, R(4) + 28);
    R(0) = gm_u32(OBJ_INIT_12);
    NV_R(28, GO_BSS_2A48);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_GO_DESTROYFORCELIST;
    R(5) = R(28) + 0;
    STFS(sp + 152, 2);
    R(3) = 0;
    STFS(sp + 156, 1);
    STFS(sp + 160, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x80789414u, __register_global_object_8076D820);
    R(7) = R(29) + 1152;
    R(6) = R(29) + 1164;
    R(5) = R(29) + 1176;
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(OBJ_INIT_G));
    R(4) = R(29) + 1296;
    NV_R(27, gm_u32(R(29) + 1152));
    R(3) = R(28) + 32;
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 1164);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1176);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80789480u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 32;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, GO_DATA_53F4);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80790000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 26784;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28) + 16;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x807894E8u, __register_global_object_8076D820);
    R(3) = R(29) + 1188;
    R(6) = R(29) + 1200;
    R(5) = R(29) + 1212;
    NV_R(27, gm_u32(R(29) + 1188));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1332;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 96;
    R(10) = gm_u32(R(29) + 1200);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1212);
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
    BL(0x80789548u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 96;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 26784;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 80;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x807895A4u, __register_global_object_8076D820);
    R(3) = R(29) + 1224;
    R(6) = R(29) + 1236;
    R(5) = R(29) + 1248;
    NV_R(27, gm_u32(R(29) + 1224));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1376;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 160;
    R(10) = gm_u32(R(29) + 1236);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1248);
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
    BL(0x80789604u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 160;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 26784;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 144;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x80789660u, __register_global_object_8076D820);
    R(3) = R(29) + 1260;
    R(6) = R(29) + 1272;
    R(5) = R(29) + 1284;
    NV_R(27, gm_u32(R(29) + 1260));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1412;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 224;
    R(10) = gm_u32(R(29) + 1272);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1284);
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
    BL(0x807896C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 224;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 26784;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 208;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 224, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8078971Cu, __register_global_object_8076D820);
    R(11) = sp + 192;
}

/* 0x80789740: the unit's static dWmLib::ForceInCourseList_t (36 bytes) destroyed with gm_coin_course.c's unit's destructor (__destroy_arr; the static init registers it) (by use) */
static void go_destroyForceList(GM_CTX) {
    R(3) = GO_DATA_4E58;
    R(5) = 36;
    R(4) = FORCE_LIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void mf_test_walk(GM_CTX, int which);   /* (below: RT_TEST_FILESEL) */
static void mf_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=filesel) */
GM_HLE_VOID(fn_2_F370, A(0), DF_SIZE) { df_build(GM_PASS); }
GM_HLE_VOID(fn_2_F3A0, A(0), DF_SIZE) { df_ctor(GM_PASS); }
GM_HLE_VOID(fn_2_F4A0, A(0), DF_SIZE) { df_levelEffect_ctor(GM_PASS); }
GM_HLE_INT (fn_2_F500, A(0), DF_SIZE) { df_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_F540, A(0), DF_SIZE) { df_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_F580, A(0), DF_SIZE) { df_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_F5E0, A(0), DF_SIZE) { df_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_F650, A(0), DF_SIZE) { df_dtor(GM_PASS); }
GM_HLE_INT (fn_2_F710, A(0), DF_SIZE) { df_create(GM_PASS); }
GM_HLE_INT (fn_2_F7C0, A(0), DF_SIZE) { df_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_F900, A(0), DF_SIZE) { df_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_F960, A(0), DF_SIZE) { df_execute(GM_PASS); }
GM_HLE_VOID(fn_2_FA00, A(0), DF_SIZE) { df_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_FA10, A(0), DF_SIZE) { df_draw(GM_PASS); }
GM_HLE_VOID(fn_2_FA50, A(0), DF_SIZE) { df_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_FA60, A(0), DF_SIZE) { df_effects(GM_PASS); }
GM_HLE_VOID(fn_2_FBF0, A(0), DF_SIZE) { df_initializeState_InitialSetup(GM_PASS); }
GM_HLE_VOID(fn_2_FCA0, A(0), DF_SIZE) { df_executeState_InitialSetup(GM_PASS); }
GM_HLE_VOID(fn_2_FCC0, A(0), DF_SIZE) { df_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_FCD0, A(0), DF_SIZE) { df_finalizeState_InitialSetup(GM_PASS); }
GM_HLE_VOID(fn_2_FD20, A(0), DF_SIZE) { df_initializeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_FD30, A(0), DF_SIZE) { df_executeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_FE70, A(0), DF_SIZE) { df_finalizeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_FE80, A(0), DF_SIZE) { df_initializeState_OnAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_FEC0, A(0), DF_SIZE) { df_executeState_OnAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_FF20, A(0), DF_SIZE) { df_finalizeState_OnAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_FF30, A(0), DF_SIZE) { df_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_FF70, A(0), DF_SIZE) { df_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_10000, A(0), DF_SIZE) { df_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_10010, A(0), DF_SIZE) { df_initializeState_InterruptSaveMarkExit(GM_PASS); }
GM_HLE_VOID(fn_2_10060, A(0), DF_SIZE) { df_executeState_InterruptSaveMarkExit(GM_PASS); }
GM_HLE_VOID(fn_2_100C0, A(0), DF_SIZE) { df_finalizeState_InterruptSaveMarkExit(GM_PASS); }
GM_HLE_VOID(fn_2_100D0, A(0), DF_SIZE) { df_initializeState_SelectCopyFileAnimeStart(GM_PASS); }
GM_HLE_VOID(fn_2_10110, A(0), DF_SIZE) { df_executeState_SelectCopyFileAnimeStart(GM_PASS); }
GM_HLE_VOID(fn_2_10130, A(0), DF_SIZE) { df_finalizeState_SelectCopyFileAnimeStart(GM_PASS); }
GM_HLE_VOID(fn_2_10140, A(0), DF_SIZE) { df_initializeState_OffAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_101A0, A(0), DF_SIZE) { df_executeState_OffAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_10220, A(0), DF_SIZE) { df_finalizeState_OffAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_10230, A(0), DF_SIZE) { df_dispFileInfo(GM_PASS); }
GM_HLE_VOID(fn_2_10420, A(0), DF_SIZE) { df_updateFile(GM_PASS); }
GM_HLE_INT (fn_2_105F0, A(0), DF_SIZE) { df_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_10650, A(0), DF_SIZE) { df_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_10660, A(0), DF_SIZE) { df_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_10680, A(0), DF_SIZE) { df_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_106A0, A(0), DF_SIZE) { df_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_106C0, A(0), DF_SIZE) { df_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_106D0, A(0), DF_SIZE) { df_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_106E0, A(0), DF_SIZE) { df_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_106F0, A(0), DF_SIZE) { df_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_10700, A(0), DF_SIZE) { df_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_10710, A(0), DF_SIZE) { df_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_10720, A(0), DF_SIZE) { df_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_107C0, A(0), DF_SIZE) { df_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_10E20, A(0), DM_SIZE) { dm_build(GM_PASS); }
GM_HLE_INT (fn_2_10E50, A(0), DM_SIZE) { dm_ctor(GM_PASS); }
GM_HLE_INT (fn_2_10F00, A(0), DM_SIZE) { dm_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_10F40, A(0), DM_SIZE) { dm_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_10F80, A(0), DM_SIZE) { dm_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_10FE0, A(0), DM_SIZE) { dm_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11050, A(0), DM_SIZE) { dm_dtor(GM_PASS); }
GM_HLE_INT (fn_2_110E0, A(0), DM_SIZE) { dm_create(GM_PASS); }
GM_HLE_INT (fn_2_11180, A(0), DM_SIZE) { dm_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_11240, A(0), DM_SIZE) { dm_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_11280, A(0), DM_SIZE) { dm_execute(GM_PASS); }
GM_HLE_VOID(fn_2_112F0, A(0), DM_SIZE) { dm_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_11300, A(0), DM_SIZE) { dm_draw(GM_PASS); }
GM_HLE_VOID(fn_2_11340, A(0), DM_SIZE) { dm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_11350, A(0), DM_SIZE) { dm_initializeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_11360, A(0), DM_SIZE) { dm_executeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_11384, A(0), DM_SIZE) { dm_noop_7eb34(GM_PASS); }
GM_HLE_VOID(fn_2_11390, A(0), DM_SIZE) { dm_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_113A0, A(0), DM_SIZE) { dm_finalizeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_113B0, A(0), DM_SIZE) { dm_initializeState_StartAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_11500, A(0), DM_SIZE) { dm_executeState_StartAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_11560, A(0), DM_SIZE) { dm_finalizeState_StartAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_11580, A(0), DM_SIZE) { dm_initializeState_ExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_11590, A(0), DM_SIZE) { dm_executeState_ExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_115B4, A(0), DM_SIZE) { dm_noop_7ed64(GM_PASS); }
GM_HLE_VOID(fn_2_115C0, A(0), DM_SIZE) { dm_finalizeState_ExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_115D0, A(0), DM_SIZE) { dm_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_11620, A(0), DM_SIZE) { dm_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_11680, A(0), DM_SIZE) { dm_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_116A0, A(0), DM_SIZE) { dm_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_11700, A(0), DM_SIZE) { dm_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_11710, A(0), DM_SIZE) { dm_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_11730, A(0), DM_SIZE) { dm_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_11750, A(0), DM_SIZE) { dm_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_11770, A(0), DM_SIZE) { dm_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_11780, A(0), DM_SIZE) { dm_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_11790, A(0), DM_SIZE) { dm_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_117A0, A(0), DM_SIZE) { dm_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_117B0, A(0), DM_SIZE) { dm_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_117C0, A(0), DM_SIZE) { dm_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_117D0, A(0), DM_SIZE) { dm_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_11870, A(0), DM_SIZE) { dm_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_11CE0, A(0), DG_SIZE) { dg_build(GM_PASS); }
GM_HLE_INT (fn_2_11D10, A(0), DG_SIZE) { dg_ctor(GM_PASS); }
GM_HLE_INT (fn_2_11DC0, A(0), DG_SIZE) { dg_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11E00, A(0), DG_SIZE) { dg_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11E40, A(0), DG_SIZE) { dg_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11EA0, A(0), DG_SIZE) { dg_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11F10, A(0), DG_SIZE) { dg_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11FA0, A(0), DG_SIZE) { dg_create(GM_PASS); }
GM_HLE_INT (fn_2_12040, A(0), DG_SIZE) { dg_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_12120, A(0), DG_SIZE) { dg_execute(GM_PASS); }
GM_HLE_VOID(fn_2_121A0, A(0), DG_SIZE) { dg_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_121B0, A(0), DG_SIZE) { dg_draw(GM_PASS); }
GM_HLE_VOID(fn_2_121F0, A(0), DG_SIZE) { dg_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_12200, A(0), DG_SIZE) { dg_noopExec(GM_PASS); }
GM_HLE_VOID(fn_2_12210, A(0), DG_SIZE) { dg_initializeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_12220, A(0), DG_SIZE) { dg_executeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_12290, A(0), DG_SIZE) { dg_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_122A0, A(0), DG_SIZE) { dg_finalizeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_122B0, A(0), DG_SIZE) { dg_initializeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_12300, A(0), DG_SIZE) { dg_executeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_12360, A(0), DG_SIZE) { dg_finalizeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_12370, A(0), DG_SIZE) { dg_initializeState_DispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_123B0, A(0), DG_SIZE) { dg_executeState_DispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_123DC, A(0), DG_SIZE) { dg_noop_7fb8c(GM_PASS); }
GM_HLE_VOID(fn_2_123E0, A(0), DG_SIZE) { dg_finalizeState_DispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_123F0, A(0), DG_SIZE) { dg_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_12400, A(0), DG_SIZE) { dg_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_12470, A(0), DG_SIZE) { dg_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_12480, A(0), DG_SIZE) { dg_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_124E0, A(0), DG_SIZE) { dg_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_124F0, A(0), DG_SIZE) { dg_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_12510, A(0), DG_SIZE) { dg_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_12530, A(0), DG_SIZE) { dg_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_12550, A(0), DG_SIZE) { dg_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_12560, A(0), DG_SIZE) { dg_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_12570, A(0), DG_SIZE) { dg_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_12580, A(0), DG_SIZE) { dg_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_12590, A(0), DG_SIZE) { dg_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_125A0, A(0), DG_SIZE) { dg_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_125B0, A(0), DG_SIZE) { dg_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_12650, A(0), DG_SIZE) { dg_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_12A80, A(0), EP_SIZE) { ep_build(GM_PASS); }
GM_HLE_INT (fn_2_12AB0, A(0), EP_SIZE) { ep_ctor(GM_PASS); }
GM_HLE_INT (fn_2_12B60, A(0), EP_SIZE) { ep_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12BA0, A(0), EP_SIZE) { ep_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12BE0, A(0), EP_SIZE) { ep_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12C40, A(0), EP_SIZE) { ep_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12CB0, A(0), EP_SIZE) { ep_dtor(GM_PASS); }
GM_HLE_INT (fn_2_12D40, A(0), EP_SIZE) { ep_create(GM_PASS); }
GM_HLE_INT (fn_2_12DD0, A(0), EP_SIZE) { ep_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_12EB0, A(0), EP_SIZE) { mf_test_walk(GM_PASS, 1); ep_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_12F90, A(0), EP_SIZE) { ep_execute(GM_PASS); }
GM_HLE_VOID(fn_2_13030, A(0), EP_SIZE) { ep_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_13040, A(0), EP_SIZE) { ep_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_13050, A(0), EP_SIZE) { ep_draw(GM_PASS); }
GM_HLE_INT (fn_2_13090, A(0), EP_SIZE) { ep_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_130E0, A(0), EP_SIZE) { ep_checkRemotes(GM_PASS); }
GM_HLE_VOID(fn_2_131A0, A(0), EP_SIZE) { ep_setRemoteAnms(GM_PASS); }
GM_HLE_VOID(fn_2_13280, A(0), EP_SIZE) { ep_initializeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_13290, A(0), EP_SIZE) { ep_executeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_13410, A(0), EP_SIZE) { ep_finalizeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_13430, A(0), EP_SIZE) { ep_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_13440, A(0), EP_SIZE) { ep_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_134E0, A(0), EP_SIZE) { ep_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_134F0, A(0), EP_SIZE) { ep_initializeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_13500, A(0), EP_SIZE) { ep_executeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_13560, A(0), EP_SIZE) { ep_finalizeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_13570, A(0), EP_SIZE) { ep_initializeState_keyWait(GM_PASS); }
GM_HLE_VOID(fn_2_13580, A(0), EP_SIZE) { ep_finalizeState_keyWait(GM_PASS); }
GM_HLE_VOID(fn_2_13590, A(0), EP_SIZE) { ep_executeState_keyWait(GM_PASS); }
GM_HLE_VOID(fn_2_137F0, A(0), EP_SIZE) { ep_initializeState_StopStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_13800, A(0), EP_SIZE) { ep_executeState_StopStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_13850, A(0), EP_SIZE) { ep_finalizeState_StopStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_13860, A(0), EP_SIZE) { ep_initializeState_StopEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_13870, A(0), EP_SIZE) { ep_executeState_StopEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_138D0, A(0), EP_SIZE) { ep_finalizeState_StopEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_138E0, A(0), EP_SIZE) { ep_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_13940, A(0), EP_SIZE) { ep_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_139C0, A(0), EP_SIZE) { ep_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_139E0, A(0), EP_SIZE) { ep_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_139F0, A(0), EP_SIZE) { ep_sw_finalizeState(GM_PASS); }
GM_HLE_INT (fn_2_13A00, A(0), EP_SIZE) { ep_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_13A60, A(0), EP_SIZE) { ep_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_13A70, A(0), EP_SIZE) { ep_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_13A90, A(0), EP_SIZE) { ep_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_13AB0, A(0), EP_SIZE) { ep_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_13AD0, A(0), EP_SIZE) { ep_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_13AE0, A(0), EP_SIZE) { ep_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_13AF0, A(0), EP_SIZE) { ep_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_13B00, A(0), EP_SIZE) { ep_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_13B10, A(0), EP_SIZE) { ep_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_13BB0, A(0), EP_SIZE) { ep_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_14210, A(0), EO_SIZE) { eo_build(GM_PASS); }
GM_HLE_VOID(fn_2_14240, A(0), EO_SIZE) { eo_ctor(GM_PASS); }
GM_HLE_INT (fn_2_14300, A(0), EO_SIZE) { eo_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_14340, A(0), EO_SIZE) { eo_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_14380, A(0), EO_SIZE) { eo_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_143E0, A(0), EO_SIZE) { eo_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_14450, A(0), EO_SIZE) { eo_dtor(GM_PASS); }
GM_HLE_INT (fn_2_144E0, A(0), EO_SIZE) { eo_create(GM_PASS); }
GM_HLE_INT (fn_2_14590, A(0), EO_SIZE) { eo_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_146A0, A(0), EO_SIZE) { mf_selftest(GM_PASS); eo_execute(GM_PASS); }
GM_HLE_VOID(fn_2_14790, A(0), EO_SIZE) { eo_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_147A0, A(0), EO_SIZE) { eo_draw(GM_PASS); }
GM_HLE_VOID(fn_2_147F0, A(0), EO_SIZE) { eo_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_14890, A(0), EO_SIZE) { eo_noop_82040(GM_PASS); }
GM_HLE_VOID(fn_2_148A0, A(0), EO_SIZE) { eo_initializeState_WipeOutEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_148B0, A(0), EO_SIZE) { eo_executeState_WipeOutEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_14920, A(0), EO_SIZE) { eo_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_14930, A(0), EO_SIZE) { eo_finalizeState_WipeOutEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_14940, A(0), EO_SIZE) { eo_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_149D0, A(0), EO_SIZE) { eo_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_14A30, A(0), EO_SIZE) { eo_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_14A40, A(0), EO_SIZE) { eo_initializeState_PressButtonDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_14A50, A(0), EO_SIZE) { eo_executeState_PressButtonDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_14AB0, A(0), EO_SIZE) { eo_finalizeState_PressButtonDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_14AC0, A(0), EO_SIZE) { eo_initializeState_PressButtonExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_14AD0, A(0), EO_SIZE) { eo_executeState_PressButtonExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_14B50, A(0), EO_SIZE) { eo_finalizeState_PressButtonExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_14B60, A(0), EO_SIZE) { eo_initializeState_PressButtonExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_14BD0, A(0), EO_SIZE) { eo_executeState_PressButtonExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_14C50, A(0), EO_SIZE) { eo_clearGameFlag(GM_PASS); }
GM_HLE_VOID(fn_2_14C70, A(0), EO_SIZE) { eo_finalizeState_PressButtonExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_14C80, A(0), EO_SIZE) { eo_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_14C90, A(0), EO_SIZE) { eo_sw_finalizeState(GM_PASS); }
GM_HLE_INT (fn_2_14CA0, A(0), EO_SIZE) { eo_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_14D00, A(0), EO_SIZE) { eo_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_14D10, A(0), EO_SIZE) { eo_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_14D30, A(0), EO_SIZE) { eo_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_14D50, A(0), EO_SIZE) { eo_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_14D70, A(0), EO_SIZE) { eo_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_14D80, A(0), EO_SIZE) { eo_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_14D90, A(0), EO_SIZE) { eo_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_14DA0, A(0), EO_SIZE) { eo_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_14DB0, A(0), EO_SIZE) { eo_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_14E50, A(0), EO_SIZE) { eo_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_15340, A(0), FS_SIZE) { fs_build(GM_PASS); }
GM_HLE_VOID(fn_2_15370, A(0), FS_SIZE) { fs_ctor(GM_PASS); }
GM_HLE_INT (fn_2_15430, A(0), FS_SIZE) { fs_stateTmpl_dtor0(GM_PASS); }
GM_HLE_INT (fn_2_15470, A(0), FS_SIZE) { fs_stateTmpl_dtor1(GM_PASS); }
GM_HLE_INT (fn_2_154B0, A(0), FS_SIZE) { fs_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_15510, A(0), FS_SIZE) { fs_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_15580, A(0), FS_SIZE) { fs_dtor(GM_PASS); }
GM_HLE_INT (fn_2_15610, A(0), FS_SIZE) { fs_create(GM_PASS); }
GM_HLE_INT (fn_2_15710, A(0), FS_SIZE) { fs_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_15850, A(0), FS_SIZE) { mf_test_walk(GM_PASS, 0); fs_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_158B0, A(0), FS_SIZE) { fs_execute(GM_PASS); }
GM_HLE_VOID(fn_2_15930, A(0), FS_SIZE) { fs_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_15940, A(0), FS_SIZE) { fs_draw(GM_PASS); }
GM_HLE_VOID(fn_2_15980, A(0), FS_SIZE) { fs_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_15990, A(0), FS_SIZE) { fs_calcCards(GM_PASS); }
GM_HLE_INT (fn_2_15A60, A(0), FS_SIZE) { fs_nextFreeCard(GM_PASS); }
GM_HLE_VOID(fn_2_15AE0, A(0), FS_SIZE) { fs_writeWindowMessage(GM_PASS); }
GM_HLE_VOID(fn_2_15BD0, A(0), FS_SIZE) { fs_copyButtonAnm(GM_PASS); }
GM_HLE_VOID(fn_2_15C00, A(0), FS_SIZE) { fs_copyButtonAnm2(GM_PASS); }
GM_HLE_INT (fn_2_15C30, A(0), FS_SIZE) { fs_copyNoSelect(GM_PASS); }
GM_HLE_VOID(fn_2_15CA0, A(0), FS_SIZE) { fs_otherCardsAnm(GM_PASS); }
GM_HLE_VOID(fn_2_15D10, A(0), FS_SIZE) { fs_copyButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_15D50, A(0), FS_SIZE) { fs_copyButtonReturn2(GM_PASS); }
GM_HLE_VOID(fn_2_15D90, A(0), FS_SIZE) { fs_moveChoice(GM_PASS); }
GM_HLE_VOID(fn_2_15E10, A(0), FS_SIZE) { fs_initializeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_15F60, A(0), FS_SIZE) { fs_executeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_15F90, A(0), FS_SIZE) { fs_noop_83740(GM_PASS); }
GM_HLE_VOID(fn_2_15FA0, A(0), FS_SIZE) { fs_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_15FB0, A(0), FS_SIZE) { fs_finalizeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_16020, A(0), FS_SIZE) { fs_initializeState_OpenWait(GM_PASS); }
GM_HLE_VOID(fn_2_160C0, A(0), FS_SIZE) { fs_executeState_OpenWait(GM_PASS); }
GM_HLE_VOID(fn_2_16150, A(0), FS_SIZE) { fs_finalizeState_OpenWait(GM_PASS); }
GM_HLE_VOID(fn_2_16180, A(0), FS_SIZE) { fs_initializeState_MultiButtnOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16210, A(0), FS_SIZE) { fs_executeState_MultiButtnOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16280, A(0), FS_SIZE) { fs_finalizeState_MultiButtnOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16290, A(0), FS_SIZE) { fs_initializeState_ButtonSelectAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_163C0, A(0), FS_SIZE) { fs_executeState_ButtonSelectAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16440, A(0), FS_SIZE) { fs_finalizeState_ButtonSelectAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16470, A(0), FS_SIZE) { fs_noop_83c20(GM_PASS); }
GM_HLE_VOID(fn_2_16480, A(0), FS_SIZE) { fs_initializeState_SelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_164A0, A(0), FS_SIZE) { fs_executeState_SelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_16810, A(0), FS_SIZE) { fs_finalizeState_SelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_16838, A(0), FS_SIZE) { fs_noop_83fe8(GM_PASS); }
GM_HLE_VOID(fn_2_16840, A(0), FS_SIZE) { fs_initializeState_ButtonHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_168C0, A(0), FS_SIZE) { fs_executeState_ButtonHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16940, A(0), FS_SIZE) { fs_finalizeState_ButtonHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16950, A(0), FS_SIZE) { fs_initializeState_ReturnTitle(GM_PASS); }
GM_HLE_VOID(fn_2_16980, A(0), FS_SIZE) { fs_executeState_ReturnTitle(GM_PASS); }
GM_HLE_VOID(fn_2_16990, A(0), FS_SIZE) { fs_finalizeState_ReturnTitle(GM_PASS); }
GM_HLE_VOID(fn_2_169A0, A(0), FS_SIZE) { fs_initializeState_GameStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_169E0, A(0), FS_SIZE) { fs_executeState_GameStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_16A0C, A(0), FS_SIZE) { fs_noop_841bc(GM_PASS); }
GM_HLE_VOID(fn_2_16A10, A(0), FS_SIZE) { fs_finalizeState_GameStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_16A20, A(0), FS_SIZE) { fs_initializeState_FromCopyOrDeleteBeforeButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_16A40, A(0), FS_SIZE) { fs_executeState_FromCopyOrDeleteBeforeButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_16A74, A(0), FS_SIZE) { fs_noop_84224(GM_PASS); }
GM_HLE_VOID(fn_2_16A80, A(0), FS_SIZE) { fs_finalizeState_FromCopyOrDeleteBeforeButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_16A90, A(0), FS_SIZE) { fs_initializeState_MultiButtonExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16AE0, A(0), FS_SIZE) { fs_executeState_MultiButtonExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16B40, A(0), FS_SIZE) { fs_finalizeState_MultiButtonExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16B50, A(0), FS_SIZE) { fs_initializeState_InfoWindowOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16BB0, A(0), FS_SIZE) { fs_executeState_InfoWindowOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16C10, A(0), FS_SIZE) { fs_finalizeState_InfoWindowOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16CD0, A(0), FS_SIZE) { fs_initializeState_FromCopyOrDeleteButtonSelectAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16D50, A(0), FS_SIZE) { fs_executeState_FromCopyOrDeleteButtonSelectAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16D84, A(0), FS_SIZE) { fs_noop_84534(GM_PASS); }
GM_HLE_VOID(fn_2_16D90, A(0), FS_SIZE) { fs_finalizeState_FromCopyOrDeleteButtonSelectAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_16DA0, A(0), FS_SIZE) { fs_initializeState_FromCopyOrDeleteFileSelect(GM_PASS); }
GM_HLE_VOID(fn_2_16DB0, A(0), FS_SIZE) { fs_executeState_FromCopyOrDeleteFileSelect(GM_PASS); }
GM_HLE_VOID(fn_2_16F90, A(0), FS_SIZE) { fs_finalizeState_FromCopyOrDeleteFileSelect(GM_PASS); }
GM_HLE_VOID(fn_2_16FA0, A(0), FS_SIZE) { fs_initializeState_FromCopyOrDeleteButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_16FC0, A(0), FS_SIZE) { fs_executeState_FromCopyOrDeleteButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_16FF4, A(0), FS_SIZE) { fs_noop_847a4(GM_PASS); }
GM_HLE_VOID(fn_2_17000, A(0), FS_SIZE) { fs_finalizeState_FromCopyOrDeleteButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_17010, A(0), FS_SIZE) { fs_initializeState_InfoWindowExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_17020, A(0), FS_SIZE) { fs_executeState_InfoWindowExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_17080, A(0), FS_SIZE) { fs_finalizeState_InfoWindowExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_170C0, A(0), FS_SIZE) { fs_initializeState_FromCopyDecisionInfoWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_170D0, A(0), FS_SIZE) { fs_executeState_FromCopyDecisionInfoWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_17130, A(0), FS_SIZE) { fs_finalizeState_FromCopyDecisionInfoWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_17140, A(0), FS_SIZE) { fs_initializeState_ToCopyInfoWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_17180, A(0), FS_SIZE) { fs_executeState_ToCopyInfoWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_171E0, A(0), FS_SIZE) { fs_finalizeState_ToCopyInfoWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_17270, A(0), FS_SIZE) { fs_initializeState_ToCopyButtonSelectAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_172F0, A(0), FS_SIZE) { fs_executeState_ToCopyButtonSelectAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_17324, A(0), FS_SIZE) { fs_noop_84ad4(GM_PASS); }
GM_HLE_VOID(fn_2_17330, A(0), FS_SIZE) { fs_finalizeState_ToCopyButtonSelectAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_17340, A(0), FS_SIZE) { fs_initializeState_ToCopyFileSelect(GM_PASS); }
GM_HLE_VOID(fn_2_17350, A(0), FS_SIZE) { fs_executeState_ToCopyFileSelect(GM_PASS); }
GM_HLE_VOID(fn_2_174D0, A(0), FS_SIZE) { fs_finalizeState_ToCopyFileSelect(GM_PASS); }
GM_HLE_VOID(fn_2_174E0, A(0), FS_SIZE) { fs_initializeState_ToCopyButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_17500, A(0), FS_SIZE) { fs_executeState_ToCopyButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_17534, A(0), FS_SIZE) { fs_noop_84ce4(GM_PASS); }
GM_HLE_VOID(fn_2_17540, A(0), FS_SIZE) { fs_finalizeState_ToCopyButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_17550, A(0), FS_SIZE) { fs_initializeState_ToCopyCancelWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_17560, A(0), FS_SIZE) { fs_executeState_ToCopyCancelWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_175C0, A(0), FS_SIZE) { fs_finalizeState_ToCopyCancelWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_175D0, A(0), FS_SIZE) { fs_initializeState_FromCopyInfoWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_17610, A(0), FS_SIZE) { fs_executeState_FromCopyInfoWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_17670, A(0), FS_SIZE) { fs_finalizeState_FromCopyInfoWindowOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_17740, A(0), FS_SIZE) { fs_initializeState_CopyDecisionWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_17770, A(0), FS_SIZE) { fs_executeState_CopyDecisionWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_177D0, A(0), FS_SIZE) { fs_finalizeState_CopyDecisionWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_177E0, A(0), FS_SIZE) { fs_initializeState_CopyNoSelectButtonOff(GM_PASS); }
GM_HLE_VOID(fn_2_17820, A(0), FS_SIZE) { fs_executeState_CopyNoSelectButtonOff(GM_PASS); }
GM_HLE_VOID(fn_2_17880, A(0), FS_SIZE) { fs_finalizeState_CopyNoSelectButtonOff(GM_PASS); }
GM_HLE_VOID(fn_2_17890, A(0), FS_SIZE) { fs_initializeState_CopyButtonMoveEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_178D0, A(0), FS_SIZE) { fs_executeState_CopyButtonMoveEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_17930, A(0), FS_SIZE) { fs_finalizeState_CopyButtonMoveEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_17940, A(0), FS_SIZE) { fs_initializeState_CopyArrowConfirmationButtonOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_179A0, A(0), FS_SIZE) { fs_executeState_CopyArrowConfirmationButtonOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_17A00, A(0), FS_SIZE) { fs_finalizeState_CopyArrowConfirmationButtonOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_17A10, A(0), FS_SIZE) { fs_initializeState_ConfirmationWindowOsStage(GM_PASS); }
GM_HLE_VOID(fn_2_17A80, A(0), FS_SIZE) { fs_executeState_ConfirmationWindowOsStage(GM_PASS); }
GM_HLE_VOID(fn_2_17AE0, A(0), FS_SIZE) { fs_finalizeState_ConfirmationWindowOsStage(GM_PASS); }
GM_HLE_VOID(fn_2_17B00, A(0), FS_SIZE) { fs_initializeState_ConfirmationButtonAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_17BE0, A(0), FS_SIZE) { fs_executeState_ConfirmationButtonAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_17C40, A(0), FS_SIZE) { fs_finalizeState_ConfirmationButtonAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_17C50, A(0), FS_SIZE) { fs_initializeState_ConfirmationButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_17C80, A(0), FS_SIZE) { fs_executeState_ConfirmationButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_17E10, A(0), FS_SIZE) { fs_finalizeState_ConfirmationButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_17E20, A(0), FS_SIZE) { fs_initializeState_ConfirmationButtonHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_17E80, A(0), FS_SIZE) { fs_executeState_ConfirmationButtonHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_17F10, A(0), FS_SIZE) { fs_finalizeState_ConfirmationButtonHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_17F20, A(0), FS_SIZE) { fs_initializeState_ConfirmationButtonExit(GM_PASS); }
GM_HLE_VOID(fn_2_17F90, A(0), FS_SIZE) { fs_executeState_ConfirmationButtonExit(GM_PASS); }
GM_HLE_VOID(fn_2_17FF0, A(0), FS_SIZE) { fs_finalizeState_ConfirmationButtonExit(GM_PASS); }
GM_HLE_VOID(fn_2_18000, A(0), FS_SIZE) { fs_initializeState_ConfirmationWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_18010, A(0), FS_SIZE) { fs_executeState_ConfirmationWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_180B0, A(0), FS_SIZE) { fs_finalizeState_ConfirmationWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_180C0, A(0), FS_SIZE) { fs_initializeState_CopyConfirmationButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_18100, A(0), FS_SIZE) { fs_executeState_CopyConfirmationButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_18160, A(0), FS_SIZE) { fs_finalizeState_CopyConfirmationButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_18180, A(0), FS_SIZE) { fs_initializeState_CopyConfirmationOffButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_18190, A(0), FS_SIZE) { fs_executeState_CopyConfirmationOffButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_18230, A(0), FS_SIZE) { fs_finalizeState_CopyConfirmationOffButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_18240, A(0), FS_SIZE) { fs_initializeState_NowCopyOrDeleteDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_18330, A(0), FS_SIZE) { fs_executeState_NowCopyOrDeleteDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_183F0, A(0), FS_SIZE) { fs_finalizeState_NowCopyOrDeleteDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_18400, A(0), FS_SIZE) { fs_initializeState_NowCopyOrDeleteDispExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_18430, A(0), FS_SIZE) { fs_executeState_NowCopyOrDeleteDispExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_18458, A(0), FS_SIZE) { fs_noop_85c08(GM_PASS); }
GM_HLE_VOID(fn_2_18460, A(0), FS_SIZE) { fs_finalizeState_NowCopyOrDeleteDispExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_18470, A(0), FS_SIZE) { fs_initializeState_CopyOrDeleteEndDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_18510, A(0), FS_SIZE) { fs_executeState_CopyOrDeleteEndDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_185B0, A(0), FS_SIZE) { fs_finalizeState_CopyOrDeleteEndDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_185C0, A(0), FS_SIZE) { fs_initializeState_CopyOrDeleteEndMessageWindowExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_185E0, A(0), FS_SIZE) { fs_executeState_CopyOrDeleteEndMessageWindowExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_18628, A(0), FS_SIZE) { fs_noop_85dd8(GM_PASS); }
GM_HLE_VOID(fn_2_18630, A(0), FS_SIZE) { fs_finalizeState_CopyOrDeleteEndMessageWindowExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_18640, A(0), FS_SIZE) { fs_initializeState_DeleteDecisionInfoWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_18650, A(0), FS_SIZE) { fs_executeState_DeleteDecisionInfoWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_186B0, A(0), FS_SIZE) { fs_finalizeState_DeleteDecisionInfoWindowExit(GM_PASS); }
GM_HLE_VOID(fn_2_186C0, A(0), FS_SIZE) { fs_initializeState_DeleteOtherDispOff(GM_PASS); }
GM_HLE_VOID(fn_2_18720, A(0), FS_SIZE) { fs_executeState_DeleteOtherDispOff(GM_PASS); }
GM_HLE_VOID(fn_2_18780, A(0), FS_SIZE) { fs_finalizeState_DeleteOtherDispOff(GM_PASS); }
GM_HLE_VOID(fn_2_18790, A(0), FS_SIZE) { fs_initializeState_DeleteFileCenterMove(GM_PASS); }
GM_HLE_VOID(fn_2_187B0, A(0), FS_SIZE) { fs_executeState_DeleteFileCenterMove(GM_PASS); }
GM_HLE_VOID(fn_2_18810, A(0), FS_SIZE) { fs_finalizeState_DeleteFileCenterMove(GM_PASS); }
GM_HLE_VOID(fn_2_18820, A(0), FS_SIZE) { fs_initializeState_DeleteConfirmationButtonOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_18870, A(0), FS_SIZE) { fs_executeState_DeleteConfirmationButtonOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_188D0, A(0), FS_SIZE) { fs_finalizeState_DeleteConfirmationButtonOnStage(GM_PASS); }
GM_HLE_VOID(fn_2_188E0, A(0), FS_SIZE) { fs_initializeState_DeleteFileCenterToBack(GM_PASS); }
GM_HLE_VOID(fn_2_18900, A(0), FS_SIZE) { fs_executeState_DeleteFileCenterToBack(GM_PASS); }
GM_HLE_VOID(fn_2_18960, A(0), FS_SIZE) { fs_finalizeState_DeleteFileCenterToBack(GM_PASS); }
GM_HLE_VOID(fn_2_18970, A(0), FS_SIZE) { fs_initializeState_DeleteOtherDispOn(GM_PASS); }
GM_HLE_VOID(fn_2_189D0, A(0), FS_SIZE) { fs_executeState_DeleteOtherDispOn(GM_PASS); }
GM_HLE_VOID(fn_2_18A30, A(0), FS_SIZE) { fs_finalizeState_DeleteOtherDispOn(GM_PASS); }
GM_HLE_VOID(fn_2_18A40, A(0), FS_SIZE) { fs_sw_getStateID(GM_PASS); }
GM_HLE_INT (fn_2_18A50, A(0), FS_SIZE) { fs_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_18AB0, A(0), FS_SIZE) { fs_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_18AC0, A(0), FS_SIZE) { fs_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_18AE0, A(0), FS_SIZE) { fs_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_18B00, A(0), FS_SIZE) { fs_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_18B20, A(0), FS_SIZE) { fs_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_18B30, A(0), FS_SIZE) { fs_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_18B40, A(0), FS_SIZE) { fs_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_18B50, A(0), FS_SIZE) { fs_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_18B60, A(0), FS_SIZE) { fs_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_18B70, A(0), FS_SIZE) { fs_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_18C10, A(0), FS_SIZE) { fs_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1ADA0, A(0), GO_SIZE) { go_build(GM_PASS); }
GM_HLE_INT (fn_2_1ADD0, A(0), GO_SIZE) { go_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1AEC0, A(0), GO_SIZE) { go_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AF00, A(0), GO_SIZE) { go_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AF40, A(0), GO_SIZE) { go_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1AFA0, A(0), GO_SIZE) { go_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B010, A(0), GO_SIZE) { go_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1B0D0, A(0), GO_SIZE) { go_create(GM_PASS); }
GM_HLE_INT (fn_2_1B170, A(0), GO_SIZE) { go_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_1B360, A(0), GO_SIZE) { go_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1B3E0, A(0), GO_SIZE) { go_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_1B3F0, A(0), GO_SIZE) { go_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1B430, A(0), GO_SIZE) { go_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1B440, A(0), GO_SIZE) { go_effectPos(GM_PASS); }
GM_HLE_VOID(fn_2_1B530, A(0), GO_SIZE) { go_initializeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B540, A(0), GO_SIZE) { go_executeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B5B0, A(0), GO_SIZE) { go_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_1B5C0, A(0), GO_SIZE) { go_finalizeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B5E0, A(0), GO_SIZE) { go_initializeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B630, A(0), GO_SIZE) { go_executeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B690, A(0), GO_SIZE) { go_finalizeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B6A0, A(0), GO_SIZE) { go_initializeState_DispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B6E0, A(0), GO_SIZE) { go_executeState_DispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B70C, A(0), GO_SIZE) { go_noop_88ebc(GM_PASS); }
GM_HLE_VOID(fn_2_1B710, A(0), GO_SIZE) { go_finalizeState_DispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B720, A(0), GO_SIZE) { go_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B730, A(0), GO_SIZE) { go_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1B7A0, A(0), GO_SIZE) { go_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_1BA20, A(0), GO_SIZE) { go_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_1BA80, A(0), GO_SIZE) { go_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_1BA90, A(0), GO_SIZE) { go_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_1BAB0, A(0), GO_SIZE) { go_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1BAD0, A(0), GO_SIZE) { go_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_1BAF0, A(0), GO_SIZE) { go_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_1BB00, A(0), GO_SIZE) { go_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_1BB10, A(0), GO_SIZE) { go_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_1BB20, A(0), GO_SIZE) { go_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1BB30, A(0), GO_SIZE) { go_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1BB40, A(0), GO_SIZE) { go_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1BB50, A(0), GO_SIZE) { go_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1BBF0, A(0), GO_SIZE) { go_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1BF90, A(0), GO_SIZE) { go_destroyForceList(GM_PASS); }
GM_HLE_INT(fn_2_14800, A(0), EO_SIZE) { eot_titleTimeout(GM_PASS); }

/* ================================================================== directed test (RT_TEST_FILESEL)
   RT_TEST_FILESEL=<frames> (inert without the variable - menu-file, HANDOFF_menu-file.md): no input
   copies or deletes a file or opens the pairing screen's key wait, so most of the file select's and
   the pairing screen's states run in no input. With the variable the file select (and the pairing
   screen, if one is up) goes every <frames> frames (its preExecute) to the next of its states
   through its state machine's changeState (as rt_gamesetup.c's change_state does): everything
   but StartWait, OpenWait, ReturnTitle and GameStartWait (the scene changes) - the copy and the
   delete included, on the run's own nand copy. A test of the code, not a game. */
static const uint32_t mf_test_fs[] = {
    FS_SID_MULTIBUTTNONSTAGEANIMEENDWAIT,
    FS_SID_BUTTONSELECTANIMEENDWAIT,
    FS_SID_SELECTWAIT,
    FS_SID_BUTTONHITANIMEENDWAIT,
    FS_SID_FROMCOPYORDELETEBEFOREBUTTONRE,
    FS_SID_MULTIBUTTONEXITANIMEENDWAIT,
    FS_SID_INFOWINDOWONSTAGEANIMEENDWAIT,
    FS_SID_FROMCOPYORDELETEBUTTONSELECTAN,
    FS_SID_FROMCOPYORDELETEFILESELECT,
    FS_SID_FROMCOPYORDELETEBUTTONRETURN,
    FS_SID_INFOWINDOWEXITANIMEENDWAIT,
    FS_SID_FROMCOPYDECISIONINFOWINDOWEXIT,
    FS_SID_TOCOPYINFOWINDOWONSTAGE,
    FS_SID_TOCOPYBUTTONSELECTANIMEENDWAIT,
    FS_SID_TOCOPYFILESELECT,
    FS_SID_TOCOPYBUTTONRETURN,
    FS_SID_TOCOPYCANCELWINDOWEXIT,
    FS_SID_FROMCOPYINFOWINDOWONSTAGE,
    FS_SID_COPYDECISIONWINDOWEXIT,
    FS_SID_COPYNOSELECTBUTTONOFF,
    FS_SID_COPYBUTTONMOVEENDWAIT,
    FS_SID_COPYARROWCONFIRMATIONBUTTONONS,
    FS_SID_CONFIRMATIONWINDOWOSSTAGE,
    FS_SID_CONFIRMATIONBUTTONANIMEENDWAIT,
    FS_SID_CONFIRMATIONBUTTONSELECT,
    FS_SID_CONFIRMATIONBUTTONHITANIMEENDW,
    FS_SID_CONFIRMATIONBUTTONEXIT,
    FS_SID_CONFIRMATIONWINDOWEXIT,
    FS_SID_COPYCONFIRMATIONBUTTONRETURN,
    FS_SID_COPYCONFIRMATIONOFFBUTTONRETUR,
    FS_SID_NOWCOPYORDELETEDISPWAIT,
    FS_SID_NOWCOPYORDELETEDISPEXITANIMEEN,
    FS_SID_COPYORDELETEENDDISPWAIT,
    FS_SID_COPYORDELETEENDMESSAGEWINDOWEX,
    FS_SID_DELETEDECISIONINFOWINDOWEXIT,
    FS_SID_DELETEOTHERDISPOFF,
    FS_SID_DELETEFILECENTERMOVE,
    FS_SID_DELETECONFIRMATIONBUTTONONSTAG,
    FS_SID_DELETEFILECENTERTOBACK,
    FS_SID_DELETEOTHERDISPON,
};
static const uint32_t mf_test_ep[] = {
    EP_SID_DISPWAIT,
    EP_SID_OPENANIMEENDWAIT,
    EP_SID_STARTWAIT,
    EP_SID_KEYWAIT,
    EP_SID_STOPSTARTWAIT,
    EP_SID_STOPENDWAIT,
    EP_SID_EXITANIMEENDWAIT,
};
#define STATE_MGR_VT_CHANGE 0x18        /* the state machine's changeState (its vtable + 0x18) */
static void mf_test_walk(GM_CTX, int which) {
    static int every = -1;
    static uint32_t frames[2], next[2];
    if (every < 0) { const char *e = getenv("RT_TEST_FILESEL"); every = e && *e ? atoi(e) : 0; }
    if (every <= 0 || ++frames[which] % (uint32_t)every) return;
    const uint32_t self = R(3);
    const uint32_t *tab = which ? mf_test_ep : mf_test_fs;
    const int n = which ? (int)(sizeof mf_test_ep / sizeof *mf_test_ep) : (int)(sizeof mf_test_fs / sizeof *mf_test_fs);
    const uint32_t sid = tab[next[which]++ % n];
    const uint32_t mgr = self + (which ? EP_STATE : FS_STATE);
    rt_log("test", "RT_TEST_FILESEL: %s %08X -> state %08X", which ? "pairing" : "file select", self, sid);
    rt_gcall(ctx, base, gm_u32(gm_u32(mgr) + STATE_MGR_VT_CHANGE), 2, mgr, sid);
}

/* ================================================================== self-test (RT_GM_SELFTEST=filesel)
   The functions that work on the object and the pointers in it alone - the empty ones, the state
   templates' disposes, the title's game-flag clear, the file select's choice moves over its three
   cards (+ 588 .., their "can't be chosen" flag + 3658) - over a scratch object with random
   contents whose card pointers lead into the scratch; run once from the title's execute. Not here:
   what needs the layouts, the animations, the sounds, the state machines' calls. */
#define MF_SCRATCH          0x80380000u
#define MF_SCRATCH_LEN      0x2000
#define MF_S_CARD           (MF_SCRATCH + 0x400)                /* (the three cards: + 3658 each) */
#define MF_S_PTR            (MF_SCRATCH + 0x1FF0)
#define FS_CARDS            588         /* (dFileSelect_c: its three dDateFile_c, by use) */
#define FS_CHOICE           676         /* (.. the card chosen, by use) */
#define DF_LOCKED           3658        /* (dDateFile_c: the card can't be chosen, by use) */
#define MF_CARD_STRIDE      16          /* (the cards overlap in the scratch: only + 3658 matters) */
static const gm_test_t mf_tests[] = {
    GM_TEST(fn_2_11384, 0, ""), GM_TEST(fn_2_115B4, 0, ""), GM_TEST(fn_2_12200, 0, ""), GM_TEST(fn_2_123DC, 0, ""),
    GM_TEST(fn_2_14890, 0, ""), GM_TEST(fn_2_15F90, 0, ""), GM_TEST(fn_2_16470, 0, ""), GM_TEST(fn_2_16838, 0, ""),
    GM_TEST(fn_2_16A0C, 0, ""), GM_TEST(fn_2_16A74, 0, ""), GM_TEST(fn_2_16D84, 0, ""), GM_TEST(fn_2_16FF4, 0, ""),
    GM_TEST(fn_2_17324, 0, ""), GM_TEST(fn_2_17534, 0, ""), GM_TEST(fn_2_18458, 0, ""), GM_TEST(fn_2_18628, 0, ""),
    GM_TEST(fn_2_1B70C, 0, ""), GM_TEST(fn_2_10650, 0, "P"), GM_TEST(fn_2_11700, 0, "P"), GM_TEST(fn_2_124E0, 0, "P"),
    GM_TEST(fn_2_13A60, 0, "P"), GM_TEST(fn_2_14D00, 0, "P"), GM_TEST(fn_2_18AB0, 0, "P"), GM_TEST(fn_2_1BA80, 0, "P"),
    GM_TEST(fn_2_14C50, 0, "w"), GM_TEST(fn_2_15A60, 0, ""), GM_TEST(fn_2_15D90, 0, "PS"),
};
static void mf_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < MF_SCRATCH_LEN; a += 4)
        gm_set_u32(MF_SCRATCH + a, gm_rand() % 3 ? gm_rand() & gm_rand() : 0);
    for (uint32_t k = 0; k < 3; k++) {
        gm_set_u32(MF_SCRATCH + FS_CARDS + 4 * k, MF_S_CARD + MF_CARD_STRIDE * k);
        gm_set_u8(MF_S_CARD + MF_CARD_STRIDE * k + DF_LOCKED, gm_rand() % 2);
    }
    gm_set_u32(MF_SCRATCH + FS_CHOICE, gm_rand() % 5);
    gm_set_u32(MF_S_PTR, gm_rand() % 3);
}
static uint32_t mf_arg(char k) {
    if (k == 'P') return MF_S_PTR;
    if (k == 'S') return gm_rand() % 2 ? 1u : 0xFFFFFFFFu;
    return 0xDEADBEEFu;
}
static void mf_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("filesel")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { MF_SCRATCH, MF_SCRATCH_LEN };
    const gm_selftest_t t = { "filesel", mf_tests, (int)(sizeof mf_tests / sizeof *mf_tests), 300, r, 1, mf_randomize, mf_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
