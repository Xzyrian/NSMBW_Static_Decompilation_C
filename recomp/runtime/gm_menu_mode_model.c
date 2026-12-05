/* gm_menu_mode_model.c - layout classes in d_basesNP, one unit each (linked 0x80790490-0x8079895F):
 * dModeSelect_c (MODE_SELECT: the free-mode / coin-battle choice), and the model play - the
 * hint movies' player: dModelPlayManager_c (MODEL_PLAY_MANAGER) with its
 * dModelPlayBase_c (MODEL_PLAY_BASE), dModelPlayDate_c (MODEL_PLAY_DATE), dModelPlayArrow_c
 * (MODEL_PLAY_ARROW) and dModelPlayGuide_c (MODEL_PLAY_GUIDE): the game's own code (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6; HANDOFF_menu-mode-model.md). Functions that were in
 * gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * Each class is a dBase_c with an m2d::EmbedLayout_c; all but the guide have a state machine (their
 * states from the StateID names the static inits register; the class names are those names, the
 * guide's made from its profile). Not here: the StateID template copies (gm_state_ids.c). No
 * upstream source: named by the profiles, the vtables, the StateID names and by use (a name whose
 * comment starts "probably" is a reading of its calls and fields, not of every branch).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos; the manager's one jump table written as a switch by hand), then named.
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define MS_SIZE             628         /* dModeSelect_c */
#define PA_SIZE             608         /* dModelPlayArrow_c */
#define PB_SIZE             652         /* dModelPlayBase_c */
#define PD_SIZE             672         /* dModelPlayDate_c */
#define PG_SIZE             528         /* dModelPlayGuide_c */
#define PM_SIZE             2752        /* dModelPlayManager_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define PA_STATE            112         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define PB_STATE            112         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define PD_STATE            112         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define PG_LAYOUT           112         /* m2d::EmbedLayout_c (dModelPlayGuide_c's) */
#define MS_LAYOUT           116         /* m2d::EmbedLayout_c (dModeSelect_c's) */
#define PM_STATE            116         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define PA_STATE_MGR        136         /* its dStateMgr_c */
#define PB_STATE_MGR        136         /* its dStateMgr_c */
#define PD_STATE_MGR        136         /* its dStateMgr_c */
#define PM_STATE_MGR        140         /* its dStateMgr_c */
#define PA_LAYOUT           172         /* m2d::EmbedLayout_c (dModelPlayArrow_c's) */
#define PB_LAYOUT           172         /* m2d::EmbedLayout_c (dModelPlayBase_c's) */
#define PD_LAYOUT           172         /* m2d::EmbedLayout_c (dModelPlayDate_c's) */
#define MS_STATE            524         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define MS_STATE_MGR        548         /* its dStateMgr_c */
/* the constants (r2), addresses and fields the bodies use */
#define PA_SID_HITANIMEENDWAIT 0x809936F0u /* dModelPlayArrow_c StateID_HitAnimeEndWait (sFStateID_c, its static init) */
#define PA_SID_LEFTORRIGHTEXITANIMEENDWAIT 0x80993730u /* dModelPlayArrow_c StateID_LeftOrRightExitAnimeEndWait (sFStateID_c, its static init) */
#define PA_SID_EXITANIMEENDWAIT 0x80993770u /* dModelPlayArrow_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define PB_SID_ONSTAGEANIMEENDWAIT 0x809937F0u /* dModelPlayBase_c StateID_OnStageAnimeEndWait (sFStateID_c, its static init) */
#define PB_SID_DATESCROLL   0x80993870u /* dModelPlayBase_c StateID_DateScroll (sFStateID_c, its static init) */
#define PB_SID_COLLECTIONCOINCOUNT 0x809938B0u /* dModelPlayBase_c StateID_CollectionCoinCount (sFStateID_c, its static init) */
#define PB_SID_EXITANIMEENDWAIT 0x809938F0u /* dModelPlayBase_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define PM_SID_ONSTAGEENDWAIT 0x80993A08u /* dModelPlayManager_c StateID_OnStageEndWait (sFStateID_c, its static init) */
#define PM_SID_HITANIMEENDWAIT 0x80993AC8u /* dModelPlayManager_c StateID_HitAnimeEndWait (sFStateID_c, its static init) */
#define PM_SID_COINCOUNTDOWN 0x80993BC8u /* dModelPlayManager_c StateID_CoinCountDown (sFStateID_c, its static init) */
#define PM_SID_MOVEBEFOREACTIVEOFF 0x80993D48u /* dModelPlayManager_c StateID_MoveBeforeActiveOff (sFStateID_c, its static init) */
#define PM_SID_EXITENDWAIT  0x80993E48u /* dModelPlayManager_c StateID_ExitEndWait (sFStateID_c, its static init) */
#define ACTIVE_WIIMOTE_ID   0x8042A464u /* ActiveWiimoteID */
#define DSCCRSIN_C_M_ISDISPOFF 0x8042A1B0u /* dScCrsin_c::m_isDispOff */
#define DSCRESTARTCRSIN_C_M_STAR 0x80373D60u /* dScRestartCrsin_c::m_startGameInfo */
#define D_8042A2C8          0x8042A2C8u /* (by use) */
#define FN_PM_DESTROYFORCELIST 0x80798850u /* pm_destroyForceList (a function pointer) */
#define FORCE_LIST_DTOR     0x80776060u /* dWmLib::ForceInCourseList_t::~ForceInCourseList_t, the COLLECTION_COIN unit's copy (gm_coin_course.c) */
#define F_0                 0x809345E8u /* 0f */
#define F_0_01              0x80934618u /* 0.01f */
#define F_0_4610            0x80934610u /* 0f */
#define F_0_465C            0x8093465Cu /* 0f */
#define F_0_5068            0x80935068u /* 0f */
#define F_1                 0x80934658u /* 1f */
#define F_2_5               0x80934588u /* 2.5f */
#define F_2_5_4580          0x80934580u /* 2.5f */
#define F_M1                0x80934584u /* -1f */
#define GAMEKEY_P           0x80429F50u /* dGameKey_c::m_instance */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define MS_BSS_3498         0x80993498u /* (dModeSelect_c's bss, by use) */
#define MS_DATA_7B38        0x80947B38u /* (dModeSelect_c's data, by use) */
#define MS_PROFILE          0x80947640u /* the profile MODE_SELECT (its build first) and the unit's data after it */
#define MS_RO_4590          0x80934590u /* (dModeSelect_c's rodata, by use) */
#define MS_RO_45B0          0x809345B0u /* (dModeSelect_c's rodata, by use) */
#define MS_SID_BUTTONCHANGEANIMEENDWAIT 0x80993528u /* dModeSelect_c StateID_ButtonChangeAnimeEndWait (sFStateID_c, its static init) */
#define MS_SID_EXITANIMEENDWAIT 0x809935E8u /* dModeSelect_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define MS_SID_HITANIMEENDWAIT 0x809935A8u /* dModeSelect_c StateID_HitAnimeEndWait (sFStateID_c, its static init) */
#define MS_SID_OPENANIMEENDWAIT 0x809934E8u /* dModeSelect_c StateID_OpenAnimeEndWait (sFStateID_c, its static init) */
#define MS_SID_SELECTWAIT   0x80993568u /* dModeSelect_c StateID_SelectWait (sFStateID_c, its static init) */
#define MS_SID_STARTWAIT    0x809934A8u /* dModeSelect_c StateID_StartWait (sFStateID_c, its static init) */
#define MS_STATE_FCT_VT     0x809478B8u /* sFStateFct_c<dModeSelect_c>'s vtable */
#define MS_STATE_MGR_VT     0x80947888u /* dStateMgr_c<dModeSelect_c>'s vtable */
#define MS_STATE_VT         0x809478D0u /* sFState_c<dModeSelect_c>'s vtable */
#define MS_VTABLE           0x80947808u /* dModeSelect_c's vtable */
#define MS_VTABLE2          0x80947858u /* dModeSelect_c's second vtable (its dStateMgr_c forwarders) */
#define OBJ_INIT_12         0x8042CF6Cu /* (the static init's constant, as gm_py_demo.c names it) */
#define PA_BSS_3620         0x80993620u /* (dModelPlayArrow_c's bss, by use) */
#define PA_DATA_8008        0x80948008u /* (dModelPlayArrow_c's data, by use) */
#define PA_PROFILE          0x80947B70u /* the profile MODEL_PLAY_ARROW (its build first) and the unit's data after it */
#define PA_RO_45C8          0x809345C8u /* (dModelPlayArrow_c's rodata, by use) */
#define PA_SID_ACTIONWAIT   0x80993670u /* dModelPlayArrow_c StateID_ActionWait (sFStateID_c, its static init) */
#define PA_SID_ONSTAGEANIMEENDWAIT 0x809936B0u /* dModelPlayArrow_c StateID_OnStageAnimeEndWait (sFStateID_c, its static init) */
#define PA_SID_STARTWAIT    0x80993630u /* dModelPlayArrow_c StateID_StartWait (sFStateID_c, its static init) */
#define PA_STATE_FCT_VT     0x80947D70u /* sFStateFct_c<dModelPlayArrow_c>'s vtable */
#define PA_STATE_MGR_VT     0x80947D40u /* dStateMgr_c<dModelPlayArrow_c>'s vtable */
#define PA_STATE_VT         0x80947D88u /* sFState_c<dModelPlayArrow_c>'s vtable */
#define PA_VTABLE           0x80947CC0u /* dModelPlayArrow_c's vtable */
#define PA_VTABLE2          0x80947D10u /* dModelPlayArrow_c's second vtable (its dStateMgr_c forwarders) */
#define PB_BSS_37A0         0x809937A0u /* (dModelPlayBase_c's bss, by use) */
#define PB_DATA_82C0        0x809482C0u /* (dModelPlayBase_c's data, by use) */
#define PB_DATA_82C4        0x809482C4u /* (dModelPlayBase_c's data, by use) */
#define PB_DATA_8618        0x80948618u /* (dModelPlayBase_c's data, by use) */
#define PB_PROFILE          0x80948040u /* the profile MODEL_PLAY_BASE (its build first) and the unit's data after it */
#define PB_RO_45F0          0x809345F0u /* (dModelPlayBase_c's rodata, by use) */
#define PB_RO_4604          0x80934604u /* (dModelPlayBase_c's rodata, by use) */
#define PB_SID_ACTIONWAIT   0x80993830u /* dModelPlayBase_c StateID_ActionWait (sFStateID_c, its static init) */
#define PB_SID_STARTWAIT    0x809937B0u /* dModelPlayBase_c StateID_StartWait (sFStateID_c, its static init) */
#define PB_STATE_FCT_VT     0x80948390u /* sFStateFct_c<dModelPlayBase_c>'s vtable */
#define PB_STATE_MGR_VT     0x80948360u /* dStateMgr_c<dModelPlayBase_c>'s vtable */
#define PB_STATE_VT         0x809483A8u /* sFState_c<dModelPlayBase_c>'s vtable */
#define PB_VTABLE           0x809482E0u /* dModelPlayBase_c's vtable */
#define PB_VTABLE2          0x80948330u /* dModelPlayBase_c's second vtable (its dStateMgr_c forwarders) */
#define PD_BSS_3920         0x80993920u /* (dModelPlayDate_c's bss, by use) */
#define PD_DATA_88C0        0x809488C0u /* (dModelPlayDate_c's data, by use) */
#define PD_DATA_88C8        0x809488C8u /* (dModelPlayDate_c's data, by use) */
#define PD_DATA_88D8        0x809488D8u /* (dModelPlayDate_c's data, by use) */
#define PD_DATA_8AE8        0x80948AE8u /* (dModelPlayDate_c's data, by use) */
#define PD_PROFILE          0x80948650u /* the profile MODEL_PLAY_DATE (its build first) and the unit's data after it */
#define PD_RO_4620          0x80934620u /* (dModelPlayDate_c's rodata, by use) */
#define PD_RO_4638          0x80934638u /* (dModelPlayDate_c's rodata, by use) */
#define PD_RO_4648          0x80934648u /* (dModelPlayDate_c's rodata, by use) */
#define PD_RO_4660          0x80934660u /* (dModelPlayDate_c's rodata, by use) */
#define PD_SID_ACTIONWAIT   0x80993930u /* dModelPlayDate_c StateID_ActionWait (sFStateID_c, its static init) */
#define PD_SID_ANIMEENDWAIT 0x80993970u /* dModelPlayDate_c StateID_AnimeEndWait (sFStateID_c, its static init) */
#define PD_STATE_FCT_VT     0x809489A0u /* sFStateFct_c<dModelPlayDate_c>'s vtable */
#define PD_STATE_MGR_VT     0x80948970u /* dStateMgr_c<dModelPlayDate_c>'s vtable */
#define PD_STATE_VT         0x809489B8u /* sFState_c<dModelPlayDate_c>'s vtable */
#define PD_VTABLE           0x809488F0u /* dModelPlayDate_c's vtable */
#define PD_VTABLE2          0x80948940u /* dModelPlayDate_c's second vtable (its dStateMgr_c forwarders) */
#define PG_PROFILE          0x80948B20u /* the profile MODEL_PLAY_GUIDE (its build first) and the unit's data after it */
#define PG_VTABLE           0x80948B80u /* dModelPlayGuide_c's vtable */
#define PM_BSS_39A0         0x809939A0u /* (dModelPlayManager_c's bss, by use) */
#define PM_DATA_8BD0        0x80948BD0u /* (dModelPlayManager_c's data, by use) */
#define PM_DATA_8BE0        0x80948BE0u /* (dModelPlayManager_c's data, by use) */
#define PM_DATA_8C10        0x80948C10u /* (dModelPlayManager_c's data, by use) */
#define PM_DATA_942C        0x8094942Cu /* (dModelPlayManager_c's data, by use) */
#define PM_RO_4680          0x80934680u /* (dModelPlayManager_c's rodata, by use) */
#define PM_RO_50A0          0x809350A0u /* (dModelPlayManager_c's rodata, by use) */
#define PM_RO_50A4          0x809350A4u /* (dModelPlayManager_c's rodata, by use) */
#define PM_SID_BUTTONANIMEENDWAIT 0x80993E08u /* dModelPlayManager_c StateID_ButtonAnimeEndWait (sFStateID_c, its static init) */
#define PM_SID_COINPAYOUTANIMEENDWAIT 0x80993C48u /* dModelPlayManager_c StateID_CoinPayOutAnimeEndWait (sFStateID_c, its static init) */
#define PM_SID_COINPAYOUTANIMESTARTWAIT 0x80993C08u /* dModelPlayManager_c StateID_CoinPayOutAnimeStartWait (sFStateID_c, its static init) */
#define PM_SID_CONFIRMATIONSELECT 0x80993B48u /* dModelPlayManager_c StateID_ConfirmationSelect (sFStateID_c, its static init) */
#define PM_SID_CONFIRMATIONSELECTDECISIONWAIT 0x80993B88u /* dModelPlayManager_c StateID_ConfirmationSelectDecisionWait (sFStateID_c, its static init) */
#define PM_SID_CONFIRMATIONWINDOWONSTAGEWAIT 0x80993B08u /* dModelPlayManager_c StateID_ConfirmationWindowOnStageWait (sFStateID_c, its static init) */
#define PM_SID_FADEINENDWAIT 0x809939C8u /* dModelPlayManager_c StateID_FadeInEndWait (sFStateID_c, its static init) */
#define PM_SID_KEYWAIT      0x80993A48u /* dModelPlayManager_c StateID_KeyWait (sFStateID_c, its static init) */
#define PM_SID_LEFTRIGHTMOVEENDAFTER 0x80993DC8u /* dModelPlayManager_c StateID_LeftRightMoveEndAfter (sFStateID_c, its static init) */
#define PM_SID_LEFTRIGHTMOVEENDWAIT 0x80993D88u /* dModelPlayManager_c StateID_LeftRightMoveEndWait (sFStateID_c, its static init) */
#define PM_SID_MODELPLAYSTARTSETUP 0x80993CC8u /* dModelPlayManager_c StateID_ModelPlayStartSetup (sFStateID_c, its static init) */
#define PM_SID_MODELPLAYSTARTWAIT 0x80993D08u /* dModelPlayManager_c StateID_ModelPlayStartWait (sFStateID_c, its static init) */
#define PM_SID_SUCCESSIONKEYWAIT 0x80993A88u /* dModelPlayManager_c StateID_SuccessionKeyWait (sFStateID_c, its static init) */
#define PM_SID_WIPEWAIT     0x80993C88u /* dModelPlayManager_c StateID_WipeWait (sFStateID_c, its static init) */
#define PM_STATE_FCT_VT     0x80948D28u /* sFStateFct_c<dModelPlayManager_c>'s vtable */
#define PM_STATE_MGR_VT     0x80948CF8u /* dStateMgr_c<dModelPlayManager_c>'s vtable */
#define PM_STATE_VT         0x80948D40u /* sFState_c<dModelPlayManager_c>'s vtable */
#define PM_VTABLE           0x80948C78u /* dModelPlayManager_c's vtable */
#define PM_VTABLE2          0x80948CC8u /* dModelPlayManager_c's second vtable (its dStateMgr_c forwarders) */
#define SAVE_MNG_P          0x8042A040u /* dSaveMng_c::m_instance */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */

/* 0x80790490: the profile's build (MODE_SELECT): new dModeSelect_c */
static void ms_build(GM_CTX) {
    I2_FN(0x80790490u);
    R(3) = 628;
    BL(0x807904A4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807904B0u, hle_fn_2_22D10);
    }
}

/* 0x807904C0: dModeSelect_c::dModeSelect_c (by use: the build's constructor, the vtable 0x80947808) */
static void ms_ctor(GM_CTX) {
    I2_FN(0x807904C0u);
    NV_R(30, R(3));
    BL(0x807904DCu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + MS_LAYOUT;
    R(4) = MS_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x807904F0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = MS_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = MS_STATE_FCT_VT;
    R(7) = MS_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + MS_STATE, R(3));
    R(5) = R(30) + 532;
    R(4) = R(30) + 528;
    R(3) = R(30) + MS_STATE_MGR;
    gm_set_u32(R(30) + 528, R(9));
    R(6) = MS_SID_STARTWAIT;
    gm_set_u32(R(30) + 532, R(8));
    gm_set_u32(R(30) + 536, R(7));
    gm_set_u32(R(30) + 540, R(30));
    gm_set_u32(R(30) + 544, R(31));
    BL(0x80790544u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 620, (uint8_t)R(31));
    R(3) = MS_VTABLE2;
    gm_set_u32(R(30) + MS_STATE, R(3));
    R(3) = R(30);
}

/* 0x80790570: sFState_c<dModeSelect_c>'s destructor (this, flags; vtable 0x809478D0) (by use) */
static void ms_state_dtor(GM_CTX) {
    I2_FN(0x80790570u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80790598u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807905B0: sFStateFct_c<dModeSelect_c>'s destructor (this, flags; vtable 0x809478B8) (by use) */
static void ms_stateFct_dtor(GM_CTX) {
    I2_FN(0x807905B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807905D8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807905F0: dStateMgr_c<dModeSelect_c>'s destructor (this, flags; vtable 0x80947888) (by use) */
static void ms_stateMgr_dtor(GM_CTX) {
    I2_FN(0x807905F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80790624u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80790634u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80790650: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void ms_sw_dtor(GM_CTX) {
    I2_FN(0x80790650u);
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
            BL(0x80790688u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80790698u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807906C0: dModeSelect_c::dtor (vtable 0x80947808 + 0x48) */
static void ms_dtor(GM_CTX) {
    I2_FN(0x807906C0u);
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
                BL(0x80790700u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + MS_LAYOUT;
    R(4) = -1;
    BL(0x8079070Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80790718u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80790728u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80790750: dModeSelect_c::create (vtable 0x80947808 + 0x8) */
static void ms_create(GM_CTX) {
    I2_FN(0x80790750u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 620);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8079077Cu, hle_fn_2_23080);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = 140;
    gm_set_u8(R(31) + 128, (uint8_t)R(0));
    R(3) = R(31) + MS_LAYOUT;
    BL(0x8079079Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + MS_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x807907ACu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + MS_LAYOUT;
    BL(0x807907B4u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + 124);
    R(3) = R(31) + MS_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807907C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(7) = 0;
    R(0) = 1;
    R(5) = 0x80930000u;
    gm_set_u8(R(31) + 621, (uint8_t)R(7));
    R(6) = gm_u32(R(31) + 596);
    R(4) = 0x80930000u;
    gm_set_u8(R(31) + 620, (uint8_t)R(0));
    R(3) = 1;
    LFS(0, F_M1);
    LFS(3, R(6) + 76);
    LFS(2, R(6) + 80);
    FS(1, F(0) * F(3));
    LFS(0, F_2_5);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(R(31) + 600, 3);
    STFS(R(31) + 604, 1);
    STFS(R(31) + 608, 0);
    gm_set_u8(R(31) + 624, (uint8_t)R(7));
}

/* 0x80790830: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void ms_initLayout(GM_CTX) {
    I2_FN(0x80790830u);
    R(5) = 0;
    NV_R(31, MS_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 404;
    R(3) = R(3) + MS_LAYOUT;
    BL(0x80790860u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 124);
        R(3) = R(30) + MS_LAYOUT;
        R(4) = R(31) + 432;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8079088Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + MS_LAYOUT;
        R(4) = R(31) + 180;
        R(5) = 5;
        BL(0x8079089Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + MS_LAYOUT;
        R(4) = R(31) + 240;
        R(6) = 8;
        R(5) = MS_RO_4590;
        BL(0x807908B4u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + MS_LAYOUT;
        R(4) = R(31) + 344;
        R(6) = 50;
        R(5) = MS_RO_45B0;
        R(7) = 6;
        BL(0x807908D0u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(30) + MS_LAYOUT;
        BL(0x807908D8u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 584, R(3));
        R(3) = R(30) + MS_LAYOUT;
        R(4) = R(31) + 392;
        R(5) = R(30) + 588;
        R(6) = 2;
        BL(0x807908F0u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + MS_LAYOUT;
        R(4) = R(31) + 400;
        R(5) = R(30) + 596;
        R(6) = 1;
        BL(0x80790904u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = 1;
    }
}

/* 0x80790920: dModeSelect_c::preExecute (vtable 0x80947808 + 0x24) */
static void ms_preExecute(GM_CTX) {
    I2_FN(0x80790920u);
    BL(0x80790930u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = -1;
    BL(0x80790948u, isGameStop__8dGameComFUl_800B3B50);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    BL(0x8079095Cu, hle__Z20CheckIfWeCantDoStuffv);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80790980: dModeSelect_c::execute (vtable 0x80947808 + 0x20) */
static void ms_execute(GM_CTX) {
    I2_FN(0x80790980u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 620);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 621);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807909BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x807909C4u, hle_fn_2_232B0);
            R(3) = R(31) + MS_LAYOUT;
            BL(0x807909CCu, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 124);
            R(3) = R(31) + MS_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807909E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80790A00: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947808 + 0x60) */
static void ms_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80790A10: dModeSelect_c::draw (vtable 0x80947808 + 0x2C) */
static void ms_draw(GM_CTX) {
    I2_FN(0x80790A10u);
    R(0) = gm_u8(R(3) + 620);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 621);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 116;
            BL(0x80790A3Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80790A50: dModeSelect_c::doDelete (vtable 0x80947808 + 0x14) */
static void ms_doDelete(GM_CTX) {
    R(3) = R(3) + MS_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80790A60: probably the pane (+ 596) slid while + 624 is set: its x less + 608, set to + 600 once at or below + 604 (by use) */
static void ms_slidePane(GM_CTX) {
    GM_FN(0x80790A60u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 624);
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(3) + 596);
        LFS(1, R(3) + 608);
        R(0) = gm_u32(R(5) + 44);
        gm_set_u32(sp + 8, R(0));
        R(4) = gm_u32(R(5) + 48);
        LFS(0, sp + 8);
        R(0) = gm_u32(R(5) + 52);
        FS(1, F(0) - F(1));
        LFS(0, R(3) + 604);
        gm_set_u32(sp + 12, R(4));
        cr_fcmp(ctx, 0, F(1), F(0));
        gm_set_u32(sp + 16, R(0));
        STFS(sp + 8, 1);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(3) + 600);
            STFS(sp + 8, 0);
        }
        LFS(0, sp + 8);
        STFS(R(5) + 44, 0);
        LFS(0, sp + 12);
        STFS(R(5) + 48, 0);
        LFS(0, sp + 16);
        STFS(R(5) + 52, 0);
    }
}

/* 0x80790AE0: dModeSelect_c::initializeState_StartWait (its StateID's, sinit) */
static void ms_initializeState_StartWait(GM_CTX) {
    GM_FN(0x80790AE0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0;
    R(7) = gm_u32(R(3) + 596);
    LFS(2, R(3) + 600);
    R(6) = gm_u32(R(7) + 44);
    R(5) = gm_u32(R(7) + 48);
    R(4) = gm_u32(R(7) + 52);
    gm_set_u32(sp + 12, R(5));
    gm_set_u32(sp + 16, R(4));
    LFS(1, sp + 12);
    STFS(R(7) + 44, 2);
    LFS(0, sp + 16);
    STFS(R(7) + 48, 1);
    gm_set_u32(sp + 8, R(6));
    STFS(R(7) + 52, 0);
    STFS(sp + 8, 2);
    gm_set_u8(R(3) + 624, (uint8_t)R(0));
}

/* 0x80790B30: dModeSelect_c::executeState_StartWait (its StateID's, sinit) */
static void ms_executeState_StartWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 622);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0;
    gm_set_u8(R(3) + 622, (uint8_t)R(0));
    gm_set_u8(R(3) + 623, (uint8_t)R(0));
    R(4) = MS_SID_OPENANIMEENDWAIT;
    { uint32_t ea_ = R(3) + MS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80790B60: (empty; no StateID or vtable here refers to it) (by use) */
static void ms_noop_90b60(GM_CTX) {
    return;
}

/* 0x80790B70: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947808 + 0x68) */
static void ms_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80790B80: dModeSelect_c::finalizeState_StartWait (its StateID's, sinit) */
static void ms_finalizeState_StartWait(GM_CTX) {
    return;
}

/* 0x80790B90: dModeSelect_c::initializeState_OpenAnimeEndWait (its StateID's, sinit) */
static void ms_initializeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x80790B90u);
    NV_R(31, R(3));
    R(3) = R(3) + MS_LAYOUT;
    BL(0x80790BACu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + MS_LAYOUT;
    R(4) = 1;
    R(5) = 0;
    BL(0x80790BBCu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + MS_LAYOUT;
    R(4) = 2;
    R(5) = 0;
    BL(0x80790BCCu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + MS_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x80790BDCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80790BF0: dModeSelect_c::executeState_OpenAnimeEndWait (its StateID's, sinit) */
static void ms_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x80790BF0u);
    NV_R(31, R(3));
    R(3) = R(3) + MS_LAYOUT;
    BL(0x80790C0Cu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MS_STATE);
        R(3) = R(31) + MS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MS_SID_BUTTONCHANGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80790C30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80790C50: dModeSelect_c::finalizeState_OpenAnimeEndWait (its StateID's, sinit) */
static void ms_finalizeState_OpenAnimeEndWait(GM_CTX) {
    R(5) = 0;
    R(4) = -1;
    R(0) = 1;
    gm_set_u32(R(3) + 612, R(5));
    gm_set_u32(R(3) + 616, R(4));
    gm_set_u8(R(3) + 624, (uint8_t)R(0));
}

/* 0x80790C70: dModeSelect_c::initializeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void ms_initializeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x80790C70u);
    NV_R(31, R(3));
    R(3) = R(3) + MS_LAYOUT;
    BL(0x80790C8Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(4) = gm_u32(R(31) + 616);
    if (CMPS(R(4), 0) >= 0) {
        R(3) = R(31) + MS_LAYOUT;
        R(4) = R(4) + 5;
        R(5) = 0;
        BL(0x80790CA8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(4) = gm_u32(R(31) + 612);
    R(3) = R(31) + MS_LAYOUT;
    gm_set_u32(R(31) + 616, R(4));
    R(5) = 0;
    R(4) = R(4) + 1;
    BL(0x80790CC0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80790CE0: dModeSelect_c::executeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void ms_executeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x80790CE0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MS_LAYOUT;
    BL(0x80790D00u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MS_STATE);
        R(3) = R(31) + MS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MS_SID_SELECTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80790D24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80790D40: dModeSelect_c::finalizeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void ms_finalizeState_ButtonChangeAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80790D50: dModeSelect_c::initializeState_SelectWait (its StateID's, sinit) */
static void ms_initializeState_SelectWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 612);
    R(4) = 0;
    R(5) = 0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 588);
    SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib_800B44D0(ctx, base); return;
}

/* 0x80790D70: dModeSelect_c::executeState_SelectWait (its StateID's, sinit) */
static void ms_executeState_SelectWait(GM_CTX) {
    I2_FN(0x80790D70u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(4) = gm_u32(GAMEKEY_P);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(3) + 612);
    R(4) = R(4) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(6) = R(5);
    R(4) = gm_u32(R(4) + 28);
    R(0) = R(4) & 0x2u;
    CR0(ctx, R(0));
    int skip_1 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 0) == 0) {
            skip_1 = 1;
        }
        if (!skip_1) {
            R(6) = 0;
            skip_1 = 1;
        }
    }
    if (!skip_1) {
        R(0) = R(4) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(5), 1) != 0) {
                R(6) = 1;
            }
        }
    }
    if (CMPS(R(6), R(5)) != 0) {
        gm_set_u32(R(3) + 612, R(6));
        R(3) = 0x80430000u;
        R(4) = 120;
        R(5) = 1;
        R(3) = gm_u32(R(3) - 23416);
        BL(0x80790DF8u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(12) = gm_u32(R(31) + MS_STATE);
        R(3) = R(31) + MS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MS_SID_BUTTONCHANGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80790E14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 2304;
    R(3) = gm_u32(R(3) - 23448);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80790E34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + MS_STATE);
        R(3) = R(31) + MS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MS_SID_HITANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80790E58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80790E70: dModeSelect_c::finalizeState_SelectWait (its StateID's, sinit) */
static void ms_finalizeState_SelectWait(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 23864);
    hle_HideSelectCursor(ctx, base); return;
}

/* 0x80790E80: dModeSelect_c::initializeState_HitAnimeEndWait (its StateID's, sinit) */
static void ms_initializeState_HitAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 612);
    R(5) = 0;
    R(3) = R(3) + MS_LAYOUT;
    R(4) = R(4) + 3;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80790EA0: dModeSelect_c::executeState_HitAnimeEndWait (its StateID's, sinit) */
static void ms_executeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x80790EA0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MS_LAYOUT;
    BL(0x80790EC0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MS_STATE);
        R(3) = R(31) + MS_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MS_SID_EXITANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80790EE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80790F00: dModeSelect_c::finalizeState_HitAnimeEndWait (its StateID's, sinit) */
static void ms_finalizeState_HitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80790F10: dModeSelect_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ms_initializeState_ExitAnimeEndWait(GM_CTX) {
    R(4) = 7;
    R(5) = 0;
    R(3) = R(3) + MS_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80790F20: dModeSelect_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ms_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80790F20u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MS_LAYOUT;
    BL(0x80790F40u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        R(0) = 1;
        gm_set_u8(R(31) + 621, (uint8_t)R(3));
        R(3) = R(31) + MS_STATE;
        gm_set_u8(R(31) + 623, (uint8_t)R(0));
        R(4) = MS_SID_STARTWAIT;
        R(12) = gm_u32(R(31) + MS_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80790F74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80790F90: dModeSelect_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ms_finalizeState_ExitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80790FA0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void ms_stateFct_build(GM_CTX) {
    I2_FN(0x80790FA0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80790FD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80791000: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void ms_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80791010: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void ms_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80791030: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void ms_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80791050: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void ms_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80791070: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947808 + 0x5C) */
static void ms_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80791080: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947808 + 0x64) */
static void ms_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80791090: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947808 + 0x6C) */
static void ms_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807910A0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947808 + 0x70) */
static void ms_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807910B0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947808 + 0x74) */
static void ms_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807910C0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947808 + 0x78) */
static void ms_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807910D0: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947808 + 0x7C) */
static void ms_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80791170: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ms_sinit(GM_CTX) {
    I2_FN(0x80791170u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    NV_R(28, MS_BSS_3498);
    R(0) = gm_u8(R(28) + 384);
    NV_R(29, MS_PROFILE);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80930000u;
        R(0) = 1;
        LFS(0, F_2_5_4580);
        STFS(R(28) + 0, 0);
        gm_set_u8(R(28) + 384, (uint8_t)R(0));
    }
    R(3) = R(29) + 808;
    R(6) = R(29) + 820;
    R(5) = R(29) + 832;
    NV_R(27, gm_u32(R(29) + 808));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1024;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 16;
    R(10) = gm_u32(R(29) + 820);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 832);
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
    BL(0x80791214u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, MS_DATA_7B38);
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80790000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(31) + 5696;
    R(10) = gm_u32(sp + 200);
    R(5) = R(28) + 4;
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
    BL(0x8079127Cu, __register_global_object_8076D820);
    R(3) = R(29) + 844;
    R(6) = R(29) + 856;
    R(5) = R(29) + 868;
    NV_R(27, gm_u32(R(29) + 844));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1064;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 856);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 868);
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
    BL(0x807912DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 5696;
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
    BL(0x80791338u, __register_global_object_8076D820);
    R(3) = R(29) + 880;
    R(6) = R(29) + 892;
    R(5) = R(29) + 904;
    NV_R(27, gm_u32(R(29) + 880));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1104;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 892);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 904);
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
    BL(0x80791398u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 5696;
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
    BL(0x807913F4u, __register_global_object_8076D820);
    R(3) = R(29) + 916;
    R(6) = R(29) + 928;
    R(5) = R(29) + 940;
    NV_R(27, gm_u32(R(29) + 916));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1152;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 928);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 940);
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
    BL(0x80791454u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 5696;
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
    BL(0x807914B0u, __register_global_object_8076D820);
    R(3) = R(29) + 952;
    R(6) = R(29) + 964;
    R(5) = R(29) + 976;
    NV_R(27, gm_u32(R(29) + 952));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1188;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 964);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 976);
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
    BL(0x80791510u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 5696;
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
    BL(0x8079156Cu, __register_global_object_8076D820);
    R(3) = R(29) + 988;
    R(6) = R(29) + 1000;
    R(5) = R(29) + 1012;
    NV_R(27, gm_u32(R(29) + 988));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1232;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1000);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1012);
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
    BL(0x807915CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 5696;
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
    BL(0x80791628u, __register_global_object_8076D820);
    R(11) = sp + 256;
}

/* 0x80791730: the profile's build (MODEL_PLAY_ARROW): new dModelPlayArrow_c */
static void pa_build(GM_CTX) {
    I2_FN(0x80791730u);
    R(3) = 608;
    BL(0x80791744u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80791750u, hle_fn_2_23FB0);
    }
}

/* 0x80791760: dModelPlayArrow_c::dModelPlayArrow_c (by use: the build's constructor, the vtable 0x80947CC0) */
static void pa_ctor(GM_CTX) {
    I2_FN(0x80791760u);
    NV_R(30, R(3));
    BL(0x8079177Cu, __ct__7dBase_cFv_8006C420);
    R(3) = PA_VTABLE;
    R(10) = PA_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = PA_STATE_FCT_VT;
    R(7) = PA_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(5) = R(30) + 120;
    R(4) = R(30) + 116;
    R(3) = R(30) + PA_STATE_MGR;
    gm_set_u32(R(30) + PA_STATE, R(10));
    R(6) = PA_SID_STARTWAIT;
    gm_set_u32(R(30) + 116, R(9));
    gm_set_u32(R(30) + 120, R(8));
    gm_set_u32(R(30) + 124, R(7));
    gm_set_u32(R(30) + 128, R(30));
    gm_set_u32(R(30) + 132, R(31));
    BL(0x807917DCu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = R(30) + PA_LAYOUT;
    R(4) = PA_VTABLE2;
    gm_set_u32(R(30) + PA_STATE, R(4));
    BL(0x807917F0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    gm_set_u8(R(30) + 596, (uint8_t)R(31));
    R(3) = R(30);
}

/* 0x80791810: sFState_c<dModelPlayArrow_c>'s destructor (this, flags; vtable 0x80947D88) (by use) */
static void pa_state_dtor(GM_CTX) {
    I2_FN(0x80791810u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80791838u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80791850: sFStateFct_c<dModelPlayArrow_c>'s destructor (this, flags; vtable 0x80947D70) (by use) */
static void pa_stateFct_dtor(GM_CTX) {
    I2_FN(0x80791850u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80791878u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80791890: dStateMgr_c<dModelPlayArrow_c>'s destructor (this, flags; vtable 0x80947D40) (by use) */
static void pa_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80791890u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807918C4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807918D4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807918F0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void pa_sw_dtor(GM_CTX) {
    I2_FN(0x807918F0u);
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
            BL(0x80791928u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80791938u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80791960: dModelPlayArrow_c::dtor (vtable 0x80947CC0 + 0x48) */
static void pa_dtor(GM_CTX) {
    I2_FN(0x80791960u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 172;
    BL(0x80791990u, hle___dt__Q23m2d13EmbedLayout_cFv);
    { uint32_t a_ = R(30); R(0) = a_ + 0x70u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x807919ACu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x807919B8u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807919C8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807919F0: dModelPlayArrow_c::create (vtable 0x80947CC0 + 0x8) */
static void pa_create(GM_CTX) {
    I2_FN(0x807919F0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 596);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x80791A1Cu, hle_fn_2_24310);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(6) = 0;
    R(7) = 1;
    R(0) = 22;
    gm_set_u8(R(31) + 596, (uint8_t)R(7));
    R(3) = R(31) + PA_LAYOUT;
    R(4) = 0;
    gm_set_u8(R(31) + 597, (uint8_t)R(6));
    R(5) = 0;
    gm_set_u8(R(31) + 598, (uint8_t)R(6));
    gm_set_u8(R(31) + 599, (uint8_t)R(6));
    gm_set_u8(R(31) + 600, (uint8_t)R(7));
    gm_set_u8(R(31) + 601, (uint8_t)R(6));
    gm_set_u8(R(31) + 602, (uint8_t)R(7));
    gm_set_u32(R(31) + 604, R(6));
    gm_set_u8(R(31) + 184, (uint8_t)R(0));
    BL(0x80791A6Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + PA_LAYOUT;
    R(4) = 1;
    R(5) = 0;
    BL(0x80791A7Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + PA_LAYOUT;
    BL(0x80791A84u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + 180);
    R(3) = R(31) + PA_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80791A98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 580);
    R(3) = 1;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x80791AC0: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void pa_initLayout(GM_CTX) {
    I2_FN(0x80791AC0u);
    R(5) = 0;
    NV_R(31, PA_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 272;
    R(3) = R(3) + PA_LAYOUT;
    BL(0x80791AF0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 180);
        R(3) = R(30) + PA_LAYOUT;
        R(4) = R(31) + 312;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80791B1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + PA_LAYOUT;
        R(4) = R(31) + 152;
        R(5) = 4;
        BL(0x80791B2Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + PA_LAYOUT;
        R(4) = R(31) + 192;
        R(6) = 8;
        R(5) = PA_RO_45C8;
        BL(0x80791B44u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + PA_LAYOUT;
        BL(0x80791B4Cu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + PA_LAYOUT;
        R(4) = R(31) + 248;
        R(5) = R(30) + 584;
        R(6) = 2;
        BL(0x80791B64u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + PA_LAYOUT;
        R(4) = R(31) + 268;
        R(5) = R(30) + 592;
        R(6) = 1;
        BL(0x80791B78u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = 1;
    }
}

/* 0x80791BA0: dModelPlayArrow_c::preExecute (vtable 0x80947CC0 + 0x24) */
static void pa_preExecute(GM_CTX) {
    I2_FN(0x80791BA0u);
    BL(0x80791BB0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80791BC4u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80791BE0: dModelPlayArrow_c::execute (vtable 0x80947CC0 + 0x20) */
static void pa_execute(GM_CTX) {
    I2_FN(0x80791BE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 596);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 597);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80791C1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + PA_LAYOUT;
            BL(0x80791C24u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 180);
            R(3) = R(31) + PA_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80791C38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80791C50: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947CC0 + 0x60) */
static void pa_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80791C60: dModelPlayArrow_c::draw (vtable 0x80947CC0 + 0x2C) */
static void pa_draw(GM_CTX) {
    I2_FN(0x80791C60u);
    R(0) = gm_u8(R(3) + 596);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 597);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 172;
            BL(0x80791C8Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80791CA0: dModelPlayArrow_c::doDelete (vtable 0x80947CC0 + 0x14) */
static void pa_doDelete(GM_CTX) {
    R(3) = R(3) + PA_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80791CB0: the frame of the arrow's animation 2 or 3, whichever runs (+ 560's animators; the rodata default otherwise) (by use) */
static void pa_animFrame(GM_CTX) {
    I2_FN(0x80791CB0u);
    R(4) = 0x80930000u;
    LFS(31, F_0);
    R(4) = 2;
    NV_R(31, R(3));
    R(3) = R(3) + PA_LAYOUT;
    BL(0x80791CE0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 560);
        R(3) = gm_u32(R(3) + 80);
        LFS(31, R(3) + 8);
        FU(1) = FU(31);
        return;
    }
    R(3) = R(31) + PA_LAYOUT;
    R(4) = 3;
    BL(0x80791D04u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 560);
        R(3) = gm_u32(R(3) + 120);
        LFS(31, R(3) + 8);
    }
    FU(1) = FU(31);
}

/* 0x80791D40: dModelPlayArrow_c::initializeState_StartWait (its StateID's, sinit) */
static void pa_initializeState_StartWait(GM_CTX) {
    return;
}

/* 0x80791D50: dModelPlayArrow_c::executeState_StartWait (its StateID's, sinit) */
static void pa_executeState_StartWait(GM_CTX) {
    { uint32_t ea_ = R(3) + PA_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = PA_SID_ACTIONWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80791D70: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947CC0 + 0x68) */
static void pa_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80791D80: dModelPlayArrow_c::finalizeState_StartWait (its StateID's, sinit) */
static void pa_finalizeState_StartWait(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 598, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 580);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x80791DA0: dModelPlayArrow_c::initializeState_ActionWait (its StateID's, sinit) */
static void pa_initializeState_ActionWait(GM_CTX) {
    return;
}

/* 0x80791DB0: dModelPlayArrow_c::executeState_ActionWait (its StateID's, sinit) */
static void pa_executeState_ActionWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 604);
    R(4) = PA_BSS_3620;
    R(0) = R(5) - 2;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    int skip_2 = 0;
    if (CR_BIT(ctx, 1)) {
        R(0) = R(5) - 4;
        if (CMPU(R(0), 0x1u) <= 0) {
            skip_2 = 1;
        }
        if (!skip_2) {
            if (CMPS(R(5), 1) != 0) {
                if (CMPS(R(5), 6) == 0) {
                    { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
                    R(4) = R(4) + 336;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
                    return;
                }
                return;
            }
            { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(4) + 144;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ppc_call_indirect(ctx, base, ctx->ctr); return; }
        }
    }
    if (!skip_2) {
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(4) + 208;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 272;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 336;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80791E38: (empty; no StateID or vtable here refers to it) (by use) */
static void pa_noop_91e38(GM_CTX) {
    return;
}

/* 0x80791E40: dModelPlayArrow_c::finalizeState_ActionWait (its StateID's, sinit) */
static void pa_finalizeState_ActionWait(GM_CTX) {
    return;
}

/* 0x80791E50: dModelPlayArrow_c::initializeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void pa_initializeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x80791E50u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 599);
    R(0) = gm_u8(R(3) + 600);
    if (CMPU(R(4), R(0)) != 0) {
        R(4) = 0;
        R(5) = 0;
        R(3) = R(3) + 172;
        BL(0x80791E84u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(0) = gm_u8(R(31) + 600);
        gm_set_u8(R(31) + 599, (uint8_t)R(0));
    }
    R(3) = gm_u8(R(31) + 601);
    R(0) = gm_u8(R(31) + 602);
    if (CMPU(R(3), R(0)) != 0) {
        R(3) = R(31) + PA_LAYOUT;
        R(4) = 1;
        R(5) = 0;
        BL(0x80791EACu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(0) = gm_u8(R(31) + 602);
        gm_set_u8(R(31) + 601, (uint8_t)R(0));
    }
    R(0) = 1;
    gm_set_u8(R(31) + 598, (uint8_t)R(0));
}

/* 0x80791ED0: dModelPlayArrow_c::executeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void pa_executeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x80791ED0u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + PA_LAYOUT;
    BL(0x80791EF0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + PA_LAYOUT;
        R(4) = 1;
        BL(0x80791F04u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + PA_STATE);
            R(3) = R(31) + PA_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = PA_SID_ACTIONWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x80791F2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80791F40: dModelPlayArrow_c::finalizeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void pa_finalizeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x80791F40u);
    NV_R(30, R(3));
    BL(0x80791F60u, hle_fn_2_24500);
    R(0) = gm_u8(R(30) + 599);
    FU(31) = FU(1);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + PA_LAYOUT;
        R(4) = 2;
        BL(0x80791F7Cu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        FU(1) = FU(31);
        NV_R(31, gm_u32(R(30) + 560));
        { uint32_t ea_ = R(31) + 80; R(3) = ld32(base, ea_); R(31) = ea_; }
        BL(0x80791F8Cu, hle_fn_801637D0);
        R(3) = R(31);
        BL(0x80791F94u, hle_fn_801644D0);
    }
    R(0) = gm_u8(R(30) + 601);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + PA_LAYOUT;
        R(4) = 3;
        BL(0x80791FACu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        FU(1) = FU(31);
        NV_R(31, gm_u32(R(30) + 560));
        { uint32_t ea_ = R(31) + 120; R(3) = ld32(base, ea_); R(31) = ea_; }
        BL(0x80791FBCu, hle_fn_801637D0);
        R(3) = R(31);
        BL(0x80791FC4u, hle_fn_801644D0);
    }
    R(0) = 0;
    gm_set_u32(R(30) + 604, R(0));
    gm_set_u8(R(30) + 598, (uint8_t)R(0));
}

/* 0x80791FF0: dModelPlayArrow_c::initializeState_HitAnimeEndWait (its StateID's, sinit) */
static void pa_initializeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x80791FF0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 604);
    if (CMPS(R(0), 2) == 0) {
        R(4) = 2;
        R(3) = R(3) + 172;
        BL(0x8079201Cu, hle_fn_800C9490);
        R(3) = R(31) + PA_LAYOUT;
        R(4) = 4;
        R(5) = 0;
        BL(0x8079202Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(4) = 3;
        R(3) = R(3) + 172;
        BL(0x8079203Cu, hle_fn_800C9490);
        R(3) = R(31) + PA_LAYOUT;
        R(4) = 5;
        R(5) = 0;
        BL(0x8079204Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = 1;
    gm_set_u8(R(31) + 598, (uint8_t)R(0));
}

/* 0x80792070: dModelPlayArrow_c::executeState_HitAnimeEndWait (its StateID's, sinit) */
static void pa_executeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x80792070u);
    R(4) = 4;
    NV_R(31, R(3));
    R(3) = R(3) + PA_LAYOUT;
    BL(0x80792090u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + PA_LAYOUT;
        R(4) = 5;
        BL(0x807920A4u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + PA_STATE);
            R(3) = R(31) + PA_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = PA_SID_ACTIONWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807920CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807920E0: dModelPlayArrow_c::finalizeState_HitAnimeEndWait (its StateID's, sinit) */
static void pa_finalizeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x807920E0u);
    NV_R(30, R(3));
    BL(0x80792100u, hle_fn_2_24500);
    R(0) = gm_u32(R(30) + 604);
    FU(31) = FU(1);
    if (CMPS(R(0), 2) == 0) {
        R(3) = R(30) + PA_LAYOUT;
        R(4) = 2;
        BL(0x8079211Cu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        FU(1) = FU(31);
        NV_R(31, gm_u32(R(30) + 560));
        { uint32_t ea_ = R(31) + 80; R(3) = ld32(base, ea_); R(31) = ea_; }
        BL(0x8079212Cu, hle_fn_801637D0);
        R(3) = R(31);
        BL(0x80792134u, hle_fn_801644D0);
    } else {
        R(3) = R(30) + PA_LAYOUT;
        R(4) = 3;
        BL(0x80792144u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        FU(1) = FU(31);
        NV_R(31, gm_u32(R(30) + 560));
        { uint32_t ea_ = R(31) + 120; R(3) = ld32(base, ea_); R(31) = ea_; }
        BL(0x80792154u, hle_fn_801637D0);
        R(3) = R(31);
        BL(0x8079215Cu, hle_fn_801644D0);
    }
    R(0) = 0;
    gm_set_u32(R(30) + 604, R(0));
    gm_set_u8(R(30) + 598, (uint8_t)R(0));
}

/* 0x80792190: dModelPlayArrow_c::initializeState_LeftOrRightExitAnimeEndWait (its StateID's, sinit) */
static void pa_initializeState_LeftOrRightExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80792190u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 604);
    if (CMPS(R(0), 4) == 0) {
        R(4) = 2;
        R(3) = R(3) + 172;
        BL(0x807921BCu, hle_fn_800C9490);
        R(3) = R(31) + PA_LAYOUT;
        R(4) = 6;
        R(5) = 0;
        BL(0x807921CCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(0) = 0;
        gm_set_u8(R(31) + 599, (uint8_t)R(0));
        gm_set_u8(R(31) + 600, (uint8_t)R(0));
    } else {
        R(4) = 3;
        R(3) = R(3) + 172;
        BL(0x807921E8u, hle_fn_800C9490);
        R(3) = R(31) + PA_LAYOUT;
        R(4) = 7;
        R(5) = 0;
        BL(0x807921F8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(0) = 0;
        gm_set_u8(R(31) + 601, (uint8_t)R(0));
        gm_set_u8(R(31) + 602, (uint8_t)R(0));
    }
    R(0) = 1;
    gm_set_u8(R(31) + 598, (uint8_t)R(0));
}

/* 0x80792220: dModelPlayArrow_c::executeState_LeftOrRightExitAnimeEndWait (its StateID's, sinit) */
static void pa_executeState_LeftOrRightExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80792220u);
    R(4) = 6;
    NV_R(31, R(3));
    R(3) = R(3) + PA_LAYOUT;
    BL(0x80792240u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + PA_LAYOUT;
        R(4) = 7;
        BL(0x80792254u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + PA_STATE);
            R(3) = R(31) + PA_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = PA_SID_ONSTAGEANIMEENDWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x8079227Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80792290: dModelPlayArrow_c::finalizeState_LeftOrRightExitAnimeEndWait (its StateID's, sinit) */
static void pa_finalizeState_LeftOrRightExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 604, R(0));
    gm_set_u8(R(3) + 598, (uint8_t)R(0));
}

/* 0x807922A0: dModelPlayArrow_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void pa_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x807922A0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 599);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 2;
        R(3) = R(3) + 172;
        BL(0x807922CCu, hle_fn_800C9490);
        R(3) = R(31) + PA_LAYOUT;
        R(4) = 6;
        R(5) = 0;
        BL(0x807922DCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(0) = 0;
        gm_set_u8(R(31) + 599, (uint8_t)R(0));
        gm_set_u8(R(31) + 600, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 601);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + PA_LAYOUT;
        R(4) = 3;
        BL(0x80792300u, hle_fn_800C9490);
        R(3) = R(31) + PA_LAYOUT;
        R(4) = 7;
        R(5) = 0;
        BL(0x80792310u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(0) = 0;
        gm_set_u8(R(31) + 601, (uint8_t)R(0));
        gm_set_u8(R(31) + 602, (uint8_t)R(0));
    }
    R(0) = 1;
    gm_set_u8(R(31) + 598, (uint8_t)R(0));
}

/* 0x80792340: dModelPlayArrow_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void pa_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80792340u);
    R(4) = 6;
    NV_R(31, R(3));
    R(3) = R(3) + PA_LAYOUT;
    BL(0x80792360u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + PA_LAYOUT;
        R(4) = 7;
        BL(0x80792374u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + PA_STATE);
            R(3) = R(31) + PA_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = PA_SID_STARTWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x8079239Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807923B0: dModelPlayArrow_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void pa_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 604, R(0));
    gm_set_u8(R(3) + 597, (uint8_t)R(0));
    gm_set_u8(R(3) + 598, (uint8_t)R(0));
}

/* 0x807923D0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void pa_stateFct_build(GM_CTX) {
    I2_FN(0x807923D0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80792400u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80792430: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void pa_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80792440: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void pa_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80792460: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void pa_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80792480: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void pa_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807924A0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947CC0 + 0x5C) */
static void pa_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807924B0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947CC0 + 0x64) */
static void pa_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807924C0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947CC0 + 0x6C) */
static void pa_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807924D0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947CC0 + 0x70) */
static void pa_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807924E0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947CC0 + 0x74) */
static void pa_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807924F0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947CC0 + 0x78) */
static void pa_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80792500: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80947CC0 + 0x7C) */
static void pa_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807925A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void pa_sinit(GM_CTX) {
    I2_FN(0x807925A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    NV_R(29, PA_PROFILE);
    R(3) = R(29) + 688;
    NV_R(27, gm_u32(R(29) + 688));
    R(6) = R(29) + 700;
    R(5) = R(29) + 712;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, PA_BSS_3620);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 904;
    R(10) = gm_u32(R(29) + 700);
    R(3) = R(28) + 16;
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
    BL(0x80792624u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, PA_DATA_8008);
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80790000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(31) + 10832;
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
    BL(0x8079268Cu, __register_global_object_8076D820);
    R(3) = R(29) + 724;
    R(6) = R(29) + 736;
    R(5) = R(29) + 748;
    NV_R(27, gm_u32(R(29) + 724));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 944;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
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
    BL(0x807926ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 10832;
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
    BL(0x80792748u, __register_global_object_8076D820);
    R(3) = R(29) + 760;
    R(6) = R(29) + 772;
    R(5) = R(29) + 784;
    NV_R(27, gm_u32(R(29) + 760));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 984;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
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
    BL(0x807927A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 10832;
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
    BL(0x80792804u, __register_global_object_8076D820);
    R(3) = R(29) + 796;
    R(6) = R(29) + 808;
    R(5) = R(29) + 820;
    NV_R(27, gm_u32(R(29) + 796));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1032;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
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
    BL(0x80792864u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 10832;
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
    BL(0x807928C0u, __register_global_object_8076D820);
    R(3) = R(29) + 832;
    R(6) = R(29) + 844;
    R(5) = R(29) + 856;
    NV_R(27, gm_u32(R(29) + 832));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1076;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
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
    BL(0x80792920u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 10832;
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
    BL(0x8079297Cu, __register_global_object_8076D820);
    R(3) = R(29) + 868;
    R(6) = R(29) + 880;
    R(5) = R(29) + 892;
    NV_R(27, gm_u32(R(29) + 868));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1132;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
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
    BL(0x807929DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 10832;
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
    BL(0x80792A38u, __register_global_object_8076D820);
    R(11) = sp + 256;
}

/* 0x80792B40: the profile's build (MODEL_PLAY_BASE): new dModelPlayBase_c */
static void pb_build(GM_CTX) {
    I2_FN(0x80792B40u);
    R(3) = 652;
    BL(0x80792B54u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80792B60u, hle_fn_2_253C0);
    }
}

/* 0x80792B70: dModelPlayBase_c::dModelPlayBase_c (by use: the build's constructor, the vtable 0x809482E0) */
static void pb_ctor(GM_CTX) {
    I2_FN(0x80792B70u);
    NV_R(30, R(3));
    BL(0x80792B8Cu, __ct__7dBase_cFv_8006C420);
    R(3) = PB_VTABLE;
    R(10) = PB_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = PB_STATE_FCT_VT;
    R(7) = PB_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(5) = R(30) + 120;
    R(4) = R(30) + 116;
    R(3) = R(30) + PB_STATE_MGR;
    gm_set_u32(R(30) + PB_STATE, R(10));
    R(6) = PB_SID_STARTWAIT;
    gm_set_u32(R(30) + 116, R(9));
    gm_set_u32(R(30) + 120, R(8));
    gm_set_u32(R(30) + 124, R(7));
    gm_set_u32(R(30) + 128, R(30));
    gm_set_u32(R(30) + 132, R(31));
    BL(0x80792BECu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = R(30) + PB_LAYOUT;
    R(4) = PB_VTABLE2;
    gm_set_u32(R(30) + PB_STATE, R(4));
    BL(0x80792C00u, hle___ct__Q23m2d13EmbedLayout_cFv);
    gm_set_u8(R(30) + 636, (uint8_t)R(31));
    R(3) = R(30);
}

/* 0x80792C20: sFState_c<dModelPlayBase_c>'s destructor (this, flags; vtable 0x809483A8) (by use) */
static void pb_state_dtor(GM_CTX) {
    I2_FN(0x80792C20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80792C48u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80792C60: sFStateFct_c<dModelPlayBase_c>'s destructor (this, flags; vtable 0x80948390) (by use) */
static void pb_stateFct_dtor(GM_CTX) {
    I2_FN(0x80792C60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80792C88u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80792CA0: dStateMgr_c<dModelPlayBase_c>'s destructor (this, flags; vtable 0x80948360) (by use) */
static void pb_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80792CA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80792CD4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80792CE4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80792D00: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void pb_sw_dtor(GM_CTX) {
    I2_FN(0x80792D00u);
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
            BL(0x80792D38u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80792D48u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80792D70: dModelPlayBase_c::dtor (vtable 0x809482E0 + 0x48) */
static void pb_dtor(GM_CTX) {
    I2_FN(0x80792D70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 172;
    BL(0x80792DA0u, hle___dt__Q23m2d13EmbedLayout_cFv);
    { uint32_t a_ = R(30); R(0) = a_ + 0x70u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80792DBCu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x80792DC8u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80792DD8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80792E00: dModelPlayBase_c::create (vtable 0x809482E0 + 0x8) */
static void pb_create(GM_CTX) {
    I2_FN(0x80792E00u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 636);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x80792E2Cu, hle_fn_2_256F0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = 0;
    R(3) = 1;
    gm_set_u8(R(31) + 636, (uint8_t)R(3));
    R(3) = R(31);
    gm_set_u8(R(31) + 637, (uint8_t)R(0));
    gm_set_u8(R(31) + 638, (uint8_t)R(0));
    gm_set_u8(R(31) + 639, (uint8_t)R(0));
    gm_set_u8(R(31) + 640, (uint8_t)R(0));
    BL(0x80792E60u, hle_fn_2_257E0);
    R(3) = R(31);
    BL(0x80792E68u, hle_fn_2_25880);
    R(0) = 20;
    gm_set_u8(R(31) + 184, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 580);
    R(3) = 1;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x80792EA0: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void pb_initLayout(GM_CTX) {
    I2_FN(0x80792EA0u);
    R(5) = 0;
    NV_R(31, PB_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 584;
    R(3) = R(3) + PB_LAYOUT;
    BL(0x80792ED0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 180);
        R(3) = R(30) + PB_LAYOUT;
        R(4) = R(31) + 616;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80792EFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + PB_LAYOUT;
        R(4) = R(31) + 176;
        R(5) = 5;
        BL(0x80792F0Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + PB_LAYOUT;
        R(4) = R(31) + 232;
        R(6) = 5;
        R(5) = PB_RO_45F0;
        BL(0x80792F24u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + PB_LAYOUT;
        BL(0x80792F2Cu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + PB_LAYOUT;
        R(4) = R(31) + 304;
        R(5) = PB_RO_4604;
        R(6) = 302;
        R(7) = 3;
        BL(0x80792F4Cu, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(30) + PB_LAYOUT;
        R(4) = R(31) + 332;
        R(5) = R(30) + 584;
        R(6) = 1;
        BL(0x80792F60u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = R(30) + PB_LAYOUT;
        R(4) = R(31) + 536;
        R(5) = R(30) + 588;
        R(6) = 12;
        BL(0x80792F74u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = 1;
    }
}

/* 0x80792F90: the save's star coins counted (fn_800CE210 for each world (10), course (42) and coin (3)) into + 648 (by use) */
static void pb_countStarCoins(GM_CTX) {
    I2_FN(0x80792F90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80430000u;
    NV_R(26, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    R(4) = -1;
    BL(0x80792FB8u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(31, R(3));
    NV_R(30, 0);
    NV_R(29, 0);
    for (;;) {
        NV_R(28, 0);
        for (;;) {
            NV_R(27, 0);
            for (;;) {
                R(3) = R(31);
                R(4) = R(29);
                R(5) = R(28);
                R(6) = R(27);
                BL(0x80792FE0u, hle_fn_800CE210);
                R(0) = R(3) & 0xFFu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    NV_R(30, R(30) + 1);
                }
                NV_R(27, R(27) + 1);
                if (CMPU(R(27), 0x3u) >= 0) break;
                GM_LOOP();
            }
            NV_R(28, R(28) + 1);
            if (CMPS(R(28), 42) >= 0) break;
            GM_LOOP();
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 10) >= 0) break;
        GM_LOOP();
    }
    gm_set_u32(R(26) + 648, R(30));
    R(11) = sp + 32;
}

/* 0x80793030: the count (+ 648) into the text box (+ 584) (dGameCom::LayoutDispNumber) (by use) */
static void pb_dispStarCoins(GM_CTX) {
    R(5) = gm_u32(R(3) + 584);
    R(4) = PB_DATA_82C0;
    R(6) = 1;
    R(3) = R(3) + 648;
    LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60(ctx, base); return;
}

/* 0x80793050: dModelPlayBase_c::preExecute (vtable 0x809482E0 + 0x24) */
static void pb_preExecute(GM_CTX) {
    I2_FN(0x80793050u);
    BL(0x80793060u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80793074u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80793090: dModelPlayBase_c::execute (vtable 0x809482E0 + 0x20) */
static void pb_execute(GM_CTX) {
    I2_FN(0x80793090u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 640);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 640, (uint8_t)R(0));
        BL(0x807930BCu, hle_fn_2_25880);
    }
    R(0) = gm_u8(R(31) + 636);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 637);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + PB_STATE);
            R(3) = R(31) + PB_STATE;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807930E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + PB_LAYOUT;
            BL(0x807930F0u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 180);
            R(3) = R(31) + PB_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80793104u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80793120: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809482E0 + 0x60) */
static void pb_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80793130: dModelPlayBase_c::draw (vtable 0x809482E0 + 0x2C) */
static void pb_draw(GM_CTX) {
    I2_FN(0x80793130u);
    R(0) = gm_u8(R(3) + 636);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 637);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 172;
            BL(0x8079315Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80793170: dModelPlayBase_c::doDelete (vtable 0x809482E0 + 0x14) */
static void pb_doDelete(GM_CTX) {
    R(3) = R(3) + PB_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80793180: the effect Wm_2d_moviecoinvanish at the pane + 584 (GetPosForLayoutEffect, mEf::createEffect) (by use) */
static void pb_effectCoinVanish(GM_CTX) {
    I2_FN(0x80793180u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(30, gm_u32(R(3) + 584));
    R(3) = 0x80930000u;
    LFS(0, F_0_4610);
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
    BL(0x80793220u, GetPosForLayoutEffect__FP7Point3db_800B37E0);
    R(5) = sp + 8;
    R(3) = PB_DATA_82C4;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x8079323Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80793260: dModelPlayBase_c::initializeState_StartWait (its StateID's, sinit) */
static void pb_initializeState_StartWait(GM_CTX) {
    R(4) = 0;
    R(5) = 0;
    R(3) = R(3) + PB_LAYOUT;
    hle_resetAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x80793270: dModelPlayBase_c::executeState_StartWait (its StateID's, sinit) */
static void pb_executeState_StartWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 638, (uint8_t)R(0));
    R(4) = 0x80990000u;
    { uint32_t ea_ = R(3) + PB_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 14320;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80793290: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809482E0 + 0x68) */
static void pb_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807932A0: dModelPlayBase_c::finalizeState_StartWait (its StateID's, sinit) */
static void pb_finalizeState_StartWait(GM_CTX) {
    return;
}

/* 0x807932B0: dModelPlayBase_c::initializeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void pb_initializeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807932B0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 580);
    R(3) = R(3) + PB_LAYOUT;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    BL(0x807932E0u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + PB_LAYOUT;
    R(4) = 1;
    R(5) = 0;
    BL(0x807932F0u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + PB_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x80793300u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = 0x80430000u;
    R(4) = 167;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x80793314u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(0) = 1;
    gm_set_u8(R(31) + 639, (uint8_t)R(0));
}

/* 0x80793330: dModelPlayBase_c::executeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void pb_executeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x80793330u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + PB_LAYOUT;
    BL(0x80793350u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + PB_STATE);
        R(3) = R(31) + PB_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = PB_SID_ACTIONWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80793374u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80793390: dModelPlayBase_c::finalizeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void pb_finalizeState_OnStageAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 639, (uint8_t)R(0));
}

/* 0x807933A0: dModelPlayBase_c::initializeState_ActionWait (its StateID's, sinit) */
static void pb_initializeState_ActionWait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 644, R(0));
}

/* 0x807933B0: dModelPlayBase_c::executeState_ActionWait (its StateID's, sinit) */
static void pb_executeState_ActionWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 644);
    R(4) = PB_BSS_37A0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_3 = 0;
    int skip_4 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_3 = 1;
        }
        if (!skip_3) {
            if (CMPS(R(0), 3) == 0) {
                skip_4 = 1;
            }
            if (!skip_4) {
                if (CMPS(R(0), 4) == 0) {
                    { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
                    R(4) = R(4) + 336;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
                    return;
                }
                return;
            }
        }
    }
    if (!skip_4) {
        if (!skip_3) {
            { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(4) + 208;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ppc_call_indirect(ctx, base, ctx->ctr); return; }
        }
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(4) + 208;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 272;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 336;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80793430: (empty; no StateID or vtable here refers to it) (by use) */
static void pb_noop_93430(GM_CTX) {
    return;
}

/* 0x80793440: dModelPlayBase_c::finalizeState_ActionWait (its StateID's, sinit) */
static void pb_finalizeState_ActionWait(GM_CTX) {
    return;
}

/* 0x80793450: dModelPlayBase_c::initializeState_DateScroll (its StateID's, sinit) */
static void pb_initializeState_DateScroll(GM_CTX) {
    I2_FN(0x80793450u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 644);
    if (CMPS(R(0), 1) == 0) {
        R(4) = 2;
        R(5) = 0;
        R(3) = R(3) + 172;
        BL(0x80793480u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(4) = 1;
        R(5) = 0;
        R(3) = R(3) + 172;
        BL(0x80793494u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = 1;
    gm_set_u8(R(31) + 639, (uint8_t)R(0));
    R(3) = 0x80430000u;
    R(4) = 125;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x807934B0u, hle_startSystemSe__11SndAudioMgrFUiUl);
}

/* 0x807934D0: dModelPlayBase_c::executeState_DateScroll (its StateID's, sinit) */
static void pb_executeState_DateScroll(GM_CTX) {
    I2_FN(0x807934D0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + PB_LAYOUT;
    BL(0x807934F0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + PB_STATE);
        R(3) = R(31) + PB_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = PB_SID_ACTIONWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80793514u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80793530: dModelPlayBase_c::finalizeState_DateScroll (its StateID's, sinit) */
static void pb_finalizeState_DateScroll(GM_CTX) {
    I2_FN(0x80793530u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 644);
    if (CMPS(R(0), 1) == 0) {
        R(4) = 2;
        R(5) = 0;
        R(3) = R(3) + 172;
        BL(0x80793560u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(4) = 1;
        R(5) = 0;
        R(3) = R(3) + 172;
        BL(0x80793574u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = 0;
    gm_set_u8(R(31) + 639, (uint8_t)R(0));
}

/* 0x80793590: dModelPlayBase_c::initializeState_CollectionCoinCount (its StateID's, sinit) */
static void pb_initializeState_CollectionCoinCount(GM_CTX) {
    I2_FN(0x80793590u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 648);
    R(0) = R(4) - 1;
    gm_set_u32(R(3) + 648, R(0));
    BL(0x807935B4u, hle_fn_2_25880);
    R(3) = R(31) + PB_LAYOUT;
    R(4) = 3;
    R(5) = 0;
    BL(0x807935C4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31);
    BL(0x807935CCu, hle_fn_2_259D0);
    R(0) = 1;
    gm_set_u8(R(31) + 639, (uint8_t)R(0));
    R(3) = 0x80430000u;
    R(4) = 168;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x807935E8u, hle_startSystemSe__11SndAudioMgrFUiUl);
}

/* 0x80793600: dModelPlayBase_c::executeState_CollectionCoinCount (its StateID's, sinit) */
static void pb_executeState_CollectionCoinCount(GM_CTX) {
    I2_FN(0x80793600u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + PB_LAYOUT;
    BL(0x80793620u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + PB_STATE);
        R(3) = R(31) + PB_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = PB_SID_ACTIONWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80793644u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80793660: dModelPlayBase_c::finalizeState_CollectionCoinCount (its StateID's, sinit) */
static void pb_finalizeState_CollectionCoinCount(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 639, (uint8_t)R(0));
}

/* 0x80793670: dModelPlayBase_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void pb_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80793670u);
    R(4) = 4;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + PB_LAYOUT;
    BL(0x80793694u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 639, (uint8_t)R(0));
}

/* 0x807936B0: dModelPlayBase_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void pb_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x807936B0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + PB_LAYOUT;
    BL(0x807936D0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + PB_STATE);
        R(3) = R(31) + PB_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = PB_SID_STARTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807936F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80793710: dModelPlayBase_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void pb_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    R(4) = 1;
    gm_set_u8(R(3) + 638, (uint8_t)R(4));
    gm_set_u8(R(3) + 637, (uint8_t)R(0));
    gm_set_u8(R(3) + 639, (uint8_t)R(0));
}

/* 0x80793730: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void pb_stateFct_build(GM_CTX) {
    I2_FN(0x80793730u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80793760u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80793790: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void pb_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807937A0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void pb_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807937C0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void pb_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807937E0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void pb_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80793800: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809482E0 + 0x5C) */
static void pb_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80793810: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809482E0 + 0x64) */
static void pb_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80793820: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809482E0 + 0x6C) */
static void pb_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80793830: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809482E0 + 0x70) */
static void pb_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80793840: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809482E0 + 0x74) */
static void pb_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80793850: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809482E0 + 0x78) */
static void pb_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80793860: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809482E0 + 0x7C) */
static void pb_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80793900: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void pb_sinit(GM_CTX) {
    I2_FN(0x80793900u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    NV_R(29, PB_PROFILE);
    R(3) = R(29) + 1024;
    NV_R(27, gm_u32(R(29) + 1024));
    R(6) = R(29) + 1036;
    R(5) = R(29) + 1048;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, PB_BSS_37A0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1240;
    R(10) = gm_u32(R(29) + 1036);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1048);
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
    BL(0x80793984u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, PB_DATA_8618);
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80790000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(31) + 15792;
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
    BL(0x807939ECu, __register_global_object_8076D820);
    R(3) = R(29) + 1060;
    R(6) = R(29) + 1072;
    R(5) = R(29) + 1084;
    NV_R(27, gm_u32(R(29) + 1060));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1276;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1072);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1084);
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
    BL(0x80793A4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 15792;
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
    BL(0x80793AA8u, __register_global_object_8076D820);
    R(3) = R(29) + 1096;
    R(6) = R(29) + 1108;
    R(5) = R(29) + 1120;
    NV_R(27, gm_u32(R(29) + 1096));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1324;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1108);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1120);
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
    BL(0x80793B08u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 15792;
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
    BL(0x80793B64u, __register_global_object_8076D820);
    R(3) = R(29) + 1132;
    R(6) = R(29) + 1144;
    R(5) = R(29) + 1156;
    NV_R(27, gm_u32(R(29) + 1132));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1364;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1144);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1156);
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
    BL(0x80793BC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 15792;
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
    BL(0x80793C20u, __register_global_object_8076D820);
    R(3) = R(29) + 1168;
    R(6) = R(29) + 1180;
    R(5) = R(29) + 1192;
    NV_R(27, gm_u32(R(29) + 1168));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1404;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1180);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1192);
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
    BL(0x80793C80u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 15792;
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
    BL(0x80793CDCu, __register_global_object_8076D820);
    R(3) = R(29) + 1204;
    R(6) = R(29) + 1216;
    R(5) = R(29) + 1228;
    NV_R(27, gm_u32(R(29) + 1204));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1452;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1216);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1228);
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
    BL(0x80793D3Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 15792;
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
    BL(0x80793D98u, __register_global_object_8076D820);
    R(11) = sp + 256;
}

/* 0x80793EA0: the profile's build (MODEL_PLAY_DATE): new dModelPlayDate_c */
static void pd_build(GM_CTX) {
    I2_FN(0x80793EA0u);
    R(3) = 672;
    BL(0x80793EB4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80793EC0u, hle_fn_2_26720);
    }
}

/* 0x80793ED0: dModelPlayDate_c::dModelPlayDate_c (by use: the build's constructor, the vtable 0x809488F0) */
static void pd_ctor(GM_CTX) {
    I2_FN(0x80793ED0u);
    NV_R(30, R(3));
    BL(0x80793EECu, __ct__7dBase_cFv_8006C420);
    R(3) = PD_VTABLE;
    R(10) = PD_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = PD_STATE_FCT_VT;
    R(7) = PD_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(5) = R(30) + 120;
    R(4) = R(30) + 116;
    R(3) = R(30) + PD_STATE_MGR;
    gm_set_u32(R(30) + PD_STATE, R(10));
    R(6) = PD_SID_ACTIONWAIT;
    gm_set_u32(R(30) + 116, R(9));
    gm_set_u32(R(30) + 120, R(8));
    gm_set_u32(R(30) + 124, R(7));
    gm_set_u32(R(30) + 128, R(30));
    gm_set_u32(R(30) + 132, R(31));
    BL(0x80793F4Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = R(30) + PD_LAYOUT;
    R(4) = PD_VTABLE2;
    gm_set_u32(R(30) + PD_STATE, R(4));
    BL(0x80793F60u, hle___ct__Q23m2d13EmbedLayout_cFv);
    gm_set_u8(R(30) + 632, (uint8_t)R(31));
    R(3) = R(30);
}

/* 0x80793F80: sFState_c<dModelPlayDate_c>'s destructor (this, flags; vtable 0x809489B8) (by use) */
static void pd_state_dtor(GM_CTX) {
    I2_FN(0x80793F80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80793FA8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80793FC0: sFStateFct_c<dModelPlayDate_c>'s destructor (this, flags; vtable 0x809489A0) (by use) */
static void pd_stateFct_dtor(GM_CTX) {
    I2_FN(0x80793FC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80793FE8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80794000: dStateMgr_c<dModelPlayDate_c>'s destructor (this, flags; vtable 0x80948970) (by use) */
static void pd_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80794000u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80794034u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80794044u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80794060: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void pd_sw_dtor(GM_CTX) {
    I2_FN(0x80794060u);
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
            BL(0x80794098u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807940A8u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807940D0: dModelPlayDate_c::dtor (vtable 0x809488F0 + 0x48) */
static void pd_dtor(GM_CTX) {
    I2_FN(0x807940D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 172;
    BL(0x80794100u, hle___dt__Q23m2d13EmbedLayout_cFv);
    { uint32_t a_ = R(30); R(0) = a_ + 0x70u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8079411Cu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x80794128u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80794138u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80794160: dModelPlayDate_c::create (vtable 0x809488F0 + 0x8) */
static void pd_create(GM_CTX) {
    I2_FN(0x80794160u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8079418Cu, hle_fn_2_26A90);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(6) = 0;
    R(0) = 8;
    R(3) = 1;
    gm_set_u8(R(31) + 632, (uint8_t)R(3));
    R(3) = R(31) + PD_LAYOUT;
    R(4) = 0;
    gm_set_u8(R(31) + 633, (uint8_t)R(6));
    R(5) = 0;
    gm_set_u8(R(31) + 634, (uint8_t)R(6));
    gm_set_u8(R(31) + 635, (uint8_t)R(6));
    gm_set_u32(R(31) + 636, R(0));
    gm_set_u32(R(31) + 640, R(0));
    gm_set_u32(R(31) + 644, R(6));
    gm_set_u32(R(31) + 656, R(6));
    BL(0x807941D8u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 21;
    gm_set_u8(R(31) + 184, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 580);
    R(3) = 0x80930000u;
    LFS(0, F_0_01);
    R(3) = R(31) + PD_LAYOUT;
    R(0) = gm_u8(R(4) + 187);
    STFS(sp + 8, 0);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 580);
    STFS(sp + 12, 0);
    STFS(R(4) + 68, 0);
    STFS(R(4) + 72, 0);
    R(12) = gm_u32(R(31) + 180);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80794224u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80794240: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void pd_initLayout(GM_CTX) {
    I2_FN(0x80794240u);
    NV_R(31, PD_PROFILE);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 304);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 180);
        R(4) = R(31) + 600;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        R(3) = R(3) + 172;
        { ctx->lr = 0x80794290u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + PD_LAYOUT;
        R(4) = R(31) + 224;
        R(5) = 6;
        BL(0x807942A0u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + PD_LAYOUT;
        R(4) = R(31) + 264;
        R(6) = 6;
        R(5) = PD_RO_4620;
        BL(0x807942B8u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + PD_LAYOUT;
        BL(0x807942C0u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + PD_LAYOUT;
        R(4) = R(31) + 352;
        R(5) = PD_RO_4638;
        R(6) = 302;
        R(7) = 4;
        BL(0x807942E0u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(30) + PD_LAYOUT;
        R(4) = R(31) + 456;
        R(5) = R(30) + 584;
        R(6) = 5;
        BL(0x807942F4u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = R(30) + PD_LAYOUT;
        R(4) = R(31) + 548;
        R(5) = R(30) + 604;
        R(6) = 5;
        BL(0x80794308u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + PD_LAYOUT;
        R(4) = R(31) + 580;
        R(5) = R(30) + 624;
        R(6) = 1;
        BL(0x8079431Cu, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(30) + PD_LAYOUT;
        R(4) = R(31) + 596;
        R(5) = R(30) + 628;
        R(6) = 1;
        BL(0x80794330u, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
        R(3) = 1;
    }
}

/* 0x80794350: dModelPlayDate_c::preExecute (vtable 0x809488F0 + 0x24) */
static void pd_preExecute(GM_CTX) {
    I2_FN(0x80794350u);
    BL(0x80794360u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80794374u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80794390: dModelPlayDate_c::execute (vtable 0x809488F0 + 0x20) */
static void pd_execute(GM_CTX) {
    I2_FN(0x80794390u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 633);
        if (CMPS(R(0), 0) != 0) {
            BL(0x807943C0u, hle_fn_2_26CC0);
            R(12) = gm_u32(R(31) + PD_STATE);
            R(3) = R(31) + PD_STATE;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807943D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + PD_LAYOUT;
            BL(0x807943DCu, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 180);
            R(3) = R(31) + PD_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807943F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80794410: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809488F0 + 0x60) */
static void pd_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80794420: dModelPlayDate_c::draw (vtable 0x809488F0 + 0x2C) */
static void pd_draw(GM_CTX) {
    I2_FN(0x80794420u);
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 633);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 172;
            BL(0x8079444Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80794460: dModelPlayDate_c::doDelete (vtable 0x809488F0 + 0x14) */
static void pd_doDelete(GM_CTX) {
    R(3) = R(3) + PD_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80794470: the date's texts and numbers for its movie (dMessage_c, WriteBMGToTextBox, dGameCom::LayoutDispNumber) (by use) */
static void pd_setTexts(GM_CTX) {
    I2_FN(0x80794470u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x8079448Cu, hle_getMesRes__10dMessage_cFv);
    R(0) = gm_u8(R(30) + 634);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    R(4) = gm_u32(R(30) + 648);
    R(0) = 0;
    gm_set_u8(R(30) + 634, (uint8_t)R(0));
    R(3) = sp + 8;
    R(0) = R(4) + 1;
    R(5) = 1;
    gm_set_u32(sp + 8, R(0));
    R(4) = gm_u32(R(30) + 592);
    BL(0x807944C0u, InsertIntIntoTextBox1_800B3BE0);
    R(0) = gm_u32(R(30) + 652);
    if (CMPS(R(0), 19) <= 0) {
        R(4) = gm_u32(R(30) + 596);
        R(3) = 0x66660000u;
        R(5) = R(3) + 26215;
        R(6) = 1;
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 600);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 652);
        R(3) = R(3) + 1;
        R(0) = R(3);
        for (;;) {
            if (CMPS(R(0), 10) < 0) break;
            GM_LOOP();
            R(0) = (((int64_t)(int32_t)R(5) * (int32_t)R(0)) >> 32);
            R(6) = R(6) + 1;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (v_ >> 2); }
            R(4) = rotl32(R(0), 1) & 0x1u;
            R(0) = R(0) + R(4);
        }
        R(4) = sp + 24;
        R(5) = 16;
        R(7) = 0;
        BL(0x8079453Cu, hle_fn_800CDDB0);
        R(3) = gm_u32(R(30) + 596);
        R(4) = R(31);
        R(8) = sp + 24;
        R(5) = 302;
        R(6) = 22;
        R(7) = 1;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8079455Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    } else {
        R(3) = gm_u32(R(30) + 596);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 600);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 652);
        R(0) = R(3) - 21;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(6) = 23;
        }
        R(0) = R(3) - 23;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(0) = gm_u32(R(30) + 648);
            R(6) = 24;
            if (CMPS(R(0), 7) == 0) {
                R(6) = 27;
            }
        }
        if (CMPS(R(3), 20) == 0) {
            R(6) = 25;
        }
        if (CMPS(R(3), 37) == 0) {
            R(6) = 26;
        }
        R(3) = gm_u32(R(30) + 600);
        R(4) = R(31);
        R(5) = 302;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x807945E8u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    }
    R(5) = gm_u32(R(30) + 588);
    R(3) = R(30) + 644;
    R(6) = 1;
    R(4) = PD_DATA_88C0;
    BL(0x80794600u, LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60);
    R(0) = gm_u32(R(30) + 660);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(30) + 580);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        return;
    }
    R(3) = gm_u32(R(30) + 580);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(0) = gm_u32(R(30) + 660);
    if (CMPS(R(0), 1) == 0) {
        R(3) = gm_u32(R(30) + 608);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        return;
    }
    R(3) = gm_u32(R(30) + 608);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(0) = gm_u32(R(30) + 660);
    if (CMPS(R(0), 3) == 0) {
        R(3) = gm_u32(R(30) + 612);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 624);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    } else {
        R(5) = gm_u32(R(30) + 612);
        R(3) = 0x80930000u;
        LFS(0, F_1);
        R(4) = 255;
        R(0) = gm_u8(R(5) + 187);
        STFS(sp + 16, 0);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(5) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 612);
        STFS(sp + 20, 0);
        gm_set_u8(R(3) + 184, (uint8_t)R(4));
        R(3) = gm_u32(R(30) + 624);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 624);
        STFS(R(3) + 68, 0);
        STFS(R(3) + 72, 0);
        R(3) = gm_u32(R(30) + 624);
        gm_set_u8(R(3) + 184, (uint8_t)R(4));
    }
    R(0) = gm_u32(R(30) + 664);
    R(5) = PD_RO_4648;
    R(3) = gm_u32(R(30) + 584);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(31);
    R(6) = gm_u32(R(5) + R(0));
    R(5) = 302;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8079471Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
}

/* 0x80794740: the effect Wm_2d_movieopen at the pane + 628, when + 636 says so (by use) */
static void pd_effectOpen(GM_CTX) {
    I2_FN(0x80794740u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 636);
    if (CMPS(R(0), 4) == 0) {
        NV_R(30, gm_u32(R(3) + 628));
        R(3) = 0x80930000u;
        LFS(0, F_0_465C);
        R(3) = sp + 8;
        R(5) = gm_u32(R(30) + 144);
        R(4) = 0;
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
        BL(0x807947ECu, GetPosForLayoutEffect__FP7Point3db_800B37E0);
        R(5) = sp + 8;
        R(3) = PD_DATA_88C8;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80794808u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80794820: the effect Wm_2d_moviecoinkira at the pane + 616, when + 636 says so (by use) */
static void pd_effectCoinKira(GM_CTX) {
    I2_FN(0x80794820u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 636);
    if (CMPS(R(0), 3) == 0) {
        NV_R(30, gm_u32(R(3) + 616));
        R(3) = 0x80930000u;
        LFS(0, F_0_465C);
        R(3) = sp + 8;
        R(5) = gm_u32(R(30) + 144);
        R(4) = 0;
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
        BL(0x807948CCu, GetPosForLayoutEffect__FP7Point3db_800B37E0);
        R(5) = sp + 8;
        R(3) = PD_DATA_88D8;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x807948E8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80794900: the date's animation for its kind (+ 636: below 6 played, from 6 reset; the rodata table 0x80934660), then its two effects (by use) */
static void pd_setAnim(GM_CTX) {
    I2_FN(0x80794900u);
    NV_R(31, R(3));
    R(3) = R(3) + PD_LAYOUT;
    BL(0x8079491Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(0) = gm_u32(R(31) + 636);
    if (CMPS(R(0), 6) < 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = PD_RO_4660;
        R(3) = R(31) + PD_LAYOUT;
        R(4) = gm_u32(R(4) + R(0));
        R(5) = 0;
        BL(0x80794944u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = PD_RO_4660;
        R(3) = R(31) + PD_LAYOUT;
        R(4) = gm_u32(R(4) + R(0));
        R(5) = 0;
        BL(0x80794964u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(3) = R(31);
    BL(0x8079496Cu, hle_fn_2_26F90);
    R(3) = R(31);
    BL(0x80794974u, hle_fn_2_27070);
}

/* 0x80794990: dModelPlayDate_c::initializeState_ActionWait (its StateID's, sinit) */
static void pd_initializeState_ActionWait(GM_CTX) {
    R(0) = 8;
    gm_set_u32(R(3) + 636, R(0));
}

/* 0x807949A0: dModelPlayDate_c::executeState_ActionWait (its StateID's, sinit) */
static void pd_executeState_ActionWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 640);
    if (CMPS(R(0), 8) == 0) return;
    { uint32_t ea_ = R(3) + PD_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = PD_SID_ANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807949C4: (empty; no StateID or vtable here refers to it) (by use) */
static void pd_noop_949c4(GM_CTX) {
    return;
}

/* 0x807949D0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809488F0 + 0x68) */
static void pd_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807949E0: dModelPlayDate_c::finalizeState_ActionWait (its StateID's, sinit) */
static void pd_finalizeState_ActionWait(GM_CTX) {
    R(6) = gm_u32(R(3) + 660);
    R(4) = 8;
    R(5) = gm_u32(R(3) + 640);
    R(0) = gm_u32(R(3) + 656);
    gm_set_u32(R(3) + 636, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(6));
    gm_set_u32(R(3) + 640, R(4));
    if ((CR_BIT(ctx, 2))) return;
    gm_set_u32(R(3) + 656, R(6));
}

/* 0x80794A10: dModelPlayDate_c::initializeState_AnimeEndWait (its StateID's, sinit) */
static void pd_initializeState_AnimeEndWait(GM_CTX) {
    I2_FN(0x80794A10u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 636);
    if (CMPS(R(0), 3) == 0) {
        R(4) = gm_u32(R(3) + 644);
        R(0) = 1;
        gm_set_u8(R(3) + 634, (uint8_t)R(0));
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 644, R(0));
        BL(0x80794A48u, hle_fn_2_26CC0);
    }
    R(0) = gm_u32(R(31) + 636);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 5) != 0) {
            R(3) = R(31);
            BL(0x80794A7Cu, hle_fn_2_27150);
            R(0) = 1;
            gm_set_u8(R(31) + 635, (uint8_t)R(0));
            return;
        }
    }
    R(0) = gm_u32(R(31) + 656);
    if (CMPS(R(0), 1) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 635, (uint8_t)R(0));
        return;
    }
    R(3) = R(31);
    BL(0x80794A70u, hle_fn_2_27150);
    R(0) = 1;
    gm_set_u8(R(31) + 635, (uint8_t)R(0));
}

/* 0x80794AA0: dModelPlayDate_c::executeState_AnimeEndWait (its StateID's, sinit) */
static void pd_executeState_AnimeEndWait(GM_CTX) {
    I2_FN(0x80794AA0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 640);
    if (CMPS(R(4), 8) != 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(0) = 8;
        gm_set_u32(R(3) + 636, R(4));
        gm_set_u32(R(3) + 640, R(0));
        int skip_5 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(4), 5) != 0) skip_5 = 1;
        }
        if (!skip_5) {
            R(0) = gm_u32(R(3) + 656);
            if (CMPS(R(0), 1) != 0) {
                R(3) = R(31);
                BL(0x80794AF0u, hle_fn_2_27150);
            }
        } else {
            BL(0x80794AF8u, hle_fn_2_27150);
        }
    }
    R(3) = R(31) + PD_LAYOUT;
    R(4) = -1;
    BL(0x80794B04u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + PD_STATE);
        R(3) = R(31) + PD_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = PD_SID_ACTIONWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80794B28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80794B40: dModelPlayDate_c::finalizeState_AnimeEndWait (its StateID's, sinit) */
static void pd_finalizeState_AnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 635, (uint8_t)R(0));
}

/* 0x80794B50: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void pd_stateFct_build(GM_CTX) {
    I2_FN(0x80794B50u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80794B80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80794BB0: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void pd_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80794BC0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void pd_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80794BE0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void pd_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80794C00: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void pd_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80794C20: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809488F0 + 0x5C) */
static void pd_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80794C30: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809488F0 + 0x64) */
static void pd_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80794C40: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809488F0 + 0x6C) */
static void pd_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80794C50: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809488F0 + 0x70) */
static void pd_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80794C60: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809488F0 + 0x74) */
static void pd_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80794C70: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809488F0 + 0x78) */
static void pd_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80794C80: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809488F0 + 0x7C) */
static void pd_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80794D20: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void pd_sinit(GM_CTX) {
    I2_FN(0x80794D20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, PD_PROFILE);
    R(3) = R(29) + 1024;
    NV_R(27, gm_u32(R(29) + 1024));
    R(6) = R(29) + 1036;
    R(5) = R(29) + 1048;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, PD_BSS_3920);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1096;
    R(10) = gm_u32(R(29) + 1036);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1048);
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
    BL(0x80794DA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, PD_DATA_8AE8);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80790000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 20192;
    R(10) = gm_u32(sp + 56);
    R(5) = R(28) + 0;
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
    BL(0x80794E0Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1060;
    R(6) = R(29) + 1072;
    R(5) = R(29) + 1084;
    NV_R(27, gm_u32(R(29) + 1060));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1136;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1072);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1084);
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
    BL(0x80794E6Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 20192;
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
    BL(0x80794EC8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x80794FD0: the profile's build (MODEL_PLAY_GUIDE): new dModelPlayGuide_c */
static void pg_build(GM_CTX) {
    I2_FN(0x80794FD0u);
    R(3) = 528;
    BL(0x80794FE4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80794FF0u, hle_fn_2_27850);
    }
}

/* 0x80795000: dModelPlayGuide_c::dModelPlayGuide_c (by use: the build's constructor, the vtable 0x80948B80) */
static void pg_ctor(GM_CTX) {
    I2_FN(0x80795000u);
    NV_R(31, R(3));
    BL(0x80795018u, __ct__7dBase_cFv_8006C420);
    R(3) = R(31) + PG_LAYOUT;
    R(4) = PG_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x8079502Cu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 524, (uint8_t)R(0));
    R(3) = R(31);
}

/* 0x80795050: dModelPlayGuide_c::dtor (vtable 0x80948B80 + 0x48) */
static void pg_dtor(GM_CTX) {
    I2_FN(0x80795050u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 112;
        BL(0x80795080u, hle___dt__Q23m2d13EmbedLayout_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8079508Cu, __dt__7dBase_cFv_8006C490);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8079509Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807950C0: dModelPlayGuide_c::create (vtable 0x80948B80 + 0x8) */
static void pg_create(GM_CTX) {
    I2_FN(0x807950C0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 524);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x807950ECu, hle_fn_2_27990);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 1;
    R(0) = 139;
    gm_set_u8(R(31) + 524, (uint8_t)R(3));
    R(3) = 1;
    R(4) = gm_u32(R(31) + 520);
    gm_set_u8(R(31) + 124, (uint8_t)R(0));
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x80795140: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void pg_initLayout(GM_CTX) {
    I2_FN(0x80795140u);
    R(5) = 0;
    NV_R(31, PG_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 8;
    R(3) = R(3) + PG_LAYOUT;
    BL(0x80795170u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    BL(0x80795184u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + PG_LAYOUT;
        R(4) = R(31) + 48;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807951ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + PG_LAYOUT;
        R(4) = R(31) + 72;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807951CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30) + PG_LAYOUT;
    BL(0x807951D4u, CBGetBytesAvailableForRead_80007220);
    gm_set_u32(R(30) + 520, R(3));
    R(3) = 1;
}

/* 0x80795200: dModelPlayGuide_c::preExecute (vtable 0x80948B80 + 0x24) */
static void pg_preExecute(GM_CTX) {
    I2_FN(0x80795200u);
    BL(0x80795210u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80795224u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80795240: dModelPlayGuide_c::execute (vtable 0x80948B80 + 0x20) */
static void pg_execute(GM_CTX) {
    I2_FN(0x80795240u);
    R(0) = gm_u8(R(3) + 524);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 120);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        R(3) = R(3) + 112;
        { ctx->lr = 0x8079526Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80795280: dModelPlayGuide_c::draw (vtable 0x80948B80 + 0x2C) */
static void pg_draw(GM_CTX) {
    I2_FN(0x80795280u);
    R(0) = gm_u8(R(3) + 524);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 112;
        BL(0x807952A0u, hle_fn_80006EA0);
    }
    R(3) = 1;
}

/* 0x807952C0: dModelPlayGuide_c::doDelete (vtable 0x80948B80 + 0x14) */
static void pg_doDelete(GM_CTX) {
    R(3) = R(3) + PG_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x807952D0: the profile's build (MODEL_PLAY_MANAGER): new dModelPlayManager_c */
static void pm_build(GM_CTX) {
    I2_FN(0x807952D0u);
    R(3) = 2752;
    BL(0x807952E4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807952F0u, hle_fn_2_27B50);
    }
}

/* 0x80795300: dModelPlayManager_c::dModelPlayManager_c (by use: the build's constructor, the vtable 0x80948C78) */
static void pm_ctor(GM_CTX) {
    I2_FN(0x80795300u);
    NV_R(30, R(3));
    BL(0x8079531Cu, __ct__7dBase_cFv_8006C420);
    R(3) = PM_VTABLE;
    R(10) = PM_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = PM_STATE_FCT_VT;
    R(7) = PM_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(5) = R(30) + 124;
    R(4) = R(30) + 120;
    R(3) = R(30) + PM_STATE_MGR;
    gm_set_u32(R(30) + PM_STATE, R(10));
    R(6) = PM_SID_FADEINENDWAIT;
    gm_set_u32(R(30) + 120, R(9));
    gm_set_u32(R(30) + 124, R(8));
    gm_set_u32(R(30) + 128, R(7));
    gm_set_u32(R(30) + 132, R(30));
    gm_set_u32(R(30) + 136, R(31));
    BL(0x8079537Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = R(30) + 228;
    R(4) = PM_VTABLE2;
    gm_set_u32(R(30) + PM_STATE, R(4));
    BL(0x80795390u, fn_80006AA0);
    gm_set_u8(R(30) + 2684, (uint8_t)R(31));
    R(3) = R(30);
    gm_set_u8(R(30) + 2688, (uint8_t)R(31));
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
    gm_set_u32(R(30) + 220, R(31));
    gm_set_u32(R(30) + 224, R(31));
}

/* 0x807953F0: sFState_c<dModelPlayManager_c>'s destructor (this, flags; vtable 0x80948D40) (by use) */
static void pm_state_dtor(GM_CTX) {
    I2_FN(0x807953F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80795418u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80795430: sFStateFct_c<dModelPlayManager_c>'s destructor (this, flags; vtable 0x80948D28) (by use) */
static void pm_stateFct_dtor(GM_CTX) {
    I2_FN(0x80795430u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80795458u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80795470: dStateMgr_c<dModelPlayManager_c>'s destructor (this, flags; vtable 0x80948CF8) (by use) */
static void pm_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80795470u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807954A4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807954B4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807954D0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void pm_sw_dtor(GM_CTX) {
    I2_FN(0x807954D0u);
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
            BL(0x80795508u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80795518u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80795540: dModelPlayManager_c::dtor (vtable 0x80948C78 + 0x48) */
static void pm_dtor(GM_CTX) {
    I2_FN(0x80795540u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 228;
    BL(0x80795570u, fn_80006AF0);
    { uint32_t a_ = R(30); R(0) = a_ + 0x74u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8079558Cu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x80795598u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807955A8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807955D0: dModelPlayManager_c::create (vtable 0x80948C78 + 0x8) */
static void pm_create(GM_CTX) {
    I2_FN(0x807955D0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2684);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(3) + 176);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 180);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 184);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 188);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 192);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 196);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 200);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 204);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 208);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 212);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 216);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 220);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 224);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(3) + 2688);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(3) + 228;
        R(4) = PM_DATA_8C10;
        BL(0x8079571Cu, fn_80006BE0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = gm_u32(R(31) + 180);
        R(8) = R(31) + 228;
        R(9) = 0;
        R(7) = 1;
        gm_set_u32(R(3) + 304, R(8));
        R(6) = 2;
        R(5) = 3;
        R(4) = 4;
        R(3) = gm_u32(R(31) + 180);
        R(0) = 1;
        gm_set_u32(R(3) + 668, R(9));
        R(9) = 5;
        R(3) = gm_u32(R(31) + 184);
        gm_set_u32(R(3) + 304, R(8));
        R(3) = gm_u32(R(31) + 184);
        gm_set_u32(R(3) + 668, R(7));
        R(7) = 6;
        R(3) = gm_u32(R(31) + 188);
        gm_set_u32(R(3) + 304, R(8));
        R(3) = gm_u32(R(31) + 188);
        gm_set_u32(R(3) + 668, R(6));
        R(6) = 7;
        R(3) = gm_u32(R(31) + 192);
        gm_set_u32(R(3) + 304, R(8));
        R(3) = gm_u32(R(31) + 192);
        gm_set_u32(R(3) + 668, R(5));
        R(5) = 8;
        R(3) = gm_u32(R(31) + 196);
        gm_set_u32(R(3) + 304, R(8));
        R(3) = gm_u32(R(31) + 196);
        gm_set_u32(R(3) + 668, R(4));
        R(4) = 9;
        R(3) = gm_u32(R(31) + 200);
        gm_set_u32(R(3) + 304, R(8));
        R(3) = gm_u32(R(31) + 200);
        gm_set_u32(R(3) + 668, R(9));
        R(3) = gm_u32(R(31) + 204);
        gm_set_u32(R(3) + 304, R(8));
        R(3) = gm_u32(R(31) + 204);
        gm_set_u32(R(3) + 668, R(7));
        R(3) = gm_u32(R(31) + 208);
        gm_set_u32(R(3) + 304, R(8));
        R(3) = gm_u32(R(31) + 208);
        gm_set_u32(R(3) + 668, R(6));
        R(3) = gm_u32(R(31) + 212);
        gm_set_u32(R(3) + 304, R(8));
        R(3) = gm_u32(R(31) + 212);
        gm_set_u32(R(3) + 668, R(5));
        R(3) = gm_u32(R(31) + 216);
        gm_set_u32(R(3) + 304, R(8));
        R(3) = gm_u32(R(31) + 216);
        gm_set_u32(R(3) + 668, R(4));
        gm_set_u8(R(31) + 2688, (uint8_t)R(0));
    }
    R(3) = gm_u32(R(31) + 176);
    R(0) = gm_u8(R(3) + 636);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 180);
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 184);
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 188);
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 192);
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 196);
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 200);
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 204);
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 208);
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 212);
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 216);
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 220);
    R(0) = gm_u8(R(3) + 596);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(31) + 224);
    R(0) = gm_u8(R(3) + 660);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(0) = 1;
    R(4) = gm_u32(INFO_P);
    NV_R(30, 0);
    R(3) = R(31);
    gm_set_u8(R(31) + 2684, (uint8_t)R(0));
    gm_set_u8(R(31) + 2685, (uint8_t)R(30));
    gm_set_u8(R(31) + 2686, (uint8_t)R(30));
    gm_set_u32(R(31) + 2680, R(30));
    R(0) = gm_u32(R(4) + 2796);
    gm_set_u32(R(31) + 2696, R(0));
    gm_set_u32(R(31) + 2700, R(30));
    R(0) = gm_u32(R(4) + 2800);
    gm_set_u32(R(31) + 2704, R(0));
    BL(0x80795974u, hle_fn_2_286A0);
    R(3) = R(31);
    BL(0x8079597Cu, hle_fn_2_28720);
    R(3) = R(31);
    BL(0x80795984u, hle_fn_2_287C0);
    gm_set_u8(R(31) + 2748, (uint8_t)R(30));
    R(3) = 1;
}

/* 0x807959B0: dModelPlayManager_c::preExecute (vtable 0x80948C78 + 0x24) */
static void pm_preExecute(GM_CTX) {
    I2_FN(0x807959B0u);
    NV_R(31, R(3));
    BL(0x807959C8u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    BL(0x807959DCu, hle__Z20CheckIfWeCantDoStuffv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    R(3) = -1;
    BL(0x807959F4u, isGameStop__8dGameComFUl_800B3B50);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 2690, (uint8_t)R(0));
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(31) + 2689);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 2690);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(31) + 2704);
            R(3) = 0;
            gm_set_u8(R(31) + 2690, (uint8_t)R(3));
            R(4) = 0;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(5) = 0;
            R(3) = R(31) + R(0);
            R(3) = gm_u32(R(3) + 180);
            R(3) = gm_u32(R(3) + 604);
            BL(0x80795A4Cu, SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib_800B44D0);
        }
    }
    R(3) = 1;
}

/* 0x80795A70: dModelPlayManager_c::execute (vtable 0x80948C78 + 0x20) */
static void pm_execute(GM_CTX) {
    I2_FN(0x80795A70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2684);
    if (CMPS(R(0), 0) != 0) {
        BL(0x80795A94u, hle_fn_2_28360);
        R(12) = gm_u32(R(31) + PM_STATE);
        R(3) = R(31) + PM_STATE;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80795AA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80795AC0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80948C78 + 0x60) */
static void pm_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80795AD0: dModelPlayManager_c::draw (vtable 0x80948C78 + 0x2C) */
static void pm_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80795AE0: dModelPlayManager_c::doDelete (vtable 0x80948C78 + 0x14) */
static void pm_doDelete(GM_CTX) {
    I2_FN(0x80795AE0u);
    R(3) = R(3) + 228;
    BL(0x80795AF4u, fn_80006BF0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80795B10: the ten dates' panes (+ 180 ..; their + 580) put where the base's (+ 176) slots (+ 588 ..) are (by use) */
static void pm_placeDates(GM_CTX) {
    I2_FN(0x80795B10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    R(4) = gm_u32(R(3) + 176);
    R(0) = gm_u8(R(4) + 637);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80930000u;
        R(0) = 10;
        NV_R(27, R(3));
        LFS(2, F_0_5068);
        NV_R(28, 0);
        ctx->ctr = R(0);
        for (;;) {
            R(0) = gm_u32(R(3) + 176);
            R(4) = gm_u32(R(27) + 180);
            NV_R(27, R(27) + 4);
            R(5) = R(0) + R(28);
            STFS(sp + 24, 2);
            NV_R(31, gm_u32(R(5) + 588));
            NV_R(28, R(28) + 4);
            NV_R(29, gm_u32(R(4) + 580));
            R(0) = gm_u32(R(31) + 144);
            gm_set_u32(sp + 92, R(0));
            NV_R(30, gm_u32(R(31) + 132));
            R(12) = gm_u32(R(31) + 136);
            R(11) = gm_u32(R(31) + 140);
            R(10) = gm_u32(R(31) + 148);
            R(9) = gm_u32(R(31) + 152);
            R(8) = gm_u32(R(31) + 156);
            R(7) = gm_u32(R(31) + 160);
            R(6) = gm_u32(R(31) + 164);
            R(5) = gm_u32(R(31) + 168);
            R(4) = gm_u32(R(31) + 172);
            R(0) = gm_u32(R(31) + 176);
            LFS(4, sp + 92);
            gm_set_u32(sp + 108, R(7));
            LFS(3, sp + 108);
            STFS(R(29) + 44, 4);
            STFS(R(29) + 48, 3);
            gm_set_u32(sp + 80, R(30));
            gm_set_u32(sp + 100, R(9));
            LFS(1, sp + 80);
            STFS(R(29) + 52, 2);
            LFS(0, sp + 100);
            STFS(R(29) + 68, 1);
            gm_set_u32(sp + 84, R(12));
            gm_set_u32(sp + 88, R(11));
            gm_set_u32(sp + 96, R(10));
            gm_set_u32(sp + 104, R(8));
            gm_set_u32(sp + 112, R(6));
            gm_set_u32(sp + 116, R(5));
            gm_set_u32(sp + 120, R(4));
            gm_set_u32(sp + 124, R(0));
            STFS(sp + 16, 4);
            STFS(sp + 20, 3);
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            STFS(R(29) + 72, 0);
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
        R(5) = gm_u32(R(3) + 176);
        R(4) = 0x80930000u;
        R(3) = gm_u32(R(3) + 220);
        NV_R(30, gm_u32(R(5) + 628));
        LFS(2, F_0_5068);
        R(0) = gm_u32(R(30) + 144);
        gm_set_u32(sp + 44, R(0));
        NV_R(31, gm_u32(R(30) + 132));
        R(12) = gm_u32(R(30) + 136);
        R(11) = gm_u32(R(30) + 140);
        R(10) = gm_u32(R(30) + 148);
        R(9) = gm_u32(R(30) + 152);
        R(8) = gm_u32(R(30) + 156);
        R(7) = gm_u32(R(30) + 160);
        R(6) = gm_u32(R(30) + 164);
        R(5) = gm_u32(R(30) + 168);
        R(4) = gm_u32(R(30) + 172);
        R(0) = gm_u32(R(30) + 176);
        gm_set_u32(sp + 60, R(7));
        LFS(4, sp + 44);
        R(3) = gm_u32(R(3) + 580);
        LFS(3, sp + 60);
        STFS(R(3) + 44, 4);
        STFS(R(3) + 48, 3);
        gm_set_u32(sp + 32, R(31));
        gm_set_u32(sp + 52, R(9));
        LFS(1, sp + 32);
        STFS(R(3) + 52, 2);
        LFS(0, sp + 52);
        STFS(R(3) + 68, 1);
        gm_set_u32(sp + 36, R(12));
        gm_set_u32(sp + 40, R(11));
        gm_set_u32(sp + 48, R(10));
        gm_set_u32(sp + 56, R(8));
        gm_set_u32(sp + 64, R(6));
        gm_set_u32(sp + 68, R(5));
        gm_set_u32(sp + 72, R(4));
        gm_set_u32(sp + 76, R(0));
        STFS(sp + 16, 4);
        STFS(sp + 20, 3);
        STFS(sp + 24, 2);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(R(3) + 72, 0);
    }
    R(11) = sp + 160;
}

/* 0x80795CD0: probably the base's colour (fn_800C9680 on its pane + 632) copied into the ten dates (+ 180 ..; their + 316 .. + 332) (by use) */
static void pm_copyColour(GM_CTX) {
    I2_FN(0x80795CD0u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(6) = gm_u32(R(3) + 176);
    R(4) = gm_u32(R(6) + 632);
    R(3) = R(6) + 172;
    BL(0x80795CF8u, hle_fn_800C9680);
    R(0) = 2;
    ctx->ctr = R(0);
    for (;;) {
        R(3) = gm_u32(R(31) + 180);
        LFS(0, sp + 8);
        STFS(R(3) + 316, 0);
        LFS(0, sp + 12);
        STFS(R(3) + 320, 0);
        LFS(0, sp + 16);
        STFS(R(3) + 324, 0);
        LFS(0, sp + 20);
        STFS(R(3) + 328, 0);
        R(0) = gm_u8(sp + 24);
        gm_set_u8(R(3) + 332, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 184);
        LFS(0, sp + 8);
        STFS(R(3) + 316, 0);
        LFS(0, sp + 12);
        STFS(R(3) + 320, 0);
        LFS(0, sp + 16);
        STFS(R(3) + 324, 0);
        LFS(0, sp + 20);
        STFS(R(3) + 328, 0);
        R(0) = gm_u8(sp + 24);
        gm_set_u8(R(3) + 332, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 188);
        LFS(0, sp + 8);
        STFS(R(3) + 316, 0);
        LFS(0, sp + 12);
        STFS(R(3) + 320, 0);
        LFS(0, sp + 16);
        STFS(R(3) + 324, 0);
        LFS(0, sp + 20);
        STFS(R(3) + 328, 0);
        R(0) = gm_u8(sp + 24);
        gm_set_u8(R(3) + 332, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 192);
        LFS(0, sp + 8);
        STFS(R(3) + 316, 0);
        LFS(0, sp + 12);
        STFS(R(3) + 320, 0);
        LFS(0, sp + 16);
        STFS(R(3) + 324, 0);
        LFS(0, sp + 20);
        STFS(R(3) + 328, 0);
        R(0) = gm_u8(sp + 24);
        gm_set_u8(R(3) + 332, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 196);
        NV_R(31, R(31) + 20);
        LFS(0, sp + 8);
        STFS(R(3) + 316, 0);
        LFS(0, sp + 12);
        STFS(R(3) + 320, 0);
        LFS(0, sp + 16);
        STFS(R(3) + 324, 0);
        LFS(0, sp + 20);
        STFS(R(3) + 328, 0);
        R(0) = gm_u8(sp + 24);
        gm_set_u8(R(3) + 332, (uint8_t)R(0));
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x80795E00: the base (+ 176) and the chosen date (+ 180 + 4 x + 2704) told to close (their + 644 / + 640 = 3), + 2712 counted down (by use) */
static void pm_closeChosen(GM_CTX) {
    R(4) = gm_u32(R(3) + 176);
    R(5) = 3;
    gm_set_u32(R(4) + 644, R(5));
    R(0) = gm_u32(R(3) + 2704);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 180);
    gm_set_u32(R(4) + 640, R(5));
    R(4) = gm_u32(R(3) + 2712);
    R(0) = R(4) - 1;
    gm_set_u32(R(3) + 2712, R(0));
}

/* 0x80795E30: the chosen entry: + 2704 + 5 x the page (+ 2696) (by use) */
static void pm_chosenIndex(GM_CTX) {
    R(4) = gm_u32(R(3) + 2696);
    R(3) = gm_u32(R(3) + 2704);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = R(0) + R(4);
    R(3) = R(3) + R(0);
}

/* 0x80795E50: the save's per-world counts (fn_800CE190 for worlds 0 .. 8) summed into + 2732 (by use) */
static void pm_countWorlds(GM_CTX) {
    I2_FN(0x80795E50u);
    R(4) = 0x80430000u;
    NV_R(28, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    R(4) = -1;
    BL(0x80795E80u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(31, R(3));
    NV_R(30, 0);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(29);
        BL(0x80795E98u, hle_fn_800CE190);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + R(3));
        if (CMPS(R(29), 8) > 0) break;
        GM_LOOP();
    }
    gm_set_u32(R(28) + 2732, R(30));
}

/* 0x80795ED0: + 2692 set when no world (8) has a course (12; fn_800B4F40, 42 none) the save lacks (fn_800FD3B0) (by use) */
static void pm_checkAllCourses(GM_CTX) {
    I2_FN(0x80795ED0u);
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    R(4) = -1;
    BL(0x80795EFCu, hle_getSaveGame__10dSaveMng_cFSc);
    R(0) = 0;
    gm_set_u8(R(29) + 2692, (uint8_t)R(0));
    NV_R(31, 0);
    for (;;) {
        NV_R(30, 0);
        for (;;) {
            R(3) = R(31);
            R(4) = R(30);
            BL(0x80795F18u, fn_800B4F40);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 42);
            R(4) = R(3);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x80795F2Cu, hle_fn_800FD3B0);
                if (CMPS(R(3), 0) == 0) {
                    return;
                }
            }
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 12) > 0) break;
            GM_LOOP();
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 8) >= 0) break;
        GM_LOOP();
    }
    R(0) = 1;
    gm_set_u8(R(29) + 2692, (uint8_t)R(0));
}

/* 0x80795F70: + 2691 set when the save has the seven World 9 courses (SaveBlock::CheckLevelCondition(8, i, 48)) (by use) */
static void pm_checkWorld9(GM_CTX) {
    I2_FN(0x80795F70u);
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    R(4) = -1;
    BL(0x80795F9Cu, hle_getSaveGame__10dSaveMng_cFSc);
    R(0) = 0;
    gm_set_u8(R(29) + 2691, (uint8_t)R(0));
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        R(5) = R(30);
        R(4) = 8;
        R(6) = 48;
        BL(0x80795FC0u, hle_CheckLevelCondition__9SaveBlockFiii);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 7) <= 0) { GM_LOOP(); continue; }
            R(0) = 1;
            gm_set_u8(R(29) + 2691, (uint8_t)R(0));
        }
        return;
    }
}

/* 0x80796000: (this, i, dir): the choice moved - dir 2 left while above 0, dir 1 right while below 4 and the next entry (+ 468 ..) is shown (by use) */
static void pm_moveChoice(GM_CTX) {
    if (CMPU(R(5), 0x2u) == 0) {
        if (CMPS(R(4), 0) != 0) {
            R(4) = R(4) - 1;
        }
    }
    if (CMPU(R(5), 0x1u) == 0) {
        if (CMPS(R(4), 4) < 0) {
            R(5) = gm_u32(R(3) + 2696);
            R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
            R(0) = R(0) + R(5);
            R(5) = R(4) + R(0);
            R(0) = R(5) + 1;
            R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
            R(3) = R(3) + R(0);
            R(0) = gm_u32(R(3) + 468);
            if (CMPS(R(0), 0) != 0) {
                R(4) = R(4) + 1;
            }
        }
    }
    R(3) = R(4);
}

/* 0x80796060: dModelPlayManager_c::initializeState_FadeInEndWait (its StateID's, sinit) */
static void pm_initializeState_FadeInEndWait(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = -1;
    R(4) = gm_u32(R(4) - 24708);
    R(4) = gm_u32(R(4) + 2800);
    gm_set_u32(R(3) + 2704, R(4));
    gm_set_u32(R(3) + 2708, R(0));
}

/* 0x80796080: dModelPlayManager_c::executeState_FadeInEndWait (its StateID's, sinit) */
static void pm_executeState_FadeInEndWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 2686);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0;
    gm_set_u8(R(3) + 2686, (uint8_t)R(0));
    R(4) = 0x80990000u;
    { uint32_t ea_ = R(3) + PM_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 14856;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807960AC: (empty; no StateID or vtable here refers to it) (by use) */
static void pm_noop_960ac(GM_CTX) {
    return;
}

/* 0x807960B0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80948C78 + 0x68) */
static void pm_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807960C0: dModelPlayManager_c::finalizeState_FadeInEndWait (its StateID's, sinit) */
static void pm_finalizeState_FadeInEndWait(GM_CTX) {
    I2_FN(0x807960C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(23, R(3));
    R(0) = 2;
    R(5) = R(23);
    R(6) = 0;
    R(4) = 0;
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(5) + 468, R(4));
        R(6) = R(6) + 32;
        gm_set_u32(R(5) + 500, R(4));
        gm_set_u32(R(5) + 532, R(4));
        gm_set_u32(R(5) + 564, R(4));
        gm_set_u32(R(5) + 596, R(4));
        gm_set_u32(R(5) + 628, R(4));
        gm_set_u32(R(5) + 660, R(4));
        gm_set_u32(R(5) + 692, R(4));
        gm_set_u32(R(5) + 724, R(4));
        gm_set_u32(R(5) + 756, R(4));
        gm_set_u32(R(5) + 788, R(4));
        gm_set_u32(R(5) + 820, R(4));
        gm_set_u32(R(5) + 852, R(4));
        gm_set_u32(R(5) + 884, R(4));
        gm_set_u32(R(5) + 916, R(4));
        gm_set_u32(R(5) + 948, R(4));
        gm_set_u32(R(5) + 980, R(4));
        gm_set_u32(R(5) + 1012, R(4));
        gm_set_u32(R(5) + 1044, R(4));
        gm_set_u32(R(5) + 1076, R(4));
        gm_set_u32(R(5) + 1108, R(4));
        gm_set_u32(R(5) + 1140, R(4));
        gm_set_u32(R(5) + 1172, R(4));
        gm_set_u32(R(5) + 1204, R(4));
        gm_set_u32(R(5) + 1236, R(4));
        gm_set_u32(R(5) + 1268, R(4));
        gm_set_u32(R(5) + 1300, R(4));
        gm_set_u32(R(5) + 1332, R(4));
        gm_set_u32(R(5) + 1364, R(4));
        gm_set_u32(R(5) + 1396, R(4));
        gm_set_u32(R(5) + 1428, R(4));
        gm_set_u32(R(5) + 1460, R(4));
        R(5) = R(5) + 1024;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(4) = rotl32(R(6), 5) & 0xFFFFFFE0u;
    R(0) = 0;
    R(5) = R(3) + R(4);
    R(3) = 0x80430000u;
    gm_set_u32(R(5) + 468, R(0));
    R(4) = -1;
    gm_set_u32(R(5) + 500, R(0));
    gm_set_u32(R(5) + 532, R(0));
    gm_set_u32(R(5) + 564, R(0));
    gm_set_u32(R(5) + 596, R(0));
    gm_set_u32(R(5) + 628, R(0));
    R(3) = gm_u32(R(3) - 24512);
    BL(0x807961ACu, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(26, R(3));
    NV_R(27, R(23));
    NV_R(24, 0);
    NV_R(28, PM_RO_4680);
    NV_R(25, 0);
    NV_R(29, 1);
    NV_R(31, 0x80950000u);
    NV_R(22, 2);
    NV_R(30, 3);
    for (;;) {
        NV_R(21, gm_u32(R(28) + 0));
        if (CMPS(R(21), 10) == 0) break;
        GM_LOOP();
        gm_set_u32(R(27) + 440, R(21));
        R(3) = R(26);
        NV_R(20, gm_u32(R(28) + 4));
        R(4) = R(25);
        gm_set_u32(R(27) + 444, R(20));
        R(0) = gm_u32(R(28) + 8);
        gm_set_u32(R(27) + 448, R(0));
        R(0) = gm_u32(R(28) + 12);
        gm_set_u32(R(27) + 452, R(0));
        R(0) = gm_u32(R(28) + 16);
        gm_set_u32(R(27) + 456, R(0));
        R(0) = gm_u32(R(28) + 24);
        gm_set_u32(R(27) + 464, R(0));
        R(0) = gm_u32(R(28) + 20);
        gm_set_u32(R(27) + 460, R(0));
        gm_set_u32(R(27) + 468, R(29));
        BL(0x8079621Cu, hle_fn_800CE160);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(28) + 24);
            gm_set_u32(R(27) + 468, R(30));
            NV_R(24, R(24) + R(0));
        } else {
            R(3) = R(26);
            R(4) = R(21);
            R(5) = R(20);
            R(6) = 48;
            BL(0x80796248u, hle_CheckLevelCondition__9SaveBlockFiii);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(28) + 28);
                if (CMPU(R(0), 0xFu) > 0) {                  /* (above 15: as the jump table's first case) */
                    gm_set_u32(R(27) + 468, R(22));
                } else {
                    R(3) = R(31) - 29640;               /* the jump table (rodata 0x80948C38) */
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(3) = gm_u32(R(3) + R(0));
                    ctx->ctr = R(3);
                    switch (R(0) >> 2) {
                    case 0:
                        gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 1:
                        R(3) = gm_u32(R(23) + 2732);
                        R(0) = gm_u32(R(28) + 32);
                        if (CMPS(R(3), R(0)) >= 0) gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 2:
                        R(0) = gm_u8(R(26) + 2);
                        R(0) = R(0) & 0x2u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 3:
                        R(0) = gm_u8(R(26) + 2);
                        R(0) = R(0) & 0x4u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 4:
                        R(0) = gm_u8(R(26) + 2);
                        R(0) = R(0) & 0x8u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 5:
                        R(0) = gm_u8(R(23) + 2692);
                        if (CMPS(R(0), 0) != 0) gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 6:
                        R(0) = gm_u8(R(23) + 2691);
                        if (CMPS(R(0), 0) != 0) gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 7:
                        R(0) = gm_u8(R(26) + 2);
                        R(0) = R(0) & 0x10u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 8:
                        R(0) = gm_u8(R(26) + 2);
                        R(0) = R(0) & 0x20u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 9:
                        R(3) = 0;
                        R(4) = -1;
                        BL(0x80796328u, fn_800B4E80);
                        if (CMPS(R(3), 0) != 0) gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 10:
                        R(3) = 1;
                        R(4) = -1;
                        BL(0x80796344u, fn_800B4E80);
                        if (CMPS(R(3), 0) != 0) gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 11:
                        R(3) = 2;
                        R(4) = -1;
                        BL(0x80796360u, fn_800B4E80);
                        if (CMPS(R(3), 0) != 0) gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 12:
                        R(3) = 3;
                        R(4) = -1;
                        BL(0x8079637Cu, fn_800B4E80);
                        if (CMPS(R(3), 0) != 0) gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 13:
                        R(3) = 4;
                        R(4) = -1;
                        BL(0x80796398u, fn_800B4E80);
                        if (CMPS(R(3), 0) != 0) gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 14:
                        R(3) = 5;
                        R(4) = -1;
                        BL(0x807963B4u, fn_800B4E80);
                        if (CMPS(R(3), 0) != 0) gm_set_u32(R(27) + 468, R(22));
                        break;
                    case 15:
                        R(3) = 6;
                        R(4) = -1;
                        BL(0x807963D0u, fn_800B4E80);
                        if (CMPS(R(3), 0) != 0) gm_set_u32(R(27) + 468, R(22));
                        break;
                    }
                }
            }
        }
        NV_R(25, R(25) + 1);
        NV_R(27, R(27) + 32);
        if (CMPS(R(25), 70) >= 0) break;
        NV_R(28, R(28) + 36);
    }
    R(0) = gm_u32(R(23) + 468);
    if (CMPS(R(0), 2) <= 0) {
        R(0) = 2;
        gm_set_u32(R(23) + 468, R(0));
    }
    R(3) = 0x66660000u;
    R(0) = R(3) + 26215;
    R(0) = (((int64_t)(int32_t)R(0) * (int32_t)R(25)) >> 32);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(4) = (v_ >> 1); }
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
    R(3) = rotl32(R(0), 1) & 0x1u;
    R(5) = rotl32(R(4), 1) & 0x1u;
    R(0) = R(0) + R(3);
    R(0) = ((int32_t)R(0) * 5);
    R(3) = R(4) + R(5);
    gm_set_u32(R(23) + 2736, R(3));
    R(0) = R(25) - R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) + 1;
        gm_set_u32(R(23) + 2736, R(0));
    }
    R(0) = gm_u8(R(23) + 2748);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(23) + 176);
        R(0) = 1;
        R(3) = gm_u32(R(4) + 648);
        gm_set_u8(R(4) + 640, (uint8_t)R(0));
        R(3) = R(3) - R(24);
        gm_set_u32(R(4) + 648, R(3));
        gm_set_u8(R(23) + 2748, (uint8_t)R(0));
    }
    R(11) = sp + 64;
}

/* 0x80796490: dModelPlayManager_c::initializeState_OnStageEndWait (its StateID's, sinit) */
static void pm_initializeState_OnStageEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 176);
    R(6) = 1;
    R(0) = 5;
    R(10) = R(3);
    gm_set_u8(R(4) + 637, (uint8_t)R(6));
    R(5) = gm_u32(R(3) + 2696);
    R(4) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + R(5);
    R(4) = rotl32(R(4), 5) & 0xFFFFFFE0u;
    R(11) = R(3) + R(4);
    ctx->ctr = R(0);
    for (;;) {
        R(4) = gm_u32(R(10) + 180);
        gm_set_u8(R(4) + 633, (uint8_t)R(6));
        R(4) = gm_u32(R(10) + 180);
        R(10) = R(10) + 4;
        R(9) = gm_u32(R(11) + 448);
        R(8) = gm_u32(R(11) + 468);
        R(7) = gm_u32(R(11) + 444);
        R(5) = gm_u32(R(11) + 440);
        R(0) = gm_u32(R(11) + 464);
        R(11) = R(11) + 32;
        gm_set_u8(R(4) + 634, (uint8_t)R(6));
        gm_set_u32(R(4) + 644, R(0));
        gm_set_u32(R(4) + 648, R(5));
        gm_set_u32(R(4) + 652, R(7));
        gm_set_u32(R(4) + 660, R(8));
        gm_set_u32(R(4) + 664, R(9));
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(5) = gm_u32(R(3) + 2696);
    R(6) = 0;
    R(7) = 0;
    if (CMPS(R(5), 0) > 0) {
        R(6) = 1;
    }
    R(4) = gm_u32(R(3) + 2736);
    R(0) = R(4) - 1;
    if (CMPS(R(5), R(0)) < 0) {
        R(7) = 1;
    }
    R(5) = gm_u32(R(3) + 220);
    R(0) = 1;
    R(3) = 0x80430000u;
    R(4) = 8;
    gm_set_u8(R(5) + 597, (uint8_t)R(0));
    gm_set_u32(R(5) + 604, R(0));
    gm_set_u8(R(5) + 600, (uint8_t)R(6));
    gm_set_u8(R(5) + 602, (uint8_t)R(7));
    R(3) = gm_u32(R(3) - 23384);
    fn_8019CA00(ctx, base); return;
}

/* 0x80796560: dModelPlayManager_c::executeState_OnStageEndWait (its StateID's, sinit) */
static void pm_executeState_OnStageEndWait(GM_CTX) {
    I2_FN(0x80796560u);
    NV_R(31, R(3));
    BL(0x80796578u, hle_fn_2_28520);
    R(3) = gm_u32(R(31) + 176);
    R(0) = gm_u8(R(3) + 639);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(31) + 220);
        R(0) = gm_u8(R(3) + 598);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 2744, R(0));
            R(3) = R(31) + PM_STATE;
            R(12) = gm_u32(R(31) + PM_STATE);
            R(4) = PM_SID_BUTTONANIMEENDWAIT;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807965BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807965D0: dModelPlayManager_c::finalizeState_OnStageEndWait (its StateID's, sinit) */
static void pm_finalizeState_OnStageEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 2689, (uint8_t)R(0));
    gm_set_u8(R(3) + 2690, (uint8_t)R(0));
}

/* 0x807965E0: dModelPlayManager_c::initializeState_KeyWait (its StateID's, sinit) */
static void pm_initializeState_KeyWait(GM_CTX) {
    I2_FN(0x807965E0u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2704);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 180);
    R(3) = gm_u32(R(3) + 604);
    BL(0x80796614u, SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib_800B44D0);
    R(0) = 1;
    gm_set_u8(R(31) + 2689, (uint8_t)R(0));
}

/* 0x80796630: dModelPlayManager_c::executeState_KeyWait (its StateID's, sinit) */
static void pm_executeState_KeyWait(GM_CTX) {
    I2_FN(0x80796630u);
    R(4) = 0x80430000u;
    NV_R(31, PM_BSS_39A0);
    NV_R(30, R(3));
    R(4) = gm_u32(R(4) - 24752);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u32(R(4) + 28);
    R(5) = R(0) & 0xFu;
    gm_set_u32(R(3) + 2744, R(5));
    if (CMPU(R(5), 0x4u) == 0) {
        R(4) = gm_u32(R(3) + 2736);
        R(6) = gm_u32(R(3) + 2696);
        R(0) = R(4) - 1;
        if (CMPS(R(6), R(0)) < 0) {
            R(4) = R(6) + 1;
            R(0) = 1;
            gm_set_u32(R(3) + 2700, R(4));
            R(4) = R(31) + 1000;
            gm_set_u32(R(3) + 2680, R(0));
            { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807966A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    if (CMPU(R(5), 0x8u) == 0) {
        R(4) = gm_u32(R(3) + 2696);
        if (CMPS(R(4), 0) > 0) {
            R(4) = R(4) - 1;
            R(0) = 2;
            gm_set_u32(R(3) + 2700, R(4));
            R(4) = R(31) + 1000;
            gm_set_u32(R(3) + 2680, R(0));
            { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807966E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(4) = gm_u32(R(30) + 2704);
    R(3) = R(30);
    BL(0x807966F4u, hle_fn_2_28850);
    R(0) = gm_u32(R(30) + 2704);
    if (CMPS(R(3), R(0)) != 0) {
        gm_set_u32(R(30) + 2704, R(3));
        R(3) = 0x80430000u;
        R(4) = 120;
        R(5) = 1;
        R(3) = gm_u32(R(3) - 23416);
        BL(0x80796718u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(12) = gm_u32(R(30) + PM_STATE);
        R(3) = R(30) + PM_STATE;
        R(4) = R(31) + 1128;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80796730u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 2304;
    R(3) = gm_u32(R(3) - 23448);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80796750u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x80796760u, hle_fn_2_28680);
        R(0) = rotl32(R(3), 5) & 0xFFFFFFE0u;
        R(4) = R(30) + R(0);
        R(0) = gm_u32(R(4) + 468);
        if (CMPS(R(0), 1) == 0) {
            R(3) = 0x80430000u;
            R(4) = 123;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x80796788u, hle_startSystemSe__11SndAudioMgrFUiUl);
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(3) = gm_u32(R(30) + 176);
            R(4) = gm_u32(R(4) + 464);
            R(0) = gm_u32(R(3) + 648);
            if (CMPS(R(4), R(0)) <= 0) {
                R(12) = gm_u32(R(30) + PM_STATE);
                R(3) = R(30) + PM_STATE;
                R(4) = R(31) + 296;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807967C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 0x80430000u;
                R(4) = 121;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x807967D4u, hle_startSystemSe__11SndAudioMgrFUiUl);
                return;
            }
            R(3) = 0x80430000u;
            R(4) = 123;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x807967ECu, hle_startSystemSe__11SndAudioMgrFUiUl);
            return;
        }
        R(12) = gm_u32(R(30) + PM_STATE);
        R(3) = R(30) + PM_STATE;
        R(4) = R(31) + 296;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80796808u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0x80430000u;
        R(4) = 121;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x8079681Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
        return;
    }
    R(3) = 0;
    BL(0x80796828u, _Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei_800B53A0);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + PM_STATE);
        R(3) = R(30) + PM_STATE;
        R(4) = R(31) + 1192;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80796848u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80796860: dModelPlayManager_c::finalizeState_KeyWait (its StateID's, sinit) */
static void pm_finalizeState_KeyWait(GM_CTX) {
    I2_FN(0x80796860u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(D_8042A2C8);
    R(4) = 0;
    BL(0x80796884u, hle_HideSelectCursor);
    R(3) = 0x80930000u;
    R(4) = 0;
    R(0) = gm_u32(PM_RO_50A0);
    gm_set_u8(R(31) + 2689, (uint8_t)R(4));
    gm_set_u32(R(31) + 2740, R(0));
}

/* 0x807968B0: dModelPlayManager_c::initializeState_SuccessionKeyWait (its StateID's, sinit) */
static void pm_initializeState_SuccessionKeyWait(GM_CTX) {
    I2_FN(0x807968B0u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2704);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 180);
    R(3) = gm_u32(R(3) + 604);
    BL(0x807968E4u, SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib_800B44D0);
    R(0) = 1;
    gm_set_u8(R(31) + 2689, (uint8_t)R(0));
}

/* 0x80796900: dModelPlayManager_c::executeState_SuccessionKeyWait (its StateID's, sinit) */
static void pm_executeState_SuccessionKeyWait(GM_CTX) {
    I2_FN(0x80796900u);
    R(4) = 0x80430000u;
    NV_R(31, PM_BSS_39A0);
    NV_R(30, R(3));
    R(4) = gm_u32(R(4) - 24752);
    R(0) = gm_u32(R(3) + 2744);
    R(4) = gm_u32(R(4) + 4);
    R(5) = gm_u32(R(4) + 20);
    R(5) = R(5) & 0xFu;
    if (CMPU(R(5), R(0)) != 0) {
        { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(31) + 168;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80796954u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(4) = gm_u32(R(3) + 2740);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2740, R(0));
        return;
    }
    if (CMPU(R(5), 0x4u) == 0) {
        R(4) = gm_u32(R(3) + 2736);
        R(6) = gm_u32(R(3) + 2696);
        R(0) = R(4) - 1;
        if (CMPS(R(6), R(0)) < 0) {
            R(4) = R(6) + 1;
            R(0) = 1;
            gm_set_u32(R(3) + 2700, R(4));
            R(5) = 0x80430000u;
            R(4) = 0;
            gm_set_u32(R(3) + 2680, R(0));
            R(3) = gm_u32(D_8042A2C8);
            BL(0x807969ACu, hle_HideSelectCursor);
            R(0) = 0;
            gm_set_u8(R(30) + 2689, (uint8_t)R(0));
            R(3) = R(30) + PM_STATE;
            R(4) = R(31) + 1000;
            R(12) = gm_u32(R(30) + PM_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807969CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    if (CMPU(R(5), 0x8u) == 0) {
        R(4) = gm_u32(R(3) + 2696);
        if (CMPS(R(4), 0) > 0) {
            R(4) = R(4) - 1;
            R(0) = 2;
            gm_set_u32(R(3) + 2700, R(4));
            R(5) = 0x80430000u;
            R(4) = 0;
            gm_set_u32(R(3) + 2680, R(0));
            R(3) = gm_u32(D_8042A2C8);
            BL(0x80796A04u, hle_HideSelectCursor);
            R(0) = 0;
            gm_set_u8(R(30) + 2689, (uint8_t)R(0));
            R(3) = R(30) + PM_STATE;
            R(4) = R(31) + 1000;
            R(12) = gm_u32(R(30) + PM_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80796A24u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(4) = gm_u32(R(30) + 2704);
    R(3) = R(30);
    BL(0x80796A34u, hle_fn_2_28850);
    R(0) = gm_u32(R(30) + 2704);
    if (CMPS(R(3), R(0)) != 0) {
        gm_set_u32(R(30) + 2704, R(3));
        R(3) = 0x80430000u;
        R(4) = 120;
        R(5) = 1;
        R(3) = gm_u32(R(3) - 23416);
        BL(0x80796A58u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(3) = 0x80430000u;
        R(4) = 0;
        R(3) = gm_u32(R(3) - 23864);
        BL(0x80796A68u, hle_HideSelectCursor);
        R(0) = 0;
        gm_set_u8(R(30) + 2689, (uint8_t)R(0));
        R(3) = R(30) + PM_STATE;
        R(4) = R(31) + 1128;
        R(12) = gm_u32(R(30) + PM_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80796A88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80796AA0: dModelPlayManager_c::finalizeState_SuccessionKeyWait (its StateID's, sinit) */
static void pm_finalizeState_SuccessionKeyWait(GM_CTX) {
    R(4) = 0x80930000u;
    R(0) = gm_u32(PM_RO_50A4);
    gm_set_u32(R(3) + 2740, R(0));
}

/* 0x80796AB0: dModelPlayManager_c::initializeState_HitAnimeEndWait (its StateID's, sinit) */
static void pm_initializeState_HitAnimeEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 2704);
    R(4) = 2;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 180);
    gm_set_u32(R(3) + 640, R(4));
}

/* 0x80796AD0: dModelPlayManager_c::executeState_HitAnimeEndWait (its StateID's, sinit) */
static void pm_executeState_HitAnimeEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 2704);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 180);
    R(0) = gm_u8(R(4) + 635);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + PM_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = PM_SID_CONFIRMATIONWINDOWONSTAGEWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80796B04: (empty; no StateID or vtable here refers to it) (by use) */
static void pm_noop_96b04(GM_CTX) {
    return;
}

/* 0x80796B10: dModelPlayManager_c::finalizeState_HitAnimeEndWait (its StateID's, sinit) */
static void pm_finalizeState_HitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80796B20: dModelPlayManager_c::initializeState_ConfirmationWindowOnStageWait (its StateID's, sinit) */
static void pm_initializeState_ConfirmationWindowOnStageWait(GM_CTX) {
    I2_FN(0x80796B20u);
    R(0) = 1;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 224);
    gm_set_u8(R(4) + 661, (uint8_t)R(0));
    BL(0x80796B44u, hle_fn_2_28680);
    R(0) = rotl32(R(3), 5) & 0xFFFFFFE0u;
    R(4) = R(31) + R(0);
    R(0) = gm_u32(R(4) + 468);
    if (CMPS(R(0), 2) == 0) {
        R(3) = gm_u32(R(31) + 224);
        R(0) = 6;
        gm_set_u32(R(3) + 652, R(0));
        R(3) = gm_u32(R(31) + 224);
        R(0) = gm_u32(R(4) + 464);
        gm_set_u32(R(3) + 656, R(0));
    } else {
        R(3) = gm_u32(R(31) + 224);
        R(0) = 4;
        gm_set_u32(R(3) + 652, R(0));
    }
}

/* 0x80796BA0: dModelPlayManager_c::executeState_ConfirmationWindowOnStageWait (its StateID's, sinit) */
static void pm_executeState_ConfirmationWindowOnStageWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 224);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + PM_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = PM_SID_CONFIRMATIONSELECT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80796BC8: (empty; no StateID or vtable here refers to it) (by use) */
static void pm_noop_96bc8(GM_CTX) {
    return;
}

/* 0x80796BD0: dModelPlayManager_c::finalizeState_ConfirmationWindowOnStageWait (its StateID's, sinit) */
static void pm_finalizeState_ConfirmationWindowOnStageWait(GM_CTX) {
    return;
}

/* 0x80796BE0: dModelPlayManager_c::initializeState_ConfirmationSelect (its StateID's, sinit) */
static void pm_initializeState_ConfirmationSelect(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 2716, R(0));
}

/* 0x80796BF0: dModelPlayManager_c::executeState_ConfirmationSelect (its StateID's, sinit) */
static void pm_executeState_ConfirmationSelect(GM_CTX) {
    I2_FN(0x80796BF0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 224);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(6) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(7) = gm_u32(GAMEKEY_P);
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(3) + 2716);
    R(4) = R(7) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(8) = R(5);
    R(0) = gm_u32(R(4) + 28);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 1) == 0) {
            R(8) = 0;
        }
    }
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(4) = R(7) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u32(R(4) + 28);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(8), 0) == 0) {
            R(8) = 1;
        }
    }
    if (CMPS(R(8), R(5)) != 0) {
        R(4) = gm_u32(R(3) + 224);
        gm_set_u32(R(3) + 2716, R(8));
        gm_set_u32(R(4) + 644, R(8));
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 2304;
    R(3) = gm_u32(R(3) - 23448);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80796CA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(5) = gm_u32(R(31) + 224);
        R(0) = 1;
        R(3) = R(31) + PM_STATE;
        gm_set_u8(R(5) + 662, (uint8_t)R(0));
        R(4) = PM_SID_CONFIRMATIONSELECTDECISIONWAIT;
        R(12) = gm_u32(R(31) + PM_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80796CD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0;
    BL(0x80796CE4u, _Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei_800B53A0);
    if (CMPS(R(3), 0) != 0) {
        R(5) = gm_u32(R(31) + 224);
        R(0) = 1;
        R(3) = R(31) + PM_STATE;
        gm_set_u8(R(5) + 665, (uint8_t)R(0));
        R(4) = PM_SID_CONFIRMATIONSELECTDECISIONWAIT;
        R(5) = gm_u32(R(31) + 224);
        gm_set_u32(R(5) + 644, R(0));
        gm_set_u32(R(31) + 2716, R(0));
        R(12) = gm_u32(R(31) + PM_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80796D20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80796D40: dModelPlayManager_c::finalizeState_ConfirmationSelect (its StateID's, sinit) */
static void pm_finalizeState_ConfirmationSelect(GM_CTX) {
    return;
}

/* 0x80796D50: dModelPlayManager_c::initializeState_ConfirmationSelectDecisionWait (its StateID's, sinit) */
static void pm_initializeState_ConfirmationSelectDecisionWait(GM_CTX) {
    return;
}

/* 0x80796D60: dModelPlayManager_c::executeState_ConfirmationSelectDecisionWait (its StateID's, sinit) */
static void pm_executeState_ConfirmationSelectDecisionWait(GM_CTX) {
    I2_FN(0x80796D60u);
    NV_R(31, PM_BSS_39A0);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 224);
    R(0) = gm_u8(R(4) + 661);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 2716);
        if (CMPS(R(0), 1) == 0) {
            { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(31) + 168;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80796DB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            BL(0x80796DB8u, hle_fn_2_28680);
            R(0) = rotl32(R(3), 5) & 0xFFFFFFE0u;
            R(3) = R(30) + R(0);
            R(0) = gm_u32(R(3) + 468);
            if (CMPS(R(0), 2) == 0) {
                R(12) = gm_u32(R(30) + PM_STATE);
                R(3) = R(30) + PM_STATE;
                R(4) = R(31) + 552;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80796DE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(30) + PM_STATE);
                R(3) = R(30) + PM_STATE;
                R(4) = R(31) + 744;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80796E00u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80796E20: dModelPlayManager_c::finalizeState_ConfirmationSelectDecisionWait (its StateID's, sinit) */
static void pm_finalizeState_ConfirmationSelectDecisionWait(GM_CTX) {
    return;
}

/* 0x80796E30: dModelPlayManager_c::initializeState_CoinCountDown (its StateID's, sinit) */
static void pm_initializeState_CoinCountDown(GM_CTX) {
    I2_FN(0x80796E30u);
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    R(3) = gm_u32(SAVE_MNG_P);
    R(4) = -1;
    BL(0x80796E5Cu, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(31, R(3));
    R(3) = R(29);
    BL(0x80796E68u, hle_fn_2_28680);
    NV_R(30, R(3));
    R(3) = R(31);
    R(4) = R(30);
    BL(0x80796E78u, hle_fn_800CE150);
    R(3) = rotl32(R(30), 5) & 0xFFFFFFE0u;
    R(0) = 30;
    R(3) = R(29) + R(3);
    R(3) = gm_u32(R(3) + 464);
    gm_set_u32(R(29) + 2712, R(3));
    gm_set_u32(R(29) + 2720, R(0));
}

/* 0x80796EB0: dModelPlayManager_c::executeState_CoinCountDown (its StateID's, sinit) */
static void pm_executeState_CoinCountDown(GM_CTX) {
    R(4) = gm_u32(R(3) + 176);
    R(0) = gm_u8(R(4) + 639);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(3) + 2704);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 180);
    R(0) = gm_u8(R(4) + 635);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(4) = gm_u32(R(3) + 2720);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2720, R(0));
        return;
    }
    R(0) = gm_u32(R(3) + 2712);
    R(4) = 5;
    gm_set_u32(R(3) + 2720, R(4));
    if (CMPS(R(0), 0) != 0) {
        hle_fn_2_28650(ctx, base); return;
    }
    { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = PM_SID_COINPAYOUTANIMESTARTWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80796F28: (empty; no StateID or vtable here refers to it) (by use) */
static void pm_noop_96f28(GM_CTX) {
    return;
}

/* 0x80796F30: dModelPlayManager_c::finalizeState_CoinCountDown (its StateID's, sinit) */
static void pm_finalizeState_CoinCountDown(GM_CTX) {
    return;
}

/* 0x80796F40: dModelPlayManager_c::initializeState_CoinPayOutAnimeStartWait (its StateID's, sinit) */
static void pm_initializeState_CoinPayOutAnimeStartWait(GM_CTX) {
    R(0) = 30;
    gm_set_u32(R(3) + 2724, R(0));
}

/* 0x80796F50: dModelPlayManager_c::executeState_CoinPayOutAnimeStartWait (its StateID's, sinit) */
static void pm_executeState_CoinPayOutAnimeStartWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 2724);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2724, R(0));
        return;
    }
    { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = PM_SID_COINPAYOUTANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80796F80: (empty; no StateID or vtable here refers to it) (by use) */
static void pm_noop_96f80(GM_CTX) {
    return;
}

/* 0x80796F90: dModelPlayManager_c::finalizeState_CoinPayOutAnimeStartWait (its StateID's, sinit) */
static void pm_finalizeState_CoinPayOutAnimeStartWait(GM_CTX) {
    return;
}

/* 0x80796FA0: dModelPlayManager_c::initializeState_CoinPayOutAnimeEndWait (its StateID's, sinit) */
static void pm_initializeState_CoinPayOutAnimeEndWait(GM_CTX) {
    I2_FN(0x80796FA0u);
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 169;
    BL(0x80796FC8u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(0) = gm_u32(R(31) + 2704);
    R(4) = 4;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    R(3) = gm_u32(R(3) + 180);
    gm_set_u32(R(3) + 640, R(4));
}

/* 0x80797000: dModelPlayManager_c::executeState_CoinPayOutAnimeEndWait (its StateID's, sinit) */
static void pm_executeState_CoinPayOutAnimeEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 2704);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 180);
    R(0) = gm_u8(R(4) + 635);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + PM_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = PM_SID_WIPEWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80797034: (empty; no StateID or vtable here refers to it) (by use) */
static void pm_noop_97034(GM_CTX) {
    return;
}

/* 0x80797040: dModelPlayManager_c::finalizeState_CoinPayOutAnimeEndWait (its StateID's, sinit) */
static void pm_finalizeState_CoinPayOutAnimeEndWait(GM_CTX) {
    I2_FN(0x80797040u);
    NV_R(31, R(3));
    BL(0x80797058u, hle_fn_2_28680);
    R(0) = rotl32(R(3), 5) & 0xFFFFFFE0u;
    R(4) = 3;
    R(3) = R(31) + R(0);
    gm_set_u32(R(3) + 468, R(4));
}

/* 0x80797080: dModelPlayManager_c::initializeState_WipeWait (its StateID's, sinit) */
static void pm_initializeState_WipeWait(GM_CTX) {
    R(0) = 15;
    gm_set_u32(R(3) + 2728, R(0));
}

/* 0x80797090: dModelPlayManager_c::executeState_WipeWait (its StateID's, sinit) */
static void pm_executeState_WipeWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 2728);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2728, R(0));
        return;
    }
    { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = PM_SID_MODELPLAYSTARTSETUP;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807970C0: (empty; no StateID or vtable here refers to it) (by use) */
static void pm_noop_970c0(GM_CTX) {
    return;
}

/* 0x807970D0: dModelPlayManager_c::finalizeState_WipeWait (its StateID's, sinit) */
static void pm_finalizeState_WipeWait(GM_CTX) {
    return;
}

/* 0x807970E0: dModelPlayManager_c::initializeState_ModelPlayStartSetup (its StateID's, sinit) */
static void pm_initializeState_ModelPlayStartSetup(GM_CTX) {
    return;
}

/* 0x807970F0: dModelPlayManager_c::executeState_ModelPlayStartSetup (its StateID's, sinit) */
static void pm_executeState_ModelPlayStartSetup(GM_CTX) {
    I2_FN(0x807970F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(31, R(3));
    BL(0x8079710Cu, hle_fn_2_28680);
    R(0) = rotl32(R(3), 5) & 0xFFFFFFE0u;
    R(8) = 0x80370000u;
    R(3) = R(31) + R(0);
    R(10) = 1;
    NV_R(27, gm_u32(R(3) + 440));
    NV_R(28, 4);
    R(0) = gm_u32(R(3) + 444);
    R(7) = R(8) + 15712;
    NV_R(29, gm_u32(R(3) + 460));
    R(9) = 0x80430000u;
    NV_R(30, gm_u32(R(3) + 452));
    R(4) = 0;
    R(11) = gm_u32(R(3) + 448);
    R(5) = 2;
    R(12) = gm_u32(R(3) + 456);
    R(3) = 6;
    gm_set_u8(sp + 20, (uint8_t)R(27));
    R(6) = 1;
    gm_set_u8(sp + 21, (uint8_t)R(0));
    gm_set_u8(sp + 22, (uint8_t)R(27));
    gm_set_u8(sp + 23, (uint8_t)R(0));
    R(0) = gm_u32(sp + 20);
    gm_set_u32(sp + 16, R(28));
    gm_set_u8(sp + 14, (uint8_t)R(29));
    gm_set_u8(sp + 13, (uint8_t)R(30));
    gm_set_u32(sp + 8, R(12));
    gm_set_u8(sp + 12, (uint8_t)R(11));
    gm_set_u8(sp + 15, (uint8_t)R(10));
    gm_set_u8(DSCCRSIN_C_M_ISDISPOFF, (uint8_t)R(10));
    gm_set_u32(DSCRESTARTCRSIN_C_M_STAR, R(12));
    gm_set_u8(R(7) + 4, (uint8_t)R(11));
    gm_set_u8(R(7) + 5, (uint8_t)R(30));
    gm_set_u8(R(7) + 6, (uint8_t)R(29));
    gm_set_u8(R(7) + 7, (uint8_t)R(10));
    gm_set_u32(R(7) + 8, R(28));
    gm_set_u32(R(7) + 12, R(0));
    BL(0x807971A0u, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
    R(3) = 0x80430000u;
    R(5) = gm_u32(INFO_P);
    R(3) = R(31) + PM_STATE;
    R(0) = gm_u32(R(31) + 2696);
    R(4) = PM_SID_MODELPLAYSTARTWAIT;
    gm_set_u32(R(5) + 2796, R(0));
    R(0) = gm_u32(R(31) + 2704);
    gm_set_u32(R(5) + 2800, R(0));
    R(12) = gm_u32(R(31) + PM_STATE);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807971D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 48;
}

/* 0x807971F0: dModelPlayManager_c::finalizeState_ModelPlayStartSetup (its StateID's, sinit) */
static void pm_finalizeState_ModelPlayStartSetup(GM_CTX) {
    return;
}

/* 0x80797200: dModelPlayManager_c::initializeState_ModelPlayStartWait (its StateID's, sinit) */
static void pm_initializeState_ModelPlayStartWait(GM_CTX) {
    return;
}

/* 0x80797210: dModelPlayManager_c::executeState_ModelPlayStartWait (its StateID's, sinit) */
static void pm_executeState_ModelPlayStartWait(GM_CTX) {
    return;
}

/* 0x80797220: dModelPlayManager_c::finalizeState_ModelPlayStartWait (its StateID's, sinit) */
static void pm_finalizeState_ModelPlayStartWait(GM_CTX) {
    return;
}

/* 0x80797230: dModelPlayManager_c::initializeState_MoveBeforeActiveOff (its StateID's, sinit) */
static void pm_initializeState_MoveBeforeActiveOff(GM_CTX) {
    R(0) = gm_u32(R(3) + 2704);
    R(4) = -1;
    gm_set_u32(R(3) + 2708, R(4));
    R(4) = 5;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 180);
    gm_set_u32(R(3) + 640, R(4));
}

/* 0x80797260: dModelPlayManager_c::executeState_MoveBeforeActiveOff (its StateID's, sinit) */
static void pm_executeState_MoveBeforeActiveOff(GM_CTX) {
    R(0) = gm_u32(R(3) + 2704);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 180);
    R(0) = gm_u8(R(4) + 635);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + PM_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = PM_SID_LEFTRIGHTMOVEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80797294: (empty; no StateID or vtable here refers to it) (by use) */
static void pm_noop_97294(GM_CTX) {
    return;
}

/* 0x807972A0: dModelPlayManager_c::finalizeState_MoveBeforeActiveOff (its StateID's, sinit) */
static void pm_finalizeState_MoveBeforeActiveOff(GM_CTX) {
    return;
}

/* 0x807972B0: dModelPlayManager_c::initializeState_LeftRightMoveEndWait (its StateID's, sinit) */
static void pm_initializeState_LeftRightMoveEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 2680);
    if (CMPS(R(0), 1) == 0) {
        R(4) = gm_u32(R(3) + 176);
        R(5) = 1;
        R(0) = 3;
        gm_set_u32(R(4) + 644, R(5));
        R(4) = gm_u32(R(3) + 220);
        gm_set_u32(R(4) + 604, R(0));
    } else {
        R(4) = gm_u32(R(3) + 176);
        R(0) = 2;
        gm_set_u32(R(4) + 644, R(0));
        R(4) = gm_u32(R(3) + 220);
        gm_set_u32(R(4) + 604, R(0));
    }
    R(5) = gm_u32(R(3) + 2700);
    R(0) = gm_u32(R(3) + 2704);
    R(4) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(5) = R(4) + R(5);
    R(0) = R(5) + R(0);
    R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
    R(4) = R(3) + R(0);
    R(0) = gm_u32(R(4) + 468);
    if (CMPS(R(0), 0) == 0) {
        R(0) = rotl32(R(5), 5) & 0xFFFFFFE0u;
        R(6) = 4;
        R(4) = R(3) + R(0);
        R(0) = gm_u32(R(4) + 596);
        if (CMPS(R(0), 0) != 0) {
            gm_set_u32(R(3) + 2704, R(6));
        } else {
            R(0) = gm_u32(R(4) + 564);
            R(6) = 3;
            if (CMPS(R(0), 0) != 0) {
                gm_set_u32(R(3) + 2704, R(6));
            } else {
                R(0) = gm_u32(R(4) + 532);
                R(6) = 2;
                if (CMPS(R(0), 0) != 0) {
                    gm_set_u32(R(3) + 2704, R(6));
                } else {
                    R(0) = gm_u32(R(4) + 500);
                    R(6) = 1;
                    if (CMPS(R(0), 0) != 0) {
                        gm_set_u32(R(3) + 2704, R(6));
                    } else {
                        R(0) = gm_u32(R(4) + 468);
                        R(6) = 0;
                        if (CMPS(R(0), 0) != 0) {
                            gm_set_u32(R(3) + 2704, R(6));
                        }
                    }
                }
            }
        }
    }
    R(4) = rotl32(R(5), 5) & 0xFFFFFFE0u;
    R(0) = 5;
    R(11) = R(3) + 20;
    R(6) = 1;
    R(12) = R(3) + R(4);
    R(5) = 6;
    ctx->ctr = R(0);
    for (;;) {
        R(4) = gm_u32(R(11) + 180);
        gm_set_u8(R(4) + 633, (uint8_t)R(6));
        R(10) = gm_u32(R(12) + 448);
        R(9) = gm_u32(R(12) + 468);
        R(8) = gm_u32(R(12) + 444);
        R(7) = gm_u32(R(12) + 440);
        R(0) = gm_u32(R(12) + 464);
        R(12) = R(12) + 32;
        R(4) = gm_u32(R(11) + 180);
        gm_set_u8(R(4) + 634, (uint8_t)R(6));
        gm_set_u32(R(4) + 644, R(0));
        gm_set_u32(R(4) + 648, R(7));
        gm_set_u32(R(4) + 652, R(8));
        gm_set_u32(R(4) + 660, R(9));
        gm_set_u32(R(4) + 664, R(10));
        R(4) = gm_u32(R(11) + 180);
        R(11) = R(11) + 4;
        gm_set_u32(R(4) + 640, R(5));
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(3) + 2700);
    R(5) = gm_u32(R(3) + 2704);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = R(0) + R(4);
    R(0) = R(5) + R(0);
    R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
    R(4) = R(3) + R(0);
    R(0) = gm_u32(R(4) + 468);
    if (CMPS(R(0), 1) == 0) return;
    R(0) = R(5) + 5;
    R(4) = 7;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 180);
    gm_set_u32(R(3) + 640, R(4));
}

/* 0x80797440: dModelPlayManager_c::executeState_LeftRightMoveEndWait (its StateID's, sinit) */
static void pm_executeState_LeftRightMoveEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 176);
    R(0) = gm_u8(R(4) + 639);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = gm_u32(R(3) + 220);
    R(0) = gm_u8(R(4) + 598);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + PM_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = PM_SID_LEFTRIGHTMOVEENDAFTER;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80797478: (empty; no StateID or vtable here refers to it) (by use) */
static void pm_noop_97478(GM_CTX) {
    return;
}

/* 0x80797480: dModelPlayManager_c::finalizeState_LeftRightMoveEndWait (its StateID's, sinit) */
static void pm_finalizeState_LeftRightMoveEndWait(GM_CTX) {
    GM_FN(0x80797480u); GM_NV_KEEP;
    R(0) = 5;
    R(12) = R(3);
    R(7) = 0;
    R(6) = 1;
    R(5) = gm_u32(R(3) + 2700);
    R(4) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + R(5);
    R(5) = 6;
    R(4) = rotl32(R(4), 5) & 0xFFFFFFE0u;
    NV_R(31, R(3) + R(4));
    ctx->ctr = R(0);
    for (;;) {
        R(4) = gm_u32(R(12) + 200);
        gm_set_u8(R(4) + 633, (uint8_t)R(7));
        R(11) = gm_u32(R(31) + 448);
        R(10) = gm_u32(R(31) + 468);
        R(9) = gm_u32(R(31) + 444);
        R(8) = gm_u32(R(31) + 440);
        R(0) = gm_u32(R(31) + 464);
        NV_R(31, R(31) + 32);
        R(4) = gm_u32(R(12) + 180);
        gm_set_u8(R(4) + 634, (uint8_t)R(6));
        gm_set_u32(R(4) + 644, R(0));
        gm_set_u32(R(4) + 648, R(8));
        gm_set_u32(R(4) + 652, R(9));
        gm_set_u32(R(4) + 660, R(10));
        gm_set_u32(R(4) + 664, R(11));
        R(4) = gm_u32(R(12) + 180);
        R(12) = R(12) + 4;
        gm_set_u32(R(4) + 640, R(5));
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(3) + 2700);
    R(5) = gm_u32(R(3) + 2704);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = R(0) + R(4);
    R(0) = R(5) + R(0);
    R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
    R(4) = R(3) + R(0);
    R(0) = gm_u32(R(4) + 468);
    if (CMPS(R(0), 1) != 0) {
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(5) = 7;
        R(4) = R(3) + R(0);
        R(4) = gm_u32(R(4) + 180);
        gm_set_u32(R(4) + 640, R(5));
    }
    R(5) = gm_u32(R(3) + 2700);
    R(0) = 0;
    gm_set_u32(R(3) + 2680, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    gm_set_u32(R(3) + 2696, R(5));
    if (!CR_BIT(ctx, 1)) {
        R(3) = gm_u32(R(3) + 220);
        R(0) = gm_u8(R(3) + 601);
        if (CMPS(R(0), 0) != 0) {
            R(0) = 4;
            gm_set_u32(R(3) + 604, R(0));
            return;
        }
        R(0) = 4;
        gm_set_u32(R(3) + 604, R(0));
        R(0) = 1;
        gm_set_u8(R(3) + 602, (uint8_t)R(0));
        return;
    }
    R(4) = gm_u32(R(3) + 2736);
    R(0) = R(4) - 1;
    if (CMPS(R(5), R(0)) >= 0) {
        R(3) = gm_u32(R(3) + 220);
        R(0) = gm_u8(R(3) + 599);
        if (CMPS(R(0), 0) != 0) {
            R(0) = 5;
            gm_set_u32(R(3) + 604, R(0));
            return;
        }
        R(0) = 5;
        gm_set_u32(R(3) + 604, R(0));
        R(0) = 1;
        gm_set_u8(R(3) + 600, (uint8_t)R(0));
        return;
    }
    R(3) = gm_u32(R(3) + 220);
    R(0) = 1;
    gm_set_u32(R(3) + 604, R(0));
    gm_set_u8(R(3) + 600, (uint8_t)R(0));
    gm_set_u8(R(3) + 602, (uint8_t)R(0));
}

/* 0x807975F0: dModelPlayManager_c::initializeState_LeftRightMoveEndAfter (its StateID's, sinit) */
static void pm_initializeState_LeftRightMoveEndAfter(GM_CTX) {
    return;
}

/* 0x80797600: dModelPlayManager_c::executeState_LeftRightMoveEndAfter (its StateID's, sinit) */
static void pm_executeState_LeftRightMoveEndAfter(GM_CTX) {
    R(4) = gm_u32(R(3) + 176);
    R(0) = gm_u8(R(4) + 639);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(3) + 2704);
    gm_set_u32(R(3) + 2708, R(0));
    R(4) = PM_SID_SUCCESSIONKEYWAIT;
    { uint32_t ea_ = R(3) + PM_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80797630: (empty; no StateID or vtable here refers to it) (by use) */
static void pm_noop_97630(GM_CTX) {
    return;
}

/* 0x80797640: dModelPlayManager_c::finalizeState_LeftRightMoveEndAfter (its StateID's, sinit) */
static void pm_finalizeState_LeftRightMoveEndAfter(GM_CTX) {
    return;
}

/* 0x80797650: dModelPlayManager_c::initializeState_ButtonAnimeEndWait (its StateID's, sinit) */
static void pm_initializeState_ButtonAnimeEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 2708);
    if (CMPS(R(0), 0) >= 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = 5;
        R(4) = R(3) + R(0);
        R(4) = gm_u32(R(4) + 180);
        gm_set_u32(R(4) + 640, R(5));
    }
    R(0) = gm_u32(R(3) + 2704);
    R(4) = 0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 180);
    gm_set_u32(R(3) + 640, R(4));
}

/* 0x80797690: dModelPlayManager_c::executeState_ButtonAnimeEndWait (its StateID's, sinit) */
static void pm_executeState_ButtonAnimeEndWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 2704);
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 180);
    R(0) = gm_u8(R(4) + 635);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(3) + 2744);
    gm_set_u32(R(3) + 2708, R(5));
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = PM_SID_SUCCESSIONKEYWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    { uint32_t ea_ = R(3) + 116; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = PM_SID_KEYWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807976EC: (empty; no StateID or vtable here refers to it) (by use) */
static void pm_noop_976ec(GM_CTX) {
    return;
}

/* 0x807976F0: dModelPlayManager_c::finalizeState_ButtonAnimeEndWait (its StateID's, sinit) */
static void pm_finalizeState_ButtonAnimeEndWait(GM_CTX) {
    return;
}

/* 0x80797700: dModelPlayManager_c::initializeState_ExitEndWait (its StateID's, sinit) */
static void pm_initializeState_ExitEndWait(GM_CTX) {
    I2_FN(0x80797700u);
    R(6) = 5;
    R(5) = 0x80430000u;
    R(0) = 4;
    R(4) = gm_u32(R(3) + 176);
    gm_set_u32(R(4) + 644, R(0));
    R(4) = 0;
    R(0) = gm_u32(R(3) + 2704);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 180);
    gm_set_u32(R(3) + 640, R(6));
    R(3) = gm_u32(D_8042A2C8);
    BL(0x80797740u, hle_HideSelectCursor);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x8079774Cu, hle_fn_8019CC70);
    R(3) = 0x80430000u;
    R(4) = 122;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x80797760u, hle_startSystemSe__11SndAudioMgrFUiUl);
}

/* 0x80797770: dModelPlayManager_c::executeState_ExitEndWait (its StateID's, sinit) */
static void pm_executeState_ExitEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 176);
    R(0) = gm_u8(R(4) + 637);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + PM_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = PM_SID_FADEINENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80797798: (empty; no StateID or vtable here refers to it) (by use) */
static void pm_noop_97798(GM_CTX) {
    return;
}

/* 0x807977A0: dModelPlayManager_c::finalizeState_ExitEndWait (its StateID's, sinit) */
static void pm_finalizeState_ExitEndWait(GM_CTX) {
    R(3) = 0x809A0000u;
    R(3) = gm_u32(R(3) - 7904);
    fn_2_1208F0_8088E0A0(ctx, base); return;
}

/* 0x807977B0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void pm_stateFct_build(GM_CTX) {
    I2_FN(0x807977B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807977E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80797810: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void pm_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80797820: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void pm_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80797840: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void pm_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80797860: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void pm_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80797880: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80948C78 + 0x5C) */
static void pm_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80797890: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80948C78 + 0x64) */
static void pm_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807978A0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80948C78 + 0x6C) */
static void pm_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807978B0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80948C78 + 0x70) */
static void pm_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807978C0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80948C78 + 0x74) */
static void pm_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807978D0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80948C78 + 0x78) */
static void pm_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807978E0: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80948C78 + 0x7C) */
static void pm_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80797980: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void pm_sinit(GM_CTX) {
    I2_FN(0x80797980u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 736;
    R(4) = PM_RO_4680;
    R(3) = 0x80430000u;
    NV_R(28, PM_DATA_8BD0);
    LFS(2, R(4) + 2540);
    R(6) = R(28) + 16;
    LFS(1, R(4) + 2544);
    LFS(0, R(4) + 2548);
    R(0) = gm_u32(OBJ_INIT_12);
    NV_R(29, PM_BSS_39A0);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_PM_DESTROYFORCELIST;
    R(5) = R(29) + 0;
    STFS(sp + 692, 2);
    R(3) = 0;
    STFS(sp + 696, 1);
    STFS(sp + 700, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x807979F4u, __register_global_object_8076D820);
    R(0) = gm_u8(R(29) + 1240);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(29) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        R(5) = R(29) + 16;
        R(6) = 30;
        R(4) = 5;
        R(3) = 15;
        R(0) = 1;
        st16(base, (R(5) + 2), R(6));
        st16(base, (R(5) + 4), R(4));
        st16(base, (R(5) + 6), R(6));
        st16(base, (R(5) + 8), R(3));
        gm_set_u8(R(29) + 1240, (uint8_t)R(0));
    }
    R(3) = R(28) + 520;
    R(6) = R(28) + 532;
    R(5) = R(28) + 544;
    NV_R(27, gm_u32(R(28) + 520));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1204;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 40;
    R(10) = gm_u32(R(28) + 532);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 544);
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
    BL(0x80797A94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 40;
    NV_R(27, gm_u32(sp + 680));
    NV_R(30, PM_DATA_942C);
    R(12) = gm_u32(sp + 684);
    NV_R(31, 0x807A0000u);
    R(11) = gm_u32(sp + 688);
    R(4) = R(31) - 30608;
    R(10) = gm_u32(sp + 668);
    R(5) = R(29) + 28;
    R(9) = gm_u32(sp + 672);
    R(8) = gm_u32(sp + 676);
    R(7) = gm_u32(sp + 656);
    R(6) = gm_u32(sp + 660);
    R(0) = gm_u32(sp + 664);
    gm_set_u32(R(29) + 40, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80797AFCu, __register_global_object_8076D820);
    R(3) = R(28) + 556;
    R(6) = R(28) + 568;
    R(5) = R(28) + 580;
    NV_R(27, gm_u32(R(28) + 556));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1248;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 104;
    R(10) = gm_u32(R(28) + 568);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 580);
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
    BL(0x80797B5Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 104;
    NV_R(27, gm_u32(sp + 644));
    R(12) = gm_u32(sp + 648);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 652);
    R(5) = R(29) + 88;
    R(10) = gm_u32(sp + 632);
    R(9) = gm_u32(sp + 636);
    R(8) = gm_u32(sp + 640);
    R(7) = gm_u32(sp + 620);
    R(6) = gm_u32(sp + 624);
    R(0) = gm_u32(sp + 628);
    gm_set_u32(R(29) + 104, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80797BB8u, __register_global_object_8076D820);
    R(3) = R(28) + 592;
    R(6) = R(28) + 604;
    R(5) = R(28) + 616;
    NV_R(27, gm_u32(R(28) + 592));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1292;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 168;
    R(10) = gm_u32(R(28) + 604);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 616);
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
    BL(0x80797C18u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 168;
    NV_R(27, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 616);
    R(5) = R(29) + 152;
    R(10) = gm_u32(sp + 596);
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
    gm_set_u32(R(29) + 168, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80797C74u, __register_global_object_8076D820);
    R(3) = R(28) + 628;
    R(6) = R(28) + 640;
    R(5) = R(28) + 652;
    NV_R(27, gm_u32(R(28) + 628));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1332;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 232;
    R(10) = gm_u32(R(28) + 640);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 652);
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
    BL(0x80797CD4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 232;
    NV_R(27, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 580);
    R(5) = R(29) + 216;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
    gm_set_u32(R(29) + 232, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80797D30u, __register_global_object_8076D820);
    R(3) = R(28) + 664;
    R(6) = R(28) + 676;
    R(5) = R(28) + 688;
    NV_R(27, gm_u32(R(28) + 664));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1380;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 296;
    R(10) = gm_u32(R(28) + 676);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 688);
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
    BL(0x80797D90u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 296;
    NV_R(27, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 544);
    R(5) = R(29) + 280;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
    gm_set_u32(R(29) + 296, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80797DECu, __register_global_object_8076D820);
    R(3) = R(28) + 700;
    R(6) = R(28) + 712;
    R(5) = R(28) + 724;
    NV_R(27, gm_u32(R(28) + 700));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1428;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 360;
    R(10) = gm_u32(R(28) + 712);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 724);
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
    BL(0x80797E4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 360;
    NV_R(27, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 508);
    R(5) = R(29) + 344;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(R(29) + 360, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80797EA8u, __register_global_object_8076D820);
    R(3) = R(28) + 736;
    R(6) = R(28) + 748;
    R(5) = R(28) + 760;
    NV_R(27, gm_u32(R(28) + 736));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1488;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 424;
    R(10) = gm_u32(R(28) + 748);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 760);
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
    BL(0x80797F08u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 424;
    NV_R(27, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 472);
    R(5) = R(29) + 408;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(R(29) + 424, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80797F64u, __register_global_object_8076D820);
    R(3) = R(28) + 772;
    R(6) = R(28) + 784;
    R(5) = R(28) + 796;
    NV_R(27, gm_u32(R(28) + 772));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1536;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 488;
    R(10) = gm_u32(R(28) + 784);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 796);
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
    BL(0x80797FC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 488;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 436);
    R(5) = R(29) + 472;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32(R(29) + 488, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80798020u, __register_global_object_8076D820);
    R(3) = R(28) + 808;
    R(6) = R(28) + 820;
    R(5) = R(28) + 832;
    NV_R(27, gm_u32(R(28) + 808));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1596;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 552;
    R(10) = gm_u32(R(28) + 820);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 832);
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
    BL(0x80798080u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 552;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 400);
    R(5) = R(29) + 536;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(29) + 552, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807980DCu, __register_global_object_8076D820);
    R(3) = R(28) + 844;
    R(6) = R(28) + 856;
    R(5) = R(28) + 868;
    NV_R(27, gm_u32(R(28) + 844));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1640;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 616;
    R(10) = gm_u32(R(28) + 856);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 868);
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
    BL(0x8079813Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 616;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 364);
    R(5) = R(29) + 600;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(29) + 616, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80798198u, __register_global_object_8076D820);
    R(3) = R(28) + 880;
    R(6) = R(28) + 892;
    R(5) = R(28) + 904;
    NV_R(27, gm_u32(R(28) + 880));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1696;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 680;
    R(10) = gm_u32(R(28) + 892);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 904);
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
    BL(0x807981F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 680;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 328);
    R(5) = R(29) + 664;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(29) + 680, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80798254u, __register_global_object_8076D820);
    R(3) = R(28) + 916;
    R(6) = R(28) + 928;
    R(5) = R(28) + 940;
    NV_R(27, gm_u32(R(28) + 916));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1748;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 744;
    R(10) = gm_u32(R(28) + 928);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 940);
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
    BL(0x807982B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 744;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 292);
    R(5) = R(29) + 728;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(29) + 744, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80798310u, __register_global_object_8076D820);
    R(3) = R(28) + 952;
    R(6) = R(28) + 964;
    R(5) = R(28) + 976;
    NV_R(27, gm_u32(R(28) + 952));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1788;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 808;
    R(10) = gm_u32(R(28) + 964);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 976);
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
    BL(0x80798370u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 808;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 792;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(29) + 808, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807983CCu, __register_global_object_8076D820);
    R(3) = R(28) + 988;
    R(6) = R(28) + 1000;
    R(5) = R(28) + 1012;
    NV_R(27, gm_u32(R(28) + 988));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1840;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 872;
    R(10) = gm_u32(R(28) + 1000);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1012);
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
    BL(0x8079842Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 872;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 856;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(29) + 872, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80798488u, __register_global_object_8076D820);
    R(3) = R(28) + 1024;
    R(6) = R(28) + 1036;
    R(5) = R(28) + 1048;
    NV_R(27, gm_u32(R(28) + 1024));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1888;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 936;
    R(10) = gm_u32(R(28) + 1036);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1048);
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
    BL(0x807984E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 936;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 920;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(29) + 936, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80798544u, __register_global_object_8076D820);
    R(3) = R(28) + 1060;
    R(6) = R(28) + 1072;
    R(5) = R(28) + 1084;
    NV_R(27, gm_u32(R(28) + 1060));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1940;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1000;
    R(10) = gm_u32(R(28) + 1072);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1084);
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
    BL(0x807985A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1000;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 984;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(29) + 1000, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80798600u, __register_global_object_8076D820);
    R(3) = R(28) + 1096;
    R(6) = R(28) + 1108;
    R(5) = R(28) + 1120;
    NV_R(27, gm_u32(R(28) + 1096));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1992;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1064;
    R(10) = gm_u32(R(28) + 1108);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1120);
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
    BL(0x80798660u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1064;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 1048;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 1064, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807986BCu, __register_global_object_8076D820);
    R(3) = R(28) + 1132;
    R(6) = R(28) + 1144;
    R(5) = R(28) + 1156;
    NV_R(27, gm_u32(R(28) + 1132));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2048;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1128;
    R(10) = gm_u32(R(28) + 1144);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1156);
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
    BL(0x8079871Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1128;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 30608;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 1112;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 1128, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80798778u, __register_global_object_8076D820);
    R(3) = R(28) + 1168;
    R(6) = R(28) + 1180;
    R(5) = R(28) + 1192;
    NV_R(27, gm_u32(R(28) + 1168));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 2096;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1192;
    R(10) = gm_u32(R(28) + 1180);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1192);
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
    BL(0x807987D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1192;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 30608;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 1176;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 1192, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80798834u, __register_global_object_8076D820);
    R(11) = sp + 736;
}

/* 0x80798850: the unit's static dWmLib::ForceInCourseList_t array (36 bytes each) destroyed with gm_coin_course.c's unit's destructor (__destroy_arr; the static init registers it) (by use) */
static void pm_destroyForceList(GM_CTX) {
    R(3) = PM_DATA_8BE0;
    R(5) = 36;
    R(4) = FORCE_LIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void mm_test_walk(GM_CTX, int which);   /* (below: RT_TEST_MODEMODEL) */
static void mm_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=modemodel) */
GM_HLE_VOID(fn_2_22CE0, A(0), MS_SIZE) { ms_build(GM_PASS); }
GM_HLE_INT (fn_2_22D10, A(0), MS_SIZE) { ms_ctor(GM_PASS); }
GM_HLE_INT (fn_2_22DC0, A(0), MS_SIZE) { ms_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_22E00, A(0), MS_SIZE) { ms_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_22E40, A(0), MS_SIZE) { ms_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_22EA0, A(0), MS_SIZE) { ms_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_22F10, A(0), MS_SIZE) { ms_dtor(GM_PASS); }
GM_HLE_INT (fn_2_22FA0, A(0), MS_SIZE) { ms_create(GM_PASS); }
GM_HLE_INT (fn_2_23080, A(0), MS_SIZE) { ms_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_23170, A(0), MS_SIZE) { mm_test_walk(GM_PASS, 0); ms_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_231D0, A(0), MS_SIZE) { ms_execute(GM_PASS); }
GM_HLE_VOID(fn_2_23250, A(0), MS_SIZE) { ms_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_23260, A(0), MS_SIZE) { ms_draw(GM_PASS); }
GM_HLE_VOID(fn_2_232A0, A(0), MS_SIZE) { ms_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_232B0, A(0), MS_SIZE) { ms_slidePane(GM_PASS); }
GM_HLE_VOID(fn_2_23330, A(0), MS_SIZE) { ms_initializeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_23380, A(0), MS_SIZE) { ms_executeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_233B0, A(0), MS_SIZE) { ms_noop_90b60(GM_PASS); }
GM_HLE_VOID(fn_2_233C0, A(0), MS_SIZE) { ms_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_233D0, A(0), MS_SIZE) { ms_finalizeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_233E0, A(0), MS_SIZE) { ms_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_23440, A(0), MS_SIZE) { ms_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_234A0, A(0), MS_SIZE) { ms_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_234C0, A(0), MS_SIZE) { ms_initializeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_23530, A(0), MS_SIZE) { ms_executeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_23590, A(0), MS_SIZE) { ms_finalizeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_235A0, A(0), MS_SIZE) { ms_initializeState_SelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_235C0, A(0), MS_SIZE) { ms_executeState_SelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_236C0, A(0), MS_SIZE) { ms_finalizeState_SelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_236D0, A(0), MS_SIZE) { ms_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_236F0, A(0), MS_SIZE) { ms_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_23750, A(0), MS_SIZE) { ms_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_23760, A(0), MS_SIZE) { ms_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_23770, A(0), MS_SIZE) { ms_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_237E0, A(0), MS_SIZE) { ms_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_237F0, A(0), MS_SIZE) { ms_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_23850, A(0), MS_SIZE) { ms_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_23860, A(0), MS_SIZE) { ms_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_23880, A(0), MS_SIZE) { ms_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_238A0, A(0), MS_SIZE) { ms_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_238C0, A(0), MS_SIZE) { ms_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_238D0, A(0), MS_SIZE) { ms_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_238E0, A(0), MS_SIZE) { ms_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_238F0, A(0), MS_SIZE) { ms_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_23900, A(0), MS_SIZE) { ms_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_23910, A(0), MS_SIZE) { ms_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_23920, A(0), MS_SIZE) { ms_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_239C0, A(0), MS_SIZE) { ms_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_23F80, A(0), PA_SIZE) { pa_build(GM_PASS); }
GM_HLE_INT (fn_2_23FB0, A(0), PA_SIZE) { pa_ctor(GM_PASS); }
GM_HLE_INT (fn_2_24060, A(0), PA_SIZE) { pa_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_240A0, A(0), PA_SIZE) { pa_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_240E0, A(0), PA_SIZE) { pa_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_24140, A(0), PA_SIZE) { pa_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_241B0, A(0), PA_SIZE) { pa_dtor(GM_PASS); }
GM_HLE_INT (fn_2_24240, A(0), PA_SIZE) { pa_create(GM_PASS); }
GM_HLE_INT (fn_2_24310, A(0), PA_SIZE) { pa_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_243F0, A(0), PA_SIZE) { mm_test_walk(GM_PASS, 1); pa_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_24430, A(0), PA_SIZE) { mm_selftest(GM_PASS); pa_execute(GM_PASS); }
GM_HLE_VOID(fn_2_244A0, A(0), PA_SIZE) { pa_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_244B0, A(0), PA_SIZE) { pa_draw(GM_PASS); }
GM_HLE_VOID(fn_2_244F0, A(0), PA_SIZE) { pa_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_24500, A(0), PA_SIZE) { pa_animFrame(GM_PASS); }
GM_HLE_VOID(fn_2_24590, A(0), PA_SIZE) { pa_initializeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_245A0, A(0), PA_SIZE) { pa_executeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_245C0, A(0), PA_SIZE) { pa_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_245D0, A(0), PA_SIZE) { pa_finalizeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_245F0, A(0), PA_SIZE) { pa_initializeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_24600, A(0), PA_SIZE) { pa_executeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_24688, A(0), PA_SIZE) { pa_noop_91e38(GM_PASS); }
GM_HLE_VOID(fn_2_24690, A(0), PA_SIZE) { pa_finalizeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_246A0, A(0), PA_SIZE) { pa_initializeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_24720, A(0), PA_SIZE) { pa_executeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_24790, A(0), PA_SIZE) { pa_finalizeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_24840, A(0), PA_SIZE) { pa_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_248C0, A(0), PA_SIZE) { pa_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_24930, A(0), PA_SIZE) { pa_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_249E0, A(0), PA_SIZE) { pa_initializeState_LeftOrRightExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_24A70, A(0), PA_SIZE) { pa_executeState_LeftOrRightExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_24AE0, A(0), PA_SIZE) { pa_finalizeState_LeftOrRightExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_24AF0, A(0), PA_SIZE) { pa_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_24B90, A(0), PA_SIZE) { pa_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_24C00, A(0), PA_SIZE) { pa_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_24C20, A(0), PA_SIZE) { pa_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_24C80, A(0), PA_SIZE) { pa_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_24C90, A(0), PA_SIZE) { pa_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_24CB0, A(0), PA_SIZE) { pa_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_24CD0, A(0), PA_SIZE) { pa_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_24CF0, A(0), PA_SIZE) { pa_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_24D00, A(0), PA_SIZE) { pa_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_24D10, A(0), PA_SIZE) { pa_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_24D20, A(0), PA_SIZE) { pa_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_24D30, A(0), PA_SIZE) { pa_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_24D40, A(0), PA_SIZE) { pa_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_24D50, A(0), PA_SIZE) { pa_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_24DF0, A(0), PA_SIZE) { pa_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_25390, A(0), PB_SIZE) { pb_build(GM_PASS); }
GM_HLE_INT (fn_2_253C0, A(0), PB_SIZE) { pb_ctor(GM_PASS); }
GM_HLE_INT (fn_2_25470, A(0), PB_SIZE) { pb_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_254B0, A(0), PB_SIZE) { pb_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_254F0, A(0), PB_SIZE) { pb_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_25550, A(0), PB_SIZE) { pb_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_255C0, A(0), PB_SIZE) { pb_dtor(GM_PASS); }
GM_HLE_INT (fn_2_25650, A(0), PB_SIZE) { pb_create(GM_PASS); }
GM_HLE_INT (fn_2_256F0, A(0), PB_SIZE) { pb_initLayout(GM_PASS); }
GM_HLE_VOID(fn_2_257E0, A(0), PB_SIZE) { pb_countStarCoins(GM_PASS); }
GM_HLE_VOID(fn_2_25880, A(0), PB_SIZE) { pb_dispStarCoins(GM_PASS); }
GM_HLE_INT (fn_2_258A0, A(0), PB_SIZE) { mm_test_walk(GM_PASS, 2); pb_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_258E0, A(0), PB_SIZE) { pb_execute(GM_PASS); }
GM_HLE_VOID(fn_2_25970, A(0), PB_SIZE) { pb_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_25980, A(0), PB_SIZE) { pb_draw(GM_PASS); }
GM_HLE_VOID(fn_2_259C0, A(0), PB_SIZE) { pb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_259D0, A(0), PB_SIZE) { pb_effectCoinVanish(GM_PASS); }
GM_HLE_VOID(fn_2_25AB0, A(0), PB_SIZE) { pb_initializeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_25AC0, A(0), PB_SIZE) { pb_executeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_25AE0, A(0), PB_SIZE) { pb_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_25AF0, A(0), PB_SIZE) { pb_finalizeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_25B00, A(0), PB_SIZE) { pb_initializeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_25B80, A(0), PB_SIZE) { pb_executeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_25BE0, A(0), PB_SIZE) { pb_finalizeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_25BF0, A(0), PB_SIZE) { pb_initializeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_25C00, A(0), PB_SIZE) { pb_executeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_25C80, A(0), PB_SIZE) { pb_noop_93430(GM_PASS); }
GM_HLE_VOID(fn_2_25C90, A(0), PB_SIZE) { pb_finalizeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_25CA0, A(0), PB_SIZE) { pb_initializeState_DateScroll(GM_PASS); }
GM_HLE_VOID(fn_2_25D20, A(0), PB_SIZE) { pb_executeState_DateScroll(GM_PASS); }
GM_HLE_VOID(fn_2_25D80, A(0), PB_SIZE) { pb_finalizeState_DateScroll(GM_PASS); }
GM_HLE_VOID(fn_2_25DE0, A(0), PB_SIZE) { pb_initializeState_CollectionCoinCount(GM_PASS); }
GM_HLE_VOID(fn_2_25E50, A(0), PB_SIZE) { pb_executeState_CollectionCoinCount(GM_PASS); }
GM_HLE_VOID(fn_2_25EB0, A(0), PB_SIZE) { pb_finalizeState_CollectionCoinCount(GM_PASS); }
GM_HLE_VOID(fn_2_25EC0, A(0), PB_SIZE) { pb_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_25F00, A(0), PB_SIZE) { pb_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_25F60, A(0), PB_SIZE) { pb_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_25F80, A(0), PB_SIZE) { pb_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_25FE0, A(0), PB_SIZE) { pb_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_25FF0, A(0), PB_SIZE) { pb_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_26010, A(0), PB_SIZE) { pb_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_26030, A(0), PB_SIZE) { pb_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_26050, A(0), PB_SIZE) { pb_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_26060, A(0), PB_SIZE) { pb_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_26070, A(0), PB_SIZE) { pb_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_26080, A(0), PB_SIZE) { pb_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_26090, A(0), PB_SIZE) { pb_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_260A0, A(0), PB_SIZE) { pb_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_260B0, A(0), PB_SIZE) { pb_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_26150, A(0), PB_SIZE) { pb_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_266F0, A(0), PD_SIZE) { pd_build(GM_PASS); }
GM_HLE_INT (fn_2_26720, A(0), PD_SIZE) { pd_ctor(GM_PASS); }
GM_HLE_INT (fn_2_267D0, A(0), PD_SIZE) { pd_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_26810, A(0), PD_SIZE) { pd_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_26850, A(0), PD_SIZE) { pd_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_268B0, A(0), PD_SIZE) { pd_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_26920, A(0), PD_SIZE) { pd_dtor(GM_PASS); }
GM_HLE_INT (fn_2_269B0, A(0), PD_SIZE) { pd_create(GM_PASS); }
GM_HLE_INT (fn_2_26A90, A(0), PD_SIZE) { pd_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_26BA0, A(0), PD_SIZE) { mm_test_walk(GM_PASS, 3); pd_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_26BE0, A(0), PD_SIZE) { pd_execute(GM_PASS); }
GM_HLE_VOID(fn_2_26C60, A(0), PD_SIZE) { pd_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_26C70, A(0), PD_SIZE) { pd_draw(GM_PASS); }
GM_HLE_VOID(fn_2_26CB0, A(0), PD_SIZE) { pd_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_26CC0, A(0), PD_SIZE) { pd_setTexts(GM_PASS); }
GM_HLE_VOID(fn_2_26F90, A(0), PD_SIZE) { pd_effectOpen(GM_PASS); }
GM_HLE_VOID(fn_2_27070, A(0), PD_SIZE) { pd_effectCoinKira(GM_PASS); }
GM_HLE_VOID(fn_2_27150, A(0), PD_SIZE) { pd_setAnim(GM_PASS); }
GM_HLE_VOID(fn_2_271E0, A(0), PD_SIZE) { pd_initializeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_271F0, A(0), PD_SIZE) { pd_executeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_27214, A(0), PD_SIZE) { pd_noop_949c4(GM_PASS); }
GM_HLE_VOID(fn_2_27220, A(0), PD_SIZE) { pd_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_27230, A(0), PD_SIZE) { pd_finalizeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_27260, A(0), PD_SIZE) { pd_initializeState_AnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_272F0, A(0), PD_SIZE) { pd_executeState_AnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_27390, A(0), PD_SIZE) { pd_finalizeState_AnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_273A0, A(0), PD_SIZE) { pd_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_27400, A(0), PD_SIZE) { pd_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_27410, A(0), PD_SIZE) { pd_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_27430, A(0), PD_SIZE) { pd_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_27450, A(0), PD_SIZE) { pd_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_27470, A(0), PD_SIZE) { pd_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_27480, A(0), PD_SIZE) { pd_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_27490, A(0), PD_SIZE) { pd_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_274A0, A(0), PD_SIZE) { pd_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_274B0, A(0), PD_SIZE) { pd_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_274C0, A(0), PD_SIZE) { pd_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_274D0, A(0), PD_SIZE) { pd_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_27570, A(0), PD_SIZE) { pd_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_27820, A(0), PG_SIZE) { pg_build(GM_PASS); }
GM_HLE_INT (fn_2_27850, A(0), PG_SIZE) { pg_ctor(GM_PASS); }
GM_HLE_INT (fn_2_278A0, A(0), PG_SIZE) { pg_dtor(GM_PASS); }
GM_HLE_INT (fn_2_27910, A(0), PG_SIZE) { pg_create(GM_PASS); }
GM_HLE_INT (fn_2_27990, A(0), PG_SIZE) { pg_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_27A50, A(0), PG_SIZE) { pg_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_27A90, A(0), PG_SIZE) { pg_execute(GM_PASS); }
GM_HLE_INT (fn_2_27AD0, A(0), PG_SIZE) { pg_draw(GM_PASS); }
GM_HLE_VOID(fn_2_27B10, A(0), PG_SIZE) { pg_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_27B20, A(0), PM_SIZE) { pm_build(GM_PASS); }
GM_HLE_VOID(fn_2_27B50, A(0), PM_SIZE) { pm_ctor(GM_PASS); }
GM_HLE_INT (fn_2_27C40, A(0), PM_SIZE) { pm_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_27C80, A(0), PM_SIZE) { pm_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_27CC0, A(0), PM_SIZE) { pm_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_27D20, A(0), PM_SIZE) { pm_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_27D90, A(0), PM_SIZE) { pm_dtor(GM_PASS); }
GM_HLE_INT (fn_2_27E20, A(0), PM_SIZE) { pm_create(GM_PASS); }
GM_HLE_INT (fn_2_28200, A(0), PM_SIZE) { mm_test_walk(GM_PASS, 4); pm_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_282C0, A(0), PM_SIZE) { pm_execute(GM_PASS); }
GM_HLE_VOID(fn_2_28310, A(0), PM_SIZE) { pm_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_28320, A(0), PM_SIZE) { pm_draw(GM_PASS); }
GM_HLE_INT (fn_2_28330, A(0), PM_SIZE) { pm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_28360, A(0), PM_SIZE) { pm_placeDates(GM_PASS); }
GM_HLE_VOID(fn_2_28520, A(0), PM_SIZE) { pm_copyColour(GM_PASS); }
GM_HLE_VOID(fn_2_28650, A(0), PM_SIZE) { pm_closeChosen(GM_PASS); }
GM_HLE_INT (fn_2_28680, A(0), PM_SIZE) { pm_chosenIndex(GM_PASS); }
GM_HLE_VOID(fn_2_286A0, A(0), PM_SIZE) { pm_countWorlds(GM_PASS); }
GM_HLE_VOID(fn_2_28720, A(0), PM_SIZE) { pm_checkAllCourses(GM_PASS); }
GM_HLE_VOID(fn_2_287C0, A(0), PM_SIZE) { pm_checkWorld9(GM_PASS); }
GM_HLE_INT (fn_2_28850, A(0), PM_SIZE) { pm_moveChoice(GM_PASS); }
GM_HLE_VOID(fn_2_288B0, A(0), PM_SIZE) { pm_initializeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_288D0, A(0), PM_SIZE) { pm_executeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_288FC, A(0), PM_SIZE) { pm_noop_960ac(GM_PASS); }
GM_HLE_VOID(fn_2_28900, A(0), PM_SIZE) { pm_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_28910, A(0), PM_SIZE) { pm_finalizeState_FadeInEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_28CE0, A(0), PM_SIZE) { pm_initializeState_OnStageEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_28DB0, A(0), PM_SIZE) { pm_executeState_OnStageEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_28E20, A(0), PM_SIZE) { pm_finalizeState_OnStageEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_28E30, A(0), PM_SIZE) { pm_initializeState_KeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_28E80, A(0), PM_SIZE) { pm_executeState_KeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_290B0, A(0), PM_SIZE) { pm_finalizeState_KeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_29100, A(0), PM_SIZE) { pm_initializeState_SuccessionKeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_29150, A(0), PM_SIZE) { pm_executeState_SuccessionKeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_292F0, A(0), PM_SIZE) { pm_finalizeState_SuccessionKeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_29300, A(0), PM_SIZE) { pm_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_29320, A(0), PM_SIZE) { pm_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_29354, A(0), PM_SIZE) { pm_noop_96b04(GM_PASS); }
GM_HLE_VOID(fn_2_29360, A(0), PM_SIZE) { pm_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_29370, A(0), PM_SIZE) { pm_initializeState_ConfirmationWindowOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_293F0, A(0), PM_SIZE) { pm_executeState_ConfirmationWindowOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_29418, A(0), PM_SIZE) { pm_noop_96bc8(GM_PASS); }
GM_HLE_VOID(fn_2_29420, A(0), PM_SIZE) { pm_finalizeState_ConfirmationWindowOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_29430, A(0), PM_SIZE) { pm_initializeState_ConfirmationSelect(GM_PASS); }
GM_HLE_VOID(fn_2_29440, A(0), PM_SIZE) { pm_executeState_ConfirmationSelect(GM_PASS); }
GM_HLE_VOID(fn_2_29590, A(0), PM_SIZE) { pm_finalizeState_ConfirmationSelect(GM_PASS); }
GM_HLE_VOID(fn_2_295A0, A(0), PM_SIZE) { pm_initializeState_ConfirmationSelectDecisionWait(GM_PASS); }
GM_HLE_VOID(fn_2_295B0, A(0), PM_SIZE) { pm_executeState_ConfirmationSelectDecisionWait(GM_PASS); }
GM_HLE_VOID(fn_2_29670, A(0), PM_SIZE) { pm_finalizeState_ConfirmationSelectDecisionWait(GM_PASS); }
GM_HLE_VOID(fn_2_29680, A(0), PM_SIZE) { pm_initializeState_CoinCountDown(GM_PASS); }
GM_HLE_VOID(fn_2_29700, A(0), PM_SIZE) { pm_executeState_CoinCountDown(GM_PASS); }
GM_HLE_VOID(fn_2_29778, A(0), PM_SIZE) { pm_noop_96f28(GM_PASS); }
GM_HLE_VOID(fn_2_29780, A(0), PM_SIZE) { pm_finalizeState_CoinCountDown(GM_PASS); }
GM_HLE_VOID(fn_2_29790, A(0), PM_SIZE) { pm_initializeState_CoinPayOutAnimeStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_297A0, A(0), PM_SIZE) { pm_executeState_CoinPayOutAnimeStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_297D0, A(0), PM_SIZE) { pm_noop_96f80(GM_PASS); }
GM_HLE_VOID(fn_2_297E0, A(0), PM_SIZE) { pm_finalizeState_CoinPayOutAnimeStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_297F0, A(0), PM_SIZE) { pm_initializeState_CoinPayOutAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_29850, A(0), PM_SIZE) { pm_executeState_CoinPayOutAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_29884, A(0), PM_SIZE) { pm_noop_97034(GM_PASS); }
GM_HLE_VOID(fn_2_29890, A(0), PM_SIZE) { pm_finalizeState_CoinPayOutAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_298D0, A(0), PM_SIZE) { pm_initializeState_WipeWait(GM_PASS); }
GM_HLE_VOID(fn_2_298E0, A(0), PM_SIZE) { pm_executeState_WipeWait(GM_PASS); }
GM_HLE_VOID(fn_2_29910, A(0), PM_SIZE) { pm_noop_970c0(GM_PASS); }
GM_HLE_VOID(fn_2_29920, A(0), PM_SIZE) { pm_finalizeState_WipeWait(GM_PASS); }
GM_HLE_VOID(fn_2_29930, A(0), PM_SIZE) { pm_initializeState_ModelPlayStartSetup(GM_PASS); }
GM_HLE_VOID(fn_2_29940, A(0), PM_SIZE) { pm_executeState_ModelPlayStartSetup(GM_PASS); }
GM_HLE_VOID(fn_2_29A40, A(0), PM_SIZE) { pm_finalizeState_ModelPlayStartSetup(GM_PASS); }
GM_HLE_VOID(fn_2_29A50, A(0), PM_SIZE) { pm_initializeState_ModelPlayStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_29A60, A(0), PM_SIZE) { pm_executeState_ModelPlayStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_29A70, A(0), PM_SIZE) { pm_finalizeState_ModelPlayStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_29A80, A(0), PM_SIZE) { pm_initializeState_MoveBeforeActiveOff(GM_PASS); }
GM_HLE_VOID(fn_2_29AB0, A(0), PM_SIZE) { pm_executeState_MoveBeforeActiveOff(GM_PASS); }
GM_HLE_VOID(fn_2_29AE4, A(0), PM_SIZE) { pm_noop_97294(GM_PASS); }
GM_HLE_VOID(fn_2_29AF0, A(0), PM_SIZE) { pm_finalizeState_MoveBeforeActiveOff(GM_PASS); }
GM_HLE_VOID(fn_2_29B00, A(0), PM_SIZE) { pm_initializeState_LeftRightMoveEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_29C90, A(0), PM_SIZE) { pm_executeState_LeftRightMoveEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_29CC8, A(0), PM_SIZE) { pm_noop_97478(GM_PASS); }
GM_HLE_VOID(fn_2_29CD0, A(0), PM_SIZE) { pm_finalizeState_LeftRightMoveEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_29E40, A(0), PM_SIZE) { pm_initializeState_LeftRightMoveEndAfter(GM_PASS); }
GM_HLE_VOID(fn_2_29E50, A(0), PM_SIZE) { pm_executeState_LeftRightMoveEndAfter(GM_PASS); }
GM_HLE_VOID(fn_2_29E80, A(0), PM_SIZE) { pm_noop_97630(GM_PASS); }
GM_HLE_VOID(fn_2_29E90, A(0), PM_SIZE) { pm_finalizeState_LeftRightMoveEndAfter(GM_PASS); }
GM_HLE_VOID(fn_2_29EA0, A(0), PM_SIZE) { pm_initializeState_ButtonAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_29EE0, A(0), PM_SIZE) { pm_executeState_ButtonAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_29F3C, A(0), PM_SIZE) { pm_noop_976ec(GM_PASS); }
GM_HLE_VOID(fn_2_29F40, A(0), PM_SIZE) { pm_finalizeState_ButtonAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_29F50, A(0), PM_SIZE) { pm_initializeState_ExitEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_29FC0, A(0), PM_SIZE) { pm_executeState_ExitEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_29FE8, A(0), PM_SIZE) { pm_noop_97798(GM_PASS); }
GM_HLE_VOID(fn_2_29FF0, A(0), PM_SIZE) { pm_finalizeState_ExitEndWait(GM_PASS); }
GM_HLE_INT (fn_2_2A000, A(0), PM_SIZE) { pm_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_2A060, A(0), PM_SIZE) { pm_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_2A070, A(0), PM_SIZE) { pm_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_2A090, A(0), PM_SIZE) { pm_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_2A0B0, A(0), PM_SIZE) { pm_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_2A0D0, A(0), PM_SIZE) { pm_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_2A0E0, A(0), PM_SIZE) { pm_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_2A0F0, A(0), PM_SIZE) { pm_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_2A100, A(0), PM_SIZE) { pm_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_2A110, A(0), PM_SIZE) { pm_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_2A120, A(0), PM_SIZE) { pm_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_2A130, A(0), PM_SIZE) { pm_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_2A1D0, A(0), PM_SIZE) { pm_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_2B0A0, A(0), PM_SIZE) { pm_destroyForceList(GM_PASS); }

/* ================================================================== directed test (RT_TEST_MODEMODEL)
   RT_TEST_MODEMODEL=<frames>[,<at>] (inert without the variable - menu-mode-model, HANDOFF_menu-mode-model.md):
   no input reaches the mode select (the multiplayer menus) or the hint movies (the world map's
   movie house: dScWMap_c creates them). With the variable, from the arrows' preExecute wrapper
   (an arrow lives through the stock inputs): once, <at> (300) frames after the first arrow's first, the
   set is created as that arrow's children as the world map scene does it (fBase_c::createChild:
   the manager, its base (+ 176), dates (+ 180 ..: two, in turn - the layout heap outside the world map has room for two), an arrow (+ 220) and a yes / no window
   (+ 224); the guide; and a mode select); then in the classes' preExecute wrappers each object of
   the set whose layout is loaded is shown (its visible flag) and every <frames> frames goes to the
   next of its states through its state machine's changeState (as rt_gamesetup.c's change_state
   does) - the manager once its create is done, and not to ModelPlayStartSetup (it starts the movie:
   a scene change). A test of the code, not a game. */
static const uint32_t mm_test_ms[] = { MS_SID_STARTWAIT, MS_SID_OPENANIMEENDWAIT, MS_SID_BUTTONCHANGEANIMEENDWAIT, MS_SID_SELECTWAIT, MS_SID_HITANIMEENDWAIT, MS_SID_EXITANIMEENDWAIT };
static const uint32_t mm_test_pa[] = { PA_SID_STARTWAIT, PA_SID_ACTIONWAIT, PA_SID_ONSTAGEANIMEENDWAIT, PA_SID_HITANIMEENDWAIT, PA_SID_LEFTORRIGHTEXITANIMEENDWAIT, PA_SID_EXITANIMEENDWAIT };
static const uint32_t mm_test_pb[] = { PB_SID_STARTWAIT, PB_SID_ONSTAGEANIMEENDWAIT, PB_SID_ACTIONWAIT, PB_SID_DATESCROLL, PB_SID_COLLECTIONCOINCOUNT, PB_SID_EXITANIMEENDWAIT };
static const uint32_t mm_test_pd[] = { PD_SID_ACTIONWAIT, PD_SID_ANIMEENDWAIT };
static const uint32_t mm_test_pm[] = { PM_SID_FADEINENDWAIT, PM_SID_ONSTAGEENDWAIT, PM_SID_KEYWAIT, PM_SID_SUCCESSIONKEYWAIT, PM_SID_HITANIMEENDWAIT, PM_SID_CONFIRMATIONWINDOWONSTAGEWAIT, PM_SID_CONFIRMATIONSELECT, PM_SID_CONFIRMATIONSELECTDECISIONWAIT, PM_SID_COINCOUNTDOWN, PM_SID_COINPAYOUTANIMESTARTWAIT, PM_SID_COINPAYOUTANIMEENDWAIT, PM_SID_WIPEWAIT, PM_SID_MODELPLAYSTARTWAIT, PM_SID_MOVEBEFOREACTIVEOFF, PM_SID_LEFTRIGHTMOVEENDWAIT, PM_SID_LEFTRIGHTMOVEENDAFTER, PM_SID_BUTTONANIMEENDWAIT, PM_SID_EXITENDWAIT };
#define STATE_MGR_VT_CHANGE 0x18        /* the state machine's changeState (its vtable + 0x18) */
#define FB_CREATE_CHILD     0x80162B00u /* fBase_c::createChild (_Z20CreateParentedObjectsPvic) */
#define PROF_YES_NO_WINDOW  704
#define PROF_MODE_SELECT    723
#define PROF_MODEL_PLAY_MANAGER 729
#define PROF_MODEL_PLAY_BASE 730
#define PROF_MODEL_PLAY_DATE 731
#define PROF_MODEL_PLAY_ARROW 732
#define PROF_MODEL_PLAY_GUIDE 733
#define PM_BASE             176         /* (dModelPlayManager_c: its base, by use - the scene sets it) */
#define PM_DATES            180         /* (.. its ten dates) */
#define PM_ARROW            220         /* (.. its arrow) */
#define PM_YES_NO           224         /* (.. its yes / no window) */
#define PM_READY            2684        /* (.. its create done, by use) */
#define MM_TEST_CREATE_AT   300
#define MM_TEST_MAX         16
#define MM_TEST_DATES       2           /* (the layout heap holds two dates beside the other menus, not ten: the manager's ten slots share them) */
typedef struct { uint32_t loaded, state; const uint32_t *sids; int n; } mm_test_t;
static const mm_test_t mm_test_cls[5] = {
    { 620, MS_STATE, mm_test_ms, (int)(sizeof mm_test_ms / sizeof *mm_test_ms) },
    { 596, PA_STATE, mm_test_pa, (int)(sizeof mm_test_pa / sizeof *mm_test_pa) },
    { 636, PB_STATE, mm_test_pb, (int)(sizeof mm_test_pb / sizeof *mm_test_pb) },
    { 632, PD_STATE, mm_test_pd, (int)(sizeof mm_test_pd / sizeof *mm_test_pd) },
    { PM_READY, PM_STATE, mm_test_pm, (int)(sizeof mm_test_pm / sizeof *mm_test_pm) },
};
static uint32_t mm_test_obj[MM_TEST_MAX], mm_test_frames[MM_TEST_MAX], mm_test_next[MM_TEST_MAX];
static int mm_test_nobj;
static uint32_t mm_test_create(GM_CTX, uint32_t prof, uint32_t parent) {
    const uint32_t o = rt_gcall(ctx, base, FB_CREATE_CHILD, 4, prof, parent, 0, 0);
    if (o && mm_test_nobj < MM_TEST_MAX) mm_test_obj[mm_test_nobj++] = o;
    return o;
}
static void mm_test_walk(GM_CTX, int which) {
    static int every = -1, created, create_at = MM_TEST_CREATE_AT;
    static uint32_t first, host_frames;
    if (every < 0) {
        const char *e = getenv("RT_TEST_MODEMODEL"), *c = e ? strchr(e, ',') : 0;
        every = e && *e ? atoi(e) : 0;
        if (c && atoi(c + 1) > 0) create_at = atoi(c + 1);
    }
    if (every <= 0) return;
    const uint32_t self = R(3);
    if (which == 1 && !created && (first ? first == self : (first = self, 1)) && ++host_frames >= (uint32_t)create_at) {
        created = 1;
        rt_log("test", "RT_TEST_MODEMODEL: the mode select and the hint movies' set created under %08X", self);
        const uint32_t m = mm_test_create(GM_PASS, PROF_MODEL_PLAY_MANAGER, self);
        const uint32_t b = mm_test_create(GM_PASS, PROF_MODEL_PLAY_BASE, self);
        uint32_t d[MM_TEST_DATES];
        for (int i = 0; i < MM_TEST_DATES; i++) d[i] = mm_test_create(GM_PASS, PROF_MODEL_PLAY_DATE, self);
        const uint32_t a = mm_test_create(GM_PASS, PROF_MODEL_PLAY_ARROW, self);
        const uint32_t y = rt_gcall(ctx, base, FB_CREATE_CHILD, 4, PROF_YES_NO_WINDOW, self, 0, 0);
        rt_gcall(ctx, base, FB_CREATE_CHILD, 4, PROF_MODEL_PLAY_GUIDE, self, 0, 0);
        mm_test_create(GM_PASS, PROF_MODE_SELECT, self);
        gm_set_u32(m + PM_BASE, b);
        for (int i = 0; i < 10; i++) gm_set_u32(m + PM_DATES + 4 * i, d[i % MM_TEST_DATES]);
        gm_set_u32(m + PM_ARROW, a);
        gm_set_u32(m + PM_YES_NO, y);
        return;
    }
    int k = 0;
    while (k < mm_test_nobj && mm_test_obj[k] != self) k++;
    if (k == mm_test_nobj) return;                            /* (not one of the test's) */
    const mm_test_t *c = &mm_test_cls[which];
    ++mm_test_frames[k];
    if (!gm_u8(self + c->loaded)) return;
    if (which != 4) gm_set_u8(self + c->loaded + 1, 1);       /* (shown: the execute runs the states) */
    if (mm_test_frames[k] % (uint32_t)every) return;
    const uint32_t sid = c->sids[mm_test_next[k]++ % c->n];
    const uint32_t mgr = self + c->state;
    rt_log("test", "RT_TEST_MODEMODEL: %d %08X -> state %08X", which, self, sid);
    rt_gcall(ctx, base, gm_u32(gm_u32(mgr) + STATE_MGR_VT_CHANGE), 2, mgr, sid);
}

/* ================================================================== self-test (RT_GM_SELFTEST=modemodel)
   The functions that work on the object and the pointers in it alone - the empty ones, the states'
   initializes and finalizes that only show / hide panes and set the object's flags, the state
   templates' disposes, the mode select's pane slide (ms_slidePane: the mode select is otherwise
   unreachable - its layout archive is not on the disc), the manager's chosen-entry helpers
   (pm_chosenIndex, pm_moveChoice, pm_closeChosen: the page + 2696 and the choice + 2704 kept small)
   - over a scratch object whose words are small numbers or pointers into the scratch; run once from
   the arrows' execute. Not here: what needs the layouts, the animations, the sounds, the save, the
   state machines' calls. */
#define MM_SCRATCH          0x80380000u
#define MM_SCRATCH_LEN      0x2000
#define MM_S_PTR            (MM_SCRATCH + 0x1FF0)
#define MM_S_PANES          0x1000      /* (the pointers lead into the first 0x1000 bytes: + 644 stays inside) */
#define PM_PAGE             2696        /* (dModelPlayManager_c: the page, by use) */
#define PM_CHOICE           2704        /* (.. the entry chosen on it, by use) */
static const gm_test_t mm_tests[] = {
    GM_TEST(fn_2_232B0, 0, ""), GM_TEST(fn_2_23330, 0, ""), GM_TEST(fn_2_233B0, 0, ""), GM_TEST(fn_2_233D0, 0, ""),
    GM_TEST(fn_2_234A0, 0, ""), GM_TEST(fn_2_23590, 0, ""), GM_TEST(fn_2_23750, 0, ""), GM_TEST(fn_2_237E0, 0, ""),
    GM_TEST(fn_2_23850, 0, "P"), GM_TEST(fn_2_24590, 0, ""), GM_TEST(fn_2_245D0, 0, ""), GM_TEST(fn_2_245F0, 0, ""),
    GM_TEST(fn_2_24688, 0, ""), GM_TEST(fn_2_24690, 0, ""), GM_TEST(fn_2_24AE0, 0, ""), GM_TEST(fn_2_24C00, 0, ""),
    GM_TEST(fn_2_24C80, 0, "P"), GM_TEST(fn_2_25AF0, 0, ""), GM_TEST(fn_2_25BE0, 0, ""), GM_TEST(fn_2_25BF0, 0, ""),
    GM_TEST(fn_2_25C80, 0, ""), GM_TEST(fn_2_25C90, 0, ""), GM_TEST(fn_2_25EB0, 0, ""), GM_TEST(fn_2_25F60, 0, ""),
    GM_TEST(fn_2_25FE0, 0, "P"), GM_TEST(fn_2_271E0, 0, ""), GM_TEST(fn_2_27214, 0, ""), GM_TEST(fn_2_27230, 0, ""),
    GM_TEST(fn_2_27390, 0, ""), GM_TEST(fn_2_27400, 0, "P"), GM_TEST(fn_2_28320, 0, ""), GM_TEST(fn_2_28650, 0, ""),
    GM_TEST(fn_2_28680, 0, ""), GM_TEST(fn_2_28850, 0, "ii"), GM_TEST(fn_2_288B0, 0, ""), GM_TEST(fn_2_288FC, 0, ""),
    GM_TEST(fn_2_28E20, 0, ""), GM_TEST(fn_2_292F0, 0, ""), GM_TEST(fn_2_29300, 0, ""), GM_TEST(fn_2_29354, 0, ""),
    GM_TEST(fn_2_29360, 0, ""), GM_TEST(fn_2_29418, 0, ""), GM_TEST(fn_2_29420, 0, ""), GM_TEST(fn_2_29430, 0, ""),
    GM_TEST(fn_2_29590, 0, ""), GM_TEST(fn_2_295A0, 0, ""), GM_TEST(fn_2_29670, 0, ""), GM_TEST(fn_2_29778, 0, ""),
    GM_TEST(fn_2_29780, 0, ""), GM_TEST(fn_2_29790, 0, ""), GM_TEST(fn_2_297D0, 0, ""), GM_TEST(fn_2_297E0, 0, ""),
    GM_TEST(fn_2_29884, 0, ""), GM_TEST(fn_2_298D0, 0, ""), GM_TEST(fn_2_29910, 0, ""), GM_TEST(fn_2_29920, 0, ""),
    GM_TEST(fn_2_29930, 0, ""), GM_TEST(fn_2_29A40, 0, ""), GM_TEST(fn_2_29A50, 0, ""), GM_TEST(fn_2_29A60, 0, ""),
    GM_TEST(fn_2_29A70, 0, ""), GM_TEST(fn_2_29A80, 0, ""), GM_TEST(fn_2_29AE4, 0, ""), GM_TEST(fn_2_29AF0, 0, ""),
    GM_TEST(fn_2_29CC8, 0, ""), GM_TEST(fn_2_29E40, 0, ""), GM_TEST(fn_2_29E80, 0, ""), GM_TEST(fn_2_29E90, 0, ""),
    GM_TEST(fn_2_29EA0, 0, ""), GM_TEST(fn_2_29F3C, 0, ""), GM_TEST(fn_2_29F40, 0, ""), GM_TEST(fn_2_29FE8, 0, ""),
    GM_TEST(fn_2_2A060, 0, "P"),
};
static void mm_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < MM_SCRATCH_LEN; a += 4)
        gm_set_u32(MM_SCRATCH + a, gm_rand() % 2 ? MM_SCRATCH + (gm_rand() % MM_S_PANES & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
    gm_set_u32(MM_SCRATCH + PM_PAGE, gm_rand() % 2);
    gm_set_u32(MM_SCRATCH + PM_CHOICE, gm_rand() % 10);
}
static uint32_t mm_arg(char k) {
    if (k == 'P') return MM_S_PTR;
    if (k == 'i') return gm_rand() % 6;
    return 0xDEADBEEFu;
}
static void mm_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("modemodel")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { MM_SCRATCH, MM_SCRATCH_LEN };
    const gm_selftest_t t = { "modemodel", mm_tests, (int)(sizeof mm_tests / sizeof *mm_tests), 300, r, 1, mm_randomize, mm_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
