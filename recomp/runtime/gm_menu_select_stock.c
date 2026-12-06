/* gm_menu_select_stock.c - layout classes in d_basesNP, one unit each (linked 0x807ABE20-0x807B40AF):
 * dSelectPlayer_c (SELECT_PLAYER: probably the players' character choice before a multiplayer
 * course), dSequenceBG_c (SEQUENCE_BG: the menus' moving background), dStaffCreditScore_c
 * (STAFF_CREDIT_SCORE: the credits' coin count), dStockItem_c (STOCK_ITEM: the world map's item
 * stock) with dStockItemShadow_c (STOCK_ITEM_SHADOW: its shadow), dTheEnd_c (THE_END) and
 * dTimeUp_c (TIME_UP: probably the time-up display): the game's own code (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6; HANDOFF_menu-select-stock.md). Functions that were in
 * gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * Each class is a dBase_c with an m2d::EmbedLayout_c; all but the background and the shadow have a
 * state machine (their states from the StateID names the static inits register; the class names
 * are those names, the background's and the shadow's made from their profiles). Not here: the
 * StateID template copies (gm_state_ids.c). No upstream source: named by the profiles, the
 * vtables, the StateID names and by use (a name whose comment starts "probably" is a reading of
 * its calls and fields, not of every branch).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos; one loop pair, the stock's choice moves at 0x807B08F0, written by hand),
 * then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define SP_SIZE             640         /* dSelectPlayer_c */
#define SB_SIZE             640         /* dSequenceBG_c */
#define SC_SIZE             696         /* dStaffCreditScore_c */
#define SI_SIZE             2272        /* dStockItem_c */
#define SH_SIZE             640         /* dStockItemShadow_c */
#define TE_SIZE             588         /* dTheEnd_c */
#define TU_SIZE             608         /* dTimeUp_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define SC_LAYOUT           112         /* m2d::EmbedLayout_c (dStaffCreditScore_c's) */
#define SH_LAYOUT           112         /* m2d::EmbedLayout_c (dStockItemShadow_c's) */
#define SP_STATE            112         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define TE_LAYOUT           112         /* m2d::EmbedLayout_c (dTheEnd_c's) */
#define TU_LAYOUT           112         /* m2d::EmbedLayout_c (dTimeUp_c's) */
#define SB_LAYOUT           116         /* m2d::EmbedLayout_c (dSequenceBG_c's) */
#define SI_LAYOUT           116         /* m2d::EmbedLayout_c (dStockItem_c's) */
#define SP_STATE_MGR        136         /* its dStateMgr_c */
#define SP_LAYOUT           172         /* m2d::EmbedLayout_c (dSelectPlayer_c's) */
#define SC_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define TE_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define TU_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define SI_STATE            524         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define SC_STATE_MGR        544         /* its dStateMgr_c */
#define TE_STATE_MGR        544         /* its dStateMgr_c */
#define TU_STATE_MGR        544         /* its dStateMgr_c */
#define SI_STATE_MGR        548         /* its dStateMgr_c */
/* the constants (r2), addresses and fields the bodies use */
#define SP_SID_STARTMEMBERBUTTONANIME 0x80995548u /* dSelectPlayer_c StateID_StartMemberButtonAnime (sFStateID_c, its static init) */
#define SC_SID_HIGHSCORECHECK 0x809956A8u /* dStaffCreditScore_c StateID_HighScoreCheck (sFStateID_c, its static init) */
#define SC_SID_HIGHSCOREANIMEENDWAIT 0x809956E8u /* dStaffCreditScore_c StateID_HighScoreAnimeEndWait (sFStateID_c, its static init) */
#define SC_SID_NO1PLAYERKIMESTARTWAIT 0x80995728u /* dStaffCreditScore_c StateID_No1PlayerKiMeStartWait (sFStateID_c, its static init) */
#define SC_SID_NO1PLAYERKIME 0x80995768u /* dStaffCreditScore_c StateID_No1PlayerKiMe (sFStateID_c, its static init) */
#define SI_SID_HITANIMEENDWAIT 0x80995990u /* dStockItem_c StateID_HitAnimeEndWait (sFStateID_c, its static init) */
#define ACTIVE_WIIMOTE_ID   0x8042A464u /* ActiveWiimoteID */
#define DAPYDEMOMNG_C_MSPINSTANC 0x80429C94u /* daPyDemoMng_c::mspInstance */
#define DINFO_C_MGAMEFLAG   0x80429F80u /* dInfo_c::mGameFlag */
#define D_8042A2C8          0x8042A2C8u /* (by use) */
#define FN_SI_DESTROYFORCELIST 0x807B1F30u /* si_destroyForceList (a function pointer) */
#define FN_SI_EFFECTCTOR    0x807AF4A0u /* si_effectCtor (a function pointer) */
#define FN_SI_STATEIFFDD0_DTOR 0x807AF4E0u /* si_stateIfFDD0_dtor (a function pointer) */
#define FORCE_LIST_DTOR     0x80776060u /* dWmLib::ForceInCourseList_t::~ForceInCourseList_t, the COLLECTION_COIN unit's copy (gm_coin_course.c) */
#define F_0                 0x809359DCu /* 0f */
#define F_0_9               0x809358A4u /* 0.9f */
#define F_1                 0x809358A0u /* 1f */
#define F_1_5990            0x80935990u /* 1f */
#define F_26                0x809359E0u /* 26f */
#define GAMEKEY_P           0x80429F50u /* dGameKey_c::m_instance */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance */
#define NOW_SCENE           0x80428732u /* u16 dScene_c::m_nowScene */
#define OBJ_INIT_12         0x8042CF6Cu /* (the static init's constant, as gm_py_demo.c names it) */
#define PY_CREATE_ITEM      0x80354E80u /* daPyMng_c::mCreateItem[4] */
#define PY_PLAYER_MODE      0x80354E70u /* daPyMng_c::mPlayerMode[4] */
#define PY_PLAYER_TYPE      0x80354E60u /* daPyMng_c::mPlayerType[4] */
#define REMOCON_MNG_P       0x8042A028u /* dRemoconMng_c::m_instance */
#define SB_BSS_55B8         0x809955B8u /* (dSequenceBG_c's bss, by use) */
#define SB_BSS_55D4         0x809955D4u /* (dSequenceBG_c's bss, by use) */
#define SB_PROFILE          0x8094EC50u /* the profile SEQUENCE_BG (its build first) and the unit's data after it */
#define SB_RO_57D8          0x809357D8u /* (dSequenceBG_c's rodata, by use) */
#define SB_RO_57F4          0x809357F4u /* (dSequenceBG_c's rodata, by use) */
#define SB_RO_5810          0x80935810u /* (dSequenceBG_c's rodata, by use) */
#define SB_RO_5834          0x80935834u /* (dSequenceBG_c's rodata, by use) */
#define SB_VTABLE           0x8094F098u /* dSequenceBG_c's vtable */
#define SC_BSS_55D8         0x809955D8u /* (dStaffCreditScore_c's bss, by use) */
#define SC_DATA_F0F0        0x8094F0F0u /* (dStaffCreditScore_c's data, by use) */
#define SC_DATA_F32C        0x8094F32Cu /* (dStaffCreditScore_c's data, by use) */
#define SC_DATA_F330        0x8094F330u /* (dStaffCreditScore_c's data, by use) */
#define SC_DATA_F728        0x8094F728u /* (dStaffCreditScore_c's data, by use) */
#define SC_PROFILE          0x8094F0E8u /* the profile STAFF_CREDIT_SCORE (its build first) and the unit's data after it */
#define SC_RO_58A8          0x809358A8u /* (dStaffCreditScore_c's rodata, by use) */
#define SC_SID_ENDWAIT      0x809957A8u /* dStaffCreditScore_c StateID_EndWait (sFStateID_c, its static init) */
#define SC_SID_NOWDISP      0x80995668u /* dStaffCreditScore_c StateID_NowDisp (sFStateID_c, its static init) */
#define SC_SID_ONSTAGEANIMEENDWAIT 0x80995628u /* dStaffCreditScore_c StateID_OnStageAnimeEndWait (sFStateID_c, its static init) */
#define SC_SID_ONSTAGEWAIT  0x809955E8u /* dStaffCreditScore_c StateID_OnStageWait (sFStateID_c, its static init) */
#define SC_STATE_FCT_VT     0x8094F3E8u /* sFStateFct_c<dStaffCreditScore_c>'s vtable */
#define SC_STATE_MGR_VT     0x8094F3B8u /* dStateMgr_c<dStaffCreditScore_c>'s vtable */
#define SC_STATE_VT         0x8094F400u /* sFState_c<dStaffCreditScore_c>'s vtable */
#define SC_VTABLE           0x8094F338u /* dStaffCreditScore_c's vtable */
#define SC_VTABLE2          0x8094F388u /* dStaffCreditScore_c's second vtable (its dStateMgr_c forwarders) */
#define SH_BSS_5A08         0x80995A08u /* (dStockItemShadow_c's bss, by use) */
#define SH_PROFILE          0x809501C0u /* the profile STOCK_ITEM_SHADOW (its build first) and the unit's data after it */
#define SH_RO_5A88          0x80935A88u /* (dStockItemShadow_c's rodata, by use) */
#define SH_VTABLE           0x809503E8u /* dStockItemShadow_c's vtable */
#define SI_BSS_57D8         0x809957D8u /* (dStockItem_c's bss, by use) */
#define SI_DATA_0188        0x80950188u /* (dStockItem_c's data, by use) */
#define SI_DATA_F760        0x8094F760u /* (dStockItem_c's data, by use) */
#define SI_DATA_F770        0x8094F770u /* (dStockItem_c's data, by use) */
#define SI_DATA_FCE0        0x8094FCE0u /* (dStockItem_c's data, by use) */
#define SI_DATA_FDD0        0x8094FDD0u /* (dStockItem_c's data, by use) */
#define SI_RO_58E0          0x809358E0u /* (dStockItem_c's rodata, by use) */
#define SI_RO_58F4          0x809358F4u /* (dStockItem_c's rodata, by use) */
#define SI_RO_5910          0x80935910u /* (dStockItem_c's rodata, by use) */
#define SI_RO_5988          0x80935988u /* (dStockItem_c's rodata, by use) */
#define SI_RO_5998          0x80935998u /* (dStockItem_c's rodata, by use) */
#define SI_RO_59E8          0x809359E8u /* (dStockItem_c's rodata, by use) */
#define SI_RO_5A00          0x80935A00u /* (dStockItem_c's rodata, by use) */
#define SI_RO_5A1C          0x80935A1Cu /* (dStockItem_c's rodata, by use) */
#define SI_RO_5A38          0x80935A38u /* (dStockItem_c's rodata, by use) */
#define SI_SID_BUTTONCHANGEANIMEENDWAIT 0x80995890u /* dStockItem_c StateID_ButtonChangeAnimeEndWait (sFStateID_c, its static init) */
#define SI_SID_ITEMSELECTWAIT 0x809958D0u /* dStockItem_c StateID_ItemSelectWait (sFStateID_c, its static init) */
#define SI_SID_SUCCESSIONITEMSELECTWAIT 0x80995910u /* dStockItem_c StateID_SuccessionItemSelectWait (sFStateID_c, its static init) */
#define SI_SID_WINDOWCLOSEANIMEENDWAIT 0x80995950u /* dStockItem_c StateID_WindowCloseAnimeEndWait (sFStateID_c, its static init) */
#define SI_SID_WINDOWCLOSEWAIT 0x809959D0u /* dStockItem_c StateID_WindowCloseWait (sFStateID_c, its static init) */
#define SI_SID_WINDOWOPENANIMEENDWAIT 0x80995850u /* dStockItem_c StateID_WindowOpenAnimeEndWait (sFStateID_c, its static init) */
#define SI_SID_WINDOWOPENINIT 0x80995810u /* dStockItem_c StateID_WindowOpenInit (sFStateID_c, its static init) */
#define SI_STATE_FCT_VT     0x8094FDA0u /* sFStateFct_c<dStockItem_c>'s vtable */
#define SI_STATE_MGR_VT     0x8094FD70u /* dStateMgr_c<dStockItem_c>'s vtable */
#define SI_STATE_VT         0x8094FDB8u /* sFState_c<dStockItem_c>'s vtable */
#define SI_VTABLE           0x8094FCF0u /* dStockItem_c's vtable */
#define SI_VTABLE2          0x8094FD40u /* dStockItem_c's second vtable (its dStateMgr_c forwarders) */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define SP_BSS_53B8         0x809953B8u /* (dSelectPlayer_c's bss, by use) */
#define SP_DATA_EC1C        0x8094EC1Cu /* (dSelectPlayer_c's data, by use) */
#define SP_PROFILE          0x8094E428u /* the profile SELECT_PLAYER (its build first) and the unit's data after it */
#define SP_RO_5708          0x80935708u /* (dSelectPlayer_c's rodata, by use) */
#define SP_SID_BUTTONCHANGEANIMEENDWAIT 0x80995488u /* dSelectPlayer_c StateID_ButtonChangeAnimeEndWait (sFStateID_c, its static init) */
#define SP_SID_EXITANIMEENDWAIT 0x80995588u /* dSelectPlayer_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define SP_SID_INFOONSTAGEANIMEENDWAIT 0x80995448u /* dSelectPlayer_c StateID_InfoOnStageAnimeEndWait (sFStateID_c, its static init) */
#define SP_SID_MULTISTARTMEMBERSELECT 0x80995508u /* dSelectPlayer_c StateID_MultiStartMemberSelect (sFStateID_c, its static init) */
#define SP_SID_ONSTAGEANIMEENDWAIT 0x80995408u /* dSelectPlayer_c StateID_OnStageAnimeEndWait (sFStateID_c, its static init) */
#define SP_SID_STARTMEMBERSELECT 0x809954C8u /* dSelectPlayer_c StateID_StartMemberSelect (sFStateID_c, its static init) */
#define SP_SID_STARTWAIT    0x809953C8u /* dSelectPlayer_c StateID_StartWait (sFStateID_c, its static init) */
#define SP_STATE_FCT_VT     0x8094E8D8u /* sFStateFct_c<dSelectPlayer_c>'s vtable */
#define SP_STATE_MGR_VT     0x8094E8A8u /* dStateMgr_c<dSelectPlayer_c>'s vtable */
#define SP_STATE_VT         0x8094E8F0u /* sFState_c<dSelectPlayer_c>'s vtable */
#define SP_VTABLE           0x8094E828u /* dSelectPlayer_c's vtable */
#define SP_VTABLE2          0x8094E878u /* dSelectPlayer_c's second vtable (its dStateMgr_c forwarders) */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */
#define TE_BSS_5A28         0x80995A28u /* (dTheEnd_c's bss, by use) */
#define TE_DATA_0740        0x80950740u /* (dTheEnd_c's data, by use) */
#define TE_PROFILE          0x80950438u /* the profile THE_END (its build first) and the unit's data after it */
#define TE_RO_5AA8          0x80935AA8u /* (dTheEnd_c's rodata, by use) */
#define TE_RO_5AB0          0x80935AB0u /* (dTheEnd_c's rodata, by use) */
#define TE_SID_EXITANIMEENDWAIT 0x80995AF8u /* dTheEnd_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define TE_SID_NOWDISP      0x80995AB8u /* dTheEnd_c StateID_NowDisp (sFStateID_c, its static init) */
#define TE_SID_ONSTAGEANIMEENDWAIT 0x80995A78u /* dTheEnd_c StateID_OnStageAnimeEndWait (sFStateID_c, its static init) */
#define TE_SID_ONSTAGEWAIT  0x80995A38u /* dTheEnd_c StateID_OnStageWait (sFStateID_c, its static init) */
#define TE_STATE_FCT_VT     0x80950578u /* sFStateFct_c<dTheEnd_c>'s vtable */
#define TE_STATE_MGR_VT     0x80950548u /* dStateMgr_c<dTheEnd_c>'s vtable */
#define TE_STATE_VT         0x80950590u /* sFState_c<dTheEnd_c>'s vtable */
#define TE_VTABLE           0x809504C8u /* dTheEnd_c's vtable */
#define TE_VTABLE2          0x80950518u /* dTheEnd_c's second vtable (its dStateMgr_c forwarders) */
#define TU_BSS_5B28         0x80995B28u /* (dTimeUp_c's bss, by use) */
#define TU_DATA_0ADC        0x80950ADCu /* (dTimeUp_c's data, by use) */
#define TU_PROFILE          0x80950778u /* the profile TIME_UP (its build first) and the unit's data after it */
#define TU_RO_5AB8          0x80935AB8u /* (dTimeUp_c's rodata, by use) */
#define TU_RO_5AC8          0x80935AC8u /* (dTimeUp_c's rodata, by use) */
#define TU_SID_DISPENDWAIT  0x80995BB8u /* dTimeUp_c StateID_DispEndWait (sFStateID_c, its static init) */
#define TU_SID_DISPWAIT     0x80995B38u /* dTimeUp_c StateID_DispWait (sFStateID_c, its static init) */
#define TU_SID_EXITANIMEENDWAIT 0x80995BF8u /* dTimeUp_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define TU_SID_OPENANIMEENDWAIT 0x80995B78u /* dTimeUp_c StateID_OpenAnimeEndWait (sFStateID_c, its static init) */
#define TU_STATE_FCT_VT     0x80950918u /* sFStateFct_c<dTimeUp_c>'s vtable */
#define TU_STATE_MGR_VT     0x809508E8u /* dStateMgr_c<dTimeUp_c>'s vtable */
#define TU_STATE_VT         0x80950930u /* sFState_c<dTimeUp_c>'s vtable */
#define TU_VTABLE           0x80950868u /* dTimeUp_c's vtable */
#define TU_VTABLE2          0x809508B8u /* dTimeUp_c's second vtable (its dStateMgr_c forwarders) */

/* 0x807ABE20: the profile's build (SELECT_PLAYER): new dSelectPlayer_c */
static void sp_build(GM_CTX) {
    I2_FN(0x807ABE20u);
    R(3) = 640;
    BL(0x807ABE34u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807ABE40u, hle_fn_2_3E6A0);
    }
}

/* 0x807ABE50: dSelectPlayer_c::dSelectPlayer_c (by use: the build's constructor, the vtable 0x8094E828) */
static void sp_ctor(GM_CTX) {
    I2_FN(0x807ABE50u);
    NV_R(30, R(3));
    BL(0x807ABE6Cu, __ct__7dBase_cFv_8006C420);
    R(3) = SP_VTABLE;
    R(10) = SP_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = SP_STATE_FCT_VT;
    R(7) = SP_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(5) = R(30) + 120;
    R(4) = R(30) + 116;
    R(3) = R(30) + SP_STATE_MGR;
    gm_set_u32(R(30) + SP_STATE, R(10));
    R(6) = SP_SID_STARTWAIT;
    gm_set_u32(R(30) + 116, R(9));
    gm_set_u32(R(30) + 120, R(8));
    gm_set_u32(R(30) + 124, R(7));
    gm_set_u32(R(30) + 128, R(30));
    gm_set_u32(R(30) + 132, R(31));
    BL(0x807ABECCu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = R(30) + SP_LAYOUT;
    R(4) = SP_VTABLE2;
    gm_set_u32(R(30) + SP_STATE, R(4));
    BL(0x807ABEE0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    gm_set_u8(R(30) + 616, (uint8_t)R(31));
    R(3) = R(30);
}

/* 0x807ABF00: sFState_c<dSelectPlayer_c>'s destructor (this, flags; vtable 0x8094E8F0) (by use) */
static void sp_state_dtor(GM_CTX) {
    I2_FN(0x807ABF00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807ABF28u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807ABF40: sFStateFct_c<dSelectPlayer_c>'s destructor (this, flags; vtable 0x8094E8D8) (by use) */
static void sp_stateFct_dtor(GM_CTX) {
    I2_FN(0x807ABF40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807ABF68u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807ABF80: dStateMgr_c<dSelectPlayer_c>'s destructor (this, flags; vtable 0x8094E8A8) (by use) */
static void sp_stateMgr_dtor(GM_CTX) {
    I2_FN(0x807ABF80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807ABFB4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807ABFC4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807ABFE0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void sp_sw_dtor(GM_CTX) {
    I2_FN(0x807ABFE0u);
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
            BL(0x807AC018u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807AC028u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807AC050: dSelectPlayer_c::dtor (vtable 0x8094E828 + 0x48) */
static void sp_dtor(GM_CTX) {
    I2_FN(0x807AC050u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 172;
    BL(0x807AC080u, hle___dt__Q23m2d13EmbedLayout_cFv);
    { uint32_t a_ = R(30); R(0) = a_ + 0x70u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x807AC09Cu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x807AC0A8u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807AC0B8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807AC0E0: dSelectPlayer_c::create (vtable 0x8094E828 + 0x8) */
static void sp_create(GM_CTX) {
    I2_FN(0x807AC0E0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 616);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x807AC10Cu, hle_fn_2_3E9D0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = 0;
    R(3) = 1;
    gm_set_u8(R(31) + 616, (uint8_t)R(3));
    R(3) = R(31) + SP_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    gm_set_u8(R(31) + 617, (uint8_t)R(0));
    gm_set_u8(R(31) + 618, (uint8_t)R(0));
    gm_set_u8(R(31) + 619, (uint8_t)R(0));
    gm_set_u32(R(31) + 620, R(0));
    BL(0x807AC148u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + SP_LAYOUT;
    BL(0x807AC150u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + 180);
    R(3) = R(31) + SP_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807AC164u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x807AC180: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void sp_initLayout(GM_CTX) {
    I2_FN(0x807AC180u);
    NV_R(31, SP_PROFILE);
    NV_R(30, SP_RO_5708);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 616);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(4) = R(31) + 956;
    R(5) = 0;
    R(3) = R(3) + 172;
    BL(0x807AC1D0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(29) + 180);
    R(3) = R(29) + SP_LAYOUT;
    R(4) = R(31) + 996;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x807AC1FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + SP_LAYOUT;
    R(4) = R(31) + 336;
    R(5) = 8;
    BL(0x807AC20Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
    R(3) = R(29) + SP_LAYOUT;
    R(4) = R(31) + 496;
    R(5) = R(30) + 16;
    R(6) = 26;
    BL(0x807AC220u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
    R(3) = R(29) + SP_LAYOUT;
    R(4) = R(31) + 656;
    R(5) = R(29) + 580;
    R(6) = 7;
    BL(0x807AC234u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
    R(3) = R(29) + SP_LAYOUT;
    R(4) = R(31) + 720;
    R(5) = R(29) + 608;
    R(6) = 2;
    BL(0x807AC248u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
    R(3) = R(29) + SP_LAYOUT;
    R(4) = R(31) + 816;
    R(5) = R(30) + 120;
    R(6) = 107;
    R(7) = 10;
    BL(0x807AC260u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
    R(3) = R(29) + SP_LAYOUT;
    R(4) = R(31) + 916;
    R(5) = R(30) + 160;
    R(6) = 108;
    R(7) = 7;
    BL(0x807AC278u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
    R(3) = R(29) + SP_LAYOUT;
    R(4) = R(31) + 952;
    R(5) = R(30) + 188;
    R(6) = 2;
    R(7) = 1;
    BL(0x807AC290u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
    R(0) = 8;
    gm_set_u8(R(29) + 184, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x807AC2C0: dSelectPlayer_c::preExecute (vtable 0x8094E828 + 0x24) */
static void sp_preExecute(GM_CTX) {
    I2_FN(0x807AC2C0u);
    BL(0x807AC2D0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x807AC2E4u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x807AC300: dSelectPlayer_c::execute (vtable 0x8094E828 + 0x20) */
static void sp_execute(GM_CTX) {
    I2_FN(0x807AC300u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 616);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 617);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807AC33Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + SP_LAYOUT;
            BL(0x807AC344u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 180);
            R(3) = R(31) + SP_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807AC358u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807AC370: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094E828 + 0x60) */
static void sp_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AC380: dSelectPlayer_c::draw (vtable 0x8094E828 + 0x2C) */
static void sp_draw(GM_CTX) {
    I2_FN(0x807AC380u);
    R(0) = gm_u8(R(3) + 616);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 617);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 172;
            BL(0x807AC3ACu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x807AC3C0: dSelectPlayer_c::doDelete (vtable 0x8094E828 + 0x14) */
static void sp_doDelete(GM_CTX) {
    R(3) = R(3) + SP_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x807AC3D0: dSelectPlayer_c::initializeState_StartWait (its StateID's, sinit) */
static void sp_initializeState_StartWait(GM_CTX) {
    return;
}

/* 0x807AC3E0: dSelectPlayer_c::executeState_StartWait (its StateID's, sinit) */
static void sp_executeState_StartWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 618);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0;
    gm_set_u8(R(3) + 618, (uint8_t)R(0));
    R(4) = 0x80430000u;
    gm_set_u8(R(3) + 619, (uint8_t)R(0));
    gm_set_u32(R(3) + 624, R(0));
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    int skip_1 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 608);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(3) + 612);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(0) = gm_u32(R(3) + 620);
        if (CMPS(R(0), 0) != 0) {
            skip_1 = 1;
        }
        if (!skip_1) {
            R(0) = 1;
            gm_set_u32(R(3) + 620, R(0));
            skip_1 = 1;
        }
    }
    if (!skip_1) {
        R(4) = gm_u32(R(3) + 608);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(3) + 612);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    }
    { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = SP_SID_ONSTAGEANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AC484: (empty; no StateID or vtable here refers to it) (by use) */
static void sp_noop_ac484(GM_CTX) {
    return;
}

/* 0x807AC490: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094E828 + 0x68) */
static void sp_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AC4A0: dSelectPlayer_c::finalizeState_StartWait (its StateID's, sinit) */
static void sp_finalizeState_StartWait(GM_CTX) {
    return;
}

/* 0x807AC4B0: dSelectPlayer_c::initializeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void sp_initializeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807AC4B0u);
    NV_R(30, R(3));
    R(3) = R(3) + SP_LAYOUT;
    BL(0x807AC4D0u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    NV_R(31, 1);
    for (;;) {
        R(4) = R(31);
        R(3) = R(30) + SP_LAYOUT;
        R(5) = 0;
        BL(0x807AC4E4u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 8) > 0) break;
        GM_LOOP();
    }
    R(3) = R(30) + SP_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x807AC500u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x807AC520: dSelectPlayer_c::executeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void sp_executeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807AC520u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + SP_LAYOUT;
    BL(0x807AC540u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + SP_STATE);
        R(3) = R(31) + SP_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = SP_SID_INFOONSTAGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807AC564u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807AC580: dSelectPlayer_c::finalizeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void sp_finalizeState_OnStageAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807AC590: dSelectPlayer_c::initializeState_InfoOnStageAnimeEndWait (its StateID's, sinit) */
static void sp_initializeState_InfoOnStageAnimeEndWait(GM_CTX) {
    R(4) = 1;
    R(5) = 0;
    R(3) = R(3) + SP_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x807AC5A0: dSelectPlayer_c::executeState_InfoOnStageAnimeEndWait (its StateID's, sinit) */
static void sp_executeState_InfoOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807AC5A0u);
    R(4) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + SP_LAYOUT;
    BL(0x807AC5C0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + SP_STATE);
        R(3) = R(31) + SP_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = SP_SID_BUTTONCHANGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807AC5E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807AC600: dSelectPlayer_c::finalizeState_InfoOnStageAnimeEndWait (its StateID's, sinit) */
static void sp_finalizeState_InfoOnStageAnimeEndWait(GM_CTX) {
    R(4) = -1;
    R(0) = 1;
    gm_set_u32(R(3) + 628, R(4));
    R(5) = 0x80430000u;
    R(4) = 0;
    gm_set_u32(R(3) + 636, R(0));
    R(3) = gm_u32(D_8042A2C8);
    hle_HideSelectCursor(ctx, base); return;
}

/* 0x807AC620: dSelectPlayer_c::initializeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void sp_initializeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x807AC620u);
    NV_R(31, R(3));
    R(3) = R(3) + SP_LAYOUT;
    BL(0x807AC63Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(4) = gm_u32(R(31) + 628);
    gm_set_u32(R(31) + 632, R(4));
    if (CMPS(R(4), 0) >= 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(DINFO_C_MGAMEFLAG);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(4) + 14;
            gm_set_u32(R(31) + 632, R(4));
            R(3) = R(31) + SP_LAYOUT;
            R(5) = 0;
            BL(0x807AC670u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        } else {
            R(4) = R(4) + 14;
            gm_set_u32(R(31) + 632, R(4));
            R(3) = R(31) + SP_LAYOUT;
            R(5) = 0;
            BL(0x807AC688u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        }
        R(3) = 0x80430000u;
        R(4) = 120;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x807AC69Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 620);
        R(0) = R(3) + 5;
        gm_set_u32(R(31) + 628, R(0));
    } else {
        R(3) = gm_u32(R(31) + 620);
        R(0) = R(3) + 2;
        gm_set_u32(R(31) + 628, R(0));
    }
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + SP_LAYOUT;
    R(5) = 0;
    BL(0x807AC6D8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x807AC6F0: dSelectPlayer_c::executeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void sp_executeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x807AC6F0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 628);
    R(3) = R(3) + SP_LAYOUT;
    BL(0x807AC710u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(DINFO_C_MGAMEFLAG);
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + SP_STATE);
            R(3) = R(31) + SP_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = SP_SID_MULTISTARTMEMBERSELECT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807AC744u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + SP_STATE);
            R(3) = R(31) + SP_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = SP_SID_STARTMEMBERSELECT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807AC764u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807AC780: dSelectPlayer_c::finalizeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void sp_finalizeState_ButtonChangeAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807AC790: dSelectPlayer_c::initializeState_StartMemberSelect (its StateID's, sinit) */
static void sp_initializeState_StartMemberSelect(GM_CTX) {
    R(0) = gm_u32(R(3) + 620);
    R(4) = 0;
    R(5) = 0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 580);
    SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib_800B44D0(ctx, base); return;
}

/* 0x807AC7B0: dSelectPlayer_c::executeState_StartMemberSelect (its StateID's, sinit) */
static void sp_executeState_StartMemberSelect(GM_CTX) {
    I2_FN(0x807AC7B0u);
    R(4) = 0x80430000u;
    NV_R(31, SP_BSS_53B8);
    NV_R(30, R(3));
    R(6) = gm_u32(R(3) + 620);
    R(5) = gm_u32(GAMEKEY_P);
    cr_cmp_s(ctx, 1, (int32_t)R(6), 0);
    int skip_2 = 0;
    if (CR_BIT(ctx, 6)) {
        skip_2 = 1;
    }
    int skip_3 = 0;
    if (!skip_2) {
        R(4) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(5) + R(0);
        R(4) = gm_u32(R(4) + 4);
        R(4) = gm_u32(R(4) + 28);
        R(0) = R(4) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 6)) {
                gm_set_u32(R(3) + 636, R(6));
            }
            R(6) = 0;
            skip_3 = 1;
        }
        if (!skip_3) {
            R(0) = R(4) & 0x8u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(6) = R(6) - 1;
                if (CMPS(R(6), 1) >= 0) {
                    skip_3 = 1;
                }
                if (!skip_3) {
                    R(6) = 1;
                    skip_3 = 1;
                }
            }
            if (!skip_3) {
                R(0) = R(4) & 0x4u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    skip_3 = 1;
                }
                if (!skip_3) {
                    R(6) = R(6) + 1;
                    if (CMPS(R(6), 3) <= 0) {
                        skip_3 = 1;
                    }
                    if (!skip_3) {
                        R(6) = 3;
                        skip_3 = 1;
                    }
                }
            }
        }
    }
    if (!skip_3) {
        R(4) = 0x80430000u;
        R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(5) + R(0);
        R(4) = gm_u32(R(4) + 4);
        R(0) = gm_u32(R(4) + 28);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(6) = gm_u32(R(3) + 636);
        }
    }
    R(0) = gm_u32(R(3) + 620);
    if (CMPS(R(6), R(0)) != 0) {
        gm_set_u32(R(3) + 620, R(6));
        R(4) = R(31) + 208;
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807AC894u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 2304;
    R(3) = gm_u32(R(3) - 23448);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x807AC8B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(30) + 624, R(0));
        R(3) = R(30) + SP_STATE;
        R(4) = R(31) + 400;
        R(12) = gm_u32(R(30) + SP_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807AC8DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(30) + 620);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(3) = 0x80430000u;
        R(4) = 803;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x807AC8FCu, hle_startSystemSe__11SndAudioMgrFUiUl);
        return;
    }
    R(3) = 0;
    BL(0x807AC908u, _Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei_800B53A0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = -1;
        gm_set_u32(R(30) + 624, R(0));
        R(3) = 0x80430000u;
        R(4) = 122;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x807AC92Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(12) = gm_u32(R(30) + SP_STATE);
        R(3) = R(30) + SP_STATE;
        R(4) = R(31) + 464;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807AC944u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807AC960: dSelectPlayer_c::finalizeState_StartMemberSelect (its StateID's, sinit) */
static void sp_finalizeState_StartMemberSelect(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 23864);
    hle_HideSelectCursor(ctx, base); return;
}

/* 0x807AC970: dSelectPlayer_c::initializeState_MultiStartMemberSelect (its StateID's, sinit) */
static void sp_initializeState_MultiStartMemberSelect(GM_CTX) {
    R(6) = gm_u32(R(3) + 620);
    R(4) = 0;
    R(5) = 0;
    R(0) = R(6) + 3;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 580);
    SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib_800B44D0(ctx, base); return;
}

/* 0x807AC990: dSelectPlayer_c::executeState_MultiStartMemberSelect (its StateID's, sinit) */
static void sp_executeState_MultiStartMemberSelect(GM_CTX) {
    I2_FN(0x807AC990u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, SP_BSS_53B8);
    NV_R(30, R(3));
    R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(4) = gm_u32(GAMEKEY_P);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(3) + 620);
    R(4) = R(4) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(6) = R(5);
    R(4) = gm_u32(R(4) + 28);
    R(0) = R(4) & 0x8u;
    CR0(ctx, R(0));
    int skip_4 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(5), 2) < 0) {
            skip_4 = 1;
        }
        if (!skip_4) {
            R(6) = R(5) - 1;
            skip_4 = 1;
        }
    }
    if (!skip_4) {
        R(0) = R(4) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (CMPS(R(5), 2) <= 0) {
                R(6) = R(5) + 1;
            }
        }
    }
    if (CMPS(R(6), R(5)) != 0) {
        gm_set_u32(R(3) + 620, R(6));
        R(4) = R(31) + 208;
        { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807ACA24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 2304;
    R(3) = gm_u32(R(3) - 23448);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x807ACA44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(30) + 624, R(0));
        R(3) = R(30) + SP_STATE;
        R(4) = R(31) + 400;
        R(12) = gm_u32(R(30) + SP_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807ACA6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 0;
    BL(0x807ACA74u, _Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei_800B53A0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = -1;
        gm_set_u32(R(30) + 624, R(0));
        R(3) = 0x80430000u;
        R(4) = 122;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x807ACA98u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(12) = gm_u32(R(30) + SP_STATE);
        R(3) = R(30) + SP_STATE;
        R(4) = R(31) + 464;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807ACAB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807ACAD0: dSelectPlayer_c::finalizeState_MultiStartMemberSelect (its StateID's, sinit) */
static void sp_finalizeState_MultiStartMemberSelect(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 23864);
    hle_HideSelectCursor(ctx, base); return;
}

/* 0x807ACAE0: dSelectPlayer_c::initializeState_StartMemberButtonAnime (its StateID's, sinit) */
static void sp_initializeState_StartMemberButtonAnime(GM_CTX) {
    I2_FN(0x807ACAE0u);
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 121;
    BL(0x807ACB08u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 23864);
    BL(0x807ACB18u, hle_HideSelectCursor);
    R(3) = 0x80430000u;
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(31) + 620);
        R(3) = R(31) + SP_LAYOUT;
        R(5) = 0;
        R(4) = R(4) + 12;
        BL(0x807ACB3Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(4) = gm_u32(R(31) + 620);
        R(3) = R(31) + SP_LAYOUT;
        R(5) = 0;
        R(4) = R(4) + 9;
        BL(0x807ACB54u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
}

/* 0x807ACB70: dSelectPlayer_c::executeState_StartMemberButtonAnime (its StateID's, sinit) */
static void sp_executeState_StartMemberButtonAnime(GM_CTX) {
    I2_FN(0x807ACB70u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + SP_LAYOUT;
    BL(0x807ACB90u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + SP_STATE);
        R(3) = R(31) + SP_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = SP_SID_EXITANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807ACBB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807ACBD0: dSelectPlayer_c::finalizeState_StartMemberButtonAnime (its StateID's, sinit) */
static void sp_finalizeState_StartMemberButtonAnime(GM_CTX) {
    return;
}

/* 0x807ACBE0: dSelectPlayer_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void sp_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x807ACBE0u);
    R(4) = 23;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + SP_LAYOUT;
    BL(0x807ACC04u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = gm_u32(R(31) + 624);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31) + SP_LAYOUT;
        R(4) = 24;
        R(5) = 0;
        BL(0x807ACC20u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(3) = R(31) + SP_LAYOUT;
        R(4) = 25;
        R(5) = 0;
        BL(0x807ACC34u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
}

/* 0x807ACC50: dSelectPlayer_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void sp_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x807ACC50u);
    R(4) = 23;
    NV_R(31, R(3));
    R(3) = R(3) + SP_LAYOUT;
    BL(0x807ACC70u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + SP_LAYOUT;
        R(4) = 24;
        BL(0x807ACC84u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31) + SP_LAYOUT;
            R(4) = 25;
            BL(0x807ACC98u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(31) + SP_STATE);
                R(3) = R(31) + SP_STATE;
                R(12) = gm_u32(R(12) + 24);
                R(4) = SP_SID_STARTWAIT;
                ctx->ctr = R(12);
                { ctx->lr = 0x807ACCC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x807ACCE0: dSelectPlayer_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void sp_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = ld16(base, (NOW_SCENE));
    if (CMPU(R(0), 0xBu) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 617, (uint8_t)R(0));
    }
    R(0) = 1;
    gm_set_u8(R(3) + 619, (uint8_t)R(0));
}

/* 0x807ACD10: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void sp_stateFct_build(GM_CTX) {
    I2_FN(0x807ACD10u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807ACD40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807ACD70: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void sp_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807ACD80: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void sp_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807ACDA0: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void sp_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807ACDC0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void sp_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807ACDE0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094E828 + 0x5C) */
static void sp_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807ACDF0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094E828 + 0x64) */
static void sp_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807ACE00: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094E828 + 0x6C) */
static void sp_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807ACE10: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094E828 + 0x70) */
static void sp_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807ACE20: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094E828 + 0x74) */
static void sp_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807ACE30: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094E828 + 0x78) */
static void sp_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807ACE40: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094E828 + 0x7C) */
static void sp_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807ACEE0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void sp_sinit(GM_CTX) {
    I2_FN(0x807ACEE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    NV_R(29, SP_PROFILE);
    R(3) = R(29) + 1376;
    NV_R(27, gm_u32(R(29) + 1376));
    R(6) = R(29) + 1388;
    R(5) = R(29) + 1400;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, SP_BSS_53B8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1664;
    R(10) = gm_u32(R(29) + 1388);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1400);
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
    BL(0x807ACF64u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, SP_DATA_EC1C);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x807B0000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(31) - 10992;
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
    BL(0x807ACFCCu, __register_global_object_8076D820);
    R(3) = R(29) + 1412;
    R(6) = R(29) + 1424;
    R(5) = R(29) + 1436;
    NV_R(27, gm_u32(R(29) + 1412));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1700;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1424);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1436);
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
    BL(0x807AD02Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 10992;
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
    BL(0x807AD088u, __register_global_object_8076D820);
    R(3) = R(29) + 1448;
    R(6) = R(29) + 1460;
    R(5) = R(29) + 1472;
    NV_R(27, gm_u32(R(29) + 1448));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1748;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1460);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1472);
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
    BL(0x807AD0E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 10992;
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
    BL(0x807AD144u, __register_global_object_8076D820);
    R(3) = R(29) + 1484;
    R(6) = R(29) + 1496;
    R(5) = R(29) + 1508;
    NV_R(27, gm_u32(R(29) + 1484));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1800;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1496);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1508);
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
    BL(0x807AD1A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 10992;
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
    BL(0x807AD200u, __register_global_object_8076D820);
    R(3) = R(29) + 1520;
    R(6) = R(29) + 1532;
    R(5) = R(29) + 1544;
    NV_R(27, gm_u32(R(29) + 1520));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1852;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1532);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1544);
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
    BL(0x807AD260u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 10992;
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
    BL(0x807AD2BCu, __register_global_object_8076D820);
    R(3) = R(29) + 1556;
    R(6) = R(29) + 1568;
    R(5) = R(29) + 1580;
    NV_R(27, gm_u32(R(29) + 1556));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1896;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1568);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1580);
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
    BL(0x807AD31Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 10992;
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
    BL(0x807AD378u, __register_global_object_8076D820);
    R(3) = R(29) + 1592;
    R(6) = R(29) + 1604;
    R(5) = R(29) + 1616;
    NV_R(27, gm_u32(R(29) + 1592));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1944;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1604);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1616);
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
    BL(0x807AD3D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 10992;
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
    BL(0x807AD434u, __register_global_object_8076D820);
    R(3) = R(29) + 1628;
    R(6) = R(29) + 1640;
    R(5) = R(29) + 1652;
    NV_R(27, gm_u32(R(29) + 1628));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1992;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 1640);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1652);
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
    BL(0x807AD494u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 10992;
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
    BL(0x807AD4F0u, __register_global_object_8076D820);
    R(11) = sp + 320;
}

/* 0x807AD600: the profile's build (SEQUENCE_BG): new dSequenceBG_c */
static void sb_build(GM_CTX) {
    I2_FN(0x807AD600u);
    R(3) = 640;
    BL(0x807AD614u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807AD620u, hle_fn_2_3FE80);
    }
}

/* 0x807AD630: dSequenceBG_c::dSequenceBG_c (by use: the build's constructor, the vtable 0x8094F098) */
static void sb_ctor(GM_CTX) {
    I2_FN(0x807AD630u);
    NV_R(31, R(3));
    BL(0x807AD648u, __ct__7dBase_cFv_8006C420);
    R(3) = R(31) + SB_LAYOUT;
    R(4) = SB_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x807AD65Cu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 636, (uint8_t)R(0));
    R(3) = R(31);
}

/* 0x807AD680: dSequenceBG_c::dtor (vtable 0x8094F098 + 0x48) */
static void sb_dtor(GM_CTX) {
    I2_FN(0x807AD680u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 116;
        BL(0x807AD6B0u, hle___dt__Q23m2d13EmbedLayout_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807AD6BCu, __dt__7dBase_cFv_8006C490);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807AD6CCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807AD6F0: dSequenceBG_c::create (vtable 0x8094F098 + 0x8) */
static void sb_create(GM_CTX) {
    I2_FN(0x807AD6F0u);
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 636);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x807AD728u, hle_fn_2_40060);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(28);
    BL(0x807AD740u, hle_fn_2_40120);
    R(3) = R(28) + SB_LAYOUT;
    R(4) = 8;
    R(5) = 0;
    BL(0x807AD750u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(28) + SB_LAYOUT;
    BL(0x807AD758u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(28) + 124);
    R(3) = R(28) + SB_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807AD76Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + SB_LAYOUT;
    BL(0x807AD774u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(0) = 1;
    gm_set_u8(R(28) + 128, (uint8_t)R(0));
    R(3) = gm_u32(R(28) + 524);
    NV_R(30, 1);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    for (;;) {
        R(4) = R(30);
        R(3) = R(28) + SB_LAYOUT;
        BL(0x807AD7A0u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 7) > 0) break;
        GM_LOOP();
    }
    NV_R(29, 0);
    NV_R(31, SB_RO_57F4);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + 504);
        LFS(1, R(31) + 0);
        R(3) = R(0) + R(30);
        R(3) = gm_u32(R(3) + 40);
        BL(0x807AD7D0u, hle_setSpeed__Q23m2d11FrameCtrl_cFf);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 40);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 7);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = 1;
    gm_set_u8(R(28) + 636, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x807AD810: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void sb_initLayout(GM_CTX) {
    I2_FN(0x807AD810u);
    R(5) = 0;
    NV_R(31, SB_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 784;
    R(3) = R(3) + SB_LAYOUT;
    BL(0x807AD840u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 124);
        R(3) = R(30) + SB_LAYOUT;
        R(4) = R(31) + 812;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807AD86Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + SB_LAYOUT;
        R(4) = R(31) + 268;
        R(5) = 9;
        BL(0x807AD87Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + SB_LAYOUT;
        R(4) = R(31) + 400;
        R(6) = 9;
        R(5) = SB_RO_5810;
        BL(0x807AD894u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + SB_LAYOUT;
        BL(0x807AD89Cu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 524, R(3));
        R(3) = R(30) + SB_LAYOUT;
        R(4) = R(31) + 676;
        R(5) = R(30) + 528;
        R(6) = 27;
        BL(0x807AD8B4u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = 1;
    }
}

/* 0x807AD8D0: the background's picture replaced by the scene's (RetrieveFileFromArc on sequenceBGTexture, TexMap::ReplaceImage) (by use) */
static void sb_setTexture(GM_CTX) {
    I2_FN(0x807AD8D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(25, R(3));
    NV_R(30, SB_PROFILE);
    R(0) = gm_u32(R(30) + 944);
    if (CMPS(R(0), 0) != 0) {
        NV_R(29, R(30) + 1056);
        NV_R(27, R(30) + 944);
        NV_R(31, 0x80430000u);
        NV_R(26, SB_RO_5834);
        for (;;) {
            R(0) = gm_u32(R(27) + 0);
            if (CMPS(R(0), 0) == 0) break;
            GM_LOOP();
            R(3) = sp + 8;
            R(4) = 0;
            R(5) = 100;
            BL(0x807AD924u, memset_800046B4);
            R(3) = sp + 8;
            R(4) = R(30) + 1076;
            R(5) = 99;
            BL(0x807AD934u, strncat_802E1A68);
            R(4) = gm_u32(R(27) + 0);
            R(3) = sp + 8;
            R(5) = 99;
            BL(0x807AD944u, strncat_802E1A68);
            R(3) = gm_u32(R(31) - 24520);
            R(4) = R(29);
            R(5) = sp + 8;
            R(3) = R(3) + 4;
            BL(0x807AD958u, hle__Z19RetrieveFileFromArcPvPcS0_);
            R(0) = gm_u32(R(26) + 0);
            NV_R(28, R(3));
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(25) + R(0);
            R(3) = gm_u32(R(3) + 528);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 104);
            ctx->ctr = R(12);
            { ctx->lr = 0x807AD97Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            BL(0x807AD980u, fn_802B3300);
            R(4) = R(28);
            R(5) = 0;
            BL(0x807AD98Cu, hle_ReplaceImage__Q34nw4r3lyt6TexMapFP10TPLPaletteUl);
            NV_R(27, R(27) + 4);
            NV_R(26, R(26) + 4);
        }
    }
    R(11) = sp + 144;
}

/* 0x807AD9C0: dSequenceBG_c::execute (vtable 0x8094F098 + 0x20) */
static void sb_execute(GM_CTX) {
    I2_FN(0x807AD9C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 636);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 116;
        BL(0x807AD9E8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 124);
        R(3) = R(31) + SB_LAYOUT;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807AD9FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807ADA20: dSequenceBG_c::draw (vtable 0x8094F098 + 0x2C) */
static void sb_draw(GM_CTX) {
    I2_FN(0x807ADA20u);
    R(0) = gm_u8(R(3) + 636);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 116;
        BL(0x807ADA40u, hle_fn_80006EA0);
    }
    R(3) = 1;
}

/* 0x807ADA60: dSequenceBG_c::doDelete (vtable 0x8094F098 + 0x14) */
static void sb_doDelete(GM_CTX) {
    R(3) = R(3) + SB_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x807ADA70: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void sb_sinit(GM_CTX) {
    R(5) = 0x80990000u;
    R(0) = gm_u8(SB_BSS_55D4);
    R(6) = SB_RO_57D8;
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if ((!CR_BIT(ctx, 2))) return;
    R(4) = 0x80990000u;
    LFS(6, R(6) + 0);
    R(3) = R(4) + 21944;
    LFS(5, R(6) + 4);
    LFS(4, R(6) + 8);
    R(0) = 1;
    LFS(3, R(6) + 12);
    LFS(2, R(6) + 16);
    LFS(1, R(6) + 20);
    LFS(0, R(6) + 24);
    STFS(SB_BSS_55B8, 6);
    STFS(R(3) + 4, 5);
    STFS(R(3) + 8, 4);
    STFS(R(3) + 12, 3);
    STFS(R(3) + 16, 2);
    STFS(R(3) + 20, 1);
    STFS(R(3) + 24, 0);
    gm_set_u8(R(5) + 21972, (uint8_t)R(0));
}

/* 0x807ADAE0: the profile's build (STAFF_CREDIT_SCORE): new dStaffCreditScore_c */
static void sc_build(GM_CTX) {
    I2_FN(0x807ADAE0u);
    R(3) = 696;
    BL(0x807ADAF4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807ADB00u, hle_fn_2_40360);
    }
}

/* 0x807ADB10: dStaffCreditScore_c::dStaffCreditScore_c (by use: the build's constructor, the vtable 0x8094F338) */
static void sc_ctor(GM_CTX) {
    I2_FN(0x807ADB10u);
    NV_R(30, R(3));
    BL(0x807ADB2Cu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + SC_LAYOUT;
    R(4) = SC_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x807ADB40u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = SC_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = SC_STATE_FCT_VT;
    R(7) = SC_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + SC_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + SC_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = SC_SID_ONSTAGEWAIT;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x807ADB94u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 632, (uint8_t)R(31));
    R(3) = SC_VTABLE2;
    gm_set_u32(R(30) + SC_STATE, R(3));
    R(3) = R(30);
}

/* 0x807ADBC0: sFState_c<dStaffCreditScore_c>'s destructor (this, flags; vtable 0x8094F400) (by use) */
static void sc_state_dtor(GM_CTX) {
    I2_FN(0x807ADBC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807ADBE8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807ADC00: sFStateFct_c<dStaffCreditScore_c>'s destructor (this, flags; vtable 0x8094F3E8) (by use) */
static void sc_stateFct_dtor(GM_CTX) {
    I2_FN(0x807ADC00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807ADC28u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807ADC40: dStateMgr_c<dStaffCreditScore_c>'s destructor (this, flags; vtable 0x8094F3B8) (by use) */
static void sc_stateMgr_dtor(GM_CTX) {
    I2_FN(0x807ADC40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807ADC74u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807ADC84u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807ADCA0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void sc_sw_dtor(GM_CTX) {
    I2_FN(0x807ADCA0u);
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
            BL(0x807ADCD8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807ADCE8u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807ADD10: dStaffCreditScore_c::dtor (vtable 0x8094F338 + 0x48) */
static void sc_dtor(GM_CTX) {
    I2_FN(0x807ADD10u);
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
                BL(0x807ADD50u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + SC_LAYOUT;
    R(4) = -1;
    BL(0x807ADD5Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x807ADD68u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807ADD78u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807ADDA0: dStaffCreditScore_c::create (vtable 0x8094F338 + 0x8) */
static void sc_create(GM_CTX) {
    I2_FN(0x807ADDA0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x807ADDD4u, hle_fn_2_40770);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    R(4) = -1;
    R(3) = gm_u32(R(3) - 24512);
    BL(0x807ADDF4u, hle_getSaveGame__10dSaveMng_cFSc);
    NV_R(30, R(3));
    BL(0x807ADDFCu, hle_fn_800CE140);
    R(0) = R(3) & 0xFFFFu;
    gm_set_u32(R(29) + 680, R(0));
    R(3) = R(29) + 680;
    R(5) = gm_u32(R(29) + 600);
    R(4) = SC_DATA_F0F0;
    R(6) = 1;
    BL(0x807ADE1Cu, LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60);
    BL(0x807ADE20u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = 0x80930000u;
        LFS(0, F_1);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
    } else {
        R(3) = 0x80930000u;
        LFS(0, F_0_9);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
    }
    R(4) = gm_u32(R(29) + 624);
    R(0) = 1;
    LFS(1, sp + 8);
    NV_R(31, 0);
    STFS(R(4) + 68, 1);
    R(3) = R(30);
    LFS(0, sp + 12);
    STFS(R(4) + 72, 0);
    R(4) = gm_u32(R(29) + 628);
    STFS(R(4) + 68, 1);
    STFS(R(4) + 72, 0);
    gm_set_u8(R(29) + 632, (uint8_t)R(0));
    gm_set_u8(R(29) + 633, (uint8_t)R(31));
    gm_set_u8(R(29) + 638, (uint8_t)R(31));
    gm_set_u8(R(29) + 639, (uint8_t)R(31));
    gm_set_u8(R(29) + 640, (uint8_t)R(31));
    gm_set_u8(R(29) + 645, (uint8_t)R(31));
    gm_set_u8(R(29) + 646, (uint8_t)R(31));
    BL(0x807ADE9Cu, hle_fn_800CE140);
    R(3) = R(3) & 0xFFFFu;
    R(0) = 129;
    gm_set_u32(R(29) + 684, R(3));
    NV_R(30, 0);
    gm_set_u32(R(29) + 688, R(31));
    gm_set_u8(R(29) + 124, (uint8_t)R(0));
    for (;;) {
        R(3) = R(29) + SC_LAYOUT;
        R(4) = R(30) + 9;
        R(5) = 0;
        BL(0x807ADEC4u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(29) + SC_LAYOUT;
    BL(0x807ADED8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(29) + 120);
    R(3) = R(29) + SC_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x807ADEECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(29) + 580);
    R(3) = 1;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x807ADF20: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void sc_initLayout(GM_CTX) {
    I2_FN(0x807ADF20u);
    R(5) = 0;
    NV_R(31, SC_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 528;
    R(3) = R(3) + SC_LAYOUT;
    BL(0x807ADF50u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + SC_LAYOUT;
        R(4) = R(31) + 556;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807ADF7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + SC_LAYOUT;
        R(4) = R(31) + 192;
        R(5) = 5;
        BL(0x807ADF8Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + SC_LAYOUT;
        R(4) = R(31) + 256;
        R(6) = 14;
        R(5) = SC_RO_58A8;
        BL(0x807ADFA4u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + SC_LAYOUT;
        BL(0x807ADFACu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + SC_LAYOUT;
        R(4) = R(31) + 392;
        R(5) = R(30) + 584;
        R(6) = 6;
        BL(0x807ADFC4u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        BL(0x807ADFC8u, hle_getMesRes__10dMessage_cFv);
        R(4) = R(3);
        R(3) = gm_u32(R(30) + 604);
        R(5) = 305;
        R(6) = 1;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x807ADFE4u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = R(30) + SC_LAYOUT;
        R(4) = R(31) + 504;
        R(5) = R(30) + 608;
        R(6) = 6;
        BL(0x807ADFF8u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = 1;
    }
}

/* 0x807AE020: dStaffCreditScore_c::preExecute (vtable 0x8094F338 + 0x24) */
static void sc_preExecute(GM_CTX) {
    I2_FN(0x807AE020u);
    BL(0x807AE030u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x807AE044u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x807AE060: dStaffCreditScore_c::execute (vtable 0x8094F338 + 0x20) */
static void sc_execute(GM_CTX) {
    I2_FN(0x807AE060u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 645);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 25452);
            BL(0x807AE098u, hle_fn_8005CC00);
            gm_set_u8(R(31) + 646, (uint8_t)R(3));
        }
        R(12) = gm_u32(R(31) + SC_STATE);
        R(3) = R(31) + SC_STATE;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807AE0B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + SC_LAYOUT;
        BL(0x807AE0B8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 120);
        R(3) = R(31) + SC_LAYOUT;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807AE0CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807AE0F0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094F338 + 0x60) */
static void sc_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AE100: dStaffCreditScore_c::draw (vtable 0x8094F338 + 0x2C) */
static void sc_draw(GM_CTX) {
    I2_FN(0x807AE100u);
    R(0) = gm_u8(R(3) + 632);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 112;
        BL(0x807AE120u, hle_fn_80006EA0);
    }
    R(3) = 1;
}

/* 0x807AE140: dStaffCreditScore_c::doDelete (vtable 0x8094F338 + 0x14) */
static void sc_doDelete(GM_CTX) {
    R(3) = R(3) + SC_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x807AE150: (this, i): player i's count (+ 648 ..) into its text box (+ 584 ..; dGameCom::LayoutDispNumber) (by use) */
static void sc_dispCount(GM_CTX) {
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(5) = PY_PLAYER_TYPE;
    R(0) = gm_u32(R(5) + R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_5 = 0;
    int skip_6 = 0;
    int skip_7 = 0;
    int skip_8 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_5 = 1;
        }
        if (!skip_5) {
            if (CMPS(R(0), 2) == 0) {
                skip_6 = 1;
            }
            if (!skip_6) {
                if (CMPS(R(0), 3) == 0) {
                    skip_7 = 1;
                }
                if (!skip_7) {
                    skip_8 = 1;
                }
            }
        }
    }
    if (!skip_8) {
        if (!skip_7) {
            if (!skip_6) {
                if (!skip_5) {
                    R(0) = 0;
                    skip_8 = 1;
                }
                if (!skip_8) {
                    R(0) = 1;
                    skip_8 = 1;
                }
            }
            if (!skip_8) {
                R(0) = 3;
                skip_8 = 1;
            }
        }
        if (!skip_8) {
            R(0) = 2;
        }
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(6) = R(3) + R(4);
    R(3) = R(3) + R(0);
    R(5) = gm_u32(R(3) + 584);
    R(3) = R(6) + 648;
    R(4) = SC_DATA_F32C;
    R(6) = 1;
    LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60(ctx, base); return;
}

/* 0x807AE1D0: each player's shown count (+ 664 ..) brought to its count (+ 648 ..) and redrawn (sc_dispCount) when they differ (by use) */
static void sc_updateCounts(GM_CTX) {
    I2_FN(0x807AE1D0u);
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, R(29));
    for (;;) {
        R(3) = gm_u32(R(31) + 648);
        R(0) = gm_u32(R(31) + 664);
        if (CMPS(R(0), R(3)) != 0) {
            gm_set_u32(R(31) + 664, R(3));
            R(3) = R(29);
            R(4) = R(30);
            BL(0x807AE214u, hle_fn_2_409A0);
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x807AE240: dStaffCreditScore_c::initializeState_OnStageWait (its StateID's, sinit) */
static void sc_initializeState_OnStageWait(GM_CTX) {
    I2_FN(0x807AE240u);
    NV_R(30, R(3));
    R(3) = R(3) + SC_LAYOUT;
    BL(0x807AE260u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(5) = gm_u32(R(30) + 580);
    NV_R(31, 0);
    R(0) = -1;
    R(3) = R(30);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    gm_set_u32(R(30) + 648, R(31));
    gm_set_u32(R(30) + 664, R(0));
    gm_set_u32(R(30) + 652, R(31));
    gm_set_u32(R(30) + 668, R(0));
    gm_set_u32(R(30) + 656, R(31));
    gm_set_u32(R(30) + 672, R(0));
    gm_set_u32(R(30) + 660, R(31));
    gm_set_u32(R(30) + 676, R(0));
    BL(0x807AE2A0u, hle_fn_2_40A20);
    gm_set_u8(R(30) + 638, (uint8_t)R(31));
    gm_set_u8(R(30) + 639, (uint8_t)R(31));
}

/* 0x807AE2C0: dStaffCreditScore_c::executeState_OnStageWait (its StateID's, sinit) */
static void sc_executeState_OnStageWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 633);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + SC_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = SC_SID_ONSTAGEANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AE2E4: (empty; no StateID or vtable here refers to it) (by use) */
static void sc_noop_ae2e4(GM_CTX) {
    return;
}

/* 0x807AE2F0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094F338 + 0x68) */
static void sc_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AE300: dStaffCreditScore_c::finalizeState_OnStageWait (its StateID's, sinit) */
static void sc_finalizeState_OnStageWait(GM_CTX) {
    return;
}

/* 0x807AE310: dStaffCreditScore_c::initializeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void sc_initializeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807AE310u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = R(30) + R(31);
        R(0) = gm_u8(R(3) + 634);
        if (CMPS(R(0), 0) != 0) {
            R(4) = R(31);
            R(3) = R(30) + SC_LAYOUT;
            R(5) = 0;
            BL(0x807AE34Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30) + SC_LAYOUT;
    R(4) = 8;
    R(5) = 0;
    BL(0x807AE368u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(R(30) + 580);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x807AE3A0: dStaffCreditScore_c::executeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void sc_executeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807AE3A0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + SC_LAYOUT;
    BL(0x807AE3C0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + SC_STATE);
        R(3) = R(31) + SC_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = SC_SID_NOWDISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x807AE3E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807AE400: dStaffCreditScore_c::finalizeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void sc_finalizeState_OnStageAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807AE410: dStaffCreditScore_c::initializeState_NowDisp (its StateID's, sinit) */
static void sc_initializeState_NowDisp(GM_CTX) {
    I2_FN(0x807AE410u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = R(30) + R(31);
        R(0) = gm_u8(R(3) + 634);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(30) + SC_LAYOUT;
            R(4) = R(31) + 4;
            R(5) = 0;
            BL(0x807AE44Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x807AE470: dStaffCreditScore_c::executeState_NowDisp (its StateID's, sinit) */
static void sc_executeState_NowDisp(GM_CTX) {
    I2_FN(0x807AE470u);
    NV_R(31, SC_BSS_55D8);
    NV_R(30, R(3));
    BL(0x807AE494u, hle_fn_2_40A20);
    R(0) = gm_u8(R(30) + 638);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(30) + SC_STATE);
        R(3) = R(30) + SC_STATE;
        R(4) = R(31) + 208;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807AE4B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u8(R(30) + 639);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(30) + SC_STATE);
        R(3) = R(30) + SC_STATE;
        R(4) = R(31) + 272;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807AE4E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u8(R(30) + 640);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(30) + SC_STATE);
        R(3) = R(30) + SC_STATE;
        R(4) = R(31) + 336;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807AE508u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807AE520: dStaffCreditScore_c::finalizeState_NowDisp (its StateID's, sinit) */
static void sc_finalizeState_NowDisp(GM_CTX) {
    return;
}

/* 0x807AE530: dStaffCreditScore_c::initializeState_HighScoreCheck (its StateID's, sinit) */
static void sc_initializeState_HighScoreCheck(GM_CTX) {
    I2_FN(0x807AE530u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANC);
    BL(0x807AE554u, hle_fn_8005CB70);
    R(0) = 1;
    gm_set_u8(R(31) + 645, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 688);
    R(5) = -1;
    R(4) = gm_u32(R(31) + 648);
    R(0) = 0;
    if (CMPS(R(3), R(4)) <= 0) {
        gm_set_u32(R(31) + 688, R(4));
        R(5) = 0;
    }
    gm_set_u8(R(31) + 641, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 652);
    R(3) = gm_u32(R(31) + 688);
    if (CMPS(R(3), R(4)) <= 0) {
        gm_set_u32(R(31) + 688, R(4));
        R(5) = 1;
    }
    gm_set_u8(R(31) + 642, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 656);
    R(3) = gm_u32(R(31) + 688);
    if (CMPS(R(3), R(4)) <= 0) {
        gm_set_u32(R(31) + 688, R(4));
        R(5) = 2;
    }
    gm_set_u8(R(31) + 643, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 660);
    R(3) = gm_u32(R(31) + 688);
    if (CMPS(R(3), R(4)) <= 0) {
        gm_set_u32(R(31) + 688, R(4));
        R(5) = 3;
    }
    gm_set_u8(R(31) + 644, (uint8_t)R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    gm_set_u32(R(31) + 692, R(5));
    if (!CR_BIT(ctx, 0)) {
        NV_R(29, R(31));
        NV_R(28, PY_PLAYER_TYPE);
        NV_R(26, 0);
        NV_R(30, 1);
        for (;;) {
            R(3) = gm_u32(R(31) + 688);
            R(0) = gm_u32(R(29) + 648);
            if (CMPS(R(3), R(0)) == 0) {
                R(0) = gm_u32(R(28) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                int skip_9 = 0;
                int skip_10 = 0;
                int skip_11 = 0;
                int skip_12 = 0;
                if (!CR_BIT(ctx, 2)) {
                    if (CMPS(R(0), 1) == 0) {
                        skip_9 = 1;
                    }
                    if (!skip_9) {
                        if (CMPS(R(0), 2) == 0) {
                            skip_10 = 1;
                        }
                        if (!skip_10) {
                            if (CMPS(R(0), 3) == 0) {
                                skip_11 = 1;
                            }
                            if (!skip_11) {
                                skip_12 = 1;
                            }
                        }
                    }
                }
                if (!skip_12) {
                    if (!skip_11) {
                        if (!skip_10) {
                            if (!skip_9) {
                                R(3) = R(31) + R(26);
                                NV_R(27, 9);
                                gm_set_u8(R(3) + 641, (uint8_t)R(30));
                                skip_12 = 1;
                            }
                            if (!skip_12) {
                                R(3) = R(31) + R(26);
                                NV_R(27, 10);
                                gm_set_u8(R(3) + 641, (uint8_t)R(30));
                                skip_12 = 1;
                            }
                        }
                        if (!skip_12) {
                            R(3) = R(31) + R(26);
                            NV_R(27, 12);
                            gm_set_u8(R(3) + 641, (uint8_t)R(30));
                            skip_12 = 1;
                        }
                    }
                    if (!skip_12) {
                        R(3) = R(31) + R(26);
                        NV_R(27, 11);
                        gm_set_u8(R(3) + 641, (uint8_t)R(30));
                    }
                }
                R(0) = gm_u32(R(31) + 688);
                if (CMPS(R(0), 0) != 0) {
                    R(4) = R(27);
                    R(3) = R(31) + SC_LAYOUT;
                    R(5) = 0;
                    BL(0x807AE684u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
                }
            }
            NV_R(26, R(26) + 1);
            NV_R(28, R(28) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
            NV_R(29, R(29) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 23384);
        BL(0x807AE6A4u, fn_8019C4D0);
    }
    R(3) = gm_u32(R(31) + 688);
    R(0) = gm_u32(R(31) + 684);
    if (CMPS(R(3), R(0)) > 0) {
        gm_set_u32(R(31) + 684, R(3));
    }
    R(11) = sp + 32;
}

/* 0x807AE6D0: dStaffCreditScore_c::executeState_HighScoreCheck (its StateID's, sinit) */
static void sc_executeState_HighScoreCheck(GM_CTX) {
    I2_FN(0x807AE6D0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 692);
    if (CMPS(R(0), 0) < 0) {
        { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = SC_SID_NOWDISP;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807AE708u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 112;
    BL(0x807AE718u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + SC_STATE);
        R(3) = R(31) + SC_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = SC_SID_NOWDISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x807AE73Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807AE750: dStaffCreditScore_c::finalizeState_HighScoreCheck (its StateID's, sinit) */
static void sc_finalizeState_HighScoreCheck(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 638, (uint8_t)R(0));
}

/* 0x807AE760: dStaffCreditScore_c::initializeState_HighScoreAnimeEndWait (its StateID's, sinit) */
static void sc_initializeState_HighScoreAnimeEndWait(GM_CTX) {
    I2_FN(0x807AE760u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 692);
    if (CMPS(R(0), 0) >= 0) {
        R(0) = gm_u32(R(3) + 688);
        if (CMPS(R(0), 0) != 0) {
            R(5) = gm_u32(R(3) + 600);
            R(4) = SC_DATA_F330;
            R(6) = 1;
            R(3) = R(3) + 684;
            BL(0x807AE7A4u, LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60);
            R(3) = R(31) + SC_LAYOUT;
            R(4) = 13;
            R(5) = 0;
            BL(0x807AE7B4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        }
    }
}

/* 0x807AE7D0: dStaffCreditScore_c::executeState_HighScoreAnimeEndWait (its StateID's, sinit) */
static void sc_executeState_HighScoreAnimeEndWait(GM_CTX) {
    I2_FN(0x807AE7D0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 692);
    if (CMPS(R(0), 0) >= 0) {
        R(0) = gm_u32(R(3) + 688);
        if (CMPS(R(0), 0) != 0) {
            R(4) = -1;
            R(3) = R(3) + 112;
            BL(0x807AE824u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(31) + SC_STATE);
                R(3) = R(31) + SC_STATE;
                R(12) = gm_u32(R(12) + 24);
                R(4) = SC_SID_NOWDISP;
                ctx->ctr = R(12);
                { ctx->lr = 0x807AE848u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            return;
        }
    }
    { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = SC_SID_NOWDISP;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807AE814u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807AE860: dStaffCreditScore_c::finalizeState_HighScoreAnimeEndWait (its StateID's, sinit) */
static void sc_finalizeState_HighScoreAnimeEndWait(GM_CTX) {
    I2_FN(0x807AE860u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 688);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = -1;
        R(3) = gm_u32(R(3) - 24512);
        BL(0x807AE890u, hle_getSaveGame__10dSaveMng_cFSc);
        R(0) = gm_u32(R(31) + 684);
        R(4) = R(0) & 0xFFFFu;
        BL(0x807AE89Cu, hle_fn_800CE120);
    }
    R(0) = 0;
    gm_set_u8(R(31) + 639, (uint8_t)R(0));
}

/* 0x807AE8C0: dStaffCreditScore_c::initializeState_No1PlayerKiMeStartWait (its StateID's, sinit) */
static void sc_initializeState_No1PlayerKiMeStartWait(GM_CTX) {
    return;
}

/* 0x807AE8D0: dStaffCreditScore_c::executeState_No1PlayerKiMeStartWait (its StateID's, sinit) */
static void sc_executeState_No1PlayerKiMeStartWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 646);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0;
    gm_set_u8(R(3) + 645, (uint8_t)R(0));
    R(4) = 0x80990000u;
    { uint32_t ea_ = R(3) + SC_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 22376;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AE8FC: (empty; no StateID or vtable here refers to it) (by use) */
static void sc_noop_ae8fc(GM_CTX) {
    return;
}

/* 0x807AE900: dStaffCreditScore_c::finalizeState_No1PlayerKiMeStartWait (its StateID's, sinit) */
static void sc_finalizeState_No1PlayerKiMeStartWait(GM_CTX) {
    return;
}

/* 0x807AE910: dStaffCreditScore_c::initializeState_No1PlayerKiMe (its StateID's, sinit) */
static void sc_initializeState_No1PlayerKiMe(GM_CTX) {
    I2_FN(0x807AE910u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 692);
    if (CMPS(R(0), 0) >= 0) {
        NV_R(31, 0);
        for (;;) {
            R(3) = R(30) + R(31);
            R(0) = gm_u8(R(3) + 641);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(31);
                BL(0x807AE950u, hle_getPlayer__9daPyMng_cFi);
                if (CMPS(R(3), 0) != 0) {
                    R(4) = 2;
                    BL(0x807AE960u, setAnimePlayStandardType__10daPlBase_cFi_80052290);
                }
            }
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 4) >= 0) break;
            GM_LOOP();
        }
    }
}

/* 0x807AE990: dStaffCreditScore_c::executeState_No1PlayerKiMe (its StateID's, sinit) */
static void sc_executeState_No1PlayerKiMe(GM_CTX) {
    I2_FN(0x807AE990u);
    NV_R(31, 0);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 692);
    if (CMPS(R(0), 0) >= 0) {
        NV_R(30, 0);
        for (;;) {
            R(3) = R(29) + R(30);
            R(0) = gm_u8(R(3) + 641);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(30);
                BL(0x807AE9D8u, hle_getPlayer__9daPyMng_cFi);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = gm_u32(R(3) + 3560);
                    R(3) = gm_u32(R(3) + 4);
                    R(0) = gm_u32(R(3) + 340);
                    if (CMPS(R(0), 0) != 0) {
                        NV_R(31, 1);
                    }
                }
            }
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
    }
    if (CMPS(R(31), 0) == 0) {
        R(12) = gm_u32(R(29) + SC_STATE);
        R(3) = R(29) + SC_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = SC_SID_ENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807AEA28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807AEA50: dStaffCreditScore_c::finalizeState_No1PlayerKiMe (its StateID's, sinit) */
static void sc_finalizeState_No1PlayerKiMe(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 640, (uint8_t)R(0));
}

/* 0x807AEA60: dStaffCreditScore_c::initializeState_EndWait (its StateID's, sinit) */
static void sc_initializeState_EndWait(GM_CTX) {
    return;
}

/* 0x807AEA70: dStaffCreditScore_c::executeState_EndWait (its StateID's, sinit) */
static void sc_executeState_EndWait(GM_CTX) {
    return;
}

/* 0x807AEA80: dStaffCreditScore_c::finalizeState_EndWait (its StateID's, sinit) */
static void sc_finalizeState_EndWait(GM_CTX) {
    return;
}

/* 0x807AEA90: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void sc_stateFct_build(GM_CTX) {
    I2_FN(0x807AEA90u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807AEAC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807AEAF0: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void sc_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807AEB00: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void sc_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AEB20: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void sc_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AEB40: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void sc_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AEB60: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094F338 + 0x5C) */
static void sc_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AEB70: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094F338 + 0x64) */
static void sc_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AEB80: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094F338 + 0x6C) */
static void sc_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AEB90: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094F338 + 0x70) */
static void sc_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AEBA0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094F338 + 0x74) */
static void sc_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AEBB0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094F338 + 0x78) */
static void sc_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AEBC0: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094F338 + 0x7C) */
static void sc_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AEC60: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void sc_sinit(GM_CTX) {
    I2_FN(0x807AEC60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 320;
    NV_R(29, SC_PROFILE);
    R(3) = R(29) + 944;
    NV_R(27, gm_u32(R(29) + 944));
    R(6) = R(29) + 956;
    R(5) = R(29) + 968;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, SC_BSS_55D8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1232;
    R(10) = gm_u32(R(29) + 956);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 968);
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
    BL(0x807AECE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, SC_DATA_F728);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x807B0000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(31) - 3440;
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
    BL(0x807AED4Cu, __register_global_object_8076D820);
    R(3) = R(29) + 980;
    R(6) = R(29) + 992;
    R(5) = R(29) + 1004;
    NV_R(27, gm_u32(R(29) + 980));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1276;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 992);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1004);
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
    BL(0x807AEDACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 3440;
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
    BL(0x807AEE08u, __register_global_object_8076D820);
    R(3) = R(29) + 1016;
    R(6) = R(29) + 1028;
    R(5) = R(29) + 1040;
    NV_R(27, gm_u32(R(29) + 1016));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1328;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1028);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1040);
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
    BL(0x807AEE68u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 3440;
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
    BL(0x807AEEC4u, __register_global_object_8076D820);
    R(3) = R(29) + 1052;
    R(6) = R(29) + 1064;
    R(5) = R(29) + 1076;
    NV_R(27, gm_u32(R(29) + 1052));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1368;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1064);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1076);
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
    BL(0x807AEF24u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 3440;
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
    BL(0x807AEF80u, __register_global_object_8076D820);
    R(3) = R(29) + 1088;
    R(6) = R(29) + 1100;
    R(5) = R(29) + 1112;
    NV_R(27, gm_u32(R(29) + 1088));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1412;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1100);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1112);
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
    BL(0x807AEFE0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 3440;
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
    BL(0x807AF03Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1124;
    R(6) = R(29) + 1136;
    R(5) = R(29) + 1148;
    NV_R(27, gm_u32(R(29) + 1124));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1464;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1136);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1148);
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
    BL(0x807AF09Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 3440;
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
    BL(0x807AF0F8u, __register_global_object_8076D820);
    R(3) = R(29) + 1160;
    R(6) = R(29) + 1172;
    R(5) = R(29) + 1184;
    NV_R(27, gm_u32(R(29) + 1160));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1516;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1172);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1184);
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
    BL(0x807AF158u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 3440;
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
    BL(0x807AF1B4u, __register_global_object_8076D820);
    R(3) = R(29) + 1196;
    R(6) = R(29) + 1208;
    R(5) = R(29) + 1220;
    NV_R(27, gm_u32(R(29) + 1196));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1560;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 1208);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1220);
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
    BL(0x807AF214u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 3440;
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
    BL(0x807AF270u, __register_global_object_8076D820);
    R(11) = sp + 320;
}

/* 0x807AF380: the profile's build (STOCK_ITEM): new dStockItem_c */
static void si_build(GM_CTX) {
    I2_FN(0x807AF380u);
    R(3) = 2272;
    BL(0x807AF394u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807AF3A0u, hle_fn_2_41C00);
    }
}

/* 0x807AF3B0: dStockItem_c::dStockItem_c (by use: the build's constructor, the vtable 0x8094FCF0) */
static void si_ctor(GM_CTX) {
    I2_FN(0x807AF3B0u);
    NV_R(29, R(3));
    BL(0x807AF3D0u, __ct__7dBase_cFv_8006C420);
    R(3) = R(29) + SI_LAYOUT;
    R(4) = SI_VTABLE;
    gm_set_u32(R(29) + FB_VTABLE, R(4));
    BL(0x807AF3E4u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = SI_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = SI_STATE_FCT_VT;
    R(7) = SI_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(29) + SI_STATE, R(3));
    R(5) = R(29) + 532;
    R(4) = R(29) + 528;
    R(3) = R(29) + SI_STATE_MGR;
    gm_set_u32(R(29) + 528, R(9));
    R(6) = SI_SID_WINDOWOPENINIT;
    gm_set_u32(R(29) + 532, R(8));
    gm_set_u32(R(29) + 536, R(7));
    gm_set_u32(R(29) + 540, R(29));
    gm_set_u32(R(29) + 544, R(31));
    BL(0x807AF438u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = SI_VTABLE2;
    gm_set_u32(R(29) + SI_STATE, R(3));
    R(3) = R(29) + 812;
    R(4) = FN_SI_EFFECTCTOR;
    R(5) = FN_SI_STATEIFFDD0_DTOR;
    R(6) = 276;
    R(7) = 4;
    BL(0x807AF464u, __construct_array_802DC9A0);
    NV_R(30, R(29) + 1916);
    R(3) = R(30);
    BL(0x807AF470u, hle___ct__Q23EGG6EffectFv);
    gm_set_u8(R(29) + 2268, (uint8_t)R(31));
    R(3) = SI_DATA_FDD0;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(29);
}

/* 0x807AF4A0: a member effect's constructor (EGG::Effect, then the class's effect vtable 0x8094FDD0) (by use) */
static void si_effectCtor(GM_CTX) {
    I2_FN(0x807AF4A0u);
    NV_R(31, R(3));
    BL(0x807AF4B8u, hle___ct__Q23EGG6EffectFv);
    R(3) = R(31);
    R(4) = SI_DATA_FDD0;
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x807AF4E0: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8094FDD0) (by use) */
static void si_stateIfFDD0_dtor(GM_CTX) {
    I2_FN(0x807AF4E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807AF510u, hle___dt__Q23EGG6EffectFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807AF520u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807AF540: sFState_c<dStockItem_c>'s destructor (this, flags; vtable 0x8094FDB8) (by use) */
static void si_state_dtor(GM_CTX) {
    I2_FN(0x807AF540u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807AF568u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807AF580: sFStateFct_c<dStockItem_c>'s destructor (this, flags; vtable 0x8094FDA0) (by use) */
static void si_stateFct_dtor(GM_CTX) {
    I2_FN(0x807AF580u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807AF5A8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807AF5C0: dStateMgr_c<dStockItem_c>'s destructor (this, flags; vtable 0x8094FD70) (by use) */
static void si_stateMgr_dtor(GM_CTX) {
    I2_FN(0x807AF5C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807AF5F4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807AF604u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807AF620: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void si_sw_dtor(GM_CTX) {
    I2_FN(0x807AF620u);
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
            BL(0x807AF658u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807AF668u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807AF690: dStockItem_c::dtor (vtable 0x8094FCF0 + 0x48) */
static void si_dtor(GM_CTX) {
    I2_FN(0x807AF690u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x77Cu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807AF6C8u, hle___dt__Q23EGG6EffectFv);
        }
    }
    R(3) = R(30) + 812;
    R(4) = FN_SI_STATEIFFDD0_DTOR;
    R(5) = 276;
    R(6) = 4;
    BL(0x807AF6E0u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(30); R(0) = a_ + 0x20Cu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x807AF6FCu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + SI_LAYOUT;
    R(4) = -1;
    BL(0x807AF708u, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x807AF714u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807AF724u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807AF740: dStockItem_c::create (vtable 0x8094FCF0 + 0x8) */
static void si_create(GM_CTX) {
    I2_FN(0x807AF740u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2268);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x807AF778u, hle_fn_2_42130);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80430000u;
    NV_R(30, R(31));
    NV_R(29, gm_u32(INFO_P));
    NV_R(28, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(28);
        BL(0x807AF7A4u, hle_fn_2_42110);
        R(4) = R(3);
        R(3) = R(29);
        BL(0x807AF7B0u, hle_fn_800BB380);
        NV_R(28, R(28) + 1);
        R(0) = (int8_t)R(3);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 7);
        gm_set_u32(R(30) + 2228, R(0));
        NV_R(30, R(30) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(9) = gm_u32(R(31) + 644);
    R(8) = 0;
    R(7) = 1;
    R(6) = 4;
    R(4) = gm_u8(R(9) + 187);
    R(5) = 14;
    R(0) = 15;
    R(3) = 1;
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(9) + 187, (uint8_t)R(4));
    R(9) = gm_u32(R(31) + 648);
    R(4) = gm_u8(R(9) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(9) + 187, (uint8_t)R(4));
    R(9) = gm_u32(R(31) + 652);
    R(4) = gm_u8(R(9) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(9) + 187, (uint8_t)R(4));
    R(9) = gm_u32(R(31) + 656);
    R(4) = gm_u8(R(9) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(9) + 187, (uint8_t)R(4));
    R(9) = gm_u32(R(31) + 660);
    R(4) = gm_u8(R(9) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(9) + 187, (uint8_t)R(4));
    R(9) = gm_u32(R(31) + 664);
    R(4) = gm_u8(R(9) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(9) + 187, (uint8_t)R(4));
    R(9) = gm_u32(R(31) + 668);
    R(4) = gm_u8(R(9) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(9) + 187, (uint8_t)R(4));
    R(9) = gm_u32(R(31) + 640);
    R(4) = gm_u8(R(9) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(9) + 187, (uint8_t)R(4));
    gm_set_u32(R(31) + 2216, R(8));
    R(4) = gm_u32(R(31) + 584);
    gm_set_u8(R(31) + 2268, (uint8_t)R(7));
    gm_set_u8(R(31) + 2269, (uint8_t)R(8));
    gm_set_u32(R(31) + 2192, R(6));
    gm_set_u32(R(31) + 2196, R(6));
    gm_set_u32(R(31) + 2200, R(6));
    gm_set_u32(R(31) + 2204, R(6));
    gm_set_u32(R(31) + 2256, R(5));
    gm_set_u8(R(31) + 128, (uint8_t)R(0));
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x807AF8C0: (this, i): word i of the rodata table 0x809358F4 (by use) */
static void si_tableAt(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = SI_RO_58F4;
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x807AF8E0: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void si_initLayout(GM_CTX) {
    I2_FN(0x807AF8E0u);
    R(5) = 0;
    NV_R(31, SI_DATA_F760);
    NV_R(30, R(3));
    R(4) = R(31) + 1344;
    R(3) = R(3) + SI_LAYOUT;
    BL(0x807AF910u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 124);
        R(3) = R(30) + SI_LAYOUT;
        R(4) = R(31) + 1368;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807AF93Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + SI_LAYOUT;
        R(4) = R(31) + 272;
        R(5) = 6;
        BL(0x807AF94Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + SI_LAYOUT;
        R(4) = R(31) + 424;
        R(6) = 30;
        R(5) = SI_RO_5910;
        BL(0x807AF964u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + SI_LAYOUT;
        BL(0x807AF96Cu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 584, R(3));
        R(3) = R(30) + SI_LAYOUT;
        R(4) = R(31) + 768;
        R(5) = R(30) + 588;
        R(6) = 14;
        BL(0x807AF984u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(30) + SI_LAYOUT;
        R(4) = R(31) + 856;
        R(6) = 2;
        R(5) = SI_RO_5988;
        R(7) = 2;
        BL(0x807AF9A0u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(30) + SI_LAYOUT;
        R(4) = R(31) + 1248;
        R(5) = R(30) + 644;
        R(6) = 24;
        BL(0x807AF9B4u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = 1;
    }
}

/* 0x807AF9D0: dStockItem_c::preExecute (vtable 0x8094FCF0 + 0x24) */
static void si_preExecute(GM_CTX) {
    I2_FN(0x807AF9D0u);
    BL(0x807AF9E0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = -1;
        BL(0x807AF9F8u, isGameStop__8dGameComFUl_800B3B50);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x807AFA10: dStockItem_c::execute (vtable 0x8094FCF0 + 0x20) */
static void si_execute(GM_CTX) {
    I2_FN(0x807AFA10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2268);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 2269);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807AFA4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + SI_LAYOUT;
            BL(0x807AFA54u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(3) = R(31);
            BL(0x807AFA5Cu, hle_fn_2_42350);
            R(12) = gm_u32(R(31) + 124);
            R(3) = R(31) + SI_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807AFA70u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x807AFA78u, hle_fn_2_42420);
            R(3) = R(31);
            BL(0x807AFA80u, hle_fn_2_42C00);
            R(3) = R(31);
            BL(0x807AFA88u, hle_fn_2_42E10);
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807AFAA0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094FCF0 + 0x60) */
static void si_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807AFAB0: dStockItem_c::draw (vtable 0x8094FCF0 + 0x2C) */
static void si_draw(GM_CTX) {
    I2_FN(0x807AFAB0u);
    R(0) = gm_u8(R(3) + 2268);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 2269);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 116;
            BL(0x807AFADCu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x807AFAF0: dStockItem_c::doDelete (vtable 0x8094FCF0 + 0x14) */
static void si_doDelete(GM_CTX) {
    R(3) = R(3) + SI_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x807AFB00: probably the frame of the stock's animation (isAnimOn; + 672's animators) or the rodata default (by use) */
static void si_animFrame(GM_CTX) {
    I2_FN(0x807AFB00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2260);
    if (CMPS(R(4), 30) != 0) {
        R(3) = R(3) + 116;
        BL(0x807AFB28u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 30;
            gm_set_u32(R(31) + 2260, R(0));
            R(4) = gm_u32(R(31) + 672);
            R(3) = 0x80930000u;
            LFS(1, F_1_5990);
            R(0) = gm_u32(R(4) + 68);
            gm_set_u32(sp + 8, R(0));
            R(0) = gm_u32(R(4) + 72);
            LFS(0, sp + 8);
            gm_set_u32(sp + 12, R(0));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                LFS(0, sp + 12);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 2)) {
                    return;
                }
            }
            R(3) = 0x80930000u;
            LFS(0, F_1_5990);
            STFS(R(4) + 68, 0);
            STFS(sp + 8, 0);
            STFS(sp + 12, 0);
            STFS(R(4) + 72, 0);
        }
    }
}

/* 0x807AFBA0: dStockItem_c::getIconPictureIDforPlayer(int) (the symbol's name): (this, i): word i of the row for + 2224 (16 bytes a row) of the rodata table 0x80935998 */
static void si_getIconPictureID(GM_CTX) {
    R(6) = gm_u32(R(3) + 2224);
    R(5) = SI_RO_5998;
    R(3) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = R(6) - 1;
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(0) = R(5) + R(0);
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x807AFBD0: probably the items' and the players' icons placed (dStockItem's getIconPictureIDforPlayer, CrapUpPositions) (by use) */
static void si_placeItems(GM_CTX) {
    I2_FN(0x807AFBD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 432;
    R(4) = gm_u32(R(3) + 2224);
    NV_R(31, SI_RO_58E0);
    R(0) = R(4) - 1;
    LFS(0, R(31) + 248);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(31) + 176);
    R(4) = R(3) + R(0);
    NV_R(30, R(3));
    R(4) = gm_u32(R(4) + 588);
    NV_R(20, PY_PLAYER_TYPE);
    STFS(sp + 44, 1);
    NV_R(21, 0);
    R(3) = gm_u32(R(4) + 68);
    NV_R(22, 0);
    R(0) = gm_u32(R(4) + 72);
    gm_set_u32(sp + 16, R(3));
    LFS(31, R(31) + 252);
    gm_set_u32(sp + 20, R(0));
    LFS(1, sp + 16);
    LFS(2, sp + 20);
    STFS(sp + 144, 0);
    LFS(30, R(31) + 256);
    STFS(sp + 156, 1);
    STFS(sp + 28, 2);
    STFS(sp + 148, 0);
    STFS(sp + 152, 0);
    for (;;) {
        R(3) = R(30) + R(22);
        R(0) = gm_u8(R(3) + 2264);
        if (CMPS(R(0), 0) != 0) {
            NV_R(23, gm_u32(R(20) + 0));
            R(3) = R(30);
            R(4) = R(21);
            BL(0x807AFC84u, hle_getIconPictureIDforPlayer__12dStockItem_cFi);
            if (CMPS(R(3), 24) != 0) {
                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(3) = sp + 84;
                R(5) = R(30) + R(0);
                R(4) = sp + 132;
                NV_R(17, gm_u32(R(5) + 644));
                R(5) = gm_u32(R(17) + 144);
                gm_set_u32(sp + 324, R(5));
                R(0) = gm_u32(R(17) + 160);
                gm_set_u32(sp + 340, R(0));
                NV_R(16, gm_u32(R(17) + 132));
                R(12) = gm_u32(R(17) + 136);
                R(11) = gm_u32(R(17) + 140);
                R(10) = gm_u32(R(17) + 148);
                R(9) = gm_u32(R(17) + 152);
                R(8) = gm_u32(R(17) + 156);
                R(7) = gm_u32(R(17) + 164);
                R(6) = gm_u32(R(17) + 168);
                R(5) = gm_u32(R(17) + 172);
                R(0) = gm_u32(R(17) + 176);
                LFS(1, sp + 324);
                LFS(0, sp + 340);
                gm_set_u32(sp + 312, R(16));
                gm_set_u32(sp + 316, R(12));
                gm_set_u32(sp + 320, R(11));
                gm_set_u32(sp + 328, R(10));
                gm_set_u32(sp + 332, R(9));
                gm_set_u32(sp + 336, R(8));
                gm_set_u32(sp + 344, R(7));
                gm_set_u32(sp + 348, R(6));
                gm_set_u32(sp + 352, R(5));
                gm_set_u32(sp + 356, R(0));
                STFS(sp + 132, 1);
                STFS(sp + 136, 0);
                STFS(sp + 140, 31);
                BL(0x807AFD18u, CrapUpPositions__FP7Point3dPC7Point3d_800B32E0);
                LFS(3, sp + 84);
                R(0) = rotl32(R(23), 2) & 0xFFFFFFFCu;
                LFS(1, sp + 88);
                R(4) = R(30) + R(0);
                LFS(0, sp + 92);
                STFS(sp + 136, 1);
                LFS(2, sp + 144);
                STFS(sp + 140, 0);
                LFS(1, sp + 148);
                STFS(sp + 132, 3);
                LFS(0, sp + 152);
                R(3) = gm_u32(R(4) + 740);
                STFS(R(3) + 172, 3);
                LFS(3, sp + 136);
                STFS(R(3) + 176, 3);
                LFS(3, sp + 140);
                STFS(R(3) + 180, 3);
                R(3) = gm_u32(R(4) + 740);
                STFS(R(3) + 544, 2);
                STFS(R(3) + 548, 1);
                STFS(R(3) + 552, 0);
                R(3) = gm_u32(R(4) + 740);
                STFS(R(3) + 604, 30);
            }
            NV_R(21, R(21) + 1);
        }
        NV_R(22, R(22) + 1);
        NV_R(20, R(20) + 4);
        if (CMPS(R(22), 4) >= 0) break;
        GM_LOOP();
    }
    LFS(30, R(31) + 176);
    NV_R(20, R(30));
    LFS(31, R(31) + 252);
    NV_R(21, 0);
    for (;;) {
        NV_R(17, gm_u32(R(20) + 604));
        R(3) = sp + 60;
        R(6) = gm_u32(R(20) + 672);
        R(4) = sp + 72;
        R(8) = gm_u32(R(17) + 144);
        gm_set_u32(sp + 276, R(8));
        R(7) = gm_u32(R(17) + 160);
        gm_set_u32(sp + 292, R(7));
        R(5) = gm_u32(R(6) + 68);
        R(0) = gm_u32(R(6) + 72);
        gm_set_u32(sp + 8, R(5));
        NV_R(16, gm_u32(R(17) + 132));
        gm_set_u32(sp + 12, R(0));
        R(12) = gm_u32(R(17) + 136);
        R(11) = gm_u32(R(17) + 140);
        R(10) = gm_u32(R(17) + 148);
        R(9) = gm_u32(R(17) + 152);
        R(8) = gm_u32(R(17) + 156);
        R(7) = gm_u32(R(17) + 164);
        R(6) = gm_u32(R(17) + 168);
        R(5) = gm_u32(R(17) + 172);
        R(0) = gm_u32(R(17) + 176);
        LFS(1, sp + 276);
        LFS(0, sp + 292);
        LFS(3, sp + 12);
        LFS(2, sp + 8);
        gm_set_u32(sp + 264, R(16));
        gm_set_u32(sp + 268, R(12));
        gm_set_u32(sp + 272, R(11));
        gm_set_u32(sp + 280, R(10));
        gm_set_u32(sp + 284, R(9));
        gm_set_u32(sp + 288, R(8));
        gm_set_u32(sp + 296, R(7));
        gm_set_u32(sp + 300, R(6));
        gm_set_u32(sp + 304, R(5));
        gm_set_u32(sp + 308, R(0));
        STFS(sp + 120, 2);
        STFS(sp + 124, 3);
        STFS(sp + 128, 30);
        STFS(sp + 108, 1);
        STFS(sp + 112, 0);
        STFS(sp + 72, 1);
        STFS(sp + 76, 0);
        STFS(sp + 80, 31);
        BL(0x807AFE4Cu, CrapUpPositions__FP7Point3dPC7Point3d_800B32E0);
        LFS(4, sp + 64);
        NV_R(21, R(21) + 1);
        LFS(3, sp + 68);
        F(0) = frsp(F(30));
        LFS(5, sp + 60);
        cr_cmp_s(ctx, 0, (int32_t)R(21), 7);
        R(3) = gm_u32(R(20) + 756);
        LFS(2, sp + 120);
        STFS(R(3) + 172, 5);
        LFS(1, sp + 124);
        STFS(R(3) + 176, 4);
        STFS(R(3) + 180, 3);
        R(3) = gm_u32(R(20) + 756);
        NV_R(20, R(20) + 4);
        STFS(sp + 108, 5);
        STFS(R(3) + 500, 2);
        STFS(R(3) + 504, 1);
        STFS(sp + 112, 4);
        STFS(sp + 116, 3);
        STFS(sp + 48, 5);
        STFS(sp + 52, 4);
        STFS(sp + 56, 3);
        STFS(R(3) + 508, 0);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(30) + 632);
    NV_R(17, gm_u32(R(30) + 636));
    R(0) = gm_u32(R(3) + 144);
    gm_set_u32(sp + 228, R(0));
    NV_R(16, gm_u32(R(3) + 160));
    NV_R(21, gm_u32(R(3) + 132));
    NV_R(22, gm_u32(R(3) + 136));
    NV_R(23, gm_u32(R(3) + 140));
    NV_R(24, gm_u32(R(3) + 148));
    NV_R(25, gm_u32(R(3) + 152));
    NV_R(26, gm_u32(R(3) + 156));
    NV_R(27, gm_u32(R(3) + 164));
    NV_R(28, gm_u32(R(3) + 168));
    NV_R(29, gm_u32(R(3) + 172));
    R(12) = gm_u32(R(3) + 176);
    NV_R(18, gm_u32(R(17) + 132));
    R(11) = gm_u32(R(17) + 136);
    R(10) = gm_u32(R(17) + 140);
    R(9) = gm_u32(R(17) + 144);
    R(8) = gm_u32(R(17) + 148);
    NV_R(19, gm_u32(R(17) + 152));
    R(7) = gm_u32(R(17) + 156);
    R(6) = gm_u32(R(17) + 160);
    R(5) = gm_u32(R(17) + 164);
    R(4) = gm_u32(R(17) + 168);
    R(3) = gm_u32(R(17) + 172);
    R(0) = gm_u32(R(17) + 176);
    gm_set_u32(sp + 244, R(16));
    NV_R(20, gm_u32(R(30) + 784));
    LFS(5, sp + 228);
    NV_R(16, gm_u32(R(20) + 520));
    LFS(4, sp + 244);
    STFS(R(16) + 44, 5);
    LFS(3, R(31) + 252);
    STFS(R(16) + 48, 4);
    gm_set_u32(sp + 168, R(18));
    gm_set_u32(sp + 188, R(19));
    LFS(2, sp + 168);
    STFS(R(16) + 52, 3);
    LFS(1, sp + 188);
    STFS(R(16) + 68, 2);
    STFS(R(16) + 72, 1);
    NV_R(20, gm_u32(R(30) + 784));
    NV_R(31, gm_u32(R(30) + 672));
    NV_R(16, gm_u32(R(20) + 580));
    LFS(0, R(31) + 68);
    STFS(R(16) + 68, 0);
    LFS(0, R(31) + 72);
    STFS(R(16) + 72, 0);
    NV_R(20, gm_u32(R(30) + 784));
    NV_R(31, gm_u32(R(30) + 676));
    NV_R(16, gm_u32(R(20) + 584));
    LFS(0, R(31) + 68);
    STFS(R(16) + 68, 0);
    LFS(0, R(31) + 72);
    STFS(R(16) + 72, 0);
    NV_R(20, gm_u32(R(30) + 784));
    NV_R(31, gm_u32(R(30) + 680));
    NV_R(16, gm_u32(R(20) + 588));
    LFS(0, R(31) + 68);
    STFS(R(16) + 68, 0);
    LFS(0, R(31) + 72);
    STFS(R(16) + 72, 0);
    NV_R(20, gm_u32(R(30) + 784));
    NV_R(31, gm_u32(R(30) + 684));
    NV_R(16, gm_u32(R(20) + 592));
    LFS(0, R(31) + 68);
    gm_set_u32(sp + 216, R(21));
    gm_set_u32(sp + 220, R(22));
    gm_set_u32(sp + 224, R(23));
    gm_set_u32(sp + 232, R(24));
    gm_set_u32(sp + 236, R(25));
    gm_set_u32(sp + 240, R(26));
    gm_set_u32(sp + 248, R(27));
    gm_set_u32(sp + 252, R(28));
    gm_set_u32(sp + 256, R(29));
    gm_set_u32(sp + 260, R(12));
    gm_set_u32(sp + 172, R(11));
    gm_set_u32(sp + 176, R(10));
    gm_set_u32(sp + 180, R(9));
    gm_set_u32(sp + 184, R(8));
    gm_set_u32(sp + 192, R(7));
    gm_set_u32(sp + 196, R(6));
    gm_set_u32(sp + 200, R(5));
    gm_set_u32(sp + 204, R(4));
    gm_set_u32(sp + 208, R(3));
    gm_set_u32(sp + 212, R(0));
    STFS(sp + 96, 5);
    STFS(sp + 100, 4);
    STFS(sp + 104, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(R(16) + 68, 0);
    LFS(0, R(31) + 72);
    STFS(R(16) + 72, 0);
    R(3) = gm_u32(R(30) + 784);
    R(4) = gm_u32(R(30) + 688);
    R(3) = gm_u32(R(3) + 596);
    LFS(0, R(4) + 68);
    STFS(R(3) + 68, 0);
    LFS(0, R(4) + 72);
    STFS(R(3) + 72, 0);
    R(3) = gm_u32(R(30) + 784);
    R(4) = gm_u32(R(30) + 692);
    R(3) = gm_u32(R(3) + 600);
    LFS(0, R(4) + 68);
    STFS(R(3) + 68, 0);
    LFS(0, R(4) + 72);
    STFS(R(3) + 72, 0);
    R(3) = gm_u32(R(30) + 784);
    R(4) = gm_u32(R(30) + 696);
    R(3) = gm_u32(R(3) + 604);
    LFS(0, R(4) + 68);
    STFS(R(3) + 68, 0);
    LFS(0, R(4) + 72);
    STFS(R(3) + 72, 0);
    { uint32_t ea_ = (uint32_t)sp + 456; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 448; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 440; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 432; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 432;
}

/* 0x807B00B0: probably the chosen item used: the save's stock (+ 2208 / + 2228 ..) counted down, the players' effects, the item given (by use) */
static void si_useItem(GM_CTX) {
    I2_FN(0x807B00B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(0) = gm_u32(R(3) + 2208);
    NV_R(23, R(3));
    NV_R(26, 0);
    if (CMPS(R(0), 6) == 0) {
        NV_R(28, R(23));
        NV_R(29, 0);
        NV_R(27, PY_PLAYER_TYPE);
        NV_R(22, PY_CREATE_ITEM);
        NV_R(24, 1);
        for (;;) {
            R(0) = gm_u32(R(27) + 0);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(0) = gm_u32(R(22) + R(0));
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(23) + R(29);
                R(0) = gm_u8(R(3) + 2264);
                if (CMPS(R(0), 0) != 0) {
                    if (CMPS(R(26), 0) == 0) {
                        BL(0x807B0124u, hle_fn_80101110);
                    }
                    NV_R(25, gm_u32(R(27) + 0));
                    R(0) = rotl32(R(25), 2) & 0xFFFFFFFCu;
                    gm_set_u32(R(22) + R(0), R(24));
                    NV_R(30, R(23) + R(0));
                    R(4) = gm_u32(R(30) + 740);
                    R(3) = gm_u32(R(4) + 296);
                    LFS(0, R(4) + 180);
                    R(3) = gm_u32(R(3) + 4);
                    LFS(1, R(4) + 176);
                    R(12) = gm_u32(R(3) + 0);
                    LFS(2, R(4) + 172);
                    R(12) = gm_u32(R(12) + 64);
                    STFS(sp + 48, 2);
                    STFS(sp + 52, 1);
                    STFS(sp + 56, 0);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807B0168u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = gm_u32(R(30) + 740);
                    R(3) = gm_u32(R(3) + 296);
                    R(3) = gm_u32(R(3) + 4);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 72);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x807B0184u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    gm_set_u32(R(28) + 2192, R(25));
                    R(3) = R(23);
                    LFS(0, sp + 56);
                    R(6) = R(29);
                    LFS(1, sp + 52);
                    R(5) = sp + 24;
                    LFS(2, sp + 48);
                    NV_R(26, 1);
                    STFS(sp + 24, 2);
                    STFS(sp + 28, 1);
                    STFS(sp + 32, 0);
                    R(4) = gm_u32(R(30) + 740);
                    R(0) = gm_u32(R(4) + 4);
                    R(4) = R(0) & 0xFu;
                    BL(0x807B01C0u, hle_fn_2_42BC0);
                }
            }
            NV_R(29, R(29) + 1);
            NV_R(28, R(28) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
            NV_R(27, R(27) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    } else {
        NV_R(25, gm_u32(R(3) + 808));
        NV_R(27, R(23));
        NV_R(28, PY_PLAYER_TYPE);
        NV_R(30, PY_CREATE_ITEM);
        NV_R(31, PY_PLAYER_MODE);
        NV_R(22, SI_RO_59E8);
        NV_R(24, 0);
        for (;;) {
            NV_R(29, gm_u32(R(28) + 0));
            R(3) = R(25);
            R(5) = sp + 8;
            NV_R(21, rotl32(R(29), 2) & 0xFFFFFFFCu);
            R(0) = gm_u32(R(30) + R(21));
            R(4) = gm_u32(R(31) + R(21));
            R(0) = R(0) & 0x1u;
            gm_set_u8(sp + 8, (uint8_t)R(0));
            BL(0x807B0228u, hle_fn_800FC850);
            R(0) = gm_u32(R(31) + R(21));
            if (CMPS(R(3), R(0)) != 0) {
                R(4) = R(23) + R(24);
                R(0) = gm_u8(R(4) + 2264);
                if (CMPS(R(0), 0) != 0) {
                    gm_set_u32(R(31) + R(21), R(3));
                    NV_R(21, R(23) + R(21));
                    R(0) = gm_u32(R(23) + 2208);
                    R(3) = gm_u32(R(21) + 740);
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(4) = gm_u32(R(22) + R(0));
                    BL(0x807B0260u, fn_2_159650_808C6E00);
                    R(4) = gm_u32(R(21) + 740);
                    R(3) = R(23);
                    R(6) = R(24);
                    R(5) = sp + 12;
                    LFS(0, R(4) + 180);
                    NV_R(26, 1);
                    LFS(1, R(4) + 176);
                    LFS(2, R(4) + 172);
                    STFS(sp + 36, 2);
                    gm_set_u32(R(27) + 2192, R(29));
                    STFS(sp + 12, 2);
                    STFS(sp + 16, 1);
                    STFS(sp + 20, 0);
                    R(4) = gm_u32(R(21) + 740);
                    STFS(sp + 40, 1);
                    R(0) = gm_u32(R(4) + 4);
                    STFS(sp + 44, 0);
                    R(4) = R(0) & 0xFu;
                    BL(0x807B02ACu, hle_fn_2_42BC0);
                }
            }
            NV_R(24, R(24) + 1);
            NV_R(27, R(27) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(24), 4);
            NV_R(28, R(28) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    if (CMPS(R(26), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = gm_u32(R(23) + 2208);
        R(3) = gm_u32(R(3) - 24708);
        BL(0x807B02D8u, hle_fn_800BB330);
        R(0) = gm_u32(R(23) + 2208);
        R(3) = R(23);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = R(23) + R(0);
        R(4) = gm_u32(R(5) + 2228);
        R(0) = R(4) - 1;
        gm_set_u32(R(5) + 2228, R(0));
        R(5) = gm_u32(R(23) + 2208);
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(4) = R(23) + R(0);
        R(4) = gm_u32(R(4) + 2228);
        BL(0x807B0308u, hle_fn_2_42BA0);
        R(0) = gm_u32(R(23) + 2208);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(23) + R(0);
        R(0) = gm_u32(R(3) + 2228);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(3) + 756);
            R(0) = 1;
            gm_set_u32(R(3) + 516, R(0));
        }
    }
    R(11) = sp + 112;
}

/* 0x807B0350: (this, n, i): the shadow (+ 784) told to show count n in slot i (its + 610 / + 612 ..) (by use) */
static void si_setShadowCount(GM_CTX) {
    R(6) = gm_u32(R(3) + 784);
    R(3) = 1;
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    gm_set_u8(R(6) + 610, (uint8_t)R(3));
    R(3) = R(6) + R(0);
    gm_set_u32(R(3) + 612, R(4));
}

/* 0x807B0370: (this, id, pos, i): a player effect for player i (+ 812 + 276 x i; dEf::createPlayerEffect, Wm_mr_stockitemuse), pos raised first (by use) */
static void si_playerEffect(GM_CTX) {
    R(7) = 0x80930000u;
    LFS(1, R(5) + 4);
    LFS(0, F_26);
    R(0) = ((int32_t)R(6) * 276);
    R(6) = 0x80950000u;
    FS(0, F(1) + F(0));
    R(7) = R(5);
    R(8) = R(3) + R(0);
    R(3) = R(4);
    STFS(R(5) + 4, 0);
    R(4) = R(8) + 812;
    R(5) = R(6) - 820;
    R(6) = 0;
    R(8) = 0;
    R(9) = 0;
    hle_createPlayerEffect__3dEfFiPQ23dEf14followEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c(ctx, base); return;
}

/* 0x807B03B0: probably each joined player's effect (+ 2192 .., + 740 ..; si_playerEffect) (by use) */
static void si_playerEffects(GM_CTX) {
    I2_FN(0x807B03B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(31, F_26);
    NV_R(30, R(3) + 812);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, R(28));
    for (;;) {
        R(0) = gm_u32(R(31) + 2192);
        if (CMPS(R(0), 4) != 0) {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(30);
            R(5) = R(28) + R(0);
            R(4) = sp + 8;
            R(7) = gm_u32(R(5) + 740);
            R(5) = 0;
            R(6) = 0;
            LFS(0, R(7) + 176);
            LFS(1, R(7) + 180);
            LFS(2, R(7) + 172);
            FS(0, F(0) + F(31));
            STFS(sp + 8, 2);
            STFS(sp + 16, 1);
            STFS(sp + 12, 0);
            R(12) = gm_u32(R(30) + 0);
            R(12) = gm_u32(R(12) + 176);
            ctx->ctr = R(12);
            { ctx->lr = 0x807B0440u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 276);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x807B0480: probably the chosen item's effect at its pane (CrapUpPositions, dEf::createPlayerEffect) (by use) */
static void si_itemEffect(GM_CTX) {
    I2_FN(0x807B0480u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80930000u;
    R(4) = sp + 20;
    LFS(0, F_0);
    NV_R(31, SI_RO_5A00);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2208);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(31) + R(0));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = R(3) + R(0);
    R(3) = sp + 8;
    NV_R(28, gm_u32(R(5) + 588));
    R(5) = gm_u32(R(28) + 144);
    gm_set_u32(sp + 44, R(5));
    R(0) = gm_u32(R(28) + 160);
    gm_set_u32(sp + 60, R(0));
    NV_R(29, gm_u32(R(28) + 132));
    R(12) = gm_u32(R(28) + 136);
    R(11) = gm_u32(R(28) + 140);
    R(10) = gm_u32(R(28) + 148);
    R(9) = gm_u32(R(28) + 152);
    R(8) = gm_u32(R(28) + 156);
    R(7) = gm_u32(R(28) + 164);
    R(6) = gm_u32(R(28) + 168);
    R(5) = gm_u32(R(28) + 172);
    R(0) = gm_u32(R(28) + 176);
    LFS(2, sp + 44);
    LFS(1, sp + 60);
    gm_set_u32(sp + 32, R(29));
    gm_set_u32(sp + 36, R(12));
    gm_set_u32(sp + 40, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 64, R(7));
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(5));
    gm_set_u32(sp + 76, R(0));
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    BL(0x807B0548u, CrapUpPositions__FP7Point3dPC7Point3d_800B32E0);
    LFS(2, sp + 8);
    LFS(1, sp + 12);
    R(4) = R(30) + 1916;
    LFS(0, sp + 16);
    R(5) = SI_DATA_FCE0;
    STFS(sp + 20, 2);
    R(7) = sp + 20;
    R(3) = 0;
    R(6) = 0;
    STFS(sp + 24, 1);
    R(8) = 0;
    R(9) = 0;
    STFS(sp + 28, 0);
    BL(0x807B0584u, hle_createPlayerEffect__3dEfFiPQ23dEf14followEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(0) = gm_u32(R(30) + 2208);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(31) + R(0));
    gm_set_u32(R(30) + 2256, R(0));
}

/* 0x807B05C0: a pane's position in the world (its matrix + 132 .. + 176, CrapUpPositions) (by use) */
static void si_panePos(GM_CTX) {
    I2_FN(0x807B05C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2256);
    if (CMPS(R(0), 14) != 0) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = 0x80930000u;
        R(3) = R(3) + R(0);
        LFS(0, F_0);
        NV_R(29, gm_u32(R(3) + 588));
        R(3) = sp + 8;
        R(4) = sp + 20;
        R(5) = gm_u32(R(29) + 144);
        gm_set_u32(sp + 44, R(5));
        R(0) = gm_u32(R(29) + 160);
        gm_set_u32(sp + 60, R(0));
        NV_R(30, gm_u32(R(29) + 132));
        R(12) = gm_u32(R(29) + 136);
        R(11) = gm_u32(R(29) + 140);
        R(10) = gm_u32(R(29) + 148);
        R(9) = gm_u32(R(29) + 152);
        R(8) = gm_u32(R(29) + 156);
        R(7) = gm_u32(R(29) + 164);
        R(6) = gm_u32(R(29) + 168);
        R(5) = gm_u32(R(29) + 172);
        R(0) = gm_u32(R(29) + 176);
        LFS(2, sp + 44);
        LFS(1, sp + 60);
        gm_set_u32(sp + 32, R(30));
        gm_set_u32(sp + 36, R(12));
        gm_set_u32(sp + 40, R(11));
        gm_set_u32(sp + 48, R(10));
        gm_set_u32(sp + 52, R(9));
        gm_set_u32(sp + 56, R(8));
        gm_set_u32(sp + 64, R(7));
        gm_set_u32(sp + 68, R(6));
        gm_set_u32(sp + 72, R(5));
        gm_set_u32(sp + 76, R(0));
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        BL(0x807B067Cu, CrapUpPositions__FP7Point3dPC7Point3d_800B32E0);
        LFS(2, sp + 8);
        R(3) = R(31) + 1916;
        LFS(1, sp + 12);
        R(4) = sp + 20;
        LFS(0, sp + 16);
        R(5) = 0;
        STFS(sp + 20, 2);
        R(6) = 0;
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        R(12) = gm_u32(R(31) + 1916);
        R(12) = gm_u32(R(12) + 176);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B06B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B06D0: probably the choice (+ 2208) moved by the pad to the next item in stock (+ 2228 ..), with its sound (by use) */
static void si_moveChoice(GM_CTX) {
    I2_FN(0x807B06D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(5) = gm_u32(R(3) + 2208);
    R(4) = SI_RO_5A1C;
    NV_R(25, R(3));
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 6);
    NV_R(27, gm_u32(R(4) + R(0)));
    gm_set_u32(R(3) + 808, R(27));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 2264);
        R(7) = 0;
        if (CMPS(R(0), 0) != 0) {
            R(5) = 0x80350000u;
            R(0) = gm_u32(PY_PLAYER_TYPE);
            R(4) = PY_PLAYER_MODE;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(0) = gm_u32(R(4) + R(0));
            if (CMPS(R(0), 3) == 0) {
                R(7) = 1;
            }
        }
        R(0) = 4;
        R(8) = 0;
        R(6) = PY_PLAYER_TYPE;
        R(5) = PY_CREATE_ITEM;
        ctx->ctr = R(0);
        for (;;) {
            R(0) = gm_u32(R(6) + 0);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(0) = gm_u32(R(5) + R(0));
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(4) = R(3) + R(8);
                R(0) = gm_u8(R(4) + 2264);
                if (CMPS(R(0), 0) != 0) {
                    if (CMPS(R(7), 0) != 0) {
                        R(3) = 0x80430000u;
                        R(4) = 1646;
                        R(3) = gm_u32(R(3) - 23416);
                        R(5) = 1;
                        BL(0x807B0798u, hle_startSystemSe__11SndAudioMgrFUiUl);
                    } else {
                        R(3) = 0x80430000u;
                        R(4) = 1645;
                        R(3) = gm_u32(R(3) - 23416);
                        R(5) = 1;
                        BL(0x807B07B0u, hle_startSystemSe__11SndAudioMgrFUiUl);
                    }
                    R(3) = 1;
                    R(11) = sp + 48;
                    return;
                }
            }
            R(6) = R(6) + 4;
            R(8) = R(8) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    } else {
        NV_R(26, 0);
        NV_R(29, PY_PLAYER_TYPE);
        NV_R(30, PY_CREATE_ITEM);
        NV_R(31, PY_PLAYER_MODE);
        for (;;) {
            R(0) = gm_u32(R(29) + 0);
            R(3) = R(27);
            R(5) = sp + 8;
            NV_R(28, rotl32(R(0), 2) & 0xFFFFFFFCu);
            R(0) = gm_u32(R(30) + R(28));
            R(4) = gm_u32(R(31) + R(28));
            R(0) = R(0) & 0x1u;
            gm_set_u8(sp + 8, (uint8_t)R(0));
            BL(0x807B0808u, hle_fn_800FC850);
            R(0) = gm_u32(R(31) + R(28));
            if (CMPS(R(3), R(0)) != 0) {
                R(3) = R(25) + R(26);
                R(0) = gm_u8(R(3) + 2264);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = gm_u32(R(25) + 808);
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    int skip_13 = 0;
                    int skip_14 = 0;
                    int skip_15 = 0;
                    int skip_16 = 0;
                    if (CR_BIT(ctx, 1)) {
                        if (CMPS(R(0), 3) != 0) {
                            if (CMPS(R(0), 2) == 0) {
                                skip_13 = 1;
                            }
                            if (!skip_13) {
                                if (CMPS(R(0), 4) == 0) {
                                    skip_14 = 1;
                                }
                                if (!skip_14) {
                                    if (CMPS(R(0), 5) == 0) {
                                        skip_15 = 1;
                                    }
                                    if (!skip_15) {
                                        skip_16 = 1;
                                    }
                                }
                            }
                        }
                    }
                    if (!skip_16) {
                        if (!skip_15) {
                            if (!skip_14) {
                                if (!skip_13) {
                                    R(3) = 0x80430000u;
                                    R(4) = 1641;
                                    R(3) = gm_u32(R(3) - 23416);
                                    R(5) = 1;
                                    BL(0x807B0868u, hle_startSystemSe__11SndAudioMgrFUiUl);
                                    skip_16 = 1;
                                }
                                if (!skip_16) {
                                    R(3) = 0x80430000u;
                                    R(4) = 1642;
                                    R(3) = gm_u32(R(3) - 23416);
                                    R(5) = 1;
                                    BL(0x807B0880u, hle_startSystemSe__11SndAudioMgrFUiUl);
                                    skip_16 = 1;
                                }
                            }
                            if (!skip_16) {
                                R(3) = 0x80430000u;
                                R(4) = 1643;
                                R(3) = gm_u32(R(3) - 23416);
                                R(5) = 1;
                                BL(0x807B0898u, hle_startSystemSe__11SndAudioMgrFUiUl);
                                skip_16 = 1;
                            }
                        }
                        if (!skip_16) {
                            R(3) = 0x80430000u;
                            R(4) = 1644;
                            R(3) = gm_u32(R(3) - 23416);
                            R(5) = 1;
                            BL(0x807B08B0u, hle_startSystemSe__11SndAudioMgrFUiUl);
                        }
                    }
                    R(3) = 1;
                    R(11) = sp + 48;
                    return;
                }
            }
            NV_R(26, R(26) + 1);
            NV_R(29, R(29) + 4);
            if (CMPS(R(26), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = 0;
    R(11) = sp + 48;
}

/* 0x807B08F0: (this, &i): the choice i moved back (+ 788 = 1) or on to the next item in stock (+ 2228 ..), else back to + 2208; the move sound (by use) */
static void si_stepChoice(GM_CTX) {
    R(0) = gm_u32(R(3) + 788);
    if (CMPS(R(0), 1) == 0) {
        for (;;) {
            R(0) = gm_u32(R(4) + 0);
            if (CMPS(R(0), 0) < 0) break;
            GM_LOOP();
            R(5) = gm_u32(R(4) + 0);
            { uint32_t a_ = R(5); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(4) + 0, R(0));
            if (!CR_BIT(ctx, 0)) {
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(5) = R(3) + R(0);
                R(0) = gm_u32(R(5) + 2228);
                if (CMPS(R(0), 0) != 0) return;
            }
        }
    } else {
        for (;;) {
            R(0) = gm_u32(R(4) + 0);
            if (CMPS(R(0), 7) >= 0) break;
            GM_LOOP();
            R(5) = gm_u32(R(4) + 0);
            R(0) = R(5) + 1;
            gm_set_u32(R(4) + 0, R(0));
            if (CMPS(R(0), 7) >= 0) continue;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(5) = R(3) + R(0);
            R(0) = gm_u32(R(5) + 2228);
            if (CMPS(R(0), 0) != 0) return;
        }
    }
    R(0) = gm_u32(R(3) + 2208);
    R(3) = 0x80430000u;
    gm_set_u32(R(4) + 0, R(0));
    R(4) = 123;
    R(5) = 1;
    R(3) = gm_u32(R(3) - 23416);
    hle_startSystemSe__11SndAudioMgrFUiUl(ctx, base); return;
}

/* 0x807B0988: (empty; no StateID or vtable here refers to it) (by use) */
static void si_noop_b0988(GM_CTX) {
    return;
}

/* 0x807B0990: dStockItem_c::initializeState_WindowOpenInit (its StateID's, sinit) */
static void si_initializeState_WindowOpenInit(GM_CTX) {
    I2_FN(0x807B0990u);
    R(4) = 0;
    R(5) = 0;
    R(0) = 30;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 2260, R(0));
    R(3) = R(3) + SI_LAYOUT;
    BL(0x807B09BCu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(R(31) + 784);
    R(0) = 1;
    gm_set_u8(R(3) + 609, (uint8_t)R(0));
}

/* 0x807B09E0: dStockItem_c::executeState_WindowOpenInit (its StateID's, sinit) */
static void si_executeState_WindowOpenInit(GM_CTX) {
    I2_FN(0x807B09E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, R(3));
    BL(0x807B09FCu, hle_getMesRes__10dMessage_cFv);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24708);
    NV_R(29, 1);
    NV_R(30, 0);
    NV_R(28, PY_PLAYER_TYPE);
    gm_set_u8(R(3) + 2812, (uint8_t)R(29));
    NV_R(27, 0);
    gm_set_u32(R(31) + 2224, R(30));
    for (;;) {
        R(3) = R(27);
        BL(0x807B0A28u, PlayerEnterCheck__8dGameComFi_800B4710);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31) + R(27);
            gm_set_u8(R(3) + 2264, (uint8_t)R(29));
            R(0) = gm_u32(R(28) + 0);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(31) + R(0);
            R(3) = gm_u32(R(4) + 740);
            gm_set_u8(R(3) + 609, (uint8_t)R(29));
            R(3) = gm_u32(R(4) + 740);
            gm_set_u8(R(3) + 615, (uint8_t)R(29));
            R(3) = gm_u32(R(31) + 2224);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + 2224, R(0));
        } else {
            R(3) = R(31) + R(27);
            gm_set_u8(R(3) + 2264, (uint8_t)R(30));
        }
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 4);
        if (CMPS(R(27), 4) >= 0) break;
        GM_LOOP();
    }
    NV_R(29, R(31));
    NV_R(27, 0);
    for (;;) {
        R(4) = gm_u32(R(29) + 2228);
        R(3) = R(31);
        R(5) = R(27);
        BL(0x807B0A94u, hle_fn_2_42BA0);
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 4);
        if (CMPS(R(27), 7) >= 0) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(31) + SI_STATE);
    R(3) = R(31) + SI_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = SI_SID_WINDOWOPENANIMEENDWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x807B0AC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 32;
}

/* 0x807B0AE0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094FCF0 + 0x68) */
static void si_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B0AF0: dStockItem_c::finalizeState_WindowOpenInit (its StateID's, sinit) */
static void si_finalizeState_WindowOpenInit(GM_CTX) {
    return;
}

/* 0x807B0B00: dStockItem_c::initializeState_WindowOpenAnimeEndWait (its StateID's, sinit) */
static void si_initializeState_WindowOpenAnimeEndWait(GM_CTX) {
    I2_FN(0x807B0B00u);
    NV_R(28, R(3));
    R(3) = R(3) + SI_LAYOUT;
    BL(0x807B0B28u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    NV_R(30, 1);
    for (;;) {
        R(4) = R(30);
        R(3) = R(28) + 116;
        R(5) = 0;
        BL(0x807B0B3Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 7) > 0) break;
        GM_LOOP();
    }
    R(3) = R(28) + 116;
    R(4) = 0;
    R(5) = 0;
    BL(0x807B0B58u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(R(28) + 584);
    NV_R(29, 0);
    NV_R(30, 1);
    NV_R(31, 0);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    for (;;) {
        R(3) = gm_u32(R(28) + 756);
        gm_set_u8(R(3) + 521, (uint8_t)R(30));
        BL(0x807B0B84u, fn_2_1677A0_808D4F50);
        R(0) = gm_u32(R(28) + 2228);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(28) + 756);
            gm_set_u32(R(3) + 516, R(31));
        } else {
            R(3) = gm_u32(R(28) + 756);
            gm_set_u32(R(3) + 516, R(30));
        }
        NV_R(29, R(29) + 1);
        NV_R(28, R(28) + 4);
        if (CMPS(R(29), 7) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0x80430000u;
    R(4) = 4;
    R(3) = gm_u32(R(3) - 23384);
    BL(0x807B0BC4u, fn_8019CA00);
}

/* 0x807B0BF0: dStockItem_c::executeState_WindowOpenAnimeEndWait (its StateID's, sinit) */
static void si_executeState_WindowOpenAnimeEndWait(GM_CTX) {
    I2_FN(0x807B0BF0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(3) = R(3) + SI_LAYOUT;
    NV_R(31, gm_u32(INFO_P));
    R(4) = -1;
    BL(0x807B0C1Cu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        return;
    }
    R(4) = gm_u32(R(31) + 2808);
    if (CMPS(R(4), 0) >= 0) {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(3) = R(30) + R(0);
        R(0) = gm_u32(R(3) + 2228);
        if (CMPS(R(0), 0) != 0) {
            gm_set_u32(R(30) + 2208, R(4));
            R(3) = R(30) + SI_STATE;
            R(12) = gm_u32(R(30) + SI_STATE);
            R(4) = SI_SID_BUTTONCHANGEANIMEENDWAIT;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807B0C64u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(0) = -1;
    gm_set_u32(R(30) + 2208, R(0));
    R(3) = 0;
    R(0) = gm_u32(R(30) + 2228);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_17 = 0;
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(30) + 2208, R(3));
        skip_17 = 1;
    }
    if (!skip_17) {
        R(0) = gm_u32(R(30) + 2232);
        R(3) = 1;
        if (CMPS(R(0), 0) != 0) {
            gm_set_u32(R(30) + 2208, R(3));
            skip_17 = 1;
        }
        if (!skip_17) {
            R(0) = gm_u32(R(30) + 2236);
            R(3) = 2;
            if (CMPS(R(0), 0) != 0) {
                gm_set_u32(R(30) + 2208, R(3));
                skip_17 = 1;
            }
            if (!skip_17) {
                R(0) = gm_u32(R(30) + 2240);
                R(3) = 3;
                if (CMPS(R(0), 0) != 0) {
                    gm_set_u32(R(30) + 2208, R(3));
                    skip_17 = 1;
                }
                if (!skip_17) {
                    R(0) = gm_u32(R(30) + 2244);
                    R(3) = 4;
                    if (CMPS(R(0), 0) != 0) {
                        gm_set_u32(R(30) + 2208, R(3));
                        skip_17 = 1;
                    }
                    if (!skip_17) {
                        R(0) = gm_u32(R(30) + 2248);
                        R(3) = 5;
                        if (CMPS(R(0), 0) != 0) {
                            gm_set_u32(R(30) + 2208, R(3));
                            skip_17 = 1;
                        }
                        if (!skip_17) {
                            R(0) = gm_u32(R(30) + 2252);
                            R(3) = 6;
                            if (CMPS(R(0), 0) != 0) {
                                gm_set_u32(R(30) + 2208, R(3));
                            }
                        }
                    }
                }
            }
        }
    }
    R(0) = gm_u32(R(30) + 2208);
    if (CMPS(R(0), 0) < 0) {
        R(12) = gm_u32(R(30) + SI_STATE);
        R(3) = R(30) + SI_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = SI_SID_ITEMSELECTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807B0D3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(30) + SI_STATE);
    R(3) = R(30) + SI_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = SI_SID_BUTTONCHANGEANIMEENDWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x807B0D5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807B0D80: dStockItem_c::finalizeState_WindowOpenAnimeEndWait (its StateID's, sinit) */
static void si_finalizeState_WindowOpenAnimeEndWait(GM_CTX) {
    R(4) = -1;
    R(0) = 0;
    gm_set_u32(R(3) + 2212, R(4));
    gm_set_u8(R(3) + 2270, (uint8_t)R(0));
}

/* 0x807B0DA0: dStockItem_c::initializeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void si_initializeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x807B0DA0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2212);
    if (CMPS(R(4), 0) >= 0) {
        R(4) = R(4) + 22;
        R(5) = 0;
        R(3) = R(3) + 116;
        BL(0x807B0DD0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = 0x80430000u;
        R(4) = 120;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x807B0DE4u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(3) = 0x80430000u;
        R(4) = 0;
        R(3) = gm_u32(R(3) - 23864);
        BL(0x807B0DF4u, hle_HideSelectCursor);
        R(3) = gm_u32(R(31) + 2212);
        if (CMPS(R(3), 0) == 0) {
            R(0) = R(3) + 22;
            gm_set_u32(R(31) + 2260, R(0));
        }
    }
    R(4) = gm_u32(R(31) + 2208);
    R(3) = R(31) + SI_LAYOUT;
    R(4) = R(4) + 22;
    BL(0x807B0E18u, hle_fn_800C9490);
    R(4) = gm_u32(R(31) + 2208);
    R(3) = R(31) + SI_LAYOUT;
    R(5) = 0;
    R(4) = R(4) + 1;
    BL(0x807B0E2Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x807B0E40: dStockItem_c::executeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void si_executeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x807B0E40u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + SI_LAYOUT;
    BL(0x807B0E60u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(31) + 2270);
        R(3) = gm_u32(R(31) + 2208);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        gm_set_u32(R(31) + 2212, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + SI_STATE);
            R(3) = R(31) + SI_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = SI_SID_SUCCESSIONITEMSELECTWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807B0E98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + SI_STATE);
            R(3) = R(31) + SI_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = SI_SID_ITEMSELECTWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807B0EB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807B0ED0: dStockItem_c::finalizeState_ButtonChangeAnimeEndWait (its StateID's, sinit) */
static void si_finalizeState_ButtonChangeAnimeEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 2208);
    R(6) = SI_RO_5A38;
    R(4) = 0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = 0;
    R(0) = gm_u32(R(6) + R(0));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 644);
    SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib_800B44D0(ctx, base); return;
}

/* 0x807B0F00: dStockItem_c::initializeState_ItemSelectWait (its StateID's, sinit) */
static void si_initializeState_ItemSelectWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 2270, (uint8_t)R(0));
    gm_set_u32(R(3) + 788, R(0));
}

/* 0x807B0F10: dStockItem_c::executeState_ItemSelectWait (its StateID's, sinit) */
static void si_executeState_ItemSelectWait(GM_CTX) {
    I2_FN(0x807B0F10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, SI_BSS_57D8);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2208);
    R(3) = 0;
    gm_set_u32(sp + 8, R(0));
    NV_R(29, gm_u32(GAMEKEY_P));
    BL(0x807B0F4Cu, _Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei_800B53A0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 0;
        R(3) = gm_u32(R(3) - 23864);
        BL(0x807B0F64u, hle_HideSelectCursor);
        R(3) = 0x80430000u;
        R(4) = 122;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x807B0F78u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(12) = gm_u32(R(30) + SI_STATE);
        R(3) = R(30) + SI_STATE;
        R(4) = R(31) + 376;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B0F90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u32(sp + 8);
    if (CMPS(R(0), 0) < 0) {
        R(3) = 0x80430000u;
        R(4) = 2304;
        R(3) = gm_u32(R(3) - 23448);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B0FBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = 0x80430000u;
        R(4) = 123;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x807B0FD8u, hle_startSystemSe__11SndAudioMgrFUiUl);
        return;
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(29) + R(0);
    R(3) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 28);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(30) + 788, R(0));
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x807B1010u, hle_fn_2_43140);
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
        R(0) = 2;
        gm_set_u32(R(30) + 788, R(0));
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x807B1044u, hle_fn_2_43140);
    }
    R(3) = gm_u32(sp + 8);
    R(0) = gm_u32(R(30) + 2208);
    if (CMPS(R(3), R(0)) != 0) {
        gm_set_u32(R(30) + 2208, R(3));
        R(3) = R(30) + SI_STATE;
        R(4) = R(31) + 184;
        R(12) = gm_u32(R(30) + SI_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B1070u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 2304;
    R(3) = gm_u32(R(3) - 23448);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B1090u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x807B10A0u, hle_fn_2_42F20);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0x80430000u;
            R(4) = 0;
            R(3) = gm_u32(R(3) - 23864);
            BL(0x807B10B8u, hle_HideSelectCursor);
            R(3) = 0x80430000u;
            R(4) = 121;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x807B10CCu, hle_startSystemSe__11SndAudioMgrFUiUl);
            R(12) = gm_u32(R(30) + SI_STATE);
            R(3) = R(30) + SI_STATE;
            R(4) = R(31) + 440;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807B10E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(3) = 0x80430000u;
            R(4) = 123;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x807B10FCu, hle_startSystemSe__11SndAudioMgrFUiUl);
        }
    }
}

/* 0x807B1120: dStockItem_c::finalizeState_ItemSelectWait (its StateID's, sinit) */
static void si_finalizeState_ItemSelectWait(GM_CTX) {
    R(4) = 40;
    R(0) = 1;
    gm_set_u32(R(3) + 2220, R(4));
    gm_set_u8(R(3) + 2270, (uint8_t)R(0));
}

/* 0x807B1140: dStockItem_c::initializeState_SuccessionItemSelectWait (its StateID's, sinit) */
static void si_initializeState_SuccessionItemSelectWait(GM_CTX) {
    return;
}

/* 0x807B1150: dStockItem_c::executeState_SuccessionItemSelectWait (its StateID's, sinit) */
static void si_executeState_SuccessionItemSelectWait(GM_CTX) {
    I2_FN(0x807B1150u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 788);
    NV_R(31, gm_u32(GAMEKEY_P));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_18 = 0;
    int skip_19 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_18 = 1;
        }
        if (!skip_18) {
            skip_19 = 1;
        }
    }
    if (!skip_19) {
        if (!skip_18) {
            R(4) = 0x80430000u;
            R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(31) + R(0);
            R(4) = gm_u32(R(4) + 4);
            R(0) = gm_u32(R(4) + 20);
            R(0) = R(0) & 0x8u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                skip_19 = 1;
            }
            if (!skip_19) {
                { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(4) = SI_SID_ITEMSELECTWAIT;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807B11C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 0;
                gm_set_u8(R(30) + 2270, (uint8_t)R(0));
                return;
            }
        }
        if (!skip_19) {
            R(4) = 0x80430000u;
            R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(31) + R(0);
            R(4) = gm_u32(R(4) + 4);
            R(0) = gm_u32(R(4) + 20);
            R(0) = R(0) & 0x4u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(4) = SI_SID_ITEMSELECTWAIT;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807B1204u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 0;
                gm_set_u8(R(30) + 2270, (uint8_t)R(0));
                return;
            }
        }
    }
    R(4) = gm_u32(R(3) + 2220);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2220, R(0));
        return;
    }
    R(4) = 0x80430000u;
    R(0) = gm_u32(R(3) + 2208);
    R(4) = gm_u32(R(4) - 23452);
    gm_set_u32(sp + 8, R(0));
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(31) + R(0);
    R(4) = gm_u32(R(4) + 4);
    R(0) = gm_u32(R(4) + 20);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 788, R(0));
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x807B1264u, hle_fn_2_43140);
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(ACTIVE_WIIMOTE_ID);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    R(3) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 20);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 2;
        gm_set_u32(R(30) + 788, R(0));
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x807B1298u, hle_fn_2_43140);
    }
    R(3) = gm_u32(sp + 8);
    R(0) = gm_u32(R(30) + 2208);
    if (CMPS(R(3), R(0)) != 0) {
        gm_set_u32(R(30) + 2208, R(3));
        R(3) = R(30) + SI_STATE;
        R(12) = gm_u32(R(30) + SI_STATE);
        R(4) = SI_SID_BUTTONCHANGEANIMEENDWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B12C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(30) + SI_STATE);
    R(3) = R(30) + SI_STATE;
    R(12) = gm_u32(R(12) + 24);
    R(4) = SI_SID_ITEMSELECTWAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x807B12E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x807B1300: dStockItem_c::finalizeState_SuccessionItemSelectWait (its StateID's, sinit) */
static void si_finalizeState_SuccessionItemSelectWait(GM_CTX) {
    R(4) = 5;
    R(0) = 1;
    gm_set_u32(R(3) + 2220, R(4));
    gm_set_u8(R(3) + 2270, (uint8_t)R(0));
}

/* 0x807B1320: dStockItem_c::initializeState_WindowCloseAnimeEndWait (its StateID's, sinit) */
static void si_initializeState_WindowCloseAnimeEndWait(GM_CTX) {
    I2_FN(0x807B1320u);
    NV_R(31, R(3));
    R(3) = R(3) + SI_LAYOUT;
    BL(0x807B133Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + SI_LAYOUT;
    R(4) = 29;
    R(5) = 0;
    BL(0x807B134Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x807B1360: dStockItem_c::executeState_WindowCloseAnimeEndWait (its StateID's, sinit) */
static void si_executeState_WindowCloseAnimeEndWait(GM_CTX) {
    I2_FN(0x807B1360u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + SI_LAYOUT;
    BL(0x807B1380u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0x80430000u;
        R(5) = gm_u32(INFO_P);
        R(0) = 0;
        R(3) = R(31) + SI_STATE;
        R(4) = SI_SID_WINDOWOPENINIT;
        gm_set_u8(R(5) + 2812, (uint8_t)R(0));
        gm_set_u8(R(31) + 2269, (uint8_t)R(0));
        R(12) = gm_u32(R(31) + SI_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B13B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B13D0: dStockItem_c::finalizeState_WindowCloseAnimeEndWait (its StateID's, sinit) */
static void si_finalizeState_WindowCloseAnimeEndWait(GM_CTX) {
    I2_FN(0x807B13D0u);
    R(5) = 1;
    R(6) = PY_PLAYER_TYPE;
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 2264);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(6) + 0);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(3) + R(0);
        R(4) = gm_u32(R(4) + 740);
        gm_set_u8(R(4) + 617, (uint8_t)R(5));
    }
    R(0) = gm_u8(R(3) + 2265);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(6) + 4);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(3) + R(0);
        R(4) = gm_u32(R(4) + 740);
        gm_set_u8(R(4) + 617, (uint8_t)R(5));
    }
    R(0) = gm_u8(R(3) + 2266);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(6) + 8);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(3) + R(0);
        R(4) = gm_u32(R(4) + 740);
        gm_set_u8(R(4) + 617, (uint8_t)R(5));
    }
    R(0) = gm_u8(R(3) + 2267);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(6) + 12);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(3) + R(0);
        R(4) = gm_u32(R(4) + 740);
        gm_set_u8(R(4) + 617, (uint8_t)R(5));
    }
    NV_R(30, R(28));
    NV_R(29, 0);
    NV_R(31, 0);
    for (;;) {
        R(3) = gm_u32(R(30) + 756);
        gm_set_u8(R(3) + 521, (uint8_t)R(31));
        BL(0x807B1494u, fn_2_1677A0_808D4F50);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 7) >= 0) break;
        GM_LOOP();
    }
    R(4) = gm_u32(R(28) + 784);
    R(0) = 0;
    R(3) = 0x80430000u;
    gm_set_u8(R(4) + 609, (uint8_t)R(0));
    R(3) = gm_u32(R(3) - 23384);
    BL(0x807B14BCu, hle_fn_8019CC70);
}

/* 0x807B14E0: dStockItem_c::initializeState_HitAnimeEndWait (its StateID's, sinit) */
static void si_initializeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x807B14E0u);
    NV_R(31, R(3));
    BL(0x807B14F8u, hle_fn_2_42900);
    R(3) = R(31);
    BL(0x807B1500u, hle_fn_2_42CD0);
    R(4) = gm_u32(R(31) + 2208);
    R(3) = R(31) + SI_LAYOUT;
    R(5) = 0;
    R(4) = R(4) + 15;
    BL(0x807B1514u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x807B1530: dStockItem_c::executeState_HitAnimeEndWait (its StateID's, sinit) */
static void si_executeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x807B1530u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + SI_LAYOUT;
    BL(0x807B1550u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + SI_STATE);
        R(3) = R(31) + SI_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = SI_SID_WINDOWCLOSEWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807B1574u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B1590: dStockItem_c::finalizeState_HitAnimeEndWait (its StateID's, sinit) */
static void si_finalizeState_HitAnimeEndWait(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u32(R(3) + 2208);
    R(3) = gm_u32(INFO_P);
    gm_set_u32(R(3) + 2808, R(0));
}

/* 0x807B15B0: dStockItem_c::initializeState_WindowCloseWait (its StateID's, sinit) */
static void si_initializeState_WindowCloseWait(GM_CTX) {
    R(0) = 120;
    gm_set_u32(R(3) + 2216, R(0));
}

/* 0x807B15C0: dStockItem_c::executeState_WindowCloseWait (its StateID's, sinit) */
static void si_executeState_WindowCloseWait(GM_CTX) {
    I2_FN(0x807B15C0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(REMOCON_MNG_P);
    R(3) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_20 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = 256;
        R(3) = gm_u32(R(3) - 23448);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B1608u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            skip_20 = 1;
        }
        if (!skip_20) {
            R(0) = 0;
            gm_set_u32(R(31) + 2216, R(0));
            skip_20 = 1;
        }
    }
    if (!skip_20) {
        R(3) = 0x80430000u;
        R(4) = 2048;
        R(3) = gm_u32(R(3) - 23448);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B1638u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 2216, R(0));
        }
    }
    R(3) = gm_u32(R(31) + 2216);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 2216, R(0));
    } else {
        R(12) = gm_u32(R(31) + SI_STATE);
        R(3) = R(31) + SI_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = SI_SID_WINDOWCLOSEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807B167Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B1690: dStockItem_c::finalizeState_WindowCloseWait (its StateID's, sinit) */
static void si_finalizeState_WindowCloseWait(GM_CTX) {
    return;
}

/* 0x807B16A0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094FCF0 + 0x5C) */
static void si_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B16B0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094FCF0 + 0x64) */
static void si_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B16C0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void si_stateFct_build(GM_CTX) {
    I2_FN(0x807B16C0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B16F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807B1720: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void si_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807B1730: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void si_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B1750: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void si_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B1770: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void si_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B1790: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094FCF0 + 0x6C) */
static void si_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B17A0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094FCF0 + 0x70) */
static void si_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B17B0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094FCF0 + 0x74) */
static void si_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B17C0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094FCF0 + 0x78) */
static void si_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B17D0: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8094FCF0 + 0x7C) */
static void si_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B1870: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void si_sinit(GM_CTX) {
    I2_FN(0x807B1870u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 336;
    NV_R(27, SI_RO_58E0);
    R(3) = 0x80430000u;
    NV_R(29, SI_DATA_F760);
    LFS(2, R(27) + 372);
    R(6) = R(29) + 16;
    LFS(1, R(27) + 376);
    LFS(0, R(27) + 380);
    R(0) = gm_u32(OBJ_INIT_12);
    NV_R(28, SI_BSS_57D8);
    gm_set_u32(R(6) + 12, R(0));
    R(4) = FN_SI_DESTROYFORCELIST;
    R(5) = R(28) + 0;
    STFS(sp + 296, 2);
    R(3) = 0;
    STFS(sp + 300, 1);
    STFS(sp + 304, 0);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(R(6) + 32, 0);
    BL(0x807B18E4u, __register_global_object_8076D820);
    R(0) = gm_u8(R(28) + 552);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 12412);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    gm_set_u32(R(28) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(27) + 0);
        R(4) = R(28) + 16;
        LFS(0, R(27) + 4);
        R(3) = 120;
        R(0) = 1;
        STFS(R(28) + 16, 1);
        STFS(R(4) + 4, 0);
        st16(base, (R(4) + 22), R(3));
        gm_set_u8(R(28) + 552, (uint8_t)R(0));
    }
    R(3) = R(29) + 1960;
    R(6) = R(29) + 1972;
    R(5) = R(29) + 1984;
    NV_R(27, gm_u32(R(29) + 1960));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2248;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 56;
    R(10) = gm_u32(R(29) + 1972);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1984);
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
    BL(0x807B1980u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 56;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, SI_DATA_0188);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x807B0000u);
    R(11) = gm_u32(sp + 292);
    R(4) = R(31) + 8016;
    R(10) = gm_u32(sp + 272);
    R(5) = R(28) + 44;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(28) + 56, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807B19E8u, __register_global_object_8076D820);
    R(3) = R(29) + 1996;
    R(6) = R(29) + 2008;
    R(5) = R(29) + 2020;
    NV_R(27, gm_u32(R(29) + 1996));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2288;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 120;
    R(10) = gm_u32(R(29) + 2008);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2020);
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
    BL(0x807B1A48u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 120;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 8016;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 104;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(28) + 120, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807B1AA4u, __register_global_object_8076D820);
    R(3) = R(29) + 2032;
    R(6) = R(29) + 2044;
    R(5) = R(29) + 2056;
    NV_R(27, gm_u32(R(29) + 2032));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2336;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 184;
    R(10) = gm_u32(R(29) + 2044);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2056);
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
    BL(0x807B1B04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 184;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 8016;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 168;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 184, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807B1B60u, __register_global_object_8076D820);
    R(3) = R(29) + 2068;
    R(6) = R(29) + 2080;
    R(5) = R(29) + 2092;
    NV_R(27, gm_u32(R(29) + 2068));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2384;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 248;
    R(10) = gm_u32(R(29) + 2080);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2092);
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
    BL(0x807B1BC0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 248;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 8016;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 232;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 248, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807B1C1Cu, __register_global_object_8076D820);
    R(3) = R(29) + 2104;
    R(6) = R(29) + 2116;
    R(5) = R(29) + 2128;
    NV_R(27, gm_u32(R(29) + 2104));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2424;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 312;
    R(10) = gm_u32(R(29) + 2116);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2128);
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
    BL(0x807B1C7Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 312;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 8016;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 296;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 312, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807B1CD8u, __register_global_object_8076D820);
    R(3) = R(29) + 2140;
    R(6) = R(29) + 2152;
    R(5) = R(29) + 2164;
    NV_R(27, gm_u32(R(29) + 2140));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2472;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 376;
    R(10) = gm_u32(R(29) + 2152);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2164);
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
    BL(0x807B1D38u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 376;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 8016;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 360;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 376, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807B1D94u, __register_global_object_8076D820);
    R(3) = R(29) + 2176;
    R(6) = R(29) + 2188;
    R(5) = R(29) + 2200;
    NV_R(27, gm_u32(R(29) + 2176));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2520;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 440;
    R(10) = gm_u32(R(29) + 2188);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2200);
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
    BL(0x807B1DF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 440;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 8016;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 424;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 440, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807B1E50u, __register_global_object_8076D820);
    R(3) = R(29) + 2212;
    R(6) = R(29) + 2224;
    R(5) = R(29) + 2236;
    NV_R(27, gm_u32(R(29) + 2212));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2560;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 504;
    R(10) = gm_u32(R(29) + 2224);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2236);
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
    BL(0x807B1EB0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 504;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 8016;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 488;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 504, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x807B1F0Cu, __register_global_object_8076D820);
    R(11) = sp + 336;
}

/* 0x807B1F30: the unit's static dWmLib::ForceInCourseList_t array (36 bytes each) destroyed with gm_coin_course.c's unit's destructor (__destroy_arr; the static init registers it) (by use) */
static void si_destroyForceList(GM_CTX) {
    R(3) = SI_DATA_F770;
    R(5) = 36;
    R(4) = FORCE_LIST_DTOR;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x807B2040: the profile's build (STOCK_ITEM_SHADOW): new dStockItemShadow_c */
static void sh_build(GM_CTX) {
    I2_FN(0x807B2040u);
    R(3) = 640;
    BL(0x807B2054u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807B2060u, hle_fn_2_448C0);
    }
}

/* 0x807B2070: dStockItemShadow_c::dStockItemShadow_c (by use: the build's constructor, the vtable 0x809503E8) */
static void sh_ctor(GM_CTX) {
    I2_FN(0x807B2070u);
    NV_R(31, R(3));
    BL(0x807B2088u, __ct__7dBase_cFv_8006C420);
    R(3) = R(31) + SH_LAYOUT;
    R(4) = SH_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x807B209Cu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 608, (uint8_t)R(0));
    R(3) = R(31);
}

/* 0x807B20C0: dStockItemShadow_c::dtor (vtable 0x809503E8 + 0x48) */
static void sh_dtor(GM_CTX) {
    I2_FN(0x807B20C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 112;
        BL(0x807B20F0u, hle___dt__Q23m2d13EmbedLayout_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807B20FCu, __dt__7dBase_cFv_8006C490);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807B210Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x807B2130: dStockItemShadow_c::create (vtable 0x809503E8 + 0x8) */
static void sh_create(GM_CTX) {
    I2_FN(0x807B2130u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 608);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x807B215Cu, hle_fn_2_44A10);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(4) = 0;
    R(3) = 1;
    R(0) = 142;
    gm_set_u8(R(31) + 608, (uint8_t)R(3));
    R(5) = gm_u32(R(31) + 520);
    R(3) = 1;
    gm_set_u8(R(31) + 609, (uint8_t)R(4));
    gm_set_u8(R(31) + 610, (uint8_t)R(4));
    gm_set_u8(R(31) + 124, (uint8_t)R(0));
    R(0) = gm_u8(R(5) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(0));
}

/* 0x807B21C0: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void sh_initLayout(GM_CTX) {
    I2_FN(0x807B21C0u);
    R(5) = 0;
    NV_R(31, SH_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 484;
    R(3) = R(3) + SH_LAYOUT;
    BL(0x807B21F0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + SH_LAYOUT;
        R(4) = R(31) + 520;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B221Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + SH_LAYOUT;
        BL(0x807B2224u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 520, R(3));
        R(3) = R(30) + SH_LAYOUT;
        R(4) = R(31) + 232;
        R(5) = R(30) + 524;
        R(6) = 14;
        BL(0x807B223Cu, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = R(30) + SH_LAYOUT;
        R(4) = R(31) + 288;
        R(6) = 2;
        R(5) = SH_RO_5A88;
        R(7) = 7;
        BL(0x807B2258u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(30) + SH_LAYOUT;
        R(4) = R(31) + 456;
        R(5) = R(30) + 580;
        R(6) = 7;
        BL(0x807B226Cu, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = 1;
    }
}

/* 0x807B2290: dStockItemShadow_c::preExecute (vtable 0x809503E8 + 0x24) */
static void sh_preExecute(GM_CTX) {
    I2_FN(0x807B2290u);
    BL(0x807B22A0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = -1;
        BL(0x807B22B8u, isGameStop__8dGameComFUl_800B3B50);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x807B22D0: dStockItemShadow_c::execute (vtable 0x809503E8 + 0x20) */
static void sh_execute(GM_CTX) {
    I2_FN(0x807B22D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 608);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 609);
        if (CMPS(R(0), 0) != 0) {
            BL(0x807B2300u, hle_fn_2_44BD0);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + SH_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807B2314u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807B2330: dStockItemShadow_c::draw (vtable 0x809503E8 + 0x2C) */
static void sh_draw(GM_CTX) {
    I2_FN(0x807B2330u);
    R(0) = gm_u8(R(3) + 608);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 609);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x807B235Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x807B2370: dStockItemShadow_c::doDelete (vtable 0x809503E8 + 0x14) */
static void sh_doDelete(GM_CTX) {
    R(3) = R(3) + SH_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x807B2380: the shadow's counts (+ 610 / + 612 ..) into its text boxes (dGameCom::LayoutDispNumber) (by use) */
static void sh_dispCounts(GM_CTX) {
    I2_FN(0x807B2380u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = gm_u8(R(3) + 610);
    R(7) = SH_BSS_5A08;
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 610, (uint8_t)R(0));
        R(0) = gm_u8(R(7) + 0);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = R(7) + 8;
            R(5) = 255;
            R(0) = 1;
            gm_set_u8(R(7) + 8, (uint8_t)R(5));
            gm_set_u8(R(4) + 1, (uint8_t)R(5));
            gm_set_u8(R(4) + 2, (uint8_t)R(5));
            gm_set_u8(R(4) + 3, (uint8_t)R(5));
            gm_set_u8(R(4) + 4, (uint8_t)R(5));
            gm_set_u8(R(4) + 5, (uint8_t)R(5));
            gm_set_u8(R(4) + 6, (uint8_t)R(5));
            gm_set_u8(R(4) + 7, (uint8_t)R(5));
            gm_set_u8(R(7) + 0, (uint8_t)R(0));
        }
        R(0) = gm_u8(R(7) + 16);
        R(0) = (int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(5) = R(7) + 24;
            R(4) = 255;
            R(6) = 70;
            R(0) = 1;
            gm_set_u8(R(7) + 24, (uint8_t)R(6));
            gm_set_u8(R(5) + 1, (uint8_t)R(6));
            gm_set_u8(R(5) + 2, (uint8_t)R(6));
            gm_set_u8(R(5) + 3, (uint8_t)R(4));
            gm_set_u8(R(5) + 4, (uint8_t)R(4));
            gm_set_u8(R(5) + 5, (uint8_t)R(4));
            gm_set_u8(R(5) + 6, (uint8_t)R(4));
            gm_set_u8(R(5) + 7, (uint8_t)R(4));
            gm_set_u8(R(7) + 16, (uint8_t)R(0));
        }
        NV_R(25, R(3));
        NV_R(24, R(3) + 612);
        NV_R(26, R(7) + 8);
        NV_R(28, R(7) + 24);
        NV_R(31, 0);
        NV_R(30, 0x80950000u);
        for (;;) {
            R(0) = gm_u32(R(25) + 612);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(25) + 580);
                R(4) = 1;
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
            } else {
                R(3) = gm_u32(R(25) + 580);
                R(4) = 0;
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(3) + 187, (uint8_t)R(0));
            }
            NV_R(29, rotl32(R(4), 2) & 0xFFFFFFFCu);
            R(5) = sp + 20;
            NV_R(27, gm_u32(R(26) + R(29)));
            R(4) = 0;
            gm_set_u32(sp + 20, R(27));
            R(3) = gm_u32(R(25) + 524);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807B24A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(29, gm_u32(R(28) + R(29)));
            R(5) = sp + 16;
            gm_set_u32(sp + 16, R(29));
            R(4) = 2;
            R(3) = gm_u32(R(25) + 524);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807B24CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u32(sp + 12, R(27));
            R(5) = sp + 12;
            R(4) = 0;
            R(3) = gm_u32(R(25) + 552);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807B24ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u32(sp + 8, R(29));
            R(5) = sp + 8;
            R(4) = 2;
            R(3) = gm_u32(R(25) + 552);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x807B250Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(5) = gm_u32(R(25) + 524);
            R(3) = R(24);
            R(4) = R(30) + 996;
            R(6) = 1;
            BL(0x807B2520u, LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60);
            NV_R(31, R(31) + 1);
            NV_R(24, R(24) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 7);
            NV_R(25, R(25) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 64;
}

/* 0x807B2550: the profile's build (THE_END): new dTheEnd_c */
static void te_build(GM_CTX) {
    I2_FN(0x807B2550u);
    R(3) = 588;
    BL(0x807B2564u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807B2570u, hle_fn_2_44DD0);
    }
}

/* 0x807B2580: dTheEnd_c::dTheEnd_c (by use: the build's constructor, the vtable 0x809504C8) */
static void te_ctor(GM_CTX) {
    I2_FN(0x807B2580u);
    NV_R(30, R(3));
    BL(0x807B259Cu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + TE_LAYOUT;
    R(4) = TE_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x807B25B0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = TE_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = TE_STATE_FCT_VT;
    R(7) = TE_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + TE_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + TE_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = TE_SID_ONSTAGEWAIT;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x807B2604u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 584, (uint8_t)R(31));
    R(3) = TE_VTABLE2;
    gm_set_u32(R(30) + TE_STATE, R(3));
    R(3) = R(30);
}

/* 0x807B2630: sFState_c<dTheEnd_c>'s destructor (this, flags; vtable 0x80950590) (by use) */
static void te_state_dtor(GM_CTX) {
    I2_FN(0x807B2630u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807B2658u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807B2670: sFStateFct_c<dTheEnd_c>'s destructor (this, flags; vtable 0x80950578) (by use) */
static void te_stateFct_dtor(GM_CTX) {
    I2_FN(0x807B2670u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807B2698u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807B26B0: dStateMgr_c<dTheEnd_c>'s destructor (this, flags; vtable 0x80950548) (by use) */
static void te_stateMgr_dtor(GM_CTX) {
    I2_FN(0x807B26B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807B26E4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807B26F4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807B2710: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void te_sw_dtor(GM_CTX) {
    I2_FN(0x807B2710u);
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
            BL(0x807B2748u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807B2758u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807B2780: dTheEnd_c::dtor (vtable 0x809504C8 + 0x48) */
static void te_dtor(GM_CTX) {
    I2_FN(0x807B2780u);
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
                BL(0x807B27C0u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + TE_LAYOUT;
    R(4) = -1;
    BL(0x807B27CCu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x807B27D8u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807B27E8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807B2810: dTheEnd_c::create (vtable 0x809504C8 + 0x8) */
static void te_create(GM_CTX) {
    I2_FN(0x807B2810u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 584);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x807B283Cu, hle_fn_2_450E0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(5) = 0;
    R(3) = 1;
    R(0) = 130;
    gm_set_u8(R(31) + 584, (uint8_t)R(3));
    R(4) = gm_u32(R(31) + 580);
    R(3) = 1;
    gm_set_u8(R(31) + 585, (uint8_t)R(5));
    gm_set_u8(R(31) + 586, (uint8_t)R(5));
    gm_set_u8(R(31) + 124, (uint8_t)R(0));
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x807B2890: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void te_initLayout(GM_CTX) {
    I2_FN(0x807B2890u);
    R(5) = 0;
    NV_R(31, TE_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 104;
    R(3) = R(3) + TE_LAYOUT;
    BL(0x807B28C0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + TE_LAYOUT;
        R(4) = R(31) + 128;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B28ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + TE_LAYOUT;
        R(4) = R(31) + 56;
        R(5) = 2;
        BL(0x807B28FCu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + TE_LAYOUT;
        R(4) = R(31) + 80;
        R(6) = 2;
        R(5) = TE_RO_5AA8;
        BL(0x807B2914u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + TE_LAYOUT;
        BL(0x807B291Cu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 580, R(3));
        BL(0x807B2924u, hle_getMesRes__10dMessage_cFv);
        R(3) = R(30) + TE_LAYOUT;
        R(4) = R(31) + 100;
        R(6) = 303;
        R(5) = TE_RO_5AB0;
        R(7) = 1;
        BL(0x807B2940u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = 1;
    }
}

/* 0x807B2960: dTheEnd_c::preExecute (vtable 0x809504C8 + 0x24) */
static void te_preExecute(GM_CTX) {
    I2_FN(0x807B2960u);
    BL(0x807B2970u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x807B2984u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x807B29A0: dTheEnd_c::execute (vtable 0x809504C8 + 0x20) */
static void te_execute(GM_CTX) {
    I2_FN(0x807B29A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 584);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B29D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + TE_LAYOUT;
        BL(0x807B29D8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 120);
        R(3) = R(31) + TE_LAYOUT;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B29ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807B2A10: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809504C8 + 0x60) */
static void te_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B2A20: dTheEnd_c::draw (vtable 0x809504C8 + 0x2C) */
static void te_draw(GM_CTX) {
    I2_FN(0x807B2A20u);
    R(0) = gm_u8(R(3) + 584);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 112;
        BL(0x807B2A40u, hle_fn_80006EA0);
    }
    R(3) = 1;
}

/* 0x807B2A60: dTheEnd_c::doDelete (vtable 0x809504C8 + 0x14) */
static void te_doDelete(GM_CTX) {
    R(3) = R(3) + TE_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x807B2A70: dTheEnd_c::initializeState_OnStageWait (its StateID's, sinit) */
static void te_initializeState_OnStageWait(GM_CTX) {
    I2_FN(0x807B2A70u);
    NV_R(31, R(3));
    R(3) = R(3) + TE_LAYOUT;
    BL(0x807B2A8Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(4) = gm_u32(R(31) + 580);
    R(0) = 0;
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(3));
    gm_set_u8(R(31) + 587, (uint8_t)R(0));
    gm_set_u8(R(31) + 585, (uint8_t)R(0));
}

/* 0x807B2AC0: dTheEnd_c::executeState_OnStageWait (its StateID's, sinit) */
static void te_executeState_OnStageWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 585);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + TE_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = TE_SID_ONSTAGEANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B2AE4: (empty; no StateID or vtable here refers to it) (by use) */
static void te_noop_b2ae4(GM_CTX) {
    return;
}

/* 0x807B2AF0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809504C8 + 0x68) */
static void te_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B2B00: dTheEnd_c::finalizeState_OnStageWait (its StateID's, sinit) */
static void te_finalizeState_OnStageWait(GM_CTX) {
    return;
}

/* 0x807B2B10: dTheEnd_c::initializeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void te_initializeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807B2B10u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + TE_LAYOUT;
    BL(0x807B2B34u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(4) = gm_u32(R(31) + 580);
    R(0) = 1;
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    R(3) = R(3) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(3));
    gm_set_u8(R(31) + 587, (uint8_t)R(0));
}

/* 0x807B2B70: dTheEnd_c::executeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void te_executeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807B2B70u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + TE_LAYOUT;
    BL(0x807B2B90u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + TE_STATE);
        R(3) = R(31) + TE_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = TE_SID_NOWDISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x807B2BB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B2BD0: dTheEnd_c::finalizeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void te_finalizeState_OnStageAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 587, (uint8_t)R(0));
}

/* 0x807B2BE0: dTheEnd_c::initializeState_NowDisp (its StateID's, sinit) */
static void te_initializeState_NowDisp(GM_CTX) {
    return;
}

/* 0x807B2BF0: dTheEnd_c::executeState_NowDisp (its StateID's, sinit) */
static void te_executeState_NowDisp(GM_CTX) {
    R(0) = gm_u8(R(3) + 586);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + TE_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = TE_SID_EXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B2C14: (empty; no StateID or vtable here refers to it) (by use) */
static void te_noop_b2c14(GM_CTX) {
    return;
}

/* 0x807B2C20: dTheEnd_c::finalizeState_NowDisp (its StateID's, sinit) */
static void te_finalizeState_NowDisp(GM_CTX) {
    return;
}

/* 0x807B2C30: dTheEnd_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void te_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x807B2C30u);
    R(4) = 1;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + TE_LAYOUT;
    BL(0x807B2C54u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 587, (uint8_t)R(0));
}

/* 0x807B2C70: dTheEnd_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void te_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x807B2C70u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + TE_LAYOUT;
    BL(0x807B2C90u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + TE_STATE);
        R(3) = R(31) + TE_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = TE_SID_ONSTAGEWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807B2CB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B2CD0: dTheEnd_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void te_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 587, (uint8_t)R(0));
}

/* 0x807B2CE0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void te_stateFct_build(GM_CTX) {
    I2_FN(0x807B2CE0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B2D10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807B2D40: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void te_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807B2D50: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void te_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B2D70: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void te_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B2D90: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void te_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B2DB0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809504C8 + 0x5C) */
static void te_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B2DC0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809504C8 + 0x64) */
static void te_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B2DD0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809504C8 + 0x6C) */
static void te_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B2DE0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809504C8 + 0x70) */
static void te_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B2DF0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809504C8 + 0x74) */
static void te_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B2E00: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809504C8 + 0x78) */
static void te_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B2E10: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809504C8 + 0x7C) */
static void te_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B2EB0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void te_sinit(GM_CTX) {
    I2_FN(0x807B2EB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, TE_PROFILE);
    R(3) = R(29) + 496;
    NV_R(27, gm_u32(R(29) + 496));
    R(6) = R(29) + 508;
    R(5) = R(29) + 520;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, TE_BSS_5A28);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 640;
    R(10) = gm_u32(R(29) + 508);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 520);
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
    BL(0x807B2F34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, TE_DATA_0740);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x807B0000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 12784;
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
    BL(0x807B2F9Cu, __register_global_object_8076D820);
    R(3) = R(29) + 532;
    R(6) = R(29) + 544;
    R(5) = R(29) + 556;
    NV_R(27, gm_u32(R(29) + 532));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 672;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 544);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 556);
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
    BL(0x807B2FFCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 12784;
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
    BL(0x807B3058u, __register_global_object_8076D820);
    R(3) = R(29) + 568;
    R(6) = R(29) + 580;
    R(5) = R(29) + 592;
    NV_R(27, gm_u32(R(29) + 568));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 712;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 580);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 592);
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
    BL(0x807B30B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 12784;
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
    BL(0x807B3114u, __register_global_object_8076D820);
    R(3) = R(29) + 604;
    R(6) = R(29) + 616;
    R(5) = R(29) + 628;
    NV_R(27, gm_u32(R(29) + 604));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 740;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 616);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 628);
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
    BL(0x807B3174u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 12784;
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
    BL(0x807B31D0u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x807B32E0: the profile's build (TIME_UP): new dTimeUp_c */
static void tu_build(GM_CTX) {
    I2_FN(0x807B32E0u);
    R(3) = 608;
    BL(0x807B32F4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x807B3300u, hle_fn_2_45B60);
    }
}

/* 0x807B3310: dTimeUp_c::dTimeUp_c (by use: the build's constructor, the vtable 0x80950868) */
static void tu_ctor(GM_CTX) {
    I2_FN(0x807B3310u);
    NV_R(30, R(3));
    BL(0x807B332Cu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + TU_LAYOUT;
    R(4) = TU_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x807B3340u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = TU_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = TU_STATE_FCT_VT;
    R(7) = TU_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + TU_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + TU_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = TU_SID_DISPWAIT;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x807B3394u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 600, (uint8_t)R(31));
    R(3) = TU_VTABLE2;
    gm_set_u32(R(30) + TU_STATE, R(3));
    R(3) = R(30);
}

/* 0x807B33C0: sFState_c<dTimeUp_c>'s destructor (this, flags; vtable 0x80950930) (by use) */
static void tu_state_dtor(GM_CTX) {
    I2_FN(0x807B33C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807B33E8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807B3400: sFStateFct_c<dTimeUp_c>'s destructor (this, flags; vtable 0x80950918) (by use) */
static void tu_stateFct_dtor(GM_CTX) {
    I2_FN(0x807B3400u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x807B3428u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x807B3440: dStateMgr_c<dTimeUp_c>'s destructor (this, flags; vtable 0x809508E8) (by use) */
static void tu_stateMgr_dtor(GM_CTX) {
    I2_FN(0x807B3440u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x807B3474u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x807B3484u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x807B34A0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void tu_sw_dtor(GM_CTX) {
    I2_FN(0x807B34A0u);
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
            BL(0x807B34D8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807B34E8u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x807B3510: dTimeUp_c::dtor (vtable 0x80950868 + 0x48) */
static void tu_dtor(GM_CTX) {
    I2_FN(0x807B3510u);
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
                BL(0x807B3550u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + TU_LAYOUT;
    R(4) = -1;
    BL(0x807B355Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x807B3568u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x807B3578u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x807B35A0: dTimeUp_c::create (vtable 0x80950868 + 0x8) */
static void tu_create(GM_CTX) {
    I2_FN(0x807B35A0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 600);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x807B35CCu, hle_fn_2_45E70);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(7) = gm_u32(R(31) + 580);
    R(5) = 18;
    R(4) = 1;
    R(0) = 0;
    R(6) = gm_u8(R(7) + 187);
    R(3) = 1;
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    gm_set_u8(R(31) + 124, (uint8_t)R(5));
    gm_set_u8(R(31) + 600, (uint8_t)R(4));
    gm_set_u8(R(31) + 601, (uint8_t)R(0));
    gm_set_u8(R(31) + 602, (uint8_t)R(0));
}

/* 0x807B3620: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void tu_initLayout(GM_CTX) {
    I2_FN(0x807B3620u);
    R(5) = 0;
    NV_R(31, TU_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 200;
    R(3) = R(3) + TU_LAYOUT;
    BL(0x807B3650u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + TU_LAYOUT;
        R(4) = R(31) + 224;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B367Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + TU_LAYOUT;
        R(4) = R(31) + 92;
        R(5) = 3;
        BL(0x807B368Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + TU_LAYOUT;
        R(4) = R(31) + 116;
        R(6) = 3;
        R(5) = TU_RO_5AB8;
        BL(0x807B36A4u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + TU_LAYOUT;
        BL(0x807B36ACu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + TU_LAYOUT;
        R(4) = R(31) + 184;
        R(5) = R(30) + 584;
        R(6) = 4;
        BL(0x807B36C4u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = 1;
    }
}

/* 0x807B36E0: dTimeUp_c::preExecute (vtable 0x80950868 + 0x24) */
static void tu_preExecute(GM_CTX) {
    I2_FN(0x807B36E0u);
    BL(0x807B36F0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x807B3704u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x807B3720: dTimeUp_c::execute (vtable 0x80950868 + 0x20) */
static void tu_execute(GM_CTX) {
    I2_FN(0x807B3720u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 600);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 601);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(3) + 602);
            if (CMPS(R(0), 0) == 0) {
                { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                { ctx->lr = 0x807B3768u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = R(31) + TU_LAYOUT;
                BL(0x807B3770u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            }
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + TU_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807B3784u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x807B37A0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80950868 + 0x60) */
static void tu_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B37B0: dTimeUp_c::draw (vtable 0x80950868 + 0x2C) */
static void tu_draw(GM_CTX) {
    I2_FN(0x807B37B0u);
    R(0) = gm_u8(R(3) + 600);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 601);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x807B37DCu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x807B37F0: dTimeUp_c::doDelete (vtable 0x80950868 + 0x14) */
static void tu_doDelete(GM_CTX) {
    R(3) = R(3) + TU_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x807B3800: dTimeUp_c::initializeState_DispWait (its StateID's, sinit) */
static void tu_initializeState_DispWait(GM_CTX) {
    return;
}

/* 0x807B3810: dTimeUp_c::executeState_DispWait (its StateID's, sinit) */
static void tu_executeState_DispWait(GM_CTX) {
    I2_FN(0x807B3810u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    BL(0x807B382Cu, hle_getMesRes__10dMessage_cFv);
    NV_R(29, R(3));
    NV_R(30, R(27));
    NV_R(28, 0);
    NV_R(31, TU_RO_5AC8);
    for (;;) {
        R(3) = gm_u32(R(30) + 584);
        R(4) = R(29);
        R(6) = gm_u32(R(31) + 0);
        R(5) = 1000;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x807B385Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        NV_R(28, R(28) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = 0;
    gm_set_u8(R(27) + 602, (uint8_t)R(0));
    R(3) = R(27) + TU_STATE;
    R(12) = gm_u32(R(27) + TU_STATE);
    R(4) = TU_SID_OPENANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B3894u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 32;
}

/* 0x807B38B0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80950868 + 0x68) */
static void tu_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B38C0: dTimeUp_c::finalizeState_DispWait (its StateID's, sinit) */
static void tu_finalizeState_DispWait(GM_CTX) {
    return;
}

/* 0x807B38D0: dTimeUp_c::initializeState_OpenAnimeEndWait (its StateID's, sinit) */
static void tu_initializeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x807B38D0u);
    NV_R(31, R(3));
    R(3) = R(3) + TU_LAYOUT;
    BL(0x807B38ECu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + TU_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x807B38FCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(R(31) + 580);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x807B3930: dTimeUp_c::executeState_OpenAnimeEndWait (its StateID's, sinit) */
static void tu_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x807B3930u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + TU_LAYOUT;
    BL(0x807B3950u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + TU_STATE);
        R(3) = R(31) + TU_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = TU_SID_DISPENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807B3974u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B3990: dTimeUp_c::finalizeState_OpenAnimeEndWait (its StateID's, sinit) */
static void tu_finalizeState_OpenAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807B39A0: dTimeUp_c::initializeState_DispEndWait (its StateID's, sinit) */
static void tu_initializeState_DispEndWait(GM_CTX) {
    I2_FN(0x807B39A0u);
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 868;
    BL(0x807B39C8u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = R(31) + TU_LAYOUT;
    R(4) = 1;
    BL(0x807B39D4u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    R(0) = 0;
    gm_set_u32(R(31) + 604, R(0));
}

/* 0x807B39F0: dTimeUp_c::executeState_DispEndWait (its StateID's, sinit) */
static void tu_executeState_DispEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 604);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 604, R(0));
    if (CMPS(R(0), 300) < 0) return;
    { uint32_t ea_ = R(3) + TU_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = TU_SID_EXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B3A1C: (empty; no StateID or vtable here refers to it) (by use) */
static void tu_noop_b3a1c(GM_CTX) {
    return;
}

/* 0x807B3A20: dTimeUp_c::finalizeState_DispEndWait (its StateID's, sinit) */
static void tu_finalizeState_DispEndWait(GM_CTX) {
    return;
}

/* 0x807B3A30: dTimeUp_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void tu_initializeState_ExitAnimeEndWait(GM_CTX) {
    R(4) = 1;
    R(3) = R(3) + TU_LAYOUT;
    hle_fn_800C9490(ctx, base); return;
}

/* 0x807B3A40: dTimeUp_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void tu_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x807B3A40u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + TU_LAYOUT;
    BL(0x807B3A60u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 602, (uint8_t)R(0));
        R(3) = R(31) + TU_STATE;
        R(12) = gm_u32(R(31) + TU_STATE);
        R(4) = TU_SID_DISPWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807B3A8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807B3AA0: dTimeUp_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void tu_finalizeState_ExitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x807B3AB0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void tu_stateFct_build(GM_CTX) {
    I2_FN(0x807B3AB0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807B3AE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x807B3B10: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void tu_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x807B3B20: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void tu_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B3B40: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void tu_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B3B60: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void tu_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B3B80: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80950868 + 0x5C) */
static void tu_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B3B90: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80950868 + 0x64) */
static void tu_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B3BA0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80950868 + 0x6C) */
static void tu_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B3BB0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80950868 + 0x70) */
static void tu_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B3BC0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80950868 + 0x74) */
static void tu_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B3BD0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80950868 + 0x78) */
static void tu_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B3BE0: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80950868 + 0x7C) */
static void tu_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807B3C80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void tu_sinit(GM_CTX) {
    I2_FN(0x807B3C80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, TU_PROFILE);
    R(3) = R(29) + 592;
    NV_R(27, gm_u32(R(29) + 592));
    R(6) = R(29) + 604;
    R(5) = R(29) + 616;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, TU_BSS_5B28);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 736;
    R(10) = gm_u32(R(29) + 604);
    R(3) = R(28) + 16;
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
    BL(0x807B3D04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, TU_DATA_0ADC);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x807B0000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 16320;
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
    BL(0x807B3D6Cu, __register_global_object_8076D820);
    R(3) = R(29) + 628;
    R(6) = R(29) + 640;
    R(5) = R(29) + 652;
    NV_R(27, gm_u32(R(29) + 628));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 764;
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
    BL(0x807B3DCCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 16320;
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
    BL(0x807B3E28u, __register_global_object_8076D820);
    R(3) = R(29) + 664;
    R(6) = R(29) + 676;
    R(5) = R(29) + 688;
    NV_R(27, gm_u32(R(29) + 664));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 800;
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
    BL(0x807B3E88u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 16320;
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
    BL(0x807B3EE4u, __register_global_object_8076D820);
    R(3) = R(29) + 700;
    R(6) = R(29) + 712;
    R(5) = R(29) + 724;
    NV_R(27, gm_u32(R(29) + 700));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 832;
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
    BL(0x807B3F44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 16320;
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
    BL(0x807B3FA0u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void ss_test_walk(GM_CTX, int which);   /* (below: RT_TEST_STOCK) */
static void ss_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=stock) */
GM_HLE_VOID(fn_2_3E670, A(0), SP_SIZE) { sp_build(GM_PASS); }
GM_HLE_INT (fn_2_3E6A0, A(0), SP_SIZE) { sp_ctor(GM_PASS); }
GM_HLE_INT (fn_2_3E750, A(0), SP_SIZE) { sp_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3E790, A(0), SP_SIZE) { sp_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3E7D0, A(0), SP_SIZE) { sp_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3E830, A(0), SP_SIZE) { sp_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3E8A0, A(0), SP_SIZE) { sp_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3E930, A(0), SP_SIZE) { sp_create(GM_PASS); }
GM_HLE_INT (fn_2_3E9D0, A(0), SP_SIZE) { sp_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_3EB10, A(0), SP_SIZE) { ss_test_walk(GM_PASS, 0); sp_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_3EB50, A(0), SP_SIZE) { ss_selftest(GM_PASS); sp_execute(GM_PASS); }
GM_HLE_VOID(fn_2_3EBC0, A(0), SP_SIZE) { sp_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_3EBD0, A(0), SP_SIZE) { sp_draw(GM_PASS); }
GM_HLE_VOID(fn_2_3EC10, A(0), SP_SIZE) { sp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_3EC20, A(0), SP_SIZE) { sp_initializeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_3EC30, A(0), SP_SIZE) { sp_executeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_3ECD4, A(0), SP_SIZE) { sp_noop_ac484(GM_PASS); }
GM_HLE_VOID(fn_2_3ECE0, A(0), SP_SIZE) { sp_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_3ECF0, A(0), SP_SIZE) { sp_finalizeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_3ED00, A(0), SP_SIZE) { sp_initializeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3ED70, A(0), SP_SIZE) { sp_executeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3EDD0, A(0), SP_SIZE) { sp_finalizeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3EDE0, A(0), SP_SIZE) { sp_initializeState_InfoOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3EDF0, A(0), SP_SIZE) { sp_executeState_InfoOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3EE50, A(0), SP_SIZE) { sp_finalizeState_InfoOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3EE70, A(0), SP_SIZE) { sp_initializeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3EF40, A(0), SP_SIZE) { sp_executeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3EFD0, A(0), SP_SIZE) { sp_finalizeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3EFE0, A(0), SP_SIZE) { sp_initializeState_StartMemberSelect(GM_PASS); }
GM_HLE_VOID(fn_2_3F000, A(0), SP_SIZE) { sp_executeState_StartMemberSelect(GM_PASS); }
GM_HLE_VOID(fn_2_3F1B0, A(0), SP_SIZE) { sp_finalizeState_StartMemberSelect(GM_PASS); }
GM_HLE_VOID(fn_2_3F1C0, A(0), SP_SIZE) { sp_initializeState_MultiStartMemberSelect(GM_PASS); }
GM_HLE_VOID(fn_2_3F1E0, A(0), SP_SIZE) { sp_executeState_MultiStartMemberSelect(GM_PASS); }
GM_HLE_VOID(fn_2_3F320, A(0), SP_SIZE) { sp_finalizeState_MultiStartMemberSelect(GM_PASS); }
GM_HLE_VOID(fn_2_3F330, A(0), SP_SIZE) { sp_initializeState_StartMemberButtonAnime(GM_PASS); }
GM_HLE_VOID(fn_2_3F3C0, A(0), SP_SIZE) { sp_executeState_StartMemberButtonAnime(GM_PASS); }
GM_HLE_VOID(fn_2_3F420, A(0), SP_SIZE) { sp_finalizeState_StartMemberButtonAnime(GM_PASS); }
GM_HLE_VOID(fn_2_3F430, A(0), SP_SIZE) { sp_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3F4A0, A(0), SP_SIZE) { sp_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3F530, A(0), SP_SIZE) { sp_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_3F560, A(0), SP_SIZE) { sp_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_3F5C0, A(0), SP_SIZE) { sp_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_3F5D0, A(0), SP_SIZE) { sp_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_3F5F0, A(0), SP_SIZE) { sp_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_3F610, A(0), SP_SIZE) { sp_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_3F630, A(0), SP_SIZE) { sp_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_3F640, A(0), SP_SIZE) { sp_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_3F650, A(0), SP_SIZE) { sp_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_3F660, A(0), SP_SIZE) { sp_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_3F670, A(0), SP_SIZE) { sp_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_3F680, A(0), SP_SIZE) { sp_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_3F690, A(0), SP_SIZE) { sp_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_3F730, A(0), SP_SIZE) { sp_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_3FE50, A(0), SB_SIZE) { sb_build(GM_PASS); }
GM_HLE_INT (fn_2_3FE80, A(0), SB_SIZE) { sb_ctor(GM_PASS); }
GM_HLE_INT (fn_2_3FED0, A(0), SB_SIZE) { sb_dtor(GM_PASS); }
GM_HLE_INT (fn_2_3FF40, A(0), SB_SIZE) { sb_create(GM_PASS); }
GM_HLE_INT (fn_2_40060, A(0), SB_SIZE) { sb_initLayout(GM_PASS); }
GM_HLE_VOID(fn_2_40120, A(0), SB_SIZE) { sb_setTexture(GM_PASS); }
GM_HLE_INT (fn_2_40210, A(0), SB_SIZE) { sb_execute(GM_PASS); }
GM_HLE_INT (fn_2_40270, A(0), SB_SIZE) { sb_draw(GM_PASS); }
GM_HLE_VOID(fn_2_402B0, A(0), SB_SIZE) { sb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_402C0, A(0), SB_SIZE) { sb_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_40330, A(0), SC_SIZE) { sc_build(GM_PASS); }
GM_HLE_INT (fn_2_40360, A(0), SC_SIZE) { sc_ctor(GM_PASS); }
GM_HLE_INT (fn_2_40410, A(0), SC_SIZE) { sc_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_40450, A(0), SC_SIZE) { sc_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_40490, A(0), SC_SIZE) { sc_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_404F0, A(0), SC_SIZE) { sc_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_40560, A(0), SC_SIZE) { sc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_405F0, A(0), SC_SIZE) { sc_create(GM_PASS); }
GM_HLE_INT (fn_2_40770, A(0), SC_SIZE) { sc_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_40870, A(0), SC_SIZE) { ss_test_walk(GM_PASS, 1); sc_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_408B0, A(0), SC_SIZE) { sc_execute(GM_PASS); }
GM_HLE_VOID(fn_2_40940, A(0), SC_SIZE) { sc_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_40950, A(0), SC_SIZE) { sc_draw(GM_PASS); }
GM_HLE_VOID(fn_2_40990, A(0), SC_SIZE) { sc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_409A0, A(0), SC_SIZE) { sc_dispCount(GM_PASS); }
GM_HLE_VOID(fn_2_40A20, A(0), SC_SIZE) { sc_updateCounts(GM_PASS); }
GM_HLE_VOID(fn_2_40A90, A(0), SC_SIZE) { sc_initializeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_40B10, A(0), SC_SIZE) { sc_executeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_40B34, A(0), SC_SIZE) { sc_noop_ae2e4(GM_PASS); }
GM_HLE_VOID(fn_2_40B40, A(0), SC_SIZE) { sc_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_40B50, A(0), SC_SIZE) { sc_finalizeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_40B60, A(0), SC_SIZE) { sc_initializeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_40BF0, A(0), SC_SIZE) { sc_executeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_40C50, A(0), SC_SIZE) { sc_finalizeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_40C60, A(0), SC_SIZE) { sc_initializeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_40CC0, A(0), SC_SIZE) { sc_executeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_40D70, A(0), SC_SIZE) { sc_finalizeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_40D80, A(0), SC_SIZE) { sc_initializeState_HighScoreCheck(GM_PASS); }
GM_HLE_VOID(fn_2_40F20, A(0), SC_SIZE) { sc_executeState_HighScoreCheck(GM_PASS); }
GM_HLE_VOID(fn_2_40FA0, A(0), SC_SIZE) { sc_finalizeState_HighScoreCheck(GM_PASS); }
GM_HLE_VOID(fn_2_40FB0, A(0), SC_SIZE) { sc_initializeState_HighScoreAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_41020, A(0), SC_SIZE) { sc_executeState_HighScoreAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_410B0, A(0), SC_SIZE) { sc_finalizeState_HighScoreAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_41110, A(0), SC_SIZE) { sc_initializeState_No1PlayerKiMeStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_41120, A(0), SC_SIZE) { sc_executeState_No1PlayerKiMeStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_4114C, A(0), SC_SIZE) { sc_noop_ae8fc(GM_PASS); }
GM_HLE_VOID(fn_2_41150, A(0), SC_SIZE) { sc_finalizeState_No1PlayerKiMeStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_41160, A(0), SC_SIZE) { sc_initializeState_No1PlayerKiMe(GM_PASS); }
GM_HLE_VOID(fn_2_411E0, A(0), SC_SIZE) { sc_executeState_No1PlayerKiMe(GM_PASS); }
GM_HLE_VOID(fn_2_412A0, A(0), SC_SIZE) { sc_finalizeState_No1PlayerKiMe(GM_PASS); }
GM_HLE_VOID(fn_2_412B0, A(0), SC_SIZE) { sc_initializeState_EndWait(GM_PASS); }
GM_HLE_VOID(fn_2_412C0, A(0), SC_SIZE) { sc_executeState_EndWait(GM_PASS); }
GM_HLE_VOID(fn_2_412D0, A(0), SC_SIZE) { sc_finalizeState_EndWait(GM_PASS); }
GM_HLE_INT (fn_2_412E0, A(0), SC_SIZE) { sc_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_41340, A(0), SC_SIZE) { sc_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_41350, A(0), SC_SIZE) { sc_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_41370, A(0), SC_SIZE) { sc_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_41390, A(0), SC_SIZE) { sc_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_413B0, A(0), SC_SIZE) { sc_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_413C0, A(0), SC_SIZE) { sc_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_413D0, A(0), SC_SIZE) { sc_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_413E0, A(0), SC_SIZE) { sc_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_413F0, A(0), SC_SIZE) { sc_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_41400, A(0), SC_SIZE) { sc_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_41410, A(0), SC_SIZE) { sc_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_414B0, A(0), SC_SIZE) { sc_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_41BD0, A(0), SI_SIZE) { si_build(GM_PASS); }
GM_HLE_INT (fn_2_41C00, A(0), SI_SIZE) { si_ctor(GM_PASS); }
GM_HLE_VOID(fn_2_41CF0, A(0), SI_SIZE) { si_effectCtor(GM_PASS); }
GM_HLE_INT (fn_2_41D30, A(0), SI_SIZE) { si_stateIfFDD0_dtor(GM_PASS); }
GM_HLE_INT (fn_2_41D90, A(0), SI_SIZE) { si_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_41DD0, A(0), SI_SIZE) { si_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_41E10, A(0), SI_SIZE) { si_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_41E70, A(0), SI_SIZE) { si_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_41EE0, A(0), SI_SIZE) { si_dtor(GM_PASS); }
GM_HLE_INT (fn_2_41F90, A(0), SI_SIZE) { si_create(GM_PASS); }
GM_HLE_INT (fn_2_42110, A(0), SI_SIZE) { si_tableAt(GM_PASS); }
GM_HLE_INT (fn_2_42130, A(0), SI_SIZE) { si_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_42220, A(0), SI_SIZE) { ss_test_walk(GM_PASS, 2); si_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_42260, A(0), SI_SIZE) { si_execute(GM_PASS); }
GM_HLE_VOID(fn_2_422F0, A(0), SI_SIZE) { si_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_42300, A(0), SI_SIZE) { si_draw(GM_PASS); }
GM_HLE_VOID(fn_2_42340, A(0), SI_SIZE) { si_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_42350, A(0), SI_SIZE) { si_animFrame(GM_PASS); }
GM_HLE_INT (getIconPictureIDforPlayer__12dStockItem_cFi, A(0), SI_SIZE) { si_getIconPictureID(GM_PASS); }
GM_HLE_VOID(fn_2_42420, A(0), SI_SIZE) { si_placeItems(GM_PASS); }
GM_HLE_VOID(fn_2_42900, A(0), SI_SIZE) { si_useItem(GM_PASS); }
GM_HLE_VOID(fn_2_42BA0, A(0), SI_SIZE) { si_setShadowCount(GM_PASS); }
GM_HLE_VOID(fn_2_42BC0, A(0), SI_SIZE) { si_playerEffect(GM_PASS); }
GM_HLE_VOID(fn_2_42C00, A(0), SI_SIZE) { si_playerEffects(GM_PASS); }
GM_HLE_VOID(fn_2_42CD0, A(0), SI_SIZE) { si_itemEffect(GM_PASS); }
GM_HLE_VOID(fn_2_42E10, A(0), SI_SIZE) { si_panePos(GM_PASS); }
GM_HLE_VOID(fn_2_42F20, A(0), SI_SIZE) { si_moveChoice(GM_PASS); }
GM_HLE_VOID(fn_2_43140, A(0), SI_SIZE) { si_stepChoice(GM_PASS); }
GM_HLE_VOID(fn_2_431D8, A(0), SI_SIZE) { si_noop_b0988(GM_PASS); }
GM_HLE_VOID(fn_2_431E0, A(0), SI_SIZE) { si_initializeState_WindowOpenInit(GM_PASS); }
GM_HLE_VOID(fn_2_43230, A(0), SI_SIZE) { si_executeState_WindowOpenInit(GM_PASS); }
GM_HLE_VOID(fn_2_43330, A(0), SI_SIZE) { si_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_43340, A(0), SI_SIZE) { si_finalizeState_WindowOpenInit(GM_PASS); }
GM_HLE_VOID(fn_2_43350, A(0), SI_SIZE) { si_initializeState_WindowOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_43440, A(0), SI_SIZE) { si_executeState_WindowOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_435D0, A(0), SI_SIZE) { si_finalizeState_WindowOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_435F0, A(0), SI_SIZE) { si_initializeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_43690, A(0), SI_SIZE) { si_executeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_43720, A(0), SI_SIZE) { si_finalizeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_43750, A(0), SI_SIZE) { si_initializeState_ItemSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_43760, A(0), SI_SIZE) { si_executeState_ItemSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_43970, A(0), SI_SIZE) { si_finalizeState_ItemSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_43990, A(0), SI_SIZE) { si_initializeState_SuccessionItemSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_439A0, A(0), SI_SIZE) { si_executeState_SuccessionItemSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_43B50, A(0), SI_SIZE) { si_finalizeState_SuccessionItemSelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_43B70, A(0), SI_SIZE) { si_initializeState_WindowCloseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_43BB0, A(0), SI_SIZE) { si_executeState_WindowCloseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_43C20, A(0), SI_SIZE) { si_finalizeState_WindowCloseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_43D30, A(0), SI_SIZE) { si_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_43D80, A(0), SI_SIZE) { si_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_43DE0, A(0), SI_SIZE) { si_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_43E00, A(0), SI_SIZE) { si_initializeState_WindowCloseWait(GM_PASS); }
GM_HLE_VOID(fn_2_43E10, A(0), SI_SIZE) { si_executeState_WindowCloseWait(GM_PASS); }
GM_HLE_VOID(fn_2_43EE0, A(0), SI_SIZE) { si_finalizeState_WindowCloseWait(GM_PASS); }
GM_HLE_VOID(fn_2_43EF0, A(0), SI_SIZE) { si_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_43F00, A(0), SI_SIZE) { si_sw_finalizeState(GM_PASS); }
GM_HLE_INT (fn_2_43F10, A(0), SI_SIZE) { si_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_43F70, A(0), SI_SIZE) { si_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_43F80, A(0), SI_SIZE) { si_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_43FA0, A(0), SI_SIZE) { si_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_43FC0, A(0), SI_SIZE) { si_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_43FE0, A(0), SI_SIZE) { si_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_43FF0, A(0), SI_SIZE) { si_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_44000, A(0), SI_SIZE) { si_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_44010, A(0), SI_SIZE) { si_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_44020, A(0), SI_SIZE) { si_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_440C0, A(0), SI_SIZE) { si_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_44780, A(0), SI_SIZE) { si_destroyForceList(GM_PASS); }
GM_HLE_VOID(fn_2_44890, A(0), SH_SIZE) { sh_build(GM_PASS); }
GM_HLE_INT (fn_2_448C0, A(0), SH_SIZE) { sh_ctor(GM_PASS); }
GM_HLE_INT (fn_2_44910, A(0), SH_SIZE) { sh_dtor(GM_PASS); }
GM_HLE_INT (fn_2_44980, A(0), SH_SIZE) { sh_create(GM_PASS); }
GM_HLE_INT (fn_2_44A10, A(0), SH_SIZE) { sh_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_44AE0, A(0), SH_SIZE) { sh_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_44B20, A(0), SH_SIZE) { sh_execute(GM_PASS); }
GM_HLE_INT (fn_2_44B80, A(0), SH_SIZE) { sh_draw(GM_PASS); }
GM_HLE_VOID(fn_2_44BC0, A(0), SH_SIZE) { sh_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_44BD0, A(0), SH_SIZE) { sh_dispCounts(GM_PASS); }
GM_HLE_VOID(fn_2_44DA0, A(0), TE_SIZE) { te_build(GM_PASS); }
GM_HLE_INT (fn_2_44DD0, A(0), TE_SIZE) { te_ctor(GM_PASS); }
GM_HLE_INT (fn_2_44E80, A(0), TE_SIZE) { te_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_44EC0, A(0), TE_SIZE) { te_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_44F00, A(0), TE_SIZE) { te_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_44F60, A(0), TE_SIZE) { te_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_44FD0, A(0), TE_SIZE) { te_dtor(GM_PASS); }
GM_HLE_INT (fn_2_45060, A(0), TE_SIZE) { te_create(GM_PASS); }
GM_HLE_INT (fn_2_450E0, A(0), TE_SIZE) { te_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_451B0, A(0), TE_SIZE) { ss_test_walk(GM_PASS, 3); te_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_451F0, A(0), TE_SIZE) { te_execute(GM_PASS); }
GM_HLE_VOID(fn_2_45260, A(0), TE_SIZE) { te_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_45270, A(0), TE_SIZE) { te_draw(GM_PASS); }
GM_HLE_VOID(fn_2_452B0, A(0), TE_SIZE) { te_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_452C0, A(0), TE_SIZE) { te_initializeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_45310, A(0), TE_SIZE) { te_executeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_45334, A(0), TE_SIZE) { te_noop_b2ae4(GM_PASS); }
GM_HLE_VOID(fn_2_45340, A(0), TE_SIZE) { te_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_45350, A(0), TE_SIZE) { te_finalizeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_45360, A(0), TE_SIZE) { te_initializeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_453C0, A(0), TE_SIZE) { te_executeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_45420, A(0), TE_SIZE) { te_finalizeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_45430, A(0), TE_SIZE) { te_initializeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_45440, A(0), TE_SIZE) { te_executeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_45464, A(0), TE_SIZE) { te_noop_b2c14(GM_PASS); }
GM_HLE_VOID(fn_2_45470, A(0), TE_SIZE) { te_finalizeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_45480, A(0), TE_SIZE) { te_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_454C0, A(0), TE_SIZE) { te_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_45520, A(0), TE_SIZE) { te_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_45530, A(0), TE_SIZE) { te_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_45590, A(0), TE_SIZE) { te_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_455A0, A(0), TE_SIZE) { te_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_455C0, A(0), TE_SIZE) { te_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_455E0, A(0), TE_SIZE) { te_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_45600, A(0), TE_SIZE) { te_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_45610, A(0), TE_SIZE) { te_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_45620, A(0), TE_SIZE) { te_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_45630, A(0), TE_SIZE) { te_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_45640, A(0), TE_SIZE) { te_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_45650, A(0), TE_SIZE) { te_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_45660, A(0), TE_SIZE) { te_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_45700, A(0), TE_SIZE) { te_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_45B30, A(0), TU_SIZE) { tu_build(GM_PASS); }
GM_HLE_INT (fn_2_45B60, A(0), TU_SIZE) { tu_ctor(GM_PASS); }
GM_HLE_INT (fn_2_45C10, A(0), TU_SIZE) { tu_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_45C50, A(0), TU_SIZE) { tu_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_45C90, A(0), TU_SIZE) { tu_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_45CF0, A(0), TU_SIZE) { tu_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_45D60, A(0), TU_SIZE) { tu_dtor(GM_PASS); }
GM_HLE_INT (fn_2_45DF0, A(0), TU_SIZE) { tu_create(GM_PASS); }
GM_HLE_INT (fn_2_45E70, A(0), TU_SIZE) { tu_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_45F30, A(0), TU_SIZE) { ss_test_walk(GM_PASS, 4); tu_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_45F70, A(0), TU_SIZE) { tu_execute(GM_PASS); }
GM_HLE_VOID(fn_2_45FF0, A(0), TU_SIZE) { tu_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_46000, A(0), TU_SIZE) { tu_draw(GM_PASS); }
GM_HLE_VOID(fn_2_46040, A(0), TU_SIZE) { tu_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_46050, A(0), TU_SIZE) { tu_initializeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_46060, A(0), TU_SIZE) { tu_executeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_46100, A(0), TU_SIZE) { tu_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_46110, A(0), TU_SIZE) { tu_finalizeState_DispWait(GM_PASS); }
GM_HLE_VOID(fn_2_46120, A(0), TU_SIZE) { tu_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_46180, A(0), TU_SIZE) { tu_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_461E0, A(0), TU_SIZE) { tu_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_461F0, A(0), TU_SIZE) { tu_initializeState_DispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_46240, A(0), TU_SIZE) { tu_executeState_DispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_4626C, A(0), TU_SIZE) { tu_noop_b3a1c(GM_PASS); }
GM_HLE_VOID(fn_2_46270, A(0), TU_SIZE) { tu_finalizeState_DispEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_46280, A(0), TU_SIZE) { tu_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_46290, A(0), TU_SIZE) { tu_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_462F0, A(0), TU_SIZE) { tu_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_46300, A(0), TU_SIZE) { tu_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_46360, A(0), TU_SIZE) { tu_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_46370, A(0), TU_SIZE) { tu_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_46390, A(0), TU_SIZE) { tu_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_463B0, A(0), TU_SIZE) { tu_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_463D0, A(0), TU_SIZE) { tu_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_463E0, A(0), TU_SIZE) { tu_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_463F0, A(0), TU_SIZE) { tu_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_46400, A(0), TU_SIZE) { tu_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_46410, A(0), TU_SIZE) { tu_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_46420, A(0), TU_SIZE) { tu_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_46430, A(0), TU_SIZE) { tu_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_464D0, A(0), TU_SIZE) { tu_sinit(GM_PASS); }

/* ================================================================== directed test (RT_TEST_STOCK)
   RT_TEST_STOCK=<frames>[,<at>] (inert without the variable - menu-select-stock,
   HANDOFF_menu-select-stock.md): the stock inputs create the players' choice and the item stock
   but leave them in their first states, and never reach the credits' count, THE END or the
   time-up. With the variable, in the classes' preExecute wrappers: once, at the players' choices'
   <at>th frame (30), the credits' count, THE END and the time-up are created as the first
   choice's children (fBase_c::createChild); then each of these, and the game's own players'
   choices and item stocks, once loaded is shown (its visible flag) and every <frames> frames goes
   to the next of its states - each once - through its state machine's changeState (as
   rt_gamesetup.c's change_state does). A test of the code, not a game. */
static const uint32_t ss_test_sp[] = { SP_SID_STARTWAIT, SP_SID_ONSTAGEANIMEENDWAIT, SP_SID_INFOONSTAGEANIMEENDWAIT, SP_SID_BUTTONCHANGEANIMEENDWAIT, SP_SID_STARTMEMBERSELECT, SP_SID_MULTISTARTMEMBERSELECT, SP_SID_STARTMEMBERBUTTONANIME, SP_SID_EXITANIMEENDWAIT };
static const uint32_t ss_test_sc[] = { SC_SID_ONSTAGEWAIT, SC_SID_ONSTAGEANIMEENDWAIT, SC_SID_NOWDISP, SC_SID_HIGHSCORECHECK, SC_SID_HIGHSCOREANIMEENDWAIT, SC_SID_NO1PLAYERKIMESTARTWAIT, SC_SID_NO1PLAYERKIME, SC_SID_ENDWAIT };
static const uint32_t ss_test_si[] = { SI_SID_WINDOWOPENINIT, SI_SID_WINDOWOPENANIMEENDWAIT, SI_SID_BUTTONCHANGEANIMEENDWAIT, SI_SID_ITEMSELECTWAIT, SI_SID_SUCCESSIONITEMSELECTWAIT, SI_SID_WINDOWCLOSEANIMEENDWAIT, SI_SID_HITANIMEENDWAIT, SI_SID_WINDOWCLOSEWAIT };
static const uint32_t ss_test_te[] = { TE_SID_ONSTAGEWAIT, TE_SID_ONSTAGEANIMEENDWAIT, TE_SID_NOWDISP, TE_SID_EXITANIMEENDWAIT };
static const uint32_t ss_test_tu[] = { TU_SID_DISPWAIT, TU_SID_OPENANIMEENDWAIT, TU_SID_DISPENDWAIT, TU_SID_EXITANIMEENDWAIT };
#define STATE_MGR_VT_CHANGE 0x18        /* the state machine's changeState (its vtable + 0x18) */
#define FB_CREATE_CHILD     0x80162B00u /* fBase_c::createChild (_Z20CreateParentedObjectsPvic) */
#define PROF_STAFF_CREDIT_SCORE 743
#define PROF_THE_END        744
#define PROF_TIME_UP        702
#define SS_TEST_CREATE_AT   30
#define SS_TEST_MAX         16
typedef struct { uint32_t loaded, show, state; const uint32_t *sids; int n; } ss_test_t;
static const ss_test_t ss_test_cls[5] = {
    { 616, 617, SP_STATE, ss_test_sp, (int)(sizeof ss_test_sp / sizeof *ss_test_sp) },
    { 632, 645, SC_STATE, ss_test_sc, (int)(sizeof ss_test_sc / sizeof *ss_test_sc) },
    { 2268, 2269, SI_STATE, ss_test_si, (int)(sizeof ss_test_si / sizeof *ss_test_si) },
    { 584, 0, TE_STATE, ss_test_te, (int)(sizeof ss_test_te / sizeof *ss_test_te) },
    { 600, 601, TU_STATE, ss_test_tu, (int)(sizeof ss_test_tu / sizeof *ss_test_tu) },
};
static uint32_t ss_test_obj[SS_TEST_MAX], ss_test_frames[SS_TEST_MAX], ss_test_next[SS_TEST_MAX];
static int ss_test_nobj;
static void ss_test_walk(GM_CTX, int which) {
    static int every = -1, at = SS_TEST_CREATE_AT, created;
    static uint32_t tick;
    if (every < 0) {
        const char *e = getenv("RT_TEST_STOCK"), *c = e ? strchr(e, ',') : 0;
        every = e && *e ? atoi(e) : 0;
        if (c && atoi(c + 1) > 0) at = atoi(c + 1);
    }
    if (every <= 0) return;
    const uint32_t self = R(3);
    if (which == 0 && !created && ++tick >= (uint32_t)at) {
        created = 1;
        rt_log("test", "RT_TEST_STOCK: the credits' count, THE END and the time-up created under %08X", self);
        static const uint32_t prof[3] = { PROF_STAFF_CREDIT_SCORE, PROF_THE_END, PROF_TIME_UP };
        for (int i = 0; i < 3 && ss_test_nobj < SS_TEST_MAX; i++)
            ss_test_obj[ss_test_nobj++] = rt_gcall(ctx, base, FB_CREATE_CHILD, 4, prof[i], self, 0, 0);
    }
    int k = 0;
    while (k < ss_test_nobj && ss_test_obj[k] != self) k++;
    if (k == ss_test_nobj) {                                  /* (the game's own players' choices and stocks) */
        if ((which != 0 && which != 2) || ss_test_nobj >= SS_TEST_MAX) return;
        ss_test_obj[ss_test_nobj++] = self;
    }
    const ss_test_t *t = &ss_test_cls[which];
    ++ss_test_frames[k];
    if (!gm_u8(self + t->loaded)) return;
    if (t->show) gm_set_u8(self + t->show, 1);                /* (shown: the execute runs the states) */
    if (ss_test_frames[k] % (uint32_t)every || ss_test_next[k] >= (uint32_t)t->n) return;
    const uint32_t sid = t->sids[ss_test_next[k]++];
    const uint32_t mgr = self + t->state;
    rt_log("test", "RT_TEST_STOCK: %d %08X -> state %08X", which, self, sid);
    rt_gcall(ctx, base, gm_u32(gm_u32(mgr) + STATE_MGR_VT_CHANGE), 2, mgr, sid);
}

/* ================================================================== self-test (RT_GM_SELFTEST=stock)
   The functions that work on the object and the pointers in it alone - the empty ones, the states'
   initializes and finalizes that only show / hide panes and set the object's flags, the state
   templates' disposes, the stock's rodata lookups (si_tableAt, si_getIconPictureID: + 2224 kept to
   a row) and si_setShadowCount - over a scratch object whose words are small numbers or pointers
   into the scratch (the low 128 KB, where a small number used as a pointer lands, compared and put
   back too); run once from the players' choice's execute. Not here: what needs the layouts, the
   animations, the sounds, the save and the scene (the choice's ExitAnimeEndWait and the stock's
   HitAnimeEndWait finalizes), the state machines' calls. */
#define SS_SCRATCH          0x80380000u
#define SS_SCRATCH_LEN      0x2000
#define SS_S_PTR            (SS_SCRATCH + 0x1FF0)
#define SS_S_PANES          0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define SS_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define SS_LOWMEM_LEN       0x20000
#define SI_ROW              2224        /* (dStockItem_c: the rodata row, 1 .., by use) */
static const gm_test_t ss_tests[] = {
    GM_TEST(fn_2_3EC20, 0, ""), GM_TEST(fn_2_3ECD4, 0, ""), GM_TEST(fn_2_3ECF0, 0, ""), GM_TEST(fn_2_3EDD0, 0, ""),
    GM_TEST(fn_2_3EFD0, 0, ""), GM_TEST(fn_2_3F420, 0, ""), GM_TEST(fn_2_3F5C0, 0, "P"), GM_TEST(fn_2_40B34, 0, ""),
    GM_TEST(fn_2_40B50, 0, ""), GM_TEST(fn_2_40C50, 0, ""), GM_TEST(fn_2_40D70, 0, ""), GM_TEST(fn_2_40FA0, 0, ""),
    GM_TEST(fn_2_41110, 0, ""), GM_TEST(fn_2_4114C, 0, ""), GM_TEST(fn_2_41150, 0, ""), GM_TEST(fn_2_412A0, 0, ""),
    GM_TEST(fn_2_412B0, 0, ""), GM_TEST(fn_2_412C0, 0, ""), GM_TEST(fn_2_412D0, 0, ""), GM_TEST(fn_2_41340, 0, "P"),
    GM_TEST(fn_2_42110, 0, "i"), GM_TEST(getIconPictureIDforPlayer__12dStockItem_cFi, 0, "i"), GM_TEST(fn_2_42BA0, 0, "ii"), GM_TEST(fn_2_431D8, 0, ""),
    GM_TEST(fn_2_43340, 0, ""), GM_TEST(fn_2_435D0, 0, ""), GM_TEST(fn_2_43750, 0, ""), GM_TEST(fn_2_43970, 0, ""),
    GM_TEST(fn_2_43990, 0, ""), GM_TEST(fn_2_43B50, 0, ""), GM_TEST(fn_2_43E00, 0, ""), GM_TEST(fn_2_43EE0, 0, ""),
    GM_TEST(fn_2_43F70, 0, "P"), GM_TEST(fn_2_45334, 0, ""), GM_TEST(fn_2_45350, 0, ""), GM_TEST(fn_2_45420, 0, ""),
    GM_TEST(fn_2_45430, 0, ""), GM_TEST(fn_2_45464, 0, ""), GM_TEST(fn_2_45470, 0, ""), GM_TEST(fn_2_45520, 0, ""),
    GM_TEST(fn_2_45590, 0, "P"), GM_TEST(fn_2_46050, 0, ""), GM_TEST(fn_2_46110, 0, ""), GM_TEST(fn_2_461E0, 0, ""),
    GM_TEST(fn_2_4626C, 0, ""), GM_TEST(fn_2_46270, 0, ""), GM_TEST(fn_2_462F0, 0, ""), GM_TEST(fn_2_46360, 0, "P"),
};
static void ss_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < SS_SCRATCH_LEN; a += 4)
        gm_set_u32(SS_SCRATCH + a, gm_rand() % 2 ? SS_SCRATCH + (gm_rand() % SS_S_PANES & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
    gm_set_u32(SS_SCRATCH + SI_ROW, 1 + gm_rand() % 4);
}
static uint32_t ss_arg(char k) {
    if (k == 'P') return SS_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void ss_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("stock")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { SS_SCRATCH, SS_SCRATCH_LEN, SS_LOWMEM, SS_LOWMEM_LEN };
    const gm_selftest_t t = { "stock", ss_tests, (int)(sizeof ss_tests / sizeof *ss_tests), 300, r, 2, ss_randomize, ss_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
