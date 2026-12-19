/* gm_menu_multi.c - layout classes in d_basesNP, one unit each (linked 0x80798960-0x807A3F8F):
 * dMultiCourseSelect_c (MULTI_COURSE_SELECT: the multiplayer modes' course select) with its
 * dMultiCourseSelectContents_c (MULTI_COURSE_SELECT_CONTENTS: the course cards),
 * dNumberOfPeopleChange_c (NUMBER_OF_PEOPLE_CHANGE: the players' join / leave screen) and
 * dOtehonClear_c (OTEHON_CLEAR: probably the world map's questions after a Super Guide play -
 * "otehon", the model play - whether to mark the course cleared): the game's own
 * code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_menu-multi.md). Functions that
 * were in gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * Each class is a dBase_c with an m2d::EmbedLayout_c (dOtehonClear_c has none) and a state
 * machine (its states from the StateID names the static inits register; the class names are those
 * names). Not here: the StateID template copies (gm_state_ids.c). No upstream source:
 * named by the profiles, the vtables, the StateID names and by use (a name whose comment starts
 * "probably" is a reading of its calls and fields, not of every branch).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define MCS_SIZE            1316        /* dMultiCourseSelect_c */
#define MCC_SIZE            692         /* dMultiCourseSelectContents_c */
#define NP_SIZE             1808        /* dNumberOfPeopleChange_c */
#define OC_SIZE             188         /* dOtehonClear_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define MCC_LAYOUT          112         /* m2d::EmbedLayout_c (dMultiCourseSelectContents_c's) */
#define MCS_LAYOUT          112         /* m2d::EmbedLayout_c (dMultiCourseSelect_c's) */
#define OC_STATE            112         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define OC_STATE_MGR        136         /* its dStateMgr_c */
#define MCC_STATE           520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define MCC_STATE_MGR       544         /* its dStateMgr_c */
#define MCS_STATE           812         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define MCS_STATE_MGR       836         /* its dStateMgr_c */
#define NP_LAYOUT           1028        /* m2d::EmbedLayout_c (dNumberOfPeopleChange_c's) */
#define NP_STATE            1436        /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define NP_STATE_MGR        1460        /* its dStateMgr_c */
/* the constants (r2), addresses and fields the bodies use */
#define MCS_SID_WORLDSELECTBEFOREBUTTONRETURN 0x80994070u /* dMultiCourseSelect_c StateID_WorldSelectBeforeButtonReturn (sFStateID_c, its static init) */
#define MCS_SID_CROSSMARKTORETURNARROW 0x80994130u /* dMultiCourseSelect_c StateID_CrossMarkToReturnArrow (sFStateID_c, its static init) */
#define MCS_SID_WORLDSELECTARROWANIMEENDWAIT 0x80994170u /* dMultiCourseSelect_c StateID_WorldSelectArrowAnimeEndWait (sFStateID_c, its static init) */
#define MCS_SID_NEXTPAGEBEFOREBUTTONRETURN 0x809941B0u /* dMultiCourseSelect_c StateID_NextPageBeforeButtonReturn (sFStateID_c, its static init) */
#define MCS_SID_HITANIMEENDWAIT 0x80994230u /* dMultiCourseSelect_c StateID_HitAnimeEndWait (sFStateID_c, its static init) */
#define MCS_SID_EXITANIMEENDWAIT 0x80994270u /* dMultiCourseSelect_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define MCS_SID_PAUSEWAIT   0x809942F0u /* dMultiCourseSelect_c StateID_PauseWait (sFStateID_c, its static init) */
#define MCC_SID_ONANIMEENDWAIT 0x809943B0u /* dMultiCourseSelectContents_c StateID_OnAnimeEndWait (sFStateID_c, its static init) */
#define MCC_SID_HITANIMEENDWAIT 0x809943F0u /* dMultiCourseSelectContents_c StateID_HitAnimeEndWait (sFStateID_c, its static init) */
#define MCC_SID_PAUSEANIMEENDWAIT 0x80994430u /* dMultiCourseSelectContents_c StateID_PauseAnimeEndWait (sFStateID_c, its static init) */
#define MCC_SID_OFFANIMEENDWAIT 0x80994470u /* dMultiCourseSelectContents_c StateID_OffAnimeEndWait (sFStateID_c, its static init) */
#define MCC_SID_CLEARANIMEENDWAIT 0x809944B0u /* dMultiCourseSelectContents_c StateID_ClearAnimeEndWait (sFStateID_c, its static init) */
#define NP_SID_NOWENTRANTRECRUIT 0x809945B0u /* dNumberOfPeopleChange_c StateID_NowEntrantRecruit (sFStateID_c, its static init) */
#define NP_SID_INFOWINDOWEXITWAIT 0x80994630u /* dNumberOfPeopleChange_c StateID_InfoWindowExitWait (sFStateID_c, its static init) */
#define NP_SID_BUTTONDECISION 0x80994730u /* dNumberOfPeopleChange_c StateID_ButtonDecision (sFStateID_c, its static init) */
#define ACTIVE_WIIMOTE_ID   0x8042A464u /* ActiveWiimoteID */
#define DINFO_C_MGAMEFLAG   0x80429F80u /* dInfo_c::mGameFlag */
#define D_8042A2C8          0x8042A2C8u /* (by use) */
#define FN_OC_DESTROYFORCELIST 0x807A3E80u /* oc_destroyForceList (a function pointer) */
#define FORCE_LIST_DTOR     0x80776060u /* dWmLib::ForceInCourseList_t::~ForceInCourseList_t, the COLLECTION_COIN unit's copy (gm_coin_course.c) */
#define F_0                 0x80935168u /* 0f */
#define F_0_5218            0x80935218u /* 0f */
#define F_0_532C            0x8093532Cu /* 0f */
#define F_107               0x809352C4u /* 107f */
#define F_200               0x80935380u /* 200f */
#define F_50                0x8093533Cu /* 50f */
#define F_50_52C8           0x809352C8u /* 50f */
#define F_M1                0x80935330u /* -1f */
#define GAMEKEY_P           0x80429F50u /* dGameKey_c::m_instance */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define MCC_BSS_4320        0x80994320u /* (dMultiCourseSelectContents_c's bss, by use) */
#define MCC_DATA_AAB0       0x8094AAB0u /* (dMultiCourseSelectContents_c's data, by use) */
#define MCC_DATA_ACC8       0x8094ACC8u /* (dMultiCourseSelectContents_c's data, by use) */
#define MCC_DATA_B0B8       0x8094B0B8u /* (dMultiCourseSelectContents_c's data, by use) */
#define MCC_PROFILE         0x8094A388u /* the profile MULTI_COURSE_SELECT_CONTENTS (its build first) and the unit's data after it */
#define MCC_RO_5210         0x80935210u /* (dMultiCourseSelectContents_c's rodata, by use) */
#define MCC_RO_5220         0x80935220u /* (dMultiCourseSelectContents_c's rodata, by use) */
#define MCC_RO_5238         0x80935238u /* (dMultiCourseSelectContents_c's rodata, by use) */
#define MCC_RO_5280         0x80935280u /* (dMultiCourseSelectContents_c's rodata, by use) */
#define MCC_SID_ACTIONWAIT  0x80994370u /* dMultiCourseSelectContents_c StateID_ActionWait (sFStateID_c, its static init) */
#define MCC_SID_DISPWAIT    0x80994330u /* dMultiCourseSelectContents_c StateID_DispWait (sFStateID_c, its static init) */
#define MCC_STATE_FCT_VT    0x8094AD90u /* sFStateFct_c<dMultiCourseSelectContents_c>'s vtable */
#define MCC_STATE_MGR_VT    0x8094AD60u /* dStateMgr_c<dMultiCourseSelectContents_c>'s vtable */
#define MCC_STATE_VT        0x8094ADA8u /* sFState_c<dMultiCourseSelectContents_c>'s vtable */
#define MCC_VTABLE          0x8094ACE0u /* dMultiCourseSelectContents_c's vtable */
#define MCC_VTABLE2         0x8094AD30u /* dMultiCourseSelectContents_c's second vtable (its dStateMgr_c forwarders) */
#define MCS_BSS_3E80        0x80993E80u /* (dMultiCourseSelect_c's bss, by use) */
#define MCS_DATA_9468       0x80949468u /* (dMultiCourseSelect_c's data, by use) */
#define MCS_DATA_A350       0x8094A350u /* (dMultiCourseSelect_c's data, by use) */
#define MCS_PROFILE         0x80949460u /* the profile MULTI_COURSE_SELECT (its build first) and the unit's data after it */
#define MCS_RO_5090         0x80935090u /* (dMultiCourseSelect_c's rodata, by use) */
#define MCS_RO_50A8         0x809350A8u /* (dMultiCourseSelect_c's rodata, by use) */
#define MCS_RO_50B8         0x809350B8u /* (dMultiCourseSelect_c's rodata, by use) */
#define MCS_RO_5138         0x80935138u /* (dMultiCourseSelect_c's rodata, by use) */
#define MCS_RO_5170         0x80935170u /* (dMultiCourseSelect_c's rodata, by use) */
#define MCS_RO_5180         0x80935180u /* (dMultiCourseSelect_c's rodata, by use) */
#define MCS_RO_518C         0x8093518Cu /* (dMultiCourseSelect_c's rodata, by use) */
#define MCS_RO_51E8         0x809351E8u /* (dMultiCourseSelect_c's rodata, by use) */
#define MCS_RO_51FC         0x809351FCu /* (dMultiCourseSelect_c's rodata, by use) */
#define MCS_SID_ARROWONSTAGEEXITANIMEENDWAIT 0x80993F70u /* dMultiCourseSelect_c StateID_ArrowOnStageExitAnimeEndWait (sFStateID_c, its static init) */
#define MCS_SID_CHANGEANIMEENDWAIT 0x80993FB0u /* dMultiCourseSelect_c StateID_ChangeAnimeEndWait (sFStateID_c, its static init) */
#define MCS_SID_CLEARWAKUANIMEENDWAIT 0x80993F30u /* dMultiCourseSelect_c StateID_ClearWaKuAnimeEndWait (sFStateID_c, its static init) */
#define MCS_SID_DISPWAIT    0x80993EB0u /* dMultiCourseSelect_c StateID_DispWait (sFStateID_c, its static init) */
#define MCS_SID_KEYWAIT     0x80993FF0u /* dMultiCourseSelect_c StateID_keyWait (sFStateID_c, its static init) */
#define MCS_SID_NEXTPAGESCROLL 0x809941F0u /* dMultiCourseSelect_c StateID_NextPageScroll (sFStateID_c, its static init) */
#define MCS_SID_NEXTSCENEWAIT 0x809942B0u /* dMultiCourseSelect_c StateID_NextSceneWait (sFStateID_c, its static init) */
#define MCS_SID_OPENANIMEENDWAIT 0x80993EF0u /* dMultiCourseSelect_c StateID_OpenAnimeEndWait (sFStateID_c, its static init) */
#define MCS_SID_SUCCESSIONKEYWAIT 0x80994030u /* dMultiCourseSelect_c StateID_SuccessionKeyWait (sFStateID_c, its static init) */
#define MCS_SID_SUCCESSIONWORLDSELECT 0x809940F0u /* dMultiCourseSelect_c StateID_SuccessionWorldSelect (sFStateID_c, its static init) */
#define MCS_SID_WORLDSELECT 0x809940B0u /* dMultiCourseSelect_c StateID_WorldSelect (sFStateID_c, its static init) */
#define MCS_STATE_FCT_VT    0x80949C90u /* sFStateFct_c<dMultiCourseSelect_c>'s vtable */
#define MCS_STATE_MGR_VT    0x80949C60u /* dStateMgr_c<dMultiCourseSelect_c>'s vtable */
#define MCS_STATE_VT        0x80949CA8u /* sFState_c<dMultiCourseSelect_c>'s vtable */
#define MCS_VTABLE          0x80949BE0u /* dMultiCourseSelect_c's vtable */
#define MCS_VTABLE2         0x80949C30u /* dMultiCourseSelect_c's second vtable (its dStateMgr_c forwarders) */
#define NOW_SCENE           0x80428732u /* u16 dScene_c::m_nowScene */
#define NP_BSS_44E0         0x809944E0u /* (dNumberOfPeopleChange_c's bss, by use) */
#define NP_DATA_BBA4        0x8094BBA4u /* (dNumberOfPeopleChange_c's data, by use) */
#define NP_PROFILE          0x8094B0F0u /* the profile NUMBER_OF_PEOPLE_CHANGE (its build first) and the unit's data after it */
#define NP_RO_52B0          0x809352B0u /* (dNumberOfPeopleChange_c's rodata, by use) */
#define NP_RO_52D0          0x809352D0u /* (dNumberOfPeopleChange_c's rodata, by use) */
#define NP_RO_5318          0x80935318u /* (dNumberOfPeopleChange_c's rodata, by use) */
#define NP_RO_5340          0x80935340u /* (dNumberOfPeopleChange_c's rodata, by use) */
#define NP_SID_BUTTONCHANGEANIMEENDWAIT 0x809946B0u /* dNumberOfPeopleChange_c StateID_ButtonChangeAnimeEndWait (sFStateID_c, its static init) */
#define NP_SID_BUTTONONSTAGEANIMEENDWAIT 0x80994670u /* dNumberOfPeopleChange_c StateID_ButtonOnStageAnimeEndWait (sFStateID_c, its static init) */
#define NP_SID_BUTTONSELECT 0x809946F0u /* dNumberOfPeopleChange_c StateID_ButtonSelect (sFStateID_c, its static init) */
#define NP_SID_EXITANIMEENDCHECK 0x80994770u /* dNumberOfPeopleChange_c StateID_ExitAnimeEndCheck (sFStateID_c, its static init) */
#define NP_SID_INFOONSTAGEANIMEENDWAIT 0x80994570u /* dNumberOfPeopleChange_c StateID_InfoOnStageAnimeEndWait (sFStateID_c, its static init) */
#define NP_SID_INITIALSETUP 0x809944F0u /* dNumberOfPeopleChange_c StateID_InitialSetup (sFStateID_c, its static init) */
#define NP_SID_ONSTAGEANIMEENDWAIT 0x80994530u /* dNumberOfPeopleChange_c StateID_OnStageAnimeEndWait (sFStateID_c, its static init) */
#define NP_STATE_FCT_VT     0x8094B710u /* sFStateFct_c<dNumberOfPeopleChange_c>'s vtable */
#define NP_STATE_MGR_VT     0x8094B6E0u /* dStateMgr_c<dNumberOfPeopleChange_c>'s vtable */
#define NP_STATE_VT         0x8094B728u /* sFState_c<dNumberOfPeopleChange_c>'s vtable */
#define NP_VTABLE           0x8094B660u /* dNumberOfPeopleChange_c's vtable */
#define NP_VTABLE2          0x8094B6B0u /* dNumberOfPeopleChange_c's second vtable (its dStateMgr_c forwarders) */
#define OBJ_INIT_12         0x8042CF6Cu /* (the static init's constant, as gm_py_demo.c names it) */
#define OBJ_INIT_G          0x8042CF84u /* (the static init's constant, as gm_py_demo.c names it) */
#define OC_BSS_47A8         0x809947A8u /* (dOtehonClear_c's bss, by use) */
#define OC_BSS_47B8         0x809947B8u /* (dOtehonClear_c's bss, by use) */
#define OC_DATA_BBD8        0x8094BBD8u /* (dOtehonClear_c's data, by use) */
#define OC_DATA_BBE8        0x8094BBE8u /* (dOtehonClear_c's data, by use) */
#define OC_DATA_C028        0x8094C028u /* (dOtehonClear_c's data, by use) */
#define OC_RO_5398          0x80935398u /* (dOtehonClear_c's rodata, by use) */
#define OC_SID_CLEARCONFIRMATIONHITANIMEENDWA 0x80994948u /* dOtehonClear_c StateID_ClearConfirmationHitAnimeEndWait (sFStateID_c, its static init) */
#define OC_SID_CLEARCONFIRMATIONSELECTWAIT 0x80994908u /* dOtehonClear_c StateID_ClearConfirmationSelectWait (sFStateID_c, its static init) */
#define OC_SID_CLEARCONFIRMATIONWINDOWONSTAGE 0x809948C8u /* dOtehonClear_c StateID_ClearConfirmationWindowOnStageWait (sFStateID_c, its static init) */
#define OC_SID_OTEHONCHECK  0x809947C8u /* dOtehonClear_c StateID_OtehonCheck (sFStateID_c, its static init) */
#define OC_SID_SCENECHANGEWAIT 0x80994988u /* dOtehonClear_c StateID_SceneChangeWait (sFStateID_c, its static init) */
#define OC_SID_YESNOWINDOWHITANIMEENDWAIT 0x80994888u /* dOtehonClear_c StateID_YesNoWindowHitAnimeEndWait (sFStateID_c, its static init) */
#define OC_SID_YESNOWINDOWONSTAGEWAIT 0x80994808u /* dOtehonClear_c StateID_YesNoWindowOnStageWait (sFStateID_c, its static init) */
#define OC_SID_YESNOWINDOWSELECTWAIT 0x80994848u /* dOtehonClear_c StateID_YesNoWindowSelectWait (sFStateID_c, its static init) */
#define OC_STATE_FCT_VT     0x8094BCC8u /* sFStateFct_c<dOtehonClear_c>'s vtable */
#define OC_STATE_MGR_VT     0x8094BC98u /* dStateMgr_c<dOtehonClear_c>'s vtable */
#define OC_STATE_VT         0x8094BCE0u /* sFState_c<dOtehonClear_c>'s vtable */
#define OC_VTABLE           0x8094BC18u /* dOtehonClear_c's vtable */
#define OC_VTABLE2          0x8094BC68u /* dOtehonClear_c's second vtable (its dStateMgr_c forwarders) */
#define PY_PLAYER_TYPE      0x80354E60u /* daPyMng_c::mPlayerType[4] */
#define REMOCON_MNG_P       0x8042A028u /* dRemoconMng_c::m_instance */
#define SAVE_MNG_P          0x8042A040u /* dSaveMng_c::m_instance */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */

/* 0x80798960: the profile's build (MULTI_COURSE_SELECT): new dMultiCourseSelect_c */
static void mcs_build(GM_CTX) {
    I2_FN(0x80798960u);
    R(3) = 1316;
    BL(0x80798974u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80798980u, hle_fn_2_2B1E0);
    }
}

/* 0x80798990: dMultiCourseSelect_c::dMultiCourseSelect_c (by use: the build's constructor, the vtable 0x80949BE0) */
static void mcs_ctor(GM_CTX) {
    I2_FN(0x80798990u);
    NV_R(30, R(3));
    BL(0x807989ACu, hle___ct__7dBase_cFv);
    R(3) = R(30) + MCS_LAYOUT;
    R(4) = MCS_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x807989C0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30) + 520;
    BL(0x807989C8u, hle_fn_80006AA0);
    R(3) = MCS_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = MCS_STATE_FCT_VT;
    R(7) = MCS_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + MCS_STATE, R(3));
    R(5) = R(30) + 820;
    R(4) = R(30) + 816;
    R(3) = R(30) + MCS_STATE_MGR;
    gm_set_u32(R(30) + 816, R(9));
    R(6) = MCS_SID_DISPWAIT;
    gm_set_u32(R(30) + 820, R(8));
    gm_set_u32(R(30) + 824, R(7));
    gm_set_u32(R(30) + 828, R(30));
    gm_set_u32(R(30) + 832, R(31));
    BL(0x80798A1Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 1292, (uint8_t)R(31));
    R(3) = MCS_VTABLE2;
    gm_set_u32(R(30) + MCS_STATE, R(3));
    R(3) = R(30);
    gm_set_u8(R(30) + 1298, (uint8_t)R(31));
    gm_set_u32(R(30) + 732, R(31));
    gm_set_u32(R(30) + 736, R(31));
    gm_set_u32(R(30) + 740, R(31));
    gm_set_u32(R(30) + 744, R(31));
    gm_set_u32(R(30) + 748, R(31));
    gm_set_u32(R(30) + 752, R(31));
    gm_set_u32(R(30) + 756, R(31));
    gm_set_u32(R(30) + 760, R(31));
    gm_set_u32(R(30) + 764, R(31));
    gm_set_u32(R(30) + 768, R(31));
    gm_set_u32(R(30) + 772, R(31));
    gm_set_u32(R(30) + 776, R(31));
    gm_set_u32(R(30) + 780, R(31));
    gm_set_u32(R(30) + 784, R(31));
    gm_set_u32(R(30) + 788, R(31));
    gm_set_u32(R(30) + 792, R(31));
    gm_set_u32(R(30) + 796, R(31));
    gm_set_u32(R(30) + 800, R(31));
    gm_set_u32(R(30) + 804, R(31));
    gm_set_u32(R(30) + 808, R(31));
}

/* 0x80798AA0: sFState_c<dMultiCourseSelect_c>'s destructor (this, flags; vtable 0x80949CA8) (by use) */
static void mcs_state_dtor(GM_CTX) {
    I2_FN(0x80798AA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80798AC8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80798AE0: sFStateFct_c<dMultiCourseSelect_c>'s destructor (this, flags; vtable 0x80949C90) (by use) */
static void mcs_stateFct_dtor(GM_CTX) {
    I2_FN(0x80798AE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80798B08u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80798B20: dStateMgr_c<dMultiCourseSelect_c>'s destructor (this, flags; vtable 0x80949C60) (by use) */
static void mcs_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80798B20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80798B54u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80798B64u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80798B80: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void mcs_sw_dtor(GM_CTX) {
    I2_FN(0x80798B80u);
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
            BL(0x80798BB8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80798BC8u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x80798BF0: dMultiCourseSelect_c::dtor (vtable 0x80949BE0 + 0x48) */
static void mcs_dtor(GM_CTX) {
    I2_FN(0x80798BF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x32Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80798C30u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + 520;
    R(4) = -1;
    BL(0x80798C3Cu, hle_fn_80006AF0);
    R(3) = R(30) + MCS_LAYOUT;
    R(4) = -1;
    BL(0x80798C48u, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80798C54u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80798C64u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80798C80: dMultiCourseSelect_c::create (vtable 0x80949BE0 + 0x8) */
static void mcs_create(GM_CTX) {
    I2_FN(0x80798C80u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(0) = 2;
    NV_R(31, R(3));
    R(4) = R(31);
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(4) + 732);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 736);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 740);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 744);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 748);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 752);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 756);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 760);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 764);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 768);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(4) = R(4) + 40;
        R(5) = R(5) + 9;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(0) = gm_u8(R(3) + 1298);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(3) + 520;
        R(4) = MCS_DATA_9468;
        BL(0x80798D98u, hle_fn_80006BE0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = gm_u32(R(31) + 732);
        R(4) = R(31) + 520;
        R(0) = 1;
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 736);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 740);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 744);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 748);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 752);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 756);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 760);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 764);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 768);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 772);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 776);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 780);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 784);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 788);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 792);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 796);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 800);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 804);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(31) + 808);
        gm_set_u32(R(3) + 244, R(4));
        gm_set_u8(R(31) + 1298, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 1292);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(3) = R(31);
    BL(0x80798E70u, hle_fn_2_2B960);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(31) + 936);
        R(0) = 0;
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        R(3) = R(3) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 940);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 888);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        R(3) = R(3) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 892);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 1068);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        R(3) = R(3) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 1072);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 1076);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        R(3) = R(3) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 1080);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
    } else {
        R(4) = gm_u32(R(31) + 936);
        R(0) = 1;
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 940);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        R(3) = R(3) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 888);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 892);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        R(3) = R(3) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 1068);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 1072);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        R(3) = R(3) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 1076);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 1080);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        R(3) = R(3) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
    }
    R(8) = gm_u32(R(31) + 896);
    R(9) = 0;
    R(6) = 11;
    R(5) = 1;
    R(7) = gm_u8(R(8) + 187);
    R(3) = R(31);
    R(4) = 1;
    R(7) = R(7) & 0xFEu;
    R(7) = R(7) | R(0);
    gm_set_u8(R(8) + 187, (uint8_t)R(7));
    R(8) = gm_u32(R(31) + 900);
    R(7) = gm_u8(R(8) + 187);
    R(7) = R(7) & 0xFEu;
    R(7) = R(7) | R(0);
    gm_set_u8(R(8) + 187, (uint8_t)R(7));
    R(8) = gm_u32(R(31) + 904);
    R(7) = gm_u8(R(8) + 187);
    R(7) = R(7) & 0xFEu;
    R(7) = R(7) | R(0);
    gm_set_u8(R(8) + 187, (uint8_t)R(7));
    R(8) = gm_u32(R(31) + 908);
    R(7) = gm_u8(R(8) + 187);
    R(7) = R(7) & 0xFEu;
    R(7) = R(7) | R(0);
    gm_set_u8(R(8) + 187, (uint8_t)R(7));
    R(7) = gm_u32(R(31) + 872);
    R(0) = gm_u8(R(7) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(7) + 187, (uint8_t)R(0));
    gm_set_u8(R(31) + 124, (uint8_t)R(6));
    R(8) = gm_u32(R(31) + 896);
    gm_set_u8(R(31) + 1292, (uint8_t)R(5));
    R(7) = gm_u32(R(31) + 900);
    gm_set_u8(R(31) + 1293, (uint8_t)R(9));
    R(5) = gm_u32(R(31) + 904);
    gm_set_u8(R(31) + 1296, (uint8_t)R(9));
    R(6) = gm_u32(R(31) + 908);
    R(0) = gm_u32(R(8) + 44);
    gm_set_u32(sp + 44, R(0));
    R(12) = gm_u32(R(8) + 48);
    R(11) = gm_u32(R(8) + 52);
    LFS(0, sp + 44);
    STFS(R(31) + 1248, 0);
    R(0) = gm_u32(R(7) + 44);
    gm_set_u32(sp + 8, R(0));
    R(10) = gm_u32(R(7) + 48);
    R(9) = gm_u32(R(7) + 52);
    LFS(0, sp + 8);
    STFS(R(31) + 1252, 0);
    R(0) = gm_u32(R(5) + 44);
    gm_set_u32(sp + 20, R(0));
    R(8) = gm_u32(R(5) + 48);
    R(7) = gm_u32(R(5) + 52);
    LFS(0, sp + 20);
    STFS(R(31) + 1256, 0);
    R(0) = gm_u32(R(6) + 44);
    gm_set_u32(sp + 32, R(0));
    R(5) = gm_u32(R(6) + 48);
    R(0) = gm_u32(R(6) + 52);
    LFS(0, sp + 32);
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 24, R(8));
    gm_set_u32(sp + 28, R(7));
    gm_set_u32(sp + 36, R(5));
    gm_set_u32(sp + 40, R(0));
    STFS(R(31) + 1260, 0);
    BL(0x807990D8u, hle_fn_2_2C3C0);
    R(3) = 1;
}

/* 0x807990F0: (this, i): word i of the rodata table 0x809350A8 (by use) */
static void mcs_tableAt(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = MCS_RO_50A8;
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x80799110: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void mcs_initLayout(GM_CTX) {
    I2_FN(0x80799110u);
    R(5) = 0;
    NV_R(31, MCS_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 1848;
    R(3) = R(3) + MCS_LAYOUT;
    BL(0x80799140u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(30) + 120);
    R(3) = R(30) + MCS_LAYOUT;
    R(4) = R(31) + 1888;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8079916Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + MCS_LAYOUT;
    R(4) = R(31) + 548;
    R(5) = 13;
    BL(0x8079917Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
    R(3) = R(30) + MCS_LAYOUT;
    R(4) = R(31) + 692;
    R(6) = 31;
    R(5) = MCS_RO_50B8;
    BL(0x80799194u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
    R(3) = R(30) + MCS_LAYOUT;
    BL(0x8079919Cu, hle_CBGetBytesAvailableForRead);
    gm_set_u32(R(30) + 872, R(3));
    R(3) = R(30) + MCS_LAYOUT;
    R(4) = R(31) + 884;
    R(5) = R(30) + 876;
    R(6) = 5;
    BL(0x807991B4u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
    R(3) = R(30) + MCS_LAYOUT;
    R(4) = R(31) + 1472;
    R(5) = R(30) + 896;
    R(6) = 35;
    BL(0x807991C8u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
    R(3) = R(30) + MCS_LAYOUT;
    R(4) = R(31) + 1728;
    R(5) = R(30) + 1036;
    R(6) = 7;
    BL(0x807991DCu, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
    BL(0x807991E0u, hle_getMesRes__10dMessage_cFv);
    R(5) = 0x80430000u;
    R(4) = R(3);
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 1060);
        R(5) = 50;
        R(6) = 60;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8079920Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    } else {
        R(3) = gm_u32(R(30) + 1060);
        R(5) = 50;
        R(6) = 61;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80799228u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    }
    R(3) = R(30) + MCS_LAYOUT;
    R(4) = R(31) + 1824;
    R(5) = R(30) + 1064;
    R(6) = 5;
    BL(0x8079923Cu, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
    R(3) = 1;
}

/* 0x80799260: dMultiCourseSelect_c::preExecute (vtable 0x80949BE0 + 0x24) */
static void mcs_preExecute(GM_CTX) {
    I2_FN(0x80799260u);
    BL(0x80799270u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80799284u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x807992A0: dMultiCourseSelect_c::execute (vtable 0x80949BE0 + 0x20) */
static void mcs_execute(GM_CTX) {
    I2_FN(0x807992A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + MCS_STATE);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + MCS_STATE;
    { ctx->lr = 0x807992C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + MCS_LAYOUT;
    BL(0x807992D0u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + 120);
    R(3) = R(31) + MCS_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807992E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x807992ECu, hle_fn_2_2C180);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80799310: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80949BE0 + 0x60) */
static void mcs_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80799320: dMultiCourseSelect_c::draw (vtable 0x80949BE0 + 0x2C) */
static void mcs_draw(GM_CTX) {
    I2_FN(0x80799320u);
    R(0) = gm_u8(R(3) + 1292);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 112;
        BL(0x80799340u, hle_fn_80006EA0);
    }
    R(3) = 1;
}

/* 0x80799360: dMultiCourseSelect_c::doDelete (vtable 0x80949BE0 + 0x14) */
static void mcs_doDelete(GM_CTX) {
    I2_FN(0x80799360u);
    NV_R(31, R(3));
    R(3) = R(3) + 520;
    BL(0x8079937Cu, hle_fn_80006BF0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(31) + MCS_LAYOUT;
        BL(0x80799394u, hle_free__Q23m2d13EmbedLayout_cFv);
    }
}

/* 0x807993B0: probably the world choice (+ 1280) moved (r4 below 0: back, else on) to the next world that can be chosen (+ 1301 ..), 10 past the ends while + 1284 allows; returns whether it moved (by use) */
static void mcs_stepWorld(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(5) = gm_u32(R(3) + 1280);
    if (CR_BIT(ctx, 0)) {
        if (CMPS(R(5), 0) == 0) {
            R(0) = gm_u32(R(3) + 1284);
            if (CMPS(R(0), 2) >= 0) {
                R(4) = 10;
                R(0) = 2;
                gm_set_u32(R(3) + 1280, R(4));
                gm_set_u32(R(3) + 1084, R(0));
                R(3) = 1;
                return;
            }
            R(3) = 0;
            return;
        }
        ctx->ctr = R(5);
        if (!CR_BIT(ctx, 2)) {
            for (;;) {
                R(5) = R(5) - 1;
                R(4) = R(3) + R(5);
                R(0) = gm_u8(R(4) + 1301);
                if (CMPS(R(0), 0) == 0) {
                    ctx->ctr--;
                    if ((ctx->ctr != 0)) { GM_LOOP(); continue; }
                }
                break;
            }
        }
        if (CMPS(R(5), 0) < 0) {
            R(0) = gm_u32(R(3) + 1284);
            if (CMPS(R(0), 2) >= 0) {
                R(5) = 10;
            } else {
                R(3) = 0;
                return;
            }
        }
        R(0) = 2;
        gm_set_u32(R(3) + 1084, R(0));
        gm_set_u32(R(3) + 1280, R(5));
        R(3) = 1;
        return;
    }
    if (CMPS(R(5), 10) == 0) {
        R(0) = gm_u32(R(3) + 1284);
        if (CMPS(R(0), 2) >= 0) {
            R(4) = 0;
            R(0) = 1;
            gm_set_u32(R(3) + 1280, R(4));
            gm_set_u32(R(3) + 1084, R(0));
            R(3) = 1;
            return;
        }
        R(3) = 0;
        return;
    }
    { uint32_t a_ = R(5); R(0) = 0xBu - a_; ctx->xer_ca = 0xBu >= a_; }
    ctx->ctr = R(0);
    if (CMPS(R(5), 11) < 0) {
        for (;;) {
            R(5) = R(5) + 1;
            R(4) = R(3) + R(5);
            R(0) = gm_u8(R(4) + 1301);
            if (CMPS(R(0), 0) == 0) {
                ctx->ctr--;
                if ((ctx->ctr != 0)) { GM_LOOP(); continue; }
            }
            break;
        }
    }
    if (CMPS(R(5), 11) >= 0) {
        R(0) = gm_u32(R(3) + 1284);
        if (CMPS(R(0), 2) >= 0) {
            R(5) = 0;
        } else {
            R(3) = 0;
            return;
        }
    }
    R(0) = 1;
    gm_set_u32(R(3) + 1084, R(0));
    gm_set_u32(R(3) + 1280, R(5));
    R(3) = 1;
}

/* 0x807994E0: probably the world choice's panes and arrows updated (+ 584 / + 588, + 732 .. the cards; mcs_stepWorld) (by use) */
static void mcs_dispWorld(GM_CTX) {
    I2_FN(0x807994E0u);
    cr_cmp_u(ctx, 0, R(5), 0x2u);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 5) < 0) {
            R(3) = R(4);
            return;
        }
        R(4) = R(4) - 5;
        R(3) = R(4);
        return;
    }
    if (CMPU(R(5), 0x1u) == 0) {
        if (CMPS(R(4), 5) >= 0) {
            R(3) = R(4);
            return;
        }
        R(6) = R(4) + 5;
        R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 732);
        R(5) = gm_u32(R(3) + 584);
        R(3) = gm_u32(R(3) + 588);
        R(5) = gm_u8(R(5) + 187);
        R(0) = gm_u8(R(3) + 187);
        R(3) = R(5) & 0x1u;
        R(0) = R(0) & 0x1u;
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(4);
            return;
        }
        R(4) = R(6);
        R(3) = R(4);
        return;
    }
    if (CMPU(R(5), 0x8u) == 0) {
        if (CMPU(R(4), 0x4u) <= 0) {
            { uint32_t a_ = R(4); R(4) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(4) < a_; }
            CR0(ctx, R(4));
            if (!CR_BIT(ctx, 0)) {
                R(3) = R(4);
                return;
            }
            R(4) = -1;
            BL(0x80799574u, hle_fn_2_2BC00);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0;
                return;
            }
            R(0) = gm_u32(R(31) + 1268);
            R(4) = 4;
            gm_set_u32(R(31) + 1272, R(0));
            R(3) = R(4);
            return;
        }
        R(4) = R(4) - 1;
        if (CMPS(R(4), 5) >= 0) {
            R(3) = R(4);
            return;
        }
        R(4) = -1;
        BL(0x807995A8u, hle_fn_2_2BC00);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 5;
            return;
        }
        R(0) = gm_u32(R(31) + 1268);
        R(4) = 9;
        gm_set_u32(R(31) + 1272, R(0));
        R(3) = R(4);
        return;
    }
    if (CMPU(R(5), 0x4u) == 0) {
        if (CMPU(R(4), 0x4u) <= 0) {
            R(4) = R(4) + 1;
            if (CMPS(R(4), 5) >= 0) {
                R(4) = 1;
                BL(0x807995ECu, hle_fn_2_2BC00);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 4;
                    return;
                }
                R(0) = gm_u32(R(31) + 1268);
                R(4) = 0;
                gm_set_u32(R(31) + 1272, R(0));
            }
        } else {
            R(4) = R(4) + 1;
            if (CMPS(R(4), 10) < 0) {
                R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + R(0);
                R(3) = gm_u32(R(3) + 732);
                R(5) = gm_u32(R(3) + 584);
                R(3) = gm_u32(R(3) + 588);
                R(5) = gm_u8(R(5) + 187);
                R(0) = gm_u8(R(3) + 187);
                R(3) = R(5) & 0x1u;
                R(0) = R(0) & 0x1u;
                R(0) = R(3) | R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(4) = 10;
                }
            }
            if (CMPS(R(4), 10) >= 0) {
                R(3) = R(31);
                R(4) = 1;
                BL(0x8079965Cu, hle_fn_2_2BC00);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u32(R(31) + 768);
                    R(4) = gm_u32(R(3) + 584);
                    R(3) = gm_u32(R(3) + 588);
                    R(4) = gm_u8(R(4) + 187);
                    R(0) = gm_u8(R(3) + 187);
                    R(3) = R(4) & 0x1u;
                    R(0) = R(0) & 0x1u;
                    R(0) = R(3) | R(0);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 9;
                        return;
                    }
                    R(3) = gm_u32(R(31) + 764);
                    R(4) = gm_u32(R(3) + 584);
                    R(3) = gm_u32(R(3) + 588);
                    R(4) = gm_u8(R(4) + 187);
                    R(0) = gm_u8(R(3) + 187);
                    R(3) = R(4) & 0x1u;
                    R(0) = R(0) & 0x1u;
                    R(0) = R(3) | R(0);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 8;
                        return;
                    }
                    R(3) = gm_u32(R(31) + 760);
                    R(4) = gm_u32(R(3) + 584);
                    R(3) = gm_u32(R(3) + 588);
                    R(4) = gm_u8(R(4) + 187);
                    R(0) = gm_u8(R(3) + 187);
                    R(3) = R(4) & 0x1u;
                    R(0) = R(0) & 0x1u;
                    R(0) = R(3) | R(0);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 7;
                        return;
                    }
                    R(3) = gm_u32(R(31) + 756);
                    R(4) = gm_u32(R(3) + 584);
                    R(3) = gm_u32(R(3) + 588);
                    R(4) = gm_u8(R(4) + 187);
                    R(0) = gm_u8(R(3) + 187);
                    R(3) = R(4) & 0x1u;
                    R(0) = R(0) & 0x1u;
                    R(0) = R(3) | R(0);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 6;
                        return;
                    }
                    R(3) = gm_u32(R(31) + 752);
                    R(4) = gm_u32(R(3) + 584);
                    R(3) = gm_u32(R(3) + 588);
                    R(4) = gm_u8(R(4) + 187);
                    R(0) = gm_u8(R(3) + 187);
                    R(3) = R(4) & 0x1u;
                    R(0) = R(0) & 0x1u;
                    R(0) = R(3) | R(0);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 5;
                        return;
                    }
                }
                R(0) = gm_u32(R(31) + 1268);
                R(4) = 5;
                gm_set_u32(R(31) + 1272, R(0));
            }
        }
    }
    R(3) = R(4);
}

/* 0x80799770: the players' panes and names (dMessage_c; daPyMng_c::getPlayerIndex, dGameCom::PlayerEnterCheck) (by use) */
static void mcs_dispPlayers(GM_CTX) {
    I2_FN(0x80799770u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(31, R(3));
    BL(0x8079978Cu, hle_getMesRes__10dMessage_cFv);
    NV_R(30, 0);
    NV_R(29, MCS_RO_5090);
    NV_R(28, 0);
    for (;;) {
        NV_R(27, gm_u32(R(29) + 0));
        R(3) = R(27);
        BL(0x807997A8u, hle_getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e);
        BL(0x807997ACu, hle_PlayerEnterCheck__8dGameComFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = rotl32(R(27), 2) & 0xFFFFFFFCu;
            NV_R(30, R(30) + 1);
            R(3) = R(31) + R(0);
            R(3) = gm_u32(R(3) + 896);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        } else {
            R(0) = rotl32(R(27), 2) & 0xFFFFFFFCu;
            R(3) = R(31) + R(0);
            R(3) = gm_u32(R(3) + 896);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 4);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(30), 4) >= 0) {
        NV_R(29, R(31));
        NV_R(27, 0);
        for (;;) {
            R(3) = R(31);
            R(4) = R(27);
            BL(0x8079981Cu, hle_fn_2_2B940);
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            LFS(0, R(29) + 1248);
            R(3) = R(31) + R(0);
            STFS(sp + 8, 0);
            R(5) = gm_u32(R(3) + 896);
            R(3) = R(31);
            R(4) = R(27);
            LFS(1, R(5) + 48);
            LFS(0, R(5) + 52);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            BL(0x8079984Cu, hle_fn_2_2B940);
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            NV_R(27, R(27) + 1);
            R(3) = R(31) + R(0);
            LFS(0, sp + 8);
            R(3) = gm_u32(R(3) + 896);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
            LFS(1, sp + 12);
            NV_R(29, R(29) + 4);
            STFS(R(3) + 44, 0);
            LFS(0, sp + 16);
            STFS(R(3) + 48, 1);
            STFS(R(3) + 52, 0);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(11) = sp + 48;
        return;
    }
    R(0) = R(30) - 1;
    NV_R(27, 0);
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(3) = MCS_RO_5138;
    NV_R(30, MCS_RO_5090);
    NV_R(29, R(3) + R(0));
    for (;;) {
        NV_R(28, gm_u32(R(30) + 0));
        R(3) = R(28);
        BL(0x807998B0u, hle_getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e);
        BL(0x807998B4u, hle_PlayerEnterCheck__8dGameComFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(29) + 0);
            if (CMPS(R(0), 35) != 0) {
                R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
                R(3) = R(31) + R(3);
                R(4) = gm_u32(R(3) + 896);
                R(3) = R(31) + R(0);
                R(3) = gm_u32(R(3) + 896);
                LFS(1, R(4) + 48);
                LFS(0, R(4) + 52);
                LFS(2, R(4) + 44);
                STFS(R(3) + 44, 2);
                STFS(R(3) + 48, 1);
                STFS(sp + 8, 2);
                STFS(sp + 12, 1);
                STFS(sp + 16, 0);
                STFS(R(3) + 52, 0);
            }
            NV_R(29, R(29) + 4);
        }
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80799930: a pane's position from its global matrix (+ 132 .. + 176) (by use) */
static void mcs_panePos(GM_CTX) {
    GM_FN(0x80799930u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    R(0) = 20;
    LFS(2, F_0);
    ctx->ctr = R(0);
    for (;;) {
        R(4) = gm_u32(R(3) + 732);
        R(0) = gm_u8(R(4) + 657);
        if (CMPS(R(0), 0) != 0) {
            NV_R(30, gm_u32(R(3) + 944));
            NV_R(29, gm_u32(R(4) + 580));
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
            LFS(4, sp + 44);
            gm_set_u32(sp + 60, R(7));
            LFS(3, sp + 60);
            STFS(R(29) + 44, 4);
            STFS(R(29) + 48, 3);
            gm_set_u32(sp + 32, R(31));
            gm_set_u32(sp + 52, R(9));
            LFS(1, sp + 32);
            STFS(R(29) + 52, 2);
            LFS(0, sp + 52);
            STFS(R(29) + 68, 1);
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
            STFS(R(29) + 72, 0);
        }
        R(3) = R(3) + 4;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x80799A20: the static colour tables (0x80993E80: each guarded, then its RGBA bytes) set up once (by use) */
static void mcs_colours(GM_CTX) {
    I2_FN(0x80799A20u);
    gptr sp = gm_frame_sp;
    NV_R(31, MCS_BSS_3E80);
    R(0) = gm_u8(R(31) + 0);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(10) = R(31) + 4;
        R(11) = 255;
        R(9) = 75;
        R(8) = 20;
        R(7) = 205;
        R(6) = 210;
        R(0) = 1;
        gm_set_u8(R(31) + 4, (uint8_t)R(11));
        gm_set_u8(R(10) + 1, (uint8_t)R(11));
        gm_set_u8(R(10) + 2, (uint8_t)R(11));
        gm_set_u8(R(10) + 3, (uint8_t)R(11));
        gm_set_u8(R(10) + 4, (uint8_t)R(11));
        gm_set_u8(R(10) + 5, (uint8_t)R(9));
        gm_set_u8(R(10) + 6, (uint8_t)R(9));
        gm_set_u8(R(10) + 7, (uint8_t)R(11));
        gm_set_u8(R(10) + 8, (uint8_t)R(8));
        gm_set_u8(R(10) + 9, (uint8_t)R(7));
        gm_set_u8(R(10) + 10, (uint8_t)R(6));
        gm_set_u8(R(10) + 11, (uint8_t)R(11));
        gm_set_u8(R(31) + 0, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 16);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(8) = R(31) + 20;
        R(9) = 255;
        R(7) = 0;
        R(6) = 40;
        R(0) = 1;
        gm_set_u8(R(31) + 20, (uint8_t)R(9));
        gm_set_u8(R(8) + 1, (uint8_t)R(9));
        gm_set_u8(R(8) + 2, (uint8_t)R(9));
        gm_set_u8(R(8) + 3, (uint8_t)R(9));
        gm_set_u8(R(8) + 4, (uint8_t)R(9));
        gm_set_u8(R(8) + 5, (uint8_t)R(9));
        gm_set_u8(R(8) + 6, (uint8_t)R(7));
        gm_set_u8(R(8) + 7, (uint8_t)R(9));
        gm_set_u8(R(8) + 8, (uint8_t)R(9));
        gm_set_u8(R(8) + 9, (uint8_t)R(9));
        gm_set_u8(R(8) + 10, (uint8_t)R(6));
        gm_set_u8(R(8) + 11, (uint8_t)R(9));
        gm_set_u8(R(31) + 16, (uint8_t)R(0));
    }
    NV_R(29, rotl32(R(5), 2) & 0xFFFFFFFCu);
    R(5) = R(31) + 4;
    R(5) = gm_u32(R(5) + R(29));
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    gm_set_u32(sp + 12, R(5));
    NV_R(30, R(3) + R(0));
    R(5) = sp + 12;
    R(4) = 0;
    R(3) = gm_u32(R(30) + 1036);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80799B24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 20;
    R(5) = sp + 8;
    R(0) = gm_u32(R(3) + R(29));
    R(4) = 2;
    gm_set_u32(sp + 8, R(0));
    R(3) = gm_u32(R(30) + 1036);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80799B4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80799B70: probably the title for the mode (+ 1280) written and coloured (dMessage_c, WriteBMGToTextBox, mcs_colours) (by use) */
static void mcs_writeTitle(GM_CTX) {
    I2_FN(0x80799B70u);
    R(5) = 0x80430000u;
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(31, gm_u32(INFO_P));
    BL(0x80799B9Cu, hle_getMesRes__10dMessage_cFv);
    R(0) = gm_u32(R(29) + 1028);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    gm_set_u32(R(31) + 988, R(0));
    R(0) = R(29) + 160;
    gm_set_u32(R(31) + 992, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(31) + 968, R(0));
        NV_R(30, 0);
    } else {
        R(0) = 2;
        gm_set_u32(R(31) + 968, R(0));
        NV_R(30, 1);
    }
    R(4) = gm_u32(R(29) + 1280);
    if (CMPS(R(4), 10) == 0) {
        R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        R(4) = R(3);
        R(3) = R(29) + R(0);
        R(5) = 50;
        R(3) = gm_u32(R(3) + 1036);
        R(6) = 27;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80799C00u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = R(29);
        R(4) = R(30);
        R(5) = 2;
        BL(0x80799C10u, hle_fn_2_2C270);
        return;
    }
    if (CMPS(R(4), 0) != 0) {
        R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(31) + 948, R(4));
        R(5) = R(29) + R(0);
        R(4) = R(3);
        R(3) = gm_u32(R(5) + 1036);
        R(5) = 50;
        R(6) = 29;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80799C44u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = R(29);
        R(4) = R(30);
        R(5) = 0;
        BL(0x80799C54u, hle_fn_2_2C270);
        return;
    }
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(4) = R(3);
    R(3) = R(29) + R(0);
    R(5) = 50;
    R(3) = gm_u32(R(3) + 1036);
    R(6) = 28;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80799C7Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = R(29);
    R(4) = R(30);
    R(5) = 1;
    BL(0x80799C8Cu, hle_fn_2_2C270);
}

/* 0x80799CB0: + 1301 .. (11) set for each world the save has open (+ 2784 .. of 0x8042A07C's) and counted into + 1284 (by use) */
static void mcs_countWorlds(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = 11;
    R(7) = gm_u32(INFO_P);
    R(6) = 0;
    R(8) = 0;
    R(5) = 1;
    gm_set_u32(R(3) + 1284, R(6));
    ctx->ctr = R(0);
    for (;;) {
        R(4) = R(7) + R(8);
        R(0) = gm_u8(R(4) + 2784);
        if (CMPS(R(0), 0) != 0) {
            R(4) = R(3) + R(8);
            gm_set_u8(R(4) + 1301, (uint8_t)R(5));
            R(4) = gm_u32(R(3) + 1284);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 1284, R(0));
        } else {
            R(4) = R(3) + R(8);
            gm_set_u8(R(4) + 1301, (uint8_t)R(6));
        }
        R(8) = R(8) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x80799D10: (this, i): whether a world from i on (to 11) can be chosen (+ 1301 ..) (by use) */
static void mcs_anyWorldFrom(GM_CTX) {
    { uint32_t a_ = R(4); R(0) = 0xBu - a_; ctx->xer_ca = 0xBu >= a_; }
    ctx->ctr = R(0);
    if (CMPS(R(4), 11) < 0) {
        for (;;) {
            R(5) = R(3) + R(4);
            R(0) = gm_u8(R(5) + 1301);
            if (CMPS(R(0), 0) != 0) {
                R(3) = 1;
                return;
            }
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(3) = 0;
}

/* 0x80799D50: (this, i): the 16-byte entries (+ 1088 ..) from i to 9 moved down one (by use) */
static void mcs_shiftEntries(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 8);
    R(5) = R(3) + 128;
    { uint32_t a_ = R(4); R(3) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
    if ((CR_BIT(ctx, 1))) return;
    R(0) = rotl32(R(3), 30) & 0x3FFFFFFFu;
    CR0(ctx, R(0));
    ctx->ctr = R(0);
    if (!CR_BIT(ctx, 2)) {
        for (;;) {
            R(0) = gm_u32(R(5) + 1088);
            gm_set_u32(R(5) + 1104, R(0));
            R(0) = gm_u32(R(5) + 1092);
            gm_set_u32(R(5) + 1108, R(0));
            R(0) = ld16(base, (R(5) + 1096));
            st16(base, (R(5) + 1112), R(0));
            R(0) = gm_u32(R(5) + 1100);
            gm_set_u32(R(5) + 1116, R(0));
            R(0) = gm_u32(R(5) + 1072);
            gm_set_u32(R(5) + 1088, R(0));
            R(0) = gm_u32(R(5) + 1076);
            gm_set_u32(R(5) + 1092, R(0));
            R(0) = ld16(base, (R(5) + 1080));
            st16(base, (R(5) + 1096), R(0));
            R(0) = gm_u32(R(5) + 1084);
            gm_set_u32(R(5) + 1100, R(0));
            R(0) = gm_u32(R(5) + 1056);
            gm_set_u32(R(5) + 1072, R(0));
            R(0) = gm_u32(R(5) + 1060);
            gm_set_u32(R(5) + 1076, R(0));
            R(0) = ld16(base, (R(5) + 1064));
            st16(base, (R(5) + 1080), R(0));
            R(0) = gm_u32(R(5) + 1068);
            gm_set_u32(R(5) + 1084, R(0));
            R(0) = gm_u32(R(5) + 1040);
            gm_set_u32(R(5) + 1056, R(0));
            R(0) = gm_u32(R(5) + 1044);
            gm_set_u32(R(5) + 1060, R(0));
            R(0) = ld16(base, (R(5) + 1048));
            st16(base, (R(5) + 1064), R(0));
            R(0) = gm_u32(R(5) + 1052);
            gm_set_u32(R(5) + 1068, R(0));
            R(5) = R(5) - 64;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
        R(3) = R(3) & 0x3u;
        CR0(ctx, R(3));
        if ((CR_BIT(ctx, 2))) return;
    }
    ctx->ctr = R(3);
    for (;;) {
        R(0) = gm_u32(R(5) + 1088);
        gm_set_u32(R(5) + 1104, R(0));
        R(0) = gm_u32(R(5) + 1092);
        gm_set_u32(R(5) + 1108, R(0));
        R(0) = ld16(base, (R(5) + 1096));
        st16(base, (R(5) + 1112), R(0));
        R(0) = gm_u32(R(5) + 1100);
        gm_set_u32(R(5) + 1116, R(0));
        R(5) = R(5) - 16;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x80799E30: (this, a, b, key): the entry put before the first whose key (+ 1096, u16) is below key, the later ones moved down (mcs_shiftEntries) (by use) */
static void mcs_insertEntry(GM_CTX) {
    I2_FN(0x80799E30u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = 10;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, 0);
    ctx->ctr = R(0);
    for (;;) {
        R(0) = ld16(base, (R(3) + 1096));
        if (CMPU(R(0), R(6)) <= 0) {
            R(3) = R(27);
            R(4) = R(31);
            BL(0x80799E78u, hle_fn_2_2C5A0);
            R(0) = rotl32(R(31), 4) & 0xFFFFFFF0u;
            R(3) = R(27) + R(0);
            gm_set_u32(R(3) + 1088, R(28));
            gm_set_u32(R(3) + 1092, R(29));
            st16(base, (R(3) + 1096), R(30));
        } else {
            R(3) = R(3) + 16;
            NV_R(31, R(31) + 1);
            ctx->ctr--;
            if ((ctx->ctr != 0)) { GM_LOOP(); continue; }
        }
        R(11) = sp + 32;
        return;
    }
}

/* 0x80799EC0: probably the cards (+ 732 ..) from i to n given the mode (+ 1280; their + 672) and their world / course (mcs_worldCourse) (by use) */
static void mcs_setCards(GM_CTX) {
    I2_FN(0x80799EC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    NV_R(26, R(3));
    NV_R(29, R(4));
    NV_R(27, R(5));
    NV_R(31, R(3) + R(0));
    NV_R(30, 0);
    for (;;) {
        if (CMPS(R(29), R(27)) >= 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(31) + 732);
        R(3) = R(26);
        R(0) = gm_u32(R(26) + 1280);
        R(6) = R(30);
        gm_set_u32(R(4) + 672, R(0));
        R(4) = sp + 9;
        R(5) = sp + 8;
        BL(0x80799F10u, hle_fn_2_2ECA0);
        R(0) = gm_u8(sp + 9);
        if (CMPU(R(0), 0xAu) != 0) {
            NV_R(28, 0);
            for (;;) {
                R(4) = gm_u8(sp + 9);
                R(3) = R(26);
                R(5) = R(28);
                BL(0x80799F30u, hle_fn_2_2EC80);
                R(0) = gm_u8(sp + 8);
                R(3) = R(3) & 0xFFu;
                if (CMPU(R(3), R(0)) == 0) {
                    gm_set_u8(sp + 8, (uint8_t)R(28));
                    break;
                }
                NV_R(28, R(28) + 1);
                if (CMPS(R(28), 10) >= 0) break;
                GM_LOOP();
            }
        }
        R(3) = gm_u32(R(31) + 732);
        NV_R(30, R(30) + 1);
        R(0) = gm_u8(sp + 9);
        NV_R(29, R(29) + 1);
        gm_set_u32(R(3) + 684, R(0));
        R(3) = gm_u32(R(31) + 732);
        NV_R(31, R(31) + 4);
        R(0) = gm_u8(sp + 8);
        gm_set_u32(R(3) + 688, R(0));
    }
    R(11) = sp + 48;
}

/* 0x80799FA0: dMultiCourseSelect_c::initializeState_DispWait (its StateID's, sinit) */
static void mcs_initializeState_DispWait(GM_CTX) {
    I2_FN(0x80799FA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    NV_R(29, R(3));
    R(3) = R(3) + MCS_LAYOUT;
    BL(0x80799FC0u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(29) + MCS_LAYOUT;
    R(4) = 3;
    R(5) = 0;
    BL(0x80799FD0u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(29) + MCS_LAYOUT;
    R(4) = 4;
    R(5) = 0;
    BL(0x80799FE0u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(29) + MCS_LAYOUT;
    R(4) = 5;
    R(5) = 0;
    BL(0x80799FF0u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(29) + MCS_LAYOUT;
    R(4) = 6;
    R(5) = 0;
    BL(0x8079A000u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(29) + MCS_LAYOUT;
    R(4) = 1;
    R(5) = 0;
    BL(0x8079A010u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(29) + MCS_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8079A020u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(29) + MCS_LAYOUT;
    R(4) = 28;
    R(5) = 0;
    BL(0x8079A030u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(29) + MCS_LAYOUT;
    R(4) = 30;
    BL(0x8079A03Cu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    R(3) = 0x80430000u;
    NV_R(24, 0x80350000u);
    NV_R(22, gm_u32(SAVE_MNG_P));
    NV_R(26, R(24) + 20064);
    NV_R(25, gm_u32(PY_PLAYER_TYPE));
    R(0) = gm_u8(R(22) + 38);
    NV_R(31, R(22) + 32);
    NV_R(27, gm_u32(R(26) + 4));
    R(3) = R(22);
    NV_R(23, (int8_t)R(0));
    NV_R(30, gm_u32(R(26) + 8));
    NV_R(28, gm_u32(R(26) + 12));
    R(4) = R(23);
    BL(0x8079A074u, hle_getSaveGame__10dSaveMng_cFSc);
    BL(0x8079A078u, hle_fn_800CDED0);
    R(3) = R(22);
    R(4) = R(23);
    BL(0x8079A084u, hle_fn_800E1840);
    gm_set_u32(R(26) + 12, R(28));
    R(4) = 10;
    R(0) = 42;
    R(5) = 0;
    gm_set_u32(R(24) + 20064, R(25));
    R(3) = 0x80430000u;
    NV_R(22, 8);
    NV_R(28, 0x80430000u);
    gm_set_u32(R(26) + 4, R(27));
    gm_set_u32(R(26) + 8, R(30));
    gm_set_u32(R(29) + 1088, R(4));
    gm_set_u32(R(29) + 1092, R(0));
    st16(base, (R(29) + 1096), R(5));
    gm_set_u32(R(29) + 1104, R(4));
    gm_set_u32(R(29) + 1108, R(0));
    st16(base, (R(29) + 1112), R(5));
    gm_set_u32(R(29) + 1120, R(4));
    gm_set_u32(R(29) + 1124, R(0));
    st16(base, (R(29) + 1128), R(5));
    gm_set_u32(R(29) + 1136, R(4));
    gm_set_u32(R(29) + 1140, R(0));
    st16(base, (R(29) + 1144), R(5));
    gm_set_u32(R(29) + 1152, R(4));
    gm_set_u32(R(29) + 1156, R(0));
    st16(base, (R(29) + 1160), R(5));
    gm_set_u32(R(29) + 1168, R(4));
    gm_set_u32(R(29) + 1172, R(0));
    st16(base, (R(29) + 1176), R(5));
    gm_set_u32(R(29) + 1184, R(4));
    gm_set_u32(R(29) + 1188, R(0));
    st16(base, (R(29) + 1192), R(5));
    gm_set_u32(R(29) + 1200, R(4));
    gm_set_u32(R(29) + 1204, R(0));
    st16(base, (R(29) + 1208), R(5));
    gm_set_u32(R(29) + 1216, R(4));
    gm_set_u32(R(29) + 1220, R(0));
    st16(base, (R(29) + 1224), R(5));
    gm_set_u32(R(29) + 1232, R(4));
    gm_set_u32(R(29) + 1236, R(0));
    st16(base, (R(29) + 1240), R(5));
    NV_R(30, gm_u32(INFO_P));
    R(0) = gm_u32(R(30) + 996);
    gm_set_u32(R(29) + 1280, R(0));
    R(0) = gm_u32(R(30) + 1000);
    gm_set_u32(R(29) + 1268, R(0));
    for (;;) {
        NV_R(23, 37);
        for (;;) {
            R(0) = gm_u32(R(28) - 24704);
            R(0) = R(0) & 0x20u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = R(22);
                R(5) = R(23);
                BL(0x8079A158u, hle_fn_800CE600);
            } else {
                R(3) = R(31);
                R(4) = R(22);
                R(5) = R(23);
                BL(0x8079A16Cu, hle_fn_800CE640);
            }
            R(6) = R(3) & 0xFFFFu;
            CR0(ctx, R(6));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(29);
                R(4) = R(22);
                R(5) = R(23);
                BL(0x8079A184u, hle_fn_2_2C680);
            }
            { uint32_t a_ = R(23); R(23) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(23) < a_; }
            CR0(ctx, R(23));
            if (CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        { uint32_t a_ = R(22); R(22) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(22) < a_; }
        CR0(ctx, R(22));
        if (CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 0x80430000u;
    R(4) = gm_u32(R(29) + 1280);
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(4) = ((int32_t)R(4) * 10);
    R(3) = gm_u32(R(29) + 1268);
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    R(4) = R(4) + R(3);
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
        R(4) = 2;
        R(3) = R(30) + R(0);
        R(12) = sp + 8;
        R(0) = gm_u8(R(3) + 1024);
        NV_R(22, 0);
        R(3) = gm_u8(R(3) + 1025);
        R(7) = 10;
        R(6) = 42;
        R(5) = 0;
        ctx->ctr = R(4);
        for (;;) {
            R(11) = R(22) + 100;
            R(10) = rotl32(R(11), 3) & 0xFFFFFFF8u;
            NV_R(23, R(30) + R(10));
            R(11) = R(22) + 101;
            R(9) = gm_u8(R(23) + 1024);
            R(10) = rotl32(R(11), 3) & 0xFFFFFFF8u;
            R(8) = gm_u8(R(23) + 1025);
            R(11) = R(22) + 102;
            R(4) = gm_u32(R(23) + 1028);
            gm_set_u8(R(12) + 0, (uint8_t)R(9));
            gm_set_u8(R(23) + 1024, (uint8_t)R(7));
            gm_set_u8(R(23) + 1025, (uint8_t)R(6));
            gm_set_u8(R(12) + 1, (uint8_t)R(8));
            gm_set_u32(R(23) + 1028, R(5));
            NV_R(23, R(30) + R(10));
            R(10) = rotl32(R(11), 3) & 0xFFFFFFF8u;
            R(11) = R(22) + 103;
            gm_set_u32(R(12) + 4, R(4));
            R(9) = gm_u8(R(23) + 1024);
            R(8) = gm_u8(R(23) + 1025);
            R(4) = gm_u32(R(23) + 1028);
            gm_set_u8(R(12) + 8, (uint8_t)R(9));
            gm_set_u8(R(23) + 1024, (uint8_t)R(7));
            gm_set_u8(R(23) + 1025, (uint8_t)R(6));
            gm_set_u8(R(12) + 9, (uint8_t)R(8));
            gm_set_u32(R(23) + 1028, R(5));
            NV_R(23, R(30) + R(10));
            R(10) = rotl32(R(11), 3) & 0xFFFFFFF8u;
            R(11) = R(22) + 104;
            gm_set_u32(R(12) + 12, R(4));
            NV_R(22, R(22) + 5);
            R(9) = gm_u8(R(23) + 1024);
            R(8) = gm_u8(R(23) + 1025);
            R(4) = gm_u32(R(23) + 1028);
            gm_set_u8(R(12) + 16, (uint8_t)R(9));
            gm_set_u8(R(23) + 1024, (uint8_t)R(7));
            gm_set_u8(R(23) + 1025, (uint8_t)R(6));
            gm_set_u8(R(12) + 17, (uint8_t)R(8));
            gm_set_u32(R(23) + 1028, R(5));
            NV_R(23, R(30) + R(10));
            R(10) = rotl32(R(11), 3) & 0xFFFFFFF8u;
            gm_set_u32(R(12) + 20, R(4));
            R(9) = gm_u8(R(23) + 1024);
            R(8) = gm_u8(R(23) + 1025);
            R(4) = gm_u32(R(23) + 1028);
            gm_set_u8(R(12) + 24, (uint8_t)R(9));
            gm_set_u8(R(23) + 1024, (uint8_t)R(7));
            gm_set_u8(R(23) + 1025, (uint8_t)R(6));
            gm_set_u8(R(12) + 25, (uint8_t)R(8));
            gm_set_u32(R(23) + 1028, R(5));
            NV_R(23, R(30) + R(10));
            gm_set_u32(R(12) + 28, R(4));
            R(9) = gm_u8(R(23) + 1024);
            R(8) = gm_u8(R(23) + 1025);
            R(4) = gm_u32(R(23) + 1028);
            gm_set_u8(R(12) + 32, (uint8_t)R(9));
            gm_set_u8(R(23) + 1024, (uint8_t)R(7));
            gm_set_u8(R(12) + 33, (uint8_t)R(8));
            gm_set_u8(R(23) + 1025, (uint8_t)R(6));
            gm_set_u32(R(12) + 36, R(4));
            R(12) = R(12) + 40;
            gm_set_u32(R(23) + 1028, R(5));
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    } else {
        R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
        R(4) = 2;
        R(3) = R(30) + R(0);
        R(12) = sp + 8;
        R(0) = gm_u8(R(3) + 1904);
        NV_R(22, 0);
        R(3) = gm_u8(R(3) + 1905);
        R(7) = 10;
        R(6) = 42;
        R(5) = 0;
        ctx->ctr = R(4);
        for (;;) {
            R(11) = R(22) + 100;
            R(10) = rotl32(R(11), 3) & 0xFFFFFFF8u;
            NV_R(23, R(30) + R(10));
            R(11) = R(22) + 101;
            R(9) = gm_u8(R(23) + 1904);
            R(10) = rotl32(R(11), 3) & 0xFFFFFFF8u;
            R(8) = gm_u8(R(23) + 1905);
            R(11) = R(22) + 102;
            R(4) = gm_u32(R(23) + 1908);
            gm_set_u8(R(12) + 0, (uint8_t)R(9));
            gm_set_u8(R(23) + 1904, (uint8_t)R(7));
            gm_set_u8(R(23) + 1905, (uint8_t)R(6));
            gm_set_u8(R(12) + 1, (uint8_t)R(8));
            gm_set_u32(R(23) + 1908, R(5));
            NV_R(23, R(30) + R(10));
            R(10) = rotl32(R(11), 3) & 0xFFFFFFF8u;
            R(11) = R(22) + 103;
            gm_set_u32(R(12) + 4, R(4));
            R(9) = gm_u8(R(23) + 1904);
            R(8) = gm_u8(R(23) + 1905);
            R(4) = gm_u32(R(23) + 1908);
            gm_set_u8(R(12) + 8, (uint8_t)R(9));
            gm_set_u8(R(23) + 1904, (uint8_t)R(7));
            gm_set_u8(R(23) + 1905, (uint8_t)R(6));
            gm_set_u8(R(12) + 9, (uint8_t)R(8));
            gm_set_u32(R(23) + 1908, R(5));
            NV_R(23, R(30) + R(10));
            R(10) = rotl32(R(11), 3) & 0xFFFFFFF8u;
            R(11) = R(22) + 104;
            gm_set_u32(R(12) + 12, R(4));
            NV_R(22, R(22) + 5);
            R(9) = gm_u8(R(23) + 1904);
            R(8) = gm_u8(R(23) + 1905);
            R(4) = gm_u32(R(23) + 1908);
            gm_set_u8(R(12) + 16, (uint8_t)R(9));
            gm_set_u8(R(23) + 1904, (uint8_t)R(7));
            gm_set_u8(R(23) + 1905, (uint8_t)R(6));
            gm_set_u8(R(12) + 17, (uint8_t)R(8));
            gm_set_u32(R(23) + 1908, R(5));
            NV_R(23, R(30) + R(10));
            R(10) = rotl32(R(11), 3) & 0xFFFFFFF8u;
            gm_set_u32(R(12) + 20, R(4));
            R(9) = gm_u8(R(23) + 1904);
            R(8) = gm_u8(R(23) + 1905);
            R(4) = gm_u32(R(23) + 1908);
            gm_set_u8(R(12) + 24, (uint8_t)R(9));
            gm_set_u8(R(23) + 1904, (uint8_t)R(7));
            gm_set_u8(R(23) + 1905, (uint8_t)R(6));
            gm_set_u8(R(12) + 25, (uint8_t)R(8));
            gm_set_u32(R(23) + 1908, R(5));
            NV_R(23, R(30) + R(10));
            gm_set_u32(R(12) + 28, R(4));
            R(9) = gm_u8(R(23) + 1904);
            R(8) = gm_u8(R(23) + 1905);
            R(4) = gm_u32(R(23) + 1908);
            gm_set_u8(R(12) + 32, (uint8_t)R(9));
            gm_set_u8(R(23) + 1904, (uint8_t)R(7));
            gm_set_u8(R(12) + 33, (uint8_t)R(8));
            gm_set_u8(R(23) + 1905, (uint8_t)R(6));
            gm_set_u32(R(12) + 36, R(4));
            R(12) = R(12) + 40;
            gm_set_u32(R(23) + 1908, R(5));
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(4) = gm_u32(R(29) + 1280);
    if (CMPS(R(4), 10) == 0) {
        R(4) = 2;
        R(5) = R(29);
        R(6) = 0;
        ctx->ctr = R(4);
        for (;;) {
            R(4) = gm_u32(R(5) + 1088);
            R(4) = R(4) & 0xFFu;
            if (CMPU(R(0), R(4)) == 0) {
                R(4) = gm_u32(R(5) + 1092);
                R(4) = R(4) & 0xFFu;
                if (CMPU(R(3), R(4)) == 0) {
                    gm_set_u32(R(29) + 1268, R(6));
                }
            }
            R(4) = gm_u32(R(5) + 1104);
            R(6) = R(6) + 1;
            R(4) = R(4) & 0xFFu;
            if (CMPU(R(0), R(4)) == 0) {
                R(4) = gm_u32(R(5) + 1108);
                R(4) = R(4) & 0xFFu;
                if (CMPU(R(3), R(4)) == 0) {
                    gm_set_u32(R(29) + 1268, R(6));
                }
            }
            R(4) = gm_u32(R(5) + 1120);
            R(6) = R(6) + 1;
            R(4) = R(4) & 0xFFu;
            if (CMPU(R(0), R(4)) == 0) {
                R(4) = gm_u32(R(5) + 1124);
                R(4) = R(4) & 0xFFu;
                if (CMPU(R(3), R(4)) == 0) {
                    gm_set_u32(R(29) + 1268, R(6));
                }
            }
            R(4) = gm_u32(R(5) + 1136);
            R(6) = R(6) + 1;
            R(4) = R(4) & 0xFFu;
            if (CMPU(R(0), R(4)) == 0) {
                R(4) = gm_u32(R(5) + 1140);
                R(4) = R(4) & 0xFFu;
                if (CMPU(R(3), R(4)) == 0) {
                    gm_set_u32(R(29) + 1268, R(6));
                }
            }
            R(4) = gm_u32(R(5) + 1152);
            R(6) = R(6) + 1;
            R(4) = R(4) & 0xFFu;
            if (CMPU(R(0), R(4)) == 0) {
                R(4) = gm_u32(R(5) + 1156);
                R(4) = R(4) & 0xFFu;
                if (CMPU(R(3), R(4)) == 0) {
                    gm_set_u32(R(29) + 1268, R(6));
                }
            }
            R(5) = R(5) + 80;
            R(6) = R(6) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(6) = R(29);
    R(8) = 0;
    R(4) = 0;
    R(0) = 2;
    for (;;) {
        R(5) = gm_u32(R(6) + 1088);
        R(7) = sp + 8;
        R(3) = gm_u32(R(6) + 1092);
        R(10) = 0;
        R(5) = R(5) & 0xFFu;
        gm_set_u32(R(6) + 1100, R(4));
        R(9) = R(3) & 0xFFu;
        ctx->ctr = R(0);
        for (;;) {
            R(3) = gm_u8(R(7) + 0);
            if (CMPU(R(5), R(3)) == 0) {
                R(3) = gm_u8(R(7) + 1);
                if (CMPU(R(9), R(3)) == 0) {
                    R(3) = gm_u32(R(7) + 4);
                    gm_set_u32(R(6) + 1100, R(3));
                }
            }
            R(3) = gm_u8(R(7) + 8);
            if (CMPU(R(5), R(3)) == 0) {
                R(3) = gm_u8(R(7) + 9);
                if (CMPU(R(9), R(3)) == 0) {
                    R(3) = gm_u32(R(7) + 12);
                    gm_set_u32(R(6) + 1100, R(3));
                }
            }
            R(3) = gm_u8(R(7) + 16);
            if (CMPU(R(5), R(3)) == 0) {
                R(3) = gm_u8(R(7) + 17);
                if (CMPU(R(9), R(3)) == 0) {
                    R(3) = gm_u32(R(7) + 20);
                    gm_set_u32(R(6) + 1100, R(3));
                }
            }
            R(3) = gm_u8(R(7) + 24);
            if (CMPU(R(5), R(3)) == 0) {
                R(3) = gm_u8(R(7) + 25);
                if (CMPU(R(9), R(3)) == 0) {
                    R(3) = gm_u32(R(7) + 28);
                    gm_set_u32(R(6) + 1100, R(3));
                }
            }
            R(3) = gm_u8(R(7) + 32);
            if (CMPU(R(5), R(3)) == 0) {
                R(3) = gm_u8(R(7) + 33);
                if (CMPU(R(9), R(3)) == 0) {
                    R(3) = gm_u32(R(7) + 36);
                    gm_set_u32(R(6) + 1100, R(3));
                }
            }
            R(7) = R(7) + 40;
            R(10) = R(10) + 4;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
        R(8) = R(8) + 1;
        R(6) = R(6) + 16;
        if (CMPS(R(8), 10) >= 0) break;
        GM_LOOP();
    }
    R(0) = 5;
    R(5) = R(29);
    R(6) = R(30) + 800;
    R(7) = 0;
    R(3) = 0x80430000u;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(3) - 24704);
        R(4) = gm_u32(R(5) + 1088);
        R(0) = R(0) & 0x40u;
        CR0(ctx, R(0));
        R(0) = gm_u32(R(5) + 1092);
        R(8) = gm_u32(R(5) + 1100);
        R(4) = R(4) & 0xFFu;
        R(0) = R(0) & 0xFFu;
        if (!CR_BIT(ctx, 2)) {
            gm_set_u8(R(6) + 1024, (uint8_t)R(4));
            gm_set_u8(R(6) + 1025, (uint8_t)R(0));
            gm_set_u32(R(6) + 1028, R(8));
        } else {
            gm_set_u8(R(6) + 1904, (uint8_t)R(4));
            gm_set_u8(R(6) + 1905, (uint8_t)R(0));
            gm_set_u32(R(6) + 1908, R(8));
        }
        R(0) = gm_u32(R(3) - 24704);
        R(4) = gm_u32(R(5) + 1104);
        R(0) = R(0) & 0x40u;
        CR0(ctx, R(0));
        R(0) = gm_u32(R(5) + 1108);
        R(8) = gm_u32(R(5) + 1116);
        R(4) = R(4) & 0xFFu;
        R(0) = R(0) & 0xFFu;
        if (!CR_BIT(ctx, 2)) {
            gm_set_u8(R(6) + 1032, (uint8_t)R(4));
            gm_set_u8(R(6) + 1033, (uint8_t)R(0));
            gm_set_u32(R(6) + 1036, R(8));
        } else {
            gm_set_u8(R(6) + 1912, (uint8_t)R(4));
            gm_set_u8(R(6) + 1913, (uint8_t)R(0));
            gm_set_u32(R(6) + 1916, R(8));
        }
        R(6) = R(6) + 16;
        R(5) = R(5) + 32;
        R(7) = R(7) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(3) = R(29);
    R(4) = 0;
    R(5) = 20;
    BL(0x8079A694u, hle_fn_2_2C710);
    R(11) = sp + 128;
}

/* 0x8079A6B0: dMultiCourseSelect_c::executeState_DispWait (its StateID's, sinit) */
static void mcs_executeState_DispWait(GM_CTX) {
    I2_FN(0x8079A6B0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1293);
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(3) + 732);
        R(0) = 1;
        R(4) = 0x80430000u;
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 736);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 740);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 744);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 748);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 752);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 756);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 760);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 764);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 768);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 772);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 776);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 780);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 784);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 788);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 792);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 796);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 800);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 804);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(5) = gm_u32(R(3) + 808);
        gm_set_u8(R(5) + 657, (uint8_t)R(0));
        R(0) = gm_u32(DINFO_C_MGAMEFLAG);
        R(0) = R(0) & 0x40u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            BL(0x8079A788u, hle_fn_2_2BFC0);
        }
        R(3) = R(31);
        BL(0x8079A790u, hle_fn_2_2C500);
        R(0) = 0;
        gm_set_u8(R(31) + 1295, (uint8_t)R(0));
        R(3) = R(31) + MCS_STATE;
        gm_set_u8(R(31) + 1296, (uint8_t)R(0));
        R(4) = MCS_SID_OPENANIMEENDWAIT;
        gm_set_u8(R(31) + 1297, (uint8_t)R(0));
        R(12) = gm_u32(R(31) + MCS_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8079A7BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8079A7D0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80949BE0 + 0x68) */
static void mcs_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079A7E0: dMultiCourseSelect_c::finalizeState_DispWait (its StateID's, sinit) */
static void mcs_finalizeState_DispWait(GM_CTX) {
    I2_FN(0x8079A7E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80430000u;
    NV_R(29, gm_u32(INFO_P));
    NV_R(27, R(3));
    NV_R(30, MCS_RO_5090);
    NV_R(31, MCS_RO_5170);
    NV_R(28, 0);
    for (;;) {
        R(0) = gm_u32(R(30) + 0);
        R(3) = sp + 8;
        R(5) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(29) + R(0);
        R(0) = gm_u32(R(31) + R(0));
        R(4) = gm_u32(R(4) + 1004);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u32(sp + 8, R(4));
        R(4) = R(27) + R(0);
        R(4) = gm_u32(R(4) + 1036);
        BL(0x8079A844u, hle_InsertIntIntoTextBox1);
        NV_R(28, R(28) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(27);
    R(4) = 0;
    R(5) = 20;
    BL(0x8079A864u, hle_fn_2_2C710);
    R(11) = sp + 48;
}

/* 0x8079A880: dMultiCourseSelect_c::initializeState_OpenAnimeEndWait (its StateID's, sinit) */
static void mcs_initializeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8079A880u);
    R(4) = 1;
    NV_R(31, R(3));
    BL(0x8079A89Cu, hle_fn_2_2C3C0);
    R(3) = R(31) + MCS_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8079A8ACu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x8079A8C0: dMultiCourseSelect_c::executeState_OpenAnimeEndWait (its StateID's, sinit) */
static void mcs_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8079A8C0u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + MCS_LAYOUT;
    BL(0x8079A8E0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(0) = -1;
    R(4) = 0;
    gm_set_u32(R(31) + 1272, R(0));
    R(3) = 0x80430000u;
    R(0) = gm_u32(R(31) + 1280);
    R(5) = 0x80430000u;
    gm_set_u8(R(31) + 1294, (uint8_t)R(4));
    R(6) = ((int32_t)R(0) * 10);
    R(4) = gm_u32(R(31) + 1268);
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(3) = gm_u32(INFO_P);
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    R(6) = R(6) + R(4);
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(6), 3) & 0xFFFFFFF8u;
        R(3) = R(3) + R(0);
        R(0) = gm_u32(R(3) + 1028);
    } else {
        R(0) = rotl32(R(6), 3) & 0xFFFFFFF8u;
        R(3) = R(3) + R(0);
        R(0) = gm_u32(R(3) + 1908);
    }
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 3) != 0) {
            R(12) = gm_u32(R(31) + MCS_STATE);
            R(3) = R(31) + MCS_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = MCS_SID_ARROWONSTAGEEXITANIMEENDWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x8079A988u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(12) = gm_u32(R(31) + MCS_STATE);
    R(3) = R(31) + MCS_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = MCS_SID_CLEARWAKUANIMEENDWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8079A968u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8079A9A0: dMultiCourseSelect_c::finalizeState_OpenAnimeEndWait (its StateID's, sinit) */
static void mcs_finalizeState_OpenAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1299, (uint8_t)R(0));
    gm_set_u8(R(3) + 1300, (uint8_t)R(0));
    gm_set_u8(R(3) + 1312, (uint8_t)R(0));
}

/* 0x8079A9C0: dMultiCourseSelect_c::initializeState_ClearWaKuAnimeEndWait (its StateID's, sinit) */
static void mcs_initializeState_ClearWaKuAnimeEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 1268);
    R(4) = 6;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 732);
    gm_set_u32(R(3) + 652, R(4));
}

/* 0x8079A9E0: dMultiCourseSelect_c::executeState_ClearWaKuAnimeEndWait (its StateID's, sinit) */
static void mcs_executeState_ClearWaKuAnimeEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 1268);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 732);
    R(0) = gm_u8(R(4) + 659);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + MCS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MCS_SID_ARROWONSTAGEEXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079AA14: (empty; no StateID or vtable here refers to it) (by use) */
static void mcs_noop_9aa14(GM_CTX) {
    return;
}

/* 0x8079AA20: dMultiCourseSelect_c::finalizeState_ClearWaKuAnimeEndWait (its StateID's, sinit) */
static void mcs_finalizeState_ClearWaKuAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8079AA30: dMultiCourseSelect_c::initializeState_ArrowOnStageExitAnimeEndWait (its StateID's, sinit) */
static void mcs_initializeState_ArrowOnStageExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8079AA30u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_1 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1284);
        if (CMPS(R(0), 2) < 0) skip_1 = 1;
    }
    int skip_2 = 0;
    if (!skip_1) {
        R(0) = gm_u8(R(3) + 1299);
        if (CMPS(R(0), 0) != 0) {
            skip_2 = 1;
        }
        if (!skip_2) {
            R(0) = gm_u8(R(3) + 1312);
            if (CMPS(R(0), 0) != 0) {
                R(4) = 5;
                R(5) = 0;
                R(3) = R(3) + 112;
                BL(0x8079AA84u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
                R(3) = gm_u32(R(31) + 880);
                R(0) = 255;
                gm_set_u8(R(3) + 184, (uint8_t)R(0));
            } else {
                R(4) = 3;
                R(5) = 0;
                R(3) = R(3) + 112;
                BL(0x8079AAA4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            }
            R(0) = 1;
            gm_set_u8(R(31) + 1299, (uint8_t)R(0));
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        R(0) = gm_u8(R(3) + 1299);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(3) + 1312);
            if (CMPS(R(0), 0) != 0) {
                R(4) = 17;
                R(3) = R(3) + 112;
                BL(0x8079AAD4u, hle_fn_800C9490);
                R(3) = R(31) + MCS_LAYOUT;
                R(4) = 25;
                R(5) = 0;
                BL(0x8079AAE4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            } else {
                R(4) = 15;
                R(3) = R(3) + 112;
                BL(0x8079AAF4u, hle_fn_800C9490);
                R(3) = R(31) + MCS_LAYOUT;
                R(4) = 23;
                R(5) = 0;
                BL(0x8079AB04u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            }
            R(0) = 0;
            gm_set_u8(R(31) + 1299, (uint8_t)R(0));
        }
    }
    R(4) = gm_u32(R(31) + 1280);
    R(3) = R(31);
    R(4) = R(4) + 1;
    BL(0x8079AB1Cu, hle_fn_2_2C560);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 1284);
        if (CMPS(R(0), 2) < 0) {
            R(0) = gm_u8(R(31) + 1300);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(R(31) + 1312);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(31) + MCS_LAYOUT;
                    R(4) = 18;
                    BL(0x8079ABA8u, hle_fn_800C9490);
                    R(3) = R(31) + MCS_LAYOUT;
                    R(4) = 26;
                    R(5) = 0;
                    BL(0x8079ABB8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
                } else {
                    R(3) = R(31) + MCS_LAYOUT;
                    R(4) = 16;
                    BL(0x8079ABC8u, hle_fn_800C9490);
                    R(3) = R(31) + MCS_LAYOUT;
                    R(4) = 24;
                    R(5) = 0;
                    BL(0x8079ABD8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
                }
                R(0) = 0;
                gm_set_u8(R(31) + 1300, (uint8_t)R(0));
            }
            return;
        }
    }
    R(0) = gm_u8(R(31) + 1300);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(0) = gm_u8(R(31) + 1312);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 6;
        R(5) = 0;
        BL(0x8079AB58u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = gm_u32(R(31) + 884);
        R(0) = 255;
        gm_set_u8(R(3) + 184, (uint8_t)R(0));
    } else {
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 4;
        R(5) = 0;
        BL(0x8079AB78u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = 1;
    gm_set_u8(R(31) + 1300, (uint8_t)R(0));
}

/* 0x8079AC00: dMultiCourseSelect_c::executeState_ArrowOnStageExitAnimeEndWait (its StateID's, sinit) */
static void mcs_executeState_ArrowOnStageExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8079AC00u);
    R(4) = 3;
    NV_R(31, R(3));
    R(3) = R(3) + MCS_LAYOUT;
    BL(0x8079AC20u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 5;
        BL(0x8079AC34u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31) + MCS_LAYOUT;
            R(4) = 23;
            BL(0x8079AC48u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31) + MCS_LAYOUT;
                R(4) = 25;
                BL(0x8079AC5Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(31) + MCS_LAYOUT;
                    R(4) = 4;
                    BL(0x8079AC70u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = R(31) + MCS_LAYOUT;
                        R(4) = 6;
                        BL(0x8079AC84u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                        if (CMPS(R(3), 0) == 0) {
                            R(3) = R(31) + MCS_LAYOUT;
                            R(4) = 24;
                            BL(0x8079AC98u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                            if (CMPS(R(3), 0) == 0) {
                                R(3) = R(31) + MCS_LAYOUT;
                                R(4) = 26;
                                BL(0x8079ACACu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                                if (CMPS(R(3), 0) == 0) {
                                    R(0) = gm_u8(R(31) + 1312);
                                    if (CMPS(R(0), 0) != 0) {
                                        R(12) = gm_u32(R(31) + MCS_STATE);
                                        R(3) = R(31) + MCS_STATE;
                                        R(12) = gm_u32(R(12) + 24);
                                        R(4) = MCS_SID_SUCCESSIONWORLDSELECT;
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x8079ACE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    } else {
                                        R(12) = gm_u32(R(31) + MCS_STATE);
                                        R(3) = R(31) + MCS_STATE;
                                        R(12) = gm_u32(R(12) + 24);
                                        R(4) = MCS_SID_CHANGEANIMEENDWAIT;
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x8079AD00u; ppc_call_indirect(ctx, base, ctx->ctr); }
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

/* 0x8079AD20: dMultiCourseSelect_c::finalizeState_ArrowOnStageExitAnimeEndWait (its StateID's, sinit) */
static void mcs_finalizeState_ArrowOnStageExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8079AD20u);
    R(4) = 15;
    NV_R(30, R(3));
    R(3) = R(3) + MCS_LAYOUT;
    BL(0x8079AD4Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_3 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 500);
        R(3) = gm_u32(R(3) + 600);
        LFS(31, R(3) + 8);
        skip_3 = 1;
    }
    if (!skip_3) {
        R(3) = R(30) + MCS_LAYOUT;
        R(4) = 16;
        BL(0x8079AD70u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(30) + 500);
            R(3) = gm_u32(R(3) + 640);
            LFS(31, R(3) + 8);
            skip_3 = 1;
        }
        if (!skip_3) {
            R(3) = R(30) + MCS_LAYOUT;
            R(4) = 17;
            BL(0x8079AD94u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(30) + 500);
                R(3) = gm_u32(R(3) + 680);
                LFS(31, R(3) + 8);
                skip_3 = 1;
            }
            if (!skip_3) {
                R(3) = gm_u32(R(30) + 500);
                R(3) = gm_u32(R(3) + 720);
                LFS(31, R(3) + 8);
            }
        }
    }
    R(0) = gm_u8(R(30) + 1299);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(30) + 1312);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(30) + MCS_LAYOUT;
            R(4) = 17;
            BL(0x8079ADDCu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
            FU(1) = FU(31);
            NV_R(31, gm_u32(R(30) + 500));
            { uint32_t ea_ = R(31) + 680; R(3) = ld32(base, ea_); R(31) = ea_; }
            BL(0x8079ADECu, hle_fn_801637D0);
            R(3) = R(31);
            BL(0x8079ADF4u, hle_fn_801644D0);
        } else {
            R(3) = R(30) + MCS_LAYOUT;
            R(4) = 15;
            BL(0x8079AE04u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
            FU(1) = FU(31);
            NV_R(31, gm_u32(R(30) + 500));
            { uint32_t ea_ = R(31) + 600; R(3) = ld32(base, ea_); R(31) = ea_; }
            BL(0x8079AE14u, hle_fn_801637D0);
            R(3) = R(31);
            BL(0x8079AE1Cu, hle_fn_801644D0);
        }
    }
    R(0) = gm_u8(R(30) + 1300);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(30) + 1312);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(30) + MCS_LAYOUT;
            R(4) = 18;
            BL(0x8079AE40u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
            FU(1) = FU(31);
            NV_R(31, gm_u32(R(30) + 500));
            { uint32_t ea_ = R(31) + 720; R(3) = ld32(base, ea_); R(31) = ea_; }
            BL(0x8079AE50u, hle_fn_801637D0);
            R(3) = R(31);
            BL(0x8079AE58u, hle_fn_801644D0);
        } else {
            R(3) = R(30) + MCS_LAYOUT;
            R(4) = 16;
            BL(0x8079AE68u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
            FU(1) = FU(31);
            NV_R(31, gm_u32(R(30) + 500));
            { uint32_t ea_ = R(31) + 640; R(3) = ld32(base, ea_); R(31) = ea_; }
            BL(0x8079AE78u, hle_fn_801637D0);
            R(3) = R(31);
            BL(0x8079AE80u, hle_fn_801644D0);
        }
    }
}

/* 0x8079AEA0: dMultiCourseSelect_c::initializeState_ChangeAnimeEndWait (its StateID's, sinit) */
static void mcs_initializeState_ChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x8079AEA0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1272);
    if (CMPS(R(0), 0) >= 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(7) = 3;
        R(4) = R(3) + R(0);
        R(3) = 0x80430000u;
        R(6) = gm_u32(R(4) + 732);
        R(4) = 120;
        R(5) = 1;
        gm_set_u32(R(6) + 652, R(7));
        R(3) = gm_u32(R(3) - 23416);
        BL(0x8079AEE8u, hle_startSystemSe__11SndAudioMgrFUiUl);
    }
    R(0) = gm_u32(R(31) + 1268);
    R(4) = 1;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    R(3) = gm_u32(R(3) + 732);
    gm_set_u32(R(3) + 652, R(4));
}

/* 0x8079AF20: dMultiCourseSelect_c::executeState_ChangeAnimeEndWait (its StateID's, sinit) */
static void mcs_executeState_ChangeAnimeEndWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 1268);
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 732);
    R(0) = gm_u8(R(4) + 659);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(3) + 1294);
    gm_set_u32(R(3) + 1272, R(5));
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 812; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = MCS_SID_SUCCESSIONKEYWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    { uint32_t ea_ = R(3) + 812; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MCS_SID_KEYWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079AF7C: (empty; no StateID or vtable here refers to it) (by use) */
static void mcs_noop_9af7c(GM_CTX) {
    return;
}

/* 0x8079AF80: dMultiCourseSelect_c::finalizeState_ChangeAnimeEndWait (its StateID's, sinit) */
static void mcs_finalizeState_ChangeAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8079AF90: dMultiCourseSelect_c::initializeState_keyWait (its StateID's, sinit) */
static void mcs_initializeState_keyWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1294, (uint8_t)R(0));
    gm_set_u8(R(3) + 1312, (uint8_t)R(0));
    gm_set_u32(R(3) + 1084, R(0));
}

/* 0x8079AFB0: dMultiCourseSelect_c::executeState_keyWait (its StateID's, sinit) */
static void mcs_executeState_keyWait(GM_CTX) {
    I2_FN(0x8079AFB0u);
    R(4) = 0x80430000u;
    NV_R(31, MCS_BSS_3E80);
    NV_R(29, R(3));
    NV_R(30, gm_u32(GAMEKEY_P));
    R(5) = gm_u32(R(3) + 1268);
    R(4) = gm_u32(R(30) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(28, gm_u32(R(3) + 1280));
    R(0) = gm_u32(R(4) + 28);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 1288, R(0));
    if (!CR_BIT(ctx, 0)) {
        if (CMPS(R(5), 4) <= 0) {
            R(4) = 0x80430000u;
            R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(30) + R(0);
            R(4) = gm_u32(R(4) + 4);
            R(0) = gm_u32(R(4) + 28);
            R(0) = R(0) & 0x2u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = -1;
                BL(0x8079B030u, hle_fn_2_2BC00);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                int skip_4 = 0;
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    R(4) = 1;
                    BL(0x8079B044u, hle_fn_2_2BC00);
                    if (CMPS(R(3), 0) == 0) skip_4 = 1;
                }
                if (!skip_4) {
                    gm_set_u32(R(29) + 1280, R(28));
                    R(3) = R(29) + MCS_STATE;
                    R(4) = R(31) + 496;
                    R(12) = gm_u32(R(29) + MCS_STATE);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8079B068u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
                gm_set_u32(R(29) + 1280, R(28));
            }
        }
    }
    R(4) = gm_u32(R(29) + 1268);
    R(3) = R(29);
    R(5) = gm_u32(R(29) + 1288);
    BL(0x8079B080u, hle_fn_2_2BD30);
    R(4) = gm_u32(R(29) + 1268);
    if (CMPS(R(3), R(4)) != 0) {
        R(0) = gm_u32(R(29) + 1280);
        gm_set_u32(R(29) + 1272, R(4));
        cr_cmp_s(ctx, 0, (int32_t)R(28), (int32_t)R(0));
        gm_set_u32(R(29) + 1268, R(3));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + MCS_STATE);
            R(3) = R(29) + MCS_STATE;
            R(4) = R(31) + 304;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8079B0B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(29) + MCS_STATE);
        R(3) = R(29) + MCS_STATE;
        R(4) = R(31) + 816;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8079B0D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 2304;
    R(3) = gm_u32(R(3) - 23448);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x8079B0F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(29) + 1280);
        if (CMPS(R(0), 10) == 0) {
            R(0) = gm_u32(R(29) + 1268);
            R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
            R(3) = R(29) + R(0);
            R(0) = gm_u32(R(3) + 1088);
            if (CMPS(R(0), 10) == 0) {
                R(3) = 0x80430000u;
                R(4) = 123;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x8079B134u, hle_startSystemSe__11SndAudioMgrFUiUl);
                return;
            }
        }
        R(3) = 0x80430000u;
        R(4) = 1593;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x8079B14Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(12) = gm_u32(R(29) + MCS_STATE);
        R(3) = R(29) + MCS_STATE;
        R(4) = R(31) + 944;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8079B164u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0;
    BL(0x8079B170u, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(30) + R(0);
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u32(R(3) + 28);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
    }
    R(12) = gm_u32(R(29) + MCS_STATE);
    R(3) = R(29) + MCS_STATE;
    R(4) = R(31) + 1136;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8079B1B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8079B1D0: dMultiCourseSelect_c::finalizeState_keyWait (its StateID's, sinit) */
static void mcs_finalizeState_keyWait(GM_CTX) {
    R(4) = 40;
    R(0) = 1;
    gm_set_u32(R(3) + 1276, R(4));
    gm_set_u8(R(3) + 1294, (uint8_t)R(0));
}

/* 0x8079B1F0: dMultiCourseSelect_c::initializeState_SuccessionKeyWait (its StateID's, sinit) */
static void mcs_initializeState_SuccessionKeyWait(GM_CTX) {
    return;
}

/* 0x8079B200: dMultiCourseSelect_c::executeState_SuccessionKeyWait (its StateID's, sinit) */
static void mcs_executeState_SuccessionKeyWait(GM_CTX) {
    I2_FN(0x8079B200u);
    R(4) = 0x80430000u;
    NV_R(31, MCS_BSS_3E80);
    NV_R(29, R(3));
    R(3) = 0;
    NV_R(30, gm_u32(GAMEKEY_P));
    BL(0x8079B234u, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(30) + R(0);
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u32(R(3) + 28);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 4);
            R(0) = gm_u32(R(29) + 1288);
            R(5) = gm_u32(R(3) + 20);
            R(5) = R(5) & 0xFu;
            if (CMPU(R(5), R(0)) != 0) {
                R(12) = gm_u32(R(29) + MCS_STATE);
                R(3) = R(29) + MCS_STATE;
                R(4) = R(31) + 368;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8079B2A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
            R(3) = gm_u32(R(29) + 1276);
            if (CMPS(R(3), 0) != 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(29) + 1276, R(0));
                return;
            }
            NV_R(30, gm_u32(R(29) + 1280));
            R(3) = R(29);
            R(4) = gm_u32(R(29) + 1268);
            BL(0x8079B2D4u, hle_fn_2_2BD30);
            R(4) = gm_u32(R(29) + 1268);
            if (CMPS(R(3), R(4)) != 0) {
                R(0) = gm_u32(R(29) + 1280);
                gm_set_u32(R(29) + 1272, R(4));
                cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
                gm_set_u32(R(29) + 1268, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(29) + MCS_STATE);
                    R(3) = R(29) + MCS_STATE;
                    R(4) = R(31) + 304;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8079B30Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
                R(12) = gm_u32(R(29) + MCS_STATE);
                R(3) = R(29) + MCS_STATE;
                R(4) = R(31) + 816;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8079B328u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
            R(12) = gm_u32(R(29) + MCS_STATE);
            R(3) = R(29) + MCS_STATE;
            R(4) = R(31) + 368;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8079B344u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(12) = gm_u32(R(29) + MCS_STATE);
    R(3) = R(29) + MCS_STATE;
    R(4) = R(31) + 1136;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8079B274u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8079B360: dMultiCourseSelect_c::finalizeState_SuccessionKeyWait (its StateID's, sinit) */
static void mcs_finalizeState_SuccessionKeyWait(GM_CTX) {
    R(4) = 5;
    R(0) = 1;
    gm_set_u32(R(3) + 1276, R(4));
    gm_set_u8(R(3) + 1294, (uint8_t)R(0));
}

/* 0x8079B380: dMultiCourseSelect_c::initializeState_WorldSelectBeforeButtonReturn (its StateID's, sinit) */
static void mcs_initializeState_WorldSelectBeforeButtonReturn(GM_CTX) {
    I2_FN(0x8079B380u);
    R(4) = 1;
    R(5) = 3;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1268);
    gm_set_u8(R(3) + 1312, (uint8_t)R(4));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 732);
    gm_set_u32(R(4) + 652, R(5));
    R(0) = gm_u8(R(3) + 1299);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 7;
        R(5) = 0;
        R(3) = R(3) + 112;
        BL(0x8079B3D0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 9;
        R(5) = 0;
        BL(0x8079B3E0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = gm_u8(R(31) + 1300);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 8;
        R(5) = 0;
        BL(0x8079B3FCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 10;
        R(5) = 0;
        BL(0x8079B40Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(4) = 0x80930000u;
    R(3) = R(31) + MCS_LAYOUT;
    LFS(0, F_0);
    R(4) = 15;
    STFS(R(31) + 1264, 0);
    BL(0x8079B424u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 500);
        R(3) = gm_u32(R(3) + 600);
        LFS(0, R(3) + 8);
        STFS(R(31) + 1264, 0);
    } else {
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 16;
        BL(0x8079B44Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(31) + 500);
            R(3) = gm_u32(R(3) + 640);
            LFS(0, R(3) + 8);
            STFS(R(31) + 1264, 0);
        }
    }
    R(3) = R(31) + MCS_LAYOUT;
    R(4) = 15;
    BL(0x8079B470u, hle_fn_800C9490);
    R(3) = R(31) + MCS_LAYOUT;
    R(4) = 16;
    BL(0x8079B47Cu, hle_fn_800C9490);
}

/* 0x8079B490: dMultiCourseSelect_c::executeState_WorldSelectBeforeButtonReturn (its StateID's, sinit) */
static void mcs_executeState_WorldSelectBeforeButtonReturn(GM_CTX) {
    I2_FN(0x8079B490u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1268);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 732);
    R(0) = gm_u8(R(4) + 659);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 7;
        R(3) = R(3) + 112;
        BL(0x8079B4CCu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31) + MCS_LAYOUT;
            R(4) = 9;
            BL(0x8079B4E0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31) + MCS_LAYOUT;
                R(4) = 8;
                BL(0x8079B4F4u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(31) + MCS_LAYOUT;
                    R(4) = 10;
                    BL(0x8079B508u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                    if (CMPS(R(3), 0) == 0) {
                        R(12) = gm_u32(R(31) + MCS_STATE);
                        R(3) = R(31) + MCS_STATE;
                        R(12) = gm_u32(R(12) + 24);
                        R(4) = MCS_SID_WORLDSELECT;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8079B530u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
}

/* 0x8079B550: dMultiCourseSelect_c::finalizeState_WorldSelectBeforeButtonReturn (its StateID's, sinit) */
static void mcs_finalizeState_WorldSelectBeforeButtonReturn(GM_CTX) {
    I2_FN(0x8079B550u);
    R(4) = 0x80430000u;
    R(5) = 1;
    R(0) = -1;
    NV_R(30, R(3));
    gm_set_u32(R(3) + 1272, R(0));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 120;
    BL(0x8079B584u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(0) = gm_u8(R(30) + 1299);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + MCS_LAYOUT;
        R(4) = 17;
        BL(0x8079B59Cu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        NV_R(31, gm_u32(R(30) + 500));
        LFS(1, R(30) + 1264);
        { uint32_t ea_ = R(31) + 680; R(3) = ld32(base, ea_); R(31) = ea_; }
        BL(0x8079B5ACu, hle_fn_801637D0);
        R(3) = R(31);
        BL(0x8079B5B4u, hle_fn_801644D0);
    }
    R(0) = gm_u8(R(30) + 1300);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + MCS_LAYOUT;
        R(4) = 18;
        BL(0x8079B5CCu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        NV_R(31, gm_u32(R(30) + 500));
        LFS(1, R(30) + 1264);
        { uint32_t ea_ = R(31) + 720; R(3) = ld32(base, ea_); R(31) = ea_; }
        BL(0x8079B5DCu, hle_fn_801637D0);
        R(3) = R(31);
        BL(0x8079B5E4u, hle_fn_801644D0);
    }
}

/* 0x8079B600: dMultiCourseSelect_c::initializeState_WorldSelect (its StateID's, sinit) */
static void mcs_initializeState_WorldSelect(GM_CTX) {
    R(3) = gm_u32(R(3) + 1032);
    R(4) = 2;
    R(5) = 0;
    hle_SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib(ctx, base); return;
}

/* 0x8079B610: dMultiCourseSelect_c::executeState_WorldSelect (its StateID's, sinit) */
static void mcs_executeState_WorldSelect(GM_CTX) {
    I2_FN(0x8079B610u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, MCS_BSS_3E80);
    NV_R(29, gm_u32(GAMEKEY_P));
    R(4) = gm_u32(R(29) + 4);
    R(0) = gm_u32(R(4) + 28);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 1288, R(0));
    R(3) = 0;
    BL(0x8079B654u, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(29) + R(0);
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u32(R(3) + 28);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1288);
            if (CMPU(R(0), 0x8u) == 0) {
                R(3) = R(31);
                R(4) = -1;
                BL(0x8079B6B0u, hle_fn_2_2BC00);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(31) + MCS_STATE);
                    R(3) = R(31) + MCS_STATE;
                    R(4) = R(30) + 752;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8079B6D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
            R(0) = gm_u32(R(31) + 1288);
            if (CMPU(R(0), 0x4u) == 0) {
                R(3) = R(31);
                R(4) = 1;
                BL(0x8079B6ECu, hle_fn_2_2BC00);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(31) + MCS_STATE);
                    R(3) = R(31) + MCS_STATE;
                    R(4) = R(30) + 752;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8079B70Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
            R(0) = gm_u32(R(31) + 1288);
            if (CMPU(R(0), 0x1u) == 0) {
                R(0) = 0;
                gm_set_u32(R(31) + 1268, R(0));
                R(3) = 0x80430000u;
                R(4) = 120;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x8079B738u, hle_startSystemSe__11SndAudioMgrFUiUl);
                R(12) = gm_u32(R(31) + MCS_STATE);
                R(3) = R(31) + MCS_STATE;
                R(4) = R(30) + 688;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8079B750u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
    }
    R(12) = gm_u32(R(31) + MCS_STATE);
    R(3) = R(31) + MCS_STATE;
    R(4) = R(30) + 1136;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8079B694u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8079B770: dMultiCourseSelect_c::finalizeState_WorldSelect (its StateID's, sinit) */
static void mcs_finalizeState_WorldSelect(GM_CTX) {
    R(0) = 40;
    gm_set_u32(R(3) + 1276, R(0));
    R(3) = 0x80430000u;
    R(4) = 2;
    R(3) = gm_u32(R(3) - 23864);
    hle_HideSelectCursor(ctx, base); return;
}

/* 0x8079B790: dMultiCourseSelect_c::initializeState_SuccessionWorldSelect (its StateID's, sinit) */
static void mcs_initializeState_SuccessionWorldSelect(GM_CTX) {
    R(3) = gm_u32(R(3) + 1032);
    R(4) = 2;
    R(5) = 0;
    hle_SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib(ctx, base); return;
}

/* 0x8079B7A0: dMultiCourseSelect_c::executeState_SuccessionWorldSelect (its StateID's, sinit) */
static void mcs_executeState_SuccessionWorldSelect(GM_CTX) {
    I2_FN(0x8079B7A0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = 0;
    NV_R(30, MCS_BSS_3E80);
    NV_R(29, gm_u32(GAMEKEY_P));
    BL(0x8079B7D4u, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(29) + R(0);
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u32(R(3) + 28);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(29) + 4);
            R(0) = gm_u32(R(31) + 1288);
            NV_R(29, gm_u32(R(3) + 20));
            NV_R(29, R(29) & 0xFu);
            if (CMPU(R(29), R(0)) != 0) {
                R(12) = gm_u32(R(31) + MCS_STATE);
                R(3) = R(31) + MCS_STATE;
                R(4) = R(30) + 560;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8079B848u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
            if (CMPU(R(29), 0x1u) == 0) {
                R(0) = 0;
                gm_set_u32(R(31) + 1268, R(0));
                R(3) = 0x80430000u;
                R(4) = 120;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x8079B870u, hle_startSystemSe__11SndAudioMgrFUiUl);
                R(12) = gm_u32(R(31) + MCS_STATE);
                R(3) = R(31) + MCS_STATE;
                R(4) = R(30) + 688;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8079B888u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
            R(3) = gm_u32(R(31) + 1276);
            if (CMPS(R(3), 0) != 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(31) + 1276, R(0));
                return;
            }
            if (CMPU(R(29), 0x8u) == 0) {
                R(3) = R(31);
                R(4) = -1;
                BL(0x8079B8B8u, hle_fn_2_2BC00);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 5;
                    gm_set_u32(R(31) + 1276, R(0));
                    R(3) = R(31) + MCS_STATE;
                    R(4) = R(30) + 752;
                    R(12) = gm_u32(R(31) + MCS_STATE);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8079B8E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
            if (CMPU(R(29), 0x4u) == 0) {
                R(3) = R(31);
                R(4) = 1;
                BL(0x8079B8F8u, hle_fn_2_2BC00);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 5;
                    gm_set_u32(R(31) + 1276, R(0));
                    R(3) = R(31) + MCS_STATE;
                    R(4) = R(30) + 752;
                    R(12) = gm_u32(R(31) + MCS_STATE);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8079B920u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
            R(12) = gm_u32(R(31) + MCS_STATE);
            R(3) = R(31) + MCS_STATE;
            R(4) = R(30) + 560;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8079B93Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(12) = gm_u32(R(31) + MCS_STATE);
    R(3) = R(31) + MCS_STATE;
    R(4) = R(30) + 1136;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8079B814u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8079B960: dMultiCourseSelect_c::finalizeState_SuccessionWorldSelect (its StateID's, sinit) */
static void mcs_finalizeState_SuccessionWorldSelect(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 2;
    R(3) = gm_u32(R(3) - 23864);
    hle_HideSelectCursor(ctx, base); return;
}

/* 0x8079B970: dMultiCourseSelect_c::initializeState_CrossMarkToReturnArrow (its StateID's, sinit) */
static void mcs_initializeState_CrossMarkToReturnArrow(GM_CTX) {
    I2_FN(0x8079B970u);
    R(4) = 0x80930000u;
    LFS(0, F_0);
    R(4) = 17;
    NV_R(31, R(3));
    STFS(R(3) + 1264, 0);
    R(3) = R(3) + MCS_LAYOUT;
    BL(0x8079B99Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + 500);
        R(3) = gm_u32(R(3) + 680);
        LFS(0, R(3) + 8);
        STFS(R(31) + 1264, 0);
    } else {
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 18;
        BL(0x8079B9C4u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(31) + 500);
            R(3) = gm_u32(R(3) + 720);
            LFS(0, R(3) + 8);
            STFS(R(31) + 1264, 0);
        }
    }
    R(0) = gm_u8(R(31) + 1299);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 17;
        BL(0x8079B9F4u, hle_fn_800C9490);
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 11;
        R(5) = 0;
        BL(0x8079BA04u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 13;
        R(5) = 0;
        BL(0x8079BA14u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = gm_u8(R(31) + 1300);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 18;
        BL(0x8079BA2Cu, hle_fn_800C9490);
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 12;
        R(5) = 0;
        BL(0x8079BA3Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 14;
        R(5) = 0;
        BL(0x8079BA4Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
}

/* 0x8079BA60: dMultiCourseSelect_c::executeState_CrossMarkToReturnArrow (its StateID's, sinit) */
static void mcs_executeState_CrossMarkToReturnArrow(GM_CTX) {
    I2_FN(0x8079BA60u);
    R(4) = 11;
    NV_R(31, R(3));
    R(3) = R(3) + MCS_LAYOUT;
    BL(0x8079BA80u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 13;
        BL(0x8079BA94u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31) + MCS_LAYOUT;
            R(4) = 12;
            BL(0x8079BAA8u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31) + MCS_LAYOUT;
                R(4) = 14;
                BL(0x8079BABCu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(31) + MCS_STATE);
                    R(3) = R(31) + MCS_STATE;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = MCS_SID_CHANGEANIMEENDWAIT;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8079BAE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x8079BB00: dMultiCourseSelect_c::finalizeState_CrossMarkToReturnArrow (its StateID's, sinit) */
static void mcs_finalizeState_CrossMarkToReturnArrow(GM_CTX) {
    I2_FN(0x8079BB00u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1299);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 15;
        R(3) = R(3) + 112;
        BL(0x8079BB30u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        NV_R(31, gm_u32(R(30) + 500));
        LFS(1, R(30) + 1264);
        { uint32_t ea_ = R(31) + 600; R(3) = ld32(base, ea_); R(31) = ea_; }
        BL(0x8079BB40u, hle_fn_801637D0);
        R(3) = R(31);
        BL(0x8079BB48u, hle_fn_801644D0);
    }
    R(0) = gm_u8(R(30) + 1300);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + MCS_LAYOUT;
        R(4) = 16;
        BL(0x8079BB60u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        NV_R(31, gm_u32(R(30) + 500));
        LFS(1, R(30) + 1264);
        { uint32_t ea_ = R(31) + 640; R(3) = ld32(base, ea_); R(31) = ea_; }
        BL(0x8079BB70u, hle_fn_801637D0);
        R(3) = R(31);
        BL(0x8079BB78u, hle_fn_801644D0);
    }
}

/* 0x8079BB90: dMultiCourseSelect_c::initializeState_WorldSelectArrowAnimeEndWait (its StateID's, sinit) */
static void mcs_initializeState_WorldSelectArrowAnimeEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 1084);
    if (CMPS(R(0), 1) == 0) {
        R(4) = 22;
        R(5) = 0;
        R(3) = R(3) + 112;
        hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
    }
    R(4) = 21;
    R(5) = 0;
    R(3) = R(3) + 112;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x8079BBC0: dMultiCourseSelect_c::executeState_WorldSelectArrowAnimeEndWait (its StateID's, sinit) */
static void mcs_executeState_WorldSelectArrowAnimeEndWait(GM_CTX) {
    I2_FN(0x8079BBC0u);
    R(4) = 22;
    NV_R(31, R(3));
    R(3) = R(3) + MCS_LAYOUT;
    BL(0x8079BBE0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 21;
        BL(0x8079BBF4u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + MCS_STATE);
            R(3) = R(31) + MCS_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = MCS_SID_NEXTPAGESCROLL;
            ctx->ctr = R(12);
            { ctx->lr = 0x8079BC1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x8079BC30: dMultiCourseSelect_c::finalizeState_WorldSelectArrowAnimeEndWait (its StateID's, sinit) */
static void mcs_finalizeState_WorldSelectArrowAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8079BC40: dMultiCourseSelect_c::initializeState_NextPageBeforeButtonReturn (its StateID's, sinit) */
static void mcs_initializeState_NextPageBeforeButtonReturn(GM_CTX) {
    I2_FN(0x8079BC40u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1084);
    if (CMPS(R(0), 1) == 0) {
        R(4) = 20;
        R(5) = 0;
        R(3) = R(3) + 112;
        BL(0x8079BC70u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(4) = 19;
        R(5) = 0;
        R(3) = R(3) + 112;
        BL(0x8079BC84u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = gm_u32(R(31) + 1272);
    R(4) = 3;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    R(3) = gm_u32(R(3) + 732);
    gm_set_u32(R(3) + 652, R(4));
}

/* 0x8079BCB0: dMultiCourseSelect_c::executeState_NextPageBeforeButtonReturn (its StateID's, sinit) */
static void mcs_executeState_NextPageBeforeButtonReturn(GM_CTX) {
    I2_FN(0x8079BCB0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1084);
    R(4) = gm_u32(R(3) + 1268);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    R(0) = R(4) - 4;
    if (CR_BIT(ctx, 2)) {
        R(0) = R(4) + 4;
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 732);
    R(0) = gm_u8(R(4) + 659);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 20;
        R(3) = R(3) + 112;
        BL(0x8079BD00u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31) + MCS_LAYOUT;
            R(4) = 19;
            BL(0x8079BD14u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(31) + MCS_STATE);
                R(3) = R(31) + MCS_STATE;
                R(12) = gm_u32(R(12) + 24);
                R(4) = MCS_SID_NEXTPAGESCROLL;
                ctx->ctr = R(12);
                { ctx->lr = 0x8079BD3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x8079BD50: dMultiCourseSelect_c::finalizeState_NextPageBeforeButtonReturn (its StateID's, sinit) */
static void mcs_finalizeState_NextPageBeforeButtonReturn(GM_CTX) {
    R(0) = -1;
    gm_set_u32(R(3) + 1272, R(0));
}

/* 0x8079BD60: dMultiCourseSelect_c::initializeState_NextPageScroll (its StateID's, sinit) */
static void mcs_initializeState_NextPageScroll(GM_CTX) {
    I2_FN(0x8079BD60u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1084);
    if (CMPS(R(0), 1) == 0) {
        R(4) = 28;
        R(5) = 0;
        R(3) = R(3) + 112;
        BL(0x8079BD90u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(31);
        R(4) = 2;
        BL(0x8079BD9Cu, hle_fn_2_2C3C0);
    }
    R(0) = gm_u32(R(31) + 1084);
    if (CMPS(R(0), 2) == 0) {
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 27;
        R(5) = 0;
        BL(0x8079BDB8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(31);
        R(4) = 0;
        BL(0x8079BDC4u, hle_fn_2_2C3C0);
    }
    R(3) = R(31);
    R(4) = 10;
    R(5) = 20;
    BL(0x8079BDD4u, hle_fn_2_2C710);
    R(3) = 0x80430000u;
    R(4) = 125;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x8079BDE8u, hle_startSystemSe__11SndAudioMgrFUiUl);
}

/* 0x8079BE00: dMultiCourseSelect_c::executeState_NextPageScroll (its StateID's, sinit) */
static void mcs_executeState_NextPageScroll(GM_CTX) {
    I2_FN(0x8079BE00u);
    R(4) = 28;
    NV_R(31, MCS_BSS_3E80);
    NV_R(30, R(3));
    R(3) = R(3) + MCS_LAYOUT;
    BL(0x8079BE2Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(3) = R(30) + MCS_LAYOUT;
    R(4) = 27;
    BL(0x8079BE40u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(0) = gm_u8(R(30) + 1299);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(30) + 1300);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(30) + 1280);
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(0), 10) != 0) {
                    R(0) = gm_u8(R(30) + 1312);
                    if (CMPS(R(0), 0) != 0) {
                        R(12) = gm_u32(R(30) + MCS_STATE);
                        R(3) = R(30) + MCS_STATE;
                        R(4) = R(31) + 624;
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8079BE9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        return;
                    }
                    R(12) = gm_u32(R(30) + MCS_STATE);
                    R(3) = R(30) + MCS_STATE;
                    R(4) = R(31) + 304;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8079BEB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
        }
    }
    R(12) = gm_u32(R(30) + MCS_STATE);
    R(3) = R(30) + MCS_STATE;
    R(4) = R(31) + 240;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8079BED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8079BEF0: dMultiCourseSelect_c::finalizeState_NextPageScroll (its StateID's, sinit) */
static void mcs_finalizeState_NextPageScroll(GM_CTX) {
    I2_FN(0x8079BEF0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1084);
    if (CMPS(R(0), 1) == 0) {
        R(4) = 28;
        R(5) = 0;
        R(3) = R(3) + 112;
        BL(0x8079BF20u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = gm_u32(R(31) + 1084);
    if (CMPS(R(0), 2) == 0) {
        R(3) = R(31) + MCS_LAYOUT;
        R(4) = 27;
        R(5) = 0;
        BL(0x8079BF3Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = 0;
    gm_set_u32(R(31) + 1084, R(0));
    R(3) = R(31);
    R(4) = 1;
    BL(0x8079BF50u, hle_fn_2_2C3C0);
    R(3) = R(31);
    R(4) = 0;
    R(5) = 10;
    BL(0x8079BF60u, hle_fn_2_2C710);
    R(6) = gm_u32(R(31) + 1268);
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(5) = R(31) + R(0);
    for (;;) {
        R(3) = gm_u32(R(5) + 772);
        R(4) = gm_u32(R(3) + 584);
        R(3) = gm_u32(R(3) + 588);
        R(4) = gm_u8(R(4) + 187);
        R(0) = gm_u8(R(3) + 187);
        R(3) = R(4) & 0x1u;
        R(0) = R(0) & 0x1u;
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(5) = R(5) - 4;
        R(6) = R(6) - 1;
    }
    gm_set_u32(R(31) + 1268, R(6));
}

/* 0x8079BFC0: dMultiCourseSelect_c::initializeState_HitAnimeEndWait (its StateID's, sinit) */
static void mcs_initializeState_HitAnimeEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 1268);
    R(4) = 0;
    gm_set_u8(R(3) + 1294, (uint8_t)R(4));
    R(4) = 2;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 732);
    gm_set_u32(R(3) + 652, R(4));
}

/* 0x8079BFF0: dMultiCourseSelect_c::executeState_HitAnimeEndWait (its StateID's, sinit) */
static void mcs_executeState_HitAnimeEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 1268);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 732);
    R(0) = gm_u8(R(4) + 659);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + MCS_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MCS_SID_NEXTSCENEWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079C024: (empty; no StateID or vtable here refers to it) (by use) */
static void mcs_noop_9c024(GM_CTX) {
    return;
}

/* 0x8079C030: dMultiCourseSelect_c::finalizeState_HitAnimeEndWait (its StateID's, sinit) */
static void mcs_finalizeState_HitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8079C040: dMultiCourseSelect_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void mcs_initializeState_ExitAnimeEndWait(GM_CTX) {
    R(4) = 29;
    R(5) = 0;
    R(3) = R(3) + MCS_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x8079C050: dMultiCourseSelect_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void mcs_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8079C050u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MCS_LAYOUT;
    BL(0x8079C070u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 1293, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 732);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 736);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 740);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 744);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 748);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 752);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 756);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 760);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 764);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 768);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 772);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 776);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 780);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 784);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 788);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 792);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 796);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 800);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 804);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 808);
        gm_set_u8(R(3) + 657, (uint8_t)R(0));
    }
}

/* 0x8079C140: dMultiCourseSelect_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void mcs_finalizeState_ExitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8079C150: dMultiCourseSelect_c::initializeState_NextSceneWait (its StateID's, sinit) */
static void mcs_initializeState_NextSceneWait(GM_CTX) {
    I2_FN(0x8079C150u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(5) = gm_u32(INFO_P);
    R(0) = gm_u32(R(3) + 1280);
    gm_set_u32(R(5) + 996, R(0));
    R(0) = gm_u32(R(3) + 1268);
    gm_set_u32(R(5) + 1000, R(0));
    R(0) = gm_u32(R(3) + 1280);
    if (CMPS(R(0), 10) == 0) {
        NV_R(30, gm_u32(R(4) - 24708));
        R(4) = sp + 9;
        R(6) = gm_u32(R(3) + 1268);
        R(5) = sp + 8;
        BL(0x8079C1A0u, hle_fn_2_2ECA0);
        R(3) = 0x80430000u;
        R(4) = gm_u32(R(31) + 1280);
        R(0) = gm_u32(DINFO_C_MGAMEFLAG);
        R(3) = ((int32_t)R(4) * 10);
        R(4) = gm_u32(R(31) + 1268);
        R(0) = R(0) & 0x40u;
        CR0(ctx, R(0));
        R(0) = R(4) + R(3);
        if (!CR_BIT(ctx, 2)) {
            R(3) = rotl32(R(0), 3) & 0xFFFFFFF8u;
            R(0) = gm_u8(sp + 9);
            R(3) = R(30) + R(3);
            gm_set_u8(R(3) + 1024, (uint8_t)R(0));
            R(0) = gm_u8(sp + 8);
            gm_set_u8(R(3) + 1025, (uint8_t)R(0));
        } else {
            R(3) = rotl32(R(0), 3) & 0xFFFFFFF8u;
            R(0) = gm_u8(sp + 9);
            R(3) = R(30) + R(3);
            gm_set_u8(R(3) + 1904, (uint8_t)R(0));
            R(0) = gm_u8(sp + 8);
            gm_set_u8(R(3) + 1905, (uint8_t)R(0));
        }
    }
    R(0) = 1;
    gm_set_u8(R(31) + 1295, (uint8_t)R(0));
}

/* 0x8079C220: dMultiCourseSelect_c::executeState_NextSceneWait (its StateID's, sinit) */
static void mcs_executeState_NextSceneWait(GM_CTX) {
    return;
}

/* 0x8079C230: dMultiCourseSelect_c::finalizeState_NextSceneWait (its StateID's, sinit) */
static void mcs_finalizeState_NextSceneWait(GM_CTX) {
    return;
}

/* 0x8079C240: dMultiCourseSelect_c::initializeState_PauseWait (its StateID's, sinit) */
static void mcs_initializeState_PauseWait(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1296, (uint8_t)R(0));
    R(0) = 4;
    R(4) = gm_u32(R(3) + 732);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 736);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 740);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 744);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 748);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 752);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 756);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 760);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 764);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 768);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 772);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 776);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 780);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 784);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 788);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 792);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 796);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 800);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 804);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 808);
    gm_set_u32(R(4) + 652, R(0));
}

/* 0x8079C2F0: dMultiCourseSelect_c::executeState_PauseWait (its StateID's, sinit) */
static void mcs_executeState_PauseWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 1297);
    R(5) = MCS_BSS_3E80;
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 812; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(5) + 1008;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    R(0) = gm_u8(R(3) + 1296);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = -1;
    gm_set_u32(R(3) + 1272, R(0));
    R(0) = 5;
    R(4) = gm_u32(R(3) + 732);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 736);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 740);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 744);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 748);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 752);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 756);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 760);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 764);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 768);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 772);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 776);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 780);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 784);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 788);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 792);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 796);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 800);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 804);
    gm_set_u32(R(4) + 652, R(0));
    R(4) = gm_u32(R(3) + 808);
    gm_set_u32(R(4) + 652, R(0));
    R(0) = gm_u8(R(3) + 1312);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 812; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(5) + 560;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    { uint32_t ea_ = R(3) + 812; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(5) + 368;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079C404: (empty; no StateID or vtable here refers to it) (by use) */
static void mcs_noop_9c404(GM_CTX) {
    return;
}

/* 0x8079C410: dMultiCourseSelect_c::finalizeState_PauseWait (its StateID's, sinit) */
static void mcs_finalizeState_PauseWait(GM_CTX) {
    return;
}

/* 0x8079C420: (this, i): byte i of the rodata table 0x80935180 (by use) */
static void mcs_byteAt(GM_CTX) {
    R(3) = MCS_RO_5180;
    R(3) = gm_u8(R(3) + R(4));
}

/* 0x8079C430: (this, w, c): byte w x 10 + c of the rodata table 0x8093518C (by use) */
static void mcs_courseByte(GM_CTX) {
    R(0) = ((int32_t)R(4) * 10);
    R(3) = MCS_RO_518C;
    R(0) = R(5) + R(0);
    R(3) = gm_u8(R(3) + R(0));
}

/* 0x8079C450: (this, &w, &c, i): entry i's world and course - from the rodata pairs 0x809351E8 (0x809351FC when 0x8042A080 & 0x20) in the first mode, else from mcs_byteAt / mcs_courseByte (by use) */
static void mcs_worldCourse(GM_CTX) {
    I2_FN(0x8079C450u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    cr_cmp_s(ctx, 0, (int32_t)R(6), 10);
    NV_R(31, gm_u32(R(3) + 1280));
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    if (!CR_BIT(ctx, 0)) {
        NV_R(30, R(6) - 10);
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0x80430000u;
        NV_R(30, rotl32(R(30), 1) & 0xFFFFFFFEu);
        R(0) = gm_u32(DINFO_C_MGAMEFLAG);
        R(0) = R(0) & 0x20u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = MCS_RO_51E8;
            R(0) = gm_u8(R(3) + R(30));
            R(3) = R(30) + R(3);
            gm_set_u8(R(4) + 0, (uint8_t)R(0));
            R(0) = gm_u8(R(3) + 1);
            gm_set_u8(R(5) + 0, (uint8_t)R(0));
            R(11) = sp + 32;
            return;
        }
        R(3) = MCS_RO_51FC;
        R(0) = gm_u8(R(3) + R(30));
        R(3) = R(30) + R(3);
        gm_set_u8(R(4) + 0, (uint8_t)R(0));
        R(0) = gm_u8(R(3) + 1);
        gm_set_u8(R(5) + 0, (uint8_t)R(0));
        R(11) = sp + 32;
        return;
    }
    if (CMPS(R(31), 10) == 0) {
        R(0) = rotl32(R(30), 4) & 0xFFFFFFF0u;
        R(3) = R(3) + R(0);
        R(0) = gm_u32(R(3) + 1088);
        gm_set_u8(R(4) + 0, (uint8_t)R(0));
        R(0) = gm_u32(R(3) + 1092);
        gm_set_u8(R(5) + 0, (uint8_t)R(0));
        R(11) = sp + 32;
        return;
    }
    R(3) = R(27);
    R(4) = R(31) - 1;
    BL(0x8079C510u, hle_fn_2_2EC70);
    gm_set_u8(R(28) + 0, (uint8_t)R(3));
    R(3) = R(27);
    R(5) = R(30);
    R(4) = R(31) - 1;
    BL(0x8079C524u, hle_fn_2_2EC80);
    gm_set_u8(R(29) + 0, (uint8_t)R(3));
    R(11) = sp + 32;
}

/* 0x8079C540: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80949BE0 + 0x5C) */
static void mcs_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079C550: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80949BE0 + 0x64) */
static void mcs_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079C560: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void mcs_stateFct_build(GM_CTX) {
    I2_FN(0x8079C560u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8079C590u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8079C5C0: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void mcs_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8079C5D0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void mcs_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079C5F0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void mcs_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079C610: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void mcs_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079C630: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80949BE0 + 0x6C) */
static void mcs_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079C640: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80949BE0 + 0x70) */
static void mcs_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079C650: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80949BE0 + 0x74) */
static void mcs_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079C660: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80949BE0 + 0x78) */
static void mcs_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079C670: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80949BE0 + 0x7C) */
static void mcs_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079C710: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void mcs_sinit(GM_CTX) {
    I2_FN(0x8079C710u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 688;
    NV_R(29, MCS_PROFILE);
    R(3) = R(29) + 2272;
    NV_R(27, gm_u32(R(29) + 2272));
    R(6) = R(29) + 2284;
    R(5) = R(29) + 2296;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, MCS_BSS_3E80);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 2920;
    R(10) = gm_u32(R(29) + 2284);
    R(3) = R(28) + 48;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2296);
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
    BL(0x8079C794u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 48;
    NV_R(27, gm_u32(sp + 644));
    NV_R(30, MCS_DATA_A350);
    R(12) = gm_u32(sp + 648);
    NV_R(31, 0x807A0000u);
    R(11) = gm_u32(sp + 652);
    R(4) = R(31) - 11120;
    R(10) = gm_u32(sp + 632);
    R(5) = R(28) + 32;
    R(9) = gm_u32(sp + 636);
    R(8) = gm_u32(sp + 640);
    R(7) = gm_u32(sp + 620);
    R(6) = gm_u32(sp + 624);
    R(0) = gm_u32(sp + 628);
    gm_set_u32(R(28) + 48, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079C7FCu, __register_global_object_8076D820);
    R(3) = R(29) + 2308;
    R(6) = R(29) + 2320;
    R(5) = R(29) + 2332;
    NV_R(27, gm_u32(R(29) + 2308));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2960;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 112;
    R(10) = gm_u32(R(29) + 2320);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2332);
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
    BL(0x8079C85Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 112;
    NV_R(27, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 616);
    R(5) = R(28) + 96;
    R(10) = gm_u32(sp + 596);
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
    gm_set_u32(R(28) + 112, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079C8B8u, __register_global_object_8076D820);
    R(3) = R(29) + 2344;
    R(6) = R(29) + 2356;
    R(5) = R(29) + 2368;
    NV_R(27, gm_u32(R(29) + 2344));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3008;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 176;
    R(10) = gm_u32(R(29) + 2356);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2368);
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
    BL(0x8079C918u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 176;
    NV_R(27, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 580);
    R(5) = R(28) + 160;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
    gm_set_u32(R(28) + 176, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079C974u, __register_global_object_8076D820);
    R(3) = R(29) + 2380;
    R(6) = R(29) + 2392;
    R(5) = R(29) + 2404;
    NV_R(27, gm_u32(R(29) + 2380));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3060;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 240;
    R(10) = gm_u32(R(29) + 2392);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2404);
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
    BL(0x8079C9D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 240;
    NV_R(27, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 544);
    R(5) = R(28) + 224;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
    gm_set_u32(R(28) + 240, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079CA30u, __register_global_object_8076D820);
    R(3) = R(29) + 2416;
    R(6) = R(29) + 2428;
    R(5) = R(29) + 2440;
    NV_R(27, gm_u32(R(29) + 2416));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3120;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 304;
    R(10) = gm_u32(R(29) + 2428);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2440);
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
    BL(0x8079CA90u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 304;
    NV_R(27, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 508);
    R(5) = R(28) + 288;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(R(28) + 304, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079CAECu, __register_global_object_8076D820);
    R(3) = R(29) + 2452;
    R(6) = R(29) + 2464;
    R(5) = R(29) + 2476;
    NV_R(27, gm_u32(R(29) + 2452));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3172;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 368;
    R(10) = gm_u32(R(29) + 2464);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2476);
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
    BL(0x8079CB4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 368;
    NV_R(27, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 472);
    R(5) = R(28) + 352;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(R(28) + 368, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079CBA8u, __register_global_object_8076D820);
    R(3) = R(29) + 2488;
    R(6) = R(29) + 2500;
    R(5) = R(29) + 2512;
    NV_R(27, gm_u32(R(29) + 2488));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3216;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 432;
    R(10) = gm_u32(R(29) + 2500);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2512);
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
    BL(0x8079CC08u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 432;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 436);
    R(5) = R(28) + 416;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32(R(28) + 432, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079CC64u, __register_global_object_8076D820);
    R(3) = R(29) + 2524;
    R(6) = R(29) + 2536;
    R(5) = R(29) + 2548;
    NV_R(27, gm_u32(R(29) + 2524));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3264;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 496;
    R(10) = gm_u32(R(29) + 2536);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2548);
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
    BL(0x8079CCC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 496;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 400);
    R(5) = R(28) + 480;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(28) + 496, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079CD20u, __register_global_object_8076D820);
    R(3) = R(29) + 2560;
    R(6) = R(29) + 2572;
    R(5) = R(29) + 2584;
    NV_R(27, gm_u32(R(29) + 2560));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3324;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 560;
    R(10) = gm_u32(R(29) + 2572);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2584);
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
    BL(0x8079CD80u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 560;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 364);
    R(5) = R(28) + 544;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(28) + 560, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079CDDCu, __register_global_object_8076D820);
    R(3) = R(29) + 2596;
    R(6) = R(29) + 2608;
    R(5) = R(29) + 2620;
    NV_R(27, gm_u32(R(29) + 2596));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3368;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 624;
    R(10) = gm_u32(R(29) + 2608);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2620);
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
    BL(0x8079CE3Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 624;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 608;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(28) + 624, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079CE98u, __register_global_object_8076D820);
    R(3) = R(29) + 2632;
    R(6) = R(29) + 2644;
    R(5) = R(29) + 2656;
    NV_R(27, gm_u32(R(29) + 2632));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3420;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 688;
    R(10) = gm_u32(R(29) + 2644);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2656);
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
    BL(0x8079CEF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 688;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 672;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(28) + 688, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079CF54u, __register_global_object_8076D820);
    R(3) = R(29) + 2668;
    R(6) = R(29) + 2680;
    R(5) = R(29) + 2692;
    NV_R(27, gm_u32(R(29) + 2668));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3476;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 752;
    R(10) = gm_u32(R(29) + 2680);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2692);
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
    BL(0x8079CFB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 752;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 736;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(28) + 752, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079D010u, __register_global_object_8076D820);
    R(3) = R(29) + 2704;
    R(6) = R(29) + 2716;
    R(5) = R(29) + 2728;
    NV_R(27, gm_u32(R(29) + 2704));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3536;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 816;
    R(10) = gm_u32(R(29) + 2716);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2728);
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
    BL(0x8079D070u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 816;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 800;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 816, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079D0CCu, __register_global_object_8076D820);
    R(3) = R(29) + 2740;
    R(6) = R(29) + 2752;
    R(5) = R(29) + 2764;
    NV_R(27, gm_u32(R(29) + 2740));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3596;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 880;
    R(10) = gm_u32(R(29) + 2752);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2764);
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
    BL(0x8079D12Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 880;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 864;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 880, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079D188u, __register_global_object_8076D820);
    R(3) = R(29) + 2776;
    R(6) = R(29) + 2788;
    R(5) = R(29) + 2800;
    NV_R(27, gm_u32(R(29) + 2776));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3644;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 944;
    R(10) = gm_u32(R(29) + 2788);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2800);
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
    BL(0x8079D1E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 944;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 928;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 944, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079D244u, __register_global_object_8076D820);
    R(3) = R(29) + 2812;
    R(6) = R(29) + 2824;
    R(5) = R(29) + 2836;
    NV_R(27, gm_u32(R(29) + 2812));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3692;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1008;
    R(10) = gm_u32(R(29) + 2824);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2836);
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
    BL(0x8079D2A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1008;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 992;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 1008, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079D300u, __register_global_object_8076D820);
    R(3) = R(29) + 2848;
    R(6) = R(29) + 2860;
    R(5) = R(29) + 2872;
    NV_R(27, gm_u32(R(29) + 2848));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3740;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1072;
    R(10) = gm_u32(R(29) + 2860);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2872);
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
    BL(0x8079D360u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1072;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 11120;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 1056;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 1072, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079D3BCu, __register_global_object_8076D820);
    R(3) = R(29) + 2884;
    R(6) = R(29) + 2896;
    R(5) = R(29) + 2908;
    NV_R(27, gm_u32(R(29) + 2884));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3784;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1136;
    R(10) = gm_u32(R(29) + 2896);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2908);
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
    BL(0x8079D41Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1136;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 11120;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 1120;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 1136, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079D478u, __register_global_object_8076D820);
    R(11) = sp + 688;
}

/* 0x8079D580: the profile's build (MULTI_COURSE_SELECT_CONTENTS): new dMultiCourseSelectContents_c */
static void mcc_build(GM_CTX) {
    I2_FN(0x8079D580u);
    R(3) = 692;
    BL(0x8079D594u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8079D5A0u, hle_fn_2_2FE00);
    }
}

/* 0x8079D5B0: dMultiCourseSelectContents_c::dMultiCourseSelectContents_c (by use: the build's constructor, the vtable 0x8094ACE0) */
static void mcc_ctor(GM_CTX) {
    I2_FN(0x8079D5B0u);
    NV_R(30, R(3));
    BL(0x8079D5CCu, hle___ct__7dBase_cFv);
    R(3) = R(30) + MCC_LAYOUT;
    R(4) = MCC_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x8079D5E0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = MCC_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = MCC_STATE_FCT_VT;
    R(7) = MCC_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + MCC_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + MCC_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = MCC_SID_DISPWAIT;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x8079D634u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = MCC_VTABLE2;
    gm_set_u32(R(30) + MCC_STATE, R(3));
    R(0) = R(0) & 0x1Fu;
    gm_set_u8(R(30) + 656, (uint8_t)R(31));
    R(3) = R(30);
    gm_set_u32(R(30) + 664, R(0));
}

/* 0x8079D670: sFState_c<dMultiCourseSelectContents_c>'s destructor (this, flags; vtable 0x8094ADA8) (by use) */
static void mcc_state_dtor(GM_CTX) {
    I2_FN(0x8079D670u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8079D698u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8079D6B0: sFStateFct_c<dMultiCourseSelectContents_c>'s destructor (this, flags; vtable 0x8094AD90) (by use) */
static void mcc_stateFct_dtor(GM_CTX) {
    I2_FN(0x8079D6B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8079D6D8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8079D6F0: dStateMgr_c<dMultiCourseSelectContents_c>'s destructor (this, flags; vtable 0x8094AD60) (by use) */
static void mcc_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8079D6F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8079D724u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8079D734u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8079D750: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void mcc_sw_dtor(GM_CTX) {
    I2_FN(0x8079D750u);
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
            BL(0x8079D788u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8079D798u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x8079D7C0: dMultiCourseSelectContents_c::dtor (vtable 0x8094ACE0 + 0x48) */
static void mcc_dtor(GM_CTX) {
    I2_FN(0x8079D7C0u);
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
                BL(0x8079D800u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + MCC_LAYOUT;
    R(4) = -1;
    BL(0x8079D80Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8079D818u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8079D828u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8079D850: dMultiCourseSelectContents_c::create (vtable 0x8094ACE0 + 0x8) */
static void mcc_create(GM_CTX) {
    I2_FN(0x8079D850u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, MCC_RO_5210);
    R(0) = gm_u8(R(3) + 656);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8079D88Cu, hle_fn_2_30270);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 604);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    }
    R(7) = gm_u32(R(31) + 580);
    R(5) = 12;
    R(4) = 1;
    R(3) = 0;
    R(6) = gm_u8(R(7) + 187);
    R(0) = 11;
    R(6) = R(6) & 0xFEu;
    R(6) = R(6) | 0x1u;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    gm_set_u8(R(31) + 124, (uint8_t)R(5));
    gm_set_u8(R(31) + 656, (uint8_t)R(4));
    gm_set_u8(R(31) + 657, (uint8_t)R(3));
    gm_set_u32(R(31) + 668, R(0));
    gm_set_u32(R(31) + 672, R(3));
    gm_set_u32(R(31) + 684, R(3));
    gm_set_u32(R(31) + 688, R(3));
    gm_set_u32(R(31) + 676, R(3));
    BL(0x8079D904u, hle_getMesRes__10dMessage_cFv);
    R(4) = gm_u32(R(31) + 664);
    NV_R(29, R(3));
    LFS(1, R(30) + 4);
    R(3) = gm_u32(R(31) + 580);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 10);
    LFS(2, R(30) + 0);
    STFS(R(3) + 44, 1);
    LFS(0, R(30) + 8);
    STFS(R(3) + 48, 1);
    STFS(R(3) + 52, 0);
    R(3) = gm_u32(R(31) + 580);
    STFS(sp + 8, 2);
    STFS(R(3) + 68, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    STFS(R(3) + 72, 2);
    if (!CR_BIT(ctx, 0)) {
        R(4) = R(4) - 10;
    }
    R(6) = gm_u32(R(31) + 612);
    R(3) = R(31);
    R(4) = R(4) + 1;
    R(5) = 42;
    BL(0x8079D968u, hle_fn_2_30470);
    R(3) = gm_u32(R(31) + 624);
    R(4) = R(29);
    R(5) = 50;
    R(6) = 41;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8079D984u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(31) + 636);
    R(4) = R(29);
    R(5) = 50;
    R(6) = 50;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8079D9A0u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(31) + 640);
    R(4) = R(29);
    R(5) = 50;
    R(6) = 51;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8079D9BCu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 636);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 640);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    }
    R(12) = gm_u32(R(31) + 120);
    R(3) = R(31) + MCC_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8079DA00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8079DA20: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void mcc_initLayout(GM_CTX) {
    I2_FN(0x8079DA20u);
    NV_R(31, MCC_PROFILE);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 244);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 120);
        R(4) = R(31) + 696;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        R(3) = R(3) + 112;
        { ctx->lr = 0x8079DA70u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + MCC_LAYOUT;
        R(4) = R(31) + 280;
        R(5) = 6;
        BL(0x8079DA80u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + MCC_LAYOUT;
        R(4) = R(31) + 344;
        R(6) = 6;
        R(5) = MCC_RO_5220;
        BL(0x8079DA98u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + MCC_LAYOUT;
        BL(0x8079DAA0u, hle_CBGetBytesAvailableForRead);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + MCC_LAYOUT;
        R(4) = R(31) + 468;
        R(5) = R(30) + 584;
        R(6) = 7;
        BL(0x8079DAB8u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + MCC_LAYOUT;
        R(4) = R(31) + 624;
        R(5) = R(30) + 612;
        R(6) = 8;
        BL(0x8079DACCu, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = R(30) + MCC_LAYOUT;
        R(4) = R(31) + 688;
        R(5) = R(30) + 644;
        R(6) = 2;
        BL(0x8079DAE0u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = 1;
    }
}

/* 0x8079DB00: dMultiCourseSelectContents_c::preExecute (vtable 0x8094ACE0 + 0x24) */
static void mcc_preExecute(GM_CTX) {
    I2_FN(0x8079DB00u);
    BL(0x8079DB10u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8079DB24u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8079DB40: dMultiCourseSelectContents_c::execute (vtable 0x8094ACE0 + 0x20) */
static void mcc_execute(GM_CTX) {
    I2_FN(0x8079DB40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 656);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 657);
        if (CMPS(R(0), 0) != 0) {
            BL(0x8079DB70u, hle_fn_2_30CF0);
            R(12) = gm_u32(R(31) + MCC_STATE);
            R(3) = R(31) + MCC_STATE;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8079DB84u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x8079DB8Cu, hle_fn_2_30730);
            R(3) = R(31) + MCC_LAYOUT;
            BL(0x8079DB94u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + MCC_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8079DBA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8079DBC0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094ACE0 + 0x60) */
static void mcc_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079DBD0: dMultiCourseSelectContents_c::draw (vtable 0x8094ACE0 + 0x2C) */
static void mcc_draw(GM_CTX) {
    I2_FN(0x8079DBD0u);
    R(0) = gm_u8(R(3) + 656);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 657);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x8079DBFCu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x8079DC10: dMultiCourseSelectContents_c::doDelete (vtable 0x8094ACE0 + 0x14) */
static void mcc_doDelete(GM_CTX) {
    R(3) = R(3) + MCC_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8079DC20: (this, id, group, box): a message into a text box (dMessage_c::getMesRes, WriteBMGToTextBox) (by use) */
static void mcc_writeMessage(GM_CTX) {
    I2_FN(0x8079DC20u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(4));
    BL(0x8079DC4Cu, hle_getMesRes__10dMessage_cFv);
    R(4) = 0x66660000u;
    NV_R(31, R(3));
    R(0) = R(28);
    R(6) = 1;
    R(4) = R(4) + 26215;
    for (;;) {
        if (CMPS(R(0), 10) < 0) break;
        GM_LOOP();
        R(0) = (((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32);
        R(6) = R(6) + 1;
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (v_ >> 2); }
        R(3) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(0) + R(3);
    }
    R(3) = R(28);
    R(4) = sp + 8;
    R(5) = 16;
    R(7) = 0;
    BL(0x8079DC98u, hle_fn_800CDDB0);
    R(3) = R(30);
    R(4) = R(31);
    R(6) = R(29);
    R(8) = sp + 8;
    R(5) = 50;
    R(7) = 1;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8079DCB8u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
}

/* 0x8079DCE0: (this, id): the pane + 628 shown, + 632 hidden, then message id + 1 of group 42 into it (mcc_writeMessage) (by use) */
static void mcc_showNumber(GM_CTX) {
    R(6) = gm_u32(R(3) + 628);
    R(5) = 42;
    R(4) = R(4) + 1;
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    R(6) = gm_u32(R(3) + 632);
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    R(6) = gm_u32(R(3) + 628);
    hle_fn_2_30470(ctx, base); return;
}

/* 0x8079DD20: (this, id): the pane + 628 hidden, + 632 shown; returns id's message (the rodata table 0x80935238 by id - 20; 47 for 23 / 24 when + 668 is 8) (by use) */
static void mcc_showName(GM_CTX) {
    R(5) = gm_u32(R(3) + 628);
    R(0) = R(4) - 23;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(0) = gm_u8(R(5) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(0));
    R(5) = gm_u32(R(3) + 632);
    R(0) = gm_u8(R(5) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(0));
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(3) + 668);
        if (CMPS(R(0), 8) == 0) {
            R(3) = 47;
            return;
        }
    }
    R(0) = R(4) - 20;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = MCC_RO_5238;
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x8079DD80: the card's texts for its course (+ 612 .., mcc_showNumber / mcc_showName) (by use) */
static void mcc_dispTexts(GM_CTX) {
    I2_FN(0x8079DD80u);
    NV_R(31, R(3));
    BL(0x8079DD9Cu, hle_getMesRes__10dMessage_cFv);
    R(5) = gm_u32(R(31) + 664);
    NV_R(30, R(3));
    if (CMPS(R(5), 10) >= 0) {
        R(5) = R(5) - 10;
    }
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(3) = MCC_RO_5280;
    R(4) = gm_u32(R(3) + R(0));
    if (CMPS(R(4), 19) <= 0) {
        R(6) = gm_u32(R(31) + 628);
        R(4) = R(5) + 1;
        R(3) = R(31);
        R(5) = 42;
        R(0) = gm_u8(R(6) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(6) + 187, (uint8_t)R(0));
        R(6) = gm_u32(R(31) + 616);
        R(0) = gm_u8(R(6) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(6) + 187, (uint8_t)R(0));
        R(6) = gm_u32(R(31) + 628);
        BL(0x8079DE00u, hle_fn_2_30470);
    } else {
        R(5) = gm_u32(R(31) + 628);
        R(3) = R(31);
        R(0) = gm_u8(R(5) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(5) + 187, (uint8_t)R(0));
        R(5) = gm_u32(R(31) + 616);
        R(0) = gm_u8(R(5) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(5) + 187, (uint8_t)R(0));
        BL(0x8079DE30u, hle_fn_2_30570);
        R(6) = R(3);
        R(3) = gm_u32(R(31) + 616);
        R(4) = R(30);
        R(5) = 50;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8079DE4Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    }
    R(3) = gm_u32(R(31) + 612);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 620);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 624);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 628);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 632);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x8079DEC0: (this, i, j): word j of row i (40 bytes a row) of the data table 0x8094AAB0 (by use) */
static void mcc_tableAt(GM_CTX) {
    R(0) = ((int32_t)R(4) * 40);
    R(3) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = MCC_DATA_AAB0;
    R(0) = R(4) + R(0);
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x8079DEE0: probably the card set up for its course: the course picture (RetrieveFileFromArc, TexMap::ReplaceImage), its texts (mcc_dispTexts), its flags (mcc_setFlags) and animations (by use) */
static void mcc_setup(GM_CTX) {
    I2_FN(0x8079DEE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, MCC_PROFILE);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 672);
    R(0) = gm_u32(R(3) + 668);
    if (CMPS(R(0), R(4)) == 0) {
        return;
    }
    NV_R(30, gm_u32(R(3) + 664));
    gm_set_u32(R(3) + 668, R(4));
    if (CMPS(R(30), 10) >= 0) {
        NV_R(30, R(30) - 10);
    }
    R(0) = gm_u32(R(3) + 668);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_6 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 10) != 0) {
            R(4) = gm_u32(R(3) + 684);
            if (CMPS(R(4), 10) != 0) {
                R(5) = gm_u32(R(3) + 688);
                if (CMPS(R(5), 42) != 0) {
                    R(3) = R(29);
                    BL(0x8079DF5Cu, hle_fn_2_30710);
                    if (CMPS(R(3), 0) != 0) {
                        skip_6 = 1;
                    }
                }
            }
            if (!skip_6) {
                R(3) = gm_u32(R(29) + 584);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
                R(3) = gm_u32(R(29) + 588);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
                return;
            }
        }
    }
    R(0) = gm_u32(R(29) + 668);
    if (CMPS(R(0), 10) == 0) {
        R(0) = gm_u32(R(29) + 684);
        if (CMPS(R(0), 10) == 0) {
            R(3) = gm_u32(R(29) + 584);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(29) + 588);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            return;
        }
    }
    R(3) = sp + 8;
    R(4) = 0;
    R(5) = 100;
    BL(0x8079DFD8u, memset_800046B4);
    R(3) = sp + 8;
    R(4) = R(31) + 2312;
    R(5) = 99;
    BL(0x8079DFE8u, strncat_802E1A68);
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    int skip_5 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 668);
        if (CMPS(R(0), 0) == 0) {
            if (CMPS(R(30), 5) < 0) {
                R(7) = gm_u32(R(29) + 608);
                R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
                R(4) = R(31) + 2272;
                R(3) = sp + 8;
                R(6) = gm_u8(R(7) + 187);
                R(5) = 99;
                R(4) = gm_u32(R(4) + R(0));
                R(0) = R(6) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(7) + 187, (uint8_t)R(0));
                BL(0x8079E038u, strncat_802E1A68);
                skip_5 = 1;
            }
        }
    }
    if (!skip_5) {
        R(4) = gm_u32(R(29) + 608);
        R(3) = R(29);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(29) + 684);
        R(5) = gm_u32(R(29) + 688);
        BL(0x8079E05Cu, hle_fn_2_30710);
        R(4) = R(3);
        R(3) = sp + 8;
        R(5) = 99;
        BL(0x8079E06Cu, strncat_802E1A68);
    }
    R(3) = 0x80430000u;
    R(4) = R(31) + 2344;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = sp + 8;
    R(3) = R(3) + 4;
    BL(0x8079E084u, hle__Z19RetrieveFileFromArcPvPcS0_);
    NV_R(31, R(3));
    R(3) = gm_u32(R(29) + 588);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 104);
    ctx->ctr = R(12);
    { ctx->lr = 0x8079E09Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    BL(0x8079E0A0u, hle_fn_802B3300);
    R(4) = R(31);
    R(5) = 0;
    BL(0x8079E0ACu, hle_ReplaceImage__Q34nw4r3lyt6TexMapFP10TPLPaletteUl);
    R(4) = gm_u32(R(29) + 584);
    R(3) = 0x80430000u;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(29) + 588);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    int skip_7 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 668);
        if (CMPS(R(0), 0) == 0) {
            if (CMPS(R(30), 5) < 0) {
                R(3) = R(29);
                BL(0x8079E0FCu, hle_fn_2_305D0);
                skip_7 = 1;
            }
        }
    }
    if (!skip_7) {
        R(4) = gm_u32(R(29) + 612);
        R(3) = R(29);
        R(5) = 40;
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(29) + 616);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(29) + 620);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(29) + 624);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(29) + 684);
        R(6) = gm_u32(R(29) + 620);
        R(4) = R(4) + 1;
        BL(0x8079E160u, hle_fn_2_30470);
        R(3) = gm_u32(R(29) + 684);
        R(4) = gm_u32(R(29) + 688);
        BL(0x8079E16Cu, hle_fn_800B4F40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 20);
        NV_R(30, R(3));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(29);
            R(4) = R(30);
            BL(0x8079E184u, hle_fn_2_30530);
            skip_7 = 1;
        }
        if (!skip_7) {
            BL(0x8079E18Cu, hle_getMesRes__10dMessage_cFv);
            NV_R(31, R(3));
            R(3) = R(29);
            R(4) = R(30);
            BL(0x8079E19Cu, hle_fn_2_30570);
            R(6) = R(3);
            R(3) = gm_u32(R(29) + 632);
            R(4) = R(31);
            R(5) = 50;
            R(7) = 0;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x8079E1B8u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        }
    }
    R(4) = gm_u32(R(29) + 636);
    R(3) = R(29);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(29) + 640);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(29) + 596);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(29) + 600);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    BL(0x8079E200u, hle_fn_2_30B00);
    if (CMPS(R(3), 2) != 0) {
        if (CMPS(R(3), 4) != 0) {
            R(3) = R(29) + MCC_LAYOUT;
            R(4) = 5;
            R(5) = 0;
            BL(0x8079E290u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
            return;
        }
    }
    R(4) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(3), 2) == 0) {
            R(3) = gm_u32(R(29) + 596);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = R(29) + MCC_LAYOUT;
            R(4) = 5;
            R(5) = 1;
            BL(0x8079E27Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            return;
        }
        R(3) = gm_u32(R(29) + 600);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    } else {
        R(3) = gm_u32(R(29) + 600);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    }
    R(3) = R(29) + MCC_LAYOUT;
    R(4) = 5;
    R(5) = 1;
    BL(0x8079E27Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x8079E2B0: probably the card's flags (+ 1025 .. + 1089, 8 apart) and + 664 / + 668 from its course (by use) */
static void mcc_setFlags(GM_CTX) {
    R(7) = gm_u32(R(3) + 664);
    R(4) = 0x80430000u;
    R(5) = gm_u32(INFO_P);
    if (CMPS(R(7), 10) >= 0) {
        R(7) = R(7) - 10;
    }
    R(4) = 0x80430000u;
    R(6) = gm_u32(R(3) + 668);
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(3) = ((int32_t)R(6) * 10);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    R(7) = R(7) + R(3);
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(6), 0) != 0) {
            R(0) = rotl32(R(7), 3) & 0xFFFFFFF8u;
            R(4) = R(5) + R(0);
            R(3) = gm_u8(R(4) + 1904);
            R(4) = gm_u8(R(4) + 1905);
            R(0) = R(3) + 1;
            R(7) = ((int32_t)R(0) * 10);
            R(0) = rotl32(R(7), 3) & 0xFFFFFFF8u;
            R(3) = R(5) + R(0);
            R(0) = gm_u8(R(3) + 1905);
            if (CMPU(R(4), R(0)) != 0) {
                R(0) = gm_u8(R(3) + 1913);
                R(7) = R(7) + 1;
                if (CMPU(R(4), R(0)) != 0) {
                    R(0) = gm_u8(R(3) + 1921);
                    R(7) = R(7) + 1;
                    if (CMPU(R(4), R(0)) != 0) {
                        R(0) = gm_u8(R(3) + 1929);
                        R(7) = R(7) + 1;
                        if (CMPU(R(4), R(0)) != 0) {
                            R(0) = gm_u8(R(3) + 1937);
                            R(7) = R(7) + 1;
                            if (CMPU(R(4), R(0)) != 0) {
                                R(0) = gm_u8(R(3) + 1945);
                                R(7) = R(7) + 1;
                                if (CMPU(R(4), R(0)) != 0) {
                                    R(0) = gm_u8(R(3) + 1953);
                                    R(7) = R(7) + 1;
                                    if (CMPU(R(4), R(0)) != 0) {
                                        R(0) = gm_u8(R(3) + 1961);
                                        R(7) = R(7) + 1;
                                        if (CMPU(R(4), R(0)) != 0) {
                                            R(0) = gm_u8(R(3) + 1969);
                                            R(7) = R(7) + 1;
                                            if (CMPU(R(4), R(0)) != 0) {
                                                R(0) = gm_u8(R(3) + 1977);
                                                R(7) = R(7) + 1;
                                                if (CMPU(R(4), R(0)) != 0) {
                                                    R(7) = R(7) + 1;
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
        R(0) = rotl32(R(7), 3) & 0xFFFFFFF8u;
        R(3) = R(5) + R(0);
        R(3) = gm_u32(R(3) + 1908);
        return;
    }
    if (CMPS(R(6), 0) != 0) {
        R(0) = rotl32(R(7), 3) & 0xFFFFFFF8u;
        R(4) = R(5) + R(0);
        R(3) = gm_u8(R(4) + 1024);
        R(4) = gm_u8(R(4) + 1025);
        R(0) = R(3) + 1;
        R(7) = ((int32_t)R(0) * 10);
        R(0) = rotl32(R(7), 3) & 0xFFFFFFF8u;
        R(3) = R(5) + R(0);
        R(0) = gm_u8(R(3) + 1025);
        if (CMPU(R(4), R(0)) != 0) {
            R(0) = gm_u8(R(3) + 1033);
            R(7) = R(7) + 1;
            if (CMPU(R(4), R(0)) != 0) {
                R(0) = gm_u8(R(3) + 1041);
                R(7) = R(7) + 1;
                if (CMPU(R(4), R(0)) != 0) {
                    R(0) = gm_u8(R(3) + 1049);
                    R(7) = R(7) + 1;
                    if (CMPU(R(4), R(0)) != 0) {
                        R(0) = gm_u8(R(3) + 1057);
                        R(7) = R(7) + 1;
                        if (CMPU(R(4), R(0)) != 0) {
                            R(0) = gm_u8(R(3) + 1065);
                            R(7) = R(7) + 1;
                            if (CMPU(R(4), R(0)) != 0) {
                                R(0) = gm_u8(R(3) + 1073);
                                R(7) = R(7) + 1;
                                if (CMPU(R(4), R(0)) != 0) {
                                    R(0) = gm_u8(R(3) + 1081);
                                    R(7) = R(7) + 1;
                                    if (CMPU(R(4), R(0)) != 0) {
                                        R(0) = gm_u8(R(3) + 1089);
                                        R(7) = R(7) + 1;
                                        if (CMPU(R(4), R(0)) != 0) {
                                            R(0) = gm_u8(R(3) + 1097);
                                            R(7) = R(7) + 1;
                                            if (CMPU(R(4), R(0)) != 0) {
                                                R(7) = R(7) + 1;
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
    R(0) = rotl32(R(7), 3) & 0xFFFFFFF8u;
    R(3) = R(5) + R(0);
    R(3) = gm_u32(R(3) + 1028);
}

/* 0x8079E4A0: the select cursor put on the card (dGameCom::SelectCursorSetup) or hidden (by use) */
static void mcc_cursor(GM_CTX) {
    I2_FN(0x8079E4A0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 676);
    if (CMPS(R(4), 0) == 0) {
        return;
    }
    R(0) = gm_u8(R(3) + 658);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(4), 1) == 0) {
            R(3) = gm_u32(R(3) + 644);
            R(4) = 1;
            R(5) = 0;
            BL(0x8079E4E4u, hle_SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib);
        }
        R(0) = gm_u32(R(31) + 676);
        if (CMPS(R(0), 2) == 0) {
            R(3) = 0x80430000u;
            R(4) = 1;
            R(3) = gm_u32(R(3) - 23864);
            BL(0x8079E500u, hle_HideSelectCursor);
        }
    }
    R(0) = 0;
    gm_set_u32(R(31) + 676, R(0));
}

/* 0x8079E520: an effect at a pane (GetPosForLayoutEffect, mEf::createEffect) (by use) */
static void mcc_effect(GM_CTX) {
    I2_FN(0x8079E520u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(30, gm_u32(R(3) + 648));
    R(3) = 0x80930000u;
    LFS(0, F_0_5218);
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
    BL(0x8079E5C0u, hle_GetPosForLayoutEffect__FP7Point3db);
    R(5) = sp + 8;
    R(3) = MCC_DATA_ACC8;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x8079E5DCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x8079E600: dMultiCourseSelectContents_c::initializeState_DispWait (its StateID's, sinit) */
static void mcc_initializeState_DispWait(GM_CTX) {
    I2_FN(0x8079E600u);
    NV_R(31, R(3));
    R(3) = R(3) + MCC_LAYOUT;
    BL(0x8079E61Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + MCC_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8079E62Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 659, (uint8_t)R(0));
}

/* 0x8079E650: dMultiCourseSelectContents_c::executeState_DispWait (its StateID's, sinit) */
static void mcc_executeState_DispWait(GM_CTX) {
    { uint32_t ea_ = R(3) + MCC_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MCC_SID_ACTIONWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079E670: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094ACE0 + 0x68) */
static void mcc_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079E680: dMultiCourseSelectContents_c::finalizeState_DispWait (its StateID's, sinit) */
static void mcc_finalizeState_DispWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 660, (uint8_t)R(0));
    gm_set_u8(R(3) + 659, (uint8_t)R(0));
}

/* 0x8079E690: dMultiCourseSelectContents_c::initializeState_ActionWait (its StateID's, sinit) */
static void mcc_initializeState_ActionWait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 652, R(0));
    gm_set_u32(R(3) + 676, R(0));
}

/* 0x8079E6A0: dMultiCourseSelectContents_c::executeState_ActionWait (its StateID's, sinit) */
static void mcc_executeState_ActionWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 652);
    R(4) = MCC_BSS_4320;
    R(0) = R(5) - 4;
    if (CMPU(R(0), 0x1u) > 0) {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
        int skip_8 = 0;
        int skip_9 = 0;
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(5), 2) == 0) {
                skip_8 = 1;
            }
            if (!skip_8) {
                if (CMPS(R(5), 3) == 0) {
                    skip_9 = 1;
                }
                if (!skip_9) {
                    if (CMPS(R(5), 6) == 0) {
                        { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
                        R(4) = R(4) + 400;
                        R(12) = gm_u32(R(12) + 24);
                        ctx->ctr = R(12);
                        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
                        return;
                    }
                    return;
                }
            }
        }
        if (!skip_9) {
            if (!skip_8) {
                R(0) = 1;
                gm_set_u8(R(3) + 660, (uint8_t)R(0));
                R(4) = R(4) + 144;
                { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ppc_call_indirect(ctx, base, ctx->ctr); return; }
            }
            { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(4) + 208;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ppc_call_indirect(ctx, base, ctx->ctr); return; }
        }
        R(0) = 0;
        gm_set_u8(R(3) + 660, (uint8_t)R(0));
        R(4) = R(4) + 336;
        { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 272;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 400;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079E750: (empty; no StateID or vtable here refers to it) (by use) */
static void mcc_noop_9e750(GM_CTX) {
    return;
}

/* 0x8079E760: dMultiCourseSelectContents_c::finalizeState_ActionWait (its StateID's, sinit) */
static void mcc_finalizeState_ActionWait(GM_CTX) {
    I2_FN(0x8079E760u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(D_8042A2C8);
    R(4) = 1;
    BL(0x8079E784u, hle_HideSelectCursor);
    R(0) = 0;
    gm_set_u8(R(31) + 658, (uint8_t)R(0));
}

/* 0x8079E7A0: dMultiCourseSelectContents_c::initializeState_OnAnimeEndWait (its StateID's, sinit) */
static void mcc_initializeState_OnAnimeEndWait(GM_CTX) {
    I2_FN(0x8079E7A0u);
    NV_R(31, R(3));
    R(3) = R(3) + MCC_LAYOUT;
    BL(0x8079E7BCu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + MCC_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8079E7CCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 659, (uint8_t)R(0));
}

/* 0x8079E7F0: dMultiCourseSelectContents_c::executeState_OnAnimeEndWait (its StateID's, sinit) */
static void mcc_executeState_OnAnimeEndWait(GM_CTX) {
    I2_FN(0x8079E7F0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MCC_LAYOUT;
    BL(0x8079E810u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MCC_STATE);
        R(3) = R(31) + MCC_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MCC_SID_ACTIONWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8079E834u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8079E850: dMultiCourseSelectContents_c::finalizeState_OnAnimeEndWait (its StateID's, sinit) */
static void mcc_finalizeState_OnAnimeEndWait(GM_CTX) {
    I2_FN(0x8079E850u);
    R(4) = 1;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 644);
    BL(0x8079E874u, hle_SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib);
    R(3) = 1;
    R(0) = 0;
    gm_set_u8(R(31) + 658, (uint8_t)R(3));
    gm_set_u8(R(31) + 659, (uint8_t)R(0));
}

/* 0x8079E8A0: dMultiCourseSelectContents_c::initializeState_HitAnimeEndWait (its StateID's, sinit) */
static void mcc_initializeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x8079E8A0u);
    R(4) = 1;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + MCC_LAYOUT;
    BL(0x8079E8C4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 659, (uint8_t)R(0));
}

/* 0x8079E8E0: dMultiCourseSelectContents_c::executeState_HitAnimeEndWait (its StateID's, sinit) */
static void mcc_executeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x8079E8E0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MCC_LAYOUT;
    BL(0x8079E900u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MCC_STATE);
        R(3) = R(31) + MCC_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MCC_SID_ACTIONWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8079E924u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8079E940: dMultiCourseSelectContents_c::finalizeState_HitAnimeEndWait (its StateID's, sinit) */
static void mcc_finalizeState_HitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 659, (uint8_t)R(0));
}

/* 0x8079E950: dMultiCourseSelectContents_c::initializeState_PauseAnimeEndWait (its StateID's, sinit) */
static void mcc_initializeState_PauseAnimeEndWait(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 659, (uint8_t)R(0));
}

/* 0x8079E960: dMultiCourseSelectContents_c::executeState_PauseAnimeEndWait (its StateID's, sinit) */
static void mcc_executeState_PauseAnimeEndWait(GM_CTX) {
    I2_FN(0x8079E960u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MCC_LAYOUT;
    BL(0x8079E980u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MCC_STATE);
        R(3) = R(31) + MCC_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MCC_SID_ACTIONWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8079E9A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8079E9C0: dMultiCourseSelectContents_c::finalizeState_PauseAnimeEndWait (its StateID's, sinit) */
static void mcc_finalizeState_PauseAnimeEndWait(GM_CTX) {
    I2_FN(0x8079E9C0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 652);
    if (CMPS(R(0), 5) == 0) {
        R(0) = gm_u8(R(3) + 660);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(3) + 644);
            R(4) = 1;
            R(5) = 0;
            BL(0x8079E9FCu, hle_SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib);
        }
    }
    R(0) = 0;
    gm_set_u8(R(31) + 659, (uint8_t)R(0));
}

/* 0x8079EA20: dMultiCourseSelectContents_c::initializeState_OffAnimeEndWait (its StateID's, sinit) */
static void mcc_initializeState_OffAnimeEndWait(GM_CTX) {
    I2_FN(0x8079EA20u);
    R(4) = 4;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + MCC_LAYOUT;
    BL(0x8079EA44u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 659, (uint8_t)R(0));
}

/* 0x8079EA60: dMultiCourseSelectContents_c::executeState_OffAnimeEndWait (its StateID's, sinit) */
static void mcc_executeState_OffAnimeEndWait(GM_CTX) {
    I2_FN(0x8079EA60u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MCC_LAYOUT;
    BL(0x8079EA80u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MCC_STATE);
        R(3) = R(31) + MCC_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MCC_SID_ACTIONWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8079EAA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8079EAC0: dMultiCourseSelectContents_c::finalizeState_OffAnimeEndWait (its StateID's, sinit) */
static void mcc_finalizeState_OffAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 659, (uint8_t)R(0));
}

/* 0x8079EAD0: dMultiCourseSelectContents_c::initializeState_ClearAnimeEndWait (its StateID's, sinit) */
static void mcc_initializeState_ClearAnimeEndWait(GM_CTX) {
    I2_FN(0x8079EAD0u);
    NV_R(31, R(3));
    BL(0x8079EAE8u, hle_fn_2_30B00);
    R(4) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x20u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(3), 1) == 0) {
            R(4) = gm_u32(R(31) + 636);
            R(0) = gm_u8(R(4) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(4) + 187, (uint8_t)R(0));
            R(4) = gm_u32(R(31) + 640);
            R(0) = gm_u8(R(4) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(4) + 187, (uint8_t)R(0));
            R(4) = gm_u32(R(31) + 596);
            R(0) = gm_u8(R(4) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(4) + 187, (uint8_t)R(0));
        }
        if (CMPS(R(3), 3) == 0) {
            R(3) = gm_u32(R(31) + 636);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(31) + 640);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(31) + 600);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        }
        R(3) = R(31);
        BL(0x8079EB80u, hle_fn_2_30D70);
    } else {
        R(3) = gm_u32(R(31) + 600);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    }
    R(3) = R(31) + MCC_LAYOUT;
    R(4) = 5;
    R(5) = 0;
    BL(0x8079EBA8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(4) = 1;
    R(3) = 75;
    R(0) = 13;
    gm_set_u8(R(31) + 659, (uint8_t)R(4));
    gm_set_u32(R(31) + 680, R(3));
    gm_set_u8(R(31) + 124, (uint8_t)R(0));
}

/* 0x8079EBE0: dMultiCourseSelectContents_c::executeState_ClearAnimeEndWait (its StateID's, sinit) */
static void mcc_executeState_ClearAnimeEndWait(GM_CTX) {
    I2_FN(0x8079EBE0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 680);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(3) + 680, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(4) = 166;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x8079EC20u, hle_startSystemSe__11SndAudioMgrFUiUl);
        }
    }
    R(3) = R(31) + MCC_LAYOUT;
    R(4) = -1;
    BL(0x8079EC2Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MCC_STATE);
        R(3) = R(31) + MCC_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MCC_SID_ACTIONWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8079EC50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8079EC70: dMultiCourseSelectContents_c::finalizeState_ClearAnimeEndWait (its StateID's, sinit) */
static void mcc_finalizeState_ClearAnimeEndWait(GM_CTX) {
    R(7) = gm_u32(R(3) + 664);
    R(4) = 0x80430000u;
    R(6) = gm_u32(INFO_P);
    if (CMPS(R(7), 10) >= 0) {
        R(7) = R(7) - 10;
    }
    R(4) = 0x80430000u;
    R(5) = gm_u32(R(3) + 668);
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(4) = ((int32_t)R(5) * 10);
    R(0) = R(0) & 0x40u;
    CR0(ctx, R(0));
    R(7) = R(7) + R(4);
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(7), 3) & 0xFFFFFFF8u;
        R(5) = 4;
        R(4) = R(6) + R(0);
        R(8) = 0;
        gm_set_u32(R(4) + 1028, R(5));
        R(0) = 22;
        R(7) = gm_u8(R(4) + 1024);
        R(4) = gm_u8(R(4) + 1025);
        ctx->ctr = R(0);
        for (;;) {
            R(0) = gm_u8(R(6) + 1024);
            if (CMPU(R(7), R(0)) == 0) {
                R(0) = gm_u8(R(6) + 1025);
                if (CMPU(R(4), R(0)) == 0) {
                    gm_set_u32(R(6) + 1028, R(5));
                }
            }
            R(0) = gm_u8(R(6) + 1032);
            if (CMPU(R(7), R(0)) == 0) {
                R(0) = gm_u8(R(6) + 1033);
                if (CMPU(R(4), R(0)) == 0) {
                    gm_set_u32(R(6) + 1036, R(5));
                }
            }
            R(0) = gm_u8(R(6) + 1040);
            if (CMPU(R(7), R(0)) == 0) {
                R(0) = gm_u8(R(6) + 1041);
                if (CMPU(R(4), R(0)) == 0) {
                    gm_set_u32(R(6) + 1044, R(5));
                }
            }
            R(0) = gm_u8(R(6) + 1048);
            if (CMPU(R(7), R(0)) == 0) {
                R(0) = gm_u8(R(6) + 1049);
                if (CMPU(R(4), R(0)) == 0) {
                    gm_set_u32(R(6) + 1052, R(5));
                }
            }
            R(0) = gm_u8(R(6) + 1056);
            if (CMPU(R(7), R(0)) == 0) {
                R(0) = gm_u8(R(6) + 1057);
                if (CMPU(R(4), R(0)) == 0) {
                    gm_set_u32(R(6) + 1060, R(5));
                }
            }
            R(6) = R(6) + 40;
            R(8) = R(8) + 4;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
        R(4) = 0;
        R(0) = 12;
        gm_set_u8(R(3) + 659, (uint8_t)R(4));
        gm_set_u8(R(3) + 124, (uint8_t)R(0));
        return;
    }
    R(4) = rotl32(R(7), 3) & 0xFFFFFFF8u;
    R(0) = 22;
    R(5) = R(6) + R(4);
    R(8) = 0;
    R(4) = gm_u32(R(5) + 1908);
    R(4) = R(4) + 1;
    gm_set_u32(R(5) + 1908, R(4));
    R(7) = gm_u8(R(5) + 1904);
    R(5) = gm_u8(R(5) + 1905);
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u8(R(6) + 1904);
        if (CMPU(R(7), R(0)) == 0) {
            R(0) = gm_u8(R(6) + 1905);
            if (CMPU(R(5), R(0)) == 0) {
                gm_set_u32(R(6) + 1908, R(4));
            }
        }
        R(0) = gm_u8(R(6) + 1912);
        if (CMPU(R(7), R(0)) == 0) {
            R(0) = gm_u8(R(6) + 1913);
            if (CMPU(R(5), R(0)) == 0) {
                gm_set_u32(R(6) + 1916, R(4));
            }
        }
        R(0) = gm_u8(R(6) + 1920);
        if (CMPU(R(7), R(0)) == 0) {
            R(0) = gm_u8(R(6) + 1921);
            if (CMPU(R(5), R(0)) == 0) {
                gm_set_u32(R(6) + 1924, R(4));
            }
        }
        R(0) = gm_u8(R(6) + 1928);
        if (CMPU(R(7), R(0)) == 0) {
            R(0) = gm_u8(R(6) + 1929);
            if (CMPU(R(5), R(0)) == 0) {
                gm_set_u32(R(6) + 1932, R(4));
            }
        }
        R(0) = gm_u8(R(6) + 1936);
        if (CMPU(R(7), R(0)) == 0) {
            R(0) = gm_u8(R(6) + 1937);
            if (CMPU(R(5), R(0)) == 0) {
                gm_set_u32(R(6) + 1940, R(4));
            }
        }
        R(6) = R(6) + 40;
        R(8) = R(8) + 4;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(4) = 0;
    R(0) = 12;
    gm_set_u8(R(3) + 659, (uint8_t)R(4));
    gm_set_u8(R(3) + 124, (uint8_t)R(0));
}

/* 0x8079EE40: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094ACE0 + 0x5C) */
static void mcc_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079EE50: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094ACE0 + 0x64) */
static void mcc_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079EE60: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void mcc_stateFct_build(GM_CTX) {
    I2_FN(0x8079EE60u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8079EE90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8079EEC0: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void mcc_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8079EED0: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void mcc_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079EEF0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void mcc_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079EF10: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void mcc_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079EF30: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094ACE0 + 0x6C) */
static void mcc_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079EF40: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094ACE0 + 0x70) */
static void mcc_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079EF50: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094ACE0 + 0x74) */
static void mcc_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079EF60: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094ACE0 + 0x78) */
static void mcc_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079EF70: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094ACE0 + 0x7C) */
static void mcc_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079F010: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void mcc_sinit(GM_CTX) {
    I2_FN(0x8079F010u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 288;
    NV_R(29, MCC_PROFILE);
    R(3) = R(29) + 2744;
    NV_R(27, gm_u32(R(29) + 2744));
    R(6) = R(29) + 2756;
    R(5) = R(29) + 2768;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, MCC_BSS_4320);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 2996;
    R(10) = gm_u32(R(29) + 2756);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2768);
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
    BL(0x8079F094u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, MCC_DATA_B0B8);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x807A0000u);
    R(11) = gm_u32(sp + 256);
    R(4) = R(31) - 2688;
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
    BL(0x8079F0FCu, __register_global_object_8076D820);
    R(3) = R(29) + 2780;
    R(6) = R(29) + 2792;
    R(5) = R(29) + 2804;
    NV_R(27, gm_u32(R(29) + 2780));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3044;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 2792);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2804);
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
    BL(0x8079F15Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 2688;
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
    BL(0x8079F1B8u, __register_global_object_8076D820);
    R(3) = R(29) + 2816;
    R(6) = R(29) + 2828;
    R(5) = R(29) + 2840;
    NV_R(27, gm_u32(R(29) + 2816));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3096;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 2828);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2840);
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
    BL(0x8079F218u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 2688;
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
    BL(0x8079F274u, __register_global_object_8076D820);
    R(3) = R(29) + 2852;
    R(6) = R(29) + 2864;
    R(5) = R(29) + 2876;
    NV_R(27, gm_u32(R(29) + 2852));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3152;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 2864);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2876);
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
    BL(0x8079F2D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 2688;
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
    BL(0x8079F330u, __register_global_object_8076D820);
    R(3) = R(29) + 2888;
    R(6) = R(29) + 2900;
    R(5) = R(29) + 2912;
    NV_R(27, gm_u32(R(29) + 2888));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3208;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 2900);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2912);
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
    BL(0x8079F390u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 2688;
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
    BL(0x8079F3ECu, __register_global_object_8076D820);
    R(3) = R(29) + 2924;
    R(6) = R(29) + 2936;
    R(5) = R(29) + 2948;
    NV_R(27, gm_u32(R(29) + 2924));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3264;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 2936);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2948);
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
    BL(0x8079F44Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 2688;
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
    BL(0x8079F4A8u, __register_global_object_8076D820);
    R(3) = R(29) + 2960;
    R(6) = R(29) + 2972;
    R(5) = R(29) + 2984;
    NV_R(27, gm_u32(R(29) + 2960));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3320;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 2972);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2984);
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
    BL(0x8079F508u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 2688;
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
    BL(0x8079F564u, __register_global_object_8076D820);
    R(11) = sp + 288;
}

/* 0x8079F670: the profile's build (NUMBER_OF_PEOPLE_CHANGE): new dNumberOfPeopleChange_c */
static void np_build(GM_CTX) {
    I2_FN(0x8079F670u);
    R(3) = 1808;
    BL(0x8079F684u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8079F690u, hle_fn_2_31EF0);
    }
}

/* 0x8079F6A0: dNumberOfPeopleChange_c::dNumberOfPeopleChange_c (by use: the build's constructor, the vtable 0x8094B660) */
static void np_ctor(GM_CTX) {
    I2_FN(0x8079F6A0u);
    NV_R(30, R(3));
    BL(0x8079F6BCu, hle___ct__7dBase_cFv);
    R(3) = R(30) + 180;
    R(4) = NP_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x8079F6D0u, hle_fn_80006AA0);
    R(3) = R(30) + 392;
    BL(0x8079F6D8u, hle_fn_80006AA0);
    R(3) = R(30) + 604;
    BL(0x8079F6E0u, hle_fn_80006AA0);
    R(3) = R(30) + 816;
    BL(0x8079F6E8u, hle_fn_80006AA0);
    R(3) = R(30) + NP_LAYOUT;
    BL(0x8079F6F0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = NP_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = NP_STATE_FCT_VT;
    R(7) = NP_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + NP_STATE, R(3));
    R(5) = R(30) + 1444;
    R(4) = R(30) + 1440;
    R(3) = R(30) + NP_STATE_MGR;
    gm_set_u32(R(30) + 1440, R(9));
    R(6) = NP_SID_INITIALSETUP;
    gm_set_u32(R(30) + 1444, R(8));
    gm_set_u32(R(30) + 1448, R(7));
    gm_set_u32(R(30) + 1452, R(30));
    gm_set_u32(R(30) + 1456, R(31));
    BL(0x8079F744u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 1660, (uint8_t)R(31));
    R(3) = NP_VTABLE2;
    gm_set_u32(R(30) + NP_STATE, R(3));
    R(3) = R(30);
    gm_set_u8(R(30) + 1665, (uint8_t)R(31));
    gm_set_u8(R(30) + 1666, (uint8_t)R(31));
    gm_set_u8(R(30) + 1667, (uint8_t)R(31));
    gm_set_u8(R(30) + 1669, (uint8_t)R(31));
    gm_set_u32(R(30) + 164, R(31));
    gm_set_u32(R(30) + 116, R(31));
    gm_set_u32(R(30) + 132, R(31));
    gm_set_u32(R(30) + 148, R(31));
    gm_set_u32(R(30) + 168, R(31));
    gm_set_u32(R(30) + 120, R(31));
    gm_set_u32(R(30) + 136, R(31));
    gm_set_u32(R(30) + 152, R(31));
    gm_set_u32(R(30) + 172, R(31));
    gm_set_u32(R(30) + 124, R(31));
    gm_set_u32(R(30) + 140, R(31));
    gm_set_u32(R(30) + 156, R(31));
    gm_set_u32(R(30) + 176, R(31));
    gm_set_u32(R(30) + 128, R(31));
    gm_set_u32(R(30) + 144, R(31));
    gm_set_u32(R(30) + 160, R(31));
}

/* 0x8079F7C0: sFState_c<dNumberOfPeopleChange_c>'s destructor (this, flags; vtable 0x8094B728) (by use) */
static void np_state_dtor(GM_CTX) {
    I2_FN(0x8079F7C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8079F7E8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8079F800: sFStateFct_c<dNumberOfPeopleChange_c>'s destructor (this, flags; vtable 0x8094B710) (by use) */
static void np_stateFct_dtor(GM_CTX) {
    I2_FN(0x8079F800u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8079F828u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8079F840: dStateMgr_c<dNumberOfPeopleChange_c>'s destructor (this, flags; vtable 0x8094B6E0) (by use) */
static void np_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8079F840u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8079F874u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8079F884u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8079F8A0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void np_sw_dtor(GM_CTX) {
    I2_FN(0x8079F8A0u);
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
            BL(0x8079F8D8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8079F8E8u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x8079F910: dNumberOfPeopleChange_c::dtor (vtable 0x8094B660 + 0x48) */
static void np_dtor(GM_CTX) {
    I2_FN(0x8079F910u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(0) = a_ + 0x59Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8079F950u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + NP_LAYOUT;
    R(4) = -1;
    BL(0x8079F95Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30) + 816;
    R(4) = -1;
    BL(0x8079F968u, hle_fn_80006AF0);
    R(3) = R(30) + 604;
    R(4) = -1;
    BL(0x8079F974u, hle_fn_80006AF0);
    R(3) = R(30) + 392;
    R(4) = -1;
    BL(0x8079F980u, hle_fn_80006AF0);
    R(3) = R(30) + 180;
    R(4) = -1;
    BL(0x8079F98Cu, hle_fn_80006AF0);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8079F998u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8079F9A8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8079F9D0: dNumberOfPeopleChange_c::create (vtable 0x8094B660 + 0x8) */
static void np_create(GM_CTX) {
    I2_FN(0x8079F9D0u);
    NV_R(31, NP_PROFILE);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1660);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = 4;
    R(4) = R(30);
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(4) + 164);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 116);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 132);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(4) + 148);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(4) = R(4) + 4;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(0) = gm_u8(R(3) + 1669);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(3) + 816;
        R(4) = R(31) + 32;
        BL(0x8079FA80u, hle_fn_80006BE0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = gm_u32(R(30) + 164);
        R(4) = R(30) + 816;
        R(0) = 1;
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(30) + 168);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(30) + 172);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(30) + 176);
        gm_set_u32(R(3) + 244, R(4));
        gm_set_u8(R(30) + 1669, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(30) + 1665);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30) + 180;
        R(4) = R(31) + 96;
        BL(0x8079FAD4u, hle_fn_80006BE0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = gm_u32(R(30) + 116);
        R(4) = R(30) + 180;
        R(0) = 1;
        gm_set_u32(R(3) + 276, R(4));
        R(3) = gm_u32(R(30) + 120);
        gm_set_u32(R(3) + 276, R(4));
        R(3) = gm_u32(R(30) + 124);
        gm_set_u32(R(3) + 276, R(4));
        R(3) = gm_u32(R(30) + 128);
        gm_set_u32(R(3) + 276, R(4));
        gm_set_u8(R(30) + 1665, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(30) + 1666);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30) + 392;
        R(4) = R(31) + 152;
        BL(0x8079FB28u, hle_fn_80006BE0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = gm_u32(R(30) + 132);
        R(4) = R(30) + 392;
        R(0) = 1;
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(30) + 136);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(30) + 140);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(30) + 144);
        gm_set_u32(R(3) + 244, R(4));
        gm_set_u8(R(30) + 1666, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(30) + 1667);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30) + 604;
        R(4) = R(31) + 216;
        BL(0x8079FB7Cu, hle_fn_80006BE0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = gm_u32(R(30) + 148);
        R(4) = R(30) + 604;
        R(0) = 1;
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(30) + 152);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(30) + 156);
        gm_set_u32(R(3) + 244, R(4));
        R(3) = gm_u32(R(30) + 160);
        gm_set_u32(R(3) + 244, R(4));
        gm_set_u8(R(30) + 1667, (uint8_t)R(0));
    }
    R(3) = R(30);
    BL(0x8079FBC0u, hle_fn_2_32560);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    BL(0x8079FBD4u, hle_getMesRes__10dMessage_cFv);
    R(0) = 10;
    gm_set_u32(R(30) + 1700, R(0));
    R(6) = gm_u32(R(30) + 1592);
    R(4) = R(3);
    gm_set_u32(R(30) + 1716, R(0));
    R(5) = 0x80430000u;
    gm_set_u32(R(30) + 1704, R(0));
    gm_set_u32(R(30) + 1720, R(0));
    gm_set_u32(R(30) + 1708, R(0));
    gm_set_u32(R(30) + 1724, R(0));
    gm_set_u32(R(30) + 1712, R(0));
    gm_set_u32(R(30) + 1728, R(0));
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(30) + 1596);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(30) + 1600);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(0) = ld16(base, (NOW_SCENE));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    int skip_10 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 1552);
        R(5) = 2;
        R(6) = 14;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8079FC5Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        BL(0x8079FC60u, hle_GetAspectRatio__8dGameComFv);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            skip_10 = 1;
        }
        if (!skip_10) {
            R(3) = gm_u32(R(30) + 1592);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 1596);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 1600);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            skip_10 = 1;
        }
    }
    if (!skip_10) {
        R(3) = gm_u32(R(30) + 1552);
        R(5) = 2;
        R(6) = 29;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8079FCB8u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    }
    R(7) = 0;
    gm_set_u32(R(30) + 1676, R(7));
    R(6) = gm_u32(R(30) + 1496);
    R(4) = 1;
    R(0) = 4;
    R(3) = R(30) + NP_LAYOUT;
    R(5) = gm_u8(R(6) + 187);
    R(5) = R(5) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(5));
    gm_set_u8(R(30) + 1660, (uint8_t)R(4));
    gm_set_u8(R(30) + 1662, (uint8_t)R(7));
    gm_set_u8(R(30) + 1663, (uint8_t)R(7));
    gm_set_u8(R(30) + 1664, (uint8_t)R(7));
    gm_set_u32(R(30) + 1732, R(0));
    BL(0x8079FCF4u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = 1;
}

/* 0x8079FD10: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void np_initLayout(GM_CTX) {
    I2_FN(0x8079FD10u);
    R(5) = 0;
    NV_R(31, NP_PROFILE);
    R(4) = R(31) + 1328;
    NV_R(29, R(3));
    R(3) = R(3) + NP_LAYOUT;
    BL(0x8079FD44u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(29) + 1036);
    R(3) = R(29) + NP_LAYOUT;
    R(4) = R(31) + 1364;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8079FD70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + NP_LAYOUT;
    R(4) = R(31) + 616;
    R(5) = 8;
    BL(0x8079FD80u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
    R(3) = R(29) + NP_LAYOUT;
    R(4) = R(31) + 704;
    R(6) = 18;
    R(5) = NP_RO_52D0;
    BL(0x8079FD98u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
    R(3) = R(29) + NP_LAYOUT;
    BL(0x8079FDA0u, hle_CBGetBytesAvailableForRead);
    gm_set_u32(R(29) + 1496, R(3));
    R(3) = R(29) + NP_LAYOUT;
    R(4) = R(31) + 888;
    R(5) = R(29) + 1500;
    R(6) = 10;
    BL(0x8079FDB8u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
    BL(0x8079FDBCu, hle_getMesRes__10dMessage_cFv);
    NV_R(30, R(3));
    R(3) = R(29) + NP_LAYOUT;
    R(4) = R(31) + 984;
    R(5) = NP_RO_5318;
    R(6) = 2;
    R(7) = 5;
    BL(0x8079FDDCu, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
    R(3) = R(29) + NP_LAYOUT;
    R(4) = R(31) + 1056;
    R(5) = R(29) + 1540;
    R(6) = 4;
    BL(0x8079FDF0u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
    R(3) = gm_u32(R(29) + 1540);
    R(4) = R(30);
    R(5) = 2;
    R(6) = 27;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8079FE0Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(29) + 1540);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    }
    R(3) = R(29) + NP_LAYOUT;
    R(4) = R(31) + 1256;
    R(5) = R(29) + 1556;
    R(6) = 12;
    BL(0x8079FE40u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
    R(3) = R(29) + NP_LAYOUT;
    R(4) = R(31) + 1320;
    R(5) = R(29) + 1604;
    R(6) = 2;
    BL(0x8079FE54u, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
    R(0) = 10;
    gm_set_u8(R(29) + 1040, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x8079FE80: dNumberOfPeopleChange_c::preExecute (vtable 0x8094B660 + 0x24) */
static void np_preExecute(GM_CTX) {
    I2_FN(0x8079FE80u);
    BL(0x8079FE90u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = -1;
    BL(0x8079FEA8u, hle_isGameStop__8dGameComFUl);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    BL(0x8079FEBCu, hle__Z20CheckIfWeCantDoStuffv);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8079FEE0: dNumberOfPeopleChange_c::execute (vtable 0x8094B660 + 0x20) */
static void np_execute(GM_CTX) {
    I2_FN(0x8079FEE0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1663);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 1036);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        R(3) = R(3) + 1028;
        { ctx->lr = 0x8079FF14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x8079FF1Cu, hle_fn_2_328F0);
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(3) + 1662);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 1660);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 1436; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8079FF54u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + NP_LAYOUT;
            BL(0x8079FF5Cu, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(3) = R(31);
            BL(0x8079FF64u, hle_fn_2_33100);
            R(3) = R(31);
            BL(0x8079FF6Cu, hle_fn_2_328F0);
            R(12) = gm_u32(R(31) + 1036);
            R(3) = R(31) + NP_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8079FF80u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(31) + 1671);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(31);
                BL(0x8079FF94u, hle_fn_2_32CD0);
            }
            R(3) = R(31);
            BL(0x8079FF9Cu, hle_fn_2_32A00);
            R(3) = 1;
            return;
        }
    }
    R(3) = 1;
}

/* 0x8079FFC0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094B660 + 0x60) */
static void np_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8079FFD0: dNumberOfPeopleChange_c::draw (vtable 0x8094B660 + 0x2C) */
static void np_draw(GM_CTX) {
    I2_FN(0x8079FFD0u);
    R(0) = gm_u8(R(3) + 1662);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 1660);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 1028;
            BL(0x8079FFFCu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x807A0010: dNumberOfPeopleChange_c::doDelete (vtable 0x8094B660 + 0x14) */
static void np_doDelete(GM_CTX) {
    I2_FN(0x807A0010u);
    NV_R(31, R(3));
    R(3) = R(3) + 180;
    BL(0x807A002Cu, hle_fn_80006BF0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + 392;
    BL(0x807A0044u, hle_fn_80006BF0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + 604;
    BL(0x807A005Cu, hle_fn_80006BF0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + 816;
    BL(0x807A0074u, hle_fn_80006BF0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + NP_LAYOUT;
    BL(0x807A008Cu, hle_free__Q23m2d13EmbedLayout_cFv);
}

/* 0x807A00A0: probably whether the four players' frames (+ 168 ..: their layout's animation 0, + 500's frame) are past the rodata end (by use) */
static void np_animsDone(GM_CTX) {
    I2_FN(0x807A00A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80930000u;
    NV_R(31, R(3));
    LFS(31, F_0_532C);
    NV_R(28, R(3) + 4);
    NV_R(27, 1);
    NV_R(30, 0x80930000u);
    for (;;) {
        NV_R(29, gm_u32(R(28) + 164));
        R(4) = 0;
        R(3) = R(29) + 112;
        BL(0x807A00E4u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(29) + 500);
            R(3) = gm_u32(R(3) + 0);
            LFS(0, R(3) + 8);
        } else {
            LFS(0, R(30) + 21296);
        }
        if (wm_fge(GM_PASS, 0, 31)) {
            R(0) = rotl32(R(27), 2) & 0xFFFFFFFCu;
            R(4) = 0;
            R(3) = R(31) + R(0);
            NV_R(29, gm_u32(R(3) + 164));
            R(3) = R(29) + 112;
            BL(0x807A0124u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(29) + 500);
                R(3) = gm_u32(R(3) + 0);
                LFS(31, R(3) + 8);
                break;
            }
            R(3) = 0x80930000u;
            LFS(31, F_M1);
            break;
        }
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 4);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(31) + 120);
    STFS(R(3) + 748, 31);
    R(3) = gm_u32(R(31) + 136);
    STFS(R(3) + 692, 31);
    R(3) = gm_u32(R(31) + 124);
    STFS(R(3) + 748, 31);
    R(3) = gm_u32(R(31) + 140);
    STFS(R(3) + 692, 31);
    R(3) = gm_u32(R(31) + 128);
    STFS(R(3) + 748, 31);
    R(3) = gm_u32(R(31) + 144);
    STFS(R(3) + 692, 31);
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 32; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 32;
}

/* ---- the addresses the functions below use (names from the symbols; constants by value) */
#define D_80935334                  0x80935334u /* (data, by use) */
#define MPAD_G_CURRENTCORE          0x8042A468u /* g_currentCore__4mPad */

/* 0x807A01B0: dNumberOfPeopleChange_c: (by use) a _savegpr_ function between the frames check (0x807A00A0) and the models' places (0x807A0480) */
static void nop_32a00(GM_CTX) {
    I2_FN(0x807A01B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 304;
    BL(0x807A01C4u, __save_gpr_802DCD40);
    R(6) = 0x80930000u;
    R(5) = 0x80930000u;
    R(0) = 3;
    R(4) = R(3) + 4;
    LFS(5, D_80935334);
    LFS(4, F_0_532C);
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(4) + 1716);
        if (CMPS(R(0), 10) != 0) {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = gm_u32(R(4) + 116);
            R(5) = R(3) + R(0);
            STFS(sp + 24, 4);
            R(5) = gm_u32(R(5) + 1500);
            R(10) = gm_u32(R(6) + 612);
            R(0) = gm_u32(R(5) + 160);
            gm_set_u32(sp + 204, R(0));
            R(0) = gm_u32(R(5) + 144);
            gm_set_u32(sp + 188, R(0));
            R(9) = gm_u32(R(5) + 132);
            R(8) = gm_u32(R(5) + 136);
            R(7) = gm_u32(R(5) + 140);
            R(6) = gm_u32(R(5) + 148);
            R(0) = gm_u32(R(5) + 152);
            NV_R(15, gm_u32(R(5) + 156));
            NV_R(16, gm_u32(R(5) + 164));
            NV_R(17, gm_u32(R(5) + 168));
            NV_R(18, gm_u32(R(5) + 172));
            NV_R(19, gm_u32(R(5) + 176));
            LFS(0, sp + 204);
            LFS(3, sp + 188);
            STFS(R(10) + 44, 3);
            FS(2, F(5) + F(0));
            STFS(R(10) + 48, 2);
            STFS(R(10) + 52, 4);
            R(5) = gm_u32(R(4) + 148);
            gm_set_u32(sp + 176, R(9));
            R(5) = gm_u32(R(5) + 580);
            gm_set_u32(sp + 196, R(0));
            LFS(1, sp + 176);
            STFS(R(5) + 44, 3);
            LFS(0, sp + 196);
            STFS(R(5) + 48, 2);
            STFS(R(5) + 52, 4);
            R(5) = gm_u32(R(4) + 164);
            gm_set_u32(sp + 192, R(6));
            R(5) = gm_u32(R(5) + 520);
            gm_set_u32(sp + 180, R(8));
            STFS(R(5) + 44, 3);
            STFS(R(5) + 48, 2);
            STFS(R(5) + 52, 4);
            STFS(R(5) + 68, 1);
            STFS(R(5) + 72, 0);
            R(5) = gm_u32(R(4) + 116);
            gm_set_u32(sp + 184, R(7));
            R(6) = gm_u32(R(5) + 624);
            NV_R(30, gm_u32(R(5) + 616));
            R(5) = gm_u32(R(6) + 144);
            gm_set_u32(sp + 44, R(5));
            R(0) = gm_u32(R(6) + 160);
            gm_set_u32(sp + 60, R(0));
            NV_R(20, gm_u32(R(6) + 132));
            NV_R(21, gm_u32(R(6) + 136));
            NV_R(22, gm_u32(R(6) + 140));
            NV_R(23, gm_u32(R(6) + 148));
            NV_R(24, gm_u32(R(6) + 152));
            NV_R(25, gm_u32(R(6) + 156));
            NV_R(26, gm_u32(R(6) + 164));
            NV_R(27, gm_u32(R(6) + 168));
            NV_R(28, gm_u32(R(6) + 172));
            NV_R(29, gm_u32(R(6) + 176));
            NV_R(31, gm_u32(R(30) + 132));
            R(12) = gm_u32(R(30) + 136);
            R(11) = gm_u32(R(30) + 140);
            R(10) = gm_u32(R(30) + 144);
            R(9) = gm_u32(R(30) + 148);
            R(8) = gm_u32(R(30) + 152);
            R(7) = gm_u32(R(30) + 156);
            R(6) = gm_u32(R(30) + 160);
            R(5) = gm_u32(R(30) + 164);
            R(0) = gm_u32(R(30) + 168);
            NV_R(14, gm_u32(R(30) + 172));
            NV_R(30, gm_u32(R(30) + 176));
            gm_set_u32(sp + 200, R(15));
            LFS(1, sp + 44);
            gm_set_u32(sp + 208, R(16));
            LFS(0, sp + 60);
            gm_set_u32(sp + 212, R(17));
            gm_set_u32(sp + 216, R(18));
            gm_set_u32(sp + 220, R(19));
            gm_set_u32(sp + 32, R(20));
            gm_set_u32(sp + 36, R(21));
            gm_set_u32(sp + 40, R(22));
            gm_set_u32(sp + 48, R(23));
            gm_set_u32(sp + 52, R(24));
            gm_set_u32(sp + 56, R(25));
            gm_set_u32(sp + 64, R(26));
            gm_set_u32(sp + 68, R(27));
            gm_set_u32(sp + 72, R(28));
            gm_set_u32(sp + 76, R(29));
            gm_set_u32(sp + 80, R(31));
            gm_set_u32(sp + 84, R(12));
            gm_set_u32(sp + 88, R(11));
            gm_set_u32(sp + 92, R(10));
            gm_set_u32(sp + 96, R(9));
            gm_set_u32(sp + 100, R(8));
            gm_set_u32(sp + 104, R(7));
            gm_set_u32(sp + 108, R(6));
            gm_set_u32(sp + 112, R(5));
            gm_set_u32(sp + 116, R(0));
            gm_set_u32(sp + 120, R(14));
            gm_set_u32(sp + 124, R(30));
            R(5) = gm_u32(R(4) + 132);
            LFS(3, sp + 80);
            R(5) = gm_u32(R(5) + 592);
            LFS(2, sp + 100);
            STFS(R(5) + 44, 1);
            STFS(R(5) + 48, 0);
            STFS(R(5) + 52, 4);
            STFS(R(5) + 68, 3);
            STFS(R(5) + 72, 2);
            R(6) = gm_u32(R(4) + 116);
            R(5) = gm_u32(R(4) + 132);
            NV_R(16, gm_u32(R(6) + 620));
            NV_R(17, gm_u32(R(5) + 588));
            R(0) = gm_u32(R(16) + 144);
            gm_set_u32(sp + 140, R(0));
            NV_R(15, gm_u32(R(16) + 132));
            NV_R(14, gm_u32(R(16) + 136));
            R(12) = gm_u32(R(16) + 140);
            R(11) = gm_u32(R(16) + 148);
            R(10) = gm_u32(R(16) + 152);
            R(9) = gm_u32(R(16) + 156);
            R(5) = gm_u32(R(16) + 160);
            R(8) = gm_u32(R(16) + 164);
            R(7) = gm_u32(R(16) + 168);
            R(6) = gm_u32(R(16) + 172);
            R(0) = gm_u32(R(16) + 176);
            LFS(1, sp + 140);
            gm_set_u32(sp + 156, R(5));
            LFS(0, sp + 156);
            STFS(R(17) + 44, 1);
            STFS(R(17) + 48, 0);
            STFS(R(17) + 52, 4);
            STFS(R(17) + 68, 3);
            STFS(R(17) + 72, 2);
            R(5) = gm_u32(R(4) + 148);
            STFS(sp + 8, 3);
            R(5) = gm_u32(R(5) + 580);
            STFS(sp + 12, 2);
            STFS(R(5) + 68, 3);
            gm_set_u32(sp + 128, R(15));
            gm_set_u32(sp + 132, R(14));
            gm_set_u32(sp + 136, R(12));
            gm_set_u32(sp + 144, R(11));
            gm_set_u32(sp + 148, R(10));
            gm_set_u32(sp + 152, R(9));
            gm_set_u32(sp + 160, R(8));
            gm_set_u32(sp + 164, R(7));
            gm_set_u32(sp + 168, R(6));
            gm_set_u32(sp + 172, R(0));
            STFS(sp + 16, 1);
            STFS(sp + 20, 0);
            STFS(R(5) + 72, 2);
        }
        R(4) = R(4) + 4;
        ctx->ctr--;
        if (ctx->ctr != 0) {
            GM_LOOP();
        } else {
            R(11) = sp + 304;
            BL(0x807A0468u, __restore_gpr_802DCD8C);
            return;
        }
    }
}

/* 0x807A0480: probably the players' models placed at their panes (CrapUpPositions: the 2D-to-3D position) (by use) */
static void np_placePlayers(GM_CTX) {
    I2_FN(0x807A0480u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    R(4) = 0x80430000u;
    R(0) = ld16(base, (NOW_SCENE));
    NV_R(26, R(3));
    NV_R(30, NP_RO_52B0);
    if (CMPU(R(0), 0x3u) == 0) {
        LFS(29, R(30) + 124);
        NV_R(31, R(26));
        LFS(30, R(30) + 136);
        NV_R(29, R(26));
        LFS(31, R(30) + 140);
        NV_R(27, 0);
        for (;;) {
            NV_R(28, gm_u32(R(31) + 1776));
            R(3) = gm_u32(R(31) + 1700);
            if (CMPS(R(28), 0) >= 0) {
                R(0) = gm_u32(R(29) + 1680);
                if (CMPS(R(0), 3) == 0) {
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(3) = sp + 36;
                    NV_R(30, R(26) + R(0));
                    R(4) = sp + 84;
                    NV_R(24, gm_u32(R(30) + 1500));
                    R(5) = gm_u32(R(24) + 144);
                    gm_set_u32(sp + 156, R(5));
                    R(0) = gm_u32(R(24) + 160);
                    gm_set_u32(sp + 172, R(0));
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
                    LFS(1, sp + 156);
                    LFS(0, sp + 172);
                    gm_set_u32(sp + 144, R(25));
                    gm_set_u32(sp + 148, R(12));
                    gm_set_u32(sp + 152, R(11));
                    gm_set_u32(sp + 160, R(10));
                    gm_set_u32(sp + 164, R(9));
                    gm_set_u32(sp + 168, R(8));
                    gm_set_u32(sp + 176, R(7));
                    gm_set_u32(sp + 180, R(6));
                    gm_set_u32(sp + 184, R(5));
                    gm_set_u32(sp + 188, R(0));
                    STFS(sp + 84, 1);
                    STFS(sp + 88, 0);
                    STFS(sp + 92, 29);
                    BL(0x807A0588u, hle_CrapUpPositions__FP7Point3dPC7Point3d);
                    LFS(2, sp + 36);
                    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
                    LFS(1, sp + 40);
                    R(5) = R(26) + R(0);
                    LFS(0, sp + 44);
                    STFS(sp + 84, 2);
                    STFS(sp + 88, 1);
                    STFS(sp + 92, 0);
                    R(3) = gm_u32(R(5) + 1612);
                    STFS(sp + 80, 30);
                    STFS(R(3) + 172, 2);
                    LFS(0, sp + 88);
                    STFS(R(3) + 176, 0);
                    LFS(0, sp + 92);
                    STFS(R(3) + 180, 0);
                    R(3) = gm_u32(R(30) + 1500);
                    R(4) = gm_u32(R(5) + 1612);
                    LFS(0, R(3) + 72);
                    LFS(1, R(3) + 68);
                    STFS(R(4) + 544, 1);
                    STFS(R(4) + 548, 0);
                    STFS(R(4) + 552, 30);
                    R(3) = gm_u32(R(5) + 1612);
                    STFS(sp + 16, 1);
                    STFS(sp + 20, 0);
                    STFS(sp + 72, 1);
                    STFS(sp + 76, 0);
                    STFS(R(3) + 604, 31);
                }
            }
            NV_R(27, R(27) + 1);
            NV_R(29, R(29) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
            NV_R(31, R(31) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(11) = sp + 224;
        return;
    }
    R(0) = gm_u32(R(3) + 1700);
    R(4) = sp + 60;
    LFS(0, R(30) + 124);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    NV_R(31, R(3) + R(0));
    R(3) = sp + 24;
    NV_R(28, gm_u32(R(31) + 1500));
    R(5) = gm_u32(R(28) + 144);
    gm_set_u32(sp + 108, R(5));
    R(0) = gm_u32(R(28) + 160);
    gm_set_u32(sp + 124, R(0));
    NV_R(27, gm_u32(R(28) + 132));
    R(12) = gm_u32(R(28) + 136);
    R(11) = gm_u32(R(28) + 140);
    R(10) = gm_u32(R(28) + 148);
    R(9) = gm_u32(R(28) + 152);
    R(8) = gm_u32(R(28) + 156);
    R(7) = gm_u32(R(28) + 164);
    R(6) = gm_u32(R(28) + 168);
    R(5) = gm_u32(R(28) + 172);
    R(0) = gm_u32(R(28) + 176);
    LFS(2, sp + 108);
    LFS(1, sp + 124);
    gm_set_u32(sp + 96, R(27));
    gm_set_u32(sp + 100, R(12));
    gm_set_u32(sp + 104, R(11));
    gm_set_u32(sp + 112, R(10));
    gm_set_u32(sp + 116, R(9));
    gm_set_u32(sp + 120, R(8));
    gm_set_u32(sp + 128, R(7));
    gm_set_u32(sp + 132, R(6));
    gm_set_u32(sp + 136, R(5));
    gm_set_u32(sp + 140, R(0));
    STFS(sp + 60, 2);
    STFS(sp + 64, 1);
    STFS(sp + 68, 0);
    BL(0x807A06A4u, hle_CrapUpPositions__FP7Point3dPC7Point3d);
    LFS(3, sp + 24);
    R(0) = 2;
    LFS(0, sp + 28);
    LFS(2, sp + 32);
    STFS(sp + 64, 0);
    LFS(1, R(30) + 136);
    STFS(sp + 60, 3);
    LFS(0, R(30) + 140);
    STFS(sp + 68, 2);
    R(3) = gm_u32(R(26) + 1612);
    STFS(R(3) + 172, 3);
    LFS(2, sp + 64);
    STFS(R(3) + 176, 2);
    LFS(2, sp + 68);
    STFS(R(3) + 180, 2);
    LFS(5, sp + 64);
    ctx->ctr = R(0);
    for (;;) {
        R(3) = gm_u32(R(26) + 1612);
        STFS(sp + 56, 1);
        LFS(4, R(3) + 172);
        STFS(sp + 60, 4);
        LFS(2, R(3) + 176);
        STFS(sp + 64, 2);
        LFS(2, R(3) + 180);
        STFS(sp + 68, 2);
        STFS(sp + 64, 5);
        STFS(R(3) + 172, 4);
        LFS(2, sp + 64);
        STFS(R(3) + 176, 2);
        LFS(2, sp + 68);
        STFS(R(3) + 180, 2);
        R(3) = gm_u32(R(31) + 1500);
        R(4) = gm_u32(R(26) + 1612);
        LFS(2, R(3) + 72);
        LFS(3, R(3) + 68);
        STFS(R(4) + 544, 3);
        STFS(R(4) + 548, 2);
        STFS(R(4) + 552, 1);
        R(3) = gm_u32(R(26) + 1612);
        STFS(sp + 12, 2);
        STFS(R(3) + 604, 0);
        R(3) = gm_u32(R(26) + 1616);
        STFS(sp + 52, 2);
        LFS(4, R(3) + 172);
        STFS(sp + 60, 4);
        LFS(2, R(3) + 176);
        STFS(sp + 64, 2);
        LFS(2, R(3) + 180);
        STFS(sp + 68, 2);
        STFS(sp + 64, 5);
        STFS(R(3) + 172, 4);
        LFS(2, sp + 64);
        STFS(R(3) + 176, 2);
        LFS(2, sp + 68);
        STFS(R(3) + 180, 2);
        R(3) = gm_u32(R(31) + 1500);
        R(4) = gm_u32(R(26) + 1616);
        LFS(2, R(3) + 72);
        STFS(sp + 8, 3);
        STFS(sp + 48, 3);
        LFS(3, R(3) + 68);
        STFS(R(4) + 544, 3);
        STFS(R(4) + 548, 2);
        STFS(R(4) + 552, 1);
        R(3) = gm_u32(R(26) + 1616);
        NV_R(26, R(26) + 8);
        STFS(sp + 8, 3);
        STFS(sp + 12, 2);
        STFS(sp + 48, 3);
        STFS(sp + 52, 2);
        STFS(R(3) + 604, 0);
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 224;
}

/* 0x807A0800: the four entries (+ 1680 ..): 3 (joined) sets the player's flag (+ 84 of 0x8042A128's) and + 900 .. of 0x8042A07C's (by use) */
static void np_storeEntries(GM_CTX) {
    R(8) = gm_u32(R(3) + 1680);
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    R(6) = gm_u32(REMOCON_MNG_P);
    cr_cmp_s(ctx, 0, (int32_t)R(8), 3);
    R(7) = gm_u32(INFO_P);
    R(0) = 0;
    R(5) = 1;
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(6) + 4);
        gm_set_u8(R(4) + 84, (uint8_t)R(5));
        gm_set_u32(R(7) + 900, R(8));
    } else {
        R(4) = gm_u32(R(6) + 4);
        gm_set_u8(R(4) + 84, (uint8_t)R(0));
    }
    R(8) = gm_u32(R(3) + 1684);
    if (CMPS(R(8), 3) == 0) {
        R(4) = gm_u32(R(6) + 8);
        gm_set_u8(R(4) + 84, (uint8_t)R(5));
        gm_set_u32(R(7) + 904, R(8));
    } else {
        R(4) = gm_u32(R(6) + 8);
        gm_set_u8(R(4) + 84, (uint8_t)R(0));
    }
    R(3) = R(3) + 8;
    R(8) = gm_u32(R(3) + 1680);
    if (CMPS(R(8), 3) == 0) {
        R(4) = gm_u32(R(6) + 12);
        gm_set_u8(R(4) + 84, (uint8_t)R(5));
        gm_set_u32(R(7) + 908, R(8));
    } else {
        R(4) = gm_u32(R(6) + 12);
        gm_set_u8(R(4) + 84, (uint8_t)R(0));
    }
    R(8) = gm_u32(R(3) + 1684);
    if (CMPS(R(8), 3) == 0) {
        R(4) = gm_u32(R(6) + 16);
        gm_set_u8(R(4) + 84, (uint8_t)R(5));
        gm_set_u32(R(7) + 912, R(8));
        return;
    }
    R(4) = gm_u32(R(6) + 16);
    gm_set_u8(R(4) + 84, (uint8_t)R(0));
}

/* 0x807A08B0: probably the five players' panes (+ 1576 ..) shown for who is in (by use) */
static void np_dispPlayers(GM_CTX) {
    I2_FN(0x807A08B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    NV_R(28, gm_u32(REMOCON_MNG_P));
    NV_R(26, R(3));
    NV_R(29, gm_u32(INFO_P));
    NV_R(30, R(3) + 20);
    NV_R(27, 5);
    NV_R(31, 0x80370000u);
    NV_R(25, 1);
    NV_R(24, 0);
    for (;;) {
        R(3) = gm_u32(R(30) + 1556);
        R(4) = R(27) - 5;
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        int skip_11 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + 4);
            { uint32_t ea_ = R(3) + 92; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A091Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 6256;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A0930u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                skip_11 = 1;
            }
            if (!skip_11) {
                R(3) = gm_u32(R(30) + 1556);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
                R(0) = gm_u8(R(26) + 1673);
                if (CMPS(R(0), 0) == 0) {
                    skip_11 = 1;
                }
                if (!skip_11) {
                    gm_set_u32(R(29) + 900, R(24));
                    skip_11 = 1;
                }
            }
        }
        if (!skip_11) {
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + 4);
            { uint32_t ea_ = R(3) + 92; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A0978u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 6256;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A098Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(30) + 1556);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
                R(0) = gm_u32(R(29) + 900);
                if (CMPS(R(0), 1) < 0) {
                    gm_set_u32(R(29) + 900, R(25));
                }
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 8);
        NV_R(29, R(29) + 4);
        if (CR_BIT(ctx, 1)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x807A09F0: (this, i, j): word j of row i (16 bytes a row) of the rodata table 0x80935340 (by use) */
static void np_tableAt(GM_CTX) {
    R(0) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    R(6) = NP_RO_5340;
    R(3) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(0) = R(6) + R(0);
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x807A0A10: for the four players: fn_2_33240(this, + 1732 - 1, i) into + 1700 .. and + 1716 .. (by use) */
static void np_setupSlots(GM_CTX) {
    I2_FN(0x807A0A10u);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, R(28));
    R(4) = gm_u32(R(3) + 1732);
    NV_R(30, R(4) - 1);
    for (;;) {
        R(3) = R(28);
        R(4) = R(30);
        R(5) = R(29);
        BL(0x807A0A50u, hle_fn_2_33240);
        NV_R(29, R(29) + 1);
        gm_set_u32(R(31) + 1716, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        gm_set_u32(R(31) + 1700, R(3));
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x807A0A90: probably the slots' positions (+ 1700 ..; CrapUpPositions) (by use) */
static void np_placeSlots(GM_CTX) {
    I2_FN(0x807A0A90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(4) = 0x80930000u;
    NV_R(28, R(3));
    LFS(31, F_0_532C);
    NV_R(31, R(28));
    NV_R(29, 0);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 1700);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
        STFS(sp + 20, 31);
        STFS(sp + 24, 31);
        STFS(sp + 28, 31);
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = sp + 8;
            R(5) = R(28) + R(0);
            R(4) = sp + 20;
            NV_R(26, gm_u32(R(5) + 1500));
            R(5) = gm_u32(R(26) + 144);
            gm_set_u32(sp + 44, R(5));
            R(0) = gm_u32(R(26) + 160);
            gm_set_u32(sp + 60, R(0));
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
            LFS(1, sp + 44);
            LFS(0, sp + 60);
            gm_set_u32(sp + 32, R(27));
            gm_set_u32(sp + 36, R(12));
            gm_set_u32(sp + 40, R(11));
            gm_set_u32(sp + 48, R(10));
            gm_set_u32(sp + 52, R(9));
            gm_set_u32(sp + 56, R(8));
            gm_set_u32(sp + 64, R(7));
            gm_set_u32(sp + 68, R(6));
            gm_set_u32(sp + 72, R(5));
            gm_set_u32(sp + 76, R(0));
            STFS(sp + 20, 1);
            STFS(sp + 24, 0);
            BL(0x807A0B64u, hle_CrapUpPositions__FP7Point3dPC7Point3d);
            LFS(2, sp + 8);
            LFS(1, sp + 12);
            LFS(0, sp + 16);
            STFS(sp + 20, 2);
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
        }
        R(0) = gm_u32(R(28) + 116);
        NV_R(29, R(29) + 1);
        LFS(0, sp + 20);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        R(3) = R(0) + R(30);
        NV_R(31, R(31) + 4);
        STFS(R(3) + 676, 0);
        LFS(0, sp + 24);
        STFS(R(3) + 680, 0);
        LFS(0, sp + 28);
        STFS(R(3) + 684, 0);
        R(0) = gm_u32(R(28) + 120);
        LFS(0, sp + 20);
        R(3) = R(0) + R(30);
        STFS(R(3) + 676, 0);
        LFS(0, sp + 24);
        STFS(R(3) + 680, 0);
        LFS(0, sp + 28);
        STFS(R(3) + 684, 0);
        R(0) = gm_u32(R(28) + 124);
        LFS(0, sp + 20);
        R(3) = R(0) + R(30);
        STFS(R(3) + 676, 0);
        LFS(0, sp + 24);
        STFS(R(3) + 680, 0);
        LFS(0, sp + 28);
        STFS(R(3) + 684, 0);
        R(0) = gm_u32(R(28) + 128);
        LFS(0, sp + 20);
        R(3) = R(0) + R(30);
        NV_R(30, R(30) + 12);
        STFS(R(3) + 676, 0);
        LFS(0, sp + 24);
        STFS(R(3) + 680, 0);
        LFS(0, sp + 28);
        STFS(R(3) + 684, 0);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 112;
}

/* 0x807A0C30: the joined players' choices (+ 1760 .. for + 1680 .. = 3) into the global 0x80354E60 .. and a flag each on the stack (by use) */
static void np_storeChoices(GM_CTX) {
    GM_FN(0x807A0C30u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0;
    R(5) = gm_u32(R(3) + 1680);
    R(6) = PY_PLAYER_TYPE;
    gm_set_u32(sp + 8, R(0));
    R(4) = sp + 8;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 3);
    R(0) = 1;
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(3) + 1760);
        gm_set_u32(R(6) + 0, R(5));
        gm_set_u8(R(4) + R(5), (uint8_t)R(0));
    }
    R(5) = gm_u32(R(3) + 1684);
    if (CMPS(R(5), 3) == 0) {
        R(5) = gm_u32(R(3) + 1764);
        gm_set_u32(R(6) + 4, R(5));
        gm_set_u8(R(4) + R(5), (uint8_t)R(0));
    }
    R(5) = gm_u32(R(3) + 1688);
    if (CMPS(R(5), 3) == 0) {
        R(5) = gm_u32(R(3) + 1768);
        gm_set_u32(R(6) + 8, R(5));
        gm_set_u8(R(4) + R(5), (uint8_t)R(0));
    }
    R(5) = gm_u32(R(3) + 1692);
    if (CMPS(R(5), 3) == 0) {
        R(5) = gm_u32(R(3) + 1772);
        gm_set_u32(R(6) + 12, R(5));
        gm_set_u8(R(4) + R(5), (uint8_t)R(0));
    }
    R(0) = 4;
    R(4) = 1;
    R(5) = PY_PLAYER_TYPE;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(3) + 1680);
        if (CMPS(R(0), 3) != 0) {
            R(0) = gm_u8(sp + 8);
            R(6) = 0;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            int skip_12 = 0;
            if (CR_BIT(ctx, 2)) {
                gm_set_u8(sp + 8, (uint8_t)R(4));
                skip_12 = 1;
            }
            if (!skip_12) {
                R(0) = gm_u8(sp + 9);
                R(6) = 1;
                if (CMPS(R(0), 0) == 0) {
                    gm_set_u8(sp + 9, (uint8_t)R(4));
                    skip_12 = 1;
                }
                if (!skip_12) {
                    R(0) = gm_u8(sp + 10);
                    R(6) = 2;
                    if (CMPS(R(0), 0) == 0) {
                        gm_set_u8(sp + 10, (uint8_t)R(4));
                        skip_12 = 1;
                    }
                    if (!skip_12) {
                        R(0) = gm_u8(sp + 11);
                        R(6) = 3;
                        if (CMPS(R(0), 0) == 0) {
                            gm_set_u8(sp + 11, (uint8_t)R(4));
                            skip_12 = 1;
                        }
                        if (!skip_12) {
                            R(6) = 4;
                        }
                    }
                }
            }
            if (CMPS(R(6), 4) >= 0) {
                R(6) = 3;
            }
            gm_set_u32(R(5) + 0, R(6));
        }
        R(3) = R(3) + 4;
        R(5) = R(5) + 4;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
}

/* 0x807A0D60: whether to go back: with the u16 0x80428732 = 3 the remote's button 0x900, else dGameCom's CheckIfMenuShouldBeCancelledForSpecifiedWiimote (by use) */
static void np_cancelPressed(GM_CTX) {
    I2_FN(0x807A0D60u);
    R(3) = 0x80430000u;
    R(0) = ld16(base, (NOW_SCENE));
    if (CMPU(R(0), 0x3u) == 0) {
        R(3) = 0x80430000u;
        R(4) = 2304;
        R(3) = gm_u32(R(3) - 23448);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A0D98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    R(3) = 0;
    BL(0x807A0DB0u, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x807A0DE0: dNumberOfPeopleChange_c::initializeState_InitialSetup (its StateID's, sinit) */
static void np_initializeState_InitialSetup(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1671, (uint8_t)R(0));
    gm_set_u8(R(3) + 1673, (uint8_t)R(0));
}

/* 0x807A0DF0: dNumberOfPeopleChange_c::executeState_InitialSetup (its StateID's, sinit) */
static void np_executeState_InitialSetup(GM_CTX) {
    I2_FN(0x807A0DF0u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(30, R(3));
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    NV_R(31, gm_u32(INFO_P));
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x807A0E28u, hle_fn_800BB130);
    }
    R(0) = 1;
    gm_set_u8(R(31) + 2812, (uint8_t)R(0));
    R(0) = 0;
    R(4) = 0x80350000u;
    gm_set_u32(R(30) + 1696, R(0));
    { uint32_t ea_ = R(4) + 20064; R(0) = ld32(base, ea_); R(4) = ea_; }
    gm_set_u32(R(30) + 1760, R(0));
    gm_set_u32(R(30) + 1776, R(0));
    R(0) = gm_u32(R(31) + 900);
    gm_set_u32(R(30) + 1680, R(0));
    if (CMPS(R(0), 3) == 0) {
        R(3) = gm_u32(R(30) + 1696);
        R(0) = R(3) + 1;
        gm_set_u32(R(30) + 1696, R(0));
    }
    R(0) = gm_u32(R(4) + 4);
    gm_set_u32(R(30) + 1764, R(0));
    gm_set_u32(R(30) + 1780, R(0));
    R(0) = gm_u32(R(31) + 904);
    gm_set_u32(R(30) + 1684, R(0));
    if (CMPS(R(0), 3) == 0) {
        R(3) = gm_u32(R(30) + 1696);
        R(0) = R(3) + 1;
        gm_set_u32(R(30) + 1696, R(0));
    }
    R(0) = gm_u32(R(4) + 8);
    R(5) = R(30) + 8;
    gm_set_u32(R(30) + 1768, R(0));
    R(6) = R(31) + 8;
    gm_set_u32(R(30) + 1784, R(0));
    R(0) = gm_u32(R(31) + 908);
    gm_set_u32(R(30) + 1688, R(0));
    if (CMPS(R(0), 3) == 0) {
        R(3) = gm_u32(R(30) + 1696);
        R(0) = R(3) + 1;
        gm_set_u32(R(30) + 1696, R(0));
    }
    R(0) = gm_u32(R(4) + 12);
    gm_set_u32(R(5) + 1764, R(0));
    gm_set_u32(R(5) + 1780, R(0));
    R(0) = gm_u32(R(6) + 904);
    gm_set_u32(R(5) + 1684, R(0));
    if (CMPS(R(0), 3) == 0) {
        R(3) = gm_u32(R(30) + 1696);
        R(0) = R(3) + 1;
        gm_set_u32(R(30) + 1696, R(0));
    }
    R(3) = R(30);
    BL(0x807A0EECu, hle_fn_2_33260);
    R(7) = 0x80930000u;
    R(3) = 0x80930000u;
    LFS(2, F_200);
    LFS(0, F_50);
    R(6) = 4;
    R(5) = R(30);
    R(4) = PY_PLAYER_TYPE;
    R(0) = R(30) + 1680;
    R(9) = R(30) + 1696;
    R(3) = 1;
    R(7) = -1;
    ctx->ctr = R(6);
    for (;;) {
        R(6) = gm_u32(R(5) + 1680);
        R(8) = gm_u32(R(4) + 0);
        if (CMPS(R(6), 3) == 0) {
            R(6) = rotl32(R(8), 2) & 0xFFFFFFFCu;
            R(6) = R(30) + R(6);
            R(6) = gm_u32(R(6) + 1612);
            gm_set_u8(R(6) + 609, (uint8_t)R(3));
            LFS(1, R(6) + 176);
            FS(1, F(1) + F(2));
            STFS(R(6) + 176, 1);
        }
        R(6) = rotl32(R(8), 2) & 0xFFFFFFFCu;
        R(4) = R(4) + 4;
        R(6) = R(30) + R(6);
        R(6) = gm_u32(R(6) + 1612);
        gm_set_u8(R(6) + 615, (uint8_t)R(3));
        R(6) = gm_u32(R(5) + 116);
        gm_set_u32(R(6) + 640, R(0));
        R(6) = gm_u32(R(5) + 116);
        R(8) = gm_u32(R(5) + 132);
        gm_set_u32(R(6) + 116, R(8));
        R(6) = gm_u32(R(5) + 116);
        R(8) = gm_u32(R(5) + 148);
        gm_set_u32(R(6) + 120, R(8));
        R(6) = gm_u32(R(5) + 116);
        R(8) = gm_u32(R(5) + 164);
        gm_set_u32(R(6) + 124, R(8));
        R(6) = gm_u32(R(5) + 132);
        R(8) = gm_u32(R(5) + 164);
        gm_set_u32(R(6) + 520, R(8));
        R(6) = gm_u32(R(5) + 116);
        R(8) = gm_u32(R(30) + 1732);
        gm_set_u32(R(6) + 744, R(8));
        R(6) = gm_u32(R(5) + 116);
        gm_set_u32(R(6) + 648, R(9));
        R(6) = gm_u32(R(5) + 116);
        R(8) = gm_u32(R(30) + 1612);
        gm_set_u32(R(6) + 128, R(8));
        R(6) = gm_u32(R(5) + 116);
        R(8) = gm_u32(R(30) + 1616);
        gm_set_u32(R(6) + 132, R(8));
        R(6) = gm_u32(R(5) + 116);
        R(8) = gm_u32(R(30) + 1620);
        gm_set_u32(R(6) + 136, R(8));
        R(6) = gm_u32(R(5) + 116);
        R(8) = gm_u32(R(30) + 1624);
        gm_set_u32(R(6) + 140, R(8));
        gm_set_u32(R(5) + 1744, R(7));
        R(8) = gm_u32(R(5) + 164);
        R(10) = gm_u32(R(8) + 540);
        R(6) = gm_u8(R(10) + 187);
        R(6) = R(6) & 0xFEu;
        R(6) = R(6) | 0x1u;
        gm_set_u8(R(10) + 187, (uint8_t)R(6));
        R(8) = gm_u32(R(8) + 544);
        R(6) = gm_u8(R(8) + 187);
        R(6) = R(6) & 0xFEu;
        R(6) = R(6) | 0x1u;
        gm_set_u8(R(8) + 187, (uint8_t)R(6));
        R(6) = gm_u32(R(5) + 1612);
        STFS(R(6) + 604, 0);
        R(6) = gm_u32(R(5) + 116);
        R(5) = R(5) + 4;
        STFS(R(6) + 752, 0);
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u32(R(30) + 1744, R(0));
    R(3) = 0x80430000u;
    R(0) = ld16(base, (NOW_SCENE));
    if (CMPU(R(0), 0x3u) == 0) {
        R(3) = gm_u32(R(30) + 1564);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 1568);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 1572);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 1540);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 1544);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    } else {
        R(3) = gm_u32(R(30) + 1572);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 1564);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 1568);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 1540);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 1544);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        BL(0x807A10F8u, hle_getMesRes__10dMessage_cFv);
        R(0) = gm_u32(R(30) + 1732);
        R(4) = R(3);
        gm_set_u32(R(31) + 972, R(0));
        R(5) = 2;
        R(6) = 28;
        R(7) = 0;
        R(3) = gm_u32(R(30) + 1544);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x807A111Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    }
    R(3) = R(30) + NP_LAYOUT;
    BL(0x807A1124u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30) + NP_LAYOUT;
    R(4) = 2;
    R(5) = 0;
    BL(0x807A1134u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(30) + NP_LAYOUT;
    R(4) = 3;
    R(5) = 0;
    BL(0x807A1144u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(6) = gm_u32(R(30) + 1496);
    R(0) = 0;
    R(3) = R(30) + NP_STATE;
    R(5) = gm_u8(R(6) + 187);
    R(4) = NP_SID_ONSTAGEANIMEENDWAIT;
    R(5) = R(5) & 0xFEu;
    R(5) = R(5) | 0x1u;
    gm_set_u8(R(6) + 187, (uint8_t)R(5));
    gm_set_u8(R(30) + 1664, (uint8_t)R(0));
    R(12) = gm_u32(R(30) + NP_STATE);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A117Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807A11A0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094B660 + 0x68) */
static void np_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A11B0: dNumberOfPeopleChange_c::finalizeState_InitialSetup (its StateID's, sinit) */
static void np_finalizeState_InitialSetup(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 1;
    R(4) = gm_u32(REMOCON_MNG_P);
    R(3) = gm_u32(R(4) + 4);
    gm_set_u8(R(3) + 84, (uint8_t)R(0));
    R(3) = gm_u32(R(4) + 8);
    gm_set_u8(R(3) + 84, (uint8_t)R(0));
    R(3) = gm_u32(R(4) + 12);
    gm_set_u8(R(3) + 84, (uint8_t)R(0));
    R(3) = gm_u32(R(4) + 16);
    gm_set_u8(R(3) + 84, (uint8_t)R(0));
}

/* 0x807A11E0: dNumberOfPeopleChange_c::initializeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void nop_initializeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807A11E0u);
    R(4) = 1;
    R(5) = 0;
    NV_R(31, R(3));
    NV_R(30, 0);
    NV_R(29, 1);
    gm_set_u8(R(3) + 1671, R(29));
    gm_set_u8(R(3) + 1672, R(30));
    R(3) = R(3) + 1028;
    BL(0x807A121Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 1028;
    R(4) = 0;
    R(5) = 0;
    BL(0x807A122Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = 0x80930000u;
    R(8) = R(31) + 4;
    LFS(0, F_0_532C);
    R(6) = R(31) + 1744;
    R(5) = R(31) + 1760;
    R(4) = R(31) + 1776;
    R(9) = 1;
    R(7) = 3;
    for (;;) {
        R(0) = gm_u32(R(31) + 1732);
        cr_cmp_s(ctx, 0, (int32_t)R(9), (int32_t)R(0));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            R(3) = gm_u32(R(8) + 116);
            R(9) = R(9) + 1;
            gm_set_u8(R(3) + 661, R(29));
            R(3) = gm_u32(R(8) + 164);
            gm_set_u32(R(3) + 572, R(30));
            gm_set_u8(R(3) + 569, R(29));
            gm_set_u32(R(3) + 584, R(7));
            gm_set_u32(R(3) + 588, R(30));
            STFS(R(3) + 564, 0);
            R(3) = gm_u32(R(8) + 116);
            gm_set_u32(R(3) + 644, R(6));
            R(3) = gm_u32(R(8) + 116);
            gm_set_u32(R(3) + 652, R(5));
            R(3) = gm_u32(R(8) + 116);
            R(8) = R(8) + 4;
            gm_set_u32(R(3) + 656, R(4));
        } else {
            NV_R(29, R(31));
            NV_R(30, 0);
            for (;;) {
                R(3) = gm_u32(R(29) + 1612);
                R(3) = gm_u32(R(3) + 296);
                R(3) = gm_u32(R(3) + 4);
                R(12) = gm_u32(R(3));
                R(12) = gm_u32(R(12) + 172);
                ctx->ctr = R(12);
                { ctx->lr = 0x807A12C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                NV_R(30, R(30) + 1);
                NV_R(29, R(29) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
                if (CR_BIT(ctx, 0)) {
                    GM_LOOP();
                } else {
                    R(3) = 0x80430000u;
                    R(0) = gm_u16(NOW_SCENE);
                    if (CMPU(R(0), 0x3u) != 0) {
                        return;
                    } else {
                        R(3) = gm_u32(R(31) + 1612);
                        R(0) = 1;
                        gm_set_u8(R(3) + 618, R(0));
                        return;
                    }
                }
            }
        }
    }
}

/* 0x807A1310: dNumberOfPeopleChange_c::executeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void np_executeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807A1310u);
    R(4) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + NP_LAYOUT;
    BL(0x807A1330u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + NP_LAYOUT;
        R(4) = 0;
        BL(0x807A1344u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + NP_STATE);
            R(3) = R(31) + NP_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = NP_SID_INFOONSTAGEANIMEENDWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807A136Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807A1380: dNumberOfPeopleChange_c::finalizeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void np_finalizeState_OnStageAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 1612);
    R(0) = 0;
    gm_set_u8(R(3) + 1671, (uint8_t)R(0));
    gm_set_u8(R(4) + 615, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 1616);
    gm_set_u8(R(4) + 615, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 1620);
    gm_set_u8(R(4) + 615, (uint8_t)R(0));
    R(3) = gm_u32(R(3) + 1624);
    gm_set_u8(R(3) + 615, (uint8_t)R(0));
}

/* 0x807A13B0: dNumberOfPeopleChange_c::initializeState_InfoOnStageAnimeEndWait (its StateID's, sinit) */
static void np_initializeState_InfoOnStageAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807A13C0: dNumberOfPeopleChange_c::executeState_InfoOnStageAnimeEndWait (its StateID's, sinit) */
static void np_executeState_InfoOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807A13C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80430000u;
    R(0) = ld16(base, (NOW_SCENE));
    NV_R(26, R(3));
    NV_R(29, NP_BSS_44E0);
    if (CMPU(R(0), 0x3u) == 0) {
        NV_R(27, 0);
        NV_R(28, 0);
        NV_R(30, 0x80430000u);
        NV_R(31, 0x80370000u);
        for (;;) {
            R(0) = gm_u32(R(30) - 24536);
            R(3) = R(0) + R(28);
            R(3) = gm_u32(R(3) + 4);
            { uint32_t ea_ = R(3) + 92; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A141Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 6256;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A1430u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(27);
                BL(0x807A1440u, hle_PlayerEnterCheck__8dGameComFi);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 0x80430000u;
                    R(4) = R(27);
                    R(3) = gm_u32(R(3) - 23848);
                    BL(0x807A1458u, hle_fn_8010E600);
                    R(11) = sp + 32;
                    return;
                }
            }
            NV_R(27, R(27) + 1);
            NV_R(28, R(28) + 4);
            if (CMPS(R(27), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = gm_u32(R(26) + 1696);
    R(0) = gm_u32(R(26) + 1732);
    if (CMPS(R(3), R(0)) >= 0) {
        R(3) = 0x80430000u;
        R(0) = ld16(base, (NOW_SCENE));
        if (CMPU(R(0), 0x3u) == 0) {
            R(3) = R(26);
            BL(0x807A1494u, hle_fn_2_332E0);
            R(12) = gm_u32(R(26) + NP_STATE);
            R(3) = R(26) + NP_STATE;
            R(4) = R(29) + 272;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A14ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 32;
            return;
        }
        R(12) = gm_u32(R(26) + NP_STATE);
        R(3) = R(26) + NP_STATE;
        R(4) = R(29) + 400;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A14C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 32;
        return;
    }
    R(12) = gm_u32(R(26) + NP_STATE);
    R(3) = R(26) + NP_STATE;
    R(4) = R(29) + 208;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A14E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 32;
}

/* 0x807A1500: dNumberOfPeopleChange_c::finalizeState_InfoOnStageAnimeEndWait (its StateID's, sinit) */
static void np_finalizeState_InfoOnStageAnimeEndWait(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1673, (uint8_t)R(0));
}

/* 0x807A1510: dNumberOfPeopleChange_c::initializeState_NowEntrantRecruit (its StateID's, sinit) */
static void nop_initializeState_NowEntrantRecruit(GM_CTX) {
    R(5) = 1;
    gm_set_u8(R(3) + 1664, R(5));
    R(6) = R(3) + 4;
    R(7) = 1;
    for (;;) {
        R(0) = gm_u32(R(3) + 1732);
        cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
        if (CR_BIT(ctx, 0)) {
            GM_LOOP();
            R(4) = gm_u32(R(6) + 116);
            R(6) = R(6) + 4;
            R(7) = R(7) + 1;
            gm_set_u8(R(4) + 665, R(5));
        } else {
            hle_fn_2_332E0(ctx, base);
            return;
        }
    }
}

/* 0x807A1550: dNumberOfPeopleChange_c::executeState_NowEntrantRecruit (its StateID's, sinit) */
static void nop_executeState_NowEntrantRecruit(GM_CTX) {
    I2_FN(0x807A1550u);
    R(4) = R(3) + 4;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 1732);
    R(0) = R(5) - 1;
    ctx->ctr = R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
    if (CR_BIT(ctx, 1)) {
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(3) = gm_u32(R(4) + 116);
            R(0) = gm_u8(R(3) + 662);
            if (CMPS(R(0), 0) != 0) {
                return;
            } else {
                R(4) = R(4) + 4;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
        }
    }
    R(3) = R(31);
    BL(0x807A15A0u, hle_fn_2_335B0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u16(NOW_SCENE);
        if (CMPU(R(0), 0x3u) == 0) {
            return;
        } else {
            R(3) = gm_u32(R(31) + 1732);
            R(4) = R(31) + 4;
            R(0) = R(3) - 1;
            ctx->ctr = R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
            if (CR_BIT(ctx, 1)) {
                R(0) = R(0) | 0x0u;
                for (;;) {
                    R(3) = gm_u32(R(4) + 116);
                    R(0) = gm_u8(R(3) + 666);
                    if (CMPS(R(0), 0) == 0) {
                        return;
                    } else {
                        R(4) = R(4) + 4;
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                }
            }
            R(5) = R(31) + 4;
            R(6) = 1;
            R(4) = 1;
            for (;;) {
                R(0) = gm_u32(R(31) + 1732);
                cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                if (CR_BIT(ctx, 0)) {
                    GM_LOOP();
                    R(3) = gm_u32(R(5) + 116);
                    R(5) = R(5) + 4;
                    R(6) = R(6) + 1;
                    gm_set_u8(R(3) + 667, R(4));
                } else {
                    R(12) = gm_u32(R(31) + 1436);
                    R(3) = R(31) + 1436;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = NP_SID_INFOWINDOWEXITWAIT;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807A16E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
        }
    } else {
        R(3) = 0x80430000u;
        R(0) = gm_u16(NOW_SCENE);
        if (CMPU(R(0), 0x3u) != 0) {
            R(4) = 122;
            R(3) = gm_u32(SND_AUDIO_MGR_P);
            R(5) = 1;
            BL(0x807A15E4u, hle_startSystemSe__11SndAudioMgrFUiUl);
        } else {
            R(4) = 121;
            R(3) = gm_u32(SND_AUDIO_MGR_P);
            R(5) = 1;
            BL(0x807A15CCu, hle_startSystemSe__11SndAudioMgrFUiUl);
        }
        R(3) = 0x80430000u;
        R(0) = gm_u16(NOW_SCENE);
        if (CMPU(R(0), 0x3u) != 0) {
            R(0) = 1;
            gm_set_u32(R(31) + 1736, R(0));
        } else {
            R(0) = 0;
            gm_set_u32(R(31) + 1736, R(0));
        }
        R(5) = R(31) + 4;
        R(6) = 1;
        R(4) = 1;
        for (;;) {
            R(0) = gm_u32(R(31) + 1732);
            cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                R(3) = gm_u32(R(5) + 116);
                R(5) = R(5) + 4;
                R(6) = R(6) + 1;
                gm_set_u8(R(3) + 667, R(4));
            } else {
                R(12) = gm_u32(R(31) + 1436);
                R(3) = R(31) + 1436;
                R(12) = gm_u32(R(12) + 24);
                R(4) = NP_SID_EXITANIMEENDCHECK;
                ctx->ctr = R(12);
                { ctx->lr = 0x807A1650u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
        }
    }
}

/* 0x807A1700: dNumberOfPeopleChange_c::finalizeState_NowEntrantRecruit (its StateID's, sinit) */
static void np_finalizeState_NowEntrantRecruit(GM_CTX) {
    return;
}

/* 0x807A1710: dNumberOfPeopleChange_c::initializeState_StoryModeCourseSelectExitWait (its StateID's, sinit) */
static void np_initializeState_StoryModeCourseSelectExitWait(GM_CTX) {
    R(5) = 1;
    gm_set_u8(R(3) + 1664, (uint8_t)R(5));
    R(6) = R(3) + FB_PARAM;
    R(7) = 1;
    for (;;) {
        R(0) = gm_u32(R(3) + 1732);
        if (CMPS(R(7), R(0)) >= 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(6) + 116);
        R(7) = R(7) + 1;
        gm_set_u8(R(4) + 661, (uint8_t)R(5));
        R(4) = gm_u32(R(6) + 116);
        R(6) = R(6) + 4;
        gm_set_u8(R(4) + 665, (uint8_t)R(5));
    }
}

/* 0x807A1750: dNumberOfPeopleChange_c::executeState_StoryModeCourseSelectExitWait (its StateID's, sinit) */
static void np_executeState_StoryModeCourseSelectExitWait(GM_CTX) {
    I2_FN(0x807A1750u);
    R(4) = R(3) + FB_PARAM;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 1732);
    R(0) = R(5) - 1;
    ctx->ctr = R(0);
    if (CMPS(R(5), 1) > 0) {
        for (;;) {
            R(3) = gm_u32(R(4) + 116);
            R(0) = gm_u8(R(3) + 662);
            if (CMPS(R(0), 0) != 0) {
                return;
            }
            R(4) = R(4) + 4;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    }
    R(3) = R(31);
    BL(0x807A17A0u, hle_fn_2_335B0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(0) = ld16(base, (NOW_SCENE));
        if (CMPU(R(0), 0x3u) == 0) {
            R(3) = 0x80430000u;
            R(4) = 121;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x807A17CCu, hle_startSystemSe__11SndAudioMgrFUiUl);
        } else {
            R(3) = 0x80430000u;
            R(4) = 122;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x807A17E4u, hle_startSystemSe__11SndAudioMgrFUiUl);
        }
        R(0) = 0;
        gm_set_u32(R(31) + 1736, R(0));
        R(5) = R(31) + FB_PARAM;
        R(6) = 1;
        R(4) = 1;
        for (;;) {
            R(0) = gm_u32(R(31) + 1732);
            if (CMPS(R(6), R(0)) >= 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(5) + 116);
            R(5) = R(5) + 4;
            R(6) = R(6) + 1;
            gm_set_u8(R(3) + 667, (uint8_t)R(4));
        }
        R(12) = gm_u32(R(31) + NP_STATE);
        R(3) = R(31) + NP_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = NP_SID_EXITANIMEENDCHECK;
        ctx->ctr = R(12);
        { ctx->lr = 0x807A1838u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807A1850: dNumberOfPeopleChange_c::finalizeState_StoryModeCourseSelectExitWait (its StateID's, sinit) */
static void np_finalizeState_StoryModeCourseSelectExitWait(GM_CTX) {
    return;
}

/* 0x807A1860: dNumberOfPeopleChange_c::initializeState_InfoWindowExitWait (its StateID's, sinit) */
static void np_initializeState_InfoWindowExitWait(GM_CTX) {
    return;
}

/* 0x807A1870: dNumberOfPeopleChange_c::executeState_InfoWindowExitWait (its StateID's, sinit) */
static void np_executeState_InfoWindowExitWait(GM_CTX) {
    { uint32_t ea_ = R(3) + NP_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = NP_SID_BUTTONONSTAGEANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A1890: dNumberOfPeopleChange_c::finalizeState_InfoWindowExitWait (its StateID's, sinit) */
static void np_finalizeState_InfoWindowExitWait(GM_CTX) {
    return;
}

/* 0x807A18A0: dNumberOfPeopleChange_c::initializeState_ButtonOnStageAnimeEndWait (its StateID's, sinit) */
static void np_initializeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807A18A0u);
    R(4) = 4;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + NP_LAYOUT;
    BL(0x807A18C4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + NP_LAYOUT;
    R(4) = 2;
    R(5) = 0;
    BL(0x807A18D4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + NP_LAYOUT;
    R(4) = 5;
    R(5) = 0;
    BL(0x807A18E4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + NP_LAYOUT;
    R(4) = 3;
    R(5) = 0;
    BL(0x807A18F4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(R(31) + 1612);
    R(5) = 1;
    R(0) = 0;
    gm_set_u8(R(3) + 614, (uint8_t)R(5));
    R(4) = gm_u32(R(31) + 164);
    R(6) = gm_u32(R(4) + 540);
    R(3) = gm_u8(R(6) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(3));
    R(4) = gm_u32(R(4) + 544);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(3));
    R(3) = gm_u32(R(31) + 1616);
    gm_set_u8(R(3) + 614, (uint8_t)R(5));
    R(4) = gm_u32(R(31) + 168);
    R(6) = gm_u32(R(4) + 540);
    R(3) = gm_u8(R(6) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(3));
    R(4) = gm_u32(R(4) + 544);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(3));
    R(3) = gm_u32(R(31) + 1620);
    gm_set_u8(R(3) + 614, (uint8_t)R(5));
    R(4) = gm_u32(R(31) + 172);
    R(6) = gm_u32(R(4) + 540);
    R(3) = gm_u8(R(6) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(3));
    R(4) = gm_u32(R(4) + 544);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(3));
    R(3) = gm_u32(R(31) + 1624);
    gm_set_u8(R(3) + 614, (uint8_t)R(5));
    R(6) = gm_u32(R(31) + 176);
    R(4) = gm_u32(R(6) + 540);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(3));
    R(4) = gm_u32(R(6) + 544);
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(3));
    gm_set_u8(R(31) + 1672, (uint8_t)R(5));
    gm_set_u8(R(31) + 1664, (uint8_t)R(0));
}

/* 0x807A19D0: dNumberOfPeopleChange_c::executeState_ButtonOnStageAnimeEndWait (its StateID's, sinit) */
static void np_executeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807A19D0u);
    R(4) = 4;
    NV_R(31, R(3));
    R(3) = R(3) + NP_LAYOUT;
    BL(0x807A19F0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + NP_LAYOUT;
        R(4) = 2;
        BL(0x807A1A04u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31) + NP_LAYOUT;
            R(4) = 5;
            BL(0x807A1A18u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31) + NP_LAYOUT;
                R(4) = 3;
                BL(0x807A1A2Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 0;
                    R(0) = -1;
                    gm_set_u32(R(31) + 1736, R(3));
                    R(3) = R(31) + NP_STATE;
                    gm_set_u32(R(31) + 1740, R(0));
                    R(4) = NP_SID_BUTTONCHANGEANIMEENDWAIT;
                    R(12) = gm_u32(R(31) + NP_STATE);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807A1A64u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x807A1A80: dNumberOfPeopleChange_c::finalizeState_ButtonOnStageAnimeEndWait (its StateID's, sinit) */
static void np_finalizeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807A1A90: dNumberOfPeopleChange_c::initializeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void np_initializeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x807A1A90u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1740);
    if (CMPS(R(4), 0) >= 0) {
        R(4) = R(4) + 12;
        R(5) = 0;
        R(3) = R(3) + 1028;
        BL(0x807A1AC0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(4) = gm_u32(R(31) + 1736);
    R(3) = R(31) + NP_LAYOUT;
    R(5) = 0;
    R(4) = R(4) + 6;
    BL(0x807A1AD4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x807A1AF0: dNumberOfPeopleChange_c::executeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void np_executeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x807A1AF0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1740);
    if (CMPS(R(4), 0) >= 0) {
        R(3) = R(3) + 1028;
        R(4) = R(4) + 12;
        BL(0x807A1B1Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
    }
    R(4) = gm_u32(R(31) + 1736);
    R(3) = R(31) + NP_LAYOUT;
    R(4) = R(4) + 6;
    BL(0x807A1B34u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + NP_STATE);
        R(3) = R(31) + NP_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = NP_SID_BUTTONSELECT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807A1B58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807A1B70: dNumberOfPeopleChange_c::finalizeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void np_finalizeState_ButtonChangeAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807A1B80: dNumberOfPeopleChange_c::initializeState_ButtonSelect (its StateID's, sinit) */
static void np_initializeState_ButtonSelect(GM_CTX) {
    R(0) = gm_u32(R(3) + 1736);
    R(4) = 0;
    R(5) = 0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 1556);
    hle_SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib(ctx, base); return;
}

/* 0x807A1BA0: dNumberOfPeopleChange_c::executeState_ButtonSelect (its StateID's, sinit) */
static void nop_executeState_ButtonSelect(GM_CTX) {
    I2_FN(0x807A1BA0u);
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 1736);
    R(4) = gm_u32(GAMEKEY_P);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(31, R(5));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 1) == 0) {
            R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(4) + R(0);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 28);
            R(0) = R(0) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 0);
            }
        }
    } else {
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(4) + R(0);
        R(3) = gm_u32(R(3) + 4);
        R(0) = gm_u32(R(3) + 28);
        R(0) = R(0) & 0x8u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(31, 1);
        }
    }
    if (CMPS(R(5), R(31)) == 0) {
        R(4) = 2304;
        R(3) = gm_u32(MPAD_G_CURRENTCORE);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A1C88u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            return;
        } else {
            R(0) = gm_u32(R(30) + 1736);
            if (CMPS(R(0), 0) != 0) {
                R(4) = 122;
                R(3) = gm_u32(SND_AUDIO_MGR_P);
                R(5) = 1;
                BL(0x807A1D0Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
            } else {
                NV_R(31, 0x80430000u);
                R(4) = 121;
                R(3) = gm_u32(SND_AUDIO_MGR_P);
                R(5) = 1;
                BL(0x807A1CB0u, hle_startSystemSe__11SndAudioMgrFUiUl);
                R(3) = 0x80430000u;
                R(0) = gm_u32(DINFO_C_MGAMEFLAG);
                R(0) = R(0) & 0x10u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(30) + 1612);
                    R(0) = gm_u32(R(3) + 568);
                    if (CMPS(R(0), 3) != 0) {
                        R(3) = gm_u32(R(31) - 23416);
                        R(4) = 803;
                        R(5) = 1;
                        BL(0x807A1CF4u, hle_startSystemSe__11SndAudioMgrFUiUl);
                    } else {
                        R(3) = gm_u32(R(31) - 23416);
                        R(4) = 804;
                        R(5) = 1;
                        BL(0x807A1CE0u, hle_startSystemSe__11SndAudioMgrFUiUl);
                    }
                }
            }
            R(12) = gm_u32(R(30) + 1436);
            R(3) = R(30) + 1436;
            R(12) = gm_u32(R(12) + 24);
            R(4) = NP_SID_BUTTONDECISION;
            ctx->ctr = R(12);
            { ctx->lr = 0x807A1D28u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    } else {
        R(4) = 120;
        R(3) = gm_u32(SND_AUDIO_MGR_P);
        R(5) = 1;
        BL(0x807A1C40u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(0) = gm_u32(R(30) + 1736);
        gm_set_u32(R(30) + 1740, R(0));
        R(3) = R(30) + 1436;
        R(4) = NP_SID_BUTTONCHANGEANIMEENDWAIT;
        gm_set_u32(R(30) + 1736, R(31));
        R(12) = gm_u32(R(30) + 1436);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A1C68u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
}

/* 0x807A1D40: dNumberOfPeopleChange_c::finalizeState_ButtonSelect (its StateID's, sinit) */
static void np_finalizeState_ButtonSelect(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 23864);
    hle_HideSelectCursor(ctx, base); return;
}

/* 0x807A1D50: dNumberOfPeopleChange_c::initializeState_ButtonDecision (its StateID's, sinit) */
static void np_initializeState_ButtonDecision(GM_CTX) {
    R(4) = gm_u32(R(3) + 1736);
    R(5) = 0;
    R(3) = R(3) + NP_LAYOUT;
    R(4) = R(4) + 10;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x807A1D70: dNumberOfPeopleChange_c::executeState_ButtonDecision (its StateID's, sinit) */
static void nop_executeState_ButtonDecision(GM_CTX) {
    I2_FN(0x807A1D70u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 1028;
    BL(0x807A1D90u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        return;
    } else {
        R(12) = gm_u32(R(31) + 1436);
        R(3) = R(31) + 1436;
        R(12) = gm_u32(R(12) + 24);
        R(4) = NP_SID_EXITANIMEENDCHECK;
        ctx->ctr = R(12);
        { ctx->lr = 0x807A1DB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
}

/* 0x807A1DD0: dNumberOfPeopleChange_c::finalizeState_ButtonDecision (its StateID's, sinit) */
static void np_finalizeState_ButtonDecision(GM_CTX) {
    return;
}

/* 0x807A1DE0: dNumberOfPeopleChange_c::initializeState_ExitAnimeEndCheck (its StateID's, sinit) */
static void np_initializeState_ExitAnimeEndCheck(GM_CTX) {
    I2_FN(0x807A1DE0u);
    R(4) = 0x80430000u;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 1664, (uint8_t)R(0));
    R(0) = ld16(base, (NOW_SCENE));
    if (CMPU(R(0), 0x3u) == 0) {
        R(0) = gm_u8(R(3) + 1672);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 17;
            R(5) = 0;
            R(3) = R(3) + 1028;
            BL(0x807A1E28u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        }
        R(3) = R(31) + NP_LAYOUT;
        R(4) = 16;
        R(5) = 0;
        BL(0x807A1E38u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(0) = 1;
        gm_set_u8(R(31) + 1671, (uint8_t)R(0));
        return;
    }
    R(0) = gm_u32(R(3) + 1736);
    if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u8(R(3) + 1672);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 17;
            R(5) = 0;
            R(3) = R(3) + 1028;
            BL(0x807A1E64u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        }
        R(3) = R(31) + NP_LAYOUT;
        R(4) = 16;
        R(5) = 0;
        BL(0x807A1E74u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(0) = 1;
        gm_set_u8(R(31) + 1671, (uint8_t)R(0));
        return;
    }
    R(0) = gm_u8(R(3) + 1672);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 15;
        R(5) = 0;
        R(3) = R(3) + 1028;
        BL(0x807A1E94u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(3) = R(31) + NP_LAYOUT;
    R(4) = 14;
    R(5) = 0;
    BL(0x807A1EA4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 1671, (uint8_t)R(0));
}

/* 0x807A1EC0: dNumberOfPeopleChange_c::executeState_ExitAnimeEndCheck (its StateID's, sinit) */
static void np_executeState_ExitAnimeEndCheck(GM_CTX) {
    I2_FN(0x807A1EC0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + NP_LAYOUT;
    BL(0x807A1EE0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(31) + 1496);
        R(3) = R(31) + 1436;
        R(0) = gm_u8(R(5) + 187);
        R(4) = NP_SID_INITIALSETUP;
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(5) + 187, (uint8_t)R(0));
        R(12) = gm_u32(R(31) + 1436);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A1F14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u8(R(31) + 1662, (uint8_t)R(0));
        R(3) = 0x80430000u;
        R(8) = gm_u32(INFO_P);
        R(9) = 4;
        R(5) = R(31);
        R(7) = R(8);
        gm_set_u8(R(8) + 2812, (uint8_t)R(0));
        R(4) = NP_RO_52B0;
        R(6) = PY_PLAYER_TYPE;
        R(3) = 0x80430000u;
        R(11) = 1;
        ctx->ctr = R(9);
        for (;;) {
            R(9) = gm_u32(R(31) + 1736);
            if (CMPS(R(9), 1) == 0) {
                R(9) = ld16(base, (R(3) - 30926));
                if (CMPU(R(9), 0xAu) == 0) {
                    R(9) = gm_u32(R(4) + 0);
                    gm_set_u32(R(5) + 1760, R(9));
                    gm_set_u32(R(6) + 0, R(9));
                }
            }
            R(9) = gm_u32(R(6) + 0);
            R(9) = rotl32(R(9), 2) & 0xFFFFFFFCu;
            R(9) = R(31) + R(9);
            R(10) = gm_u32(R(9) + 1612);
            R(9) = gm_u8(R(10) + 609);
            if (CMPS(R(9), 0) != 0) {
                gm_set_u8(R(10) + 617, (uint8_t)R(11));
            }
            gm_set_u32(R(7) + 900, R(0));
            R(4) = R(4) + 4;
            R(6) = R(6) + 4;
            R(7) = R(7) + 4;
            R(12) = gm_u32(R(5) + 164);
            R(10) = gm_u32(R(12) + 524);
            R(9) = gm_u8(R(10) + 187);
            R(9) = R(9) & 0xFEu;
            gm_set_u8(R(10) + 187, (uint8_t)R(9));
            R(10) = gm_u32(R(12) + 528);
            R(9) = gm_u8(R(10) + 187);
            R(9) = R(9) & 0xFEu;
            gm_set_u8(R(10) + 187, (uint8_t)R(9));
            R(10) = gm_u32(R(12) + 532);
            R(9) = gm_u8(R(10) + 187);
            R(9) = R(9) & 0xFEu;
            gm_set_u8(R(10) + 187, (uint8_t)R(9));
            R(10) = gm_u32(R(12) + 536);
            R(9) = gm_u8(R(10) + 187);
            R(9) = R(9) & 0xFEu;
            gm_set_u8(R(10) + 187, (uint8_t)R(9));
            R(9) = gm_u32(R(5) + 164);
            R(5) = R(5) + 4;
            gm_set_u32(R(9) + 572, R(0));
            gm_set_u8(R(9) + 569, (uint8_t)R(0));
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
        R(0) = gm_u32(R(31) + 1736);
        if (CMPS(R(0), 1) == 0) {
            R(0) = gm_u32(R(31) + 1680);
            if (CMPS(R(0), 3) != 0) {
                R(0) = 0;
            }
            gm_set_u32(R(8) + 900, R(0));
            R(0) = gm_u32(R(31) + 1684);
            if (CMPS(R(0), 3) != 0) {
                R(0) = 0;
            }
            gm_set_u32(R(8) + 904, R(0));
            R(3) = R(31) + 8;
            R(4) = R(8) + 8;
            R(0) = gm_u32(R(31) + 1688);
            if (CMPS(R(0), 3) != 0) {
                R(0) = 0;
            }
            gm_set_u32(R(4) + 900, R(0));
            R(0) = gm_u32(R(3) + 1684);
            if (CMPS(R(0), 3) != 0) {
                R(0) = 0;
            }
            gm_set_u32(R(4) + 904, R(0));
        } else {
            R(3) = R(31);
            BL(0x807A206Cu, hle_fn_2_33480);
            R(3) = R(31);
            BL(0x807A2074u, hle_fn_2_33050);
            R(3) = 0x80430000u;
            R(0) = 1;
            R(3) = gm_u32(R(3) - 23848);
            gm_set_u8(R(3) + 2957, (uint8_t)R(0));
        }
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24708);
        NV_R(31, R(3) + 8);
        R(3) = R(31);
        BL(0x807A2098u, hle_fn_8008EEC0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x807A20A8u, hle_fn_8008EDB0);
        }
    }
}

/* 0x807A20C0: dNumberOfPeopleChange_c::finalizeState_ExitAnimeEndCheck (its StateID's, sinit) */
static void np_finalizeState_ExitAnimeEndCheck(GM_CTX) {
    R(4) = gm_u32(R(3) + 1612);
    R(0) = 0;
    R(6) = 1;
    R(5) = 0x80430000u;
    gm_set_u8(R(4) + 614, (uint8_t)R(0));
    R(0) = 0;
    R(4) = gm_u32(R(3) + 1612);
    gm_set_u8(R(4) + 617, (uint8_t)R(6));
    R(4) = gm_u32(R(3) + 116);
    gm_set_u8(R(4) + 664, (uint8_t)R(6));
    R(4) = gm_u32(R(3) + 132);
    gm_set_u8(R(4) + 672, (uint8_t)R(6));
    R(4) = gm_u32(R(3) + 148);
    gm_set_u8(R(4) + 620, (uint8_t)R(6));
    R(4) = ld16(base, (NOW_SCENE));
    if (CMPU(R(4), 0x3u) == 0) {
        R(4) = gm_u32(R(3) + 1612);
        gm_set_u8(R(4) + 618, (uint8_t)R(0));
    }
    R(4) = gm_u32(R(3) + 1616);
    gm_set_u8(R(4) + 614, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 1616);
    gm_set_u8(R(4) + 617, (uint8_t)R(6));
    R(4) = gm_u32(R(3) + 120);
    gm_set_u8(R(4) + 664, (uint8_t)R(6));
    R(4) = gm_u32(R(3) + 136);
    gm_set_u8(R(4) + 672, (uint8_t)R(6));
    R(4) = gm_u32(R(3) + 152);
    gm_set_u8(R(4) + 620, (uint8_t)R(6));
    R(4) = ld16(base, (R(5) - 30926));
    if (CMPU(R(4), 0x3u) == 0) {
        R(4) = gm_u32(R(3) + 1616);
        gm_set_u8(R(4) + 618, (uint8_t)R(0));
    }
    R(4) = gm_u32(R(3) + 1620);
    R(7) = R(3) + 8;
    gm_set_u8(R(4) + 614, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 1620);
    gm_set_u8(R(4) + 617, (uint8_t)R(6));
    R(4) = gm_u32(R(3) + 124);
    gm_set_u8(R(4) + 664, (uint8_t)R(6));
    R(4) = gm_u32(R(3) + 140);
    gm_set_u8(R(4) + 672, (uint8_t)R(6));
    R(4) = gm_u32(R(3) + 156);
    gm_set_u8(R(4) + 620, (uint8_t)R(6));
    R(4) = ld16(base, (R(5) - 30926));
    if (CMPU(R(4), 0x3u) == 0) {
        R(4) = gm_u32(R(7) + 1612);
        gm_set_u8(R(4) + 618, (uint8_t)R(0));
    }
    R(4) = gm_u32(R(7) + 1616);
    gm_set_u8(R(4) + 614, (uint8_t)R(0));
    R(4) = gm_u32(R(7) + 1616);
    gm_set_u8(R(4) + 617, (uint8_t)R(6));
    R(4) = gm_u32(R(7) + 120);
    gm_set_u8(R(4) + 664, (uint8_t)R(6));
    R(4) = gm_u32(R(7) + 136);
    gm_set_u8(R(4) + 672, (uint8_t)R(6));
    R(4) = gm_u32(R(7) + 152);
    gm_set_u8(R(4) + 620, (uint8_t)R(6));
    R(4) = ld16(base, (R(5) - 30926));
    if (CMPU(R(4), 0x3u) == 0) {
        R(4) = gm_u32(R(7) + 1616);
        gm_set_u8(R(4) + 618, (uint8_t)R(0));
    }
    R(0) = 0;
    gm_set_u8(R(3) + 1671, (uint8_t)R(0));
    gm_set_u8(R(3) + 1672, (uint8_t)R(0));
}

/* 0x807A21E0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094B660 + 0x5C) */
static void np_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A21F0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094B660 + 0x64) */
static void np_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A2200: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094B660 + 0x78) */
static void np_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A2210: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void np_stateFct_build(GM_CTX) {
    I2_FN(0x807A2210u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A2240u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807A2270: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void np_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807A2280: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void np_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A22A0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void np_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A22C0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void np_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A22E0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094B660 + 0x6C) */
static void np_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A22F0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094B660 + 0x70) */
static void np_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A2300: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094B660 + 0x74) */
static void np_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A2310: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094B660 + 0x7C) */
static void np_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A23B0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void np_sinit(GM_CTX) {
    I2_FN(0x807A23B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 432;
    NV_R(28, NP_BSS_44E0);
    R(0) = gm_u8(R(28) + 704);
    NV_R(29, NP_PROFILE);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80930000u;
        R(3) = 0x80930000u;
        R(4) = R(29) + 8;
        LFS(1, F_107);
        LFS(0, F_50_52C8);
        R(0) = 1;
        STFS(R(4) + 12, 1);
        STFS(R(4) + 16, 0);
        gm_set_u8(R(28) + 704, (uint8_t)R(0));
    }
    R(3) = R(29) + 1744;
    R(6) = R(29) + 1756;
    R(5) = R(29) + 1768;
    NV_R(27, gm_u32(R(29) + 1744));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2140;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 16;
    R(10) = gm_u32(R(29) + 1756);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1768);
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
    BL(0x807A2464u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 392));
    NV_R(30, NP_DATA_BBA4);
    R(12) = gm_u32(sp + 396);
    NV_R(31, 0x807A0000u);
    R(11) = gm_u32(sp + 400);
    R(4) = R(31) + 11328;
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
    BL(0x807A24CCu, __register_global_object_8076D820);
    R(3) = R(29) + 1780;
    R(6) = R(29) + 1792;
    R(5) = R(29) + 1804;
    NV_R(27, gm_u32(R(29) + 1780));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2188;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1792);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1804);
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
    BL(0x807A252Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) + 11328;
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
    BL(0x807A2588u, __register_global_object_8076D820);
    R(3) = R(29) + 1816;
    R(6) = R(29) + 1828;
    R(5) = R(29) + 1840;
    NV_R(27, gm_u32(R(29) + 1816));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2244;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1828);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1840);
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
    BL(0x807A25E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) + 11328;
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
    BL(0x807A2644u, __register_global_object_8076D820);
    R(3) = R(29) + 1852;
    R(6) = R(29) + 1864;
    R(5) = R(29) + 1876;
    NV_R(27, gm_u32(R(29) + 1852));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2304;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1864);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1876);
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
    BL(0x807A26A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 11328;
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
    BL(0x807A2700u, __register_global_object_8076D820);
    R(3) = R(29) + 1888;
    R(6) = R(29) + 1900;
    R(5) = R(29) + 1912;
    NV_R(27, gm_u32(R(29) + 1888));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2356;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1900);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1912);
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
    BL(0x807A2760u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 11328;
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
    BL(0x807A27BCu, __register_global_object_8076D820);
    R(3) = R(29) + 1924;
    R(6) = R(29) + 1936;
    R(5) = R(29) + 1948;
    NV_R(27, gm_u32(R(29) + 1924));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2420;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1936);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1948);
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
    BL(0x807A281Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 11328;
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
    BL(0x807A2878u, __register_global_object_8076D820);
    R(3) = R(29) + 1960;
    R(6) = R(29) + 1972;
    R(5) = R(29) + 1984;
    NV_R(27, gm_u32(R(29) + 1960));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2472;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1972);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1984);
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
    BL(0x807A28D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 11328;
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
    BL(0x807A2934u, __register_global_object_8076D820);
    R(3) = R(29) + 1996;
    R(6) = R(29) + 2008;
    R(5) = R(29) + 2020;
    NV_R(27, gm_u32(R(29) + 1996));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2532;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 2008);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2020);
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
    BL(0x807A2994u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 11328;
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
    BL(0x807A29F0u, __register_global_object_8076D820);
    R(3) = R(29) + 2032;
    R(6) = R(29) + 2044;
    R(5) = R(29) + 2056;
    NV_R(27, gm_u32(R(29) + 2032));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2592;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(29) + 2044);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2056);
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
    BL(0x807A2A50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 11328;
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
    BL(0x807A2AACu, __register_global_object_8076D820);
    R(3) = R(29) + 2068;
    R(6) = R(29) + 2080;
    R(5) = R(29) + 2092;
    NV_R(27, gm_u32(R(29) + 2068));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2640;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 592;
    R(10) = gm_u32(R(29) + 2080);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2092);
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
    BL(0x807A2B0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 592;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 11328;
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
    BL(0x807A2B68u, __register_global_object_8076D820);
    R(3) = R(29) + 2104;
    R(6) = R(29) + 2116;
    R(5) = R(29) + 2128;
    NV_R(27, gm_u32(R(29) + 2104));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2688;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 656;
    R(10) = gm_u32(R(29) + 2116);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2128);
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
    BL(0x807A2BC8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 656;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 11328;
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
    BL(0x807A2C24u, __register_global_object_8076D820);
    R(11) = sp + 432;
}

/* 0x807A2D30: the profile's build (OTEHON_CLEAR): new dOtehonClear_c */
static void oc_build(GM_CTX) {
    I2_FN(0x807A2D30u);
    R(3) = 188;
    BL(0x807A2D44u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807A2D50u, hle_fn_2_355B0);
    }
}

/* 0x807A2D60: dOtehonClear_c::dOtehonClear_c (by use: the build's constructor, the vtable 0x8094BC18) */
static void oc_ctor(GM_CTX) {
    I2_FN(0x807A2D60u);
    NV_R(30, R(3));
    BL(0x807A2D7Cu, hle___ct__7dBase_cFv);
    R(3) = OC_VTABLE;
    R(10) = OC_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = OC_STATE_FCT_VT;
    R(7) = OC_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(5) = R(30) + 120;
    R(4) = R(30) + 116;
    R(3) = R(30) + OC_STATE_MGR;
    gm_set_u32(R(30) + OC_STATE, R(10));
    R(6) = OC_SID_OTEHONCHECK;
    gm_set_u32(R(30) + 116, R(9));
    gm_set_u32(R(30) + 120, R(8));
    gm_set_u32(R(30) + 124, R(7));
    gm_set_u32(R(30) + 128, R(30));
    gm_set_u32(R(30) + 132, R(31));
    BL(0x807A2DDCu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 180, (uint8_t)R(31));
    R(3) = OC_VTABLE2;
    R(4) = 0x80990000u;
    gm_set_u32(R(30) + OC_STATE, R(3));
    R(3) = R(30);
    gm_set_u8(R(30) + 181, (uint8_t)R(31));
    gm_set_u32(OC_BSS_47B8, R(30));
}

/* 0x807A2E20: sFState_c<dOtehonClear_c>'s destructor (this, flags; vtable 0x8094BCE0) (by use) */
static void oc_state_dtor(GM_CTX) {
    I2_FN(0x807A2E20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807A2E48u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x807A2E60: sFStateFct_c<dOtehonClear_c>'s destructor (this, flags; vtable 0x8094BCC8) (by use) */
static void oc_stateFct_dtor(GM_CTX) {
    I2_FN(0x807A2E60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807A2E88u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x807A2EA0: dStateMgr_c<dOtehonClear_c>'s destructor (this, flags; vtable 0x8094BC98) (by use) */
static void oc_stateMgr_dtor(GM_CTX) {
    I2_FN(0x807A2EA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807A2ED4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807A2EE4u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x807A2F00: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void oc_sw_dtor(GM_CTX) {
    I2_FN(0x807A2F00u);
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
            BL(0x807A2F38u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807A2F48u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x807A2F70: dOtehonClear_c::dtor (vtable 0x8094BC18 + 0x48) */
static void oc_dtor(GM_CTX) {
    I2_FN(0x807A2F70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(4) = a_ + 0x70u; ctx->xer_ca = R(4) < a_; }
    CR0(ctx, R(4));
    R(3) = 0x80990000u;
    R(0) = 0;
    gm_set_u32(OC_BSS_47B8, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(4); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x807A2FBCu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x807A2FC8u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807A2FD8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807A3000: dOtehonClear_c::create (vtable 0x8094BC18 + 0x8) */
static void oc_create(GM_CTX) {
    R(0) = gm_u8(R(3) + 180);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = 0;
    R(4) = 1;
    gm_set_u8(R(3) + 180, (uint8_t)R(4));
    gm_set_u8(R(3) + 183, (uint8_t)R(4));
    gm_set_u8(R(3) + 182, (uint8_t)R(0));
    gm_set_u8(R(3) + 184, (uint8_t)R(0));
    gm_set_u32(R(3) + 176, R(0));
    gm_set_u8(R(3) + 185, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x807A3040: dOtehonClear_c::preExecute (vtable 0x8094BC18 + 0x24) */
static void oc_preExecute(GM_CTX) {
    I2_FN(0x807A3040u);
    BL(0x807A3050u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x807A3064u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x807A3080: dOtehonClear_c::execute (vtable 0x8094BC18 + 0x20) */
static void oc_execute(GM_CTX) {
    I2_FN(0x807A3080u);
    R(0) = gm_u8(R(3) + 181);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 180);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A30BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
            return;
        }
    }
    R(3) = 1;
}

/* 0x807A30D0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094BC18 + 0x60) */
static void oc_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A30E0: dOtehonClear_c::draw (vtable 0x8094BC18 + 0x2C) */
static void oc_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x807A30F0: dOtehonClear_c::doDelete (vtable 0x8094BC18 + 0x14) */
static void oc_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x807A3100: dOtehonClear_c::initializeState_OtehonCheck (its StateID's, sinit) */
static void oc_initializeState_OtehonCheck(GM_CTX) {
    return;
}

/* 0x807A3110: dOtehonClear_c::executeState_OtehonCheck (its StateID's, sinit) */
static void oc_executeState_OtehonCheck(GM_CTX) {
    R(5) = 0x80430000u;
    R(5) = gm_u32(R(5) - 25280);
    R(4) = OC_SID_YESNOWINDOWONSTAGEWAIT;
    R(0) = gm_u32(R(5) + 24);
    gm_set_u32(R(3) + 176, R(0));
    { uint32_t ea_ = R(3) + OC_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A3140: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094BC18 + 0x68) */
static void oc_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A3150: dOtehonClear_c::finalizeState_OtehonCheck (its StateID's, sinit) */
static void oc_finalizeState_OtehonCheck(GM_CTX) {
    return;
}

/* 0x807A3160: dOtehonClear_c::initializeState_YesNoWindowOnStageWait (its StateID's, sinit) */
static void oc_initializeState_YesNoWindowOnStageWait(GM_CTX) {
    R(5) = 1;
    gm_set_u8(R(3) + 184, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 172);
    R(0) = 19;
    gm_set_u32(R(4) + 652, R(0));
    R(3) = gm_u32(R(3) + 172);
    gm_set_u8(R(3) + 661, (uint8_t)R(5));
}

/* 0x807A3180: dOtehonClear_c::executeState_YesNoWindowOnStageWait (its StateID's, sinit) */
static void oc_executeState_YesNoWindowOnStageWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 172);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + OC_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = OC_SID_YESNOWINDOWSELECTWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A31A8: (empty; no StateID or vtable here refers to it) (by use) */
static void oc_noop_a31a8(GM_CTX) {
    return;
}

/* 0x807A31B0: dOtehonClear_c::finalizeState_YesNoWindowOnStageWait (its StateID's, sinit) */
static void oc_finalizeState_YesNoWindowOnStageWait(GM_CTX) {
    return;
}

/* 0x807A31C0: dOtehonClear_c::initializeState_YesNoWindowSelectWait (its StateID's, sinit) */
static void oc_initializeState_YesNoWindowSelectWait(GM_CTX) {
    return;
}

/* 0x807A31D0: dOtehonClear_c::executeState_YesNoWindowSelectWait (its StateID's, sinit) */
static void oc_executeState_YesNoWindowSelectWait(GM_CTX) {
    I2_FN(0x807A31D0u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 172);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0x80430000u;
        R(4) = 8;
        NV_R(31, gm_u32(GAMEKEY_P));
        R(3) = gm_u32(R(31) + 4);
        BL(0x807A320Cu, hle_fn_800B63A0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(30) + 172);
            R(0) = 1;
            gm_set_u32(R(3) + 644, R(0));
        } else {
            R(3) = gm_u32(R(31) + 4);
            R(4) = 4;
            BL(0x807A3230u, hle_fn_800B63A0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(30) + 172);
                R(0) = 0;
                gm_set_u32(R(3) + 644, R(0));
            } else {
                R(3) = 0x80430000u;
                R(4) = 2304;
                R(3) = gm_u32(R(3) - 23448);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 32);
                ctx->ctr = R(12);
                { ctx->lr = 0x807A3264u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(30) + 172);
                    R(4) = 1;
                    gm_set_u8(R(3) + 662, (uint8_t)R(4));
                    R(3) = gm_u32(R(30) + 172);
                    R(0) = gm_u32(R(3) + 644);
                    if (CMPS(R(0), 1) != 0) {
                        gm_set_u8(R(3) + 664, (uint8_t)R(4));
                    }
                    R(12) = gm_u32(R(30) + OC_STATE);
                    R(3) = R(30) + OC_STATE;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = OC_SID_YESNOWINDOWHITANIMEENDWAIT;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807A32A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x807A32C0: dOtehonClear_c::finalizeState_YesNoWindowSelectWait (its StateID's, sinit) */
static void oc_finalizeState_YesNoWindowSelectWait(GM_CTX) {
    return;
}

/* 0x807A32D0: dOtehonClear_c::initializeState_YesNoWindowHitAnimeEndWait (its StateID's, sinit) */
static void oc_initializeState_YesNoWindowHitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807A32E0: dOtehonClear_c::executeState_YesNoWindowHitAnimeEndWait (its StateID's, sinit) */
static void oc_executeState_YesNoWindowHitAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 172);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(4) + 644);
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = OC_SID_CLEARCONFIRMATIONWINDOWONSTAGE;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    R(0) = 0;
    gm_set_u8(R(3) + 183, (uint8_t)R(0));
    R(4) = 0x80990000u;
    { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 18824;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A3334: (empty; no StateID or vtable here refers to it) (by use) */
static void oc_noop_a3334(GM_CTX) {
    return;
}

/* 0x807A3340: dOtehonClear_c::finalizeState_YesNoWindowHitAnimeEndWait (its StateID's, sinit) */
static void oc_finalizeState_YesNoWindowHitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807A3350: dOtehonClear_c::initializeState_ClearConfirmationWindowOnStageWait (its StateID's, sinit) */
static void oc_initializeState_ClearConfirmationWindowOnStageWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 172);
    R(5) = 20;
    R(0) = 1;
    gm_set_u32(R(4) + 652, R(5));
    R(3) = gm_u32(R(3) + 172);
    gm_set_u8(R(3) + 661, (uint8_t)R(0));
}

/* 0x807A3370: dOtehonClear_c::executeState_ClearConfirmationWindowOnStageWait (its StateID's, sinit) */
static void oc_executeState_ClearConfirmationWindowOnStageWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 172);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    { uint32_t ea_ = R(3) + OC_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = OC_SID_CLEARCONFIRMATIONSELECTWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A3398: (empty; no StateID or vtable here refers to it) (by use) */
static void oc_noop_a3398(GM_CTX) {
    return;
}

/* 0x807A33A0: dOtehonClear_c::finalizeState_ClearConfirmationWindowOnStageWait (its StateID's, sinit) */
static void oc_finalizeState_ClearConfirmationWindowOnStageWait(GM_CTX) {
    return;
}

/* 0x807A33B0: dOtehonClear_c::initializeState_ClearConfirmationSelectWait (its StateID's, sinit) */
static void oc_initializeState_ClearConfirmationSelectWait(GM_CTX) {
    return;
}

/* 0x807A33C0: dOtehonClear_c::executeState_ClearConfirmationSelectWait (its StateID's, sinit) */
static void oc_executeState_ClearConfirmationSelectWait(GM_CTX) {
    I2_FN(0x807A33C0u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 172);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 8;
    NV_R(31, gm_u32(GAMEKEY_P));
    R(3) = gm_u32(R(31) + 4);
    BL(0x807A33FCu, hle_fn_800B63A0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(30) + 172);
        R(0) = 1;
        gm_set_u32(R(3) + 644, R(0));
        return;
    }
    R(3) = gm_u32(R(31) + 4);
    R(4) = 4;
    BL(0x807A3420u, hle_fn_800B63A0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(30) + 172);
        R(0) = 0;
        gm_set_u32(R(3) + 644, R(0));
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 2304;
    R(3) = gm_u32(R(3) - 23448);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A3454u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        return;
    }
    R(3) = gm_u32(R(30) + 172);
    R(4) = 1;
    gm_set_u8(R(3) + 662, (uint8_t)R(4));
    R(0) = gm_u32(R(30) + 176);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_13 = 0;
    if (CR_BIT(ctx, 2)) {
        skip_13 = 1;
    }
    int skip_14 = 0;
    if (!skip_13) {
        R(3) = gm_u32(R(30) + 172);
        R(0) = gm_u32(R(3) + 644);
        if (CMPS(R(0), 1) != 0) {
            R(0) = gm_u8(R(30) + 185);
            if (CMPS(R(0), 0) != 0) {
                skip_14 = 1;
            }
        }
        if (!skip_14) {
            R(0) = 1;
            gm_set_u8(R(3) + 664, (uint8_t)R(0));
            skip_14 = 1;
        }
    }
    if (!skip_14) {
        R(3) = gm_u32(R(30) + 172);
        gm_set_u8(R(3) + 664, (uint8_t)R(4));
    }
    R(12) = gm_u32(R(30) + OC_STATE);
    R(3) = R(30) + OC_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = OC_SID_CLEARCONFIRMATIONHITANIMEENDWA;
    ctx->ctr = R(12);
    { ctx->lr = 0x807A34C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807A34E0: dOtehonClear_c::finalizeState_ClearConfirmationSelectWait (its StateID's, sinit) */
static void oc_finalizeState_ClearConfirmationSelectWait(GM_CTX) {
    return;
}

/* 0x807A34F0: dOtehonClear_c::initializeState_ClearConfirmationHitAnimeEndWait (its StateID's, sinit) */
static void oc_initializeState_ClearConfirmationHitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807A3500: dOtehonClear_c::executeState_ClearConfirmationHitAnimeEndWait (its StateID's, sinit) */
static void oc_executeState_ClearConfirmationHitAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 172);
    R(0) = gm_u8(R(4) + 663);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(4) + 644);
    if (CMPS(R(0), 1) == 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 183, (uint8_t)R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(3) + 183, (uint8_t)R(0));
    }
    { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = OC_SID_SCENECHANGEWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A3548: (empty; no StateID or vtable here refers to it) (by use) */
static void oc_noop_a3548(GM_CTX) {
    return;
}

/* 0x807A3550: dOtehonClear_c::finalizeState_ClearConfirmationHitAnimeEndWait (its StateID's, sinit) */
static void oc_finalizeState_ClearConfirmationHitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807A3560: dOtehonClear_c::initializeState_SceneChangeWait (its StateID's, sinit) */
static void oc_initializeState_SceneChangeWait(GM_CTX) {
    I2_FN(0x807A3560u);
    R(0) = 1;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 176);
    gm_set_u8(R(3) + 182, (uint8_t)R(0));
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u8(R(3) + 183);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(4) + 96);
            R(3) = R(4);
            R(12) = gm_u32(R(12) + 272);
            ctx->ctr = R(12);
            { ctx->lr = 0x807A35A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(0) = 0;
                gm_set_u8(R(31) + 184, (uint8_t)R(0));
            }
            R(3) = 0x80430000u;
            R(0) = 1;
            R(3) = gm_u32(R(3) - 24708);
            gm_set_u8(R(3) + 2906, (uint8_t)R(0));
            return;
        }
        R(12) = gm_u32(R(4) + 96);
        R(3) = R(4);
        R(12) = gm_u32(R(12) + 276);
        ctx->ctr = R(12);
        { ctx->lr = 0x807A35E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = 0;
    gm_set_u8(R(3) + 184, (uint8_t)R(0));
}

/* 0x807A3600: dOtehonClear_c::executeState_SceneChangeWait (its StateID's, sinit) */
static void oc_executeState_SceneChangeWait(GM_CTX) {
    return;
}

/* 0x807A3610: dOtehonClear_c::finalizeState_SceneChangeWait (its StateID's, sinit) */
static void oc_finalizeState_SceneChangeWait(GM_CTX) {
    return;
}

/* 0x807A3620: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void oc_stateFct_build(GM_CTX) {
    I2_FN(0x807A3620u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807A3650u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807A3680: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void oc_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807A3690: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void oc_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A36B0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void oc_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A36D0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void oc_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A36F0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094BC18 + 0x5C) */
static void oc_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A3700: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094BC18 + 0x64) */
static void oc_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A3710: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094BC18 + 0x6C) */
static void oc_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A3720: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094BC18 + 0x70) */
static void oc_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A3730: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094BC18 + 0x74) */
static void oc_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A3740: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094BC18 + 0x78) */
static void oc_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A3750: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094BC18 + 0x7C) */
static void oc_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807A37F0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void oc_sinit(GM_CTX) {
    I2_FN(0x807A37F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 336;
    R(4) = OC_RO_5398;
    R(3) = 0x80430000u;
    NV_R(29, OC_DATA_BBD8);
    LFS(2, R(4) + 0);
    R(6) = R(29) + 16;
    LFS(1, R(4) + 4);
    LFS(0, R(4) + 8);
    R(0) = gm_u32(OBJ_INIT_12);
    NV_R(28, OC_BSS_47A8);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_OC_DESTROYFORCELIST;
    R(5) = R(28) + 0;
    STFS(sp + 296, 2);
    R(3) = 0;
    STFS(sp + 300, 1);
    STFS(sp + 304, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x807A3864u, __register_global_object_8076D820);
    R(7) = R(29) + 416;
    R(6) = R(29) + 428;
    R(5) = R(29) + 440;
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(OBJ_INIT_G));
    R(4) = R(29) + 704;
    NV_R(27, gm_u32(R(29) + 416));
    R(3) = R(28) + 32;
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 428);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 440);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(sp + 260, R(27));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x807A38D0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 32;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, OC_DATA_C028);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x807A0000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(31) + 16032;
    R(10) = gm_u32(sp + 272);
    R(5) = R(28) + 20;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x807A3938u, __register_global_object_8076D820);
    R(3) = R(29) + 452;
    R(6) = R(29) + 464;
    R(5) = R(29) + 476;
    NV_R(27, gm_u32(R(29) + 452));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 740;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 96;
    R(10) = gm_u32(R(29) + 464);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 476);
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
    BL(0x807A3998u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 96;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 16032;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 80;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x807A39F4u, __register_global_object_8076D820);
    R(3) = R(29) + 488;
    R(6) = R(29) + 500;
    R(5) = R(29) + 512;
    NV_R(27, gm_u32(R(29) + 488));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 788;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 160;
    R(10) = gm_u32(R(29) + 500);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 512);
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
    BL(0x807A3A54u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 160;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 16032;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 144;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x807A3AB0u, __register_global_object_8076D820);
    R(3) = R(29) + 524;
    R(6) = R(29) + 536;
    R(5) = R(29) + 548;
    NV_R(27, gm_u32(R(29) + 524));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 836;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 224;
    R(10) = gm_u32(R(29) + 536);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 548);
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
    BL(0x807A3B10u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 224;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 16032;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 208;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x807A3B6Cu, __register_global_object_8076D820);
    R(3) = R(29) + 560;
    R(6) = R(29) + 572;
    R(5) = R(29) + 584;
    NV_R(27, gm_u32(R(29) + 560));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 888;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 288;
    R(10) = gm_u32(R(29) + 572);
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
    BL(0x807A3BCCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 288;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 16032;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 272;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x807A3C28u, __register_global_object_8076D820);
    R(3) = R(29) + 596;
    R(6) = R(29) + 608;
    R(5) = R(29) + 620;
    NV_R(27, gm_u32(R(29) + 596));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 948;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 352;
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
    BL(0x807A3C88u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 352;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 16032;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 336;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x807A3CE4u, __register_global_object_8076D820);
    R(3) = R(29) + 632;
    R(6) = R(29) + 644;
    R(5) = R(29) + 656;
    NV_R(27, gm_u32(R(29) + 632));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1000;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 416;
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
    BL(0x807A3D44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 416;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 16032;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 400;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 416, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807A3DA0u, __register_global_object_8076D820);
    R(3) = R(29) + 668;
    R(6) = R(29) + 680;
    R(5) = R(29) + 692;
    NV_R(27, gm_u32(R(29) + 668));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1064;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 480;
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
    BL(0x807A3E00u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 480;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 16032;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 464;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 480, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807A3E5Cu, __register_global_object_8076D820);
    R(11) = sp + 336;
}

/* 0x807A3E80: the unit's static dWmLib::ForceInCourseList_t array (36 bytes each) destroyed with gm_coin_course.c's unit's destructor (__destroy_arr; the static init registers it) (by use) */
static void oc_destroyForceList(GM_CTX) {
    R(3) = OC_DATA_BBE8;
    R(5) = 36;
    R(4) = FORCE_LIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void mu_test_walk(GM_CTX, int which);   /* (below: RT_TEST_MULTI) */
static void mu_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=multi) */
void mr_test_host(GM_CTX);                    /* (gm_menu_result.c: RT_TEST_RESULT's host) */
GM_HLE_VOID(fn_2_2B1B0, A(0), MCS_SIZE) { mcs_build(GM_PASS); }
GM_HLE_VOID(fn_2_2B1E0, A(0), MCS_SIZE) { mcs_ctor(GM_PASS); }
GM_HLE_INT (fn_2_2B2F0, A(0), MCS_SIZE) { mcs_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_2B330, A(0), MCS_SIZE) { mcs_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_2B370, A(0), MCS_SIZE) { mcs_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_2B3D0, A(0), MCS_SIZE) { mcs_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_2B440, A(0), MCS_SIZE) { mcs_dtor(GM_PASS); }
GM_HLE_INT (fn_2_2B4D0, A(0), MCS_SIZE) { mcs_create(GM_PASS); }
GM_HLE_INT (fn_2_2B940, A(0), MCS_SIZE) { mcs_tableAt(GM_PASS); }
GM_HLE_INT (fn_2_2B960, A(0), MCS_SIZE) { mcs_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_2BAB0, A(0), MCS_SIZE) { mu_test_walk(GM_PASS, 0); mcs_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_2BAF0, A(0), MCS_SIZE) { mcs_execute(GM_PASS); }
GM_HLE_VOID(fn_2_2BB60, A(0), MCS_SIZE) { mcs_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_2BB70, A(0), MCS_SIZE) { mcs_draw(GM_PASS); }
GM_HLE_VOID(fn_2_2BBB0, A(0), MCS_SIZE) { mcs_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_2BC00, A(0), MCS_SIZE) { mcs_stepWorld(GM_PASS); }
GM_HLE_INT (fn_2_2BD30, A(0), MCS_SIZE) { mcs_dispWorld(GM_PASS); }
GM_HLE_VOID(fn_2_2BFC0, A(0), MCS_SIZE) { mcs_dispPlayers(GM_PASS); }
GM_HLE_VOID(fn_2_2C180, A(0), MCS_SIZE) { mcs_panePos(GM_PASS); }
GM_HLE_VOID(fn_2_2C270, A(0), MCS_SIZE) { mcs_colours(GM_PASS); }
GM_HLE_VOID(fn_2_2C3C0, A(0), MCS_SIZE) { mcs_writeTitle(GM_PASS); }
GM_HLE_VOID(fn_2_2C500, A(0), MCS_SIZE) { mcs_countWorlds(GM_PASS); }
GM_HLE_INT (fn_2_2C560, A(0), MCS_SIZE) { mcs_anyWorldFrom(GM_PASS); }
GM_HLE_VOID(fn_2_2C5A0, A(0), MCS_SIZE) { mcs_shiftEntries(GM_PASS); }
GM_HLE_VOID(fn_2_2C680, A(0), MCS_SIZE) { mcs_insertEntry(GM_PASS); }
GM_HLE_VOID(fn_2_2C710, A(0), MCS_SIZE) { mcs_setCards(GM_PASS); }
GM_HLE_VOID(fn_2_2C7F0, A(0), MCS_SIZE) { mcs_initializeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_2CF00, A(0), MCS_SIZE) { mcs_executeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D020, A(0), MCS_SIZE) { mcs_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_2D030, A(0), MCS_SIZE) { mcs_finalizeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D0D0, A(0), MCS_SIZE) { mcs_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D110, A(0), MCS_SIZE) { mcs_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D1F0, A(0), MCS_SIZE) { mcs_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D210, A(0), MCS_SIZE) { mcs_initializeState_ClearWaKuAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D230, A(0), MCS_SIZE) { mcs_executeState_ClearWaKuAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D264, A(0), MCS_SIZE) { mcs_noop_9aa14(GM_PASS); }
GM_HLE_VOID(fn_2_2D270, A(0), MCS_SIZE) { mcs_finalizeState_ClearWaKuAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D280, A(0), MCS_SIZE) { mcs_initializeState_ArrowOnStageExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D450, A(0), MCS_SIZE) { mcs_executeState_ArrowOnStageExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D570, A(0), MCS_SIZE) { mcs_finalizeState_ArrowOnStageExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D6F0, A(0), MCS_SIZE) { mcs_initializeState_ChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D770, A(0), MCS_SIZE) { mcs_executeState_ChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D7CC, A(0), MCS_SIZE) { mcs_noop_9af7c(GM_PASS); }
GM_HLE_VOID(fn_2_2D7D0, A(0), MCS_SIZE) { mcs_finalizeState_ChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D7E0, A(0), MCS_SIZE) { mcs_initializeState_keyWait(GM_PASS); }
GM_HLE_VOID(fn_2_2D800, A(0), MCS_SIZE) { mcs_executeState_keyWait(GM_PASS); }
GM_HLE_VOID(fn_2_2DA20, A(0), MCS_SIZE) { mcs_finalizeState_keyWait(GM_PASS); }
GM_HLE_VOID(fn_2_2DA40, A(0), MCS_SIZE) { mcs_initializeState_SuccessionKeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_2DA50, A(0), MCS_SIZE) { mcs_executeState_SuccessionKeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_2DBB0, A(0), MCS_SIZE) { mcs_finalizeState_SuccessionKeyWait(GM_PASS); }
GM_HLE_VOID(fn_2_2DBD0, A(0), MCS_SIZE) { mcs_initializeState_WorldSelectBeforeButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_2DCE0, A(0), MCS_SIZE) { mcs_executeState_WorldSelectBeforeButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_2DDA0, A(0), MCS_SIZE) { mcs_finalizeState_WorldSelectBeforeButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_2DE50, A(0), MCS_SIZE) { mcs_initializeState_WorldSelect(GM_PASS); }
GM_HLE_VOID(fn_2_2DE60, A(0), MCS_SIZE) { mcs_executeState_WorldSelect(GM_PASS); }
GM_HLE_VOID(fn_2_2DFC0, A(0), MCS_SIZE) { mcs_finalizeState_WorldSelect(GM_PASS); }
GM_HLE_VOID(fn_2_2DFE0, A(0), MCS_SIZE) { mcs_initializeState_SuccessionWorldSelect(GM_PASS); }
GM_HLE_VOID(fn_2_2DFF0, A(0), MCS_SIZE) { mcs_executeState_SuccessionWorldSelect(GM_PASS); }
GM_HLE_VOID(fn_2_2E1B0, A(0), MCS_SIZE) { mcs_finalizeState_SuccessionWorldSelect(GM_PASS); }
GM_HLE_VOID(fn_2_2E1C0, A(0), MCS_SIZE) { mcs_initializeState_CrossMarkToReturnArrow(GM_PASS); }
GM_HLE_VOID(fn_2_2E2B0, A(0), MCS_SIZE) { mcs_executeState_CrossMarkToReturnArrow(GM_PASS); }
GM_HLE_VOID(fn_2_2E350, A(0), MCS_SIZE) { mcs_finalizeState_CrossMarkToReturnArrow(GM_PASS); }
GM_HLE_VOID(fn_2_2E3E0, A(0), MCS_SIZE) { mcs_initializeState_WorldSelectArrowAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2E410, A(0), MCS_SIZE) { mcs_executeState_WorldSelectArrowAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2E480, A(0), MCS_SIZE) { mcs_finalizeState_WorldSelectArrowAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2E490, A(0), MCS_SIZE) { mcs_initializeState_NextPageBeforeButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_2E500, A(0), MCS_SIZE) { mcs_executeState_NextPageBeforeButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_2E5A0, A(0), MCS_SIZE) { mcs_finalizeState_NextPageBeforeButtonReturn(GM_PASS); }
GM_HLE_VOID(fn_2_2E5B0, A(0), MCS_SIZE) { mcs_initializeState_NextPageScroll(GM_PASS); }
GM_HLE_VOID(fn_2_2E650, A(0), MCS_SIZE) { mcs_executeState_NextPageScroll(GM_PASS); }
GM_HLE_VOID(fn_2_2E740, A(0), MCS_SIZE) { mcs_finalizeState_NextPageScroll(GM_PASS); }
GM_HLE_VOID(fn_2_2E810, A(0), MCS_SIZE) { mcs_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2E840, A(0), MCS_SIZE) { mcs_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2E874, A(0), MCS_SIZE) { mcs_noop_9c024(GM_PASS); }
GM_HLE_VOID(fn_2_2E880, A(0), MCS_SIZE) { mcs_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2E890, A(0), MCS_SIZE) { mcs_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2E8A0, A(0), MCS_SIZE) { mcs_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2E990, A(0), MCS_SIZE) { mcs_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2E9A0, A(0), MCS_SIZE) { mcs_initializeState_NextSceneWait(GM_PASS); }
GM_HLE_VOID(fn_2_2EA70, A(0), MCS_SIZE) { mcs_executeState_NextSceneWait(GM_PASS); }
GM_HLE_VOID(fn_2_2EA80, A(0), MCS_SIZE) { mcs_finalizeState_NextSceneWait(GM_PASS); }
GM_HLE_VOID(fn_2_2EA90, A(0), MCS_SIZE) { mcs_initializeState_PauseWait(GM_PASS); }
GM_HLE_VOID(fn_2_2EB40, A(0), MCS_SIZE) { mcs_executeState_PauseWait(GM_PASS); }
GM_HLE_VOID(fn_2_2EC54, A(0), MCS_SIZE) { mcs_noop_9c404(GM_PASS); }
GM_HLE_VOID(fn_2_2EC60, A(0), MCS_SIZE) { mcs_finalizeState_PauseWait(GM_PASS); }
GM_HLE_INT (fn_2_2EC70, A(0), MCS_SIZE) { mcs_byteAt(GM_PASS); }
GM_HLE_INT (fn_2_2EC80, A(0), MCS_SIZE) { mcs_courseByte(GM_PASS); }
GM_HLE_VOID(fn_2_2ECA0, A(0), MCS_SIZE) { mcs_worldCourse(GM_PASS); }
GM_HLE_VOID(fn_2_2ED90, A(0), MCS_SIZE) { mcs_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_2EDA0, A(0), MCS_SIZE) { mcs_sw_finalizeState(GM_PASS); }
GM_HLE_INT (fn_2_2EDB0, A(0), MCS_SIZE) { mcs_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_2EE10, A(0), MCS_SIZE) { mcs_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_2EE20, A(0), MCS_SIZE) { mcs_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_2EE40, A(0), MCS_SIZE) { mcs_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_2EE60, A(0), MCS_SIZE) { mcs_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_2EE80, A(0), MCS_SIZE) { mcs_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_2EE90, A(0), MCS_SIZE) { mcs_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_2EEA0, A(0), MCS_SIZE) { mcs_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_2EEB0, A(0), MCS_SIZE) { mcs_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_2EEC0, A(0), MCS_SIZE) { mcs_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_2EF60, A(0), MCS_SIZE) { mcs_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_2FDD0, A(0), MCC_SIZE) { mcc_build(GM_PASS); }
GM_HLE_VOID(fn_2_2FE00, A(0), MCC_SIZE) { mcc_ctor(GM_PASS); }
GM_HLE_INT (fn_2_2FEC0, A(0), MCC_SIZE) { mcc_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_2FF00, A(0), MCC_SIZE) { mcc_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_2FF40, A(0), MCC_SIZE) { mcc_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_2FFA0, A(0), MCC_SIZE) { mcc_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_30010, A(0), MCC_SIZE) { mcc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_300A0, A(0), MCC_SIZE) { mcc_create(GM_PASS); }
GM_HLE_INT (fn_2_30270, A(0), MCC_SIZE) { mcc_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_30350, A(0), MCC_SIZE) { mu_test_walk(GM_PASS, 1); mcc_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_30390, A(0), MCC_SIZE) { mcc_execute(GM_PASS); }
GM_HLE_VOID(fn_2_30410, A(0), MCC_SIZE) { mcc_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_30420, A(0), MCC_SIZE) { mcc_draw(GM_PASS); }
GM_HLE_VOID(fn_2_30460, A(0), MCC_SIZE) { mcc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_30470, A(0), MCC_SIZE) { mcc_writeMessage(GM_PASS); }
GM_HLE_VOID(fn_2_30530, A(0), MCC_SIZE) { mcc_showNumber(GM_PASS); }
GM_HLE_INT (fn_2_30570, A(0), MCC_SIZE) { mcc_showName(GM_PASS); }
GM_HLE_VOID(fn_2_305D0, A(0), MCC_SIZE) { mcc_dispTexts(GM_PASS); }
GM_HLE_INT (fn_2_30710, A(0), MCC_SIZE) { mcc_tableAt(GM_PASS); }
GM_HLE_VOID(fn_2_30730, A(0), MCC_SIZE) { mcc_setup(GM_PASS); }
GM_HLE_INT (fn_2_30B00, A(0), MCC_SIZE) { mcc_setFlags(GM_PASS); }
GM_HLE_VOID(fn_2_30CF0, A(0), MCC_SIZE) { mcc_cursor(GM_PASS); }
GM_HLE_VOID(fn_2_30D70, A(0), MCC_SIZE) { mcc_effect(GM_PASS); }
GM_HLE_VOID(fn_2_30E50, A(0), MCC_SIZE) { mcc_initializeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_30EA0, A(0), MCC_SIZE) { mcc_executeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_30EC0, A(0), MCC_SIZE) { mcc_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_30ED0, A(0), MCC_SIZE) { mcc_finalizeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_30EE0, A(0), MCC_SIZE) { mcc_initializeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_30EF0, A(0), MCC_SIZE) { mcc_executeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_30FA0, A(0), MCC_SIZE) { mcc_noop_9e750(GM_PASS); }
GM_HLE_VOID(fn_2_30FB0, A(0), MCC_SIZE) { mcc_finalizeState_ActionWait(GM_PASS); }
GM_HLE_VOID(fn_2_30FF0, A(0), MCC_SIZE) { mcc_initializeState_OnAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_31040, A(0), MCC_SIZE) { mcc_executeState_OnAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_310A0, A(0), MCC_SIZE) { mcc_finalizeState_OnAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_310F0, A(0), MCC_SIZE) { mcc_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_31130, A(0), MCC_SIZE) { mcc_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_31190, A(0), MCC_SIZE) { mcc_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_311A0, A(0), MCC_SIZE) { mcc_initializeState_PauseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_311B0, A(0), MCC_SIZE) { mcc_executeState_PauseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_31210, A(0), MCC_SIZE) { mcc_finalizeState_PauseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_31270, A(0), MCC_SIZE) { mcc_initializeState_OffAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_312B0, A(0), MCC_SIZE) { mcc_executeState_OffAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_31310, A(0), MCC_SIZE) { mcc_finalizeState_OffAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_31320, A(0), MCC_SIZE) { mcc_initializeState_ClearAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_31430, A(0), MCC_SIZE) { mcc_executeState_ClearAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_314C0, A(0), MCC_SIZE) { mcc_finalizeState_ClearAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_31690, A(0), MCC_SIZE) { mcc_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_316A0, A(0), MCC_SIZE) { mcc_sw_finalizeState(GM_PASS); }
GM_HLE_INT (fn_2_316B0, A(0), MCC_SIZE) { mcc_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_31710, A(0), MCC_SIZE) { mcc_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_31720, A(0), MCC_SIZE) { mcc_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_31740, A(0), MCC_SIZE) { mcc_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_31760, A(0), MCC_SIZE) { mcc_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_31780, A(0), MCC_SIZE) { mcc_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_31790, A(0), MCC_SIZE) { mcc_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_317A0, A(0), MCC_SIZE) { mcc_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_317B0, A(0), MCC_SIZE) { mcc_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_317C0, A(0), MCC_SIZE) { mcc_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_31860, A(0), MCC_SIZE) { mcc_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_31EC0, A(0), NP_SIZE) { np_build(GM_PASS); }
GM_HLE_VOID(fn_2_31EF0, A(0), NP_SIZE) { np_ctor(GM_PASS); }
GM_HLE_INT (fn_2_32010, A(0), NP_SIZE) { np_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_32050, A(0), NP_SIZE) { np_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_32090, A(0), NP_SIZE) { np_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_320F0, A(0), NP_SIZE) { np_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_32160, A(0), NP_SIZE) { np_dtor(GM_PASS); }
GM_HLE_INT (fn_2_32220, A(0), NP_SIZE) { np_create(GM_PASS); }
GM_HLE_INT (fn_2_32560, A(0), NP_SIZE) { np_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_326D0, A(0), NP_SIZE) { mu_test_walk(GM_PASS, 2); mr_test_host(GM_PASS); np_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_32730, A(0), NP_SIZE) { mu_selftest(GM_PASS); np_execute(GM_PASS); }
GM_HLE_VOID(fn_2_32810, A(0), NP_SIZE) { np_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_32820, A(0), NP_SIZE) { np_draw(GM_PASS); }
GM_HLE_INT (fn_2_32860, A(0), NP_SIZE) { np_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_328F0, A(0), NP_SIZE) { np_animsDone(GM_PASS); }
GM_HLE_VOID(fn_2_32CD0, A(0), NP_SIZE) { np_placePlayers(GM_PASS); }
GM_HLE_VOID(fn_2_33050, A(0), NP_SIZE) { np_storeEntries(GM_PASS); }
GM_HLE_VOID(fn_2_33100, A(0), NP_SIZE) { np_dispPlayers(GM_PASS); }
GM_HLE_INT (fn_2_33240, A(0), NP_SIZE) { np_tableAt(GM_PASS); }
GM_HLE_VOID(fn_2_33260, A(0), NP_SIZE) { np_setupSlots(GM_PASS); }
GM_HLE_VOID(fn_2_332E0, A(0), NP_SIZE) { np_placeSlots(GM_PASS); }
GM_HLE_VOID(fn_2_33480, A(0), NP_SIZE) { np_storeChoices(GM_PASS); }
GM_HLE_INT (fn_2_335B0, A(0), NP_SIZE) { np_cancelPressed(GM_PASS); }
GM_HLE_VOID(fn_2_33630, A(0), NP_SIZE) { np_initializeState_InitialSetup(GM_PASS); }
GM_HLE_VOID(fn_2_33640, A(0), NP_SIZE) { np_executeState_InitialSetup(GM_PASS); }
GM_HLE_VOID(fn_2_339F0, A(0), NP_SIZE) { np_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_33A00, A(0), NP_SIZE) { np_finalizeState_InitialSetup(GM_PASS); }
GM_HLE_VOID(fn_2_33B60, A(0), NP_SIZE) { np_executeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_33BD0, A(0), NP_SIZE) { np_finalizeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_33C00, A(0), NP_SIZE) { np_initializeState_InfoOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_33C10, A(0), NP_SIZE) { np_executeState_InfoOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_33D50, A(0), NP_SIZE) { np_finalizeState_InfoOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_33F50, A(0), NP_SIZE) { np_finalizeState_NowEntrantRecruit(GM_PASS); }
GM_HLE_VOID(fn_2_33F60, A(0), NP_SIZE) { np_initializeState_StoryModeCourseSelectExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_33FA0, A(0), NP_SIZE) { np_executeState_StoryModeCourseSelectExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_340A0, A(0), NP_SIZE) { np_finalizeState_StoryModeCourseSelectExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_340B0, A(0), NP_SIZE) { np_initializeState_InfoWindowExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_340C0, A(0), NP_SIZE) { np_executeState_InfoWindowExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_340E0, A(0), NP_SIZE) { np_finalizeState_InfoWindowExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_340F0, A(0), NP_SIZE) { np_initializeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_34220, A(0), NP_SIZE) { np_executeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_342D0, A(0), NP_SIZE) { np_finalizeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_342E0, A(0), NP_SIZE) { np_initializeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_34340, A(0), NP_SIZE) { np_executeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_343C0, A(0), NP_SIZE) { np_finalizeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_343D0, A(0), NP_SIZE) { np_initializeState_ButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_34590, A(0), NP_SIZE) { np_finalizeState_ButtonSelect(GM_PASS); }
GM_HLE_VOID(fn_2_345A0, A(0), NP_SIZE) { np_initializeState_ButtonDecision(GM_PASS); }
GM_HLE_VOID(fn_2_34620, A(0), NP_SIZE) { np_finalizeState_ButtonDecision(GM_PASS); }
GM_HLE_VOID(fn_2_34630, A(0), NP_SIZE) { np_initializeState_ExitAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_34710, A(0), NP_SIZE) { np_executeState_ExitAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_34910, A(0), NP_SIZE) { np_finalizeState_ExitAnimeEndCheck(GM_PASS); }
GM_HLE_VOID(fn_2_34A30, A(0), NP_SIZE) { np_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_34A40, A(0), NP_SIZE) { np_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_34A50, A(0), NP_SIZE) { np_sw_getStateID(GM_PASS); }
GM_HLE_INT (fn_2_34A60, A(0), NP_SIZE) { np_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_34AC0, A(0), NP_SIZE) { np_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_34AD0, A(0), NP_SIZE) { np_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_34AF0, A(0), NP_SIZE) { np_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_34B10, A(0), NP_SIZE) { np_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_34B30, A(0), NP_SIZE) { np_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_34B40, A(0), NP_SIZE) { np_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_34B50, A(0), NP_SIZE) { np_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_34B60, A(0), NP_SIZE) { np_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_34C00, A(0), NP_SIZE) { np_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_35580, A(0), OC_SIZE) { oc_build(GM_PASS); }
GM_HLE_VOID(fn_2_355B0, A(0), OC_SIZE) { oc_ctor(GM_PASS); }
GM_HLE_INT (fn_2_35670, A(0), OC_SIZE) { oc_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_356B0, A(0), OC_SIZE) { oc_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_356F0, A(0), OC_SIZE) { oc_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_35750, A(0), OC_SIZE) { oc_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_357C0, A(0), OC_SIZE) { oc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_35850, A(0), OC_SIZE) { oc_create(GM_PASS); }
GM_HLE_INT (fn_2_35890, A(0), OC_SIZE) { mu_test_walk(GM_PASS, 3); oc_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_358D0, A(0), OC_SIZE) { oc_execute(GM_PASS); }
GM_HLE_VOID(fn_2_35920, A(0), OC_SIZE) { oc_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_35930, A(0), OC_SIZE) { oc_draw(GM_PASS); }
GM_HLE_INT (fn_2_35940, A(0), OC_SIZE) { oc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_35950, A(0), OC_SIZE) { oc_initializeState_OtehonCheck(GM_PASS); }
GM_HLE_VOID(fn_2_35960, A(0), OC_SIZE) { oc_executeState_OtehonCheck(GM_PASS); }
GM_HLE_VOID(fn_2_35990, A(0), OC_SIZE) { oc_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_359A0, A(0), OC_SIZE) { oc_finalizeState_OtehonCheck(GM_PASS); }
GM_HLE_VOID(fn_2_359B0, A(0), OC_SIZE) { oc_initializeState_YesNoWindowOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_359D0, A(0), OC_SIZE) { oc_executeState_YesNoWindowOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_359F8, A(0), OC_SIZE) { oc_noop_a31a8(GM_PASS); }
GM_HLE_VOID(fn_2_35A00, A(0), OC_SIZE) { oc_finalizeState_YesNoWindowOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_35A10, A(0), OC_SIZE) { oc_initializeState_YesNoWindowSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_35A20, A(0), OC_SIZE) { oc_executeState_YesNoWindowSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_35B10, A(0), OC_SIZE) { oc_finalizeState_YesNoWindowSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_35B20, A(0), OC_SIZE) { oc_initializeState_YesNoWindowHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_35B30, A(0), OC_SIZE) { oc_executeState_YesNoWindowHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_35B84, A(0), OC_SIZE) { oc_noop_a3334(GM_PASS); }
GM_HLE_VOID(fn_2_35B90, A(0), OC_SIZE) { oc_finalizeState_YesNoWindowHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_35BA0, A(0), OC_SIZE) { oc_initializeState_ClearConfirmationWindowOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_35BC0, A(0), OC_SIZE) { oc_executeState_ClearConfirmationWindowOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_35BE8, A(0), OC_SIZE) { oc_noop_a3398(GM_PASS); }
GM_HLE_VOID(fn_2_35BF0, A(0), OC_SIZE) { oc_finalizeState_ClearConfirmationWindowOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_35C00, A(0), OC_SIZE) { oc_initializeState_ClearConfirmationSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_35C10, A(0), OC_SIZE) { oc_executeState_ClearConfirmationSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_35D30, A(0), OC_SIZE) { oc_finalizeState_ClearConfirmationSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_35D40, A(0), OC_SIZE) { oc_initializeState_ClearConfirmationHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_35D50, A(0), OC_SIZE) { oc_executeState_ClearConfirmationHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_35D98, A(0), OC_SIZE) { oc_noop_a3548(GM_PASS); }
GM_HLE_VOID(fn_2_35DA0, A(0), OC_SIZE) { oc_finalizeState_ClearConfirmationHitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_35DB0, A(0), OC_SIZE) { oc_initializeState_SceneChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_35E50, A(0), OC_SIZE) { oc_executeState_SceneChangeWait(GM_PASS); }
GM_HLE_VOID(fn_2_35E60, A(0), OC_SIZE) { oc_finalizeState_SceneChangeWait(GM_PASS); }
GM_HLE_INT (fn_2_35E70, A(0), OC_SIZE) { oc_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_35ED0, A(0), OC_SIZE) { oc_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_35EE0, A(0), OC_SIZE) { oc_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_35F00, A(0), OC_SIZE) { oc_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_35F20, A(0), OC_SIZE) { oc_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_35F40, A(0), OC_SIZE) { oc_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_35F50, A(0), OC_SIZE) { oc_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_35F60, A(0), OC_SIZE) { oc_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_35F70, A(0), OC_SIZE) { oc_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_35F80, A(0), OC_SIZE) { oc_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_35F90, A(0), OC_SIZE) { oc_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_35FA0, A(0), OC_SIZE) { oc_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_36040, A(0), OC_SIZE) { oc_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_366D0, A(0), OC_SIZE) { oc_destroyForceList(GM_PASS); }
GM_HLE_INT(fn_2_32A00, A(0), NP_SIZE) { nop_32a00(GM_PASS); }
GM_HLE_INT(fn_2_33A30, A(0), NP_SIZE) { nop_initializeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_INT(fn_2_33D60, A(0), NP_SIZE) { nop_initializeState_NowEntrantRecruit(GM_PASS); }
GM_HLE_INT(fn_2_33DA0, A(0), NP_SIZE) { nop_executeState_NowEntrantRecruit(GM_PASS); }
GM_HLE_INT(fn_2_343F0, A(0), NP_SIZE) { nop_executeState_ButtonSelect(GM_PASS); }
GM_HLE_INT(fn_2_345C0, A(0), NP_SIZE) { nop_executeState_ButtonDecision(GM_PASS); }

/* ================================================================== directed test (RT_TEST_MULTI)
   RT_TEST_MULTI=<frames> (inert without the variable - menu-multi, HANDOFF_menu-multi.md): no
   input reaches the multiplayer course select (its scene, MULTI_PLAY_COURSE_SELECT, creates it),
   and the players' screen and the Super Guide's questions only wait in their first states. With
   the variable, in the classes' preExecute wrappers: once, 300 frames after the players'
   screen's first (the cards' picture archive, Layout/textures/MultiCorseSelectTexture, queued at
   its first and waited for as the scene does), a course select is created as its child as the
   scene does it (fBase_c::createChild: the select, its cards (+ 732 ..: two, in turn - the
   layout heap outside that scene has no room for twenty) and a yes / no window (+ 192 of the
   scene; here unused)); then each of these objects - and the players' screen and the Super
   Guide's questions themselves - every <frames> frames goes to the next of its states through
   its state machine's changeState (as rt_gamesetup.c's change_state does), the created ones
   shown (their visible flag) once loaded, the questions switched on (+ 180 / + 181); never to
   the states that hand over to a scene change (NextSceneWait, StoryModeCourseSelectExitWait,
   SceneChangeWait). A test of the code, not a game. */
static const uint32_t mu_test_mcs[] = { MCS_SID_DISPWAIT, MCS_SID_OPENANIMEENDWAIT, MCS_SID_CLEARWAKUANIMEENDWAIT, MCS_SID_ARROWONSTAGEEXITANIMEENDWAIT, MCS_SID_CHANGEANIMEENDWAIT, MCS_SID_KEYWAIT, MCS_SID_SUCCESSIONKEYWAIT, MCS_SID_WORLDSELECTBEFOREBUTTONRETURN, MCS_SID_WORLDSELECT, MCS_SID_SUCCESSIONWORLDSELECT, MCS_SID_CROSSMARKTORETURNARROW, MCS_SID_WORLDSELECTARROWANIMEENDWAIT, MCS_SID_NEXTPAGEBEFOREBUTTONRETURN, MCS_SID_NEXTPAGESCROLL, MCS_SID_HITANIMEENDWAIT, MCS_SID_EXITANIMEENDWAIT, MCS_SID_PAUSEWAIT };
static const uint32_t mu_test_mcc[] = { MCC_SID_DISPWAIT, MCC_SID_ACTIONWAIT, MCC_SID_ONANIMEENDWAIT, MCC_SID_HITANIMEENDWAIT, MCC_SID_PAUSEANIMEENDWAIT, MCC_SID_OFFANIMEENDWAIT, MCC_SID_CLEARANIMEENDWAIT };
static const uint32_t mu_test_np[] = { NP_SID_INITIALSETUP, NP_SID_ONSTAGEANIMEENDWAIT, NP_SID_INFOONSTAGEANIMEENDWAIT, NP_SID_NOWENTRANTRECRUIT, NP_SID_INFOWINDOWEXITWAIT, NP_SID_BUTTONONSTAGEANIMEENDWAIT, NP_SID_BUTTONCHANGEANIMEENDWAIT, NP_SID_BUTTONSELECT, NP_SID_BUTTONDECISION, NP_SID_EXITANIMEENDCHECK };
static const uint32_t mu_test_oc[] = { OC_SID_OTEHONCHECK, OC_SID_YESNOWINDOWONSTAGEWAIT, OC_SID_YESNOWINDOWSELECTWAIT, OC_SID_YESNOWINDOWHITANIMEENDWAIT, OC_SID_CLEARCONFIRMATIONWINDOWONSTAGE, OC_SID_CLEARCONFIRMATIONSELECTWAIT, OC_SID_CLEARCONFIRMATIONHITANIMEENDWA };
#define STATE_MGR_VT_CHANGE 0x18        /* the state machine's changeState (its vtable + 0x18) */
#define FB_CREATE_CHILD     0x80162B00u /* fBase_c::createChild (_Z20CreateParentedObjectsPvic) */
#define PROF_MULTI_COURSE_SELECT 701
#define PROF_MULTI_COURSE_SELECT_CONTENTS 739
#define MCS_CARDS           732         /* (dMultiCourseSelect_c: its twenty cards, by use - the scene sets them) */
#define MCS_NCARDS          20
#define MCS_READY           1292        /* (.. its create done, by use) */
#define MU_TEST_CREATE_AT   300
#define OC_ON               181         /* (dOtehonClear_c: its execute runs the states with both, by use) */
#define OC_ACTIVE           180
#define QUEUE_ARC_LOAD      0x800DF840u /* QueueArcLoad(dResMng's list, dir, name, 0) */
#define RES_MNG             0x8042A038u /* (the dResMng_c pointer) */
#define MCS_TEX_DIR         0x8098B6B8u /* "Layout/textures" (the scene's) */
#define MCS_TEX_NAMES       0x8098B6B0u /* the scene's arc list: "MultiCorseSelectTexture" */
#define ARCS_LOADING        0x800DF4E0u /* EnsureAllArcsAreLoaded(dResMng's list): 0 once all are in */
#define MU_TEST_CARDS       2           /* (the layout heap holds two cards beside the other menus, not twenty: the select's slots share them) */
#define MU_TEST_MAX         8
typedef struct { uint32_t loaded, state; int show; const uint32_t *sids; int n; } mu_test_t;
static const mu_test_t mu_test_cls[4] = {
    { MCS_READY, MCS_STATE, 0, mu_test_mcs, (int)(sizeof mu_test_mcs / sizeof *mu_test_mcs) },
    { 656, MCC_STATE, 1, mu_test_mcc, (int)(sizeof mu_test_mcc / sizeof *mu_test_mcc) },
    { 1662, NP_STATE, 0, mu_test_np, (int)(sizeof mu_test_np / sizeof *mu_test_np) },
    { 0, OC_STATE, 2, mu_test_oc, (int)(sizeof mu_test_oc / sizeof *mu_test_oc) },
};
static uint32_t mu_test_obj[MU_TEST_MAX], mu_test_frames[MU_TEST_MAX], mu_test_next[MU_TEST_MAX];
static int mu_test_nobj;
static void mu_test_walk(GM_CTX, int which) {
    static int every = -1, created;
    static uint32_t host, host_frames, loading;
    if (every < 0) { const char *e = getenv("RT_TEST_MULTI"); every = e && *e ? atoi(e) : 0; }
    if (every <= 0) return;
    const uint32_t self = R(3);
    if (which == 2 && !created && !host) {                   /* (the cards' course pictures: the scene's arc, as it loads it) */
        host = self;
        rt_gcall(ctx, base, QUEUE_ARC_LOAD, 4, gm_u32(RES_MNG), MCS_TEX_DIR, gm_u32(MCS_TEX_NAMES), 0);
        loading = 1;
    }
    if (which == 2 && loading && host == self) loading = rt_gcall(ctx, base, ARCS_LOADING, 1, gm_u32(RES_MNG) + 4);
    if (which == 2 && !created && host == self && ++host_frames >= MU_TEST_CREATE_AT && !loading) {
        created = 1;
        rt_log("test", "RT_TEST_MULTI: a course select created under %08X", self);
        const uint32_t s = rt_gcall(ctx, base, FB_CREATE_CHILD, 4, PROF_MULTI_COURSE_SELECT, self, 0, 0);
        uint32_t c[MU_TEST_CARDS];
        for (int i = 0; i < MU_TEST_CARDS; i++) c[i] = rt_gcall(ctx, base, FB_CREATE_CHILD, 4, PROF_MULTI_COURSE_SELECT_CONTENTS, self, i, 0);
        for (int i = 0; i < MCS_NCARDS; i++) gm_set_u32(s + MCS_CARDS + 4 * i, c[i % MU_TEST_CARDS]);
        mu_test_obj[mu_test_nobj++] = s;
        for (int i = 0; i < MU_TEST_CARDS; i++) mu_test_obj[mu_test_nobj++] = c[i];
    }
    int k = 0;
    while (k < mu_test_nobj && mu_test_obj[k] != self) k++;
    if (k == mu_test_nobj) {                                  /* (the players' screen and the questions: the game's own) */
        if (which < 2 || mu_test_nobj >= MU_TEST_MAX) return;
        mu_test_obj[mu_test_nobj++] = self;
    }
    const mu_test_t *t = &mu_test_cls[which];
    ++mu_test_frames[k];
    if (t->loaded && !gm_u8(self + t->loaded)) return;
    if (t->show == 1) gm_set_u8(self + t->loaded + 1, 1);     /* (shown: the execute runs the states) */
    if (t->show == 2) { gm_set_u8(self + OC_ON, 1); gm_set_u8(self + OC_ACTIVE, 1); }   /* (the questions: on) */
    if (mu_test_frames[k] % (uint32_t)every) return;
    const uint32_t sid = t->sids[mu_test_next[k]++ % t->n];
    const uint32_t mgr = self + t->state;
    rt_log("test", "RT_TEST_MULTI: %d %08X -> state %08X", which, self, sid);
    rt_gcall(ctx, base, gm_u32(gm_u32(mgr) + STATE_MGR_VT_CHANGE), 2, mgr, sid);
}

/* ================================================================== self-test (RT_GM_SELFTEST=multi)
   The functions that work on the object and the pointers in it alone - the empty ones, the
   states' initializes and finalizes that only show / hide panes and set the object's flags, the
   state templates' disposes, the course select's world choice (mcs_stepWorld, mcs_countWorlds,
   mcs_anyWorldFrom: the choice + 1280 kept to the eleven worlds) and its entry list
   (mcs_shiftEntries), the rodata lookups (mcs_tableAt, mcs_byteAt, mcs_courseByte, mcc_tableAt,
   np_tableAt), mcc_showName, mcs_panePos - over a scratch object whose words are small numbers
   or pointers into the scratch (a small number used as a pointer reaches the low 128 KB:
   compared and put back too); run once from the players' screen's execute. Not here: what needs
   the layouts, the animations, the sounds, the remotes (np_storeEntries, np_storeChoices and the
   InitialSetup finalize write the remote and player managers), the state machines' calls, the
   players' screen's StoryModeCourseSelectExitWait initialize (it writes through its players'
   card pointers, + 1732 of them). */
#define MU_SCRATCH          0x80380000u
#define MU_SCRATCH_LEN      0x2000
#define MU_S_PTR            (MU_SCRATCH + 0x1FF0)
#define MU_S_PANES          0x1000      /* (the pointers lead into the first 0x1000 bytes: + 700 stays inside) */
#define MU_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define MU_LOWMEM_LEN       0x20000
#define MCS_WORLD           1280        /* (dMultiCourseSelect_c: the world chosen, by use) */
#define MCS_NWORLDS         1284        /* (.. how many can be chosen, by use) */
#define NP_NPLAYERS         1732        /* (dNumberOfPeopleChange_c: how many play, by use - its loops' count) */
#define MCC_COURSE          664         /* (dMultiCourseSelectContents_c: its course, by use) */
static const gm_test_t mu_tests[] = {
    GM_TEST(fn_2_2B940, 0, "i"), GM_TEST(fn_2_2BC00, 0, "s"), GM_TEST(fn_2_2C180, 0, ""), GM_TEST(fn_2_2C500, 0, ""),
    GM_TEST(fn_2_2C560, 0, "i"), GM_TEST(fn_2_2C5A0, 0, "i"), GM_TEST(fn_2_2D1F0, 0, ""), GM_TEST(fn_2_2D210, 0, ""),
    GM_TEST(fn_2_2D264, 0, ""), GM_TEST(fn_2_2D270, 0, ""), GM_TEST(fn_2_2D7CC, 0, ""), GM_TEST(fn_2_2D7D0, 0, ""),
    GM_TEST(fn_2_2D7E0, 0, ""), GM_TEST(fn_2_2DA20, 0, ""), GM_TEST(fn_2_2DA40, 0, ""), GM_TEST(fn_2_2DBB0, 0, ""),
    GM_TEST(fn_2_2E480, 0, ""), GM_TEST(fn_2_2E5A0, 0, ""), GM_TEST(fn_2_2E810, 0, ""), GM_TEST(fn_2_2E874, 0, ""),
    GM_TEST(fn_2_2E880, 0, ""), GM_TEST(fn_2_2E990, 0, ""), GM_TEST(fn_2_2EA70, 0, ""), GM_TEST(fn_2_2EA80, 0, ""),
    GM_TEST(fn_2_2EA90, 0, ""), GM_TEST(fn_2_2EC54, 0, ""), GM_TEST(fn_2_2EC60, 0, ""), GM_TEST(fn_2_2EC70, 0, "i"),
    GM_TEST(fn_2_2EC80, 0, "ii"), GM_TEST(fn_2_2EE10, 0, "P"), GM_TEST(fn_2_30570, 0, "n"), GM_TEST(fn_2_30710, 0, "ii"),
    GM_TEST(fn_2_30ED0, 0, ""), GM_TEST(fn_2_30EE0, 0, ""), GM_TEST(fn_2_30FA0, 0, ""), GM_TEST(fn_2_31190, 0, ""),
    GM_TEST(fn_2_311A0, 0, ""), GM_TEST(fn_2_31310, 0, ""), GM_TEST(fn_2_31710, 0, "P"), GM_TEST(fn_2_33240, 0, "ii"),
    GM_TEST(fn_2_33630, 0, ""), GM_TEST(fn_2_33BD0, 0, ""), GM_TEST(fn_2_33C00, 0, ""), GM_TEST(fn_2_33D50, 0, ""),
    GM_TEST(fn_2_33F50, 0, ""), GM_TEST(fn_2_340A0, 0, ""), GM_TEST(fn_2_340B0, 0, ""),
    GM_TEST(fn_2_340E0, 0, ""), GM_TEST(fn_2_342D0, 0, ""), GM_TEST(fn_2_343C0, 0, ""), GM_TEST(fn_2_34620, 0, ""),
    GM_TEST(fn_2_34910, 0, ""), GM_TEST(fn_2_34AC0, 0, "P"), GM_TEST(fn_2_35850, 0, ""), GM_TEST(fn_2_35930, 0, ""),
    GM_TEST(fn_2_35940, 0, ""), GM_TEST(fn_2_35950, 0, ""), GM_TEST(fn_2_359A0, 0, ""), GM_TEST(fn_2_359B0, 0, ""),
    GM_TEST(fn_2_359F8, 0, ""), GM_TEST(fn_2_35A00, 0, ""), GM_TEST(fn_2_35A10, 0, ""), GM_TEST(fn_2_35B10, 0, ""),
    GM_TEST(fn_2_35B20, 0, ""), GM_TEST(fn_2_35B84, 0, ""), GM_TEST(fn_2_35B90, 0, ""), GM_TEST(fn_2_35BA0, 0, ""),
    GM_TEST(fn_2_35BE8, 0, ""), GM_TEST(fn_2_35BF0, 0, ""), GM_TEST(fn_2_35C00, 0, ""), GM_TEST(fn_2_35D30, 0, ""),
    GM_TEST(fn_2_35D40, 0, ""), GM_TEST(fn_2_35D98, 0, ""), GM_TEST(fn_2_35DA0, 0, ""), GM_TEST(fn_2_35E50, 0, ""),
    GM_TEST(fn_2_35E60, 0, ""), GM_TEST(fn_2_35ED0, 0, "P"),
};
static void mu_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < MU_SCRATCH_LEN; a += 4)
        gm_set_u32(MU_SCRATCH + a, gm_rand() % 2 ? MU_SCRATCH + (gm_rand() % MU_S_PANES & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
    gm_set_u32(MU_SCRATCH + MCS_WORLD, gm_rand() % 11);
    gm_set_u32(MU_SCRATCH + MCS_NWORLDS, gm_rand() % 12);
    gm_set_u32(MU_SCRATCH + MCC_COURSE, gm_rand() % 20);
    gm_set_u32(MU_SCRATCH + NP_NPLAYERS, gm_rand() % 5);
}
static uint32_t mu_arg(char k) {
    if (k == 'P') return MU_S_PTR;
    if (k == 'i') return gm_rand() % 10;
    if (k == 's') return gm_rand() % 2 ? 1u : 0xFFFFFFFFu;
    if (k == 'n') return 20 + gm_rand() % 8;
    return 0xDEADBEEFu;
}
static void mu_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("multi")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { MU_SCRATCH, MU_SCRATCH_LEN, MU_LOWMEM, MU_LOWMEM_LEN };
    const gm_selftest_t t = { "multi", mu_tests, (int)(sizeof mu_tests / sizeof *mu_tests), 300, r, 2, mu_randomize, mu_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
