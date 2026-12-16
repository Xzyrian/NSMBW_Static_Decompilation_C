/* gm_d_course_flow.c - the course flow: the game's own code in the DOL (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6; HANDOFF_dol-course-flow.md). 312 functions, 302 of them
 * recompiled only before, 10 from gm_pf_family.c.
 *
 *   0x800B2C30-0x800B58C0  dGameCom: random numbers, the display's and the messages' requests to
 *                          the stage's children, the soft lights, the number boxes, the language
 *   0x800BAAC0-0x800BBD10  the chain chomps' chain link (its model, the fall), dInfo_c's static init
 *   0x800CFBF0-0x800D0610  dNext_c (the rest), a list of positions whose states outlive an area
 *   0x800DD770-0x800DE940  dReplayPlay_c (the title's demos and the hint movies)
 *   0x800E19B0-0x800E45F0  dScoreMng_c, the B-spline and the outline path, the scenes' modules,
 *                          dStageTimer_c (the course timer), dFlagMgr_c (the events)
 *   0x8010AF40-0x8010C020  dGoalManager_c (GOAL_MANAGER)
 *   0x8015A340-0x8015B930  Pausewindow_c (PAUSEWINDOW)
 *
 * Names: the symbol map's (config/symbols.txt), NSMBW-Decomp's where its headers and sources have
 * them (the state IDs and their functions are the game's own strings and tables); "(by use)" is an
 * inference from what the code does. The port's hooks in the range stay where they are
 * (dGameCom::GetAspectRatio and the two ratio helpers in rt_aspect.c, startGame / DoSceneChange).
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)          ctx->f[n].d
#define FU(n)         ctx->f[n].u
#define LFS(n, a)     (F(n) = ctx->ps1[n] = ldfs(base, (a)))          /* lfs: both halves */
#define LFD(n, a)     (FU(n) = ld64(base, (a)))                       /* lfd: ps0 only */
#define STFS(a, n)    stfs(base, (a), F(n))
#define STFD(a, n)    st64(base, (a), FU(n))
#define PSQ_L(n, a, w)  psq_l(ctx, base, (n), (a), (w), 0)            /* a paired single (w: one float) */
#define PSQ_ST(a, n, w) psq_st(ctx, base, (n), (a), (w), 0)
#define FS(n, v)      (F(n) = ctx->ps1[n] = frsp(v))                  /* single-precision arithmetic: both halves */
#define FMR(d, s)     (FU(d) = FU(s))                                 /* fmr / fneg / fabs / frsp / fctiwz: ps0 only */
#define FNEG(d, s)    (FU(d) = FU(s) ^ 0x8000000000000000ull)
#define FABS(d, s)    (FU(d) = FU(s) & ~0x8000000000000000ull)
#define FRSP(d, s)    (F(d) = frsp(F(s)))
#define FCTIWZ(d, s)  (FU(d) = fctiw_bits(F(s), 1))
/* fcmpo into CR0 (GE / LE: the compiler's cror of "greater or equal" / "less or equal" - with a NaN all are 0) */
#define F_LT(a, b)    (cr_fcmp(ctx, 0, (a), (b)), CR_BIT(ctx, 0))
#define F_GT(a, b)    (cr_fcmp(ctx, 0, (a), (b)), CR_BIT(ctx, 1))
#define F_EQ(a, b)    (cr_fcmp(ctx, 0, (a), (b)), CR_BIT(ctx, 2))
#define F_GE(a, b)    (cr_fcmp(ctx, 0, (a), (b)), CR_SETBIT(ctx, 2, CR_BIT(ctx, 1) | CR_BIT(ctx, 2)), CR_BIT(ctx, 2))
#define F_LE(a, b)    (cr_fcmp(ctx, 0, (a), (b)), CR_SETBIT(ctx, 2, CR_BIT(ctx, 0) | CR_BIT(ctx, 2)), CR_BIT(ctx, 2))
/* integer instructions that also set XER[CA] */
#define ADDIC(d, a, n)      (R(d) = R(a) + (uint32_t)(n), ctx->xer_ca = R(d) < (uint32_t)(n))
#define SUBFIC(d, a, n)     (ctx->xer_ca = (uint32_t)(n) >= R(a), R(d) = (uint32_t)(n) - R(a))
static inline uint32_t i2_srawi(ppc_context *ctx, uint32_t v, int n) {
    ctx->xer_ca = (int32_t)v < 0 && (v & ((1u << n) - 1)) != 0; return (uint32_t)((int32_t)v >> n);
}
#define SRAWI(d, s, n)      (R(d) = i2_srawi(ctx, R(s), (n)))
static inline uint32_t i2_adde(ppc_context *ctx, uint32_t a, uint32_t b, uint32_t c) {
    const uint64_t t = (uint64_t)a + b + c; ctx->xer_ca = (uint32_t)(t >> 32); return (uint32_t)t;
}
#define ADD_CA(d, a, b, c)  (R(d) = i2_adde(ctx, (a), (b), (c)))      /* subfc / subfe / adde: a + b + carry */
#define SLW(d, s, n)        (R(d) = (R(n) & 63) > 31 ? 0 : R(s) << (R(n) & 63))
#define SRW(d, s, n)        (R(d) = (R(n) & 63) > 31 ? 0 : R(s) >> (R(n) & 63))
#define RLWIMI(a, s, n, m)  ((i2_rotl((s), (n)) & (m)) | ((a) & ~(m)))
/* loads / stores that update their base register */
#define LWZU(d, a, ea)      do { const gptr ea_ = (ea); R(d) = gm_u32(ea_); R(a) = ea_; } while (0)
#define STWU(s, a, ea)      do { const gptr ea_ = (ea); gm_set_u32(ea_, R(s)); R(a) = ea_; } while (0)
#define LFSU(d, a, ea)      do { const gptr ea_ = (ea); LFS(d, ea_); R(a) = ea_; } while (0)
#define STFSU(s, a, ea)     do { const gptr ea_ = (ea); STFS(ea_, s); R(a) = ea_; } while (0)
/* a call through CTR; through a vtable: the function's address is in register r */
#define BCTRL(ra)           (ctx->lr = (ra), ppc_call_indirect(ctx, base, ctx->ctr))
#define VCALL(r, ra)        (ctx->ctr = R(r), BCTRL(ra))
#define CRCLR_6()           CR_SETBIT(ctx, 6, 0)                       /* a call with variable arguments: no floats */
#define GM_HA(a)            (((a) + 0x8000u) & 0xFFFF0000u)           /* lis: an address's high half */
#define A(i)                GM_ARG(i)
/* a function that saves its registers with _savegpr: r11 = sp + k for it, and again at the end for _restgpr */
typedef struct { ppc_context *c; uint32_t v; } i2_r11_t;
static inline void i2_r11_end(i2_r11_t *e) { e->c->r[11] = e->v; }
#define R11_AT(k)           i2_r11_t i2_r11_ __attribute__((cleanup(i2_r11_end))) = { ctx, R(11) = gm_frame_sp + (k) }

/* what RT_GM_VERIFY compares of an object, and of a function that stores nothing itself */
#define PW_SIZE              664     /* sizeof(Pausewindow_c) */
#define GM_SIZE              184     /* sizeof(dGoalManager_c) */
#define TM_SIZE              16      /* sizeof(dStageTimer_c) */
#define NX_SIZE              36      /* sizeof(dNext_c) */
#define RP_SIZE              240     /* (by use) sizeof(dReplayPlay_c): the last field its constructor sets */
#define NOTHING              0x80000000u, 4

/* ---- vt:SM */
#define VT_SM_EXECUTE_STATE         16      /* sStateMgrIf_c::executeState() */
#define VT_SM_CHANGE_STATE          24      /* sStateMgrIf_c::changeState() */
#define VT_SM_GET_STATE_ID          40      /* sStateMgrIf_c::getStateID() */

/* ---- Pausewindow_c's fields (NSMBW-Decomp's d_pausewindow.hpp) */
#define PW_VTABLE                   96      /* vtable vtable */
#define PW_LAYOUT                   112     /* LytBase_c mLayout (first: vtable) */
#define PW_LAYOUT_NEXT_OBJECT       120     /* void * mLayout.nextObject */
#define PW_LAYOUT_DRAW_ORDER        124     /* u8 mLayout.mDrawOrder */
#define PW_STATE_MGR                520     /* sFStateMgr_c<Pausewindow_c, sStateMethodUsr_FI_c> mStateMgr (first: vtable) */
#define PW_STATE_MGR_CHECK          524     /* sStateIDChk_c mStateMgr.mCheck (first: vtable) */
#define PW_STATE_MGR_FACTORY        528     /* sFStateFct_c<Pausewindow_c> mStateMgr.mFactory (first: vtable) */
#define PW_STATE_MGR_FACTORY_STATE  532     /* sFState_c<Pausewindow_c> mStateMgr.mFactory.mState (first: vtable) */
#define PW_STATE_MGR_FACTORY_STATE_OWNER 536     /* Pausewindow_c & mStateMgr.mFactory.mState.mpOwner */
#define PW_STATE_MGR_FACTORY_STATE_ID 540     /* const sFStateID_c<Pausewindow_c> * mStateMgr.mFactory.mState.mpID */
#define PW_STATE_MGR_METHOD         544     /* sStateMethodUsr_FI_c mStateMgr.mMethod (first: vtable) */
#define PW_PICTURE_PANES            580     /* nw4r::lyt::Picture *[4] mpPicturePanes */
#define PW_WINDOW_PANES             596     /* nw4r::lyt::Window *[1] mpWindowPanes */
#define PW_TEXT_BOXES               600     /* LytTextBox_c *[8] mpTextBoxes */
#define PW_NULL_PANES               632     /* nw4r::lyt::Pane *[3] mpNullPanes */
#define PW_NEXT_BUTTON              644     /* int mNextButton */
#define PW_ACTIVE_BUTTON            648     /* int mActiveButton */
#define PW_COLOR                    652     /* int mColor */
#define PW_HAS_LOADED_LAYOUT        656     /* bool mHasLoadedLayout */
#define PW_IS_ACTIVE                657     /* bool mIsActive */
#define PW_CLOSE                    658     /* bool mClose */
#define PW_BUTTON_HIT               659     /* bool mButtonHit */
#define PW_IS_ANIMATING             660     /* bool mIsAnimating */
#define PW_TO_TITLE                 661     /* bool mToTitle */

/* ---- dNext_c's fields (d_next.hpp) */
#define NX_NEXT_GOTO_DATA_DEST_FILE 9       /* u8 mNextGotoData.mDestFile */
#define NX_NEXT_GOTO_DATA_DEST_ID   10      /* u8 mNextGotoData.mDestID */
#define NX_NEXT_GOTO_DATA_IS_LEVEL_EXIT 18      /* bool mNextGotoData.mIsLevelExit */
#define NX_SCENE_CHANGE_TYPE        20      /* SceneChangeType_e mSceneChangeType */
#define NX_NEXT_DATA_SET            24      /* bool mNextDataSet */
#define NX_START_SCENE_CHANGE       25      /* bool mStartSceneChange */
#define NX_SCENE_CHANGE_DONE        26      /* bool mSceneChangeDone */
#define NX_MULTIPLAYER_DELAY        28      /* u16 mMultiplayerDelay */
#define NX_FADER_TYPE               32      /* dFader_c::fader_type_e mFaderType */

/* ---- dStageTimer_c's fields (d_stage_timer.hpp): the time is in 1/4096ths of a course second */
#define TM_VTABLE                   0       /* vtable vtable */
#define TM_TIME_VALUE               4       /* int mTimeValue */
#define TM_START_TIME               8       /* u16 mStartTime */
#define TM_IS_AMBUSH                10      /* bool mIsAmbush */
#define TM_IS_TIMER_LOW             11      /* bool mIsTimerLow */
#define TM_IS_PAUSED                12      /* bool mIsPaused */

/* ---- dInfo_c's fields (d_info.hpp) */
#define INFO_DISPLAY_COURSE_WORLD   948     /* int mDisplayCourseWorld */
#define INFO_DISPLAY_COURSE_NUM     952     /* int mDisplayCourseNum */
#define INFO_COURSE_SELECT_PAGE_NUM 996     /* int mCourseSelectPageNum */
#define INFO_COURSE_SELECT_INDEX_IN_PAGE 1000    /* int mCourseSelectIndexInPage */

/* ---- dActor_c's fields (d_actor.hpp) */
#define AC_POS                      172     /* mVec3_c mPos (first: x) */
#define AC_POS_Y                    176     /* f32 mPos.y */
#define AC_KIND                     908     /* u8 mKind */

/* ---- .sbss */
#define DAPYDEMOMNG_C_MSPINSTANCE   0x80429C94u /* mspInstance__13daPyDemoMng_c */
#define DAPYMNG_C_MNUM              0x80429CA0u /* mNum__9daPyMng_c */
#define D_80429CF8                  0x80429CF8u /* (sbss, by use) */
#define DSTAGEACTORMGR_C_INSTANCE   0x80429D48u /* instance__16dStageActorMgr_c */
#define DAUDIO_G_PSNDOBJMAP         0x80429D60u /* g_pSndObjMap__6dAudio */
#define DBG_C_M_BG_P                0x80429DD0u /* m_bg_p__5dBg_c */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* ms_Instance_p__14dBgParameter_c */
#define DCD_C_M_INSTANCE            0x80429E98u /* m_instance__5dCd_c */
#define D_80429F40                  0x80429F40u /* (sbss, by use) */
#define RANDOMSEED                  0x80429F44u /* RandomSeed */
#define GLOBAL5758                  0x80429F48u /* Global5758 */
#define D_80429F4C                  0x80429F4Cu /* (sbss, by use) */
#define D_80429F4D                  0x80429F4Du /* (sbss, by use) */
#define D_80429F4E                  0x80429F4Eu /* (sbss, by use) */
#define D_80429F4F                  0x80429F4Fu /* (sbss, by use) */
#define DGAMEKEY_C_M_INSTANCE       0x80429F50u /* m_instance__10dGameKey_c */
#define D_80429F78                  0x80429F78u /* (sbss, by use) */
#define DINFO_C_M_INSTANCE          0x80429F7Cu /* m_instance__7dInfo_c */
#define DINFO_C_MGAMEFLAG           0x80429F80u /* mGameFlag__7dInfo_c */
#define D_80429FB0                  0x80429FB0u /* (sbss, by use) */
#define D_80429FC0                  0x80429FC0u /* (sbss, by use) */
#define D_80429FC8                  0x80429FC8u /* (sbss, by use) */
#define D_80429FD0                  0x80429FD0u /* (sbss, by use) */
#define STAGEC4_INSTANCE            0x80429FD8u /* instance__7StageC4 */
#define D_80429FE0                  0x80429FE0u /* (sbss, by use) */
#define D_80429FE1                  0x80429FE1u /* (sbss, by use) */
#define DREMOCONMNG_C_M_INSTANCE    0x8042A028u /* m_instance__13dRemoconMng_c */
#define DVDCLASS                    0x8042A038u /* DVDClass */
#define DSAVEMNG_C_M_INSTANCE       0x8042A040u /* m_instance__10dSaveMng_c */
#define D_8042A058                  0x8042A058u /* (sbss, by use) */
#define D_8042A060                  0x8042A060u /* (sbss, by use) */
#define D_8042A068                  0x8042A068u /* (sbss, by use) */
#define D_8042A069                  0x8042A069u /* (sbss, by use) */
#define DSTAGETIMER_C_M_INSTANCE    0x8042A070u /* m_instance__13dStageTimer_c */
#define GLOBALSCREENWIDTH           0x8042A0ECu /* GlobalScreenWidth */
#define GLOBALSCREENHEIGHT          0x8042A0F0u /* GlobalScreenHeight */
#define D_8042A178                  0x8042A178u /* (sbss, by use) */
#define D_8042A180                  0x8042A180u /* (sbss, by use) */
#define DSCMOVIE_C_M_INSTANCE       0x8042A1B8u /* m_instance__10dScMovie_c */
#define DSCSTAGE_C_M_INSTANCE       0x8042A1C8u /* m_instance__10dScStage_c */
#define DSCSTAGE_C_M_OTEHONCLEAR_P  0x8042A1F0u /* m_OtehonClear_p__10dScStage_c */
#define DSCSTAGE_C_M_GAMEMODE       0x8042A204u /* m_gameMode__10dScStage_c */
#define DSCSTAGE_C_M_ISCOURSEOUT    0x8042A21Du /* m_isCourseOut__10dScStage_c */
#define DSCSTAGE_C_M_ISSTAFFCREDIT  0x8042A21Fu /* m_isStaffCredit__10dScStage_c */
#define DSCSTAGE_C_M_MINIGAME       0x8042A220u /* m_miniGame__10dScStage_c */
#define DSCWMAP_C_M_SCENENO         0x8042A24Eu /* m_SceneNo__9dScWMap_c */
#define DDVDERR_C_M_PINSTANCE       0x8042A298u /* m_pInstance__9dDvdErr_c */
#define D_8042A2C0                  0x8042A2C0u /* (sbss, by use) */
#define D_8042A2C4                  0x8042A2C4u /* (sbss, by use) */
#define SELECTCURSORPOINTER         0x8042A2C8u /* SelectCursorPointer */
#define D_8042A2D0                  0x8042A2D0u /* (sbss, by use) */
#define DWARNINGMANAGER_C_M_WARNINGCHECK 0x8042A2DCu /* m_WarningCheck__17dWarningManager_c */
#define DWARNINGMANAGER_C_M_CREATED 0x8042A2DDu /* m_Created__17dWarningManager_c */
#define DFUKIDASHIMANAGER_C_M_INSTANCE 0x8042A320u /* m_instance__19dfukidashiManager_c */
#define D_8042A328                  0x8042A328u /* (sbss, by use) */
#define D_8042A338                  0x8042A338u /* (sbss, by use) */
#define D_8042A33C                  0x8042A33Cu /* (sbss, by use) */
#define SOMEWIPECLASS               0x8042A440u /* SomeWipeClass */
#define MVIDEO_M_VIDEO              0x8042A480u /* m_video__6mVideo */
#define SNDAUDIOMGR_SINSTANCE       0x8042A488u /* sInstance__11SndAudioMgr */
#define SNDSCENEMGR_SINSTANCE       0x8042A4A8u /* sInstance__11SndSceneMgr */

/* ---- .bss */
#define DAPYMNG_C_MPLAYERTYPE       0x80354E60u /* mPlayerType__9daPyMng_c */
#define DAPYMNG_C_MREST             0x80354E90u /* mRest__9daPyMng_c */
#define D_80358A48                  0x80358A48u /* (bss, by use) */
#define D_80358A58                  0x80358A58u /* (bss, by use) */
#define D_80358A68                  0x80358A68u /* (bss, by use) */
#define D_80358A78                  0x80358A78u /* (bss, by use) */
#define D_80358A8C                  0x80358A8Cu /* (bss, by use) */
#define D_80358D48                  0x80358D48u /* (bss, by use) */
#define D_80358D54                  0x80358D54u /* (bss, by use) */
#define D_803719A0                  0x803719A0u /* (bss, by use) */
#define SID_RP_START_WAIT           0x803719B0u /* dReplayPlay_c::StateID_StartWait */
#define SID_RP_WAIT                 0x803719F0u /* dReplayPlay_c::StateID_Wait */
#define SID_RP_PLAY                 0x80371A30u /* dReplayPlay_c::StateID_Play */
#define SID_RP_PLAY_END             0x80371A70u /* dReplayPlay_c::StateID_PlayEnd */
#define D_80374C78                  0x80374C78u /* (bss, by use) */
#define SID_GM_START_WAIT           0x80374C90u /* dGoalManager_c::StateID_StartWait */
#define SID_GM_KI_ME_POSE           0x80374CD0u /* dGoalManager_c::StateID_KiMePose */
#define SID_GM_KI_ME_POSE_START_WAIT 0x80374D10u /* dGoalManager_c::StateID_KiMePoseStartWait */
#define SID_GM_MESSAGE_ON_STAGE     0x80374D50u /* dGoalManager_c::StateID_MessageOnStage */
#define SID_GM_SCORE_CALC           0x80374D90u /* dGoalManager_c::StateID_ScoreCalc */
#define SID_GM_MESSAGE_DISP         0x80374DD0u /* dGoalManager_c::StateID_MessageDisp */
#define SID_GM_MESSAGE_EXIT         0x80374E10u /* dGoalManager_c::StateID_MessageExit */
#define SID_GM_CLEAR_WAIT           0x80374E50u /* dGoalManager_c::StateID_ClearWait */
#define D_80377168                  0x80377168u /* (bss, by use) */
#define SID_PW_INIT_WAIT            0x80377180u /* Pausewindow_c::StateID_InitWait */
#define SID_PW_OPEN_ANIME_END_WAIT  0x803771C0u /* Pausewindow_c::StateID_OpenAnimeEndWait */
#define SID_PW_BUTTON_CHANGE_ANIME_END_WAIT 0x80377200u /* Pausewindow_c::StateID_ButtonChangeAnimeEndWait */
#define SID_PW_PAUSE_DISP           0x80377240u /* Pausewindow_c::StateID_PauseDisp */
#define SID_PW_HIT_ANIME_END_WAIT   0x80377280u /* Pausewindow_c::StateID_HitAnimeEndWait */
#define SID_PW_CLOUSE_ANIME_END_WAIT 0x803772C0u /* Pausewindow_c::StateID_ClouseAnimeEndWait */
#define MPAD_G_CORE                 0x80377C88u /* g_core__4mPad */
#define D_80377DC8                  0x80377DC8u /* (bss, by use) */
#define D_80427AB8                  0x80427AB8u /* (bss, by use) */
#define D_80427AC0                  0x80427AC0u /* (bss, by use) */
#define D_80427AC8                  0x80427AC8u /* (bss, by use) */
#define D_80427AD0                  0x80427AD0u /* (bss, by use) */
#define D_80427AD8                  0x80427AD8u /* (bss, by use) */
#define D_80427AE0                  0x80427AE0u /* (bss, by use) */
#define D_80427AE8                  0x80427AE8u /* (bss, by use) */
#define D_80427AF0                  0x80427AF0u /* (bss, by use) */
#define D_80427AF8                  0x80427AF8u /* (bss, by use) */
#define D_80427B00                  0x80427B00u /* (bss, by use) */
#define D_80427B08                  0x80427B08u /* (bss, by use) */
#define D_80427B10                  0x80427B10u /* (bss, by use) */
#define D_80427B18                  0x80427B18u /* (bss, by use) */
#define D_80427B20                  0x80427B20u /* (bss, by use) */
#define D_80427B28                  0x80427B28u /* (bss, by use) */
#define D_80427B30                  0x80427B30u /* (bss, by use) */
#define D_80427B38                  0x80427B38u /* (bss, by use) */
#define D_80427B40                  0x80427B40u /* (bss, by use) */
#define D_80427B48                  0x80427B48u /* (bss, by use) */
#define D_80427B50                  0x80427B50u /* (bss, by use) */
#define D_80427B58                  0x80427B58u /* (bss, by use) */
#define D_80427B60                  0x80427B60u /* (bss, by use) */
#define D_80427B68                  0x80427B68u /* (bss, by use) */
#define D_80427B70                  0x80427B70u /* (bss, by use) */
#define D_80427BA8                  0x80427BA8u /* (bss, by use) */
#define D_80428732                  0x80428732u /* (bss, by use) */
#define D_80428738                  0x80428738u /* (bss, by use) */
#define D_80428748                  0x80428748u /* (bss, by use) */
#define D_8042874C                  0x8042874Cu /* (bss, by use) */
#define D_80428750                  0x80428750u /* (bss, by use) */
#define D_80428C08                  0x80428C08u /* (bss, by use) */
#define DSCSTAGE_C_M_EXITMODE       0x8042900Cu /* m_exitMode__10dScStage_c */
#define D_804293E8                  0x804293E8u /* (bss, by use) */

/* ---- .data */
#define D_802FEAF8                  0x802FEAF8u /* (data, by use) */
#define D_803155D8                  0x803155D8u /* (data, by use) */
#define D_803155E4                  0x803155E4u /* (data, by use) */
#define D_80315B68                  0x80315B68u /* (data, by use) */
#define D_80315B74                  0x80315B74u /* (data, by use) */
#define DINFO_C_M_STARTGAMEINFO     0x80315B90u /* m_startGameInfo__7dInfo_c */
#define D_803192C8                  0x803192C8u /* (data, by use) */
#define VTBL_SF_STATE_MGR_D_REPLAY_PLAY 0x803192D8u /* sFStateMgr_c<dReplayPlay_c>'s vtable */
#define VTBL_S_STATE_MGR_D_REPLAY_PLAY 0x80319308u /* sStateMgr_c<dReplayPlay_c>'s vtable */
#define VTBL_SF_STATE_FCT_D_REPLAY_PLAY 0x80319338u /* sFStateFct_c<dReplayPlay_c>'s vtable */
#define VTBL_SF_STATE_D_REPLAY_PLAY 0x80319350u /* sFState_c<dReplayPlay_c>'s vtable */
#define PMF_RP_START_WAIT           0x803193E8u /* dReplayPlay_c::StateID_StartWait's finalize / execute / initialize (member function pointers) */
#define PMF_RP_WAIT                 0x8031940Cu /* dReplayPlay_c::StateID_Wait's finalize / execute / initialize (member function pointers) */
#define PMF_RP_PLAY                 0x80319430u /* dReplayPlay_c::StateID_Play's finalize / execute / initialize (member function pointers) */
#define PMF_RP_PLAY_END             0x80319454u /* dReplayPlay_c::StateID_PlayEnd's finalize / execute / initialize (member function pointers) */
#define VTBL_SF_STATE_ID_D_REPLAY_PLAY 0x803194F4u /* sFStateID_c<dReplayPlay_c>'s vtable */
#define D_8031B010                  0x8031B010u /* (data, by use) */
#define D_8031B020                  0x8031B020u /* (data, by use) */
#define D_8031B040                  0x8031B040u /* (data, by use) */
#define D_803222C0                  0x803222C0u /* (data, by use) */
#define D_803222CC                  0x803222CCu /* (data, by use) */
#define VTBL_dGoalManager_c         0x803222F0u /* dGoalManager_c's vtable */
#define VTBL_SF_STATE_MGR_D_GOAL_MANAGER 0x80322340u /* sFStateMgr_c<dGoalManager_c>'s vtable */
#define VTBL_S_STATE_MGR_D_GOAL_MANAGER 0x80322370u /* sStateMgr_c<dGoalManager_c>'s vtable */
#define VTBL_SF_STATE_FCT_D_GOAL_MANAGER 0x803223A0u /* sFStateFct_c<dGoalManager_c>'s vtable */
#define VTBL_SF_STATE_D_GOAL_MANAGER 0x803223B8u /* sFState_c<dGoalManager_c>'s vtable */
#define PMF_GM_START_WAIT           0x80322450u /* dGoalManager_c::StateID_StartWait's finalize / execute / initialize (member function pointers) */
#define PMF_GM_KI_ME_POSE           0x80322474u /* dGoalManager_c::StateID_KiMePose's finalize / execute / initialize (member function pointers) */
#define PMF_GM_KI_ME_POSE_START_WAIT 0x80322498u /* dGoalManager_c::StateID_KiMePoseStartWait's finalize / execute / initialize (member function pointers) */
#define PMF_GM_MESSAGE_ON_STAGE     0x803224BCu /* dGoalManager_c::StateID_MessageOnStage's finalize / execute / initialize (member function pointers) */
#define PMF_GM_SCORE_CALC           0x803224E0u /* dGoalManager_c::StateID_ScoreCalc's finalize / execute / initialize (member function pointers) */
#define PMF_GM_MESSAGE_DISP         0x80322504u /* dGoalManager_c::StateID_MessageDisp's finalize / execute / initialize (member function pointers) */
#define PMF_GM_MESSAGE_EXIT         0x80322528u /* dGoalManager_c::StateID_MessageExit's finalize / execute / initialize (member function pointers) */
#define PMF_GM_CLEAR_WAIT           0x8032254Cu /* dGoalManager_c::StateID_ClearWait's finalize / execute / initialize (member function pointers) */
#define VTBL_SF_STATE_ID_D_GOAL_MANAGER 0x8032269Cu /* sFStateID_c<dGoalManager_c>'s vtable */
#define D_803279B8                  0x803279B8u /* (data, by use) */
#define D_803279C4                  0x803279C4u /* (data, by use) */
#define D_80327CDC                  0x80327CDCu /* (data, by use) */
#define VTBL_Pausewindow_c          0x80327D30u /* Pausewindow_c's vtable */
#define VTBL_SF_STATE_MGR_PAUSEWINDOW 0x80327D80u /* sFStateMgr_c<Pausewindow_c>'s vtable */
#define VTBL_S_STATE_MGR_PAUSEWINDOW 0x80327DB0u /* sStateMgr_c<Pausewindow_c>'s vtable */
#define VTBL_SF_STATE_FCT_PAUSEWINDOW 0x80327DE0u /* sFStateFct_c<Pausewindow_c>'s vtable */
#define VTBL_SF_STATE_PAUSEWINDOW   0x80327DF8u /* sFState_c<Pausewindow_c>'s vtable */
#define PMF_PW_INIT_WAIT            0x80327E90u /* Pausewindow_c::StateID_InitWait's finalize / execute / initialize (member function pointers) */
#define PMF_PW_OPEN_ANIME_END_WAIT  0x80327EB4u /* Pausewindow_c::StateID_OpenAnimeEndWait's finalize / execute / initialize (member function pointers) */
#define PMF_PW_BUTTON_CHANGE_ANIME_END_WAIT 0x80327ED8u /* Pausewindow_c::StateID_ButtonChangeAnimeEndWait's finalize / execute / initialize (member function pointers) */
#define PMF_PW_PAUSE_DISP           0x80327EFCu /* Pausewindow_c::StateID_PauseDisp's finalize / execute / initialize (member function pointers) */
#define PMF_PW_HIT_ANIME_END_WAIT   0x80327F20u /* Pausewindow_c::StateID_HitAnimeEndWait's finalize / execute / initialize (member function pointers) */
#define PMF_PW_CLOUSE_ANIME_END_WAIT 0x80327F44u /* Pausewindow_c::StateID_ClouseAnimeEndWait's finalize / execute / initialize (member function pointers) */
#define VTBL_SF_STATE_ID_PAUSEWINDOW 0x80328058u /* sFStateID_c<Pausewindow_c>'s vtable */
#define EGG_SCREEN_STVMODEINFO      0x803504E0u /* sTVModeInfo__Q23EGG6Screen */

/* ---- .rodata */
#define D_802F0AF8                  0x802F0AF8u /* (rodata, by use) */
#define D_802F0B0C                  0x802F0B0Cu /* (rodata, by use) */
#define D_802F0B30                  0x802F0B30u /* (rodata, by use) */
#define D_802F2E98                  0x802F2E98u /* (rodata, by use) */
#define D_802F2EC0                  0x802F2EC0u /* (rodata, by use) */
#define D_802F2F08                  0x802F2F08u /* (rodata, by use) */
#define D_802F2F30                  0x802F2F30u /* (rodata, by use) */
#define D_802F2F58                  0x802F2F58u /* (rodata, by use) */
#define D_802F2F80                  0x802F2F80u /* (rodata, by use) */
#define D_802F2FA8                  0x802F2FA8u /* (rodata, by use) */
#define D_802F2FC8                  0x802F2FC8u /* (rodata, by use) */
#define D_802F59E0                  0x802F59E0u /* (rodata, by use) */
#define NW4R_G3D_SCNMDL_TYPE_NAME   0x802F8FF0u /* TYPE_NAME__Q34nw4r3g3d6ScnMdl */

/* ---- constants */
#define D_8042C560                  0x8042C560u /* (sdata2, by use) */
#define D_8042C6E8                  0x8042C6E8u /* (sdata2, by use) */
#define D_8042CF6C                  0x8042CF6Cu /* (sdata2, by use) */
#define D_8042CF84                  0x8042CF84u /* (sdata2, by use) */
#define D_8042DBD8                  0x8042DBD8u /* (sdata2, by use) */

/* ---- the float constants */
#define F_640                       0x8042C158u /* 640f */
#define F_456_C15C                  0x8042C15Cu /* 456f */
#define F_832                       0x8042C160u /* 832f */
#define F_456                       0x8042C164u /* 456f */
#define F_0                         0x8042C568u /* 0f */
#define F_5500                      0x8042C56Cu /* 5500f */
#define F_2                         0x8042C570u /* 2f */
#define F_0_00390625                0x8042C574u /* 0.00390625f */
#define F_0_5                       0x8042C578u /* 0.5f */
#define F_0_C57C                    0x8042C57Cu /* 0f */
#define D_U2F                       0x8042C580u /* 2^52 (unsigned -> float) */
#define F_608                       0x8042C588u /* 608f */
#define F_0_5480769                 0x8042C58Cu /* 0.5480769f */
#define F_352                       0x8042C590u /* 352f */
#define F_182_0444                  0x8042C594u /* 182.0444f */
#define F_1                         0x8042C598u /* 1f */
#define F_0_85                      0x8042C59Cu /* 0.85f */
#define F_2160                      0x8042C5A0u /* 2160f */
#define F_NEG_30                    0x8042C5A4u /* -30f */
#define F_NEG_478                   0x8042C5A8u /* -478f */
#define F_1_5                       0x8042C6CCu /* 1.5f */
#define F_0_C6D0                    0x8042C6D0u /* 0f */
#define F_0_5_C6D4                  0x8042C6D4u /* 0.5f */
#define F_1436                      0x8042C6D8u /* 1436f */
#define F_0_15                      0x8042C6DCu /* 0.15f */
#define F_NEG_4_5                   0x8042C6E0u /* -4.5f */
#define F_32                        0x8042C6E4u /* 32f */
#define F_0_25                      0x8042C6F0u /* 0.25f */
#define F_3                         0x8042C6F4u /* 3f */
#define F_2_C6F8                    0x8042C6F8u /* 2f */
#define F_2160_C700                 0x8042C700u /* 2160f */
#define F_NEG_30_C704               0x8042C704u /* -30f */
#define F_NEG_478_C708              0x8042C708u /* -478f */
#define F_0_CC78                    0x8042CC78u /* 0f */
#define F_NEG_1                     0x8042CC7Cu /* -1f */
#define F_1_CC80                    0x8042CC80u /* 1f */
#define F_0_CC90                    0x8042CC90u /* 0f */
#define D_U2F_CC98                  0x8042CC98u /* 2^52 (unsigned -> float) */
#define D_I2F                       0x8042CCA0u /* 2^52 + 2^31 (int -> float) */
#define F_832_CCB4                  0x8042CCB4u /* 832f */
#define F_0_125                     0x8042CCB8u /* 0.125f */
#define F_1_CCBC                    0x8042CCBCu /* 1f */
#define F_0_5_CCC0                  0x8042CCC0u /* 0.5f */
#define F_0_CCC4                    0x8042CCC4u /* 0f */
#define F_0_CCC8                    0x8042CCC8u /* 0f */
#define F_2_CCCC                    0x8042CCCCu /* 2f */
#define F_0_CCD0                    0x8042CCD0u /* 0f */
#define F_2160_D2F8                 0x8042D2F8u /* 2160f */
#define F_NEG_30_D2FC               0x8042D2FCu /* -30f */
#define F_NEG_478_D300              0x8042D300u /* -478f */
#define F_2160_DBE0                 0x8042DBE0u /* 2160f */
#define F_NEG_30_DBE4               0x8042DBE4u /* -30f */
#define F_NEG_478_DBE8              0x8042DBE8u /* -478f */

/* ---- strings */
#define STR_WM_EN_QUICKSAND         0x803155C8u /* "Wm_en_quicksand" */
#define STR_WANWAN_CHAINA           0x80315B08u /* "wanwan_chainA" */

/* ---- functions passed by address */
#define FN_8000FBF0                 0x8000FBF0u /* (a function: a callback) */
#define FN_80014200                 0x80014200u /* (a function: a callback) */
#define FN___ct__7mVec3_cFv         0x80015E30u /* (a function: a callback) */
#define FN_800B58C0                 0x800B58C0u /* (a function: a callback) */
#define FN_800BBD10                 0x800BBD10u /* (a function: a callback) */
#define FN_800DE850                 0x800DE850u /* (a function: a callback) */
#define FN_8010BF10                 0x8010BF10u /* (a function: a callback) */
#define FN_8010BF30                 0x8010BF30u /* (a function: a callback) */
#define FN_8015B820                 0x8015B820u /* (a function: a callback) */
#define FN_8015B840                 0x8015B840u /* (a function: a callback) */

static void cf_selftest(GM_CTX);            /* (below: RT_GM_SELFTEST=courseflow) */

/* RT_TEST_TIME=<seconds> (a directed test, inert without the variable - HANDOFF_dol-course-flow.md):
   every area's course timer starts at that many seconds, so the hurry-up (100) and TIME UP come
   early. It is in dStageTimer_c::execute's entry: leave fn_800E3930 out of an `orig:` list, or the
   PowerPC run skips it. */
static void cf_test_time(GM_CTX) {
    static int sec = -1;
    if (sec < 0) { const char *e = getenv("RT_TEST_TIME"); sec = e && *e ? atoi(e) : 0; }
    const uint32_t t = gm_u32(R(3) + TM_TIME_VALUE);
    if (sec <= 0 || t != (uint32_t)gm_u16(R(3) + TM_START_TIME) << 12 || t <= (uint32_t)sec << 12) return;   /* (counting already) */
    gm_set_u32(R(3) + TM_TIME_VALUE, (uint32_t)sec << 12);
    rt_log("test", "the course timer set to %d", sec);
}

/* 0x800B2D20: (by use) an actor (its ID at + 0) moved to the stored x (+ 4) and height (+ 8): the player (kinds 1,
   2) eased towards it, an enemy (kind 3) put there with the quicksand effect */
static void cf_followMove(GM_CTX) {
    I2_FN(0x800B2D20u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = gm_u32(R(3));
    BL(0x800B2D40u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u8(R(3) + AC_KIND);
        if (CMPU(R(0) = R(4) - 1, 1) <= 0) {
            R(3) = gm_u32(R(30));
            BL(0x800B2D6Cu, hle_search__7fBase_cFUi);
            if (CMPS(R(4) = gm_u32(R(30) + 24), 0) <= 0) {
                LFS(0, R(3) + AC_POS);
                STFS(R(30) + 4, 0);
            } else {
                R(0) = gm_u32(R(30) + 20);
                R(5) = R(4) - 1;
                LFS(0, F_0);
                R(4) = D_8042C560;
                R(0) = R(0) << 2;
                LFS(2, R(30) + 4);
                LFS(1, R(4) + R(0));
                gm_set_u32(R(30) + 24, R(5));
                FS(1, F(2) + F(1));
                STFS(R(30) + 12, 0);
                STFS(R(30) + 4, 1);
            }
            LFS(2, R(30) + 8);
            LFS(0, R(30) + 12);
            LFS(1, R(30) + 4);
            FS(2, F(2) + F(0));
            STFS(R(30) + 8, 2);
            BL(0x800B2DC8u, hle_fn_8004A2C0);   /* daPlBase_c::updateFunsuiPos */
        } else if (CMPS(R(4), 3) == 0) {
            LFS(1, R(30) + 8);
            NV_R(31, R(3));
            LFS(0, R(30) + 12);
            R(4) = R(31);
            LFS(2, R(3) + AC_POS);
            FS(0, F(1) + F(0));
            STFS(R(30) + 4, 2);
            STFS(R(30) + 8, 0);
            STFS(R(3) + AC_POS, 2);
            STFS(R(3) + AC_POS_Y, 0);
            R(3) = sp + 28;
            STFS(sp + 8, 2);
            STFS(sp + 12, 0);
            BL(0x800B2E04u, hle_Actor_GetVec3WithValuesAdded);
            R(4) = R(31);
            R(3) = sp + 16;
            BL(0x800B2E10u, hle_Actor_GetVec3WithValuesAdded);
            LFS(2, sp + 20);
            LFS(1, sp + 28);
            R(3) = R(30) + 28;
            LFS(0, F_5500);
            R(4) = STR_WM_EN_QUICKSAND;
            STFS(sp + 40, 1);
            R(6) = sp + 40;
            R(5) = 0;
            R(7) = 0;
            STFS(sp + 44, 2);
            R(8) = 0;
            STFS(sp + 48, 0);
            R(12) = gm_u32(R(30) + 28);
            R(12) = gm_u32(R(12) + 160);
            VCALL(12, 0x800B2E54u);
        }
    }
}
/* 0x800B2E70: initRandomSeed__8dGameComFv */
static void cf_initRandomSeed(GM_CTX) {
    I2_FN(0x800B2E70u);
    BL(0x800B2E84u, fn_800D9760);
    NV_R(31, R(3));
    BL(0x800B2E8Cu, hle_fn_800B2EB0);   /* cf_setRandomSeed */
    R(3) = R(31);
    BL(0x800B2E94u, hle_fn_80161380);
}
/* 0x800B2EB0: (by use) sets the random seed */
static void cf_setRandomSeed(GM_CTX) {
    gm_set_u32(RANDOMSEED, R(3));
}
/* 0x800B2EC0: getRandomSeed__8dGameComFv */
static void cf_getRandomSeed(GM_CTX) {
    R(3) = gm_u32(RANDOMSEED);
}
/* 0x800B2ED0: (by use) the seed's random integer below r3 */
static void cf_rndInt_seed(GM_CTX) {
    R(4) = R(3);
    R(3) = RANDOMSEED;
    hle_fn_80161460(ctx, base);
}
/* 0x800B2EE0: rndInt__8dGameComFUl */
static void cf_rndInt(GM_CTX) {
    R(4) = R(3);
    R(3) = RANDOMSEED;
    hle_fn_80161460(ctx, base);
}
/* 0x800B2EF0: (by use) a random float 0 .. 1 (the seed's) */
static void cf_rndF(GM_CTX) {
    R(3) = RANDOMSEED;
    hle_fn_80161490(ctx, base);
}
/* 0x800B2F00: rnd__8dGameComFv */
static void cf_rnd(GM_CTX) {
    R(3) = RANDOMSEED;
    hle_fn_80161490(ctx, base);
}
/* 0x800B2F10: (by use) a random float 0 .. f1 */
static void cf_rndF_max(GM_CTX) {
    I2_FN(0x800B2F10u);
    FMR(31, 1);
    R(3) = RANDOMSEED;
    BL(0x800B2F30u, hle_fn_80161490);
    FS(1, F(31) * F(1));
}
/* 0x800B2F50: (by use) a random float -0.5 .. 0.5 */
static void cf_rndFX(GM_CTX) {
    R(3) = RANDOMSEED;
    hle_fn_801614E0(ctx, base);
}
/* 0x800B2F60: (by use) a random float -f1 .. f1 */
static void cf_rndFX_max(GM_CTX) {
    I2_FN(0x800B2F60u);
    FMR(31, 1);
    R(3) = RANDOMSEED;
    BL(0x800B2F80u, hle_fn_801614E0);
    FS(1, F(31) * F(1));
    LFS(0, F_2);
    FS(1, F(0) * F(1));
}
/* 0x800B2FB0: initGame__8dGameComFv */
static void cf_initGame(GM_CTX) {
    I2_FN(0x800B2FB0u);
    R(3) = gm_u32(DSAVEMNG_C_M_INSTANCE);
    BL(0x800B2FC4u, hle_fn_800E02D0);
    R(3) = gm_u32(DINFO_C_M_INSTANCE);
    BL(0x800B2FCCu, hle_fn_800BB400);
    BL(0x800B2FD0u, hle_fn_8005EA60);
    BL(0x800B2FD4u, hle_fn_80102790);
    BL(0x800B2FD8u, fn_80069510);
    R(0) = 0;
    gm_set_u8(D_8042A178, R(0));
    gm_set_u8(D_8042A180, R(0));
}
/* 0x800B3000: (by use) the vector (f1, f2) turned by the angle r4 -> r3 */
static void cf_rotateVec2(GM_CTX) {
    I2_FN(0x800B3000u);
    const gptr sp = gm_frame_sp;
    R(5) = sp + 10;
    FMR(30, 2);
    FMR(29, 1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    gm_set_u16(sp + 10, R(4));
    psq_l(ctx, base, 1, R(5), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800B3054u, hle_SinFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 8, R(31));
    R(3) = sp + 8;
    FMR(31, 1);
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800B3070u, hle_CosFIdx__Q24nw4r4mathFf);
    FS(3, F(30) * F(31));
    FS(2, F(29) * F(31));
    FS(0, F(30) * F(1));
    FS(4, F(29) * F(1));
    FS(0, F(2) + F(0));
    FS(1, F(4) - F(3));
    STFS(R(30) + 4, 0);
    STFS(R(30), 1);
}
/* 0x800B30C0: float dGameCom::getDispCenterX() */
static void cf_getDispCenterX(GM_CTX) {
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(0, F_0_5);
    LFS(1, R(3) + 64);
    LFS(2, R(3) + 56);
    FS(0, F(1) * F(0));
    FS(1, F(2) + F(0));
}
/* 0x800B30E0: getDispCenterY__8dGameComFv */
static void cf_getDispCenterY(GM_CTX) {
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(0, F_0_5);
    LFS(1, R(3) + 68);
    LFS(2, R(3) + 60);
    FS(0, F(1) * F(0));
    FS(1, F(2) - F(0));
}
/* 0x800B3100: checkRectangleOverlap__8dGameComFP7mVec3_cP7mVec3_cP7mVec3_cP7mVec3_cf */
static void cf_checkRectangleOverlap(GM_CTX) {
    GM_FN(0x800B3100u); GM_NV_KEEP;                /* (a frame without a saved LR) */
    const gptr sp = gm_frame_sp;
    LFS(0, R(4));
    LFS(3, R(3));
    LFS(1, R(4) + 4);
    LFS(4, R(3) + 4);
    if (!F_LT(F(3), F(0))) {
        FMR(2, 0);
    } else {
        FMR(2, 3);
    }
    STFS(sp + 24, 2);
    if (!F_GT(F(3), F(0))) {
        FMR(3, 0);
    }
    STFS(sp + 32, 3);
    if (!F_LT(F(4), F(1))) {
        FMR(0, 1);
    } else {
        FMR(0, 4);
    }
    STFS(sp + 28, 0);
    if (!F_GT(F(4), F(1))) {
        FMR(4, 1);
    }
    LFS(0, R(6));
    LFS(3, R(5));
    STFS(sp + 36, 4);
    LFS(1, R(6) + 4);
    LFS(4, R(5) + 4);
    if (!F_LT(F(3), F(0))) {
        FMR(2, 0);
    } else {
        FMR(2, 3);
    }
    STFS(sp + 8, 2);
    if (!F_GT(F(3), F(0))) {
        FMR(3, 0);
    }
    STFS(sp + 16, 3);
    if (!F_LT(F(4), F(1))) {
        FMR(0, 1);
    } else {
        FMR(0, 4);
    }
    STFS(sp + 12, 0);
    if (!F_GT(F(4), F(1))) {
        FMR(4, 1);
    }
    LFS(1, sp + 8);
    LFS(2, sp + 32);
    STFS(sp + 20, 4);
    LFS(0, sp + 16);
    LFS(3, sp + 24);
    if (!F_LT(F(2), F(1))) {
        if (!F_LT(F(0), F(3))) {
            if (!F_LE(F(3), F(1)) || !F_LE(F(1), F(2))) {
                if (!F_LE(F(1), F(3)) || !F_LE(F(3), F(0))) {
                    R(0) = 0;
                } else {
                    R(0) = 1;
                }
            } else {
                R(0) = 1;
            }
        } else {
            R(0) = 0;
        }
    } else {
        R(0) = 0;
    }
    if (CMPS(R(0), 0) != 0) {
        LFS(1, sp + 12);
        LFS(2, sp + 36);
        LFS(0, sp + 20);
        LFS(3, sp + 28);
        if (!F_LT(F(2), F(1))) {
            if (!F_LT(F(0), F(3))) {
                if (!F_LE(F(3), F(1)) || !F_LE(F(1), F(2))) {
                    if (!F_LE(F(1), F(3)) || !F_LE(F(3), F(0))) {
                        R(3) = 0;
                    } else {
                        R(3) = 1;
                    }
                } else {
                    R(3) = 1;
                }
            } else {
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x800B32E0: CrapUpPositions__FP7Point3dPC7Point3d */
static void cf_CrapUpPositions(GM_CTX) {
    I2_FN(0x800B32E0u);
    const gptr sp = gm_frame_sp;
    LFD(2, D_U2F);
    R(0) = 0x43300000u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = gm_u32(MVIDEO_M_VIDEO);
    gm_set_u32(sp + 8, R(0));
    R(5) = gm_u32(R(5));
    gm_set_u32(sp + 16, R(0));
    R(3) = gm_u16(R(5) + 6);
    R(0) = gm_u16(R(5) + 4);
    gm_set_u32(sp + 12, R(3));
    gm_set_u32(sp + 20, R(0));
    LFD(1, sp + 8);
    LFD(0, sp + 16);
    FS(31, F(1) - F(2));
    FS(30, F(0) - F(2));
    BL(0x800B3348u, hle_GetAspectRatio__8dGameComFv);
    if (CMPU(R(0) = R(3) & 0xFFu, 1) == 0) {
        LFS(0, D_80428750);
        FS(30, F(30) * F(0));
    }
    LFS(0, F_608);
    LFS(4, F_0_5);
    FS(0, F(30) / F(0));
    LFS(3, R(31) + 8);
    LFS(2, R(31));
    STFS(R(30) + 8, 3);
    LFS(1, R(31) + 4);
    FS(5, F(4) * F(30));
    FS(4, F(4) * F(31));
    FS(3, F(5) + F(2));
    FS(2, F(4) + F(1));
    FS(1, F(5) - F(3));
    STFS(R(30) + 4, 2);
    FS(0, F(1) * F(0));
    FS(0, F(5) - F(0));
    STFS(R(30), 0);
}
/* 0x800B33D0: getGlbPosToLyt__8dGameComFR7mVec3_c */
static void cf_getGlbPosToLyt(GM_CTX) {
    I2_FN(0x800B33D0u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_608);
    NV_R(31, R(3));
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(1, R(4) + 64);
    FS(31, F(1) / F(0));
    BL(0x800B3400u, hle_fn_800B30C0);   /* cf_getDispCenterX */
    LFS(0, R(31));
    FS(0, F(0) - F(1));
    STFS(R(31), 0);
    BL(0x800B3410u, hle_getDispCenterY__8dGameComFv);
    LFS(0, R(31) + 4);
    FS(0, F(0) - F(1));
    STFS(R(31) + 4, 0);
    BL(0x800B3420u, hle_GetAspectRatio__8dGameComFv);
    if (CMPS(R(0) = R(3) & 0xFFu, 0) != 0) {
        R(3) = gm_u32(MVIDEO_M_VIDEO);
        R(0) = 0x43300000u;
        R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        R(3) = gm_u32(R(3));
        gm_set_u32(sp + 8, R(0));
        R(0) = gm_u16(R(3) + 6);
        gm_set_u32(sp + 12, R(0));
        LFD(1, D_U2F);
        LFD(0, sp + 8);
        LFS(2, R(4) + 68);
        FS(0, F(0) - F(1));
        FS(2, F(2) / F(0));
    } else {
        R(3) = gm_u32(MVIDEO_M_VIDEO);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 8, R(0));
        R(3) = gm_u32(R(3));
        LFD(2, D_U2F);
        R(0) = gm_u16(R(3) + 4);
        gm_set_u32(sp + 12, R(0));
        LFS(0, F_0_5480769);
        LFD(1, sp + 8);
        R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        FS(1, F(1) - F(2));
        LFS(2, R(4) + 68);
        FS(0, F(0) * F(1));
        FS(2, F(2) / F(0));
    }
    LFS(1, R(31));
    LFS(0, R(31) + 4);
    FS(1, F(1) / F(31));
    STFS(R(31), 1);
    FS(0, F(0) / F(2));
    STFS(R(31) + 4, 0);
}
/* 0x800B34D0: (by use) the small-score manager's display for a player (0 - 3: the player's type) */
static void cf_smallScore_player(GM_CTX) {
    R(6) = gm_u32(D_8042A2D0);
    R(8) = R(3);
    R(7) = R(4);
    if (CMPU(R(5), 3) <= 0) {
        R(0) = R(5) << 2;
        R(4) = DAPYMNG_C_MPLAYERTYPE;
        R(3) = R(6);
        R(6) = gm_u32(R(4) + R(0));
        R(4) = R(8);
        R(5) = R(7);
        fn_8010CEB0(ctx, base);
    }
}
/* 0x800B3510: (by use) the same, its 1-up display */
static void cf_smallScore_player1up(GM_CTX) {
    R(6) = gm_u32(D_8042A2D0);
    R(7) = R(3);
    if (CMPU(R(4), 3) <= 0) {
        R(0) = R(4) << 2;
        R(5) = DAPYMNG_C_MPLAYERTYPE;
        R(3) = R(6);
        R(5) = gm_u32(R(5) + R(0));
        R(4) = R(7);
        fn_8010CED0(ctx, base);
    }
}
/* 0x800B3540: CreateSmallScore__8dGameComFRC7mVec3_ciib */
static void cf_CreateSmallScore(GM_CTX) {
    R(7) = gm_u32(D_8042A2D0);
    R(9) = R(3);
    R(8) = R(4);
    if (CMPS(R(5), -1) != 0) {
        if (CMPU(R(5), 3) > 0) return;
        R(0) = R(5) << 2;
        R(3) = DAPYMNG_C_MPLAYERTYPE;
        R(0) = gm_u32(R(3) + R(0));
    } else {
        R(0) = 4;
    }
    if (CMPS(R(6), 0) == 0) {
        R(3) = R(7);
        R(4) = R(9);
        R(5) = R(8);
        R(6) = R(0);
        fn_8010CEF0(ctx, base);
    } else {
        R(3) = R(7);
        R(4) = R(9);
        R(5) = R(8);
        R(6) = R(0);
        fn_8010CFA0(ctx, base);
    }
}
/* 0x800B35B0: (by use) the 1-up display for all players (type 20) */
static void cf_smallScore_1up_all(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(D_8042A2D0);
    R(5) = 20;
    R(6) = 0;
    fn_8010CEF0(ctx, base);
}
/* 0x800B35D0: (by use) the small-score manager's third display for a player */
static void cf_smallScore_playerB(GM_CTX) {
    R(6) = gm_u32(D_8042A2D0);
    R(7) = R(3);
    if (CMPU(R(4), 3) > 0) {
        R(4) = 0;
    }
    R(0) = R(4) << 2;
    R(5) = DAPYMNG_C_MPLAYERTYPE;
    R(3) = R(6);
    R(5) = gm_u32(R(5) + R(0));
    R(4) = R(7);
    fn_8010D050(ctx, base);
}
/* 0x800B3600: showFukidashi__8dGameComFii */
static void cf_showFukidashi(GM_CTX) {
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    R(9) = R(3);
    R(5) = R(4);
    if (CMPS(R(0), 0) == 0) {
        R(7) = gm_u32(DFUKIDASHIMANAGER_C_M_INSTANCE);
        R(6) = D_802F0AF8;
        if (CMPS(R(0) = gm_u8(R(6) + R(4)), 0) != 0) {
            if ((CMPS(R(0) = gm_u8(R(7) + 897), 0) != 0 && (R(0) = gm_u32(R(7) + 872), CMPS(R(4), R(0)) == 0))
                || (CMPS(R(0) = gm_u8(R(7) + 1469), 0) != 0 && (R(0) = gm_u32(R(7) + 1444), CMPS(R(4), R(0)) == 0))
                || (R(0) = gm_u8(R(7) + 2041),
                    R(6) = R(7) + 1144,
                    CMPS(R(0), 0) != 0 && (R(0) = gm_u32(R(6) + 872), CMPS(R(4), R(0)) == 0))) return;
            if (CMPS(R(0) = gm_u8(R(6) + 1469), 0) != 0
                && (R(0) = gm_u32(R(6) + 1444), CMPS(R(4), R(0)) == 0)) return;
        }
        R(8) = gm_u32(DINFO_C_M_INSTANCE);
        if ((CMPS(R(4), 1) != 0 || (R(6) = R(8) + R(3), CMPS(R(0) = gm_u8(R(6) + 2902), 0) == 0))
            && CMPS(R(7), 0) != 0) {
            R(0) = R(3) * 22;
            R(0) = R(8) + R(0);
            R(6) = R(0) + R(4);
            if (CMPS(R(0) = gm_u8(R(6) + 2814), 0) == 0) {
                R(0) = R(3) * 572;
                R(6) = R(7) + R(0);
                if (CMPS(R(0) = gm_u8(R(6) + 897), 0) == 0) {
                    R(3) = R(7);
                    R(4) = R(9);
                    hle_fn_801571A0(ctx, base);
                } else {
                    R(0) = gm_u32(R(6) + 872);
                    if (CMPS(R(4), R(0)) == 0) {
                        R(3) = gm_u32(R(6) + 880);
                        R(0) = 0;
                        gm_set_u32(R(6) + 876, R(3));
                        gm_set_u32(R(6) + 892, R(0));
                    }
                }
            }
        }
    }
}
/* 0x800B3720: hideFukidashiForLevel__8dGameComFiii */
static void cf_hideFukidashiForLevel(GM_CTX) {
    R(0) = gm_u32(DFUKIDASHIMANAGER_C_M_INSTANCE);
    R(8) = R(3);
    R(7) = R(4);
    R(6) = R(5);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = R(8);
        R(5) = R(7);
        hle_fn_801571B0(ctx, base);
    }
}
/* 0x800B3750: hideFukidashiTemporarily__8dGameComFiii */
static void cf_hideFukidashiTemporarily(GM_CTX) {
    R(0) = gm_u32(DFUKIDASHIMANAGER_C_M_INSTANCE);
    R(8) = R(3);
    R(7) = R(4);
    R(6) = R(5);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = R(8);
        R(5) = R(7);
        hle_fn_80157220(ctx, base);
    }
}
/* 0x800B3780: hideFukidashiForSession__8dGameComFii */
static void cf_hideFukidashiForSession(GM_CTX) {
    R(0) = gm_u32(DFUKIDASHIMANAGER_C_M_INSTANCE);
    R(6) = R(3);
    R(5) = R(4);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = R(6);
        hle_fn_80157310(ctx, base);
    }
}
/* 0x800B37B0: FUN_800b37b0__8dGameComFii */
static void cf_FUN_800b37b0(GM_CTX) {
    R(0) = gm_u32(DFUKIDASHIMANAGER_C_M_INSTANCE);
    R(6) = R(3);
    R(5) = R(4);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0);
        R(4) = R(6);
        hle_fn_80157360(ctx, base);
    }
}
/* 0x800B37E0: GetPosForLayoutEffect__FP7Point3db */
static void cf_GetPosForLayoutEffect(GM_CTX) {
    I2_FN(0x800B37E0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x800B3800u, hle_GetAspectRatio__8dGameComFv);
    if (CMPS(R(0) = R(3) & 0xFFu, 0) != 0) {
        R(3) = gm_u32(MVIDEO_M_VIDEO);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 8, R(0));
        R(3) = gm_u32(R(3));
        LFD(1, D_U2F);
        R(0) = gm_u16(R(3) + 6);
        gm_set_u32(sp + 12, R(0));
        LFS(3, F_608);
        LFD(0, sp + 8);
        LFS(2, F_832);
        FS(1, F(0) - F(1));
        LFS(0, F_456);
        FS(3, F(3) / F(2));
        FS(2, F(1) / F(0));
    } else {
        LFS(1, F_608);
        LFS(0, F_640);
        FS(3, F(1) / F(0));
        if (CMPS(R(31), 0) == 0) {
            R(3) = gm_u32(MVIDEO_M_VIDEO);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 8, R(0));
            R(3) = gm_u32(R(3));
            LFD(2, D_U2F);
            R(0) = gm_u16(R(3) + 6);
            gm_set_u32(sp + 12, R(0));
            LFS(0, F_456_C15C);
            LFD(1, sp + 8);
            FS(1, F(1) - F(2));
            FS(2, F(1) / F(0));
        } else {
            LFS(1, F_352);
            LFS(0, F_456_C15C);
            FS(2, F(1) / F(0));
        }
    }
    LFS(1, R(30));
    LFS(0, R(30) + 4);
    FS(1, F(1) / F(3));
    STFS(R(30), 1);
    FS(0, F(0) / F(2));
    STFS(R(30) + 4, 0);
}
/* 0x800B38D0: (by use) an angle's part beyond the dead zone r4, times f1 */
static void cf_tiltValue(GM_CTX) {
    I2_FN(0x800B38D0u);
    const gptr sp = gm_frame_sp;
    FMR(31, 1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x800B38FCu, abs_802DE514);
    if (CMPU(R(4) = R(3) & 0xFFFFu, R(31)) >= 0) {
        R(4) = R(4) - R(31);
        R(0) = 0x43300000u;
        R(3) = R(4) & 0xFFFFu;
        gm_set_u32(sp + 12, R(3));
        LFD(1, D_U2F);
        gm_set_u32(sp + 8, R(0));
        LFD(0, sp + 8);
        FS(0, F(0) - F(1));
        FS(0, F(0) * F(31));
        FCTIWZ(0, 0);
        STFD(sp + 16, 0);
        R(4) = gm_u32(sp + 20);
        R(3) = (uint32_t)(int16_t)R(4);
        if (CMPS(R(30), 0) < 0) {
            R(0) = 0u - R(4);
            R(3) = (uint32_t)(int16_t)R(0);
        }
    } else {
        R(3) = 0;
    }
}
/* 0x800B3980: (by use) a remote's tilt, the dead zone in degrees (f1) and the factor (f2) */
static void cf_remoconTiltDeg(GM_CTX) {
    I2_FN(0x800B3980u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_182_0444);
    FS(0, F(0) * F(1));
    FMR(1, 2);
    FCTIWZ(0, 0);
    STFD(sp + 8, 0);
    R(0) = gm_u32(sp + 12);
    R(4) = R(0) & 0xFFFFu;
    BL(0x800B39ACu, hle_fn_800B39C0);   /* cf_remoconTilt */
}
/* 0x800B39C0: (by use) a remote's vertical acceleration angle through tiltValue */
static void cf_remoconTilt(GM_CTX) {
    I2_FN(0x800B39C0u);
    R(0) = R(3) << 2;
    FMR(31, 1);
    NV_R(31, R(4));
    R(5) = gm_u32(DGAMEKEY_C_M_INSTANCE);
    R(3) = R(5) + R(0);
    R(3) = gm_u32(R(3) + 4);
    BL(0x800B39F0u, getAccVerticalAngleX__14dGameKeyCore_cFv_800B5C50);
    FMR(1, 31);
    R(0) = R(3) >> 16;
    R(4) = R(31);
    R(3) = (uint32_t)(int16_t)R(0);
    BL(0x800B3A04u, hle_fn_800B38D0);   /* cf_tiltValue */
}
/* 0x800B3A20: clearGameStop__8dGameComFv */
static void cf_clearGameStop(GM_CTX) {
    R(0) = 0;
    gm_set_u32(GLOBAL5758, R(0));
}
/* 0x800B3A30: setGameStop__8dGameComFv */
static void cf_setGameStop(GM_CTX) {
    I2_FN(0x800B3A30u);
    R(3) = gm_u32(GLOBAL5758);
    BL(0x800B3A48u, fn_8006A830);
    R(0) = gm_u8(D_80429FE1);
    NV_R(31, 0);
    R(3) = 0;
    if (CMPS(R(0), 0) != 0 && CMPS(R(0) = gm_u8(D_80429FE0), 0) != 0) {
        R(3) = 1;
    }
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, R(31) | 0x1u);
    }
    BL(0x800B3A7Cu, hle_fn_800B3B20);   /* cf_isWarningOpen */
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, R(31) | 0x2u);
    }
    if (CMPS(R(3) = gm_u32(STAGEC4_INSTANCE), 0) != 0 && (BL(0x800B3A98u, fn_800D14E0), CMPS(R(3), 0) != 0)) {
        NV_R(31, R(31) | 0x4u);
    }
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_OTEHONCLEAR_P), 0) != 0 && CMPS(R(0) = gm_u8(R(3) + 184), 0) != 0) {
        NV_R(31, R(31) | 0x4u);
    }
    BL(0x800B3AC4u, GetInstance__Q24dHbm8Manage_cFv_80109340);
    if (CMPS(R(0) = gm_u32(R(3) + 464), 2) == 0) {
        NV_R(31, R(31) | 0x8u);
    }
    if (CMPS(R(0) = gm_u32(GLOBAL5758), 0) == 0) {
        gm_set_u32(GLOBAL5758, R(31));
    } else if (CMPS(R(31), 0) == 0) {
        BL(0x800B3AF4u, fn_8006A9A0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u32(GLOBAL5758, R(0));
        }
    } else {
        gm_set_u32(GLOBAL5758, R(31));
    }
}
/* 0x800B3B20: (by use) whether the warning manager exists and shows a warning */
static void cf_isWarningOpen(GM_CTX) {
    R(0) = gm_u8(DWARNINGMANAGER_C_M_CREATED);
    R(3) = 0;
    if (CMPS(R(0), 0) != 0 && CMPS(R(0) = gm_u8(DWARNINGMANAGER_C_M_WARNINGCHECK), 0) != 0) {
        R(3) = 1;
    }
}
/* 0x800B3B50: isGameStop__8dGameComFUl */
static void cf_isGameStop(GM_CTX) {
    R(0) = gm_u32(GLOBAL5758);
    R(3) = R(0) & R(3);
}
/* 0x800B3B60: LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb */
static void cf_LayoutDispNumber(GM_CTX) {
    I2_FN(0x800B3B60u);
    const gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    R(6) = R(4);
    NV_R(31, R(5));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3));
        R(4) = sp + 8;
        R(6) = gm_u32(R(6));
        R(5) = 16;
        R(7) = 0;
        BL(0x800B3BB4u, hle_fn_800CDC70);
    } else {
        R(3) = gm_u32(R(3));
        R(4) = sp + 8;
        R(6) = gm_u32(R(6));
        R(5) = 16;
        R(7) = 0;
        BL(0x800B3B98u, hle_fn_800CDDB0);
    }
    R(3) = R(31);
    R(4) = sp + 8;
    R(5) = 0;
    CRCLR_6();
    BL(0x800B3BC8u, hle_fn_800C9DF0);
}
/* 0x800B3BE0: InsertIntIntoTextBox1 */
static void cf_InsertIntIntoTextBox1(GM_CTX) {
    I2_FN(0x800B3BE0u);
    const gptr sp = gm_frame_sp;
    R(7) = 1;
    R(6) = R(5);
    R(0) = gm_u32(R(3));
    R(8) = 0x66666667u;
    gm_set_u32(sp + 8, R(7));
    for (;;) {
        if (CMPS(R(0), 10) < 0) break;
        GM_LOOP();
        R(0) = (uint32_t)(((int64_t)(int32_t)R(8) * (int32_t)R(0)) >> 32);
        R(7) = R(7) + 1;
        gm_set_u32(sp + 8, R(7));
        SRAWI(0, 0, 2);
        R(5) = R(0) >> 31;
        R(0) = R(0) + R(5);
    }
    R(5) = R(4);
    R(4) = sp + 8;
    BL(0x800B3C34u, hle_LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb);
}
/* 0x800B3C50: WindowPaneColorSet__8dGameComFPQ34nw4r3lyt6Windowi */
static void cf_WindowPaneColorSet(GM_CTX) {
    I2_FN(0x800B3C50u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    R(0) = gm_u8(D_80429F4C);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) == 0) {
        R(10) = GM_HA(D_80358A58);
        R(11) = 50;
        R(8) = D_80358A58;
        R(9) = 0;
        R(4) = 40;
        R(7) = 70;
        R(6) = 20;
        R(5) = 90;
        R(0) = 1;
        gm_set_u8(D_80358A58, R(11));
        gm_set_u8(D_80358A58 + 1, R(9));
        gm_set_u8(D_80358A58 + 2, R(9));
        gm_set_u8(D_80358A58 + 3, R(9));
        gm_set_u8(D_80358A58 + 4, R(9));
        gm_set_u8(D_80358A58 + 5, R(7));
        gm_set_u8(D_80358A58 + 6, R(6));
        gm_set_u8(D_80358A58 + 7, R(9));
        gm_set_u8(D_80358A58 + 8, R(9));
        gm_set_u8(D_80358A58 + 9, R(9));
        gm_set_u8(D_80358A58 + 10, R(5));
        gm_set_u8(D_80358A58 + 11, R(9));
        gm_set_u8(D_80358A58 + 12, R(4));
        gm_set_u8(D_80358A58 + 13, R(4));
        gm_set_u8(D_80358A58 + 14, R(9));
        gm_set_u8(D_80358A58 + 15, R(9));
        gm_set_u8(D_80429F4C, R(0));
    }
    R(0) = gm_u8(D_80429F4D);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) == 0) {
        NV_R(30, GM_HA(D_80358A68));
        NV_R(29, 230);
        R(11) = D_80358A68;
        R(10) = 255;
        R(12) = 80;
        R(9) = 60;
        R(8) = 190;
        R(7) = 50;
        R(6) = 65;
        R(5) = 120;
        R(4) = 250;
        R(0) = 1;
        gm_set_u8(D_80358A68, R(29));
        gm_set_u8(D_80358A68 + 1, R(12));
        gm_set_u8(D_80358A68 + 2, R(12));
        gm_set_u8(D_80358A68 + 3, R(10));
        gm_set_u8(D_80358A68 + 4, R(9));
        gm_set_u8(D_80358A68 + 5, R(8));
        gm_set_u8(D_80358A68 + 6, R(7));
        gm_set_u8(D_80358A68 + 7, R(10));
        gm_set_u8(D_80358A68 + 8, R(6));
        gm_set_u8(D_80358A68 + 9, R(5));
        gm_set_u8(D_80358A68 + 10, R(4));
        gm_set_u8(D_80358A68 + 11, R(10));
        gm_set_u8(D_80358A68 + 12, R(10));
        gm_set_u8(D_80358A68 + 13, R(10));
        gm_set_u8(D_80358A68 + 14, R(9));
        gm_set_u8(D_80358A68 + 15, R(10));
        gm_set_u8(D_80429F4D, R(0));
    }
    R(12) = gm_u32(R(3));
    R(4) = 0;
    R(12) = gm_u32(R(12) + 120);
    VCALL(12, 0x800B3D74u);
    R(8) = R(31) << 2;
    R(4) = D_80358A58;
    R(5) = D_80358A68;
    R(7) = R(4) + R(8);
    R(6) = gm_u8(R(4) + R(8));
    R(0) = gm_u8(R(7) + 1);
    R(4) = R(5) + R(8);
    gm_set_u16(sp + 16, R(6));
    R(6) = gm_u8(R(7) + 2);
    R(9) = gm_u8(R(7) + 3);
    gm_set_u16(sp + 18, R(0));
    R(7) = gm_u8(R(5) + R(8));
    R(0) = gm_u32(sp + 16);
    gm_set_u32(sp + 32, R(0));
    R(0) = gm_u8(R(4) + 1);
    gm_set_u16(sp + 20, R(6));
    R(8) = (uint32_t)(int32_t)gm_s16(sp + 32);
    R(6) = gm_u8(R(4) + 2);
    R(5) = gm_u8(R(4) + 3);
    gm_set_u16(sp + 22, R(9));
    R(4) = gm_u32(sp + 20);
    gm_set_u32(sp + 36, R(4));
    R(4) = (uint32_t)(int32_t)gm_s16(sp + 34);
    gm_set_u16(R(3) + 16, R(8));
    R(8) = (uint32_t)(int32_t)gm_s16(sp + 36);
    gm_set_u16(R(3) + 18, R(4));
    R(4) = (uint32_t)(int32_t)gm_s16(sp + 38);
    gm_set_u16(R(3) + 20, R(8));
    gm_set_u16(sp + 8, R(7));
    gm_set_u16(sp + 10, R(0));
    R(0) = gm_u32(sp + 8);
    gm_set_u32(sp + 24, R(0));
    gm_set_u16(R(3) + 22, R(4));
    R(4) = (uint32_t)(int32_t)gm_s16(sp + 24);
    gm_set_u16(sp + 12, R(6));
    R(0) = (uint32_t)(int32_t)gm_s16(sp + 26);
    gm_set_u16(R(3) + 24, R(4));
    gm_set_u16(sp + 14, R(5));
    R(4) = gm_u32(sp + 12);
    gm_set_u32(sp + 28, R(4));
    gm_set_u16(R(3) + 26, R(0));
    R(0) = (uint32_t)(int32_t)gm_s16(sp + 28);
    gm_set_u16(R(3) + 28, R(0));
    R(0) = (uint32_t)(int32_t)gm_s16(sp + 30);
    gm_set_u16(R(3) + 30, R(0));
}
/* 0x800B3E50: SetSoftLight_Player__8dGameComFRQ23m3d6bmdl_ci */
static void cf_SetSoftLight_Player(GM_CTX) {
    I2_FN(0x800B3E50u); R11_AT(96);
    const gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(28, R(4));
    BL(0x800B3E70u, hle_fn_80168400);
    gm_set_u32(sp + 16, R(3));
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427AB8;
    BL(0x800B3E84u, hle_fn_80164C50);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427AC0;
    BL(0x800B3E94u, hle_fn_80164C50);
    NV_R(28, 0);
    NV_R(31, NW4R_G3D_SCNMDL_TYPE_NAME);
    for (;;) {
        R(3) = sp + 16;
        BL(0x800B3F2Cu, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(28), R(3)) >= 0) return;
        GM_LOOP();
        NV_R(30, gm_u32(R(27) + 4));
        NV_R(29, 0);
        if (CMPS(R(30), 0) != 0) {
            gm_set_u32(sp + 8, R(31));
            R(3) = R(30);
            R(4) = sp + 8;
            R(12) = gm_u32(R(30));
            R(12) = gm_u32(R(12) + 8);
            VCALL(12, 0x800B3ED0u);
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, 1);
            }
        }
        R(3) = sp + 20;
        if (CMPS(R(29), 0) == 0) {
            R(4) = 0;
        } else {
            R(4) = R(30);
        }
        R(5) = R(28);
        BL(0x800B3EFCu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
        R(3) = sp + 20;
        R(4) = 0;
        BL(0x800B3F08u, hle_GetResMatMisc__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb);
        gm_set_u32(sp + 12, R(3));
        if (CMPS(R(3), 0) != 0) {
            R(3) = sp + 12;
            R(4) = 3;
            BL(0x800B3F20u, hle_SetLightSetIdx__Q34nw4r3g3d10ResMatMiscFi);
        }
        NV_R(28, R(28) + 1);
    }
}
/* 0x800B3F50: SetSoftLight_Map__8dGameComFRQ23m3d6bmdl_ci */
static void cf_SetSoftLight_Map(GM_CTX) {
    I2_FN(0x800B3F50u); R11_AT(96);
    const gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(28, R(4));
    BL(0x800B3F70u, hle_fn_80168400);
    gm_set_u32(sp + 16, R(3));
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427AC8;
    BL(0x800B3F84u, hle_fn_80164C50);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427AD0;
    BL(0x800B3F94u, hle_fn_80164C50);
    NV_R(28, 0);
    NV_R(31, NW4R_G3D_SCNMDL_TYPE_NAME);
    for (;;) {
        R(3) = sp + 16;
        BL(0x800B402Cu, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(28), R(3)) >= 0) return;
        GM_LOOP();
        NV_R(30, gm_u32(R(27) + 4));
        NV_R(29, 0);
        if (CMPS(R(30), 0) != 0) {
            gm_set_u32(sp + 8, R(31));
            R(3) = R(30);
            R(4) = sp + 8;
            R(12) = gm_u32(R(30));
            R(12) = gm_u32(R(12) + 8);
            VCALL(12, 0x800B3FD0u);
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, 1);
            }
        }
        R(3) = sp + 20;
        if (CMPS(R(29), 0) == 0) {
            R(4) = 0;
        } else {
            R(4) = R(30);
        }
        R(5) = R(28);
        BL(0x800B3FFCu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
        R(3) = sp + 20;
        R(4) = 0;
        BL(0x800B4008u, hle_GetResMatMisc__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb);
        gm_set_u32(sp + 12, R(3));
        if (CMPS(R(3), 0) != 0) {
            R(3) = sp + 12;
            R(4) = 1;
            BL(0x800B4020u, hle_SetLightSetIdx__Q34nw4r3g3d10ResMatMiscFi);
        }
        NV_R(28, R(28) + 1);
    }
}
/* 0x800B4050: SetSoftLight_Boss__8dGameComFRQ23m3d6bmdl_ci */
static void cf_SetSoftLight_Boss(GM_CTX) {
    I2_FN(0x800B4050u); R11_AT(96);
    const gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(28, R(4));
    BL(0x800B4070u, hle_fn_80168400);
    gm_set_u32(sp + 16, R(3));
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427AD8;
    BL(0x800B4084u, hle_fn_80164C50);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427AE0;
    BL(0x800B4094u, hle_fn_80164C50);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427AE8;
    BL(0x800B40A4u, hle_fn_80164C50);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427AF0;
    BL(0x800B40B4u, hle_fn_80164C50);
    NV_R(28, 0);
    NV_R(31, NW4R_G3D_SCNMDL_TYPE_NAME);
    for (;;) {
        R(3) = sp + 16;
        BL(0x800B414Cu, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(28), R(3)) >= 0) return;
        GM_LOOP();
        NV_R(30, gm_u32(R(27) + 4));
        NV_R(29, 0);
        if (CMPS(R(30), 0) != 0) {
            gm_set_u32(sp + 8, R(31));
            R(3) = R(30);
            R(4) = sp + 8;
            R(12) = gm_u32(R(30));
            R(12) = gm_u32(R(12) + 8);
            VCALL(12, 0x800B40F0u);
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, 1);
            }
        }
        R(3) = sp + 20;
        if (CMPS(R(29), 0) == 0) {
            R(4) = 0;
        } else {
            R(4) = R(30);
        }
        R(5) = R(28);
        BL(0x800B411Cu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
        R(3) = sp + 20;
        R(4) = 0;
        BL(0x800B4128u, hle_GetResMatMisc__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb);
        gm_set_u32(sp + 12, R(3));
        if (CMPS(R(3), 0) != 0) {
            R(3) = sp + 12;
            R(4) = 5;
            BL(0x800B4140u, hle_SetLightSetIdx__Q34nw4r3g3d10ResMatMiscFi);
        }
        NV_R(28, R(28) + 1);
    }
}
/* 0x800B4170: SetSoftLight_Enemy__8dGameComFRQ23m3d6bmdl_ci */
static void cf_SetSoftLight_Enemy(GM_CTX) {
    I2_FN(0x800B4170u); R11_AT(96);
    const gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(28, R(4));
    BL(0x800B4190u, hle_fn_80168400);
    gm_set_u32(sp + 16, R(3));
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427AF8;
    BL(0x800B41A4u, hle_fn_80164C50);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427B00;
    BL(0x800B41B4u, hle_fn_80164C50);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427B08;
    BL(0x800B41C4u, hle_fn_80164C50);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427B10;
    BL(0x800B41D4u, hle_fn_80164C50);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427B18;
    BL(0x800B41E4u, hle_fn_80164C50);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427B20;
    BL(0x800B41F4u, hle_fn_80164C50);
    NV_R(28, 0);
    NV_R(31, NW4R_G3D_SCNMDL_TYPE_NAME);
    for (;;) {
        R(3) = sp + 16;
        BL(0x800B428Cu, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(28), R(3)) >= 0) return;
        GM_LOOP();
        NV_R(30, gm_u32(R(27) + 4));
        NV_R(29, 0);
        if (CMPS(R(30), 0) != 0) {
            gm_set_u32(sp + 8, R(31));
            R(3) = R(30);
            R(4) = sp + 8;
            R(12) = gm_u32(R(30));
            R(12) = gm_u32(R(12) + 8);
            VCALL(12, 0x800B4230u);
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, 1);
            }
        }
        R(3) = sp + 20;
        if (CMPS(R(29), 0) == 0) {
            R(4) = 0;
        } else {
            R(4) = R(30);
        }
        R(5) = R(28);
        BL(0x800B425Cu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
        R(3) = sp + 20;
        R(4) = 0;
        BL(0x800B4268u, hle_GetResMatMisc__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb);
        gm_set_u32(sp + 12, R(3));
        if (CMPS(R(3), 0) != 0) {
            R(3) = sp + 12;
            R(4) = 4;
            BL(0x800B4280u, hle_SetLightSetIdx__Q34nw4r3g3d10ResMatMiscFi);
        }
        NV_R(28, R(28) + 1);
    }
}
/* 0x800B42B0: SetSoftLight_MapObj__8dGameComFRQ23m3d6bmdl_ci */
static void cf_SetSoftLight_MapObj(GM_CTX) {
    I2_FN(0x800B42B0u); R11_AT(96);
    const gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(28, R(4));
    BL(0x800B42D0u, hle_fn_80168400);
    gm_set_u32(sp + 16, R(3));
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427B28;
    BL(0x800B42E4u, hle_fn_80164C50);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427B30;
    BL(0x800B42F4u, hle_fn_80164C50);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427B38;
    BL(0x800B4304u, hle_fn_80164C50);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427B40;
    BL(0x800B4314u, hle_fn_80164C50);
    NV_R(28, 0);
    NV_R(31, NW4R_G3D_SCNMDL_TYPE_NAME);
    for (;;) {
        R(3) = sp + 16;
        BL(0x800B43ACu, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(28), R(3)) >= 0) return;
        GM_LOOP();
        NV_R(30, gm_u32(R(27) + 4));
        NV_R(29, 0);
        if (CMPS(R(30), 0) != 0) {
            gm_set_u32(sp + 8, R(31));
            R(3) = R(30);
            R(4) = sp + 8;
            R(12) = gm_u32(R(30));
            R(12) = gm_u32(R(12) + 8);
            VCALL(12, 0x800B4350u);
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, 1);
            }
        }
        R(3) = sp + 20;
        if (CMPS(R(29), 0) == 0) {
            R(4) = 0;
        } else {
            R(4) = R(30);
        }
        R(5) = R(28);
        BL(0x800B437Cu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
        R(3) = sp + 20;
        R(4) = 0;
        BL(0x800B4388u, hle_GetResMatMisc__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb);
        gm_set_u32(sp + 12, R(3));
        if (CMPS(R(3), 0) != 0) {
            R(3) = sp + 12;
            R(4) = 2;
            BL(0x800B43A0u, hle_SetLightSetIdx__Q34nw4r3g3d10ResMatMiscFi);
        }
        NV_R(28, R(28) + 1);
    }
}
/* 0x800B43D0: SetupTextures_Item__FPQ23m3d5mdl_ci */
static void cf_SetupTextures_Item(GM_CTX) {
    I2_FN(0x800B43D0u); R11_AT(96);
    const gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(28, R(4));
    BL(0x800B43F0u, hle_fn_80168400);
    gm_set_u32(sp + 16, R(3));
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427B48;
    BL(0x800B4404u, hle_fn_80164C50);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = D_80427B50;
    BL(0x800B4414u, hle_fn_80164C50);
    NV_R(28, 0);
    NV_R(31, NW4R_G3D_SCNMDL_TYPE_NAME);
    for (;;) {
        R(3) = sp + 16;
        BL(0x800B44ACu, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(28), R(3)) >= 0) return;
        GM_LOOP();
        NV_R(30, gm_u32(R(27) + 4));
        NV_R(29, 0);
        if (CMPS(R(30), 0) != 0) {
            gm_set_u32(sp + 8, R(31));
            R(3) = R(30);
            R(4) = sp + 8;
            R(12) = gm_u32(R(30));
            R(12) = gm_u32(R(12) + 8);
            VCALL(12, 0x800B4450u);
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, 1);
            }
        }
        R(3) = sp + 20;
        if (CMPS(R(29), 0) == 0) {
            R(4) = 0;
        } else {
            R(4) = R(30);
        }
        R(5) = R(28);
        BL(0x800B447Cu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
        R(3) = sp + 20;
        R(4) = 0;
        BL(0x800B4488u, hle_GetResMatMisc__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb);
        gm_set_u32(sp + 12, R(3));
        if (CMPS(R(3), 0) != 0) {
            R(3) = sp + 12;
            R(4) = 3;
            BL(0x800B44A0u, hle_SetLightSetIdx__Q34nw4r3g3d10ResMatMiscFi);
        }
        NV_R(28, R(28) + 1);
    }
}
/* 0x800B44D0: SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib */
static void cf_SelectCursorSetup(GM_CTX) {
    I2_FN(0x800B44D0u);
    R(6) = R(5);
    NV_R(30, R(4));
    R(5) = R(30);
    NV_R(29, R(3));
    R(4) = R(29);
    NV_R(31, gm_u32(SELECTCURSORPOINTER));
    R(3) = R(31);
    BL(0x800B4508u, hle_fn_8010C7F0);
    R(3) = R(31);
    R(4) = R(29);
    R(5) = R(30);
    BL(0x800B4518u, hle_fn_8010C9A0);
}
/* 0x800B4540: (by use) EASY_PAIRING (profile 697), if it is open: the remotes' pairing stopped, its flag + 634
   cleared */
static void cf_easyPairing_close(GM_CTX) {
    I2_FN(0x800B4540u);
    R(3) = 697;
    R(4) = 0;
    BL(0x800B455Cu, hle_fn_8006C500);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(0) = gm_u8(R(3) + 633), 0) != 0 && CMPS(R(0) = gm_u8(R(3) + 634), 0) != 0) {
        BL(0x800B4584u, fn_801DFAD0);
        R(0) = 0;
        gm_set_u8(R(31) + 634, R(0));
    }
}
/* 0x800B45A0: (by use) EASY_PAIRING, if it is open: + 635 set */
static void cf_easyPairing_req(GM_CTX) {
    I2_FN(0x800B45A0u);
    R(3) = 697;
    R(4) = 0;
    BL(0x800B45B8u, hle_fn_8006C500);
    if (CMPS(R(3), 0) != 0 && CMPS(R(0) = gm_u8(R(3) + 633), 0) != 0 && CMPS(R(0) = gm_u8(R(3) + 634), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 635, R(0));
    }
}
/* 0x800B45F0: (by use) GetLanguageHBM */
static void cf_languageHBM_b(GM_CTX) {
    hle_fn_800B4600(ctx, base);   /* cf_languageHBM_c */
}
/* 0x800B4600: (by use) GetLanguageHBM */
static void cf_languageHBM_c(GM_CTX) {
    hle_GetLanguageHBM__8dGameComFv(ctx, base);
}
/* 0x800B4610: GetLanguageHBM__8dGameComFv */
static void cf_GetLanguageHBM(GM_CTX) {
    I2_FN(0x800B4610u);
    BL(0x800B4620u, SCGetLanguage_801DD320);
    if (CMPU(R(0) = R(3) & 0xFFu, 3) != 0 && CMPU(R(0), 4) != 0) {
        R(3) = 1;
    }
}
/* 0x800B4650: AreaLanguageFolder__8dGameComFPCcPc */
static void cf_AreaLanguageFolder(GM_CTX) {
    I2_FN(0x800B4650u);
    R(5) = 100;
    NV_R(31, R(4));
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x800B467Cu, memset_800046B4);
    R(3) = R(31);
    R(4) = D_80427B58;
    R(5) = 99;
    BL(0x800B468Cu, strncat_802E1A68);
    BL(0x800B4690u, hle_fn_800B4600);   /* cf_languageHBM_c */
    if (CMPS(R(0) = R(3) & 0xFFu, 3) == 0) {
        R(3) = R(31);
        R(4) = D_80427B68;
        R(5) = 99;
        BL(0x800B46C8u, strncat_802E1A68);
    } else if (CMPS(R(0), 4) == 0) {
        R(3) = R(31);
        R(4) = D_80427B70;
        R(5) = 99;
        BL(0x800B46DCu, strncat_802E1A68);
    } else {
        R(3) = R(31);
        R(4) = D_80427B60;
        R(5) = 99;
        BL(0x800B46B4u, strncat_802E1A68);
    }
    R(3) = R(31);
    R(4) = R(30);
    R(5) = 99;
    BL(0x800B46ECu, strncat_802E1A68);
}
/* 0x800B4710: PlayerEnterCheck__8dGameComFi */
static void cf_PlayerEnterCheck(GM_CTX) {
    R(4) = gm_u32(DINFO_C_M_INSTANCE);
    R(0) = R(3) << 2;
    R(3) = R(4) + R(0);
    R(3) = gm_u32(R(3) + 900);
    R(0) = R(3) - 3;
    R(0) = cntlzw(R(0));
    R(3) = R(0) >> 5;
}
/* 0x800B4730: Player1upColor__8dGameComFP12LytTextBox_ci */
static void cf_Player1upColor(GM_CTX) {
    I2_FN(0x800B4730u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(D_80429F4E);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) == 0) {
        R(10) = GM_HA(D_80358A78);
        R(11) = 255;
        R(9) = D_80358A78;
        R(7) = 210;
        R(8) = 50;
        R(6) = 0;
        R(5) = 240;
        R(3) = 100;
        R(0) = 1;
        gm_set_u8(D_80358A78, R(11));
        gm_set_u8(D_80358A78 + 1, R(11));
        gm_set_u8(D_80358A78 + 2, R(8));
        gm_set_u8(D_80358A78 + 3, R(11));
        gm_set_u8(D_80358A78 + 4, R(7));
        gm_set_u8(D_80358A78 + 5, R(11));
        gm_set_u8(D_80358A78 + 6, R(6));
        gm_set_u8(D_80358A78 + 7, R(11));
        gm_set_u8(D_80358A78 + 8, R(7));
        gm_set_u8(D_80358A78 + 9, R(5));
        gm_set_u8(D_80358A78 + 10, R(11));
        gm_set_u8(D_80358A78 + 11, R(11));
        gm_set_u8(D_80358A78 + 12, R(11));
        gm_set_u8(D_80358A78 + 13, R(11));
        gm_set_u8(D_80358A78 + 14, R(3));
        gm_set_u8(D_80358A78 + 15, R(11));
        gm_set_u8(D_80358A78 + 16, R(11));
        gm_set_u8(D_80358A78 + 17, R(11));
        gm_set_u8(D_80358A78 + 18, R(11));
        gm_set_u8(D_80358A78 + 19, R(11));
        gm_set_u8(D_80429F4E, R(0));
    }
    R(0) = gm_u8(D_80429F4F);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) == 0) {
        NV_R(29, GM_HA(D_80358A8C));
        NV_R(28, 230);
        R(12) = D_80358A8C;
        R(11) = 255;
        NV_R(30, 0);
        R(3) = 190;
        R(10) = 25;
        R(9) = 125;
        R(8) = 10;
        R(7) = 30;
        R(6) = 45;
        R(5) = 240;
        R(0) = 1;
        gm_set_u8(D_80358A8C, R(28));
        gm_set_u8(D_80358A8C + 1, R(30));
        gm_set_u8(D_80358A8C + 2, R(30));
        gm_set_u8(D_80358A8C + 3, R(11));
        gm_set_u8(D_80358A8C + 4, R(10));
        gm_set_u8(D_80358A8C + 5, R(9));
        gm_set_u8(D_80358A8C + 6, R(8));
        gm_set_u8(D_80358A8C + 7, R(11));
        gm_set_u8(D_80358A8C + 8, R(7));
        gm_set_u8(D_80358A8C + 9, R(6));
        gm_set_u8(D_80358A8C + 10, R(5));
        gm_set_u8(D_80358A8C + 11, R(11));
        gm_set_u8(D_80358A8C + 12, R(11));
        gm_set_u8(D_80358A8C + 13, R(3));
        gm_set_u8(D_80358A8C + 14, R(30));
        gm_set_u8(D_80358A8C + 15, R(11));
        gm_set_u8(D_80358A8C + 16, R(11));
        gm_set_u8(D_80358A8C + 17, R(3));
        gm_set_u8(D_80358A8C + 18, R(11));
        gm_set_u8(D_80358A8C + 19, R(11));
        gm_set_u8(D_80429F4F, R(0));
    }
    NV_R(28, R(4) << 2);
    R(5) = D_80358A78;
    R(3) = R(31);
    R(0) = gm_u32(R(5) + R(28));
    R(5) = sp + 12;
    gm_set_u32(sp + 12, R(0));
    R(4) = 0;
    R(12) = gm_u32(R(31));
    R(12) = gm_u32(R(12) + 40);
    VCALL(12, 0x800B4898u);
    R(3) = R(31);
    R(4) = D_80358A8C;
    R(5) = sp + 8;
    R(0) = gm_u32(R(4) + R(28));
    R(4) = 2;
    gm_set_u32(sp + 8, R(0));
    R(12) = gm_u32(R(31));
    R(12) = gm_u32(R(12) + 40);
    VCALL(12, 0x800B48C4u);
}
/* 0x800B48F0: (by use) the stage's child + 4584: open it (+ 729), + 736 */
static void cf_disp_openB(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4584), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 729, R(0));
        gm_set_u8(R(3) + 736, R(0));
    }
}
/* 0x800B4920: (by use) the stage's child + 4584: open it in mode 0 */
static void cf_disp_open0(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(4) = gm_u32(R(3) + 4584), 0) != 0) {
        R(3) = 1;
        gm_set_u8(R(4) + 729, R(3));
        R(0) = 0;
        gm_set_u8(R(4) + 730, R(3));
        gm_set_u32(R(4) + 704, R(0));
    }
}
/* 0x800B4950: (by use) the stage's child + 4584: open it in mode 1 */
static void cf_disp_open1(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4584), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 729, R(0));
        gm_set_u8(R(3) + 730, R(0));
        gm_set_u32(R(3) + 704, R(0));
    }
}
/* 0x800B4980: (by use) the stage's child + 4584: is it open */
static void cf_disp_isOpen(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) == 0 || CMPS(R(3) = gm_u32(R(3) + 4584), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u8(R(3) + 729);
    }
}
/* 0x800B49B0: (by use) the stage's child + 4584: request + 738 */
static void cf_disp_req738(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4584), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 738, R(0));
    }
}
/* 0x800B49E0: (by use) the stage's child + 4584: request + 739 */
static void cf_disp_req739(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4584), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 739, R(0));
    }
}
/* 0x800B4A10: (by use) the stage's child + 4584: request + 740 */
static void cf_disp_req740(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4584), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 740, R(0));
    }
}
/* 0x800B4A40: (by use) the stage's child + 4588: open it (+ 889), + 892 */
static void cf_win_openB(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4588), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 889, R(0));
        gm_set_u8(R(3) + 892, R(0));
    }
}
/* 0x800B4A70: (by use) the stage's child + 4588: open it in mode 0 */
static void cf_win_open0(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(4) = gm_u32(R(3) + 4588), 0) != 0) {
        R(3) = 1;
        gm_set_u8(R(4) + 889, R(3));
        R(0) = 0;
        gm_set_u8(R(4) + 890, R(3));
        gm_set_u32(R(4) + 852, R(0));
    }
}
/* 0x800B4AA0: (by use) the stage's child + 4588: open it in mode 1 */
static void cf_win_open1(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4588), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 889, R(0));
        gm_set_u8(R(3) + 890, R(0));
        gm_set_u32(R(3) + 852, R(0));
    }
}
/* 0x800B4AD0: (by use) the stage's child + 4588: open it in mode 2 with the seven words at r3 */
static void cf_win_open2(GM_CTX) {
    if (CMPS(R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0
        && CMPS(R(6) = gm_u32(R(4) + 4588), 0) != 0
        && CMPS(R(3), 0) != 0) {
        R(5) = 1;
        gm_set_u8(R(6) + 889, R(5));
        R(4) = 2;
        R(0) = gm_u32(R(3));
        gm_set_u8(R(6) + 890, R(5));
        R(5) = gm_u32(R(3) + 4);
        gm_set_u32(R(6) + 852, R(4));
        R(4) = gm_u32(R(3) + 8);
        gm_set_u32(R(6) + 856, R(0));
        R(0) = gm_u32(R(3) + 12);
        gm_set_u32(R(6) + 860, R(5));
        R(5) = gm_u32(R(3) + 16);
        gm_set_u32(R(6) + 864, R(4));
        R(4) = gm_u32(R(3) + 20);
        gm_set_u32(R(6) + 868, R(0));
        R(0) = gm_u32(R(3) + 24);
        gm_set_u32(R(6) + 872, R(5));
        gm_set_u32(R(6) + 876, R(4));
        gm_set_u32(R(6) + 880, R(0));
    }
}
/* 0x800B4B40: (by use) the stage's child + 4588: is it open */
static void cf_win_isOpen(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) == 0 || CMPS(R(3) = gm_u32(R(3) + 4588), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u8(R(3) + 889);
    }
}
/* 0x800B4B70: (by use) the stage's child + 4588: request + 895 */
static void cf_win_req895(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4588), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 895, R(0));
    }
}
/* 0x800B4BA0: (by use) the stage's child + 4588: request + 896 */
static void cf_win_req896(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4588), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 896, R(0));
    }
}
/* 0x800B4BD0: (by use) the stage's child + 4588: request + 898 */
static void cf_win_req898(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4588), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 898, R(0));
    }
}
/* 0x800B4C00: (by use) the stage's child + 4588: request + 897 */
static void cf_win_req897(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4588), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 897, R(0));
    }
}
/* 0x800B4C30: (by use) the stage's child + 4588: open it in mode 4, its value r3 */
static void cf_win_open4(GM_CTX) {
    if (CMPS(R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(5) = gm_u32(R(4) + 4588), 0) != 0) {
        R(4) = 1;
        gm_set_u8(R(5) + 889, R(4));
        R(0) = 4;
        gm_set_u8(R(5) + 890, R(4));
        gm_set_u32(R(5) + 852, R(0));
        gm_set_u32(R(5) + 848, R(3));
    }
}
/* 0x800B4C70: (by use) the stage's child + 4588: its value r3, + 894 */
static void cf_win_setValue(GM_CTX) {
    if (CMPS(R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(4) = gm_u32(R(4) + 4588), 0) != 0) {
        gm_set_u32(R(4) + 848, R(3));
        R(0) = 1;
        gm_set_u8(R(4) + 894, R(0));
    }
}
/* 0x800B4CA0: (by use) the stage's child + 4588: where its pane (+ 712) is, for an effect */
static void cf_win_effectPos(GM_CTX) {
    I2_FN(0x800B4CA0u);
    const gptr sp = gm_frame_sp;
    if (CMPS(R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(4) = gm_u32(R(4) + 4588), 0) != 0) {
        NV_R(30, gm_u32(R(4) + 712));
        R(4) = 0;
        LFS(0, F_0_C57C);
        R(5) = gm_u32(R(30) + 144);
        gm_set_u32(sp + 20, R(5));
        R(0) = gm_u32(R(30) + 160);
        gm_set_u32(sp + 36, R(0));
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
        LFS(1, sp + 20);
        gm_set_u32(sp + 8, R(31));
        gm_set_u32(sp + 12, R(12));
        gm_set_u32(sp + 16, R(11));
        gm_set_u32(sp + 24, R(10));
        gm_set_u32(sp + 28, R(9));
        gm_set_u32(sp + 32, R(8));
        gm_set_u32(sp + 40, R(7));
        gm_set_u32(sp + 44, R(6));
        gm_set_u32(sp + 48, R(5));
        gm_set_u32(sp + 52, R(0));
        STFS(R(3), 1);
        STFS(R(3) + 4, 2);
        STFS(R(3) + 8, 0);
        BL(0x800B4D50u, hle_GetPosForLayoutEffect__FP7Point3db);
    }
}
/* 0x800B4D70: (by use) the stage's child + 4596: show message 1 - 20 */
static void cf_msg_open(GM_CTX) {
    if (CMPS(R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0
        && CMPS(R(4) = gm_u32(R(4) + 4596), 0) != 0
        && CMPU(R(0) = R(3) - 1, 19) <= 0) {
        R(0) = 1;
        gm_set_u8(R(4) + 597, R(0));
        gm_set_u8(R(4) + 598, R(0));
        gm_set_u32(R(4) + 604, R(3));
    }
}
/* 0x800B4DB0: (by use) the stage's child + 4596: close it if it is open */
static void cf_msg_close(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0
        && CMPS(R(3) = gm_u32(R(3) + 4596), 0) != 0
        && CMPS(R(0) = gm_u8(R(3) + 597), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 599, R(0));
    }
}
/* 0x800B4DE0: isNowCourseClear__8dGameComFv */
static void cf_isNowCourseClear(GM_CTX) {
    I2_FN(0x800B4DE0u);
    if (CMPS(R(0) = gm_u32(DSCSTAGE_C_M_MINIGAME), 0) != 0
        || (R(3) = DINFO_C_M_STARTGAMEINFO, CMPU(R(30) = gm_u8(DINFO_C_M_STARTGAMEINFO + 13), 40) == 0)
        || CMPU(R(0) = gm_u16(D_80428732), 5) != 0) {
        R(3) = 1;
    } else {
        R(0) = gm_u32(DINFO_C_MGAMEFLAG);
        NV_R(31, gm_u8(DINFO_C_M_STARTGAMEINFO + 12));
        if (CMPS(R(0) = R(0) & 0x10u, 0) == 0) {
            R(3) = gm_u32(DSAVEMNG_C_M_INSTANCE);
            R(4) = -1;
            BL(0x800B4E4Cu, hle_getSaveGame__10dSaveMng_cFSc);
            R(4) = R(31);
            R(5) = R(30);
            R(6) = 48;
            BL(0x800B4E5Cu, hle_CheckLevelCondition__9SaveBlockFiii);
        } else {
            R(3) = 1;
        }
    }
}
/* 0x800B4E80: (by use) whether a world is cleared (World 9: all eight courses) */
static void cf_isWorldComplete(GM_CTX) {
    I2_FN(0x800B4E80u);
    NV_R(29, R(3));
    if (CMPU(R(3), 8) <= 0) {
        R(3) = gm_u32(DSAVEMNG_C_M_INSTANCE);
        R(4) = (uint32_t)(int8_t)R(4);
        BL(0x800B4EB8u, hle_getSaveGame__10dSaveMng_cFSc);
        NV_R(31, R(3));
        if (CMPS(R(29), 8) != 0) {
            R(0) = R(29) << 2;
            R(4) = D_802F0B0C;
            R(3) = R(29);
            R(4) = gm_u32(R(4) + R(0));
            BL(0x800B4F18u, hle_IsCourseClear__6dWmLibFii);
        } else {
            NV_R(30, 0);
            for (;;) {
                R(3) = R(31);
                R(4) = R(29);
                R(5) = R(30);
                R(6) = 48;
                BL(0x800B4EDCu, hle_CheckLevelCondition__9SaveBlockFiii);
                if (CMPS(R(3), 0) == 0) break;
                if (CMPS(R(30) = R(30) + 1, 7) > 0) {
                    R(3) = 1;
                    return;
                }
                GM_LOOP();
            }
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x800B4F40: (by use) table lookup: world (0 - 8), index (0 - 11); 42 for none */
static void cf_worldCourseId(GM_CTX) {
    if (CMPU(R(3), 8) <= 0) {
        if (CMPU(R(4), 11) > 0) {
            R(3) = 42;
        } else {
            R(0) = R(3) * 48;
            R(3) = R(4) << 2;
            R(5) = D_802F0B30;
            R(0) = R(5) + R(0);
            R(3) = gm_u32(R(3) + R(0));
        }
    } else {
        R(3) = 42;
    }
}
/* 0x800B4F80: (by use) the stage's child + 4592: + 2686 set */
static void cf_child4592_req(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4592), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 2686, R(0));
    }
}
/* 0x800B4FB0: setMultiCourseClear__8dGameComFi */
static void cf_setMultiCourseClear(GM_CTX) {
    R(5) = gm_u32(DINFO_C_MGAMEFLAG);
    if (CMPS(R(0) = R(5) & 0x10u, 0) != 0) {
        R(6) = gm_u32(DINFO_C_M_INSTANCE);
        R(0) = gm_u32(R(6) + INFO_COURSE_SELECT_PAGE_NUM);
        R(7) = gm_u32(R(6) + INFO_COURSE_SELECT_INDEX_IN_PAGE);
        if (CMPS(R(0), 0) < 0) {
            R(0) = 0;
        }
        if (CMPS(R(0), 11) >= 0) {
            R(0) = 10;
        }
        if (CMPS(R(7), 0) < 0) {
            R(7) = 0;
        }
        if (CMPS(R(7), 10) >= 0) {
            R(7) = 9;
        }
        R(4) = R(0) * 10;
        R(7) = R(7) + R(4);
        if (CMPS(R(0) = R(5) & 0x40u, 0) == 0) {
            R(0) = R(7) << 3;
            R(4) = R(6) + R(0);
            R(0) = gm_u32(R(4) + 1908);
            if (CMPS(R(3), R(0)) > 0) {
                gm_set_u32(R(4) + 1908, R(3));
            }
        } else {
            R(0) = R(7) << 3;
            R(4) = R(6) + R(0);
            R(0) = gm_u32(R(4) + 1028);
            if (CMPS(R(3), R(0)) > 0) {
                gm_set_u32(R(4) + 1028, R(3));
            }
        }
    }
}
/* 0x800B5040: (by use) multiplayer: the selected course's state in dInfo_c, 1 -> 0 and 3 -> 2 (coin battle's table
   or the free mode's) */
static void cf_freeModeCountDown(GM_CTX) {
    R(4) = gm_u32(DINFO_C_MGAMEFLAG);
    if (CMPS(R(0) = R(4) & 0x10u, 0) != 0) {
        R(5) = gm_u32(DINFO_C_M_INSTANCE);
        R(0) = gm_u32(R(5) + INFO_COURSE_SELECT_PAGE_NUM);
        R(6) = gm_u32(R(5) + INFO_COURSE_SELECT_INDEX_IN_PAGE);
        if (CMPS(R(0), 0) < 0) {
            R(0) = 0;
        }
        if (CMPS(R(0), 11) >= 0) {
            R(0) = 10;
        }
        if (CMPS(R(6), 0) < 0) {
            R(6) = 0;
        }
        if (CMPS(R(6), 10) >= 0) {
            R(6) = 9;
        }
        R(3) = R(0) * 10;
        R(6) = R(6) + R(3);
        if (CMPS(R(0) = R(4) & 0x40u, 0) == 0) {
            R(0) = R(6) << 3;
            R(3) = R(5) + R(0);
            if (CMPS(R(4) = gm_u32(R(3) + 1908), 1) == 0 || CMPS(R(4), 3) == 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 1908, R(0));
            }
        } else {
            R(0) = R(6) << 3;
            R(3) = R(5) + R(0);
            if (CMPS(R(4) = gm_u32(R(3) + 1028), 1) == 0 || CMPS(R(4), 3) == 0) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 1028, R(0));
            }
        }
    }
}
/* 0x800B50F0: DispSizeScale__8dGameComFRQ34nw4r4math4VEC2 */
static void cf_DispSizeScale(GM_CTX) {
    I2_FN(0x800B50F0u);
    NV_R(31, R(3));
    BL(0x800B5108u, hle_GetAspectRatio__8dGameComFv);
    if (CMPU(R(0) = R(3) & 0xFFu, 1) != 0) {
        LFS(0, F_0_85);
        STFS(R(31), 0);
        STFS(R(31) + 4, 0);
    } else {
        LFS(0, F_1);
        STFS(R(31), 0);
        STFS(R(31) + 4, 0);
    }
}
/* 0x800B5150: (by use) the stage's child + 4604: + 633 set */
static void cf_child4604_req633(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4604), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 633, R(0));
    }
}
/* 0x800B5180: StaffCreditsAddCoin */
static void cf_StaffCreditsAddCoin(GM_CTX) {
    if (CMPS(R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(4) = gm_u32(R(4) + 4604), 0) != 0) {
        R(0) = R(3) << 2;
        R(4) = R(4) + R(0);
        R(3) = gm_u32(R(4) + 648);
        R(0) = R(3) + 1;
        gm_set_u32(R(4) + 648, R(0));
        if (CMPS(R(0), 999) >= 0) {
            R(0) = 999;
            gm_set_u32(R(4) + 648, R(0));
        }
    }
}
/* 0x800B51C0: (by use) the stage's child + 4604: + 638 set */
static void cf_child4604_req638(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4604), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 638, R(0));
    }
}
/* 0x800B51F0: (by use) the stage's child + 4604: + 639 set */
static void cf_child4604_req639(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4604), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 639, R(0));
    }
}
/* 0x800B5220: (by use) the stage's child + 4604: + 640 set */
static void cf_child4604_req640(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4604), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 640, R(0));
    }
}
/* 0x800B5250: (by use) the stage's child + 4608: + 585 set */
static void cf_child4608_req(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(3) = gm_u32(R(3) + 4608), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 585, R(0));
    }
}
/* 0x800B5280: (by use) the movie scene's child + 200: show message 1 - 3 */
static void cf_movieMsg_open(GM_CTX) {
    if (CMPS(R(4) = gm_u32(DSCMOVIE_C_M_INSTANCE), 0) != 0
        && CMPS(R(4) = gm_u32(R(4) + 200), 0) != 0
        && CMPU(R(0) = R(3) - 1, 2) <= 0) {
        R(0) = 1;
        gm_set_u8(R(4) + 601, R(0));
        gm_set_u8(R(4) + 602, R(0));
        gm_set_u32(R(4) + 608, R(3));
    }
}
/* 0x800B52C0: (by use) the movie scene's child + 200: close it if it is open */
static void cf_movieMsg_close(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSCMOVIE_C_M_INSTANCE), 0) != 0
        && CMPS(R(3) = gm_u32(R(3) + 200), 0) != 0
        && CMPS(R(0) = gm_u8(R(3) + 601), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 603, R(0));
    }
}
/* 0x800B52F0: _Z32CheckIfContinueShouldBeActivatedv */
static void cf_Z32CheckIfContinueShouldBeActivatedv(GM_CTX) {
    R(4) = 0x80350000u;
    LWZU(0, 4, R(4) + 20064);
    R(0) = R(0) << 2;
    R(0) = gm_u32(R(4) + R(0));
    R(3) = DAPYMNG_C_MREST;
    R(0) = R(0) << 2;
    if (CMPS(R(0) = gm_u32(R(3) + R(0)), 0) != 0) {
        R(0) = gm_u32(R(4) + 4);
        R(0) = R(0) << 2;
        R(0) = gm_u32(R(4) + R(0));
        R(0) = R(0) << 2;
        if (CMPS(R(0) = gm_u32(R(3) + R(0)), 0) != 0) {
            R(0) = gm_u32(R(4) + 8);
            R(0) = R(0) << 2;
            R(0) = gm_u32(R(4) + R(0));
            R(0) = R(0) << 2;
            if (CMPS(R(0) = gm_u32(R(3) + R(0)), 0) != 0) {
                R(0) = gm_u32(R(4) + 12);
                R(0) = R(0) << 2;
                R(0) = gm_u32(R(4) + R(0));
                R(0) = R(0) << 2;
                if (CMPS(R(0) = gm_u32(R(3) + R(0)), 0) != 0) {
                    R(3) = 0;
                } else {
                    R(3) = 1;
                }
            } else {
                R(3) = 1;
            }
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}
/* 0x800B53A0: _Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei */
static void cf_Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei(GM_CTX) {
    R(0) = gm_u32(DREMOCONMNG_C_M_INSTANCE);
    R(5) = R(3) << 2;
    R(3) = R(0) + R(5);
    R(3) = gm_u32(R(3) + 4);
    if (CMPS(R(0) = gm_u32(R(3) + 16), 0) != 0) {
        R(4) = 1536;
        R(3) = MPAD_G_CORE;
        R(3) = gm_u32(R(3) + R(5));
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        R(4) = 512;
        R(3) = MPAD_G_CORE;
        R(3) = gm_u32(R(3) + R(5));
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}
/* 0x800B5400: (by use) the save's world-complete flags set for every world that is cleared */
static void cf_saveWorldsComplete(GM_CTX) {
    I2_FN(0x800B5400u);
    NV_R(30, 1);
    NV_R(29, 0);
    R(3) = gm_u32(DSAVEMNG_C_M_INSTANCE);
    NV_R(31, R(3) + 32);
    for (;;) {
        R(4) = R(29);
        R(3) = 8;
        BL(0x800B5434u, hle_IsCourseClear__6dWmLibFii);
        if (CMPS(R(3), 0) == 0) {
            NV_R(30, 0);
            break;
        }
        if (CMPS(R(29) = R(29) + 1, 7) > 0) break;
        GM_LOOP();
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(31);
        R(4) = 8;
        BL(0x800B5464u, hle_fn_800CE680);
    }
    NV_R(29, 0);
    for (;;) {
        R(3) = R(29);
        R(4) = -1;
        BL(0x800B5474u, hle_fn_800B4E80);   /* cf_isWorldComplete */
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            R(4) = R(29);
            BL(0x800B5488u, hle_fn_800CE680);
        }
        if (CMPS(R(29) = R(29) + 1, 8) >= 0) return;
        GM_LOOP();
    }
}
/* 0x800B54C0: (by use) the bytes 0 .. n-1 in a random order */
static void cf_shuffleBytes(GM_CTX) {
    I2_FN(0x800B54C0u);
    cr_cmp_s(ctx, 1, (int32_t)R(4), 0);
    R(11) = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 5)) {
        R(6) = R(4) - 8;
        if (CMPS(R(4), 8) > 0) {
            R(7) = 0;
            if (!CR_BIT(ctx, 4) && (R(5) = GM_HA(0x7FFFFFFEu), R(0) = 0x7FFFFFFEu, CMPS(R(4), R(0)) <= 0)) {
                R(7) = 1;
            }
            if (CMPS(R(7), 0) != 0 && (R(0) = R(6) + 7, R(0) = R(0) >> 3, ctx->ctr = R(0), CMPS(R(6), 0) > 0)) {
                for (;;) {
                    gm_set_u8(R(3) + R(11), R(11));
                    R(10) = R(3) + R(11);
                    R(0) = R(11) + 1;
                    R(9) = R(11) + 2;
                    gm_set_u8(R(10) + 1, R(0));
                    R(8) = R(11) + 3;
                    R(7) = R(11) + 4;
                    R(6) = R(11) + 5;
                    gm_set_u8(R(10) + 2, R(9));
                    R(5) = R(11) + 6;
                    R(0) = R(11) + 7;
                    R(11) = R(11) + 8;
                    gm_set_u8(R(10) + 3, R(8));
                    gm_set_u8(R(10) + 4, R(7));
                    gm_set_u8(R(10) + 5, R(6));
                    gm_set_u8(R(10) + 6, R(5));
                    gm_set_u8(R(10) + 7, R(0));
                    if (--ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
        }
        R(0) = R(4) - R(11);
        R(3) = R(3) + R(11);
        ctx->ctr = R(0);
        if (CMPS(R(11), R(4)) < 0) {
            for (;;) {
                gm_set_u8(R(3), R(11));
                R(11) = R(11) + 1;
                R(3) = R(3) + 1;
                if (--ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    NV_R(29, 0);
    for (;;) {
        if (CMPS(R(29), R(31)) >= 0) return;
        GM_LOOP();
        R(3) = R(31);
        BL(0x800B55ACu, hle_rndInt__8dGameComFUl);
        R(4) = gm_u8(R(30));
        NV_R(29, R(29) + 1);
        R(0) = gm_u8(R(30) + R(3));
        gm_set_u8(R(30), R(0));
        gm_set_u8(R(30) + R(3), R(4));
    }
}
/* 0x800B55F0: someCheck__8dGameComFP7mVec3_cP11sRangeDataF */
static void cf_someCheck(GM_CTX) {
    I2_FN(0x800B55F0u);
    const gptr sp = gm_frame_sp;
    LFS(1, R(3));
    LFS(3, R(4));
    FS(4, F(1) + F(3));
    LFS(3, R(4) + 8);
    NV_R(31, R(4));
    LFS(2, R(3) + 4);
    LFS(0, R(4) + 4);
    FS(3, F(4) - F(3));
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    FS(2, F(2) + F(0));
    LFS(0, R(4) + 12);
    STFS(sp + 16, 3);
    FS(0, F(0) + F(2));
    STFS(sp + 20, 0);
    BL(0x800B563Cu, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
    LFS(3, sp + 16);
    LFS(2, F_2);
    FS(5, F(3) - F(1));
    LFS(0, R(31) + 8);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    FS(3, F(2) * F(0));
    LFS(0, R(31) + 12);
    LFS(6, R(3) + 60);
    FS(2, F(2) * F(0));
    LFS(4, sp + 20);
    FS(0, F(5) + F(3));
    LFS(1, F_0_C57C);
    FS(4, F(4) - F(6));
    STFS(sp + 24, 5);
    STFS(sp + 28, 4);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    if (F_LT(F(0), F(1)) || (LFS(0, R(3) + 64), F_GT(F(5), F(0)))) {
        R(3) = 1;
    } else {
        FS(0, F(4) - F(2));
        if (F_GT(F(0), F(1)) || (LFS(0, R(3) + 68), FNEG(0, 0), F_LT(F(4), F(0)))) {
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    }
}
/* 0x800B56E0: screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc */
static void cf_screenCullCheck(GM_CTX) {
    I2_FN(0x800B56E0u);
    const gptr sp = gm_frame_sp;
    LFS(1, R(3));
    LFS(0, R(4));
    NV_R(31, R(5));
    FS(1, F(1) + F(0));
    LFS(2, R(3) + 4);
    NV_R(30, R(4));
    LFS(0, R(4) + 4);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    FS(0, F(2) + F(0));
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    BL(0x800B5724u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(3) = R(3) + 0x90000u;
    LFS(0, R(31) + 8);
    LFS(4, R(3) + 40);
    LFS(2, F_1);
    FNEG(0, 0);
    LFS(3, R(4) + 64);
    FS(10, F(2) / F(4));
    LFS(9, F_0_5);
    LFS(2, GLOBALSCREENWIDTH);
    LFS(8, R(4) + 68);
    LFS(6, GLOBALSCREENHEIGHT);
    LFS(4, sp + 16);
    FS(7, F(9) * F(3));
    LFS(5, R(30) + 8);
    FS(12, F(10) * F(2));
    LFS(2, F_2);
    FS(13, F(10) * F(6));
    LFS(3, R(30) + 12);
    FS(11, F(1) + F(7));
    LFS(10, R(4) + 60);
    FS(6, F(4) - F(5));
    LFS(4, sp + 20);
    FS(1, F(2) * F(5));
    FS(5, F(4) + F(3));
    FS(4, F(2) * F(3));
    STFS(sp + 8, 1);
    FS(7, F(9) * F(12));
    FS(8, F(9) * F(8));
    STFS(sp + 16, 6);
    FS(2, F(9) * F(13));
    FS(11, F(11) - F(7));
    STFS(sp + 20, 5);
    FS(7, F(10) - F(8));
    STFS(sp + 12, 4);
    FS(3, F(6) - F(11));
    FS(2, F(7) + F(2));
    STFS(sp + 24, 3);
    FS(1, F(3) + F(1));
    FS(2, F(5) - F(2));
    STFS(sp + 28, 2);
    if (!F_LT(F(1), F(0))) {
        LFS(0, R(31) + 12);
        FS(0, F(12) + F(0));
        if (!F_GT(F(3), F(0))) {
            FS(1, F(2) - F(4));
            LFS(0, R(31));
            if (F_GT(F(1), F(0)) || (LFS(0, R(31) + 4), FS(0, F(13) + F(0)), FNEG(0, 0), F_LT(F(2), F(0)))) {
                R(3) = 1;
            } else {
                R(3) = 0;
            }
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}
/* 0x800B5840: the static init: the unit's static object, the random seed -1 */
static void cf_com_sinit(GM_CTX) {
    I2_FN(0x800B5840u);
    const gptr sp = gm_frame_sp;
    LFS(2, F_2160);
    R(6) = D_803155D8;
    LFS(1, F_NEG_30);
    LFS(0, F_NEG_478);
    R(0) = gm_u32(D_8042CF6C);
    R(4) = FN_800B58C0;
    gm_set_u32(D_803155D8 + 12, R(0));
    R(5) = D_80358A48;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(D_803155D8 + 24, 2);
    STFS(D_803155D8 + 28, 1);
    STFS(D_803155D8 + 32, 0);
    BL(0x800B5898u, __register_global_object_802DC780);
    R(0) = -1;
    gm_set_u32(RANDOMSEED, R(0));
    R(3) = gm_u32(D_8042CF84);
    gm_set_u32(D_80429F40, R(3));
}
/* 0x800BABB0: (by use) the chain link's model (wanwan_chainA) and its texture animation */
static void cf_chain_create(GM_CTX) {
    I2_FN(0x800BABB0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, STR_WANWAN_CHAINA);
    NV_R(29, R(4));
    R(4) = STR_WANWAN_CHAINA + 60;
    NV_R(28, R(3));
    R(5) = gm_u32(DVDCLASS);
    R(3) = R(5) + 4;
    R(5) = STR_WANWAN_CHAINA + 32;
    BL(0x800BABF0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(5) = gm_u32(R(28) + 100);
    R(4) = D_80427BA8;
    gm_set_u32(R(28), R(3));
    R(3) = R(28);
    R(0) = R(5) + 1;
    R(0) = (R(0) << 2) & 0x4u;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x800BAC10u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(31, R(3));
    R(5) = R(29);
    R(3) = R(28) + 4;
    R(4) = sp + 20;
    R(6) = 288;
    R(7) = 1;
    R(8) = 0;
    BL(0x800BAC34u, hle_fn_8016A3A0);
    R(3) = R(28);
    R(4) = STR_WANWAN_CHAINA + 80;
    BL(0x800BAC40u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 16, R(3));
    R(6) = R(29);
    R(4) = sp + 16;
    R(5) = sp + 12;
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 20;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 16, R(31));
    BL(0x800BAC68u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 16);
    R(3) = R(28) + 20;
    gm_set_u32(sp + 8, R(0));
    R(4) = R(28) + 4;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x800BAC88u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(28) + 4);
    R(3) = R(28) + 4;
    R(4) = R(28) + 20;
    R(12) = gm_u32(R(12) + 24);
    VCALL(12, 0x800BACA0u);
    R(3) = R(28) + 4;
    BL(0x800BACA8u, hle_sub_80064BD0);
}
/* 0x800BACD0: (by use) the chain link's matrix and scale */
static void cf_chain_calcMdl(GM_CTX) {
    I2_FN(0x800BACD0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + 128), 0) == 0) {
        LFS(0, R(3) + 76);
        R(4) = sp + 20;
        LFS(1, R(3) + 72);
        R(5) = 1;
        LFS(2, R(3) + 68);
        STFS(sp + 40, 2);
        STFS(sp + 44, 1);
        STFS(sp + 48, 0);
        R(0) = (uint32_t)(int32_t)gm_s16(R(3) + 92);
        gm_set_u16(sp + 20, R(0));
        R(0) = (uint32_t)(int32_t)gm_s16(R(3) + 94);
        gm_set_u16(sp + 22, R(0));
        R(0) = (uint32_t)(int32_t)gm_s16(R(3) + 96);
        R(3) = sp + 40;
        gm_set_u16(sp + 24, R(0));
        BL(0x800BAD30u, hle_fn_80064AF0);
        LFS(3, sp + 48);
        R(3) = sp + 56;
        LFS(2, sp + 44);
        LFS(1, sp + 40);
        BL(0x800BAD44u, PSMTXTrans_801C0BD0);
        R(0) = gm_u16(sp + 22);
        R(3) = sp + 56;
        gm_set_u16(sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x800BAD58u, hle_applyRotationY__4mMtxFPs);
        R(0) = gm_u16(sp + 24);
        R(3) = sp + 56;
        gm_set_u16(sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x800BAD6Cu, hle_applyRotationZ__4mMtxFPs);
        R(0) = gm_u16(sp + 20);
        R(3) = sp + 56;
        gm_set_u16(sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x800BAD80u, hle_applyRotationX__4mMtxFPs);
        R(3) = R(31) + 4;
        R(4) = sp + 56;
        BL(0x800BAD8Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        LFS(0, F_1_5);
        R(3) = R(31) + 4;
        STFS(sp + 28, 0);
        R(4) = sp + 28;
        STFS(sp + 32, 0);
        STFS(sp + 36, 0);
        BL(0x800BADA8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    }
}
/* 0x800BADC0: (by use) the chain link's colour and draw */
static void cf_chain_draw(GM_CTX) {
    I2_FN(0x800BADC0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + 128), 0) == 0) {
        R(3) = sp + 12;
        R(4) = R(31) + 4;
        R(5) = 0;
        R(6) = 2;
        BL(0x800BADF4u, fn_8000D5B0);
        R(0) = gm_u8(R(31) + 64);
        R(3) = R(31) + 4;
        gm_set_u8(sp + 15, R(0));
        R(6) = sp + 8;
        R(4) = 0;
        R(5) = 2;
        R(0) = gm_u32(sp + 12);
        R(7) = 0;
        gm_set_u32(sp + 8, R(0));
        BL(0x800BAE1Cu, hle_fn_80168880);
        R(12) = gm_u32(R(31) + 4);
        R(3) = R(31) + 4;
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x800BAE30u);
    }
}
/* 0x800BAE50: (by use) the chain link's texture animation, one frame (a tail call through its vtable) */
static void cf_chain_playAnm(GM_CTX) {
    LWZU(12, 3, R(3) + 20);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800BAE60: (by use) the chain link put between its two ends (+ 104, + 116): the angles and the middle */
static void cf_chain_between(GM_CTX) {
    I2_FN(0x800BAE60u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(2, R(3) + 124);
    LFS(0, R(3) + 112);
    LFS(1, R(3) + 116);
    FS(2, F(2) - F(0));
    LFS(0, R(3) + 104);
    LFS(3, R(3) + 120);
    FS(1, F(1) - F(0));
    LFS(0, R(3) + 108);
    STFS(sp + 16, 2);
    FS(0, F(3) - F(0));
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x800BAEB0u, hle_fn_801611C0);
    LFS(1, sp + 16);
    LFS(0, sp + 8);
    FS(1, F(1) * F(1));
    LFS(2, F_0_C6D0);
    FS(0, F(0) * F(0));
    gm_set_u16(R(31) + 94, R(3));
    FS(31, F(1) + F(0));
    if (!F_LE(F(31), F(2))) {
        FMR(1, 31);
        BL(0x800BAEE4u, hle_FrSqrt__Q24nw4r4mathFf);
        FS(2, F(31) * F(1));
    }
    LFS(0, sp + 12);
    FNEG(1, 0);
    BL(0x800BAEF4u, hle_fn_801611C0);
    LFS(3, R(31) + 104);
    R(0) = 0;
    LFS(2, R(31) + 116);
    LFS(1, R(31) + 108);
    LFS(0, R(31) + 120);
    FS(2, F(3) + F(2));
    LFS(3, F_0_5_C6D4);
    FS(1, F(1) + F(0));
    LFS(0, F_1436);
    FS(2, F(3) * F(2));
    gm_set_u16(R(31) + 92, R(3));
    FS(1, F(3) * F(1));
    gm_set_u16(R(31) + 96, R(0));
    STFS(R(31) + 68, 2);
    STFS(R(31) + 72, 1);
    STFS(R(31) + 76, 0);
}
/* 0x800BAF50: (by use) the broken chain link falling: gravity, the spin, gone (+ 128) below the screen */
static void cf_chain_fall(GM_CTX) {
    if (CMPS(R(0) = gm_u32(R(3) + 128), 0) == 0) {
        LFS(2, R(3) + 84);
        LFS(1, F_0_15);
        LFS(0, F_NEG_4_5);
        FS(1, F(2) - F(1));
        STFS(R(3) + 84, 1);
        if (F_LT(F(1), F(0))) {
            STFS(R(3) + 84, 0);
        }
        LFS(1, R(3) + 68);
        LFS(0, R(3) + 80);
        R(5) = (uint32_t)(int32_t)gm_s16(R(3) + 92);
        FS(3, F(1) + F(0));
        LFS(1, R(3) + 72);
        LFS(0, R(3) + 84);
        R(5) = R(5) + 2048;
        R(4) = (uint32_t)(int32_t)gm_s16(R(3) + 96);
        FS(2, F(1) + F(0));
        LFS(1, R(3) + 76);
        R(0) = R(4) + 1024;
        LFS(0, R(3) + 88);
        STFS(R(3) + 68, 3);
        FS(1, F(1) + F(0));
        LFS(0, F_32);
        STFS(R(3) + 72, 2);
        STFS(R(3) + 76, 1);
        gm_set_u16(R(3) + 92, R(5));
        gm_set_u16(R(3) + 96, R(0));
        R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        LFS(1, R(4) + 60);
        LFS(3, R(4) + 68);
        FS(1, F(1) - F(3));
        FS(0, F(1) - F(0));
        if (!F_LT(F(2), F(0))) {
            R(3) = 0;
        } else {
            R(0) = 1;
            gm_set_u32(R(3) + 128, R(0));
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}
/* 0x800BB010: (by use) the chain link thrown: random speeds */
static void cf_chain_break(GM_CTX) {
    I2_FN(0x800BB010u);
    LFS(1, F_1_5);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x800BB034u, hle_fn_800B2F10);   /* cf_rndF_max */
    LFS(0, F_0_25);
    R(0) = R(31) << 2;
    R(3) = D_8042C6E8;
    FS(2, F(0) + F(1));
    LFS(0, R(3) + R(0));
    LFS(1, F_2_C6F8);
    FS(0, F(0) * F(2));
    STFS(R(30) + 80, 0);
    BL(0x800BB058u, hle_fn_800B2F10);   /* cf_rndF_max */
    LFS(2, F_3);
    LFS(0, F_0_C6D0);
    FS(1, F(2) + F(1));
    STFS(R(30) + 88, 0);
    STFS(R(30) + 84, 1);
}
/* 0x800BBC90: the static init: the unit's static object, dInfo_c's static members */
static void cf_info_sinit(GM_CTX) {
    I2_FN(0x800BBC90u);
    const gptr sp = gm_frame_sp;
    LFS(2, F_2160_C700);
    R(6) = D_80315B68;
    LFS(1, F_NEG_30_C704);
    LFS(0, F_NEG_478_C708);
    R(0) = gm_u32(D_8042CF6C);
    R(4) = FN_800BBD10;
    gm_set_u32(D_80315B68 + 12, R(0));
    R(5) = D_80358D48;
    R(3) = 0;
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(D_80315B68 + 24, 2);
    STFS(D_80315B68 + 28, 1);
    STFS(D_80315B68 + 32, 0);
    BL(0x800BBCE8u, __register_global_object_802DC780);
    R(0) = gm_u32(D_8042CF84);
    gm_set_u32(D_80429F78, R(0));
    R(3) = D_80358D54;
    BL(0x800BBCFCu, hle_fn_800E3AB0);   /* cf_cyuukan_ct */
}
/* 0x800CFC60: void dNext_c::deleteInstance() */
static void cf_nx_deleteInstance(GM_CTX) {
    if (CMPS(R(3) = gm_u32(D_80429FC0), 0) != 0) {
        R(0) = 0;
        gm_set_u32(D_80429FC0, R(0));
        __dl__FPv_802B9280(ctx, base);
    }
}
/* 0x800D0100: void dNext_c::changeScene() */
static void cf_nx_changeScene(GM_CTX) {
    I2_FN(0x800D0100u);
    NV_R(31, R(3));
    R(4) = gm_u8(D_80429CF8);
    R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE);
    R(4) = R(4) | 0xFu;
    gm_set_u8(D_80429CF8, R(4));
    NV_R(28, gm_u32(DSCSTAGE_C_M_INSTANCE));
    NV_R(30, gm_u8(R(28) + 4620));
    if (CMPS(R(0), 4) != 0) {
        R(3) = gm_u32(R(3) + NX_FADER_TYPE);
        BL(0x800D0154u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
    } else {
        R(3) = 1;
        BL(0x800D0148u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
    }
    if (CMPS(R(0) = gm_u8(R(31) + NX_NEXT_GOTO_DATA_IS_LEVEL_EXIT), 0) == 0) {
        R(0) = gm_u8(R(31) + NX_NEXT_GOTO_DATA_DEST_FILE);
        R(3) = gm_u32(DCD_C_M_INSTANCE);
        R(0) = R(0) * 944;
        NV_R(29, R(3) + R(0));
        if (CMPS(R(0) = gm_u32(R(29) + 44), 0) == 0) {
            NV_R(29, 0);
        }
        R(4) = gm_u8(R(31) + NX_NEXT_GOTO_DATA_DEST_ID);
        R(3) = R(29);
        BL(0x800D01ACu, hle_getNextGotoByID__9dCourse_cFUc);
        R(4) = gm_u8(R(28) + 4622);
        NV_R(30, R(3));
        R(0) = gm_u8(R(31) + NX_NEXT_GOTO_DATA_DEST_FILE);
        if (CMPU(R(4), R(0)) == 0) {
            R(3) = gm_u8(R(3) + 13);
            R(0) = gm_u8(R(28) + 4623);
            if (CMPU(R(3), R(0)) == 0) {
                R(0) = 2;
                gm_set_u32(R(31) + NX_SCENE_CHANGE_TYPE, R(0));
            } else {
                R(0) = 1;
                gm_set_u32(R(31) + NX_SCENE_CHANGE_TYPE, R(0));
            }
        } else {
            R(0) = 0;
            gm_set_u32(R(31) + NX_SCENE_CHANGE_TYPE, R(0));
        }
        R(4) = gm_u8(R(30) + 13);
        R(3) = R(29);
        BL(0x800D01FCu, hle_fn_8008E5C0);
        R(3) = R(3) & 0xFFu;
        BL(0x800D0204u, hle_setMainBgmNo__6dAudioFi);
        R(4) = gm_u8(R(30) + 13);
        R(3) = R(29);
        BL(0x800D0210u, hle_fn_8008E5F0);
        NV_R(28, R(3) & 0xFFu);
        R(3) = R(3) & 0xFu;
        BL(0x800D021Cu, hle_setBgmMode__6dAudioFi);
        R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
        R(4) = (R(28) >> 4) & 0xFu;
        BL(0x800D0228u, FUN_8019d5b0__11SndSceneMgrFUc_8019D470);
        R(5) = gm_u8(R(31) + NX_NEXT_GOTO_DATA_DEST_FILE);
        R(0) = 1;
        R(4) = gm_u8(R(31) + NX_NEXT_GOTO_DATA_DEST_ID);
        R(3) = 5;
        gm_set_u8(R(31) + NX_SCENE_CHANGE_DONE, R(0));
        R(0) = 3;
        R(4) = RLWIMI(R(4), R(5), 8, 0xF00u);
        R(5) = 0;
        gm_set_u32(DSCSTAGE_C_M_EXITMODE, R(0));
        BL(0x800D0250u, hle_DoSceneChange__FUsUiUi);
    } else {
        R(0) = 0;
        gm_set_u32(DSCSTAGE_C_M_EXITMODE, R(0));
        R(4) = gm_u8(DSCWMAP_C_M_SCENENO);
        R(3) = R(30);
        R(5) = 0;
        BL(0x800D0178u, hle_setNextWorldScene__9dScWMap_cFUcUcUc);
    }
}
/* 0x800D0270: void dNext_c::execute() */
static void cf_nx_execute(GM_CTX) {
    if (CMPS(R(0) = gm_u8(DSCSTAGE_C_M_ISCOURSEOUT), 0) == 0
        && CMPS(R(0) = gm_u8(R(3) + NX_NEXT_DATA_SET), 0) != 0
        && CMPS(R(0) = gm_u8(R(3) + NX_START_SCENE_CHANGE), 0) != 0) {
        if (CMPS(R(0) = gm_u8(R(3) + NX_SCENE_CHANGE_DONE), 0) == 0) {
            if (CMPS(R(0) = gm_u32(DAPYMNG_C_MNUM), 1) <= 0
                || CMPS(R(4) = gm_u16(R(3) + NX_MULTIPLAYER_DELAY), 0) == 0) {
                hle_fn_800D0100(ctx, base);   /* dNext_c::changeScene */
            } else {
                R(0) = R(4) - 1;
                gm_set_u16(R(3) + NX_MULTIPLAYER_DELAY, R(0));
            }
        }
    }
}
/* 0x800D02D0: (by use) a list of (position, kind) -> state kept over area changes: the constructor (the instance
   0x80429FC8) */
static void cf_fl_setInstance(GM_CTX) {
    gm_set_u32(D_80429FC8, R(3));
}
/* 0x800D02E0: (by use) the position list's destructor */
static void cf_fl_dt(GM_CTX) {
    I2_FN(0x800D02E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0
        || (BL(0x800D0308u, hle_fn_800D0340), R(0) = 0, gm_set_u32(D_80429FC8, R(0)), CMPS(R(31), 0) <= 0)) {
        R(3) = R(30);
    } else {
        R(3) = R(30);
        BL(0x800D0320u, __dl__FPv_802B9280);
        R(3) = R(30);
    }
}
/* 0x800D0340: (by use) the position list: every entry deleted */
static void cf_fl_clear(GM_CTX) {
    I2_FN(0x800D0340u);
    NV_R(30, gm_u32(D_80429FD0));
    for (;;) {
        if (CMPS(R(30), 0) == 0) return;
        GM_LOOP();
        NV_R(31, gm_u32(R(30) + 8));
        NV_R(30, gm_u32(R(30) + 4));
        if (CMPS(R(31), 0) != 0) {
            R(4) = R(31);
            R(3) = D_80429FD0;
            BL(0x800D0378u, hle_fn_80160F60);
            R(3) = R(31);
            BL(0x800D0380u, __dl__FPv_802B9280);
        }
    }
}
/* 0x800D03A0: (by use) the position list: a new entry (position, kind, state from r6) */
static void cf_fl_add(GM_CTX) {
    I2_FN(0x800D03A0u); R11_AT(32);
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, R(7));
    R(3) = 36;
    BL(0x800D03CCu, __nw__FUl_802B9210);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(3), R(0));
        R(4) = R(31);
        gm_set_u32(R(3) + 4, R(0));
        gm_set_u32(R(3) + 8, R(3));
        R(3) = D_80429FD0;
        BL(0x800D03F4u, hle_fn_80160FE0);
    }
    if (CMPS(R(31), 0) != 0) {
        R(0) = 1;
        if (CMPS(R(29), 1) != 0) {
            if (CMPS(R(29), 2) != 0) {
                if (CMPS(R(29), 3) == 0) {
                    R(0) = 5;
                }
            } else {
                R(0) = 4;
            }
        } else {
            R(0) = 3;
        }
        LFS(0, R(27));
        STFS(R(31) + 12, 0);
        LFS(0, R(27) + 4);
        STFS(R(31) + 16, 0);
        LFS(0, R(27) + 8);
        STFS(R(31) + 20, 0);
        gm_set_u16(R(31) + 32, R(28));
        gm_set_u32(R(31) + 24, R(0));
        gm_set_u32(R(31) + 28, R(30));
    }
}
/* 0x800D0470: (by use) the position list: the entry at this position and kind set, or added */
static void cf_fl_set(GM_CTX) {
    R(9) = gm_u32(D_80429FD0);
    for (;;) {
        if (CMPS(R(9), 0) == 0) {
            hle_fn_800D03A0(ctx, base);   /* cf_fl_add */
            return;
        }
        GM_LOOP();
        R(8) = gm_u32(R(9) + 8);
        R(9) = gm_u32(R(9) + 4);
        R(0) = gm_u16(R(8) + 32);
        if (CMPU(R(5), R(0)) == 0
            && (LFS(1, R(8) + 12), LFS(0, R(4)), F_EQ(F(0), F(1)))
            && (LFS(1, R(8) + 16), LFS(0, R(4) + 4), F_EQ(F(0), F(1)))
            && (LFS(1, R(8) + 20), LFS(0, R(4) + 8), F_EQ(F(0), F(1)))) break;
    }
    if (CMPS(R(6), 1) != 0) {
        if (CMPS(R(6), 2) != 0) {
            if (CMPS(R(6), 3) != 0) {
                R(0) = 1;
                gm_set_u32(R(8) + 24, R(0));
            } else {
                R(0) = 5;
                gm_set_u32(R(8) + 24, R(0));
            }
        } else {
            R(0) = 4;
            gm_set_u32(R(8) + 24, R(0));
        }
    } else {
        R(0) = 3;
        gm_set_u32(R(8) + 24, R(0));
    }
}
/* 0x800D0520: (by use) the position list: the state of the entry at this position and kind, 0 for none */
static void cf_fl_get(GM_CTX) {
    R(6) = gm_u32(D_80429FD0);
    for (;;) {
        if (CMPS(R(6), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(6) + 8);
        R(6) = gm_u32(R(6) + 4);
        R(0) = gm_u16(R(3) + 32);
        if (CMPU(R(5), R(0)) == 0
            && (LFS(1, R(3) + 12), LFS(0, R(4)), F_EQ(F(0), F(1)))
            && (LFS(1, R(3) + 16), LFS(0, R(4) + 4), F_EQ(F(0), F(1)))
            && (LFS(1, R(3) + 20), LFS(0, R(4) + 8), F_EQ(F(0), F(1)))) {
            R(3) = gm_u32(R(3) + 24);
            return;
        }
    }
    R(3) = 0;
}
/* 0x800D0590: (by use) the position list at an area change: states 1 / 4 -> 2, 3 / 5 -> 0 */
static void cf_fl_areaChange(GM_CTX) {
    R(6) = gm_u32(D_80429FD0);
    R(0) = 0;
    R(3) = 2;
    for (;;) {
        if (CMPS(R(6), 0) == 0) return;
        GM_LOOP();
        R(4) = gm_u32(R(6) + 8);
        R(6) = gm_u32(R(6) + 4);
        if (CMPS(R(5) = gm_u32(R(4) + 24), 1) == 0 || CMPS(R(5), 4) == 0) {
            gm_set_u32(R(4) + 24, R(3));
        } else if (CMPS(R(5), 3) == 0 || CMPS(R(5), 5) == 0) {
            gm_set_u32(R(4) + 24, R(0));
        }
    }
}
/* 0x800D05F0: the static init: the position list's head */
static void cf_fl_sinit(GM_CTX) {
    R(3) = D_80429FD0;
    R(0) = 0;
    gm_set_u32(D_80429FD0, R(0));
    gm_set_u32(D_80429FD0 + 4, R(0));
}
/* 0x800DD950: dReplayPlay_c::dReplayPlay_c() */
static void cf_rp_ct(GM_CTX) {
    I2_FN(0x800DD950u);
    R(11) = D_803192C8;
    R(10) = VTBL_S_STATE_MGR_D_REPLAY_PLAY;
    R(8) = VTBL_SF_STATE_FCT_D_REPLAY_PLAY;
    R(7) = VTBL_SF_STATE_D_REPLAY_PLAY;
    NV_R(31, 0);
    R(9) = D_802FEAF8;
    R(12) = R(3) + 8;
    NV_R(30, R(4));
    gm_set_u32(R(3), R(11));
    R(5) = R(3) + 12;
    NV_R(29, R(3));
    R(4) = R(12);
    gm_set_u32(R(3) + 4, R(10));
    R(6) = SID_RP_START_WAIT;
    gm_set_u32(R(3) + 20, R(3));
    gm_set_u32(R(3) + 8, R(9));
    gm_set_u32(R(3) + 12, R(8));
    gm_set_u32(R(3) + 16, R(7));
    gm_set_u32(R(3) + 24, R(31));
    R(3) = R(3) + 28;
    BL(0x800DD9D4u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = R(29) + 64;
    R(4) = VTBL_SF_STATE_MGR_D_REPLAY_PLAY;
    gm_set_u32(R(29) + 4, R(4));
    BL(0x800DD9E8u, hle___ct__Q24dDvd8loader_cFv);
    LFS(2, F_0_CC78);
    R(3) = R(29);
    LFS(1, F_NEG_1);
    LFS(0, F_1_CC80);
    gm_set_u32(R(29) + 84, R(30));
    gm_set_u32(R(29) + 88, R(31));
    gm_set_u32(R(29) + 92, R(31));
    gm_set_u32(R(29) + 100, R(31));
    gm_set_u32(R(29) + 104, R(31));
    gm_set_u32(R(29) + 108, R(31));
    gm_set_u32(R(29) + 112, R(31));
    gm_set_u32(R(29) + 116, R(31));
    STFS(R(29) + 120, 2);
    STFS(R(29) + 124, 1);
    STFS(R(29) + 128, 2);
    STFS(R(29) + 132, 0);
    STFS(R(29) + 136, 2);
    STFS(R(29) + 140, 2);
    STFS(R(29) + 144, 2);
    STFS(R(29) + 148, 2);
    STFS(R(29) + 152, 2);
    gm_set_u16(R(29) + 156, R(31));
    gm_set_u16(R(29) + 168, R(31));
    gm_set_u16(R(29) + 170, R(31));
    gm_set_u32(R(29) + 236, R(31));
}
/* 0x800DDA70: sFState_c<dReplayPlay_c>::the destructor */
static void cf_rp_state_dt(GM_CTX) {
    I2_FN(0x800DDA70u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
    } else {
        BL(0x800DDA98u, __dl__FPv_802B9280);
        R(3) = R(31);
    }
}
/* 0x800DDAB0: sFStateFct_c<dReplayPlay_c>::the destructor */
static void cf_rp_stfct_dt(GM_CTX) {
    I2_FN(0x800DDAB0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
    } else {
        BL(0x800DDAD8u, __dl__FPv_802B9280);
        R(3) = R(31);
    }
}
/* 0x800DDAF0: sStateMgr_c<dReplayPlay_c>::the destructor */
static void cf_rp_stmgrb_dt(GM_CTX) {
    I2_FN(0x800DDAF0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        ADDIC(3, 3, 24);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x800DDB24u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x800DDB34u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x800DDB50: sFStateMgr_c<dReplayPlay_c>::the destructor */
static void cf_rp_stmgr_dt(GM_CTX) {
    I2_FN(0x800DDB50u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        if (!CR_BIT(ctx, 2) && (ADDIC(3, 3, 24), CMPS(R(3), 0) != 0)) {
            R(4) = 0;
            BL(0x800DDB88u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x800DDB98u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x800DDBC0: dReplayPlay_c::~dReplayPlay_c() */
static void cf_rp_dt(GM_CTX) {
    I2_FN(0x800DDBC0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        R(4) = D_803192C8;
        gm_set_u32(R(3), R(4));
        R(3) = R(3) + 64;
        BL(0x800DDBF8u, unload__12dDvdLoader_cFv_8008F310);
        R(3) = R(30) + 64;
        R(4) = -1;
        BL(0x800DDC04u, hle___dt__Q24dDvd8loader_cFv);
        ADDIC(0, 30, 4);
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2) && (ADDIC(3, 0, 24), CMPS(R(3), 0) != 0)) {
            R(4) = 0;
            BL(0x800DDC20u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x800DDC30u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x800DDC50: (by use) void dReplayPlay_c::execute(): what pauses the replay (the HOME Menu, a disc error, a wipe,
   a pause, a warning), then the state */
static void cf_rp_execute(GM_CTX) {
    I2_FN(0x800DDC50u);
    NV_R(31, R(3));
    BL(0x800DDC68u, GetInstance__Q24dHbm8Manage_cFv_80109340);
    if (CMPS(R(0) = gm_u32(R(3) + 464), 2) != 0) {
        R(0) = gm_u16(R(31) + 168);
        R(0) = R(0) & 0xFFDFu;
        CR0(ctx, R(0));
        gm_set_u16(R(31) + 168, R(0));
    } else {
        R(0) = gm_u16(R(31) + 168);
        R(0) = R(0) | 0x20u;
        gm_set_u16(R(31) + 168, R(0));
    }
    R(3) = gm_u32(DDVDERR_C_M_PINSTANCE);
    BL(0x800DDC98u, isErrorOccured__9dDvdErr_cFv_80107850);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u16(R(31) + 168);
        R(0) = R(0) & 0xFFBFu;
        CR0(ctx, R(0));
        gm_set_u16(R(31) + 168, R(0));
    } else {
        R(0) = gm_u16(R(31) + 168);
        R(0) = R(0) | 0x40u;
        gm_set_u16(R(31) + 168, R(0));
    }
    R(3) = gm_u32(SOMEWIPECLASS);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 16);
    VCALL(12, 0x800DDCD0u);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    if (CMPS(R(0) = R(0) >> 5, 0) == 0) {
        R(0) = gm_u16(R(31) + 168);
        R(0) = R(0) | 0x2u;
        gm_set_u16(R(31) + 168, R(0));
    } else {
        R(0) = gm_u16(R(31) + 168);
        R(0) = R(0) & 0xFFFDu;
        CR0(ctx, R(0));
        gm_set_u16(R(31) + 168, R(0));
    }
    R(3) = 1;
    BL(0x800DDD04u, hle_isGameStop__8dGameComFUl);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u16(R(31) + 168);
        R(0) = R(0) & 0xFFFBu;
        CR0(ctx, R(0));
        gm_set_u16(R(31) + 168, R(0));
    } else {
        R(0) = gm_u16(R(31) + 168);
        R(0) = R(0) | 0x4u;
        gm_set_u16(R(31) + 168, R(0));
    }
    R(3) = 4;
    BL(0x800DDD30u, hle_isGameStop__8dGameComFUl);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u16(R(31) + 168);
        R(0) = R(0) & 0xFEFFu;
        CR0(ctx, R(0));
        gm_set_u16(R(31) + 168, R(0));
    } else {
        R(0) = gm_u16(R(31) + 168);
        R(0) = R(0) | 0x100u;
        gm_set_u16(R(31) + 168, R(0));
    }
    R(3) = 2;
    BL(0x800DDD5Cu, hle_isGameStop__8dGameComFUl);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u16(R(31) + 168);
        R(0) = R(0) & 0xFFF7u;
        CR0(ctx, R(0));
        gm_set_u16(R(31) + 168, R(0));
    } else {
        R(0) = gm_u16(R(31) + 168);
        R(0) = R(0) | 0x8u;
        gm_set_u16(R(31) + 168, R(0));
    }
    R(0) = gm_u16(R(31) + 168);
    gm_set_u16(R(31) + 170, R(0));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + 4);
        R(3) = R(31) + 4;
        R(12) = gm_u32(R(12) + VT_SM_GET_STATE_ID);
        VCALL(12, 0x800DDDF8u);
        R(12) = gm_u32(R(3));
        R(4) = SID_RP_WAIT;
        R(12) = gm_u32(R(12) + 16);
        VCALL(12, 0x800DDE10u);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 4);
            R(3) = R(31) + 4;
            R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
            R(4) = SID_RP_PLAY;
            VCALL(12, 0x800DDE34u);
        }
    } else {
        R(12) = gm_u32(R(31) + 4);
        R(3) = R(31) + 4;
        R(12) = gm_u32(R(12) + VT_SM_GET_STATE_ID);
        VCALL(12, 0x800DDDA4u);
        R(12) = gm_u32(R(3));
        R(4) = SID_RP_PLAY;
        R(12) = gm_u32(R(12) + 16);
        VCALL(12, 0x800DDDBCu);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 4);
            R(3) = R(31) + 4;
            R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
            R(4) = SID_RP_WAIT;
            VCALL(12, 0x800DDDE0u);
        }
    }
    R(0) = 120;
    gm_set_u32(R(31) + 160, R(0));
    R(3) = R(31) + 4;
    R(12) = gm_u32(R(31) + 4);
    R(12) = gm_u32(R(12) + VT_SM_EXECUTE_STATE);
    VCALL(12, 0x800DDE50u);
}
/* 0x800DDE70: sFStateMgr_c<dReplayPlay_c>::getStateID() */
static void cf_rp_stmgr_getStateID(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800DDE80: sFStateMgr_c<dReplayPlay_c>::changeState() */
static void cf_rp_stmgr_changeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800DDE90: sFStateMgr_c<dReplayPlay_c>::executeState() */
static void cf_rp_stmgr_executeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800DDEA0: (by use) bool dReplayPlay_c: the replay file requested from the disc */
static void cf_rp_load(GM_CTX) {
    I2_FN(0x800DDEA0u);
    R(6) = R(4);
    R(4) = R(5);
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 64;
    BL(0x800DDEC8u, hle_request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap);
    if (CMPS(R(3), 0) != 0) {
        gm_set_u32(R(31) + 236, R(3));
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x800DDF00: (by use) bool dReplayPlay_c: the loaded file's header read, the state Wait */
static void cf_rp_start(GM_CTX) {
    I2_FN(0x800DDF00u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 236);
    gm_set_u32(R(3) + 92, R(0));
    if (CMPS(R(0), 0) != 0) {
        BL(0x800DDF30u, hle_fn_800DE290);   /* cf_rp_readHeader */
        R(0) = gm_u16(R(31) + 168);
        R(3) = 0;
        gm_set_u32(R(31) + 108, R(3));
        R(0) = R(0) | 0x1u;
        R(3) = R(31) + 4;
        gm_set_u16(R(31) + 168, R(0));
        R(4) = SID_RP_WAIT;
        R(12) = gm_u32(R(31) + 4);
        R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
        VCALL(12, 0x800DDF60u);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x800DDF80: (by use) void dReplayPlay_c: pause reasons cleared */
static void cf_rp_offPause(GM_CTX) {
    R(0) = ~R(4);
    R(4) = gm_u16(R(3) + 168);
    R(0) = R(0) & 0xFFFFu;
    R(0) = R(4) & R(0);
    gm_set_u16(R(3) + 168, R(0));
}
/* 0x800DDFA0: void dReplayPlay_c::initializeState_StartWait() */
static void cf_rp_initializeState_StartWait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 88, R(0));
}
/* 0x800DDFB0: void dReplayPlay_c::finalizeState_StartWait() */
static void cf_rp_finalizeState_StartWait(GM_CTX) {
    /* (empty) */
}
/* 0x800DDFC0: void dReplayPlay_c::executeState_StartWait() */
static void cf_rp_executeState_StartWait(GM_CTX) {
    /* (empty) */
}
/* 0x800DDFD0: void dReplayPlay_c::initializeState_Wait() */
static void cf_rp_initializeState_Wait(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 88, R(0));
}
/* 0x800DDFE0: void dReplayPlay_c::finalizeState_Wait() */
static void cf_rp_finalizeState_Wait(GM_CTX) {
    /* (empty) */
}
/* 0x800DDFF0: void dReplayPlay_c::executeState_Wait() */
static void cf_rp_executeState_Wait(GM_CTX) {
    /* (empty) */
}
/* 0x800DE000: void dReplayPlay_c::initializeState_Play() */
static void cf_rp_initializeState_Play(GM_CTX) {
    R(0) = 2;
    gm_set_u32(R(3) + 88, R(0));
}
/* 0x800DE010: void dReplayPlay_c::finalizeState_Play() */
static void cf_rp_finalizeState_Play(GM_CTX) {
    /* (empty) */
}
/* 0x800DE020: void dReplayPlay_c::executeState_Play() */
static void cf_rp_executeState_Play(GM_CTX) {
    I2_FN(0x800DE020u);
    const gptr sp = gm_frame_sp;
    R(4) = gm_u32(R(3) + 116);
    R(5) = gm_u32(R(3) + 92);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 116, R(0));
    R(4) = R(5) + 4;
    R(6) = gm_u32(R(5));
    gm_set_u32(R(3) + 100, R(6));
    gm_set_u32(R(3) + 92, R(4));
    if (CMPU(R(0) = R(6) + 0x10000u, 0xFFFFu) != 0) {
        R(5) = gm_u32(R(4));
        R(4) = R(4) + 4;
        gm_set_u32(R(3) + 160, R(5));
        R(0) = R(6) & 0x10000000u;
        CR0(ctx, R(0));
        R(5) = R(4) + 4;
        gm_set_u32(R(3) + 92, R(4));
        R(0) = gm_u32(R(4));
        gm_set_u32(R(3) + 108, R(0));
        gm_set_u32(R(3) + 92, R(5));
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(5));
            R(0) = R(5) + 4;
            gm_set_u32(R(3) + 112, R(4));
            gm_set_u32(R(3) + 92, R(0));
        }
        R(0) = gm_u32(R(3) + 100);
        R(4) = 0;
        LFS(2, F_0_CC78);
        LFS(1, F_NEG_1);
        LFS(0, F_1_CC80);
        STFS(R(3) + 120, 2);
        STFS(R(3) + 124, 1);
        STFS(R(3) + 128, 2);
        STFS(R(3) + 132, 0);
        STFS(R(3) + 136, 2);
        STFS(R(3) + 140, 2);
        STFS(R(3) + 144, 2);
        STFS(R(3) + 148, 2);
        STFS(R(3) + 152, 2);
        gm_set_u16(R(3) + 156, R(4));
        if (CMPS(R(0) = R(0) & 0x8000000u, 0) != 0) {
            R(4) = gm_u32(R(3) + 92);
            LFS(0, R(4) + 8);
            R(0) = R(4) + 12;
            LFS(1, R(4) + 4);
            LFS(2, R(4));
            STFS(sp + 32, 2);
            STFS(sp + 36, 1);
            STFS(sp + 40, 0);
            STFS(R(3) + 120, 2);
            STFS(R(3) + 124, 1);
            STFS(R(3) + 128, 0);
            gm_set_u32(R(3) + 92, R(0));
        }
        R(0) = gm_u32(R(3) + 100);
        if (CMPS(R(0) = R(0) & 0x4000000u, 0) != 0) {
            R(4) = gm_u32(R(3) + 92);
            LFS(0, R(4) + 4);
            R(0) = R(4) + 8;
            LFS(1, R(4));
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
            STFS(R(3) + 132, 1);
            STFS(R(3) + 136, 0);
            gm_set_u32(R(3) + 92, R(0));
        }
        R(0) = gm_u32(R(3) + 100);
        if (CMPS(R(0) = R(0) & 0x2000000u, 0) != 0) {
            R(4) = gm_u32(R(3) + 92);
            LFS(0, R(4) + 4);
            R(0) = R(4) + 8;
            LFS(1, R(4));
            STFS(sp + 16, 1);
            STFS(sp + 20, 0);
            STFS(R(3) + 140, 1);
            STFS(R(3) + 144, 0);
            gm_set_u32(R(3) + 92, R(0));
        }
        R(0) = gm_u32(R(3) + 100);
        if (CMPS(R(0) = R(0) & 0x1000000u, 0) != 0) {
            R(4) = gm_u32(R(3) + 92);
            LFS(0, R(4) + 4);
            R(0) = R(4) + 8;
            LFS(1, R(4));
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            STFS(R(3) + 148, 1);
            STFS(R(3) + 152, 0);
            gm_set_u32(R(3) + 92, R(0));
        }
        R(0) = gm_u32(R(3) + 100);
        if (CMPS(R(0) = R(0) & 0x800000u, 0) != 0) {
            R(5) = gm_u32(R(3) + 92);
            R(4) = (uint32_t)(int32_t)gm_s16(R(5));
            R(0) = R(5) + 4;
            gm_set_u16(R(3) + 156, R(4));
            gm_set_u32(R(3) + 92, R(0));
        }
        R(0) = gm_u32(R(3) + 100);
        if (CMPS(R(0) = R(0) & 0x400000u, 0) != 0) {
            R(5) = gm_u32(R(3) + 92);
            R(4) = gm_u32(R(5));
            R(0) = R(5) + 4;
            gm_set_u32(R(3) + 164, R(4));
            gm_set_u32(R(3) + 92, R(0));
        }
        R(0) = gm_u32(R(3) + 100);
        gm_set_u32(R(3) + 104, R(0));
    } else {
        LWZU(12, 3, R(3) + 4);
        R(4) = SID_RP_PLAY_END;
        R(12) = gm_u32(R(12) + 24);
        VCALL(12, 0x800DE070u);
    }
}
/* 0x800DE210: void dReplayPlay_c::initializeState_PlayEnd() */
static void cf_rp_initializeState_PlayEnd(GM_CTX) {
    LFS(2, F_0_CC78);
    R(0) = 0;
    LFS(1, F_NEG_1);
    R(4) = 3;
    LFS(0, F_1_CC80);
    gm_set_u32(R(3) + 88, R(4));
    gm_set_u32(R(3) + 100, R(0));
    gm_set_u32(R(3) + 104, R(0));
    gm_set_u32(R(3) + 108, R(0));
    gm_set_u32(R(3) + 112, R(0));
    STFS(R(3) + 120, 2);
    STFS(R(3) + 124, 1);
    STFS(R(3) + 128, 2);
    STFS(R(3) + 132, 0);
    STFS(R(3) + 136, 2);
    STFS(R(3) + 140, 2);
    STFS(R(3) + 144, 2);
    STFS(R(3) + 148, 2);
    STFS(R(3) + 152, 2);
    gm_set_u16(R(3) + 156, R(0));
}
/* 0x800DE270: void dReplayPlay_c::finalizeState_PlayEnd() */
static void cf_rp_finalizeState_PlayEnd(GM_CTX) {
    /* (empty) */
}
/* 0x800DE280: void dReplayPlay_c::executeState_PlayEnd() */
static void cf_rp_executeState_PlayEnd(GM_CTX) {
    /* (empty) */
}
/* 0x800DE290: (by use) void dReplayPlay_c: the file's 64-byte header -> + 172, the data pointer after it */
static void cf_rp_readHeader(GM_CTX) {
    R(6) = gm_u32(R(3) + 92);
    R(4) = gm_u8(R(6));
    R(0) = R(6) + 64;
    gm_set_u8(R(3) + 172, R(4));
    R(4) = gm_u8(R(6) + 1);
    gm_set_u8(R(3) + 173, R(4));
    R(4) = gm_u8(R(6) + 2);
    gm_set_u8(R(3) + 174, R(4));
    R(4) = gm_u8(R(6) + 3);
    gm_set_u8(R(3) + 175, R(4));
    R(4) = gm_u32(R(6) + 4);
    gm_set_u32(R(3) + 176, R(4));
    R(4) = gm_u32(R(6) + 8);
    gm_set_u32(R(3) + 180, R(4));
    R(4) = gm_u32(R(6) + 12);
    gm_set_u32(R(3) + 184, R(4));
    R(4) = gm_u32(R(6) + 16);
    gm_set_u32(R(3) + 188, R(4));
    R(4) = gm_u32(R(6) + 20);
    gm_set_u32(R(3) + 192, R(4));
    R(4) = gm_u32(R(6) + 24);
    gm_set_u32(R(3) + 196, R(4));
    R(4) = gm_u32(R(6) + 28);
    gm_set_u32(R(3) + 200, R(4));
    R(4) = gm_u8(R(6) + 32);
    gm_set_u8(R(3) + 204, R(4));
    R(4) = gm_u8(R(6) + 33);
    gm_set_u8(R(3) + 205, R(4));
    R(4) = gm_u8(R(6) + 34);
    gm_set_u8(R(3) + 206, R(4));
    R(4) = gm_u8(R(6) + 35);
    gm_set_u8(R(3) + 207, R(4));
    R(5) = gm_u32(R(6) + 36);
    R(4) = gm_u32(R(6) + 40);
    gm_set_u32(R(3) + 212, R(4));
    gm_set_u32(R(3) + 208, R(5));
    R(5) = gm_u32(R(6) + 44);
    R(4) = gm_u32(R(6) + 48);
    gm_set_u32(R(3) + 220, R(4));
    gm_set_u32(R(3) + 216, R(5));
    R(5) = gm_u32(R(6) + 52);
    R(4) = gm_u32(R(6) + 56);
    gm_set_u32(R(3) + 228, R(4));
    gm_set_u32(R(3) + 224, R(5));
    R(4) = gm_u32(R(6) + 60);
    gm_set_u32(R(3) + 232, R(4));
    gm_set_u32(R(3) + 92, R(0));
}
/* 0x800DE350: sFStateMgr_c<dReplayPlay_c>::initializeState() */
static void cf_rp_stmgr_initializeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800DE360: sFStateMgr_c<dReplayPlay_c>::finalizeState() */
static void cf_rp_stmgr_finalizeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800DE370: sFStateMgr_c<dReplayPlay_c>::getOldStateID() */
static void cf_rp_stmgr_getOldStateID(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800DE380: sFStateFct_c<dReplayPlay_c>::build() */
static void cf_rp_stfct_build(GM_CTX) {
    I2_FN(0x800DE380u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31));
    R(12) = gm_u32(R(12) + 12);
    VCALL(12, 0x800DE3B0u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    }
}
/* 0x800DE3E0: sFStateFct_c<dReplayPlay_c>::dispose() */
static void cf_rp_stfct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4), R(0));
}
/* 0x800DE3F0: sFState_c<dReplayPlay_c>::initialize() */
static void cf_rp_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800DE410: sFState_c<dReplayPlay_c>::execute() */
static void cf_rp_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800DE430: sFState_c<dReplayPlay_c>::finalize() */
static void cf_rp_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800DE450: sFStateMgr_c<dReplayPlay_c>::refreshState() */
static void cf_rp_stmgr_refreshState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800DE460: sFStateMgr_c<dReplayPlay_c>::getState() */
static void cf_rp_stmgr_getState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800DE470: sFStateMgr_c<dReplayPlay_c>::getNewStateID() */
static void cf_rp_stmgr_getNewStateID(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800DE510: the static init: the state IDs */
static void cf_rp_sinit(GM_CTX) {
    I2_FN(0x800DE510u); R11_AT(176);
    const gptr sp = gm_frame_sp;
    NV_R(29, D_803192C8);
    R(3) = PMF_RP_START_WAIT;
    NV_R(27, gm_u32(PMF_RP_START_WAIT));
    R(6) = D_803192C8 + 300;
    R(5) = D_803192C8 + 312;
    R(12) = gm_u32(D_803192C8 + 292);
    NV_R(28, D_803719A0);
    R(11) = gm_u32(D_803192C8 + 296);
    R(4) = D_803192C8 + 432;
    R(10) = gm_u32(D_803192C8 + 300);
    R(3) = SID_RP_START_WAIT;
    R(9) = gm_u32(D_803192C8 + 304);
    R(8) = gm_u32(D_803192C8 + 308);
    R(7) = gm_u32(D_803192C8 + 312);
    R(6) = gm_u32(D_803192C8 + 316);
    R(0) = gm_u32(D_803192C8 + 320);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x800DE594u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_RP_START_WAIT;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, VTBL_SF_STATE_ID_D_REPLAY_PLAY);
    R(12) = gm_u32(sp + 144);
    NV_R(31, GM_HA(FN_800DE850));
    R(11) = gm_u32(sp + 148);
    R(4) = FN_800DE850;
    R(10) = gm_u32(sp + 128);
    R(5) = D_803719A0;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(SID_RP_START_WAIT, R(30));
    gm_set_u32(D_803719A0 + 28, R(27));
    gm_set_u32(D_803719A0 + 32, R(12));
    gm_set_u32(D_803719A0 + 36, R(11));
    gm_set_u32(D_803719A0 + 40, R(10));
    gm_set_u32(D_803719A0 + 44, R(9));
    gm_set_u32(D_803719A0 + 48, R(8));
    gm_set_u32(D_803719A0 + 52, R(7));
    gm_set_u32(D_803719A0 + 56, R(6));
    gm_set_u32(D_803719A0 + 60, R(0));
    BL(0x800DE5FCu, __register_global_object_802DC780);
    R(3) = PMF_RP_WAIT;
    R(6) = D_803192C8 + 336;
    R(5) = D_803192C8 + 348;
    NV_R(27, gm_u32(PMF_RP_WAIT));
    R(12) = gm_u32(D_803192C8 + 328);
    R(4) = D_803192C8 + 468;
    R(11) = gm_u32(D_803192C8 + 332);
    R(3) = SID_RP_WAIT;
    R(10) = gm_u32(D_803192C8 + 336);
    R(9) = gm_u32(D_803192C8 + 340);
    R(8) = gm_u32(D_803192C8 + 344);
    R(7) = gm_u32(D_803192C8 + 348);
    R(6) = gm_u32(D_803192C8 + 352);
    R(0) = gm_u32(D_803192C8 + 356);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x800DE65Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_RP_WAIT;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = FN_800DE850;
    R(11) = gm_u32(sp + 112);
    R(5) = D_803719A0 + 64;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(SID_RP_WAIT, R(30));
    gm_set_u32(D_803719A0 + 92, R(27));
    gm_set_u32(D_803719A0 + 96, R(12));
    gm_set_u32(D_803719A0 + 100, R(11));
    gm_set_u32(D_803719A0 + 104, R(10));
    gm_set_u32(D_803719A0 + 108, R(9));
    gm_set_u32(D_803719A0 + 112, R(8));
    gm_set_u32(D_803719A0 + 116, R(7));
    gm_set_u32(D_803719A0 + 120, R(6));
    gm_set_u32(D_803719A0 + 124, R(0));
    BL(0x800DE6B8u, __register_global_object_802DC780);
    R(3) = PMF_RP_PLAY;
    R(6) = D_803192C8 + 372;
    R(5) = D_803192C8 + 384;
    NV_R(27, gm_u32(PMF_RP_PLAY));
    R(12) = gm_u32(D_803192C8 + 364);
    R(4) = D_803192C8 + 496;
    R(11) = gm_u32(D_803192C8 + 368);
    R(3) = SID_RP_PLAY;
    R(10) = gm_u32(D_803192C8 + 372);
    R(9) = gm_u32(D_803192C8 + 376);
    R(8) = gm_u32(D_803192C8 + 380);
    R(7) = gm_u32(D_803192C8 + 384);
    R(6) = gm_u32(D_803192C8 + 388);
    R(0) = gm_u32(D_803192C8 + 392);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x800DE718u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_RP_PLAY;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = FN_800DE850;
    R(11) = gm_u32(sp + 76);
    R(5) = D_803719A0 + 128;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(SID_RP_PLAY, R(30));
    gm_set_u32(D_803719A0 + 156, R(27));
    gm_set_u32(D_803719A0 + 160, R(12));
    gm_set_u32(D_803719A0 + 164, R(11));
    gm_set_u32(D_803719A0 + 168, R(10));
    gm_set_u32(D_803719A0 + 172, R(9));
    gm_set_u32(D_803719A0 + 176, R(8));
    gm_set_u32(D_803719A0 + 180, R(7));
    gm_set_u32(D_803719A0 + 184, R(6));
    gm_set_u32(D_803719A0 + 188, R(0));
    BL(0x800DE774u, __register_global_object_802DC780);
    R(3) = PMF_RP_PLAY_END;
    R(6) = D_803192C8 + 408;
    R(5) = D_803192C8 + 420;
    NV_R(27, gm_u32(PMF_RP_PLAY_END));
    R(12) = gm_u32(D_803192C8 + 400);
    R(4) = D_803192C8 + 524;
    R(11) = gm_u32(D_803192C8 + 404);
    R(3) = SID_RP_PLAY_END;
    R(10) = gm_u32(D_803192C8 + 408);
    R(9) = gm_u32(D_803192C8 + 412);
    R(8) = gm_u32(D_803192C8 + 416);
    R(7) = gm_u32(D_803192C8 + 420);
    R(6) = gm_u32(D_803192C8 + 424);
    R(0) = gm_u32(D_803192C8 + 428);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x800DE7D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_RP_PLAY_END;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = FN_800DE850;
    R(10) = gm_u32(sp + 20);
    R(5) = D_803719A0 + 192;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SID_RP_PLAY_END, R(30));
    gm_set_u32(D_803719A0 + 220, R(29));
    gm_set_u32(D_803719A0 + 224, R(12));
    gm_set_u32(D_803719A0 + 228, R(11));
    gm_set_u32(D_803719A0 + 232, R(10));
    gm_set_u32(D_803719A0 + 236, R(9));
    gm_set_u32(D_803719A0 + 240, R(8));
    gm_set_u32(D_803719A0 + 244, R(7));
    gm_set_u32(D_803719A0 + 248, R(6));
    gm_set_u32(D_803719A0 + 252, R(0));
    BL(0x800DE830u, __register_global_object_802DC780);
}
/* 0x800E1F50: AXSetAuxCReturnVolume */
static void cf_AXSetAuxCReturnVolume(GM_CTX) {
    gm_set_u16(D_80428738, R(3));
}
/* 0x800E1F80: ScoreSet__11dScoreMng_cFR7mVec3_cUlii */
static void cf_sc_ScoreSet_E1F80(GM_CTX) {
    I2_FN(0x800E1F80u); R11_AT(32);
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(7));
    if (CMPS(R(6), -1) != 0) {
        NV_R(30, R(6));
        if (CMPS(R(6), 5) != 0) {
            R(3) = R(6);
            BL(0x800E1FD8u, hle_getCtrlPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0
                && (R(12) = gm_u32(R(3) + 96),
                    R(12) = gm_u32(R(12) + 224),
                    ctx->ctr = R(12),
                    BCTRL(0x800E1FF0u),
                    CMPS(R(3), 0) != 0)) {
                NV_R(30, 0);
            }
            NV_R(31, R(28) << 2);
            R(4) = D_802F2E98;
            R(3) = R(27);
            R(4) = gm_u32(R(4) + R(31));
            R(5) = R(30);
            R(6) = 0;
            BL(0x800E201Cu, hle_CreateSmallScore__8dGameComFRC7mVec3_ciib);
            cr_cmp_u(ctx, 1, R(28), 0x8u);
            if (CR_BIT(ctx, 6)) {
                R(0) = 0u - R(29);
                R(3) = R(30);
                R(0) = R(0) | R(29);
                R(4) = 1;
                R(5) = R(0) >> 31;
                BL(0x800E2048u, hle_fn_80060460);
            } else if (CMPU(R(28), 9) == 0) {
                R(0) = 0u - R(29);
                R(3) = R(30);
                R(0) = R(0) | R(29);
                R(4) = 3;
                R(5) = R(0) >> 31;
                BL(0x800E2064u, hle_fn_80060460);
            } else if (CR_BIT(ctx, 4)) {
                R(4) = R(30);
                R(3) = D_802F2EC0;
                R(3) = gm_u32(R(3) + R(31));
                BL(0x800E2080u, hle_addScore__9daPyMng_cFii);
            }
        } else {
            R(3) = R(27);
            BL(0x800E1FBCu, hle_fn_800B35B0);   /* cf_smallScore_1up_all */
            R(0) = 0u - R(29);
            R(0) = R(0) | R(29);
            R(3) = R(0) >> 31;
            BL(0x800E1FCCu, hle_fn_80060590);
        }
    }
}
/* 0x800E20A0: ScoreSet__11dScoreMng_cFP8dActor_cUliff */
static void cf_sc_ScoreSet_E20A0(GM_CTX) {
    I2_FN(0x800E20A0u); R11_AT(112);
    const gptr sp = gm_frame_sp;
    LFS(3, R(4) + 176);
    NV_R(28, R(3));
    LFS(0, R(4) + 172);
    NV_R(29, R(4));
    R(3) = gm_u32(DINFO_C_MGAMEFLAG);
    FS(2, F(2) + F(3));
    FS(1, F(1) + F(0));
    LFS(0, F_0_CC90);
    STFS(sp + 20, 2);
    NV_R(30, R(5));
    STFS(sp + 16, 1);
    NV_R(31, R(6));
    STFS(sp + 24, 0);
    if (CMPS(R(0) = R(3) & 0x10u, 0) != 0
        && CMPS(R(0) = R(3) & 0x40u, 0) != 0
        && CMPU(R(0) = gm_u8(R(4) + 908), 3) == 0) {
        R(0) = gm_u32(R(4) + 1276);
        NV_R(25, 0x802F0000u);
        LWZU(26, 25, R(25) + 12000);
        R(6) = 0;
        R(0) = R(0) & 0x10u;
        CR0(ctx, R(0));
        gm_set_u32(sp + 32, R(26));
        NV_R(27, gm_u32(R(25) + 4));
        R(12) = gm_u32(R(25) + 8);
        R(11) = gm_u32(R(25) + 12);
        R(10) = gm_u32(R(25) + 16);
        R(9) = gm_u32(R(25) + 20);
        R(8) = gm_u32(R(25) + 24);
        R(7) = gm_u32(R(25) + 28);
        R(3) = gm_u32(R(25) + 32);
        R(0) = gm_u32(R(25) + 36);
        gm_set_u32(sp + 36, R(27));
        gm_set_u32(sp + 40, R(12));
        gm_set_u32(sp + 44, R(11));
        gm_set_u32(sp + 48, R(10));
        gm_set_u32(sp + 52, R(9));
        gm_set_u32(sp + 56, R(8));
        gm_set_u32(sp + 60, R(7));
        gm_set_u32(sp + 64, R(3));
        gm_set_u32(sp + 68, R(0));
        if ((!CR_BIT(ctx, 2) || CMPU(R(0) = gm_u16(R(4) + 8), 34) == 0 || CMPU(R(0), 75) == 0 || CMPU(R(0), 76) == 0)
            && (R(0) = R(5) << 2, R(3) = sp + 32, CMPS(R(0) = gm_u32(R(3) + R(0)), 0) != 0)) {
            R(6) = 1;
        }
        if (CMPS(R(6), 0) != 0) {
            R(0) = R(5) << 2;
            R(5) = sp + 32;
            R(3) = gm_u32(D_80429FB0);
            R(4) = R(31);
            R(5) = gm_u32(R(5) + R(0));
            BL(0x800E21BCu, fn_800CEA70);
            if (CMPU(R(0) = gm_u16(R(29) + 8), 34) != 0) {
                NV_R(25, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(3) = sp + 8;
                R(4) = sp + 16;
                BL(0x800E21D8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(25);
                R(5) = sp + 8;
                R(4) = 1312;
                R(6) = 0;
                BL(0x800E21ECu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            }
        }
    }
    R(3) = R(28);
    R(5) = R(30);
    R(6) = R(31);
    R(4) = sp + 16;
    R(7) = 1;
    BL(0x800E2204u, hle_ScoreSet__11dScoreMng_cFR7mVec3_cUlii);
}
/* 0x800E2220: ScoreSet2__11dScoreMng_cFR7mVec3_cUli */
static void cf_sc_ScoreSet2(GM_CTX) {
    I2_FN(0x800E2220u);
    NV_R(29, R(5));
    NV_R(28, R(4));
    if (CMPS(R(6), -1) != 0) {
        NV_R(30, R(6));
        R(3) = R(6);
        BL(0x800E2258u, hle_getCtrlPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0
            && (R(12) = gm_u32(R(3) + 96),
                R(12) = gm_u32(R(12) + 224),
                ctx->ctr = R(12),
                BCTRL(0x800E2270u),
                CMPS(R(3), 0) != 0)) {
            NV_R(30, 0);
        }
        NV_R(31, R(29) << 2);
        R(4) = D_802F2F08;
        R(3) = R(28);
        R(4) = gm_u32(R(4) + R(31));
        R(5) = R(30);
        R(6) = 0;
        BL(0x800E229Cu, hle_CreateSmallScore__8dGameComFRC7mVec3_ciib);
        if (CMPU(R(29), 5) >= 0) {
            R(3) = R(30);
            R(4) = 1;
            R(5) = 1;
            BL(0x800E22CCu, hle_fn_80060460);
        } else {
            R(4) = R(30);
            R(3) = D_802F2F30;
            R(3) = gm_u32(R(3) + R(31));
            BL(0x800E22B8u, hle_addScore__9daPyMng_cFii);
        }
    }
}
/* 0x800E22F0: (by use) dScoreMng_c: ScoreSet2 at an actor (an offset from its position) */
static void cf_sc_ScoreSet2_actor(GM_CTX) {
    I2_FN(0x800E22F0u);
    const gptr sp = gm_frame_sp;
    LFS(0, R(4) + 176);
    LFS(3, R(4) + 172);
    R(4) = sp + 8;
    FS(2, F(2) + F(0));
    LFS(0, F_0_CC90);
    FS(1, F(1) + F(3));
    STFS(sp + 16, 0);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    BL(0x800E2324u, hle_ScoreSet2__11dScoreMng_cFR7mVec3_cUli);
}
/* 0x800E2340: (by use) dScoreMng_c: a score for every player (8: a 1-up for all), its small score shown without a
   player */
static void cf_sc_ScoreSet_all(GM_CTX) {
    I2_FN(0x800E2340u);
    NV_R(30, R(4));
    if (CMPU(R(5), 8) == 0) {
        R(3) = R(30);
        BL(0x800E23A0u, hle_fn_800B35B0);   /* cf_smallScore_1up_all */
        R(3) = 1;
        BL(0x800E23A8u, hle_fn_80060590);
    } else {
        NV_R(31, R(5) << 2);
        R(3) = D_802F2F80;
        R(4) = -1;
        R(3) = gm_u32(R(3) + R(31));
        BL(0x800E2378u, hle_addScore__9daPyMng_cFii);
        R(3) = R(30);
        R(4) = D_802F2F58;
        R(5) = -1;
        R(4) = gm_u32(R(4) + R(31));
        R(6) = 0;
        BL(0x800E2394u, hle_CreateSmallScore__8dGameComFRC7mVec3_ciib);
    }
}
/* 0x800E23C0: UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff */
static void cf_sc_UnKnownScoreSet(GM_CTX) {
    I2_FN(0x800E23C0u);
    const gptr sp = gm_frame_sp;
    LFS(0, R(4) + 176);
    LFS(3, R(4) + 172);
    R(4) = sp + 8;
    FS(2, F(2) + F(0));
    LFS(0, F_0_CC90);
    FS(1, F(1) + F(3));
    STFS(sp + 16, 0);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    BL(0x800E23F4u, hle_fn_800E2340);   /* cf_sc_ScoreSet_all */
}
/* 0x800E2410: (by use) dScoreMng_c: a small score, and the player's count on the stage's display (+ 4584) raised */
static void cf_sc_ScoreSet_coin(GM_CTX) {
    I2_FN(0x800E2410u);
    R(3) = R(4);
    R(0) = R(5) << 2;
    R(7) = D_802F2FA8;
    NV_R(31, R(6));
    R(4) = gm_u32(R(7) + R(0));
    R(6) = 0;
    NV_R(30, R(5));
    R(5) = R(31);
    BL(0x800E244Cu, hle_CreateSmallScore__8dGameComFRC7mVec3_ciib);
    if (CMPS(R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE), 0) != 0 && CMPS(R(4) = gm_u32(R(3) + 4584), 0) != 0) {
        R(0) = R(31) << 2;
        R(3) = DAPYMNG_C_MPLAYERTYPE;
        R(0) = gm_u32(R(3) + R(0));
        R(0) = R(0) << 2;
        R(4) = R(4) + R(0);
        R(0) = gm_u32(R(4) + 708);
        R(3) = R(30) + R(0);
        R(0) = R(3) + 1;
        gm_set_u32(R(4) + 708, R(0));
    }
}
/* 0x800E24B0: void dScoreMng_c::Pl_Score_Set(ulong, int, int) */
static void cf_sc_Pl_Score_Set(GM_CTX) {
    I2_FN(0x800E24B0u); R11_AT(48);
    const gptr sp = gm_frame_sp;
    NV_R(29, R(5));
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(30, R(6));
    R(3) = R(29);
    BL(0x800E24DCu, hle_getPlayer__9daPyMng_cFi);
    R(12) = gm_u32(R(3) + 96);
    NV_R(31, R(3));
    R(12) = gm_u32(R(12) + 960);
    VCALL(12, 0x800E24F0u);
    LFS(1, R(3) + 8);
    R(5) = R(28);
    LFS(2, R(3) + 4);
    R(6) = R(29);
    LFS(0, R(3));
    R(3) = R(27);
    STFS(sp + 8, 0);
    R(7) = R(30);
    LFS(0, F_0_CC90);
    R(4) = sp + 8;
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    LFS(1, R(31) + 172);
    STFS(sp + 8, 1);
    STFS(sp + 16, 0);
    BL(0x800E2530u, hle_ScoreSet__11dScoreMng_cFR7mVec3_cUlii);
}
/* 0x800E2550: getHeadTopPosP__7dAcPy_cFv */
static void cf_getHeadTopPosP(GM_CTX) {
    I2_FN(0x800E2550u);
    BL(0x800E2560u, hle_fn_80056E30);
    R(3) = R(3) + 192;
}
/* 0x800E28A0: (by use) the size of a screen-sized texture (4:3 / 16:9), rounded up to a multiple of 4 */
static void cf_screenTexSize(GM_CTX) {
    I2_FN(0x800E28A0u);
    const gptr sp = gm_frame_sp;
    R(3) = gm_u32(MVIDEO_M_VIDEO);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    R(4) = gm_u32(R(3));
    gm_set_u32(sp + 24, R(0));
    R(3) = gm_u16(R(4) + 4);
    R(0) = gm_u16(R(4) + 6);
    gm_set_u32(sp + 20, R(3));
    LFD(2, D_U2F_CC98);
    gm_set_u32(sp + 28, R(0));
    LFD(1, sp + 16);
    LFD(0, sp + 24);
    FS(31, F(1) - F(2));
    FS(30, F(0) - F(2));
    BL(0x800E28F8u, hle_GetAspectRatio__8dGameComFv);
    if (CMPS(R(0) = R(3) & 0xFFu, 0) != 0) {
        FCTIWZ(1, 31);
        LFD(2, D_U2F_CC98);
        FCTIWZ(0, 30);
        STFD(sp + 40, 1);
        STFD(sp + 32, 0);
        R(3) = gm_u32(sp + 44);
        R(0) = gm_u32(sp + 36);
        R(3) = R(3) & 0xFFFFu;
        gm_set_u32(sp + 28, R(3));
        R(0) = R(0) & 0xFFFFu;
        gm_set_u32(sp + 20, R(0));
        LFD(1, sp + 24);
        LFD(0, sp + 16);
        FS(1, F(1) - F(2));
        FS(0, F(0) - F(2));
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
    } else {
        LFS(0, F_832_CCB4);
        R(3) = EGG_SCREEN_STVMODEINFO;
        FCTIWZ(3, 31);
        FS(1, F(31) / F(0));
        R(0) = gm_u16(EGG_SCREEN_STVMODEINFO + 14);
        gm_set_u32(sp + 28, R(0));
        LFD(2, D_U2F_CC98);
        LFD(0, sp + 24);
        STFD(sp + 32, 3);
        FS(0, F(0) - F(2));
        R(0) = gm_u32(sp + 36);
        R(0) = R(0) & 0xFFFFu;
        gm_set_u32(sp + 20, R(0));
        FS(0, F(1) * F(0));
        LFD(1, sp + 16);
        FCTIWZ(0, 0);
        FS(1, F(1) - F(2));
        STFD(sp + 40, 0);
        R(0) = gm_u32(sp + 44);
        STFS(sp + 8, 1);
        R(0) = R(0) & 0xFFFFu;
        gm_set_u32(sp + 20, R(0));
        LFD(0, sp + 16);
        FS(0, F(0) - F(2));
        STFS(sp + 12, 0);
    }
    LFS(4, sp + 8);
    LFS(1, sp + 12);
    R(4) = D_802F2FC8;
    FCTIWZ(2, 4);
    FCTIWZ(0, 1);
    STFD(sp + 40, 2);
    STFD(sp + 32, 0);
    R(3) = gm_u32(sp + 44);
    R(0) = gm_u32(sp + 36);
    R(3) = (R(3) << 2) & 0xCu;
    LFD(3, D_I2F);
    R(0) = (R(0) << 2) & 0xCu;
    R(3) = gm_u32(R(4) + R(3));
    R(0) = gm_u32(R(4) + R(0));
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(3));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    LFD(2, sp + 24);
    LFD(0, sp + 16);
    FS(2, F(2) - F(3));
    FS(0, F(0) - F(3));
    FS(2, F(4) + F(2));
    FS(0, F(1) + F(0));
    STFS(sp + 8, 2);
    STFS(sp + 12, 0);
    R(3) = gm_u32(sp + 8);
    R(4) = gm_u32(sp + 12);
}
/* 0x800E2A50: the static init: the screen's size and the frame buffer's, as floats */
static void cf_scr_sinit(GM_CTX) {
    GM_FRAME(32);                              /* (the frame is made after the first instructions) */
    const gptr sp = gm_frame_sp;
    R(7) = GM_HA(EGG_SCREEN_STVMODEINFO);
    R(4) = EGG_SCREEN_STVMODEINFO;
    R(8) = 0x43300000u;
    R(0) = gm_u16(EGG_SCREEN_STVMODEINFO + 14);
    R(5) = D_8042A058;
    R(6) = gm_u16(EGG_SCREEN_STVMODEINFO + 12);
    R(3) = D_8042A060;
    gm_set_u32(sp + 12, R(0));
    R(4) = gm_u16(EGG_SCREEN_STVMODEINFO + 2);
    gm_set_u32(sp + 8, R(8));
    R(0) = gm_u16(EGG_SCREEN_STVMODEINFO);
    LFD(1, sp + 8);
    LFD(2, D_U2F_CC98);
    gm_set_u32(sp + 16, R(8));
    FS(4, F(1) - F(2));
    gm_set_u32(sp + 20, R(6));
    LFD(0, sp + 16);
    gm_set_u32(sp + 12, R(4));
    FS(3, F(0) - F(2));
    gm_set_u32(sp + 20, R(0));
    LFD(1, sp + 8);
    LFD(0, sp + 16);
    FS(1, F(1) - F(2));
    STFS(D_8042A058, 3);
    FS(0, F(0) - F(2));
    STFS(D_8042A058 + 4, 4);
    STFS(D_8042A060, 0);
    STFS(D_8042A060 + 4, 1);
}
/* 0x800E2AD0: (by use) a quadratic B-spline: n points, r5 steps a point, closed or not; the arrays allocated */
static void cf_spline_ct(GM_CTX) {
    I2_FN(0x800E2AD0u);
    R(8) = D_8031B010;
    NV_R(31, R(3));
    NV_R(28, R(4) & 0xFFFFu);
    R(7) = R(28) * 12;
    gm_set_u16(R(3) + 4, R(4));
    gm_set_u32(R(3), R(8));
    gm_set_u8(R(3) + 6, R(5));
    gm_set_u8(R(3) + 7, R(6));
    R(3) = R(7) + 16;
    BL(0x800E2B18u, __nwa__FUl_802B9250);
    NV_R(29, GM_HA(FN___ct__7mVec3_cFv));
    NV_R(30, GM_HA(FN_8000FBF0));
    R(7) = R(28);
    R(6) = 12;
    R(4) = FN___ct__7mVec3_cFv;
    R(5) = FN_8000FBF0;
    BL(0x800E2B34u, __construct_new_array_802DC7E0);
    R(4) = gm_u16(R(31) + 4);
    R(0) = gm_u8(R(31) + 6);
    gm_set_u32(R(31) + 8, R(3));
    R(3) = R(4) * R(0);
    NV_R(28, R(3) + 1);
    R(3) = R(28) * 12;
    R(3) = R(3) + 16;
    BL(0x800E2B54u, __nwa__FUl_802B9250);
    R(7) = R(28);
    R(4) = FN___ct__7mVec3_cFv;
    R(5) = FN_8000FBF0;
    R(6) = 12;
    BL(0x800E2B68u, __construct_new_array_802DC7E0);
    R(4) = GM_HA(D_80377DC8);
    gm_set_u32(R(31) + 12, R(3));
    R(3) = D_80377DC8;
    R(7) = 0;
    R(6) = 0;
    for (;;) {
        R(0) = gm_u16(R(31) + 4);
        if (CMPS(R(7), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(31) + 8);
        R(7) = R(7) + 1;
        LFS(0, D_80377DC8);
        STFS(R(6) + R(0), 0);
        R(5) = R(0) + R(6);
        R(6) = R(6) + 12;
        LFS(0, D_80377DC8 + 4);
        STFS(R(5) + 4, 0);
        LFS(0, D_80377DC8 + 8);
        STFS(R(5) + 8, 0);
    }
    R(5) = GM_HA(D_80377DC8);
    R(7) = 0;
    R(4) = D_80377DC8;
    R(6) = 0;
    for (;;) {
        R(3) = gm_u16(R(31) + 4);
        R(0) = gm_u8(R(31) + 6);
        R(3) = R(3) * R(0);
        R(0) = R(3) + 1;
        if (CMPS(R(7), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(31) + 12);
        R(7) = R(7) + 1;
        LFS(0, D_80377DC8);
        STFS(R(6) + R(0), 0);
        R(3) = R(0) + R(6);
        R(6) = R(6) + 12;
        LFS(0, D_80377DC8 + 4);
        STFS(R(3) + 4, 0);
        LFS(0, D_80377DC8 + 8);
        STFS(R(3) + 8, 0);
    }
    R(3) = R(31);
}
/* 0x800E2C30: (by use) the B-spline's destructor */
static void cf_spline_dt(GM_CTX) {
    I2_FN(0x800E2C30u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
    } else {
        BL(0x800E2C58u, __dl__FPv_802B9280);
        R(3) = R(31);
    }
}
/* 0x800E2C70: (by use) the B-spline's points computed (z: the first point's) */
static void cf_spline_calc(GM_CTX) {
    I2_FN(0x800E2C70u);
    LFS(1, F_0_125);
    R(6) = 0;
    R(7) = 8;
    NV_R(31, R(3));
    R(0) = gm_u16(R(31) + 4);
    R(3) = gm_u32(R(3) + 8);
    R(0) = R(0) * 12;
    R(5) = gm_u32(R(31) + 12);
    R(4) = R(3) + R(0);
    BL(0x800E2CA8u, hle_fn_800E2DE0);   /* cf_spline_curveA */
    R(4) = gm_u32(R(31) + 12);
    R(5) = 0;
    for (;;) {
        R(3) = gm_u8(R(31) + 6);
        R(0) = gm_u16(R(31) + 4);
        R(3) = R(3) * R(0);
        R(0) = R(3) + 1;
        if (CMPS(R(5), R(0)) >= 0) return;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 8);
        R(5) = R(5) + 1;
        LFS(0, R(3) + 8);
        STFS(R(4) + 8, 0);
        R(4) = R(4) + 12;
    }
}
/* 0x800E2D00: (by use) the B-spline's control point r4 */
static void cf_spline_setPoint(GM_CTX) {
    R(0) = R(4) * 12;
    R(3) = gm_u32(R(3) + 8);
    LFS(0, R(5));
    STFSU(0, 3, R(3) + R(0));
    LFS(0, R(5) + 4);
    STFS(R(3) + 4, 0);
    LFS(0, R(5) + 8);
    STFS(R(3) + 8, 0);
}
/* 0x800E2D30: (by use) the B-spline's number of computed points */
static void cf_spline_count(GM_CTX) {
    if (CMPS(R(0) = gm_u8(R(3) + 7), 0) != 0) {
        R(4) = gm_u16(R(3) + 4);
        R(0) = gm_u8(R(3) + 6);
        R(3) = R(4) * R(0);
    } else {
        R(4) = gm_u16(R(3) + 4);
        R(0) = gm_u8(R(3) + 6);
        R(3) = R(4) * R(0);
        R(3) = R(3) + 1;
    }
}
/* 0x800E2D60: (by use) the B-spline's computed point r4 */
static void cf_spline_getPoint(GM_CTX) {
    R(0) = R(4) * 12;
    R(3) = gm_u32(R(3) + 12);
    R(3) = R(3) + R(0);
}
/* 0x800E2D70: (by use) the basis (1 - t)^2 / 2 */
static void cf_spline_b0(GM_CTX) {
    LFS(2, F_1_CCBC);
    LFS(0, F_0_5_CCC0);
    FS(1, F(2) - F(1));
    FS(1, F(1) * F(1));
    FS(1, F(1) * F(0));
}
/* 0x800E2D90: (by use) the basis (1 - t) t + 1/2 */
static void cf_spline_b1(GM_CTX) {
    LFS(2, F_1_CCBC);
    LFS(0, F_0_5_CCC0);
    FS(2, F(2) - F(1));
    FS(2, F(2) * F(1));
    FS(2, F(2) + F(0));
    FMR(1, 2);
}
/* 0x800E2DB0: (by use) the basis t^2 / 2 */
static void cf_spline_b2(GM_CTX) {
    FS(1, F(1) * F(1));
    LFS(0, F_0_5_CCC0);
    FS(1, F(1) * F(0));
}
/* 0x800E2DC0: (by use) the weighted sum of three values */
static void cf_spline_dot(GM_CTX) {
    FS(1, F(1) * F(4));
    FS(2, F(2) * F(5));
    FS(0, F(3) * F(6));
    FS(1, F(1) + F(2));
    FS(1, F(1) + F(0));
}
/* 0x800E2DE0: (by use) a whole curve, r7 points a segment; open, closed or not finished */
static void cf_spline_curveA(GM_CTX) {
    I2_FN(0x800E2DE0u); R11_AT(48);
    FMR(31, 1);
    NV_R(24, R(3));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(25, R(4));
    NV_R(28, R(7));
    R(6) = R(26);
    NV_R(31, R(24));
    NV_R(30, R(3) + 12);
    NV_R(29, R(3) + 24);
    for (;;) {
        if (CMPU(R(29), R(25)) >= 0) break;
        GM_LOOP();
        FMR(1, 31);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = R(29);
        R(7) = R(28);
        BL(0x800E2E40u, hle_fn_800E3040);   /* cf_spline_segA */
        R(6) = R(3);
        NV_R(31, R(31) + 12);
        NV_R(30, R(30) + 12);
        NV_R(29, R(29) + 12);
    }
    if (CMPS(R(27), 1) != 0) {
        if (CMPS(R(27), 0) != 0) {
            R(3) = R(6);
        } else {
            FMR(1, 31);
            R(3) = R(31);
            R(4) = R(30);
            R(5) = R(24);
            R(7) = R(28);
            BL(0x800E2EB4u, hle_fn_800E3040);   /* cf_spline_segA */
            FMR(1, 31);
            R(6) = R(3);
            R(3) = R(30);
            R(4) = R(24);
            R(7) = R(28);
            R(5) = R(24) + 12;
            BL(0x800E2ED0u, hle_fn_800E3040);   /* cf_spline_segA */
            LFS(0, R(26));
            R(6) = R(3);
            STFS(R(3), 0);
            LFS(0, R(26) + 4);
            STFS(R(3) + 4, 0);
            LFS(0, R(26) + 8);
            STFS(R(3) + 8, 0);
            R(3) = R(6);
        }
    } else {
        LFS(1, R(31));
        LFS(0, R(30));
        LFS(2, F_0_5_CCC0);
        FS(0, F(1) + F(0));
        FS(0, F(2) * F(0));
        STFS(R(6), 0);
        LFS(1, R(31) + 4);
        LFS(0, R(30) + 4);
        FS(0, F(1) + F(0));
        FS(0, F(2) * F(0));
        STFS(R(6) + 4, 0);
        R(6) = R(6) + 12;
        R(3) = R(6);
    }
}
/* 0x800E2F10: (by use) the same with the step-counted segments */
static void cf_spline_curveB(GM_CTX) {
    I2_FN(0x800E2F10u); R11_AT(48);
    FMR(31, 1);
    NV_R(24, R(3));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(25, R(4));
    NV_R(28, R(7));
    R(6) = R(26);
    NV_R(31, R(24));
    NV_R(30, R(3) + 8);
    NV_R(29, R(3) + 16);
    for (;;) {
        if (CMPU(R(29), R(25)) >= 0) break;
        GM_LOOP();
        FMR(1, 31);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = R(29);
        R(7) = R(28);
        BL(0x800E2F70u, hle_fn_800E3160);   /* cf_spline_segB */
        R(6) = R(3);
        NV_R(31, R(31) + 8);
        NV_R(30, R(30) + 8);
        NV_R(29, R(29) + 8);
    }
    if (CMPS(R(27), 1) != 0) {
        if (CMPS(R(27), 0) != 0) {
            R(3) = R(6);
        } else {
            FMR(1, 31);
            R(3) = R(31);
            R(4) = R(30);
            R(5) = R(24);
            R(7) = R(28);
            BL(0x800E2FE4u, hle_fn_800E3160);   /* cf_spline_segB */
            FMR(1, 31);
            R(6) = R(3);
            R(3) = R(30);
            R(4) = R(24);
            R(7) = R(28);
            R(5) = R(24) + 8;
            BL(0x800E3000u, hle_fn_800E3160);   /* cf_spline_segB */
            LFS(0, R(26));
            R(6) = R(3);
            STFS(R(3), 0);
            LFS(0, R(26) + 4);
            STFS(R(3) + 4, 0);
            R(3) = R(6);
        }
    } else {
        LFS(1, R(31));
        LFS(0, R(30));
        LFS(2, F_0_5_CCC0);
        FS(0, F(1) + F(0));
        FS(0, F(2) * F(0));
        STFS(R(6), 0);
        LFS(1, R(31) + 4);
        LFS(0, R(30) + 4);
        FS(0, F(1) + F(0));
        FS(0, F(2) * F(0));
        STFS(R(6) + 4, 0);
        R(6) = R(6) + 8;
        R(3) = R(6);
    }
}
/* 0x800E3040: (by use) one segment: t from 0 in steps of f1 */
static void cf_spline_segA(GM_CTX) {
    I2_FN(0x800E3040u); R11_AT(32);
    R(0) = R(7) * 12;
    FMR(27, 1);
    LFS(31, F_0_CCC4);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(6) + R(0));
    for (;;) {
        FMR(1, 31);
        BL(0x800E30A4u, hle_fn_800E2D70);   /* cf_spline_b0 */
        FMR(30, 1);
        FMR(1, 31);
        BL(0x800E30B0u, hle_fn_800E2D90);   /* cf_spline_b1 */
        FMR(29, 1);
        FMR(1, 31);
        BL(0x800E30BCu, hle_fn_800E2DB0);   /* cf_spline_b2 */
        FMR(28, 1);
        LFS(1, R(27));
        FMR(4, 30);
        LFS(2, R(28));
        FMR(5, 29);
        LFS(3, R(29));
        FMR(6, 28);
        BL(0x800E30DCu, hle_fn_800E2DC0);   /* cf_spline_dot */
        FMR(4, 30);
        STFS(R(30), 1);
        FMR(5, 29);
        LFS(1, R(27) + 4);
        FMR(6, 28);
        LFS(2, R(28) + 4);
        LFS(3, R(29) + 4);
        BL(0x800E30FCu, hle_fn_800E2DC0);   /* cf_spline_dot */
        STFS(R(30) + 4, 1);
        FS(31, F(31) + F(27));
        if (CMPU(R(30) = R(30) + 12, R(31)) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30);
}
/* 0x800E3160: (by use) one segment: t from 0 in steps of f1 (z too) */
static void cf_spline_segB(GM_CTX) {
    I2_FN(0x800E3160u); R11_AT(32);
    FMR(27, 1);
    R(0) = R(7) << 3;
    LFS(31, F_0_CCC4);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(6) + R(0));
    for (;;) {
        FMR(1, 31);
        BL(0x800E31C4u, hle_fn_800E2D70);   /* cf_spline_b0 */
        FMR(30, 1);
        FMR(1, 31);
        BL(0x800E31D0u, hle_fn_800E2D90);   /* cf_spline_b1 */
        FMR(29, 1);
        FMR(1, 31);
        BL(0x800E31DCu, hle_fn_800E2DB0);   /* cf_spline_b2 */
        FMR(28, 1);
        LFS(1, R(27));
        FMR(4, 30);
        LFS(2, R(28));
        FMR(5, 29);
        LFS(3, R(29));
        FMR(6, 28);
        BL(0x800E31FCu, hle_fn_800E2DC0);   /* cf_spline_dot */
        FMR(4, 30);
        STFS(R(30), 1);
        FMR(5, 29);
        LFS(1, R(27) + 4);
        FMR(6, 28);
        LFS(2, R(28) + 4);
        LFS(3, R(29) + 4);
        BL(0x800E321Cu, hle_fn_800E2DC0);   /* cf_spline_dot */
        STFS(R(30) + 4, 1);
        FS(31, F(31) + F(27));
        if (CMPU(R(30) = R(30) + 8, R(31)) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30);
}
/* 0x800E3280: (by use) a rectangle's outline as a path: the constructor */
static void cf_rect_ct(GM_CTX) {
    I2_FN(0x800E3280u);
    R(4) = D_8031B020;
    NV_R(31, R(3));
    gm_set_u32(R(3), R(4));
    R(3) = R(3) + 4;
    BL(0x800E32A8u, hle_fn_802BE420);
    LFS(0, F_0_CCC8);
    R(0) = 0;
    STFS(R(31) + 4, 0);
    R(3) = R(31);
    STFS(R(31) + 12, 0);
    STFS(R(31) + 8, 0);
    STFS(R(31) + 16, 0);
    STFS(R(31) + 20, 0);
    STFS(R(31) + 24, 0);
    STFS(R(31) + 28, 0);
    STFS(R(31) + 32, 0);
    STFS(R(31) + 36, 0);
    gm_set_u8(R(31) + 40, R(0));
}
/* 0x800E32F0: (by use) the outline path: the corners (f1, f2) - (f3, f4), the corners' distances along it */
static void cf_rect_set(GM_CTX) {
    if (!F_LT(F(1), F(3))) {
        FMR(0, 3);
    } else {
        FMR(0, 1);
    }
    STFS(R(3) + 4, 0);
    if (!F_GT(F(1), F(3))) {
        FMR(1, 3);
    }
    STFS(R(3) + 12, 1);
    if (!F_LT(F(2), F(4))) {
        FMR(0, 4);
    } else {
        FMR(0, 2);
    }
    STFS(R(3) + 8, 0);
    if (!F_GT(F(2), F(4))) {
        FMR(2, 4);
    }
    LFS(1, R(3) + 12);
    R(0) = 1;
    LFS(0, R(3) + 4);
    FRSP(3, 2);
    LFS(4, F_0_CCC8);
    FS(5, F(1) - F(0));
    LFS(1, R(3) + 8);
    LFS(0, F_2_CCCC);
    FS(6, F(3) - F(1));
    STFS(R(3) + 16, 2);
    FS(3, F(4) + F(5));
    FS(1, F(0) * F(5));
    STFS(R(3) + 20, 4);
    FS(0, F(0) * F(6));
    FS(2, F(3) + F(6));
    STFS(R(3) + 24, 3);
    FS(0, F(1) + F(0));
    STFS(R(3) + 28, 2);
    FS(1, F(2) + F(5));
    STFS(R(3) + 36, 0);
    STFS(R(3) + 32, 1);
    gm_set_u8(R(3) + 40, R(0));
}
/* 0x800E33A0: (by use) the outline path: the five distances */
static void cf_rect_setDist(GM_CTX) {
    STFS(R(3) + 20, 1);
    STFS(R(3) + 24, 2);
    STFS(R(3) + 28, 3);
    STFS(R(3) + 32, 4);
    STFS(R(3) + 36, 5);
}
/* 0x800E33C0: (by use) the outline path: the point at a distance along it */
static void cf_rect_getPos(GM_CTX) {
    I2_FN(0x800E33C0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31));
    R(12) = gm_u32(R(12) + 28);
    VCALL(12, 0x800E33F0u);
    LFS(4, R(31) + 20);
    if (!F_LE(F(4), F(1)) || (LFS(0, R(31) + 24), !F_LT(F(1), F(0)))) {
        LFS(0, R(31) + 24);
        if (!F_LE(F(0), F(1)) || (LFS(0, R(31) + 28), !F_LT(F(1), F(0)))) {
            LFS(4, R(31) + 28);
            if (!F_LE(F(4), F(1)) || (LFS(0, R(31) + 32), !F_LT(F(1), F(0)))) {
                LFS(0, R(31) + 32);
                if (F_LE(F(0), F(1)) && (LFS(0, R(31) + 36), F_LT(F(1), F(0)))) {
                    LFS(0, R(31) + 4);
                    STFS(R(30), 0);
                    LFS(2, R(31) + 32);
                    LFS(4, R(31) + 16);
                    LFS(3, R(31) + 8);
                    FS(1, F(1) - F(2));
                    LFS(0, R(31) + 36);
                    FS(4, F(4) - F(3));
                    FS(0, F(0) - F(2));
                    FS(1, F(1) * F(4));
                    FS(0, F(1) / F(0));
                    FS(0, F(3) + F(0));
                    STFS(R(30) + 4, 0);
                }
            } else {
                LFS(3, R(31) + 12);
                FS(1, F(1) - F(4));
                LFS(2, R(31) + 4);
                FS(0, F(0) - F(4));
                FS(2, F(3) - F(2));
                FS(1, F(1) * F(2));
                FS(0, F(1) / F(0));
                FS(0, F(3) - F(0));
                STFS(R(30), 0);
                LFS(0, R(31) + 8);
                STFS(R(30) + 4, 0);
            }
        } else {
            LFS(0, R(31) + 12);
            STFS(R(30), 0);
            LFS(2, R(31) + 24);
            LFS(4, R(31) + 16);
            LFS(3, R(31) + 8);
            FS(1, F(1) - F(2));
            LFS(0, R(31) + 28);
            FS(3, F(4) - F(3));
            FS(0, F(0) - F(2));
            FS(1, F(1) * F(3));
            FS(0, F(1) / F(0));
            FS(0, F(4) - F(0));
            STFS(R(30) + 4, 0);
        }
    } else {
        LFS(3, R(31) + 12);
        FS(1, F(1) - F(4));
        LFS(2, R(31) + 4);
        FS(0, F(0) - F(4));
        FS(3, F(3) - F(2));
        FS(1, F(1) * F(3));
        FS(0, F(1) / F(0));
        FS(0, F(2) + F(0));
        STFS(R(30), 0);
        LFS(0, R(31) + 16);
        STFS(R(30) + 4, 0);
    }
}
/* 0x800E3550: (by use) the outline path: the same as a vector with z */
static void cf_rect_getPos3(GM_CTX) {
    I2_FN(0x800E3550u);
    const gptr sp = gm_frame_sp;
    FMR(31, 2);
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(12) = gm_u32(R(4));
    R(12) = gm_u32(R(12) + 20);
    VCALL(12, 0x800E3584u);
    LFS(1, sp + 12);
    LFS(0, sp + 8);
    STFS(R(31), 0);
    STFS(R(31) + 4, 1);
    STFS(R(31) + 8, 31);
}
/* 0x800E35C0: (by use) the outline path: a distance into 0 .. its length */
static void cf_rect_wrap(GM_CTX) {
    LFS(0, F_0_CCC8);
    for (;;) {
        if (!F_LT(F(1), F(0))) break;
        GM_LOOP();
        LFS(2, R(3) + 36);
        FS(1, F(1) + F(2));
    }
    for (;;) {
        LFS(0, R(3) + 36);
        if (!F_GE(F(1), F(0))) return;
        GM_LOOP();
        LFS(0, R(3) + 36);
        FS(1, F(1) - F(0));
    }
}
/* 0x800E3600: (by use) the outline path's destructor */
static void cf_rect_dt(GM_CTX) {
    I2_FN(0x800E3600u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
    } else {
        BL(0x800E3628u, __dl__FPv_802B9280);
        R(3) = R(31);
    }
}
/* 0x800E3640: (by use) a scene's list of modules (1: the current one's) */
static void cf_res_sceneTable(GM_CTX) {
    if (CMPU(R(3), 1) == 0) {
        R(3) = gm_u8(D_8042A068);
    }
    R(0) = (R(3) << 3) & 0x7F8u;
    R(3) = D_80428748;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 4);
}
/* 0x800E3660: (by use) the next scene's modules linked; 1 when all are */
static void cf_res_linkAll(GM_CTX) {
    I2_FN(0x800E3660u); R11_AT(48);
    R(3) = gm_u8(D_8042A069);
    BL(0x800E367Cu, hle_fn_800E3640);   /* cf_res_sceneTable */
    NV_R(31, R(3));
    NV_R(28, 1);
    NV_R(27, 0);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u16(R(31));
        if (CMPS(R(27), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(31) + 4);
        NV_R(26, R(0) + R(30));
        if (CMPU(R(0) = gm_u16(R(30) + R(0)), 3) == 0) {
            NV_R(29, gm_u32(R(26) + 4));
            NV_R(25, 0);
            for (;;) {
                R(0) = gm_u16(R(26) + 2);
                if (CMPS(R(25), R(0)) >= 0) break;
                GM_LOOP();
                R(3) = gm_u16(R(29));
                BL(0x800E36B8u, fn_8008F620);
                if (CMPS(R(3), 1) != 0) {
                    NV_R(28, 0);
                    break;
                }
                NV_R(29, R(29) + 2);
                NV_R(25, R(25) + 1);
            }
        }
        NV_R(30, R(30) + 8);
        NV_R(27, R(27) + 1);
    }
    R(3) = R(28);
}
/* 0x800E3710: (by use) the last scene's modules unlinked, last first; 1 when all are */
static void cf_res_unlinkAll(GM_CTX) {
    I2_FN(0x800E3710u); R11_AT(32);
    R(3) = gm_u8(D_8042A068);
    BL(0x800E372Cu, hle_fn_800E3640);   /* cf_res_sceneTable */
    NV_R(31, R(3));
    NV_R(28, 0);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u16(R(31));
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(31) + 4);
        R(3) = R(0) + R(30);
        if (CMPU(R(0) = gm_u16(R(30) + R(0)), 3) == 0) {
            R(4) = gm_u16(R(3) + 2);
            R(3) = gm_u32(R(3) + 4);
            NV_R(27, R(4) - 1);
            R(0) = R(27) << 1;
            NV_R(29, R(3) + R(0));
            for (;;) {
                if (CMPS(R(27), 0) < 0) break;
                GM_LOOP();
                R(3) = gm_u16(R(29));
                BL(0x800E3770u, fn_8008F610);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 0;
                    return;
                }
                NV_R(29, R(29) - 2);
                NV_R(27, R(27) - 1);
            }
        }
        NV_R(30, R(30) + 8);
        NV_R(28, R(28) + 1);
    }
    R(3) = 1;
}
/* 0x800E37C0: (by use) empty */
static void cf_res_empty(GM_CTX) {
    /* (empty) */
}
/* 0x800E37D0: (by use) a scene change through the module loader scene (5) */
static void cf_res_changeScene(GM_CTX) {
    gm_set_u8(D_8042A069, R(3));
    R(3) = 5;
    R(5) = 0;
    hle_DoSceneChange__FUsUiUi(ctx, base);
}
/* 0x800E37E0: the static init: the first scene's module list */
static void cf_res_sinit(GM_CTX) {
    R(0) = gm_u32(D_80428C08);
    R(3) = D_80428748;
    gm_set_u32(D_80428748 + 4, R(0));
}
/* 0x800E37F0: dStageTimer_c::dStageTimer_c(int seconds) */
static void cf_tm_ct(GM_CTX) {
    R(0) = 0;
    R(6) = D_8031B040;
    R(5) = R(4) << 12;
    gm_set_u32(R(3) + TM_VTABLE, R(6));
    gm_set_u32(R(3) + TM_TIME_VALUE, R(5));
    gm_set_u16(R(3) + TM_START_TIME, R(4));
    gm_set_u8(R(3) + TM_IS_AMBUSH, R(0));
    gm_set_u8(R(3) + TM_IS_TIMER_LOW, R(0));
    gm_set_u8(R(3) + TM_IS_PAUSED, R(0));
    gm_set_u32(DSTAGETIMER_C_M_INSTANCE, R(3));
}
/* 0x800E3820: dStageTimer_c::~dStageTimer_c() */
static void cf_tm_dt(GM_CTX) {
    I2_FN(0x800E3820u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || (R(0) = 0, gm_set_u32(DSTAGETIMER_C_M_INSTANCE, R(0)), CMPS(R(4), 0) <= 0)) {
        R(3) = R(31);
    } else {
        BL(0x800E3850u, __dl__FPv_802B9280);
        R(3) = R(31);
    }
}
/* 0x800E3870: (by use) void dStageTimer_c::createInstance(EGG::Heap *, int seconds): 999 at most */
static void cf_tm_createInstance(GM_CTX) {
    I2_FN(0x800E3870u);
    NV_R(30, R(4));
    if (CMPS(R(4), 999) > 0) {
        NV_R(30, 999);
    }
    BL(0x800E3898u, hle_fn_8016E4F0);
    NV_R(31, R(3));
    R(3) = 16;
    BL(0x800E38A4u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(30);
        BL(0x800E38B4u, hle_fn_800E37F0);   /* dStageTimer_c::dStageTimer_c */
    }
    R(3) = R(31);
    BL(0x800E38BCu, hle_fn_8016E4F0);
}
/* 0x800E38E0: (by use) void dStageTimer_c::deleteInstance() */
static void cf_tm_deleteInstance(GM_CTX) {
    if (CMPS(R(3) = gm_u32(DSTAGETIMER_C_M_INSTANCE), 0) != 0 && !CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + TM_VTABLE);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}
/* 0x800E3910: (by use) void dStageTimer_c: the start time, 999 at most */
static void cf_tm_setTime(GM_CTX) {
    if (CMPS(R(4), 999) <= 0) {
        R(0) = R(4) << 12;
        gm_set_u16(R(3) + TM_START_TIME, R(4));
        gm_set_u32(R(3) + TM_TIME_VALUE, R(0));
    } else {
        R(4) = 999;
        R(0) = R(4) << 12;
        gm_set_u16(R(3) + TM_START_TIME, R(4));
        gm_set_u32(R(3) + TM_TIME_VALUE, R(0));
    }
}
/* 0x800E3930: (by use) void dStageTimer_c::execute(): the count down, hurry up at 100, the time shown */
static void cf_tm_execute(GM_CTX) {
    I2_FN(0x800E3930u);
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u32(DSCSTAGE_C_M_MINIGAME), 0) == 0
        && (R(3) = DINFO_C_M_STARTGAMEINFO, CMPU(R(3) = gm_u8(DINFO_C_M_STARTGAMEINFO + 13), 40) != 0)
        && CMPS(R(0) = gm_u8(DSCSTAGE_C_M_ISSTAFFCREDIT), 0) == 0
        && CMPU(R(3), 35) != 0) {
        R(3) = gm_u32(SOMEWIPECLASS);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 16);
        VCALL(12, 0x800E3990u);
        R(0) = R(3) - 1;
        R(0) = cntlzw(R(0));
        if (CMPS(R(0) = R(0) >> 5, 0) != 0
            && (R(3) = -1, BL(0x800E39A8u, hle_isGameStop__8dGameComFUl), CMPS(R(3), 0) == 0)
            && CMPS(R(0) = gm_u8(R(31) + TM_IS_PAUSED), 0) == 0
            && CMPS(R(3) = gm_u32(R(31) + TM_TIME_VALUE), 0) != 0) {
            ADDIC(0, 3, -92);
            gm_set_u32(R(31) + TM_TIME_VALUE, R(0));
            if (CMPS(R(0), 0) < 0) {
                R(0) = 0;
                gm_set_u32(R(31) + TM_TIME_VALUE, R(0));
                R(3) = R(31);
                BL(0x800E39E4u, hle_fn_800E3A60);   /* cf_tm_timeUp */
            }
            if (CMPS(R(0) = gm_u8(R(31) + TM_IS_AMBUSH), 0) == 0) {
                R(3) = gm_u32(R(31) + TM_TIME_VALUE);
                R(0) = R(3) + 4095;
                SRAWI(0, 0, 12);
                if (CMPS(R(0) = (uint32_t)(int16_t)R(0), 100) <= 0
                    && CMPS(R(0) = gm_u8(R(31) + TM_IS_TIMER_LOW), 0) == 0) {
                    R(0) = 1;
                    gm_set_u8(R(31) + TM_IS_TIMER_LOW, R(0));
                    R(4) = 16;
                    R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
                    BL(0x800E3A28u, fn_8019bd90__11SndSceneMgrFi_8019BC50);
                }
            }
        }
        BL(0x800E3A2Cu, hle_fn_80101960);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(31) + TM_TIME_VALUE);
            R(0) = R(4) + 4095;
            SRAWI(0, 0, 12);
            R(4) = (uint32_t)(int16_t)R(0);
            BL(0x800E3A48u, hle_fn_80159AC0);
        }
    }
}
/* 0x800E3A60: (by use) void dStageTimer_c: TIME UP opened (the stage's child + 4580) */
static void cf_tm_timeUp(GM_CTX) {
    R(4) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
    if (CMPS(R(0) = gm_u8(R(4) + 3018), 0) == 0) {
        R(3) = gm_u32(R(3) + TM_TIME_VALUE);
        R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
        R(0) = R(3) + 4095;
        SRAWI(0, 0, 12);
        if (CMPS(R(0) = (uint32_t)(int16_t)R(0), 0) <= 0
            && (R(3) = gm_u32(R(4) + 4580), CMPS(R(0) = gm_u8(R(3) + 890), 0) == 0)) {
            R(0) = 1;
            gm_set_u8(R(3) + 889, R(0));
        }
    }
}
/* 0x800E3AB0: (by use) a dCyuukan_c's constructor */
static void cf_cyuukan_ct(GM_CTX) {
    I2_FN(0x800E3AB0u);
    NV_R(31, R(3));
    BL(0x800E3AC8u, fn_8008ED70);
    R(3) = R(31);
}
/* 0x800E3AE0: __ct__10dFlagMgr_c */
static void cf_flag_ct(GM_CTX) {
    R(0) = 4;
    R(4) = 0;
    R(5) = R(3);
    gm_set_u32(R(3) + 4, R(4));
    R(7) = 0;
    gm_set_u32(R(3), R(4));
    ctx->ctr = R(0);
    for (;;) {
        R(6) = R(3) + R(7);
        gm_set_u32(R(5) + 1160, R(4));
        R(7) = R(7) + 8;
        gm_set_u8(R(6) + 1416, R(4));
        gm_set_u32(R(5) + 1164, R(4));
        gm_set_u8(R(6) + 1417, R(4));
        gm_set_u32(R(5) + 1168, R(4));
        gm_set_u8(R(6) + 1418, R(4));
        gm_set_u32(R(5) + 1172, R(4));
        gm_set_u8(R(6) + 1419, R(4));
        gm_set_u32(R(5) + 1176, R(4));
        gm_set_u8(R(6) + 1420, R(4));
        gm_set_u32(R(5) + 1180, R(4));
        gm_set_u8(R(6) + 1421, R(4));
        gm_set_u32(R(5) + 1184, R(4));
        gm_set_u8(R(6) + 1422, R(4));
        gm_set_u32(R(5) + 1188, R(4));
        gm_set_u8(R(6) + 1423, R(4));
        R(6) = R(3) + R(7);
        R(7) = R(7) + 8;
        gm_set_u32(R(5) + 1192, R(4));
        gm_set_u8(R(6) + 1416, R(4));
        gm_set_u32(R(5) + 1196, R(4));
        gm_set_u8(R(6) + 1417, R(4));
        gm_set_u32(R(5) + 1200, R(4));
        gm_set_u8(R(6) + 1418, R(4));
        gm_set_u32(R(5) + 1204, R(4));
        gm_set_u8(R(6) + 1419, R(4));
        gm_set_u32(R(5) + 1208, R(4));
        gm_set_u8(R(6) + 1420, R(4));
        gm_set_u32(R(5) + 1212, R(4));
        gm_set_u8(R(6) + 1421, R(4));
        gm_set_u32(R(5) + 1216, R(4));
        gm_set_u8(R(6) + 1422, R(4));
        gm_set_u32(R(5) + 1220, R(4));
        R(5) = R(5) + 64;
        gm_set_u8(R(6) + 1423, R(4));
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(0) = -1;
    gm_set_u8(R(3) + 1736, R(0));
}
/* 0x800E3BA0: setup__10dFlagMgr_cFb */
static void cf_flag_setup(GM_CTX) {
    I2_FN(0x800E3BA0u); R11_AT(32);
    NV_R(26, R(3));
    NV_R(27, R(4));
    if (CMPS(R(4), 0) != 0) {
        BL(0x800E3BC8u, hle_applyAndClearAllTimedActions__10dFlagMgr_cFv);
        R(0) = 8;
        R(4) = R(26);
        R(5) = R(26);
        LFS(0, F_0_CCD0);
        R(7) = 0;
        R(3) = 0;
        ctx->ctr = R(0);
        for (;;) {
            STFS(R(4) + 8, 0);
            R(6) = R(26) + R(7);
            R(7) = R(7) + 8;
            gm_set_u8(R(6) + 520, R(3));
            gm_set_u32(R(5) + 588, R(3));
            gm_set_u32(R(5) + 584, R(3));
            STFS(R(4) + 264, 0);
            gm_set_u8(R(6) + 1096, R(3));
            STFS(R(4) + 12, 0);
            gm_set_u8(R(6) + 521, R(3));
            gm_set_u32(R(5) + 596, R(3));
            gm_set_u32(R(5) + 592, R(3));
            STFS(R(4) + 268, 0);
            gm_set_u8(R(6) + 1097, R(3));
            STFS(R(4) + 16, 0);
            gm_set_u8(R(6) + 522, R(3));
            gm_set_u32(R(5) + 604, R(3));
            gm_set_u32(R(5) + 600, R(3));
            STFS(R(4) + 272, 0);
            gm_set_u8(R(6) + 1098, R(3));
            STFS(R(4) + 20, 0);
            gm_set_u8(R(6) + 523, R(3));
            gm_set_u32(R(5) + 612, R(3));
            gm_set_u32(R(5) + 608, R(3));
            STFS(R(4) + 276, 0);
            gm_set_u8(R(6) + 1099, R(3));
            STFS(R(4) + 24, 0);
            gm_set_u8(R(6) + 524, R(3));
            gm_set_u32(R(5) + 620, R(3));
            gm_set_u32(R(5) + 616, R(3));
            STFS(R(4) + 280, 0);
            gm_set_u8(R(6) + 1100, R(3));
            STFS(R(4) + 28, 0);
            gm_set_u8(R(6) + 525, R(3));
            gm_set_u32(R(5) + 628, R(3));
            gm_set_u32(R(5) + 624, R(3));
            STFS(R(4) + 284, 0);
            gm_set_u8(R(6) + 1101, R(3));
            STFS(R(4) + 32, 0);
            gm_set_u8(R(6) + 526, R(3));
            gm_set_u32(R(5) + 636, R(3));
            gm_set_u32(R(5) + 632, R(3));
            STFS(R(4) + 288, 0);
            gm_set_u8(R(6) + 1102, R(3));
            STFS(R(4) + 36, 0);
            gm_set_u8(R(6) + 527, R(3));
            gm_set_u32(R(5) + 644, R(3));
            gm_set_u32(R(5) + 640, R(3));
            R(5) = R(5) + 64;
            STFS(R(4) + 292, 0);
            R(4) = R(4) + 32;
            gm_set_u8(R(6) + 1103, R(3));
            if (--ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    NV_R(30, R(26) + 132);
    NV_R(28, 33);
    NV_R(31, 0);
    for (;;) {
        R(5) = R(28);
        R(4) = 1;
        R(3) = 0;
        BL(0x800E3CD4u, hle___shl2i);
        R(5) = ~R(3);
        R(0) = gm_u32(R(26));
        R(3) = gm_u32(R(26) + 4);
        R(4) = ~R(4);
        R(0) = R(0) & R(5);
        gm_set_u32(R(26), R(0));
        R(0) = R(3) & R(4);
        NV_R(29, R(26) + R(28));
        gm_set_u32(R(26) + 4, R(0));
        R(5) = R(28) + 1;
        R(4) = 1;
        R(3) = 0;
        gm_set_u32(R(30) + 1160, R(31));
        gm_set_u8(R(29) + 1416, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x800E3D14u, hle___shl2i);
        R(5) = ~R(3);
        R(0) = gm_u32(R(26));
        R(3) = gm_u32(R(26) + 4);
        R(4) = ~R(4);
        R(0) = R(0) & R(5);
        gm_set_u32(R(26), R(0));
        R(0) = R(3) & R(4);
        R(5) = R(28) + 2;
        gm_set_u32(R(26) + 4, R(0));
        R(4) = 1;
        R(3) = 0;
        gm_set_u32(R(30) + 1164, R(31));
        gm_set_u8(R(29) + 1417, R(31));
        gm_set_u32(R(30) + 1484, R(31));
        BL(0x800E3D50u, hle___shl2i);
        R(5) = ~R(3);
        R(0) = gm_u32(R(26));
        R(3) = gm_u32(R(26) + 4);
        R(4) = ~R(4);
        R(0) = R(0) & R(5);
        gm_set_u32(R(26), R(0));
        R(0) = R(3) & R(4);
        R(5) = R(28) + 3;
        gm_set_u32(R(26) + 4, R(0));
        R(4) = 1;
        R(3) = 0;
        gm_set_u32(R(30) + 1168, R(31));
        gm_set_u8(R(29) + 1418, R(31));
        gm_set_u32(R(30) + 1488, R(31));
        BL(0x800E3D8Cu, hle___shl2i);
        R(5) = ~R(3);
        R(0) = gm_u32(R(26));
        R(3) = gm_u32(R(26) + 4);
        R(4) = ~R(4);
        R(0) = R(0) & R(5);
        gm_set_u32(R(26), R(0));
        R(0) = R(3) & R(4);
        R(5) = R(28) + 4;
        gm_set_u32(R(26) + 4, R(0));
        R(4) = 1;
        R(3) = 0;
        gm_set_u32(R(30) + 1172, R(31));
        gm_set_u8(R(29) + 1419, R(31));
        gm_set_u32(R(30) + 1492, R(31));
        BL(0x800E3DC8u, hle___shl2i);
        R(5) = ~R(3);
        R(0) = gm_u32(R(26));
        R(3) = gm_u32(R(26) + 4);
        R(4) = ~R(4);
        R(0) = R(0) & R(5);
        gm_set_u32(R(26), R(0));
        R(0) = R(3) & R(4);
        R(5) = R(28) + 5;
        gm_set_u32(R(26) + 4, R(0));
        R(4) = 1;
        R(3) = 0;
        gm_set_u32(R(30) + 1176, R(31));
        gm_set_u8(R(29) + 1420, R(31));
        gm_set_u32(R(30) + 1496, R(31));
        BL(0x800E3E04u, hle___shl2i);
        R(5) = ~R(3);
        R(0) = gm_u32(R(26));
        R(3) = gm_u32(R(26) + 4);
        R(4) = ~R(4);
        R(0) = R(0) & R(5);
        gm_set_u32(R(26), R(0));
        R(0) = R(3) & R(4);
        NV_R(28, R(28) + 6);
        gm_set_u32(R(26) + 4, R(0));
        gm_set_u32(R(30) + 1180, R(31));
        gm_set_u8(R(29) + 1421, R(31));
        gm_set_u32(R(30) + 1500, R(31));
        NV_R(30, R(30) + 24);
        if (CMPS(R(28), 57) > 0) break;
        GM_LOOP();
    }
    R(5) = R(28);
    R(4) = 1;
    R(3) = 0;
    BL(0x800E3E50u, hle___shl2i);
    R(5) = ~R(3);
    R(0) = gm_u32(R(26));
    R(3) = gm_u32(R(26) + 4);
    R(4) = ~R(4);
    R(0) = R(0) & R(5);
    R(5) = R(28) << 2;
    R(3) = R(3) & R(4);
    gm_set_u32(R(26) + 4, R(3));
    R(4) = R(26) + R(5);
    R(5) = 0;
    gm_set_u32(R(26), R(0));
    R(3) = R(26) + R(28);
    gm_set_u32(R(4) + 1160, R(5));
    gm_set_u8(R(3) + 1416, R(5));
    gm_set_u32(R(4) + 1480, R(5));
    R(6) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(7) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = gm_u8(R(6) + 4622);
    R(0) = R(0) * 944;
    R(3) = R(7) + R(0);
    if (CMPS(R(0) = gm_u32(R(3) + 44), 0) == 0) {
        R(3) = R(5);
    }
    R(3) = gm_u32(R(3) + 12);
    R(4) = gm_u32(R(3) + 4);
    if (CMPS(R(27), 0) == 0) {
        R(0) = gm_u32(R(26));
        R(0) = R(0) | R(4);
        gm_set_u32(R(26), R(0));
    } else {
        R(0) = gm_u8(R(6) + 4622);
        R(0) = R(0) * 944;
        R(3) = R(7) + R(0);
        if (CMPS(R(0) = gm_u32(R(3) + 44), 0) == 0) {
            R(3) = 0;
        }
        R(3) = gm_u32(R(3) + 12);
        R(0) = gm_u32(R(3));
        gm_set_u32(R(26) + 4, R(0));
        gm_set_u32(R(26), R(4));
    }
}
/* 0x800E3F20: applyAndClearAllTimedActions__10dFlagMgr_cFv */
static void cf_flag_applyAndClearAllTimedActions(GM_CTX) {
    I2_FN(0x800E3F20u); R11_AT(32);
    NV_R(30, R(3));
    R(3) = 0;
    NV_R(28, R(30));
    NV_R(31, 0);
    NV_R(29, 0);
    for (;;) {
        if (CMPS(R(0) = gm_u32(R(28) + 1160), 0) != 0) {
            gm_set_u32(R(28) + 1160, R(29));
            NV_R(27, R(30) + R(31));
            gm_set_u32(R(28) + 1480, R(29));
            R(0) = gm_u8(R(27) + 1416);
            if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
                R(5) = R(31);
                R(4) = 1;
                R(3) = 0;
                BL(0x800E3FA8u, hle___shl2i);
                R(5) = ~R(3);
                R(0) = gm_u32(R(30));
                R(3) = gm_u32(R(30) + 4);
                R(4) = ~R(4);
                R(0) = R(0) & R(5);
                gm_set_u32(R(30), R(0));
                R(0) = R(3) & R(4);
                gm_set_u32(R(30) + 4, R(0));
            } else {
                R(5) = R(31);
                R(4) = 1;
                R(3) = 0;
                BL(0x800E3F7Cu, hle___shl2i);
                R(0) = gm_u32(R(30));
                R(5) = gm_u32(R(30) + 4);
                R(0) = R(0) | R(3);
                gm_set_u32(R(30), R(0));
                R(0) = R(5) | R(4);
                gm_set_u32(R(30) + 4, R(0));
            }
            gm_set_u8(R(27) + 1416, R(29));
            R(3) = 1;
        }
        NV_R(31, R(31) + 1);
        NV_R(28, R(28) + 4);
        if (CMPS(R(31), 64) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
        R(4) = 8;
        BL(0x800E3FF4u, fn_8019be60__11SndSceneMgrFi_8019BD20);
    }
}
/* 0x800E4010: execute__10dFlagMgr_cFv */
static void cf_flag_execute(GM_CTX) {
    I2_FN(0x800E4010u); R11_AT(32);
    NV_R(27, R(3));
    NV_R(28, 0);
    NV_R(29, R(27));
    NV_R(31, -1);
    NV_R(30, 0);
    for (;;) {
        if (CMPS(R(3) = gm_u32(R(29) + 1160), 0) != 0) {
            R(4) = R(3) - 1;
            gm_set_u32(R(29) + 1160, R(4));
            R(3) = gm_u32(DSTAGEACTORMGR_C_INSTANCE);
            if (CMPS(R(0) = gm_u8(R(3) + 3018), 0) == 0) {
                if (CMPS(R(4), 0) != 0) {
                    R(3) = R(27) + R(28);
                    R(0) = gm_u8(R(3) + 1416);
                    if (CMPS(R(0) = R(0) & 0x2u, 0) != 0) {
                        if (CMPS(R(4), 64) == 0 || CMPS(R(4), 128) == 0 || CMPS(R(4), 192) == 0) {
                            R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
                            R(4) = 171;
                            R(5) = 1;
                            BL(0x800E4178u, hle_startSystemSe__11SndAudioMgrFUiUl);
                        } else if (CMPS(R(0) = R(4) & 0x3Fu, 0) == 0) {
                            R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
                            R(4) = 170;
                            R(5) = 1;
                            BL(0x800E4194u, hle_startSystemSe__11SndAudioMgrFUiUl);
                        }
                    }
                } else {
                    gm_set_u8(R(27) + 1736, R(31));
                    if (CMPS(R(0) = gm_u32(R(29) + 1480), 0) == 0) {
                        R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
                        R(4) = 8;
                        BL(0x800E40D0u, fn_8019be60__11SndSceneMgrFi_8019BD20);
                    }
                    R(3) = R(27) + R(28);
                    R(0) = gm_u8(R(3) + 1416);
                    if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
                        R(5) = R(28);
                        R(4) = 1;
                        R(3) = 0;
                        BL(0x800E411Cu, hle___shl2i);
                        R(5) = ~R(3);
                        R(0) = gm_u32(R(27));
                        R(3) = gm_u32(R(27) + 4);
                        R(4) = ~R(4);
                        R(0) = R(0) & R(5);
                        gm_set_u32(R(27), R(0));
                        R(0) = R(3) & R(4);
                        gm_set_u32(R(27) + 4, R(0));
                    } else {
                        R(5) = R(28);
                        R(4) = 1;
                        R(3) = 0;
                        BL(0x800E40F0u, hle___shl2i);
                        R(0) = gm_u32(R(27));
                        R(5) = gm_u32(R(27) + 4);
                        R(0) = R(0) | R(3);
                        gm_set_u32(R(27), R(0));
                        R(0) = R(5) | R(4);
                        gm_set_u32(R(27) + 4, R(0));
                    }
                }
            } else {
                R(3) = gm_u32(SNDSCENEMGR_SINSTANCE);
                R(4) = 8;
                BL(0x800E4068u, fn_8019be60__11SndSceneMgrFi_8019BD20);
                R(5) = R(28);
                R(4) = 1;
                R(3) = 0;
                BL(0x800E4078u, hle___shl2i);
                R(5) = ~R(3);
                R(0) = gm_u32(R(27));
                R(3) = gm_u32(R(27) + 4);
                R(4) = ~R(4);
                R(0) = R(0) & R(5);
                gm_set_u32(R(27), R(0));
                R(0) = R(3) & R(4);
                R(3) = R(27) + R(28);
                gm_set_u32(R(27) + 4, R(0));
                gm_set_u32(R(29) + 1160, R(30));
                gm_set_u8(R(3) + 1416, R(30));
                gm_set_u8(R(27) + 1736, R(31));
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 4);
        if (CMPS(R(28), 64) >= 0) return;
        GM_LOOP();
    }
}
/* 0x800E41C0: set__10dFlagMgr_cFUcibbbUi */
static void cf_flag_set(GM_CTX) {
    I2_FN(0x800E41C0u); R11_AT(32);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(8));
    NV_R(31, R(9));
    if (CMPS(R(6), 0) != 0) {
        if (CMPS(R(5), 0) == 0) {
            R(5) = R(28);
            R(4) = 1;
            R(3) = 0;
            BL(0x800E4434u, hle___shl2i);
            R(0) = gm_u32(R(27));
            R(5) = gm_u32(R(27) + 4);
            R(0) = R(0) | R(3);
            gm_set_u32(R(27), R(0));
            R(0) = R(5) | R(4);
            gm_set_u32(R(27) + 4, R(0));
        } else if (CMPS(R(7), 0) != 0) {
            R(5) = R(28);
            R(4) = 1;
            R(3) = 0;
            BL(0x800E43B8u, hle___shl2i);
            R(0) = gm_u32(R(27));
            R(3) = ~R(3);
            R(5) = gm_u32(R(27) + 4);
            R(4) = ~R(4);
            R(3) = R(0) & R(3);
            gm_set_u32(R(27), R(3));
            R(0) = R(5) & R(4);
            R(6) = (R(28) << 2) & 0x3FCu;
            gm_set_u32(R(27) + 4, R(0));
            R(0) = R(29) * 10;
            R(4) = R(27) + R(6);
            gm_set_u32(R(4) + 1160, R(0));
            R(3) = R(27) + R(28);
            gm_set_u32(R(4) + 1480, R(31));
            R(0) = gm_u8(R(3) + 1416);
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 1416, R(0));
            if (CMPS(R(30), 0) == 0) {
                R(0) = gm_u8(R(3) + 1416);
                R(0) = R(0) & 0xFDu;
                CR0(ctx, R(0));
                gm_set_u8(R(3) + 1416, R(0));
            } else {
                R(0) = gm_u8(R(3) + 1416);
                R(0) = R(0) | 0x2u;
                gm_set_u8(R(3) + 1416, R(0));
            }
        } else {
            R(5) = R(28);
            R(4) = 1;
            R(3) = 0;
            BL(0x800E4344u, hle___shl2i);
            R(5) = gm_u32(R(27));
            R(7) = (R(28) << 2) & 0x3FCu;
            R(6) = gm_u32(R(27) + 4);
            R(0) = R(29) * 10;
            R(3) = R(5) | R(3);
            gm_set_u32(R(27), R(3));
            R(3) = R(6) | R(4);
            gm_set_u32(R(27) + 4, R(3));
            R(4) = R(27) + R(7);
            gm_set_u32(R(4) + 1160, R(0));
            R(3) = R(27) + R(28);
            gm_set_u32(R(4) + 1480, R(31));
            R(0) = gm_u8(R(3) + 1416);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 1416, R(0));
            if (CMPS(R(30), 0) == 0) {
                R(0) = gm_u8(R(3) + 1416);
                R(0) = R(0) & 0xFDu;
                CR0(ctx, R(0));
                gm_set_u8(R(3) + 1416, R(0));
            } else {
                R(0) = gm_u8(R(3) + 1416);
                R(0) = R(0) | 0x2u;
                gm_set_u8(R(3) + 1416, R(0));
            }
        }
    } else if (CMPS(R(5), 0) == 0) {
        R(5) = R(28);
        R(4) = 1;
        R(3) = 0;
        BL(0x800E4300u, hle___shl2i);
        R(5) = ~R(3);
        R(0) = gm_u32(R(27));
        R(3) = gm_u32(R(27) + 4);
        R(4) = ~R(4);
        R(0) = R(0) & R(5);
        gm_set_u32(R(27), R(0));
        R(0) = R(3) & R(4);
        gm_set_u32(R(27) + 4, R(0));
    } else if (CMPS(R(7), 0) != 0) {
        R(5) = R(28);
        R(4) = 1;
        R(3) = 0;
        BL(0x800E428Cu, hle___shl2i);
        R(5) = gm_u32(R(27));
        R(7) = (R(28) << 2) & 0x3FCu;
        R(6) = gm_u32(R(27) + 4);
        R(0) = R(29) * 10;
        R(3) = R(5) | R(3);
        gm_set_u32(R(27), R(3));
        R(3) = R(6) | R(4);
        gm_set_u32(R(27) + 4, R(3));
        R(4) = R(27) + R(7);
        gm_set_u32(R(4) + 1160, R(0));
        R(3) = R(27) + R(28);
        gm_set_u32(R(4) + 1480, R(31));
        R(0) = gm_u8(R(3) + 1416);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 1416, R(0));
        if (CMPS(R(30), 0) == 0) {
            R(0) = gm_u8(R(3) + 1416);
            R(0) = R(0) & 0xFDu;
            CR0(ctx, R(0));
            gm_set_u8(R(3) + 1416, R(0));
        } else {
            R(0) = gm_u8(R(3) + 1416);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(3) + 1416, R(0));
        }
    } else {
        R(5) = R(28);
        R(4) = 1;
        R(3) = 0;
        BL(0x800E4210u, hle___shl2i);
        R(0) = gm_u32(R(27));
        R(3) = ~R(3);
        R(5) = gm_u32(R(27) + 4);
        R(4) = ~R(4);
        R(3) = R(0) & R(3);
        gm_set_u32(R(27), R(3));
        R(0) = R(5) & R(4);
        R(6) = (R(28) << 2) & 0x3FCu;
        gm_set_u32(R(27) + 4, R(0));
        R(0) = R(29) * 10;
        R(4) = R(27) + R(6);
        gm_set_u32(R(4) + 1160, R(0));
        R(3) = R(27) + R(28);
        gm_set_u32(R(4) + 1480, R(31));
        R(0) = gm_u8(R(3) + 1416);
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 1416, R(0));
        if (CMPS(R(30), 0) == 0) {
            R(0) = gm_u8(R(3) + 1416);
            R(0) = R(0) & 0xFDu;
            CR0(ctx, R(0));
            gm_set_u8(R(3) + 1416, R(0));
        } else {
            R(0) = gm_u8(R(3) + 1416);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(3) + 1416, R(0));
        }
    }
}
/* 0x800E4470: findLowestFlagInSet__10dFlagMgr_cFUiUl */
static void cf_flag_findLowestFlagInSet(GM_CTX) {
    R(0) = 16;
    R(8) = 1;
    R(7) = 0;
    R(9) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(4) = R(6) & R(8);
        R(3) = R(5) & R(7);
        if (CMPS(R(3) = R(4) | R(3), 0) != 0) break;
        R(0) = R(8) << 1;
        R(7) = R(7) << 1;
        R(7) = RLWIMI(R(7), R(8), 1, 0x1u);
        R(9) = R(9) + 1;
        R(4) = R(6) & R(0);
        R(8) = R(0);
        R(3) = R(5) & R(7);
        if (CMPS(R(3) = R(4) | R(3), 0) != 0) {
            R(3) = R(9) & 0xFFu;
            return;
        }
        R(0) = R(0) << 1;
        R(7) = R(7) << 1;
        R(7) = RLWIMI(R(7), R(8), 1, 0x1u);
        R(9) = R(9) + 1;
        R(4) = R(6) & R(0);
        R(8) = R(0);
        R(3) = R(5) & R(7);
        if (CMPS(R(3) = R(4) | R(3), 0) != 0) {
            R(3) = R(9) & 0xFFu;
            return;
        }
        R(0) = R(0) << 1;
        R(7) = R(7) << 1;
        R(7) = RLWIMI(R(7), R(8), 1, 0x1u);
        R(9) = R(9) + 1;
        R(4) = R(6) & R(0);
        R(8) = R(0);
        R(3) = R(5) & R(7);
        if (CMPS(R(3) = R(4) | R(3), 0) != 0) {
            R(3) = R(9) & 0xFFu;
            return;
        }
        R(0) = R(0) << 1;
        R(7) = R(7) << 1;
        R(7) = RLWIMI(R(7), R(8), 1, 0x1u);
        R(9) = R(9) + 1;
        R(8) = R(0);
        if (--ctx->ctr == 0) {
            R(3) = 255;
            return;
        }
        GM_LOOP();
    }
    R(3) = R(9) & 0xFFu;
}
/* 0x800E4550: setSpecial__10dFlagMgr_cFUcffUcUiUl */
static void cf_flag_setSpecial(GM_CTX) {
    R(6) = R(4) << 2;
    R(0) = R(4) << 3;
    R(6) = R(3) + R(6);
    R(4) = R(3) + R(4);
    STFS(R(6) + 8, 1);
    R(3) = R(3) + R(0);
    R(0) = 1;
    gm_set_u8(R(4) + 520, R(5));
    gm_set_u32(R(3) + 588, R(8));
    gm_set_u32(R(3) + 584, R(7));
    STFS(R(6) + 264, 2);
    gm_set_u8(R(4) + 1096, R(0));
}
/* 0x800E4590: get8__10dFlagMgr_cFUc */
static void cf_flag_get8(GM_CTX) {
    R(0) = R(4) << 2;
    R(3) = R(3) + R(0);
    LFS(1, R(3) + 8);
}
/* 0x800E45A0: get108__10dFlagMgr_cFUc */
static void cf_flag_get108(GM_CTX) {
    R(0) = R(4) << 2;
    R(3) = R(3) + R(0);
    LFS(1, R(3) + 264);
}
/* 0x800E45B0: get208__10dFlagMgr_cFUc */
static void cf_flag_get208(GM_CTX) {
    R(3) = R(3) + R(4);
    R(3) = gm_u8(R(3) + 520);
}
/* 0x800E45C0: get248__10dFlagMgr_cFUc */
static void cf_flag_get248(GM_CTX) {
    R(0) = R(4) << 3;
    R(4) = R(3) + R(0);
    R(3) = gm_u32(R(4) + 584);
    R(4) = gm_u32(R(4) + 588);
}
/* 0x800E45E0: get448__10dFlagMgr_cFUc */
static void cf_flag_get448(GM_CTX) {
    R(3) = R(3) + R(4);
    R(3) = gm_u8(R(3) + 1096);
}
/* 0x8010AF40: dGoalManager_c's build function (GOAL_MANAGER's profile) */
static void cf_gm_build(GM_CTX) {
    I2_FN(0x8010AF40u);
    R(3) = 184;
    BL(0x8010AF54u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8010AF60u, hle_fn_8010AF70);   /* dGoalManager_c::dGoalManager_c */
    }
}
/* 0x8010AF70: dGoalManager_c::dGoalManager_c() */
static void cf_gm_ct(GM_CTX) {
    I2_FN(0x8010AF70u);
    NV_R(31, R(3));
    BL(0x8010AF88u, __ct__7dBase_cFv_8006C420);
    R(3) = VTBL_dGoalManager_c;
    R(10) = VTBL_S_STATE_MGR_D_GOAL_MANAGER;
    R(9) = D_802FEAF8;
    R(8) = VTBL_SF_STATE_FCT_D_GOAL_MANAGER;
    R(7) = VTBL_SF_STATE_D_GOAL_MANAGER;
    R(0) = 0;
    gm_set_u32(R(31) + 96, R(3));
    R(5) = R(31) + 124;
    R(4) = R(31) + 120;
    R(3) = R(31) + 140;
    gm_set_u32(R(31) + 116, R(10));
    R(6) = SID_GM_START_WAIT;
    gm_set_u32(R(31) + 120, R(9));
    gm_set_u32(R(31) + 124, R(8));
    gm_set_u32(R(31) + 128, R(7));
    gm_set_u32(R(31) + 132, R(31));
    gm_set_u32(R(31) + 136, R(0));
    BL(0x8010AFE8u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = R(31);
    R(4) = VTBL_SF_STATE_MGR_D_GOAL_MANAGER;
    gm_set_u32(R(31) + 116, R(4));
    gm_set_u32(D_8042A2C4, R(31));
}
/* 0x8010B010: sFState_c<dGoalManager_c>::the destructor */
static void cf_gm_state_dt(GM_CTX) {
    I2_FN(0x8010B010u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
    } else {
        BL(0x8010B038u, __dl__FPv_802B9280);
        R(3) = R(31);
    }
}
/* 0x8010B050: sFStateFct_c<dGoalManager_c>::the destructor */
static void cf_gm_stfct_dt(GM_CTX) {
    I2_FN(0x8010B050u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
    } else {
        BL(0x8010B078u, __dl__FPv_802B9280);
        R(3) = R(31);
    }
}
/* 0x8010B090: sStateMgr_c<dGoalManager_c>::the destructor */
static void cf_gm_stmgrb_dt(GM_CTX) {
    I2_FN(0x8010B090u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        ADDIC(3, 3, 24);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x8010B0C4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8010B0D4u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x8010B0F0: sFStateMgr_c<dGoalManager_c>::the destructor */
static void cf_gm_stmgr_dt(GM_CTX) {
    I2_FN(0x8010B0F0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        if (!CR_BIT(ctx, 2) && (ADDIC(3, 3, 24), CMPS(R(3), 0) != 0)) {
            R(4) = 0;
            BL(0x8010B128u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8010B138u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x8010B160: dGoalManager_c::~dGoalManager_c() */
static void cf_gm_dt(GM_CTX) {
    I2_FN(0x8010B160u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        ADDIC(3, 3, 116);
        R(0) = 0;
        gm_set_u32(D_8042A2C4, R(0));
        if (CMPS(R(3), 0) != 0 && !CR_BIT(ctx, 2) && (ADDIC(3, 3, 24), CMPS(R(3), 0) != 0)) {
            R(4) = 0;
            BL(0x8010B1A8u, hle___dt__15dStateMgrBase_cFv);
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x8010B1B4u, __dt__7dBase_cFv_8006C490);
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8010B1C4u, hle__Z17FreeFromGameHeap1Pv);
            R(3) = R(30);
        }
    }
}
/* 0x8010B1E0: dGoalManager_c::create() */
static void cf_gm_create(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 180, R(0));
    R(3) = 1;
}
/* 0x8010B1F0: dGoalManager_c::execute() */
static void cf_gm_execute(GM_CTX) {
    I2_FN(0x8010B1F0u);
    LWZU(12, 3, R(3) + 116);
    R(12) = gm_u32(R(12) + 16);
    VCALL(12, 0x8010B20Cu);
    R(3) = 1;
}
/* 0x8010B220: sFStateMgr_c<dGoalManager_c>::executeState() */
static void cf_gm_stmgr_executeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8010B230: dGoalManager_c::draw() */
static void cf_gm_draw(GM_CTX) {
    R(3) = 1;
}
/* 0x8010B240: dGoalManager_c::doDelete() */
static void cf_gm_doDelete(GM_CTX) {
    R(3) = 1;
}
/* 0x8010B250: void dGoalManager_c::initializeState_StartWait() */
static void cf_gm_initializeState_StartWait(GM_CTX) {
    /* (empty) */
}
/* 0x8010B260: void dGoalManager_c::executeState_StartWait() */
static void cf_gm_executeState_StartWait(GM_CTX) {
    R(4) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    R(0) = gm_u32(R(4) + 16);
    if (CMPS(R(0) = R(0) & 0x8u, 0) != 0) {
        LWZU(12, 3, R(3) + 116);
        R(4) = SID_GM_KI_ME_POSE_START_WAIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}
/* 0x8010B290: sFStateMgr_c<dGoalManager_c>::changeState() */
static void cf_gm_stmgr_changeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8010B2A0: void dGoalManager_c::finalizeState_StartWait() */
static void cf_gm_finalizeState_StartWait(GM_CTX) {
    /* (empty) */
}
/* 0x8010B2B0: void dGoalManager_c::initializeState_KiMePoseStartWait() */
static void cf_gm_initializeState_KiMePoseStartWait(GM_CTX) {
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    hle_fn_8005C130(ctx, base);
}
/* 0x8010B2C0: void dGoalManager_c::executeState_KiMePoseStartWait() */
static void cf_gm_executeState_KiMePoseStartWait(GM_CTX) {
    I2_FN(0x8010B2C0u);
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, gm_u32(DAPYDEMOMNG_C_MSPINSTANCE));
    for (;;) {
        R(3) = R(30);
        BL(0x8010B2ECu, hle_PlayerEnterCheck__8dGameComFi);
        if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(R(31) + 16), CMPS(R(0) = R(0) & 0x10u, 0) == 0)) return;
        if (CMPS(R(30) = R(30) + 1, 4) >= 0) break;
        GM_LOOP();
    }
    R(5) = gm_u32(R(29) + 176);
    R(0) = 1;
    R(3) = R(29) + 116;
    gm_set_u8(R(5) + 885, R(0));
    R(4) = SID_GM_KI_ME_POSE;
    R(12) = gm_u32(R(29) + 116);
    R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
    VCALL(12, 0x8010B334u);
}
/* 0x8010B350: void dGoalManager_c::finalizeState_KiMePoseStartWait() */
static void cf_gm_finalizeState_KiMePoseStartWait(GM_CTX) {
    /* (empty) */
}
/* 0x8010B360: void dGoalManager_c::initializeState_KiMePose() */
static void cf_gm_initializeState_KiMePose(GM_CTX) {
    /* (empty) */
}
/* 0x8010B370: void dGoalManager_c::executeState_KiMePose() */
static void cf_gm_executeState_KiMePose(GM_CTX) {
    I2_FN(0x8010B370u);
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, gm_u32(DAPYDEMOMNG_C_MSPINSTANCE));
    for (;;) {
        R(3) = R(30);
        BL(0x8010B39Cu, hle_PlayerEnterCheck__8dGameComFi);
        if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(R(31) + 16), CMPS(R(0) = R(0) & 0x10u, 0) != 0)) return;
        if (CMPS(R(30) = R(30) + 1, 4) >= 0) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(29) + 116);
    R(3) = R(29) + 116;
    R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
    R(4) = SID_GM_MESSAGE_ON_STAGE;
    VCALL(12, 0x8010B3D8u);
}
/* 0x8010B400: void dGoalManager_c::finalizeState_KiMePose() */
static void cf_gm_finalizeState_KiMePose(GM_CTX) {
    /* (empty) */
}
/* 0x8010B410: void dGoalManager_c::initializeState_MessageOnStage() */
static void cf_gm_initializeState_MessageOnStage(GM_CTX) {
    /* (empty) */
}
/* 0x8010B420: void dGoalManager_c::executeState_MessageOnStage() */
static void cf_gm_executeState_MessageOnStage(GM_CTX) {
    I2_FN(0x8010B420u);
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + 176));
    for (;;) {
        if (CMPS(R(30), 1) != 0
            && (R(4) = R(30),
                R(3) = R(31) + 112,
                BL(0x8010B458u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi),
                CMPS(R(3), 0) != 0)) {
            R(0) = 1;
            break;
        }
        if (CMPS(R(30) = R(30) + 1, 3) >= 0) {
            R(0) = 0;
            break;
        }
        GM_LOOP();
    }
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(29) + 116);
        R(3) = R(29) + 116;
        R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
        R(4) = SID_GM_SCORE_CALC;
        VCALL(12, 0x8010B49Cu);
    }
}
/* 0x8010B4C0: void dGoalManager_c::finalizeState_MessageOnStage() */
static void cf_gm_finalizeState_MessageOnStage(GM_CTX) {
    /* (empty) */
}
/* 0x8010B4D0: void dGoalManager_c::initializeState_ScoreCalc() */
static void cf_gm_initializeState_ScoreCalc(GM_CTX) {
    /* (empty) */
}
/* 0x8010B4E0: void dGoalManager_c::executeState_ScoreCalc() */
static void cf_gm_executeState_ScoreCalc(GM_CTX) {
    LWZU(12, 3, R(3) + 116);
    R(4) = SID_GM_MESSAGE_EXIT;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8010B500: void dGoalManager_c::finalizeState_ScoreCalc() */
static void cf_gm_finalizeState_ScoreCalc(GM_CTX) {
    R(3) = gm_u32(D_80429FB0);
    fn_800CEB80(ctx, base);
}
/* 0x8010B510: void dGoalManager_c::initializeState_MessageDisp() */
static void cf_gm_initializeState_MessageDisp(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 180, R(0));
}
/* 0x8010B520: void dGoalManager_c::executeState_MessageDisp() */
static void cf_gm_executeState_MessageDisp(GM_CTX) {
    R(4) = gm_u32(R(3) + 180);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 180, R(0));
    if (CMPS(R(0), 30) >= 0) {
        LWZU(12, 3, R(3) + 116);
        R(4) = SID_GM_MESSAGE_EXIT;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}
/* 0x8010B550: void dGoalManager_c::finalizeState_MessageDisp() */
static void cf_gm_finalizeState_MessageDisp(GM_CTX) {
    /* (empty) */
}
/* 0x8010B560: void dGoalManager_c::initializeState_MessageExit() */
static void cf_gm_initializeState_MessageExit(GM_CTX) {
    R(3) = gm_u32(R(3) + 176);
    R(0) = 1;
    gm_set_u8(R(3) + 886, R(0));
}
/* 0x8010B570: void dGoalManager_c::executeState_MessageExit() */
static void cf_gm_executeState_MessageExit(GM_CTX) {
    I2_FN(0x8010B570u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 176);
    if (CMPS(R(0) = gm_u8(R(4) + 886), 0) != 0) {
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        BL(0x8010B59Cu, hle_fn_8005C1A0);
        R(5) = gm_u32(D_8042A328);
        R(0) = 1;
        R(3) = R(31) + 116;
        gm_set_u8(R(5) + 1100, R(0));
        R(4) = SID_GM_CLEAR_WAIT;
        R(12) = gm_u32(R(31) + 116);
        R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
        VCALL(12, 0x8010B5C4u);
    }
}
/* 0x8010B5E0: void dGoalManager_c::finalizeState_MessageExit() */
static void cf_gm_finalizeState_MessageExit(GM_CTX) {
    /* (empty) */
}
/* 0x8010B5F0: void dGoalManager_c::initializeState_ClearWait() */
static void cf_gm_initializeState_ClearWait(GM_CTX) {
    I2_FN(0x8010B5F0u);
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    BL(0x8010B614u, hle_fn_8005B7D0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
        BL(0x8010B630u, hle_setMultiCourseClear__8dGameComFi);
    } else {
        R(3) = 3;
        BL(0x8010B624u, hle_setMultiCourseClear__8dGameComFi);
    }
    if (CMPS(R(29) = gm_u32(D_80429FB0), 0) != 0) {
        NV_R(30, DAPYMNG_C_MPLAYERTYPE);
        NV_R(28, 0);
        NV_R(31, DAPYMNG_C_MREST);
        for (;;) {
            R(0) = gm_u32(R(30));
            R(3) = R(29);
            R(5) = R(28);
            R(0) = R(0) << 2;
            R(4) = gm_u32(R(31) + R(0));
            BL(0x8010B668u, fn_800CE940);
            NV_R(28, R(28) + 1);
            NV_R(30, R(30) + 4);
            if (CMPS(R(28), 4) >= 0) return;
            GM_LOOP();
        }
    }
}
/* 0x8010B6A0: void dGoalManager_c::executeState_ClearWait() */
static void cf_gm_executeState_ClearWait(GM_CTX) {
    /* (empty) */
}
/* 0x8010B6B0: void dGoalManager_c::finalizeState_ClearWait() */
static void cf_gm_finalizeState_ClearWait(GM_CTX) {
    /* (empty) */
}
/* 0x8010B6C0: sFStateFct_c<dGoalManager_c>::build() */
static void cf_gm_stfct_build(GM_CTX) {
    I2_FN(0x8010B6C0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31));
    R(12) = gm_u32(R(12) + 12);
    VCALL(12, 0x8010B6F0u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    }
}
/* 0x8010B720: sFStateFct_c<dGoalManager_c>::dispose() */
static void cf_gm_stfct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4), R(0));
}
/* 0x8010B730: sFState_c<dGoalManager_c>::initialize() */
static void cf_gm_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8010B750: sFState_c<dGoalManager_c>::execute() */
static void cf_gm_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8010B770: sFState_c<dGoalManager_c>::finalize() */
static void cf_gm_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8010B790: sFStateMgr_c<dGoalManager_c>::initializeState() */
static void cf_gm_stmgr_initializeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8010B7A0: sFStateMgr_c<dGoalManager_c>::finalizeState() */
static void cf_gm_stmgr_finalizeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8010B7B0: sFStateMgr_c<dGoalManager_c>::refreshState() */
static void cf_gm_stmgr_refreshState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8010B7C0: sFStateMgr_c<dGoalManager_c>::getState() */
static void cf_gm_stmgr_getState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8010B7D0: sFStateMgr_c<dGoalManager_c>::getNewStateID() */
static void cf_gm_stmgr_getNewStateID(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8010B7E0: sFStateMgr_c<dGoalManager_c>::getStateID() */
static void cf_gm_stmgr_getStateID(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8010B7F0: sFStateMgr_c<dGoalManager_c>::getOldStateID() */
static void cf_gm_stmgr_getOldStateID(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8010B890: the static init: the state IDs, the unit's static object */
static void cf_gm_sinit(GM_CTX) {
    I2_FN(0x8010B890u); R11_AT(336);
    const gptr sp = gm_frame_sp;
    LFS(2, F_2160_D2F8);
    NV_R(29, D_803222C0);
    LFS(1, F_NEG_30_D2FC);
    R(6) = D_803222C0;
    LFS(0, F_NEG_478_D300);
    R(0) = gm_u32(D_8042CF6C);
    NV_R(28, D_80374C78);
    gm_set_u32(D_803222C0 + 12, R(0));
    R(4) = FN_8010BF10;
    R(5) = D_80374C78;
    R(3) = 0;
    STFS(sp + 296, 2);
    STFS(sp + 300, 1);
    STFS(sp + 304, 0);
    STFS(D_803222C0 + 24, 2);
    STFS(D_803222C0 + 28, 1);
    STFS(D_803222C0 + 32, 0);
    BL(0x8010B8F8u, __register_global_object_802DC780);
    R(7) = PMF_GM_START_WAIT;
    R(6) = D_803222C0 + 412;
    R(5) = D_803222C0 + 424;
    NV_R(30, gm_u32(D_8042CF84));
    NV_R(27, gm_u32(PMF_GM_START_WAIT));
    R(4) = D_803222C0 + 688;
    R(12) = gm_u32(D_803222C0 + 404);
    R(3) = SID_GM_START_WAIT;
    R(11) = gm_u32(D_803222C0 + 408);
    R(10) = gm_u32(D_803222C0 + 412);
    R(9) = gm_u32(D_803222C0 + 416);
    R(8) = gm_u32(D_803222C0 + 420);
    R(7) = gm_u32(D_803222C0 + 424);
    R(6) = gm_u32(D_803222C0 + 428);
    R(0) = gm_u32(D_803222C0 + 432);
    gm_set_u32(D_8042A2C0, R(30));
    gm_set_u32(sp + 260, R(27));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x8010B960u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_GM_START_WAIT;
    NV_R(27, gm_u32(sp + 284));
    NV_R(30, VTBL_SF_STATE_ID_D_GOAL_MANAGER);
    R(12) = gm_u32(sp + 288);
    NV_R(31, GM_HA(FN_8010BF30));
    R(11) = gm_u32(sp + 292);
    R(4) = FN_8010BF30;
    R(10) = gm_u32(sp + 272);
    R(5) = D_80374C78 + 12;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(SID_GM_START_WAIT, R(30));
    gm_set_u32(D_80374C78 + 36, R(27));
    gm_set_u32(D_80374C78 + 40, R(12));
    gm_set_u32(D_80374C78 + 44, R(11));
    gm_set_u32(D_80374C78 + 48, R(10));
    gm_set_u32(D_80374C78 + 52, R(9));
    gm_set_u32(D_80374C78 + 56, R(8));
    gm_set_u32(D_80374C78 + 60, R(7));
    gm_set_u32(D_80374C78 + 64, R(6));
    gm_set_u32(D_80374C78 + 68, R(0));
    BL(0x8010B9C8u, __register_global_object_802DC780);
    R(3) = PMF_GM_KI_ME_POSE;
    R(6) = D_803222C0 + 448;
    R(5) = D_803222C0 + 460;
    NV_R(27, gm_u32(PMF_GM_KI_ME_POSE));
    R(12) = gm_u32(D_803222C0 + 440);
    R(4) = D_803222C0 + 724;
    R(11) = gm_u32(D_803222C0 + 444);
    R(3) = SID_GM_KI_ME_POSE;
    R(10) = gm_u32(D_803222C0 + 448);
    R(9) = gm_u32(D_803222C0 + 452);
    R(8) = gm_u32(D_803222C0 + 456);
    R(7) = gm_u32(D_803222C0 + 460);
    R(6) = gm_u32(D_803222C0 + 464);
    R(0) = gm_u32(D_803222C0 + 468);
    gm_set_u32(sp + 224, R(27));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x8010BA28u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_GM_KI_ME_POSE;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = FN_8010BF30;
    R(11) = gm_u32(sp + 256);
    R(5) = D_80374C78 + 72;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(SID_GM_KI_ME_POSE, R(30));
    gm_set_u32(D_80374C78 + 100, R(27));
    gm_set_u32(D_80374C78 + 104, R(12));
    gm_set_u32(D_80374C78 + 108, R(11));
    gm_set_u32(D_80374C78 + 112, R(10));
    gm_set_u32(D_80374C78 + 116, R(9));
    gm_set_u32(D_80374C78 + 120, R(8));
    gm_set_u32(D_80374C78 + 124, R(7));
    gm_set_u32(D_80374C78 + 128, R(6));
    gm_set_u32(D_80374C78 + 132, R(0));
    BL(0x8010BA84u, __register_global_object_802DC780);
    R(3) = PMF_GM_KI_ME_POSE_START_WAIT;
    R(6) = D_803222C0 + 484;
    R(5) = D_803222C0 + 496;
    NV_R(27, gm_u32(PMF_GM_KI_ME_POSE_START_WAIT));
    R(12) = gm_u32(D_803222C0 + 476);
    R(4) = D_803222C0 + 760;
    R(11) = gm_u32(D_803222C0 + 480);
    R(3) = SID_GM_KI_ME_POSE_START_WAIT;
    R(10) = gm_u32(D_803222C0 + 484);
    R(9) = gm_u32(D_803222C0 + 488);
    R(8) = gm_u32(D_803222C0 + 492);
    R(7) = gm_u32(D_803222C0 + 496);
    R(6) = gm_u32(D_803222C0 + 500);
    R(0) = gm_u32(D_803222C0 + 504);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x8010BAE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_GM_KI_ME_POSE_START_WAIT;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = FN_8010BF30;
    R(11) = gm_u32(sp + 220);
    R(5) = D_80374C78 + 136;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(SID_GM_KI_ME_POSE_START_WAIT, R(30));
    gm_set_u32(D_80374C78 + 164, R(27));
    gm_set_u32(D_80374C78 + 168, R(12));
    gm_set_u32(D_80374C78 + 172, R(11));
    gm_set_u32(D_80374C78 + 176, R(10));
    gm_set_u32(D_80374C78 + 180, R(9));
    gm_set_u32(D_80374C78 + 184, R(8));
    gm_set_u32(D_80374C78 + 188, R(7));
    gm_set_u32(D_80374C78 + 192, R(6));
    gm_set_u32(D_80374C78 + 196, R(0));
    BL(0x8010BB40u, __register_global_object_802DC780);
    R(3) = PMF_GM_MESSAGE_ON_STAGE;
    R(6) = D_803222C0 + 520;
    R(5) = D_803222C0 + 532;
    NV_R(27, gm_u32(PMF_GM_MESSAGE_ON_STAGE));
    R(12) = gm_u32(D_803222C0 + 512);
    R(4) = D_803222C0 + 804;
    R(11) = gm_u32(D_803222C0 + 516);
    R(3) = SID_GM_MESSAGE_ON_STAGE;
    R(10) = gm_u32(D_803222C0 + 520);
    R(9) = gm_u32(D_803222C0 + 524);
    R(8) = gm_u32(D_803222C0 + 528);
    R(7) = gm_u32(D_803222C0 + 532);
    R(6) = gm_u32(D_803222C0 + 536);
    R(0) = gm_u32(D_803222C0 + 540);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x8010BBA0u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_GM_MESSAGE_ON_STAGE;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = FN_8010BF30;
    R(11) = gm_u32(sp + 184);
    R(5) = D_80374C78 + 200;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(SID_GM_MESSAGE_ON_STAGE, R(30));
    gm_set_u32(D_80374C78 + 228, R(27));
    gm_set_u32(D_80374C78 + 232, R(12));
    gm_set_u32(D_80374C78 + 236, R(11));
    gm_set_u32(D_80374C78 + 240, R(10));
    gm_set_u32(D_80374C78 + 244, R(9));
    gm_set_u32(D_80374C78 + 248, R(8));
    gm_set_u32(D_80374C78 + 252, R(7));
    gm_set_u32(D_80374C78 + 256, R(6));
    gm_set_u32(D_80374C78 + 260, R(0));
    BL(0x8010BBFCu, __register_global_object_802DC780);
    R(3) = PMF_GM_SCORE_CALC;
    R(6) = D_803222C0 + 556;
    R(5) = D_803222C0 + 568;
    NV_R(27, gm_u32(PMF_GM_SCORE_CALC));
    R(12) = gm_u32(D_803222C0 + 548);
    R(4) = D_803222C0 + 844;
    R(11) = gm_u32(D_803222C0 + 552);
    R(3) = SID_GM_SCORE_CALC;
    R(10) = gm_u32(D_803222C0 + 556);
    R(9) = gm_u32(D_803222C0 + 560);
    R(8) = gm_u32(D_803222C0 + 564);
    R(7) = gm_u32(D_803222C0 + 568);
    R(6) = gm_u32(D_803222C0 + 572);
    R(0) = gm_u32(D_803222C0 + 576);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x8010BC5Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_GM_SCORE_CALC;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = FN_8010BF30;
    R(11) = gm_u32(sp + 148);
    R(5) = D_80374C78 + 264;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(SID_GM_SCORE_CALC, R(30));
    gm_set_u32(D_80374C78 + 292, R(27));
    gm_set_u32(D_80374C78 + 296, R(12));
    gm_set_u32(D_80374C78 + 300, R(11));
    gm_set_u32(D_80374C78 + 304, R(10));
    gm_set_u32(D_80374C78 + 308, R(9));
    gm_set_u32(D_80374C78 + 312, R(8));
    gm_set_u32(D_80374C78 + 316, R(7));
    gm_set_u32(D_80374C78 + 320, R(6));
    gm_set_u32(D_80374C78 + 324, R(0));
    BL(0x8010BCB8u, __register_global_object_802DC780);
    R(3) = PMF_GM_MESSAGE_DISP;
    R(6) = D_803222C0 + 592;
    R(5) = D_803222C0 + 604;
    NV_R(27, gm_u32(PMF_GM_MESSAGE_DISP));
    R(12) = gm_u32(D_803222C0 + 584);
    R(4) = D_803222C0 + 880;
    R(11) = gm_u32(D_803222C0 + 588);
    R(3) = SID_GM_MESSAGE_DISP;
    R(10) = gm_u32(D_803222C0 + 592);
    R(9) = gm_u32(D_803222C0 + 596);
    R(8) = gm_u32(D_803222C0 + 600);
    R(7) = gm_u32(D_803222C0 + 604);
    R(6) = gm_u32(D_803222C0 + 608);
    R(0) = gm_u32(D_803222C0 + 612);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x8010BD18u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_GM_MESSAGE_DISP;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = FN_8010BF30;
    R(11) = gm_u32(sp + 112);
    R(5) = D_80374C78 + 328;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(SID_GM_MESSAGE_DISP, R(30));
    gm_set_u32(D_80374C78 + 356, R(27));
    gm_set_u32(D_80374C78 + 360, R(12));
    gm_set_u32(D_80374C78 + 364, R(11));
    gm_set_u32(D_80374C78 + 368, R(10));
    gm_set_u32(D_80374C78 + 372, R(9));
    gm_set_u32(D_80374C78 + 376, R(8));
    gm_set_u32(D_80374C78 + 380, R(7));
    gm_set_u32(D_80374C78 + 384, R(6));
    gm_set_u32(D_80374C78 + 388, R(0));
    BL(0x8010BD74u, __register_global_object_802DC780);
    R(3) = PMF_GM_MESSAGE_EXIT;
    R(6) = D_803222C0 + 628;
    R(5) = D_803222C0 + 640;
    NV_R(27, gm_u32(PMF_GM_MESSAGE_EXIT));
    R(12) = gm_u32(D_803222C0 + 620);
    R(4) = D_803222C0 + 916;
    R(11) = gm_u32(D_803222C0 + 624);
    R(3) = SID_GM_MESSAGE_EXIT;
    R(10) = gm_u32(D_803222C0 + 628);
    R(9) = gm_u32(D_803222C0 + 632);
    R(8) = gm_u32(D_803222C0 + 636);
    R(7) = gm_u32(D_803222C0 + 640);
    R(6) = gm_u32(D_803222C0 + 644);
    R(0) = gm_u32(D_803222C0 + 648);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x8010BDD4u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_GM_MESSAGE_EXIT;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = FN_8010BF30;
    R(11) = gm_u32(sp + 76);
    R(5) = D_80374C78 + 392;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(SID_GM_MESSAGE_EXIT, R(30));
    gm_set_u32(D_80374C78 + 420, R(27));
    gm_set_u32(D_80374C78 + 424, R(12));
    gm_set_u32(D_80374C78 + 428, R(11));
    gm_set_u32(D_80374C78 + 432, R(10));
    gm_set_u32(D_80374C78 + 436, R(9));
    gm_set_u32(D_80374C78 + 440, R(8));
    gm_set_u32(D_80374C78 + 444, R(7));
    gm_set_u32(D_80374C78 + 448, R(6));
    gm_set_u32(D_80374C78 + 452, R(0));
    BL(0x8010BE30u, __register_global_object_802DC780);
    R(3) = PMF_GM_CLEAR_WAIT;
    R(6) = D_803222C0 + 664;
    R(5) = D_803222C0 + 676;
    NV_R(27, gm_u32(PMF_GM_CLEAR_WAIT));
    R(12) = gm_u32(D_803222C0 + 656);
    R(4) = D_803222C0 + 952;
    R(11) = gm_u32(D_803222C0 + 660);
    R(3) = SID_GM_CLEAR_WAIT;
    R(10) = gm_u32(D_803222C0 + 664);
    R(9) = gm_u32(D_803222C0 + 668);
    R(8) = gm_u32(D_803222C0 + 672);
    R(7) = gm_u32(D_803222C0 + 676);
    R(6) = gm_u32(D_803222C0 + 680);
    R(0) = gm_u32(D_803222C0 + 684);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x8010BE90u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_GM_CLEAR_WAIT;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = FN_8010BF30;
    R(10) = gm_u32(sp + 20);
    R(5) = D_80374C78 + 456;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SID_GM_CLEAR_WAIT, R(30));
    gm_set_u32(D_80374C78 + 484, R(29));
    gm_set_u32(D_80374C78 + 488, R(12));
    gm_set_u32(D_80374C78 + 492, R(11));
    gm_set_u32(D_80374C78 + 496, R(10));
    gm_set_u32(D_80374C78 + 500, R(9));
    gm_set_u32(D_80374C78 + 504, R(8));
    gm_set_u32(D_80374C78 + 508, R(7));
    gm_set_u32(D_80374C78 + 512, R(6));
    gm_set_u32(D_80374C78 + 516, R(0));
    BL(0x8010BEECu, __register_global_object_802DC780);
}
/* 0x8010BF10: the static object's destructor (registered by the static init) */
static void cf_gm_static_dt(GM_CTX) {
    R(3) = D_803222C0;
    R(5) = 36;
    R(4) = FN_80014200;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}
/* 0x8015A340: Pausewindow_c's build function (PAUSEWINDOW's profile) */
static void cf_pw_build(GM_CTX) {
    I2_FN(0x8015A340u);
    R(3) = 664;
    BL(0x8015A354u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8015A360u, hle_fn_8015A370);   /* Pausewindow_c::Pausewindow_c */
    }
}
/* 0x8015A370: Pausewindow_c::Pausewindow_c() */
static void cf_pw_ct(GM_CTX) {
    I2_FN(0x8015A370u);
    NV_R(30, R(3));
    BL(0x8015A38Cu, __ct__7dBase_cFv_8006C420);
    R(3) = R(30) + PW_LAYOUT;
    R(4) = VTBL_Pausewindow_c;
    gm_set_u32(R(30) + PW_VTABLE, R(4));
    BL(0x8015A3A0u, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = VTBL_S_STATE_MGR_PAUSEWINDOW;
    R(9) = D_802FEAF8;
    R(8) = VTBL_SF_STATE_FCT_PAUSEWINDOW;
    R(7) = VTBL_SF_STATE_PAUSEWINDOW;
    NV_R(31, 0);
    gm_set_u32(R(30) + PW_STATE_MGR, R(3));
    R(5) = R(30) + PW_STATE_MGR_FACTORY;
    R(4) = R(30) + PW_STATE_MGR_CHECK;
    R(3) = R(30) + PW_STATE_MGR_METHOD;
    gm_set_u32(R(30) + PW_STATE_MGR_CHECK, R(9));
    R(6) = SID_PW_INIT_WAIT;
    gm_set_u32(R(30) + PW_STATE_MGR_FACTORY, R(8));
    gm_set_u32(R(30) + PW_STATE_MGR_FACTORY_STATE, R(7));
    gm_set_u32(R(30) + PW_STATE_MGR_FACTORY_STATE_OWNER, R(30));
    gm_set_u32(R(30) + PW_STATE_MGR_FACTORY_STATE_ID, R(31));
    BL(0x8015A3F4u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u8(R(30) + PW_HAS_LOADED_LAYOUT, R(31));
    R(3) = VTBL_SF_STATE_MGR_PAUSEWINDOW;
    gm_set_u32(R(30) + PW_STATE_MGR, R(3));
    R(3) = R(30);
    gm_set_u32(D_8042A33C, R(30));
}
/* 0x8015A430: sFState_c<Pausewindow_c>::the destructor */
static void cf_pw_state_dt(GM_CTX) {
    I2_FN(0x8015A430u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
    } else {
        BL(0x8015A458u, __dl__FPv_802B9280);
        R(3) = R(31);
    }
}
/* 0x8015A470: sFStateFct_c<Pausewindow_c>::the destructor */
static void cf_pw_stfct_dt(GM_CTX) {
    I2_FN(0x8015A470u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
    } else {
        BL(0x8015A498u, __dl__FPv_802B9280);
        R(3) = R(31);
    }
}
/* 0x8015A4B0: sStateMgr_c<Pausewindow_c>::the destructor */
static void cf_pw_stmgrb_dt(GM_CTX) {
    I2_FN(0x8015A4B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        ADDIC(3, 3, 24);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x8015A4E4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8015A4F4u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x8015A510: sFStateMgr_c<Pausewindow_c>::the destructor */
static void cf_pw_stmgr_dt(GM_CTX) {
    I2_FN(0x8015A510u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        if (!CR_BIT(ctx, 2) && (ADDIC(3, 3, 24), CMPS(R(3), 0) != 0)) {
            R(4) = 0;
            BL(0x8015A548u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8015A558u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x8015A580: Pausewindow_c::~Pausewindow_c() */
static void cf_pw_dt(GM_CTX) {
    I2_FN(0x8015A580u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        ADDIC(0, 3, 520);
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2) && (ADDIC(3, 0, 24), CMPS(R(3), 0) != 0)) {
            R(4) = 0;
            BL(0x8015A5C0u, hle___dt__15dStateMgrBase_cFv);
        }
        R(3) = R(30) + PW_LAYOUT;
        R(4) = -1;
        BL(0x8015A5CCu, hle___dt__Q23m2d13EmbedLayout_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8015A5D8u, __dt__7dBase_cFv_8006C490);
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8015A5E8u, hle__Z17FreeFromGameHeap1Pv);
            R(3) = R(30);
        }
    }
}
/* 0x8015A610: Pausewindow_c::create() */
static void cf_pw_create(GM_CTX) {
    I2_FN(0x8015A610u);
    NV_R(31, R(3));
    NV_R(30, D_803279B8);
    NV_R(29, D_802F59E0);
    if (CMPS(R(0) = gm_u8(R(3) + PW_HAS_LOADED_LAYOUT), 0) == 0) {
        R(4) = D_803279B8 + 760;
        R(5) = 0;
        R(3) = R(3) + PW_LAYOUT;
        BL(0x8015A660u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + PW_LAYOUT_NEXT_OBJECT);
            R(3) = R(31) + PW_LAYOUT;
            R(4) = D_803279B8 + 784;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 20);
            VCALL(12, 0x8015A68Cu);
            R(3) = R(31) + PW_LAYOUT;
            R(4) = D_803279B8 + 260;
            R(5) = 7;
            BL(0x8015A69Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
            R(3) = R(31) + PW_LAYOUT;
            R(4) = D_803279B8 + 340;
            R(5) = D_802F59E0;
            R(6) = 11;
            BL(0x8015A6B0u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
            R(3) = R(31) + PW_LAYOUT;
            R(4) = D_803279B8 + 440;
            R(5) = D_802F59E0 + 48;
            R(6) = 1;
            R(7) = 4;
            BL(0x8015A6C8u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
            R(3) = R(31) + PW_LAYOUT;
            R(4) = D_803279B8 + 496;
            R(5) = D_802F59E0 + 64;
            R(6) = 2;
            R(7) = 3;
            BL(0x8015A6E0u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
            R(3) = R(31) + PW_LAYOUT;
            R(4) = D_803279B8 + 560;
            R(5) = R(31) + PW_PICTURE_PANES;
            R(6) = 4;
            BL(0x8015A6F4u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
            R(3) = R(31) + PW_LAYOUT;
            R(5) = R(31) + PW_WINDOW_PANES;
            R(4) = D_804293E8;
            R(6) = 1;
            BL(0x8015A708u, hle_getWindows__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt6Windowi);
            R(3) = R(31) + PW_LAYOUT;
            R(4) = D_803279B8 + 664;
            R(5) = R(31) + PW_TEXT_BOXES;
            R(6) = 8;
            BL(0x8015A71Cu, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
            R(3) = R(31) + PW_LAYOUT;
            R(4) = D_803279B8 + 748;
            R(5) = R(31) + PW_NULL_PANES;
            R(6) = 3;
            BL(0x8015A730u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
            R(3) = 0;
            R(4) = 141;
            R(0) = 1;
            gm_set_u8(R(31) + PW_LAYOUT_DRAW_ORDER, R(4));
            gm_set_u8(R(31) + PW_IS_ACTIVE, R(3));
            gm_set_u8(R(31) + PW_HAS_LOADED_LAYOUT, R(0));
            gm_set_u8(R(31) + PW_IS_ANIMATING, R(3));
            gm_set_u32(R(31) + PW_COLOR, R(3));
            gm_set_u8(R(31) + PW_TO_TITLE, R(3));
            gm_set_u8(R(31) + PW_BUTTON_HIT, R(3));
            BL(0x8015A75Cu, hle_isNowCourseClear__8dGameComFv);
            if (CMPS(R(3), 0) != 0
                || CMPU(R(0) = gm_u16(D_80428732), 5) != 0
                || (R(3) = DINFO_C_M_STARTGAMEINFO, CMPU(R(0) = gm_u8(DINFO_C_M_STARTGAMEINFO + 13), 35) == 0)) {
                R(3) = gm_u32(R(31) + PW_PICTURE_PANES + 8);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 187, R(0));
            } else {
                R(3) = gm_u32(R(31) + PW_PICTURE_PANES + 8);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(3) + 187, R(0));
            }
            R(3) = DINFO_C_M_STARTGAMEINFO;
            R(3) = gm_u8(DINFO_C_M_STARTGAMEINFO + 13);
            R(0) = R(3) + 224;
            if (CMPU(R(0) = R(0) & 0xFFu, 2) <= 0) {
                R(3) = gm_u32(R(31) + PW_PICTURE_PANES + 8);
                R(0) = gm_u8(R(3) + 187);
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(3) + 187, R(0));
            }
            R(3) = R(31);
            BL(0x8015A7E4u, hle_fn_8015AB20);   /* Pausewindow_c::TitleDispChkWrite */
            R(3) = R(31) + PW_LAYOUT;
            BL(0x8015A7ECu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}
/* 0x8015A810: Pausewindow_c::execute() */
static void cf_pw_execute(GM_CTX) {
    I2_FN(0x8015A810u);
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u8(R(3) + PW_HAS_LOADED_LAYOUT), 0) == 0 || CMPS(R(0) = gm_u8(R(3) + PW_IS_ACTIVE), 0) == 0) {
        R(3) = 1;
    } else {
        LWZU(12, 3, R(3) + 520);
        R(12) = gm_u32(R(12) + 16);
        VCALL(12, 0x8015A84Cu);
        R(3) = R(31) + PW_LAYOUT;
        BL(0x8015A854u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
        R(12) = gm_u32(R(31) + PW_LAYOUT_NEXT_OBJECT);
        R(3) = R(31) + PW_LAYOUT;
        R(12) = gm_u32(R(12) + 16);
        VCALL(12, 0x8015A868u);
        R(3) = 1;
    }
}
/* 0x8015A880: sFStateMgr_c<Pausewindow_c>::executeState() */
static void cf_pw_stmgr_executeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8015A890: Pausewindow_c::draw() */
static void cf_pw_draw(GM_CTX) {
    I2_FN(0x8015A890u);
    if (CMPS(R(0) = gm_u8(R(3) + PW_HAS_LOADED_LAYOUT), 0) == 0 || CMPS(R(0) = gm_u8(R(3) + PW_IS_ACTIVE), 0) == 0) {
        R(3) = 1;
    } else {
        R(3) = R(3) + PW_LAYOUT;
        BL(0x8015A8BCu, hle_fn_80006EA0);
        R(3) = 1;
    }
}
/* 0x8015A8D0: Pausewindow_c::doDelete() */
static void cf_pw_doDelete(GM_CTX) {
    I2_FN(0x8015A8D0u);
    R(3) = R(3) + PW_LAYOUT;
    BL(0x8015A8E4u, hle_free__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u32(D_8042A33C, R(0));
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x8015A910: void Pausewindow_c::setWorldCourseWrite(): the world and course number, the course's picture */
static void cf_pw_setWorldCourseWrite(GM_CTX) {
    I2_FN(0x8015A910u); R11_AT(32);
    NV_R(31, R(3));
    BL(0x8015A92Cu, hle_getMesRes__10dMessage_cFv);
    NV_R(30, gm_u32(DINFO_C_M_INSTANCE));
    R(4) = DINFO_C_M_STARTGAMEINFO;
    NV_R(28, R(3));
    NV_R(27, gm_u8(DINFO_C_M_STARTGAMEINFO + 12));
    NV_R(29, gm_u8(DINFO_C_M_STARTGAMEINFO + 13));
    if (CMPU(R(27), 9) > 0) {
        NV_R(27, 9);
    }
    R(3) = R(27) & 0xFFu;
    R(4) = R(28);
    R(0) = R(3) + 1;
    gm_set_u32(R(30) + INFO_DISPLAY_COURSE_WORLD, R(0));
    R(5) = 2;
    R(6) = 81;
    R(3) = gm_u32(R(31) + PW_TEXT_BOXES + 16);
    R(7) = 0;
    CRCLR_6();
    BL(0x8015A978u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    if (CMPU(R(0) = R(29) - 20, 20) <= 0) {
        R(0) = R(0) << 2;
        R(3) = D_80327CDC;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {                        /* (the jump table) */
        case 0x8015A99Cu: {
            R(6) = 85;
            break;
        }
        case 0x8015A9A4u: {
            R(6) = 84;
            break;
        }
        case 0x8015A9ACu: {
            if (CMPU(R(0) = R(27) & 0xFFu, 7) == 0) {
                R(6) = 93;
                break;
            }
            R(6) = 83;
            break;
        }
        case 0x8015A9C8u: {
            R(4) = R(29);
            R(3) = R(27) & 0xFFu;
            R(5) = 128;
            BL(0x8015A9D8u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
            if (CMPS(R(3), 0) != 0) {
                R(6) = 91;
                break;
            }
            R(4) = R(29);
            R(3) = R(27) & 0xFFu;
            R(5) = 512;
            BL(0x8015A9F8u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
            if (CMPS(R(3), 0) == 0) {
                R(6) = 88;
                break;
            }
            R(6) = 92;
            break;
        }
        case 0x8015AA10u: {
            BL(0x8015AA14u, hle_isStartPointKinokoHouseStar__6dWmLibFv);
            if (CMPS(R(3), 0) != 0) {
                R(6) = 92;
                break;
            }
            BL(0x8015AA28u, hle_isStartPointKinokoHouseRed__6dWmLibFv);
            if (CMPS(R(3), 0) == 0) {
                R(6) = 91;
                break;
            }
            R(6) = 88;
            break;
        }
        case 0x8015AA40u: {
            R(6) = 94;
            break;
        }
        case 0x8015AA48u: {
            R(6) = 86;
            break;
        }
        case 0x8015AA50u: {
            R(6) = 90;
            break;
        }
        case 0x8015AA58u: {
            R(6) = 95;
            break;
        }
        case 0x8015AA60u: {
            BL(0x8015AA64u, hle_isKoopaShipAnchor__6dWmLibFv);
            if (CMPS(R(3), 0) == 0) {
                R(6) = 87;
                break;
            }
            R(6) = 95;
            break;
        }
        case 0x8015AA7Cu: {
            R(0) = R(29) + 1;
            gm_set_u32(R(30) + INFO_DISPLAY_COURSE_NUM, R(0));
            R(4) = R(28);
            R(5) = 2;
            R(3) = gm_u32(R(31) + PW_TEXT_BOXES + 20);
            R(6) = 82;
            R(7) = 0;
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 187, R(0));
            R(3) = gm_u32(R(31) + PW_TEXT_BOXES + 20);
            CRCLR_6();
            BL(0x8015AAB4u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
            R(3) = gm_u32(R(31) + PW_TEXT_BOXES + 24);
            R(0) = gm_u8(R(3) + 187);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 187, R(0));
            return;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
        R(3) = gm_u32(R(31) + PW_TEXT_BOXES + 20);
        R(4) = R(28);
        R(5) = 2;
        R(7) = 0;
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(31) + PW_TEXT_BOXES + 24);
        R(0) = gm_u8(R(3) + 187);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 187, R(0));
        R(3) = gm_u32(R(31) + PW_TEXT_BOXES + 24);
        CRCLR_6();
        BL(0x8015AB04u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        return;
    }
    R(0) = R(29) + 1;
    gm_set_u32(R(30) + INFO_DISPLAY_COURSE_NUM, R(0));
    R(4) = R(28);
    R(5) = 2;
    R(3) = gm_u32(R(31) + PW_TEXT_BOXES + 20);
    R(6) = 82;
    R(7) = 0;
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(3) + 187, R(0));
    R(3) = gm_u32(R(31) + PW_TEXT_BOXES + 20);
    CRCLR_6();
    BL(0x8015AAB4u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    R(3) = gm_u32(R(31) + PW_TEXT_BOXES + 24);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, R(0));
}
/* 0x8015AB20: void Pausewindow_c::TitleDispChkWrite(): which panes show in this game mode */
static void cf_pw_TitleDispChkWrite(GM_CTX) {
    I2_FN(0x8015AB20u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + PW_NULL_PANES);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    R(0) = R(0) | 0x1u;
    gm_set_u8(R(4) + 187, R(0));
    R(4) = gm_u32(R(3) + PW_NULL_PANES + 4);
    R(0) = gm_u8(R(4) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(4) + 187, R(0));
    R(3) = gm_u32(R(3) + PW_NULL_PANES + 8);
    R(0) = gm_u8(R(3) + 187);
    R(0) = R(0) & 0xFEu;
    gm_set_u8(R(3) + 187, R(0));
    BL(0x8015AB6Cu, hle_getMesRes__10dMessage_cFv);
    R(9) = gm_u32(DINFO_C_M_INSTANCE);
    if (CMPS(R(4) = gm_u32(R(9) + INFO_COURSE_SELECT_INDEX_IN_PAGE), 10) >= 0) {
        R(4) = R(4) - 10;
    }
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    if (CMPS(R(0) = R(0) & 0x40u, 0) == 0
        || CMPS(R(0) = gm_u32(R(9) + INFO_COURSE_SELECT_PAGE_NUM), 0) != 0
        || CMPS(R(4), 5) >= 0) {
        R(4) = gm_u32(R(31) + PW_PICTURE_PANES + 12);
        R(3) = R(31);
        R(0) = gm_u8(R(4) + 187);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(4) + 187, R(0));
        BL(0x8015AC18u, hle_fn_8015A910);   /* Pausewindow_c::setWorldCourseWrite */
    } else {
        R(8) = gm_u32(R(31) + PW_TEXT_BOXES + 20);
        R(0) = R(4) + 1;
        R(4) = R(3);
        R(5) = 2;
        R(3) = gm_u8(R(8) + 187);
        R(6) = 82;
        R(7) = 0;
        R(3) = R(3) & 0xFEu;
        R(3) = R(3) | 0x1u;
        gm_set_u8(R(8) + 187, R(3));
        R(8) = gm_u32(R(31) + PW_TEXT_BOXES + 24);
        R(3) = gm_u8(R(8) + 187);
        R(3) = R(3) & 0xFEu;
        gm_set_u8(R(8) + 187, R(3));
        R(8) = gm_u32(R(31) + PW_PICTURE_PANES + 12);
        R(3) = gm_u8(R(8) + 187);
        R(3) = R(3) & 0xFEu;
        R(3) = R(3) | 0x1u;
        gm_set_u8(R(8) + 187, R(3));
        gm_set_u32(R(9) + INFO_DISPLAY_COURSE_NUM, R(0));
        R(3) = gm_u32(R(31) + PW_TEXT_BOXES + 20);
        CRCLR_6();
        BL(0x8015ABFCu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    }
}
/* 0x8015AC30: void Pausewindow_c::SelectCursorSetup(): the cursor on the buttons */
static void cf_pw_SelectCursorSetup(GM_CTX) {
    R(0) = gm_u32(R(3) + PW_NEXT_BUTTON);
    R(6) = D_8042DBD8;
    R(4) = 0;
    R(5) = 0;
    R(0) = R(0) << 2;
    R(0) = gm_u32(R(6) + R(0));
    R(0) = R(0) << 2;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 580);
    hle_SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib(ctx, base);
}
/* 0x8015AC60: void Pausewindow_c::initializeState_InitWait() */
static void cf_pw_initializeState_InitWait(GM_CTX) {
    /* (empty) */
}
/* 0x8015AC70: void Pausewindow_c::executeState_InitWait() */
static void cf_pw_executeState_InitWait(GM_CTX) {
    I2_FN(0x8015AC70u);
    R(4) = 0;
    R(0) = 1;
    NV_R(30, R(3));
    gm_set_u32(R(3) + PW_NEXT_BUTTON, R(4));
    R(4) = gm_u32(R(3) + PW_COLOR);
    gm_set_u8(R(3) + PW_IS_ACTIVE, R(0));
    R(3) = gm_u32(R(3) + PW_WINDOW_PANES);
    BL(0x8015ACA4u, hle_WindowPaneColorSet__8dGameComFPQ34nw4r3lyt6Windowi);
    if (CMPS(R(0) = gm_u8(R(30) + PW_TO_TITLE), 0) != 0) {
        BL(0x8015ACB4u, hle_getMesRes__10dMessage_cFv);
        NV_R(31, R(3));
        R(3) = gm_u32(R(30) + PW_TEXT_BOXES);
        R(4) = R(31);
        R(5) = 50;
        R(6) = 23;
        R(7) = 0;
        CRCLR_6();
        BL(0x8015ACD4u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = gm_u32(R(30) + PW_TEXT_BOXES + 4);
        R(4) = R(31);
        R(5) = 50;
        R(6) = 23;
        R(7) = 0;
        CRCLR_6();
        BL(0x8015ACF0u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = gm_u32(R(30) + PW_TEXT_BOXES + 8);
        R(4) = R(31);
        R(5) = 50;
        R(6) = 24;
        R(7) = 0;
        CRCLR_6();
        BL(0x8015AD0Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
        R(3) = gm_u32(R(30) + PW_TEXT_BOXES + 12);
        R(4) = R(31);
        R(5) = 50;
        R(6) = 24;
        R(7) = 0;
        CRCLR_6();
        BL(0x8015AD28u, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
    }
    R(12) = gm_u32(R(30) + PW_STATE_MGR);
    R(3) = R(30) + PW_STATE_MGR;
    R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
    R(4) = SID_PW_OPEN_ANIME_END_WAIT;
    VCALL(12, 0x8015AD44u);
}
/* 0x8015AD60: sFStateMgr_c<Pausewindow_c>::changeState() */
static void cf_pw_stmgr_changeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8015AD70: void Pausewindow_c::finalizeState_InitWait() */
static void cf_pw_finalizeState_InitWait(GM_CTX) {
    /* (empty) */
}
/* 0x8015AD80: void Pausewindow_c::initializeState_OpenAnimeEndWait() */
static void cf_pw_initializeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8015AD80u);
    R(0) = 1;
    NV_R(31, R(3));
    gm_set_u8(R(3) + PW_IS_ANIMATING, R(0));
    R(3) = R(3) + PW_LAYOUT;
    BL(0x8015ADA4u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = R(31) + PW_LAYOUT;
    R(4) = 3;
    R(5) = 0;
    BL(0x8015ADB4u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + PW_LAYOUT;
    R(4) = 4;
    R(5) = 0;
    BL(0x8015ADC4u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(31) + PW_LAYOUT;
    R(4) = 0;
    R(5) = 0;
    BL(0x8015ADD4u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}
/* 0x8015ADF0: void Pausewindow_c::executeState_OpenAnimeEndWait() */
static void cf_pw_executeState_OpenAnimeEndWait(GM_CTX) {
    I2_FN(0x8015ADF0u);
    NV_R(31, R(3));
    R(3) = R(3) + PW_LAYOUT;
    BL(0x8015AE0Cu, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + PW_STATE_MGR);
        R(3) = R(31) + PW_STATE_MGR;
        R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
        R(4) = SID_PW_BUTTON_CHANGE_ANIME_END_WAIT;
        VCALL(12, 0x8015AE30u);
    }
}
/* 0x8015AE50: void Pausewindow_c::finalizeState_OpenAnimeEndWait() */
static void cf_pw_finalizeState_OpenAnimeEndWait(GM_CTX) {
    R(4) = 0;
    R(0) = -1;
    gm_set_u8(R(3) + PW_IS_ANIMATING, R(4));
    gm_set_u8(R(3) + PW_CLOSE, R(4));
    gm_set_u8(R(3) + PW_BUTTON_HIT, R(4));
    gm_set_u32(R(3) + PW_ACTIVE_BUTTON, R(0));
}
/* 0x8015AE70: void Pausewindow_c::initializeState_ButtonChangeAnimeEndWait() */
static void cf_pw_initializeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x8015AE70u);
    NV_R(31, R(3));
    R(3) = R(3) + PW_LAYOUT;
    BL(0x8015AE8Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(4) = gm_u32(R(31) + PW_ACTIVE_BUTTON);
    R(0) = 1;
    gm_set_u8(R(31) + PW_IS_ANIMATING, R(0));
    if (CMPS(R(4), 0) >= 0) {
        R(3) = R(31) + PW_LAYOUT;
        R(4) = R(4) + 7;
        R(5) = 0;
        BL(0x8015AEB0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    }
    R(4) = gm_u32(R(31) + PW_NEXT_BUTTON);
    R(3) = R(31) + PW_LAYOUT;
    gm_set_u32(R(31) + PW_ACTIVE_BUTTON, R(4));
    R(5) = 0;
    R(4) = R(4) + 3;
    BL(0x8015AEC8u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
}
/* 0x8015AEE0: void Pausewindow_c::executeState_ButtonChangeAnimeEndWait() */
static void cf_pw_executeState_ButtonChangeAnimeEndWait(GM_CTX) {
    I2_FN(0x8015AEE0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + PW_LAYOUT;
    BL(0x8015AF00u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + PW_STATE_MGR);
        R(3) = R(31) + PW_STATE_MGR;
        R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
        R(4) = SID_PW_PAUSE_DISP;
        VCALL(12, 0x8015AF24u);
    }
}
/* 0x8015AF40: void Pausewindow_c::finalizeState_ButtonChangeAnimeEndWait() */
static void cf_pw_finalizeState_ButtonChangeAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + PW_IS_ANIMATING, R(0));
}
/* 0x8015AF50: void Pausewindow_c::initializeState_PauseDisp() */
static void cf_pw_initializeState_PauseDisp(GM_CTX) {
    hle_fn_8015AC30(ctx, base);   /* Pausewindow_c::SelectCursorSetup */
}
/* 0x8015AF60: void Pausewindow_c::executeState_PauseDisp() */
static void cf_pw_executeState_PauseDisp(GM_CTX) {
    I2_FN(0x8015AF60u);
    NV_R(31, D_80377168);
    NV_R(30, R(3));
    if (CMPS(R(0) = gm_u8(R(3) + PW_CLOSE), 0) == 0) {
        if (CMPS(R(0) = gm_u8(R(3) + PW_BUTTON_HIT), 0) == 0) {
            R(4) = gm_u32(R(3) + PW_ACTIVE_BUTTON);
            R(0) = gm_u32(R(3) + PW_NEXT_BUTTON);
            if (CMPS(R(4), R(0)) != 0) {
                R(3) = gm_u32(SNDAUDIOMGR_SINSTANCE);
                R(4) = 120;
                R(5) = 1;
                BL(0x8015AFE8u, hle_startSystemSe__11SndAudioMgrFUiUl);
                R(12) = gm_u32(R(30) + PW_STATE_MGR);
                R(3) = R(30) + PW_STATE_MGR;
                R(4) = SID_PW_BUTTON_CHANGE_ANIME_END_WAIT;
                R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
                VCALL(12, 0x8015B000u);
            }
        } else {
            LWZU(12, 3, R(3) + 520);
            R(4) = SID_PW_HIT_ANIME_END_WAIT;
            R(12) = gm_u32(R(12) + 24);
            VCALL(12, 0x8015AFC4u);
        }
    } else {
        LWZU(12, 3, R(3) + 520);
        R(4) = SID_PW_CLOUSE_ANIME_END_WAIT;
        R(12) = gm_u32(R(12) + 24);
        VCALL(12, 0x8015AFA0u);
    }
}
/* 0x8015B020: void Pausewindow_c::finalizeState_PauseDisp() */
static void cf_pw_finalizeState_PauseDisp(GM_CTX) {
    R(3) = gm_u32(SELECTCURSORPOINTER);
    R(4) = 0;
    hle_HideSelectCursor(ctx, base);
}
/* 0x8015B030: void Pausewindow_c::initializeState_HitAnimeEndWait() */
static void cf_pw_initializeState_HitAnimeEndWait(GM_CTX) {
    R(4) = gm_u32(R(3) + PW_NEXT_BUTTON);
    R(0) = 1;
    gm_set_u8(R(3) + PW_IS_ANIMATING, R(0));
    R(5) = 0;
    R(4) = R(4) + 9;
    R(3) = R(3) + PW_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base);
}
/* 0x8015B050: void Pausewindow_c::executeState_HitAnimeEndWait() */
static void cf_pw_executeState_HitAnimeEndWait(GM_CTX) {
    I2_FN(0x8015B050u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + PW_LAYOUT;
    BL(0x8015B070u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + PW_STATE_MGR);
        R(3) = R(31) + PW_STATE_MGR;
        R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
        R(4) = SID_PW_CLOUSE_ANIME_END_WAIT;
        VCALL(12, 0x8015B094u);
    }
}
/* 0x8015B0B0: void Pausewindow_c::finalizeState_HitAnimeEndWait() */
static void cf_pw_finalizeState_HitAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + PW_IS_ANIMATING, R(0));
}
/* 0x8015B0C0: void Pausewindow_c::initializeState_ClouseAnimeEndWait() */
static void cf_pw_initializeState_ClouseAnimeEndWait(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + PW_IS_ANIMATING, R(0));
    R(4) = 2;
    R(5) = 0;
    R(3) = R(3) + PW_LAYOUT;
    hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base);
}
/* 0x8015B0E0: void Pausewindow_c::executeState_ClouseAnimeEndWait() */
static void cf_pw_executeState_ClouseAnimeEndWait(GM_CTX) {
    I2_FN(0x8015B0E0u);
    R(4) = -1;
    NV_R(31, R(3));
    R(3) = R(3) + PW_LAYOUT;
    BL(0x8015B100u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + PW_IS_ACTIVE, R(0));
        R(3) = R(31) + PW_STATE_MGR;
        R(12) = gm_u32(R(31) + PW_STATE_MGR);
        R(4) = SID_PW_INIT_WAIT;
        R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
        VCALL(12, 0x8015B12Cu);
    }
}
/* 0x8015B140: void Pausewindow_c::finalizeState_ClouseAnimeEndWait() */
static void cf_pw_finalizeState_ClouseAnimeEndWait(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + PW_IS_ANIMATING, R(0));
}
/* 0x8015B150: sFStateFct_c<Pausewindow_c>::build() */
static void cf_pw_stfct_build(GM_CTX) {
    I2_FN(0x8015B150u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31));
    R(12) = gm_u32(R(12) + 12);
    VCALL(12, 0x8015B180u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    }
}
/* 0x8015B1B0: sFStateFct_c<Pausewindow_c>::dispose() */
static void cf_pw_stfct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4), R(0));
}
/* 0x8015B1C0: sFState_c<Pausewindow_c>::initialize() */
static void cf_pw_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8015B1E0: sFState_c<Pausewindow_c>::execute() */
static void cf_pw_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8015B200: sFState_c<Pausewindow_c>::finalize() */
static void cf_pw_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8015B220: sFStateMgr_c<Pausewindow_c>::initializeState() */
static void cf_pw_stmgr_initializeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8015B230: sFStateMgr_c<Pausewindow_c>::finalizeState() */
static void cf_pw_stmgr_finalizeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8015B240: sFStateMgr_c<Pausewindow_c>::refreshState() */
static void cf_pw_stmgr_refreshState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8015B250: sFStateMgr_c<Pausewindow_c>::getState() */
static void cf_pw_stmgr_getState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8015B260: sFStateMgr_c<Pausewindow_c>::getNewStateID() */
static void cf_pw_stmgr_getNewStateID(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8015B270: sFStateMgr_c<Pausewindow_c>::getStateID() */
static void cf_pw_stmgr_getStateID(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8015B280: sFStateMgr_c<Pausewindow_c>::getOldStateID() */
static void cf_pw_stmgr_getOldStateID(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8015B320: the static init: the state IDs, the unit's static object */
static void cf_pw_sinit(GM_CTX) {
    I2_FN(0x8015B320u); R11_AT(272);
    const gptr sp = gm_frame_sp;
    LFS(2, F_2160_DBE0);
    NV_R(29, D_803279B8);
    LFS(1, F_NEG_30_DBE4);
    R(6) = D_803279B8;
    LFS(0, F_NEG_478_DBE8);
    R(0) = gm_u32(D_8042CF6C);
    NV_R(28, D_80377168);
    gm_set_u32(D_803279B8 + 12, R(0));
    R(4) = FN_8015B820;
    R(5) = D_80377168;
    R(3) = 0;
    STFS(sp + 224, 2);
    STFS(sp + 228, 1);
    STFS(sp + 232, 0);
    STFS(D_803279B8 + 24, 2);
    STFS(D_803279B8 + 28, 1);
    STFS(D_803279B8 + 32, 0);
    BL(0x8015B388u, __register_global_object_802DC780);
    R(7) = PMF_PW_INIT_WAIT;
    R(6) = D_803279B8 + 1252;
    R(5) = D_803279B8 + 1264;
    NV_R(30, gm_u32(D_8042CF84));
    NV_R(27, gm_u32(PMF_PW_INIT_WAIT));
    R(4) = D_803279B8 + 1456;
    R(12) = gm_u32(D_803279B8 + 1244);
    R(3) = SID_PW_INIT_WAIT;
    R(11) = gm_u32(D_803279B8 + 1248);
    R(10) = gm_u32(D_803279B8 + 1252);
    R(9) = gm_u32(D_803279B8 + 1256);
    R(8) = gm_u32(D_803279B8 + 1260);
    R(7) = gm_u32(D_803279B8 + 1264);
    R(6) = gm_u32(D_803279B8 + 1268);
    R(0) = gm_u32(D_803279B8 + 1272);
    gm_set_u32(D_8042A338, R(30));
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x8015B3F0u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_PW_INIT_WAIT;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, VTBL_SF_STATE_ID_PAUSEWINDOW);
    R(12) = gm_u32(sp + 216);
    NV_R(31, GM_HA(FN_8015B840));
    R(11) = gm_u32(sp + 220);
    R(4) = FN_8015B840;
    R(10) = gm_u32(sp + 200);
    R(5) = D_80377168 + 12;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(SID_PW_INIT_WAIT, R(30));
    gm_set_u32(D_80377168 + 36, R(27));
    gm_set_u32(D_80377168 + 40, R(12));
    gm_set_u32(D_80377168 + 44, R(11));
    gm_set_u32(D_80377168 + 48, R(10));
    gm_set_u32(D_80377168 + 52, R(9));
    gm_set_u32(D_80377168 + 56, R(8));
    gm_set_u32(D_80377168 + 60, R(7));
    gm_set_u32(D_80377168 + 64, R(6));
    gm_set_u32(D_80377168 + 68, R(0));
    BL(0x8015B458u, __register_global_object_802DC780);
    R(3) = PMF_PW_OPEN_ANIME_END_WAIT;
    R(6) = D_803279B8 + 1288;
    R(5) = D_803279B8 + 1300;
    NV_R(27, gm_u32(PMF_PW_OPEN_ANIME_END_WAIT));
    R(12) = gm_u32(D_803279B8 + 1280);
    R(4) = D_803279B8 + 1488;
    R(11) = gm_u32(D_803279B8 + 1284);
    R(3) = SID_PW_OPEN_ANIME_END_WAIT;
    R(10) = gm_u32(D_803279B8 + 1288);
    R(9) = gm_u32(D_803279B8 + 1292);
    R(8) = gm_u32(D_803279B8 + 1296);
    R(7) = gm_u32(D_803279B8 + 1300);
    R(6) = gm_u32(D_803279B8 + 1304);
    R(0) = gm_u32(D_803279B8 + 1308);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x8015B4B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_PW_OPEN_ANIME_END_WAIT;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = FN_8015B840;
    R(11) = gm_u32(sp + 184);
    R(5) = D_80377168 + 72;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(SID_PW_OPEN_ANIME_END_WAIT, R(30));
    gm_set_u32(D_80377168 + 100, R(27));
    gm_set_u32(D_80377168 + 104, R(12));
    gm_set_u32(D_80377168 + 108, R(11));
    gm_set_u32(D_80377168 + 112, R(10));
    gm_set_u32(D_80377168 + 116, R(9));
    gm_set_u32(D_80377168 + 120, R(8));
    gm_set_u32(D_80377168 + 124, R(7));
    gm_set_u32(D_80377168 + 128, R(6));
    gm_set_u32(D_80377168 + 132, R(0));
    BL(0x8015B514u, __register_global_object_802DC780);
    R(3) = PMF_PW_BUTTON_CHANGE_ANIME_END_WAIT;
    R(6) = D_803279B8 + 1324;
    R(5) = D_803279B8 + 1336;
    NV_R(27, gm_u32(PMF_PW_BUTTON_CHANGE_ANIME_END_WAIT));
    R(12) = gm_u32(D_803279B8 + 1316);
    R(4) = D_803279B8 + 1528;
    R(11) = gm_u32(D_803279B8 + 1320);
    R(3) = SID_PW_BUTTON_CHANGE_ANIME_END_WAIT;
    R(10) = gm_u32(D_803279B8 + 1324);
    R(9) = gm_u32(D_803279B8 + 1328);
    R(8) = gm_u32(D_803279B8 + 1332);
    R(7) = gm_u32(D_803279B8 + 1336);
    R(6) = gm_u32(D_803279B8 + 1340);
    R(0) = gm_u32(D_803279B8 + 1344);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x8015B574u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_PW_BUTTON_CHANGE_ANIME_END_WAIT;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = FN_8015B840;
    R(11) = gm_u32(sp + 148);
    R(5) = D_80377168 + 136;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(SID_PW_BUTTON_CHANGE_ANIME_END_WAIT, R(30));
    gm_set_u32(D_80377168 + 164, R(27));
    gm_set_u32(D_80377168 + 168, R(12));
    gm_set_u32(D_80377168 + 172, R(11));
    gm_set_u32(D_80377168 + 176, R(10));
    gm_set_u32(D_80377168 + 180, R(9));
    gm_set_u32(D_80377168 + 184, R(8));
    gm_set_u32(D_80377168 + 188, R(7));
    gm_set_u32(D_80377168 + 192, R(6));
    gm_set_u32(D_80377168 + 196, R(0));
    BL(0x8015B5D0u, __register_global_object_802DC780);
    R(3) = PMF_PW_PAUSE_DISP;
    R(6) = D_803279B8 + 1360;
    R(5) = D_803279B8 + 1372;
    NV_R(27, gm_u32(PMF_PW_PAUSE_DISP));
    R(12) = gm_u32(D_803279B8 + 1352);
    R(4) = D_803279B8 + 1576;
    R(11) = gm_u32(D_803279B8 + 1356);
    R(3) = SID_PW_PAUSE_DISP;
    R(10) = gm_u32(D_803279B8 + 1360);
    R(9) = gm_u32(D_803279B8 + 1364);
    R(8) = gm_u32(D_803279B8 + 1368);
    R(7) = gm_u32(D_803279B8 + 1372);
    R(6) = gm_u32(D_803279B8 + 1376);
    R(0) = gm_u32(D_803279B8 + 1380);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x8015B630u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_PW_PAUSE_DISP;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = FN_8015B840;
    R(11) = gm_u32(sp + 112);
    R(5) = D_80377168 + 200;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(SID_PW_PAUSE_DISP, R(30));
    gm_set_u32(D_80377168 + 228, R(27));
    gm_set_u32(D_80377168 + 232, R(12));
    gm_set_u32(D_80377168 + 236, R(11));
    gm_set_u32(D_80377168 + 240, R(10));
    gm_set_u32(D_80377168 + 244, R(9));
    gm_set_u32(D_80377168 + 248, R(8));
    gm_set_u32(D_80377168 + 252, R(7));
    gm_set_u32(D_80377168 + 256, R(6));
    gm_set_u32(D_80377168 + 260, R(0));
    BL(0x8015B68Cu, __register_global_object_802DC780);
    R(3) = PMF_PW_HIT_ANIME_END_WAIT;
    R(6) = D_803279B8 + 1396;
    R(5) = D_803279B8 + 1408;
    NV_R(27, gm_u32(PMF_PW_HIT_ANIME_END_WAIT));
    R(12) = gm_u32(D_803279B8 + 1388);
    R(4) = D_803279B8 + 1612;
    R(11) = gm_u32(D_803279B8 + 1392);
    R(3) = SID_PW_HIT_ANIME_END_WAIT;
    R(10) = gm_u32(D_803279B8 + 1396);
    R(9) = gm_u32(D_803279B8 + 1400);
    R(8) = gm_u32(D_803279B8 + 1404);
    R(7) = gm_u32(D_803279B8 + 1408);
    R(6) = gm_u32(D_803279B8 + 1412);
    R(0) = gm_u32(D_803279B8 + 1416);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x8015B6ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_PW_HIT_ANIME_END_WAIT;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = FN_8015B840;
    R(11) = gm_u32(sp + 76);
    R(5) = D_80377168 + 264;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(SID_PW_HIT_ANIME_END_WAIT, R(30));
    gm_set_u32(D_80377168 + 292, R(27));
    gm_set_u32(D_80377168 + 296, R(12));
    gm_set_u32(D_80377168 + 300, R(11));
    gm_set_u32(D_80377168 + 304, R(10));
    gm_set_u32(D_80377168 + 308, R(9));
    gm_set_u32(D_80377168 + 312, R(8));
    gm_set_u32(D_80377168 + 316, R(7));
    gm_set_u32(D_80377168 + 320, R(6));
    gm_set_u32(D_80377168 + 324, R(0));
    BL(0x8015B748u, __register_global_object_802DC780);
    R(3) = PMF_PW_CLOUSE_ANIME_END_WAIT;
    R(6) = D_803279B8 + 1432;
    R(5) = D_803279B8 + 1444;
    NV_R(27, gm_u32(PMF_PW_CLOUSE_ANIME_END_WAIT));
    R(12) = gm_u32(D_803279B8 + 1424);
    R(4) = D_803279B8 + 1652;
    R(11) = gm_u32(D_803279B8 + 1428);
    R(3) = SID_PW_CLOUSE_ANIME_END_WAIT;
    R(10) = gm_u32(D_803279B8 + 1432);
    R(9) = gm_u32(D_803279B8 + 1436);
    R(8) = gm_u32(D_803279B8 + 1440);
    R(7) = gm_u32(D_803279B8 + 1444);
    R(6) = gm_u32(D_803279B8 + 1448);
    R(0) = gm_u32(D_803279B8 + 1452);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x8015B7A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_PW_CLOUSE_ANIME_END_WAIT;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = FN_8015B840;
    R(10) = gm_u32(sp + 20);
    R(5) = D_80377168 + 328;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SID_PW_CLOUSE_ANIME_END_WAIT, R(30));
    gm_set_u32(D_80377168 + 356, R(29));
    gm_set_u32(D_80377168 + 360, R(12));
    gm_set_u32(D_80377168 + 364, R(11));
    gm_set_u32(D_80377168 + 368, R(10));
    gm_set_u32(D_80377168 + 372, R(9));
    gm_set_u32(D_80377168 + 376, R(8));
    gm_set_u32(D_80377168 + 380, R(7));
    gm_set_u32(D_80377168 + 384, R(6));
    gm_set_u32(D_80377168 + 388, R(0));
    BL(0x8015B804u, __register_global_object_802DC780);
}
/* 0x8015B820: the static object's destructor (registered by the static init) */
static void cf_pw_static_dt(GM_CTX) {
    R(3) = D_803279B8;
    R(5) = 36;
    R(4) = FN_80014200;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* ================================================================== the entry points (name, the memory it may change) */
GM_HLE_INT(fn_800B2D20, A(0), 28) { cf_followMove(GM_PASS); }
GM_HLE_INT(initRandomSeed__8dGameComFv, NOTHING) { cf_initRandomSeed(GM_PASS); }
GM_HLE_INT(fn_800B2EB0, RANDOMSEED, 4) { cf_setRandomSeed(GM_PASS); }
GM_HLE_INT(getRandomSeed__8dGameComFv, NOTHING) { cf_getRandomSeed(GM_PASS); }
GM_HLE_INT(fn_800B2ED0, NOTHING) { cf_rndInt_seed(GM_PASS); }
GM_HLE_INT(rndInt__8dGameComFUl, NOTHING) { cf_rndInt(GM_PASS); }
GM_HLE_INT(fn_800B2EF0, NOTHING) { cf_rndF(GM_PASS); }
GM_HLE_INT(rnd__8dGameComFv, NOTHING) { cf_rnd(GM_PASS); }
GM_HLE_INT(fn_800B2F10, NOTHING) { cf_rndF_max(GM_PASS); }
GM_HLE_INT(fn_800B2F50, NOTHING) { cf_rndFX(GM_PASS); }
GM_HLE_INT(fn_800B2F60, NOTHING) { cf_rndFX_max(GM_PASS); }
GM_HLE_INT(initGame__8dGameComFv, D_8042A178, 12) { cf_initGame(GM_PASS); }
GM_HLE_INT(fn_800B3000, A(0), 8) { cf_rotateVec2(GM_PASS); }
GM_HLE_INT(fn_800B30C0, NOTHING) { cf_getDispCenterX(GM_PASS); }
GM_HLE_INT(getDispCenterY__8dGameComFv, NOTHING) { cf_getDispCenterY(GM_PASS); }
GM_HLE_INT(checkRectangleOverlap__8dGameComFP7mVec3_cP7mVec3_cP7mVec3_cP7mVec3_cf, NOTHING) { cf_checkRectangleOverlap(GM_PASS); }
GM_HLE_INT(CrapUpPositions__FP7Point3dPC7Point3d, A(0), 12) { cf_CrapUpPositions(GM_PASS); }
GM_HLE_INT(getGlbPosToLyt__8dGameComFR7mVec3_c, A(0), 8) { cf_getGlbPosToLyt(GM_PASS); }
GM_HLE_INT(fn_800B34D0, NOTHING) { cf_smallScore_player(GM_PASS); }
GM_HLE_INT(fn_800B3510, NOTHING) { cf_smallScore_player1up(GM_PASS); }
GM_HLE_INT(CreateSmallScore__8dGameComFRC7mVec3_ciib, NOTHING) { cf_CreateSmallScore(GM_PASS); }
GM_HLE_INT(fn_800B35B0, NOTHING) { cf_smallScore_1up_all(GM_PASS); }
GM_HLE_INT(fn_800B35D0, NOTHING) { cf_smallScore_playerB(GM_PASS); }
GM_HLE_INT(showFukidashi__8dGameComFii, NOTHING) { cf_showFukidashi(GM_PASS); }
GM_HLE_INT(hideFukidashiForLevel__8dGameComFiii, NOTHING) { cf_hideFukidashiForLevel(GM_PASS); }
GM_HLE_INT(hideFukidashiTemporarily__8dGameComFiii, NOTHING) { cf_hideFukidashiTemporarily(GM_PASS); }
GM_HLE_INT(hideFukidashiForSession__8dGameComFii, NOTHING) { cf_hideFukidashiForSession(GM_PASS); }
GM_HLE_INT(FUN_800b37b0__8dGameComFii, NOTHING) { cf_FUN_800b37b0(GM_PASS); }
GM_HLE_INT(GetPosForLayoutEffect__FP7Point3db, A(0), 8) { cf_GetPosForLayoutEffect(GM_PASS); }
GM_HLE_INT(fn_800B38D0, NOTHING) { cf_tiltValue(GM_PASS); }
GM_HLE_INT(fn_800B3980, NOTHING) { cf_remoconTiltDeg(GM_PASS); }
GM_HLE_INT(fn_800B39C0, NOTHING) { cf_remoconTilt(GM_PASS); }
GM_HLE_INT(clearGameStop__8dGameComFv, GLOBAL5758, 4) { cf_clearGameStop(GM_PASS); }
GM_HLE_INT(setGameStop__8dGameComFv, GLOBAL5758, 4) { cf_setGameStop(GM_PASS); }
GM_HLE_INT(fn_800B3B20, NOTHING) { cf_isWarningOpen(GM_PASS); }
GM_HLE_INT(isGameStop__8dGameComFUl, NOTHING) { cf_isGameStop(GM_PASS); }
GM_HLE_INT(LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb, NOTHING) { cf_LayoutDispNumber(GM_PASS); }
GM_HLE_INT(InsertIntIntoTextBox1, NOTHING) { cf_InsertIntIntoTextBox1(GM_PASS); }
GM_HLE_INT(WindowPaneColorSet__8dGameComFPQ34nw4r3lyt6Windowi, D_80358A58, 35, D_80429F4C, 5) { cf_WindowPaneColorSet(GM_PASS); }
GM_HLE_INT(SetSoftLight_Player__8dGameComFRQ23m3d6bmdl_ci, NOTHING) { cf_SetSoftLight_Player(GM_PASS); }
GM_HLE_INT(SetSoftLight_Map__8dGameComFRQ23m3d6bmdl_ci, NOTHING) { cf_SetSoftLight_Map(GM_PASS); }
GM_HLE_INT(SetSoftLight_Boss__8dGameComFRQ23m3d6bmdl_ci, NOTHING) { cf_SetSoftLight_Boss(GM_PASS); }
GM_HLE_INT(SetSoftLight_Enemy__8dGameComFRQ23m3d6bmdl_ci, NOTHING) { cf_SetSoftLight_Enemy(GM_PASS); }
GM_HLE_INT(SetSoftLight_MapObj__8dGameComFRQ23m3d6bmdl_ci, NOTHING) { cf_SetSoftLight_MapObj(GM_PASS); }
GM_HLE_INT(SetupTextures_Item__FPQ23m3d5mdl_ci, NOTHING) { cf_SetupTextures_Item(GM_PASS); }
GM_HLE_INT(SelectCursorSetup__8dGameComFPQ34nw4r3lyt4Paneib, NOTHING) { cf_SelectCursorSetup(GM_PASS); }
GM_HLE_INT(fn_800B4540, NOTHING) { cf_easyPairing_close(GM_PASS); }
GM_HLE_INT(fn_800B45A0, NOTHING) { cf_easyPairing_req(GM_PASS); }
GM_HLE_INT(fn_800B45F0, NOTHING) { cf_languageHBM_b(GM_PASS); }
GM_HLE_INT(fn_800B4600, NOTHING) { cf_languageHBM_c(GM_PASS); }
GM_HLE_INT(GetLanguageHBM__8dGameComFv, NOTHING) { cf_GetLanguageHBM(GM_PASS); }
GM_HLE_INT(AreaLanguageFolder__8dGameComFPCcPc, NOTHING) { cf_AreaLanguageFolder(GM_PASS); }
GM_HLE_INT(PlayerEnterCheck__8dGameComFi, NOTHING) { cf_PlayerEnterCheck(GM_PASS); }
GM_HLE_INT(Player1upColor__8dGameComFP12LytTextBox_ci, D_80358A78, 43, D_80429F4E, 5) { cf_Player1upColor(GM_PASS); }
GM_HLE_INT(fn_800B48F0, NOTHING) { cf_disp_openB(GM_PASS); }
GM_HLE_INT(fn_800B4920, NOTHING) { cf_disp_open0(GM_PASS); }
GM_HLE_INT(fn_800B4950, NOTHING) { cf_disp_open1(GM_PASS); }
GM_HLE_INT(fn_800B4980, NOTHING) { cf_disp_isOpen(GM_PASS); }
GM_HLE_INT(fn_800B49B0, NOTHING) { cf_disp_req738(GM_PASS); }
GM_HLE_INT(fn_800B49E0, NOTHING) { cf_disp_req739(GM_PASS); }
GM_HLE_INT(fn_800B4A10, NOTHING) { cf_disp_req740(GM_PASS); }
GM_HLE_INT(fn_800B4A40, NOTHING) { cf_win_openB(GM_PASS); }
GM_HLE_INT(fn_800B4A70, NOTHING) { cf_win_open0(GM_PASS); }
GM_HLE_INT(fn_800B4AA0, NOTHING) { cf_win_open1(GM_PASS); }
GM_HLE_INT(fn_800B4AD0, NOTHING) { cf_win_open2(GM_PASS); }
GM_HLE_INT(fn_800B4B40, NOTHING) { cf_win_isOpen(GM_PASS); }
GM_HLE_INT(fn_800B4B70, NOTHING) { cf_win_req895(GM_PASS); }
GM_HLE_INT(fn_800B4BA0, NOTHING) { cf_win_req896(GM_PASS); }
GM_HLE_INT(fn_800B4BD0, NOTHING) { cf_win_req898(GM_PASS); }
GM_HLE_INT(fn_800B4C00, NOTHING) { cf_win_req897(GM_PASS); }
GM_HLE_INT(fn_800B4C30, NOTHING) { cf_win_open4(GM_PASS); }
GM_HLE_INT(fn_800B4C70, NOTHING) { cf_win_setValue(GM_PASS); }
GM_HLE_INT(fn_800B4CA0, A(0), 12) { cf_win_effectPos(GM_PASS); }
GM_HLE_INT(fn_800B4D70, NOTHING) { cf_msg_open(GM_PASS); }
GM_HLE_INT(fn_800B4DB0, NOTHING) { cf_msg_close(GM_PASS); }
GM_HLE_INT(isNowCourseClear__8dGameComFv, NOTHING) { cf_isNowCourseClear(GM_PASS); }
GM_HLE_INT(fn_800B4E80, NOTHING) { cf_isWorldComplete(GM_PASS); }
GM_HLE_INT(fn_800B4F40, NOTHING) { cf_worldCourseId(GM_PASS); }
GM_HLE_INT(fn_800B4F80, NOTHING) { cf_child4592_req(GM_PASS); }
GM_HLE_INT(setMultiCourseClear__8dGameComFi, NOTHING) { cf_setMultiCourseClear(GM_PASS); }
GM_HLE_INT(fn_800B5040, NOTHING) { cf_freeModeCountDown(GM_PASS); }
GM_HLE_INT(DispSizeScale__8dGameComFRQ34nw4r4math4VEC2, A(0), 8) { cf_DispSizeScale(GM_PASS); }
GM_HLE_INT(fn_800B5150, NOTHING) { cf_child4604_req633(GM_PASS); }
GM_HLE_INT(StaffCreditsAddCoin, NOTHING) { cf_StaffCreditsAddCoin(GM_PASS); }
GM_HLE_INT(fn_800B51C0, NOTHING) { cf_child4604_req638(GM_PASS); }
GM_HLE_INT(fn_800B51F0, NOTHING) { cf_child4604_req639(GM_PASS); }
GM_HLE_INT(fn_800B5220, NOTHING) { cf_child4604_req640(GM_PASS); }
GM_HLE_INT(fn_800B5250, NOTHING) { cf_child4608_req(GM_PASS); }
GM_HLE_INT(fn_800B5280, NOTHING) { cf_movieMsg_open(GM_PASS); }
GM_HLE_INT(fn_800B52C0, NOTHING) { cf_movieMsg_close(GM_PASS); }
GM_HLE_INT(_Z32CheckIfContinueShouldBeActivatedv, NOTHING) { cf_Z32CheckIfContinueShouldBeActivatedv(GM_PASS); }
GM_HLE_INT(_Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei, NOTHING) { cf_Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei(GM_PASS); }
GM_HLE_INT(fn_800B5400, NOTHING) { cf_saveWorldsComplete(GM_PASS); }
GM_HLE_INT(fn_800B54C0, A(0), 4) { cf_shuffleBytes(GM_PASS); }
GM_HLE_INT(someCheck__8dGameComFP7mVec3_cP11sRangeDataF, NOTHING) { cf_someCheck(GM_PASS); }
GM_HLE_INT(screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc, NOTHING) { cf_screenCullCheck(GM_PASS); }
GM_HLE_INT(fn_800B5840, D_803155E4, 24, D_80429F40, 8) { cf_com_sinit(GM_PASS); }
GM_HLE_INT(fn_800BABB0, A(0), 20) { cf_chain_create(GM_PASS); }
GM_HLE_INT(fn_800BACD0, NOTHING) { cf_chain_calcMdl(GM_PASS); }
GM_HLE_INT(fn_800BADC0, NOTHING) { cf_chain_draw(GM_PASS); }
GM_HLE_INT(fn_800BAE50, NOTHING) { cf_chain_playAnm(GM_PASS); }
GM_HLE_INT(fn_800BAE60, A(0), 100) { cf_chain_between(GM_PASS); }
GM_HLE_INT(fn_800BAF50, A(0), 132) { cf_chain_fall(GM_PASS); }
GM_HLE_INT(fn_800BB010, A(0), 92) { cf_chain_break(GM_PASS); }
GM_HLE_INT(fn_800BBC90, D_80315B74, 24, D_80429F78, 4) { cf_info_sinit(GM_PASS); }
GM_HLE_INT(fn_800CFC60, D_80429FC0, 4) { cf_nx_deleteInstance(GM_PASS); }
GM_HLE_INT(fn_800D0100, A(0), NX_SIZE, DSCSTAGE_C_M_EXITMODE, 4, D_80429CF8, 4) { cf_nx_changeScene(GM_PASS); }
GM_HLE_INT(fn_800D0270, A(0), NX_SIZE) { cf_nx_execute(GM_PASS); }
GM_HLE_INT(fn_800D02D0, D_80429FC8, 4) { cf_fl_setInstance(GM_PASS); }
GM_HLE_INT(fn_800D02E0, D_80429FC8, 4) { cf_fl_dt(GM_PASS); }
GM_HLE_INT(fn_800D0340, NOTHING) { cf_fl_clear(GM_PASS); }
GM_HLE_INT(fn_800D03A0, NOTHING) { cf_fl_add(GM_PASS); }
GM_HLE_INT(fn_800D0470, NOTHING) { cf_fl_set(GM_PASS); }
GM_HLE_INT(fn_800D0520, NOTHING) { cf_fl_get(GM_PASS); }
GM_HLE_INT(fn_800D0590, NOTHING) { cf_fl_areaChange(GM_PASS); }
GM_HLE_INT(fn_800D05F0, D_80429FD0, 8) { cf_fl_sinit(GM_PASS); }
GM_HLE_INT(fn_800DD950, A(0), RP_SIZE) { cf_rp_ct(GM_PASS); }
GM_HLE_INT(fn_800DDA70, NOTHING) { cf_rp_state_dt(GM_PASS); }
GM_HLE_INT(fn_800DDAB0, NOTHING) { cf_rp_stfct_dt(GM_PASS); }
GM_HLE_INT(fn_800DDAF0, NOTHING) { cf_rp_stmgrb_dt(GM_PASS); }
GM_HLE_INT(fn_800DDB50, NOTHING) { cf_rp_stmgr_dt(GM_PASS); }
GM_HLE_INT(fn_800DDBC0, A(0), RP_SIZE) { cf_rp_dt(GM_PASS); }
GM_HLE_INT(fn_800DDC50, A(0), RP_SIZE) { cf_rp_execute(GM_PASS); }
GM_HLE_INT(fn_800DDE70, NOTHING) { cf_rp_stmgr_getStateID(GM_PASS); }
GM_HLE_INT(fn_800DDE80, NOTHING) { cf_rp_stmgr_changeState(GM_PASS); }
GM_HLE_INT(fn_800DDE90, NOTHING) { cf_rp_stmgr_executeState(GM_PASS); }
GM_HLE_INT(fn_800DDEA0, A(0), RP_SIZE) { cf_rp_load(GM_PASS); }
GM_HLE_INT(fn_800DDF00, A(0), RP_SIZE) { cf_rp_start(GM_PASS); }
GM_HLE_INT(fn_800DDF80, A(0), RP_SIZE) { cf_rp_offPause(GM_PASS); }
GM_HLE_INT(fn_800DDFA0, A(0), RP_SIZE) { cf_rp_initializeState_StartWait(GM_PASS); }
GM_HLE_INT(fn_800DDFB0, A(0), RP_SIZE) { cf_rp_finalizeState_StartWait(GM_PASS); }
GM_HLE_INT(fn_800DDFC0, A(0), RP_SIZE) { cf_rp_executeState_StartWait(GM_PASS); }
GM_HLE_INT(fn_800DDFD0, A(0), RP_SIZE) { cf_rp_initializeState_Wait(GM_PASS); }
GM_HLE_INT(fn_800DDFE0, A(0), RP_SIZE) { cf_rp_finalizeState_Wait(GM_PASS); }
GM_HLE_INT(fn_800DDFF0, A(0), RP_SIZE) { cf_rp_executeState_Wait(GM_PASS); }
GM_HLE_INT(fn_800DE000, A(0), RP_SIZE) { cf_rp_initializeState_Play(GM_PASS); }
GM_HLE_INT(fn_800DE010, A(0), RP_SIZE) { cf_rp_finalizeState_Play(GM_PASS); }
GM_HLE_INT(fn_800DE020, A(0), RP_SIZE) { cf_rp_executeState_Play(GM_PASS); }
GM_HLE_INT(fn_800DE210, A(0), RP_SIZE) { cf_rp_initializeState_PlayEnd(GM_PASS); }
GM_HLE_INT(fn_800DE270, A(0), RP_SIZE) { cf_rp_finalizeState_PlayEnd(GM_PASS); }
GM_HLE_INT(fn_800DE280, A(0), RP_SIZE) { cf_rp_executeState_PlayEnd(GM_PASS); }
GM_HLE_INT(fn_800DE290, A(0), RP_SIZE) { cf_rp_readHeader(GM_PASS); }
GM_HLE_INT(fn_800DE350, NOTHING) { cf_rp_stmgr_initializeState(GM_PASS); }
GM_HLE_INT(fn_800DE360, NOTHING) { cf_rp_stmgr_finalizeState(GM_PASS); }
GM_HLE_INT(fn_800DE370, NOTHING) { cf_rp_stmgr_getOldStateID(GM_PASS); }
GM_HLE_INT(fn_800DE380, A(0), 16) { cf_rp_stfct_build(GM_PASS); }
GM_HLE_INT(fn_800DE3E0, A(1), 4) { cf_rp_stfct_dispose(GM_PASS); }
GM_HLE_INT(fn_800DE3F0, NOTHING) { cf_rp_state_initialize(GM_PASS); }
GM_HLE_INT(fn_800DE410, NOTHING) { cf_rp_state_execute(GM_PASS); }
GM_HLE_INT(fn_800DE430, NOTHING) { cf_rp_state_finalize(GM_PASS); }
GM_HLE_INT(fn_800DE450, NOTHING) { cf_rp_stmgr_refreshState(GM_PASS); }
GM_HLE_INT(fn_800DE460, NOTHING) { cf_rp_stmgr_getState(GM_PASS); }
GM_HLE_INT(fn_800DE470, NOTHING) { cf_rp_stmgr_getNewStateID(GM_PASS); }
GM_HLE_INT(fn_800DE510, SID_RP_START_WAIT, 240) { cf_rp_sinit(GM_PASS); }
GM_HLE_INT(AXSetAuxCReturnVolume, D_80428738, 4) { cf_AXSetAuxCReturnVolume(GM_PASS); }
GM_HLE_INT(ScoreSet__11dScoreMng_cFR7mVec3_cUlii, NOTHING) { cf_sc_ScoreSet_E1F80(GM_PASS); }
GM_HLE_INT(ScoreSet__11dScoreMng_cFP8dActor_cUliff, NOTHING) { cf_sc_ScoreSet_E20A0(GM_PASS); }
GM_HLE_INT(ScoreSet2__11dScoreMng_cFR7mVec3_cUli, NOTHING) { cf_sc_ScoreSet2(GM_PASS); }
GM_HLE_INT(fn_800E22F0, NOTHING) { cf_sc_ScoreSet2_actor(GM_PASS); }
GM_HLE_INT(fn_800E2340, NOTHING) { cf_sc_ScoreSet_all(GM_PASS); }
GM_HLE_INT(UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff, NOTHING) { cf_sc_UnKnownScoreSet(GM_PASS); }
GM_HLE_INT(fn_800E2410, NOTHING) { cf_sc_ScoreSet_coin(GM_PASS); }
GM_HLE_INT(fn_800e25a0__11dScoreMng_cFUlii, NOTHING) { cf_sc_Pl_Score_Set(GM_PASS); }
GM_HLE_INT(getHeadTopPosP__7dAcPy_cFv, NOTHING) { cf_getHeadTopPosP(GM_PASS); }
GM_HLE_INT(fn_800E28A0, NOTHING) { cf_screenTexSize(GM_PASS); }
GM_HLE_INT(fn_800E2A50, D_8042A058, 16) { cf_scr_sinit(GM_PASS); }
GM_HLE_INT(fn_800E2AD0, A(0), 16) { cf_spline_ct(GM_PASS); }
GM_HLE_INT(fn_800E2C30, NOTHING) { cf_spline_dt(GM_PASS); }
GM_HLE_INT(fn_800E2C70, NOTHING) { cf_spline_calc(GM_PASS); }
GM_HLE_INT(fn_800E2D00, NOTHING) { cf_spline_setPoint(GM_PASS); }
GM_HLE_INT(fn_800E2D30, NOTHING) { cf_spline_count(GM_PASS); }
GM_HLE_INT(fn_800E2D60, NOTHING) { cf_spline_getPoint(GM_PASS); }
GM_HLE_INT(fn_800E2D70, NOTHING) { cf_spline_b0(GM_PASS); }
GM_HLE_INT(fn_800E2D90, NOTHING) { cf_spline_b1(GM_PASS); }
GM_HLE_INT(fn_800E2DB0, NOTHING) { cf_spline_b2(GM_PASS); }
GM_HLE_INT(fn_800E2DC0, NOTHING) { cf_spline_dot(GM_PASS); }
GM_HLE_INT(fn_800E2DE0, NOTHING) { cf_spline_curveA(GM_PASS); }
GM_HLE_INT(fn_800E2F10, NOTHING) { cf_spline_curveB(GM_PASS); }
GM_HLE_INT(fn_800E3040, NOTHING) { cf_spline_segA(GM_PASS); }
GM_HLE_INT(fn_800E3160, NOTHING) { cf_spline_segB(GM_PASS); }
GM_HLE_INT(fn_800E3280, A(0), 44) { cf_rect_ct(GM_PASS); }
GM_HLE_INT(fn_800E32F0, A(0), 44) { cf_rect_set(GM_PASS); }
GM_HLE_INT(fn_800E33A0, A(0), 40) { cf_rect_setDist(GM_PASS); }
GM_HLE_INT(fn_800E33C0, A(0), 8) { cf_rect_getPos(GM_PASS); }
GM_HLE_INT(fn_800E3550, A(0), 12) { cf_rect_getPos3(GM_PASS); }
GM_HLE_INT(fn_800E35C0, NOTHING) { cf_rect_wrap(GM_PASS); }
GM_HLE_INT(fn_800E3600, NOTHING) { cf_rect_dt(GM_PASS); }
GM_HLE_INT(fn_800E3640, NOTHING) { cf_res_sceneTable(GM_PASS); }
GM_HLE_INT(fn_800E3660, NOTHING) { cf_res_linkAll(GM_PASS); }
GM_HLE_INT(fn_800E3710, NOTHING) { cf_res_unlinkAll(GM_PASS); }
GM_HLE_INT(fn_800E37C0, NOTHING) { cf_res_empty(GM_PASS); }
GM_HLE_INT(fn_800E37D0, D_8042A069, 4) { cf_res_changeScene(GM_PASS); }
GM_HLE_INT(fn_800E37E0, D_8042874C, 4) { cf_res_sinit(GM_PASS); }
GM_HLE_INT(fn_800E37F0, A(0), TM_SIZE, DSTAGETIMER_C_M_INSTANCE, 4) { cf_tm_ct(GM_PASS); }
GM_HLE_INT(fn_800E3820, A(0), TM_SIZE, DSTAGETIMER_C_M_INSTANCE, 4) { cf_tm_dt(GM_PASS); }
GM_HLE_INT(fn_800E3870, NOTHING) { cf_tm_createInstance(GM_PASS); }
GM_HLE_INT(fn_800E38E0, NOTHING) { cf_tm_deleteInstance(GM_PASS); }
GM_HLE_INT(fn_800E3910, A(0), TM_SIZE) { cf_tm_setTime(GM_PASS); }
GM_HLE_INT(fn_800E3930, A(0), TM_SIZE) { cf_selftest(GM_PASS); cf_test_time(GM_PASS); cf_tm_execute(GM_PASS); }
GM_HLE_INT(fn_800E3A60, A(0), TM_SIZE) { cf_tm_timeUp(GM_PASS); }
GM_HLE_INT(fn_800E3AB0, NOTHING) { cf_cyuukan_ct(GM_PASS); }
GM_HLE_INT(__ct__10dFlagMgr_c, A(0), 1740) { cf_flag_ct(GM_PASS); }
GM_HLE_INT(setup__10dFlagMgr_cFb, A(0), 8) { cf_flag_setup(GM_PASS); }
GM_HLE_INT(applyAndClearAllTimedActions__10dFlagMgr_cFv, A(0), 8) { cf_flag_applyAndClearAllTimedActions(GM_PASS); }
GM_HLE_INT(execute__10dFlagMgr_cFv, A(0), 1740) { cf_flag_execute(GM_PASS); }
GM_HLE_INT(set__10dFlagMgr_cFUcibbbUi, A(0), 8) { cf_flag_set(GM_PASS); }
GM_HLE_INT(findLowestFlagInSet__10dFlagMgr_cFUiUl, NOTHING) { cf_flag_findLowestFlagInSet(GM_PASS); }
GM_HLE_INT(setSpecial__10dFlagMgr_cFUcffUcUiUl, NOTHING) { cf_flag_setSpecial(GM_PASS); }
GM_HLE_INT(get8__10dFlagMgr_cFUc, NOTHING) { cf_flag_get8(GM_PASS); }
GM_HLE_INT(get108__10dFlagMgr_cFUc, NOTHING) { cf_flag_get108(GM_PASS); }
GM_HLE_INT(get208__10dFlagMgr_cFUc, NOTHING) { cf_flag_get208(GM_PASS); }
GM_HLE_INT(get248__10dFlagMgr_cFUc, NOTHING) { cf_flag_get248(GM_PASS); }
GM_HLE_INT(get448__10dFlagMgr_cFUc, NOTHING) { cf_flag_get448(GM_PASS); }
GM_HLE_INT(fn_8010AF40, NOTHING) { cf_gm_build(GM_PASS); }
GM_HLE_INT(fn_8010AF70, A(0), GM_SIZE, D_8042A2C4, 4) { cf_gm_ct(GM_PASS); }
GM_HLE_INT(fn_8010B010, NOTHING) { cf_gm_state_dt(GM_PASS); }
GM_HLE_INT(fn_8010B050, NOTHING) { cf_gm_stfct_dt(GM_PASS); }
GM_HLE_INT(fn_8010B090, NOTHING) { cf_gm_stmgrb_dt(GM_PASS); }
GM_HLE_INT(fn_8010B0F0, NOTHING) { cf_gm_stmgr_dt(GM_PASS); }
GM_HLE_INT(fn_8010B160, A(0), GM_SIZE, D_8042A2C4, 4) { cf_gm_dt(GM_PASS); }
GM_HLE_INT(MWInitializeMutex, A(0), GM_SIZE) { cf_gm_create(GM_PASS); }
GM_HLE_INT(fn_8010B1F0, A(0), GM_SIZE) { cf_gm_execute(GM_PASS); }
GM_HLE_INT(fn_8010B220, NOTHING) { cf_gm_stmgr_executeState(GM_PASS); }
GM_HLE_INT(fn_8010B230, A(0), GM_SIZE) { cf_gm_draw(GM_PASS); }
GM_HLE_INT(fn_8010B240, A(0), GM_SIZE) { cf_gm_doDelete(GM_PASS); }
GM_HLE_INT(fn_8010B250, A(0), GM_SIZE) { cf_gm_initializeState_StartWait(GM_PASS); }
GM_HLE_INT(fn_8010B260, A(0), GM_SIZE) { cf_gm_executeState_StartWait(GM_PASS); }
GM_HLE_INT(fn_8010B290, NOTHING) { cf_gm_stmgr_changeState(GM_PASS); }
GM_HLE_INT(fn_8010B2A0, A(0), GM_SIZE) { cf_gm_finalizeState_StartWait(GM_PASS); }
GM_HLE_INT(fn_8010B2B0, A(0), GM_SIZE) { cf_gm_initializeState_KiMePoseStartWait(GM_PASS); }
GM_HLE_INT(fn_8010B2C0, A(0), GM_SIZE) { cf_gm_executeState_KiMePoseStartWait(GM_PASS); }
GM_HLE_INT(fn_8010B350, A(0), GM_SIZE) { cf_gm_finalizeState_KiMePoseStartWait(GM_PASS); }
GM_HLE_INT(fn_8010B360, A(0), GM_SIZE) { cf_gm_initializeState_KiMePose(GM_PASS); }
GM_HLE_INT(fn_8010B370, A(0), GM_SIZE) { cf_gm_executeState_KiMePose(GM_PASS); }
GM_HLE_INT(fn_8010B400, A(0), GM_SIZE) { cf_gm_finalizeState_KiMePose(GM_PASS); }
GM_HLE_INT(fn_8010B410, A(0), GM_SIZE) { cf_gm_initializeState_MessageOnStage(GM_PASS); }
GM_HLE_INT(fn_8010B420, A(0), GM_SIZE) { cf_gm_executeState_MessageOnStage(GM_PASS); }
GM_HLE_INT(fn_8010B4C0, A(0), GM_SIZE) { cf_gm_finalizeState_MessageOnStage(GM_PASS); }
GM_HLE_INT(fn_8010B4D0, A(0), GM_SIZE) { cf_gm_initializeState_ScoreCalc(GM_PASS); }
GM_HLE_INT(fn_8010B4E0, A(0), GM_SIZE) { cf_gm_executeState_ScoreCalc(GM_PASS); }
GM_HLE_INT(fn_8010B500, A(0), GM_SIZE) { cf_gm_finalizeState_ScoreCalc(GM_PASS); }
GM_HLE_INT(fn_8010B510, A(0), GM_SIZE) { cf_gm_initializeState_MessageDisp(GM_PASS); }
GM_HLE_INT(fn_8010B520, A(0), GM_SIZE) { cf_gm_executeState_MessageDisp(GM_PASS); }
GM_HLE_INT(fn_8010B550, A(0), GM_SIZE) { cf_gm_finalizeState_MessageDisp(GM_PASS); }
GM_HLE_INT(fn_8010B560, A(0), GM_SIZE) { cf_gm_initializeState_MessageExit(GM_PASS); }
GM_HLE_INT(fn_8010B570, A(0), GM_SIZE) { cf_gm_executeState_MessageExit(GM_PASS); }
GM_HLE_INT(fn_8010B5E0, A(0), GM_SIZE) { cf_gm_finalizeState_MessageExit(GM_PASS); }
GM_HLE_INT(fn_8010B5F0, A(0), GM_SIZE) { cf_gm_initializeState_ClearWait(GM_PASS); }
GM_HLE_INT(fn_8010B6A0, A(0), GM_SIZE) { cf_gm_executeState_ClearWait(GM_PASS); }
GM_HLE_INT(fn_8010B6B0, A(0), GM_SIZE) { cf_gm_finalizeState_ClearWait(GM_PASS); }
GM_HLE_INT(fn_8010B6C0, A(0), 16) { cf_gm_stfct_build(GM_PASS); }
GM_HLE_INT(fn_8010B720, A(1), 4) { cf_gm_stfct_dispose(GM_PASS); }
GM_HLE_INT(fn_8010B730, NOTHING) { cf_gm_state_initialize(GM_PASS); }
GM_HLE_INT(fn_8010B750, NOTHING) { cf_gm_state_execute(GM_PASS); }
GM_HLE_INT(fn_8010B770, NOTHING) { cf_gm_state_finalize(GM_PASS); }
GM_HLE_INT(fn_8010B790, NOTHING) { cf_gm_stmgr_initializeState(GM_PASS); }
GM_HLE_INT(fn_8010B7A0, NOTHING) { cf_gm_stmgr_finalizeState(GM_PASS); }
GM_HLE_INT(fn_8010B7B0, NOTHING) { cf_gm_stmgr_refreshState(GM_PASS); }
GM_HLE_INT(fn_8010B7C0, NOTHING) { cf_gm_stmgr_getState(GM_PASS); }
GM_HLE_INT(fn_8010B7D0, NOTHING) { cf_gm_stmgr_getNewStateID(GM_PASS); }
GM_HLE_INT(fn_8010B7E0, NOTHING) { cf_gm_stmgr_getStateID(GM_PASS); }
GM_HLE_INT(fn_8010B7F0, NOTHING) { cf_gm_stmgr_getOldStateID(GM_PASS); }
GM_HLE_INT(fn_8010B890, D_803222CC, 24, SID_GM_START_WAIT, 496, D_8042A2C0, 4) { cf_gm_sinit(GM_PASS); }
GM_HLE_INT(fn_8010BF10, NOTHING) { cf_gm_static_dt(GM_PASS); }
GM_HLE_INT(fn_8015A340, NOTHING) { cf_pw_build(GM_PASS); }
GM_HLE_INT(fn_8015A370, A(0), PW_SIZE, D_8042A33C, 4) { cf_pw_ct(GM_PASS); }
GM_HLE_INT(fn_8015A430, NOTHING) { cf_pw_state_dt(GM_PASS); }
GM_HLE_INT(fn_8015A470, NOTHING) { cf_pw_stfct_dt(GM_PASS); }
GM_HLE_INT(fn_8015A4B0, NOTHING) { cf_pw_stmgrb_dt(GM_PASS); }
GM_HLE_INT(fn_8015A510, NOTHING) { cf_pw_stmgr_dt(GM_PASS); }
GM_HLE_INT(fn_8015A580, A(0), PW_SIZE) { cf_pw_dt(GM_PASS); }
GM_HLE_INT(fn_8015A610, A(0), PW_SIZE) { cf_pw_create(GM_PASS); }
GM_HLE_INT(fn_8015A810, A(0), PW_SIZE) { cf_pw_execute(GM_PASS); }
GM_HLE_INT(fn_8015A880, NOTHING) { cf_pw_stmgr_executeState(GM_PASS); }
GM_HLE_INT(fn_8015A890, A(0), PW_SIZE) { cf_pw_draw(GM_PASS); }
GM_HLE_INT(fn_8015A8D0, A(0), PW_SIZE, D_8042A33C, 4) { cf_pw_doDelete(GM_PASS); }
GM_HLE_INT(fn_8015A910, A(0), PW_SIZE, A(6), 956) { cf_pw_setWorldCourseWrite(GM_PASS); }
GM_HLE_INT(fn_8015AB20, A(0), PW_SIZE) { cf_pw_TitleDispChkWrite(GM_PASS); }
GM_HLE_INT(fn_8015AC30, A(0), PW_SIZE) { cf_pw_SelectCursorSetup(GM_PASS); }
GM_HLE_INT(fn_8015AC60, A(0), PW_SIZE) { cf_pw_initializeState_InitWait(GM_PASS); }
GM_HLE_INT(fn_8015AC70, A(0), PW_SIZE) { cf_pw_executeState_InitWait(GM_PASS); }
GM_HLE_INT(fn_8015AD60, NOTHING) { cf_pw_stmgr_changeState(GM_PASS); }
GM_HLE_INT(fn_8015AD70, A(0), PW_SIZE) { cf_pw_finalizeState_InitWait(GM_PASS); }
GM_HLE_INT(fn_8015AD80, A(0), PW_SIZE) { cf_pw_initializeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT(fn_8015ADF0, A(0), PW_SIZE) { cf_pw_executeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT(fn_8015AE50, A(0), PW_SIZE) { cf_pw_finalizeState_OpenAnimeEndWait(GM_PASS); }
GM_HLE_INT(fn_8015AE70, A(0), PW_SIZE) { cf_pw_initializeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_INT(fn_8015AEE0, A(0), PW_SIZE) { cf_pw_executeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_INT(fn_8015AF40, A(0), PW_SIZE) { cf_pw_finalizeState_ButtonChangeAnimeEndWait(GM_PASS); }
GM_HLE_INT(fn_8015AF50, A(0), PW_SIZE) { cf_pw_initializeState_PauseDisp(GM_PASS); }
GM_HLE_INT(fn_8015AF60, A(0), PW_SIZE) { cf_pw_executeState_PauseDisp(GM_PASS); }
GM_HLE_INT(fn_8015B020, A(0), PW_SIZE) { cf_pw_finalizeState_PauseDisp(GM_PASS); }
GM_HLE_INT(fn_8015B030, A(0), PW_SIZE) { cf_pw_initializeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_INT(fn_8015B050, A(0), PW_SIZE) { cf_pw_executeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_INT(fn_8015B0B0, A(0), PW_SIZE) { cf_pw_finalizeState_HitAnimeEndWait(GM_PASS); }
GM_HLE_INT(fn_8015B0C0, A(0), PW_SIZE) { cf_pw_initializeState_ClouseAnimeEndWait(GM_PASS); }
GM_HLE_INT(fn_8015B0E0, A(0), PW_SIZE) { cf_pw_executeState_ClouseAnimeEndWait(GM_PASS); }
GM_HLE_INT(fn_8015B140, A(0), PW_SIZE) { cf_pw_finalizeState_ClouseAnimeEndWait(GM_PASS); }
GM_HLE_INT(fn_8015B150, A(0), 16) { cf_pw_stfct_build(GM_PASS); }
GM_HLE_INT(fn_8015B1B0, A(1), 4) { cf_pw_stfct_dispose(GM_PASS); }
GM_HLE_INT(fn_8015B1C0, NOTHING) { cf_pw_state_initialize(GM_PASS); }
GM_HLE_INT(fn_8015B1E0, NOTHING) { cf_pw_state_execute(GM_PASS); }
GM_HLE_INT(fn_8015B200, NOTHING) { cf_pw_state_finalize(GM_PASS); }
GM_HLE_INT(fn_8015B220, NOTHING) { cf_pw_stmgr_initializeState(GM_PASS); }
GM_HLE_INT(fn_8015B230, NOTHING) { cf_pw_stmgr_finalizeState(GM_PASS); }
GM_HLE_INT(fn_8015B240, NOTHING) { cf_pw_stmgr_refreshState(GM_PASS); }
GM_HLE_INT(fn_8015B250, NOTHING) { cf_pw_stmgr_getState(GM_PASS); }
GM_HLE_INT(fn_8015B260, NOTHING) { cf_pw_stmgr_getNewStateID(GM_PASS); }
GM_HLE_INT(fn_8015B270, NOTHING) { cf_pw_stmgr_getStateID(GM_PASS); }
GM_HLE_INT(fn_8015B280, NOTHING) { cf_pw_stmgr_getOldStateID(GM_PASS); }
GM_HLE_INT(fn_8015B320, D_803279C4, 24, SID_PW_INIT_WAIT, 368, D_8042A338, 4) { cf_pw_sinit(GM_PASS); }
GM_HLE_INT(fn_8015B820, NOTHING) { cf_pw_static_dt(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=courseflow)
   The leaves that work on their arguments alone (no calls, no loops, every address an argument's or
   a constant's plus an offset, nothing stored at a fixed address, no float arguments) over a scratch
   object whose words are small numbers, pointers into the scratch, floats or anything; run once,
   from dStageTimer_c::execute (fn_800E3930). */
#define CF_SCRATCH          0x80380000u
#define CF_SCRATCH_LEN      0x2000
static const gm_test_t cf_tests[] = {
    GM_TEST(getRandomSeed__8dGameComFv, 0, "!"), GM_TEST(fn_800B3B20, 0, "!"),
    GM_TEST(isGameStop__8dGameComFUl, 0, "!i"), GM_TEST(fn_800DDF80, 0, "!Pi"), GM_TEST(fn_800DDFA0, 0, "!P"),
    GM_TEST(fn_800DDFB0, 0, "!"), GM_TEST(fn_800DDFC0, 0, "!"), GM_TEST(fn_800DDFD0, 0, "!P"),
    GM_TEST(fn_800DDFE0, 0, "!"), GM_TEST(fn_800DDFF0, 0, "!"), GM_TEST(fn_800DE000, 0, "!P"),
    GM_TEST(fn_800DE010, 0, "!"), GM_TEST(fn_800DE270, 0, "!"), GM_TEST(fn_800DE280, 0, "!"),
    GM_TEST(fn_800DE3E0, 0, "!iP"), GM_TEST(fn_800E2D60, 0, "!Pi"), GM_TEST(fn_800E37C0, 0, "!"),
    GM_TEST(fn_800E3910, 0, "!Pi"), GM_TEST(MWInitializeMutex, 0, "!P"), GM_TEST(fn_8010B230, 0, "!"),
    GM_TEST(fn_8010B240, 0, "!"), GM_TEST(fn_8010B250, 0, "!"), GM_TEST(fn_8010B2A0, 0, "!"),
    GM_TEST(fn_8010B350, 0, "!"), GM_TEST(fn_8010B360, 0, "!"), GM_TEST(fn_8010B400, 0, "!"),
    GM_TEST(fn_8010B410, 0, "!"), GM_TEST(fn_8010B4C0, 0, "!"), GM_TEST(fn_8010B4D0, 0, "!"),
    GM_TEST(fn_8010B510, 0, "!P"), GM_TEST(fn_8010B550, 0, "!"), GM_TEST(fn_8010B5E0, 0, "!"),
    GM_TEST(fn_8010B6A0, 0, "!"), GM_TEST(fn_8010B6B0, 0, "!"), GM_TEST(fn_8010B720, 0, "!iP"),
    GM_TEST(fn_8015AC60, 0, "!"), GM_TEST(fn_8015AD70, 0, "!"), GM_TEST(fn_8015AE50, 0, "!P"),
    GM_TEST(fn_8015AF40, 0, "!P"), GM_TEST(fn_8015B0B0, 0, "!P"), GM_TEST(fn_8015B140, 0, "!P"),
    GM_TEST(fn_8015B1B0, 0, "!iP"),
};
static void cf_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < CF_SCRATCH_LEN; a += 4) {
        const uint32_t v = gm_rand(), k = gm_rand() % 5;
        gm_set_u32(CF_SCRATCH + a, k == 0 ? CF_SCRATCH + (v & 0xFFC) : k == 1 ? v & 7 : k == 2 ? v & 0xFFFF
                                    : k == 3 ? 0x3F000000u + (v & 0x80FFFFFFu) : v);
    }
}
static uint32_t cf_arg(char k) {
    if (k == 'P') return CF_SCRATCH + 0x400 * (gm_rand() % 4);
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void cf_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("courseflow")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { CF_SCRATCH, CF_SCRATCH_LEN };
    const gm_selftest_t t = { "courseflow", cf_tests, (int)(sizeof cf_tests / sizeof *cf_tests), 300, r, 1, cf_randomize, cf_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
