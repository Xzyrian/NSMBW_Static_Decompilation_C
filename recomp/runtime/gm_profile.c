/* gm_profile.c - d_profileNP's game code (linked 0x807686D0-0x8076A50F): d_profile.cpp (the
 * profile list's prolog / epilog hooks), dControllerInformation_c (CONTROLLER_INFORMATION: the
 * "hold the Wii Remote sideways" screen) and dYesNoWindow_c (YES_NO_WINDOW: the yes / no and OK
 * windows - save, quick save, return to the map, hint movies), with dYesNoWindow_c's state
 * templates (the module's copies of sStateMgr_c / sFStateFct_c / sFState_c and the interface
 * destructors): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_profile.md). All were recompiled only before.
 *
 * Names: NSMBW-Decomp's (d_profileNP/d_profile.cpp, bases/d_controller_information.cpp,
 * bases/d_yes_no_window.cpp and the sLib headers - reference only, no code taken); the template
 * copies by their vtables. Not here: the module's runtime (_prolog, _epilog, _unresolved,
 * __register_global_object, __destroy_global_chain: rel_init / global_destructor_chain, not game
 * code) and the five StateID template copies already in gm_state_ids.c (fn_1_1810 / 1840 / 1870 /
 * 1ED0 / 1F30).
 *
 * Converted from the recompiled bodies by a script, the branches restructured (no PowerPC-branch
 * gotos; two jump tables - initializeState_OpenAnimeEndWait / ClouseAnimeEndWait's switch on the
 * window type - as compares of the target; skip flags where a branch leaves a nested block), then
 * named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define PR_SIZE             0           /* d_profile.cpp (the profile list) */
#define CI_SIZE             528         /* dControllerInformation_c */
#define YN_SIZE             668         /* dYesNoWindow_c */
#define YN_SID_BASE         0x8076D490u /* (the static init's bss: the 8 StateIDs and their destroy records) */
#define YN_SID_LEN          0x200       /* (YN_SID_REC_INITWAIT .. YN_SID_HITANIMEAFTERWAIT's end) */
/* the fields (fBase_c's, dBaseActor_c's; the classes' own stay numeric - HANDOFF open item) */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
/* the addresses the bodies use (the units' data, the main program's) */
#define CI_ANM_NAMES        0x8076B3C0u /* AnmNameTbl: the three animation files (ControllerInformation_07_in2btn.brlan ..) */
#define CI_GROUP_NAMES      0x8076B3D8u /* GROUP_NAME_DT: the animations' groups (A00_2btn_00 x 3) */
#define CI_PROFILE          0x8076B340u /* g_profile_CONTROLLER_INFORMATION (its build first) */
#define CI_RO_A5B0          0x8076A5B0u /* u32 0 (rodata, by use) */
#define CI_RO_A5C0          0x8076A5C0u /* u32 8 (rodata, by use) */
#define CI_STR_ARC          0x8076B410u /* "ControllerInformation/ControllerInformation.arc" */
#define CI_STR_BRLYT        0x8076B440u /* "ControllerInformation_07.brlyt" */
#define CI_TPANE_NAMES      0x8076B408u /* T_PANE_FIXED_NAME_TBL: the text panes (T_contInfo_00 / _01) */
#define CI_VTABLE           0x8076B460u /* dControllerInformation_c's vtable */
#define DINFO_P             0x80429F7Cu /* dInfo_c::m_instance */
#define DINFO_START_GAME    0x80315B90u /* dInfo_c::m_startGameInfo */
#define DINFO_START_GAME_C  0x80315B9Cu /* (dInfo_c::m_startGameInfo + 12, by use) */
#define DINFO_START_GAME_D  0x80315B9Du /* (dInfo_c::m_startGameInfo + 13, by use) */
#define FPROF_DATA_P        0x8042A3B8u /* fProfListMg_c::m_data_p (the profile list in use) */
#define PROFILE_LIST        0x8076A788u /* d_profile.cpp's profileList (the profiles by id: 0xBB8 bytes) */
#define SELECT_CURSOR_P     0x8042A2C8u /* SelectCursorPointer (dSelectCursor_c::m_instance) */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define WMAP_WORLD_NO       0x8042A24Du /* dScWMap_c::m_WorldNo */
#define YN_ANM_NAMES        0x8076B608u /* AnmNameTbl: the ten animation files (yesnoWindow_11_inWindow.brlan ..) */
#define YN_DATA_B884        0x8076B884u /* (u32 2, by use) */
#define YN_FCT_VTABLE       0x8076BA20u /* sFStateFct_c<dYesNoWindow_c>'s vtable */
#define YN_FSTATE_VTABLE    0x8076BA38u /* sFState_c<dYesNoWindow_c>'s vtable */
#define YN_GROUP_NAMES      0x8076B690u /* GROUP_NAME_DT: the animations' groups (A00_inWindow ..) */
#define YN_IDCHK_VTABLE     0x8076BA80u /* sStateIDChk_c's vtable (the module's copy) */
#define YN_JT_CLOSE         0x8076B8FCu /* initializeState_ClouseAnimeEndWait's jump table (by window type: 0x80769BA8 / 0x80769BC4) */
#define YN_JT_OPEN          0x8076B888u /* initializeState_OpenAnimeEndWait's jump table (by window type: 0x807695E4 / 0x80769600) */
#define YN_NULL_NAMES       0x8076B848u /* the null panes (N_otehonText_00 ..) */
#define YN_PIC_NAMES        0x8076B768u /* the picture panes (P_yesBase_00 ..) */
#define YN_PROFILE          0x8076B4B0u /* g_profile_YES_NO_WINDOW (its build first) and the unit's data after it */
#define YN_PTMF             0x8076BAD0u /* the states' functions as PTMFs (finalize, execute, initialize; 8 states, 12 bytes each) */
#define YN_RO_A5C8          0x8076A5C8u /* u32 0 (rodata, by use) */
#define YN_RO_A628          0x8076A628u /* u32 40 (rodata, by use) */
#define YN_RO_A638          0x8076A638u /* u32 50 (rodata, by use) */
#define YN_RO_A6AC          0x8076A6ACu /* u32 257 (rodata, by use) */
#define YN_RO_A704          0x8076A704u /* u32 2 (rodata, by use) */
#define YN_SID_BUTTONCHANGEANIMEENDWAIT 0x8076D560u /* dYesNoWindow_c::StateID_ButtonChangeAnimeEndWait (sFStateID_c, its static init) */
#define YN_SID_BUTTONONSTAGEANIMEENDWAIT 0x8076D520u /* dYesNoWindow_c::StateID_ButtonOnStageAnimeEndWait (sFStateID_c, its static init) */
#define YN_SID_CLOUSEANIMEENDWAIT 0x8076D620u /* dYesNoWindow_c::StateID_ClouseAnimeEndWait (sFStateID_c, its static init) */
#define YN_SID_DTOR         0x8076A4B0u /* the StateIDs' destroy function (the template copy fn_1_1ED0, gm_state_ids.c) */
#define YN_SID_HITANIMEAFTERWAIT 0x8076D660u /* dYesNoWindow_c::StateID_HitAnimeAfterWait (sFStateID_c, its static init) */
#define YN_SID_HITANIMEENDWAIT 0x8076D5E0u /* dYesNoWindow_c::StateID_HitAnimeEndWait (sFStateID_c, its static init) */
#define YN_SID_INITWAIT     0x8076D4A0u /* dYesNoWindow_c::StateID_InitWait (sFStateID_c, its static init) */
#define YN_SID_OPENANIMEENDWAIT 0x8076D4E0u /* dYesNoWindow_c::StateID_OpenAnimeEndWait (sFStateID_c, its static init) */
#define YN_SID_REC_BUTTONCHANGEANIMEENDWAIT 0x8076D550u /* (the destroy record of StateID_ButtonChangeAnimeEndWait) */
#define YN_SID_REC_BUTTONONSTAGEANIMEENDWAIT 0x8076D510u /* (the destroy record of StateID_ButtonOnStageAnimeEndWait) */
#define YN_SID_REC_CLOUSEANIMEENDWAIT 0x8076D610u /* (the destroy record of StateID_ClouseAnimeEndWait) */
#define YN_SID_REC_HITANIMEAFTERWAIT 0x8076D650u /* (the destroy record of StateID_HitAnimeAfterWait) */
#define YN_SID_REC_HITANIMEENDWAIT 0x8076D5D0u /* (the destroy record of StateID_HitAnimeEndWait) */
#define YN_SID_REC_INITWAIT 0x8076D490u /* (the destroy record of StateID_InitWait) */
#define YN_SID_REC_OPENANIMEENDWAIT 0x8076D4D0u /* (the destroy record of StateID_OpenAnimeEndWait) */
#define YN_SID_REC_SELECTWAIT 0x8076D590u /* (the destroy record of StateID_SelectWait) */
#define YN_SID_SELECTWAIT   0x8076D5A0u /* dYesNoWindow_c::StateID_SelectWait (sFStateID_c, its static init) */
#define YN_SID_VTABLE       0x8076BD50u /* sFStateID_c<dYesNoWindow_c>'s vtable */
#define YN_SMGR_BASE_VTABLE 0x8076B9F0u /* sStateMgr_c<dYesNoWindow_c, sStateMethodUsr_FI_c, sFStateFct_c, sStateIDChk_c>'s vtable */
#define YN_SMGR_VTABLE      0x8076B9C0u /* sFStateMgr_c<dYesNoWindow_c, sStateMethodUsr_FI_c>'s vtable */
#define YN_STR_ARC          0x8076B850u /* "yesnoWindow/yesnoWindow.arc" */
#define YN_STR_BRLYT        0x8076B86Cu /* "yesnoWindow_11.brlyt" */
#define YN_STR_BUTTONCHANGEANIMEENDWAIT 0x8076BC74u /* "dYesNoWindow_c::StateID_ButtonChangeAnimeEndWait" */
#define YN_STR_BUTTONONSTAGEANIMEENDWAIT 0x8076BC40u /* "dYesNoWindow_c::StateID_ButtonOnStageAnimeEndWait" */
#define YN_STR_CLOUSEANIMEENDWAIT 0x8076BCF8u /* "dYesNoWindow_c::StateID_ClouseAnimeEndWait" */
#define YN_STR_HITANIMEAFTERWAIT 0x8076BD24u /* "dYesNoWindow_c::StateID_HitAnimeAfterWait" */
#define YN_STR_HITANIMEENDWAIT 0x8076BCD0u /* "dYesNoWindow_c::StateID_HitAnimeEndWait" */
#define YN_STR_INITWAIT     0x8076BBF0u /* "dYesNoWindow_c::StateID_InitWait" */
#define YN_STR_OPENANIMEENDWAIT 0x8076BC14u /* "dYesNoWindow_c::StateID_OpenAnimeEndWait" */
#define YN_STR_SELECTWAIT   0x8076BCA8u /* "dYesNoWindow_c::StateID_SelectWait" */
#define YN_TPANE_FIXED_NAMES 0x8076B728u /* the fixed text panes (T_center_00 ..) */
#define YN_TPANE_NAMES      0x8076B800u /* the text panes (T_questionS_00 ..) */
#define YN_VTABLE           0x8076B970u /* dYesNoWindow_c's vtable */

/* ================================================================== d_profile.cpp (the profile list) (pr, linked 0x807686D0-0x8076870F) */

/* 0x807686D0: initProfile: fProfListMg_c::m_data_p = the profile list (PROFILE_LIST) */
static void pr_initProfile(GM_CTX) {
    R(4) = 0x80770000u;
    R(3) = 0x80430000u;
    R(4) = PROFILE_LIST;
    gm_set_u32(FPROF_DATA_P, R(4));
}

/* 0x807686F0: finalizeProlog (the module's prolog calls it): initProfile (a tail call) */
static void pr_finalizeProlog(GM_CTX) {
    hle_fn_1_F0(ctx, base); return;
}

/* 0x80768700: finalizeEpilog: fProfListMg_c::m_data_p cleared */
static void pr_finalizeEpilog(GM_CTX) {
    R(3) = 0x80430000u;
    R(0) = 0;
    gm_set_u32(FPROF_DATA_P, R(0));
}

/* ================================================================== dControllerInformation_c (ci, linked 0x80768710-0x80768ABF) */

/* 0x80768710: the profile's build (CONTROLLER_INFORMATION): new dControllerInformation_c (CI_SIZE bytes) and its constructor */
static void ci_build(GM_CTX) {
    I2_FN(0x80768710u);
    R(3) = 528;
    BL(0x80768724u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80768730u, hle_fn_1_160);
    }
}

/* 0x80768740: the constructor: dBase_c's, the vtable CI_VTABLE, the layout (m2d::EmbedLayout_c at + 112), not created (+ 520) */
static void ci_ctor(GM_CTX) {
    I2_FN(0x80768740u);
    NV_R(31, R(3));
    BL(0x80768758u, __ct__7dBase_cFv_8006C420);
    R(4) = 0x80770000u;
    R(3) = R(31) + 112;
    R(4) = CI_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(4));
    BL(0x8076876Cu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 520, R(0));
    R(3) = R(31);
}

/* 0x80768790: the destructor (vtable + 0x48; this, flags): the layout's, dBase_c's, deleted when flags > 0 */
static void ci_dtor(GM_CTX) {
    I2_FN(0x80768790u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 112;
        BL(0x807687C0u, hle___dt__Q23m2d13EmbedLayout_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x807687CCu, __dt__7dBase_cFv_8006C490);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x807687DCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80768800: create (vtable + 0x08): done once created; else the layout (ci_createLayout, not ready yet: 0), its in-2-button animation reset and played, the layout's calc; created (+ 520), not visible (+ 521), idle (+ 524) */
static void ci_create(GM_CTX) {
    I2_FN(0x80768800u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 520);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        BL(0x8076882Cu, hle_fn_1_2C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(3) = R(31) + 112;
            R(4) = 0;
            R(5) = 0;
            BL(0x8076884Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
            R(3) = R(31) + 112;
            BL(0x80768854u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + 112;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80768868u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            R(3) = 1;
            gm_set_u8(R(31) + 520, R(3));
            R(3) = 1;
            gm_set_u8(R(31) + 521, R(0));
            gm_set_u32(R(31) + 524, R(0));
        }
    }
}

/* 0x807688A0: createLayout: ControllerInformation/ControllerInformation.arc read (false while it loads), the layout built, its three animations, groups and the two text panes ("hold the Wii Remote sideways") registered */
static void ci_createLayout(GM_CTX) {
    I2_FN(0x807688A0u);
    R(5) = 0;
    NV_R(31, CI_PROFILE);
    NV_R(30, R(3));
    R(4) = CI_STR_ARC;
    R(3) = R(3) + 112;
    BL(0x807688D0u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 120);
        R(3) = R(30) + 112;
        R(4) = CI_STR_BRLYT;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x807688FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30) + 112;
        R(4) = CI_ANM_NAMES;
        R(5) = 3;
        BL(0x8076890Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
        R(5) = 0x80770000u;
        R(3) = R(30) + 112;
        R(4) = CI_GROUP_NAMES;
        R(6) = 3;
        R(5) = CI_RO_A5B0;
        BL(0x80768924u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
        R(5) = 0x80770000u;
        R(3) = R(30) + 112;
        R(4) = CI_TPANE_NAMES;
        R(6) = 104;
        R(5) = CI_RO_A5C0;
        R(7) = 2;
        BL(0x80768940u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
        R(3) = 1;
    }
}

/* 0x80768960: execute (vtable + 0x20): when created (+ 520) and visible (+ 521), the state (+ 524): 1 the in animation -> 2; 2 once it ends the loop animation -> 3; 4 (the end) the skip sound, the in / loop animations ended, the hit played -> 0; then the layout's animations and calc */
static void ci_execute(GM_CTX) {
    I2_FN(0x80768960u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 520);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 521);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 524);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                R(4) = 0;
                R(5) = 0;
                R(3) = R(3) + 112;
                BL(0x807689BCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
                R(0) = 2;
                gm_set_u32(R(31) + 524, R(0));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                if (CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    R(3) = R(3) + 112;
                    BL(0x807689D4u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(31) + 112;
                        R(4) = 1;
                        BL(0x807689E8u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
                        R(0) = 3;
                        gm_set_u32(R(31) + 524, R(0));
                    }
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 0x80430000u;
                        R(4) = 133;
                        R(3) = gm_u32(SND_AUDIO_MGR_P);
                        R(5) = 1;
                        BL(0x80768A08u, hle_startSystemSe__11SndAudioMgrFUiUl);
                        R(3) = R(31) + 112;
                        R(4) = 0;
                        BL(0x80768A14u, hle_fn_800C9490);
                        R(3) = R(31) + 112;
                        R(4) = 1;
                        BL(0x80768A20u, hle_fn_800C9490);
                        R(3) = R(31) + 112;
                        R(4) = 2;
                        R(5) = 0;
                        BL(0x80768A30u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
                        R(0) = 0;
                        gm_set_u32(R(31) + 524, R(0));
                    }
                }
            }
            R(3) = R(31) + 112;
            BL(0x80768A40u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + 112;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80768A54u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = 1;
}

/* 0x80768A70: draw (vtable + 0x2C): the layout's entry when created and visible */
static void ci_draw(GM_CTX) {
    I2_FN(0x80768A70u);
    R(0) = gm_u8(R(3) + 520);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 521);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 112;
            BL(0x80768A9Cu, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80768AB0: doDelete (vtable + 0x14): the layout's doDelete (a tail call) */
static void ci_doDelete(GM_CTX) {
    R(3) = R(3) + 112;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* ================================================================== dYesNoWindow_c (yn, linked 0x80768AC0-0x8076A597) */

/* 0x80768AC0: the profile's build (YES_NO_WINDOW): new dYesNoWindow_c (YN_SIZE bytes) and its constructor */
static void yn_build(GM_CTX) {
    I2_FN(0x80768AC0u);
    R(3) = 668;
    BL(0x80768AD4u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80768AE0u, hle_fn_1_510);
    }
}

/* 0x80768AF0: the constructor: dBase_c's, the vtable YN_VTABLE, the layout (+ 112), the state manager (+ 520: its method, factory and check members and their vtables, StateID_InitWait), not loaded (+ 660) */
static void yn_ctor(GM_CTX) {
    I2_FN(0x80768AF0u);
    NV_R(30, R(3));
    BL(0x80768B0Cu, __ct__7dBase_cFv_8006C420);
    R(4) = 0x80770000u;
    R(3) = R(30) + 112;
    R(4) = YN_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80768B20u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = 0x80770000u;
    R(9) = 0x80770000u;
    R(8) = 0x80770000u;
    R(7) = 0x80770000u;
    R(3) = YN_SMGR_BASE_VTABLE;
    R(9) = YN_IDCHK_VTABLE;
    R(8) = YN_FCT_VTABLE;
    R(7) = YN_FSTATE_VTABLE;
    NV_R(31, 0);
    R(6) = 0x80770000u;
    gm_set_u32(R(30) + 520, R(3));
    R(5) = R(30) + 528;
    R(4) = R(30) + 524;
    R(3) = R(30) + 544;
    gm_set_u32(R(30) + 524, R(9));
    R(6) = YN_SID_INITWAIT;
    gm_set_u32(R(30) + 528, R(8));
    gm_set_u32(R(30) + 532, R(7));
    gm_set_u32(R(30) + 536, R(30));
    gm_set_u32(R(30) + 540, R(31));
    BL(0x80768B74u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = 0x80770000u;
    gm_set_u8(R(30) + 660, R(31));
    R(3) = YN_SMGR_VTABLE;
    gm_set_u32(R(30) + 520, R(3));
    R(3) = R(30);
}

/* 0x80768BA0: ~sStateMgrIf_c (its vtable YN_IF_MGR_VTABLE; this, flags) - the module's template copy */
static void yn_dtor_sStateMgrIf(GM_CTX) {
    I2_FN(0x80768BA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80768BC8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80768BE0: ~sStateIDChkIf_c (YN_IF_IDCHK_VTABLE) - template copy */
static void yn_dtor_sStateIDChkIf(GM_CTX) {
    I2_FN(0x80768BE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80768C08u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80768C20: ~sStateIDChk_c (YN_IDCHK_VTABLE) - template copy */
static void yn_dtor_sStateIDChk(GM_CTX) {
    I2_FN(0x80768C20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80768C48u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80768C60: ~sStateFctIf_c (YN_IF_FCT_VTABLE) - template copy */
static void yn_dtor_sStateFctIf(GM_CTX) {
    I2_FN(0x80768C60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80768C88u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80768CA0: ~sStateIf_c (YN_IF_STATE_VTABLE) - template copy */
static void yn_dtor_sStateIf(GM_CTX) {
    I2_FN(0x80768CA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80768CC8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80768CE0: ~sFState_c<dYesNoWindow_c> (YN_FSTATE_VTABLE) - template copy */
static void yn_dtor_sFState(GM_CTX) {
    I2_FN(0x80768CE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80768D08u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80768D20: ~sFStateFct_c<dYesNoWindow_c> (YN_FCT_VTABLE) - template copy */
static void yn_dtor_sFStateFct(GM_CTX) {
    I2_FN(0x80768D20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80768D48u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80768D60: ~sStateMgr_c<dYesNoWindow_c, sStateMethodUsr_FI_c, sFStateFct_c, sStateIDChk_c> (YN_SMGR_BASE_VTABLE): its method, factory and check members' destructors - template copy */
static void yn_dtor_sStateMgr(GM_CTX) {
    I2_FN(0x80768D60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80768D94u, hle___dt__15dStateMgrBase_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80768DA4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80768DC0: ~sFStateMgr_c<dYesNoWindow_c, sStateMethodUsr_FI_c> (YN_SMGR_VTABLE): as ~sStateMgr_c - template copy */
static void yn_dtor_sFStateMgr(GM_CTX) {
    I2_FN(0x80768DC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80768DF8u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80768E08u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80768E30: the destructor (vtable + 0x48; this, flags): the state manager's members, the layout's, dBase_c's, deleted when flags > 0 */
static void yn_dtor(GM_CTX) {
    I2_FN(0x80768E30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(0) = a_ + 0x208u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80768E70u, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
        R(3) = R(30) + 112;
        R(4) = -1;
        BL(0x80768E7Cu, hle___dt__Q23m2d13EmbedLayout_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80768E88u, __dt__7dBase_cFv_8006C490);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80768E98u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80768EC0: create (vtable + 0x08): done once loaded; else Layout/yesnoWindow/yesnoWindow.arc read (not ready yet: 0), the layout built, its animations, groups, panes and texts registered (yn_populateLayout), the cursor, StateID_InitWait */
static void yn_create(GM_CTX) {
    I2_FN(0x80768EC0u);
    NV_R(31, YN_PROFILE);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 660);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(4) = YN_STR_ARC;
        R(5) = 0;
        R(3) = R(3) + 112;
        BL(0x80768F04u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(12) = gm_u32(R(30) + 120);
            R(3) = R(30) + 112;
            R(4) = YN_STR_BRLYT;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80768F30u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(30) + 112;
            R(4) = YN_ANM_NAMES;
            R(5) = 10;
            BL(0x80768F40u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
            R(5) = 0x80770000u;
            R(3) = R(30) + 112;
            R(4) = YN_GROUP_NAMES;
            R(6) = 23;
            R(5) = YN_RO_A5C8;
            BL(0x80768F58u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
            R(5) = 0x80770000u;
            R(3) = R(30) + 112;
            R(4) = YN_TPANE_FIXED_NAMES;
            R(6) = 0;
            R(5) = YN_RO_A628;
            R(7) = 4;
            BL(0x80768F74u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
            R(0) = 143;
            gm_set_u8(R(30) + 124, R(0));
            R(3) = R(30) + 112;
            BL(0x80768F84u, CBGetBytesAvailableForRead_80007220);
            gm_set_u32(R(30) + 580, R(3));
            R(3) = R(30) + 112;
            R(4) = YN_PIC_NAMES;
            R(5) = R(30) + 584;
            R(6) = 3;
            BL(0x80768F9Cu, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
            R(3) = R(30) + 112;
            R(4) = YN_TPANE_NAMES;
            R(5) = R(30) + 596;
            R(6) = 10;
            BL(0x80768FB0u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
            R(3) = R(30) + 112;
            R(4) = YN_NULL_NAMES;
            R(5) = R(30) + 636;
            R(6) = 2;
            BL(0x80768FC4u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
            R(5) = 0;
            R(0) = 1;
            gm_set_u8(R(30) + 661, R(5));
            R(3) = R(30) + 112;
            R(4) = gm_u32(R(30) + 580);
            gm_set_u8(R(30) + 660, R(0));
            gm_set_u8(R(30) + 664, R(5));
            gm_set_u32(R(30) + 656, R(5));
            gm_set_u8(R(30) + 665, R(5));
            gm_set_u8(R(30) + 666, R(5));
            R(0) = gm_u8(R(4) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(4) + 187, R(0));
            BL(0x80768FFCu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
            R(3) = R(30) + 112;
            R(4) = 20;
            R(5) = 0;
            BL(0x8076900Cu, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
            R(3) = R(30) + 112;
            BL(0x80769014u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(30) + 120);
            R(3) = R(30) + 112;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80769028u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 1;
        }
    }
}

/* 0x80769050: execute (vtable + 0x20): when loaded (+ 660) and active (+ 661), the state machine, the animations and the layout's calc; else, while the background is hidden (+ 666), the layout's calc */
static void yn_execute(GM_CTX) {
    I2_FN(0x80769050u);
    int skip_807690CC = 0;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 660);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 661);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            { uint32_t ea_ = R(3) + 520; R(12) = gm_u32(ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x8076908Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(31) + 112;
            BL(0x80769094u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + 120);
            R(3) = R(31) + 112;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x807690A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_807690CC = 1;
        }
    }
    if (!skip_807690CC) {
        R(0) = gm_u8(R(3) + 666);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + 120);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            R(3) = R(3) + 112;
            { ctx->lr = 0x807690CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = 1;
}

/* 0x807690F0: sStateMgr_c::executeState (vtable + 0x10): the method's (a tail call through + 24's vtable + 16) - template copy */
static void yn_sStateMgr_executeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80769100: draw (vtable + 0x2C): the layout's entry when loaded and active, or while the background is hidden */
static void yn_draw(GM_CTX) {
    I2_FN(0x80769100u);
    int skip_80769144 = 0;
    R(0) = gm_u8(R(3) + 660);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 661);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 112;
            BL(0x8076912Cu, hle_fn_80006EA0);
            skip_80769144 = 1;
        }
    }
    if (!skip_80769144) {
        R(0) = gm_u8(R(3) + 666);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 112;
            BL(0x80769144u, hle_fn_80006EA0);
        }
    }
    R(3) = 1;
}

/* 0x80769160: doDelete (vtable + 0x14): the layout's doDelete (a tail call) */
static void yn_doDelete(GM_CTX) {
    R(3) = R(3) + 112;
    hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); return;
}

/* 0x80769170: populateLayout: the window type's (+ 652) main message and its parameters (the star coins required + 656 for a hint movie), the pictures' visibility, the save icon, the cursor's start position */
static void yn_populateLayout(GM_CTX) {
    I2_FN(0x80769170u);
    int skip_807693F8 = 0;
    int skip_80769414 = 0;
    int skip_80769418 = 0;
    NV_R(31, YN_RO_A5C8);
    NV_R(28, R(3));
    BL(0x8076919Cu, hle_getMesRes__10dMessage_cFv);
    R(5) = gm_u32(R(28) + 652);
    R(4) = YN_RO_A638;
    NV_R(30, R(3));
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 6);
    NV_R(29, gm_u32(R(4) + R(0)));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80770000u;
        R(5) = gm_u32(R(28) + 616);
        R(3) = R(28) + 656;
        R(6) = 1;
        R(4) = YN_DATA_B884;
        BL(0x807691D0u, LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60);
        R(3) = gm_u32(R(28) + 604);
        R(4) = R(30);
        R(5) = 302;
        R(6) = 7;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x807691ECu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = gm_u32(R(28) + 608);
        R(4) = R(30);
        R(5) = 302;
        R(6) = 7;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80769208u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = gm_u32(R(28) + 612);
        R(4) = R(30);
        R(5) = 302;
        R(6) = 8;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80769224u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = gm_u32(R(28) + 596);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(28) + 636);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 14);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = 0x80430000u;
            R(4) = gm_u8(WMAP_WORLD_NO);
            R(3) = gm_u32(DINFO_P);
            R(0) = R(4) + 1;
            gm_set_u32(R(3) + 948, R(0));
        }
        R(0) = gm_u32(R(28) + 652);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 20);
        if (CR_BIT(ctx, 2)) {
            R(3) = DINFO_START_GAME;
            R(0) = gm_u8(DINFO_START_GAME_C);
            cr_cmp_u(ctx, 0, R(0), 0x7u);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(DINFO_START_GAME_D);
                cr_cmp_u(ctx, 0, R(0), 0x17u);
                if (CR_BIT(ctx, 2)) {
                    NV_R(29, 56);
                }
            }
        }
        R(3) = gm_u32(R(28) + 596);
        R(4) = R(30);
        R(6) = R(29);
        R(5) = 0;
        R(0) = gm_u8(R(3) + 187);
        R(7) = 0;
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(28) + 636);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(28) + 596);
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x807692DCu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = gm_u32(R(28) + 600);
        R(4) = R(30);
        R(6) = R(29);
        R(5) = 0;
        R(7) = 0;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x807692F8u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    }
    R(4) = gm_u32(R(28) + 652);
    R(5) = YN_RO_A6AC;
    R(6) = gm_u32(R(28) + 584);
    R(3) = YN_RO_A704;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(0) - R(4);
    R(0) = gm_u8(R(6) + 187);
    R(4) = gm_u8(R(5) + R(4));
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | R(4);
    gm_set_u8(R(6) + 187, R(0));
    R(4) = gm_u32(R(28) + 652);
    R(6) = gm_u32(R(28) + 588);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(0) - R(4);
    R(0) = gm_u8(R(6) + 187);
    R(4) = R(4) + 1;
    R(4) = gm_u8(R(5) + R(4));
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | R(4);
    gm_set_u8(R(6) + 187, R(0));
    R(4) = gm_u32(R(28) + 652);
    R(6) = gm_u32(R(28) + 592);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(0) - R(4);
    R(0) = gm_u8(R(6) + 187);
    R(4) = R(4) + 2;
    R(4) = gm_u8(R(5) + R(4));
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | R(4);
    gm_set_u8(R(6) + 187, R(0));
    R(4) = gm_u32(R(28) + 652);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    R(0) = gm_u32(R(3) + R(0));
    gm_set_u32(R(28) + 644, R(0));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 15);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 19);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 20);
                if (!CR_BIT(ctx, 2)) skip_807693F8 = 1;
                if (!skip_807693F8) {
                    R(3) = 0x80310000u;
                    NV_R(29, 36);
                    R(3) = DINFO_START_GAME;
                    NV_R(31, 37);
                    R(0) = gm_u8(DINFO_START_GAME_C);
                    cr_cmp_u(ctx, 0, R(0), 0x7u);
                    if (!CR_BIT(ctx, 2)) skip_80769418 = 1;
                    if (!skip_80769418) {
                        R(0) = gm_u8(DINFO_START_GAME_D);
                        cr_cmp_u(ctx, 0, R(0), 0x17u);
                        if (!CR_BIT(ctx, 2)) skip_80769418 = 1;
                        if (!skip_80769418) {
                            NV_R(29, 35);
                            skip_80769418 = 1;
                        }
                    }
                }
            }
            if (!skip_807693F8 && !skip_80769418) {
                NV_R(29, 38);
                NV_R(31, 39);
                skip_80769418 = 1;
            }
        }
        if (!skip_807693F8 && !skip_80769418) {
            NV_R(29, 45);
            NV_R(31, 43);
            skip_80769418 = 1;
        }
    }
    if (!skip_807693F8 && !skip_80769418) {
        NV_R(29, 42);
        NV_R(31, 43);
        skip_80769418 = 1;
    }
    if (!skip_80769418) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
        NV_R(31, 41);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 6);
            if (!CR_BIT(ctx, 2)) skip_80769414 = 1;
        }
        if (!skip_80769414) {
            NV_R(29, 44);
            skip_80769418 = 1;
        }
        if (!skip_80769418) {
            NV_R(29, 40);
        }
    }
    R(3) = gm_u32(R(28) + 620);
    R(4) = R(30);
    R(6) = R(29);
    R(5) = 0;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80769434u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(28) + 624);
    R(4) = R(30);
    R(6) = R(29);
    R(5) = 0;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80769450u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(28) + 628);
    R(4) = R(30);
    R(6) = R(31);
    R(5) = 0;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x8076946Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(28) + 632);
    R(4) = R(30);
    R(6) = R(31);
    R(5) = 0;
    R(7) = 0;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x80769488u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(0) = gm_u32(R(28) + 652);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(28) + 640);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, R(0));
    } else {
        R(3) = gm_u32(R(28) + 640);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
    }
}

/* 0x807694E0: initializeState_InitWait: the root pane hidden unless the background is (+ 666) */
static void yn_initializeState_InitWait(GM_CTX) {
    R(0) = gm_u8(R(3) + 666);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) return;
    R(3) = gm_u32(R(3) + 580);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, R(0));
}

/* 0x80769500: executeState_InitWait: active, not animating, not kept open; changeState(StateID_OpenAnimeEndWait) through the state manager's vtable (a tail call) */
static void yn_executeState_InitWait(GM_CTX) {
    R(0) = 0;
    R(4) = 1;
    gm_set_u8(R(3) + 661, R(4));
    R(4) = YN_SID_OPENANIMEENDWAIT;
    gm_set_u8(R(3) + 663, R(0));
    gm_set_u8(R(3) + 664, R(0));
    { uint32_t ea_ = R(3) + 520; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80769530: sStateMgr_c::changeState (vtable + 0x18): the method's (a tail call) - template copy */
static void yn_sStateMgr_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80769540: finalizeState_InitWait (empty) */
static void yn_finalizeState_InitWait(GM_CTX) {
}

/* 0x80769550: initializeState_OpenAnimeEndWait: not cancelled, the root pane shown, animating; all animations ended, the buttons' in animations reversed, the background's in animation for the windowed types (a jump table by type) unless hidden, the quick-saved type's, the window's, the opening sound, then yn_populateLayout */
static void yn_initializeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x80769550u);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 665, R(0));
    R(0) = 1;
    R(5) = gm_u32(R(3) + 580);
    R(4) = gm_u8(R(5) + 187);
    R(4) = R(4) & 0xFEu;
    R(4) = R(4) | 0x1u;
    gm_set_u8(R(5) + 187, R(4));
    gm_set_u8(R(3) + 663, R(0));
    R(3) = R(3) + 112;
    BL(0x80769590u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + 112;
    R(4) = 4;
    R(5) = 0;
    BL(0x807695A0u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 112;
    R(4) = 5;
    R(5) = 0;
    BL(0x807695B0u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 112;
    R(4) = 6;
    R(5) = 0;
    BL(0x807695C0u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(0) = gm_u32(R(31) + 652);
    cr_cmp_u(ctx, 0, R(0), 0x1Cu);
    if (!CR_BIT(ctx, 1)) {
        R(3) = 0x80770000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = YN_JT_OPEN;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        if (ctx->ctr != 0x80769600u) {
            R(0) = gm_u8(R(31) + 666);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31) + 112;
                R(4) = 20;
                R(5) = 0;
                BL(0x80769600u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            }
        }
    }
    R(0) = gm_u32(R(31) + 652);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 112;
        R(4) = 1;
        R(5) = 0;
        BL(0x8076961Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(3) = R(31) + 112;
    R(4) = 0;
    R(5) = 0;
    BL(0x8076962Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = 0x80430000u;
    R(4) = 127;
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(5) = 1;
    BL(0x80769640u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = R(31);
    BL(0x80769648u, hle_fn_1_B90);
}

/* 0x80769660: executeState_OpenAnimeEndWait: once no animation runs, the hit flag cleared and changeState(StateID_ButtonOnStageAnimeEndWait) */
static void yn_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x80769660u);
    NV_R(31, R(3));
    R(3) = R(3) + 112;
    BL(0x8076967Cu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 662, R(0));
        R(4) = 0x80770000u;
        R(3) = R(31) + 520;
        R(12) = gm_u32(R(31) + 520);
        R(4) = YN_SID_BUTTONONSTAGEANIMEENDWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x807696A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x807696C0: finalizeState_OpenAnimeEndWait: not animating, the background no longer hidden (+ 666) */
static void yn_finalizeState_OpenAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 663, R(0));
    gm_set_u8(R(3) + 666, R(0));
}

/* 0x807696D0: initializeState_ButtonOnStageAnimeEndWait: animating, the three buttons' in animations */
static void yn_initializeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x807696D0u);
    R(4) = 4;
    R(5) = 0;
    R(0) = 1;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 663, R(0));
    R(3) = R(3) + 112;
    BL(0x807696FCu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 112;
    R(4) = 5;
    R(5) = 0;
    BL(0x8076970Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + 112;
    R(4) = 6;
    R(5) = 0;
    BL(0x8076971Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80769730: executeState_ButtonOnStageAnimeEndWait: once no animation runs, changeState(StateID_ButtonChangeAnimeEndWait) */
static void yn_executeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    I2_FN(0x80769730u);
    NV_R(31, R(3));
    R(3) = R(3) + 112;
    BL(0x8076974Cu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 520);
        R(4) = 0x80770000u;
        R(3) = R(31) + 520;
        R(12) = gm_u32(R(12) + 24);
        R(4) = YN_SID_BUTTONCHANGEANIMEENDWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80769770u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80769790: finalizeState_ButtonOnStageAnimeEndWait: the previous cursor position (+ 648) -1, not animating */
static void yn_finalizeState_ButtonOnStageAnimeEndWait(GM_CTX) {
    R(4) = -1;
    R(0) = 0;
    gm_set_u32(R(3) + 648, R(4));
    gm_set_u8(R(3) + 663, R(0));
}

/* 0x807697B0: initializeState_ButtonChangeAnimeEndWait: animating, all animations ended, the previous button's off animation (when there is one), the cursor recorded as previous (+ 648), the current button's on animation */
static void yn_initializeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x807697B0u);
    R(0) = 1;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 663, R(0));
    R(3) = R(3) + 112;
    BL(0x807697D4u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(4) = gm_u32(R(31) + 648);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 0)) {
        R(3) = R(31) + 112;
        R(4) = R(4) + 17;
        R(5) = 0;
        BL(0x807697F0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(4) = gm_u32(R(31) + 644);
    R(3) = R(31) + 112;
    gm_set_u32(R(31) + 648, R(4));
    R(5) = 0;
    R(4) = R(4) + 7;
    BL(0x80769808u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80769820: executeState_ButtonChangeAnimeEndWait: once the animations end, changeState(StateID_SelectWait) */
static void yn_executeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x80769820u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 112;
    BL(0x80769840u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 520);
        R(4) = 0x80770000u;
        R(3) = R(31) + 520;
        R(12) = gm_u32(R(12) + 24);
        R(4) = YN_SID_SELECTWAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80769864u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80769880: finalizeState_ButtonChangeAnimeEndWait: not animating */
static void yn_finalizeState_ButtonChangeAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 663, R(0));
}

/* 0x80769890: initializeState_SelectWait: the quick-saved type's loop animation, the window's loop animation, the select cursor on the current button's picture (dGameCom::SelectCursorSetup) */
static void yn_initializeState_SelectWait(GM_CTX) {
    I2_FN(0x80769890u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 652);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
    if (CR_BIT(ctx, 2)) {
        R(4) = 3;
        R(3) = R(3) + 112;
        BL(0x807698BCu, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    }
    R(3) = R(31) + 112;
    R(4) = 2;
    BL(0x807698C8u, hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi);
    R(0) = gm_u32(R(31) + 644);
    R(4) = 0;
    R(5) = 0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    R(3) = gm_u32(R(3) + 584);
    BL(0x807698E4u, SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib_800B44D0);
}

/* 0x80769900: executeState_SelectWait: a cancel (+ 665): the quick-saved type's hit animation, -> StateID_ClouseAnimeEndWait; a hit (+ 662): the game's music stopped (dAudio::pauseOffGameWithReset) on Yes for the return-to-map / back-to-course types, -> StateID_HitAnimeEndWait; a cursor move: the cursor sound, -> StateID_ButtonChangeAnimeEndWait */
static void yn_executeState_SelectWait(GM_CTX) {
    I2_FN(0x80769900u);
    int skip_807699A4 = 0;
    NV_R(31, YN_SID_REC_INITWAIT);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 665);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 652);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(3) + 112;
            BL(0x80769940u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
            R(3) = R(30) + 112;
            R(4) = 16;
            R(5) = 0;
            BL(0x80769950u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        }
        R(12) = gm_u32(R(30) + 520);
        R(3) = R(30) + 520;
        R(4) = YN_SID_CLOUSEANIMEENDWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80769968u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u8(R(3) + 662);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 652);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 26);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                    if (!CR_BIT(ctx, 2)) skip_807699A4 = 1;
                }
            }
            if (!skip_807699A4) {
                R(0) = gm_u32(R(3) + 644);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    BL(0x807699A4u, pauseOffGameWithReset__6dAudioFv_8006A990);
                }
            }
            R(12) = gm_u32(R(30) + 520);
            R(3) = R(30) + 520;
            R(4) = YN_SID_HITANIMEENDWAIT;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x807699BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(4) = gm_u32(R(3) + 648);
            R(0) = gm_u32(R(3) + 644);
            cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                R(4) = 120;
                R(3) = gm_u32(SND_AUDIO_MGR_P);
                R(5) = 1;
                BL(0x807699E4u, hle_startSystemSe__11SndAudioMgrFUiUl);
                R(12) = gm_u32(R(30) + 520);
                R(3) = R(30) + 520;
                R(4) = YN_SID_BUTTONCHANGEANIMEENDWAIT;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x807699FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80769A20: finalizeState_SelectWait: the select cursor cancelled (dSelectCursor_c::m_instance, HideSelectCursor 0; a tail call) */
static void yn_finalizeState_SelectWait(GM_CTX) {
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(SELECT_CURSOR_P);
    hle_HideSelectCursor(ctx, base); return;
}

/* 0x80769A30: initializeState_HitAnimeEndWait: all animations ended, animating, the hit flag cleared, the quick-saved type's hit animation, the button's hit animation, the wait sound */
static void yn_initializeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x80769A30u);
    NV_R(31, R(3));
    R(3) = R(3) + 112;
    BL(0x80769A4Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(0) = gm_u32(R(31) + 652);
    R(4) = 1;
    R(3) = 0;
    gm_set_u8(R(31) + 663, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
    gm_set_u8(R(31) + 662, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 112;
        R(4) = 16;
        R(5) = 0;
        BL(0x80769A78u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(4) = gm_u32(R(31) + 644);
    R(3) = R(31) + 112;
    R(5) = 0;
    R(4) = R(4) + 13;
    BL(0x80769A8Cu, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = 0x80430000u;
    R(4) = 121;
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(5) = 1;
    BL(0x80769AA0u, hle_startSystemSe__11SndAudioMgrFUiUl);
}

/* 0x80769AC0: executeState_HitAnimeEndWait: once the animations end, StateID_HitAnimeAfterWait when kept open (+ 664), else StateID_ClouseAnimeEndWait */
static void yn_executeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x80769AC0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 112;
    BL(0x80769AE0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 664);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 520);
            R(4) = 0x80770000u;
            R(3) = R(31) + 520;
            R(12) = gm_u32(R(12) + 24);
            R(4) = YN_SID_HITANIMEAFTERWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x80769B10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + 520);
            R(4) = 0x80770000u;
            R(3) = R(31) + 520;
            R(12) = gm_u32(R(12) + 24);
            R(4) = YN_SID_CLOUSEANIMEENDWAIT;
            ctx->ctr = R(12);
            { ctx->lr = 0x80769B30u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80769B50: finalizeState_HitAnimeEndWait: not animating */
static void yn_finalizeState_HitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 663, R(0));
}

/* 0x80769B60: initializeState_ClouseAnimeEndWait: animating, all animations ended, the background's out animation for the windowed types (a jump table by type) unless hidden, the closing sound, the window's out animation */
static void yn_initializeState_ClouseAnimeEndWait(GM_CTX) {
    I2_FN(0x80769B60u);
    R(0) = 1;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 663, R(0));
    R(3) = R(3) + 112;
    BL(0x80769B84u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(0) = gm_u32(R(31) + 652);
    cr_cmp_u(ctx, 0, R(0), 0x1Cu);
    if (!CR_BIT(ctx, 1)) {
        R(3) = 0x80770000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = YN_JT_CLOSE;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        if (ctx->ctr != 0x80769BC4u) {
            R(0) = gm_u8(R(31) + 666);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31) + 112;
                R(4) = 21;
                R(5) = 0;
                BL(0x80769BC4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
            }
        }
    }
    R(3) = 0x80430000u;
    R(4) = 122;
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    R(5) = 1;
    BL(0x80769BD8u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = R(31) + 112;
    R(4) = 22;
    R(5) = 0;
    BL(0x80769BE8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}

/* 0x80769C00: executeState_ClouseAnimeEndWait: once the animations end, inactive (+ 661), -> StateID_InitWait */
static void yn_executeState_ClouseAnimeEndWait(GM_CTX) {
    I2_FN(0x80769C00u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + 112;
    BL(0x80769C20u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 661, R(0));
        R(4) = 0x80770000u;
        R(3) = R(31) + 520;
        R(12) = gm_u32(R(31) + 520);
        R(4) = YN_SID_INITWAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80769C4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80769C60: finalizeState_ClouseAnimeEndWait: not animating */
static void yn_finalizeState_ClouseAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 663, R(0));
}

/* 0x80769C70: initializeState_HitAnimeAfterWait: the hit flag (+ 662) cleared */
static void yn_initializeState_HitAnimeAfterWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 662, R(0));
}

/* 0x80769C80: executeState_HitAnimeAfterWait (empty) */
static void yn_executeState_HitAnimeAfterWait(GM_CTX) {
}

/* 0x80769C90: finalizeState_HitAnimeAfterWait (empty) */
static void yn_finalizeState_HitAnimeAfterWait(GM_CTX) {
}

/* 0x80769CA0: sStateIDChk_c::isNormalID (vtable + 0x0C): true - template copy */
static void yn_sStateIDChk_isNormalID(GM_CTX) {
    R(3) = 1;
}

/* 0x80769CB0: sFStateFct_c::build(id) (vtable + 0x0C): the factory's state (+ 4) for a non-null id (its vtable + 12), else null - template copy */
static void yn_sFStateFct_build(GM_CTX) {
    I2_FN(0x80769CB0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80769CE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80769D10: sFStateFct_c::dispose(state&) (vtable + 0x10): the pointer cleared - template copy */
static void yn_sFStateFct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80769D20: sFState_c::initialize (vtable + 0x0C): the id's initializeState(owner) (+ 8 the id, + 4 the owner; a tail call) - template copy */
static void yn_sFState_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80769D40: sFState_c::execute (vtable + 0x10): the id's executeState(owner) - template copy */
static void yn_sFState_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80769D60: sFState_c::finalize (vtable + 0x14): the id's finalizeState(owner) - template copy */
static void yn_sFState_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80769D80: sStateMgr_c::initializeState (vtable + 0x0C): the method's - template copy */
static void yn_sStateMgr_initializeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80769D90: sStateMgr_c::finalizeState (vtable + 0x14): the method's - template copy */
static void yn_sStateMgr_finalizeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80769DA0: sStateMgr_c::refreshState (vtable + 0x1C): the method's - template copy */
static void yn_sStateMgr_refreshState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80769DB0: sStateMgr_c::getState (vtable + 0x20): the method's - template copy */
static void yn_sStateMgr_getState(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80769DC0: sStateMgr_c::getNewStateID (vtable + 0x24): the method's - template copy */
static void yn_sStateMgr_getNewStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80769DD0: sStateMgr_c::getStateID (vtable + 0x28): the method's - template copy */
static void yn_sStateMgr_getStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80769DE0: sStateMgr_c::getOldStateID (vtable + 0x2C): the method's - template copy */
static void yn_sStateMgr_getOldStateID(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80769E80: the unit's static init: the 8 StateIDs (sFStateID_c<dYesNoWindow_c>, YN_SID_*) from the PTMF table YN_PTMF, each registered for destruction (the template copy 0x8076A4B0) */
static void yn_staticInit(GM_CTX) {
    I2_FN(0x80769E80u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80770000u);
    NV_R(28, 0x80770000u);
    NV_R(29, YN_PROFILE);
    R(3) = YN_PTMF;
    NV_R(27, gm_u32(YN_PTMF));
    R(6) = YN_PTMF + 12;
    R(5) = YN_PTMF + 24;
    R(12) = gm_u32(YN_PTMF + 4);
    NV_R(28, YN_SID_REC_INITWAIT);
    R(11) = gm_u32(YN_PTMF + 8);
    R(4) = YN_STR_INITWAIT;
    R(10) = gm_u32(YN_PTMF + 12);
    R(3) = YN_SID_INITWAIT;
    R(9) = gm_u32(YN_PTMF + 16);
    R(8) = gm_u32(YN_PTMF + 20);
    R(7) = gm_u32(YN_PTMF + 24);
    R(6) = gm_u32(YN_PTMF + 28);
    R(0) = gm_u32(YN_PTMF + 32);
    gm_set_u32(sp + 260, R(27));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80769F04u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80770000u);
    R(3) = YN_SID_INITWAIT;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, YN_SID_VTABLE);
    R(12) = gm_u32(sp + 288);
    NV_R(31, 0x80770000u);
    R(11) = gm_u32(sp + 292);
    R(4) = YN_SID_DTOR;
    R(10) = gm_u32(sp + 272);
    R(5) = YN_SID_REC_INITWAIT;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(YN_SID_INITWAIT, R(30));
    gm_set_u32(YN_SID_INITWAIT + 12, R(27));
    gm_set_u32(YN_SID_INITWAIT + 16, R(12));
    gm_set_u32(YN_SID_INITWAIT + 20, R(11));
    gm_set_u32(YN_SID_INITWAIT + 24, R(10));
    gm_set_u32(YN_SID_INITWAIT + 28, R(9));
    gm_set_u32(YN_SID_INITWAIT + 32, R(8));
    gm_set_u32(YN_SID_INITWAIT + 36, R(7));
    gm_set_u32(YN_SID_INITWAIT + 40, R(6));
    gm_set_u32(YN_SID_INITWAIT + 44, R(0));
    BL(0x80769F6Cu, __register_global_object_80768650);
    R(3) = YN_PTMF + 36;
    R(6) = YN_PTMF + 48;
    R(5) = YN_PTMF + 60;
    NV_R(27, gm_u32(YN_PTMF + 36));
    R(12) = gm_u32(YN_PTMF + 40);
    R(4) = YN_STR_OPENANIMEENDWAIT;
    R(11) = gm_u32(YN_PTMF + 44);
    R(3) = YN_SID_OPENANIMEENDWAIT;
    R(10) = gm_u32(YN_PTMF + 48);
    R(9) = gm_u32(YN_PTMF + 52);
    R(8) = gm_u32(YN_PTMF + 56);
    R(7) = gm_u32(YN_PTMF + 60);
    R(6) = gm_u32(YN_PTMF + 64);
    R(0) = gm_u32(YN_PTMF + 68);
    gm_set_u32(sp + 224, R(27));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80769FCCu, hle___ct__12dStateBase_cFPCc);
    R(3) = YN_SID_OPENANIMEENDWAIT;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = YN_SID_DTOR;
    R(11) = gm_u32(sp + 256);
    R(5) = YN_SID_REC_OPENANIMEENDWAIT;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(YN_SID_OPENANIMEENDWAIT, R(30));
    gm_set_u32(YN_SID_OPENANIMEENDWAIT + 12, R(27));
    gm_set_u32(YN_SID_OPENANIMEENDWAIT + 16, R(12));
    gm_set_u32(YN_SID_OPENANIMEENDWAIT + 20, R(11));
    gm_set_u32(YN_SID_OPENANIMEENDWAIT + 24, R(10));
    gm_set_u32(YN_SID_OPENANIMEENDWAIT + 28, R(9));
    gm_set_u32(YN_SID_OPENANIMEENDWAIT + 32, R(8));
    gm_set_u32(YN_SID_OPENANIMEENDWAIT + 36, R(7));
    gm_set_u32(YN_SID_OPENANIMEENDWAIT + 40, R(6));
    gm_set_u32(YN_SID_OPENANIMEENDWAIT + 44, R(0));
    BL(0x8076A028u, __register_global_object_80768650);
    R(3) = YN_PTMF + 72;
    R(6) = YN_PTMF + 84;
    R(5) = YN_PTMF + 96;
    NV_R(27, gm_u32(YN_PTMF + 72));
    R(12) = gm_u32(YN_PTMF + 76);
    R(4) = YN_STR_BUTTONONSTAGEANIMEENDWAIT;
    R(11) = gm_u32(YN_PTMF + 80);
    R(3) = YN_SID_BUTTONONSTAGEANIMEENDWAIT;
    R(10) = gm_u32(YN_PTMF + 84);
    R(9) = gm_u32(YN_PTMF + 88);
    R(8) = gm_u32(YN_PTMF + 92);
    R(7) = gm_u32(YN_PTMF + 96);
    R(6) = gm_u32(YN_PTMF + 100);
    R(0) = gm_u32(YN_PTMF + 104);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x8076A088u, hle___ct__12dStateBase_cFPCc);
    R(3) = YN_SID_BUTTONONSTAGEANIMEENDWAIT;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = YN_SID_DTOR;
    R(11) = gm_u32(sp + 220);
    R(5) = YN_SID_REC_BUTTONONSTAGEANIMEENDWAIT;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(YN_SID_BUTTONONSTAGEANIMEENDWAIT, R(30));
    gm_set_u32(YN_SID_BUTTONONSTAGEANIMEENDWAIT + 12, R(27));
    gm_set_u32(YN_SID_BUTTONONSTAGEANIMEENDWAIT + 16, R(12));
    gm_set_u32(YN_SID_BUTTONONSTAGEANIMEENDWAIT + 20, R(11));
    gm_set_u32(YN_SID_BUTTONONSTAGEANIMEENDWAIT + 24, R(10));
    gm_set_u32(YN_SID_BUTTONONSTAGEANIMEENDWAIT + 28, R(9));
    gm_set_u32(YN_SID_BUTTONONSTAGEANIMEENDWAIT + 32, R(8));
    gm_set_u32(YN_SID_BUTTONONSTAGEANIMEENDWAIT + 36, R(7));
    gm_set_u32(YN_SID_BUTTONONSTAGEANIMEENDWAIT + 40, R(6));
    gm_set_u32(YN_SID_BUTTONONSTAGEANIMEENDWAIT + 44, R(0));
    BL(0x8076A0E4u, __register_global_object_80768650);
    R(3) = YN_PTMF + 108;
    R(6) = YN_PTMF + 120;
    R(5) = YN_PTMF + 132;
    NV_R(27, gm_u32(YN_PTMF + 108));
    R(12) = gm_u32(YN_PTMF + 112);
    R(4) = YN_STR_BUTTONCHANGEANIMEENDWAIT;
    R(11) = gm_u32(YN_PTMF + 116);
    R(3) = YN_SID_BUTTONCHANGEANIMEENDWAIT;
    R(10) = gm_u32(YN_PTMF + 120);
    R(9) = gm_u32(YN_PTMF + 124);
    R(8) = gm_u32(YN_PTMF + 128);
    R(7) = gm_u32(YN_PTMF + 132);
    R(6) = gm_u32(YN_PTMF + 136);
    R(0) = gm_u32(YN_PTMF + 140);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x8076A144u, hle___ct__12dStateBase_cFPCc);
    R(3) = YN_SID_BUTTONCHANGEANIMEENDWAIT;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = YN_SID_DTOR;
    R(11) = gm_u32(sp + 184);
    R(5) = YN_SID_REC_BUTTONCHANGEANIMEENDWAIT;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(YN_SID_BUTTONCHANGEANIMEENDWAIT, R(30));
    gm_set_u32(YN_SID_BUTTONCHANGEANIMEENDWAIT + 12, R(27));
    gm_set_u32(YN_SID_BUTTONCHANGEANIMEENDWAIT + 16, R(12));
    gm_set_u32(YN_SID_BUTTONCHANGEANIMEENDWAIT + 20, R(11));
    gm_set_u32(YN_SID_BUTTONCHANGEANIMEENDWAIT + 24, R(10));
    gm_set_u32(YN_SID_BUTTONCHANGEANIMEENDWAIT + 28, R(9));
    gm_set_u32(YN_SID_BUTTONCHANGEANIMEENDWAIT + 32, R(8));
    gm_set_u32(YN_SID_BUTTONCHANGEANIMEENDWAIT + 36, R(7));
    gm_set_u32(YN_SID_BUTTONCHANGEANIMEENDWAIT + 40, R(6));
    gm_set_u32(YN_SID_BUTTONCHANGEANIMEENDWAIT + 44, R(0));
    BL(0x8076A1A0u, __register_global_object_80768650);
    R(3) = YN_PTMF + 144;
    R(6) = YN_PTMF + 156;
    R(5) = YN_PTMF + 168;
    NV_R(27, gm_u32(YN_PTMF + 144));
    R(12) = gm_u32(YN_PTMF + 148);
    R(4) = YN_STR_SELECTWAIT;
    R(11) = gm_u32(YN_PTMF + 152);
    R(3) = YN_SID_SELECTWAIT;
    R(10) = gm_u32(YN_PTMF + 156);
    R(9) = gm_u32(YN_PTMF + 160);
    R(8) = gm_u32(YN_PTMF + 164);
    R(7) = gm_u32(YN_PTMF + 168);
    R(6) = gm_u32(YN_PTMF + 172);
    R(0) = gm_u32(YN_PTMF + 176);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x8076A200u, hle___ct__12dStateBase_cFPCc);
    R(3) = YN_SID_SELECTWAIT;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = YN_SID_DTOR;
    R(11) = gm_u32(sp + 148);
    R(5) = YN_SID_REC_SELECTWAIT;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(YN_SID_SELECTWAIT, R(30));
    gm_set_u32(YN_SID_SELECTWAIT + 12, R(27));
    gm_set_u32(YN_SID_SELECTWAIT + 16, R(12));
    gm_set_u32(YN_SID_SELECTWAIT + 20, R(11));
    gm_set_u32(YN_SID_SELECTWAIT + 24, R(10));
    gm_set_u32(YN_SID_SELECTWAIT + 28, R(9));
    gm_set_u32(YN_SID_SELECTWAIT + 32, R(8));
    gm_set_u32(YN_SID_SELECTWAIT + 36, R(7));
    gm_set_u32(YN_SID_SELECTWAIT + 40, R(6));
    gm_set_u32(YN_SID_SELECTWAIT + 44, R(0));
    BL(0x8076A25Cu, __register_global_object_80768650);
    R(3) = YN_PTMF + 180;
    R(6) = YN_PTMF + 192;
    R(5) = YN_PTMF + 204;
    NV_R(27, gm_u32(YN_PTMF + 180));
    R(12) = gm_u32(YN_PTMF + 184);
    R(4) = YN_STR_HITANIMEENDWAIT;
    R(11) = gm_u32(YN_PTMF + 188);
    R(3) = YN_SID_HITANIMEENDWAIT;
    R(10) = gm_u32(YN_PTMF + 192);
    R(9) = gm_u32(YN_PTMF + 196);
    R(8) = gm_u32(YN_PTMF + 200);
    R(7) = gm_u32(YN_PTMF + 204);
    R(6) = gm_u32(YN_PTMF + 208);
    R(0) = gm_u32(YN_PTMF + 212);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x8076A2BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = YN_SID_HITANIMEENDWAIT;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = YN_SID_DTOR;
    R(11) = gm_u32(sp + 112);
    R(5) = YN_SID_REC_HITANIMEENDWAIT;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(YN_SID_HITANIMEENDWAIT, R(30));
    gm_set_u32(YN_SID_HITANIMEENDWAIT + 12, R(27));
    gm_set_u32(YN_SID_HITANIMEENDWAIT + 16, R(12));
    gm_set_u32(YN_SID_HITANIMEENDWAIT + 20, R(11));
    gm_set_u32(YN_SID_HITANIMEENDWAIT + 24, R(10));
    gm_set_u32(YN_SID_HITANIMEENDWAIT + 28, R(9));
    gm_set_u32(YN_SID_HITANIMEENDWAIT + 32, R(8));
    gm_set_u32(YN_SID_HITANIMEENDWAIT + 36, R(7));
    gm_set_u32(YN_SID_HITANIMEENDWAIT + 40, R(6));
    gm_set_u32(YN_SID_HITANIMEENDWAIT + 44, R(0));
    BL(0x8076A318u, __register_global_object_80768650);
    R(3) = YN_PTMF + 216;
    R(6) = YN_PTMF + 228;
    R(5) = YN_PTMF + 240;
    NV_R(27, gm_u32(YN_PTMF + 216));
    R(12) = gm_u32(YN_PTMF + 220);
    R(4) = YN_STR_CLOUSEANIMEENDWAIT;
    R(11) = gm_u32(YN_PTMF + 224);
    R(3) = YN_SID_CLOUSEANIMEENDWAIT;
    R(10) = gm_u32(YN_PTMF + 228);
    R(9) = gm_u32(YN_PTMF + 232);
    R(8) = gm_u32(YN_PTMF + 236);
    R(7) = gm_u32(YN_PTMF + 240);
    R(6) = gm_u32(YN_PTMF + 244);
    R(0) = gm_u32(YN_PTMF + 248);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x8076A378u, hle___ct__12dStateBase_cFPCc);
    R(3) = YN_SID_CLOUSEANIMEENDWAIT;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = YN_SID_DTOR;
    R(11) = gm_u32(sp + 76);
    R(5) = YN_SID_REC_CLOUSEANIMEENDWAIT;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(YN_SID_CLOUSEANIMEENDWAIT, R(30));
    gm_set_u32(YN_SID_CLOUSEANIMEENDWAIT + 12, R(27));
    gm_set_u32(YN_SID_CLOUSEANIMEENDWAIT + 16, R(12));
    gm_set_u32(YN_SID_CLOUSEANIMEENDWAIT + 20, R(11));
    gm_set_u32(YN_SID_CLOUSEANIMEENDWAIT + 24, R(10));
    gm_set_u32(YN_SID_CLOUSEANIMEENDWAIT + 28, R(9));
    gm_set_u32(YN_SID_CLOUSEANIMEENDWAIT + 32, R(8));
    gm_set_u32(YN_SID_CLOUSEANIMEENDWAIT + 36, R(7));
    gm_set_u32(YN_SID_CLOUSEANIMEENDWAIT + 40, R(6));
    gm_set_u32(YN_SID_CLOUSEANIMEENDWAIT + 44, R(0));
    BL(0x8076A3D4u, __register_global_object_80768650);
    R(3) = YN_PTMF + 252;
    R(6) = YN_PTMF + 264;
    R(5) = YN_PTMF + 276;
    NV_R(27, gm_u32(YN_PTMF + 252));
    R(12) = gm_u32(YN_PTMF + 256);
    R(4) = YN_STR_HITANIMEAFTERWAIT;
    R(11) = gm_u32(YN_PTMF + 260);
    R(3) = YN_SID_HITANIMEAFTERWAIT;
    R(10) = gm_u32(YN_PTMF + 264);
    R(9) = gm_u32(YN_PTMF + 268);
    R(8) = gm_u32(YN_PTMF + 272);
    R(7) = gm_u32(YN_PTMF + 276);
    R(6) = gm_u32(YN_PTMF + 280);
    R(0) = gm_u32(YN_PTMF + 284);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x8076A434u, hle___ct__12dStateBase_cFPCc);
    R(3) = YN_SID_HITANIMEAFTERWAIT;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = YN_SID_DTOR;
    R(10) = gm_u32(sp + 20);
    R(5) = YN_SID_REC_HITANIMEAFTERWAIT;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(YN_SID_HITANIMEAFTERWAIT, R(30));
    gm_set_u32(YN_SID_HITANIMEAFTERWAIT + 12, R(29));
    gm_set_u32(YN_SID_HITANIMEAFTERWAIT + 16, R(12));
    gm_set_u32(YN_SID_HITANIMEAFTERWAIT + 20, R(11));
    gm_set_u32(YN_SID_HITANIMEAFTERWAIT + 24, R(10));
    gm_set_u32(YN_SID_HITANIMEAFTERWAIT + 28, R(9));
    gm_set_u32(YN_SID_HITANIMEAFTERWAIT + 32, R(8));
    gm_set_u32(YN_SID_HITANIMEAFTERWAIT + 36, R(7));
    gm_set_u32(YN_SID_HITANIMEAFTERWAIT + 40, R(6));
    gm_set_u32(YN_SID_HITANIMEAFTERWAIT + 44, R(0));
    BL(0x8076A490u, __register_global_object_80768650);
    R(11) = sp + 320;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void pf_selftest(GM_CTX);   /* (below: RT_GM_SELFTEST=profile, at boot) */
GM_HLE_VOID(fn_1_F0, FPROF_DATA_P, 4) { pr_initProfile(GM_PASS); }
GM_HLE_VOID(fn_1_110, FPROF_DATA_P, 4) { pf_selftest(GM_PASS); pr_finalizeProlog(GM_PASS); }
GM_HLE_VOID(fn_1_120, FPROF_DATA_P, 4) { pr_finalizeEpilog(GM_PASS); }
GM_HLE_INT (fn_1_130, A(0), 4) { ci_build(GM_PASS); }
GM_HLE_INT (fn_1_160, A(0), CI_SIZE) { ci_ctor(GM_PASS); }
GM_HLE_INT (fn_1_1B0, A(0), CI_SIZE) { ci_dtor(GM_PASS); }
GM_HLE_INT (fn_1_220, A(0), CI_SIZE) { ci_create(GM_PASS); }
GM_HLE_INT (fn_1_2C0, A(0), CI_SIZE) { ci_createLayout(GM_PASS); }
GM_HLE_INT (fn_1_380, A(0), CI_SIZE) { ci_execute(GM_PASS); }
GM_HLE_INT (fn_1_490, A(0), CI_SIZE) { ci_draw(GM_PASS); }
GM_HLE_INT (fn_1_4D0, A(0), CI_SIZE) { ci_doDelete(GM_PASS); }
GM_HLE_INT (fn_1_4E0, A(0), 4) { yn_build(GM_PASS); }
GM_HLE_INT (fn_1_510, A(0), YN_SIZE) { yn_ctor(GM_PASS); }
GM_HLE_INT (fn_1_5C0, A(0), YN_SIZE) { yn_dtor_sStateMgrIf(GM_PASS); }
GM_HLE_INT (fn_1_600, A(0), YN_SIZE) { yn_dtor_sStateIDChkIf(GM_PASS); }
GM_HLE_INT (fn_1_640, A(0), YN_SIZE) { yn_dtor_sStateIDChk(GM_PASS); }
GM_HLE_INT (fn_1_680, A(0), YN_SIZE) { yn_dtor_sStateFctIf(GM_PASS); }
GM_HLE_INT (fn_1_6C0, A(0), YN_SIZE) { yn_dtor_sStateIf(GM_PASS); }
GM_HLE_INT (fn_1_700, A(0), YN_SIZE) { yn_dtor_sFState(GM_PASS); }
GM_HLE_INT (fn_1_740, A(0), YN_SIZE) { yn_dtor_sFStateFct(GM_PASS); }
GM_HLE_INT (fn_1_780, A(0), YN_SIZE) { yn_dtor_sStateMgr(GM_PASS); }
GM_HLE_INT (fn_1_7E0, A(0), YN_SIZE) { yn_dtor_sFStateMgr(GM_PASS); }
GM_HLE_INT (fn_1_850, A(0), YN_SIZE) { yn_dtor(GM_PASS); }
GM_HLE_INT (fn_1_8E0, A(0), YN_SIZE) { yn_create(GM_PASS); }
GM_HLE_INT (fn_1_A70, A(0), YN_SIZE) { yn_execute(GM_PASS); }
GM_HLE_VOID(fn_1_B10, A(0), YN_SIZE) { yn_sStateMgr_executeState(GM_PASS); }
GM_HLE_INT (fn_1_B20, A(0), YN_SIZE) { yn_draw(GM_PASS); }
GM_HLE_INT (fn_1_B80, A(0), YN_SIZE) { yn_doDelete(GM_PASS); }
GM_HLE_VOID(fn_1_B90, A(0), YN_SIZE) { yn_populateLayout(GM_PASS); }
GM_HLE_VOID(fn_1_F00, A(0), YN_SIZE) { yn_initializeState_InitWait(GM_PASS); }
GM_HLE_VOID(fn_1_F20, A(0), YN_SIZE) { yn_executeState_InitWait(GM_PASS); }
GM_HLE_VOID(fn_1_F50, A(0), YN_SIZE) { yn_sStateMgr_changeState(GM_PASS); }
GM_HLE_VOID(fn_1_F60, A(0), YN_SIZE) { yn_finalizeState_InitWait(GM_PASS); }
GM_HLE_VOID(fn_1_F70, A(0), YN_SIZE) { yn_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_1080, A(0), YN_SIZE) { yn_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_10E0, A(0), YN_SIZE) { yn_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_10F0, A(0), YN_SIZE) { yn_initializeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_1150, A(0), YN_SIZE) { yn_executeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_11B0, A(0), YN_SIZE) { yn_finalizeState_ButtonOnStageAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_11D0, A(0), YN_SIZE) { yn_initializeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_1240, A(0), YN_SIZE) { yn_executeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_12A0, A(0), YN_SIZE) { yn_finalizeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_12B0, A(0), YN_SIZE) { yn_initializeState_SelectWait(GM_PASS); }
GM_HLE_VOID(fn_1_1320, A(0), YN_SIZE) { yn_executeState_SelectWait(GM_PASS); }
GM_HLE_VOID(fn_1_1440, A(0), YN_SIZE) { yn_finalizeState_SelectWait(GM_PASS); }
GM_HLE_VOID(fn_1_1450, A(0), YN_SIZE) { yn_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_14E0, A(0), YN_SIZE) { yn_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_1570, A(0), YN_SIZE) { yn_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_1580, A(0), YN_SIZE) { yn_initializeState_ClouseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_1620, A(0), YN_SIZE) { yn_executeState_ClouseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_1680, A(0), YN_SIZE) { yn_finalizeState_ClouseAnimeEndWait(GM_PASS); }
GM_HLE_VOID(fn_1_1690, A(0), YN_SIZE) { yn_initializeState_HitAnimeAfterWait(GM_PASS); }
GM_HLE_VOID(fn_1_16A0, A(0), YN_SIZE) { yn_executeState_HitAnimeAfterWait(GM_PASS); }
GM_HLE_VOID(fn_1_16B0, A(0), YN_SIZE) { yn_finalizeState_HitAnimeAfterWait(GM_PASS); }
GM_HLE_INT (fn_1_16C0, A(0), YN_SIZE) { yn_sStateIDChk_isNormalID(GM_PASS); }
GM_HLE_INT (fn_1_16D0, A(0), YN_SIZE) { yn_sFStateFct_build(GM_PASS); }
GM_HLE_VOID(fn_1_1730, A(1), 4) { yn_sFStateFct_dispose(GM_PASS); }
GM_HLE_VOID(fn_1_1740, A(0), YN_SIZE) { yn_sFState_initialize(GM_PASS); }
GM_HLE_VOID(fn_1_1760, A(0), YN_SIZE) { yn_sFState_execute(GM_PASS); }
GM_HLE_VOID(fn_1_1780, A(0), YN_SIZE) { yn_sFState_finalize(GM_PASS); }
GM_HLE_VOID(fn_1_17A0, A(0), YN_SIZE) { yn_sStateMgr_initializeState(GM_PASS); }
GM_HLE_VOID(fn_1_17B0, A(0), YN_SIZE) { yn_sStateMgr_finalizeState(GM_PASS); }
GM_HLE_VOID(fn_1_17C0, A(0), YN_SIZE) { yn_sStateMgr_refreshState(GM_PASS); }
GM_HLE_INT (fn_1_17D0, A(0), YN_SIZE) { yn_sStateMgr_getState(GM_PASS); }
GM_HLE_INT (fn_1_17E0, A(0), YN_SIZE) { yn_sStateMgr_getNewStateID(GM_PASS); }
GM_HLE_INT (fn_1_17F0, A(0), YN_SIZE) { yn_sStateMgr_getStateID(GM_PASS); }
GM_HLE_INT (fn_1_1800, A(0), YN_SIZE) { yn_sStateMgr_getOldStateID(GM_PASS); }
GM_HLE_VOID(fn_1_18A0, YN_SID_BASE, YN_SID_LEN) { yn_staticInit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=profile)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the states' small initializes / finalizes,
   the empty ones, isNormalID, the factory's dispose) over a scratch object whose words are small
   numbers or pointers into the scratch (the low 128 KB, where a small number used as a pointer
   lands, compared and put back too); run once at boot, from the module's prolog hook
   (pr_finalizeProlog). */
#define PF_SCRATCH          0x80380000u
#define PF_SCRATCH_LEN      0x2000
#define PF_S_PTR            (PF_SCRATCH + 0x1000)
#define PF_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define PF_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define PF_LOWMEM_LEN       0x20000
#define PF_ROUNDS           300
static const gm_test_t pf_tests[] = {
    GM_TEST(fn_1_F00, 0, ""), GM_TEST(fn_1_F60, 0, ""), GM_TEST(fn_1_10E0, 0, ""), GM_TEST(fn_1_11B0, 0, ""),
    GM_TEST(fn_1_12A0, 0, ""), GM_TEST(fn_1_1570, 0, ""), GM_TEST(fn_1_1680, 0, ""), GM_TEST(fn_1_1690, 0, ""),
    GM_TEST(fn_1_16A0, 0, ""), GM_TEST(fn_1_16B0, 0, ""), GM_TEST(fn_1_16C0, 0, ""), GM_TEST(fn_1_1730, 0, "P"),
};
static void pf_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < PF_SCRATCH_LEN; a += 4)
        gm_set_u32(PF_SCRATCH + a, gm_rand() % 2 ? PF_SCRATCH + (gm_rand() % PF_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t pf_arg(char k) {
    if (k == 'P') return PF_S_PTR;
    return 0xDEADBEEFu;
}
static void pf_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("profile")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { PF_SCRATCH, PF_SCRATCH_LEN, PF_LOWMEM, PF_LOWMEM_LEN };
    const gm_selftest_t t = { "profile", pf_tests, (int)(sizeof pf_tests / sizeof *pf_tests), PF_ROUNDS, r, 2, pf_randomize, pf_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
