/* gm_d_layout_2.c - the warnings and the DOL's other 2D leftovers (track B, stage 6, row dol-layout-2;
 * gm.h, docs/DECOMP.md; STOCK.md stage 6): the game's own classes, DOL 0x80015D60-0x8001CBB0 and
 * 0x8010C9D0-0x8010F860 (the row's 0x8010C020-0x8010F860: its start was native already).
 *
 * - The warnings: dWarningManager_c (WARNING_MANAGER, 2,964 bytes) holds five warning screens, each
 *   a layout (m2d::EmbedLayout_c) driven by a state machine (dStateWrapper_c: the state manager, the
 *   executor and the factory, whose small virtual thunks are here too): dWarningOther_c (+ 116),
 *   dWarningNunchuk_c (+ 608), dWarningYoKo_c (+ 1100, "hold the Wii Remote sideways"),
 *   dWarningBattery_c (+ 1592, the low-battery window with the players' batteries) and
 *   dWarningErrorInfo_c (+ 2268, the error window with yes / no and the player buttons). Each class's
 *   states are named from its state-ID table (initializeState_ / executeState_ / finalizeState_
 *   <state>); the unit's static init builds the state IDs.
 * - The wipes' layout halves (dWipeCircle_c / dWipeDokan_c / dWipeKuppa_c / dWipeMario_c: the
 *   constructor, destructor and createLayout - the rest is in gm_d_wipe.c).
 * - dSmallScoreManager_c (SMALL_SCORE_MANAGER: the score pop-ups' manager; dSmallScore_c itself is
 *   gm_d_smallscore.c), dWiiStrap_c (WII_STRAP, the strap screen at boot) and CURSOR (an
 *   m2d::Simple_c with eight cursor layouts).
 * Names from NSMBW-Decomp where it has them (dWiiStrap_c, dSmallScoreManager_c, the wipes,
 * dWarningManager_c's statics), the state names from the game's own state-ID strings, otherwise
 * "(by use)" or by address.
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives: converted from the recompiled
 * bodies, structured (no gotos: if / else, loops with GM_LOOP() on every back edge, the compares
 * folded into the branches that read them), the prologue / epilogue as I2_FN / GM_FN.
 *
 * The PC raises none of the warnings by itself: RT_TEST_WARN (at the end, before the entry points)
 * raises them for the tests; the self-test is RT_GM_SELFTEST=layout2 (HANDOFF_dol-layout-2.md). */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define LFD(n, a)   (ctx->f[n].u = ld64(base, (a)))             /* lfd: ps0 only */
#define STFD(a, n)  st64(base, (a), ctx->f[n].u)
/* bctrl: a call through CTR (LR = the return address); bctr: the tail call through CTR */
#define BCTRL(ra)   (ctx->lr = (ra), ppc_call_indirect(ctx, base, ctx->ctr))
#define BCTR()      ppc_call_indirect(ctx, base, ctx->ctr)
/* crclr 6: a varargs call's "no floating-point arguments" flag */
#define CRCLR6()    CR_SETBIT(ctx, 6, 0)

/* ---- the named constants (NSMBW-Decomp names where it has them; "(by use)": named from the code) */
#define BAT_VT                   0x802FFADCu   /* dWarningBattery_c's vtable */
#define BAT_VT_STATEMGR          0x802FFAE8u   /* its state wrapper's vtable (dStateWrapper_c / dStateMgr_c, + 416) */
#define BAT_VT_STATEMGR_BASE     0x802FFB18u   /* the state manager's base vtable (set first, + 416) */
#define BAT_VT_STATEEXEC         0x802FFB48u   /* (by use) the state executor's vtable (+ 424, dStateExecutorBase_c) */
#define BAT_VT_STATEMETHOD       0x802FFB60u   /* (by use) the state method's vtable (+ 428, dStateBase_c's owner side) */
#define BAT_VT_STATEID           0x802FFD84u   /* sFStateID_c<dWarningBattery_c>'s vtable (its state IDs) */
#define BAT_DATA                 0x802FF748u   /* (by use) the unit's data: its file names and its states' member-function pointers */
#define ERR_VT                   0x803000FCu   /* dWarningErrorInfo_c's vtable */
#define ERR_VT_STATEMGR          0x80300108u   /* its state wrapper's vtable (dStateWrapper_c / dStateMgr_c, + 416) */
#define ERR_VT_STATEMGR_BASE     0x80300138u   /* the state manager's base vtable (set first, + 416) */
#define ERR_VT_STATEEXEC         0x80300168u   /* (by use) the state executor's vtable (+ 424, dStateExecutorBase_c) */
#define ERR_VT_STATEMETHOD       0x80300180u   /* (by use) the state method's vtable (+ 428, dStateBase_c's owner side) */
#define ERR_VT_STATEID           0x803005A4u   /* sFStateID_c<dWarningErrorInfo_c>'s vtable (its state IDs) */
#define ERR_DATA                 0x802FFDB8u   /* (by use) the unit's data: its file names and its states' member-function pointers */
#define NUN_VT                   0x80300760u   /* dWarningNunchuk_c's vtable */
#define NUN_VT_STATEMGR          0x80300770u   /* its state wrapper's vtable (dStateWrapper_c / dStateMgr_c, + 416) */
#define NUN_VT_STATEMGR_BASE     0x803007A0u   /* the state manager's base vtable (set first, + 416) */
#define NUN_VT_STATEEXEC         0x803007D0u   /* (by use) the state executor's vtable (+ 424, dStateExecutorBase_c) */
#define NUN_VT_STATEMETHOD       0x803007E8u   /* (by use) the state method's vtable (+ 428, dStateBase_c's owner side) */
#define NUN_VT_STATEID           0x803009B4u   /* sFStateID_c<dWarningNunchuk_c>'s vtable (its state IDs) */
#define NUN_DATA                 0x803005D8u   /* (by use) the unit's data: its file names and its states' member-function pointers */
#define OTH_VT                   0x80300B30u   /* dWarningOther_c's vtable */
#define OTH_VT_STATEMGR          0x80300B40u   /* its state wrapper's vtable (dStateWrapper_c / dStateMgr_c, + 416) */
#define OTH_VT_STATEMGR_BASE     0x80300B70u   /* the state manager's base vtable (set first, + 416) */
#define OTH_VT_STATEEXEC         0x80300BA0u   /* (by use) the state executor's vtable (+ 424, dStateExecutorBase_c) */
#define OTH_VT_STATEMETHOD       0x80300BB8u   /* (by use) the state method's vtable (+ 428, dStateBase_c's owner side) */
#define OTH_VT_STATEID           0x80300D80u   /* sFStateID_c<dWarningOther_c>'s vtable (its state IDs) */
#define OTH_DATA                 0x803009E8u   /* (by use) the unit's data: its file names and its states' member-function pointers */
#define YOKO_VT                  0x80300F1Cu   /* dWarningYoKo_c's vtable */
#define YOKO_VT_STATEMGR         0x80300F28u   /* its state wrapper's vtable (dStateWrapper_c / dStateMgr_c, + 416) */
#define YOKO_VT_STATEMGR_BASE    0x80300F58u   /* the state manager's base vtable (set first, + 416) */
#define YOKO_VT_STATEEXEC        0x80300F88u   /* (by use) the state executor's vtable (+ 424, dStateExecutorBase_c) */
#define YOKO_VT_STATEMETHOD      0x80300FA0u   /* (by use) the state method's vtable (+ 428, dStateBase_c's owner side) */
#define YOKO_VT_STATEID          0x80301168u   /* sFStateID_c<dWarningYoKo_c>'s vtable (its state IDs) */
#define YOKO_DATA                0x80300DB8u   /* (by use) the unit's data: its file names and its states' member-function pointers */
#define VT_STATEIDCHK            0x802FEAF8u   /* (by use) the state wrappers' ID check (dStatePointless_c, + 420), shared */
#define WM_VT                    0x803228B8u   /* dWarningManager_c's vtable */
#define WM_VT_STATEMGR           0x80322908u   /* its state wrapper's vtable (+ 2828) */
#define WM_VT_STATEMGR_BASE      0x80322938u   /* the state manager's base vtable (set first, + 2828) */
#define WM_VT_STATEEXEC          0x80322968u   /* (by use) the state executor's vtable (+ 2836) */
#define WM_VT_STATEMETHOD        0x80322980u   /* (by use) the state method's vtable (+ 2840) */
#define WM_VT_STATEID            0x80322C94u   /* sFStateID_c<dWarningManager_c>'s vtable */
#define WM_DATA                  0x80322880u   /* (by use) the unit's data: two floats, then its states' member-function pointers and strings */
#define WM_JUMPTABLE             0x80322890u   /* the save-error state's switch on the error ID (jumptable_80322890) */
#define WIPE_CIRCLE_VT           0x8030123Cu   /* dWipeCircle_c's vtable */
#define WIPE_CIRCLE_ARC          0x8030120Cu   /* "wipeCircle/wipeCircle.arc" */
#define WIPE_CIRCLE_LYT          0x80301228u   /* "wipeCircle_00.brlyt" */
#define WIPE_DOKAN_DATA          0x80301260u   /* (by use) dWipeDokan_c's file names ("wipeDokan_02_inBlackDown.brlan"...) */
#define WIPE_DOKAN_VT            0x8030134Cu   /* dWipeDokan_c's vtable */
#define WIPE_KUPPA_ARC           0x803013D8u   /* "wipeKuppa/wipeKuppa.arc" */
#define WIPE_KUPPA_LYT           0x803013F0u   /* "wipeKuppa_05.brlyt" */
#define WIPE_KUPPA_VT            0x80301404u   /* dWipeKuppa_c's vtable */
#define WIPE_MARIO_ARC           0x80301490u   /* "wipeMario/wipeMario.arc" */
#define WIPE_MARIO_LYT           0x803014A8u   /* "wipeMario_02.brlyt" */
#define WIPE_MARIO_VT            0x803014BCu   /* dWipeMario_c's vtable */
#define SSM_ARC                  0x8032280Cu   /* "Layout/pointGet/pointGet.arc" (dSmallScoreManager_c's file names) */
#define STRAP_DATA               0x80322CC8u   /* (by use) dWiiStrap_c's file names ("wiiStrap_EngUS_roop.brlan"...) */
#define STRAP_VT                 0x80322DD0u   /* dWiiStrap_c's vtable */
#define CUR_LYT_NAMES            0x80322EB0u   /* (by use) CURSOR's layout names (eight pointers) */
#define CUR_ARC                  0x80322ED0u   /* "Layout/cursor/cursor.arc" */
#define CUR_VT                   0x80322EF0u   /* CURSOR's vtable */
#define WM_P_INSTANCE            0x8042A2D8u   /* dWarningManager_c::m_instance */
#define WM_P_WARNING_CHECK       0x8042A2DCu   /* dWarningManager_c::m_WarningCheck */
#define WM_P_CREATED             0x8042A2DDu   /* dWarningManager_c::m_Created */
#define WM_P_WARNING_FORBID      0x8042A2E0u   /* dWarningManager_c::m_WarningForbid */
#define RC_MNG_P                 0x8042A028u   /* dRemoconMng_c::m_instance */
#define SND_AUDIO_MGR_P          0x8042A488u   /* SndAudioMgr::sInstance */
#define PAD_CORE                 0x80377C88u   /* mPad::g_core */
#define PAD_CURRENT_CORE         0x8042A468u   /* mPad::g_currentCore */
#define ACTIVE_WIIMOTE_ID        0x8042A464u   /* ActiveWiimoteID */
#define PY_PLAYER_TYPE           0x80354E60u   /* daPyMng_c::mPlayerType */
#define PY_PLAYER_MODE           0x80354E70u   /* daPyMng_c::mPlayerMode */
#define PY_DEMO_MNG_P            0x80429C94u   /* daPyDemoMng_c::mspInstance */
#define NAND_THREAD_P            0x80429FB8u   /* dNandThread_c::m_instance */
#define GAME_KEY_P               0x80429F50u   /* dGameKey_c::m_instance */
#define INFO_P                   0x80429F7Cu   /* dInfo_c::m_instance */
#define KOOPA_JR_ESCAPE          0x8042A227u   /* dScStage_c::m_KoopaJrEscape */
#define WIPE_SOME_P              0x8042A440u   /* SomeWipeClass (the symbol map's name: the fader's current wipe) */
#define SELECT_CURSOR_P          0x8042A2C8u   /* SelectCursorPointer */
#define SSM_SIZES                0x80374E80u   /* (by use) dSmallScoreManager_c's static size block, filled once */
#define SSM_SIZES_DONE           0x8042A2D4u   /* (by use) its guard byte */
#define CUR_P_INSTANCE           0x8042A2E8u   /* (by use) CURSOR's instance (set by create) */
#define CUR_S_FLAG               0x8042A2ECu   /* (by use) a byte CURSOR's execute keeps from frame to frame */
#define CUR_S_POS                0x8042A2F0u   /* (by use) the pointer's position as execute last saw it (two floats) */
#define WM_DATA_DONE             0x8042A2E4u   /* (by use) the static init's guard byte for WM_DATA's two floats */
#define WIPE_CIRCLE_P            0x80429C30u   /* (by use) dWipeCircle_c's instance (set by the constructor, cleared by the destructor) */
#define WIPE_CIRCLE_S_DONE       0x80429C34u   /* (by use) the guard byte of CenterPosSet's static constants */
#define WIPE_DOKAN_P             0x80429C38u   /* (by use) dWipeDokan_c's instance */
#define WIPE_KUPPA_P             0x80429C40u   /* (by use) dWipeKuppa_c's instance */
#define WIPE_MARIO_P             0x80429C48u   /* (by use) dWipeMario_c's instance */
#define ERR_S_WAIT               0x80429C28u   /* (by use) a u16 the ErrorInfo unit's static init sets to 30 */
#define ERR_S_WAIT_DONE          0x80429C2Au   /* (by use) its guard byte */
#define STRAP_GROUP_NAMES        0x80429250u   /* (by use) dWiiStrap_c's group names (loadGroups) */
#define STRAP_GROUP_IDS          0x8042FC00u   /* (by use) the groups' animation indices (loadGroups) */
#define WARN_GATE                0x80428732u   /* (by use) a u16: the warning check runs only while it is set, and the ErrorInfo window's button select waits while it is */
#define BAT_GROUP_IDS            0x802EDE40u   /* (by use) the battery window's groups' animation indices (loadGroups) */
#define BAT_TEXT_IDS             0x802EDE70u   /* (by use) its text boxes' message IDs (setLangStrings) */
#define BAT_ANIM_TBL             0x802EDE90u   /* (by use) an animation index by battery level */
#define BAT_PLAYER_TBL           0x802EDEA8u   /* (by use) a per-player table the open animation walks */
#define ERR_GROUP_IDS            0x802EDEF8u   /* (by use) the ErrorInfo window's groups' animation indices (loadGroups) */
#define ERR_TBL_A                0x802EDF48u   /* (by use) a table by error kind (its finalize of OpenAnimeEndWait) */
#define ERR_TBL_B                0x802EDF64u   /* (by use) a second table by error kind */
#define ERR_BTN_TBL              0x802EDF80u   /* (by use) the buttons shown by error kind */
#define ERR_BTN_TBL_B            0x802EDFA4u   /* (by use) a second button table */
#define NUN_GROUP_IDS            0x802EDFF8u   /* (by use) the Nunchuk window's groups' animation indices (loadGroups) */
#define NUN_TEXT_IDS             0x802EE004u   /* (by use) its text boxes' message IDs (setLangStrings) */
#define OTH_GROUP_IDS            0x802EE018u   /* (by use) the other-controller window's groups' animation indices */
#define YOKO_GROUP_IDS           0x802EE028u   /* (by use) the sideways window's groups' animation indices */
#define WIPE_DOKAN_GROUP_IDS     0x802EE060u   /* (by use) dWipeDokan_c's groups' animation indices */
#define STR_ENGUS                0x80429254u   /* "EngUS" (dWiiStrap_c's layout name by language) */
#define STR_FRAUS                0x8042925Cu   /* "FraUS" */
#define STR_SPAUS                0x80429264u   /* "SpaUS" */
#define STR_BRLYT                0x8042926Cu   /* ".brlyt" */
#define BAT_ST_AREA              0x80351EE8u   /* (by use) the static init's base: the unit's static objects (its state IDs from + 16) */
#define ERR_ST_AREA              0x80352028u   /* (by use) the static init's base: the unit's static objects (its state IDs from + 16) */
#define NUN_ST_AREA              0x803522E8u   /* (by use) the static init's base: the unit's static objects (its state IDs from + 16) */
#define OTH_ST_AREA              0x803523E8u   /* (by use) the static init's base: the unit's static objects (its state IDs from + 16) */
#define YOKO_ST_AREA             0x803524E8u   /* (by use) the static init's base: the unit's static objects (its state IDs from + 16) */
#define WM_ST_AREA               0x80374EB8u   /* (by use) the static init's base: the unit's static objects (its state IDs from + 16) */
#define WIPE_CIRCLE_S_POS        0x803525E8u   /* (by use) CenterPosSet's static table of positions, filled once */
#define CUR_P_POINTER            0x80427C78u   /* (by use) a pointer to the Wii Remote pointer's state (its position at + 8 / + 12) */
#define WM_ERR_QUERY             0x80371870u   /* (by use) the argument of the player's remote's + 92 object's query (slot 16) */
/* the state IDs (sFStateID_c, built by each unit's static init; the names are the game's own strings) */
#define BAT_ST_DISP_WAIT                     0x80351EF8u   /* dWarningBattery_c::StateID_DispWait */
#define BAT_ST_OPEN_ANIME_END_WAIT           0x80351F38u   /* dWarningBattery_c::StateID_OpenAnimeEndWait */
#define BAT_ST_LOW_BATTERY_ANIME_END_WAIT    0x80351F78u   /* dWarningBattery_c::StateID_LowBatteryAnimeEndWait */
#define BAT_ST_DISP_END_WAIT                 0x80351FB8u   /* dWarningBattery_c::StateID_DispEndWait */
#define BAT_ST_EXIT_ANIME_END_WAIT           0x80351FF8u   /* dWarningBattery_c::StateID_ExitAnimeEndWait */
#define ERR_ST_DISP_WAIT                     0x80352038u   /* dWarningErrorInfo_c::StateID_DispWait */
#define ERR_ST_OPEN_ANIME_END_WAIT           0x80352078u   /* dWarningErrorInfo_c::StateID_OpenAnimeEndWait */
#define ERR_ST_BUTTON_ON_STAGE_ANIME_END_WAIT 0x803520B8u   /* dWarningErrorInfo_c::StateID_ButtonOnStageAnimeEndWait */
#define ERR_ST_BUTTON_CHANGE                 0x803520F8u   /* dWarningErrorInfo_c::StateID_ButtonChange */
#define ERR_ST_BUTTON_SELECT                 0x80352138u   /* dWarningErrorInfo_c::StateID_ButtonSelect */
#define ERR_ST_BUTTON_HIT_ANIME_END_WAIT     0x80352178u   /* dWarningErrorInfo_c::StateID_ButtonHitAnimeEndWait */
#define ERR_ST_DISP_END_WAIT                 0x803521B8u   /* dWarningErrorInfo_c::StateID_DispEndWait */
#define ERR_ST_HIT_ANIME_END_WAIT            0x803521F8u   /* dWarningErrorInfo_c::StateID_HitAnimeEndWait */
#define ERR_ST_EXIT_ANIME_END_WAIT           0x80352238u   /* dWarningErrorInfo_c::StateID_ExitAnimeEndWait */
#define ERR_ST_FILE_DELETE_WAIT              0x80352278u   /* dWarningErrorInfo_c::StateID_FileDeleteWait */
#define ERR_ST_INFINITY_DISP                 0x803522B8u   /* dWarningErrorInfo_c::StateID_InfinityDisp */
#define NUN_ST_START_WAIT                    0x803522F8u   /* dWarningNunchuk_c::StateID_StartWait */
#define NUN_ST_OPEN_ANIME_END_WAIT           0x80352338u   /* dWarningNunchuk_c::StateID_OpenAnimeEndWait */
#define NUN_ST_EXIT_WAIT                     0x80352378u   /* dWarningNunchuk_c::StateID_ExitWait */
#define NUN_ST_EXIT_ANIME_END_WAIT           0x803523B8u   /* dWarningNunchuk_c::StateID_ExitAnimeEndWait */
#define OTH_ST_START_WAIT                    0x803523F8u   /* dWarningOther_c::StateID_StartWait */
#define OTH_ST_OPEN_ANIME_END_WAIT           0x80352438u   /* dWarningOther_c::StateID_OpenAnimeEndWait */
#define OTH_ST_EXIT_WAIT                     0x80352478u   /* dWarningOther_c::StateID_ExitWait */
#define OTH_ST_EXIT_ANIME_END_WAIT           0x803524B8u   /* dWarningOther_c::StateID_ExitAnimeEndWait */
#define YOKO_ST_START_WAIT                   0x803524F8u   /* dWarningYoKo_c::StateID_StartWait */
#define YOKO_ST_OPEN_ANIME_END_WAIT          0x80352538u   /* dWarningYoKo_c::StateID_OpenAnimeEndWait */
#define YOKO_ST_EXIT_WAIT                    0x80352578u   /* dWarningYoKo_c::StateID_ExitWait */
#define YOKO_ST_EXIT_ANIME_END_WAIT          0x803525B8u   /* dWarningYoKo_c::StateID_ExitAnimeEndWait */
#define WM_ST_WARNING_CHECK                  0x80374EC8u   /* dWarningManager_c::StateID_WarningCheck */
#define WM_ST_WARNING_CAUTION                0x80374F08u   /* dWarningManager_c::StateID_WarningCaution */
#define WM_ST_WARNING_NUNCHUK                0x80374F48u   /* dWarningManager_c::StateID_WarningNunchuk */
#define WM_ST_WARNING_YOKO                   0x80374F88u   /* dWarningManager_c::StateID_WarningYoKo */
#define WM_ST_WARNING_EXIT_ANIME_END_WAIT    0x80374FC8u   /* dWarningManager_c::StateID_WarningExitAnimeEndWait */
#define WM_ST_WARNING_BATTERY                0x80375008u   /* dWarningManager_c::StateID_WarningBattery */
#define WM_ST_WARNING_ERROR                  0x80375048u   /* dWarningManager_c::StateID_WarningError */
#define WM_ST_WARNING_SAVE_ERROR             0x80375088u   /* dWarningManager_c::StateID_WarningSaveError */
/* the floating-point constants (sdata2), named by value */
#define KF_0                     0x8042B1F0u   /* 0f */
#define KF_0_5                   0x8042B1F4u   /* 0.5f */
#define KF_20                    0x8042C4A0u   /* 20f */
#define KF_32                    0x8042C4A8u   /* 32f */
#define KF_32_B                  0x8042C4B0u   /* 32f */
#define KF_12                    0x8042C4B8u   /* 12f */
#define KF_38                    0x8042C4C0u   /* 38f */
#define KF_33                    0x8042C4C8u   /* 33f */
#define KF_32_C                  0x8042C4D0u   /* 32f */
#define KF_20_B                  0x8042C4D8u   /* 20f */
#define KF_34                    0x8042C4E0u   /* 34f */
#define KF_34_B                  0x8042C4E8u   /* 34f */
#define KF_12_B                  0x8042C4F0u   /* 12f */
#define KF_39                    0x8042C4F8u   /* 39f */
#define KF_35                    0x8042C500u   /* 35f */
#define KF_34_C                  0x8042C508u   /* 34f */
#define KF_20_C                  0x8042C510u   /* 20f */
#define KF_29                    0x8042C518u   /* 29f */
#define KF_29_B                  0x8042C520u   /* 29f */
#define KF_11                    0x8042C528u   /* 11f */
#define KF_34_D                  0x8042C530u   /* 34f */
#define KF_29_C                  0x8042C538u   /* 29f */
#define KF_29_D                  0x8042C540u   /* 29f */
#define KF_0_6                   0x8042CCE8u   /* 0.6f */
#define KF_0_75                  0x8042CCECu   /* 0.75f */
#define KF_0_8                   0x8042D310u   /* 0.8f */
#define KF_0_8_B                 0x8042D314u   /* 0.8f */
#define KF_1                     0x8042D318u   /* 1f */
#define KF_1_B                   0x8042D31Cu   /* 1f */
#define KF_1_1                   0x8042D320u   /* 1.1f */
#define KF_1_1_B                 0x8042D324u   /* 1.1f */
#define KF_0_8_C                 0x8042D328u   /* 0.8f */
#define KF_0_8_D                 0x8042D32Cu   /* 0.8f */
#define KF_640                   0x8042D330u   /* 640f */
#define KF_352                   0x8042D334u   /* 352f */
#define KF_640_B                 0x8042D338u   /* 640f */
#define KF_352_B                 0x8042D33Cu   /* 352f */
#define KF_0_8_E                 0x8042D340u   /* 0.8f */
#define KF_1_C                   0x8042D344u   /* 1f */
#define KF_1_1_C                 0x8042D348u   /* 1.1f */
#define KF_M304                  0x8042D350u   /* -304f */
#define KF_304                   0x8042D354u   /* 304f */
#define KF_M228                  0x8042D358u   /* -228f */
#define KF_228                   0x8042D35Cu   /* 228f */
#define KF_0_B                   0x8042D360u   /* 0f */
/* the one-name lists (sdata: a pointer to the pane / text box / file name) and the integers in sdata2 */
#define S_T_PLAYER_01            0x80427778u   /* "T_player_01" */
#define S_N_PLAYERBUTTON         0x80427780u   /* "N_playerButton" */
#define S_W_EXTENSIONCN          0x80427788u   /* "W_extensionCN" */
#define S_T_CLASIC_S_00          0x80427790u   /* "T_clasic_S_00" */
#define S_W_EXTENSIONCLA         0x80427798u   /* "W_extensionCla" */
#define S_T_YOKOMOCHIS_00        0x804277A0u   /* "T_yokomochiS_00" */
#define S_W_EXTENSIONYOKO        0x804277A8u   /* "W_extensionYoko" */
#define S_WIPECIRCLE_00_INWINDOW_BRLAN 0x804277B0u   /* "wipeCircle_00_inWindow.brlan" */
#define S_A00_INWINDOW           0x804277B8u   /* "A00_inWindow" */
#define S_W_CIRCLE_00            0x804277C0u   /* "W_circle_00" */
#define S_P_BASEBLACK_00         0x804277C8u   /* "P_baseBlack_00" */
#define S_WIPEKUPPA_05_INWINDOW_BRLAN 0x804277D0u   /* "wipeKuppa_05_inWindow.brlan" */
#define S_A00_INWINDOW_B         0x804277D8u   /* "A00_inWindow" */
#define S_W_KUPPA_00             0x804277E0u   /* "W_kuppa_00" */
#define S_WIPEMARIO_02_INWINDOW_BRLAN 0x804277E8u   /* "wipeMario_02_inWindow.brlan" */
#define S_A00_INWINDOW_C         0x804277F0u   /* "A00_inWindow" */
#define S_W_MARIO_00             0x804277F8u   /* "W_Mario_00" */
#define S_WIISTRAP_ENGUS_ROOP_BRLAN 0x80429238u   /* "wiiStrap_EngUS_roop.brlan" */
#define S_WIISTRAP_FRAUS_ROOP_BRLAN 0x8042923Cu   /* "wiiStrap_FraUS_roop.brlan" */
#define S_WIISTRAP_GEREU_00_ROOP_BRLAN 0x80429240u   /* "wiiStrap_GerEU_00_roop.brlan" */
#define S_WIISTRAP_ITAEU_00_ROOP_BRLAN 0x80429244u   /* "wiiStrap_ItaEU_00_roop.brlan" */
#define S_WIISTRAP_SPAUS_ROOP_BRLAN 0x80429248u   /* "wiiStrap_SpaUS_roop.brlan" */
#define S_WIISTRAP_NEDEU_00_ROOP_BRLAN 0x8042924Cu   /* "wiiStrap_NedEU_00_roop.brlan" */
#define KI_5                     0x8042B1D0u   /* the integer 5 (sdata2) */
#define KI_3                     0x8042B1D8u   /* the integer 3 (sdata2) */
#define KI_1                     0x8042B1E0u   /* the integer 1 (sdata2) */
#define KI_0                     0x8042B1E8u   /* the integer 0 (sdata2) */
#define KI_0_B                   0x8042B1F8u   /* the integer 0 (sdata2) */
#define KI_0_C                   0x8042B200u   /* the integer 0 (sdata2) */
/* dWarningManager_c's fields (2,964 bytes) */
#define WM_OTHER                 116   /* dWarningOther_c */
#define WM_NUNCHUK               608   /* dWarningNunchuk_c */
#define WM_YOKO                  1100   /* dWarningYoKo_c */
#define WM_BATTERY               1592   /* dWarningBattery_c */
#define WM_ERRORINFO             2268   /* dWarningErrorInfo_c */
#define WM_B00                   2816   /* m_b00 (NSMBW-Decomp) */
#define WM_B09                   2825   /* m_b09 (NSMBW-Decomp) */
#define WM_STATE                 2828   /* the state wrapper (dStateWrapper_c<dWarningManager_c>) */
#define WM_ERROR_ID              2896   /* mErrorID (NSMBW-Decomp) */
#define WM_STYLE_SEEN            2900   /* (by use) each player's controller style as last checked, 4 words */
#define WM_BATTERY_REQ           2957   /* (by use) a low-battery check is due */
#define WM_ERROR_REQ             2958   /* (by use) a player error is queued (the ErrorInfo window) */
#define WM_B8F                   2959   /* m_b8f (NSMBW-Decomp): setError's flag, the save error */
#define WM_BUSY                  2960   /* (by use) a warning is up: no new check */

/* ================================================================== dWarningBattery_c (0x80015D60-0x80016E80) */
/* 0x80015D60: (the constructor: the layout, the state wrapper, the four players' battery positions) */
static void bat_ctor(GM_CTX) {
    I2_FN(0x80015D60u);
    R(4) = BAT_VT;
    NV_R(30, R(3));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 8;
    BL(0x80015D8Cu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = BAT_VT_STATEMGR_BASE;
    R(9) = VT_STATEIDCHK;
    R(8) = BAT_VT_STATEEXEC;
    R(7) = BAT_VT_STATEMETHOD;
    NV_R(31, 0);
    gm_set_u32(R(30) + 416, R(3));
    R(5) = R(30) + 424;
    R(4) = R(30) + 420;
    R(3) = R(30) + 440;
    gm_set_u32(R(30) + 420, R(9));
    R(6) = BAT_ST_DISP_WAIT;
    gm_set_u32(R(30) + 424, R(8));
    gm_set_u32(R(30) + 428, R(7));
    gm_set_u32(R(30) + 432, R(30));
    gm_set_u32(R(30) + 436, R(31));
    BL(0x80015DE0u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = BAT_VT_STATEMGR;
    gm_set_u32(R(30) + 416, R(3));
    R(3) = R(30) + 596;
    R(4) = 0x80015E30u;
    R(5) = 0x8000FBF0u;
    R(6) = 12;
    R(7) = 4;
    BL(0x80015E0Cu, __construct_array_802DC9A0);
    gm_set_u8(R(30) + 644, R(31));
    R(3) = R(30);
}
/* 0x80015E30: (__ct__7mVec3_cFv: a copy of mVec3_c's empty constructor, for the array in the constructor) */
static void mVec3_ct(GM_CTX) {

}
/* 0x80015E40: (by use: the state wrapper's method part's deleting destructor, its vtable's slot 2) */
static void bat_stateMethod_dtor(GM_CTX) {
    I2_FN(0x80015E40u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) BL(0x80015E68u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x80015E80: (by use: the state executor part's deleting destructor) */
static void bat_stateExec_dtor(GM_CTX) {
    I2_FN(0x80015E80u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) BL(0x80015EA8u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x80015EC0: (by use: the state manager base's deleting destructor) */
static void bat_stateMgrBase_dtor(GM_CTX) {
    I2_FN(0x80015EC0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80015EF4u, hle___dt__15dStateMgrBase_cFv);
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80015F04u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x80015F20: (by use: the state manager's deleting destructor - the wrapper's, + 416 / + 2828) */
static void bat_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80015F20u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80015F58u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80015F68u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x80015F90: (the deleting destructor) */
static void bat_dtor(GM_CTX) {
    I2_FN(0x80015F90u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(5) = 12;
    R(4) = 0x8000FBF0u;
    R(6) = 4;
    R(3) = R(3) + 596;
    BL(0x80015FCCu, __destroy_arr_802DCA98);
    { uint32_t a_ = R(30); R(0) = a_ + 0x1A0u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80015FE8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    R(3) = R(30) + 8;
    R(4) = -1;
    BL(0x80015FF4u, hle___dt__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80016004u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x80016020: (loads batteryInfo/batteryInfo.arc and builds the layout once) */
static void bat_createLayout(GM_CTX) {
    I2_FN(0x80016020u);
    NV_R(31, BAT_DATA);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 644);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(4) = R(31) + 864;
    R(5) = 0;
    R(3) = R(3) + 8;
    BL(0x80016064u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 16);
        R(3) = R(30) + 8;
        R(4) = R(31) + 892;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BCTRL(0x80016090u);
        R(3) = R(30) + 8;
        R(4) = R(31) + 128;
        R(5) = 4;
        BL(0x800160A0u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + 8;
        R(4) = R(31) + 220;
        R(6) = 11;
        R(5) = BAT_GROUP_IDS;
        BL(0x800160B8u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + 8;
        BL(0x800160C0u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 476, R(3));
        R(3) = R(30) + 8;
        R(4) = R(31) + 376;
        R(5) = R(30) + 480;
        R(6) = 9;
        BL(0x800160D8u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(30) + 8;
        R(4) = R(31) + 656;
        R(5) = R(30) + 516;
        R(6) = 20;
        BL(0x800160ECu, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + 8;
        R(4) = R(31) + 832;
        R(6) = 200;
        R(5) = BAT_TEXT_IDS;
        R(7) = 8;
        BL(0x80016108u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(8) = gm_u32(R(30) + 476);
        R(6) = 1;
        R(0) = 0;
        R(3) = R(30) + 8;
        R(7) = gm_u8(R(8) + 187);
        R(4) = 0;
        R(5) = 0;
        R(7) = R(7) & 0xFEu;
        R(7) = R(7) | 0x1u;
        gm_set_u8(R(8) + 187, R(7));
        gm_set_u8(R(30) + 644, R(6));
        R(9) = gm_u32(R(30) + 480);
        gm_set_u8(R(30) + 645, R(0));
        R(8) = gm_u32(R(30) + 484);
        gm_set_u8(R(30) + 650, R(0));
        R(7) = gm_u32(R(30) + 488);
        gm_set_u8(R(30) + 646, R(0));
        R(6) = gm_u32(R(30) + 492);
        LFS(0, R(9) + 44);
        STFS(R(30) + 596, 0);
        LFS(0, R(9) + 48);
        STFS(R(30) + 600, 0);
        LFS(0, R(9) + 52);
        STFS(R(30) + 604, 0);
        gm_set_u8(R(30) + 647, R(0));
        LFS(0, R(8) + 44);
        STFS(R(30) + 608, 0);
        LFS(0, R(8) + 48);
        STFS(R(30) + 612, 0);
        LFS(0, R(8) + 52);
        STFS(R(30) + 616, 0);
        gm_set_u8(R(30) + 648, R(0));
        LFS(0, R(7) + 44);
        STFS(R(30) + 620, 0);
        LFS(0, R(7) + 48);
        STFS(R(30) + 624, 0);
        LFS(0, R(7) + 52);
        STFS(R(30) + 628, 0);
        gm_set_u8(R(30) + 649, R(0));
        LFS(0, R(6) + 44);
        STFS(R(30) + 632, 0);
        LFS(0, R(6) + 48);
        STFS(R(30) + 636, 0);
        LFS(0, R(6) + 52);
        STFS(R(30) + 640, 0);
        BL(0x800161C0u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(30) + 8;
        BL(0x800161C8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(30) + 16);
        R(3) = R(30) + 8;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x800161DCu);
        R(3) = R(30) + 8;
        BL(0x800161E4u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
        R(0) = 151;
        gm_set_u8(R(30) + 20, R(0));
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x80016210: (the state machine's step, then the animations and the layout) */
static void bat_execute(GM_CTX) {
    I2_FN(0x80016210u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 650);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 8;
        BL(0x80016238u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
        R(0) = 0;
        gm_set_u8(R(31) + 650, R(0));
        R(3) = R(31) + 416;
        R(12) = gm_u32(R(31) + 416);
        R(4) = BAT_ST_DISP_WAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BCTRL(0x8001625Cu);
    }
    R(12) = gm_u32(R(31) + 416);
    R(3) = R(31) + 416;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTRL(0x80016270u);
    R(3) = R(31) + 8;
    BL(0x80016278u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + 16);
    R(3) = R(31) + 8;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTRL(0x8001628Cu);
}
/* 0x800162A0: (the state wrapper's virtual + 24: forwards to its state manager at + 24) */
static void bat_sw_v24(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800162B0: (the state wrapper's virtual + 16: forwards to its state manager at + 24) */
static void bat_sw_v16(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800162C0: (draws the layout while it is shown) */
static void bat_draw(GM_CTX) {
    R(0) = gm_u8(R(3) + 645);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = R(3) + 8;
    hle_fn_80006EA0(GM_PASS);
}
/* 0x800162E0: (frees the layout) */
static void bat_doDelete(GM_CTX) {
    R(3) = R(3) + 8;
    hle_free__Q23m2d13EmbedLayout_cFv(GM_PASS);
}
/* 0x800162F0: dWarningBattery_c::finalizeState_DispWait */
static void bat_finalizeState_DispWait(GM_CTX) {
    R(3) = R(3) + 8;
    hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv(GM_PASS);
}
/* 0x80016300: dWarningBattery_c::executeState_DispWait */
static void bat_executeState_DispWait(GM_CTX) {
    I2_FN(0x80016300u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u8(R(3) + 645);
    NV_R(26, R(3));
    if (CMPS(R(0), 0) == 0) {
        R(11) = sp + 32;
        return;
    }
    NV_R(29, R(26));
    NV_R(27, 0);
    NV_R(28, 0);
    NV_R(30, 0);
    NV_R(31, 1);
    for (;;) {
        R(4) = gm_u32(R(29) + 480);
        R(3) = R(27);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, R(0));
        BL(0x80016350u, PlayerEnterCheck__8dGameComFi_800B4710);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(26) + R(27);
            gm_set_u8(R(4) + 646, R(30));
            R(0) = gm_u32(RC_MNG_P);
            R(3) = R(0) + R(28);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 80);
            if (CMPS(R(0), 0) < 0) {
                R(11) = sp + 32;
                return;
            }
            gm_set_u32(R(29) + 660, R(0));
            gm_set_u8(R(4) + 646, R(31));
        }
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 4);
        NV_R(29, R(29) + 4);
        if (CMPS(R(27), 4) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(5) = gm_u32(R(26) + 476);
    R(3) = R(26) + 416;
    R(0) = gm_u8(R(5) + 187);
    R(4) = BAT_ST_OPEN_ANIME_END_WAIT;
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(5) + 187, R(0));
    R(12) = gm_u32(R(26) + 416);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTRL(0x800163C4u);
    R(11) = sp + 32;
}
/* 0x800163E0: dWarningBattery_c::initializeState_DispWait */
static void bat_initializeState_DispWait(GM_CTX) {

}
/* 0x800163F0: dWarningBattery_c::finalizeState_OpenAnimeEndWait */
static void bat_finalizeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x800163F0u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x80016414u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 0;
    gm_set_u8(R(31) + 650, R(0));
}
/* 0x80016430: dWarningBattery_c::executeState_OpenAnimeEndWait */
static void bat_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x80016430u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(26, R(3));
    R(4) = -1;
    R(3) = R(3) + 8;
    BL(0x80016454u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(11) = sp + 48;
        return;
    }
    R(0) = 2;
    R(4) = R(26);
    NV_R(28, 0);
    ctx->ctr = R(0);
    for (;;) {
        R(3) = gm_u32(R(4) + 516);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(4) + 520);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(4) + 524);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(4) + 528);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(4) + 532);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(4) + 536);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(4) + 540);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(4) + 544);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(4) + 548);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(4) + 552);
        R(4) = R(4) + 40;
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
        ctx->ctr--;
        if (ctx->ctr != 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    NV_R(31, R(26));
    NV_R(30, R(26));
    NV_R(27, 0);
    NV_R(29, BAT_PLAYER_TBL);
    for (;;) {
        R(3) = R(27);
        BL(0x80016530u, PlayerEnterCheck__8dGameComFi_800B4710);
        if (CMPS(R(3), 0) != 0) {
            R(6) = gm_u32(R(31) + 480);
            R(3) = R(26) + 8;
            R(4) = R(27) + 1;
            R(5) = 0;
            R(0) = gm_u8(R(6) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(6) + 187, R(0));
            R(6) = gm_u32(R(31) + 480);
            LFS(0, R(30) + 596);
            STFS(R(6) + 44, 0);
            LFS(0, R(30) + 600);
            STFS(R(6) + 48, 0);
            LFS(0, R(30) + 604);
            STFS(R(6) + 52, 0);
            BL(0x80016578u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            R(5) = gm_u32(R(31) + 660);
            NV_R(30, R(30) + 12);
            NV_R(28, R(28) + 1);
            if (CMPS(R(5), 1) <= 0) {
                R(0) = gm_u32(R(29) + 0);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(26) + R(0);
                R(3) = gm_u32(R(3) + 516);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(3) + 187, R(0));
            } else {
                R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                R(4) = R(29) + R(0);
                R(0) = R(0) | 0x0u;
                for (;;) {
                    R(0) = gm_u32(R(4) + 0);
                    { uint32_t a_ = R(5); R(5) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(5) < a_; }
                    CR0(ctx, R(5));
                    R(4) = R(4) - 4;
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(3) = R(26) + R(0);
                    R(3) = gm_u32(R(3) + 516);
                    R(0) = gm_u8(R(3) + 187);
                    R(0) = R(0) & 0xFEu;
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(3) + 187, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        GM_LOOP();
                        continue;
                    }
                    break;
                }
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 20);
        NV_R(31, R(31) + 4);
        if (CMPS(R(27), 4) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(8) = gm_u32(R(26) + 512);
    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
    R(3) = BAT_ANIM_TBL;
    R(5) = gm_u32(R(8) + 48);
    R(0) = gm_u32(R(3) + R(0));
    R(3) = R(26) + 416;
    gm_set_u32(sp + 12, R(5));
    R(4) = BAT_ST_LOW_BATTERY_ANIME_END_WAIT;
    R(7) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(6) = gm_u32(R(8) + 44);
    R(7) = R(26) + R(7);
    R(0) = gm_u32(R(8) + 52);
    R(5) = gm_u32(R(7) + 480);
    gm_set_u32(sp + 16, R(0));
    LFS(1, R(5) + 44);
    STFS(R(8) + 44, 1);
    LFS(0, sp + 12);
    STFS(R(8) + 48, 0);
    LFS(0, sp + 16);
    STFS(R(8) + 52, 0);
    R(12) = gm_u32(R(26) + 416);
    gm_set_u32(sp + 8, R(6));
    R(12) = gm_u32(R(12) + 24);
    STFS(sp + 8, 1);
    ctx->ctr = R(12);
    BCTRL(0x8001666Cu);
    R(11) = sp + 48;
}
/* 0x80016690: dWarningBattery_c::initializeState_OpenAnimeEndWait */
static void bat_initializeState_OpenAnimeEndWait(GM_CTX) {

}
/* 0x800166A0: dWarningBattery_c::finalizeState_LowBatteryAnimeEndWait */
static void bat_finalizeState_LowBatteryAnimeEndWait(GM_CTX) {

}
/* 0x800166B0: dWarningBattery_c::executeState_LowBatteryAnimeEndWait */
static void bat_executeState_LowBatteryAnimeEndWait(GM_CTX) {
    I2_FN(0x800166B0u);
    R(4) = -1;
    NV_R(30, R(3));
    R(3) = R(3) + 8;
    BL(0x800166D4u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = R(30) + 8;
    R(4) = 5;
    BL(0x800166E8u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x800166F4u, PlayerEnterCheck__8dGameComFi_800B4710);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30) + 8;
            R(4) = R(31) + 6;
            BL(0x80016708u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(12) = gm_u32(R(30) + 416);
    R(3) = R(30) + 416;
    R(12) = gm_u32(R(12) + 24);
    R(4) = BAT_ST_DISP_END_WAIT;
    ctx->ctr = R(12);
    BCTRL(0x80016730u);
}
/* 0x80016750: dWarningBattery_c::initializeState_LowBatteryAnimeEndWait */
static void bat_initializeState_LowBatteryAnimeEndWait(GM_CTX) {

}
/* 0x80016760: dWarningBattery_c::finalizeState_DispEndWait */
static void bat_finalizeState_DispEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 656, R(0));
}
/* 0x80016770: dWarningBattery_c::executeState_DispEndWait */
static void bat_executeState_DispEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 656);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 656, R(0));
    if (CMPS(R(0), 120) < 0) return;
    R(12) = gm_u32(R(3) + 416); R(3) += 416;
    R(4) = BAT_ST_EXIT_ANIME_END_WAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800167A0: dWarningBattery_c::initializeState_DispEndWait */
static void bat_initializeState_DispEndWait(GM_CTX) {

}
/* 0x800167B0: dWarningBattery_c::finalizeState_ExitAnimeEndWait */
static void bat_finalizeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x800167B0u);
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x800167CCu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + 8;
    R(4) = 10;
    R(5) = 0;
    BL(0x800167DCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}
/* 0x800167F0: dWarningBattery_c::executeState_ExitAnimeEndWait */
static void bat_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x800167F0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x80016810u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 645, R(0));
        R(5) = gm_u32(R(31) + 476);
        R(3) = R(31) + 416;
        R(0) = gm_u8(R(5) + 187);
        R(4) = BAT_ST_DISP_WAIT;
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(5) + 187, R(0));
        R(12) = gm_u32(R(31) + 416);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BCTRL(0x8001684Cu);
    }
}
/* 0x80016860: dWarningBattery_c::initializeState_ExitAnimeEndWait */
static void bat_initializeState_ExitAnimeEndWait(GM_CTX) {

}
/* 0x80016870: (by use: shown, and the players whose bits are set in r4) */
static void bat_setPlayers(GM_CTX) {
    R(0) = R(4) & 0x1u;
    CR0(ctx, R(0));
    R(5) = 1;
    gm_set_u8(R(3) + 645, R(5));
    if (!CR_BIT(ctx, 2)) gm_set_u8(R(3) + 646, R(5));
    R(0) = R(4) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) gm_set_u8(R(3) + 647, R(5));
    R(0) = R(4) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) gm_set_u8(R(3) + 648, R(5));
    R(0) = R(4) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) return;
    gm_set_u8(R(3) + 649, R(5));
}
/* 0x800168B0: (the state executor factory's build: the executor (+ 4) for a state ID whose virtual + 12 says it is valid) */
static void bat_sf_build(GM_CTX) {
    I2_FN(0x800168B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTRL(0x800168E0u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    }
}
/* 0x80016910: (the state executor factory's dispose: clears the caller's pointer) */
static void bat_sf_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}
/* 0x80016920: (the state method executor's call: the state ID (+ 8)'s virtual + 40 on the owner (+ 4)) */
static void bat_sx_v40(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80016940: (the state method executor's call: the state ID (+ 8)'s virtual + 44 on the owner (+ 4)) */
static void bat_sx_v44(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80016960: (the state method executor's call: the state ID (+ 8)'s virtual + 48 on the owner (+ 4)) */
static void bat_sx_v48(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80016980: (the state wrapper's virtual + 12: forwards to its state manager at + 24) */
static void bat_sw_v12(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80016990: (the state wrapper's virtual + 20: forwards to its state manager at + 24) */
static void bat_sw_v20(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800169A0: (the state wrapper's virtual + 28: forwards to its state manager at + 24) */
static void bat_sw_v28(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800169B0: (the state wrapper's virtual + 32: forwards to its state manager at + 24) */
static void bat_sw_v32(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800169C0: (the state wrapper's virtual + 36: forwards to its state manager at + 24) */
static void bat_sw_v36(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800169D0: (the state wrapper's virtual + 40: forwards to its state manager at + 24) */
static void bat_sw_v40(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800169E0: (the state wrapper's virtual + 44: forwards to its state manager at + 24) */
static void bat_sw_v44(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80016A80: (the unit's static init: the state IDs) */
static void bat_sinit(GM_CTX) {
    I2_FN(0x80016A80u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, BAT_DATA);
    R(3) = R(29) + 1200;
    NV_R(27, gm_u32(R(29) + 1200));
    R(6) = R(29) + 1212;
    R(5) = R(29) + 1224;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, BAT_ST_AREA);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1380;
    R(10) = gm_u32(R(29) + 1212);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1224);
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
    BL(0x80016B04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, BAT_VT_STATEID);
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80010000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(31) + 28288;
    R(10) = gm_u32(sp + 164);
    R(5) = R(28);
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
    BL(0x80016B6Cu, __register_global_object_802DC780);
    R(3) = R(29) + 1236;
    R(6) = R(29) + 1248;
    R(5) = R(29) + 1260;
    NV_R(27, gm_u32(R(29) + 1236));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1416;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1248);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1260);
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
    BL(0x80016BCCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 28288;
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
    BL(0x80016C28u, __register_global_object_802DC780);
    R(3) = R(29) + 1272;
    R(6) = R(29) + 1284;
    R(5) = R(29) + 1296;
    NV_R(27, gm_u32(R(29) + 1272));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1460;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1284);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1296);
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
    BL(0x80016C88u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 28288;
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
    BL(0x80016CE4u, __register_global_object_802DC780);
    R(3) = R(29) + 1308;
    R(6) = R(29) + 1320;
    R(5) = R(29) + 1332;
    NV_R(27, gm_u32(R(29) + 1308));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1512;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1320);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1332);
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
    BL(0x80016D44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 28288;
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
    BL(0x80016DA0u, __register_global_object_802DC780);
    R(3) = R(29) + 1344;
    R(6) = R(29) + 1356;
    R(5) = R(29) + 1368;
    NV_R(27, gm_u32(R(29) + 1344));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1552;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1356);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1368);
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
    BL(0x80016E00u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 28288;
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
    BL(0x80016E5Cu, __register_global_object_802DC780);
    R(11) = sp + 224;
}

/* ================================================================== dWarningErrorInfo_c (0x80016E80-0x80018BB0) */
/* 0x80016F70: (the constructor) */
static void err_ctor(GM_CTX) {
    I2_FN(0x80016F70u);
    R(4) = ERR_VT;
    NV_R(30, R(3));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 8;
    BL(0x80016F9Cu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = ERR_VT_STATEMGR_BASE;
    R(9) = VT_STATEIDCHK;
    R(8) = ERR_VT_STATEEXEC;
    R(7) = ERR_VT_STATEMETHOD;
    NV_R(31, 0);
    gm_set_u32(R(30) + 416, R(3));
    R(5) = R(30) + 424;
    R(4) = R(30) + 420;
    R(3) = R(30) + 440;
    gm_set_u32(R(30) + 420, R(9));
    R(6) = ERR_ST_DISP_WAIT;
    gm_set_u32(R(30) + 424, R(8));
    gm_set_u32(R(30) + 428, R(7));
    gm_set_u32(R(30) + 432, R(30));
    gm_set_u32(R(30) + 436, R(31));
    BL(0x80016FF0u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 556, R(31));
    R(3) = ERR_VT_STATEMGR;
    gm_set_u32(R(30) + 416, R(3));
    R(3) = R(30);
}
/* 0x80017020: (by use: the state wrapper's method part's deleting destructor, its vtable's slot 2) */
static void err_stateMethod_dtor(GM_CTX) {
    I2_FN(0x80017020u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) BL(0x80017048u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x80017060: (by use: the state executor part's deleting destructor) */
static void err_stateExec_dtor(GM_CTX) {
    I2_FN(0x80017060u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) BL(0x80017088u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x800170A0: (by use: the state manager base's deleting destructor) */
static void err_stateMgrBase_dtor(GM_CTX) {
    I2_FN(0x800170A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x800170D4u, hle___dt__15dStateMgrBase_cFv);
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x800170E4u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x80017100: (by use: the state manager's deleting destructor - the wrapper's, + 416 / + 2828) */
static void err_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80017100u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80017138u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80017148u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x80017170: (the deleting destructor) */
static void err_dtor(GM_CTX) {
    I2_FN(0x80017170u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x1A0u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x800171B0u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    R(3) = R(30) + 8;
    R(4) = -1;
    BL(0x800171BCu, hle___dt__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x800171CCu, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x800171F0: (loads errorInfo/errorInfo.arc and builds the layout once) */
static void err_createLayout(GM_CTX) {
    I2_FN(0x800171F0u);
    NV_R(30, ERR_DATA);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 556);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(4) = R(30) + 792;
    R(5) = 0;
    R(3) = R(3) + 8;
    BL(0x80017238u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + 16);
        R(3) = R(29) + 8;
        R(4) = R(30) + 816;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BCTRL(0x80017264u);
        R(3) = R(29) + 8;
        R(4) = R(30) + 352;
        R(5) = 10;
        BL(0x80017274u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(29) + 8;
        R(4) = R(30) + 480;
        R(6) = 20;
        R(5) = ERR_GROUP_IDS;
        BL(0x8001728Cu, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(29) + 8;
        BL(0x80017294u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(29) + 476, R(3));
        R(3) = R(29) + 8;
        R(4) = R(30) + 644;
        R(5) = R(29) + 480;
        R(6) = 9;
        BL(0x800172ACu, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = R(29) + 8;
        R(4) = S_T_PLAYER_01;
        R(5) = KI_5;
        R(6) = 201;
        R(7) = 1;
        BL(0x800172C4u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        NV_R(31, 0);
        gm_set_u32(R(29) + 544, R(31));
        R(3) = R(29) + 8;
        R(5) = R(29) + 516;
        R(4) = S_N_PLAYERBUTTON;
        R(6) = 2;
        BL(0x800172E0u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(29) + 8;
        R(4) = R(30) + 776;
        R(5) = R(29) + 524;
        R(6) = 3;
        BL(0x800172F4u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(6) = gm_u32(R(29) + 476);
        R(4) = 151;
        R(0) = 1;
        R(3) = 1;
        R(5) = gm_u8(R(6) + 187);
        R(5) = R(5) & 0xFEu;
        gm_set_u8(R(6) + 187, R(5));
        gm_set_u8(R(29) + 20, R(4));
        gm_set_u8(R(29) + 556, R(0));
        gm_set_u8(R(29) + 557, R(31));
        gm_set_u8(R(29) + 558, R(31));
    } else {
        R(3) = 0;
    }
}
/* 0x80017340: (the state machine's step, then the animations and the layout) */
static void err_execute(GM_CTX) {
    I2_FN(0x80017340u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 558);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(3) + 416); R(3) += 416;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x800173ECu);
        R(3) = R(31) + 8;
        BL(0x800173F4u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 16);
        R(3) = R(31) + 8;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x80017408u);
        return;
    }
    R(3) = R(3) + 8;
    BL(0x80017368u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 558, R(0));
    R(3) = gm_u32(SELECT_CURSOR_P);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0;
        BL(0x80017384u, hle_HideSelectCursor);
    }
    R(3) = R(31) + 8;
    R(4) = 1;
    R(5) = 1;
    BL(0x80017394u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 8;
    R(4) = 2;
    R(5) = 1;
    BL(0x800173A4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 8;
    R(4) = 3;
    R(5) = 1;
    BL(0x800173B4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 0;
    gm_set_u8(R(31) + 557, R(0));
    R(3) = R(31) + 416;
    R(12) = gm_u32(R(31) + 416);
    R(4) = ERR_ST_DISP_WAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTRL(0x800173D8u);
    R(3) = R(31) + 8;
    BL(0x800173F4u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + 16);
    R(3) = R(31) + 8;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTRL(0x80017408u);
}
/* 0x80017420: (the state wrapper's virtual + 24: forwards to its state manager at + 24) */
static void err_sw_v24(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80017430: (the state wrapper's virtual + 16: forwards to its state manager at + 24) */
static void err_sw_v16(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80017440: (draws the layout while it is shown) */
static void err_draw(GM_CTX) {
    R(0) = gm_u8(R(3) + 557);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = R(3) + 8;
    hle_fn_80006EA0(GM_PASS);
}
/* 0x80017460: dWarningErrorInfo_c::finalizeState_DispWait */
static void err_finalizeState_DispWait(GM_CTX) {

}
/* 0x80017470: dWarningErrorInfo_c::executeState_DispWait */
static void err_executeState_DispWait(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 557, R(0));
    R(5) = gm_u32(R(3) + 476);
    R(4) = ERR_ST_OPEN_ANIME_END_WAIT;
    R(0) = gm_u8(R(5) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(5) + 187, R(0));
    R(12) = gm_u32(R(3) + 416); R(3) += 416;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800174B0: dWarningErrorInfo_c::initializeState_DispWait */
static void err_initializeState_DispWait(GM_CTX) {

}
/* 0x800174C0: dWarningErrorInfo_c::finalizeState_OpenAnimeEndWait */
static void err_finalizeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x800174C0u);
    const gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    BL(0x800174E4u, hle_getMesRes__10dMessage_cFv);
    NV_R(29, R(3));
    R(4) = sp + 8;
    R(3) = 1;
    R(5) = 16;
    R(6) = 1;
    R(7) = 0;
    BL(0x80017500u, hle_fn_800CDDB0);
    R(0) = gm_u32(R(28) + 544);
    R(3) = gm_u32(R(28) + 480);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    NV_R(30, ERR_TBL_A);
    NV_R(31, ERR_TBL_B);
    R(5) = gm_u32(R(30) + R(0));
    R(6) = gm_u32(R(31) + R(0));
    R(4) = R(29);
    R(8) = sp + 8;
    R(7) = 1;
    CRCLR6();
    BL(0x80017538u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(0) = gm_u32(R(28) + 544);
    R(4) = R(29);
    R(3) = gm_u32(R(28) + 484);
    R(8) = sp + 8;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(7) = 1;
    R(5) = gm_u32(R(30) + R(0));
    R(6) = gm_u32(R(31) + R(0));
    CRCLR6();
    BL(0x80017560u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = R(28) + 8;
    BL(0x80017568u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(28) + 8;
    R(4) = 16;
    R(5) = 0;
    BL(0x80017578u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(28) + 8;
    R(4) = 0;
    R(5) = 0;
    BL(0x80017588u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(4) = gm_u32(R(28) + 520);
    R(0) = 0;
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, R(3));
    gm_set_u8(R(28) + 558, R(0));
}
/* 0x800175C0: dWarningErrorInfo_c::executeState_OpenAnimeEndWait */
static void err_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x800175C0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x800175E0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 416);
        R(3) = R(31) + 416;
        R(12) = gm_u32(R(12) + 24);
        R(4) = ERR_ST_BUTTON_ON_STAGE_ANIME_END_WAIT;
        ctx->ctr = R(12);
        BCTRL(0x80017604u);
    }
}
/* 0x80017620: dWarningErrorInfo_c::initializeState_OpenAnimeEndWait */
static void err_initializeState_OpenAnimeEndWait(GM_CTX) {

}
/* 0x80017630: dWarningErrorInfo_c::finalizeState_ButtonOnStageAnimeEndWait */
static void err_finalizeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x80017630u);
    NV_R(30, R(3));
    BL(0x80017654u, hle_getMesRes__10dMessage_cFv);
    R(5) = gm_u32(R(30) + 544);
    R(6) = gm_u32(R(30) + 516);
    R(4) = ERR_BTN_TBL;
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    NV_R(31, R(3));
    R(3) = R(0) + R(5);
    R(0) = gm_u8(R(6) + 187);
    R(3) = gm_u8(R(4) + R(3));
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) |R(3);
    gm_set_u8(R(6) + 187, R(0));
    R(3) = gm_u32(R(30) + 544);
    R(5) = gm_u32(R(30) + 520);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = R(0) + R(3);
    R(0) = gm_u8(R(5) + 187);
    R(3) = R(4) + R(3);
    R(3) = gm_u8(R(3) + 1);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) |R(3);
    gm_set_u8(R(5) + 187, R(0));
    R(3) = gm_u32(R(30) + 544);
    R(5) = gm_u32(R(30) + 524);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = R(0) + R(3);
    R(0) = gm_u8(R(5) + 187);
    R(3) = R(4) + R(3);
    R(3) = gm_u8(R(3) + 2);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) |R(3);
    gm_set_u8(R(5) + 187, R(0));
    R(3) = gm_u32(R(30) + 544);
    R(5) = gm_u32(R(30) + 528);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = R(0) + R(3);
    R(0) = gm_u8(R(5) + 187);
    R(3) = R(4) + R(3);
    R(3) = gm_u8(R(3) + 3);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) |R(3);
    gm_set_u8(R(5) + 187, R(0));
    R(3) = gm_u32(R(30) + 544);
    R(5) = gm_u32(R(30) + 532);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = R(0) + R(3);
    R(0) = gm_u8(R(5) + 187);
    R(3) = R(4) + R(3);
    R(3) = gm_u8(R(3) + 4);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) |R(3);
    gm_set_u8(R(5) + 187, R(0));
    R(3) = gm_u32(R(30) + 544);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(0) = R(0) + R(3);
    R(0) = gm_u8(R(4) + R(0));
    if (CMPS(R(0), 0) == 0) {
        R(0) = (uint32_t)((int32_t)R(3) * 12);
        NV_R(29, ERR_BTN_TBL_B);
        R(6) = gm_u32(R(29) + R(0));
        if (CMPS(R(6), 0) != 0) {
            NV_R(28, 0x10000u);
            R(3) = gm_u32(R(30) + 492);
            R(4) = R(31);
            R(7) = 0;
            R(5) = R(28) + 24464;
            CRCLR6();
            BL(0x8001779Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
            R(0) = gm_u32(R(30) + 544);
            R(4) = R(31);
            R(3) = gm_u32(R(30) + 496);
            R(5) = R(28) + 24464;
            R(0) = (uint32_t)((int32_t)R(0) * 12);
            R(7) = 0;
            R(6) = gm_u32(R(29) + R(0));
            CRCLR6();
            BL(0x800177C0u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
            R(0) = gm_u32(R(30) + 544);
            R(4) = R(31);
            R(3) = gm_u32(R(30) + 500);
            R(5) = R(28) + 24464;
            R(0) = (uint32_t)((int32_t)R(0) * 12);
            R(7) = 0;
            R(6) = R(29) + R(0);
            R(6) = gm_u32(R(6) + 4);
            CRCLR6();
            BL(0x800177E8u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
            R(0) = gm_u32(R(30) + 544);
            R(4) = R(31);
            R(3) = gm_u32(R(30) + 504);
            R(5) = R(28) + 24464;
            R(0) = (uint32_t)((int32_t)R(0) * 12);
            R(7) = 0;
            R(6) = R(29) + R(0);
            R(6) = gm_u32(R(6) + 4);
            CRCLR6();
            BL(0x80017810u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        }
        R(0) = gm_u32(R(30) + 544);
        NV_R(28, ERR_BTN_TBL_B);
        R(0) = (uint32_t)((int32_t)R(0) * 12);
        R(3) = R(28) + R(0);
        R(6) = gm_u32(R(3) + 8);
        if (CMPS(R(6), 0) == 0) {
            R(0) = 0;
            gm_set_u8(R(30) + 559, R(0));
        } else {
            NV_R(29, 0x10000u);
            R(3) = gm_u32(R(30) + 508);
            R(4) = R(31);
            R(7) = 0;
            R(5) = R(29) + 24464;
            CRCLR6();
            BL(0x8001784Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
            R(0) = gm_u32(R(30) + 544);
            R(4) = R(31);
            R(3) = gm_u32(R(30) + 512);
            R(5) = R(29) + 24464;
            R(0) = (uint32_t)((int32_t)R(0) * 12);
            R(7) = 0;
            R(6) = R(28) + R(0);
            R(6) = gm_u32(R(6) + 8);
            CRCLR6();
            BL(0x80017874u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
            R(0) = 1;
            gm_set_u8(R(30) + 559, R(0));
        }
    } else {
        R(6) = gm_u32(R(30) + 536);
        R(4) = R(31);
        R(3) = gm_u32(R(30) + 488);
        R(5) = 201;
        R(6) = R(6) + 1;
        R(7) = 0;
        CRCLR6();
        BL(0x8001775Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(0) = 0;
        gm_set_u8(R(30) + 559, R(0));
    }
    R(3) = gm_u32(R(30) + 516);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 8;
        R(4) = 16;
        R(5) = 0;
        BL(0x800178A8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        return;
    }
    R(3) = gm_u32(R(30) + 520);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30) + 8;
        R(4) = 3;
        R(5) = 0;
        BL(0x800178F0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(3) = R(30) + 8;
        R(4) = 1;
        R(5) = 0;
        BL(0x800178CCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(30) + 8;
        R(4) = 2;
        R(5) = 0;
        BL(0x800178DCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
}
/* 0x80017910: dWarningErrorInfo_c::executeState_ButtonOnStageAnimeEndWait */
static void err_executeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x80017910u);
    R(4) = -1;
    NV_R(31, ERR_ST_AREA);
    NV_R(30, R(3));
    R(3) = R(3) + 8;
    BL(0x8001793Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = gm_u32(R(30) + 520);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 416);
        R(3) = R(30) + 416;
        R(4) = R(31) + 208;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BCTRL(0x80017978u);
        return;
    }
    R(0) = gm_u8(R(30) + 559);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(30) + 416);
        R(3) = R(30) + 416;
        R(4) = R(31) + 208;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BCTRL(0x80017978u);
        return;
    }
    R(3) = gm_u32(R(30) + 516);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 416);
        R(3) = R(30) + 416;
        R(4) = R(31) + 656;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BCTRL(0x800179C0u);
    } else {
        R(12) = gm_u32(R(30) + 416);
        R(3) = R(30) + 416;
        R(4) = R(31) + 400;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BCTRL(0x800179A4u);
    }
}
/* 0x800179E0: dWarningErrorInfo_c::initializeState_ButtonOnStageAnimeEndWait */
static void err_initializeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 559);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 548, R(0));
    } else {
        R(0) = 2;
        gm_set_u32(R(3) + 548, R(0));
    }
    R(0) = -1;
    gm_set_u32(R(3) + 552, R(0));
}
/* 0x80017A10: dWarningErrorInfo_c::finalizeState_ButtonChange */
static void err_finalizeState_ButtonChange(GM_CTX) {
    I2_FN(0x80017A10u);
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x80017A2Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(0) = gm_u8(R(31) + 559);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 8;
        R(4) = 6;
        R(5) = 0;
        BL(0x80017A48u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        return;
    }
    R(4) = gm_u32(R(31) + 552);
    if (CMPS(R(4), 0) >= 0) {
        R(3) = R(31) + 8;
        R(4) = R(4) + 13;
        R(5) = 0;
        BL(0x80017A68u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(4) = gm_u32(R(31) + 548);
    R(3) = R(31) + 8;
    R(5) = 0;
    R(4) = R(4) + 4;
    BL(0x80017A7Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}
/* 0x80017A90: dWarningErrorInfo_c::executeState_ButtonChange */
static void err_executeState_ButtonChange(GM_CTX) {
    I2_FN(0x80017A90u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 559);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(3) + 548);
        R(3) = R(3) + 8;
        R(4) = R(4) + 4;
        BL(0x80017AD8u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + 416);
            R(3) = R(31) + 416;
            R(12) = gm_u32(R(12) + 24);
            R(4) = ERR_ST_BUTTON_SELECT;
            ctx->ctr = R(12);
            BCTRL(0x80017AFCu);
        }
    } else {
        R(4) = -1;
        R(3) = R(3) + 8;
        BL(0x80017ABCu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + 416);
            R(3) = R(31) + 416;
            R(12) = gm_u32(R(12) + 24);
            R(4) = ERR_ST_BUTTON_SELECT;
            ctx->ctr = R(12);
            BCTRL(0x80017AFCu);
        }
    }
}
/* 0x80017B10: dWarningErrorInfo_c::initializeState_ButtonChange */
static void err_initializeState_ButtonChange(GM_CTX) {

}
/* 0x80017B20: dWarningErrorInfo_c::finalizeState_ButtonSelect */
static void err_finalizeState_ButtonSelect(GM_CTX) {
    I2_FN(0x80017B20u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 559);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 548);
        R(4) = 0;
        R(5) = 1;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 524);
        BL(0x80017B80u, SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib_800B44D0);
        R(4) = gm_u32(R(31) + 548);
        R(3) = R(31) + 8;
        R(5) = 0;
        R(4) = R(4) + 7;
        BL(0x80017B94u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(3) = gm_u32(R(3) + 532);
        R(4) = 0;
        R(5) = 1;
        BL(0x80017B50u, SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib_800B44D0);
        R(3) = R(31) + 8;
        R(4) = 9;
        R(5) = 0;
        BL(0x80017B60u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
}
/* 0x80017BB0: dWarningErrorInfo_c::executeState_ButtonSelect */
static void err_executeState_ButtonSelect(GM_CTX) {
    I2_FN(0x80017BB0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 559);
    R(6) = gm_u32(R(3) + 548);
    R(5) = gm_u32(GAME_KEY_P);
    R(8) = R(6);
    if (CMPS(R(0), 0) == 0) {
        R(7) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
        R(4) = R(5) + R(0);
        R(4) = gm_u32(R(4) + 4);
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) & 0x8u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) R(8) = 1;
        R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
        R(4) = R(5) + R(0);
        R(4) = gm_u32(R(4) + 4);
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) R(8) = 0;
        if (CMPS(R(8), R(6)) != 0) {
            gm_set_u32(R(3) + 552, R(6));
            R(4) = 120;
            R(5) = 1;
            gm_set_u32(R(3) + 548, R(8));
            R(3) = gm_u32(SND_AUDIO_MGR_P);
            BL(0x80017C38u, hle_startSystemSe__11SndAudioMgrFUiUl);
            R(12) = gm_u32(R(31) + 416);
            R(3) = R(31) + 416;
            R(12) = gm_u32(R(12) + 24);
            R(4) = ERR_ST_BUTTON_CHANGE;
            ctx->ctr = R(12);
            BCTRL(0x80017C54u);
            return;
        }
    }
    R(3) = gm_u32(PAD_CURRENT_CORE);
    R(4) = 2304;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    BCTRL(0x80017C70u);
    if (CMPS(R(3), 0) == 0) return;
    R(0) = gm_u32(R(31) + 548);
    gm_set_u32(R(31) + 552, R(0));
    R(3) = R(31) + 416;
    R(4) = ERR_ST_BUTTON_HIT_ANIME_END_WAIT;
    R(12) = gm_u32(R(31) + 416);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTRL(0x80017C9Cu);
    R(0) = gm_u16(WARN_GATE);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(31) + 544);
    if (CMPS(R(0), 3) == 0) {
        BL(0x80017CB8u, GetInstance__Q26dReset8Manage_cFv_80107F10);
        R(4) = 1;
        BL(0x80017CC0u, ActiveSaveWindow__Q26dReset8Manage_cFb_80108160);
    }
}
/* 0x80017CE0: (by use: whether the buttons in r4 are among the ones at + 28) */
static void err_isTrig(GM_CTX) {
    R(0) = gm_u32(R(3) + 28);
    R(3) = R(4) &R(0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}
/* 0x80017D00: dWarningErrorInfo_c::initializeState_ButtonSelect */
static void err_initializeState_ButtonSelect(GM_CTX) {
    I2_FN(0x80017D00u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = gm_u32(SELECT_CURSOR_P);
    BL(0x80017D20u, hle_HideSelectCursor);
    R(0) = gm_u8(R(31) + 559);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(31) + 552);
        R(3) = R(31) + 8;
        R(4) = R(4) + 7;
        BL(0x80017D4Cu, hle_fn_800C9490);
    } else {
        R(3) = R(31) + 8;
        R(4) = 9;
        BL(0x80017D38u, hle_fn_800C9490);
    }
}
/* 0x80017D60: dWarningErrorInfo_c::finalizeState_ButtonHitAnimeEndWait */
static void err_finalizeState_ButtonHitAnimeEndWait(GM_CTX) {
    I2_FN(0x80017D60u);
    R(4) = 121;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    BL(0x80017D84u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(0) = gm_u8(R(31) + 559);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(31) + 548);
        R(3) = R(31) + 8;
        R(5) = 0;
        R(4) = R(4) + 10;
        BL(0x80017DB8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(3) = R(31) + 8;
        R(4) = 12;
        R(5) = 0;
        BL(0x80017DA0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = gm_u32(R(31) + 548);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 30;
        gm_set_u32(R(31) + 540, R(0));
    }
}
/* 0x80017DE0: dWarningErrorInfo_c::executeState_ButtonHitAnimeEndWait */
static void err_executeState_ButtonHitAnimeEndWait(GM_CTX) {
    I2_FN(0x80017DE0u);
    R(4) = -1;
    NV_R(31, ERR_ST_AREA);
    NV_R(30, R(3));
    R(3) = R(3) + 8;
    BL(0x80017E0Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(0) = gm_u32(R(30) + 548);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(30) + 544);
        if (CMPS(R(0), 3) != 0) {
            BL(0x80017E80u, GetInstance__Q26dReset8Manage_cFv_80107F10);
            BL(0x80017E84u, fn_801083C0);
            R(12) = gm_u32(R(30) + 416);
            R(3) = R(30) + 416;
            R(4) = R(31) + 656;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            BCTRL(0x80017E9Cu);
        } else {
            R(12) = gm_u32(R(30) + 416);
            R(3) = R(30) + 416;
            R(4) = R(31) + 592;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            BCTRL(0x80017E78u);
        }
    } else {
        R(3) = gm_u32(R(30) + 540);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(30) + 416);
            R(3) = R(30) + 416;
            R(4) = R(31) + 528;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            BCTRL(0x80017E50u);
        } else {
            R(0) = R(3) - 1;
            gm_set_u32(R(30) + 540, R(0));
        }
    }
}
/* 0x80017EC0: dWarningErrorInfo_c::initializeState_ButtonHitAnimeEndWait */
static void err_initializeState_ButtonHitAnimeEndWait(GM_CTX) {

}
/* 0x80017ED0: dWarningErrorInfo_c::finalizeState_DispEndWait */
static void err_finalizeState_DispEndWait(GM_CTX) {
    R(4) = 17;
    R(3) = R(3) + 8;
    hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(GM_PASS);
}
/* 0x80017EE0: dWarningErrorInfo_c::executeState_DispEndWait */
static void err_executeState_DispEndWait(GM_CTX) {
    I2_FN(0x80017EE0u);
    R(4) = 2304;
    R(5) = PAD_CORE;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 536);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = gm_u32(R(5) + R(0));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    BCTRL(0x80017F1Cu);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 416);
        R(3) = R(31) + 416;
        R(12) = gm_u32(R(12) + 24);
        R(4) = ERR_ST_HIT_ANIME_END_WAIT;
        ctx->ctr = R(12);
        BCTRL(0x80017F40u);
    }
}
/* 0x80017F60: dWarningErrorInfo_c::initializeState_DispEndWait */
static void err_initializeState_DispEndWait(GM_CTX) {

}
/* 0x80017F70: dWarningErrorInfo_c::finalizeState_HitAnimeEndWait */
static void err_finalizeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x80017F70u);
    R(4) = 129;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    BL(0x80017F94u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = R(31) + 8;
    R(4) = 17;
    BL(0x80017FA0u, hle_fn_800C9490);
    R(3) = R(31) + 8;
    R(4) = 18;
    R(5) = 0;
    BL(0x80017FB0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 30;
    gm_set_u32(R(31) + 540, R(0));
}
/* 0x80017FD0: dWarningErrorInfo_c::executeState_HitAnimeEndWait */
static void err_executeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x80017FD0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x80017FF0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = gm_u32(R(31) + 540);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 416);
        R(3) = R(31) + 416;
        R(12) = gm_u32(R(12) + 24);
        R(4) = ERR_ST_EXIT_ANIME_END_WAIT;
        ctx->ctr = R(12);
        BCTRL(0x8001802Cu);
    } else {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 540, R(0));
    }
}
/* 0x80018040: dWarningErrorInfo_c::initializeState_HitAnimeEndWait */
static void err_initializeState_HitAnimeEndWait(GM_CTX) {

}
/* 0x80018050: dWarningErrorInfo_c::finalizeState_ExitAnimeEndWait */
static void err_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(4) = 19;
    R(5) = 0;
    R(3) = R(3) + 8;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(GM_PASS);
}
/* 0x80018060: dWarningErrorInfo_c::executeState_ExitAnimeEndWait */
static void err_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80018060u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 8;
    BL(0x80018080u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 557, R(0));
        R(5) = gm_u32(R(31) + 476);
        R(3) = R(31) + 416;
        R(0) = gm_u8(R(5) + 187);
        R(4) = ERR_ST_DISP_WAIT;
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(5) + 187, R(0));
        R(12) = gm_u32(R(31) + 416);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BCTRL(0x800180BCu);
    }
}
/* 0x800180D0: dWarningErrorInfo_c::initializeState_ExitAnimeEndWait */
static void err_initializeState_ExitAnimeEndWait(GM_CTX) {

}
/* 0x800180E0: dWarningErrorInfo_c::finalizeState_FileDeleteWait */
static void err_finalizeState_FileDeleteWait(GM_CTX) {
    R(3) = gm_u32(NAND_THREAD_P);
    hle_fn_800CF8F0(GM_PASS);
}
/* 0x800180F0: dWarningErrorInfo_c::executeState_FileDeleteWait */
static void err_executeState_FileDeleteWait(GM_CTX) {
    R(4) = gm_u32(NAND_THREAD_P);
    R(0) = gm_u32(R(4) + 116);
    if (CMPS(R(0), 0) != 0) return;
    R(12) = gm_u32(R(3) + 416); R(3) += 416;
    R(4) = ERR_ST_EXIT_ANIME_END_WAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80018120: dWarningErrorInfo_c::initializeState_FileDeleteWait */
static void err_initializeState_FileDeleteWait(GM_CTX) {

}
/* 0x80018130: dWarningErrorInfo_c::finalizeState_InfinityDisp */
static void err_finalizeState_InfinityDisp(GM_CTX) {

}
/* 0x80018140: dWarningErrorInfo_c::executeState_InfinityDisp */
static void err_executeState_InfinityDisp(GM_CTX) {

}
/* 0x80018150: dWarningErrorInfo_c::initializeState_InfinityDisp */
static void err_initializeState_InfinityDisp(GM_CTX) {

}
/* 0x80018160: (the state wrapper's virtual + 12: forwards to its state manager at + 24) */
static void err_sw_v12(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80018170: (the state wrapper's virtual + 20: forwards to its state manager at + 24) */
static void err_sw_v20(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80018180: (the state executor factory's build: the executor (+ 4) for a state ID whose virtual + 12 says it is valid) */
static void err_sf_build(GM_CTX) {
    I2_FN(0x80018180u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTRL(0x800181B0u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    }
}
/* 0x800181E0: (the state executor factory's dispose: clears the caller's pointer) */
static void err_sf_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}
/* 0x800181F0: (the state method executor's call: the state ID (+ 8)'s virtual + 40 on the owner (+ 4)) */
static void err_sx_v40(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80018210: (the state method executor's call: the state ID (+ 8)'s virtual + 44 on the owner (+ 4)) */
static void err_sx_v44(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80018230: (the state method executor's call: the state ID (+ 8)'s virtual + 48 on the owner (+ 4)) */
static void err_sx_v48(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80018250: (the state wrapper's virtual + 28: forwards to its state manager at + 24) */
static void err_sw_v28(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80018260: (the state wrapper's virtual + 32: forwards to its state manager at + 24) */
static void err_sw_v32(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80018270: (the state wrapper's virtual + 36: forwards to its state manager at + 24) */
static void err_sw_v36(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80018280: (the state wrapper's virtual + 40: forwards to its state manager at + 24) */
static void err_sw_v40(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80018290: (the state wrapper's virtual + 44: forwards to its state manager at + 24) */
static void err_sw_v44(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80018330: (the unit's static init: the state IDs) */
static void err_sinit(GM_CTX) {
    I2_FN(0x80018330u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 432;
    R(0) = gm_u8(ERR_S_WAIT_DONE);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    NV_R(28, ERR_ST_AREA);
    NV_R(29, ERR_DATA);
    if (CR_BIT(ctx, 2)) {
        R(3) = 30;
        R(0) = 1;
        gm_set_u16(ERR_S_WAIT, R(3));
        gm_set_u8(ERR_S_WAIT_DONE, R(0));
    }
    R(3) = R(29) + 1120;
    R(6) = R(29) + 1132;
    R(5) = R(29) + 1144;
    NV_R(27, gm_u32(R(29) + 1120));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1516;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 16;
    R(10) = gm_u32(R(29) + 1132);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1144);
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
    BL(0x800183D0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 392));
    NV_R(30, ERR_VT_STATEID);
    R(12) = gm_u32(sp + 396);
    NV_R(31, 0x80020000u);
    R(11) = gm_u32(sp + 400);
    R(4) = R(31) - 29776;
    R(10) = gm_u32(sp + 380);
    R(5) = R(28);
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
    BL(0x80018438u, __register_global_object_802DC780);
    R(3) = R(29) + 1156;
    R(6) = R(29) + 1168;
    R(5) = R(29) + 1180;
    NV_R(27, gm_u32(R(29) + 1156));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1556;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1168);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1180);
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
    BL(0x80018498u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) - 29776;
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
    BL(0x800184F4u, __register_global_object_802DC780);
    R(3) = R(29) + 1192;
    R(6) = R(29) + 1204;
    R(5) = R(29) + 1216;
    NV_R(27, gm_u32(R(29) + 1192));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1604;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1204);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1216);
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
    BL(0x80018554u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 29776;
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
    BL(0x800185B0u, __register_global_object_802DC780);
    R(3) = R(29) + 1228;
    R(6) = R(29) + 1240;
    R(5) = R(29) + 1252;
    NV_R(27, gm_u32(R(29) + 1228));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1660;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1240);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1252);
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
    BL(0x80018610u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 29776;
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
    BL(0x8001866Cu, __register_global_object_802DC780);
    R(3) = R(29) + 1264;
    R(6) = R(29) + 1276;
    R(5) = R(29) + 1288;
    NV_R(27, gm_u32(R(29) + 1264));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1704;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1276);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1288);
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
    BL(0x800186CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 29776;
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
    BL(0x80018728u, __register_global_object_802DC780);
    R(3) = R(29) + 1300;
    R(6) = R(29) + 1312;
    R(5) = R(29) + 1324;
    NV_R(27, gm_u32(R(29) + 1300));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1748;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1312);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1324);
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
    BL(0x80018788u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 29776;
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
    BL(0x800187E4u, __register_global_object_802DC780);
    R(3) = R(29) + 1336;
    R(6) = R(29) + 1348;
    R(5) = R(29) + 1360;
    NV_R(27, gm_u32(R(29) + 1336));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1800;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1348);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1360);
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
    BL(0x80018844u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 29776;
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
    BL(0x800188A0u, __register_global_object_802DC780);
    R(3) = R(29) + 1372;
    R(6) = R(29) + 1384;
    R(5) = R(29) + 1396;
    NV_R(27, gm_u32(R(29) + 1372));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1844;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 1384);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1396);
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
    BL(0x80018900u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 29776;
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
    BL(0x8001895Cu, __register_global_object_802DC780);
    R(3) = R(29) + 1408;
    R(6) = R(29) + 1420;
    R(5) = R(29) + 1432;
    NV_R(27, gm_u32(R(29) + 1408));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1892;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(29) + 1420);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1432);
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
    BL(0x800189BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 29776;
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
    BL(0x80018A18u, __register_global_object_802DC780);
    R(3) = R(29) + 1444;
    R(6) = R(29) + 1456;
    R(5) = R(29) + 1468;
    NV_R(27, gm_u32(R(29) + 1444));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1940;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 592;
    R(10) = gm_u32(R(29) + 1456);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1468);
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
    BL(0x80018A78u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 592;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 29776;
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
    BL(0x80018AD4u, __register_global_object_802DC780);
    R(3) = R(29) + 1480;
    R(6) = R(29) + 1492;
    R(5) = R(29) + 1504;
    NV_R(27, gm_u32(R(29) + 1480));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1984;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 656;
    R(10) = gm_u32(R(29) + 1492);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1504);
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
    BL(0x80018B34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 656;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 29776;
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
    BL(0x80018B90u, __register_global_object_802DC780);
    R(11) = sp + 432;
}

/* ================================================================== dWarningNunchuk_c (0x80018BB0-0x800198A0) */
/* 0x80018CA0: (the constructor) */
static void nun_ctor(GM_CTX) {
    I2_FN(0x80018CA0u);
    R(4) = NUN_VT;
    NV_R(30, R(3));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 4;
    BL(0x80018CCCu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = NUN_VT_STATEMGR_BASE;
    R(9) = VT_STATEIDCHK;
    R(8) = NUN_VT_STATEEXEC;
    R(7) = NUN_VT_STATEMETHOD;
    NV_R(31, 0);
    gm_set_u32(R(30) + 412, R(3));
    R(5) = R(30) + 420;
    R(4) = R(30) + 416;
    R(3) = R(30) + 436;
    gm_set_u32(R(30) + 416, R(9));
    R(6) = NUN_ST_START_WAIT;
    gm_set_u32(R(30) + 420, R(8));
    gm_set_u32(R(30) + 424, R(7));
    gm_set_u32(R(30) + 428, R(30));
    gm_set_u32(R(30) + 432, R(31));
    BL(0x80018D20u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 484, R(31));
    R(3) = NUN_VT_STATEMGR;
    gm_set_u32(R(30) + 412, R(3));
    R(3) = R(30);
    gm_set_u32(R(30) + 488, R(31));
}
/* 0x80018D50: (by use: the state wrapper's method part's deleting destructor, its vtable's slot 2) */
static void nun_stateMethod_dtor(GM_CTX) {
    I2_FN(0x80018D50u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) BL(0x80018D78u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x80018D90: (by use: the state executor part's deleting destructor) */
static void nun_stateExec_dtor(GM_CTX) {
    I2_FN(0x80018D90u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) BL(0x80018DB8u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x80018DD0: (by use: the state manager base's deleting destructor) */
static void nun_stateMgrBase_dtor(GM_CTX) {
    I2_FN(0x80018DD0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80018E04u, hle___dt__15dStateMgrBase_cFv);
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80018E14u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x80018E30: (by use: the state manager's deleting destructor - the wrapper's, + 416 / + 2828) */
static void nun_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80018E30u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80018E68u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80018E78u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x80018EA0: (the deleting destructor) */
static void nun_dtor(GM_CTX) {
    I2_FN(0x80018EA0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x19Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80018EE0u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    R(3) = R(30) + 4;
    R(4) = -1;
    BL(0x80018EECu, hle___dt__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80018EFCu, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x80018F20: (builds the layout once) */
static void nun_createLayout(GM_CTX) {
    I2_FN(0x80018F20u);
    NV_R(31, NUN_DATA);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 484);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(4) = R(31) + 284;
    R(5) = 0;
    R(3) = R(3) + 4;
    BL(0x80018F64u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 12);
        R(3) = R(30) + 4;
        R(4) = R(31) + 344;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BCTRL(0x80018F90u);
        R(3) = R(30) + 4;
        R(4) = R(31) + 144;
        R(5) = 3;
        BL(0x80018FA0u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + 4;
        R(4) = R(31) + 168;
        R(6) = 3;
        R(5) = NUN_GROUP_IDS;
        BL(0x80018FB8u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + 4;
        BL(0x80018FC0u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 472, R(3));
        R(3) = R(30) + 4;
        R(4) = R(31) + 380;
        BL(0x80018FD0u, hle_fn_800C8A90);
        gm_set_u32(R(30) + 476, R(3));
        R(3) = R(30) + 4;
        R(4) = R(31) + 248;
        R(5) = NUN_TEXT_IDS;
        R(6) = 104;
        R(7) = 5;
        BL(0x80018FF0u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(30) + 4;
        R(5) = R(30) + 480;
        R(4) = S_W_EXTENSIONCN;
        R(6) = 1;
        BL(0x80019004u, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
        R(3) = R(30) + 4;
        R(4) = 0;
        R(5) = 0;
        BL(0x80019014u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(30) + 4;
        BL(0x8001901Cu, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(30) + 12);
        R(3) = R(30) + 4;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x80019030u);
        R(3) = R(30) + 4;
        BL(0x80019038u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
        R(0) = 151;
        gm_set_u8(R(30) + 16, R(0));
        R(6) = gm_u32(R(30) + 472);
        R(4) = 0;
        R(0) = 1;
        R(3) = 1;
        R(5) = gm_u8(R(6) + 187);
        R(5) = R(5) & 0xFEu;
        gm_set_u8(R(6) + 187, R(5));
        gm_set_u8(R(30) + 485, R(4));
        gm_set_u8(R(30) + 487, R(4));
        gm_set_u8(R(30) + 484, R(0));
    } else {
        R(3) = 0;
    }
}
/* 0x80019080: (the state machine's step, then the animations and the layout) */
static void nun_execute(GM_CTX) {
    I2_FN(0x80019080u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 485);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 412); R(3) += 412;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x800190B0u);
        R(3) = R(31) + 4;
        BL(0x800190B8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 12);
        R(3) = R(31) + 4;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x800190CCu);
    }
}
/* 0x800190E0: (the state wrapper's virtual + 16: forwards to its state manager at + 24) */
static void nun_sw_v16(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800190F0: (draws the layout while it is shown) */
static void nun_draw(GM_CTX) {
    R(0) = gm_u8(R(3) + 485);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = R(3) + 4;
    hle_fn_80006EA0(GM_PASS);
}
/* 0x80019110: (frees the layout) */
static void nun_doDelete(GM_CTX) {
    R(3) = R(3) + 4;
    hle_free__Q23m2d13EmbedLayout_cFv(GM_PASS);
}
/* 0x80019120: dWarningNunchuk_c::finalizeState_StartWait */
static void nun_finalizeState_StartWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 472);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, R(0));
}
/* 0x80019140: dWarningNunchuk_c::executeState_StartWait */
static void nun_executeState_StartWait(GM_CTX) {
    I2_FN(0x80019140u);
    NV_R(31, R(3));
    BL(0x80019158u, hle_getMesRes__10dMessage_cFv);
    R(6) = gm_u32(R(31) + 488);
    R(4) = R(3);
    R(3) = gm_u32(R(31) + 476);
    R(5) = 104;
    R(6) = R(6) + 4;
    R(7) = 0;
    CRCLR6();
    BL(0x80019178u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(12) = gm_u32(R(31) + 412);
    R(3) = R(31) + 412;
    R(12) = gm_u32(R(12) + 24);
    R(4) = NUN_ST_OPEN_ANIME_END_WAIT;
    ctx->ctr = R(12);
    BCTRL(0x80019194u);
}
/* 0x800191B0: (the state wrapper's virtual + 24: forwards to its state manager at + 24) */
static void nun_sw_v24(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800191C0: dWarningNunchuk_c::initializeState_StartWait */
static void nun_initializeState_StartWait(GM_CTX) {

}
/* 0x800191D0: dWarningNunchuk_c::finalizeState_OpenAnimeEndWait */
static void nun_finalizeState_OpenAnimeEndWait(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 486, R(0));
    R(6) = gm_u32(R(3) + 472);
    R(4) = 0;
    R(5) = 0;
    R(3) = R(3) + 4;
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(6) + 187, R(0));
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(GM_PASS);
}
/* 0x80019200: dWarningNunchuk_c::executeState_OpenAnimeEndWait */
static void nun_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x80019200u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    BL(0x80019220u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 412);
        R(3) = R(31) + 412;
        R(12) = gm_u32(R(12) + 24);
        R(4) = NUN_ST_EXIT_WAIT;
        ctx->ctr = R(12);
        BCTRL(0x80019244u);
    }
}
/* 0x80019260: dWarningNunchuk_c::initializeState_OpenAnimeEndWait */
static void nun_initializeState_OpenAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 486, R(0));
}
/* 0x80019270: dWarningNunchuk_c::finalizeState_ExitWait */
static void nun_finalizeState_ExitWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 487, R(0));
    R(4) = 1;
    R(5) = 0;
    R(3) = R(3) + 4;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(GM_PASS);
}
/* 0x80019290: dWarningNunchuk_c::executeState_ExitWait */
static void nun_executeState_ExitWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 487);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0;
    gm_set_u8(R(3) + 487, R(0));
    R(12) = gm_u32(R(3) + 412); R(3) += 412;
    R(4) = NUN_ST_EXIT_ANIME_END_WAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800192C0: dWarningNunchuk_c::initializeState_ExitWait */
static void nun_initializeState_ExitWait(GM_CTX) {
    R(4) = 1;
    R(3) = R(3) + 4;
    hle_fn_800C9490(GM_PASS);
}
/* 0x800192D0: dWarningNunchuk_c::finalizeState_ExitAnimeEndWait */
static void nun_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 486, R(0));
    R(4) = 2;
    R(5) = 0;
    R(3) = R(3) + 4;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(GM_PASS);
}
/* 0x800192F0: dWarningNunchuk_c::executeState_ExitAnimeEndWait */
static void nun_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x800192F0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    BL(0x80019310u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 412);
        R(3) = R(31) + 412;
        R(12) = gm_u32(R(12) + 24);
        R(4) = NUN_ST_START_WAIT;
        ctx->ctr = R(12);
        BCTRL(0x80019334u);
    }
}
/* 0x80019350: dWarningNunchuk_c::initializeState_ExitAnimeEndWait */
static void nun_initializeState_ExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 485, R(0));
    gm_set_u8(R(3) + 486, R(0));
}
/* 0x80019360: (by use: the player the window is for; opens it) */
static void nun_setPlayer(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 488, R(4));
    gm_set_u8(R(3) + 485, R(0));
    gm_set_u8(R(3) + 486, R(0));
}
/* 0x80019380 */
static void nun_19380(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 486, R(0));
    gm_set_u8(R(3) + 487, R(0));
}
/* 0x80019390: (the state executor factory's build: the executor (+ 4) for a state ID whose virtual + 12 says it is valid) */
static void nun_sf_build(GM_CTX) {
    I2_FN(0x80019390u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTRL(0x800193C0u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    }
}
/* 0x800193F0: (the state executor factory's dispose: clears the caller's pointer) */
static void nun_sf_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}
/* 0x80019400: (the state method executor's call: the state ID (+ 8)'s virtual + 40 on the owner (+ 4)) */
static void nun_sx_v40(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80019420: (the state method executor's call: the state ID (+ 8)'s virtual + 44 on the owner (+ 4)) */
static void nun_sx_v44(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80019440: (the state method executor's call: the state ID (+ 8)'s virtual + 48 on the owner (+ 4)) */
static void nun_sx_v48(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80019460: (the state wrapper's virtual + 12: forwards to its state manager at + 24) */
static void nun_sw_v12(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80019470: (the state wrapper's virtual + 20: forwards to its state manager at + 24) */
static void nun_sw_v20(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80019480: (the state wrapper's virtual + 28: forwards to its state manager at + 24) */
static void nun_sw_v28(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80019490: (the state wrapper's virtual + 32: forwards to its state manager at + 24) */
static void nun_sw_v32(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800194A0: (the state wrapper's virtual + 36: forwards to its state manager at + 24) */
static void nun_sw_v36(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800194B0: (the state wrapper's virtual + 40: forwards to its state manager at + 24) */
static void nun_sw_v40(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x800194C0: (the state wrapper's virtual + 44: forwards to its state manager at + 24) */
static void nun_sw_v44(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80019560: (the unit's static init: the state IDs) */
static void nun_sinit(GM_CTX) {
    I2_FN(0x80019560u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, NUN_DATA);
    R(3) = R(29) + 680;
    NV_R(27, gm_u32(R(29) + 680));
    R(6) = R(29) + 692;
    R(5) = R(29) + 704;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, NUN_ST_AREA);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 824;
    R(10) = gm_u32(R(29) + 692);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 704);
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
    BL(0x800195E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, NUN_VT_STATEID);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80020000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 26464;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28);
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
    BL(0x8001964Cu, __register_global_object_802DC780);
    R(3) = R(29) + 716;
    R(6) = R(29) + 728;
    R(5) = R(29) + 740;
    NV_R(27, gm_u32(R(29) + 716));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 864;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 728);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 740);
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
    BL(0x800196ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 26464;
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
    BL(0x80019708u, __register_global_object_802DC780);
    R(3) = R(29) + 752;
    R(6) = R(29) + 764;
    R(5) = R(29) + 776;
    NV_R(27, gm_u32(R(29) + 752));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 908;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 764);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 776);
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
    BL(0x80019768u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 26464;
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
    BL(0x800197C4u, __register_global_object_802DC780);
    R(3) = R(29) + 788;
    R(6) = R(29) + 800;
    R(5) = R(29) + 812;
    NV_R(27, gm_u32(R(29) + 788));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 944;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 800);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 812);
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
    BL(0x80019824u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 26464;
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
    BL(0x80019880u, __register_global_object_802DC780);
    R(11) = sp + 176;
}

/* ================================================================== dWarningOther_c (0x800198A0-0x8001A5C0) */
/* 0x80019990: (the constructor) */
static void oth_ctor(GM_CTX) {
    I2_FN(0x80019990u);
    R(4) = OTH_VT;
    NV_R(30, R(3));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 4;
    BL(0x800199BCu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = OTH_VT_STATEMGR_BASE;
    R(9) = VT_STATEIDCHK;
    R(8) = OTH_VT_STATEEXEC;
    R(7) = OTH_VT_STATEMETHOD;
    NV_R(31, 0);
    gm_set_u32(R(30) + 412, R(3));
    R(5) = R(30) + 420;
    R(4) = R(30) + 416;
    R(3) = R(30) + 436;
    gm_set_u32(R(30) + 416, R(9));
    R(6) = OTH_ST_START_WAIT;
    gm_set_u32(R(30) + 420, R(8));
    gm_set_u32(R(30) + 424, R(7));
    gm_set_u32(R(30) + 428, R(30));
    gm_set_u32(R(30) + 432, R(31));
    BL(0x80019A10u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 484, R(31));
    R(3) = OTH_VT_STATEMGR;
    gm_set_u32(R(30) + 412, R(3));
    R(3) = R(30);
    gm_set_u32(R(30) + 488, R(31));
}
/* 0x80019A40: (by use: the state wrapper's method part's deleting destructor, its vtable's slot 2) */
static void oth_stateMethod_dtor(GM_CTX) {
    I2_FN(0x80019A40u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) BL(0x80019A68u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x80019A80: (by use: the state executor part's deleting destructor) */
static void oth_stateExec_dtor(GM_CTX) {
    I2_FN(0x80019A80u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) BL(0x80019AA8u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x80019AC0: (by use: the state manager base's deleting destructor) */
static void oth_stateMgrBase_dtor(GM_CTX) {
    I2_FN(0x80019AC0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80019AF4u, hle___dt__15dStateMgrBase_cFv);
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80019B04u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x80019B20: (by use: the state manager's deleting destructor - the wrapper's, + 416 / + 2828) */
static void oth_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80019B20u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80019B58u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80019B68u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x80019B90: (the deleting destructor) */
static void oth_dtor(GM_CTX) {
    I2_FN(0x80019B90u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x19Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80019BD0u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    R(3) = R(30) + 4;
    R(4) = -1;
    BL(0x80019BDCu, hle___dt__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80019BECu, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x80019C10: (builds the layout once) */
static void oth_createLayout(GM_CTX) {
    I2_FN(0x80019C10u);
    NV_R(31, OTH_DATA);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 484);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(4) = R(31) + 224;
    R(5) = 0;
    R(3) = R(3) + 4;
    BL(0x80019C54u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 12);
        R(3) = R(30) + 4;
        R(4) = R(31) + 280;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BCTRL(0x80019C80u);
        R(3) = R(30) + 4;
        R(4) = R(31) + 140;
        R(5) = 3;
        BL(0x80019C90u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + 4;
        R(4) = R(31) + 164;
        R(6) = 3;
        R(5) = OTH_GROUP_IDS;
        BL(0x80019CA8u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + 4;
        BL(0x80019CB0u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 472, R(3));
        R(3) = R(30) + 4;
        R(4) = R(31) + 316;
        BL(0x80019CC0u, hle_fn_800C8A90);
        gm_set_u32(R(30) + 476, R(3));
        R(3) = R(30) + 4;
        R(4) = S_T_CLASIC_S_00;
        R(5) = KI_3;
        R(6) = 104;
        R(7) = 2;
        BL(0x80019CDCu, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(30) + 4;
        R(5) = R(30) + 480;
        R(4) = S_W_EXTENSIONCLA;
        R(6) = 1;
        BL(0x80019CF0u, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
        R(3) = R(30) + 4;
        R(4) = 0;
        R(5) = 0;
        BL(0x80019D00u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(30) + 4;
        BL(0x80019D08u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(30) + 12);
        R(3) = R(30) + 4;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x80019D1Cu);
        R(3) = R(30) + 4;
        BL(0x80019D24u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
        R(0) = 151;
        gm_set_u8(R(30) + 16, R(0));
        R(6) = gm_u32(R(30) + 472);
        R(4) = 0;
        R(0) = 1;
        R(3) = 1;
        R(5) = gm_u8(R(6) + 187);
        R(5) = R(5) & 0xFEu;
        gm_set_u8(R(6) + 187, R(5));
        gm_set_u8(R(30) + 485, R(4));
        gm_set_u8(R(30) + 487, R(4));
        gm_set_u8(R(30) + 484, R(0));
    } else {
        R(3) = 0;
    }
}
/* 0x80019D70: (the state machine's step, then the animations and the layout) */
static void oth_execute(GM_CTX) {
    I2_FN(0x80019D70u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 485);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 412); R(3) += 412;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x80019DA0u);
        R(3) = R(31) + 4;
        BL(0x80019DA8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 12);
        R(3) = R(31) + 4;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x80019DBCu);
    }
}
/* 0x80019DD0: (the state wrapper's virtual + 16: forwards to its state manager at + 24) */
static void oth_sw_v16(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80019DE0: (draws the layout while it is shown) */
static void oth_draw(GM_CTX) {
    R(0) = gm_u8(R(3) + 485);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = R(3) + 4;
    hle_fn_80006EA0(GM_PASS);
}
/* 0x80019E00: (frees the layout) */
static void oth_doDelete(GM_CTX) {
    R(3) = R(3) + 4;
    hle_free__Q23m2d13EmbedLayout_cFv(GM_PASS);
}
/* 0x80019E10: dWarningOther_c::finalizeState_StartWait */
static void oth_finalizeState_StartWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 472);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, R(0));
}
/* 0x80019E30: dWarningOther_c::executeState_StartWait */
static void oth_executeState_StartWait(GM_CTX) {
    I2_FN(0x80019E30u);
    NV_R(31, R(3));
    BL(0x80019E48u, hle_getMesRes__10dMessage_cFv);
    R(6) = gm_u32(R(31) + 488);
    R(4) = R(3);
    R(3) = gm_u32(R(31) + 476);
    R(5) = 104;
    R(6) = R(6) + 4;
    R(7) = 0;
    CRCLR6();
    BL(0x80019E68u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(12) = gm_u32(R(31) + 412);
    R(3) = R(31) + 412;
    R(12) = gm_u32(R(12) + 24);
    R(4) = OTH_ST_OPEN_ANIME_END_WAIT;
    ctx->ctr = R(12);
    BCTRL(0x80019E84u);
}
/* 0x80019EA0: (the state wrapper's virtual + 24: forwards to its state manager at + 24) */
static void oth_sw_v24(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80019EB0: dWarningOther_c::initializeState_StartWait */
static void oth_initializeState_StartWait(GM_CTX) {

}
/* 0x80019EC0: dWarningOther_c::finalizeState_OpenAnimeEndWait */
static void oth_finalizeState_OpenAnimeEndWait(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 486, R(0));
    R(6) = gm_u32(R(3) + 472);
    R(4) = 0;
    R(5) = 0;
    R(3) = R(3) + 4;
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(6) + 187, R(0));
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(GM_PASS);
}
/* 0x80019EF0: dWarningOther_c::executeState_OpenAnimeEndWait */
static void oth_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x80019EF0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    BL(0x80019F10u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 412);
        R(3) = R(31) + 412;
        R(12) = gm_u32(R(12) + 24);
        R(4) = OTH_ST_EXIT_WAIT;
        ctx->ctr = R(12);
        BCTRL(0x80019F34u);
    }
}
/* 0x80019F50: dWarningOther_c::initializeState_OpenAnimeEndWait */
static void oth_initializeState_OpenAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 486, R(0));
}
/* 0x80019F60: dWarningOther_c::finalizeState_ExitWait */
static void oth_finalizeState_ExitWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 487, R(0));
    R(4) = 1;
    R(5) = 0;
    R(3) = R(3) + 4;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(GM_PASS);
}
/* 0x80019F80: dWarningOther_c::executeState_ExitWait */
static void oth_executeState_ExitWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 487);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0;
    gm_set_u8(R(3) + 487, R(0));
    R(12) = gm_u32(R(3) + 412); R(3) += 412;
    R(4) = OTH_ST_EXIT_ANIME_END_WAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x80019FB0: dWarningOther_c::initializeState_ExitWait */
static void oth_initializeState_ExitWait(GM_CTX) {
    R(4) = 1;
    R(3) = R(3) + 4;
    hle_fn_800C9490(GM_PASS);
}
/* 0x80019FC0: dWarningOther_c::finalizeState_ExitAnimeEndWait */
static void oth_finalizeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80019FC0u);
    R(4) = 2;
    R(5) = 0;
    R(0) = 1;
    gm_set_u8(R(3) + 486, R(0));
    R(3) = R(3) + 4;
    BL(0x80019FE4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 130;
    R(5) = 1;
    BL(0x80019FF4u, hle_startSystemSe__11SndAudioMgrFUiUl);
}
/* 0x8001A010: dWarningOther_c::executeState_ExitAnimeEndWait */
static void oth_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8001A010u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    BL(0x8001A030u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 412);
        R(3) = R(31) + 412;
        R(12) = gm_u32(R(12) + 24);
        R(4) = OTH_ST_START_WAIT;
        ctx->ctr = R(12);
        BCTRL(0x8001A054u);
    }
}
/* 0x8001A070: dWarningOther_c::initializeState_ExitAnimeEndWait */
static void oth_initializeState_ExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 486, R(0));
}
/* 0x8001A080: (by use: the player the window is for; opens it) */
static void oth_setPlayer(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 488, R(4));
    gm_set_u8(R(3) + 485, R(0));
    gm_set_u8(R(3) + 486, R(0));
}
/* 0x8001A0A0 */
static void oth_1a0a0(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 486, R(0));
    gm_set_u8(R(3) + 487, R(0));
}
/* 0x8001A0B0: (the state executor factory's build: the executor (+ 4) for a state ID whose virtual + 12 says it is valid) */
static void oth_sf_build(GM_CTX) {
    I2_FN(0x8001A0B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTRL(0x8001A0E0u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    }
}
/* 0x8001A110: (the state executor factory's dispose: clears the caller's pointer) */
static void oth_sf_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}
/* 0x8001A120: (the state method executor's call: the state ID (+ 8)'s virtual + 40 on the owner (+ 4)) */
static void oth_sx_v40(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001A140: (the state method executor's call: the state ID (+ 8)'s virtual + 44 on the owner (+ 4)) */
static void oth_sx_v44(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001A160: (the state method executor's call: the state ID (+ 8)'s virtual + 48 on the owner (+ 4)) */
static void oth_sx_v48(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001A180: (the state wrapper's virtual + 12: forwards to its state manager at + 24) */
static void oth_sw_v12(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001A190: (the state wrapper's virtual + 20: forwards to its state manager at + 24) */
static void oth_sw_v20(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001A1A0: (the state wrapper's virtual + 28: forwards to its state manager at + 24) */
static void oth_sw_v28(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001A1B0: (the state wrapper's virtual + 32: forwards to its state manager at + 24) */
static void oth_sw_v32(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001A1C0: (the state wrapper's virtual + 36: forwards to its state manager at + 24) */
static void oth_sw_v36(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001A1D0: (the state wrapper's virtual + 40: forwards to its state manager at + 24) */
static void oth_sw_v40(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001A1E0: (the state wrapper's virtual + 44: forwards to its state manager at + 24) */
static void oth_sw_v44(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001A280: (the unit's static init: the state IDs) */
static void oth_sinit(GM_CTX) {
    I2_FN(0x8001A280u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, OTH_DATA);
    R(3) = R(29) + 616;
    NV_R(27, gm_u32(R(29) + 616));
    R(6) = R(29) + 628;
    R(5) = R(29) + 640;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, OTH_ST_AREA);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 760;
    R(10) = gm_u32(R(29) + 628);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 640);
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
    BL(0x8001A304u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, OTH_VT_STATEID);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80020000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 23104;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28);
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
    BL(0x8001A36Cu, __register_global_object_802DC780);
    R(3) = R(29) + 652;
    R(6) = R(29) + 664;
    R(5) = R(29) + 676;
    NV_R(27, gm_u32(R(29) + 652));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 796;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 664);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 676);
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
    BL(0x8001A3CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 23104;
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
    BL(0x8001A428u, __register_global_object_802DC780);
    R(3) = R(29) + 688;
    R(6) = R(29) + 700;
    R(5) = R(29) + 712;
    NV_R(27, gm_u32(R(29) + 688));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 840;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 700);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 712);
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
    BL(0x8001A488u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 23104;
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
    BL(0x8001A4E4u, __register_global_object_802DC780);
    R(3) = R(29) + 724;
    R(6) = R(29) + 736;
    R(5) = R(29) + 748;
    NV_R(27, gm_u32(R(29) + 724));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 876;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 736);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 748);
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
    BL(0x8001A544u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 23104;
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
    BL(0x8001A5A0u, __register_global_object_802DC780);
    R(11) = sp + 176;
}

/* ================================================================== dWarningYoKo_c (0x8001A5C0-0x8001B3A0) */
/* 0x8001A6B0: (the constructor) */
static void yoko_ctor(GM_CTX) {
    I2_FN(0x8001A6B0u);
    R(4) = YOKO_VT;
    NV_R(30, R(3));
    gm_set_u32(R(3) + 0, R(4));
    R(3) = R(3) + 4;
    BL(0x8001A6DCu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = YOKO_VT_STATEMGR_BASE;
    R(9) = VT_STATEIDCHK;
    R(8) = YOKO_VT_STATEEXEC;
    R(7) = YOKO_VT_STATEMETHOD;
    NV_R(31, 0);
    gm_set_u32(R(30) + 412, R(3));
    R(5) = R(30) + 420;
    R(4) = R(30) + 416;
    R(3) = R(30) + 436;
    gm_set_u32(R(30) + 416, R(9));
    R(6) = YOKO_ST_START_WAIT;
    gm_set_u32(R(30) + 420, R(8));
    gm_set_u32(R(30) + 424, R(7));
    gm_set_u32(R(30) + 428, R(30));
    gm_set_u32(R(30) + 432, R(31));
    BL(0x8001A730u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 484, R(31));
    R(3) = YOKO_VT_STATEMGR;
    gm_set_u32(R(30) + 412, R(3));
    R(3) = R(30);
    gm_set_u32(R(30) + 488, R(31));
}
/* 0x8001A760: (by use: the state wrapper's method part's deleting destructor, its vtable's slot 2) */
static void yoko_stateMethod_dtor(GM_CTX) {
    I2_FN(0x8001A760u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) BL(0x8001A788u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x8001A7A0: (by use: the state executor part's deleting destructor) */
static void yoko_stateExec_dtor(GM_CTX) {
    I2_FN(0x8001A7A0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) BL(0x8001A7C8u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x8001A7E0: (by use: the state manager base's deleting destructor) */
static void yoko_stateMgrBase_dtor(GM_CTX) {
    I2_FN(0x8001A7E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8001A814u, hle___dt__15dStateMgrBase_cFv);
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8001A824u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x8001A840: (by use: the state manager's deleting destructor - the wrapper's, + 416 / + 2828) */
static void yoko_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8001A840u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8001A878u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8001A888u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x8001A8B0: (the deleting destructor) */
static void yoko_dtor(GM_CTX) {
    I2_FN(0x8001A8B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x19Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8001A8F0u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    R(3) = R(30) + 4;
    R(4) = -1;
    BL(0x8001A8FCu, hle___dt__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8001A90Cu, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x8001A930: (builds the layout once) */
static void yoko_createLayout(GM_CTX) {
    I2_FN(0x8001A930u);
    NV_R(31, YOKO_DATA);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 484);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(4) = R(31) + 240;
    R(5) = 0;
    R(3) = R(3) + 4;
    BL(0x8001A974u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 12);
        R(3) = R(30) + 4;
        R(4) = R(31) + 304;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BCTRL(0x8001A9A0u);
        R(3) = R(30) + 4;
        R(4) = R(31) + 152;
        R(5) = 3;
        BL(0x8001A9B0u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + 4;
        R(4) = R(31) + 176;
        R(6) = 3;
        R(5) = YOKO_GROUP_IDS;
        BL(0x8001A9C8u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + 4;
        BL(0x8001A9D0u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 472, R(3));
        R(3) = R(30) + 4;
        R(4) = R(31) + 344;
        BL(0x8001A9E0u, hle_fn_800C8A90);
        gm_set_u32(R(30) + 476, R(3));
        R(3) = R(30) + 4;
        R(4) = S_T_YOKOMOCHIS_00;
        R(5) = KI_1;
        R(6) = 104;
        R(7) = 2;
        BL(0x8001A9FCu, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(30) + 4;
        R(5) = R(30) + 480;
        R(4) = S_W_EXTENSIONYOKO;
        R(6) = 1;
        BL(0x8001AA10u, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
        R(3) = R(30) + 4;
        R(4) = 0;
        R(5) = 0;
        BL(0x8001AA20u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(30) + 4;
        BL(0x8001AA28u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(30) + 12);
        R(3) = R(30) + 4;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x8001AA3Cu);
        R(3) = R(30) + 4;
        BL(0x8001AA44u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
        R(0) = 151;
        gm_set_u8(R(30) + 16, R(0));
        R(6) = gm_u32(R(30) + 472);
        R(4) = 0;
        R(0) = 1;
        R(3) = 1;
        R(5) = gm_u8(R(6) + 187);
        R(5) = R(5) & 0xFEu;
        gm_set_u8(R(6) + 187, R(5));
        gm_set_u8(R(30) + 485, R(4));
        gm_set_u8(R(30) + 487, R(4));
        gm_set_u8(R(30) + 484, R(0));
    } else {
        R(3) = 0;
    }
}
/* 0x8001AA90: (the state machine's step, then the animations and the layout) */
static void yoko_execute(GM_CTX) {
    I2_FN(0x8001AA90u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 485);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 412); R(3) += 412;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x8001AAC0u);
        R(3) = R(31) + 4;
        BL(0x8001AAC8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 12);
        R(3) = R(31) + 4;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x8001AADCu);
    }
}
/* 0x8001AAF0: (the state wrapper's virtual + 16: forwards to its state manager at + 24) */
static void yoko_sw_v16(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001AB00: (draws the layout while it is shown) */
static void yoko_draw(GM_CTX) {
    R(0) = gm_u8(R(3) + 485);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = R(3) + 4;
    hle_fn_80006EA0(GM_PASS);
}
/* 0x8001AB20: (frees the layout) */
static void yoko_doDelete(GM_CTX) {
    R(3) = R(3) + 4;
    hle_free__Q23m2d13EmbedLayout_cFv(GM_PASS);
}
/* 0x8001AB30: dWarningYoKo_c::finalizeState_StartWait */
static void yoko_finalizeState_StartWait(GM_CTX) {
    R(3) = gm_u32(R(3) + 472);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, R(0));
}
/* 0x8001AB50: dWarningYoKo_c::executeState_StartWait */
static void yoko_executeState_StartWait(GM_CTX) {
    I2_FN(0x8001AB50u);
    NV_R(31, R(3));
    BL(0x8001AB68u, hle_getMesRes__10dMessage_cFv);
    R(6) = gm_u32(R(31) + 488);
    R(4) = R(3);
    R(3) = gm_u32(R(31) + 476);
    R(5) = 104;
    R(6) = R(6) + 4;
    R(7) = 0;
    CRCLR6();
    BL(0x8001AB88u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(12) = gm_u32(R(31) + 412);
    R(3) = R(31) + 412;
    R(12) = gm_u32(R(12) + 24);
    R(4) = YOKO_ST_OPEN_ANIME_END_WAIT;
    ctx->ctr = R(12);
    BCTRL(0x8001ABA4u);
}
/* 0x8001ABC0: (the state wrapper's virtual + 24: forwards to its state manager at + 24) */
static void yoko_sw_v24(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001ABD0: dWarningYoKo_c::initializeState_StartWait */
static void yoko_initializeState_StartWait(GM_CTX) {

}
/* 0x8001ABE0: dWarningYoKo_c::finalizeState_OpenAnimeEndWait */
static void yoko_finalizeState_OpenAnimeEndWait(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 486, R(0));
    R(6) = gm_u32(R(3) + 472);
    R(4) = 0;
    R(5) = 0;
    R(3) = R(3) + 4;
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(6) + 187, R(0));
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(GM_PASS);
}
/* 0x8001AC10: dWarningYoKo_c::executeState_OpenAnimeEndWait */
static void yoko_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8001AC10u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    BL(0x8001AC30u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 412);
        R(3) = R(31) + 412;
        R(12) = gm_u32(R(12) + 24);
        R(4) = YOKO_ST_EXIT_WAIT;
        ctx->ctr = R(12);
        BCTRL(0x8001AC54u);
    }
}
/* 0x8001AC70: dWarningYoKo_c::initializeState_OpenAnimeEndWait */
static void yoko_initializeState_OpenAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 486, R(0));
}
/* 0x8001AC80: dWarningYoKo_c::finalizeState_ExitWait */
static void yoko_finalizeState_ExitWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 487, R(0));
    R(4) = 1;
    R(5) = 0;
    R(3) = R(3) + 4;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(GM_PASS);
}
/* 0x8001ACA0: dWarningYoKo_c::executeState_ExitWait */
static void yoko_executeState_ExitWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 487);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0;
    gm_set_u8(R(3) + 487, R(0));
    R(12) = gm_u32(R(3) + 412); R(3) += 412;
    R(4) = YOKO_ST_EXIT_ANIME_END_WAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001ACD0: dWarningYoKo_c::initializeState_ExitWait */
static void yoko_initializeState_ExitWait(GM_CTX) {
    R(4) = 1;
    R(3) = R(3) + 4;
    hle_fn_800C9490(GM_PASS);
}
/* 0x8001ACE0: dWarningYoKo_c::finalizeState_ExitAnimeEndWait */
static void yoko_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 486, R(0));
    R(4) = 2;
    R(5) = 0;
    R(3) = R(3) + 4;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(GM_PASS);
}
/* 0x8001AD00: dWarningYoKo_c::executeState_ExitAnimeEndWait */
static void yoko_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8001AD00u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 4;
    BL(0x8001AD20u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 412);
        R(3) = R(31) + 412;
        R(12) = gm_u32(R(12) + 24);
        R(4) = YOKO_ST_START_WAIT;
        ctx->ctr = R(12);
        BCTRL(0x8001AD44u);
    }
}
/* 0x8001AD60: dWarningYoKo_c::initializeState_ExitAnimeEndWait */
static void yoko_initializeState_ExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 485, R(0));
    gm_set_u8(R(3) + 486, R(0));
}
/* 0x8001AD70: (by use: the player the window is for; opens it) */
static void yoko_setPlayer(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 488, R(4));
    gm_set_u8(R(3) + 485, R(0));
    gm_set_u8(R(3) + 486, R(0));
}
/* 0x8001AD90 */
static void yoko_1ad90(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 486, R(0));
    gm_set_u8(R(3) + 487, R(0));
}
/* 0x8001ADA0: (the state executor factory's build: the executor (+ 4) for a state ID whose virtual + 12 says it is valid) */
static void yoko_sf_build(GM_CTX) {
    I2_FN(0x8001ADA0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTRL(0x8001ADD0u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    }
}
/* 0x8001AE00: (the state executor factory's dispose: clears the caller's pointer) */
static void yoko_sf_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}
/* 0x8001AE10: (the state method executor's call: the state ID (+ 8)'s virtual + 40 on the owner (+ 4)) */
static void yoko_sx_v40(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001AE30: (the state method executor's call: the state ID (+ 8)'s virtual + 44 on the owner (+ 4)) */
static void yoko_sx_v44(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001AE50: (the state method executor's call: the state ID (+ 8)'s virtual + 48 on the owner (+ 4)) */
static void yoko_sx_v48(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001AE70: (the state wrapper's virtual + 12: forwards to its state manager at + 24) */
static void yoko_sw_v12(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001AE80: (the state wrapper's virtual + 20: forwards to its state manager at + 24) */
static void yoko_sw_v20(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001AE90: (the state wrapper's virtual + 28: forwards to its state manager at + 24) */
static void yoko_sw_v28(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001AEA0: (the state wrapper's virtual + 32: forwards to its state manager at + 24) */
static void yoko_sw_v32(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001AEB0: (the state wrapper's virtual + 36: forwards to its state manager at + 24) */
static void yoko_sw_v36(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001AEC0: (the state wrapper's virtual + 40: forwards to its state manager at + 24) */
static void yoko_sw_v40(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001AED0: (the state wrapper's virtual + 44: forwards to its state manager at + 24) */
static void yoko_sw_v44(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8001AF70: (the unit's static init: the state IDs) */
static void yoko_sinit(GM_CTX) {
    I2_FN(0x8001AF70u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, YOKO_DATA);
    R(3) = R(29) + 640;
    NV_R(27, gm_u32(R(29) + 640));
    R(6) = R(29) + 652;
    R(5) = R(29) + 664;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, YOKO_ST_AREA);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 784;
    R(10) = gm_u32(R(29) + 652);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 664);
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
    BL(0x8001AFF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, YOKO_VT_STATEID);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80020000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 19792;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28);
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
    BL(0x8001B05Cu, __register_global_object_802DC780);
    R(3) = R(29) + 676;
    R(6) = R(29) + 688;
    R(5) = R(29) + 700;
    NV_R(27, gm_u32(R(29) + 676));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 820;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 688);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 700);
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
    BL(0x8001B0BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 19792;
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
    BL(0x8001B118u, __register_global_object_802DC780);
    R(3) = R(29) + 712;
    R(6) = R(29) + 724;
    R(5) = R(29) + 736;
    NV_R(27, gm_u32(R(29) + 712));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 864;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 724);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 736);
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
    BL(0x8001B178u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 19792;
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
    BL(0x8001B1D4u, __register_global_object_802DC780);
    R(3) = R(29) + 748;
    R(6) = R(29) + 760;
    R(5) = R(29) + 772;
    NV_R(27, gm_u32(R(29) + 748));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 900;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 760);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 772);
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
    BL(0x8001B234u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 19792;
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
    BL(0x8001B290u, __register_global_object_802DC780);
    R(11) = sp + 176;
}

/* ================================================================== dWipeCircle_c (0x8001B3A0-0x8001BB90) */
/* 0x8001B3A0: dWipeCircle_c::dWipeCircle_c(nw4r::ut::Color, mFaderBase_c::EStatus) */
static void wcir_ctor(GM_CTX) {
    I2_FN(0x8001B3A0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(4) + 0);
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(0));
    BL(0x8001B3C4u, hle_fn_8016DC00);
    R(3) = R(31) + 20;
    R(4) = WIPE_CIRCLE_VT;
    gm_set_u32(R(31) + 0, R(4));
    BL(0x8001B3D8u, hle___ct__Q23m2d13EmbedLayout_cFv);
    gm_set_u32(WIPE_CIRCLE_P, R(31));
    R(0) = 0;
    R(3) = R(31);
    gm_set_u8(R(31) + 448, R(0));
}
/* 0x8001B400: dWipeCircle_c::~dWipeCircle_c */
static void wcir_dtor(GM_CTX) {
    I2_FN(0x8001B400u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(0) = 0;
    gm_set_u32(WIPE_CIRCLE_P, R(0));
    R(4) = -1;
    R(3) = R(3) + 20;
    BL(0x8001B438u, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8001B444u, fn_8016DCA0);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8001B454u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x8001B470: dWipeCircle_c::createLayout */
static void wcir_createLayout(GM_CTX) {
    I2_FN(0x8001B470u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 448);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(5) = 0;
    R(4) = WIPE_CIRCLE_ARC;
    R(3) = R(3) + 20;
    BL(0x8001B4ACu, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 28);
        R(3) = R(31) + 20;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        R(4) = WIPE_CIRCLE_LYT;
        ctx->ctr = R(12);
        BCTRL(0x8001B4DCu);
        R(3) = R(31) + 20;
        R(4) = S_WIPECIRCLE_00_INWINDOW_BRLAN;
        R(5) = 2;
        BL(0x8001B4ECu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(31) + 20;
        R(4) = S_A00_INWINDOW;
        R(5) = KI_0;
        R(6) = 2;
        BL(0x8001B500u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(31) + 20;
        BL(0x8001B508u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(31) + 428, R(3));
        R(3) = R(31) + 20;
        R(5) = R(31) + 432;
        R(4) = S_W_CIRCLE_00;
        R(6) = 1;
        BL(0x8001B520u, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
        LFS(0, KF_0);
        R(0) = 0;
        R(4) = 1;
        STFS(R(31) + 436, 0);
        R(3) = R(31) + 20;
        STFS(R(31) + 440, 0);
        gm_set_u8(R(31) + 448, R(4));
        gm_set_u8(R(31) + 449, R(0));
        gm_set_u8(R(31) + 450, R(0));
        BL(0x8001B548u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
        R(6) = gm_u32(R(31) + 428);
        R(4) = 154;
        R(0) = 3;
        R(3) = 1;
        R(5) = gm_u8(R(6) + 187);
        R(5) = R(5) & 0xFEu;
        gm_set_u8(R(6) + 187, R(5));
        gm_set_u8(R(31) + 32, R(4));
        gm_set_u32(R(31) + 444, R(0));
    } else {
        R(3) = 0;
    }
}
/* 0x8001B620: dWipeCircle_c::CenterPosSet (by use: the circle's centre on the screen) */
static void wcir_CenterPosSet(GM_CTX) {
    I2_FN(0x8001B620u);
    const gptr sp = gm_frame_sp;
    LFS(0, KF_0);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 428);
    STFS(sp + 8, 0);
    STFS(R(4) + 44, 0);
    STFS(R(4) + 48, 0);
    STFS(R(4) + 52, 0);
    R(0) = gm_u8(R(3) + 449);
    STFS(sp + 12, 0);
    STFS(sp + 28, 0);
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u8(R(3) + 450);
    R(4) = 0;
    gm_set_u8(R(3) + 449, R(4));
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(3) + 436);
        LFS(0, R(3) + 440);
        gm_set_u8(R(3) + 450, R(4));
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        R(3) = gm_u32(R(31) + 428);
        LFS(2, sp + 8);
        STFS(R(3) + 44, 2);
        LFS(1, sp + 12);
        STFS(R(3) + 48, 1);
        LFS(0, KF_0);
        STFS(sp + 16, 2);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        STFS(R(3) + 52, 0);
        return;
    }
    R(0) = gm_u8(KOOPA_JR_ESCAPE);
    R(3) = gm_u32(PY_DEMO_MNG_P);
    NV_R(30, gm_u32(R(3) + 128));
    if (CMPS(R(0), 0) != 0) NV_R(30, 0);
    if (CMPS(R(30), 0) < 0) return;
    R(3) = R(30);
    BL(0x8001B6F8u, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) == 0) return;
    R(0) = gm_u8(WIPE_CIRCLE_S_DONE);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80350000u;
        LFS(25, KF_20);
        R(4) = R(5) + 9704;
        LFS(6, KF_20_C);
        LFS(5, KF_29);
        R(0) = 1;
        LFS(4, KF_29_B);
        LFS(3, KF_11);
        LFS(2, KF_34_D);
        LFS(1, KF_29_C);
        LFS(0, KF_29_D);
        LFS(26, KF_32);
        LFS(27, KF_32_B);
        LFS(28, KF_12);
        LFS(29, KF_38);
        LFS(30, KF_33);
        LFS(31, KF_32_C);
        LFS(13, KF_20_B);
        LFS(12, KF_34);
        LFS(11, KF_34_B);
        LFS(10, KF_12_B);
        LFS(9, KF_39);
        LFS(8, KF_35);
        LFS(7, KF_34_C);
        STFS(R(5) + 9704, 25);
        STFS(R(4) + 4, 26);
        STFS(R(4) + 8, 27);
        STFS(R(4) + 12, 28);
        STFS(R(4) + 16, 29);
        STFS(R(4) + 20, 30);
        STFS(R(4) + 24, 31);
        STFS(R(4) + 28, 13);
        STFS(R(4) + 32, 12);
        STFS(R(4) + 36, 11);
        STFS(R(4) + 40, 10);
        STFS(R(4) + 44, 9);
        STFS(R(4) + 48, 8);
        STFS(R(4) + 52, 7);
        STFS(R(4) + 56, 6);
        STFS(R(4) + 60, 5);
        STFS(R(4) + 64, 4);
        STFS(R(4) + 68, 3);
        STFS(R(4) + 72, 2);
        STFS(R(4) + 76, 1);
        STFS(R(4) + 80, 0);
        STFS(R(4) + 84, 6);
        STFS(R(4) + 88, 5);
        STFS(R(4) + 92, 4);
        STFS(R(4) + 96, 3);
        STFS(R(4) + 100, 2);
        STFS(R(4) + 104, 1);
        STFS(R(4) + 108, 0);
        gm_set_u8(WIPE_CIRCLE_S_DONE, R(0));
    }
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(6) = PY_PLAYER_TYPE;
    LFS(0, R(3) + 172);
    R(0) = gm_u32(R(6) + R(0));
    R(4) = PY_PLAYER_MODE;
    STFS(sp + 40, 0);
    R(5) = WIPE_CIRCLE_S_POS;
    R(6) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, KF_0_5);
    R(0) = (uint32_t)((int32_t)R(0) * 28);
    R(4) = gm_u32(R(4) + R(6));
    LFS(0, R(3) + 176);
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = R(5) + R(0);
    LFS(2, R(4) + R(0));
    F(1) = ctx->ps1[1] = frsp(F(1) * F(2));
    F(0) = ctx->ps1[0] = frsp(F(0) + F(1));
    STFS(sp + 44, 0);
    LFS(0, R(3) + 180);
    R(3) = sp + 40;
    STFS(sp + 48, 0);
    BL(0x8001B844u, getGlbPosToLyt__8dGameComFR7mVec3_c_800B33D0);
    LFS(1, sp + 40);
    LFS(0, sp + 44);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    R(3) = gm_u32(R(31) + 428);
    LFS(2, sp + 8);
    STFS(R(3) + 44, 2);
    LFS(1, sp + 12);
    STFS(R(3) + 48, 1);
    LFS(0, KF_0);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    STFS(R(3) + 52, 0);
}

/* ================================================================== dWipeDokan_c (0x8001BB90-0x8001C170) */
/* 0x8001BB90: dWipeDokan_c::dWipeDokan_c(nw4r::ut::Color, mFaderBase_c::EStatus) */
static void wdok_ctor(GM_CTX) {
    I2_FN(0x8001BB90u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(4) + 0);
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(0));
    BL(0x8001BBB4u, hle_fn_8016DC00);
    R(3) = R(31) + 20;
    R(4) = WIPE_DOKAN_VT;
    gm_set_u32(R(31) + 0, R(4));
    BL(0x8001BBC8u, hle___ct__Q23m2d13EmbedLayout_cFv);
    gm_set_u32(WIPE_DOKAN_P, R(31));
    R(0) = 0;
    R(3) = R(31);
    gm_set_u8(R(31) + 440, R(0));
}
/* 0x8001BBF0: dWipeDokan_c::~dWipeDokan_c */
static void wdok_dtor(GM_CTX) {
    I2_FN(0x8001BBF0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(0) = 0;
    gm_set_u32(WIPE_DOKAN_P, R(0));
    R(4) = -1;
    R(3) = R(3) + 20;
    BL(0x8001BC28u, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8001BC34u, fn_8016DCA0);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8001BC44u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x8001BC60: dWipeDokan_c::createLayout */
static void wdok_createLayout(GM_CTX) {
    I2_FN(0x8001BC60u);
    NV_R(31, WIPE_DOKAN_DATA);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 440);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(4) = R(31) + 192;
    R(5) = 0;
    R(3) = R(3) + 20;
    BL(0x8001BCA4u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 28);
        R(3) = R(30) + 20;
        R(4) = R(31) + 216;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BCTRL(0x8001BCD0u);
        R(3) = R(30) + 20;
        R(4) = R(31) + 128;
        R(5) = 4;
        BL(0x8001BCE0u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + 20;
        R(4) = R(31) + 160;
        R(6) = 4;
        R(5) = WIPE_DOKAN_GROUP_IDS;
        BL(0x8001BCF8u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + 20;
        BL(0x8001BD00u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 428, R(3));
        R(3) = R(30) + 20;
        R(5) = R(30) + 432;
        R(4) = S_P_BASEBLACK_00;
        R(6) = 1;
        BL(0x8001BD18u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(0) = 1;
        gm_set_u8(R(30) + 440, R(0));
        R(3) = R(30) + 20;
        BL(0x8001BD28u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
        R(6) = gm_u32(R(30) + 428);
        R(4) = 154;
        R(0) = 3;
        R(3) = 1;
        R(5) = gm_u8(R(6) + 187);
        R(5) = R(5) & 0xFEu;
        gm_set_u8(R(6) + 187, R(5));
        gm_set_u8(R(30) + 32, R(4));
        gm_set_u32(R(30) + 436, R(0));
    } else {
        R(3) = 0;
    }
}
/* 0x8001BF20: dWipeDokan_c::MuKiDecision (by use: the pipe's direction) */
static void wdok_MuKiDecision(GM_CTX) {
    I2_FN(0x8001BF20u);
    R(3) = gm_u32(PY_DEMO_MNG_P);
    R(3) = gm_u32(R(3) + 128);
    if (CMPS(R(3), 0) < 0) {
        R(3) = 0;
        return;
    }
    BL(0x8001BF4Cu, hle_getPlayer__9daPyMng_cFi);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        BL(0x8001BF64u, getDispCenterY__8dGameComFv_800B30E0);
        LFS(0, R(31) + 176);
        cr_fcmp(ctx, 0, F(1), F(0));
        R(3) = ctx->cr;
        R(3) = rotl32(R(3), 1) & 0x1u;
    } else {
        R(3) = 0;
    }
}

/* ================================================================== dWipeKuppa_c (0x8001C170-0x8001C690) */
/* 0x8001C170: dWipeKuppa_c::dWipeKuppa_c(nw4r::ut::Color, mFaderBase_c::EStatus) */
static void wkup_ctor(GM_CTX) {
    I2_FN(0x8001C170u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(4) + 0);
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(0));
    BL(0x8001C194u, hle_fn_8016DC00);
    R(3) = R(31) + 20;
    R(4) = WIPE_KUPPA_VT;
    gm_set_u32(R(31) + 0, R(4));
    BL(0x8001C1A8u, hle___ct__Q23m2d13EmbedLayout_cFv);
    gm_set_u32(WIPE_KUPPA_P, R(31));
    R(0) = 0;
    R(3) = R(31);
    gm_set_u8(R(31) + 440, R(0));
}
/* 0x8001C1D0: dWipeKuppa_c::~dWipeKuppa_c */
static void wkup_dtor(GM_CTX) {
    I2_FN(0x8001C1D0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(0) = 0;
    gm_set_u32(WIPE_KUPPA_P, R(0));
    R(4) = -1;
    R(3) = R(3) + 20;
    BL(0x8001C208u, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8001C214u, fn_8016DCA0);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8001C224u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x8001C240: dWipeKuppa_c::createLayout */
static void wkup_createLayout(GM_CTX) {
    I2_FN(0x8001C240u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 440);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(5) = 0;
    R(4) = WIPE_KUPPA_ARC;
    R(3) = R(3) + 20;
    BL(0x8001C27Cu, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 28);
        R(3) = R(31) + 20;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        R(4) = WIPE_KUPPA_LYT;
        ctx->ctr = R(12);
        BCTRL(0x8001C2ACu);
        R(3) = R(31) + 20;
        R(4) = S_WIPEKUPPA_05_INWINDOW_BRLAN;
        R(5) = 2;
        BL(0x8001C2BCu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(31) + 20;
        R(4) = S_A00_INWINDOW_B;
        R(5) = KI_0_B;
        R(6) = 2;
        BL(0x8001C2D0u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(31) + 20;
        BL(0x8001C2D8u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(31) + 428, R(3));
        R(3) = R(31) + 20;
        R(5) = R(31) + 432;
        R(4) = S_W_KUPPA_00;
        R(6) = 1;
        BL(0x8001C2F0u, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
        R(0) = 1;
        gm_set_u8(R(31) + 440, R(0));
        R(3) = R(31) + 20;
        BL(0x8001C300u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
        R(6) = gm_u32(R(31) + 428);
        R(4) = 154;
        R(0) = 3;
        R(3) = 1;
        R(5) = gm_u8(R(6) + 187);
        R(5) = R(5) & 0xFEu;
        gm_set_u8(R(6) + 187, R(5));
        gm_set_u8(R(31) + 32, R(4));
        gm_set_u32(R(31) + 436, R(0));
    } else {
        R(3) = 0;
    }
}

/* ================================================================== dWipeMario_c (0x8001C690-0x8001CBB0) */
/* 0x8001C690: dWipeMario_c::dWipeMario_c(nw4r::ut::Color, mFaderBase_c::EStatus) */
static void wmar_ctor(GM_CTX) {
    I2_FN(0x8001C690u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(4) + 0);
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(0));
    BL(0x8001C6B4u, hle_fn_8016DC00);
    R(3) = R(31) + 20;
    R(4) = WIPE_MARIO_VT;
    gm_set_u32(R(31) + 0, R(4));
    BL(0x8001C6C8u, hle___ct__Q23m2d13EmbedLayout_cFv);
    gm_set_u32(WIPE_MARIO_P, R(31));
    R(0) = 0;
    R(3) = R(31);
    gm_set_u8(R(31) + 440, R(0));
}
/* 0x8001C6F0: dWipeMario_c::~dWipeMario_c */
static void wmar_dtor(GM_CTX) {
    I2_FN(0x8001C6F0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(0) = 0;
    gm_set_u32(WIPE_MARIO_P, R(0));
    R(4) = -1;
    R(3) = R(3) + 20;
    BL(0x8001C728u, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8001C734u, fn_8016DCA0);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8001C744u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x8001C760: dWipeMario_c::createLayout */
static void wmar_createLayout(GM_CTX) {
    I2_FN(0x8001C760u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 440);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(5) = 0;
    R(4) = WIPE_MARIO_ARC;
    R(3) = R(3) + 20;
    BL(0x8001C79Cu, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 28);
        R(3) = R(31) + 20;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        R(4) = WIPE_MARIO_LYT;
        ctx->ctr = R(12);
        BCTRL(0x8001C7CCu);
        R(3) = R(31) + 20;
        R(4) = S_WIPEMARIO_02_INWINDOW_BRLAN;
        R(5) = 2;
        BL(0x8001C7DCu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(31) + 20;
        R(4) = S_A00_INWINDOW_C;
        R(5) = KI_0_C;
        R(6) = 2;
        BL(0x8001C7F0u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(31) + 20;
        BL(0x8001C7F8u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(31) + 428, R(3));
        R(3) = R(31) + 20;
        R(5) = R(31) + 432;
        R(4) = S_W_MARIO_00;
        R(6) = 1;
        BL(0x8001C810u, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
        R(0) = 1;
        gm_set_u8(R(31) + 440, R(0));
        R(3) = R(31) + 20;
        BL(0x8001C820u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
        R(6) = gm_u32(R(31) + 428);
        R(4) = 154;
        R(0) = 3;
        R(3) = 1;
        R(5) = gm_u8(R(6) + 187);
        R(5) = R(5) & 0xFEu;
        gm_set_u8(R(6) + 187, R(5));
        gm_set_u8(R(31) + 32, R(4));
        gm_set_u32(R(31) + 436, R(0));
    } else {
        R(3) = 0;
    }
}

/* ================================================================== dSmallScoreManager_c (0x8010C9D0-0x8010D160) */
/* 0x8010CB40: dSmallScoreManager_c::create */
static void ssm_create(GM_CTX) {
    I2_FN(0x8010CB40u);
    const gptr sp = gm_frame_sp;
    R(4) = SSM_ARC;
    NV_R(29, R(3));
    R(3) = R(3) + 116;
    BL(0x8010CB6Cu, fn_80006BE0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    NV_R(31, R(29) + 328);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(29) + 116;
        BL(0x8010CB90u, fn_80014FF0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 548);
        if (CMPS(R(30), 30) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    NV_R(31, R(29) + 16768);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(29) + 116;
        BL(0x8010CBC4u, fn_80014FF0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 548);
        if (CMPS(R(30), 4) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    LFS(1, KF_640_B);
    R(0) = 3;
    LFS(0, KF_352_B);
    R(3) = R(29);
    F(2) = frsp(F(1));
    STFS(sp + 24, 1);
    F(1) = frsp(F(0));
    STFS(sp + 28, 0);
    ctx->ctr = R(0);
    for (;;) {
        STFS(R(3) + 780, 2);
        STFS(R(3) + 784, 1);
        STFS(R(3) + 1328, 2);
        STFS(R(3) + 1332, 1);
        STFS(R(3) + 1876, 2);
        STFS(R(3) + 1880, 1);
        STFS(R(3) + 2424, 2);
        STFS(R(3) + 2428, 1);
        STFS(R(3) + 2972, 2);
        STFS(R(3) + 2976, 1);
        STFS(R(3) + 3520, 2);
        STFS(R(3) + 3524, 1);
        STFS(R(3) + 4068, 2);
        STFS(R(3) + 4072, 1);
        STFS(R(3) + 4616, 2);
        STFS(R(3) + 4620, 1);
        STFS(R(3) + 5164, 2);
        STFS(R(3) + 5168, 1);
        STFS(R(3) + 5712, 2);
        STFS(R(3) + 5716, 1);
        R(3) = R(3) + 5480;
        STFS(sp + 16, 2);
        STFS(sp + 20, 1);
        ctx->ctr--;
        if (ctx->ctr != 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    LFS(1, sp + 24);
    R(0) = 0;
    STFS(R(29) + 17220, 1);
    R(3) = 1;
    LFS(0, sp + 28);
    STFS(R(29) + 17224, 0);
    STFS(R(29) + 17768, 1);
    STFS(R(29) + 17772, 0);
    STFS(R(29) + 18316, 1);
    STFS(R(29) + 18320, 0);
    STFS(R(29) + 18864, 1);
    STFS(R(29) + 18868, 0);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    gm_set_u32(R(29) + 18960, R(0));
    gm_set_u32(R(29) + 18964, R(0));
}
/* 0x8010CDF0: dSmallScoreManager_c::doDelete */
static void ssm_doDelete(GM_CTX) {
    I2_FN(0x8010CDF0u);
    NV_R(29, R(3));
    R(3) = R(3) + 116;
    BL(0x8010CE14u, fn_80006BF0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    NV_R(31, R(29) + 328);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x8010CE34u, fn_800151F0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 548);
        if (CMPS(R(30), 30) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    NV_R(31, R(29) + 16768);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x8010CE64u, fn_800151F0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 548);
        if (CMPS(R(30), 4) < 0) {
            GM_LOOP();
            continue;
        }
        R(3) = 1;
        return;
    }
}
/* 0x8010CEB0: dSmallScoreManager_c::CreateBlueNumber */
static void ssm_CreateBlueNumber(GM_CTX) {
    R(0) = gm_u32(R(3) + 18960);
    R(8) = 1;
    R(0) = (uint32_t)((int32_t)R(0) * 548);
    R(7) = R(3) + R(0);
    gm_set_u8(R(7) + 873, R(8));
    hle_fn_8010CEF0(GM_PASS);
}
/* 0x8010CED0: dSmallScoreManager_c::CreateRedNumber */
static void ssm_CreateRedNumber(GM_CTX) {
    R(0) = gm_u32(R(3) + 18960);
    R(6) = R(5);
    R(8) = 1;
    R(5) = 15;
    R(0) = (uint32_t)((int32_t)R(0) * 548);
    R(7) = R(3) + R(0);
    gm_set_u8(R(7) + 871, R(8));
    hle_fn_8010CEF0(GM_PASS);
}
/* 0x8010CEF0: dSmallScoreManager_c::CreateSmallScore */
static void ssm_CreateSmallScore(GM_CTX) {
    I2_FN(0x8010CEF0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 18960);
    R(0) = (uint32_t)((int32_t)R(0) * 548);
    R(3) = R(3) + R(0);
    R(3) = R(3) + 328;
    BL(0x8010CF18u, fn_80015CE0);
    BL(0x8010CF1Cu, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 18960);
        LFS(0, KF_1_C);
        R(0) = (uint32_t)((int32_t)R(0) * 548);
        R(3) = R(31) + R(0);
        STFS(R(3) + 772, 0);
        R(0) = gm_u32(R(31) + 18960);
        R(0) = (uint32_t)((int32_t)R(0) * 548);
        R(3) = R(31) + R(0);
        STFS(R(3) + 776, 0);
    } else {
        R(0) = gm_u32(R(31) + 18960);
        LFS(0, KF_0_8_E);
        R(0) = (uint32_t)((int32_t)R(0) * 548);
        R(3) = R(31) + R(0);
        STFS(R(3) + 772, 0);
        R(0) = gm_u32(R(31) + 18960);
        R(0) = (uint32_t)((int32_t)R(0) * 548);
        R(3) = R(31) + R(0);
        STFS(R(3) + 776, 0);
    }
    R(3) = gm_u32(R(31) + 18960);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 18960, R(0));
    if (CMPS(R(0), 30) >= 0) {
        R(0) = 0;
        gm_set_u32(R(31) + 18960, R(0));
    }
}
/* 0x8010CFA0: dSmallScoreManager_c::CreateGoalScore */
static void ssm_CreateGoalScore(GM_CTX) {
    I2_FN(0x8010CFA0u);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(3) + 18964);
        if (CMPS(R(0), 4) >= 0) return;
        GM_LOOP();
        NV_R(30, (uint32_t)((int32_t)R(0) * 548));
        NV_R(31, R(3) + R(30));
        R(0) = gm_u8(R(31) + 17308);
        if (CMPS(R(0), 0) != 0) {
            R(7) = gm_u32(R(3) + 18964);
            R(0) = R(7) + 1;
            gm_set_u32(R(3) + 18964, R(0));
            continue;
        }
        break;
    }
    R(3) = R(31) + 16768;
    BL(0x8010CFDCu, fn_80015CE0);
    R(0) = 1;
    gm_set_u8(R(31) + 17308, R(0));
    BL(0x8010CFE8u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29) + R(30);
        LFS(0, KF_1_1_C);
        STFS(R(3) + 17212, 0);
        STFS(R(3) + 17216, 0);
    } else {
        R(3) = R(29) + R(30);
        LFS(0, KF_0_8_E);
        STFS(R(3) + 17212, 0);
        STFS(R(3) + 17216, 0);
    }
}
/* 0x8010D050: dSmallScoreManager_c::GoalScoreExecute */
static void ssm_GoalScoreExecute(GM_CTX) {
    R(0) = gm_u8(R(3) + 17308);
    R(6) = 0;
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 17856);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(3) + 18404);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u8(R(3) + 18952);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = gm_u32(R(3) + 18932);
                    if (CMPS(R(5), R(0)) == 0) R(6) = 3;
                }
            } else {
                R(0) = gm_u32(R(3) + 18384);
                if (CMPS(R(5), R(0)) != 0) {
                    R(0) = gm_u8(R(3) + 18952);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = gm_u32(R(3) + 18932);
                        if (CMPS(R(5), R(0)) == 0) R(6) = 3;
                    }
                } else {
                    R(6) = 2;
                }
            }
        } else {
            R(0) = gm_u32(R(3) + 17836);
            if (CMPS(R(5), R(0)) != 0) {
                R(0) = gm_u8(R(3) + 18404);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = gm_u8(R(3) + 18952);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = gm_u32(R(3) + 18932);
                        if (CMPS(R(5), R(0)) == 0) R(6) = 3;
                    }
                } else {
                    R(0) = gm_u32(R(3) + 18384);
                    if (CMPS(R(5), R(0)) != 0) {
                        R(0) = gm_u8(R(3) + 18952);
                        if (CMPS(R(0), 0) != 0) {
                            R(0) = gm_u32(R(3) + 18932);
                            if (CMPS(R(5), R(0)) == 0) R(6) = 3;
                        }
                    } else {
                        R(6) = 2;
                    }
                }
            } else {
                R(6) = 1;
            }
        }
    } else {
        R(0) = gm_u32(R(3) + 17288);
        if (CMPS(R(5), R(0)) != 0) {
            R(0) = gm_u8(R(3) + 17856);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u8(R(3) + 18404);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = gm_u8(R(3) + 18952);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = gm_u32(R(3) + 18932);
                        if (CMPS(R(5), R(0)) == 0) R(6) = 3;
                    }
                } else {
                    R(0) = gm_u32(R(3) + 18384);
                    if (CMPS(R(5), R(0)) != 0) {
                        R(0) = gm_u8(R(3) + 18952);
                        if (CMPS(R(0), 0) != 0) {
                            R(0) = gm_u32(R(3) + 18932);
                            if (CMPS(R(5), R(0)) == 0) R(6) = 3;
                        }
                    } else {
                        R(6) = 2;
                    }
                }
            } else {
                R(0) = gm_u32(R(3) + 17836);
                if (CMPS(R(5), R(0)) != 0) {
                    R(0) = gm_u8(R(3) + 18404);
                    if (CMPS(R(0), 0) == 0) {
                        R(0) = gm_u8(R(3) + 18952);
                        if (CMPS(R(0), 0) != 0) {
                            R(0) = gm_u32(R(3) + 18932);
                            if (CMPS(R(5), R(0)) == 0) R(6) = 3;
                        }
                    } else {
                        R(0) = gm_u32(R(3) + 18384);
                        if (CMPS(R(5), R(0)) != 0) {
                            R(0) = gm_u8(R(3) + 18952);
                            if (CMPS(R(0), 0) != 0) {
                                R(0) = gm_u32(R(3) + 18932);
                                if (CMPS(R(5), R(0)) == 0) R(6) = 3;
                            }
                        } else {
                            R(6) = 2;
                        }
                    }
                } else {
                    R(6) = 1;
                }
            }
        } else {
            R(6) = 0;
        }
    }
    R(0) = (uint32_t)((int32_t)R(6) * 548);
    R(3) = R(3) + R(0);
    R(0) = gm_u8(R(3) + 17308);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = R(3) + 16768;
    fn_80015D40(GM_PASS);
}
/* 0x8010D0F0: (by use: the scores' sizes copied to their static block once, guarded by a byte) */
static void ssm_globalData(GM_CTX) {
    R(0) = gm_u8(SSM_SIZES_DONE);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) return;
    R(0) = 1;
    R(3) = SSM_SIZES;
    LFS(9, KF_0_8);
    LFS(8, KF_0_8_B);
    LFS(7, KF_1);
    LFS(6, KF_1_B);
    LFS(5, KF_0_8_C);
    LFS(4, KF_0_8_D);
    LFS(3, KF_1_1);
    LFS(2, KF_1_1_B);
    LFS(1, KF_640);
    LFS(0, KF_352);
    STFS(R(3) + 12, 9);
    STFS(R(3) + 16, 8);
    STFS(R(3) + 20, 7);
    STFS(R(3) + 24, 6);
    STFS(R(3) + 28, 5);
    STFS(R(3) + 32, 4);
    STFS(R(3) + 36, 3);
    STFS(R(3) + 40, 2);
    STFS(R(3) + 44, 1);
    STFS(R(3) + 48, 0);
    gm_set_u8(SSM_SIZES_DONE, R(0));
}

/* ================================================================== dWarningManager_c (0x8010D160-0x8010EF70) */
/* 0x8010D160: (WARNING_MANAGER's build: new dWarningManager_c) */
static void wmgr_build(GM_CTX) {
    I2_FN(0x8010D160u);
    R(3) = 2964;
    BL(0x8010D174u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) BL(0x8010D180u, hle_fn_8010D1A0);
}
/* 0x8010D190: dWarningManager_c::CreateWarningManager (creates the base, profile 720) */
static void wmgr_CreateWarningManager(GM_CTX) {
    R(3) = 720;
    R(4) = 0;
    R(5) = 0;
    hle_fn_8006C6C0(GM_PASS);
}
/* 0x8010D1A0: dWarningManager_c::dWarningManager_c (the five warnings, the state wrapper, the instance) */
static void wmgr_ctor(GM_CTX) {
    I2_FN(0x8010D1A0u);
    NV_R(30, R(3));
    BL(0x8010D1BCu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + WM_OTHER;
    R(4) = WM_VT;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x8010D1D0u, hle_fn_80019990);
    R(3) = R(30) + WM_NUNCHUK;
    BL(0x8010D1D8u, hle_fn_80018CA0);
    R(3) = R(30) + WM_YOKO;
    BL(0x8010D1E0u, hle_fn_8001A6B0);
    R(3) = R(30) + WM_BATTERY;
    BL(0x8010D1E8u, hle_fn_80015D60);
    R(3) = R(30) + WM_ERRORINFO;
    BL(0x8010D1F0u, hle_fn_80016F70);
    R(3) = WM_VT_STATEMGR_BASE;
    R(9) = VT_STATEIDCHK;
    R(8) = WM_VT_STATEEXEC;
    R(7) = WM_VT_STATEMETHOD;
    NV_R(31, 0);
    gm_set_u32(R(30) + WM_STATE, R(3));
    R(5) = R(30) + 2836;
    R(4) = R(30) + 2832;
    R(3) = R(30) + 2852;
    gm_set_u32(R(30) + 2832, R(9));
    R(6) = WM_ST_WARNING_CHECK;
    gm_set_u32(R(30) + 2836, R(8));
    gm_set_u32(R(30) + 2840, R(7));
    gm_set_u32(R(30) + 2844, R(30));
    gm_set_u32(R(30) + 2848, R(31));
    BL(0x8010D244u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = WM_VT_STATEMGR;
    gm_set_u32(R(30) + WM_STATE, R(3));
    R(3) = R(30);
    gm_set_u32(WM_P_INSTANCE, R(30));
    gm_set_u32(R(30) + WM_STYLE_SEEN, R(31));
    gm_set_u32(R(30) + 2904, R(31));
    gm_set_u32(R(30) + 2908, R(31));
    gm_set_u32(R(30) + 2912, R(31));
    gm_set_u8(WM_P_WARNING_CHECK, R(31));
}
/* 0x8010D290: (by use: the state wrapper's method part's deleting destructor, its vtable's slot 2) */
static void wmgr_stateMethod_dtor(GM_CTX) {
    I2_FN(0x8010D290u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) BL(0x8010D2B8u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x8010D2D0: (by use: the state executor part's deleting destructor) */
static void wmgr_stateExec_dtor(GM_CTX) {
    I2_FN(0x8010D2D0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) BL(0x8010D2F8u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x8010D310: (by use: the state manager base's deleting destructor) */
static void wmgr_stateMgrBase_dtor(GM_CTX) {
    I2_FN(0x8010D310u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8010D344u, hle___dt__15dStateMgrBase_cFv);
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8010D354u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x8010D370: (by use: the state manager's deleting destructor - the wrapper's, + 416 / + 2828) */
static void wmgr_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8010D370u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8010D3A8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8010D3B8u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x8010D3E0: dWarningManager_c::~dWarningManager_c (deleting) */
static void wmgr_dtor(GM_CTX) {
    I2_FN(0x8010D3E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0xB0Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    R(0) = 0;
    gm_set_u32(WM_P_INSTANCE, R(0));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8010D428u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    R(3) = R(30) + WM_ERRORINFO;
    R(4) = -1;
    BL(0x8010D434u, hle_fn_80017170);
    R(3) = R(30) + WM_BATTERY;
    R(4) = -1;
    BL(0x8010D440u, hle_fn_80015F90);
    R(3) = R(30) + WM_YOKO;
    R(4) = -1;
    BL(0x8010D44Cu, hle_fn_8001A8B0);
    R(3) = R(30) + WM_NUNCHUK;
    R(4) = -1;
    BL(0x8010D458u, hle_fn_80018EA0);
    R(3) = R(30) + WM_OTHER;
    R(4) = -1;
    BL(0x8010D464u, hle_fn_80019B90);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8010D470u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8010D480u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}
/* 0x8010D4A0: dWarningManager_c::create */
static void wmgr_create(GM_CTX) {
    I2_FN(0x8010D4A0u);
    NV_R(31, R(3));
    R(3) = R(3) + WM_OTHER;
    BL(0x8010D4BCu, hle_fn_80019C10);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + WM_NUNCHUK;
    BL(0x8010D4D4u, hle_fn_80018F20);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + WM_YOKO;
    BL(0x8010D4ECu, hle_fn_8001A930);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + WM_BATTERY;
    BL(0x8010D504u, hle_fn_80016020);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + WM_ERRORINFO;
    BL(0x8010D51Cu, hle_fn_800171F0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 5;
    R(4) = 0;
    gm_set_u32(R(31) + 2916, R(4));
    R(0) = 1;
    gm_set_u32(R(31) + 2920, R(3));
    gm_set_u32(R(31) + 2924, R(3));
    gm_set_u32(R(31) + 2928, R(3));
    gm_set_u8(R(31) + 2956, R(4));
    gm_set_u8(WM_P_CREATED, R(0));
    gm_set_u8(R(31) + WM_BATTERY_REQ, R(4));
    gm_set_u8(R(31) + WM_B8F, R(4));
    gm_set_u32(R(31) + WM_ERROR_ID, R(4));
    gm_set_u8(R(31) + WM_BUSY, R(4));
    R(4) = gm_u32(RC_MNG_P);
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u32(R(4) + 4);
        R(0) = gm_u32(R(3) + 16);
        gm_set_u32(R(31) + WM_STYLE_SEEN, R(0));
        R(3) = gm_u32(R(4) + 8);
        R(0) = gm_u32(R(3) + 16);
        gm_set_u32(R(31) + 2904, R(0));
        R(3) = gm_u32(R(4) + 12);
        R(0) = gm_u32(R(3) + 16);
        gm_set_u32(R(31) + 2908, R(0));
        R(3) = gm_u32(R(4) + 16);
        R(0) = gm_u32(R(3) + 16);
        gm_set_u32(R(31) + 2912, R(0));
    }
    R(4) = 4;
    R(0) = 0;
    gm_set_u32(R(31) + 2940, R(4));
    R(3) = 1;
    gm_set_u32(R(31) + 2944, R(4));
    gm_set_u32(R(31) + 2948, R(4));
    gm_set_u32(R(31) + 2952, R(4));
    gm_set_u32(R(31) + 2932, R(0));
    gm_set_u32(R(31) + 2936, R(0));
}
/* 0x8010D5E0: dWarningManager_c::execute */
static void wmgr_execute(GM_CTX) {
    I2_FN(0x8010D5E0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + WM_B8F);
    if (CMPS(R(0), 0) != 0) {
        BL(0x8010D604u, hle_fn_8010DB90);
        R(12) = gm_u32(R(31) + WM_STATE);
        R(3) = R(31) + WM_STATE;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x8010D640u);
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(3) + WM_ERROR_REQ);
    if (CMPS(R(0), 0) != 0) {
        BL(0x8010D618u, hle_fn_8010DC80);
        R(12) = gm_u32(R(31) + WM_STATE);
        R(3) = R(31) + WM_STATE;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x8010D640u);
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(3) + WM_BATTERY_REQ);
    if (CMPS(R(0), 0) != 0) BL(0x8010D62Cu, hle_fn_8010D760);
    R(12) = gm_u32(R(31) + WM_STATE);
    R(3) = R(31) + WM_STATE;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTRL(0x8010D640u);
    R(3) = 1;
}
/* 0x8010D660: (the state wrapper's virtual + 16: forwards to its state manager at + 24) */
static void wmgr_sw_v16(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8010D670: dWarningManager_c::draw */
static void wmgr_draw(GM_CTX) {
    I2_FN(0x8010D670u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2920);
    if (CMPS(R(0), 5) != 0) {
        R(3) = R(3) + WM_OTHER;
        BL(0x8010D698u, hle_fn_80019DE0);
        R(3) = R(31) + WM_NUNCHUK;
        BL(0x8010D6A0u, hle_fn_800190F0);
        R(3) = R(31) + WM_YOKO;
        BL(0x8010D6A8u, hle_fn_8001AB00);
        R(3) = R(31) + WM_BATTERY;
        BL(0x8010D6B0u, hle_fn_800162C0);
        R(3) = R(31) + WM_ERRORINFO;
        BL(0x8010D6B8u, hle_fn_80017440);
    }
    R(3) = 1;
}
/* 0x8010D6D0: dWarningManager_c::doDelete */
static void wmgr_doDelete(GM_CTX) {
    I2_FN(0x8010D6D0u);
    NV_R(31, R(3));
    R(3) = R(3) + WM_OTHER;
    BL(0x8010D6ECu, hle_fn_80019E00);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + WM_NUNCHUK;
    BL(0x8010D704u, hle_fn_80019110);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + WM_YOKO;
    BL(0x8010D71Cu, hle_fn_8001AB20);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + WM_BATTERY;
        BL(0x8010D734u, hle_fn_800162E0);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(3) = rotl32(R(0), 1) & 0x1u;
    } else {
        R(3) = 0;
    }
}
/* 0x8010D760: (by use: the low-battery check - the players with a level-1 remote to the battery window, WarningBattery) */
static void wmgr_batteryCheck(GM_CTX) {
    I2_FN(0x8010D760u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, R(3));
    R(3) = gm_u32(WIPE_SOME_P);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTRL(0x8010D78Cu);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 32;
        return;
    }
    R(0) = gm_u32(WM_P_WARNING_FORBID);
    if (CMPS(R(0), 0) != 0) {
        R(11) = sp + 32;
        return;
    }
    NV_R(29, 0);
    NV_R(28, 0);
    NV_R(27, 1);
    NV_R(26, 0);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(26);
        BL(0x8010D7C4u, PlayerEnterCheck__8dGameComFi_800B4710);
        if (CMPS(R(3), 0) == 0) {
            NV_R(29, R(29) + 1);
        } else {
            R(0) = gm_u32(RC_MNG_P);
            R(3) = R(0) + R(30);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 80);
            if (CMPS(R(0), 0) < 0) {
                R(11) = sp + 32;
                return;
            }
            if (CMPS(R(0), 1) <= 0) {
                NV_R(28, R(28) |R(27));
            } else {
                NV_R(29, R(29) + 1);
            }
        }
        NV_R(26, R(26) + 1);
        NV_R(27, rotl32(R(27), 1) & 0xFFFFFFFEu);
        NV_R(30, R(30) + 4);
        if (CMPS(R(26), 4) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    if (CMPS(R(29), 4) < 0) {
        R(4) = R(28);
        R(3) = R(31) + WM_BATTERY;
        BL(0x8010D828u, hle_fn_80016870);
        R(0) = gm_u32(R(31) + 2920);
        R(4) = 3;
        gm_set_u32(R(31) + 2924, R(0));
        R(0) = 1;
        R(3) = R(31) + WM_STATE;
        gm_set_u32(R(31) + 2920, R(4));
        gm_set_u8(WM_P_WARNING_CHECK, R(0));
        R(12) = gm_u32(R(31) + WM_STATE);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        BCTRL(0x8010D854u);
        gm_set_u32(R(31) + 2888, R(3));
        R(3) = R(31) + WM_STATE;
        R(12) = gm_u32(R(31) + WM_STATE);
        R(4) = WM_ST_WARNING_BATTERY;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BCTRL(0x8010D874u);
    }
    R(0) = 0;
    gm_set_u8(R(31) + WM_BATTERY_REQ, R(0));
    R(3) = 0;
    BL(0x8010D884u, _Z8WpadShiti_8016F640);
    R(11) = sp + 32;
}
/* 0x8010D8A0: (the state wrapper's virtual + 40: forwards to its state manager at + 24) */
static void wmgr_sw_v40(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8010D8B0: (the state wrapper's virtual + 24: forwards to its state manager at + 24) */
static void wmgr_sw_v24(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8010D8C0: (by use: controller style 1 for a player - dWarningNunchuk_c opened for it, WarningNunchuk) */
static void wmgr_toNunchuk(GM_CTX) {
    I2_FN(0x8010D8C0u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, 0);
    NV_R(31, PAD_CORE);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(RC_MNG_P);
        R(3) = R(0) + R(30);
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(31) + R(0));
        BL(0x8010D908u, fn_802BC9C0);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 4) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(4) = R(28);
    R(3) = R(27) + 608;
    BL(0x8010D924u, hle_fn_80019360);
    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
    R(4) = PY_PLAYER_TYPE;
    R(3) = gm_u32(R(27) + 1088);
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8010D93Cu, WindowPaneColorSet__8dGameComFPQ34nw4r3lyt6Windowi_800B3C50);
    R(12) = gm_u32(R(27) + WM_STATE);
    R(3) = R(27) + WM_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = WM_ST_WARNING_NUNCHUK;
    ctx->ctr = R(12);
    BCTRL(0x8010D958u);
    R(11) = sp + 32;
}
/* 0x8010D970: (by use: controller style 0 for a player - dWarningYoKo_c opened for it, WarningYoKo) */
static void wmgr_toYoKo(GM_CTX) {
    I2_FN(0x8010D970u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, 0);
    NV_R(31, PAD_CORE);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(RC_MNG_P);
        R(3) = R(0) + R(30);
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(31) + R(0));
        BL(0x8010D9B8u, fn_802BC9C0);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 4) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(4) = R(28);
    R(3) = R(27) + 1100;
    BL(0x8010D9D4u, hle_fn_8001AD70);
    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
    R(4) = PY_PLAYER_TYPE;
    R(3) = gm_u32(R(27) + 1580);
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8010D9ECu, WindowPaneColorSet__8dGameComFPQ34nw4r3lyt6Windowi_800B3C50);
    R(12) = gm_u32(R(27) + WM_STATE);
    R(3) = R(27) + WM_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = WM_ST_WARNING_YOKO;
    ctx->ctr = R(12);
    BCTRL(0x8010DA08u);
    R(11) = sp + 32;
}
/* 0x8010DA20: (by use: controller style 2 for a player - dWarningOther_c opened for it, WarningCaution) */
static void wmgr_toCaution(GM_CTX) {
    I2_FN(0x8010DA20u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, 0);
    NV_R(31, PAD_CORE);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(RC_MNG_P);
        R(3) = R(0) + R(30);
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(31) + R(0));
        BL(0x8010DA68u, fn_802BC9C0);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 4) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(4) = R(28);
    R(3) = R(27) + 116;
    BL(0x8010DA84u, hle_fn_8001A080);
    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
    R(4) = PY_PLAYER_TYPE;
    R(3) = gm_u32(R(27) + 596);
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8010DA9Cu, WindowPaneColorSet__8dGameComFPQ34nw4r3lyt6Windowi_800B3C50);
    R(12) = gm_u32(R(27) + WM_STATE);
    R(3) = R(27) + WM_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = WM_ST_WARNING_CAUTION;
    ctx->ctr = R(12);
    BCTRL(0x8010DAB8u);
    R(11) = sp + 32;
}
/* 0x8010DAD0 */
static void wmgr_0dad0(GM_CTX) {
    I2_FN(0x8010DAD0u);
    R(0) = gm_u32(R(3) + 2916);
    R(3) = gm_u32(GAME_KEY_P);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 28);
    R(0) = R(0) & 0x7F1Fu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(SND_AUDIO_MGR_P);
        R(4) = 129;
        R(5) = 1;
        BL(0x8010DB0Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(3) = 1;
    }
}
/* 0x8010DB30: (by use: the warning closes - WarningExitAnimeEndWait) */
static void wmgr_toExitAnimeEndWait(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 2956, R(0));
    R(12) = gm_u32(R(3) + WM_STATE); R(3) += 2828;
    R(4) = WM_ST_WARNING_EXIT_ANIME_END_WAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8010DB50: (by use: while m_WarningForbid is set, AllWarningEnd) */
static void wmgr_forbidCheck(GM_CTX) {
    I2_FN(0x8010DB50u);
    R(0) = gm_u32(WM_P_WARNING_FORBID);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(4) = 1;
        BL(0x8010DB70u, hle_AllWarningEnd__17dWarningManager_cFb);
        R(3) = 1;
    }
}
/* 0x8010DB90: (by use: setError's flag - the ErrorInfo window for the error ID, WarningSaveError) */
static void wmgr_saveErrorCheck(GM_CTX) {
    I2_FN(0x8010DB90u);
    NV_R(31, R(3));
    R(3) = gm_u32(WIPE_SOME_P);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTRL(0x8010DBB8u);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) return;
    R(0) = gm_u32(WM_P_WARNING_FORBID);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(31) + WM_B09);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 1;
    gm_set_u8(WM_P_WARNING_CHECK, R(0));
    R(3) = 4;
    R(0) = gm_u32(R(31) + WM_ERROR_ID);
    gm_set_u32(R(31) + 2920, R(3));
    if (CMPU(R(0), 8) <= 0) {
        R(3) = WM_JUMPTABLE;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {                     /* (the jump table) */
        case 0x8010DC14u: R(0) = 4; break;
        case 0x8010DC1Cu: R(0) = 1; break;
        case 0x8010DC24u: R(0) = 2; break;
        case 0x8010DC2Cu: R(0) = 6; break;
        case 0x8010DC34u: R(0) = 5; break;
        case 0x8010DC3Cu: R(0) = 3; break;
        case 0x8010DC40u: break;
        default: rt_fatal("8010DB90: jump table target %08X", ctx->ctr); return;
        }
    }
    gm_set_u32(R(31) + 2812, R(0));
    R(4) = WM_ST_WARNING_SAVE_ERROR;
    R(3) = R(31) + WM_STATE;
    R(12) = gm_u32(R(31) + WM_STATE);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTRL(0x8010DC60u);
}
/* 0x8010DC80: (by use: a queued player - the ErrorInfo window for it, WarningError) */
static void wmgr_playerErrorCheck(GM_CTX) {
    I2_FN(0x8010DC80u);
    NV_R(31, R(3));
    R(0) = gm_u16(WARN_GATE);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = gm_u32(WIPE_SOME_P);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTRL(0x8010DCB8u);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) return;
    R(0) = gm_u32(WM_P_WARNING_FORBID);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(31) + WM_B09);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = gm_u32(R(31) + 2936);
    R(0) = 4;
    R(3) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + 1;
    R(3) = R(31) + R(3);
    NV_R(30, gm_u32(R(3) + 2940));
    gm_set_u32(R(3) + 2940, R(0));
    if (CMPS(R(4), 4) >= 0) R(4) = 0;
    cr_cmp_u(ctx, 0, R(30), 0x3u);
    gm_set_u32(R(31) + 2936, R(4));
    if (!CR_BIT(ctx, 1)) {
        R(3) = gm_u32(RC_MNG_P);
        R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3) + 92); R(3) += 92;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        BCTRL(0x8010DD34u);
        R(12) = gm_u32(R(3) + 0);
        R(4) = WM_ERR_QUERY;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x8010DD4Cu);
        if (CMPS(R(3), 0) == 0) {
            gm_set_u32(R(31) + 2804, R(30));
            R(0) = 0;
            R(4) = 4;
            R(3) = R(31) + WM_STATE;
            gm_set_u32(R(31) + 2812, R(0));
            R(0) = 1;
            gm_set_u8(WM_P_WARNING_CHECK, R(0));
            R(6) = gm_u32(R(31) + 2924);
            R(5) = gm_u32(R(31) + 2920);
            R(0) = gm_u32(R(31) + 2888);
            gm_set_u32(R(31) + 2928, R(6));
            gm_set_u32(R(31) + 2924, R(5));
            gm_set_u32(R(31) + 2920, R(4));
            gm_set_u32(R(31) + 2892, R(0));
            R(12) = gm_u32(R(31) + WM_STATE);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            BCTRL(0x8010DDDCu);
            gm_set_u32(R(31) + 2888, R(3));
            BL(0x8010DDE4u, fn_800B4540);
            R(12) = gm_u32(R(31) + WM_STATE);
            R(3) = R(31) + WM_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = WM_ST_WARNING_ERROR;
            ctx->ctr = R(12);
            BCTRL(0x8010DE00u);
            return;
        }
    }
    R(0) = gm_u32(R(31) + 2940);
    if (CMPS(R(0), 4) != 0) return;
    R(0) = gm_u32(R(31) + 2944);
    if (CMPS(R(0), 4) != 0) return;
    R(0) = gm_u32(R(31) + 2948);
    R(3) = R(31) + 8;
    if (CMPS(R(0), 4) != 0) return;
    R(0) = gm_u32(R(3) + 2944);
    if (CMPS(R(0), 4) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + WM_ERROR_REQ, R(0));
    }
}
/* 0x8010DE20: dWarningManager_c::finalizeState_WarningCheck */
static void wmgr_finalizeState_WarningCheck(GM_CTX) {

}
/* 0x8010DE30: dWarningManager_c::executeState_WarningCheck */
static void wmgr_executeState_WarningCheck(GM_CTX) {
    I2_FN(0x8010DE30u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = gm_u16(WARN_GATE);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) == 0) {
        R(11) = sp + 48;
        return;
    }
    R(3) = gm_u32(WIPE_SOME_P);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    BCTRL(0x8010DE68u);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 48;
        return;
    }
    R(0) = gm_u32(WM_P_WARNING_FORBID);
    if (CMPS(R(0), 0) != 0) {
        R(11) = sp + 48;
        return;
    }
    R(0) = gm_u8(R(31) + WM_BUSY);
    if (CMPS(R(0), 0) != 0) {
        R(11) = sp + 48;
        return;
    }
    NV_R(28, gm_u32(INFO_P));
    NV_R(26, R(31));
    NV_R(27, gm_u32(RC_MNG_P));
    NV_R(25, 0);
    NV_R(30, 1);
    for (;;) {
        R(0) = gm_u32(R(28) + 900);
        if (CMPS(R(0), 0) > 0) {
            R(0) = gm_u32(R(26) + WM_STYLE_SEEN);
            R(3) = gm_u32(R(27) + 4);
            NV_R(29, gm_u32(R(3) + 16));
            if (CMPS(R(0), 3) != 0) {
                if ((CMPS(R(29), R(0)) != 0 || CMPS(R(29), 2) == 0) && CMPS(R(29), 3) < 0) {
                    gm_set_u8(R(31) + 2956, R(30));
                    gm_set_u32(R(31) + 2916, R(25));
                    R(0) = gm_u8(WM_P_WARNING_CHECK);
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = gm_u32(SND_AUDIO_MGR_P);
                        R(4) = 127;
                        R(5) = 1;
                        BL(0x8010DF08u, hle_startSystemSe__11SndAudioMgrFUiUl);
                    }
                    gm_set_u8(WM_P_WARNING_CHECK, R(30));
                    if (CMPS(R(29), 0) == 0) {
                        R(0) = rotl32(R(25), 2) & 0xFFFFFFFCu;
                        R(3) = R(31);
                        R(5) = R(31) + R(0);
                        R(4) = R(25);
                        gm_set_u32(R(5) + WM_STYLE_SEEN, R(29));
                        BL(0x8010DF40u, hle_fn_8010D970);
                        R(0) = 2;
                        gm_set_u32(R(31) + 2920, R(0));
                        R(11) = sp + 48;
                        return;
                    }
                    if (CMPS(R(29), 1) == 0) {
                        R(0) = rotl32(R(25), 2) & 0xFFFFFFFCu;
                        R(3) = R(31);
                        R(5) = R(31) + R(0);
                        R(4) = R(25);
                        gm_set_u32(R(5) + WM_STYLE_SEEN, R(29));
                        BL(0x8010DF64u, hle_fn_8010D8C0);
                        R(0) = 1;
                        gm_set_u32(R(31) + 2920, R(0));
                        R(11) = sp + 48;
                        return;
                    }
                    if (CMPS(R(29), 2) == 0) {
                        R(3) = R(31);
                        R(4) = R(25);
                        BL(0x8010DF7Cu, hle_fn_8010DA20);
                        R(0) = 0;
                        gm_set_u32(R(31) + 2920, R(0));
                        R(11) = sp + 48;
                        return;
                    }
                }
            } else {
                gm_set_u32(R(26) + WM_STYLE_SEEN, R(29));
            }
        }
        NV_R(25, R(25) + 1);
        NV_R(27, R(27) + 4);
        NV_R(26, R(26) + 4);
        NV_R(28, R(28) + 4);
        if (CMPS(R(25), 4) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(0) = 0;
    gm_set_u8(WM_P_WARNING_CHECK, R(0));
    R(11) = sp + 48;
}
/* 0x8010DFC0: dWarningManager_c::initializeState_WarningCheck */
static void wmgr_initializeState_WarningCheck(GM_CTX) {

}
/* 0x8010DFD0: dWarningManager_c::finalizeState_WarningCaution */
static void wmgr_finalizeState_WarningCaution(GM_CTX) {

}
/* 0x8010DFE0: dWarningManager_c::executeState_WarningCaution */
static void wmgr_executeState_WarningCaution(GM_CTX) {
    I2_FN(0x8010DFE0u);
    NV_R(30, R(3));
    BL(0x8010DFFCu, hle_fn_8010DB50);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = R(30) + 116;
    BL(0x8010E00Cu, hle_fn_80019D70);
    R(0) = gm_u8(R(30) + 602);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(30) + 2916);
    NV_R(31, 0);
    R(3) = gm_u32(RC_MNG_P);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    gm_set_u8(R(30) + 2956, R(31));
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 16);
    if (CMPS(R(0), 2) != 0) {
        R(3) = R(30);
        BL(0x8010E048u, hle_fn_8010DB30);
        R(0) = gm_u32(R(30) + 2916);
        R(3) = R(30) + 116;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(30) + R(0);
        gm_set_u32(R(4) + WM_STYLE_SEEN, R(31));
        BL(0x8010E060u, hle_fn_8001A0A0);
    }
}
/* 0x8010E080: dWarningManager_c::initializeState_WarningCaution */
static void wmgr_initializeState_WarningCaution(GM_CTX) {

}
/* 0x8010E090: dWarningManager_c::finalizeState_WarningNunchuk */
static void wmgr_finalizeState_WarningNunchuk(GM_CTX) {

}
/* 0x8010E0A0: dWarningManager_c::executeState_WarningNunchuk */
static void wmgr_executeState_WarningNunchuk(GM_CTX) {
    I2_FN(0x8010E0A0u);
    NV_R(31, R(3));
    BL(0x8010E0B8u, hle_fn_8010DB50);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = R(31) + 608;
    BL(0x8010E0C8u, hle_fn_80019080);
    R(0) = gm_u8(R(31) + 1094);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 0;
    gm_set_u8(R(31) + 2956, R(0));
    R(3) = R(31);
    BL(0x8010E0E4u, hle_fn_8010DAD0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x8010E0F4u, hle_fn_8010DB30);
        R(3) = R(31) + 608;
        BL(0x8010E0FCu, hle_fn_80019380);
    }
}
/* 0x8010E110: dWarningManager_c::initializeState_WarningNunchuk */
static void wmgr_initializeState_WarningNunchuk(GM_CTX) {

}
/* 0x8010E120: dWarningManager_c::finalizeState_WarningYoKo */
static void wmgr_finalizeState_WarningYoKo(GM_CTX) {

}
/* 0x8010E130: dWarningManager_c::executeState_WarningYoKo */
static void wmgr_executeState_WarningYoKo(GM_CTX) {
    I2_FN(0x8010E130u);
    NV_R(31, R(3));
    BL(0x8010E148u, hle_fn_8010DB50);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = R(31) + 1100;
    BL(0x8010E158u, hle_fn_8001AA90);
    R(0) = gm_u8(R(31) + 1586);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 0;
    gm_set_u8(R(31) + 2956, R(0));
    R(3) = R(31);
    BL(0x8010E174u, hle_fn_8010DAD0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x8010E184u, hle_fn_8010DB30);
        R(3) = R(31) + 1100;
        BL(0x8010E18Cu, hle_fn_8001AD90);
    }
}
/* 0x8010E1A0: dWarningManager_c::initializeState_WarningYoKo */
static void wmgr_initializeState_WarningYoKo(GM_CTX) {

}
/* 0x8010E1B0: dWarningManager_c::finalizeState_WarningExitAnimeEndWait */
static void wmgr_finalizeState_WarningExitAnimeEndWait(GM_CTX) {

}
/* 0x8010E1C0: dWarningManager_c::executeState_WarningExitAnimeEndWait */
static void wmgr_executeState_WarningExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8010E1C0u);
    NV_R(31, R(3));
    BL(0x8010E1D8u, hle_fn_8010DB50);
    if (CMPS(R(3), 0) != 0) return;
    R(0) = gm_u8(R(31) + 602);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 116;
        BL(0x8010E1F4u, hle_fn_80019D70);
        return;
    }
    R(0) = gm_u8(R(31) + 1094);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + 608;
        BL(0x8010E20Cu, hle_fn_80019080);
        return;
    }
    R(0) = gm_u8(R(31) + 1586);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 5;
        gm_set_u32(R(31) + 2920, R(0));
        R(3) = R(31) + WM_STATE;
        R(12) = gm_u32(R(31) + WM_STATE);
        R(4) = WM_ST_WARNING_CHECK;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BCTRL(0x8010E24Cu);
    } else {
        R(3) = R(31) + 1100;
        BL(0x8010E224u, hle_fn_8001AA90);
    }
}
/* 0x8010E260: dWarningManager_c::initializeState_WarningExitAnimeEndWait */
static void wmgr_initializeState_WarningExitAnimeEndWait(GM_CTX) {

}
/* 0x8010E270: dWarningManager_c::finalizeState_WarningBattery */
static void wmgr_finalizeState_WarningBattery(GM_CTX) {

}
/* 0x8010E280: dWarningManager_c::executeState_WarningBattery */
static void wmgr_executeState_WarningBattery(GM_CTX) {
    I2_FN(0x8010E280u);
    NV_R(31, R(3));
    R(3) = R(3) + WM_BATTERY;
    BL(0x8010E29Cu, hle_fn_80016210);
    R(0) = gm_u8(R(31) + 2237);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(31) + 2924);
        R(0) = 0;
        gm_set_u32(R(31) + 2920, R(3));
        R(3) = R(31) + WM_STATE;
        gm_set_u8(WM_P_WARNING_CHECK, R(0));
        R(12) = gm_u32(R(31) + WM_STATE);
        R(4) = gm_u32(R(31) + 2888);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BCTRL(0x8010E2D0u);
    }
}
/* 0x8010E2F0: dWarningManager_c::initializeState_WarningBattery */
static void wmgr_initializeState_WarningBattery(GM_CTX) {

}
/* 0x8010E300: dWarningManager_c::finalizeState_WarningError */
static void wmgr_finalizeState_WarningError(GM_CTX) {

}
/* 0x8010E310: dWarningManager_c::executeState_WarningError */
static void wmgr_executeState_WarningError(GM_CTX) {
    I2_FN(0x8010E310u);
    NV_R(30, R(3));
    BL(0x8010E32Cu, hle_fn_8010DB50);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = R(30) + WM_ERRORINFO;
    BL(0x8010E33Cu, hle_fn_80017340);
    R(0) = gm_u8(R(30) + WM_B09);
    if (CMPS(R(0), 0) != 0) return;
    R(3) = gm_u32(R(30) + 2924);
    NV_R(31, 0);
    R(0) = gm_u32(R(30) + 2928);
    gm_set_u32(R(30) + 2920, R(3));
    gm_set_u32(R(30) + 2924, R(0));
    gm_set_u8(WM_P_WARNING_CHECK, R(31));
    BL(0x8010E364u, fn_800B45A0);
    R(12) = gm_u32(R(30) + WM_STATE);
    R(3) = R(30) + WM_STATE;
    R(4) = gm_u32(R(30) + 2888);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTRL(0x8010E37Cu);
    R(0) = gm_u32(R(30) + 2892);
    gm_set_u32(R(30) + 2888, R(0));
    R(0) = gm_u32(R(30) + 2940);
    if (CMPS(R(0), 4) != 0) return;
    R(0) = gm_u32(R(30) + 2944);
    if (CMPS(R(0), 4) != 0) return;
    R(0) = gm_u32(R(30) + 2948);
    R(3) = R(30) + 8;
    if (CMPS(R(0), 4) != 0) return;
    R(0) = gm_u32(R(3) + 2944);
    if (CMPS(R(0), 4) == 0) gm_set_u8(R(30) + WM_ERROR_REQ, R(31));
}
/* 0x8010E3E0: dWarningManager_c::initializeState_WarningError */
static void wmgr_initializeState_WarningError(GM_CTX) {

}
/* 0x8010E3F0: dWarningManager_c::finalizeState_WarningSaveError */
static void wmgr_finalizeState_WarningSaveError(GM_CTX) {

}
/* 0x8010E400: dWarningManager_c::executeState_WarningSaveError */
static void wmgr_executeState_WarningSaveError(GM_CTX) {
    I2_FN(0x8010E400u);
    NV_R(31, R(3));
    BL(0x8010E418u, hle_fn_8010DB50);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = R(31) + WM_ERRORINFO;
    BL(0x8010E428u, hle_fn_80017340);
    R(0) = gm_u8(R(31) + WM_B09);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        gm_set_u8(WM_P_WARNING_CHECK, R(3));
        R(0) = 5;
        gm_set_u8(R(31) + WM_B8F, R(3));
        R(3) = R(31) + WM_STATE;
        R(4) = WM_ST_WARNING_CHECK;
        gm_set_u32(R(31) + 2920, R(0));
        R(12) = gm_u32(R(31) + WM_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BCTRL(0x8010E464u);
    }
}
/* 0x8010E480: dWarningManager_c::initializeState_WarningSaveError */
static void wmgr_initializeState_WarningSaveError(GM_CTX) {

}
/* 0x8010E490: dWarningManager_c::AllWarningEnd(bool) */
static void wmgr_AllWarningEnd(GM_CTX) {
    I2_FN(0x8010E490u);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 2932, R(0));
    gm_set_u32(R(3) + 2936, R(0));
    gm_set_u8(WM_P_WARNING_CHECK, R(0));
    if (CMPS(R(4), 0) == 0) gm_set_u32(WM_P_WARNING_FORBID, R(0));
    R(0) = gm_u8(R(3) + 601);
    R(4) = 4;
    R(6) = 0;
    R(5) = 5;
    gm_set_u8(R(3) + WM_BATTERY_REQ, R(6));
    gm_set_u8(R(3) + WM_ERROR_REQ, R(6));
    gm_set_u8(R(3) + WM_BUSY, R(6));
    gm_set_u32(R(3) + 2920, R(5));
    gm_set_u32(R(3) + 2924, R(5));
    gm_set_u32(R(3) + 2928, R(5));
    gm_set_u32(R(3) + 2940, R(4));
    gm_set_u32(R(3) + 2944, R(4));
    gm_set_u32(R(3) + 2948, R(4));
    gm_set_u32(R(3) + 2952, R(4));
    if (CMPS(R(0), 0) != 0) {
        gm_set_u8(R(3) + 601, R(6));
        R(4) = OTH_ST_START_WAIT;
        R(12) = gm_u32(R(3) + 528); R(3) += 528;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BCTRL(0x8010E51Cu);
    }
    R(0) = gm_u8(R(31) + 1093);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 1093, R(0));
        R(3) = R(31) + 1020;
        R(12) = gm_u32(R(31) + 1020);
        R(4) = NUN_ST_START_WAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BCTRL(0x8010E54Cu);
    }
    R(0) = gm_u8(R(31) + 1585);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 1585, R(0));
        R(3) = R(31) + 1512;
        R(12) = gm_u32(R(31) + 1512);
        R(4) = YOKO_ST_START_WAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        BCTRL(0x8010E57Cu);
    }
    R(0) = gm_u8(R(31) + 2237);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        R(0) = 1;
        gm_set_u8(R(31) + 2237, R(3));
        gm_set_u8(R(31) + 2242, R(0));
    }
    R(0) = gm_u8(R(31) + WM_B09);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        R(0) = 1;
        gm_set_u8(R(31) + WM_B09, R(3));
        R(3) = R(31) + WM_ERRORINFO;
        gm_set_u8(R(31) + 2826, R(0));
        BL(0x8010E5BCu, hle_fn_80017340);
    }
    R(0) = 0;
    gm_set_u8(R(31) + WM_B8F, R(0));
    R(3) = R(31) + WM_STATE;
    gm_set_u32(R(31) + WM_ERROR_ID, R(0));
    R(4) = WM_ST_WARNING_CHECK;
    R(12) = gm_u32(R(31) + WM_STATE);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    BCTRL(0x8010E5E4u);
}
/* 0x8010E600: (by use: queues a player for the ErrorInfo window) */
static void wmgr_queuePlayerError(GM_CTX) {
    I2_FN(0x8010E600u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x8010E624u, PlayerEnterCheck__8dGameComFi_800B4710);
    if (CMPS(R(3), 0) == 0) return;
    R(4) = gm_u32(R(30) + 2932);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + 1;
    R(3) = R(30) + R(0);
    gm_set_u32(R(3) + 2940, R(31));
    if (CMPS(R(4), 4) >= 0) R(4) = 0;
    R(0) = 1;
    gm_set_u32(R(30) + 2932, R(4));
    gm_set_u8(R(30) + WM_ERROR_REQ, R(0));
}
/* 0x8010E670: (the state executor factory's build: the executor (+ 4) for a state ID whose virtual + 12 says it is valid) */
static void wmgr_sf_build(GM_CTX) {
    I2_FN(0x8010E670u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTRL(0x8010E6A0u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    }
}
/* 0x8010E6D0: (the state executor factory's dispose: clears the caller's pointer) */
static void wmgr_sf_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}
/* 0x8010E6E0: (the state method executor's call: the state ID (+ 8)'s virtual + 40 on the owner (+ 4)) */
static void wmgr_sx_v40(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8010E700: (the state method executor's call: the state ID (+ 8)'s virtual + 44 on the owner (+ 4)) */
static void wmgr_sx_v44(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8010E720: (the state method executor's call: the state ID (+ 8)'s virtual + 48 on the owner (+ 4)) */
static void wmgr_sx_v48(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8010E740: (the state wrapper's virtual + 12: forwards to its state manager at + 24) */
static void wmgr_sw_v12(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8010E750: (the state wrapper's virtual + 20: forwards to its state manager at + 24) */
static void wmgr_sw_v20(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8010E760: (the state wrapper's virtual + 28: forwards to its state manager at + 24) */
static void wmgr_sw_v28(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8010E770: (the state wrapper's virtual + 32: forwards to its state manager at + 24) */
static void wmgr_sw_v32(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8010E780: (the state wrapper's virtual + 36: forwards to its state manager at + 24) */
static void wmgr_sw_v36(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8010E790: (the state wrapper's virtual + 44: forwards to its state manager at + 24) */
static void wmgr_sw_v44(GM_CTX) {
    R(12) = gm_u32(R(3) + 24); R(3) += 24;
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    BCTR();
}
/* 0x8010E830: (the unit's static init: the state IDs) */
static void wmgr_sinit(GM_CTX) {
    I2_FN(0x8010E830u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    R(0) = gm_u8(WM_DATA_DONE);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    NV_R(28, WM_ST_AREA);
    NV_R(29, WM_DATA);
    if (CR_BIT(ctx, 2)) {
        LFS(1, KF_0_6);
        R(3) = R(29);
        LFS(0, KF_0_75);
        R(0) = 1;
        STFS(R(29) + 0, 1);
        STFS(R(3) + 4, 0);
        gm_set_u8(WM_DATA_DONE, R(0));
    }
    R(3) = R(29) + 408;
    R(6) = R(29) + 420;
    R(5) = R(29) + 432;
    NV_R(27, gm_u32(R(29) + 408));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 696;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 16;
    R(10) = gm_u32(R(29) + 420);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 432);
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
    BL(0x8010E8DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, WM_VT_STATEID);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x80110000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(31) - 4480;
    R(10) = gm_u32(sp + 272);
    R(5) = R(28);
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
    BL(0x8010E944u, __register_global_object_802DC780);
    R(3) = R(29) + 444;
    R(6) = R(29) + 456;
    R(5) = R(29) + 468;
    NV_R(27, gm_u32(R(29) + 444));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 736;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 456);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 468);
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
    BL(0x8010E9A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 4480;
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
    BL(0x8010EA00u, __register_global_object_802DC780);
    R(3) = R(29) + 480;
    R(6) = R(29) + 492;
    R(5) = R(29) + 504;
    NV_R(27, gm_u32(R(29) + 480));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 780;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 492);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 504);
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
    BL(0x8010EA60u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 4480;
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
    BL(0x8010EABCu, __register_global_object_802DC780);
    R(3) = R(29) + 516;
    R(6) = R(29) + 528;
    R(5) = R(29) + 540;
    NV_R(27, gm_u32(R(29) + 516));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 824;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 528);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 540);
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
    BL(0x8010EB1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 4480;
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
    BL(0x8010EB78u, __register_global_object_802DC780);
    R(3) = R(29) + 552;
    R(6) = R(29) + 564;
    R(5) = R(29) + 576;
    NV_R(27, gm_u32(R(29) + 552));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 864;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 564);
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
    BL(0x8010EBD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 4480;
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
    BL(0x8010EC34u, __register_global_object_802DC780);
    R(3) = R(29) + 588;
    R(6) = R(29) + 600;
    R(5) = R(29) + 612;
    NV_R(27, gm_u32(R(29) + 588));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 916;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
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
    BL(0x8010EC94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 4480;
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
    BL(0x8010ECF0u, __register_global_object_802DC780);
    R(3) = R(29) + 624;
    R(6) = R(29) + 636;
    R(5) = R(29) + 648;
    NV_R(27, gm_u32(R(29) + 624));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 960;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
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
    BL(0x8010ED50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 4480;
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
    BL(0x8010EDACu, __register_global_object_802DC780);
    R(3) = R(29) + 660;
    R(6) = R(29) + 672;
    R(5) = R(29) + 684;
    NV_R(27, gm_u32(R(29) + 660));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1000;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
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
    BL(0x8010EE0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 4480;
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
    BL(0x8010EE68u, __register_global_object_802DC780);
    R(11) = sp + 320;
}

/* ================================================================== dWiiStrap_c (0x8010EF70-0x8010F3F0) */
/* 0x8010EF70: (WII_STRAP's build: new dWiiStrap_c) */
static void strap_build(GM_CTX) {
    I2_FN(0x8010EF70u);
    R(3) = 524;
    BL(0x8010EF84u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) BL(0x8010EF90u, hle_fn_8010EFA0);
}
/* 0x8010EFA0: dWiiStrap_c::dWiiStrap_c */
static void strap_ctor(GM_CTX) {
    I2_FN(0x8010EFA0u);
    NV_R(31, R(3));
    BL(0x8010EFB8u, __ct__7dBase_cFv_8006C420);
    R(3) = R(31) + 112;
    R(4) = STRAP_VT;
    gm_set_u32(R(31) + 96, R(4));
    BL(0x8010EFCCu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 520, R(0));
    R(3) = R(31);
}
/* 0x8010EFF0: dWiiStrap_c::~dWiiStrap_c (deleting) */
static void strap_dtor(GM_CTX) {
    I2_FN(0x8010EFF0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 112;
    BL(0x8010F020u, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8010F02Cu, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8010F03Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}
/* 0x8010F060: dWiiStrap_c::create */
static void strap_create(GM_CTX) {
    I2_FN(0x8010F060u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 520);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8010F08Cu, hle_fn_8010F0C0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 520, R(0));
        R(3) = 1;
        gm_set_u8(R(31) + 521, R(0));
    } else {
        R(3) = 0;
    }
}
/* 0x8010F0C0: dWiiStrap_c::createLayout */
static void strap_createLayout(GM_CTX) {
    I2_FN(0x8010F0C0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, STRAP_DATA);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 520);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(4) = R(31) + 192;
    R(5) = 2;
    R(6) = 1;
    R(3) = R(3) + 112;
    BL(0x8010F108u, hle_fn_800C8BB0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = sp + 8;
    R(4) = 0;
    R(5) = 100;
    BL(0x8010F128u, memset_800046B4);
    R(3) = sp + 8;
    R(4) = R(31) + 216;
    R(5) = 99;
    BL(0x8010F138u, strncat_802E1A68);
    BL(0x8010F13Cu, GetLanguageHBM__8dGameComFv_800B4610);
    R(0) = R(3) & 0xFFu;
    if (CMPS(R(0), 3) == 0) {
        R(3) = sp + 8;
        R(4) = STR_FRAUS;
        R(5) = 99;
        BL(0x8010F18Cu, strncat_802E1A68);
    } else {
        if (CMPS(R(0), 2) == 0) {
            R(3) = sp + 8;
            R(4) = R(31) + 228;
            R(5) = 99;
            BL(0x8010F1A0u, strncat_802E1A68);
        } else {
            if (CMPS(R(0), 5) == 0) {
                R(3) = sp + 8;
                R(4) = R(31) + 240;
                R(5) = 99;
                BL(0x8010F1B4u, strncat_802E1A68);
            } else {
                if (CMPS(R(0), 4) == 0) {
                    R(3) = sp + 8;
                    R(4) = STR_SPAUS;
                    R(5) = 99;
                    BL(0x8010F1C8u, strncat_802E1A68);
                } else {
                    if (CMPS(R(0), 6) == 0) {
                        R(3) = sp + 8;
                        R(4) = R(31) + 252;
                        R(5) = 99;
                        BL(0x8010F1DCu, strncat_802E1A68);
                    } else {
                        R(3) = sp + 8;
                        R(4) = STR_ENGUS;
                        R(5) = 99;
                        BL(0x8010F178u, strncat_802E1A68);
                    }
                }
            }
        }
    }
    R(3) = sp + 8;
    R(4) = STR_BRLYT;
    R(5) = 99;
    BL(0x8010F1ECu, strncat_802E1A68);
    R(12) = gm_u32(R(30) + 120);
    R(3) = R(30) + 112;
    R(4) = sp + 8;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    BCTRL(0x8010F208u);
    BL(0x8010F20Cu, GetLanguageHBM__8dGameComFv_800B4610);
    R(0) = R(3) & 0xFFu;
    if (CMPS(R(0), 3) == 0) {
        R(3) = R(30) + 112;
        R(4) = S_WIISTRAP_FRAUS_ROOP_BRLAN;
        R(5) = 1;
        BL(0x8010F25Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + 112;
        R(4) = STRAP_GROUP_NAMES;
        R(5) = STRAP_GROUP_IDS;
        R(6) = 1;
        BL(0x8010F2C0u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + 112;
        R(4) = 0;
        BL(0x8010F2CCu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        R(3) = 1;
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        R(3) = R(30) + 112;
        R(4) = S_WIISTRAP_GEREU_00_ROOP_BRLAN;
        R(5) = 1;
        BL(0x8010F270u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + 112;
        R(4) = STRAP_GROUP_NAMES;
        R(5) = STRAP_GROUP_IDS;
        R(6) = 1;
        BL(0x8010F2C0u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + 112;
        R(4) = 0;
        BL(0x8010F2CCu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        R(3) = 1;
        return;
    }
    if (CMPS(R(0), 5) == 0) {
        R(3) = R(30) + 112;
        R(4) = S_WIISTRAP_ITAEU_00_ROOP_BRLAN;
        R(5) = 1;
        BL(0x8010F284u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + 112;
        R(4) = STRAP_GROUP_NAMES;
        R(5) = STRAP_GROUP_IDS;
        R(6) = 1;
        BL(0x8010F2C0u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + 112;
        R(4) = 0;
        BL(0x8010F2CCu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        R(3) = 1;
        return;
    }
    if (CMPS(R(0), 4) == 0) {
        R(3) = R(30) + 112;
        R(4) = S_WIISTRAP_SPAUS_ROOP_BRLAN;
        R(5) = 1;
        BL(0x8010F298u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + 112;
        R(4) = STRAP_GROUP_NAMES;
        R(5) = STRAP_GROUP_IDS;
        R(6) = 1;
        BL(0x8010F2C0u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + 112;
        R(4) = 0;
        BL(0x8010F2CCu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        R(3) = 1;
        return;
    }
    if (CMPS(R(0), 6) == 0) {
        R(3) = R(30) + 112;
        R(4) = S_WIISTRAP_NEDEU_00_ROOP_BRLAN;
        R(5) = 1;
        BL(0x8010F2ACu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
    } else {
        R(3) = R(30) + 112;
        R(4) = S_WIISTRAP_ENGUS_ROOP_BRLAN;
        R(5) = 1;
        BL(0x8010F248u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
    }
    R(3) = R(30) + 112;
    R(4) = STRAP_GROUP_NAMES;
    R(5) = STRAP_GROUP_IDS;
    R(6) = 1;
    BL(0x8010F2C0u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
    R(3) = R(30) + 112;
    R(4) = 0;
    BL(0x8010F2CCu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    R(3) = 1;
}
/* 0x8010F2F0: dWiiStrap_c::preExecute */
static void strap_preExecute(GM_CTX) {
    I2_FN(0x8010F2F0u);
    BL(0x8010F300u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(WIPE_SOME_P);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x8010F324u);
        R(0) = R(3) - 1;
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    } else {
        R(3) = 0;
    }
}
/* 0x8010F340: dWiiStrap_c::execute */
static void strap_execute(GM_CTX) {
    I2_FN(0x8010F340u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 520);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(3) + 521);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 112;
        BL(0x8010F374u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 120);
        R(3) = R(31) + 112;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x8010F388u);
    }
    R(3) = 1;
}
/* 0x8010F3A0: dWiiStrap_c::draw */
static void strap_draw(GM_CTX) {
    I2_FN(0x8010F3A0u);
    R(0) = gm_u8(R(3) + 520);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(3) + 521);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 112;
        BL(0x8010F3CCu, hle_fn_80006EA0);
    }
    R(3) = 1;
}
/* 0x8010F3E0: dWiiStrap_c::doDelete */
static void strap_doDelete(GM_CTX) {
    R(3) = R(3) + 112;
    hle_free__Q23m2d13EmbedLayout_cFv(GM_PASS);
}

/* ================================================================== CURSOR (m2d::Simple_c) (0x8010F3F0-0x8010F860) */
/* 0x8010F3F0: (CURSOR's build: new, the base, m2d::Simple_c and its eight cursor layouts) */
static void cur_build(GM_CTX) {
    I2_FN(0x8010F3F0u);
    R(3) = 1548;
    BL(0x8010F408u, hle_AllocateMemoryBlock);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        BL(0x8010F418u, __ct__7dBase_cFv_8006C420);
        R(3) = R(31) + 112;
        R(4) = CUR_VT;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8010F42Cu, fn_80006AA0);
        R(3) = R(31) + 324;
        R(6) = 152;
        R(4) = 0x801638E0u;
        R(5) = 0x8010F470u;
        R(7) = 8;
        BL(0x8010F44Cu, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}
/* 0x8010F470: m2d::Simple_c::~Simple_c (__dt__Q23m2d8Simple_cFv) */
static void cur_Simple_dtor(GM_CTX) {
    I2_FN(0x8010F470u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 48;
    BL(0x8010F4A0u, hle___dt__Q34nw4r3lyt8DrawInfoFv);
    { uint32_t a_ = R(30); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8010F4B0u, hle___dt__Q34nw4r3lyt6LayoutFv);
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8010F4C0u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}
/* 0x8010F4E0: (CURSOR's create) */
static void cur_create(GM_CTX) {
    I2_FN(0x8010F4E0u);
    const gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(25, R(3));
    R(4) = CUR_ARC;
    R(3) = R(3) + 112;
    BL(0x8010F508u, fn_80006BE0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        R(11) = sp + 48;
        return;
    }
    NV_R(29, R(25));
    NV_R(28, CUR_LYT_NAMES);
    NV_R(27, R(25) + 324);
    NV_R(30, R(25) + 112);
    NV_R(26, 0);
    NV_R(31, 153);
    for (;;) {
        gm_set_u32(R(29) + 456, R(30));
        R(3) = R(27);
        R(4) = gm_u32(R(28) + 0);
        R(5) = 0;
        R(12) = gm_u32(R(27) + 8);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        BCTRL(0x8010F554u);
        gm_set_u8(R(29) + 336, R(31));
        R(3) = R(27);
        R(12) = gm_u32(R(27) + 8);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x8010F56Cu);
        NV_R(26, R(26) + 1);
        NV_R(28, R(28) + 4);
        NV_R(27, R(27) + 152);
        NV_R(29, R(29) + 152);
        if (CMPS(R(26), 8) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(25);
    R(4) = 0;
    BL(0x8010F590u, hle_fn_8010F7A0);
    gm_set_u32(CUR_P_INSTANCE, R(25));
    R(0) = 0;
    R(3) = 1;
    gm_set_u32(R(25) + 1544, R(0));
    R(11) = sp + 48;
}
/* 0x8010F5C0: (CURSOR's doDelete) */
static void cur_doDelete(GM_CTX) {
    I2_FN(0x8010F5C0u);
    R(3) = R(3) + 112;
    BL(0x8010F5D4u, fn_80006BF0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u32(CUR_P_INSTANCE, R(0));
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x8010F600: (CURSOR's execute) */
static void cur_execute(GM_CTX) {
    I2_FN(0x8010F600u);
    const gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, gm_u8(CUR_S_FLAG));
    R(3) = gm_u32(PAD_CURRENT_CORE);
    BL(0x8010F62Cu, hle_fn_802BC8F0);
    if (CMPS(R(3), 0) <= 0) {
        NV_R(30, 1);
    } else {
        R(3) = gm_u32(CUR_P_POINTER);
        LFS(0, KF_M304);
        LFS(2, R(3) + 8);
        LFS(1, R(3) + 12);
        cr_fcmp(ctx, 0, F(2), F(0));
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        if (CR_BIT(ctx, 0)) NV_R(30, 1);
        LFS(1, sp + 8);
        LFS(0, KF_304);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) NV_R(30, 1);
        LFS(1, sp + 12);
        LFS(0, KF_M228);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) NV_R(30, 1);
        LFS(1, sp + 12);
        LFS(0, KF_228);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) NV_R(30, 1);
        LFS(1, sp + 8);
        R(3) = CUR_S_POS;
        LFS(0, sp + 12);
        STFS(CUR_S_POS, 1);
        STFS(R(3) + 4, 0);
    }
    if (CMPS(R(30), 0) == 0) {
        R(0) = 255;
        gm_set_u8(CUR_S_FLAG, R(0));
    } else {
        R(3) = gm_u8(CUR_S_FLAG);
        if (CMPS(R(3), 0) != 0) {
            cr_cmp_u(ctx, 0, R(3), 0xAu);
            if (!CR_BIT(ctx, 1)) {
                R(0) = 0;
                gm_set_u8(CUR_S_FLAG, R(0));
            } else {
                R(0) = R(3) - 10;
                gm_set_u8(CUR_S_FLAG, R(0));
            }
        }
    }
    R(4) = gm_u8(CUR_S_FLAG);
    cr_cmp_u(ctx, 0, R(31), R(4));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29) + 324;
        BL(0x8010F700u, fn_80006870);
        R(4) = gm_u8(CUR_S_FLAG);
        R(3) = R(29) + 476;
        BL(0x8010F70Cu, fn_80006870);
    }
    R(3) = 1;
}
/* 0x8010F730: (CURSOR's draw) */
static void cur_draw(GM_CTX) {
    I2_FN(0x8010F730u);
    NV_R(31, R(3));
    R(0) = gm_u8(CUR_S_FLAG);
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(3) + 1540);
        R(4) = CUR_S_POS;
        LFS(0, CUR_S_POS);
        STFS(R(5) + 136, 0);
        LFS(0, R(4) + 4);
        STFS(R(5) + 140, 0);
        R(3) = gm_u32(R(3) + 1540);
        R(12) = gm_u32(R(3) + 8);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        BCTRL(0x8010F77Cu);
        R(3) = gm_u32(R(31) + 1540);
        BL(0x8010F784u, hle_scheduleForDrawing__Q23m2d6Base_cFv);
    }
    R(3) = 1;
}
/* 0x8010F7A0: (by use: the current cursor layout, + 1540 = the r4-th of the eight) */
static void cur_select(GM_CTX) {
    R(0) = (uint32_t)((int32_t)R(4) * 152);
    R(4) = R(3) + R(0);
    R(0) = R(4) + 324;
    gm_set_u32(R(3) + 1540, R(0));
}
/* 0x8010F7C0: (CURSOR's deleting destructor) */
static void cur_dtor(GM_CTX) {
    I2_FN(0x8010F7C0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        return;
    }
    R(5) = 152;
    R(4) = 0x8010F470u;
    R(6) = 8;
    R(3) = R(3) + 324;
    BL(0x8010F7FCu, __destroy_arr_802DCA98);
    R(3) = R(30) + 112;
    R(4) = -1;
    BL(0x8010F808u, fn_80006AF0);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8010F814u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8010F824u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}
/* 0x8010F840: (the unit's static init: two floats at 0x8042A2F0) */
static void cur_sinit(GM_CTX) {
    LFS(0, KF_0_B);
    R(3) = CUR_S_POS;
    STFS(CUR_S_POS, 0);
    STFS(R(3) + 4, 0);
}

/* ================================================================== RT_TEST_WARN (a directed test)
   RT_TEST_WARN="frame:kind[:a[:b]][;...]" raises the warnings, which the PC never does by itself,
   at those frames, just before dWarningManager_c::execute (in the native and the PowerPC runs
   alike: the hle entry below runs it first), the registers put back. Inert without the variable.
     b[:mask]          the battery check: the players' remotes in mask (default 1) report level 1,
                       and the manager's battery request (+ 2957) is set
     e[:id]            dWarningManager_c::setError(id) (+ 2959, + 2896): the save-error window
     p[:player]        the remote check of a player (fn_8010E600: queued for the error window)
     s:player:style    player's controller style becomes style (0 / 1 / 2) and the manager's last
                       seen style something else: the caution, Nunchuk or sideways (YoKo) window
     n[:player] / y[:player] / c[:player]
                       the manager's own openers (wmgr_toNunchuk / wmgr_toYoKo / wmgr_toCaution): the
                       Nunchuk, sideways (YoKo) or other-controller window for that player, whatever
                       the check would decide
     x                 dWarningManager_c::AllWarningEnd(true) */
#define RC_STYLE            16          /* int: the controller style (by use) */
#define RC_BATTERY          80          /* int: the battery level (by use) */
static void warn_test(GM_CTX) {
    static const char *e RT_LOCAL; static int init RT_LOCAL, next RT_LOCAL;
    if (!init) { init = 1; e = getenv("RT_TEST_WARN"); if (e) rt_log("test", "RT_TEST_WARN=%s", e); }
    if (!e) return;
    const gptr mgr = R(3);
    const char *q = e; int k = 0;
    while (*q) {
        unsigned long long f; char kind; int a = -1, b = -1, n = 0;
        if (sscanf(q, "%llu:%c%n", &f, &kind, &n) != 2) return;
        q += n;
        if (*q == ':') { a = (int)strtol(q + 1, (char **)&q, 0); }
        if (*q == ':') { b = (int)strtol(q + 1, (char **)&q, 0); }
        if (*q == ';') q++;
        if (k++ != next || g_frames_presented < f) continue;
        const ppc_context keep = *ctx;
        const gptr rc = gm_u32(RC_MNG_P);
        switch (kind) {
        case 'b':
            for (int p = 0; p < 4; p++)
                if ((a < 0 ? 1 : a) >> p & 1) gm_set_u32(gm_u32(rc + 4 + 4 * p) + RC_BATTERY, 1);
            gm_set_u8(mgr + WM_BATTERY_REQ, 1);
            break;
        case 'e': gm_set_u8(mgr + WM_B8F, 1); gm_set_u32(mgr + WM_ERROR_ID, (uint32_t)(a < 0 ? 0 : a)); break;
        case 'p': GM_CALL(0x8010E600u, 2, mgr, (uint32_t)(a < 0 ? 0 : a)); break;
        case 's':
            if (a < 0 || a > 3 || b < 0) break;
            gm_set_u32(gm_u32(rc + 4 + 4 * a) + RC_STYLE, (uint32_t)b);
            gm_set_u32(mgr + WM_STYLE_SEEN + 4 * a, (uint32_t)(b == 0 ? 1 : 0));
            break;
        case 'n': GM_CALL(0x8010D8C0u, 2, mgr, (uint32_t)(a < 0 ? 0 : a)); break;
        case 'y': GM_CALL(0x8010D970u, 2, mgr, (uint32_t)(a < 0 ? 0 : a)); break;
        case 'c': GM_CALL(0x8010DA20u, 2, mgr, (uint32_t)(a < 0 ? 0 : a)); break;
        case 'x': GM_CALL(0x8010E490u, 2, mgr, 1u); break;
        default: break;
        }
        *ctx = keep; next++;
        rt_log("test", "RT_TEST_WARN %c %d %d at frame %llu", kind, a, b, (unsigned long long)g_frames_presented);
        return;
    }
}

/* ================================================================== the entry points */
#define A(i) GM_ARG(i)
GM_HLE_INT (fn_80015D60, A(0), 676) { bat_ctor(GM_PASS); }
GM_HLE_INT (__ct__7mVec3_cFv, A(0), 676) { mVec3_ct(GM_PASS); }
GM_HLE_INT (fn_80015E40, A(0), 676) { bat_stateMethod_dtor(GM_PASS); }
GM_HLE_INT (fn_80015E80, A(0), 676) { bat_stateExec_dtor(GM_PASS); }
GM_HLE_INT (fn_80015EC0, A(0), 676) { bat_stateMgrBase_dtor(GM_PASS); }
GM_HLE_INT (fn_80015F20, A(0), 676) { bat_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_80015F90, A(0), 676) { bat_dtor(GM_PASS); }
GM_HLE_INT (fn_80016020, A(0), 676) { bat_createLayout(GM_PASS); }
GM_HLE_INT (fn_80016210, A(0), 676) { bat_execute(GM_PASS); }
GM_HLE_INT (fn_800162A0, A(0), 676) { bat_sw_v24(GM_PASS); }
GM_HLE_INT (fn_800162B0, A(0), 676) { bat_sw_v16(GM_PASS); }
GM_HLE_INT (fn_800162C0, A(0), 676) { bat_draw(GM_PASS); }
GM_HLE_INT (fn_800162E0, A(0), 676) { bat_doDelete(GM_PASS); }
GM_HLE_INT (fn_800162F0, A(0), 676) { bat_finalizeState_DispWait(GM_PASS); }
GM_HLE_INT (fn_80016300, A(0), 676) { bat_executeState_DispWait(GM_PASS); }
GM_HLE_INT (fn_800163E0, A(0), 676) { bat_initializeState_DispWait(GM_PASS); }
GM_HLE_INT (fn_800163F0, A(0), 676) { bat_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80016430, A(0), 676) { bat_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80016690, A(0), 676) { bat_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_800166A0, A(0), 676) { bat_finalizeState_LowBatteryAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_800166B0, A(0), 676) { bat_executeState_LowBatteryAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80016750, A(0), 676) { bat_initializeState_LowBatteryAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80016760, A(0), 676) { bat_finalizeState_DispEndWait(GM_PASS); }
GM_HLE_INT (fn_80016770, A(0), 676) { bat_executeState_DispEndWait(GM_PASS); }
GM_HLE_INT (fn_800167A0, A(0), 676) { bat_initializeState_DispEndWait(GM_PASS); }
GM_HLE_INT (fn_800167B0, A(0), 676) { bat_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_800167F0, A(0), 676) { bat_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80016860, A(0), 676) { bat_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80016870, A(0), 676) { bat_setPlayers(GM_PASS); }
GM_HLE_INT (fn_800168B0, A(0), 676) { bat_sf_build(GM_PASS); }
GM_HLE_INT (fn_80016910, A(0), 676) { bat_sf_dispose(GM_PASS); }
GM_HLE_INT (fn_80016920, A(0), 676) { bat_sx_v40(GM_PASS); }
GM_HLE_INT (fn_80016940, A(0), 676) { bat_sx_v44(GM_PASS); }
GM_HLE_INT (fn_80016960, A(0), 676) { bat_sx_v48(GM_PASS); }
GM_HLE_INT (fn_80016980, A(0), 676) { bat_sw_v12(GM_PASS); }
GM_HLE_INT (fn_80016990, A(0), 676) { bat_sw_v20(GM_PASS); }
GM_HLE_INT (fn_800169A0, A(0), 676) { bat_sw_v28(GM_PASS); }
GM_HLE_INT (fn_800169B0, A(0), 676) { bat_sw_v32(GM_PASS); }
GM_HLE_INT (fn_800169C0, A(0), 676) { bat_sw_v36(GM_PASS); }
GM_HLE_INT (fn_800169D0, A(0), 676) { bat_sw_v40(GM_PASS); }
GM_HLE_INT (fn_800169E0, A(0), 676) { bat_sw_v44(GM_PASS); }
GM_HLE_INT (fn_80016A80, A(0), 676) { bat_sinit(GM_PASS); }
GM_HLE_INT (fn_80016F70, A(0), 560) { err_ctor(GM_PASS); }
GM_HLE_INT (fn_80017020, A(0), 560) { err_stateMethod_dtor(GM_PASS); }
GM_HLE_INT (fn_80017060, A(0), 560) { err_stateExec_dtor(GM_PASS); }
GM_HLE_INT (fn_800170A0, A(0), 560) { err_stateMgrBase_dtor(GM_PASS); }
GM_HLE_INT (fn_80017100, A(0), 560) { err_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_80017170, A(0), 560) { err_dtor(GM_PASS); }
GM_HLE_INT (fn_800171F0, A(0), 560) { err_createLayout(GM_PASS); }
GM_HLE_INT (fn_80017340, A(0), 560) { err_execute(GM_PASS); }
GM_HLE_INT (fn_80017420, A(0), 560) { err_sw_v24(GM_PASS); }
GM_HLE_INT (fn_80017430, A(0), 560) { err_sw_v16(GM_PASS); }
GM_HLE_INT (fn_80017440, A(0), 560) { err_draw(GM_PASS); }
GM_HLE_INT (fn_80017460, A(0), 560) { err_finalizeState_DispWait(GM_PASS); }
GM_HLE_INT (fn_80017470, A(0), 560) { err_executeState_DispWait(GM_PASS); }
GM_HLE_INT (fn_800174B0, A(0), 560) { err_initializeState_DispWait(GM_PASS); }
GM_HLE_INT (fn_800174C0, A(0), 560) { err_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_800175C0, A(0), 560) { err_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80017620, A(0), 560) { err_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80017630, A(0), 560) { err_finalizeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80017910, A(0), 560) { err_executeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_800179E0, A(0), 560) { err_initializeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80017A10, A(0), 560) { err_finalizeState_ButtonChange(GM_PASS); }
GM_HLE_INT (fn_80017A90, A(0), 560) { err_executeState_ButtonChange(GM_PASS); }
GM_HLE_INT (fn_80017B10, A(0), 560) { err_initializeState_ButtonChange(GM_PASS); }
GM_HLE_INT (fn_80017B20, A(0), 560) { err_finalizeState_ButtonSelect(GM_PASS); }
GM_HLE_INT (fn_80017BB0, A(0), 560) { err_executeState_ButtonSelect(GM_PASS); }
GM_HLE_INT (fn_80017CE0, A(0), 560) { err_isTrig(GM_PASS); }
GM_HLE_INT (fn_80017D00, A(0), 560) { err_initializeState_ButtonSelect(GM_PASS); }
GM_HLE_INT (fn_80017D60, A(0), 560) { err_finalizeState_ButtonHitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80017DE0, A(0), 560) { err_executeState_ButtonHitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80017EC0, A(0), 560) { err_initializeState_ButtonHitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80017ED0, A(0), 560) { err_finalizeState_DispEndWait(GM_PASS); }
GM_HLE_INT (fn_80017EE0, A(0), 560) { err_executeState_DispEndWait(GM_PASS); }
GM_HLE_INT (fn_80017F60, A(0), 560) { err_initializeState_DispEndWait(GM_PASS); }
GM_HLE_INT (fn_80017F70, A(0), 560) { err_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80017FD0, A(0), 560) { err_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80018040, A(0), 560) { err_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80018050, A(0), 560) { err_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80018060, A(0), 560) { err_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_800180D0, A(0), 560) { err_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_800180E0, A(0), 560) { err_finalizeState_FileDeleteWait(GM_PASS); }
GM_HLE_INT (fn_800180F0, A(0), 560) { err_executeState_FileDeleteWait(GM_PASS); }
GM_HLE_INT (fn_80018120, A(0), 560) { err_initializeState_FileDeleteWait(GM_PASS); }
GM_HLE_INT (fn_80018130, A(0), 560) { err_finalizeState_InfinityDisp(GM_PASS); }
GM_HLE_INT (fn_80018140, A(0), 560) { err_executeState_InfinityDisp(GM_PASS); }
GM_HLE_INT (fn_80018150, A(0), 560) { err_initializeState_InfinityDisp(GM_PASS); }
GM_HLE_INT (fn_80018160, A(0), 560) { err_sw_v12(GM_PASS); }
GM_HLE_INT (fn_80018170, A(0), 560) { err_sw_v20(GM_PASS); }
GM_HLE_INT (fn_80018180, A(0), 560) { err_sf_build(GM_PASS); }
GM_HLE_INT (fn_800181E0, A(0), 560) { err_sf_dispose(GM_PASS); }
GM_HLE_INT (fn_800181F0, A(0), 560) { err_sx_v40(GM_PASS); }
GM_HLE_INT (fn_80018210, A(0), 560) { err_sx_v44(GM_PASS); }
GM_HLE_INT (fn_80018230, A(0), 560) { err_sx_v48(GM_PASS); }
GM_HLE_INT (fn_80018250, A(0), 560) { err_sw_v28(GM_PASS); }
GM_HLE_INT (fn_80018260, A(0), 560) { err_sw_v32(GM_PASS); }
GM_HLE_INT (fn_80018270, A(0), 560) { err_sw_v36(GM_PASS); }
GM_HLE_INT (fn_80018280, A(0), 560) { err_sw_v40(GM_PASS); }
GM_HLE_INT (fn_80018290, A(0), 560) { err_sw_v44(GM_PASS); }
GM_HLE_INT (fn_80018330, A(0), 560) { err_sinit(GM_PASS); }
GM_HLE_INT (fn_80018CA0, A(0), 492) { nun_ctor(GM_PASS); }
GM_HLE_INT (fn_80018D50, A(0), 492) { nun_stateMethod_dtor(GM_PASS); }
GM_HLE_INT (fn_80018D90, A(0), 492) { nun_stateExec_dtor(GM_PASS); }
GM_HLE_INT (fn_80018DD0, A(0), 492) { nun_stateMgrBase_dtor(GM_PASS); }
GM_HLE_INT (fn_80018E30, A(0), 492) { nun_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_80018EA0, A(0), 492) { nun_dtor(GM_PASS); }
GM_HLE_INT (fn_80018F20, A(0), 492) { nun_createLayout(GM_PASS); }
GM_HLE_INT (fn_80019080, A(0), 492) { nun_execute(GM_PASS); }
GM_HLE_INT (fn_800190E0, A(0), 492) { nun_sw_v16(GM_PASS); }
GM_HLE_INT (fn_800190F0, A(0), 492) { nun_draw(GM_PASS); }
GM_HLE_INT (fn_80019110, A(0), 492) { nun_doDelete(GM_PASS); }
GM_HLE_INT (fn_80019120, A(0), 492) { nun_finalizeState_StartWait(GM_PASS); }
GM_HLE_INT (fn_80019140, A(0), 492) { nun_executeState_StartWait(GM_PASS); }
GM_HLE_INT (fn_800191B0, A(0), 492) { nun_sw_v24(GM_PASS); }
GM_HLE_INT (fn_800191C0, A(0), 492) { nun_initializeState_StartWait(GM_PASS); }
GM_HLE_INT (fn_800191D0, A(0), 492) { nun_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80019200, A(0), 492) { nun_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80019260, A(0), 492) { nun_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80019270, A(0), 492) { nun_finalizeState_ExitWait(GM_PASS); }
GM_HLE_INT (fn_80019290, A(0), 492) { nun_executeState_ExitWait(GM_PASS); }
GM_HLE_INT (fn_800192C0, A(0), 492) { nun_initializeState_ExitWait(GM_PASS); }
GM_HLE_INT (fn_800192D0, A(0), 492) { nun_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_800192F0, A(0), 492) { nun_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80019350, A(0), 492) { nun_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80019360, A(0), 492) { nun_setPlayer(GM_PASS); }
GM_HLE_INT (fn_80019380, A(0), 492) { nun_19380(GM_PASS); }
GM_HLE_INT (fn_80019390, A(0), 492) { nun_sf_build(GM_PASS); }
GM_HLE_INT (fn_800193F0, A(0), 492) { nun_sf_dispose(GM_PASS); }
GM_HLE_INT (fn_80019400, A(0), 492) { nun_sx_v40(GM_PASS); }
GM_HLE_INT (fn_80019420, A(0), 492) { nun_sx_v44(GM_PASS); }
GM_HLE_INT (fn_80019440, A(0), 492) { nun_sx_v48(GM_PASS); }
GM_HLE_INT (fn_80019460, A(0), 492) { nun_sw_v12(GM_PASS); }
GM_HLE_INT (fn_80019470, A(0), 492) { nun_sw_v20(GM_PASS); }
GM_HLE_INT (fn_80019480, A(0), 492) { nun_sw_v28(GM_PASS); }
GM_HLE_INT (fn_80019490, A(0), 492) { nun_sw_v32(GM_PASS); }
GM_HLE_INT (fn_800194A0, A(0), 492) { nun_sw_v36(GM_PASS); }
GM_HLE_INT (fn_800194B0, A(0), 492) { nun_sw_v40(GM_PASS); }
GM_HLE_INT (fn_800194C0, A(0), 492) { nun_sw_v44(GM_PASS); }
GM_HLE_INT (fn_80019560, A(0), 492) { nun_sinit(GM_PASS); }
GM_HLE_INT (fn_80019990, A(0), 492) { oth_ctor(GM_PASS); }
GM_HLE_INT (fn_80019A40, A(0), 492) { oth_stateMethod_dtor(GM_PASS); }
GM_HLE_INT (fn_80019A80, A(0), 492) { oth_stateExec_dtor(GM_PASS); }
GM_HLE_INT (fn_80019AC0, A(0), 492) { oth_stateMgrBase_dtor(GM_PASS); }
GM_HLE_INT (fn_80019B20, A(0), 492) { oth_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_80019B90, A(0), 492) { oth_dtor(GM_PASS); }
GM_HLE_INT (fn_80019C10, A(0), 492) { oth_createLayout(GM_PASS); }
GM_HLE_INT (fn_80019D70, A(0), 492) { oth_execute(GM_PASS); }
GM_HLE_INT (fn_80019DD0, A(0), 492) { oth_sw_v16(GM_PASS); }
GM_HLE_INT (fn_80019DE0, A(0), 492) { oth_draw(GM_PASS); }
GM_HLE_INT (fn_80019E00, A(0), 492) { oth_doDelete(GM_PASS); }
GM_HLE_INT (fn_80019E10, A(0), 492) { oth_finalizeState_StartWait(GM_PASS); }
GM_HLE_INT (fn_80019E30, A(0), 492) { oth_executeState_StartWait(GM_PASS); }
GM_HLE_INT (fn_80019EA0, A(0), 492) { oth_sw_v24(GM_PASS); }
GM_HLE_INT (fn_80019EB0, A(0), 492) { oth_initializeState_StartWait(GM_PASS); }
GM_HLE_INT (fn_80019EC0, A(0), 492) { oth_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80019EF0, A(0), 492) { oth_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80019F50, A(0), 492) { oth_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_80019F60, A(0), 492) { oth_finalizeState_ExitWait(GM_PASS); }
GM_HLE_INT (fn_80019F80, A(0), 492) { oth_executeState_ExitWait(GM_PASS); }
GM_HLE_INT (fn_80019FB0, A(0), 492) { oth_initializeState_ExitWait(GM_PASS); }
GM_HLE_INT (fn_80019FC0, A(0), 492) { oth_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_8001A010, A(0), 492) { oth_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_8001A070, A(0), 492) { oth_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_8001A080, A(0), 492) { oth_setPlayer(GM_PASS); }
GM_HLE_INT (fn_8001A0A0, A(0), 492) { oth_1a0a0(GM_PASS); }
GM_HLE_INT (fn_8001A0B0, A(0), 492) { oth_sf_build(GM_PASS); }
GM_HLE_INT (fn_8001A110, A(0), 492) { oth_sf_dispose(GM_PASS); }
GM_HLE_INT (fn_8001A120, A(0), 492) { oth_sx_v40(GM_PASS); }
GM_HLE_INT (fn_8001A140, A(0), 492) { oth_sx_v44(GM_PASS); }
GM_HLE_INT (fn_8001A160, A(0), 492) { oth_sx_v48(GM_PASS); }
GM_HLE_INT (fn_8001A180, A(0), 492) { oth_sw_v12(GM_PASS); }
GM_HLE_INT (fn_8001A190, A(0), 492) { oth_sw_v20(GM_PASS); }
GM_HLE_INT (fn_8001A1A0, A(0), 492) { oth_sw_v28(GM_PASS); }
GM_HLE_INT (fn_8001A1B0, A(0), 492) { oth_sw_v32(GM_PASS); }
GM_HLE_INT (fn_8001A1C0, A(0), 492) { oth_sw_v36(GM_PASS); }
GM_HLE_INT (fn_8001A1D0, A(0), 492) { oth_sw_v40(GM_PASS); }
GM_HLE_INT (fn_8001A1E0, A(0), 492) { oth_sw_v44(GM_PASS); }
GM_HLE_INT (fn_8001A280, A(0), 492) { oth_sinit(GM_PASS); }
GM_HLE_INT (fn_8001A6B0, A(0), 492) { yoko_ctor(GM_PASS); }
GM_HLE_INT (fn_8001A760, A(0), 492) { yoko_stateMethod_dtor(GM_PASS); }
GM_HLE_INT (fn_8001A7A0, A(0), 492) { yoko_stateExec_dtor(GM_PASS); }
GM_HLE_INT (fn_8001A7E0, A(0), 492) { yoko_stateMgrBase_dtor(GM_PASS); }
GM_HLE_INT (fn_8001A840, A(0), 492) { yoko_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_8001A8B0, A(0), 492) { yoko_dtor(GM_PASS); }
GM_HLE_INT (fn_8001A930, A(0), 492) { yoko_createLayout(GM_PASS); }
GM_HLE_INT (fn_8001AA90, A(0), 492) { yoko_execute(GM_PASS); }
GM_HLE_INT (fn_8001AAF0, A(0), 492) { yoko_sw_v16(GM_PASS); }
GM_HLE_INT (fn_8001AB00, A(0), 492) { yoko_draw(GM_PASS); }
GM_HLE_INT (fn_8001AB20, A(0), 492) { yoko_doDelete(GM_PASS); }
GM_HLE_INT (fn_8001AB30, A(0), 492) { yoko_finalizeState_StartWait(GM_PASS); }
GM_HLE_INT (fn_8001AB50, A(0), 492) { yoko_executeState_StartWait(GM_PASS); }
GM_HLE_INT (fn_8001ABC0, A(0), 492) { yoko_sw_v24(GM_PASS); }
GM_HLE_INT (fn_8001ABD0, A(0), 492) { yoko_initializeState_StartWait(GM_PASS); }
GM_HLE_INT (fn_8001ABE0, A(0), 492) { yoko_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_8001AC10, A(0), 492) { yoko_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_8001AC70, A(0), 492) { yoko_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_8001AC80, A(0), 492) { yoko_finalizeState_ExitWait(GM_PASS); }
GM_HLE_INT (fn_8001ACA0, A(0), 492) { yoko_executeState_ExitWait(GM_PASS); }
GM_HLE_INT (fn_8001ACD0, A(0), 492) { yoko_initializeState_ExitWait(GM_PASS); }
GM_HLE_INT (fn_8001ACE0, A(0), 492) { yoko_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_8001AD00, A(0), 492) { yoko_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_8001AD60, A(0), 492) { yoko_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_8001AD70, A(0), 492) { yoko_setPlayer(GM_PASS); }
GM_HLE_INT (fn_8001AD90, A(0), 492) { yoko_1ad90(GM_PASS); }
GM_HLE_INT (fn_8001ADA0, A(0), 492) { yoko_sf_build(GM_PASS); }
GM_HLE_INT (fn_8001AE00, A(0), 492) { yoko_sf_dispose(GM_PASS); }
GM_HLE_INT (fn_8001AE10, A(0), 492) { yoko_sx_v40(GM_PASS); }
GM_HLE_INT (fn_8001AE30, A(0), 492) { yoko_sx_v44(GM_PASS); }
GM_HLE_INT (fn_8001AE50, A(0), 492) { yoko_sx_v48(GM_PASS); }
GM_HLE_INT (fn_8001AE70, A(0), 492) { yoko_sw_v12(GM_PASS); }
GM_HLE_INT (fn_8001AE80, A(0), 492) { yoko_sw_v20(GM_PASS); }
GM_HLE_INT (fn_8001AE90, A(0), 492) { yoko_sw_v28(GM_PASS); }
GM_HLE_INT (fn_8001AEA0, A(0), 492) { yoko_sw_v32(GM_PASS); }
GM_HLE_INT (fn_8001AEB0, A(0), 492) { yoko_sw_v36(GM_PASS); }
GM_HLE_INT (fn_8001AEC0, A(0), 492) { yoko_sw_v40(GM_PASS); }
GM_HLE_INT (fn_8001AED0, A(0), 492) { yoko_sw_v44(GM_PASS); }
GM_HLE_INT (fn_8001AF70, A(0), 492) { yoko_sinit(GM_PASS); }
GM_HLE_INT (fn_8001B3A0, A(0), 452) { wcir_ctor(GM_PASS); }
GM_HLE_INT (fn_8001B400, A(0), 452) { wcir_dtor(GM_PASS); }
GM_HLE_INT (fn_8001B470, A(0), 452) { wcir_createLayout(GM_PASS); }
GM_HLE_INT (fn_8001B620, A(0), 452) { wcir_CenterPosSet(GM_PASS); }
GM_HLE_INT (fn_8001BB90, A(0), 444) { wdok_ctor(GM_PASS); }
GM_HLE_INT (fn_8001BBF0, A(0), 444) { wdok_dtor(GM_PASS); }
GM_HLE_INT (fn_8001BC60, A(0), 444) { wdok_createLayout(GM_PASS); }
GM_HLE_INT (fn_8001BF20, A(0), 444) { wdok_MuKiDecision(GM_PASS); }
GM_HLE_INT (fn_8001C170, A(0), 444) { wkup_ctor(GM_PASS); }
GM_HLE_INT (fn_8001C1D0, A(0), 444) { wkup_dtor(GM_PASS); }
GM_HLE_INT (fn_8001C240, A(0), 444) { wkup_createLayout(GM_PASS); }
GM_HLE_INT (fn_8001C690, A(0), 444) { wmar_ctor(GM_PASS); }
GM_HLE_INT (fn_8001C6F0, A(0), 444) { wmar_dtor(GM_PASS); }
GM_HLE_INT (fn_8001C760, A(0), 444) { wmar_createLayout(GM_PASS); }
GM_HLE_INT (fn_8010CB40, A(0), 18968) { ssm_create(GM_PASS); }
GM_HLE_INT (fn_8010CDF0, A(0), 18968) { ssm_doDelete(GM_PASS); }
GM_HLE_INT (fn_8010CEB0, A(0), 18968) { ssm_CreateBlueNumber(GM_PASS); }
GM_HLE_INT (fn_8010CED0, A(0), 18968) { ssm_CreateRedNumber(GM_PASS); }
GM_HLE_INT (fn_8010CEF0, A(0), 18968) { ssm_CreateSmallScore(GM_PASS); }
GM_HLE_INT (fn_8010CFA0, A(0), 18968) { ssm_CreateGoalScore(GM_PASS); }
GM_HLE_INT (fn_8010D050, A(0), 18968) { ssm_GoalScoreExecute(GM_PASS); }
GM_HLE_INT (fn_8010D0F0, A(0), 18968) { ssm_globalData(GM_PASS); }
GM_HLE_INT (fn_8010D160, A(0), 2964) { wmgr_build(GM_PASS); }
GM_HLE_INT (CreateWarningManager__17dWarningManager_cFv, A(0), 2964) { wmgr_CreateWarningManager(GM_PASS); }
GM_HLE_INT (fn_8010D1A0, A(0), 2964) { wmgr_ctor(GM_PASS); }
GM_HLE_INT (fn_8010D290, A(0), 2964) { wmgr_stateMethod_dtor(GM_PASS); }
GM_HLE_INT (fn_8010D2D0, A(0), 2964) { wmgr_stateExec_dtor(GM_PASS); }
GM_HLE_INT (fn_8010D310, A(0), 2964) { wmgr_stateMgrBase_dtor(GM_PASS); }
GM_HLE_INT (fn_8010D370, A(0), 2964) { wmgr_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_8010D3E0, A(0), 2964) { wmgr_dtor(GM_PASS); }
GM_HLE_INT (fn_8010D4A0, A(0), 2964) { wmgr_create(GM_PASS); }
static void fn_8010D5E0_native(ppc_context *ctx, uint8_t *base);
static void l2_selftest(GM_CTX);
GM_HLE(fn_8010D5E0) {                           /* (GM_HLE_INT's, with the self-test and RT_TEST_WARN first) */
    l2_selftest(GM_PASS);
    warn_test(GM_PASS);
    if (gm_verifying()) { const gptr r_[] = { A(0), 2964 }; gm_verify("fn_8010D5E0", ctx, base, fn_8010D5E0_native, orig_fn_8010D5E0, r_, 1, GMV_RET); }
    else fn_8010D5E0_native(ctx, base);
}
static void fn_8010D5E0_native(ppc_context *ctx, uint8_t *base) { wmgr_execute(GM_PASS); }
GM_HLE_INT (fn_8010D660, A(0), 2964) { wmgr_sw_v16(GM_PASS); }
GM_HLE_INT (fn_8010D670, A(0), 2964) { wmgr_draw(GM_PASS); }
GM_HLE_INT (fn_8010D6D0, A(0), 2964) { wmgr_doDelete(GM_PASS); }
GM_HLE_INT (fn_8010D760, A(0), 2964) { wmgr_batteryCheck(GM_PASS); }
GM_HLE_INT (fn_8010D8A0, A(0), 2964) { wmgr_sw_v40(GM_PASS); }
GM_HLE_INT (fn_8010D8B0, A(0), 2964) { wmgr_sw_v24(GM_PASS); }
GM_HLE_INT (fn_8010D8C0, A(0), 2964) { wmgr_toNunchuk(GM_PASS); }
GM_HLE_INT (fn_8010D970, A(0), 2964) { wmgr_toYoKo(GM_PASS); }
GM_HLE_INT (fn_8010DA20, A(0), 2964) { wmgr_toCaution(GM_PASS); }
GM_HLE_INT (fn_8010DAD0, A(0), 2964) { wmgr_0dad0(GM_PASS); }
GM_HLE_INT (fn_8010DB30, A(0), 2964) { wmgr_toExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_8010DB50, A(0), 2964) { wmgr_forbidCheck(GM_PASS); }
GM_HLE_INT (fn_8010DB90, A(0), 2964) { wmgr_saveErrorCheck(GM_PASS); }
GM_HLE_INT (fn_8010DC80, A(0), 2964) { wmgr_playerErrorCheck(GM_PASS); }
GM_HLE_INT (fn_8010DE20, A(0), 2964) { wmgr_finalizeState_WarningCheck(GM_PASS); }
GM_HLE_INT (fn_8010DE30, A(0), 2964) { wmgr_executeState_WarningCheck(GM_PASS); }
GM_HLE_INT (fn_8010DFC0, A(0), 2964) { wmgr_initializeState_WarningCheck(GM_PASS); }
GM_HLE_INT (fn_8010DFD0, A(0), 2964) { wmgr_finalizeState_WarningCaution(GM_PASS); }
GM_HLE_INT (fn_8010DFE0, A(0), 2964) { wmgr_executeState_WarningCaution(GM_PASS); }
GM_HLE_INT (fn_8010E080, A(0), 2964) { wmgr_initializeState_WarningCaution(GM_PASS); }
GM_HLE_INT (fn_8010E090, A(0), 2964) { wmgr_finalizeState_WarningNunchuk(GM_PASS); }
GM_HLE_INT (fn_8010E0A0, A(0), 2964) { wmgr_executeState_WarningNunchuk(GM_PASS); }
GM_HLE_INT (fn_8010E110, A(0), 2964) { wmgr_initializeState_WarningNunchuk(GM_PASS); }
GM_HLE_INT (fn_8010E120, A(0), 2964) { wmgr_finalizeState_WarningYoKo(GM_PASS); }
GM_HLE_INT (fn_8010E130, A(0), 2964) { wmgr_executeState_WarningYoKo(GM_PASS); }
GM_HLE_INT (fn_8010E1A0, A(0), 2964) { wmgr_initializeState_WarningYoKo(GM_PASS); }
GM_HLE_INT (fn_8010E1B0, A(0), 2964) { wmgr_finalizeState_WarningExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_8010E1C0, A(0), 2964) { wmgr_executeState_WarningExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_8010E260, A(0), 2964) { wmgr_initializeState_WarningExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_8010E270, A(0), 2964) { wmgr_finalizeState_WarningBattery(GM_PASS); }
GM_HLE_INT (fn_8010E280, A(0), 2964) { wmgr_executeState_WarningBattery(GM_PASS); }
GM_HLE_INT (fn_8010E2F0, A(0), 2964) { wmgr_initializeState_WarningBattery(GM_PASS); }
GM_HLE_INT (fn_8010E300, A(0), 2964) { wmgr_finalizeState_WarningError(GM_PASS); }
GM_HLE_INT (fn_8010E310, A(0), 2964) { wmgr_executeState_WarningError(GM_PASS); }
GM_HLE_INT (fn_8010E3E0, A(0), 2964) { wmgr_initializeState_WarningError(GM_PASS); }
GM_HLE_INT (fn_8010E3F0, A(0), 2964) { wmgr_finalizeState_WarningSaveError(GM_PASS); }
GM_HLE_INT (fn_8010E400, A(0), 2964) { wmgr_executeState_WarningSaveError(GM_PASS); }
GM_HLE_INT (fn_8010E480, A(0), 2964) { wmgr_initializeState_WarningSaveError(GM_PASS); }
GM_HLE_INT (AllWarningEnd__17dWarningManager_cFb, A(0), 2964) { wmgr_AllWarningEnd(GM_PASS); }
GM_HLE_INT (fn_8010E600, A(0), 2964) { wmgr_queuePlayerError(GM_PASS); }
GM_HLE_INT (fn_8010E670, A(0), 2964) { wmgr_sf_build(GM_PASS); }
GM_HLE_INT (fn_8010E6D0, A(0), 2964) { wmgr_sf_dispose(GM_PASS); }
GM_HLE_INT (fn_8010E6E0, A(0), 2964) { wmgr_sx_v40(GM_PASS); }
GM_HLE_INT (fn_8010E700, A(0), 2964) { wmgr_sx_v44(GM_PASS); }
GM_HLE_INT (fn_8010E720, A(0), 2964) { wmgr_sx_v48(GM_PASS); }
GM_HLE_INT (fn_8010E740, A(0), 2964) { wmgr_sw_v12(GM_PASS); }
GM_HLE_INT (fn_8010E750, A(0), 2964) { wmgr_sw_v20(GM_PASS); }
GM_HLE_INT (fn_8010E760, A(0), 2964) { wmgr_sw_v28(GM_PASS); }
GM_HLE_INT (fn_8010E770, A(0), 2964) { wmgr_sw_v32(GM_PASS); }
GM_HLE_INT (fn_8010E780, A(0), 2964) { wmgr_sw_v36(GM_PASS); }
GM_HLE_INT (fn_8010E790, A(0), 2964) { wmgr_sw_v44(GM_PASS); }
GM_HLE_INT (fn_8010E830, A(0), 2964) { wmgr_sinit(GM_PASS); }
GM_HLE_INT (fn_8010EF70, A(0), 524) { strap_build(GM_PASS); }
GM_HLE_INT (fn_8010EFA0, A(0), 524) { strap_ctor(GM_PASS); }
GM_HLE_INT (fn_8010EFF0, A(0), 524) { strap_dtor(GM_PASS); }
GM_HLE_INT (fn_8010F060, A(0), 524) { strap_create(GM_PASS); }
GM_HLE_INT (fn_8010F0C0, A(0), 524) { strap_createLayout(GM_PASS); }
GM_HLE_INT (fn_8010F2F0, A(0), 524) { strap_preExecute(GM_PASS); }
GM_HLE_INT (fn_8010F340, A(0), 524) { strap_execute(GM_PASS); }
GM_HLE_INT (fn_8010F3A0, A(0), 524) { strap_draw(GM_PASS); }
GM_HLE_INT (fn_8010F3E0, A(0), 524) { strap_doDelete(GM_PASS); }
GM_HLE_INT (fn_8010F3F0, A(0), 1548) { cur_build(GM_PASS); }
GM_HLE_INT (__dt__Q23m2d8Simple_cFv, A(0), 1548) { cur_Simple_dtor(GM_PASS); }
GM_HLE_INT (fn_8010F4E0, A(0), 1548) { cur_create(GM_PASS); }
GM_HLE_INT (fn_8010F5C0, A(0), 1548) { cur_doDelete(GM_PASS); }
GM_HLE_INT (fn_8010F600, A(0), 1548) { cur_execute(GM_PASS); }
GM_HLE_INT (fn_8010F730, A(0), 1548) { cur_draw(GM_PASS); }
GM_HLE_INT (fn_8010F7A0, A(0), 1548) { cur_select(GM_PASS); }
GM_HLE_INT (fn_8010F7C0, A(0), 1548) { cur_dtor(GM_PASS); }
GM_HLE_INT (fn_8010F840, A(0), 1548) { cur_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=layout2)
   The functions that work on the object alone (no calls - tail calls included -, no loops, no
   stores to fixed addresses: the states' empty initializes and finalizes, the state factories'
   dispose, the battery window's player mask, CURSOR's select) over a scratch object whose words
   are small numbers or pointers into the scratch (and the low 128 KB, where a small number taken
   as a pointer lands: compared and put back too). The arguments: a small number (a player mask,
   a cursor index), any value, or a pointer into the scratch (dispose's). Run once, from
   dWarningManager_c::execute's entry (its first call). */
#define L2_SCRATCH          0x80380000u
#define L2_SCRATCH_LEN      0x2000
#define L2_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define L2_LOWMEM           0x80000000u
#define L2_LOWMEM_LEN       0x20000
static const gm_test_t l2_tests[] = {
    GM_TEST(__ct__7mVec3_cFv, 0, ""), GM_TEST(fn_800163E0, 0, ""), GM_TEST(fn_80016690, 0, ""),
    GM_TEST(fn_800166A0, 0, ""), GM_TEST(fn_80016750, 0, ""), GM_TEST(fn_80016760, 0, ""),
    GM_TEST(fn_800167A0, 0, ""), GM_TEST(fn_80016860, 0, ""), GM_TEST(fn_80016870, 0, "k"),
    GM_TEST(fn_80016910, 0, "P"), GM_TEST(fn_80017460, 0, ""), GM_TEST(fn_800174B0, 0, ""),
    GM_TEST(fn_80017620, 0, ""), GM_TEST(fn_800179E0, 0, ""), GM_TEST(fn_80017B10, 0, ""),
    GM_TEST(fn_80017CE0, 0, "v"), GM_TEST(fn_80017EC0, 0, ""), GM_TEST(fn_80017F60, 0, ""),
    GM_TEST(fn_80018040, 0, ""), GM_TEST(fn_800180D0, 0, ""), GM_TEST(fn_80018120, 0, ""),
    GM_TEST(fn_80018130, 0, ""), GM_TEST(fn_80018140, 0, ""), GM_TEST(fn_80018150, 0, ""),
    GM_TEST(fn_800181E0, 0, "P"), GM_TEST(fn_80019120, 0, ""), GM_TEST(fn_800191C0, 0, ""),
    GM_TEST(fn_80019260, 0, ""), GM_TEST(fn_80019350, 0, ""), GM_TEST(fn_80019360, 0, "v"),
    GM_TEST(fn_80019380, 0, ""), GM_TEST(fn_800193F0, 0, "P"), GM_TEST(fn_80019E10, 0, ""),
    GM_TEST(fn_80019EB0, 0, ""), GM_TEST(fn_80019F50, 0, ""), GM_TEST(fn_8001A070, 0, ""),
    GM_TEST(fn_8001A080, 0, "v"), GM_TEST(fn_8001A0A0, 0, ""), GM_TEST(fn_8001A110, 0, "P"),
    GM_TEST(fn_8001AB30, 0, ""), GM_TEST(fn_8001ABD0, 0, ""), GM_TEST(fn_8001AC70, 0, ""),
    GM_TEST(fn_8001AD60, 0, ""), GM_TEST(fn_8001AD70, 0, "v"), GM_TEST(fn_8001AD90, 0, ""),
    GM_TEST(fn_8001AE00, 0, "P"), GM_TEST(fn_8010DE20, 0, ""), GM_TEST(fn_8010DFC0, 0, ""),
    GM_TEST(fn_8010DFD0, 0, ""), GM_TEST(fn_8010E080, 0, ""), GM_TEST(fn_8010E090, 0, ""),
    GM_TEST(fn_8010E110, 0, ""), GM_TEST(fn_8010E120, 0, ""), GM_TEST(fn_8010E1A0, 0, ""),
    GM_TEST(fn_8010E1B0, 0, ""), GM_TEST(fn_8010E260, 0, ""), GM_TEST(fn_8010E270, 0, ""),
    GM_TEST(fn_8010E2F0, 0, ""), GM_TEST(fn_8010E300, 0, ""), GM_TEST(fn_8010E3E0, 0, ""),
    GM_TEST(fn_8010E3F0, 0, ""), GM_TEST(fn_8010E480, 0, ""), GM_TEST(fn_8010E6D0, 0, "P"),
    GM_TEST(fn_8010F7A0, 0, "k"),
};
static void l2_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < L2_SCRATCH_LEN; a += 4)
        gm_set_u32(L2_SCRATCH + a, gm_rand() % 2 ? L2_SCRATCH + (gm_rand() % L2_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t l2_arg(char k) {
    if (k == 'P') return L2_SCRATCH + 0x1FF0;
    return 0xDEADBEEFu;
}
static void l2_selftest(GM_CTX) {
    static int done RT_LOCAL;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("layout2")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { L2_SCRATCH, L2_SCRATCH_LEN, L2_LOWMEM, L2_LOWMEM_LEN };
    const gm_selftest_t t = { "layout2", l2_tests, (int)(sizeof l2_tests / sizeof *l2_tests), 300, r, 2, l2_randomize, l2_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
