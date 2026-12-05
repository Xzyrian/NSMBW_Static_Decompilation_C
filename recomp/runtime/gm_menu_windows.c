/* gm_menu_windows.c - layout classes in d_basesNP, one unit each (linked 0x80789850-0x8079048F):
 * dInfoWindow_c (INFO_WINDOW), dLetterWindow_c (LETTER_WINDOW: Peach's letter), dMessageWindow_c
 * (MESSAGE_WINDOW), dMiniGameCannon_c (MINI_GAME_CANNON: the Toad house's cannon game) and
 * dMiniGameWire_c (MINI_GAME_WIRE: the Toad house's wire game): the game's own code (track B,
 * gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_menu-windows.md). Functions that were in
 * gm_bs_bases.c (the module's transliteration) or recompiled only moved here.
 *
 * Each class is a dBase_c with an m2d::EmbedLayout_c; all but the info window have a state machine
 * (their states from the StateID names the static inits register; the class names are those
 * names, the info window's made from its profile). Not here: the StateID template copies
 * (gm_state_ids.c). No upstream source: named by the profiles, the vtables, the StateID names and
 * by use (a name whose comment starts "probably" is a reading of its calls and fields, not of every
 * branch).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define IW_SIZE             548         /* dInfoWindow_c */
#define LW_SIZE             600         /* dLetterWindow_c */
#define MW_SIZE             608         /* dMessageWindow_c */
#define MC_SIZE             744         /* dMiniGameCannon_c */
#define MG_SIZE             900         /* dMiniGameWire_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define IW_LAYOUT           112         /* m2d::EmbedLayout_c (dInfoWindow_c's) */
#define LW_STATE            112         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define MC_LAYOUT           112         /* m2d::EmbedLayout_c (dMiniGameCannon_c's) */
#define MG_LAYOUT           112         /* m2d::EmbedLayout_c (dMiniGameWire_c's) */
#define MW_STATE            112         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define LW_STATE_MGR        136         /* its dStateMgr_c */
#define MW_STATE_MGR        136         /* its dStateMgr_c */
#define LW_LAYOUT           172         /* m2d::EmbedLayout_c (dLetterWindow_c's) */
#define MW_LAYOUT           172         /* m2d::EmbedLayout_c (dMessageWindow_c's) */
#define MC_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define MG_STATE            520         /* the state machine: the wrapper's vtable, then sStateIDChk_c (+ 4), sFStateFct_c (+ 8), sFState_c (+ 12), the owner (+ 16) */
#define MC_STATE_MGR        544         /* its dStateMgr_c */
#define MG_STATE_MGR        544         /* its dStateMgr_c */
/* the constants (r2), addresses and fields the bodies use */
#define MC_SID_TITLEOPENANIMEENDWAIT 0x80992E28u /* dMiniGameCannon_c StateID_TitleOpenAnimeEndWait (sFStateID_c, its static init) */
#define MC_SID_OPENANIMEENDWAIT 0x80992F28u /* dMiniGameCannon_c StateID_OpenAnimeEndWait (sFStateID_c, its static init) */
#define MC_SID_NOWDISP      0x80992F68u /* dMiniGameCannon_c StateID_NowDisp (sFStateID_c, its static init) */
#define MC_SID_RESULTDISPANIMEENDWAIT 0x80992FA8u /* dMiniGameCannon_c StateID_ResultDispAnimeEndWait (sFStateID_c, its static init) */
#define MG_SID_TITLEOPENANIMEENDWAIT 0x809930A8u /* dMiniGameWire_c StateID_TitleOpenAnimeEndWait (sFStateID_c, its static init) */
#define MG_SID_NOWDISP      0x809931E8u /* dMiniGameWire_c StateID_NowDisp (sFStateID_c, its static init) */
#define MG_SID_RESULTDISPANIMEENDWAIT 0x80993228u /* dMiniGameWire_c StateID_ResultDispAnimeEndWait (sFStateID_c, its static init) */
#define MG_SID_BADRESULTNOWDISP 0x809932A8u /* dMiniGameWire_c StateID_BadResultNowDisp (sFStateID_c, its static init) */
#define DAPYMNG_C_MNUM      0x80429CA0u /* daPyMng_c::mNum */
#define F_0                 0x80934420u /* 0f */
#define F_0_457C            0x8093457Cu /* 0f */
#define IW_PROFILE          0x80945428u /* the profile INFO_WINDOW (its build first) and the unit's data after it */
#define IW_RO_4300          0x80934300u /* (dInfoWindow_c's rodata, by use) */
#define IW_VTABLE           0x80945520u /* dInfoWindow_c's vtable */
#define LW_BSS_2B58         0x80992B58u /* (dLetterWindow_c's bss, by use) */
#define LW_DATA_59F8        0x809459F8u /* (dLetterWindow_c's data, by use) */
#define LW_PROFILE          0x80945570u /* the profile LETTER_WINDOW (its build first) and the unit's data after it */
#define LW_RO_4310          0x80934310u /* (dLetterWindow_c's rodata, by use) */
#define LW_RO_4324          0x80934324u /* (dLetterWindow_c's rodata, by use) */
#define LW_SID_BUTTONINPUTWAIT 0x80992C28u /* dLetterWindow_c StateID_ButtonInputWait (sFStateID_c, its static init) */
#define LW_SID_BUTTONONSTAGEANIMEENDWAIT 0x80992BE8u /* dLetterWindow_c StateID_ButtonOnStageAnimeEndWait (sFStateID_c, its static init) */
#define LW_SID_EXITANIMEENDWAIT 0x80992CA8u /* dLetterWindow_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define LW_SID_HITANIMEENDWAIT 0x80992C68u /* dLetterWindow_c StateID_HitAnimeEndWait (sFStateID_c, its static init) */
#define LW_SID_STARTANIMEENDWAIT 0x80992BA8u /* dLetterWindow_c StateID_StartAnimeEndWait (sFStateID_c, its static init) */
#define LW_SID_STARTWAIT    0x80992B68u /* dLetterWindow_c StateID_StartWait (sFStateID_c, its static init) */
#define LW_STATE_FCT_VT     0x80945768u /* sFStateFct_c<dLetterWindow_c>'s vtable */
#define LW_STATE_MGR_VT     0x80945738u /* dStateMgr_c<dLetterWindow_c>'s vtable */
#define LW_STATE_VT         0x80945780u /* sFState_c<dLetterWindow_c>'s vtable */
#define LW_VTABLE           0x809456B8u /* dLetterWindow_c's vtable */
#define LW_VTABLE2          0x80945708u /* dLetterWindow_c's second vtable (its dStateMgr_c forwarders) */
#define MC_BSS_2DD8         0x80992DD8u /* (dMiniGameCannon_c's bss, by use) */
#define MC_DATA_6700        0x80946700u /* (dMiniGameCannon_c's data, by use) */
#define MC_PROFILE          0x80945E08u /* the profile MINI_GAME_CANNON (its build first) and the unit's data after it */
#define MC_RO_4388          0x80934388u /* (dMiniGameCannon_c's rodata, by use) */
#define MC_RO_43C8          0x809343C8u /* (dMiniGameCannon_c's rodata, by use) */
#define MC_RO_43E0          0x809343E0u /* (dMiniGameCannon_c's rodata, by use) */
#define MC_SID_EXITANIMEENDWAIT 0x80993028u /* dMiniGameCannon_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define MC_SID_RESULTNOWDISP 0x80992FE8u /* dMiniGameCannon_c StateID_ResultNowDisp (sFStateID_c, its static init) */
#define MC_SID_STARTWAIT    0x80992EE8u /* dMiniGameCannon_c StateID_StartWait (sFStateID_c, its static init) */
#define MC_SID_TITLEDISP    0x80992E68u /* dMiniGameCannon_c StateID_TitleDisp (sFStateID_c, its static init) */
#define MC_SID_TITLEEXITANIMEENDWAIT 0x80992EA8u /* dMiniGameCannon_c StateID_TitleExitAnimeEndWait (sFStateID_c, its static init) */
#define MC_SID_TITLEOPENWAIT 0x80992DE8u /* dMiniGameCannon_c StateID_TitleOpenWait (sFStateID_c, its static init) */
#define MC_STATE_FCT_VT     0x80946328u /* sFStateFct_c<dMiniGameCannon_c>'s vtable */
#define MC_STATE_MGR_VT     0x809462F8u /* dStateMgr_c<dMiniGameCannon_c>'s vtable */
#define MC_STATE_VT         0x80946340u /* sFState_c<dMiniGameCannon_c>'s vtable */
#define MC_VTABLE           0x80946278u /* dMiniGameCannon_c's vtable */
#define MC_VTABLE2          0x809462C8u /* dMiniGameCannon_c's second vtable (its dStateMgr_c forwarders) */
#define MG_BSS_3058         0x80993058u /* (dMiniGameWire_c's bss, by use) */
#define MG_DATA_7608        0x80947608u /* (dMiniGameWire_c's data, by use) */
#define MG_PROFILE          0x80946738u /* the profile MINI_GAME_WIRE (its build first) and the unit's data after it */
#define MG_RO_4428          0x80934428u /* (dMiniGameWire_c's rodata, by use) */
#define MG_RO_4494          0x80934494u /* (dMiniGameWire_c's rodata, by use) */
#define MG_RO_44B8          0x809344B8u /* (dMiniGameWire_c's rodata, by use) */
#define MG_SID_EXITANIMEENDWAIT 0x80993468u /* dMiniGameWire_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define MG_SID_FACECHENGEWAIT 0x809933A8u /* dMiniGameWire_c StateID_FaceChengeWait (sFStateID_c, its static init) */
#define MG_SID_OPENANIMEENDWAIT 0x809931A8u /* dMiniGameWire_c StateID_OpenAnimeEndWait (sFStateID_c, its static init) */
#define MG_SID_RESULTNOWDISP 0x80993268u /* dMiniGameWire_c StateID_ResultNowDisp (sFStateID_c, its static init) */
#define MG_SID_STARTWAIT    0x80993168u /* dMiniGameWire_c StateID_StartWait (sFStateID_c, its static init) */
#define MG_SID_TITLEDISP    0x809930E8u /* dMiniGameWire_c StateID_TitleDisp (sFStateID_c, its static init) */
#define MG_SID_TITLEEXITANIMEENDWAIT 0x80993128u /* dMiniGameWire_c StateID_TitleExitAnimeEndWait (sFStateID_c, its static init) */
#define MG_SID_TITLEOPENWAIT 0x80993068u /* dMiniGameWire_c StateID_TitleOpenWait (sFStateID_c, its static init) */
#define MG_SID_TURNOVEREXITANIMEENDWAIT 0x80993428u /* dMiniGameWire_c StateID_TurnOverExitAnimeEndWait (sFStateID_c, its static init) */
#define MG_SID_TURNOVERFACEDISP 0x80993368u /* dMiniGameWire_c StateID_TurnOverFaceDisp (sFStateID_c, its static init) */
#define MG_SID_TURNOVERFACEEXITANIMEENDWAIT 0x809933E8u /* dMiniGameWire_c StateID_TurnOverFaceExitAnimeEndWait (sFStateID_c, its static init) */
#define MG_SID_TURNOVERFACEOPENANIMEENDWAIT 0x80993328u /* dMiniGameWire_c StateID_TurnOverFaceOpenAnimeEndWait (sFStateID_c, its static init) */
#define MG_SID_TURNOVEROPENANIMEENDWAIT 0x809932E8u /* dMiniGameWire_c StateID_TurnOverOpenAnimeEndWait (sFStateID_c, its static init) */
#define MG_STATE_FCT_VT     0x80946FF0u /* sFStateFct_c<dMiniGameWire_c>'s vtable */
#define MG_STATE_MGR_VT     0x80946FC0u /* dStateMgr_c<dMiniGameWire_c>'s vtable */
#define MG_STATE_VT         0x80947008u /* sFState_c<dMiniGameWire_c>'s vtable */
#define MG_VTABLE           0x80946F40u /* dMiniGameWire_c's vtable */
#define MG_VTABLE2          0x80946F90u /* dMiniGameWire_c's second vtable (its dStateMgr_c forwarders) */
#define MPAD_G_CURRENTCORE  0x8042A468u /* mPad::g_currentCore */
#define MW_BSS_2CD8         0x80992CD8u /* (dMessageWindow_c's bss, by use) */
#define MW_DATA_5DD0        0x80945DD0u /* (dMessageWindow_c's data, by use) */
#define MW_PROFILE          0x80945A30u /* the profile MESSAGE_WINDOW (its build first) and the unit's data after it */
#define MW_RO_4328          0x80934328u /* (dMessageWindow_c's rodata, by use) */
#define MW_RO_4338          0x80934338u /* (dMessageWindow_c's rodata, by use) */
#define MW_SID_EXITANIMEENDWAIT 0x80992DA8u /* dMessageWindow_c StateID_ExitAnimeEndWait (sFStateID_c, its static init) */
#define MW_SID_EXITWAIT     0x80992D68u /* dMessageWindow_c StateID_ExitWait (sFStateID_c, its static init) */
#define MW_SID_STARTANIMEENDWAIT 0x80992D28u /* dMessageWindow_c StateID_StartAnimeEndWait (sFStateID_c, its static init) */
#define MW_SID_STARTWAIT    0x80992CE8u /* dMessageWindow_c StateID_StartWait (sFStateID_c, its static init) */
#define MW_STATE_FCT_VT     0x80945BF0u /* sFStateFct_c<dMessageWindow_c>'s vtable */
#define MW_STATE_MGR_VT     0x80945BC0u /* dStateMgr_c<dMessageWindow_c>'s vtable */
#define MW_STATE_VT         0x80945C08u /* sFState_c<dMessageWindow_c>'s vtable */
#define MW_VTABLE           0x80945B40u /* dMessageWindow_c's vtable */
#define MW_VTABLE2          0x80945B90u /* dMessageWindow_c's second vtable (its dStateMgr_c forwarders) */
#define PY_PLAYER_TYPE      0x80354E60u /* daPyMng_c::mPlayerType[4] */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define STAGE_FLAG_21E      0x8042A21Eu /* u8, dScStage_c's, between m_isCourseOut and m_isStaffCredit (by use) */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */

/* 0x80789850: the profile's build (INFO_WINDOW): new dInfoWindow_c */
static void iw_build(GM_CTX) {
    I2_FN(0x80789850u);
    R(3) = 548;
    BL(0x80789864u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80789870u, hle_fn_2_1C0D0);
    }
}

/* 0x80789880: dInfoWindow_c::dInfoWindow_c (by use: the build's constructor, the vtable 0x80945520) */
static void iw_ctor(GM_CTX) {
    I2_FN(0x80789880u);
    NV_R(31, R(3));
    BL(0x80789898u, __ct__7dBase_cFv_8006C420);
    R(3) = R(31) + IW_LAYOUT;
    R(4) = IW_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x807898ACu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 544, (uint8_t)R(0));
    R(3) = R(31);
}

/* 0x807898D0: dInfoWindow_c::dtor (vtable 0x80945520 + 0x48) */
static void iw_dtor(GM_CTX) {
    I2_FN(0x807898D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 112;
        BL(0x80789900u, hle___dt__Q23m2d13EmbedLayout_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8078990Cu, __dt__7dBase_cFv_8006C490);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8078991Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80789940: dInfoWindow_c::create (vtable 0x80945520 + 0x8) */
static void iw_create(GM_CTX) {
    I2_FN(0x80789940u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 544);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8078996Cu, hle_fn_2_1C220);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(8) = gm_u32(R(31) + 520);
    R(6) = 137;
    R(5) = 4;
    R(4) = 1;
    R(7) = gm_u8(R(8) + 187);
    R(0) = 0;
    R(3) = 1;
    R(7) = R(7) & 0xFEu;
    gm_set_u8(R(8) + 187, (uint8_t)R(7));
    gm_set_u8(R(31) + 124, (uint8_t)R(6));
    gm_set_u32(R(31) + 536, R(5));
    gm_set_u8(R(31) + 544, (uint8_t)R(4));
    gm_set_u8(R(31) + 545, (uint8_t)R(0));
    gm_set_u8(R(31) + 546, (uint8_t)R(0));
}

/* 0x807899D0: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void iw_initLayout(GM_CTX) {
    I2_FN(0x807899D0u);
    R(5) = 0;
    NV_R(31, IW_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 200;
    R(3) = R(3) + IW_LAYOUT;
    BL(0x80789A00u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + IW_LAYOUT;
        R(4) = R(31) + 228;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80789A2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + IW_LAYOUT;
        R(4) = R(31) + 80;
        R(5) = 2;
        BL(0x80789A3Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + IW_LAYOUT;
        R(4) = R(31) + 120;
        R(6) = 4;
        R(5) = IW_RO_4300;
        BL(0x80789A54u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + IW_LAYOUT;
        BL(0x80789A5Cu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 520, R(3));
        R(3) = R(30) + IW_LAYOUT;
        R(4) = R(31) + 152;
        R(5) = R(30) + 524;
        R(6) = 1;
        BL(0x80789A74u, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
        R(3) = R(30) + IW_LAYOUT;
        R(4) = R(31) + 192;
        R(5) = R(30) + 528;
        R(6) = 2;
        BL(0x80789A88u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = 1;
    }
}

/* 0x80789AB0: dInfoWindow_c::execute (vtable 0x80945520 + 0x20) */
static void iw_execute(GM_CTX) {
    I2_FN(0x80789AB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 544);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 545);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(3) + 536);
            if (CMPS(R(0), 4) != 0) {
                R(4) = gm_u32(R(3) + 520);
                R(5) = 0;
                R(0) = gm_u8(R(4) + 187);
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(4) + 187, (uint8_t)R(0));
                R(4) = gm_u32(R(3) + 536);
                R(3) = R(3) + 112;
                BL(0x80789B0Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
                R(4) = gm_u32(R(31) + 536);
                R(3) = R(31) + IW_LAYOUT;
                R(5) = 0;
                R(4) = R(4) + 1;
                BL(0x80789B20u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
                R(3) = gm_u32(R(31) + 536);
                R(0) = 4;
                gm_set_u32(R(31) + 540, R(3));
                gm_set_u32(R(31) + 536, R(0));
            }
            R(3) = R(31) + IW_LAYOUT;
            BL(0x80789B38u, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
            if (CMPS(R(3), 0) == 0) {
                R(0) = gm_u32(R(31) + 540);
                if (CMPS(R(0), 2) == 0) {
                    R(0) = 0;
                    gm_set_u8(R(31) + 545, (uint8_t)R(0));
                }
                R(0) = 0;
                gm_set_u8(R(31) + 546, (uint8_t)R(0));
            } else {
                R(0) = 1;
                gm_set_u8(R(31) + 546, (uint8_t)R(0));
            }
            R(3) = R(31) + IW_LAYOUT;
            BL(0x80789B70u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + IW_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80789B84u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80789BA0: dInfoWindow_c::draw (vtable 0x80945520 + 0x2C) */
static void iw_draw(GM_CTX) {
    I2_FN(0x80789BA0u);
    R(0) = gm_u8(R(3) + 544);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 545);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x80789BCCu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80789BE0: dInfoWindow_c::doDelete (vtable 0x80945520 + 0x14) */
static void iw_doDelete(GM_CTX) {
    R(3) = R(3) + IW_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80789BF0: the profile's build (LETTER_WINDOW): new dLetterWindow_c */
static void lw_build(GM_CTX) {
    I2_FN(0x80789BF0u);
    R(3) = 600;
    BL(0x80789C04u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80789C10u, hle_fn_2_1C470);
    }
}

/* 0x80789C20: dLetterWindow_c::dLetterWindow_c (by use: the build's constructor, the vtable 0x809456B8) */
static void lw_ctor(GM_CTX) {
    I2_FN(0x80789C20u);
    NV_R(30, R(3));
    BL(0x80789C3Cu, __ct__7dBase_cFv_8006C420);
    R(3) = LW_VTABLE;
    R(10) = LW_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = LW_STATE_FCT_VT;
    R(7) = LW_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(5) = R(30) + 120;
    R(4) = R(30) + 116;
    R(3) = R(30) + LW_STATE_MGR;
    gm_set_u32(R(30) + LW_STATE, R(10));
    R(6) = LW_SID_STARTWAIT;
    gm_set_u32(R(30) + 116, R(9));
    gm_set_u32(R(30) + 120, R(8));
    gm_set_u32(R(30) + 124, R(7));
    gm_set_u32(R(30) + 128, R(30));
    gm_set_u32(R(30) + 132, R(31));
    BL(0x80789C9Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = R(30) + LW_LAYOUT;
    R(4) = LW_VTABLE2;
    gm_set_u32(R(30) + LW_STATE, R(4));
    BL(0x80789CB0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    gm_set_u8(R(30) + 592, (uint8_t)R(31));
    R(3) = R(30);
    gm_set_u8(R(30) + 593, (uint8_t)R(31));
}

/* 0x80789CE0: sFState_c<dLetterWindow_c>'s destructor (this, flags; vtable 0x80945780) (by use) */
static void lw_state_dtor(GM_CTX) {
    I2_FN(0x80789CE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80789D08u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80789D20: sFStateFct_c<dLetterWindow_c>'s destructor (this, flags; vtable 0x80945768) (by use) */
static void lw_stateFct_dtor(GM_CTX) {
    I2_FN(0x80789D20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80789D48u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80789D60: dStateMgr_c<dLetterWindow_c>'s destructor (this, flags; vtable 0x80945738) (by use) */
static void lw_stateMgr_dtor(GM_CTX) {
    I2_FN(0x80789D60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80789D94u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80789DA4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80789DC0: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void lw_sw_dtor(GM_CTX) {
    I2_FN(0x80789DC0u);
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
            BL(0x80789DF8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80789E08u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80789E30: dLetterWindow_c::dtor (vtable 0x809456B8 + 0x48) */
static void lw_dtor(GM_CTX) {
    I2_FN(0x80789E30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 172;
    BL(0x80789E60u, hle___dt__Q23m2d13EmbedLayout_cFv);
    { uint32_t a_ = R(30); R(0) = a_ + 0x70u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80789E7Cu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x80789E88u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80789E98u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80789EC0: dLetterWindow_c::create (vtable 0x809456B8 + 0x8) */
static void lw_create(GM_CTX) {
    I2_FN(0x80789EC0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 592);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x80789EECu, hle_fn_2_1C7B0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = 1;
    gm_set_u8(R(31) + 592, (uint8_t)R(0));
    R(3) = R(31) + LW_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x80789F14u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 136;
    gm_set_u8(R(31) + 184, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 580);
    R(3) = 1;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 588);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x80789F60: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void lw_initLayout(GM_CTX) {
    I2_FN(0x80789F60u);
    R(5) = 0;
    NV_R(31, LW_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 268;
    R(3) = R(3) + LW_LAYOUT;
    BL(0x80789F90u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 180);
        R(3) = R(30) + LW_LAYOUT;
        R(4) = R(31) + 300;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80789FBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + LW_LAYOUT;
        R(4) = R(31) + 168;
        R(5) = 5;
        BL(0x80789FCCu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + LW_LAYOUT;
        R(4) = R(31) + 212;
        R(6) = 5;
        R(5) = LW_RO_4310;
        BL(0x80789FE4u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + LW_LAYOUT;
        BL(0x80789FECu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + LW_LAYOUT;
        R(4) = R(31) + 248;
        R(5) = R(30) + 584;
        R(6) = 1;
        BL(0x8078A004u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = R(30) + LW_LAYOUT;
        R(4) = R(31) + 264;
        R(5) = R(30) + 588;
        R(6) = 1;
        BL(0x8078A018u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = 1;
    }
}

/* 0x8078A040: dLetterWindow_c::preExecute (vtable 0x809456B8 + 0x24) */
static void lw_preExecute(GM_CTX) {
    I2_FN(0x8078A040u);
    BL(0x8078A050u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8078A064u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8078A080: dLetterWindow_c::execute (vtable 0x809456B8 + 0x20) */
static void lw_execute(GM_CTX) {
    I2_FN(0x8078A080u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 592);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 593);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8078A0BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + LW_LAYOUT;
            BL(0x8078A0C4u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 180);
            R(3) = R(31) + LW_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8078A0D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8078A0F0: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809456B8 + 0x60) */
static void lw_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078A100: dLetterWindow_c::draw (vtable 0x809456B8 + 0x2C) */
static void lw_draw(GM_CTX) {
    I2_FN(0x8078A100u);
    R(0) = gm_u8(R(3) + 592);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 593);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 172;
            BL(0x8078A12Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x8078A140: dLetterWindow_c::doDelete (vtable 0x809456B8 + 0x14) */
static void lw_doDelete(GM_CTX) {
    R(3) = R(3) + LW_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8078A150: dLetterWindow_c::initializeState_StartWait (its StateID's, sinit) */
static void lw_initializeState_StartWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 594, (uint8_t)R(0));
}

/* 0x8078A160: dLetterWindow_c::executeState_StartWait (its StateID's, sinit) */
static void lw_executeState_StartWait(GM_CTX) {
    { uint32_t ea_ = R(3) + LW_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = LW_SID_STARTANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078A180: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809456B8 + 0x68) */
static void lw_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078A190: dLetterWindow_c::finalizeState_StartWait (its StateID's, sinit) */
static void lw_finalizeState_StartWait(GM_CTX) {
    return;
}

/* 0x8078A1A0: dLetterWindow_c::initializeState_StartAnimeEndWait (its StateID's, sinit) */
static void lw_initializeState_StartAnimeEndWait(GM_CTX) {
    I2_FN(0x8078A1A0u);
    NV_R(28, R(3));
    BL(0x8078A1C4u, hle_getMesRes__10dMessage_cFv);
    R(5) = gm_u32(R(28) + 596);
    R(4) = LW_RO_4324;
    NV_R(31, R(3));
    R(0) = R(5) - 1;
    NV_R(29, 1);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    NV_R(30, gm_u32(R(4) + R(0)));
    for (;;) {
        R(3) = R(29);
        BL(0x8078A1ECu, PlayerEnterCheck__8dGameComFi_800B4710);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 62);
        } else {
            NV_R(29, R(29) + 1);
            if (CMPS(R(29), 4) < 0) { GM_LOOP(); continue; }
        }
        R(3) = gm_u32(R(28) + 584);
        R(4) = R(31);
        R(6) = R(30);
        R(5) = 0;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8078A224u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = R(28) + LW_LAYOUT;
        R(4) = 0;
        R(5) = 0;
        BL(0x8078A234u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        R(7) = gm_u32(R(28) + 580);
        R(0) = 1;
        R(3) = 0x80430000u;
        R(4) = 126;
        R(6) = gm_u8(R(7) + 187);
        R(5) = 1;
        R(6) = R(6) & 0xFEu;
        R(6) = R(6) | 0x1u;
        gm_set_u8(R(7) + 187, (uint8_t)R(6));
        gm_set_u8(R(28) + 594, (uint8_t)R(0));
        R(3) = gm_u32(R(3) - 23416);
        BL(0x8078A264u, hle_startSystemSe__11SndAudioMgrFUiUl);
        return;
    }
}

/* 0x8078A290: dLetterWindow_c::executeState_StartAnimeEndWait (its StateID's, sinit) */
static void lw_executeState_StartAnimeEndWait(GM_CTX) {
    I2_FN(0x8078A290u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + LW_LAYOUT;
    BL(0x8078A2B0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + LW_STATE);
        R(3) = R(31) + LW_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LW_SID_BUTTONONSTAGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078A2D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078A2F0: dLetterWindow_c::finalizeState_StartAnimeEndWait (its StateID's, sinit) */
static void lw_finalizeState_StartAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 594, (uint8_t)R(0));
}

/* 0x8078A300: dLetterWindow_c::initializeState_ButtonOnStageAnimeEndWait (its StateID's, sinit) */
static void lw_initializeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x8078A300u);
    R(4) = 1;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + LW_LAYOUT;
    BL(0x8078A324u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 594, (uint8_t)R(0));
}

/* 0x8078A340: dLetterWindow_c::executeState_ButtonOnStageAnimeEndWait (its StateID's, sinit) */
static void lw_executeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x8078A340u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + LW_LAYOUT;
    BL(0x8078A360u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + LW_STATE);
        R(3) = R(31) + LW_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LW_SID_BUTTONINPUTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078A384u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078A3A0: dLetterWindow_c::finalizeState_ButtonOnStageAnimeEndWait (its StateID's, sinit) */
static void lw_finalizeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x8078A3A0u);
    R(4) = 2;
    NV_R(31, R(3));
    R(3) = R(3) + LW_LAYOUT;
    BL(0x8078A3C0u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    R(0) = 0;
    gm_set_u8(R(31) + 594, (uint8_t)R(0));
}

/* 0x8078A3E0: dLetterWindow_c::initializeState_ButtonInputWait (its StateID's, sinit) */
static void lw_initializeState_ButtonInputWait(GM_CTX) {
    return;
}

/* 0x8078A3F0: dLetterWindow_c::executeState_ButtonInputWait (its StateID's, sinit) */
static void lw_executeState_ButtonInputWait(GM_CTX) {
    I2_FN(0x8078A3F0u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(MPAD_G_CURRENTCORE);
    R(4) = 2304;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x8078A420u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + LW_STATE);
        R(3) = R(31) + LW_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LW_SID_HITANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078A444u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078A460: dLetterWindow_c::finalizeState_ButtonInputWait (its StateID's, sinit) */
static void lw_finalizeState_ButtonInputWait(GM_CTX) {
    return;
}

/* 0x8078A470: dLetterWindow_c::initializeState_HitAnimeEndWait (its StateID's, sinit) */
static void lw_initializeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078A470u);
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(4) = 121;
    BL(0x8078A498u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = R(31) + LW_LAYOUT;
    R(4) = 2;
    BL(0x8078A4A4u, hle_fn_800C9490);
    R(3) = R(31) + LW_LAYOUT;
    R(4) = 3;
    R(5) = 0;
    BL(0x8078A4B4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 594, (uint8_t)R(0));
}

/* 0x8078A4D0: dLetterWindow_c::executeState_HitAnimeEndWait (its StateID's, sinit) */
static void lw_executeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078A4D0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + LW_LAYOUT;
    BL(0x8078A4F0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + LW_STATE);
        R(3) = R(31) + LW_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LW_SID_EXITANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078A514u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078A530: dLetterWindow_c::finalizeState_HitAnimeEndWait (its StateID's, sinit) */
static void lw_finalizeState_HitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 594, (uint8_t)R(0));
}

/* 0x8078A540: dLetterWindow_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void lw_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078A540u);
    R(4) = 4;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + LW_LAYOUT;
    BL(0x8078A564u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 594, (uint8_t)R(0));
}

/* 0x8078A580: dLetterWindow_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void lw_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078A580u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + LW_LAYOUT;
    BL(0x8078A5A0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + LW_STATE);
        R(3) = R(31) + LW_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LW_SID_STARTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078A5C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078A5E0: dLetterWindow_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void lw_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 594, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 580);
    gm_set_u8(R(3) + 593, (uint8_t)R(0));
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x8078A600: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void lw_stateFct_build(GM_CTX) {
    I2_FN(0x8078A600u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8078A630u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8078A660: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void lw_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8078A670: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void lw_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078A690: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void lw_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078A6B0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void lw_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078A6D0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809456B8 + 0x5C) */
static void lw_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078A6E0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809456B8 + 0x64) */
static void lw_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078A6F0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809456B8 + 0x6C) */
static void lw_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078A700: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809456B8 + 0x70) */
static void lw_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078A710: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809456B8 + 0x74) */
static void lw_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078A720: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809456B8 + 0x78) */
static void lw_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078A730: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x809456B8 + 0x7C) */
static void lw_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078A7D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lw_sinit(GM_CTX) {
    I2_FN(0x8078A7D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 256;
    NV_R(29, LW_PROFILE);
    R(3) = R(29) + 680;
    NV_R(27, gm_u32(R(29) + 680));
    R(6) = R(29) + 692;
    R(5) = R(29) + 704;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LW_BSS_2B58);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 896;
    R(10) = gm_u32(R(29) + 692);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 704);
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
    BL(0x8078A854u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, LW_DATA_59F8);
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80790000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(31) - 21376;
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
    BL(0x8078A8BCu, __register_global_object_8076D820);
    R(3) = R(29) + 716;
    R(6) = R(29) + 728;
    R(5) = R(29) + 740;
    NV_R(27, gm_u32(R(29) + 716));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 932;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 728);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 740);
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
    BL(0x8078A91Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 21376;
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
    BL(0x8078A978u, __register_global_object_8076D820);
    R(3) = R(29) + 752;
    R(6) = R(29) + 764;
    R(5) = R(29) + 776;
    NV_R(27, gm_u32(R(29) + 752));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 976;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 764);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 776);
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
    BL(0x8078A9D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 21376;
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
    BL(0x8078AA34u, __register_global_object_8076D820);
    R(3) = R(29) + 788;
    R(6) = R(29) + 800;
    R(5) = R(29) + 812;
    NV_R(27, gm_u32(R(29) + 788));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1028;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 800);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 812);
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
    BL(0x8078AA94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 21376;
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
    BL(0x8078AAF0u, __register_global_object_8076D820);
    R(3) = R(29) + 824;
    R(6) = R(29) + 836;
    R(5) = R(29) + 848;
    NV_R(27, gm_u32(R(29) + 824));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1072;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 836);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 848);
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
    BL(0x8078AB50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 21376;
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
    BL(0x8078ABACu, __register_global_object_8076D820);
    R(3) = R(29) + 860;
    R(6) = R(29) + 872;
    R(5) = R(29) + 884;
    NV_R(27, gm_u32(R(29) + 860));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1116;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 872);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 884);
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
    BL(0x8078AC0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 21376;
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
    BL(0x8078AC68u, __register_global_object_8076D820);
    R(11) = sp + 256;
}

/* 0x8078AD70: the profile's build (MESSAGE_WINDOW): new dMessageWindow_c */
static void mw_build(GM_CTX) {
    I2_FN(0x8078AD70u);
    R(3) = 608;
    BL(0x8078AD84u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8078AD90u, hle_fn_2_1D5F0);
    }
}

/* 0x8078ADA0: dMessageWindow_c::dMessageWindow_c (by use: the build's constructor, the vtable 0x80945B40) */
static void mw_ctor(GM_CTX) {
    I2_FN(0x8078ADA0u);
    NV_R(30, R(3));
    BL(0x8078ADBCu, __ct__7dBase_cFv_8006C420);
    R(3) = MW_VTABLE;
    R(10) = MW_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = MW_STATE_FCT_VT;
    R(7) = MW_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(5) = R(30) + 120;
    R(4) = R(30) + 116;
    R(3) = R(30) + MW_STATE_MGR;
    gm_set_u32(R(30) + MW_STATE, R(10));
    R(6) = MW_SID_STARTWAIT;
    gm_set_u32(R(30) + 116, R(9));
    gm_set_u32(R(30) + 120, R(8));
    gm_set_u32(R(30) + 124, R(7));
    gm_set_u32(R(30) + 128, R(30));
    gm_set_u32(R(30) + 132, R(31));
    BL(0x8078AE1Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = R(30) + MW_LAYOUT;
    R(4) = MW_VTABLE2;
    gm_set_u32(R(30) + MW_STATE, R(4));
    BL(0x8078AE30u, hle___ct__Q23m2d13EmbedLayout_cFv);
    gm_set_u8(R(30) + 596, (uint8_t)R(31));
    R(3) = R(30);
}

/* 0x8078AE50: sFState_c<dMessageWindow_c>'s destructor (this, flags; vtable 0x80945C08) (by use) */
static void mw_state_dtor(GM_CTX) {
    I2_FN(0x8078AE50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8078AE78u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8078AE90: sFStateFct_c<dMessageWindow_c>'s destructor (this, flags; vtable 0x80945BF0) (by use) */
static void mw_stateFct_dtor(GM_CTX) {
    I2_FN(0x8078AE90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8078AEB8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8078AED0: dStateMgr_c<dMessageWindow_c>'s destructor (this, flags; vtable 0x80945BC0) (by use) */
static void mw_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8078AED0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8078AF04u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8078AF14u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8078AF30: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void mw_sw_dtor(GM_CTX) {
    I2_FN(0x8078AF30u);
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
            BL(0x8078AF68u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8078AF78u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x8078AFA0: dMessageWindow_c::dtor (vtable 0x80945B40 + 0x48) */
static void mw_dtor(GM_CTX) {
    I2_FN(0x8078AFA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 172;
    BL(0x8078AFD0u, hle___dt__Q23m2d13EmbedLayout_cFv);
    { uint32_t a_ = R(30); R(0) = a_ + 0x70u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8078AFECu, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x8078AFF8u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8078B008u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8078B030: dMessageWindow_c::create (vtable 0x80945B40 + 0x8) */
static void mw_create(GM_CTX) {
    I2_FN(0x8078B030u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 596);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8078B05Cu, hle_fn_2_1D930);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = 0;
    R(3) = 1;
    gm_set_u8(R(31) + 596, (uint8_t)R(3));
    R(3) = sp + 8;
    gm_set_u8(R(31) + 597, (uint8_t)R(0));
    gm_set_u8(R(31) + 599, (uint8_t)R(0));
    BL(0x8078B088u, DispSizeScale__8dGameComFRQ34nw4r4math4VEC2_800B50F0);
    R(6) = gm_u32(R(31) + 592);
    R(3) = R(31) + MW_LAYOUT;
    LFS(0, sp + 8);
    R(4) = 0;
    STFS(R(6) + 68, 0);
    R(5) = 0;
    LFS(0, sp + 12);
    STFS(R(6) + 72, 0);
    BL(0x8078B0ACu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 19;
    gm_set_u8(R(31) + 184, (uint8_t)R(0));
    R(4) = gm_u32(R(31) + 580);
    R(3) = 1;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x8078B0E0: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void mw_initLayout(GM_CTX) {
    I2_FN(0x8078B0E0u);
    R(5) = 0;
    NV_R(31, MW_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 216;
    R(3) = R(3) + MW_LAYOUT;
    BL(0x8078B110u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 180);
        R(3) = R(30) + MW_LAYOUT;
        R(4) = R(31) + 248;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8078B13Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + MW_LAYOUT;
        R(4) = R(31) + 112;
        R(5) = 3;
        BL(0x8078B14Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + MW_LAYOUT;
        R(4) = R(31) + 140;
        R(6) = 3;
        R(5) = MW_RO_4328;
        BL(0x8078B164u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + MW_LAYOUT;
        BL(0x8078B16Cu, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + MW_LAYOUT;
        R(4) = R(31) + 184;
        R(5) = R(30) + 584;
        R(6) = 2;
        BL(0x8078B184u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = R(30) + MW_LAYOUT;
        R(4) = R(31) + 212;
        R(5) = R(30) + 592;
        R(6) = 1;
        BL(0x8078B198u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = 1;
    }
}

/* 0x8078B1C0: dMessageWindow_c::preExecute (vtable 0x80945B40 + 0x24) */
static void mw_preExecute(GM_CTX) {
    I2_FN(0x8078B1C0u);
    BL(0x8078B1D0u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8078B1E4u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8078B200: dMessageWindow_c::execute (vtable 0x80945B40 + 0x20) */
static void mw_execute(GM_CTX) {
    I2_FN(0x8078B200u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 596);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 597);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 112; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8078B23Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + MW_LAYOUT;
            BL(0x8078B244u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 180);
            R(3) = R(31) + MW_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8078B258u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8078B270: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945B40 + 0x60) */
static void mw_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078B280: dMessageWindow_c::draw (vtable 0x80945B40 + 0x2C) */
static void mw_draw(GM_CTX) {
    I2_FN(0x8078B280u);
    R(0) = gm_u8(R(3) + 596);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 597);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 172;
            BL(0x8078B2ACu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x8078B2C0: dMessageWindow_c::doDelete (vtable 0x80945B40 + 0x14) */
static void mw_doDelete(GM_CTX) {
    R(3) = R(3) + MW_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8078B2D0: dMessageWindow_c::initializeState_StartWait (its StateID's, sinit) */
static void mw_initializeState_StartWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 599, (uint8_t)R(0));
    gm_set_u8(R(3) + 600, (uint8_t)R(0));
}

/* 0x8078B2E0: dMessageWindow_c::executeState_StartWait (its StateID's, sinit) */
static void mw_executeState_StartWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 598);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + MW_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MW_SID_STARTANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078B304: (empty; no StateID or vtable here refers to it) (by use) */
static void mw_noop_8b304(GM_CTX) {
    return;
}

/* 0x8078B310: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945B40 + 0x68) */
static void mw_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078B320: dMessageWindow_c::finalizeState_StartWait (its StateID's, sinit) */
static void mw_finalizeState_StartWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 598, (uint8_t)R(0));
}

/* 0x8078B330: dMessageWindow_c::initializeState_StartAnimeEndWait (its StateID's, sinit) */
static void mw_initializeState_StartAnimeEndWait(GM_CTX) {
    I2_FN(0x8078B330u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8078B354u, hle_getMesRes__10dMessage_cFv);
    R(4) = gm_u32(R(31) + 604);
    NV_R(29, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 5);
    int skip_2 = 0;
    if (!CR_BIT(ctx, 0)) {
        if (CMPS(R(4), 12) <= 0) {
            R(3) = R(4) - 4;
            R(4) = sp + 8;
            R(5) = 16;
            R(6) = 1;
            R(7) = 0;
            BL(0x8078B384u, hle_fn_800CDDB0);
            R(4) = gm_u32(R(31) + 604);
            NV_R(30, MW_RO_4338);
            R(3) = gm_u32(R(31) + 584);
            R(0) = R(4) - 1;
            R(4) = R(29);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(8) = sp + 8;
            R(6) = gm_u32(R(30) + R(0));
            R(5) = 0;
            R(7) = 1;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x8078B3B8u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
            R(5) = gm_u32(R(31) + 604);
            R(4) = R(29);
            R(3) = gm_u32(R(31) + 588);
            R(8) = sp + 8;
            R(0) = R(5) - 1;
            R(5) = 0;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(7) = 1;
            R(6) = gm_u32(R(30) + R(0));
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x8078B3E4u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
            skip_2 = 1;
        }
    }
    if (!skip_2) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 18);
        int skip_1 = 0;
        if (!CR_BIT(ctx, 1)) {
            NV_R(28, 0);
            skip_1 = 1;
        }
        if (!skip_1) {
            if (CMPS(R(4), 19) == 0) {
                NV_R(28, 304);
                skip_1 = 1;
            }
            if (!skip_1) {
                if (CMPS(R(4), 20) == 0) {
                    NV_R(28, 305);
                }
            }
        }
        R(0) = R(4) - 1;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(31) + 584);
        NV_R(30, MW_RO_4338);
        R(4) = R(29);
        R(6) = gm_u32(R(30) + R(0));
        R(5) = R(28);
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8078B440u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(6) = gm_u32(R(31) + 604);
        R(4) = R(29);
        R(3) = gm_u32(R(31) + 588);
        R(5) = R(28);
        R(0) = R(6) - 1;
        R(7) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(6) = gm_u32(R(30) + R(0));
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8078B468u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    }
    R(3) = R(31) + MW_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8078B478u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(4) = gm_u32(R(31) + 580);
    R(3) = 1;
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(0) = gm_u32(R(31) + 604);
    gm_set_u8(R(31) + 600, (uint8_t)R(3));
    if (CMPS(R(0), 4) == 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u8(STAGE_FLAG_21E);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(3) = 0x80430000u;
        R(4) = 126;
        R(3) = gm_u32(R(3) - 23416);
        R(5) = 1;
        BL(0x8078B4C4u, hle_startSystemSe__11SndAudioMgrFUiUl);
        return;
    }
    R(3) = 0x80430000u;
    R(4) = 126;
    R(3) = gm_u32(R(3) - 23416);
    R(5) = 1;
    BL(0x8078B4DCu, hle_startSystemSe__11SndAudioMgrFUiUl);
}

/* 0x8078B500: dMessageWindow_c::executeState_StartAnimeEndWait (its StateID's, sinit) */
static void mw_executeState_StartAnimeEndWait(GM_CTX) {
    I2_FN(0x8078B500u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MW_LAYOUT;
    BL(0x8078B520u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MW_STATE);
        R(3) = R(31) + MW_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MW_SID_EXITWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078B544u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078B560: dMessageWindow_c::finalizeState_StartAnimeEndWait (its StateID's, sinit) */
static void mw_finalizeState_StartAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 600, (uint8_t)R(0));
    R(4) = 1;
    R(3) = R(3) + MW_LAYOUT;
    hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(ctx, base); return;
}

/* 0x8078B580: dMessageWindow_c::initializeState_ExitWait (its StateID's, sinit) */
static void mw_initializeState_ExitWait(GM_CTX) {
    return;
}

/* 0x8078B590: dMessageWindow_c::executeState_ExitWait (its StateID's, sinit) */
static void mw_executeState_ExitWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 599);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + MW_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MW_SID_EXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078B5B4: (empty; no StateID or vtable here refers to it) (by use) */
static void mw_noop_8b5b4(GM_CTX) {
    return;
}

/* 0x8078B5C0: dMessageWindow_c::finalizeState_ExitWait (its StateID's, sinit) */
static void mw_finalizeState_ExitWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 599, (uint8_t)R(0));
}

/* 0x8078B5D0: dMessageWindow_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void mw_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078B5D0u);
    R(4) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + MW_LAYOUT;
    BL(0x8078B5F0u, hle_fn_800C9490);
    R(3) = R(31) + MW_LAYOUT;
    R(4) = 2;
    R(5) = 0;
    BL(0x8078B600u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 600, (uint8_t)R(0));
}

/* 0x8078B620: dMessageWindow_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void mw_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078B620u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MW_LAYOUT;
    BL(0x8078B640u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MW_STATE);
        R(3) = R(31) + MW_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MW_SID_STARTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078B664u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078B680: dMessageWindow_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void mw_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 600, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 580);
    gm_set_u8(R(3) + 597, (uint8_t)R(0));
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
}

/* 0x8078B6A0: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void mw_stateFct_build(GM_CTX) {
    I2_FN(0x8078B6A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8078B6D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8078B700: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void mw_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8078B710: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void mw_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078B730: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void mw_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078B750: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void mw_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078B770: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945B40 + 0x5C) */
static void mw_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078B780: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945B40 + 0x64) */
static void mw_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078B790: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945B40 + 0x6C) */
static void mw_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078B7A0: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945B40 + 0x70) */
static void mw_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078B7B0: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945B40 + 0x74) */
static void mw_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078B7C0: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945B40 + 0x78) */
static void mw_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078B7D0: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80945B40 + 0x7C) */
static void mw_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078B870: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void mw_sinit(GM_CTX) {
    I2_FN(0x8078B870u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, MW_PROFILE);
    R(3) = R(29) + 624;
    NV_R(27, gm_u32(R(29) + 624));
    R(6) = R(29) + 636;
    R(5) = R(29) + 648;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, MW_BSS_2CD8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 768;
    R(10) = gm_u32(R(29) + 636);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 648);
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
    BL(0x8078B8F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, MW_DATA_5DD0);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80790000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 17488;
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
    BL(0x8078B95Cu, __register_global_object_8076D820);
    R(3) = R(29) + 660;
    R(6) = R(29) + 672;
    R(5) = R(29) + 684;
    NV_R(27, gm_u32(R(29) + 660));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 804;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 672);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 684);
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
    BL(0x8078B9BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 17488;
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
    BL(0x8078BA18u, __register_global_object_8076D820);
    R(3) = R(29) + 696;
    R(6) = R(29) + 708;
    R(5) = R(29) + 720;
    NV_R(27, gm_u32(R(29) + 696));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 848;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 708);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 720);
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
    BL(0x8078BA78u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 17488;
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
    BL(0x8078BAD4u, __register_global_object_8076D820);
    R(3) = R(29) + 732;
    R(6) = R(29) + 744;
    R(5) = R(29) + 756;
    NV_R(27, gm_u32(R(29) + 732));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 884;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 744);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 756);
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
    BL(0x8078BB34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 17488;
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
    BL(0x8078BB90u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x8078BCA0: the profile's build (MINI_GAME_CANNON): new dMiniGameCannon_c */
static void mc_build(GM_CTX) {
    I2_FN(0x8078BCA0u);
    R(3) = 744;
    BL(0x8078BCB4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8078BCC0u, hle_fn_2_1E520);
    }
}

/* 0x8078BCD0: dMiniGameCannon_c::dMiniGameCannon_c (by use: the build's constructor, the vtable 0x80946278) */
static void mc_ctor(GM_CTX) {
    I2_FN(0x8078BCD0u);
    NV_R(30, R(3));
    BL(0x8078BCECu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + MC_LAYOUT;
    R(4) = MC_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x8078BD00u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = MC_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = MC_STATE_FCT_VT;
    R(7) = MC_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + MC_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + MC_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = MC_SID_TITLEOPENWAIT;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x8078BD54u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 728, (uint8_t)R(31));
    R(3) = MC_VTABLE2;
    gm_set_u32(R(30) + MC_STATE, R(3));
    R(3) = R(30);
    gm_set_u8(R(30) + 729, (uint8_t)R(31));
    gm_set_u8(R(30) + 730, (uint8_t)R(31));
    gm_set_u8(R(30) + 736, (uint8_t)R(31));
}

/* 0x8078BD90: sFState_c<dMiniGameCannon_c>'s destructor (this, flags; vtable 0x80946340) (by use) */
static void mc_state_dtor(GM_CTX) {
    I2_FN(0x8078BD90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8078BDB8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8078BDD0: sFStateFct_c<dMiniGameCannon_c>'s destructor (this, flags; vtable 0x80946328) (by use) */
static void mc_stateFct_dtor(GM_CTX) {
    I2_FN(0x8078BDD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8078BDF8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8078BE10: dStateMgr_c<dMiniGameCannon_c>'s destructor (this, flags; vtable 0x809462F8) (by use) */
static void mc_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8078BE10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8078BE44u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8078BE54u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8078BE70: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void mc_sw_dtor(GM_CTX) {
    I2_FN(0x8078BE70u);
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
            BL(0x8078BEA8u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8078BEB8u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x8078BEE0: dMiniGameCannon_c::dtor (vtable 0x80946278 + 0x48) */
static void mc_dtor(GM_CTX) {
    I2_FN(0x8078BEE0u);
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
                BL(0x8078BF20u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + MC_LAYOUT;
    R(4) = -1;
    BL(0x8078BF2Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8078BF38u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8078BF48u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8078BF70: dMiniGameCannon_c::create (vtable 0x80946278 + 0x8) */
static void mc_create(GM_CTX) {
    I2_FN(0x8078BF70u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 728);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8078BF9Cu, hle_fn_2_1E890);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + MC_LAYOUT;
    BL(0x8078BFB4u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + MC_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8078BFC4u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + MC_LAYOUT;
    BL(0x8078BFCCu, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + 120);
    R(3) = R(31) + MC_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8078BFE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(6) = gm_u32(R(31) + 580);
    R(4) = 1;
    R(0) = 0;
    R(3) = 1;
    R(5) = gm_u8(R(6) + 187);
    R(5) = R(5) & 0xFEu;
    gm_set_u8(R(6) + 187, (uint8_t)R(5));
    gm_set_u8(R(31) + 728, (uint8_t)R(4));
    gm_set_u32(R(31) + 704, R(0));
    gm_set_u32(R(31) + 708, R(0));
    gm_set_u8(R(31) + 731, (uint8_t)R(0));
    gm_set_u32(R(31) + 712, R(0));
    gm_set_u8(R(31) + 732, (uint8_t)R(0));
    gm_set_u32(R(31) + 716, R(0));
    gm_set_u8(R(31) + 733, (uint8_t)R(0));
    gm_set_u32(R(31) + 720, R(0));
    gm_set_u8(R(31) + 734, (uint8_t)R(0));
}

/* 0x8078C040: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void mc_initLayout(GM_CTX) {
    I2_FN(0x8078C040u);
    R(5) = 0;
    NV_R(31, MC_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 1076;
    R(3) = R(3) + MC_LAYOUT;
    BL(0x8078C070u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + MC_LAYOUT;
        R(4) = R(31) + 1112;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8078C09Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + MC_LAYOUT;
        R(4) = R(31) + 332;
        R(5) = 9;
        BL(0x8078C0ACu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + MC_LAYOUT;
        R(4) = R(31) + 456;
        R(6) = 15;
        R(5) = MC_RO_4388;
        BL(0x8078C0C4u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + MC_LAYOUT;
        R(4) = R(31) + 592;
        R(6) = 300;
        R(5) = MC_RO_43C8;
        R(7) = 6;
        BL(0x8078C0E0u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(30) + MC_LAYOUT;
        BL(0x8078C0E8u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + MC_LAYOUT;
        R(4) = R(31) + 824;
        R(5) = R(30) + 584;
        R(6) = 18;
        BL(0x8078C100u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(30) + MC_LAYOUT;
        R(4) = R(31) + 956;
        R(5) = R(30) + 656;
        R(6) = 5;
        BL(0x8078C114u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        BL(0x8078C118u, hle_getMesRes__10dMessage_cFv);
        R(4) = R(3);
        R(3) = gm_u32(R(30) + 672);
        R(5) = 301;
        R(6) = 7;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8078C134u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = R(30) + MC_LAYOUT;
        R(4) = R(31) + 1032;
        R(5) = R(30) + 676;
        R(6) = 6;
        BL(0x8078C148u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + MC_LAYOUT;
        R(4) = R(31) + 1072;
        R(5) = R(30) + 700;
        R(6) = 1;
        BL(0x8078C15Cu, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
        R(3) = 1;
    }
}

/* 0x8078C180: dMiniGameCannon_c::preExecute (vtable 0x80946278 + 0x24) */
static void mc_preExecute(GM_CTX) {
    I2_FN(0x8078C180u);
    BL(0x8078C190u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8078C1A4u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8078C1C0: dMiniGameCannon_c::execute (vtable 0x80946278 + 0x20) */
static void mc_execute(GM_CTX) {
    I2_FN(0x8078C1C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 728);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 729);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8078C1FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + MC_LAYOUT;
            BL(0x8078C204u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + MC_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8078C218u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8078C230: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946278 + 0x60) */
static void mc_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078C240: dMiniGameCannon_c::draw (vtable 0x80946278 + 0x2C) */
static void mc_draw(GM_CTX) {
    I2_FN(0x8078C240u);
    R(0) = gm_u8(R(3) + 728);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 729);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x8078C26Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x8078C280: dMiniGameCannon_c::doDelete (vtable 0x80946278 + 0x14) */
static void mc_doDelete(GM_CTX) {
    R(3) = R(3) + MC_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8078C290: (this, i): the prize of slot i - the table at rodata 0x809343E0 (16 bytes a round), by the round (+ 724) (by use) */
static void mc_prizeAt(GM_CTX) {
    R(6) = gm_u32(R(3) + 724);
    R(5) = MC_RO_43E0;
    R(3) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = R(6) - 1;
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(0) = R(5) + R(0);
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x8078C2C0: probably the results: for each player shown (+ 731 ..), its prize (mc_prizeAt; 18 none), the prize's picture and the panes placed (by use) */
static void mc_dispResults(GM_CTX) {
    I2_FN(0x8078C2C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(4) = 0x80930000u;
    LFS(31, F_0);
    NV_R(28, R(3));
    NV_R(31, PY_PLAYER_TYPE);
    NV_R(30, 0);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(28) + R(29);
        R(0) = gm_u8(R(3) + 731);
        if (CMPS(R(0), 0) != 0) {
            NV_R(24, gm_u32(R(31) + 0));
            R(3) = R(28);
            R(4) = R(30);
            BL(0x8078C318u, hle_fn_2_1EAE0);
            if (CMPS(R(3), 18) != 0) {
                R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(0) = rotl32(R(24), 2) & 0xFFFFFFFCu;
                NV_R(25, R(28) + R(3));
                STFS(sp + 24, 31);
                R(4) = gm_u32(R(25) + 584);
                NV_R(24, R(28) + R(0));
                NV_R(26, gm_u32(R(24) + 640));
                NV_R(30, R(30) + 1);
                R(0) = gm_u32(R(4) + 144);
                gm_set_u32(sp + 44, R(0));
                R(3) = gm_u32(R(4) + 132);
                NV_R(27, gm_u32(R(4) + 136));
                R(12) = gm_u32(R(4) + 140);
                R(11) = gm_u32(R(4) + 148);
                R(10) = gm_u32(R(4) + 152);
                R(9) = gm_u32(R(4) + 156);
                R(0) = gm_u32(R(4) + 160);
                R(8) = gm_u32(R(4) + 164);
                R(7) = gm_u32(R(4) + 168);
                R(6) = gm_u32(R(4) + 172);
                R(5) = gm_u32(R(4) + 176);
                LFS(3, sp + 44);
                gm_set_u32(sp + 60, R(0));
                LFS(2, sp + 60);
                STFS(R(26) + 44, 3);
                STFS(R(26) + 48, 2);
                STFS(R(26) + 52, 31);
                gm_set_u32(sp + 32, R(3));
                R(4) = gm_u32(R(25) + 584);
                LFS(1, sp + 32);
                gm_set_u32(sp + 52, R(10));
                R(3) = gm_u32(R(24) + 676);
                R(0) = gm_u8(R(4) + 185);
                gm_set_u8(R(3) + 184, (uint8_t)R(0));
                LFS(0, sp + 52);
                R(3) = gm_u32(R(24) + 640);
                gm_set_u32(sp + 36, R(27));
                STFS(R(3) + 68, 1);
                STFS(R(3) + 72, 0);
                R(4) = gm_u32(R(25) + 584);
                R(3) = gm_u32(R(24) + 656);
                R(0) = gm_u8(R(4) + 185);
                gm_set_u32(sp + 40, R(12));
                gm_set_u32(sp + 48, R(11));
                gm_set_u32(sp + 56, R(9));
                gm_set_u32(sp + 64, R(8));
                gm_set_u32(sp + 68, R(7));
                gm_set_u32(sp + 72, R(6));
                gm_set_u32(sp + 76, R(5));
                STFS(sp + 16, 3);
                STFS(sp + 20, 2);
                STFS(sp + 8, 1);
                STFS(sp + 12, 0);
                gm_set_u8(R(3) + 184, (uint8_t)R(0));
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 112;
}

/* 0x8078C430: the message into its text box (dMessage_c::getMesRes, WriteBMGToTextBox) (by use) */
static void mc_writeMessage(GM_CTX) {
    I2_FN(0x8078C430u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(26, R(3));
    BL(0x8078C44Cu, hle_getMesRes__10dMessage_cFv);
    NV_R(28, R(3));
    NV_R(30, PY_PLAYER_TYPE);
    NV_R(27, 0);
    NV_R(31, 0x66660000u);
    for (;;) {
        R(3) = R(26) + R(27);
        R(0) = gm_u8(R(3) + 731);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(30) + 0);
            R(5) = R(31) + 26215;
            R(6) = 1;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            NV_R(29, R(26) + R(0));
            R(3) = gm_u32(R(29) + 708);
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
            R(4) = sp + 8;
            R(5) = 16;
            R(7) = 0;
            BL(0x8078C4BCu, hle_fn_800CDDB0);
            R(3) = gm_u32(R(29) + 656);
            R(4) = R(28);
            R(8) = sp + 8;
            R(5) = 300;
            R(6) = 4;
            R(7) = 1;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x8078C4DCu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        }
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(27), 5) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x8078C510: whether one of the four (+ 708 / + 712, then + 716 / + 720) is set (by use) */
static void mc_anyHit(GM_CTX) {
    R(0) = gm_u32(R(3) + 708);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(3) + 712);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(3) = R(3) + 8;
    R(0) = gm_u32(R(3) + 708);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(3) + 712);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x8078C570: dMiniGameCannon_c::initializeState_TitleOpenWait (its StateID's, sinit) */
static void mc_initializeState_TitleOpenWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 580);
    R(0) = 0;
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    gm_set_u8(R(3) + 737, (uint8_t)R(0));
    gm_set_u8(R(3) + 738, (uint8_t)R(0));
}

/* 0x8078C590: dMiniGameCannon_c::executeState_TitleOpenWait (its StateID's, sinit) */
static void mc_executeState_TitleOpenWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 736);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0;
    gm_set_u8(R(3) + 736, (uint8_t)R(0));
    R(4) = 0x80990000u;
    { uint32_t ea_ = R(3) + MC_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 11816;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078C5BC: (empty; no StateID or vtable here refers to it) (by use) */
static void mc_noop_8c5bc(GM_CTX) {
    return;
}

/* 0x8078C5C0: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946278 + 0x68) */
static void mc_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078C5D0: dMiniGameCannon_c::finalizeState_TitleOpenWait (its StateID's, sinit) */
static void mc_finalizeState_TitleOpenWait(GM_CTX) {
    return;
}

/* 0x8078C5E0: dMiniGameCannon_c::initializeState_TitleOpenAnimeEndWait (its StateID's, sinit) */
static void mc_initializeState_TitleOpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8078C5E0u);
    R(0) = 255;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 580);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 692);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 624);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 628);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 636);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 700);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 696);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 640);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 644);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 648);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 652);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(4) = gm_u32(R(3) + 632);
    R(3) = R(3) + MC_LAYOUT;
    gm_set_u8(R(4) + 184, (uint8_t)R(0));
    BL(0x8078C6C0u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + MC_LAYOUT;
    R(4) = 11;
    R(5) = 0;
    BL(0x8078C6D0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 737, (uint8_t)R(0));
}

/* 0x8078C6F0: dMiniGameCannon_c::executeState_TitleOpenAnimeEndWait (its StateID's, sinit) */
static void mc_executeState_TitleOpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8078C6F0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MC_LAYOUT;
    BL(0x8078C710u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MC_STATE);
        R(3) = R(31) + MC_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MC_SID_TITLEDISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078C734u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078C750: dMiniGameCannon_c::finalizeState_TitleOpenAnimeEndWait (its StateID's, sinit) */
static void mc_finalizeState_TitleOpenAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 737, (uint8_t)R(0));
}

/* 0x8078C760: dMiniGameCannon_c::initializeState_TitleDisp (its StateID's, sinit) */
static void mc_initializeState_TitleDisp(GM_CTX) {
    R(4) = 12;
    R(3) = R(3) + MC_LAYOUT;
    hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(ctx, base); return;
}

/* 0x8078C770: dMiniGameCannon_c::executeState_TitleDisp (its StateID's, sinit) */
static void mc_executeState_TitleDisp(GM_CTX) {
    R(0) = gm_u8(R(3) + 738);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + MC_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MC_SID_TITLEEXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078C794: (empty; no StateID or vtable here refers to it) (by use) */
static void mc_noop_8c794(GM_CTX) {
    return;
}

/* 0x8078C7A0: dMiniGameCannon_c::finalizeState_TitleDisp (its StateID's, sinit) */
static void mc_finalizeState_TitleDisp(GM_CTX) {
    R(4) = 12;
    R(3) = R(3) + MC_LAYOUT;
    hle_fn_800C9490(ctx, base); return;
}

/* 0x8078C7B0: dMiniGameCannon_c::initializeState_TitleExitAnimeEndWait (its StateID's, sinit) */
static void mc_initializeState_TitleExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078C7B0u);
    R(4) = 13;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + MC_LAYOUT;
    BL(0x8078C7D4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 737, (uint8_t)R(0));
}

/* 0x8078C7F0: dMiniGameCannon_c::executeState_TitleExitAnimeEndWait (its StateID's, sinit) */
static void mc_executeState_TitleExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078C7F0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MC_LAYOUT;
    BL(0x8078C810u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 729, (uint8_t)R(0));
        R(3) = R(31) + MC_STATE;
        R(12) = gm_u32(R(31) + MC_STATE);
        R(4) = MC_SID_STARTWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8078C83Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078C850: dMiniGameCannon_c::finalizeState_TitleExitAnimeEndWait (its StateID's, sinit) */
static void mc_finalizeState_TitleExitAnimeEndWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 580);
    R(0) = 0;
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 692);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 624);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 628);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 700);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 696);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    gm_set_u8(R(3) + 737, (uint8_t)R(0));
    gm_set_u8(R(3) + 735, (uint8_t)R(0));
    gm_set_u8(R(3) + 739, (uint8_t)R(0));
    gm_set_u8(R(3) + 740, (uint8_t)R(0));
}

/* 0x8078C8E0: dMiniGameCannon_c::initializeState_StartWait (its StateID's, sinit) */
static void mc_initializeState_StartWait(GM_CTX) {
    return;
}

/* 0x8078C8F0: dMiniGameCannon_c::executeState_StartWait (its StateID's, sinit) */
static void mc_executeState_StartWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 730);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0;
    gm_set_u8(R(3) + 730, (uint8_t)R(0));
    R(4) = 0x80990000u;
    { uint32_t ea_ = R(3) + MC_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 12072;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078C91C: (empty; no StateID or vtable here refers to it) (by use) */
static void mc_noop_8c91c(GM_CTX) {
    return;
}

/* 0x8078C920: dMiniGameCannon_c::finalizeState_StartWait (its StateID's, sinit) */
static void mc_finalizeState_StartWait(GM_CTX) {
    I2_FN(0x8078C920u);
    NV_R(31, 1);
    NV_R(30, 0);
    NV_R(29, 0);
    NV_R(28, R(3));
    gm_set_u32(R(3) + 724, R(30));
    for (;;) {
        R(3) = R(29);
        BL(0x8078C958u, PlayerEnterCheck__8dGameComFi_800B4710);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(28) + R(29);
            gm_set_u8(R(3) + 731, (uint8_t)R(31));
            R(3) = gm_u32(R(28) + 724);
            R(0) = R(3) + 1;
            gm_set_u32(R(28) + 724, R(0));
        } else {
            R(3) = R(28) + R(29);
            gm_set_u8(R(3) + 731, (uint8_t)R(30));
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8078C9B0: dMiniGameCannon_c::initializeState_OpenAnimeEndWait (its StateID's, sinit) */
static void mc_initializeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8078C9B0u);
    NV_R(30, R(3));
    R(3) = R(3) + MC_LAYOUT;
    BL(0x8078C9D0u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = gm_u32(R(30) + 580);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(0) = gm_u32(R(30) + 704);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_3 = 0;
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 624);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 628);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 636);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 640);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 644);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 648);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(30) + 652);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        skip_3 = 1;
    }
    if (!skip_3) {
        R(4) = gm_u32(R(30) + 624);
        R(3) = R(30);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        BL(0x8078CA80u, hle_fn_2_1ED60);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(30) + 640);
            NV_R(31, 0);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 644);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 648);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 652);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            for (;;) {
                R(3) = R(30) + MC_LAYOUT;
                R(4) = R(31) + 3;
                R(5) = 0;
                BL(0x8078CAECu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
                NV_R(31, R(31) + 1);
                if (CMPS(R(31), 4) >= 0) break;
                GM_LOOP();
            }
            R(3) = gm_u32(R(30) + 628);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 636);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            skip_3 = 1;
        }
        if (!skip_3) {
            R(3) = gm_u32(R(30) + 628);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 636);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 640);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 644);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 648);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(30) + 652);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        }
    }
    R(3) = R(30) + MC_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8078CB94u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(30) + 737, (uint8_t)R(0));
}

/* 0x8078CBC0: dMiniGameCannon_c::executeState_OpenAnimeEndWait (its StateID's, sinit) */
static void mc_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8078CBC0u);
    NV_R(31, MC_BSS_2DD8);
    NV_R(30, R(3));
    R(3) = R(3) + MC_LAYOUT;
    BL(0x8078CBE8u, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(30) + 704);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(30) + MC_STATE);
            R(3) = R(30) + MC_STATE;
            R(4) = R(31) + 400;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8078CC14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(3) = R(30);
            BL(0x8078CC20u, hle_fn_2_1ED60);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + MC_STATE);
                R(3) = R(30) + MC_STATE;
                R(4) = R(31) + 464;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8078CC40u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(30) + MC_STATE);
                R(3) = R(30) + MC_STATE;
                R(4) = R(31) + 528;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8078CC5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x8078CC80: dMiniGameCannon_c::finalizeState_OpenAnimeEndWait (its StateID's, sinit) */
static void mc_finalizeState_OpenAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 737, (uint8_t)R(0));
}

/* 0x8078CC90: dMiniGameCannon_c::initializeState_NowDisp (its StateID's, sinit) */
static void mc_initializeState_NowDisp(GM_CTX) {
    R(4) = 2;
    R(3) = R(3) + MC_LAYOUT;
    hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(ctx, base); return;
}

/* 0x8078CCA0: dMiniGameCannon_c::executeState_NowDisp (its StateID's, sinit) */
static void mc_executeState_NowDisp(GM_CTX) {
    R(0) = gm_u8(R(3) + 739);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + MC_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MC_SID_EXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078CCC4: (empty; no StateID or vtable here refers to it) (by use) */
static void mc_noop_8ccc4(GM_CTX) {
    return;
}

/* 0x8078CCD0: dMiniGameCannon_c::finalizeState_NowDisp (its StateID's, sinit) */
static void mc_finalizeState_NowDisp(GM_CTX) {
    R(4) = 2;
    R(3) = R(3) + MC_LAYOUT;
    hle_fn_800C9490(ctx, base); return;
}

/* 0x8078CCE0: dMiniGameCannon_c::initializeState_ResultDispAnimeEndWait (its StateID's, sinit) */
static void mc_initializeState_ResultDispAnimeEndWait(GM_CTX) {
    I2_FN(0x8078CCE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, R(3));
    BL(0x8078CCFCu, hle_fn_2_1EB10);
    R(3) = R(31);
    BL(0x8078CD04u, hle_fn_2_1EC80);
    NV_R(28, 0);
    NV_R(30, PY_PLAYER_TYPE);
    for (;;) {
        R(3) = R(31) + R(28);
        NV_R(27, gm_u32(R(30) + 0));
        R(0) = gm_u8(R(3) + 731);
        if (CMPS(R(0), 0) != 0) {
            R(0) = rotl32(R(27), 2) & 0xFFFFFFFCu;
            R(4) = R(27);
            NV_R(29, R(31) + R(0));
            R(3) = gm_u32(R(29) + 656);
            BL(0x8078CD38u, Player1upColor__8dGameComFP12LytTextBox_ci_800B4730);
            R(3) = R(31) + MC_LAYOUT;
            R(4) = R(27) + 3;
            R(5) = 0;
            BL(0x8078CD48u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            R(3) = gm_u32(R(29) + 640);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        } else {
            R(0) = rotl32(R(27), 2) & 0xFFFFFFFCu;
            R(3) = R(31) + R(0);
            R(3) = gm_u32(R(3) + 640);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        }
        NV_R(28, R(28) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = 1;
    gm_set_u8(R(31) + 737, (uint8_t)R(0));
    R(11) = sp + 32;
}

/* 0x8078CDB0: dMiniGameCannon_c::executeState_ResultDispAnimeEndWait (its StateID's, sinit) */
static void mc_executeState_ResultDispAnimeEndWait(GM_CTX) {
    I2_FN(0x8078CDB0u);
    NV_R(31, R(3));
    R(3) = R(3) + MC_LAYOUT;
    BL(0x8078CDCCu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MC_STATE);
        R(3) = R(31) + MC_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MC_SID_RESULTNOWDISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078CDF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078CE10: dMiniGameCannon_c::finalizeState_ResultDispAnimeEndWait (its StateID's, sinit) */
static void mc_finalizeState_ResultDispAnimeEndWait(GM_CTX) {
    I2_FN(0x8078CE10u);
    NV_R(31, R(3));
    R(3) = R(3) + MC_LAYOUT;
    BL(0x8078CE2Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 737, (uint8_t)R(0));
}

/* 0x8078CE50: dMiniGameCannon_c::initializeState_ResultNowDisp (its StateID's, sinit) */
static void mc_initializeState_ResultNowDisp(GM_CTX) {
    I2_FN(0x8078CE50u);
    NV_R(29, R(3));
    BL(0x8078CE70u, hle_fn_2_1ED60);
    if (CMPS(R(3), 0) != 0) {
        NV_R(30, 0);
        NV_R(31, PY_PLAYER_TYPE);
        for (;;) {
            R(3) = R(29) + R(30);
            R(4) = gm_u32(R(31) + 0);
            R(0) = gm_u8(R(3) + 731);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(29) + MC_LAYOUT;
                R(4) = R(4) + 7;
                BL(0x8078CEA4u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
            }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 4);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
    }
}

/* 0x8078CED0: dMiniGameCannon_c::executeState_ResultNowDisp (its StateID's, sinit) */
static void mc_executeState_ResultNowDisp(GM_CTX) {
    R(0) = gm_u8(R(3) + 740);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + MC_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MC_SID_EXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078CEF4: (empty; no StateID or vtable here refers to it) (by use) */
static void mc_noop_8cef4(GM_CTX) {
    return;
}

/* 0x8078CF00: dMiniGameCannon_c::finalizeState_ResultNowDisp (its StateID's, sinit) */
static void mc_finalizeState_ResultNowDisp(GM_CTX) {
    I2_FN(0x8078CF00u);
    NV_R(31, R(3));
    BL(0x8078CF18u, hle_fn_2_1ED60);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + MC_LAYOUT;
        BL(0x8078CF28u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    }
}

/* 0x8078CF40: dMiniGameCannon_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void mc_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078CF40u);
    R(4) = 14;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + MC_LAYOUT;
    BL(0x8078CF64u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 737, (uint8_t)R(0));
}

/* 0x8078CF80: dMiniGameCannon_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void mc_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078CF80u);
    NV_R(31, R(3));
    BL(0x8078CF98u, hle_fn_2_1EB10);
    R(3) = R(31) + MC_LAYOUT;
    R(4) = -1;
    BL(0x8078CFA4u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 729, (uint8_t)R(0));
        R(3) = R(31) + MC_STATE;
        R(12) = gm_u32(R(31) + MC_STATE);
        R(4) = MC_SID_STARTWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8078CFD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078CFF0: dMiniGameCannon_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void mc_finalizeState_ExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 737, (uint8_t)R(0));
}

/* 0x8078D000: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void mc_stateFct_build(GM_CTX) {
    I2_FN(0x8078D000u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8078D030u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8078D060: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void mc_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8078D070: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void mc_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078D090: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void mc_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078D0B0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void mc_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078D0D0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946278 + 0x5C) */
static void mc_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078D0E0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946278 + 0x64) */
static void mc_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078D0F0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946278 + 0x6C) */
static void mc_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078D100: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946278 + 0x70) */
static void mc_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078D110: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946278 + 0x74) */
static void mc_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078D120: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946278 + 0x78) */
static void mc_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078D130: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946278 + 0x7C) */
static void mc_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078D1D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void mc_sinit(GM_CTX) {
    I2_FN(0x8078D1D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 400;
    NV_R(29, MC_PROFILE);
    R(3) = R(29) + 1488;
    NV_R(27, gm_u32(R(29) + 1488));
    R(6) = R(29) + 1500;
    R(5) = R(29) + 1512;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, MC_BSS_2DD8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1848;
    R(10) = gm_u32(R(29) + 1500);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1512);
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
    BL(0x8078D254u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 356));
    NV_R(30, MC_DATA_6700);
    R(12) = gm_u32(sp + 360);
    NV_R(31, 0x80790000u);
    R(11) = gm_u32(sp + 364);
    R(4) = R(31) - 9872;
    R(10) = gm_u32(sp + 344);
    R(5) = R(28) + 0;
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
    BL(0x8078D2BCu, __register_global_object_8076D820);
    R(3) = R(29) + 1524;
    R(6) = R(29) + 1536;
    R(5) = R(29) + 1548;
    NV_R(27, gm_u32(R(29) + 1524));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1892;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 1536);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1548);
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
    BL(0x8078D31Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) - 9872;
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
    BL(0x8078D378u, __register_global_object_8076D820);
    R(3) = R(29) + 1560;
    R(6) = R(29) + 1572;
    R(5) = R(29) + 1584;
    NV_R(27, gm_u32(R(29) + 1560));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1944;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 1572);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1584);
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
    BL(0x8078D3D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) - 9872;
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
    BL(0x8078D434u, __register_global_object_8076D820);
    R(3) = R(29) + 1596;
    R(6) = R(29) + 1608;
    R(5) = R(29) + 1620;
    NV_R(27, gm_u32(R(29) + 1596));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1984;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1608);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1620);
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
    BL(0x8078D494u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) - 9872;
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
    BL(0x8078D4F0u, __register_global_object_8076D820);
    R(3) = R(29) + 1632;
    R(6) = R(29) + 1644;
    R(5) = R(29) + 1656;
    NV_R(27, gm_u32(R(29) + 1632));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2036;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1644);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1656);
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
    BL(0x8078D550u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) - 9872;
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
    BL(0x8078D5ACu, __register_global_object_8076D820);
    R(3) = R(29) + 1668;
    R(6) = R(29) + 1680;
    R(5) = R(29) + 1692;
    NV_R(27, gm_u32(R(29) + 1668));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2076;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 1680);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1692);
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
    BL(0x8078D60Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) - 9872;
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
    BL(0x8078D668u, __register_global_object_8076D820);
    R(3) = R(29) + 1704;
    R(6) = R(29) + 1716;
    R(5) = R(29) + 1728;
    NV_R(27, gm_u32(R(29) + 1704));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2120;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 1716);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1728);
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
    BL(0x8078D6C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) - 9872;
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
    BL(0x8078D724u, __register_global_object_8076D820);
    R(3) = R(29) + 1740;
    R(6) = R(29) + 1752;
    R(5) = R(29) + 1764;
    NV_R(27, gm_u32(R(29) + 1740));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2156;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 1752);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1764);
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
    BL(0x8078D784u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 9872;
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
    BL(0x8078D7E0u, __register_global_object_8076D820);
    R(3) = R(29) + 1776;
    R(6) = R(29) + 1788;
    R(5) = R(29) + 1800;
    NV_R(27, gm_u32(R(29) + 1776));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2208;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(29) + 1788);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1800);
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
    BL(0x8078D840u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 9872;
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
    BL(0x8078D89Cu, __register_global_object_8076D820);
    R(3) = R(29) + 1812;
    R(6) = R(29) + 1824;
    R(5) = R(29) + 1836;
    NV_R(27, gm_u32(R(29) + 1812));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 2252;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 592;
    R(10) = gm_u32(R(29) + 1824);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1836);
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
    BL(0x8078D8FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 592;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 9872;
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
    BL(0x8078D958u, __register_global_object_8076D820);
    R(11) = sp + 400;
}

/* 0x8078DA60: the profile's build (MINI_GAME_WIRE): new dMiniGameWire_c */
static void mg_build(GM_CTX) {
    I2_FN(0x8078DA60u);
    R(3) = 900;
    BL(0x8078DA74u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8078DA80u, hle_fn_2_202E0);
    }
}

/* 0x8078DA90: dMiniGameWire_c::dMiniGameWire_c (by use: the build's constructor, the vtable 0x80946F40) */
static void mg_ctor(GM_CTX) {
    I2_FN(0x8078DA90u);
    NV_R(30, R(3));
    BL(0x8078DAACu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + MG_LAYOUT;
    R(4) = MG_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x8078DAC0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = MG_STATE_MGR_VT;
    R(9) = STATE_ID_CHK_VT;
    R(8) = MG_STATE_FCT_VT;
    R(7) = MG_STATE_VT;
    NV_R(31, 0);
    gm_set_u32(R(30) + MG_STATE, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + MG_STATE_MGR;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = MG_SID_TITLEOPENWAIT;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x8078DB14u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + 888, (uint8_t)R(31));
    R(3) = MG_VTABLE2;
    gm_set_u32(R(30) + MG_STATE, R(3));
    R(3) = R(30);
    gm_set_u8(R(30) + 889, (uint8_t)R(31));
    gm_set_u8(R(30) + 890, (uint8_t)R(31));
    gm_set_u8(R(30) + 892, (uint8_t)R(31));
}

/* 0x8078DB50: sFState_c<dMiniGameWire_c>'s destructor (this, flags; vtable 0x80947008) (by use) */
static void mg_state_dtor(GM_CTX) {
    I2_FN(0x8078DB50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8078DB78u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8078DB90: sFStateFct_c<dMiniGameWire_c>'s destructor (this, flags; vtable 0x80946FF0) (by use) */
static void mg_stateFct_dtor(GM_CTX) {
    I2_FN(0x8078DB90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8078DBB8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8078DBD0: dStateMgr_c<dMiniGameWire_c>'s destructor (this, flags; vtable 0x80946FC0) (by use) */
static void mg_stateMgr_dtor(GM_CTX) {
    I2_FN(0x8078DBD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8078DC04u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8078DC14u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8078DC30: the dStateMgr_c-like member's destructor (this, flags; the vtable after the class's, + 0x50): its dStateMgrBase_c (+ 24) */
static void mg_sw_dtor(GM_CTX) {
    I2_FN(0x8078DC30u);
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
            BL(0x8078DC68u, hle___dt__15dStateMgrBase_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8078DC78u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x8078DCA0: dMiniGameWire_c::dtor (vtable 0x80946F40 + 0x48) */
static void mg_dtor(GM_CTX) {
    I2_FN(0x8078DCA0u);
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
                BL(0x8078DCE0u, hle___dt__15dStateMgrBase_cFv);
            }
        }
    }
    R(3) = R(30) + MG_LAYOUT;
    R(4) = -1;
    BL(0x8078DCECu, hle___dt__Q23m2d13EmbedLayout_cFv);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8078DCF8u, __dt__7dBase_cFv_8006C490);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x8078DD08u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x8078DD30: dMiniGameWire_c::create (vtable 0x80946F40 + 0x8) */
static void mg_create(GM_CTX) {
    I2_FN(0x8078DD30u);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 888);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8078DD64u, hle_fn_2_206B0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(29) + MG_LAYOUT;
    BL(0x8078DD7Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(29) + MG_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8078DD8Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(29) + MG_LAYOUT;
    BL(0x8078DD94u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(29) + 120);
    R(3) = R(29) + MG_LAYOUT;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8078DDA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(29) + 580);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    BL(0x8078DDBCu, hle_getMesRes__10dMessage_cFv);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(5) = gm_u32(DAPYMNG_C_MNUM);
    R(0) = 5;
    R(3) = gm_u32(R(29) + 772);
    R(4) = R(31);
    R(6) = R(5) - 1;
    { uint32_t a_ = R(5); R(5) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
    R(6) = ~(R(6) | R(5));
    R(7) = 0;
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(6) = (v_ >> 31); }
    R(5) = 301;
    NV_R(30, R(0) & ~R(6));
    R(6) = R(30);
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8078DDFCu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(29) + 776);
    R(4) = R(31);
    R(6) = R(30);
    R(5) = 301;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8078DE18u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(0) = 0;
    R(3) = 1;
    gm_set_u8(R(29) + 888, (uint8_t)R(3));
    R(3) = 1;
    gm_set_u32(R(29) + 852, R(0));
    gm_set_u32(R(29) + 856, R(0));
    gm_set_u32(R(29) + 860, R(0));
    gm_set_u32(R(29) + 864, R(0));
    gm_set_u32(R(29) + 868, R(0));
}

/* 0x8078DE60: the layout: its archive, animations, groups, panes .. (m2d::EmbedLayout_c) (by use) */
static void mg_initLayout(GM_CTX) {
    I2_FN(0x8078DE60u);
    R(5) = 0;
    NV_R(31, MG_PROFILE);
    NV_R(30, R(3));
    R(4) = R(31) + 2000;
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078DE90u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + MG_LAYOUT;
        R(4) = R(31) + 2032;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8078DEBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + MG_LAYOUT;
        R(4) = R(31) + 528;
        R(5) = 15;
        BL(0x8078DECCu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(3) = R(30) + MG_LAYOUT;
        R(4) = R(31) + 744;
        R(6) = 27;
        R(5) = MG_RO_4428;
        BL(0x8078DEE4u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(3) = R(30) + MG_LAYOUT;
        R(4) = R(31) + 964;
        R(6) = 301;
        R(5) = MG_RO_4494;
        R(7) = 9;
        BL(0x8078DF00u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = R(30) + MG_LAYOUT;
        BL(0x8078DF08u, CBGetBytesAvailableForRead_80007220);
        gm_set_u32(R(30) + 580, R(3));
        R(3) = R(30) + MG_LAYOUT;
        R(4) = R(31) + 1408;
        R(5) = R(30) + 584;
        R(6) = 40;
        BL(0x8078DF20u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
        R(3) = R(30) + MG_LAYOUT;
        R(4) = R(31) + 1676;
        R(5) = R(30) + 744;
        R(6) = 9;
        BL(0x8078DF34u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
        R(3) = R(30) + MG_LAYOUT;
        R(4) = R(31) + 1904;
        R(5) = R(30) + 780;
        R(6) = 15;
        BL(0x8078DF48u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
        R(3) = R(30) + MG_LAYOUT;
        R(4) = R(31) + 1992;
        R(5) = R(30) + 840;
        R(6) = 2;
        BL(0x8078DF5Cu, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
        R(3) = 1;
    }
}

/* 0x8078DF80: dMiniGameWire_c::preExecute (vtable 0x80946F40 + 0x24) */
static void mg_preExecute(GM_CTX) {
    I2_FN(0x8078DF80u);
    BL(0x8078DF90u, hle_beforeExecute__7dBase_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8078DFA4u, hle__Z20CheckIfWeCantDoStuffv);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x8078DFC0: dMiniGameWire_c::execute (vtable 0x80946F40 + 0x20) */
static void mg_execute(GM_CTX) {
    I2_FN(0x8078DFC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 888);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 889);
        if (CMPS(R(0), 0) != 0) {
            { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8078DFFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + MG_LAYOUT;
            BL(0x8078E004u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + MG_LAYOUT;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8078E018u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8078E030: dStateMgr_c::executeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946F40 + 0x60) */
static void mg_sw_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078E040: dMiniGameWire_c::draw (vtable 0x80946F40 + 0x2C) */
static void mg_draw(GM_CTX) {
    I2_FN(0x8078E040u);
    R(0) = gm_u8(R(3) + 888);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 889);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(3) + 112;
            BL(0x8078E06Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x8078E080: dMiniGameWire_c::doDelete (vtable 0x80946F40 + 0x14) */
static void mg_doDelete(GM_CTX) {
    R(3) = R(3) + MG_LAYOUT;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8078E090: (this, i): the prize of slot i - its rodata table, by the round (by use) */
static void mg_prizeAt(GM_CTX) {
    R(6) = gm_u32(R(3) + 884);
    R(5) = MG_RO_44B8;
    R(3) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = R(6) - 1;
    R(0) = ((int32_t)R(0) * 28);
    R(0) = R(5) + R(0);
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x8078E0C0: probably the results: for each player shown, its prize (mg_prizeAt), the prize's picture and the panes placed (by use) */
static void mg_dispResults(GM_CTX) {
    I2_FN(0x8078E0C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(4) = 0x80930000u;
    NV_R(28, R(3));
    LFS(31, F_0_457C);
    NV_R(31, R(28));
    NV_R(30, 0);
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 856);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(28);
            R(4) = R(30);
            BL(0x8078E10Cu, hle_fn_2_208E0);
            if (CMPS(R(3), 40) != 0) {
                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                NV_R(26, gm_u32(R(31) + 716));
                NV_R(25, R(28) + R(0));
                STFS(sp + 24, 31);
                R(4) = gm_u32(R(25) + 584);
                NV_R(30, R(30) + 1);
                R(0) = gm_u32(R(4) + 144);
                gm_set_u32(sp + 44, R(0));
                R(3) = gm_u32(R(4) + 132);
                NV_R(27, gm_u32(R(4) + 136));
                R(12) = gm_u32(R(4) + 140);
                R(11) = gm_u32(R(4) + 148);
                R(10) = gm_u32(R(4) + 152);
                R(9) = gm_u32(R(4) + 156);
                R(0) = gm_u32(R(4) + 160);
                R(8) = gm_u32(R(4) + 164);
                R(7) = gm_u32(R(4) + 168);
                R(6) = gm_u32(R(4) + 172);
                R(5) = gm_u32(R(4) + 176);
                LFS(3, sp + 44);
                gm_set_u32(sp + 60, R(0));
                LFS(2, sp + 60);
                STFS(R(26) + 44, 3);
                STFS(R(26) + 48, 2);
                STFS(R(26) + 52, 31);
                gm_set_u32(sp + 32, R(3));
                R(4) = gm_u32(R(25) + 584);
                LFS(1, sp + 32);
                gm_set_u32(sp + 52, R(10));
                R(3) = gm_u32(R(31) + 780);
                R(0) = gm_u8(R(4) + 185);
                gm_set_u8(R(3) + 184, (uint8_t)R(0));
                LFS(0, sp + 52);
                R(3) = gm_u32(R(31) + 716);
                gm_set_u32(sp + 36, R(27));
                STFS(R(3) + 68, 1);
                STFS(R(3) + 72, 0);
                R(4) = gm_u32(R(25) + 584);
                R(3) = gm_u32(R(31) + 744);
                R(0) = gm_u8(R(4) + 185);
                gm_set_u32(sp + 40, R(12));
                gm_set_u32(sp + 48, R(11));
                gm_set_u32(sp + 56, R(9));
                gm_set_u32(sp + 64, R(8));
                gm_set_u32(sp + 68, R(7));
                gm_set_u32(sp + 72, R(6));
                gm_set_u32(sp + 76, R(5));
                STFS(sp + 16, 3);
                STFS(sp + 20, 2);
                STFS(sp + 8, 1);
                STFS(sp + 12, 0);
                gm_set_u8(R(3) + 184, (uint8_t)R(0));
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(29), 7) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 112;
}

/* 0x8078E220: the message into its text box (dMessage_c::getMesRes, WriteBMGToTextBox) (by use) */
static void mg_writeMessage(GM_CTX) {
    I2_FN(0x8078E220u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    BL(0x8078E244u, hle_getMesRes__10dMessage_cFv);
    R(4) = 0x66660000u;
    NV_R(30, R(3));
    NV_R(29, 0);
    NV_R(31, R(4) + 26215);
    for (;;) {
        R(3) = gm_u32(R(28) + 856);
        R(6) = 1;
        R(0) = R(3);
        for (;;) {
            if (CMPS(R(0), 10) < 0) break;
            GM_LOOP();
            R(0) = (((int64_t)(int32_t)R(31) * (int32_t)R(0)) >> 32);
            R(6) = R(6) + 1;
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (v_ >> 2); }
            R(4) = rotl32(R(0), 1) & 0x1u;
            R(0) = R(0) + R(4);
        }
        R(4) = sp + 8;
        R(5) = 16;
        R(7) = 0;
        BL(0x8078E294u, hle_fn_800CDDB0);
        R(3) = gm_u32(R(28) + 744);
        R(4) = R(30);
        R(8) = sp + 8;
        R(5) = 301;
        R(6) = 3;
        R(7) = 1;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x8078E2B4u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        NV_R(29, R(29) + 1);
        NV_R(28, R(28) + 4);
        if (CMPS(R(29), 7) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8078E2F0: the four face panes (+ 812 .. + 824) hidden, then the one for + 848 shown (by use) */
static void mg_showFace(GM_CTX) {
    R(4) = gm_u32(R(3) + 812);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 816);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 820);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(4) = gm_u32(R(3) + 824);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, (uint8_t)R(0));
    R(0) = gm_u32(R(3) + 848);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(0), 1) == 0) {
            R(3) = gm_u32(R(3) + 816);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            return;
        }
        if (CMPS(R(0), 2) == 0) {
            R(3) = gm_u32(R(3) + 820);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            return;
        }
        if (CMPS(R(0), 3) == 0) {
            R(3) = gm_u32(R(3) + 824);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            return;
        }
        return;
    }
    R(3) = gm_u32(R(3) + 812);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x8078E3C0: dMiniGameWire_c::initializeState_TitleOpenWait (its StateID's, sinit) */
static void mg_initializeState_TitleOpenWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 580);
    R(0) = 0;
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    gm_set_u8(R(3) + 893, (uint8_t)R(0));
}

/* 0x8078E3E0: dMiniGameWire_c::executeState_TitleOpenWait (its StateID's, sinit) */
static void mg_executeState_TitleOpenWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 892);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0;
    gm_set_u8(R(3) + 892, (uint8_t)R(0));
    R(4) = 0x80990000u;
    { uint32_t ea_ = R(3) + MG_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = R(4) + 12456;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078E40C: (empty; no StateID or vtable here refers to it) (by use) */
static void mg_noop_8e40c(GM_CTX) {
    return;
}

/* 0x8078E410: dStateMgr_c::changeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946F40 + 0x68) */
static void mg_sw_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078E420: dMiniGameWire_c::finalizeState_TitleOpenWait (its StateID's, sinit) */
static void mg_finalizeState_TitleOpenWait(GM_CTX) {
    return;
}

/* 0x8078E430: dMiniGameWire_c::initializeState_TitleOpenAnimeEndWait (its StateID's, sinit) */
static void mg_initializeState_TitleOpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8078E430u);
    R(0) = 255;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 580);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 808);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 696);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 700);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 704);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 840);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 844);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 828);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 716);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 720);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 724);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 728);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 732);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 736);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(5) = gm_u32(R(3) + 740);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    R(4) = gm_u32(R(3) + 708);
    R(3) = R(3) + MG_LAYOUT;
    gm_set_u8(R(4) + 184, (uint8_t)R(0));
    BL(0x8078E550u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + MG_LAYOUT;
    R(4) = 17;
    R(5) = 0;
    BL(0x8078E560u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 893, (uint8_t)R(0));
}

/* 0x8078E580: dMiniGameWire_c::executeState_TitleOpenAnimeEndWait (its StateID's, sinit) */
static void mg_executeState_TitleOpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8078E580u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078E5A0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MG_STATE);
        R(3) = R(31) + MG_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MG_SID_TITLEDISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078E5C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078E5E0: dMiniGameWire_c::finalizeState_TitleOpenAnimeEndWait (its StateID's, sinit) */
static void mg_finalizeState_TitleOpenAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 893, (uint8_t)R(0));
}

/* 0x8078E5F0: dMiniGameWire_c::initializeState_TitleDisp (its StateID's, sinit) */
static void mg_initializeState_TitleDisp(GM_CTX) {
    I2_FN(0x8078E5F0u);
    R(4) = 18;
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078E610u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    R(0) = 0;
    gm_set_u8(R(31) + 891, (uint8_t)R(0));
    gm_set_u8(R(31) + 895, (uint8_t)R(0));
}

/* 0x8078E630: dMiniGameWire_c::executeState_TitleDisp (its StateID's, sinit) */
static void mg_executeState_TitleDisp(GM_CTX) {
    R(0) = gm_u8(R(3) + 895);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + MG_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MG_SID_TITLEEXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078E654: (empty; no StateID or vtable here refers to it) (by use) */
static void mg_noop_8e654(GM_CTX) {
    return;
}

/* 0x8078E660: dMiniGameWire_c::finalizeState_TitleDisp (its StateID's, sinit) */
static void mg_finalizeState_TitleDisp(GM_CTX) {
    R(4) = 18;
    R(3) = R(3) + MG_LAYOUT;
    hle_fn_800C9490(ctx, base); return;
}

/* 0x8078E670: dMiniGameWire_c::initializeState_TitleExitAnimeEndWait (its StateID's, sinit) */
static void mg_initializeState_TitleExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078E670u);
    R(4) = 19;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078E694u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 893, (uint8_t)R(0));
}

/* 0x8078E6B0: dMiniGameWire_c::executeState_TitleExitAnimeEndWait (its StateID's, sinit) */
static void mg_executeState_TitleExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078E6B0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078E6D0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 889, (uint8_t)R(0));
        R(3) = R(31) + MG_STATE;
        R(12) = gm_u32(R(31) + MG_STATE);
        R(4) = MG_SID_STARTWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8078E6FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078E710: dMiniGameWire_c::finalizeState_TitleExitAnimeEndWait (its StateID's, sinit) */
static void mg_finalizeState_TitleExitAnimeEndWait(GM_CTX) {
    R(5) = gm_u32(R(3) + 580);
    R(0) = 0;
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    gm_set_u8(R(5) + 187, (uint8_t)R(4));
    gm_set_u8(R(3) + 893, (uint8_t)R(0));
    gm_set_u8(R(3) + 891, (uint8_t)R(0));
    gm_set_u8(R(3) + 896, (uint8_t)R(0));
    gm_set_u8(R(3) + 897, (uint8_t)R(0));
    gm_set_u8(R(3) + 898, (uint8_t)R(0));
}

/* 0x8078E740: dMiniGameWire_c::initializeState_StartWait (its StateID's, sinit) */
static void mg_initializeState_StartWait(GM_CTX) {
    return;
}

/* 0x8078E750: dMiniGameWire_c::executeState_StartWait (its StateID's, sinit) */
static void mg_executeState_StartWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 890);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u32(R(3) + 852);
    R(4) = 0;
    gm_set_u8(R(3) + 890, (uint8_t)R(4));
    if (CMPS(R(0), 4) == 0) {
        { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = MG_SID_TURNOVEROPENANIMEENDWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ppc_call_indirect(ctx, base, ctx->ctr); return; }
    }
    { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MG_SID_OPENANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078E7A0: (empty; no StateID or vtable here refers to it) (by use) */
static void mg_noop_8e7a0(GM_CTX) {
    return;
}

/* 0x8078E7B0: dMiniGameWire_c::finalizeState_StartWait (its StateID's, sinit) */
static void mg_finalizeState_StartWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 852);
    if (CMPS(R(0), 2) == 0) {
        R(4) = 0;
        gm_set_u32(R(3) + 884, R(4));
        R(0) = gm_u32(R(3) + 856);
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 884, R(0));
        }
        R(0) = gm_u32(R(3) + 860);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(R(3) + 884);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 884, R(0));
        }
        R(0) = gm_u32(R(3) + 864);
        R(5) = R(3) + 8;
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(R(3) + 884);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 884, R(0));
        }
        R(0) = gm_u32(R(5) + 860);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(R(3) + 884);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 884, R(0));
        }
        R(0) = gm_u32(R(5) + 864);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(R(3) + 884);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 884, R(0));
        }
        R(0) = gm_u32(R(5) + 868);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(R(3) + 884);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 884, R(0));
        }
        R(0) = gm_u32(R(5) + 872);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u32(R(3) + 884);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 884, R(0));
        }
        R(0) = gm_u32(R(3) + 884);
        if (CMPS(R(0), 0) == 0) {
            R(0) = 3;
            gm_set_u32(R(3) + 852, R(0));
        }
    }
    R(3) = gm_u32(R(3) + 580);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x8078E8A0: dMiniGameWire_c::initializeState_OpenAnimeEndWait (its StateID's, sinit) */
static void mg_initializeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8078E8A0u);
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078E8C0u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    NV_R(30, 3);
    for (;;) {
        R(4) = R(30);
        R(3) = R(31) + MG_LAYOUT;
        R(5) = 0;
        BL(0x8078E8D4u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 9) > 0) break;
        GM_LOOP();
    }
    R(3) = R(31) + MG_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8078E8F0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(R(31) + 808);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 828);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 840);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 844);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(0) = gm_u32(R(31) + 852);
    if (CMPU(R(0), 0x1u) <= 0) {
        R(3) = gm_u32(R(31) + 696);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 700);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 704);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 716);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 720);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 724);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 728);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 732);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 736);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 740);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(0) = gm_u32(R(31) + 852);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(31) + 832);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(3) = gm_u32(R(31) + 836);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
            R(0) = 1;
            gm_set_u8(R(31) + 893, (uint8_t)R(0));
            return;
        }
        R(3) = gm_u32(R(31) + 832);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(3) = gm_u32(R(31) + 836);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, (uint8_t)R(0));
        R(0) = 1;
        gm_set_u8(R(31) + 893, (uint8_t)R(0));
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        R(4) = gm_u32(R(31) + 696);
        R(3) = R(31);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(31) + 700);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(31) + 704);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(31) + 716);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(31) + 720);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(31) + 724);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(31) + 728);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(31) + 732);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(31) + 736);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        R(4) = gm_u32(R(31) + 740);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(4) + 187, (uint8_t)R(0));
        BL(0x8078EB14u, hle_fn_2_20A70);
        R(0) = 1;
        gm_set_u8(R(31) + 893, (uint8_t)R(0));
        return;
    }
    R(3) = gm_u32(R(31) + 696);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 700);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 704);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 716);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 720);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 724);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 728);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 732);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 736);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 740);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
    R(0) = 1;
    gm_set_u8(R(31) + 893, (uint8_t)R(0));
}

/* 0x8078EBE0: dMiniGameWire_c::executeState_OpenAnimeEndWait (its StateID's, sinit) */
static void mg_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8078EBE0u);
    NV_R(31, MG_BSS_3058);
    NV_R(30, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078EC08u, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(30) + 852);
        if (CMPU(R(0), 0x1u) <= 0) {
            R(12) = gm_u32(R(30) + MG_STATE);
            R(3) = R(30) + MG_STATE;
            R(4) = R(31) + 400;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8078EC34u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            if (CMPS(R(0), 2) == 0) {
                R(12) = gm_u32(R(30) + MG_STATE);
                R(3) = R(30) + MG_STATE;
                R(4) = R(31) + 464;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8078EC58u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(30) + MG_STATE);
                R(3) = R(30) + MG_STATE;
                R(4) = R(31) + 592;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8078EC74u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x8078EC90: dMiniGameWire_c::finalizeState_OpenAnimeEndWait (its StateID's, sinit) */
static void mg_finalizeState_OpenAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 893, (uint8_t)R(0));
}

/* 0x8078ECA0: dMiniGameWire_c::initializeState_NowDisp (its StateID's, sinit) */
static void mg_initializeState_NowDisp(GM_CTX) {
    R(4) = 2;
    R(3) = R(3) + MG_LAYOUT;
    hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(ctx, base); return;
}

/* 0x8078ECB0: dMiniGameWire_c::executeState_NowDisp (its StateID's, sinit) */
static void mg_executeState_NowDisp(GM_CTX) {
    R(0) = gm_u8(R(3) + 896);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + MG_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MG_SID_EXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078ECD4: (empty; no StateID or vtable here refers to it) (by use) */
static void mg_noop_8ecd4(GM_CTX) {
    return;
}

/* 0x8078ECE0: dMiniGameWire_c::finalizeState_NowDisp (its StateID's, sinit) */
static void mg_finalizeState_NowDisp(GM_CTX) {
    R(4) = 2;
    R(3) = R(3) + MG_LAYOUT;
    hle_fn_800C9490(ctx, base); return;
}

/* 0x8078ECF0: dMiniGameWire_c::initializeState_ResultDispAnimeEndWait (its StateID's, sinit) */
static void mg_initializeState_ResultDispAnimeEndWait(GM_CTX) {
    I2_FN(0x8078ECF0u);
    NV_R(29, R(3));
    BL(0x8078ED10u, hle_fn_2_20910);
    NV_R(31, R(29));
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 856);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(29) + MG_LAYOUT;
            R(4) = R(30) + 3;
            R(5) = 0;
            BL(0x8078ED34u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            R(3) = gm_u32(R(31) + 716);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        } else {
            R(3) = gm_u32(R(31) + 716);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, (uint8_t)R(0));
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 7) >= 0) break;
        GM_LOOP();
    }
    R(0) = 1;
    gm_set_u8(R(29) + 893, (uint8_t)R(0));
}

/* 0x8078ED90: dMiniGameWire_c::executeState_ResultDispAnimeEndWait (its StateID's, sinit) */
static void mg_executeState_ResultDispAnimeEndWait(GM_CTX) {
    I2_FN(0x8078ED90u);
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078EDACu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MG_STATE);
        R(3) = R(31) + MG_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MG_SID_RESULTNOWDISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078EDD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078EDF0: dMiniGameWire_c::finalizeState_ResultDispAnimeEndWait (its StateID's, sinit) */
static void mg_finalizeState_ResultDispAnimeEndWait(GM_CTX) {
    I2_FN(0x8078EDF0u);
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078EE0Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 893, (uint8_t)R(0));
}

/* 0x8078EE30: dMiniGameWire_c::initializeState_ResultNowDisp (its StateID's, sinit) */
static void mg_initializeState_ResultNowDisp(GM_CTX) {
    I2_FN(0x8078EE30u);
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, R(29));
    for (;;) {
        R(0) = gm_u32(R(31) + 856);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(29) + MG_LAYOUT;
            R(4) = R(30) + 10;
            BL(0x8078EE6Cu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 7) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8078EEA0: dMiniGameWire_c::executeState_ResultNowDisp (its StateID's, sinit) */
static void mg_executeState_ResultNowDisp(GM_CTX) {
    R(0) = gm_u8(R(3) + 898);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + MG_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MG_SID_EXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078EEC4: (empty; no StateID or vtable here refers to it) (by use) */
static void mg_noop_8eec4(GM_CTX) {
    return;
}

/* 0x8078EED0: dMiniGameWire_c::finalizeState_ResultNowDisp (its StateID's, sinit) */
static void mg_finalizeState_ResultNowDisp(GM_CTX) {
    R(3) = R(3) + MG_LAYOUT;
    hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x8078EEE0: dMiniGameWire_c::initializeState_BadResultNowDisp (its StateID's, sinit) */
static void mg_initializeState_BadResultNowDisp(GM_CTX) {
    return;
}

/* 0x8078EEF0: dMiniGameWire_c::executeState_BadResultNowDisp (its StateID's, sinit) */
static void mg_executeState_BadResultNowDisp(GM_CTX) {
    R(0) = gm_u8(R(3) + 898);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + MG_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MG_SID_EXITANIMEENDWAIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078EF14: (empty; no StateID or vtable here refers to it) (by use) */
static void mg_noop_8ef14(GM_CTX) {
    return;
}

/* 0x8078EF20: dMiniGameWire_c::finalizeState_BadResultNowDisp (its StateID's, sinit) */
static void mg_finalizeState_BadResultNowDisp(GM_CTX) {
    return;
}

/* 0x8078EF30: dMiniGameWire_c::initializeState_TurnOverOpenAnimeEndWait (its StateID's, sinit) */
static void mg_initializeState_TurnOverOpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8078EF30u);
    R(4) = 20;
    R(5) = 0;
    R(0) = 255;
    NV_R(31, R(3));
    R(7) = gm_u32(R(3) + 808);
    R(6) = gm_u8(R(7) + 187);
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    R(7) = gm_u32(R(3) + 696);
    R(6) = gm_u8(R(7) + 187);
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    R(7) = gm_u32(R(3) + 700);
    R(6) = gm_u8(R(7) + 187);
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    R(7) = gm_u32(R(3) + 704);
    R(6) = gm_u8(R(7) + 187);
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    R(7) = gm_u32(R(3) + 840);
    R(6) = gm_u8(R(7) + 187);
    R(6) = R(6) & 0xFEu;
    R(6) = R(6) | 0x1u;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    R(7) = gm_u32(R(3) + 844);
    R(6) = gm_u8(R(7) + 187);
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    R(7) = gm_u32(R(3) + 828);
    R(6) = gm_u8(R(7) + 187);
    R(6) = R(6) & 0xFEu;
    gm_set_u8(R(7) + 187, (uint8_t)R(6));
    R(6) = gm_u32(R(3) + 708);
    R(3) = R(3) + MG_LAYOUT;
    gm_set_u8(R(6) + 184, (uint8_t)R(0));
    BL(0x8078EFD4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = 0;
    R(0) = 1;
    gm_set_u8(R(31) + 894, (uint8_t)R(3));
    gm_set_u8(R(31) + 893, (uint8_t)R(0));
}

/* 0x8078F000: dMiniGameWire_c::executeState_TurnOverOpenAnimeEndWait (its StateID's, sinit) */
static void mg_executeState_TurnOverOpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8078F000u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078F020u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MG_STATE);
        R(3) = R(31) + MG_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MG_SID_TURNOVERFACEOPENANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078F044u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078F060: dMiniGameWire_c::finalizeState_TurnOverOpenAnimeEndWait (its StateID's, sinit) */
static void mg_finalizeState_TurnOverOpenAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8078F070: dMiniGameWire_c::initializeState_TurnOverFaceOpenAnimeEndWait (its StateID's, sinit) */
static void mg_initializeState_TurnOverFaceOpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8078F070u);
    NV_R(31, R(3));
    BL(0x8078F088u, hle_fn_2_20B40);
    R(3) = R(31) + MG_LAYOUT;
    R(4) = 22;
    R(5) = 0;
    BL(0x8078F098u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x8078F0B0: dMiniGameWire_c::executeState_TurnOverFaceOpenAnimeEndWait (its StateID's, sinit) */
static void mg_executeState_TurnOverFaceOpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8078F0B0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078F0D0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MG_STATE);
        R(3) = R(31) + MG_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MG_SID_TURNOVERFACEDISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078F0F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078F110: dMiniGameWire_c::finalizeState_TurnOverFaceOpenAnimeEndWait (its StateID's, sinit) */
static void mg_finalizeState_TurnOverFaceOpenAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 893, (uint8_t)R(0));
}

/* 0x8078F120: dMiniGameWire_c::initializeState_TurnOverFaceDisp (its StateID's, sinit) */
static void mg_initializeState_TurnOverFaceDisp(GM_CTX) {
    I2_FN(0x8078F120u);
    R(4) = 21;
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078F140u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    R(3) = R(31) + MG_LAYOUT;
    R(4) = 23;
    BL(0x8078F14Cu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
}

/* 0x8078F160: dMiniGameWire_c::executeState_TurnOverFaceDisp (its StateID's, sinit) */
static void mg_executeState_TurnOverFaceDisp(GM_CTX) {
    I2_FN(0x8078F160u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 894);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 520; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = MG_SID_FACECHENGEWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8078F198u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u8(R(31) + 897);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31) + MG_LAYOUT;
        R(4) = 21;
        BL(0x8078F1B0u, hle_fn_800C9490);
        R(3) = R(31) + MG_LAYOUT;
        R(4) = 23;
        BL(0x8078F1BCu, hle_fn_800C9490);
        R(12) = gm_u32(R(31) + MG_STATE);
        R(3) = R(31) + MG_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MG_SID_TURNOVERFACEEXITANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078F1D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078F1F0: dMiniGameWire_c::finalizeState_TurnOverFaceDisp (its StateID's, sinit) */
static void mg_finalizeState_TurnOverFaceDisp(GM_CTX) {
    return;
}

/* 0x8078F200: dMiniGameWire_c::initializeState_FaceChengeWait (its StateID's, sinit) */
static void mg_initializeState_FaceChengeWait(GM_CTX) {
    R(4) = 0;
    R(0) = 1;
    gm_set_u8(R(3) + 894, (uint8_t)R(4));
    gm_set_u8(R(3) + 893, (uint8_t)R(0));
}

/* 0x8078F220: dMiniGameWire_c::executeState_FaceChengeWait (its StateID's, sinit) */
static void mg_executeState_FaceChengeWait(GM_CTX) {
    { uint32_t ea_ = R(3) + MG_STATE; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = MG_SID_TURNOVERFACEDISP;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078F240: dMiniGameWire_c::finalizeState_FaceChengeWait (its StateID's, sinit) */
static void mg_finalizeState_FaceChengeWait(GM_CTX) {
    I2_FN(0x8078F240u);
    NV_R(31, R(3));
    BL(0x8078F258u, hle_fn_2_20B40);
    R(0) = 0;
    gm_set_u8(R(31) + 893, (uint8_t)R(0));
}

/* 0x8078F280: dMiniGameWire_c::initializeState_TurnOverFaceExitAnimeEndWait (its StateID's, sinit) */
static void mg_initializeState_TurnOverFaceExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078F280u);
    R(4) = 24;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078F2A4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 893, (uint8_t)R(0));
}

/* 0x8078F2C0: dMiniGameWire_c::executeState_TurnOverFaceExitAnimeEndWait (its StateID's, sinit) */
static void mg_executeState_TurnOverFaceExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078F2C0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078F2E0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + MG_STATE);
        R(3) = R(31) + MG_STATE;
        R(12) = gm_u32(R(12) + 24);
        R(4) = MG_SID_TURNOVEREXITANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8078F304u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078F320: dMiniGameWire_c::finalizeState_TurnOverFaceExitAnimeEndWait (its StateID's, sinit) */
static void mg_finalizeState_TurnOverFaceExitAnimeEndWait(GM_CTX) {
    return;
}

/* 0x8078F330: dMiniGameWire_c::initializeState_TurnOverExitAnimeEndWait (its StateID's, sinit) */
static void mg_initializeState_TurnOverExitAnimeEndWait(GM_CTX) {
    R(4) = 25;
    R(5) = 0;
    R(3) = R(3) + MG_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); return;
}

/* 0x8078F340: dMiniGameWire_c::executeState_TurnOverExitAnimeEndWait (its StateID's, sinit) */
static void mg_executeState_TurnOverExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078F340u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078F360u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(31) + 898);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + MG_STATE);
            R(3) = R(31) + MG_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = MG_SID_EXITANIMEENDWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x8078F390u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + MG_STATE);
            R(3) = R(31) + MG_STATE;
            R(12) = gm_u32(R(12) + 24);
            R(4) = MG_SID_STARTWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x8078F3B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x8078F3D0: dMiniGameWire_c::finalizeState_TurnOverExitAnimeEndWait (its StateID's, sinit) */
static void mg_finalizeState_TurnOverExitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 893, (uint8_t)R(0));
}

/* 0x8078F3E0: dMiniGameWire_c::initializeState_ExitAnimeEndWait (its StateID's, sinit) */
static void mg_initializeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078F3E0u);
    R(4) = 26;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078F404u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = 1;
    gm_set_u8(R(31) + 893, (uint8_t)R(0));
}

/* 0x8078F420: dMiniGameWire_c::executeState_ExitAnimeEndWait (its StateID's, sinit) */
static void mg_executeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078F420u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + MG_LAYOUT;
    BL(0x8078F440u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 889, (uint8_t)R(0));
        R(3) = R(31) + MG_STATE;
        R(12) = gm_u32(R(31) + MG_STATE);
        R(4) = MG_SID_STARTWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8078F46Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8078F480: dMiniGameWire_c::finalizeState_ExitAnimeEndWait (its StateID's, sinit) */
static void mg_finalizeState_ExitAnimeEndWait(GM_CTX) {
    I2_FN(0x8078F480u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80930000u;
    LFS(0, F_0_457C);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 708);
    STFS(sp + 8, 0);
    STFS(R(5) + 44, 0);
    STFS(R(5) + 48, 0);
    STFS(R(5) + 52, 0);
    R(12) = gm_u32(R(3) + 120);
    STFS(sp + 12, 0);
    R(12) = gm_u32(R(12) + 16);
    STFS(sp + 16, 0);
    ctx->ctr = R(12);
    R(3) = R(3) + MG_LAYOUT;
    { ctx->lr = 0x8078F4CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u8(R(31) + 893, (uint8_t)R(0));
    R(3) = gm_u32(R(31) + 580);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, (uint8_t)R(0));
}

/* 0x8078F500: sFStateFct_c::build(id): the factory's state (+ 4) with the id set (+ 12), 0 for a null id (by use) */
static void mg_stateFct_build(GM_CTX) {
    I2_FN(0x8078F500u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8078F530u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x8078F560: sFStateFct_c::dispose(state): the pointer cleared (by use) */
static void mg_stateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x8078F570: sFState_c::initialize: its StateID's (+ 8) initializeState on the object (+ 4) (by use) */
static void mg_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078F590: sFState_c::execute: its StateID's (+ 8) executeState on the object (+ 4) (by use) */
static void mg_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078F5B0: sFState_c::finalize: its StateID's (+ 8) finalizeState on the object (+ 4) (by use) */
static void mg_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078F5D0: dStateMgr_c::initializeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946F40 + 0x5C) */
static void mg_sw_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078F5E0: dStateMgr_c::finalizeState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946F40 + 0x64) */
static void mg_sw_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078F5F0: dStateMgr_c::refreshState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946F40 + 0x6C) */
static void mg_sw_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078F600: dStateMgr_c::getState: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946F40 + 0x70) */
static void mg_sw_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078F610: dStateMgr_c::getNewStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946F40 + 0x74) */
static void mg_sw_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078F620: dStateMgr_c::getStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946F40 + 0x78) */
static void mg_sw_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078F630: dStateMgr_c::getOldStateID: its sStateMgr_c's (+ 24; a forwarder, vtable 0x80946F40 + 0x7C) */
static void mg_sw_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8078F6D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void mg_sinit(GM_CTX) {
    I2_FN(0x8078F6D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 656;
    NV_R(29, MG_PROFILE);
    R(3) = R(29) + 2408;
    NV_R(27, gm_u32(R(29) + 2408));
    R(6) = R(29) + 2420;
    R(5) = R(29) + 2432;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, MG_BSS_3058);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 3020;
    R(10) = gm_u32(R(29) + 2420);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2432);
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
    BL(0x8078F754u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 608));
    NV_R(30, MG_DATA_7608);
    R(12) = gm_u32(sp + 612);
    NV_R(31, 0x80790000u);
    R(11) = gm_u32(sp + 616);
    R(4) = R(31) + 928;
    R(10) = gm_u32(sp + 596);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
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
    BL(0x8078F7BCu, __register_global_object_8076D820);
    R(3) = R(29) + 2444;
    R(6) = R(29) + 2456;
    R(5) = R(29) + 2468;
    NV_R(27, gm_u32(R(29) + 2444));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3060;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 2456);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2468);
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
    BL(0x8078F81Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 580);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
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
    BL(0x8078F878u, __register_global_object_8076D820);
    R(3) = R(29) + 2480;
    R(6) = R(29) + 2492;
    R(5) = R(29) + 2504;
    NV_R(27, gm_u32(R(29) + 2480));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3108;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 2492);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2504);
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
    BL(0x8078F8D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 544);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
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
    BL(0x8078F934u, __register_global_object_8076D820);
    R(3) = R(29) + 2516;
    R(6) = R(29) + 2528;
    R(5) = R(29) + 2540;
    NV_R(27, gm_u32(R(29) + 2516));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3144;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 2528);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2540);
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
    BL(0x8078F994u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 508);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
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
    BL(0x8078F9F0u, __register_global_object_8076D820);
    R(3) = R(29) + 2552;
    R(6) = R(29) + 2564;
    R(5) = R(29) + 2576;
    NV_R(27, gm_u32(R(29) + 2552));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3192;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 2564);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2576);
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
    BL(0x8078FA50u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 472);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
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
    BL(0x8078FAACu, __register_global_object_8076D820);
    R(3) = R(29) + 2588;
    R(6) = R(29) + 2600;
    R(5) = R(29) + 2612;
    NV_R(27, gm_u32(R(29) + 2588));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3228;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 2600);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2612);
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
    BL(0x8078FB0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 436);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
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
    BL(0x8078FB68u, __register_global_object_8076D820);
    R(3) = R(29) + 2624;
    R(6) = R(29) + 2636;
    R(5) = R(29) + 2648;
    NV_R(27, gm_u32(R(29) + 2624));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3272;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 2636);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2648);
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
    BL(0x8078FBC8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 400);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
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
    BL(0x8078FC24u, __register_global_object_8076D820);
    R(3) = R(29) + 2660;
    R(6) = R(29) + 2672;
    R(5) = R(29) + 2684;
    NV_R(27, gm_u32(R(29) + 2660));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3312;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 2672);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2684);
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
    BL(0x8078FC84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 364);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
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
    BL(0x8078FCE0u, __register_global_object_8076D820);
    R(3) = R(29) + 2696;
    R(6) = R(29) + 2708;
    R(5) = R(29) + 2720;
    NV_R(27, gm_u32(R(29) + 2696));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3360;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(29) + 2708);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2720);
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
    BL(0x8078FD40u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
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
    BL(0x8078FD9Cu, __register_global_object_8076D820);
    R(3) = R(29) + 2732;
    R(6) = R(29) + 2744;
    R(5) = R(29) + 2756;
    NV_R(27, gm_u32(R(29) + 2732));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3400;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 592;
    R(10) = gm_u32(R(29) + 2744);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2756);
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
    BL(0x8078FDFCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 592;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 576;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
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
    BL(0x8078FE58u, __register_global_object_8076D820);
    R(3) = R(29) + 2768;
    R(6) = R(29) + 2780;
    R(5) = R(29) + 2792;
    NV_R(27, gm_u32(R(29) + 2768));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3444;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 656;
    R(10) = gm_u32(R(29) + 2780);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2792);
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
    BL(0x8078FEB8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 656;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 640;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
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
    BL(0x8078FF14u, __register_global_object_8076D820);
    R(3) = R(29) + 2804;
    R(6) = R(29) + 2816;
    R(5) = R(29) + 2828;
    NV_R(27, gm_u32(R(29) + 2804));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3496;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 720;
    R(10) = gm_u32(R(29) + 2816);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2828);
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
    BL(0x8078FF74u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 720;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 704;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x8078FFD0u, __register_global_object_8076D820);
    R(3) = R(29) + 2840;
    R(6) = R(29) + 2852;
    R(5) = R(29) + 2864;
    NV_R(27, gm_u32(R(29) + 2840));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3552;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 784;
    R(10) = gm_u32(R(29) + 2852);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2864);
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
    BL(0x80790030u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 784;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 768;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x8079008Cu, __register_global_object_8076D820);
    R(3) = R(29) + 2876;
    R(6) = R(29) + 2888;
    R(5) = R(29) + 2900;
    NV_R(27, gm_u32(R(29) + 2876));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3600;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 848;
    R(10) = gm_u32(R(29) + 2888);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2900);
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
    BL(0x807900ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 848;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 832;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x80790148u, __register_global_object_8076D820);
    R(3) = R(29) + 2912;
    R(6) = R(29) + 2924;
    R(5) = R(29) + 2936;
    NV_R(27, gm_u32(R(29) + 2912));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3640;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 912;
    R(10) = gm_u32(R(29) + 2924);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2936);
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
    BL(0x807901A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 912;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 896;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x80790204u, __register_global_object_8076D820);
    R(3) = R(29) + 2948;
    R(6) = R(29) + 2960;
    R(5) = R(29) + 2972;
    NV_R(27, gm_u32(R(29) + 2948));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3696;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 976;
    R(10) = gm_u32(R(29) + 2960);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 2972);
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
    BL(0x80790264u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 976;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 928;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 960;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x807902C0u, __register_global_object_8076D820);
    R(3) = R(29) + 2984;
    R(6) = R(29) + 2996;
    R(5) = R(29) + 3008;
    NV_R(27, gm_u32(R(29) + 2984));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 3748;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1040;
    R(10) = gm_u32(R(29) + 2996);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 3008);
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
    BL(0x80790320u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1040;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 928;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 1024;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 1040, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8079037Cu, __register_global_object_8076D820);
    R(11) = sp + 656;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void mw_test_walk(GM_CTX, int which);   /* (below: RT_TEST_WINDOWS) */
static void mw_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=windows) */
GM_HLE_VOID(fn_2_1C0A0, A(0), IW_SIZE) { iw_build(GM_PASS); }
GM_HLE_INT (fn_2_1C0D0, A(0), IW_SIZE) { iw_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1C120, A(0), IW_SIZE) { iw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1C190, A(0), IW_SIZE) { iw_create(GM_PASS); }
GM_HLE_INT (fn_2_1C220, A(0), IW_SIZE) { iw_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_1C300, A(0), IW_SIZE) { mw_selftest(GM_PASS); iw_execute(GM_PASS); }
GM_HLE_INT (fn_2_1C3F0, A(0), IW_SIZE) { iw_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1C430, A(0), IW_SIZE) { iw_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1C440, A(0), LW_SIZE) { lw_build(GM_PASS); }
GM_HLE_VOID(fn_2_1C470, A(0), LW_SIZE) { lw_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1C530, A(0), LW_SIZE) { lw_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1C570, A(0), LW_SIZE) { lw_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1C5B0, A(0), LW_SIZE) { lw_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1C610, A(0), LW_SIZE) { lw_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1C680, A(0), LW_SIZE) { lw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1C710, A(0), LW_SIZE) { lw_create(GM_PASS); }
GM_HLE_INT (fn_2_1C7B0, A(0), LW_SIZE) { lw_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_1C890, A(0), LW_SIZE) { mw_test_walk(GM_PASS, 0); lw_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1C8D0, A(0), LW_SIZE) { lw_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1C940, A(0), LW_SIZE) { lw_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_1C950, A(0), LW_SIZE) { lw_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1C990, A(0), LW_SIZE) { lw_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1C9A0, A(0), LW_SIZE) { lw_initializeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C9B0, A(0), LW_SIZE) { lw_executeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C9D0, A(0), LW_SIZE) { lw_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_1C9E0, A(0), LW_SIZE) { lw_finalizeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1C9F0, A(0), LW_SIZE) { lw_initializeState_StartAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1CAE0, A(0), LW_SIZE) { lw_executeState_StartAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1CB40, A(0), LW_SIZE) { lw_finalizeState_StartAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1CB50, A(0), LW_SIZE) { lw_initializeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1CB90, A(0), LW_SIZE) { lw_executeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1CBF0, A(0), LW_SIZE) { lw_finalizeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1CC30, A(0), LW_SIZE) { lw_initializeState_ButtonInputWait(GM_PASS); }
GM_HLE_VOID(fn_2_1CC40, A(0), LW_SIZE) { lw_executeState_ButtonInputWait(GM_PASS); }
GM_HLE_VOID(fn_2_1CCB0, A(0), LW_SIZE) { lw_finalizeState_ButtonInputWait(GM_PASS); }
GM_HLE_VOID(fn_2_1CCC0, A(0), LW_SIZE) { lw_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1CD20, A(0), LW_SIZE) { lw_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1CD80, A(0), LW_SIZE) { lw_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1CD90, A(0), LW_SIZE) { lw_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1CDD0, A(0), LW_SIZE) { lw_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1CE30, A(0), LW_SIZE) { lw_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_1CE50, A(0), LW_SIZE) { lw_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_1CEB0, A(0), LW_SIZE) { lw_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_1CEC0, A(0), LW_SIZE) { lw_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_1CEE0, A(0), LW_SIZE) { lw_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1CF00, A(0), LW_SIZE) { lw_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_1CF20, A(0), LW_SIZE) { lw_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_1CF30, A(0), LW_SIZE) { lw_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_1CF40, A(0), LW_SIZE) { lw_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_1CF50, A(0), LW_SIZE) { lw_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1CF60, A(0), LW_SIZE) { lw_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1CF70, A(0), LW_SIZE) { lw_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1CF80, A(0), LW_SIZE) { lw_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1D020, A(0), LW_SIZE) { lw_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1D5C0, A(0), MW_SIZE) { mw_build(GM_PASS); }
GM_HLE_INT (fn_2_1D5F0, A(0), MW_SIZE) { mw_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1D6A0, A(0), MW_SIZE) { mw_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1D6E0, A(0), MW_SIZE) { mw_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1D720, A(0), MW_SIZE) { mw_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1D780, A(0), MW_SIZE) { mw_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1D7F0, A(0), MW_SIZE) { mw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1D880, A(0), MW_SIZE) { mw_create(GM_PASS); }
GM_HLE_INT (fn_2_1D930, A(0), MW_SIZE) { mw_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_1DA10, A(0), MW_SIZE) { mw_test_walk(GM_PASS, 1); mw_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1DA50, A(0), MW_SIZE) { mw_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1DAC0, A(0), MW_SIZE) { mw_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_1DAD0, A(0), MW_SIZE) { mw_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1DB10, A(0), MW_SIZE) { mw_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1DB20, A(0), MW_SIZE) { mw_initializeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1DB30, A(0), MW_SIZE) { mw_executeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1DB54, A(0), MW_SIZE) { mw_noop_8b304(GM_PASS); }
GM_HLE_VOID(fn_2_1DB60, A(0), MW_SIZE) { mw_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_1DB70, A(0), MW_SIZE) { mw_finalizeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1DB80, A(0), MW_SIZE) { mw_initializeState_StartAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1DD50, A(0), MW_SIZE) { mw_executeState_StartAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1DDB0, A(0), MW_SIZE) { mw_finalizeState_StartAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1DDD0, A(0), MW_SIZE) { mw_initializeState_ExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_1DDE0, A(0), MW_SIZE) { mw_executeState_ExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_1DE04, A(0), MW_SIZE) { mw_noop_8b5b4(GM_PASS); }
GM_HLE_VOID(fn_2_1DE10, A(0), MW_SIZE) { mw_finalizeState_ExitWait(GM_PASS); }
GM_HLE_VOID(fn_2_1DE20, A(0), MW_SIZE) { mw_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1DE70, A(0), MW_SIZE) { mw_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1DED0, A(0), MW_SIZE) { mw_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_1DEF0, A(0), MW_SIZE) { mw_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_1DF50, A(0), MW_SIZE) { mw_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_1DF60, A(0), MW_SIZE) { mw_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_1DF80, A(0), MW_SIZE) { mw_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1DFA0, A(0), MW_SIZE) { mw_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_1DFC0, A(0), MW_SIZE) { mw_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_1DFD0, A(0), MW_SIZE) { mw_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_1DFE0, A(0), MW_SIZE) { mw_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_1DFF0, A(0), MW_SIZE) { mw_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1E000, A(0), MW_SIZE) { mw_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1E010, A(0), MW_SIZE) { mw_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1E020, A(0), MW_SIZE) { mw_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1E0C0, A(0), MW_SIZE) { mw_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1E4F0, A(0), MC_SIZE) { mc_build(GM_PASS); }
GM_HLE_VOID(fn_2_1E520, A(0), MC_SIZE) { mc_ctor(GM_PASS); }
GM_HLE_INT (fn_2_1E5E0, A(0), MC_SIZE) { mc_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1E620, A(0), MC_SIZE) { mc_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1E660, A(0), MC_SIZE) { mc_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1E6C0, A(0), MC_SIZE) { mc_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1E730, A(0), MC_SIZE) { mc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_1E7C0, A(0), MC_SIZE) { mc_create(GM_PASS); }
GM_HLE_INT (fn_2_1E890, A(0), MC_SIZE) { mc_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_1E9D0, A(0), MC_SIZE) { mw_test_walk(GM_PASS, 2); mc_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_1EA10, A(0), MC_SIZE) { mc_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1EA80, A(0), MC_SIZE) { mc_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_1EA90, A(0), MC_SIZE) { mc_draw(GM_PASS); }
GM_HLE_VOID(fn_2_1EAD0, A(0), MC_SIZE) { mc_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1EAE0, A(0), MC_SIZE) { mc_prizeAt(GM_PASS); }
GM_HLE_VOID(fn_2_1EB10, A(0), MC_SIZE) { mc_dispResults(GM_PASS); }
GM_HLE_VOID(fn_2_1EC80, A(0), MC_SIZE) { mc_writeMessage(GM_PASS); }
GM_HLE_INT (fn_2_1ED60, A(0), MC_SIZE) { mc_anyHit(GM_PASS); }
GM_HLE_VOID(fn_2_1EDC0, A(0), MC_SIZE) { mc_initializeState_TitleOpenWait(GM_PASS); }
GM_HLE_VOID(fn_2_1EDE0, A(0), MC_SIZE) { mc_executeState_TitleOpenWait(GM_PASS); }
GM_HLE_VOID(fn_2_1EE0C, A(0), MC_SIZE) { mc_noop_8c5bc(GM_PASS); }
GM_HLE_VOID(fn_2_1EE10, A(0), MC_SIZE) { mc_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_1EE20, A(0), MC_SIZE) { mc_finalizeState_TitleOpenWait(GM_PASS); }
GM_HLE_VOID(fn_2_1EE30, A(0), MC_SIZE) { mc_initializeState_TitleOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1EF40, A(0), MC_SIZE) { mc_executeState_TitleOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1EFA0, A(0), MC_SIZE) { mc_finalizeState_TitleOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1EFB0, A(0), MC_SIZE) { mc_initializeState_TitleDisp(GM_PASS); }
GM_HLE_VOID(fn_2_1EFC0, A(0), MC_SIZE) { mc_executeState_TitleDisp(GM_PASS); }
GM_HLE_VOID(fn_2_1EFE4, A(0), MC_SIZE) { mc_noop_8c794(GM_PASS); }
GM_HLE_VOID(fn_2_1EFF0, A(0), MC_SIZE) { mc_finalizeState_TitleDisp(GM_PASS); }
GM_HLE_VOID(fn_2_1F000, A(0), MC_SIZE) { mc_initializeState_TitleExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1F040, A(0), MC_SIZE) { mc_executeState_TitleExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1F0A0, A(0), MC_SIZE) { mc_finalizeState_TitleExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1F130, A(0), MC_SIZE) { mc_initializeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1F140, A(0), MC_SIZE) { mc_executeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1F16C, A(0), MC_SIZE) { mc_noop_8c91c(GM_PASS); }
GM_HLE_VOID(fn_2_1F170, A(0), MC_SIZE) { mc_finalizeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_1F200, A(0), MC_SIZE) { mc_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1F410, A(0), MC_SIZE) { mc_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1F4D0, A(0), MC_SIZE) { mc_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1F4E0, A(0), MC_SIZE) { mc_initializeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_1F4F0, A(0), MC_SIZE) { mc_executeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_1F514, A(0), MC_SIZE) { mc_noop_8ccc4(GM_PASS); }
GM_HLE_VOID(fn_2_1F520, A(0), MC_SIZE) { mc_finalizeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_1F530, A(0), MC_SIZE) { mc_initializeState_ResultDispAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1F600, A(0), MC_SIZE) { mc_executeState_ResultDispAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1F660, A(0), MC_SIZE) { mc_finalizeState_ResultDispAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1F6A0, A(0), MC_SIZE) { mc_initializeState_ResultNowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_1F720, A(0), MC_SIZE) { mc_executeState_ResultNowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_1F744, A(0), MC_SIZE) { mc_noop_8cef4(GM_PASS); }
GM_HLE_VOID(fn_2_1F750, A(0), MC_SIZE) { mc_finalizeState_ResultNowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_1F790, A(0), MC_SIZE) { mc_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1F7D0, A(0), MC_SIZE) { mc_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_1F840, A(0), MC_SIZE) { mc_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_1F850, A(0), MC_SIZE) { mc_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_1F8B0, A(0), MC_SIZE) { mc_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_1F8C0, A(0), MC_SIZE) { mc_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_1F8E0, A(0), MC_SIZE) { mc_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1F900, A(0), MC_SIZE) { mc_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_1F920, A(0), MC_SIZE) { mc_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_1F930, A(0), MC_SIZE) { mc_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_1F940, A(0), MC_SIZE) { mc_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_1F950, A(0), MC_SIZE) { mc_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_1F960, A(0), MC_SIZE) { mc_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1F970, A(0), MC_SIZE) { mc_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1F980, A(0), MC_SIZE) { mc_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_1FA20, A(0), MC_SIZE) { mc_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_202B0, A(0), MG_SIZE) { mg_build(GM_PASS); }
GM_HLE_VOID(fn_2_202E0, A(0), MG_SIZE) { mg_ctor(GM_PASS); }
GM_HLE_INT (fn_2_203A0, A(0), MG_SIZE) { mg_state_dtor(GM_PASS); }
GM_HLE_INT (fn_2_203E0, A(0), MG_SIZE) { mg_stateFct_dtor(GM_PASS); }
GM_HLE_INT (fn_2_20420, A(0), MG_SIZE) { mg_stateMgr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_20480, A(0), MG_SIZE) { mg_sw_dtor(GM_PASS); }
GM_HLE_INT (fn_2_204F0, A(0), MG_SIZE) { mg_dtor(GM_PASS); }
GM_HLE_INT (fn_2_20580, A(0), MG_SIZE) { mg_create(GM_PASS); }
GM_HLE_INT (fn_2_206B0, A(0), MG_SIZE) { mg_initLayout(GM_PASS); }
GM_HLE_INT (fn_2_207D0, A(0), MG_SIZE) { mw_test_walk(GM_PASS, 3); mg_preExecute(GM_PASS); }
GM_HLE_INT (fn_2_20810, A(0), MG_SIZE) { mg_execute(GM_PASS); }
GM_HLE_VOID(fn_2_20880, A(0), MG_SIZE) { mg_sw_executeState(GM_PASS); }
GM_HLE_INT (fn_2_20890, A(0), MG_SIZE) { mg_draw(GM_PASS); }
GM_HLE_VOID(fn_2_208D0, A(0), MG_SIZE) { mg_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_208E0, A(0), MG_SIZE) { mg_prizeAt(GM_PASS); }
GM_HLE_VOID(fn_2_20910, A(0), MG_SIZE) { mg_dispResults(GM_PASS); }
GM_HLE_VOID(fn_2_20A70, A(0), MG_SIZE) { mg_writeMessage(GM_PASS); }
GM_HLE_VOID(fn_2_20B40, A(0), MG_SIZE) { mg_showFace(GM_PASS); }
GM_HLE_VOID(fn_2_20C10, A(0), MG_SIZE) { mg_initializeState_TitleOpenWait(GM_PASS); }
GM_HLE_VOID(fn_2_20C30, A(0), MG_SIZE) { mg_executeState_TitleOpenWait(GM_PASS); }
GM_HLE_VOID(fn_2_20C5C, A(0), MG_SIZE) { mg_noop_8e40c(GM_PASS); }
GM_HLE_VOID(fn_2_20C60, A(0), MG_SIZE) { mg_sw_changeState(GM_PASS); }
GM_HLE_VOID(fn_2_20C70, A(0), MG_SIZE) { mg_finalizeState_TitleOpenWait(GM_PASS); }
GM_HLE_VOID(fn_2_20C80, A(0), MG_SIZE) { mg_initializeState_TitleOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_20DD0, A(0), MG_SIZE) { mg_executeState_TitleOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_20E30, A(0), MG_SIZE) { mg_finalizeState_TitleOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_20E40, A(0), MG_SIZE) { mg_initializeState_TitleDisp(GM_PASS); }
GM_HLE_VOID(fn_2_20E80, A(0), MG_SIZE) { mg_executeState_TitleDisp(GM_PASS); }
GM_HLE_VOID(fn_2_20EA4, A(0), MG_SIZE) { mg_noop_8e654(GM_PASS); }
GM_HLE_VOID(fn_2_20EB0, A(0), MG_SIZE) { mg_finalizeState_TitleDisp(GM_PASS); }
GM_HLE_VOID(fn_2_20EC0, A(0), MG_SIZE) { mg_initializeState_TitleExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_20F00, A(0), MG_SIZE) { mg_executeState_TitleExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_20F60, A(0), MG_SIZE) { mg_finalizeState_TitleExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_20F90, A(0), MG_SIZE) { mg_initializeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_20FA0, A(0), MG_SIZE) { mg_executeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_20FF0, A(0), MG_SIZE) { mg_noop_8e7a0(GM_PASS); }
GM_HLE_VOID(fn_2_21000, A(0), MG_SIZE) { mg_finalizeState_StartWait(GM_PASS); }
GM_HLE_VOID(fn_2_210F0, A(0), MG_SIZE) { mg_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21430, A(0), MG_SIZE) { mg_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_214E0, A(0), MG_SIZE) { mg_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_214F0, A(0), MG_SIZE) { mg_initializeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_21500, A(0), MG_SIZE) { mg_executeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_21524, A(0), MG_SIZE) { mg_noop_8ecd4(GM_PASS); }
GM_HLE_VOID(fn_2_21530, A(0), MG_SIZE) { mg_finalizeState_NowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_21540, A(0), MG_SIZE) { mg_initializeState_ResultDispAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_215E0, A(0), MG_SIZE) { mg_executeState_ResultDispAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21640, A(0), MG_SIZE) { mg_finalizeState_ResultDispAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21680, A(0), MG_SIZE) { mg_initializeState_ResultNowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_216F0, A(0), MG_SIZE) { mg_executeState_ResultNowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_21714, A(0), MG_SIZE) { mg_noop_8eec4(GM_PASS); }
GM_HLE_VOID(fn_2_21720, A(0), MG_SIZE) { mg_finalizeState_ResultNowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_21730, A(0), MG_SIZE) { mg_initializeState_BadResultNowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_21740, A(0), MG_SIZE) { mg_executeState_BadResultNowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_21764, A(0), MG_SIZE) { mg_noop_8ef14(GM_PASS); }
GM_HLE_VOID(fn_2_21770, A(0), MG_SIZE) { mg_finalizeState_BadResultNowDisp(GM_PASS); }
GM_HLE_VOID(fn_2_21780, A(0), MG_SIZE) { mg_initializeState_TurnOverOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21850, A(0), MG_SIZE) { mg_executeState_TurnOverOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_218B0, A(0), MG_SIZE) { mg_finalizeState_TurnOverOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_218C0, A(0), MG_SIZE) { mg_initializeState_TurnOverFaceOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21900, A(0), MG_SIZE) { mg_executeState_TurnOverFaceOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21960, A(0), MG_SIZE) { mg_finalizeState_TurnOverFaceOpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21970, A(0), MG_SIZE) { mg_initializeState_TurnOverFaceDisp(GM_PASS); }
GM_HLE_VOID(fn_2_219B0, A(0), MG_SIZE) { mg_executeState_TurnOverFaceDisp(GM_PASS); }
GM_HLE_VOID(fn_2_21A40, A(0), MG_SIZE) { mg_finalizeState_TurnOverFaceDisp(GM_PASS); }
GM_HLE_VOID(fn_2_21A50, A(0), MG_SIZE) { mg_initializeState_FaceChengeWait(GM_PASS); }
GM_HLE_VOID(fn_2_21A70, A(0), MG_SIZE) { mg_executeState_FaceChengeWait(GM_PASS); }
GM_HLE_VOID(fn_2_21A90, A(0), MG_SIZE) { mg_finalizeState_FaceChengeWait(GM_PASS); }
GM_HLE_VOID(fn_2_21AD0, A(0), MG_SIZE) { mg_initializeState_TurnOverFaceExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21B10, A(0), MG_SIZE) { mg_executeState_TurnOverFaceExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21B70, A(0), MG_SIZE) { mg_finalizeState_TurnOverFaceExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21B80, A(0), MG_SIZE) { mg_initializeState_TurnOverExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21B90, A(0), MG_SIZE) { mg_executeState_TurnOverExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21C20, A(0), MG_SIZE) { mg_finalizeState_TurnOverExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21C30, A(0), MG_SIZE) { mg_initializeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21C70, A(0), MG_SIZE) { mg_executeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_2_21CD0, A(0), MG_SIZE) { mg_finalizeState_ExitAnimeEndWait(GM_PASS); }
GM_HLE_INT (fn_2_21D50, A(0), MG_SIZE) { mg_stateFct_build(GM_PASS); }
GM_HLE_VOID(fn_2_21DB0, A(0), MG_SIZE) { mg_stateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_2_21DC0, A(0), MG_SIZE) { mg_state_initialize(GM_PASS); }
GM_HLE_VOID(fn_2_21DE0, A(0), MG_SIZE) { mg_state_execute(GM_PASS); }
GM_HLE_VOID(fn_2_21E00, A(0), MG_SIZE) { mg_state_finalize(GM_PASS); }
GM_HLE_VOID(fn_2_21E20, A(0), MG_SIZE) { mg_sw_initializeState(GM_PASS); }
GM_HLE_VOID(fn_2_21E30, A(0), MG_SIZE) { mg_sw_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_2_21E40, A(0), MG_SIZE) { mg_sw_refreshState(GM_PASS); }
GM_HLE_VOID(fn_2_21E50, A(0), MG_SIZE) { mg_sw_getState(GM_PASS); }
GM_HLE_VOID(fn_2_21E60, A(0), MG_SIZE) { mg_sw_getNewStateID(GM_PASS); }
GM_HLE_VOID(fn_2_21E70, A(0), MG_SIZE) { mg_sw_getStateID(GM_PASS); }
GM_HLE_VOID(fn_2_21E80, A(0), MG_SIZE) { mg_sw_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_2_21F20, A(0), MG_SIZE) { mg_sinit(GM_PASS); }

/* ================================================================== directed test (RT_TEST_WINDOWS)
   RT_TEST_WINDOWS=<frames> (inert without the variable - menu-windows, HANDOFF_menu-windows.md):
   no input opens the letter or the message window or plays a Toad house's mini game. With the
   variable, in the classes' preExecute wrappers: a window whose layout is loaded is shown (its
   visible flag) and every <frames> frames goes to the next of its states through its state
   machine's changeState (as rt_gamesetup.c's change_state does); and once, 300 frames after the
   letter window's first, the two mini games are created as its children
   (fBase_c::createChild - MINI_GAME_CANNON, MINI_GAME_WIRE) and walked the same way. A test of
   the code, not a game. */
static const uint32_t mw_test_lw[] = { LW_SID_STARTWAIT, LW_SID_STARTANIMEENDWAIT, LW_SID_BUTTONONSTAGEANIMEENDWAIT, LW_SID_BUTTONINPUTWAIT, LW_SID_HITANIMEENDWAIT, LW_SID_EXITANIMEENDWAIT };
static const uint32_t mw_test_mw[] = { MW_SID_STARTWAIT, MW_SID_STARTANIMEENDWAIT, MW_SID_EXITWAIT, MW_SID_EXITANIMEENDWAIT };
static const uint32_t mw_test_mc[] = { MC_SID_TITLEOPENWAIT, MC_SID_TITLEOPENANIMEENDWAIT, MC_SID_TITLEDISP, MC_SID_TITLEEXITANIMEENDWAIT, MC_SID_STARTWAIT, MC_SID_OPENANIMEENDWAIT, MC_SID_NOWDISP, MC_SID_RESULTDISPANIMEENDWAIT, MC_SID_RESULTNOWDISP, MC_SID_EXITANIMEENDWAIT };
static const uint32_t mw_test_mg[] = { MG_SID_TITLEOPENWAIT, MG_SID_TITLEOPENANIMEENDWAIT, MG_SID_TITLEDISP, MG_SID_TITLEEXITANIMEENDWAIT, MG_SID_STARTWAIT, MG_SID_OPENANIMEENDWAIT, MG_SID_NOWDISP, MG_SID_RESULTDISPANIMEENDWAIT, MG_SID_RESULTNOWDISP, MG_SID_BADRESULTNOWDISP, MG_SID_TURNOVEROPENANIMEENDWAIT, MG_SID_TURNOVERFACEOPENANIMEENDWAIT, MG_SID_TURNOVERFACEDISP, MG_SID_FACECHENGEWAIT, MG_SID_TURNOVERFACEEXITANIMEENDWAIT, MG_SID_TURNOVEREXITANIMEENDWAIT, MG_SID_EXITANIMEENDWAIT };
#define STATE_MGR_VT_CHANGE 0x18        /* the state machine's changeState (its vtable + 0x18) */
#define FB_CREATE_CHILD     0x80162B00u /* fBase_c::createChild (_Z20CreateParentedObjectsPvic) */
#define PROF_MINI_GAME_CANNON 727
#define PROF_MINI_GAME_WIRE 728
#define MW_TEST_CREATE_AT   300
typedef struct { uint32_t loaded, state; const uint32_t *sids; int n; } mw_test_t;
static const mw_test_t mw_test_cls[4] = {
    { 592, LW_STATE, mw_test_lw, (int)(sizeof mw_test_lw / sizeof *mw_test_lw) },
    { 596, MW_STATE, mw_test_mw, (int)(sizeof mw_test_mw / sizeof *mw_test_mw) },
    { 728, MC_STATE, mw_test_mc, (int)(sizeof mw_test_mc / sizeof *mw_test_mc) },
    { 888, MG_STATE, mw_test_mg, (int)(sizeof mw_test_mg / sizeof *mw_test_mg) },
};
static void mw_test_walk(GM_CTX, int which) {
    static int every = -1, created;
    static uint32_t frames[4], next[4];
    if (every < 0) { const char *e = getenv("RT_TEST_WINDOWS"); every = e && *e ? atoi(e) : 0; }
    if (every <= 0) return;
    const uint32_t self = R(3);
    const mw_test_t *c = &mw_test_cls[which];
    ++frames[which];
    if (which == 0 && !created && frames[0] >= MW_TEST_CREATE_AT) {
        created = 1;
        rt_log("test", "RT_TEST_WINDOWS: the mini games created under %08X", self);
        rt_gcall(ctx, base, FB_CREATE_CHILD, 4, PROF_MINI_GAME_CANNON, self, 0, 0);
        rt_gcall(ctx, base, FB_CREATE_CHILD, 4, PROF_MINI_GAME_WIRE, self, 0, 0);
    }
    if (!gm_u8(self + c->loaded)) return;
    gm_set_u8(self + c->loaded + 1, 1);                       /* (shown: the execute runs the states) */
    if (frames[which] % (uint32_t)every) return;
    const uint32_t sid = c->sids[next[which]++ % c->n];
    const uint32_t mgr = self + c->state;
    rt_log("test", "RT_TEST_WINDOWS: %d %08X -> state %08X", which, self, sid);
    rt_gcall(ctx, base, gm_u32(gm_u32(mgr) + STATE_MGR_VT_CHANGE), 2, mgr, sid);
}

/* ================================================================== self-test (RT_GM_SELFTEST=windows)
   The functions that work on the object and the pointers in it alone - the empty ones, 
   the states' initializes and finalizes that only show / hide panes (their + 187 flag) and set the
   object's flags, the state templates' disposes, the mini games' prize lookups (mc_prizeAt,
   mg_prizeAt: + 724 / + 884 kept to a round, the slot small), mc_anyHit, mg_showFace - over a
   scratch object whose words are small numbers or pointers into the scratch; run once from the
   info window's execute. Not here: what needs the layouts, the animations, the sounds, the state
   machines' calls. */
#define MW_SCRATCH          0x80380000u
#define MW_SCRATCH_LEN      0x2000
#define MW_S_PTR            (MW_SCRATCH + 0x1FF0)
#define MW_S_PANES          0x1000      /* (the pointers lead into the first 0x1000 bytes: + 187 stays inside) */
#define MC_ROUND            724         /* (dMiniGameCannon_c: the round, 1 .., by use) */
#define MG_ROUND            884         /* (dMiniGameWire_c: the round, 1 .., by use) */
#define MW_ROUNDS_MAX       3
static const gm_test_t mw_tests[] = {
    GM_TEST(fn_2_1C9A0, 0, ""), GM_TEST(fn_2_1C9E0, 0, ""), GM_TEST(fn_2_1CB40, 0, ""), GM_TEST(fn_2_1CC30, 0, ""),
    GM_TEST(fn_2_1CCB0, 0, ""), GM_TEST(fn_2_1CD80, 0, ""), GM_TEST(fn_2_1CE30, 0, ""), GM_TEST(fn_2_1CEB0, 0, "P"),
    GM_TEST(fn_2_1DB20, 0, ""), GM_TEST(fn_2_1DB54, 0, ""), GM_TEST(fn_2_1DB70, 0, ""), GM_TEST(fn_2_1DDD0, 0, ""),
    GM_TEST(fn_2_1DE04, 0, ""), GM_TEST(fn_2_1DE10, 0, ""), GM_TEST(fn_2_1DED0, 0, ""), GM_TEST(fn_2_1DF50, 0, "P"),
    GM_TEST(fn_2_1EAE0, 0, "i"), GM_TEST(fn_2_1ED60, 0, ""), GM_TEST(fn_2_1EDC0, 0, ""), GM_TEST(fn_2_1EE0C, 0, ""),
    GM_TEST(fn_2_1EE20, 0, ""), GM_TEST(fn_2_1EFA0, 0, ""), GM_TEST(fn_2_1EFE4, 0, ""), GM_TEST(fn_2_1F0A0, 0, ""),
    GM_TEST(fn_2_1F130, 0, ""), GM_TEST(fn_2_1F16C, 0, ""), GM_TEST(fn_2_1F4D0, 0, ""), GM_TEST(fn_2_1F514, 0, ""),
    GM_TEST(fn_2_1F744, 0, ""), GM_TEST(fn_2_1F840, 0, ""), GM_TEST(fn_2_1F8B0, 0, "P"), GM_TEST(fn_2_208E0, 0, "i"),
    GM_TEST(fn_2_20B40, 0, ""), GM_TEST(fn_2_20C10, 0, ""), GM_TEST(fn_2_20C5C, 0, ""), GM_TEST(fn_2_20C70, 0, ""),
    GM_TEST(fn_2_20E30, 0, ""), GM_TEST(fn_2_20EA4, 0, ""), GM_TEST(fn_2_20F60, 0, ""), GM_TEST(fn_2_20F90, 0, ""),
    GM_TEST(fn_2_20FF0, 0, ""), GM_TEST(fn_2_21000, 0, ""), GM_TEST(fn_2_214E0, 0, ""), GM_TEST(fn_2_21524, 0, ""),
    GM_TEST(fn_2_21714, 0, ""), GM_TEST(fn_2_21730, 0, ""), GM_TEST(fn_2_21764, 0, ""), GM_TEST(fn_2_21770, 0, ""),
    GM_TEST(fn_2_218B0, 0, ""), GM_TEST(fn_2_21960, 0, ""), GM_TEST(fn_2_21A40, 0, ""), GM_TEST(fn_2_21A50, 0, ""),
    GM_TEST(fn_2_21B70, 0, ""), GM_TEST(fn_2_21C20, 0, ""), GM_TEST(fn_2_21DB0, 0, "P"),
};
static void mw_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < MW_SCRATCH_LEN; a += 4)
        gm_set_u32(MW_SCRATCH + a, gm_rand() % 2 ? MW_SCRATCH + (gm_rand() % MW_S_PANES & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
    gm_set_u32(MW_SCRATCH + MC_ROUND, 1 + gm_rand() % MW_ROUNDS_MAX);
    gm_set_u32(MW_SCRATCH + MG_ROUND, 1 + gm_rand() % MW_ROUNDS_MAX);
}
static uint32_t mw_arg(char k) {
    if (k == 'P') return MW_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void mw_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("windows")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { MW_SCRATCH, MW_SCRATCH_LEN };
    const gm_selftest_t t = { "windows", mw_tests, (int)(sizeof mw_tests / sizeof *mw_tests), 300, r, 1, mw_randomize, mw_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
