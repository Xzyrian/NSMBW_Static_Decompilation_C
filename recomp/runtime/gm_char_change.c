/* gm_char_change.c - the character select's layout classes in d_basesNP, one unit each (linked
 * 0x8076D8C0-0x80773F6F): dCharacterChangeIndicator_c (CHARACTER_CHANGE_INDICATOR),
 * dCharacterChangeSelectArrow_c (CHARACTER_CHANGE_SELECT_ARROW), dCharacterChangeSelectBase_c
 * (CHARACTER_CHANGE_SELECT_BASE) and dCharacterChangeSelectContents_c
 * (CHARACTER_CHANGE_SELECT_CONTENTS): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md
 * stage 6; HANDOFF_menu-charchange.md). Functions that were in gm_bs_bases.c (the module's
 * transliteration) or recompiled only moved here.
 *
 * Each class is a dBase_c with an m2d::EmbedLayout_c; the three select classes have a dStateMgr_c
 * (their states from the StateID names the static inits register). Not here: the StateID template
 * copies (gm_state_ids.c). The functions the character roster of the time overrode (the arrows'
 * and the base's select / lock / icon functions, the contents' picture, the base's SelectStartWait)
 * are here too, after their neighbours.
 * No upstream source: named by the profiles, the vtables, the StateID names and by use (a name
 * whose comment starts "probably" is a reading of its calls and fields, not of every branch).
 *
 * The menu flow of the time (rt_gamesetup.c, now gone) took the cards past most of the base's states,
 * so no input reached them: RT_TEST_CHARSEL=<frames> (at the end, inert without it) moves player 1's
 * card through all of them. RT_GM_SELFTEST=charsel tests the functions that need no layout.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define OBJ_SIZE            756         /* (the largest of them, the base: what the verify keeps) */
#define CI_SIZE             592         /* dCharacterChangeIndicator_c */
#define CA_SIZE             624         /* dCharacterChangeSelectArrow_c */
#define CB_SIZE             756         /* dCharacterChangeSelectBase_c */
#define CN_SIZE             696         /* dCharacterChangeSelectContents_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define CI_LAYOUT           112         /* m2d::EmbedLayout_c (the indicator's) */
#define CA_LAYOUT           112         /* m2d::EmbedLayout_c (the arrow's) */
#define CN_LAYOUT           112         /* m2d::EmbedLayout_c (the contents') */
#define CB_LAYOUT           144         /* m2d::EmbedLayout_c (the base's) */
#define CA_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define CA_STATE_MGR        544         /* its dStateMgr_c */
#define CB_STATE            552         /* the state machine (as CA_STATE) */
#define CB_STATE_MGR        576         /* its dStateMgr_c */
#define CN_STATE            524         /* the state machine (as CA_STATE) */
#define CN_STATE_MGR        548         /* its dStateMgr_c */
#define CB_PLAYER           732         /* the player (the parameter's low 4 bits, by use) */
/* the constants (r2), addresses and fields the bodies use */
#define CB_SID_MOVEANIMESTARTWAIT 0x80990BC0u /* CB StateID_MoveAnimeStartWait (sFStateID_c, its static init) */
#define CB_SID_HITANIMEENDWAIT 0x80990C40u /* CB StateID_HitAnimeEndWait (sFStateID_c, its static init) */
#define CA_LYT_TABLES       0x80933CB0u /* the arrow layout's index tables (rodata, by use) */
#define CA_PROFILE          0x8093E458u /* the profile CHARACTER_CHANGE_SELECT_ARROW, the unit's data after it (the StateIDs' names and member pointers) */
#define CA_SID_EXITANIMEENDWAIT 0x80990940u /* CA StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define CA_SID_EXITWAIT     0x809908C0u /* CA StateID_ExitWait (sFStateID_c, its static init) */
#define CA_SID_HITANIMEENDWAIT 0x80990900u /* CA StateID_HitAnimeEndWait (sFStateID_c, its static init) */
#define CA_SID_ONSTAGEWAIT  0x80990840u /* CA StateID_OnStageWait (sFStateID_c, its static init) */
#define CA_STATE_FCT_VT     0x8093E648u /* sFStateFct_c<arrow>'s vtable */
#define CA_STATE_ID_VT      0x8093E8C0u /* sFStateID_c<arrow>'s vtable */
#define CA_STATE_MGR_VT     0x8093E618u /* dStateMgr_c<arrow>'s vtable */
#define CA_STATE_VT         0x8093E660u /* sFState_c<arrow>'s vtable */
#define CA_STATIC           0x80990830u /* the arrow unit's static object (its StateIDs follow) */
#define CA_VTABLE           0x8093E598u /* dCharacterChangeSelectArrow_c's vtable */
#define CA_VTABLE2          0x8093E5E8u /* the arrow's second vtable (its dStateMgr_c forwarders) */
#define CB_LYT_TABLES       0x80933CE8u /* the base layout's index tables (rodata, by use) */
#define CB_NOOP_CTOR        0x8076F520u /* cb_noop0 (an empty constructor for __construct_array) */
#define CB_PROFILE          0x8093E8F8u /* the profile CHARACTER_CHANGE_SELECT_BASE, the unit's data after it */
#define CB_SID_ARROWDISPWAIT 0x80990B40u /* CB StateID_ArrowDispWait (sFStateID_c, its static init) */
#define CB_SID_BUTTONEXITANIMEENDWAIT 0x80990AC0u /* CB StateID_ButtonExitAnimeEndWait (sFStateID_c, its static init) */
#define CB_SID_BUTTONONSTAGEANIMEENDWAIT 0x80990B00u /* CB StateID_ButtonOnStageAnimeEndWait (sFStateID_c, its static init) */
#define CB_SID_CONNECTCUTENTERWAITWINDOWONS 0x80990E00u /* CB StateID_ConnectCutEnterWaitWindowOnStageAnimeEndWa (sFStateID_c, its static init) */
#define CB_SID_CONNECTWAIT  0x80990A40u /* CB StateID_ConnectWait (sFStateID_c, its static init) */
#define CB_SID_EXITANIMEENDFORPLAYERONSTAGE 0x80990CC0u /* CB StateID_ExitAnimeEndForPlayerOnStageWait (sFStateID_c, its static init) */
#define CB_SID_EXITANIMEENDWAIT 0x80990E40u /* CB StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define CB_SID_HITAFTEREXITWAIT 0x80990C80u /* CB StateID_HitAfterExitWait (sFStateID_c, its static init) */
#define CB_SID_INITIAL      0x80990980u /* CB StateID_initial (sFStateID_c, its static init) */
#define CB_SID_MOVEANIMEENDWAIT 0x80990C00u /* CB StateID_MoveAnimeEndWait (sFStateID_c, its static init) */
#define CB_SID_ONSTAGEANIMEENDWAIT 0x80990A00u /* CB StateID_OnStageAnimeEndWait (sFStateID_c, its static init) */
#define CB_SID_ONSTAGEWAIT  0x809909C0u /* CB StateID_OnStageWait (sFStateID_c, its static init) */
#define CB_SID_PLAYERDISP   0x80990D40u /* CB StateID_PlayerDisp (sFStateID_c, its static init) */
#define CB_SID_PLAYEREXITENDCLEARWAKU 0x80990DC0u /* CB StateID_PlayerExitEndClearWaKu (sFStateID_c, its static init) */
#define CB_SID_PLAYEREXITWAIT 0x80990D80u /* CB StateID_PlayerExitWait (sFStateID_c, its static init) */
#define CB_SID_PLAYERONSTAGEWAIT 0x80990D00u /* CB StateID_PlayerOnStageWait (sFStateID_c, its static init) */
#define CB_SID_SELECTSTARTWAIT 0x80990A80u /* CB StateID_SelectStartWait (sFStateID_c, its static init) */
#define CB_SID_SELECTWAIT   0x80990B80u /* CB StateID_SelectWait (sFStateID_c, its static init) */
#define CB_STATE_FCT_VT     0x8093EB70u /* sFStateFct_c<base>'s vtable */
#define CB_STATE_ID_VT      0x8093F388u /* sFStateID_c<base>'s vtable */
#define CB_STATE_MGR_VT     0x8093EB40u /* dStateMgr_c<base>'s vtable */
#define CB_STATE_VT         0x8093EB88u /* sFState_c<base>'s vtable */
#define CB_STATIC           0x80990970u /* the base unit's static object */
#define CB_TABLE_CD0        0x80933CD0u /* (rodata: 0, 1, 3, 2, by use) */
#define CB_VTABLE           0x8093EAC0u /* dCharacterChangeSelectBase_c's vtable */
#define CB_VTABLE2          0x8093EB10u /* the base's second vtable */
#define CI_LYT_TABLES       0x80933C98u /* the layout's group / animation index tables (rodata, by use) */
#define CI_LYT_TABLES2      0x80933CA4u /* (rodata, by use) */
#define CI_PROFILE          0x8093E290u /* the profile CHARACTER_CHANGE_INDICATOR (its build first), the unit's data after it */
#define CI_VTABLE           0x8093E408u /* dCharacterChangeIndicator_c's vtable */
#define CN_LYT_TABLES       0x80933D70u /* the contents layout's index tables (rodata, by use) */
#define CN_NUM_DIGITS       0x8093F530u /* three words of 2: the numbers' digit counts (by use) */
#define CN_NUM_DIGITS_B     0x8093F534u /* (by use) */
#define CN_NUM_DIGITS_C     0x8093F538u /* (by use) */
#define CN_PROFILE          0x8093F3C0u /* the profile CHARACTER_CHANGE_SELECT_CONTENTS, the unit's data after it */
#define CN_SID_ANIMEWAIT    0x80990EC8u /* CN StateID_AnimeWait (sFStateID_c, its static init) */
#define CN_SID_HITANIMEENDWAIT 0x80990F08u /* CN StateID_HitAnimeEndWait (sFStateID_c, its static init) */
#define CN_SID_ONSTAGEWAIT  0x80990E88u /* CN StateID_OnStageWait (sFStateID_c, its static init) */
#define CN_STATE_FCT_VT     0x8093F5F0u /* sFStateFct_c<contents>'s vtable */
#define CN_STATE_ID_VT      0x8093F7B4u /* sFStateID_c<contents>'s vtable */
#define CN_STATE_MGR_VT     0x8093F5C0u /* dStateMgr_c<contents>'s vtable */
#define CN_STATE_VT         0x8093F608u /* sFState_c<contents>'s vtable */
#define CN_STATIC           0x80990E78u /* the contents unit's static object */
#define CN_VTABLE           0x8093F540u /* dCharacterChangeSelectContents_c's vtable */
#define CN_VTABLE2          0x8093F590u /* the contents' second vtable */
#define CONNECT_SID_SETUP   0x80371870u /* dRemoconMng_c::dConnect_c::StateID_Setup (as rt_gamesetup.c names it) */
#define F_0                 0x80933C90u /* 0f */
#define F_0_01              0x80933D6Cu /* 0.01f */
#define F_0_1               0x80933CE4u /* 0.1f */
#define F_0_3CE0            0x80933CE0u /* 0f */
#define F_0_3D68            0x80933D68u /* 0f */
#define F_1                 0x80933C94u /* 1f */
#define F_1_3D60            0x80933D60u /* 1f */
#define F_M70               0x809352C0u /* -70f */
#define MVEC3_DTOR          0x8076F390u /* mVec3_c::~mVec3_c, this unit's copy (a destructor pointer for __construct_array) */
#define NOW_SCENE           0x80428732u /* u16 dScene_c::m_nowScene */
#define PY_PLAYER_TYPE      0x80354E60u /* daPyMng_c::mPlayerType[4] */
#define REMOCON_MNG_P       0x8042A028u /* dRemoconMng_c::m_instance */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable */
#define VIDEO_P             0x8042A480u /* mVideo::m_video */
#define WARN_CHECK          0x8042A2DCu /* dWarningManager_c::m_WarningCheck */
#define WARN_CREATED        0x8042A2DDu /* dWarningManager_c::m_Created */
#define PAD_CORES           0x80377C88u /* (by use: the four controllers' objects, as the states read them) */

/* 0x8076D8C0: the profile's build (CHARACTER_CHANGE_INDICATOR): new dCharacterChangeIndicator_c */
static void ci_build(GM_CTX) {
    I2_FN(0x8076D8C0u);
    R(3) = 592;
    BL(0x8076D8D4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8076D8E0u, hle_fn_2_140);
    }
}

/* 0x8076D8F0: dCharacterChangeIndicator_c::dCharacterChangeIndicator_c (by use: the build's constructor - the vtable 0x8093E408) */
static void ci_ctor(GM_CTX) {
    I2_FN(0x8076D8F0u);
    NV_R(31, R(3));
    BL(0x8076D908u, hle___ct__7dBase_cFv);
    R(3) = R(31) + CI_LAYOUT;
    R(4) = CI_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x8076D91Cu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 568, (uint8_t)R(0));
    R(3) = R(31);
}

/* 0x8076D940: dCharacterChangeIndicator_c::dtor (vtable 0x8093E408 + 0x48) */
static void ci_dtor(GM_CTX) {
    I2_FN(0x8076D940u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 112;
        BL(0x8076D970u, hle___dt__Q23m2d13EmbedLayout_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8076D97Cu, hle___dt__7dBase_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8076D98Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8076D9B0: dCharacterChangeIndicator_c::create (vtable 0x8093E408 + 0x8) */
static void ci_create(GM_CTX) {
    I2_FN(0x8076D9B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 568);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8076D9DCu, hle_fn_2_310);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80930000u;
    R(6) = 0;
    LFS(1, F_0);
    R(3) = 1;
    R(5) = 3;
    R(0) = 133;
    gm_set_u8(R(31) + 568, (uint8_t)R(3));
    R(4) = 0x80930000u;
    R(7) = gm_u32(R(31) + 520);
    R(3) = R(31) + CI_LAYOUT;
    gm_set_u8(R(31) + 569, (uint8_t)R(6));
    LFS(0, F_1);
    gm_set_u8(R(31) + 570, (uint8_t)R(6));
    gm_set_u32(R(31) + 584, R(5));
    gm_set_u32(R(31) + 588, R(6));
    gm_set_u32(R(31) + 572, R(6));
    STFS(R(31) + 564, 1);
    gm_set_u8(R(31) + 124, (uint8_t)R(0));
    R(0) = gm_u8(R(7) + 187);
    STFS(sp + 8, 0);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(7) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 520);
    STFS(sp + 12, 0);
    STFS(R(4) + 68, 0);
    STFS(R(4) + 72, 0);
    R(12) = gm_u32(R(31) + 120);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8076DA68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 524);
    R(3) = 1;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 528);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 532);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 536);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x8076DAC0: the layout: its animations, groups, pictures and text boxes (EmbedLayout_c, the name tables at 0x80933C98) (by use) */
static void ci_initLayout(GM_CTX) {
    I2_FN(0x8076DAC0u);
    NV_R(31, CI_PROFILE);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 244);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 120);
        R(4) = R(31) + 336;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        R(3) = R(3) + 112;
        { ctx->lr = 0x8076DB10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + CI_LAYOUT;
        R(4) = R(31) + 112;
        R(5) = 2;
        BL(0x8076DB20u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + CI_LAYOUT;
        R(4) = R(31) + 144;
        R(6) = 3;
        R(5) = CI_LYT_TABLES;
        BL(0x8076DB38u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + CI_LAYOUT;
        BL(0x8076DB40u, hle_CBGetBytesAvailableForRead);
        gm_set_u32(R(30) + 520, R(3));
        R(3) = R(30) + CI_LAYOUT;
        R(4) = R(31) + 240;
        R(5) = R(30) + 524;
        R(6) = 6;
        BL(0x8076DB58u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + CI_LAYOUT;
        R(4) = R(31) + 320;
        R(5) = R(30) + 548;
        R(6) = 4;
        BL(0x8076DB6Cu, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = 1;
    }
}

/* 0x8076DB90: dCharacterChangeIndicator_c::preExecute (vtable 0x8093E408 + 0x24) */
static void ci_preExecute(GM_CTX) {
    I2_FN(0x8076DB90u);
    BL(0x8076DBA0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8076DBB4u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8076DBD0: _Z20CheckIfWeCantDoStuffv (the symbol's name) */
static void ci_CheckIfWeCantDoStuff(GM_CTX) {
    R(4) = 0x80430000u;
    R(3) = 0;
    R(0) = gm_u8(WARN_CREATED);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = 0x80430000u;
    R(0) = gm_u8(WARN_CHECK);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = 1;
}

/* 0x8076DC00: dCharacterChangeIndicator_c::execute (vtable 0x8093E408 + 0x20) */
static void ci_execute(GM_CTX) {
    I2_FN(0x8076DC00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 568);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 569);
        if (CMPS(R(0), 0) != 0) {
            BL(0x8076DC30u, hle_fn_2_510);
            R(3) = R(31) + CI_LAYOUT;
            BL(0x8076DC38u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + CI_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8076DC4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8076DC70: dCharacterChangeIndicator_c::draw (vtable 0x8093E408 + 0x2C) */
static void ci_draw(GM_CTX) {
    I2_FN(0x8076DC70u);
    R(0) = gm_u8(R(3) + 568);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 569);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x8076DC9Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x8076DCB0: dCharacterChangeIndicator_c::doDelete (vtable 0x8093E408 + 0x14) */
static void ci_doDelete(GM_CTX) {
    R(3) = R(3) + CI_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8076DCC0: probably each frame (execute): the indicator's message (dMessage_c into its text box) and its animations by the state (by use) */
static void ci_update(GM_CTX) {
    I2_FN(0x8076DCC0u);
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 588);
    R(0) = gm_u32(R(3) + 584);
    NV_R(28, gm_u32(REMOCON_MNG_P));
    if (CMPS(R(0), R(5)) == 0) {
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(0) = gm_u32(R(3) + 572);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(28) + R(0);
        R(3) = gm_u32(R(3) + 4);
        { uint32_t ea_ = R(3) + 92; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8076DD20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = CONNECT_SID_SETUP;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8076DD38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            return;
        }
        R(0) = gm_u8(R(30) + 570);
        if (CMPS(R(0), 0) == 0) {
            return;
        }
        R(3) = R(30) + CI_LAYOUT;
        R(4) = 0;
        R(5) = 0;
        BL(0x8076DD5Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        R(0) = 0;
        gm_set_u8(R(30) + 570, (uint8_t)R(0));
        gm_set_u32(R(30) + 572, R(0));
        return;
    }
    if (CMPS(R(5), 3) == 0) {
        return;
    }
    BL(0x8076DD78u, hle_getMesRes__10dMessage_cFv);
    R(0) = gm_u32(R(30) + 588);
    NV_R(31, R(3));
    gm_set_u32(R(30) + 584, R(0));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = gm_u32(R(30) + 548);
    NV_R(29, CI_LYT_TABLES2);
    R(4) = R(31);
    R(6) = gm_u32(R(29) + R(0));
    R(5) = 2;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8076DDACu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(0) = gm_u32(R(30) + 584);
    R(4) = R(31);
    R(3) = gm_u32(R(30) + 552);
    R(5) = 2;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(7) = 0;
    R(6) = gm_u32(R(29) + R(0));
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8076DDD0u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = R(30) + CI_LAYOUT;
    BL(0x8076DDD8u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(0) = gm_u32(R(30) + 584);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(30) + CI_LAYOUT;
        R(4) = 0;
        R(5) = 0;
        BL(0x8076DDF4u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = R(30) + CI_LAYOUT;
        R(4) = 2;
        BL(0x8076DE00u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        R(0) = 0;
        gm_set_u8(R(30) + 570, (uint8_t)R(0));
        NV_R(28, 13);
    } else {
        R(3) = R(30) + CI_LAYOUT;
        R(4) = 1;
        R(5) = 0;
        BL(0x8076DE20u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = gm_u32(R(30) + 572);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_1 = 0;
        int skip_2 = 0;
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 584);
            if (CMPS(R(0), 2) != 0) {
                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(3) = R(28) + R(0);
                R(3) = gm_u32(R(3) + 4);
                { uint32_t ea_ = R(3) + 92; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x8076DE54u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = CONNECT_SID_SETUP;
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                { ctx->lr = 0x8076DE6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) == 0) {
                    skip_1 = 1;
                }
            }
            if (!skip_1) {
                R(3) = R(30) + CI_LAYOUT;
                R(4) = 0;
                BL(0x8076DE80u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
                NV_R(29, gm_u32(R(30) + 500));
                LFS(1, R(30) + 564);
                R(3) = gm_u32(R(29) + 0);
                BL(0x8076DE90u, hle_fn_801637D0);
                R(3) = R(29);
                BL(0x8076DE98u, hle_fn_801644D0);
                R(0) = 1;
                gm_set_u8(R(30) + 570, (uint8_t)R(0));
                skip_2 = 1;
            }
        }
        if (!skip_2) {
            R(3) = R(30) + CI_LAYOUT;
            R(4) = 0;
            R(5) = 0;
            BL(0x8076DEB4u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
            R(0) = 0;
            gm_set_u8(R(30) + 570, (uint8_t)R(0));
        }
        NV_R(28, 10);
    }
    R(3) = gm_u32(R(30) + 556);
    R(4) = R(31);
    R(6) = R(28);
    R(5) = 2;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8076DEDCu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(30) + 560);
    R(4) = R(31);
    R(6) = R(28);
    R(5) = 2;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8076DEF8u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
}

/* 0x8076DF20: the profile's build (CHARACTER_CHANGE_SELECT_ARROW): new dCharacterChangeSelectArrow_c */
static void ca_build(GM_CTX) {
    I2_FN(0x8076DF20u);
    R(3) = 624;
    BL(0x8076DF34u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8076DF40u, hle_fn_2_7A0);
    }
}

/* 0x8076DF50: dCharacterChangeSelectArrow_c::dCharacterChangeSelectArrow_c (by use: the build's constructor - the vtable 0x8093E598) */
static void ca_ctor(GM_CTX) {
    I2_FN(0x8076DF50u);
    NV_R(30, R(3));
    BL(0x8076DF6Cu, hle___ct__7dBase_cFv);
    R(3) = R(30) + CA_LAYOUT;
    R(4) = CA_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x8076DF80u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = CA_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = CA_STATE_FCT_VT;
    R(7) = CA_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + CA_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + CA_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = CA_SID_ONSTAGEWAIT;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x8076DFD4u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = CA_VTABLE2;
    gm_set_u32(R(30) + CA_STATE, R(3));
    R(0) = R(0) & 0xFu;
    gm_set_u8(R(30) + 616, (uint8_t)R(31));
    R(3) = R(30);
    gm_set_u32(R(30) + 604, R(0));
}

/* 0x8076E010: a state interface's destructor (this, flags; vtable 0x8093E678, nothing else in it) (by use) */
static void ca_stateIf_dtor0(GM_CTX) {
    I2_FN(0x8076E010u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8076E038u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8076E050: a state interface's destructor (this, flags; vtable 0x8093E6B8) (by use) */
static void ca_stateIf_dtor1(GM_CTX) {
    I2_FN(0x8076E050u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8076E078u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8076E090: sStateIDChk_c's destructor (this, flags; vtable 0x8093E6A8) (by use) */
static void ca_stateIdChk_dtor(GM_CTX) {
    I2_FN(0x8076E090u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8076E0B8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8076E0D0: a state interface's destructor (this, flags; vtable 0x8093E6C8) (by use) */
static void ca_stateIf_dtor2(GM_CTX) {
    I2_FN(0x8076E0D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8076E0F8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8076E110: a state interface's destructor (this, flags; vtable 0x8093E6E0) (by use) */
static void ca_stateIf_dtor3(GM_CTX) {
    I2_FN(0x8076E110u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8076E138u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8076E150: sFState_c<dCharacterChangeSelectArrow_c>'s destructor (this, flags; vtable 0x8093E660) (by use) */
static void ca_state_dtor(GM_CTX) {
    I2_FN(0x8076E150u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8076E178u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8076E190: sFStateFct_c<dCharacterChangeSelectArrow_c>'s destructor (this, flags; vtable 0x8093E648) (by use) */
static void ca_stateFct_dtor(GM_CTX) {
    I2_FN(0x8076E190u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8076E1B8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8076E1D0: dStateMgr_c<dCharacterChangeSelectArrow_c>'s destructor (this, flags; vtable 0x8093E618): its dStateMgrBase_c (+ 24) (by use) */
static void ca_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8076E1D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8076E204u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8076E214u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8076E230: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void ca_sw_dtor(GM_CTX) {
    I2_FN(0x8076E230u);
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
            BL(0x8076E268u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8076E278u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x8076E2A0: dCharacterChangeSelectArrow_c::dtor (vtable 0x8093E598 + 0x48) */
static void ca_dtor(GM_CTX) {
    I2_FN(0x8076E2A0u);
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
                BL(0x8076E2E0u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + CA_LAYOUT;
    R(4) = -1;
    BL(0x8076E2ECu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8076E2F8u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8076E308u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8076E330: dCharacterChangeSelectArrow_c::create (vtable 0x8093E598 + 0x8) */
static void ca_create(GM_CTX) {
    I2_FN(0x8076E330u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 616);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8076E35Cu, hle_fn_2_C50);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(6) = 0;
    R(3) = 1;
    R(0) = 134;
    gm_set_u8(R(31) + 616, (uint8_t)R(3));
    R(3) = R(31) + CA_LAYOUT;
    R(4) = 4;
    gm_set_u8(R(31) + 617, (uint8_t)R(6));
    R(5) = 0;
    gm_set_u8(R(31) + 618, (uint8_t)R(6));
    gm_set_u8(R(31) + 619, (uint8_t)R(6));
    gm_set_u8(R(31) + 620, (uint8_t)R(6));
    gm_set_u8(R(31) + 124, (uint8_t)R(0));
    BL(0x8076E3A0u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + CA_LAYOUT;
    R(4) = 5;
    R(5) = 0;
    BL(0x8076E3B0u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + CA_LAYOUT;
    BL(0x8076E3B8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + 120);
    R(3) = R(31) + CA_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8076E3CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 580);
    R(3) = 1;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x8076E400: the layout: its animations, groups and pictures (EmbedLayout_c, the name tables at 0x80933CB0) (by use) */
static void ca_initLayout(GM_CTX) {
    I2_FN(0x8076E400u);
    NV_R(31, CA_PROFILE);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 244);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 120);
        R(4) = R(31) + 288;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        R(3) = R(3) + 112;
        { ctx->lr = 0x8076E450u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + CA_LAYOUT;
        R(4) = R(31) + 184;
        R(5) = 4;
        BL(0x8076E460u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + CA_LAYOUT;
        R(4) = R(31) + 224;
        R(6) = 8;
        R(5) = CA_LYT_TABLES;
        BL(0x8076E478u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + CA_LAYOUT;
        BL(0x8076E480u, hle_CBGetBytesAvailableForRead);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + CA_LAYOUT;
        R(4) = R(31) + 280;
        R(5) = R(30) + 584;
        R(6) = 2;
        BL(0x8076E498u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = 1;
    }
}

/* 0x8076E4C0: dCharacterChangeSelectArrow_c::preExecute (vtable 0x8093E598 + 0x24) */
static void ca_preExecute(GM_CTX) {
    I2_FN(0x8076E4C0u);
    BL(0x8076E4D0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8076E4E4u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8076E500: dCharacterChangeSelectArrow_c::execute (vtable 0x8093E598 + 0x20) */
static void ca_execute(GM_CTX) {
    I2_FN(0x8076E500u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 620);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = CA_SID_ONSTAGEWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8076E538u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u8(R(31) + 617, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 616);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 617);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + CA_STATE);
            R(3) = R(31) + CA_STATE;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8076E56Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + CA_LAYOUT;
            BL(0x8076E574u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + CA_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8076E588u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8076E5A0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093E598 + 0x68) */
static void ca_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8076E5B0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093E598 + 0x60) */
static void ca_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8076E5C0: dCharacterChangeSelectArrow_c::draw (vtable 0x8093E598 + 0x2C) */
static void ca_draw(GM_CTX) {
    I2_FN(0x8076E5C0u);
    R(0) = gm_u8(R(3) + 616);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 617);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x8076E5ECu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x8076E600: dCharacterChangeSelectArrow_c::doDelete (vtable 0x8093E598 + 0x14) */
static void ca_doDelete(GM_CTX) {
    R(3) = R(3) + CA_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8076E610: dCharacterChangeSelectArrow_c::initializeState_OnStageWait (its StateID's, sinit) */
static void ca_initializeState_OnStageWait(GM_CTX) {
    R(6) = gm_u32(R(3) + 580);
    R(4) = 1;
    R(0) = 0;
    R(5) = gm_u8(R(6) + 187);
    R(5) = R(5) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(5));
    gm_set_u32(R(3) + 592, R(4));
    gm_set_u32(R(3) + 596, R(4));
    gm_set_u8(R(3) + 620, (uint8_t)R(0));
}

/* ---- the addresses the functions below use (names from the symbols; constants by value) */
#define DGAMEKEY_C_M_INSTANCE       0x80429F50u /* m_instance__10dGameKey_c */
#define D_80933D00                  0x80933D00u /* (data, by use) */
#define D_80933D10                  0x80933D10u /* (data, by use) */
#define D_80933D20                  0x80933D20u /* (data, by use) */
#define D_80933D30                  0x80933D30u /* (data, by use) */
#define D_80933D40                  0x80933D40u /* (data, by use) */
#define D_80990880                  0x80990880u /* (data, by use) */
#define SNDSCENEMGR_SINSTANCE       0x8042A4A8u /* sInstance__11SndSceneMgr */

/* 0x8076E640: dCharacterChangeSelectArrow_c::executeState_OnStageWait (its StateID's, sinit) */
static void ccsa_executeState_OnStageWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 612);
    if (CMPS(R(0), 1) == 0) {
        R(4) = 1;
        R(0) = 0;
        gm_set_u32(R(3) + 596, R(4));
        R(4) = gm_u32(R(3) + 584);
        gm_set_u32(R(3) + 592, R(0));
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, R(0));
    }
    R(0) = gm_u32(R(3) + 612);
    if (CMPS(R(0), 3) == 0) {
        R(4) = 0;
        R(0) = 1;
        gm_set_u32(R(3) + 596, R(4));
        R(4) = gm_u32(R(3) + 588);
        gm_set_u32(R(3) + 592, R(0));
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, R(0));
    }
    R(0) = gm_u32(R(3) + 612);
    gm_set_u32(R(3) + 608, R(0));
    R(4) = D_80990880;
    { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8076E6C0: dCharacterChangeSelectArrow_c::finalizeState_OnStageWait (its StateID's, sinit) */
static void ca_finalizeState_OnStageWait(GM_CTX) {
    return;
}

/* 0x8076E6D0: dCharacterChangeSelectArrow_c::initializeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void ca_initializeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x8076E6D0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 592);
    if (CMPS(R(0), 1) == 0) {
        R(4) = 0;
        R(5) = 0;
        R(3) = R(3) + 112;
        BL(0x8076E700u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = gm_u32(R(31) + 584);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    } else {
        if (CMPS(R(0), 3) == 0) {
            R(4) = 6;
            R(5) = 0;
            R(3) = R(3) + 112;
            BL(0x8076E730u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        }
    }
    R(0) = gm_u32(R(31) + 596);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31) + CA_LAYOUT;
        R(4) = 1;
        R(5) = 0;
        BL(0x8076E74Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(3) = gm_u32(R(31) + 588);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
    } else {
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(31) + CA_LAYOUT;
            R(4) = 7;
            R(5) = 0;
            BL(0x8076E77Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        }
    }
    R(4) = gm_u32(R(31) + 580);
    R(0) = 1;
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    R(3) = R(3) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(3));
    gm_set_u8(R(31) + 618, (uint8_t)R(0));
}

/* 0x8076E7B0: dCharacterChangeSelectArrow_c::executeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void ca_executeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x8076E7B0u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + CA_LAYOUT;
    BL(0x8076E7D0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + CA_LAYOUT;
        R(4) = 1;
        BL(0x8076E7E4u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31) + CA_LAYOUT;
            R(4) = 6;
            BL(0x8076E7FCu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31) + CA_LAYOUT;
                R(4) = 7;
                BL(0x8076E810u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(31) + CA_STATE);
                    R(3) = R(31) + CA_STATE;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = CA_SID_EXITWAIT;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8076E838u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x8076E850: dCharacterChangeSelectArrow_c::finalizeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void ca_finalizeState_OnStageAnimeEndWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 592);
    R(6) = 2;
    R(5) = 0;
    if (CMPS(R(0), 1) == 0) {
        gm_set_u32(R(3) + 592, R(6));
    }
    R(0) = gm_u32(R(3) + 592);
    if (CMPS(R(0), 3) == 0) {
        gm_set_u32(R(3) + 592, R(5));
        R(4) = gm_u32(R(3) + 584);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    }
    R(0) = gm_u32(R(3) + 596);
    if (CMPS(R(0), 1) == 0) {
        gm_set_u32(R(3) + 596, R(6));
    }
    R(0) = gm_u32(R(3) + 596);
    if (CMPS(R(0), 3) == 0) {
        gm_set_u32(R(3) + 596, R(5));
        R(4) = gm_u32(R(3) + 588);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
    }
    R(0) = 0;
    gm_set_u8(R(3) + 618, (uint8_t)R(0));
    gm_set_u8(R(3) + 619, (uint8_t)R(0));
}

/* 0x8076E8D0: dCharacterChangeSelectArrow_c::initializeState_ExitWait (its StateID's, sinit) */
static void ca_initializeState_ExitWait(GM_CTX) {
    I2_FN(0x8076E8D0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 592);
    if (CMPS(R(0), 2) == 0) {
        R(4) = 2;
        R(3) = R(3) + 112;
        BL(0x8076E8FCu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    }
    R(0) = gm_u32(R(31) + 596);
    if (CMPS(R(0), 2) == 0) {
        R(3) = R(31) + CA_LAYOUT;
        R(4) = 3;
        BL(0x8076E914u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    }
}

/* 0x8076E930: dCharacterChangeSelectArrow_c::executeState_ExitWait (its StateID's, sinit) */
static void ca_executeState_ExitWait(GM_CTX) {
    I2_FN(0x8076E930u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 619);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 112;
        BL(0x8076E958u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + CA_STATE);
        R(3) = R(31) + CA_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CA_SID_EXITANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8076E974u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u32(R(3) + 600);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = CA_SID_HITANIMEENDWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8076E99Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8076E9B0: dCharacterChangeSelectArrow_c::finalizeState_ExitWait (its StateID's, sinit) */
static void ca_finalizeState_ExitWait(GM_CTX) {
    return;
}

/* 0x8076E9C0: dCharacterChangeSelectArrow_c::initializeState_HitAnimeEndWait (its StateID's, sinit) */
static void ca_initializeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x8076E9C0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 600);
    if (CMPS(R(0), 2) == 0) {
        R(4) = 2;
        R(3) = R(3) + 112;
        BL(0x8076E9ECu, hle_fn_800C9490);
        R(3) = R(31) + CA_LAYOUT;
        R(4) = 4;
        R(5) = 0;
        BL(0x8076E9FCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = gm_u32(R(31) + 600);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31) + CA_LAYOUT;
        R(4) = 3;
        BL(0x8076EA14u, hle_fn_800C9490);
        R(3) = R(31) + CA_LAYOUT;
        R(4) = 5;
        R(5) = 0;
        BL(0x8076EA24u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = 1;
    gm_set_u8(R(31) + 618, (uint8_t)R(0));
}

/* 0x8076EA40: dCharacterChangeSelectArrow_c::executeState_HitAnimeEndWait (its StateID's, sinit) */
static void ccsa_executeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x8076EA40u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 112;
    BL(0x8076EA60u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) {
        return;
    } else {
        R(3) = gm_u32(R(31) + 612);
        R(0) = gm_u32(R(31) + 608);
        if (CMPS(R(0), R(3)) != 0) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
            gm_set_u32(R(31) + 608, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 596);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = 1;
                    gm_set_u32(R(31) + 596, R(0));
                    R(3) = R(31) + 520;
                    R(12) = gm_u32(R(31) + 520);
                    R(4) = D_80990880;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8076EAF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            } else {
                R(0) = gm_u32(R(31) + 592);
                if (CMPS(R(0), 2) == 0) {
                    R(3) = R(31) + 112;
                    R(4) = 2;
                    BL(0x8076EA9Cu, hle_fn_800C9490);
                    R(0) = 3;
                    gm_set_u32(R(31) + 592, R(0));
                    R(3) = R(31) + 520;
                    R(12) = gm_u32(R(31) + 520);
                    R(4) = D_80990880;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8076EAC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
            if (CMPS(R(3), 3) != 0) {
                R(0) = gm_u32(R(31) + 592);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = 1;
                    gm_set_u32(R(31) + 592, R(0));
                    R(3) = R(31) + 520;
                    R(12) = gm_u32(R(31) + 520);
                    R(4) = D_80990880;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8076EB70u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            } else {
                R(0) = gm_u32(R(31) + 596);
                if (CMPS(R(0), 2) == 0) {
                    R(3) = R(31) + 112;
                    R(4) = 3;
                    BL(0x8076EB18u, hle_fn_800C9490);
                    R(0) = 3;
                    gm_set_u32(R(31) + 596, R(0));
                    R(3) = R(31) + 520;
                    R(12) = gm_u32(R(31) + 520);
                    R(4) = D_80990880;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8076EB3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
        }
        R(12) = gm_u32(R(31) + 520);
        R(3) = R(31) + 520;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CA_SID_EXITWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8076EB90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
}

/* 0x8076EBB0: dCharacterChangeSelectArrow_c::finalizeState_HitAnimeEndWait (its StateID's, sinit) */
static void ca_finalizeState_HitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 600, R(0));
    gm_set_u8(R(3) + 618, (uint8_t)R(0));
}

/* 0x8076EBC0: dCharacterChangeSelectArrow_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ca_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8076EBC0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 592);
    if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u32(R(3) + 608);
        R(4) = 3;
        gm_set_u32(R(3) + 592, R(4));
        if (CMPS(R(0), 3) < 0) {
            R(4) = 7;
            R(5) = 0;
            R(3) = R(3) + 112;
            BL(0x8076EC04u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        }
    }
    R(0) = gm_u32(R(31) + 596);
    if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u32(R(31) + 608);
        R(3) = 3;
        gm_set_u32(R(31) + 596, R(3));
        if (CMPS(R(0), 1) > 0) {
            R(3) = R(31) + CA_LAYOUT;
            R(4) = 6;
            R(5) = 0;
            BL(0x8076EC34u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        }
    }
    R(0) = 1;
    gm_set_u8(R(31) + 618, (uint8_t)R(0));
}

/* 0x8076EC50: dCharacterChangeSelectArrow_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ca_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8076EC50u);
    NV_R(31, R(3));
    R(3) = R(3) + CA_LAYOUT;
    BL(0x8076EC6Cu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + CA_STATE);
        R(3) = R(31) + CA_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CA_SID_ONSTAGEWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8076EC90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8076ECB0: dCharacterChangeSelectArrow_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void ca_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 618, (uint8_t)R(0));
    gm_set_u8(R(3) + 617, (uint8_t)R(0));
}

/* 0x8076ECC0: sStateIDChk_c::isNormalID: 1 (by use) */
static void ca_stateIdChk_isNormalID(GM_CTX) {
    R(3) = 1;
}

/* 0x8076ECD0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (sStateIDIf_c::isNull) (by use) */
static void ca_stateFct_build(GM_CTX) {
    I2_FN(0x8076ECD0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8076ED00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8076ED30: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void ca_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8076ED40: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4; the ID's vtable + 40) (by use) */
static void ca_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8076ED60: sFState_c::execute: .. executeState (the ID's vtable + 44) (by use) */
static void ca_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8076ED80: sFState_c::finalize: .. finalizeState (the ID's vtable + 48) (by use) */
static void ca_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8076EDA0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder) */
static void ca_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8076EDB0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093E598 + 0x64) */
static void ca_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8076EDC0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093E598 + 0x6C) */
static void ca_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8076EDD0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093E598 + 0x70) */
static void ca_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8076EDE0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093E598 + 0x74) */
static void ca_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8076EDF0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093E598 + 0x78) */
static void ca_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8076EE00: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093E598 + 0x7C) */
static void ca_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8076EEA0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ca_sinit(GM_CTX) {
    I2_FN(0x8076EEA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    NV_R(29, CA_PROFILE);
    R(3) = R(29) + 672;
    NV_R(27, gm_u32(R(29) + 672));
    R(6) = R(29) + 684;
    R(5) = R(29) + 696;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, CA_STATIC);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 852;
    R(10) = gm_u32(R(29) + 684);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 696);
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
    BL(0x8076EF24u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, CA_STATE_ID_VT);
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80770000u);
    R(11) = gm_u32(sp + 184);
    R(4) = R(31) - 3424;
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
    BL(0x8076EF8Cu, __register_global_object_8076D820);
    R(3) = R(29) + 708;
    R(6) = R(29) + 720;
    R(5) = R(29) + 732;
    NV_R(27, gm_u32(R(29) + 708));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 904;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 720);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 732);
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
    BL(0x8076EFECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 3424;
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
    BL(0x8076F048u, __register_global_object_8076D820);
    R(3) = R(29) + 744;
    R(6) = R(29) + 756;
    R(5) = R(29) + 768;
    NV_R(27, gm_u32(R(29) + 744));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 968;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 756);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 768);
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
    BL(0x8076F0A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 3424;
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
    BL(0x8076F104u, __register_global_object_8076D820);
    R(3) = R(29) + 780;
    R(6) = R(29) + 792;
    R(5) = R(29) + 804;
    NV_R(27, gm_u32(R(29) + 780));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1016;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 792);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 804);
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
    BL(0x8076F164u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 3424;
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
    BL(0x8076F1C0u, __register_global_object_8076D820);
    R(3) = R(29) + 816;
    R(6) = R(29) + 828;
    R(5) = R(29) + 840;
    NV_R(27, gm_u32(R(29) + 816));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1072;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 828);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 840);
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
    BL(0x8076F220u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 3424;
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
    BL(0x8076F27Cu, __register_global_object_8076D820);
    R(11) = sp + 224;
}

/* 0x8076F390: mVec3_c::~mVec3_c (this, flags), a weak copy in this unit */
static void mVec3_dtor(GM_CTX) {
    I2_FN(0x8076F390u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8076F3B8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8076F3D0: a destructor (this, flags) that only deletes; no vtable here refers to it (by use) */
static void ca_dtorDelete(GM_CTX) {
    I2_FN(0x8076F3D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8076F3F8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8076F410: the profile's build (CHARACTER_CHANGE_SELECT_BASE): new dCharacterChangeSelectBase_c */
static void cb_build(GM_CTX) {
    I2_FN(0x8076F410u);
    R(3) = 756;
    BL(0x8076F424u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8076F430u, hle_fn_2_1C90);
    }
}

/* 0x8076F440: dCharacterChangeSelectBase_c::dCharacterChangeSelectBase_c (by use: the build's constructor - the vtable 0x8093EAC0) */
static void cb_ctor(GM_CTX) {
    I2_FN(0x8076F440u);
    NV_R(30, R(3));
    BL(0x8076F45Cu, hle___ct__7dBase_cFv);
    R(3) = R(30) + CB_LAYOUT;
    R(4) = CB_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x8076F470u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = CB_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = CB_STATE_FCT_VT;
    R(7) = CB_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + CB_STATE, R(3));
    R(5) = R(30) + 560;
    R(4) = R(30) + 556;
    R(3) = R(30) + CB_STATE_MGR;
    gm_set_u32(R(30) + 556, R(9));
    R(6) = CB_SID_INITIAL;
    gm_set_u32(R(30) + 560, R(8));
    gm_set_u32(R(30) + 564, R(7));
    gm_set_u32(R(30) + 568, R(30));
    gm_set_u32(R(30) + 572, R(31));
    BL(0x8076F4C4u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = CB_VTABLE2;
    gm_set_u32(R(30) + CB_STATE, R(3));
    R(3) = R(30) + 676;
    R(4) = CB_NOOP_CTOR;
    R(5) = MVEC3_DTOR;
    gm_set_u8(R(30) + 660, (uint8_t)R(31));
    R(6) = 12;
    R(7) = 4;
    BL(0x8076F4F4u, __construct_array_802DC9A0);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = R(30);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(30) + CB_PLAYER, R(0));
}

/* 0x8076F520: (empty; no reference to it found) (by use) */
static void cb_noop0(GM_CTX) {
    return;
}

/* 0x8076F530: sFState_c<dCharacterChangeSelectBase_c>'s destructor (this, flags; vtable 0x8093EB88) (by use) */
static void cb_state_dtor(GM_CTX) {
    I2_FN(0x8076F530u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8076F558u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8076F570: sFStateFct_c<dCharacterChangeSelectBase_c>'s destructor (this, flags; vtable 0x8093EB70) (by use) */
static void cb_stateFct_dtor(GM_CTX) {
    I2_FN(0x8076F570u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8076F598u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8076F5B0: dStateMgr_c<dCharacterChangeSelectBase_c>'s destructor (this, flags; vtable 0x8093EB40) (by use) */
static void cb_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8076F5B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8076F5E4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8076F5F4u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8076F610: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void cb_sw_dtor(GM_CTX) {
    I2_FN(0x8076F610u);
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
            BL(0x8076F648u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8076F658u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x8076F680: dCharacterChangeSelectBase_c::dtor (vtable 0x8093EAC0 + 0x48) */
static void cb_dtor(GM_CTX) {
    I2_FN(0x8076F680u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(5) = 12;
    R(4) = MVEC3_DTOR;
    R(6) = 4;
    R(3) = R(3) + 676;
    BL(0x8076F6BCu, __destroy_arr_802DCA98);
    { uint32_t a_ = R(30); R(0) = a_ + 0x228u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8076F6D8u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + CB_LAYOUT;
    R(4) = -1;
    BL(0x8076F6E4u, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8076F6F0u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8076F700u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8076F720: dCharacterChangeSelectBase_c::create (vtable 0x8093EAC0 + 0x8) */
static void cb_create(GM_CTX) {
    I2_FN(0x8076F720u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 660);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8076F750u, hle_fn_2_2070);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80930000u;
    R(5) = 0;
    LFS(1, F_0_3CE0);
    NV_R(31, 1);
    R(0) = 131;
    gm_set_u32(R(30) + 128, R(5));
    R(6) = gm_u32(R(30) + 612);
    R(4) = 0x80930000u;
    gm_set_u32(R(30) + 132, R(5));
    R(3) = R(30) + CB_LAYOUT;
    LFS(0, F_0_1);
    gm_set_u32(R(30) + 136, R(5));
    gm_set_u32(R(30) + 140, R(5));
    gm_set_u8(R(30) + 660, (uint8_t)R(31));
    gm_set_u8(R(30) + 661, (uint8_t)R(5));
    gm_set_u8(R(30) + 662, (uint8_t)R(5));
    gm_set_u8(R(30) + 667, (uint8_t)R(5));
    gm_set_u8(R(30) + 664, (uint8_t)R(5));
    gm_set_u8(R(30) + 668, (uint8_t)R(5));
    STFS(R(30) + 748, 1);
    STFS(R(30) + 752, 1);
    gm_set_u8(R(30) + 156, (uint8_t)R(0));
    R(0) = gm_u8(R(6) + 187);
    STFS(sp + 8, 0);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(30) + 616);
    STFS(sp + 12, 0);
    STFS(R(4) + 68, 0);
    STFS(R(4) + 72, 0);
    R(12) = gm_u32(R(30) + 152);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8076F7ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(30) + 612);
    R(3) = 1;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    gm_set_u32(R(30) + 736, R(31));
}

/* 0x8076F820: the layout: its animations, groups and panes (EmbedLayout_c, the name tables at 0x80933CE8) (by use) */
static void cb_initLayout(GM_CTX) {
    I2_FN(0x8076F820u);
    NV_R(31, CB_PROFILE);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 276);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 152);
        R(4) = R(31) + 416;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        R(3) = R(3) + 144;
        { ctx->lr = 0x8076F870u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + CB_LAYOUT;
        R(4) = R(31) + 236;
        R(5) = 5;
        BL(0x8076F880u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + CB_LAYOUT;
        R(4) = R(31) + 280;
        R(6) = 5;
        R(5) = CB_LYT_TABLES;
        BL(0x8076F898u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + CB_LAYOUT;
        BL(0x8076F8A0u, hle_CBGetBytesAvailableForRead);
        gm_set_u32(R(30) + 612, R(3));
        R(3) = R(30) + CB_LAYOUT;
        R(4) = R(31) + 392;
        R(5) = R(30) + 616;
        R(6) = 6;
        BL(0x8076F8B8u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = 1;
    }
}

/* 0x8076F8E0: dCharacterChangeSelectBase_c::preExecute (vtable 0x8093EAC0 + 0x24) */
static void cb_preExecute(GM_CTX) {
    I2_FN(0x8076F8E0u);
    BL(0x8076F8F0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8076F904u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8076F920: dCharacterChangeSelectBase_c::execute (vtable 0x8093EAC0 + 0x20) */
static void cb_execute(GM_CTX) {
    I2_FN(0x8076F920u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 668);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 144;
        BL(0x8076F948u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 152);
        R(3) = R(31) + CB_LAYOUT;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8076F95Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(3) + 664);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 552; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = CB_SID_INITIAL;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8076F988u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u8(R(31) + 661, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 660);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 661);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(31) + 667);
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(31) + CB_STATE);
                R(3) = R(31) + CB_STATE;
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                { ctx->lr = 0x8076F9C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = R(31) + CB_LAYOUT;
            BL(0x8076F9D0u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 152);
            R(3) = R(31) + CB_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8076F9E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x8076F9ECu, hle_fn_2_2810);
        }
    }
    R(3) = 1;
}

/* 0x8076FA10: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093EAC0 + 0x68) */
static void cb_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8076FA20: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093EAC0 + 0x60) */
static void cb_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8076FA30: dCharacterChangeSelectBase_c::draw (vtable 0x8093EAC0 + 0x2C) */
static void cb_draw(GM_CTX) {
    I2_FN(0x8076FA30u);
    R(0) = gm_u8(R(3) + 660);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 661);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 144;
            BL(0x8076FA5Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x8076FA70: dCharacterChangeSelectBase_c::doDelete (vtable 0x8093EAC0 + 0x14) */
static void cb_doDelete(GM_CTX) {
    R(3) = R(3) + CB_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8076FA80: probably the decided character (+ 728) taken out of the four players' list (+ 644: -1), its frame pane hidden, the scale (+ 748) (by use) */
static void cb_clearPlayerChar(GM_CTX) {
    R(0) = 4;
    R(7) = 0;
    R(5) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(6) = gm_u32(R(3) + 644);
        R(4) = gm_u32(R(3) + 728);
        R(0) = gm_u32(R(6) + R(5));
        if (CMPS(R(4), R(0)) == 0) {
            R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
            R(4) = -1;
            gm_set_u32(R(6) + R(0), R(4));
        } else {
            R(5) = R(5) + 4;
            R(7) = R(7) + 1;
            ctx->ctr--;
            if ((ctx->ctr != 0)) { GM_LOOP(); continue; }
        }
        R(0) = gm_u32(R(3) + 728);
        if (CMPS(R(0), 0) >= 0) {
            R(5) = gm_u32(R(3) + 124);
            R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(0) = 0;
            R(4) = R(5) + R(4);
            R(5) = gm_u32(R(4) + 524);
            R(4) = gm_u8(R(5) + 187);
            R(4) = R(4) & 0xFEu;
            gm_set_u8(R(5) + 187, (uint8_t)R(4));
            LFS(0, R(3) + 748);
            R(4) = gm_u32(R(3) + 124);
            gm_set_u32(R(4) + 588, R(0));
            STFS(R(4) + 564, 0);
        }
        R(4) = 0x80430000u;
        R(0) = ld16(base, (NOW_SCENE));
        if (CMPU(R(0), 0x3u) == 0) return;
        R(0) = -1;
        gm_set_u32(R(3) + 728, R(0));
        return;
    }
}

/* 0x8076FB20: probably the players' remotes (dRemoconMng_c): which are connected, the list + 640 / + 644 updated (by use) */
static void cb_checkRemotes(GM_CTX) {
    I2_FN(0x8076FB20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u32(R(3) + 728);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) >= 0) {
        R(3) = 0x80430000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(3) - 24536);
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 4);
        { uint32_t ea_ = R(3) + 92; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8076FB68u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = CONNECT_SID_SETUP;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8076FB80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0;
            R(11) = sp + 32;
            return;
        }
        R(0) = gm_u32(R(31) + 728);
        R(5) = 0;
        R(4) = gm_u32(R(31) + 640);
        R(3) = R(31);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(4) + R(0), R(5));
        BL(0x8076FBA4u, hle_fn_2_22D0);
        R(3) = 1;
        R(11) = sp + 32;
        return;
    }
    NV_R(26, 0);
    NV_R(27, 0);
    NV_R(28, 0x80430000u);
    NV_R(29, 0x80370000u);
    NV_R(30, 4);
    for (;;) {
        R(0) = gm_u32(R(28) - 24536);
        R(3) = R(0) + R(27);
        R(3) = gm_u32(R(3) + 4);
        { uint32_t ea_ = R(3) + 92; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8076FBDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(29) + 6256;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8076FBF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(31) + 644);
            R(4) = 0;
            R(0) = gm_u32(R(3) + 0);
            if (CMPS(R(26), R(0)) != 0) {
                R(0) = gm_u32(R(3) + 4);
                R(4) = 1;
                if (CMPS(R(26), R(0)) != 0) {
                    R(0) = gm_u32(R(3) + 8);
                    R(4) = 2;
                    if (CMPS(R(26), R(0)) != 0) {
                        R(0) = gm_u32(R(3) + 12);
                        R(4) = 3;
                        if (CMPS(R(26), R(0)) != 0) {
                            R(4) = 4;
                        }
                    }
                }
            }
            if (CMPS(R(4), 4) >= 0) {
                R(5) = 0;
                R(3) = 0;
                ctx->ctr = R(30);
                for (;;) {
                    R(4) = gm_u32(R(31) + 644);
                    R(0) = gm_u32(R(4) + R(3));
                    if (CMPS(R(0), 0) < 0) {
                        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                        R(3) = 1;
                        gm_set_u32(R(4) + R(0), R(26));
                        gm_set_u32(R(31) + 728, R(26));
                        R(11) = sp + 32;
                        return;
                    }
                    R(3) = R(3) + 4;
                    R(5) = R(5) + 1;
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
            }
        }
        NV_R(26, R(26) + 1);
        NV_R(27, R(27) + 4);
        if (CMPS(R(26), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
    R(11) = sp + 32;
}

/* 0x8076FCC0: dCharacterChangeSelectBase_c: (by use) called from executeState_SelectWait */
static void ccsb_2510(GM_CTX) {
    R(0) = gm_u32(R(3) + 728);
    R(5) = 0;
    if (CMPS(R(5), R(0)) != 0) {
        R(5) = gm_u32(R(3) + 640);
        R(0) = gm_u32(R(5));
        if (CMPS(R(0), 3) == 0) {
            R(5) = gm_u32(R(3) + 652);
            R(0) = gm_u32(R(5));
            if (CMPS(R(0), R(4)) == 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(0) = gm_u32(R(3) + 728);
    R(5) = 1;
    if (CMPS(R(5), R(0)) != 0) {
        R(5) = gm_u32(R(3) + 640);
        R(0) = gm_u32(R(5) + 4);
        if (CMPS(R(0), 3) == 0) {
            R(5) = gm_u32(R(3) + 652);
            R(0) = gm_u32(R(5) + 4);
            if (CMPS(R(0), R(4)) == 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(0) = gm_u32(R(3) + 728);
    R(5) = 2;
    if (CMPS(R(5), R(0)) != 0) {
        R(5) = gm_u32(R(3) + 640);
        R(0) = gm_u32(R(5) + 8);
        if (CMPS(R(0), 3) == 0) {
            R(5) = gm_u32(R(3) + 652);
            R(0) = gm_u32(R(5) + 8);
            if (CMPS(R(0), R(4)) == 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(0) = gm_u32(R(3) + 728);
    R(5) = 3;
    if (CMPS(R(5), R(0)) != 0) {
        R(5) = gm_u32(R(3) + 640);
        R(0) = gm_u32(R(5) + 12);
        if (CMPS(R(0), 3) == 0) {
            R(5) = gm_u32(R(3) + 652);
            R(0) = gm_u32(R(5) + 12);
            if (CMPS(R(0), R(4)) == 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x8076FDB0: dCharacterChangeSelectBase_c: (by use) called from executeState_SelectWait (calls fn_2_2510) */
static void ccsb_2600(GM_CTX) {
    I2_FN(0x8076FDB0u);
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(6) = D_80933D00;
    NV_R(31, gm_u32(R(6) + R(0)));
    NV_R(30, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(31), 2);
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        R(4) = 1;
    }
    if (CMPS(R(31), 1) == 0) {
        R(4) = 3;
    }
    if (CMPS(R(31), 0) == 0) {
        R(4) = 2;
    }
    R(3) = R(29);
    BL(0x8076FE0Cu, hle_fn_2_2510);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(31), 0) == 0) {
            NV_R(31, 3);
        } else {
            if (CMPS(R(31), 1) == 0) {
                NV_R(31, 4);
            } else {
                if (CMPS(R(31), 2) == 0) {
                    NV_R(31, 5);
                }
            }
        }
    }
    if (CMPS(R(30), 0) == 0) {
        R(3) = gm_u32(R(29) + 116);
        gm_set_u32(R(3) + 656, R(31));
        return;
    } else {
        R(3) = gm_u32(R(29) + 116);
        gm_set_u32(R(3) + 664, R(31));
        return;
    }
}

/* 0x8076FE80: dCharacterChangeSelectBase_c: (by use) called from executeState_SelectWait */
static void ccsb_26d0(GM_CTX) {
    R(0) = gm_u32(R(3) + 736);
    R(4) = D_80933D10;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(4) + R(0));
    gm_set_u32(R(3) + 724, R(0));
}

/* 0x8076FEA0: dCharacterChangeSelectBase_c: (by use) called from executeState_SelectWait */
static void ccsb_26f0(GM_CTX) {
    R(0) = gm_u32(R(3) + 728);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = PY_PLAYER_TYPE;
    R(0) = gm_u32(R(5) + R(0));
    R(4) = D_80933D20;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(4) + R(0));
    gm_set_u32(R(3) + 736, R(0));
}

/* 0x8076FED0: the four frame panes (the layout + 524 .. + 536) hidden (their visible bit, + 187) (by use) */
static void cb_hideFrames(GM_CTX) {
    R(4) = gm_u32(R(3) + 124);
    R(3) = gm_u32(R(4) + 524);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(4) + 528);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(4) + 532);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(4) + 536);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x8076FF20: dCharacterChangeSelectBase_c: (by use) called from executeState_SelectWait (calls fn_2_2600) */
static void ccsb_2770(GM_CTX) {
    I2_FN(0x8076FF20u);
    R(4) = D_80933D30;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 728);
    R(5) = gm_u32(R(3) + 632);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(4) + R(0));
    R(4) = 0;
    gm_set_u32(R(3) + 736, R(0));
    R(0) = gm_u8(R(5) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(5) + 187, R(0));
    R(5) = gm_u32(R(3) + 636);
    R(0) = gm_u8(R(5) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(5) + 187, R(0));
    R(5) = gm_u32(R(3) + 736);
    BL(0x8076FF7Cu, hle_fn_2_2600);
    R(3) = gm_u32(R(31) + 116);
    R(4) = 1;
    R(0) = 2;
    gm_set_u8(R(3) + 669, R(4));
    R(3) = gm_u32(R(31) + 116);
    R(4) = gm_u32(R(31) + 728);
    gm_set_u32(R(3) + 644, R(4));
    LFS(0, R(31) + 748);
    R(3) = gm_u32(R(31) + 124);
    gm_set_u32(R(3) + 588, R(0));
    STFS(R(3) + 564, 0);
}

/* 0x8076FFC0: probably fn_800C9680 of the layout (+ 144, + 628) into the indicator's (+ 116) draw fields (+ 256 .. + 272) (by use) */
static void cb_copyDrawInfo(GM_CTX) {
    I2_FN(0x8076FFC0u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 628);
    R(3) = R(3) + CB_LAYOUT;
    BL(0x8076FFE4u, hle_fn_800C9680);
    R(3) = gm_u32(R(31) + 116);
    LFS(0, sp + 8);
    STFS(R(3) + 256, 0);
    LFS(0, sp + 12);
    STFS(R(3) + 260, 0);
    LFS(0, sp + 16);
    STFS(R(3) + 264, 0);
    LFS(0, sp + 20);
    STFS(R(3) + 268, 0);
    R(0) = gm_u8(sp + 24);
    gm_set_u8(R(3) + 272, (uint8_t)R(0));
}

/* 0x80770030: dCharacterChangeSelectBase_c::initializeState_initial (its StateID's, sinit) */
static void cb_initializeState_initial(GM_CTX) {
    R(5) = gm_u32(R(3) + 612);
    R(4) = 0x80930000u;
    LFS(0, F_0_3CE0);
    R(4) = 0;
    R(0) = gm_u8(R(5) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(0));
    R(0) = gm_u32(R(3) + CB_PLAYER);
    gm_set_u8(R(3) + 663, (uint8_t)R(4));
    gm_set_u8(R(3) + 664, (uint8_t)R(4));
    gm_set_u8(R(3) + 665, (uint8_t)R(4));
    gm_set_u8(R(3) + 666, (uint8_t)R(4));
    gm_set_u8(R(3) + 667, (uint8_t)R(4));
    gm_set_u32(R(3) + 728, R(0));
    STFS(R(3) + 748, 0);
}

/* 0x80770070: dCharacterChangeSelectBase_c::executeState_initial (its StateID's, sinit) */
static void cb_executeState_initial(GM_CTX) {
    { uint32_t ea_ = R(3) + CB_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CB_SID_ONSTAGEWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80770090: dCharacterChangeSelectBase_c::finalizeState_initial (its StateID's, sinit) */
static void cb_finalizeState_initial(GM_CTX) {
    return;
}

/* 0x807700A0: dCharacterChangeSelectBase_c::initializeState_OnStageWait (its StateID's, sinit) */
static void cb_initializeState_OnStageWait(GM_CTX) {
    return;
}

/* 0x807700B0: dCharacterChangeSelectBase_c::executeState_OnStageWait (its StateID's, sinit) */
static void cb_executeState_OnStageWait(GM_CTX) {
    { uint32_t ea_ = R(3) + CB_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CB_SID_ONSTAGEANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807700D0: dCharacterChangeSelectBase_c::finalizeState_OnStageWait (its StateID's, sinit) */
static void cb_finalizeState_OnStageWait(GM_CTX) {
    I2_FN(0x807700D0u);
    NV_R(31, R(3));
    BL(0x807700ECu, hle_fn_2_2720);
    R(4) = gm_u32(R(31) + 632);
    R(3) = 0x80430000u;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 636);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(0) = ld16(base, (NOW_SCENE));
    if (CMPU(R(0), 0x3u) != 0) {
        R(0) = -1;
        gm_set_u32(R(31) + 728, R(0));
        R(3) = R(31);
        BL(0x80770130u, hle_fn_2_2370);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(6) = gm_u32(R(31) + 124);
        R(5) = 3;
        R(3) = gm_u32(R(31) + 728);
        R(0) = 0;
        gm_set_u32(R(6) + 572, R(3));
        NV_R(30, 1);
        R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = R(31);
        gm_set_u32(R(6) + 584, R(5));
        R(4) = R(6) + R(4);
        R(5) = gm_u32(R(4) + 524);
        R(4) = gm_u8(R(5) + 187);
        R(4) = R(4) & 0xFEu;
        R(4) = R(4) | 0x1u;
        gm_set_u8(R(5) + 187, (uint8_t)R(4));
        LFS(0, R(31) + 748);
        R(4) = gm_u32(R(31) + 124);
        gm_set_u32(R(4) + 588, R(0));
        STFS(R(4) + 564, 0);
        R(0) = gm_u32(R(31) + 728);
        R(4) = gm_u32(R(31) + 640);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(4) + R(0), R(30));
        BL(0x80770198u, hle_fn_2_2770);
        R(3) = gm_u32(R(31) + 120);
        R(4) = 2;
        R(0) = gm_u32(R(31) + 736);
        gm_set_u32(R(3) + 612, R(0));
        R(3) = gm_u32(R(31) + 120);
        gm_set_u8(R(3) + 617, (uint8_t)R(30));
        R(0) = gm_u32(R(31) + 728);
        R(3) = gm_u32(R(31) + 640);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        gm_set_u32(R(3) + R(0), R(4));
        return;
    }
    R(6) = gm_u32(R(31) + 728);
    R(3) = gm_u32(R(31) + 640);
    R(7) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(3) + R(7));
    if (CMPS(R(0), 3) == 0) {
        R(5) = gm_u32(R(31) + 124);
        R(4) = 3;
        R(0) = 1;
        gm_set_u32(R(5) + 572, R(6));
        R(3) = R(5) + R(7);
        gm_set_u32(R(5) + 584, R(4));
        R(4) = gm_u32(R(3) + 524);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        R(3) = R(3) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        LFS(0, R(31) + 748);
        R(3) = gm_u32(R(31) + 124);
        gm_set_u32(R(3) + 588, R(0));
        STFS(R(3) + 564, 0);
    }
}

/* 0x80770230: dCharacterChangeSelectBase_c::initializeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void cb_initializeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x80770230u);
    R(4) = 2;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + CB_LAYOUT;
    BL(0x80770254u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = 0x80430000u;
    R(0) = ld16(base, (NOW_SCENE));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    int skip_3 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 728);
        R(3) = gm_u32(R(31) + 640);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(0) = gm_u32(R(3) + R(0));
        if (CMPS(R(0), 3) == 0) {
            R(3) = R(31) + CB_LAYOUT;
            R(4) = 0;
            R(5) = 0;
            BL(0x8077028Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
            skip_3 = 1;
        }
    }
    if (!skip_3) {
        R(3) = R(31) + CB_LAYOUT;
        R(4) = 4;
        R(5) = 0;
        BL(0x807702A0u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(5) = gm_u32(R(31) + 612);
    R(3) = 1;
    R(0) = 0;
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    gm_set_u8(R(31) + 662, (uint8_t)R(3));
    gm_set_u32(R(31) + 672, R(0));
}

/* 0x807702E0: dCharacterChangeSelectBase_c::executeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void cb_executeState_OnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807702E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, CB_STATIC);
    R(0) = gm_u8(R(3) + 665);
    if (CMPS(R(0), 0) == 0) {
        return;
    }
    R(4) = 0x80430000u;
    R(5) = ld16(base, (NOW_SCENE));
    if (CMPU(R(5), 0x3u) == 0) {
        R(0) = gm_u32(R(3) + 728);
        R(4) = gm_u32(R(3) + 640);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(0) = gm_u32(R(4) + R(0));
        if (CMPS(R(0), 3) == 0) {
            BL(0x80770338u, hle_fn_2_26F0);
            R(3) = R(31);
            BL(0x80770340u, hle_fn_2_26D0);
            R(5) = gm_u32(R(31) + CB_PLAYER);
            R(3) = R(31) + CB_STATE;
            R(0) = gm_u32(R(31) + 724);
            R(4) = R(30) + 976;
            R(5) = ((int32_t)R(5) * 12);
            LFS(3, R(31) + 752);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(6) = R(31) + R(5);
            R(5) = R(31) + R(0);
            LFS(0, R(6) + 684);
            LFS(1, R(6) + 680);
            LFS(2, R(6) + 676);
            R(5) = gm_u32(R(5) + 128);
            STFS(sp + 8, 2);
            STFS(R(5) + 604, 3);
            R(0) = gm_u32(R(31) + 724);
            STFS(sp + 12, 1);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(5) = R(31) + R(0);
            STFS(sp + 16, 0);
            R(5) = gm_u32(R(5) + 128);
            STFS(R(5) + 556, 2);
            STFS(R(5) + 560, 1);
            STFS(R(5) + 564, 0);
            R(0) = gm_u32(R(31) + 724);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(5) = R(31) + R(0);
            R(5) = gm_u32(R(5) + 128);
            STFS(R(5) + 172, 2);
            STFS(R(5) + 176, 1);
            STFS(R(5) + 180, 0);
            R(12) = gm_u32(R(31) + CB_STATE);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807703CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    if (CMPU(R(5), 0x3u) != 0) {
        R(0) = gm_u32(R(3) + 728);
        if (CMPS(R(0), 0) >= 0) {
            { uint32_t ea_ = R(3) + 552; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(30) + 528;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807703F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    { uint32_t ea_ = R(3) + 552; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(30) + 208;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80770410u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80770430: dCharacterChangeSelectBase_c::finalizeState_OnStageAnimeEndWait (its StateID's, sinit) */
static void cb_finalizeState_OnStageAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 665, (uint8_t)R(0));
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x80770440: dCharacterChangeSelectBase_c::initializeState_ConnectWait (its StateID's, sinit) */
static void cb_initializeState_ConnectWait(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = ld16(base, (NOW_SCENE));
    if (CMPU(R(0), 0x3u) == 0) {
        R(0) = gm_u32(R(3) + 732);
        gm_set_u32(R(3) + 728, R(0));
    } else {
        R(0) = -1;
        gm_set_u32(R(3) + 728, R(0));
    }
    hle_fn_2_2720(ctx, base); return;
}

/* 0x80770470: dCharacterChangeSelectBase_c::executeState_ConnectWait (its StateID's, sinit) */
static void cb_executeState_ConnectWait(GM_CTX) {
    I2_FN(0x80770470u);
    R(4) = 0x80430000u;
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = ld16(base, (NOW_SCENE));
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    int skip_4 = 0;
    if (!CR_BIT(ctx, 2)) {
        BL(0x807704A0u, hle_fn_2_2370);
        if (CMPS(R(3), 0) == 0) {
            skip_4 = 1;
        }
        if (!skip_4) {
            R(3) = 0x80430000u;
            R(4) = 127;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x807704BCu, hle_startSystemSe__11SndAudioMgrFUiUl);
            NV_R(31, 1);
            skip_4 = 1;
        }
    }
    if (!skip_4) {
        R(0) = gm_u32(R(3) + 728);
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 24536);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 4);
        { uint32_t ea_ = R(3) + 92; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x807704ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = CONNECT_SID_SETUP;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80770504u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(3) = 0x80430000u;
        R(4) = 121;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x80770520u, hle_startSystemSe__11SndAudioMgrFUiUl);
        NV_R(31, 1);
    }
    if (CMPS(R(31), 0) != 0) {
        R(0) = gm_u32(R(30) + 728);
        R(5) = gm_u32(R(30) + 640);
        R(6) = 1;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(30) + CB_STATE;
        gm_set_u32(R(5) + R(0), R(6));
        R(4) = CB_SID_BUTTONEXITANIMEENDWAIT;
        R(12) = gm_u32(R(30) + CB_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8077055Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80770580: dCharacterChangeSelectBase_c::finalizeState_ConnectWait (its StateID's, sinit) */
static void cb_finalizeState_ConnectWait(GM_CTX) {
    return;
}

/* 0x80770590: dCharacterChangeSelectBase_c::initializeState_SelectStartWait (its StateID's, sinit) */
static void cb_initializeState_SelectStartWait(GM_CTX) {
    return;
}

/* 0x807705A0: dCharacterChangeSelectBase_c::executeState_SelectStartWait (its StateID's, sinit) */
static void ccsb_executeState_SelectStartWait(GM_CTX) {
    I2_FN(0x807705A0u);
    NV_R(31, R(3));
    BL(0x807705B8u, hle_fn_2_2370);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 728);
        R(3) = PAD_CORES;
        R(4) = 2304;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(3) + R(0));
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x80770608u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            return;
        } else {
            R(4) = 121;
            R(3) = gm_u32(SND_AUDIO_MGR_P);
            R(5) = 1;
            BL(0x80770624u, hle_startSystemSe__11SndAudioMgrFUiUl);
            R(12) = gm_u32(R(31) + 552);
            R(3) = R(31) + 552;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CB_SID_BUTTONEXITANIMEENDWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x80770640u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    } else {
        R(12) = gm_u32(R(31) + 552);
        R(3) = R(31) + 552;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CB_SID_CONNECTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807705DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
}

/* 0x80770660: dCharacterChangeSelectBase_c::finalizeState_SelectStartWait (its StateID's, sinit) */
static void cb_finalizeState_SelectStartWait(GM_CTX) {
    return;
}

/* 0x80770670: dCharacterChangeSelectBase_c::initializeState_ButtonExitAnimeEndWait (its StateID's, sinit) */
static void cb_initializeState_ButtonExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80770670u);
    R(4) = 4;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + CB_LAYOUT;
    BL(0x80770694u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 662, (uint8_t)R(0));
}

/* 0x807706B0: dCharacterChangeSelectBase_c::executeState_ButtonExitAnimeEndWait (its StateID's, sinit) */
static void cb_executeState_ButtonExitAnimeEndWait(GM_CTX) {
    I2_FN(0x807706B0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CB_LAYOUT;
    BL(0x807706D0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + CB_STATE);
        R(3) = R(31) + CB_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CB_SID_BUTTONONSTAGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807706F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80770710: dCharacterChangeSelectBase_c::finalizeState_ButtonExitAnimeEndWait (its StateID's, sinit) */
static void cb_finalizeState_ButtonExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x80770720: dCharacterChangeSelectBase_c::initializeState_ButtonOnStageAnimeEndWait (its StateID's, sinit) */
static void cb_initializeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x80770720u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 728);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_5 = 0;
    if (!CR_BIT(ctx, 0)) {
        R(4) = gm_u32(R(3) + 640);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(0) = gm_u32(R(4) + R(0));
        if (CMPS(R(0), 0) != 0) {
            BL(0x80770758u, hle_fn_2_2770);
            skip_5 = 1;
        }
    }
    if (!skip_5) {
        R(3) = R(31);
        BL(0x80770764u, hle_fn_2_22D0);
        R(4) = gm_u32(R(31) + 632);
        R(0) = 1;
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(4) = gm_u32(R(31) + 636);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        R(3) = R(3) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        R(3) = gm_u32(R(31) + 116);
        gm_set_u8(R(3) + 671, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 120);
        gm_set_u8(R(3) + 619, (uint8_t)R(0));
    }
    R(3) = R(31) + CB_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x807707ACu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 662, (uint8_t)R(0));
}

/* 0x807707D0: dCharacterChangeSelectBase_c::executeState_ButtonOnStageAnimeEndWait (its StateID's, sinit) */
static void cb_executeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807707D0u);
    R(4) = 0;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 736);
    BL(0x807707F0u, hle_fn_2_2600);
    R(3) = R(31) + CB_LAYOUT;
    R(4) = -1;
    BL(0x807707FCu, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 728);
        if (CMPS(R(0), 0) >= 0) {
            R(12) = gm_u32(R(31) + CB_STATE);
            R(3) = R(31) + CB_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CB_SID_ARROWDISPWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x8077082Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + CB_STATE);
            R(3) = R(31) + CB_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CB_SID_CONNECTWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x8077084Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80770860: dCharacterChangeSelectBase_c::finalizeState_ButtonOnStageAnimeEndWait (its StateID's, sinit) */
static void cb_finalizeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x80770870: dCharacterChangeSelectBase_c::initializeState_ArrowDispWait (its StateID's, sinit) */
static void cb_initializeState_ArrowDispWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 120);
    R(0) = 1;
    R(5) = gm_u32(R(3) + 736);
    gm_set_u32(R(4) + 612, R(5));
    R(4) = gm_u32(R(3) + 120);
    gm_set_u8(R(4) + 617, (uint8_t)R(0));
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x80770890: dCharacterChangeSelectBase_c::executeState_ArrowDispWait (its StateID's, sinit) */
static void cb_executeState_ArrowDispWait(GM_CTX) {
    I2_FN(0x80770890u);
    R(4) = 0;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 736);
    BL(0x807708B0u, hle_fn_2_2600);
    R(3) = gm_u32(R(31) + 120);
    R(0) = gm_u8(R(3) + 618);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + CB_STATE);
        R(3) = R(31) + CB_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CB_SID_SELECTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807708DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807708F0: dCharacterChangeSelectBase_c::finalizeState_ArrowDispWait (its StateID's, sinit) */
static void cb_finalizeState_ArrowDispWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 728);
    R(6) = 2;
    R(5) = gm_u32(R(3) + 640);
    R(0) = 0;
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(5) + R(4), R(6));
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x80770910: dCharacterChangeSelectBase_c::initializeState_SelectWait (its StateID's, sinit) */
static void cb_initializeState_SelectWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 663, (uint8_t)R(0));
    gm_set_u32(R(3) + 672, R(0));
}

/* 0x80770920: dCharacterChangeSelectBase_c::executeState_SelectWait (its StateID's, sinit) */
static void ccsb_executeState_SelectWait(GM_CTX) {
    I2_FN(0x80770920u);
    NV_R(31, 0x80990000u);
    NV_R(31, CB_STATIC);
    NV_R(30, R(3));
    BL(0x80770948u, hle_fn_2_2370);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(R(30) + 736);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80770984u, hle_fn_2_2600);
        R(0) = gm_u32(R(30) + 728);
        R(5) = 0x80430000u;
        R(4) = 2304;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = PAD_CORES;
        R(3) = gm_u32(R(3) + R(0));
        NV_R(29, gm_u32(DGAMEKEY_C_M_INSTANCE));
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x807709B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(4) = gm_u32(R(30) + 728);
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = R(29) + R(0);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 28);
            R(0) = R(0) & 0x8u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(30) + 736);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                if (CR_BIT(ctx, 0)) {
                    R(4) = 5;
                    gm_set_u32(R(30) + 672, R(4));
                    R(0) = R(3) + 1;
                    R(5) = gm_u32(R(30) + 120);
                    gm_set_u32(R(30) + 736, R(0));
                    R(0) = 1;
                    R(3) = R(30) + 552;
                    R(4) = R(31) + 656;
                    gm_set_u32(R(5) + 600, R(0));
                    R(12) = gm_u32(R(30) + 552);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80770B08u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = R(29) + R(0);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 28);
            R(0) = R(0) & 0x4u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                return;
            } else {
                R(3) = gm_u32(R(30) + 736);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                if (!CR_BIT(ctx, 1)) {
                    return;
                } else {
                    R(4) = 4;
                    gm_set_u32(R(30) + 672, R(4));
                    R(0) = R(3) - 1;
                    R(5) = gm_u32(R(30) + 120);
                    gm_set_u32(R(30) + 736, R(0));
                    R(0) = 2;
                    R(3) = R(30) + 552;
                    R(4) = R(31) + 656;
                    gm_set_u32(R(5) + 600, R(0));
                    R(12) = gm_u32(R(30) + 552);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80770B64u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
        } else {
            R(0) = gm_u32(R(30) + 736);
            R(3) = D_80933D40;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(0) = gm_u32(R(3) + R(0));
            if (CMPS(R(0), 3) == 0) {
                R(3) = R(30);
                R(4) = 1;
                BL(0x807709F8u, hle_fn_2_2510);
                if (CMPS(R(3), 0) != 0) {
                    return;
                }
            } else {
                if (CMPS(R(0), 2) == 0) {
                    R(3) = R(30);
                    R(4) = 3;
                    BL(0x80770A10u, hle_fn_2_2510);
                    if (CMPS(R(3), 0) != 0) {
                        return;
                    }
                } else {
                    if (CMPS(R(0), 1) == 0) {
                        R(3) = R(30);
                        R(4) = 2;
                        BL(0x80770A28u, hle_fn_2_2510);
                        if (CMPS(R(3), 0) != 0) {
                            return;
                        }
                    }
                }
            }
            R(4) = gm_u32(R(30) + 648);
            R(3) = gm_u32(R(4));
            R(0) = R(3) + 1;
            gm_set_u32(R(4), R(0));
            R(4) = gm_u32(R(30) + 648);
            R(3) = gm_u32(R(30) + 744);
            R(0) = gm_u32(R(4));
            cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
            if (!CR_BIT(ctx, 0)) {
                gm_set_u32(R(4), R(3));
                R(3) = 0x80430000u;
                R(0) = gm_u16(NOW_SCENE);
                if (CMPU(R(0), 0x3u) != 0) {
                    R(4) = 3;
                    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
                    BL(0x80770A78u, hle_fn_8019BA20);
                }
            }
            R(0) = gm_u32(R(30) + 736);
            R(5) = D_80933D40;
            R(3) = R(30) + 552;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(31) + 720;
            R(0) = gm_u32(R(5) + R(0));
            gm_set_u32(R(30) + 672, R(0));
            R(12) = gm_u32(R(30) + 552);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80770AA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    } else {
        R(0) = -1;
        gm_set_u32(R(30) + 728, R(0));
        R(3) = R(30) + 552;
        R(4) = R(31) + 336;
        R(12) = gm_u32(R(30) + 552);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80770970u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
}

/* 0x80770B80: dCharacterChangeSelectBase_c::finalizeState_SelectWait (its StateID's, sinit) */
static void cb_finalizeState_SelectWait(GM_CTX) {
    return;
}

/* 0x80770B90: dCharacterChangeSelectBase_c::initializeState_MoveAnimeStartWait (its StateID's, sinit) */
static void cb_initializeState_MoveAnimeStartWait(GM_CTX) {
    I2_FN(0x80770B90u);
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 120;
    BL(0x80770BB8u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(0) = 1;
    gm_set_u8(R(31) + 662, (uint8_t)R(0));
}

/* 0x80770BE0: dCharacterChangeSelectBase_c::executeState_MoveAnimeStartWait (its StateID's, sinit) */
static void cb_executeState_MoveAnimeStartWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 120);
    R(0) = gm_u8(R(5) + 618);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(3) + 736);
    gm_set_u32(R(5) + 612, R(0));
    R(4) = CB_SID_MOVEANIMEENDWAIT;
    { uint32_t ea_ = R(3) + CB_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80770C10: (empty, between the states' functions) (by use) */
static void cb_noop1(GM_CTX) {
    return;
}

/* 0x80770C20: dCharacterChangeSelectBase_c::finalizeState_MoveAnimeStartWait (its StateID's, sinit) */
static void cb_finalizeState_MoveAnimeStartWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x80770C30: dCharacterChangeSelectBase_c::initializeState_MoveAnimeEndWait (its StateID's, sinit) */
static void cb_initializeState_MoveAnimeEndWait(GM_CTX) {
    I2_FN(0x80770C30u);
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 120;
    BL(0x80770C58u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(0) = gm_u32(R(31) + 672);
    if (CMPS(R(0), 4) == 0) {
        R(3) = R(31) + CB_LAYOUT;
        R(4) = 3;
        R(5) = 0;
        BL(0x80770C74u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = gm_u32(R(31) + 672);
    if (CMPS(R(0), 5) == 0) {
        R(3) = R(31) + CB_LAYOUT;
        R(4) = 2;
        R(5) = 0;
        BL(0x80770C90u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(5) = gm_u32(R(31) + 736);
    R(3) = R(31);
    R(4) = 1;
    BL(0x80770CA0u, hle_fn_2_2600);
    R(3) = gm_u32(R(31) + 120);
    R(0) = 1;
    R(4) = gm_u32(R(31) + 736);
    gm_set_u32(R(3) + 612, R(4));
    gm_set_u8(R(31) + 662, (uint8_t)R(0));
}

/* 0x80770CD0: dCharacterChangeSelectBase_c::executeState_MoveAnimeEndWait (its StateID's, sinit) */
static void cb_executeState_MoveAnimeEndWait(GM_CTX) {
    I2_FN(0x80770CD0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 120);
    R(0) = gm_u8(R(4) + 618);
    if (CMPS(R(0), 0) == 0) {
        R(4) = -1;
        R(3) = R(3) + 144;
        BL(0x80770D00u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + CB_STATE);
            R(3) = R(31) + CB_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CB_SID_SELECTWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x80770D24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80770D40: dCharacterChangeSelectBase_c::finalizeState_MoveAnimeEndWait (its StateID's, sinit) */
static void cb_finalizeState_MoveAnimeEndWait(GM_CTX) {
    I2_FN(0x80770D40u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 672);
    if (CMPS(R(0), 4) == 0) {
        R(4) = 3;
        R(5) = 0;
        R(3) = R(3) + 144;
        BL(0x80770D70u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(0) = gm_u32(R(31) + 672);
    if (CMPS(R(0), 5) == 0) {
        R(3) = R(31) + CB_LAYOUT;
        R(4) = 2;
        R(5) = 0;
        BL(0x80770D8Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(5) = gm_u32(R(31) + 736);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80770D9Cu, hle_fn_2_2600);
    R(0) = 0;
    gm_set_u8(R(31) + 662, (uint8_t)R(0));
}

/* 0x80770DC0: dCharacterChangeSelectBase_c::initializeState_HitAnimeEndWait (its StateID's, sinit) */
static void cb_initializeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x80770DC0u);
    NV_R(31, R(3));
    BL(0x80770DD8u, hle_fn_2_26D0);
    R(5) = gm_u32(R(31) + 120);
    R(0) = 1;
    R(3) = 0x80430000u;
    R(4) = 121;
    gm_set_u8(R(5) + 619, (uint8_t)R(0));
    R(5) = 1;
    R(6) = gm_u32(R(31) + 116);
    gm_set_u8(R(6) + 670, (uint8_t)R(0));
    gm_set_u8(R(31) + 662, (uint8_t)R(0));
    R(3) = gm_u32(R(3) - 23416);
    BL(0x80770E04u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(0) = gm_u32(R(31) + 728);
    R(4) = 3;
    R(3) = gm_u32(R(31) + 640);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(3) + R(0), R(4));
    R(0) = gm_u32(R(31) + 728);
    R(3) = gm_u32(R(31) + 652);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(31) + 724);
    gm_set_u32(R(3) + R(0), R(4));
    R(0) = gm_u32(R(31) + CB_PLAYER);
    R(3) = gm_u32(R(31) + 656);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(31) + 724);
    gm_set_u32(R(3) + R(0), R(4));
}

/* 0x80770E60: dCharacterChangeSelectBase_c::executeState_HitAnimeEndWait (its StateID's, sinit) */
static void cb_executeState_HitAnimeEndWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 663);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 552; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = CB_SID_EXITANIMEENDWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    R(4) = gm_u32(R(3) + 116);
    R(0) = gm_u8(R(4) + 670);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + 552; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CB_SID_HITAFTEREXITWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80770EAC: (empty) (by use) */
static void cb_noop2(GM_CTX) {
    return;
}

/* 0x80770EB0: dCharacterChangeSelectBase_c::finalizeState_HitAnimeEndWait (its StateID's, sinit) */
static void cb_finalizeState_HitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x80770EC0: dCharacterChangeSelectBase_c::initializeState_HitAfterExitWait (its StateID's, sinit) */
static void cb_initializeState_HitAfterExitWait(GM_CTX) {
    R(0) = 30;
    gm_set_u32(R(3) + 740, R(0));
}

/* 0x80770ED0: dCharacterChangeSelectBase_c::executeState_HitAfterExitWait (its StateID's, sinit) */
static void cb_executeState_HitAfterExitWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 740);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 740, R(0));
        return;
    }
    { uint32_t ea_ = R(3) + 552; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CB_SID_EXITANIMEENDFORPLAYERONSTAGE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80770F00: (empty) (by use) */
static void cb_noop3(GM_CTX) {
    return;
}

/* 0x80770F10: dCharacterChangeSelectBase_c::finalizeState_HitAfterExitWait (its StateID's, sinit) */
static void cb_finalizeState_HitAfterExitWait(GM_CTX) {
    return;
}

/* 0x80770F20: dCharacterChangeSelectBase_c::initializeState_ExitAnimeEndForPlayerOnStageWait (its StateID's, sinit) */
static void cb_initializeState_ExitAnimeEndForPlayerOnStageWait(GM_CTX) {
    I2_FN(0x80770F20u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    R(7) = 0x80930000u;
    R(0) = 0x43300000u;
    { uint32_t ea_ = (R(4) + 15704); FU(2) = ld64(base, ea_); }
    NV_R(31, R(3));
    LFS(1, R(7) + 15696);
    NV_R(30, 1);
    R(6) = gm_u32(R(3) + 732);
    R(5) = gm_u32(R(3) + 724);
    R(8) = ((int32_t)R(6) * 12);
    R(6) = 0x80930000u;
    R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    gm_set_u32(sp + 32, R(0));
    R(9) = R(3) + R(8);
    R(4) = R(3) + R(5);
    LFS(3, R(9) + 684);
    R(8) = 0x80430000u;
    LFS(4, R(9) + 680);
    R(5) = 0;
    R(10) = gm_u32(R(4) + 128);
    R(4) = 4;
    LFS(0, R(9) + 676);
    STFS(R(10) + 556, 0);
    LFS(0, F_M70);
    STFS(R(10) + 560, 4);
    FS(0, F(1) * F(0));
    STFS(R(10) + 564, 3);
    R(6) = gm_u32(VIDEO_P);
    LFS(5, R(3) + 260);
    R(6) = gm_u32(R(6) + 0);
    R(0) = gm_u32(R(3) + 724);
    R(6) = ld16(base, (R(6) + 4));
    gm_set_u32(sp + 36, R(6));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(6) = R(3) + R(0);
    LFS(6, R(3) + 264);
    { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
    R(6) = gm_u32(R(6) + 128);
    FS(1, F(1) - F(2));
    STFS(sp + 20, 4);
    STFS(sp + 24, 3);
    FS(1, F(1) / F(5));
    STFS(sp + 8, 5);
    STFS(sp + 12, 6);
    FS(0, F(1) + F(0));
    STFS(R(6) + 172, 0);
    STFS(R(6) + 176, 4);
    STFS(R(6) + 180, 3);
    R(0) = gm_u32(R(3) + 724);
    STFS(sp + 16, 0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(6) = R(3) + R(0);
    R(6) = gm_u32(R(6) + 128);
    gm_set_u8(R(6) + 615, (uint8_t)R(30));
    R(0) = gm_u32(R(3) + 724);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(6) = R(3) + R(0);
    R(3) = R(3) + 144;
    R(6) = gm_u32(R(6) + 128);
    gm_set_u8(R(6) + 609, (uint8_t)R(30));
    BL(0x80771028u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    gm_set_u8(R(31) + 662, (uint8_t)R(30));
}

/* 0x80771050: dCharacterChangeSelectBase_c::executeState_ExitAnimeEndForPlayerOnStageWait (its StateID's, sinit) */
static void cb_executeState_ExitAnimeEndForPlayerOnStageWait(GM_CTX) {
    I2_FN(0x80771050u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CB_LAYOUT;
    BL(0x80771070u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + CB_STATE);
        R(3) = R(31) + CB_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CB_SID_PLAYERONSTAGEWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80771094u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807710B0: dCharacterChangeSelectBase_c::finalizeState_ExitAnimeEndForPlayerOnStageWait (its StateID's, sinit) */
static void cb_finalizeState_ExitAnimeEndForPlayerOnStageWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 612);
    R(0) = 0;
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x807710D0: dCharacterChangeSelectBase_c::initializeState_PlayerOnStageWait (its StateID's, sinit) */
static void cb_initializeState_PlayerOnStageWait(GM_CTX) {
    I2_FN(0x807710D0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 724);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_6 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_6 = 1;
    }
    int skip_8 = 0;
    if (!skip_6) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 128);
        R(0) = gm_u32(R(3) + 568);
        if (CMPS(R(0), 3) == 0) {
            R(3) = 0x80430000u;
            R(4) = 870;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x8077111Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
            skip_8 = 1;
        }
        if (!skip_8) {
            R(3) = 0x80430000u;
            R(4) = 869;
            R(3) = gm_u32(R(3) - 23416);
            R(5) = 1;
            BL(0x80771134u, hle_startSystemSe__11SndAudioMgrFUiUl);
            skip_8 = 1;
        }
    }
    if (!skip_8) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(3) + R(0);
            R(3) = gm_u32(R(3) + 128);
            R(0) = gm_u32(R(3) + 568);
            if (CMPS(R(0), 3) == 0) {
                R(3) = 0x80430000u;
                R(4) = 941;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x8077116Cu, hle_startSystemSe__11SndAudioMgrFUiUl);
                skip_8 = 1;
            }
            if (!skip_8) {
                R(3) = 0x80430000u;
                R(4) = 940;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x80771184u, hle_startSystemSe__11SndAudioMgrFUiUl);
                skip_8 = 1;
            }
        }
        if (!skip_8) {
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(3) + R(0);
            R(3) = gm_u32(R(3) + 128);
            R(0) = gm_u32(R(3) + 568);
            if (CMPS(R(0), 3) == 0) {
                R(3) = 0x80430000u;
                R(4) = 1011;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x807711B4u, hle_startSystemSe__11SndAudioMgrFUiUl);
                skip_8 = 1;
            }
            if (!skip_8) {
                R(3) = 0x80430000u;
                R(4) = 1010;
                R(3) = gm_u32(R(3) - 23416);
                R(5) = 1;
                BL(0x807711CCu, hle_startSystemSe__11SndAudioMgrFUiUl);
            }
        }
    }
    R(0) = gm_u32(R(31) + 728);
    R(5) = gm_u32(R(31) + 724);
    R(3) = PY_PLAYER_TYPE;
    R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(3) + R(4), R(5));
    R(3) = R(31) + R(0);
    R(5) = gm_u32(R(3) + 128);
    R(0) = gm_u8(R(5) + 610);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(5) + 611);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 1;
            gm_set_u8(R(5) + 611, (uint8_t)R(4));
            R(0) = 2;
            R(3) = 0x80930000u;
            gm_set_u32(R(5) + 572, R(0));
            LFS(0, F_1_3D60);
            gm_set_u32(R(5) + 576, R(4));
            STFS(R(5) + 592, 0);
            gm_set_u8(R(5) + 613, (uint8_t)R(4));
        }
    }
    R(3) = gm_u32(R(31) + 724);
    R(0) = 1;
    LFS(0, R(31) + 752);
    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(3);
    R(3) = gm_u32(R(3) + 128);
    STFS(R(3) + 604, 0);
    gm_set_u8(R(31) + 662, (uint8_t)R(0));
}

/* 0x80771260: dCharacterChangeSelectBase_c::executeState_PlayerOnStageWait (its StateID's, sinit) */
static void cb_executeState_PlayerOnStageWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 724);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 128);
    R(0) = gm_u8(R(4) + 611);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(4) + 610);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    { uint32_t ea_ = R(3) + 552; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CB_SID_PLAYERDISP;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807712A4: (empty) (by use) */
static void cb_noop4(GM_CTX) {
    return;
}

/* 0x807712B0: dCharacterChangeSelectBase_c::finalizeState_PlayerOnStageWait (its StateID's, sinit) */
static void cb_finalizeState_PlayerOnStageWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 724);
    R(5) = 0;
    R(0) = 1;
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(4);
    R(4) = gm_u32(R(4) + 128);
    gm_set_u8(R(4) + 615, (uint8_t)R(5));
    LFS(0, R(3) + 748);
    R(4) = gm_u32(R(3) + 124);
    gm_set_u32(R(4) + 588, R(0));
    STFS(R(4) + 564, 0);
    gm_set_u8(R(3) + 662, (uint8_t)R(5));
}

/* 0x807712F0: dCharacterChangeSelectBase_c::initializeState_PlayerDisp (its StateID's, sinit) */
static void cb_initializeState_PlayerDisp(GM_CTX) {
    R(4) = gm_u32(R(3) + 724);
    R(0) = 1;
    R(5) = gm_u32(R(3) + 728);
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(4);
    R(4) = gm_u32(R(4) + 128);
    gm_set_u32(R(4) + 584, R(5));
    gm_set_u8(R(3) + 666, (uint8_t)R(0));
}

/* 0x80771320: dCharacterChangeSelectBase_c::executeState_PlayerDisp (its StateID's, sinit) */
static void cb_executeState_PlayerDisp(GM_CTX) {
    I2_FN(0x80771320u);
    NV_R(31, R(3));
    BL(0x80771338u, hle_fn_2_2370);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 724);
        R(6) = 1;
        gm_set_u8(R(31) + 665, (uint8_t)R(6));
        R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(0) = -1;
        R(5) = R(31) + R(3);
        R(4) = CB_SID_CONNECTCUTENTERWAITWINDOWONS;
        R(5) = gm_u32(R(5) + 128);
        R(3) = R(31) + CB_STATE;
        gm_set_u8(R(5) + 617, (uint8_t)R(6));
        R(5) = gm_u32(R(31) + 116);
        gm_set_u8(R(5) + 671, (uint8_t)R(6));
        gm_set_u32(R(31) + 728, R(0));
        R(12) = gm_u32(R(31) + CB_STATE);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80771388u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u32(R(31) + 728);
    BL(0x80771394u, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80430000u;
        R(4) = 122;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x807713B0u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(4) = gm_u32(R(31) + 648);
        R(3) = gm_u32(R(4) + 0);
        R(0) = R(3) - 1;
        gm_set_u32(R(4) + 0, R(0));
        R(3) = gm_u32(R(31) + 648);
        R(0) = gm_u32(R(3) + 0);
        if (CMPS(R(0), 0) < 0) {
            R(0) = 0;
            gm_set_u32(R(3) + 0, R(0));
        }
        R(12) = gm_u32(R(31) + CB_STATE);
        R(3) = R(31) + CB_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CB_SID_PLAYEREXITWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x807713F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80771410: dCharacterChangeSelectBase_c::finalizeState_PlayerDisp (its StateID's, sinit) */
static void cb_finalizeState_PlayerDisp(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 666, (uint8_t)R(0));
}

/* 0x80771420: dCharacterChangeSelectBase_c::initializeState_PlayerExitWait (its StateID's, sinit) */
static void cb_initializeState_PlayerExitWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 724);
    R(4) = 0x80930000u;
    LFS(0, F_M70);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 128);
    STFS(R(4) + 556, 0);
    R(0) = gm_u32(R(3) + 724);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(6) = gm_u32(R(4) + 128);
    R(0) = gm_u8(R(6) + 610);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(6) + 611);
        if (CMPS(R(0), 0) == 0) {
            R(5) = 1;
            gm_set_u8(R(6) + 611, (uint8_t)R(5));
            R(0) = 3;
            R(4) = 0x80930000u;
            gm_set_u32(R(6) + 572, R(0));
            LFS(0, F_1_3D60);
            gm_set_u32(R(6) + 576, R(5));
            STFS(R(6) + 592, 0);
            gm_set_u8(R(6) + 613, (uint8_t)R(5));
        }
    }
    R(0) = gm_u32(R(3) + 724);
    R(5) = 1;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 128);
    gm_set_u8(R(4) + 615, (uint8_t)R(5));
    R(4) = gm_u32(R(3) + 116);
    gm_set_u8(R(3) + 662, (uint8_t)R(5));
    gm_set_u8(R(4) + 671, (uint8_t)R(5));
}

/* 0x807714B0: dCharacterChangeSelectBase_c::executeState_PlayerExitWait (its StateID's, sinit) */
static void cb_executeState_PlayerExitWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 724);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(4) = gm_u32(R(4) + 128);
    R(0) = gm_u8(R(4) + 611);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(4) + 610);
    if (CMPS(R(0), 0) != 0) {
        return;
    }
    { uint32_t ea_ = R(3) + 552; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CB_SID_PLAYEREXITENDCLEARWAKU;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807714F4: (empty) (by use) */
static void cb_noop5(GM_CTX) {
    return;
}

/* 0x80771500: dCharacterChangeSelectBase_c::finalizeState_PlayerExitWait (its StateID's, sinit) */
static void cb_finalizeState_PlayerExitWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 728);
    R(6) = gm_u32(R(3) + 640);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(7) = 1;
    gm_set_u32(R(6) + R(0), R(7));
    R(5) = CB_TABLE_CD0;
    R(4) = PY_PLAYER_TYPE;
    R(0) = 0;
    R(6) = gm_u32(R(3) + 724);
    R(6) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(6) = R(3) + R(6);
    R(6) = gm_u32(R(6) + 128);
    gm_set_u8(R(6) + 615, (uint8_t)R(7));
    R(7) = gm_u32(R(3) + 612);
    R(6) = gm_u8(R(7) + 187);
    R(6) = R(6) & 0xFEu;
    R(6) = R(6) | 0x1u;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    R(6) = gm_u32(R(3) + 728);
    R(6) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(5) + R(6));
    gm_set_u32(R(4) + R(6), R(5));
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x80771570: dCharacterChangeSelectBase_c::initializeState_PlayerExitEndClearWaKu (its StateID's, sinit) */
static void cb_initializeState_PlayerExitEndClearWaKu(GM_CTX) {
    I2_FN(0x80771570u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, R(3));
    R(6) = gm_u32(R(3) + 632);
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    R(6) = gm_u32(R(3) + 636);
    R(3) = R(3) + CB_LAYOUT;
    R(0) = gm_u8(R(6) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(6) + 187, (uint8_t)R(0));
    BL(0x807715B8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    LFS(0, R(31) + 748);
    R(0) = 1;
    gm_set_u8(R(31) + 662, (uint8_t)R(0));
    R(0) = 0;
    R(3) = gm_u32(R(31) + 124);
    gm_set_u32(R(3) + 588, R(0));
    STFS(R(3) + 564, 0);
}

/* 0x807715F0: dCharacterChangeSelectBase_c::executeState_PlayerExitEndClearWaKu (its StateID's, sinit) */
static void cb_executeState_PlayerExitEndClearWaKu(GM_CTX) {
    I2_FN(0x807715F0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CB_LAYOUT;
    BL(0x80771610u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + CB_STATE);
        R(3) = R(31) + CB_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CB_SID_SELECTSTARTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80771634u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80771650: dCharacterChangeSelectBase_c::finalizeState_PlayerExitEndClearWaKu (its StateID's, sinit) */
static void cb_finalizeState_PlayerExitEndClearWaKu(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x80771660: dCharacterChangeSelectBase_c::initializeState_ConnectCutEnterWaitWindowOnStageAnimeEndWa (its StateID's, sinit) */
static void cb_initializeState_ConnectCutEnterWaitWindowOnStageAnimeEndWa(GM_CTX) {
    I2_FN(0x80771660u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 612);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 632);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 636);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    BL(0x807716B4u, hle_fn_2_2720);
    R(6) = gm_u32(R(31) + 728);
    if (CMPS(R(6), 0) >= 0) {
        R(5) = gm_u32(R(31) + 124);
        R(3) = rotl32(R(6), 2) & 0xFFFFFFFCu;
        R(4) = 3;
        R(0) = 2;
        gm_set_u32(R(5) + 572, R(6));
        R(3) = R(5) + R(3);
        gm_set_u32(R(5) + 584, R(4));
        R(4) = gm_u32(R(3) + 524);
        R(3) = gm_u8(R(4) + 187);
        R(3) = R(3) & 0xFEu;
        R(3) = R(3) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(3));
        LFS(0, R(31) + 748);
        R(3) = gm_u32(R(31) + 124);
        gm_set_u32(R(3) + 588, R(0));
        STFS(R(3) + 564, 0);
    }
    NV_R(30, 1);
    R(0) = 0;
    gm_set_u8(R(31) + 662, (uint8_t)R(30));
    R(3) = R(31) + CB_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    gm_set_u32(R(31) + 672, R(0));
    BL(0x80771720u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(R(31) + 116);
    gm_set_u8(R(3) + 671, (uint8_t)R(30));
    R(3) = gm_u32(R(31) + 120);
    gm_set_u8(R(3) + 619, (uint8_t)R(30));
}

/* 0x80771750: dCharacterChangeSelectBase_c::executeState_ConnectCutEnterWaitWindowOnStageAnimeEndWa (its StateID's, sinit) */
static void cb_executeState_ConnectCutEnterWaitWindowOnStageAnimeEndWa(GM_CTX) {
    I2_FN(0x80771750u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CB_LAYOUT;
    BL(0x80771770u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 728);
        if (CMPS(R(0), 0) >= 0) {
            R(12) = gm_u32(R(31) + CB_STATE);
            R(3) = R(31) + CB_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CB_SID_SELECTSTARTWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807717A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + CB_STATE);
            R(3) = R(31) + CB_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = CB_SID_CONNECTWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x807717C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x807717E0: dCharacterChangeSelectBase_c::finalizeState_ConnectCutEnterWaitWindowOnStageAnimeEndWa (its StateID's, sinit) */
static void cb_finalizeState_ConnectCutEnterWaitWindowOnStageAnimeEndWa(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x807717F0: dCharacterChangeSelectBase_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void cb_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x807717F0u);
    R(4) = 4;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + CB_LAYOUT;
    BL(0x80771814u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 662, (uint8_t)R(0));
}

/* 0x80771830: dCharacterChangeSelectBase_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void cb_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x80771830u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CB_LAYOUT;
    BL(0x80771850u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + CB_STATE);
        R(3) = R(31) + CB_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CB_SID_INITIAL;
        ctx->ctr = R(12);
        { ctx->lr = 0x80771874u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80771890: dCharacterChangeSelectBase_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void cb_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + 124);
    R(0) = 0;
    gm_set_u32(R(4) + 572, R(0));
    gm_set_u8(R(4) + 569, (uint8_t)R(0));
    gm_set_u8(R(3) + 661, (uint8_t)R(0));
    gm_set_u8(R(3) + 662, (uint8_t)R(0));
}

/* 0x807718B0: sFStateFct_c::build(id), the base's copy (by use) */
static void cb_stateFct_build(GM_CTX) {
    I2_FN(0x807718B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x807718E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80771910: sFStateFct_c::dispose(state), the base's copy (by use) */
static void cb_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80771920: sFState_c::initialize, the base's copy (by use) */
static void cb_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80771940: sFState_c::execute, the base's copy (by use) */
static void cb_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80771960: sFState_c::finalize, the base's copy (by use) */
static void cb_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80771980: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder) */
static void cb_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80771990: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093EAC0 + 0x64) */
static void cb_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807719A0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093EAC0 + 0x6C) */
static void cb_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807719B0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093EAC0 + 0x70) */
static void cb_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807719C0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093EAC0 + 0x74) */
static void cb_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807719D0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093EAC0 + 0x78) */
static void cb_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x807719E0: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093EAC0 + 0x7C) */
static void cb_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80771A80: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void cb_sinit(GM_CTX) {
    I2_FN(0x80771A80u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 752;
    NV_R(28, CB_STATIC);
    R(0) = gm_u8(R(28) + 1280);
    NV_R(29, CB_PROFILE);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 30;
        R(0) = 1;
        st16(base, (R(28) + 0), R(3));
        gm_set_u8(R(28) + 1280, (uint8_t)R(0));
    }
    R(3) = R(29) + 808;
    R(6) = R(29) + 820;
    R(5) = R(29) + 832;
    NV_R(27, gm_u32(R(29) + 808));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1528;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 16;
    R(10) = gm_u32(R(29) + 820);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 832);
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
    BL(0x80771B20u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 716));
    NV_R(30, CB_STATE_ID_VT);
    R(12) = gm_u32(sp + 720);
    NV_R(31, 0x80770000u);
    R(11) = gm_u32(sp + 724);
    R(4) = R(31) + 10656;
    R(10) = gm_u32(sp + 704);
    R(5) = R(28) + 4;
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
    BL(0x80771B88u, __register_global_object_8076D820);
    R(3) = R(29) + 844;
    R(6) = R(29) + 856;
    R(5) = R(29) + 868;
    NV_R(27, gm_u32(R(29) + 844));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1576;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 856);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 868);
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
    BL(0x80771BE8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 680));
    R(12) = gm_u32(sp + 684);
    R(4) = R(31) + 10656;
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
    BL(0x80771C44u, __register_global_object_8076D820);
    R(3) = R(29) + 880;
    R(6) = R(29) + 892;
    R(5) = R(29) + 904;
    NV_R(27, gm_u32(R(29) + 880));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1628;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 892);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 904);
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
    BL(0x80771CA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 644));
    R(12) = gm_u32(sp + 648);
    R(4) = R(31) + 10656;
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
    BL(0x80771D00u, __register_global_object_8076D820);
    R(3) = R(29) + 916;
    R(6) = R(29) + 928;
    R(5) = R(29) + 940;
    NV_R(27, gm_u32(R(29) + 916));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1688;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 928);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 940);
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
    BL(0x80771D60u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = R(31) + 10656;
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
    BL(0x80771DBCu, __register_global_object_8076D820);
    R(3) = R(29) + 952;
    R(6) = R(29) + 964;
    R(5) = R(29) + 976;
    NV_R(27, gm_u32(R(29) + 952));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1740;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 964);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 976);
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
    BL(0x80771E1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = R(31) + 10656;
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
    BL(0x80771E78u, __register_global_object_8076D820);
    R(3) = R(29) + 988;
    R(6) = R(29) + 1000;
    R(5) = R(29) + 1012;
    NV_R(27, gm_u32(R(29) + 988));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1796;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1000);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1012);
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
    BL(0x80771ED8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(31) + 10656;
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
    BL(0x80771F34u, __register_global_object_8076D820);
    R(3) = R(29) + 1024;
    R(6) = R(29) + 1036;
    R(5) = R(29) + 1048;
    NV_R(27, gm_u32(R(29) + 1024));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1864;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1036);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1048);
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
    BL(0x80771F94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(31) + 10656;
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
    BL(0x80771FF0u, __register_global_object_8076D820);
    R(3) = R(29) + 1060;
    R(6) = R(29) + 1072;
    R(5) = R(29) + 1084;
    NV_R(27, gm_u32(R(29) + 1060));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1928;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 1072);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1084);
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
    BL(0x80772050u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(27, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(31) + 10656;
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
    BL(0x807720ACu, __register_global_object_8076D820);
    R(3) = R(29) + 1096;
    R(6) = R(29) + 1108;
    R(5) = R(29) + 1120;
    NV_R(27, gm_u32(R(29) + 1096));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1980;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(29) + 1108);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1120);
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
    BL(0x8077210Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) + 10656;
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
    BL(0x80772168u, __register_global_object_8076D820);
    R(3) = R(29) + 1132;
    R(6) = R(29) + 1144;
    R(5) = R(29) + 1156;
    NV_R(27, gm_u32(R(29) + 1132));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2032;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 592;
    R(10) = gm_u32(R(29) + 1144);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1156);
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
    BL(0x807721C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 592;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) + 10656;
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
    BL(0x80772224u, __register_global_object_8076D820);
    R(3) = R(29) + 1168;
    R(6) = R(29) + 1180;
    R(5) = R(29) + 1192;
    NV_R(27, gm_u32(R(29) + 1168));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2092;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 656;
    R(10) = gm_u32(R(29) + 1180);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1192);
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
    BL(0x80772284u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 656;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) + 10656;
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
    BL(0x807722E0u, __register_global_object_8076D820);
    R(3) = R(29) + 1204;
    R(6) = R(29) + 1216;
    R(5) = R(29) + 1228;
    NV_R(27, gm_u32(R(29) + 1204));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2148;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 720;
    R(10) = gm_u32(R(29) + 1216);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1228);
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
    BL(0x80772340u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 720;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) + 10656;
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
    BL(0x8077239Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1240;
    R(6) = R(29) + 1252;
    R(5) = R(29) + 1264;
    NV_R(27, gm_u32(R(29) + 1240));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2204;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 784;
    R(10) = gm_u32(R(29) + 1252);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1264);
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
    BL(0x807723FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 784;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 10656;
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
    BL(0x80772458u, __register_global_object_8076D820);
    R(3) = R(29) + 1276;
    R(6) = R(29) + 1288;
    R(5) = R(29) + 1300;
    NV_R(27, gm_u32(R(29) + 1276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2260;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 848;
    R(10) = gm_u32(R(29) + 1288);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1300);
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
    BL(0x807724B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 848;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 10656;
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
    BL(0x80772514u, __register_global_object_8076D820);
    R(3) = R(29) + 1312;
    R(6) = R(29) + 1324;
    R(5) = R(29) + 1336;
    NV_R(27, gm_u32(R(29) + 1312));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2336;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 912;
    R(10) = gm_u32(R(29) + 1324);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1336);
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
    BL(0x80772574u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 912;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 10656;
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
    BL(0x807725D0u, __register_global_object_8076D820);
    R(3) = R(29) + 1348;
    R(6) = R(29) + 1360;
    R(5) = R(29) + 1372;
    NV_R(27, gm_u32(R(29) + 1348));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2392;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 976;
    R(10) = gm_u32(R(29) + 1360);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1372);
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
    BL(0x80772630u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 976;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 10656;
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
    BL(0x8077268Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1384;
    R(6) = R(29) + 1396;
    R(5) = R(29) + 1408;
    NV_R(27, gm_u32(R(29) + 1384));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2444;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1040;
    R(10) = gm_u32(R(29) + 1396);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1408);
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
    BL(0x807726ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1040;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 10656;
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
    BL(0x80772748u, __register_global_object_8076D820);
    R(3) = R(29) + 1420;
    R(6) = R(29) + 1432;
    R(5) = R(29) + 1444;
    NV_R(27, gm_u32(R(29) + 1420));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2500;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1104;
    R(10) = gm_u32(R(29) + 1432);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1444);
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
    BL(0x807727A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1104;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 10656;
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
    BL(0x80772804u, __register_global_object_8076D820);
    R(3) = R(29) + 1456;
    R(6) = R(29) + 1468;
    R(5) = R(29) + 1480;
    NV_R(27, gm_u32(R(29) + 1456));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2564;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1168;
    R(10) = gm_u32(R(29) + 1468);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1480);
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
    BL(0x80772864u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1168;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 10656;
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
    BL(0x807728C0u, __register_global_object_8076D820);
    R(3) = R(29) + 1492;
    R(6) = R(29) + 1504;
    R(5) = R(29) + 1516;
    NV_R(27, gm_u32(R(29) + 1492));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2648;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1232;
    R(10) = gm_u32(R(29) + 1504);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1516);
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
    BL(0x80772920u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1232;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 10656;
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
    BL(0x8077297Cu, __register_global_object_8076D820);
    R(11) = sp + 752;
}

/* 0x80772A90: the profile's build (CHARACTER_CHANGE_SELECT_CONTENTS): new dCharacterChangeSelectContents_c */
static void cn_build(GM_CTX) {
    I2_FN(0x80772A90u);
    R(3) = 696;
    BL(0x80772AA4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80772AB0u, hle_fn_2_5310);
    }
}

/* 0x80772AC0: dCharacterChangeSelectContents_c::dCharacterChangeSelectContents_c (by use: the build's constructor - the vtable 0x8093F540) */
static void cn_ctor(GM_CTX) {
    I2_FN(0x80772AC0u);
    NV_R(30, R(3));
    BL(0x80772ADCu, hle___ct__7dBase_cFv);
    R(3) = R(30) + CN_LAYOUT;
    R(4) = CN_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80772AF0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = CN_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = CN_STATE_FCT_VT;
    R(7) = CN_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + CN_STATE, R(3));
    R(5) = R(30) + 532;
    R(4) = R(30) + 528;
    R(3) = R(30) + CN_STATE_MGR;
    gm_set_u32(R(30) + 528, R(9));
    R(6) = CN_SID_ONSTAGEWAIT;
    gm_set_u32(R(30) + 532, R(8));
    gm_set_u32(R(30) + 536, R(7));
    gm_set_u32(R(30) + 540, R(30));
    gm_set_u32(R(30) + 544, R(31));
    BL(0x80772B44u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(3) = CN_VTABLE2;
    gm_set_u32(R(30) + CN_STATE, R(3));
    R(0) = R(0) & 0xFu;
    gm_set_u8(R(30) + 668, (uint8_t)R(31));
    R(3) = R(30);
    gm_set_u32(R(30) + 648, R(0));
}

/* 0x80772B80: sFState_c<dCharacterChangeSelectContents_c>'s destructor (this, flags; vtable 0x8093F608) (by use) */
static void cn_state_dtor(GM_CTX) {
    I2_FN(0x80772B80u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80772BA8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80772BC0: sFStateFct_c<dCharacterChangeSelectContents_c>'s destructor (this, flags; vtable 0x8093F5F0) (by use) */
static void cn_stateFct_dtor(GM_CTX) {
    I2_FN(0x80772BC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80772BE8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80772C00: dStateMgr_c<dCharacterChangeSelectContents_c>'s destructor (this, flags; vtable 0x8093F5C0) (by use) */
static void cn_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80772C00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80772C34u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80772C44u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80772C60: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void cn_sw_dtor(GM_CTX) {
    I2_FN(0x80772C60u);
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
            BL(0x80772C98u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80772CA8u, hle___dl__FPv);
    }
    R(3) = R(30);
}

/* 0x80772CD0: dCharacterChangeSelectContents_c::dtor (vtable 0x8093F540 + 0x48) */
static void cn_dtor(GM_CTX) {
    I2_FN(0x80772CD0u);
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
                BL(0x80772D10u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + CN_LAYOUT;
    R(4) = -1;
    BL(0x80772D1Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80772D28u, hle___dt__7dBase_cFv);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80772D38u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80772D60: dCharacterChangeSelectContents_c::create (vtable 0x8093F540 + 0x8) */
static void cn_create(GM_CTX) {
    I2_FN(0x80772D60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 668);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x80772D8Cu, hle_fn_2_56C0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = 0x80930000u;
    R(8) = 0;
    LFS(1, F_0_3D68);
    R(7) = 6;
    R(5) = gm_u32(R(31) + 648);
    R(3) = 1;
    R(6) = 2;
    R(0) = 132;
    gm_set_u8(R(31) + 668, (uint8_t)R(3));
    R(4) = 0x80930000u;
    R(9) = gm_u32(R(31) + 584);
    R(3) = R(31) + CN_LAYOUT;
    gm_set_u8(R(31) + 669, (uint8_t)R(8));
    LFS(0, F_0_01);
    gm_set_u8(R(31) + 670, (uint8_t)R(8));
    gm_set_u8(R(31) + 671, (uint8_t)R(8));
    gm_set_u8(R(31) + 672, (uint8_t)R(8));
    gm_set_u8(R(31) + 673, (uint8_t)R(8));
    gm_set_u32(R(31) + 652, R(7));
    gm_set_u32(R(31) + 656, R(7));
    gm_set_u32(R(31) + 660, R(7));
    gm_set_u32(R(31) + 664, R(6));
    gm_set_u32(R(31) + 644, R(5));
    STFS(R(31) + 692, 1);
    gm_set_u8(R(31) + 124, (uint8_t)R(0));
    R(0) = gm_u8(R(9) + 187);
    STFS(sp + 8, 0);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(9) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 588);
    STFS(sp + 12, 0);
    STFS(R(4) + 68, 0);
    STFS(R(4) + 72, 0);
    R(4) = gm_u32(R(31) + 592);
    STFS(R(4) + 68, 0);
    STFS(R(4) + 72, 0);
    R(12) = gm_u32(R(31) + 120);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80772E40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 584);
    R(3) = 1;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x80772E70: the layout: its animations, groups, panes, pictures and text boxes (EmbedLayout_c, the name tables at 0x80933D70) (by use) */
static void cn_initLayout(GM_CTX) {
    I2_FN(0x80772E70u);
    NV_R(31, CN_PROFILE);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 244);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + 120);
        R(4) = R(31) + 328;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        R(3) = R(3) + 112;
        { ctx->lr = 0x80772EC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + CN_LAYOUT;
        R(4) = R(31) + 60;
        R(5) = 1;
        BL(0x80772ED0u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + CN_LAYOUT;
        R(4) = R(31) + 76;
        R(6) = 1;
        R(5) = CN_LYT_TABLES;
        BL(0x80772EE8u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + CN_LAYOUT;
        BL(0x80772EF0u, hle_CBGetBytesAvailableForRead);
        gm_set_u32(R(30) + 584, R(3));
        R(3) = R(30) + CN_LAYOUT;
        R(4) = R(31) + 112;
        R(5) = R(30) + 588;
        R(6) = 2;
        BL(0x80772F08u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(30) + CN_LAYOUT;
        R(4) = R(31) + 232;
        R(5) = R(30) + 596;
        R(6) = 8;
        BL(0x80772F1Cu, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + CN_LAYOUT;
        R(4) = R(31) + 312;
        R(5) = R(30) + 628;
        R(6) = 4;
        BL(0x80772F30u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = 1;
    }
}

/* 0x80772F50: dCharacterChangeSelectContents_c::preExecute (vtable 0x8093F540 + 0x24) */
static void cn_preExecute(GM_CTX) {
    I2_FN(0x80772F50u);
    BL(0x80772F60u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x80772F74u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80772F90: dCharacterChangeSelectContents_c::execute (vtable 0x8093F540 + 0x20) */
static void cn_execute(GM_CTX) {
    I2_FN(0x80772F90u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 673);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(3) + 112;
        BL(0x80772FB8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + 120);
        R(3) = R(31) + CN_LAYOUT;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80772FCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(3) + 672);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = CN_SID_ONSTAGEWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80772FF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u8(R(31) + 669, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + 668);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(31) + 669);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + CN_STATE);
            R(3) = R(31) + CN_STATE;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8077302Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31);
            BL(0x80773034u, hle_fn_2_5F40);
            R(3) = R(31);
            BL(0x8077303Cu, hle_fn_2_5FB0);
            R(3) = R(31) + CN_LAYOUT;
            BL(0x80773044u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + CN_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80773058u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = 1;
}

/* 0x80773070: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093F540 + 0x68) */
static void cn_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80773080: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093F540 + 0x60) */
static void cn_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80773090: dCharacterChangeSelectContents_c::draw (vtable 0x8093F540 + 0x2C) */
static void cn_draw(GM_CTX) {
    I2_FN(0x80773090u);
    R(0) = gm_u8(R(3) + 668);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 669);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x807730BCu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x807730D0: dCharacterChangeSelectContents_c::doDelete (vtable 0x8093F540 + 0x14) */
static void cn_doDelete(GM_CTX) {
    R(3) = R(3) + CN_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x807730E0: (this, i): the number + 628[i] into the text box + 680 (dGameCom::LayoutDispNumber), the pane + 596[i + 2] shown (by use) */
static void cn_dispNumberA(GM_CTX) {
    I2_FN(0x807730E0u);
    R(6) = 0;
    NV_R(31, R(4));
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(5) = R(3) + R(0);
    NV_R(30, R(3));
    R(4) = CN_NUM_DIGITS;
    R(5) = gm_u32(R(5) + 628);
    R(3) = R(3) + 680;
    BL(0x8077311Cu, hle_LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb);
    R(0) = R(31) + 2;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(30) + R(0);
    R(3) = gm_u32(R(3) + 596);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x80773160: (this, i): the number + 628[i] into the text box + 688, the pane + 596[i + 4] shown (by use) */
static void cn_dispNumberB(GM_CTX) {
    I2_FN(0x80773160u);
    R(6) = 0;
    NV_R(31, R(4));
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(5) = R(3) + R(0);
    NV_R(30, R(3));
    R(4) = CN_NUM_DIGITS_B;
    R(5) = gm_u32(R(5) + 628);
    R(3) = R(3) + 688;
    BL(0x8077319Cu, hle_LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb);
    R(0) = R(31) + 4;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(30) + R(0);
    R(3) = gm_u32(R(3) + 596);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x807731E0: (this, i): the number + 628[i] into the text box + 684, the pane + 596[i + 6] shown (by use) */
static void cn_dispNumberC(GM_CTX) {
    I2_FN(0x807731E0u);
    R(6) = 0;
    NV_R(31, R(4));
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(5) = R(3) + R(0);
    NV_R(30, R(3));
    R(4) = CN_NUM_DIGITS_C;
    R(5) = gm_u32(R(5) + 628);
    R(3) = R(3) + 684;
    BL(0x8077321Cu, hle_LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb);
    R(0) = R(31) + 6;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(30) + R(0);
    R(3) = gm_u32(R(3) + 596);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x80773260: dCharacterChangeSelectContents_c::dispNextConPicture: the next character's picture */
static void ccsc_dispNextConPicture(GM_CTX) {
    I2_FN(0x80773260u);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 7);
    NV_R(31, R(5));
    R(6) = R(31);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 1)) {
        { uint32_t a_ = R(5); R(10) = 0x7u - a_; ctx->xer_ca = 0x7u >= a_; }
        R(11) = R(10) + 2;
        R(0) = rotl32(R(11), 1) & 0x1u;
        R(0) = R(0) + R(11);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
        if (CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 0, (int32_t)R(5), 8);
            R(7) = 0;
            R(8) = 0;
            R(9) = 0;
            R(0) = 0;
            if (CR_BIT(ctx, 0)) {
                R(0) = 1;
            }
            if (CMPS(R(0), 0) != 0) {
                R(0) = (uint32_t)(R(5) + 0x80000000u);
                if (CMPU(R(0), 0x0u) != 0) {
                    R(9) = 1;
                }
            }
            if (CMPS(R(9), 0) != 0) {
                R(0) = (uint32_t)-(int32_t)R(5);
                R(9) = 1;
                R(0) = R(0) & 0x80000000u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(10) & 0x80000000u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(9) = 0;
                    }
                }
                if (CMPS(R(9), 0) != 0) {
                    R(8) = 1;
                }
            }
            if (CMPS(R(8), 0) != 0) {
                R(0) = R(10) & 0x80000000u;
                CR0(ctx, R(0));
                R(8) = 1;
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(11) & 0x80000000u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(8) = 0;
                    }
                }
                if (CMPS(R(8), 0) != 0) {
                    R(7) = 1;
                }
            }
            if (CMPS(R(7), 0) != 0) {
                { uint32_t a_ = R(5); R(0) = 0x7u - a_; ctx->xer_ca = 0x7u >= a_; }
                R(7) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                R(0) = rotl32(R(0), 28) & 0xFFFFFFFu;
                R(8) = R(3) + R(7);
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(5), -9);
                if (!CR_BIT(ctx, 1)) {
                    for (;;) {
                        R(7) = gm_u32(R(8) + 596);
                        R(6) = R(6) + 16;
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        R(7) = gm_u32(R(8) + 604);
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        R(7) = gm_u32(R(8) + 612);
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        R(7) = gm_u32(R(8) + 620);
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        R(7) = gm_u32(R(8) + 628);
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        R(7) = gm_u32(R(8) + 636);
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        R(7) = gm_u32(R(8) + 644);
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        R(7) = gm_u32(R(8) + 652);
                        R(8) = R(8) + 64;
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                }
            }
        }
        { uint32_t a_ = R(6); R(0) = 0x9u - a_; ctx->xer_ca = 0x9u >= a_; }
        R(7) = rotl32(R(6), 2) & 0xFFFFFFFCu;
        R(0) = rotl32(R(0), 31) & 0x7FFFFFFFu;
        R(7) = R(3) + R(7);
        ctx->ctr = R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(6), 7);
        if (!CR_BIT(ctx, 1)) {
            for (;;) {
                R(6) = gm_u32(R(7) + 596);
                R(7) = R(7) + 8;
                R(0) = gm_u8(R(6) + 187);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(6) + 187, R(0));
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 4);
    R(6) = R(31);
    if (CR_BIT(ctx, 0)) {
        { uint32_t a_ = R(5); R(10) = 0x4u - a_; ctx->xer_ca = 0x4u >= a_; }
        R(11) = R(10) + 1;
        R(0) = rotl32(R(11), 1) & 0x1u;
        R(0) = R(0) + R(11);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
        if (CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 0, (int32_t)R(5), 5);
            R(7) = 0;
            R(8) = 0;
            R(9) = 0;
            R(0) = 0;
            if (CR_BIT(ctx, 0)) {
                R(0) = 1;
            }
            if (CMPS(R(0), 0) != 0) {
                R(0) = (uint32_t)(R(5) + 0x80000000u);
                if (CMPU(R(0), 0x0u) != 0) {
                    R(9) = 1;
                }
            }
            if (CMPS(R(9), 0) != 0) {
                R(0) = (uint32_t)-(int32_t)R(5);
                R(9) = 1;
                R(0) = R(0) & 0x80000000u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(10) & 0x80000000u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(9) = 0;
                    }
                }
                if (CMPS(R(9), 0) != 0) {
                    R(8) = 1;
                }
            }
            if (CMPS(R(8), 0) != 0) {
                R(0) = R(10) & 0x80000000u;
                CR0(ctx, R(0));
                R(8) = 1;
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(11) & 0x80000000u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(8) = 0;
                    }
                }
                if (CMPS(R(8), 0) != 0) {
                    R(7) = 1;
                }
            }
            if (CMPS(R(7), 0) != 0) {
                { uint32_t a_ = R(5); R(0) = 0x3u - a_; ctx->xer_ca = 0x3u >= a_; }
                R(7) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                R(0) = rotl32(R(0), 28) & 0xFFFFFFFu;
                R(8) = R(3) + R(7);
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(5), -12);
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        R(7) = gm_u32(R(8) + 628);
                        R(6) = R(6) + 16;
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        R(7) = gm_u32(R(8) + 636);
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        R(7) = gm_u32(R(8) + 644);
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        R(7) = gm_u32(R(8) + 652);
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        R(7) = gm_u32(R(8) + 660);
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        R(7) = gm_u32(R(8) + 668);
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        R(7) = gm_u32(R(8) + 676);
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        R(7) = gm_u32(R(8) + 684);
                        R(8) = R(8) + 64;
                        R(0) = gm_u8(R(7) + 187);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(7) + 187, R(0));
                        ctx->ctr--;
                        if (ctx->ctr != 0) {
                            GM_LOOP();
                        } else {
                            break;
                        }
                    }
                }
            }
        }
        { uint32_t a_ = R(6); R(0) = 0x5u - a_; ctx->xer_ca = 0x5u >= a_; }
        R(7) = rotl32(R(6), 2) & 0xFFFFFFFCu;
        R(0) = rotl32(R(0), 31) & 0x7FFFFFFFu;
        R(7) = R(3) + R(7);
        ctx->ctr = R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(6), 4);
        if (CR_BIT(ctx, 0)) {
            for (;;) {
                R(6) = gm_u32(R(7) + 628);
                R(7) = R(7) + 8;
                R(0) = gm_u8(R(6) + 187);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(6) + 187, R(0));
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                } else {
                    break;
                }
            }
        }
    }
    if (CMPS(R(4), 2) == 0) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x807735F4u, hle_fn_2_5930);
    } else {
        if (CMPS(R(4), 0) == 0) {
            R(3) = R(30);
            R(4) = R(31);
            BL(0x80773604u, hle_fn_2_59B0);
        } else {
            if (CMPS(R(4), 1) == 0) {
                R(3) = R(30);
                R(4) = R(31);
                BL(0x80773614u, hle_fn_2_5A30);
            } else {
                if (CMPS(R(4), 5) == 0) {
                    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                    R(4) = R(31);
                    R(5) = R(3) + R(0);
                    R(3) = R(30);
                    R(5) = gm_u32(R(5) + 596);
                    R(0) = gm_u8(R(5) + 187);
                    R(0) = R(0) & 0xFEu;
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(5) + 187, R(0));
                    BL(0x80773640u, hle_fn_2_5930);
                } else {
                    if (CMPS(R(4), 3) == 0) {
                        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                        R(4) = R(31);
                        R(5) = R(3) + R(0);
                        R(3) = R(30);
                        R(5) = gm_u32(R(5) + 596);
                        R(0) = gm_u8(R(5) + 187);
                        R(0) = R(0) & 0xFEu;
                        R(0) = R(0) | 0x1u;
                        gm_set_u8(R(5) + 187, R(0));
                        BL(0x8077366Cu, hle_fn_2_59B0);
                    } else {
                        if (CMPS(R(4), 4) == 0) {
                            R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                            R(4) = R(31);
                            R(5) = R(3) + R(0);
                            R(3) = R(30);
                            R(5) = gm_u32(R(5) + 596);
                            R(0) = gm_u8(R(5) + 187);
                            R(0) = R(0) & 0xFEu;
                            R(0) = R(0) | 0x1u;
                            gm_set_u8(R(5) + 187, R(0));
                            BL(0x80773698u, hle_fn_2_5A30);
                        }
                    }
                }
            }
        }
    }
    R(3) = R(31) + 2;
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = R(30) + R(3);
    R(4) = gm_u32(R(4) + 628);
    R(3) = R(30) + R(0);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, R(0));
    R(3) = gm_u32(R(3) + 628);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, R(0));
}

/* 0x807736F0: the two portraits when their characters (+ 656 / + 664) changed: dispNextConPicture (fn_2_5AB0) (by use) */
static void cn_updatePictures(GM_CTX) {
    I2_FN(0x807736F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 652);
    R(4) = gm_u32(R(3) + 656);
    if (CMPS(R(0), R(4)) != 0) {
        gm_set_u32(R(3) + 652, R(4));
        R(5) = 0;
        BL(0x80773720u, hle_fn_2_5AB0);
    }
    R(0) = gm_u32(R(31) + 660);
    R(4) = gm_u32(R(31) + 664);
    if (CMPS(R(0), R(4)) != 0) {
        gm_set_u32(R(31) + 660, R(4));
        R(3) = R(31);
        R(5) = 1;
        BL(0x80773740u, hle_fn_2_5AB0);
    }
}

/* 0x80773760: probably when the count (+ 644) changed: the four panes hidden, then the count's ones shown (by use) */
static void cn_updateCount(GM_CTX) {
    R(4) = gm_u32(R(3) + 644);
    R(0) = gm_u32(R(3) + 648);
    if (CMPS(R(0), R(4)) == 0) return;
    gm_set_u32(R(3) + 648, R(4));
    R(5) = 3;
    R(7) = gm_u32(R(3) + 520);
    R(0) = 2;
    R(6) = gm_u32(R(7) + 524);
    R(4) = gm_u8(R(6) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(4));
    R(6) = gm_u32(R(7) + 528);
    R(4) = gm_u8(R(6) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(4));
    R(6) = gm_u32(R(7) + 532);
    R(4) = gm_u8(R(6) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(4));
    R(6) = gm_u32(R(7) + 536);
    R(4) = gm_u8(R(6) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(4));
    R(7) = gm_u32(R(3) + 648);
    R(6) = gm_u32(R(3) + 520);
    R(4) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(6) + 572, R(7));
    R(4) = R(6) + R(4);
    gm_set_u32(R(6) + 584, R(5));
    R(5) = gm_u32(R(4) + 524);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    LFS(0, R(3) + 692);
    R(3) = gm_u32(R(3) + 520);
    gm_set_u32(R(3) + 588, R(0));
    STFS(R(3) + 564, 0);
}

/* 0x80773800: dCharacterChangeSelectContents_c::initializeState_OnStageWait (its StateID's, sinit) */
static void cn_initializeState_OnStageWait(GM_CTX) {
    I2_FN(0x80773800u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + CN_LAYOUT;
    BL(0x80773824u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(4) = gm_u32(R(31) + 584);
    R(0) = 0;
    R(3) = gm_u8(R(4) + 187);
    R(3) = R(3) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(3));
    gm_set_u8(R(31) + 671, (uint8_t)R(0));
    gm_set_u8(R(31) + 672, (uint8_t)R(0));
}

/* 0x80773860: dCharacterChangeSelectContents_c::executeState_OnStageWait (its StateID's, sinit) */
static void cn_executeState_OnStageWait(GM_CTX) {
    { uint32_t ea_ = R(3) + CN_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = CN_SID_ANIMEWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80773880: dCharacterChangeSelectContents_c::finalizeState_OnStageWait (its StateID's, sinit) */
static void cn_finalizeState_OnStageWait(GM_CTX) {
    R(4) = 0x80350000u;
    { uint32_t ea_ = R(4) + 20112; R(6) = ld32(base, ea_); R(4) = ea_; }
    gm_set_u32(R(3) + 676, R(6));
    R(5) = 0;
    R(0) = 6;
    R(6) = gm_u32(R(4) + 4);
    gm_set_u32(R(3) + 680, R(6));
    R(6) = gm_u32(R(4) + 12);
    gm_set_u32(R(3) + 684, R(6));
    R(4) = gm_u32(R(4) + 8);
    gm_set_u32(R(3) + 688, R(4));
    gm_set_u32(R(3) + 652, R(0));
    gm_set_u32(R(3) + 660, R(0));
    gm_set_u8(R(3) + 670, (uint8_t)R(5));
    gm_set_u8(R(3) + 671, (uint8_t)R(5));
}

/* 0x807738C0: dCharacterChangeSelectContents_c::initializeState_AnimeWait (its StateID's, sinit) */
static void cn_initializeState_AnimeWait(GM_CTX) {
    R(6) = gm_u32(R(3) + 520);
    R(5) = 3;
    R(4) = gm_u32(R(3) + 648);
    R(0) = 2;
    gm_set_u32(R(6) + 572, R(4));
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    gm_set_u32(R(6) + 584, R(5));
    R(4) = R(6) + R(4);
    R(5) = gm_u32(R(4) + 524);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    LFS(0, R(3) + 692);
    R(4) = gm_u32(R(3) + 520);
    gm_set_u32(R(4) + 588, R(0));
    STFS(R(4) + 564, 0);
    R(3) = gm_u32(R(3) + 584);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x80773920: dCharacterChangeSelectContents_c::executeState_AnimeWait (its StateID's, sinit) */
static void cn_executeState_AnimeWait(GM_CTX) {
    I2_FN(0x80773920u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 671);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = CN_SID_ONSTAGEWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80773958u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u8(R(31) + 669, (uint8_t)R(0));
        return;
    }
    R(0) = gm_u8(R(3) + 670);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 524; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = CN_SID_HITANIMEENDWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80773988u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807739A0: dCharacterChangeSelectContents_c::finalizeState_AnimeWait (its StateID's, sinit) */
static void cn_finalizeState_AnimeWait(GM_CTX) {
    return;
}

/* 0x807739B0: dCharacterChangeSelectContents_c::initializeState_HitAnimeEndWait (its StateID's, sinit) */
static void cn_initializeState_HitAnimeEndWait(GM_CTX) {
    R(4) = 0;
    R(5) = 0;
    R(3) = R(3) + CN_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x807739C0: dCharacterChangeSelectContents_c::executeState_HitAnimeEndWait (its StateID's, sinit) */
static void cn_executeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x807739C0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + CN_LAYOUT;
    BL(0x807739E0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + CN_STATE);
        R(3) = R(31) + CN_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = CN_SID_ANIMEWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80773A04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80773A20: dCharacterChangeSelectContents_c::finalizeState_HitAnimeEndWait (its StateID's, sinit) */
static void cn_finalizeState_HitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 670, (uint8_t)R(0));
}

/* 0x80773A30: sFStateFct_c::build(id), the contents' copy (by use) */
static void cn_stateFct_build(GM_CTX) {
    I2_FN(0x80773A30u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80773A60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80773A90: sFStateFct_c::dispose(state), the contents' copy (by use) */
static void cn_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80773AA0: sFState_c::initialize, the contents' copy (by use) */
static void cn_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80773AC0: sFState_c::execute, the contents' copy (by use) */
static void cn_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80773AE0: sFState_c::finalize, the contents' copy (by use) */
static void cn_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80773B00: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder) */
static void cn_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80773B10: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093F540 + 0x64) */
static void cn_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80773B20: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093F540 + 0x6C) */
static void cn_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80773B30: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093F540 + 0x70) */
static void cn_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80773B40: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093F540 + 0x74) */
static void cn_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80773B50: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093F540 + 0x78) */
static void cn_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80773B60: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x8093F540 + 0x7C) */
static void cn_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80773C00: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void cn_sinit(GM_CTX) {
    I2_FN(0x80773C00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, CN_PROFILE);
    R(3) = R(29) + 736;
    NV_R(27, gm_u32(R(29) + 736));
    R(6) = R(29) + 748;
    R(5) = R(29) + 760;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, CN_STATIC);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 844;
    R(10) = gm_u32(R(29) + 748);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 760);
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
    BL(0x80773C84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, CN_STATE_ID_VT);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80770000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 16000;
    R(10) = gm_u32(sp + 92);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x80773CECu, __register_global_object_8076D820);
    R(3) = R(29) + 772;
    R(6) = R(29) + 784;
    R(5) = R(29) + 796;
    NV_R(27, gm_u32(R(29) + 772));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 900;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 784);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 796);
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
    BL(0x80773D4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 16000;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x80773DA8u, __register_global_object_8076D820);
    R(3) = R(29) + 808;
    R(6) = R(29) + 820;
    R(5) = R(29) + 832;
    NV_R(27, gm_u32(R(29) + 808));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 952;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 820);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 832);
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
    BL(0x80773E08u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 16000;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 128;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 144, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80773E64u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void cc_test_charsel(GM_CTX);   /* (below: RT_TEST_CHARSEL) */
static void cc_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=charsel) */
GM_HLE_VOID(fn_2_110, A(0), CI_SIZE) { ci_build(GM_PASS); }
GM_HLE_INT (fn_2_140, A(0), CI_SIZE) { ci_ctor(GM_PASS); }
GM_HLE_INT (fn_2_190, A(0), CI_SIZE) { ci_dtor(GM_PASS); }
GM_HLE_INT (fn_2_200, A(0), CI_SIZE) { ci_create(GM_PASS); }
GM_HLE_INT (fn_2_310, A(0), CI_SIZE) { ci_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_3E0, A(0), CI_SIZE) { ci_preExecute(GM_PASS); }
GM_HLE_INT (_Z20CheckIfWeCantDoStuffv, A(0), CI_SIZE) { ci_CheckIfWeCantDoStuff(GM_PASS); }
GM_HLE_INT (fn_2_450, A(0), CI_SIZE) { cc_selftest(GM_PASS); ci_execute(GM_PASS); }
GM_HLE_INT (fn_2_4C0, A(0), CI_SIZE) { ci_draw(GM_PASS); }
GM_HLE_VOID(fn_2_500, A(0), CI_SIZE) { ci_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_510, A(0), CI_SIZE) { ci_update(GM_PASS); }
GM_HLE_VOID(fn_2_770, A(0), CA_SIZE) { ca_build(GM_PASS); }
GM_HLE_VOID(fn_2_7A0, A(0), CA_SIZE) { ca_ctor(GM_PASS); }
GM_HLE_INT (fn_2_860, A(0), CA_SIZE) { ca_stateIf_dtor0(GM_PASS); }
GM_HLE_INT (fn_2_8A0, A(0), CA_SIZE) { ca_stateIf_dtor1(GM_PASS); }
GM_HLE_INT (fn_2_8E0, A(0), CA_SIZE) { ca_stateIdChk_dtor(GM_PASS); }
GM_HLE_INT (fn_2_920, A(0), CA_SIZE) { ca_stateIf_dtor2(GM_PASS); }
GM_HLE_INT (fn_2_960, A(0), CA_SIZE) { ca_stateIf_dtor3(GM_PASS); }
GM_HLE_INT (fn_2_9A0, A(0), CA_SIZE) { ca_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_9E0, A(0), CA_SIZE) { ca_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_A20, A(0), CA_SIZE) { ca_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_A80, A(0), CA_SIZE) { ca_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_AF0, A(0), CA_SIZE) { ca_dtor(GM_PASS); }
GM_HLE_INT (fn_2_B80, A(0), CA_SIZE) { ca_create(GM_PASS); }
GM_HLE_INT (fn_2_C50, A(0), CA_SIZE) { ca_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_D10, A(0), CA_SIZE) { ca_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_D50, A(0), CA_SIZE) { ca_execute(GM_PASS); }
GM_HLE_VOID(fn_2_DF0, A(0), CA_SIZE) { ca_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_E00, A(0), CA_SIZE) { ca_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_E10, A(0), CA_SIZE) { ca_draw(GM_PASS); }
GM_HLE_VOID(fn_2_E50, A(0), CA_SIZE) { ca_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_E60, A(0), CA_SIZE) { ca_initializeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_F10, A(0), CA_SIZE) { ca_finalizeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_F20, A(0), CA_SIZE) { ca_initializeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1000, A(0), CA_SIZE) { ca_executeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_10A0, A(0), CA_SIZE) { ca_finalizeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1120, A(0), CA_SIZE) { ca_initializeState_ExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_1180, A(0), CA_SIZE) { ca_executeState_ExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_1200, A(0), CA_SIZE) { ca_finalizeState_ExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_1210, A(0), CA_SIZE) { ca_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1400, A(0), CA_SIZE) { ca_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1410, A(0), CA_SIZE) { ca_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_14A0, A(0), CA_SIZE) { ca_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1500, A(0), CA_SIZE) { ca_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_1510, A(0), CA_SIZE) { ca_stateIdChk_isNormalID(GM_PASS); }
GM_HLE_INT (fn_2_1520, A(0), CA_SIZE) { ca_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_1580, A(0), CA_SIZE) { ca_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_1590, A(0), CA_SIZE) { ca_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_15B0, A(0), CA_SIZE) { ca_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_15D0, A(0), CA_SIZE) { ca_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_15F0, A(0), CA_SIZE) { ca_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_1600, A(0), CA_SIZE) { ca_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_1610, A(0), CA_SIZE) { ca_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_1620, A(0), CA_SIZE) { ca_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1630, A(0), CA_SIZE) { ca_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1640, A(0), CA_SIZE) { ca_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1650, A(0), CA_SIZE) { ca_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_16F0, A(0), CA_SIZE) { ca_sinit(GM_PASS); }
GM_HLE_INT (__dt__7mVec3_cFv, A(0), CA_SIZE) { mVec3_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1C20, A(0), CA_SIZE) { ca_dtorDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1C60, A(0), CB_SIZE) { cb_build(GM_PASS); }
GM_HLE_VOID(fn_2_1C90, A(0), CB_SIZE) { cb_ctor(GM_PASS); }
GM_HLE_VOID(fn_2_1D70, A(0), CB_SIZE) { cb_noop0(GM_PASS); }
GM_HLE_INT (fn_2_1D80, A(0), CB_SIZE) { cb_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1DC0, A(0), CB_SIZE) { cb_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1E00, A(0), CB_SIZE) { cb_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1E60, A(0), CB_SIZE) { cb_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1ED0, A(0), CB_SIZE) { cb_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1F70, A(0), CB_SIZE) { cb_create(GM_PASS); }
GM_HLE_INT (fn_2_2070, A(0), CB_SIZE) { cb_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_2130, A(0), CB_SIZE) { cc_test_charsel(GM_PASS); cb_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_2170, A(0), CB_SIZE) { cb_execute(GM_PASS); }
GM_HLE_VOID(fn_2_2260, A(0), CB_SIZE) { cb_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_2270, A(0), CB_SIZE) { cb_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_2280, A(0), CB_SIZE) { cb_draw(GM_PASS); }
GM_HLE_VOID(fn_2_22C0, A(0), CB_SIZE) { cb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_22D0, A(0), CB_SIZE) { cb_clearPlayerChar(GM_PASS); }
GM_HLE_VOID(fn_2_2370, A(0), CB_SIZE) { cb_checkRemotes(GM_PASS); }
GM_HLE_VOID(fn_2_2720, A(0), CB_SIZE) { cb_hideFrames(GM_PASS); }
GM_HLE_VOID(fn_2_2810, A(0), CB_SIZE) { cb_copyDrawInfo(GM_PASS); }
GM_HLE_VOID(fn_2_2880, A(0), CB_SIZE) { cb_initializeState_initial(GM_PASS); }
GM_HLE_VOID(fn_2_28C0, A(0), CB_SIZE) { cb_executeState_initial(GM_PASS); }
GM_HLE_VOID(fn_2_28E0, A(0), CB_SIZE) { cb_finalizeState_initial(GM_PASS); }
GM_HLE_VOID(fn_2_28F0, A(0), CB_SIZE) { cb_initializeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_2900, A(0), CB_SIZE) { cb_executeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_2920, A(0), CB_SIZE) { cb_finalizeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_2A80, A(0), CB_SIZE) { cb_initializeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2B30, A(0), CB_SIZE) { cb_executeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2C80, A(0), CB_SIZE) { cb_finalizeState_OnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2C90, A(0), CB_SIZE) { cb_initializeState_ConnectWait(GM_PASS); }
GM_HLE_VOID(fn_2_2CC0, A(0), CB_SIZE) { cb_executeState_ConnectWait(GM_PASS); }
GM_HLE_VOID(fn_2_2DD0, A(0), CB_SIZE) { cb_finalizeState_ConnectWait(GM_PASS); }
GM_HLE_VOID(fn_2_2DE0, A(0), CB_SIZE) { cb_initializeState_SelectStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_2EB0, A(0), CB_SIZE) { cb_finalizeState_SelectStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_2EC0, A(0), CB_SIZE) { cb_initializeState_ButtonExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2F00, A(0), CB_SIZE) { cb_executeState_ButtonExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2F60, A(0), CB_SIZE) { cb_finalizeState_ButtonExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_2F70, A(0), CB_SIZE) { cb_initializeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3020, A(0), CB_SIZE) { cb_executeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_30B0, A(0), CB_SIZE) { cb_finalizeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_30C0, A(0), CB_SIZE) { cb_initializeState_ArrowDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_30E0, A(0), CB_SIZE) { cb_executeState_ArrowDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_3140, A(0), CB_SIZE) { cb_finalizeState_ArrowDispWait(GM_PASS); }
GM_HLE_VOID(fn_2_3160, A(0), CB_SIZE) { cb_initializeState_SelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_33D0, A(0), CB_SIZE) { cb_finalizeState_SelectWait(GM_PASS); }
GM_HLE_VOID(fn_2_33E0, A(0), CB_SIZE) { cb_initializeState_MoveAnimeStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_3430, A(0), CB_SIZE) { cb_executeState_MoveAnimeStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_3460, A(0), CB_SIZE) { cb_noop1(GM_PASS); }
GM_HLE_VOID(fn_2_3470, A(0), CB_SIZE) { cb_finalizeState_MoveAnimeStartWait(GM_PASS); }
GM_HLE_VOID(fn_2_3480, A(0), CB_SIZE) { cb_initializeState_MoveAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3520, A(0), CB_SIZE) { cb_executeState_MoveAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3590, A(0), CB_SIZE) { cb_finalizeState_MoveAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3610, A(0), CB_SIZE) { cb_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_36B0, A(0), CB_SIZE) { cb_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_36FC, A(0), CB_SIZE) { cb_noop2(GM_PASS); }
GM_HLE_VOID(fn_2_3700, A(0), CB_SIZE) { cb_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_3710, A(0), CB_SIZE) { cb_initializeState_HitAfterExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_3720, A(0), CB_SIZE) { cb_executeState_HitAfterExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_3750, A(0), CB_SIZE) { cb_noop3(GM_PASS); }
GM_HLE_VOID(fn_2_3760, A(0), CB_SIZE) { cb_finalizeState_HitAfterExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_3770, A(0), CB_SIZE) { cb_initializeState_ExitAnimeEndForPlayerOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_38A0, A(0), CB_SIZE) { cb_executeState_ExitAnimeEndForPlayerOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_3900, A(0), CB_SIZE) { cb_finalizeState_ExitAnimeEndForPlayerOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_3920, A(0), CB_SIZE) { cb_initializeState_PlayerOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_3AB0, A(0), CB_SIZE) { cb_executeState_PlayerOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_3AF4, A(0), CB_SIZE) { cb_noop4(GM_PASS); }
GM_HLE_VOID(fn_2_3B00, A(0), CB_SIZE) { cb_finalizeState_PlayerOnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_3B40, A(0), CB_SIZE) { cb_initializeState_PlayerDisp(GM_PASS); }
GM_HLE_VOID(fn_2_3B70, A(0), CB_SIZE) { cb_executeState_PlayerDisp(GM_PASS); }
GM_HLE_VOID(fn_2_3C60, A(0), CB_SIZE) { cb_finalizeState_PlayerDisp(GM_PASS); }
GM_HLE_VOID(fn_2_3C70, A(0), CB_SIZE) { cb_initializeState_PlayerExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_3D00, A(0), CB_SIZE) { cb_executeState_PlayerExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_3D44, A(0), CB_SIZE) { cb_noop5(GM_PASS); }
GM_HLE_VOID(fn_2_3D50, A(0), CB_SIZE) { cb_finalizeState_PlayerExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_3DC0, A(0), CB_SIZE) { cb_initializeState_PlayerExitEndClearWaKu(GM_PASS); }
GM_HLE_VOID(fn_2_3E40, A(0), CB_SIZE) { cb_executeState_PlayerExitEndClearWaKu(GM_PASS); }
GM_HLE_VOID(fn_2_3EA0, A(0), CB_SIZE) { cb_finalizeState_PlayerExitEndClearWaKu(GM_PASS); }
GM_HLE_VOID(fn_2_3EB0, A(0), CB_SIZE) { cb_initializeState_ConnectCutEnterWaitWindowOnStageAnimeEndWa(GM_PASS); }
GM_HLE_VOID(fn_2_3FA0, A(0), CB_SIZE) { cb_executeState_ConnectCutEnterWaitWindowOnStageAnimeEndWa(GM_PASS); }
GM_HLE_VOID(fn_2_4030, A(0), CB_SIZE) { cb_finalizeState_ConnectCutEnterWaitWindowOnStageAnimeEndWa(GM_PASS); }
GM_HLE_VOID(fn_2_4040, A(0), CB_SIZE) { cb_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_4080, A(0), CB_SIZE) { cb_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_40E0, A(0), CB_SIZE) { cb_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_4100, A(0), CB_SIZE) { cb_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_4160, A(0), CB_SIZE) { cb_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_4170, A(0), CB_SIZE) { cb_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_4190, A(0), CB_SIZE) { cb_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_41B0, A(0), CB_SIZE) { cb_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_41D0, A(0), CB_SIZE) { cb_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_41E0, A(0), CB_SIZE) { cb_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_41F0, A(0), CB_SIZE) { cb_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_4200, A(0), CB_SIZE) { cb_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_4210, A(0), CB_SIZE) { cb_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_4220, A(0), CB_SIZE) { cb_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_4230, A(0), CB_SIZE) { cb_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_42D0, A(0), CB_SIZE) { cb_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_52E0, A(0), CN_SIZE) { cn_build(GM_PASS); }
GM_HLE_VOID(fn_2_5310, A(0), CN_SIZE) { cn_ctor(GM_PASS); }
GM_HLE_INT (fn_2_53D0, A(0), CN_SIZE) { cn_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_5410, A(0), CN_SIZE) { cn_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_5450, A(0), CN_SIZE) { cn_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_54B0, A(0), CN_SIZE) { cn_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_5520, A(0), CN_SIZE) { cn_dtor(GM_PASS); }
GM_HLE_INT (fn_2_55B0, A(0), CN_SIZE) { cn_create(GM_PASS); }
GM_HLE_INT (fn_2_56C0, A(0), CN_SIZE) { cn_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_57A0, A(0), CN_SIZE) { cn_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_57E0, A(0), CN_SIZE) { cn_execute(GM_PASS); }
GM_HLE_VOID(fn_2_58C0, A(0), CN_SIZE) { cn_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_58D0, A(0), CN_SIZE) { cn_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_58E0, A(0), CN_SIZE) { cn_draw(GM_PASS); }
GM_HLE_VOID(fn_2_5920, A(0), CN_SIZE) { cn_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_5930, A(0), CN_SIZE) { cn_dispNumberA(GM_PASS); }
GM_HLE_VOID(fn_2_59B0, A(0), CN_SIZE) { cn_dispNumberB(GM_PASS); }
GM_HLE_VOID(fn_2_5A30, A(0), CN_SIZE) { cn_dispNumberC(GM_PASS); }
GM_HLE_VOID(fn_2_5F40, A(0), CN_SIZE) { cn_updatePictures(GM_PASS); }
GM_HLE_VOID(fn_2_5FB0, A(0), CN_SIZE) { cn_updateCount(GM_PASS); }
GM_HLE_VOID(fn_2_6050, A(0), CN_SIZE) { cn_initializeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_60B0, A(0), CN_SIZE) { cn_executeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_60D0, A(0), CN_SIZE) { cn_finalizeState_OnStageWait(GM_PASS); }
GM_HLE_VOID(fn_2_6110, A(0), CN_SIZE) { cn_initializeState_AnimeWait(GM_PASS); }
GM_HLE_VOID(fn_2_6170, A(0), CN_SIZE) { cn_executeState_AnimeWait(GM_PASS); }
GM_HLE_VOID(fn_2_61F0, A(0), CN_SIZE) { cn_finalizeState_AnimeWait(GM_PASS); }
GM_HLE_VOID(fn_2_6200, A(0), CN_SIZE) { cn_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_6210, A(0), CN_SIZE) { cn_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_6270, A(0), CN_SIZE) { cn_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_6280, A(0), CN_SIZE) { cn_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_62E0, A(0), CN_SIZE) { cn_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_62F0, A(0), CN_SIZE) { cn_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_6310, A(0), CN_SIZE) { cn_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_6330, A(0), CN_SIZE) { cn_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_6350, A(0), CN_SIZE) { cn_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_6360, A(0), CN_SIZE) { cn_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_6370, A(0), CN_SIZE) { cn_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_6380, A(0), CN_SIZE) { cn_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_6390, A(0), CN_SIZE) { cn_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_63A0, A(0), CN_SIZE) { cn_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_63B0, A(0), CN_SIZE) { cn_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_6450, A(0), CN_SIZE) { cn_sinit(GM_PASS); }
GM_HLE_INT(fn_2_E90, A(0), CA_SIZE) { ccsa_executeState_OnStageWait(GM_PASS); }
GM_HLE_INT(fn_2_1290, A(0), CA_SIZE) { ccsa_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_INT(fn_2_2510, A(0), CB_SIZE) { ccsb_2510(GM_PASS); }
GM_HLE_INT(fn_2_2600, A(0), CB_SIZE) { ccsb_2600(GM_PASS); }
GM_HLE_INT(fn_2_26D0, A(0), CB_SIZE) { ccsb_26d0(GM_PASS); }
GM_HLE_INT(fn_2_26F0, A(0), CB_SIZE) { ccsb_26f0(GM_PASS); }
GM_HLE_INT(fn_2_2770, A(0), CB_SIZE) { ccsb_2770(GM_PASS); }
GM_HLE_INT(fn_2_2DF0, A(0), CB_SIZE) { ccsb_executeState_SelectStartWait(GM_PASS); }
GM_HLE_INT(fn_2_3170, A(0), CB_SIZE) { ccsb_executeState_SelectWait(GM_PASS); }
GM_HLE_INT(fn_2_5AB0, A(0), CN_SIZE) { ccsc_dispNextConPicture(GM_PASS); }

/* ================================================================== directed test (RT_TEST_CHARSEL)
   RT_TEST_CHARSEL=<frames> (inert without the variable - menu-charchange, HANDOFF_menu-charchange.md):
   the menu flow of the time (rt_gamesetup.c, now gone) took the character select past most of the
   base's states, so no input reached them. With the variable each base card, every <frames> frames (its preExecute), goes to the next of its states (changeState through its state machine, as
   rt_gamesetup.c's change_state does) - the states' initialize / execute / finalize and what they
   drive in the arrows and the contents run. A test of the code, not a game: the cards end up as the
   last state leaves them. Only player 1's card moves, given controller 1 (+ 728) each time. */
static const uint32_t cc_test_states[] = {
    CB_SID_ONSTAGEWAIT, CB_SID_ONSTAGEANIMEENDWAIT, CB_SID_CONNECTWAIT, CB_SID_SELECTSTARTWAIT,
    CB_SID_BUTTONEXITANIMEENDWAIT, CB_SID_BUTTONONSTAGEANIMEENDWAIT, CB_SID_ARROWDISPWAIT,
    CB_SID_SELECTWAIT, CB_SID_MOVEANIMESTARTWAIT, CB_SID_MOVEANIMEENDWAIT, CB_SID_HITANIMEENDWAIT,
    CB_SID_HITAFTEREXITWAIT, CB_SID_EXITANIMEENDFORPLAYERONSTAGE, CB_SID_PLAYERONSTAGEWAIT,
    CB_SID_PLAYERDISP, CB_SID_PLAYEREXITWAIT, CB_SID_PLAYEREXITENDCLEARWAKU,
    CB_SID_CONNECTCUTENTERWAITWINDOWONS, CB_SID_EXITANIMEENDWAIT,
};
#define CC_TEST_CARDS       8
#define CB_CONTROLLER       728         /* (by use: the card's controller, an index into PAD_CORES; -1 none) */
#define STATE_MGR_VT_CHANGE 0x18        /* the state machine's changeState (its vtable + 0x18) */
static void cc_test_charsel(GM_CTX) {
    static int every = -1;
    static uint32_t card[CC_TEST_CARDS], frames[CC_TEST_CARDS], next[CC_TEST_CARDS];
    if (every < 0) { const char *e = getenv("RT_TEST_CHARSEL"); every = e && *e ? atoi(e) : 0; }
    if (every <= 0) return;
    const uint32_t self = R(3);
    if (gm_u32(self + CB_PLAYER) != 0 || !gm_u32(PAD_CORES)) return;   /* (player 1's card only) */
    int i = 0;
    while (i < CC_TEST_CARDS && card[i] && card[i] != self) i++;
    if (i == CC_TEST_CARDS) return;
    card[i] = self;
    if (++frames[i] % (uint32_t)every) return;
    const int n = (int)(sizeof cc_test_states / sizeof *cc_test_states);
    const uint32_t sid = cc_test_states[next[i]++ % n];
    const uint32_t mgr = self + CB_STATE;
    gm_set_u32(self + CB_CONTROLLER, 0);                /* (controller 1: the states read it) */
    rt_log("test", "RT_TEST_CHARSEL: card %08X -> state %08X", self, sid);
    rt_gcall(ctx, base, gm_u32(gm_u32(mgr) + STATE_MGR_VT_CHANGE), 2, mgr, sid);
}

/* ================================================================== self-test (RT_GM_SELFTEST=charsel)
   The functions that work on the object and the pointers in it alone - the empty ones, the state
   templates' isNormalID / dispose, CheckIfWeCantDoStuff, the base's frame panes and its decided
   character's release, the contents' count - over a scratch object with random contents whose
   pointers (+ 124, + 520, + 644 and the panes they lead to) point into the scratch; run once from
   the indicator's execute. Not here: what needs the layouts, the animations, the sounds, the
   state machines' calls. */
#define CC_SCRATCH          0x80380000u
#define CC_SCRATCH_LEN      0x800
#define CC_S_OTHER          (CC_SCRATCH + 0x400)               /* (an object the pointers lead to: its panes) */
#define CC_S_PANE           (CC_SCRATCH + 0x600)               /* (the panes: their flags at + 187) */
#define CC_S_LIST           (CC_SCRATCH + 0x7C0)               /* (the four players' list, + 644) */
#define CC_S_PTR            (CC_SCRATCH + 0x7F0)
#define BASE_OTHER          124         /* (the base: the object with the frame panes, by use) */
#define CONTENTS_OTHER      520         /* (the contents: the same, by use) */
#define BASE_LIST           644         /* (the base: the players' list, by use) */
#define OTHER_PANES         524         /* (its four panes, + 524 .. + 536) */
static const gm_test_t cc_tests[] = {
    GM_TEST(fn_2_1D70, 0, ""), GM_TEST(fn_2_3460, 0, ""), GM_TEST(fn_2_36FC, 0, ""), GM_TEST(fn_2_3750, 0, ""),
    GM_TEST(fn_2_3AF4, 0, ""), GM_TEST(fn_2_3D44, 0, ""), GM_TEST(fn_2_1510, 0, ""), GM_TEST(fn_2_1580, 0, "P"),
    GM_TEST(fn_2_4160, 0, "P"), GM_TEST(_Z20CheckIfWeCantDoStuffv, 0, "!"), GM_TEST(fn_2_2720, 0, ""),
    GM_TEST(fn_2_22D0, 0, ""), GM_TEST(fn_2_5FB0, 0, ""),
};
static void cc_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < CC_SCRATCH_LEN; a += 4)
        gm_set_u32(CC_SCRATCH + a, gm_rand() % 3 ? gm_rand() & gm_rand() : 0);
    for (uint32_t a = 700; a < 760; a += 4)                     /* (the base's indices and scales: small) */
        gm_set_u32(CC_SCRATCH + a, gm_rand() % 6 - 1);
    gm_set_f32(CC_SCRATCH + 748, (float)(gm_rand() % 200) / 100.0f);
    gm_set_u32(CC_SCRATCH + BASE_OTHER, CC_S_OTHER);
    gm_set_u32(CC_SCRATCH + CONTENTS_OTHER, CC_S_OTHER);
    gm_set_u32(CC_SCRATCH + BASE_LIST, CC_S_LIST);
    for (uint32_t k = 0; k < 4; k++) gm_set_u32(CC_S_LIST + 4 * k, gm_rand() % 6 - 1);
    for (uint32_t k = 0; k < 64; k++) gm_set_u32(CC_S_OTHER + 4 * k, CC_S_PANE + 8 * (gm_rand() % 8));
}
static uint32_t cc_arg(char k) {
    if (k == 'P') return CC_S_PTR;
    return 0xDEADBEEFu;
}
static void cc_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("charsel")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { CC_SCRATCH, CC_SCRATCH_LEN };
    const gm_selftest_t t = { "charsel", cc_tests, (int)(sizeof cc_tests / sizeof *cc_tests), 300, r, 1, cc_randomize, cc_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
