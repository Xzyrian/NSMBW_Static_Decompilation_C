/* gm_pl_base.c - daPlBase_c, the player's base class (physics, states, collision, demos, sounds):
 * the methods of its unit (main program 0x800460D0-0x8005B39F, NSMBW-Decomp's d_a_player_base.cpp)
 * that were not native yet - 134 from the transliteration gm_d_player_conv.c and 211 that ran
 * recompiled only - as the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_dol-player-base.md). The unit's other 218 functions stay where they are (gm_d_player_base.c
 * and gm_d_player.c's natives, the StateID templates in gm_state_ids.c, rt_aspect.c's hooks).
 * Every daPlBase_c method here also runs on dAcPy_c and daYoshi_c objects (they derive from it).
 *
 * Names: the methods from NSMBW-Decomp's d_a_player_base.cpp (reference only, no code copied), matched
 * to the binary by the calls each makes, the known names (the transliteration's, gm_d_player_base.c's,
 * the symbols) and their order; a comment says "(the name by its place ...)" where only the order and
 * the size place it, "(by use)" where the source has no function there (the header's inline / template
 * functions the compiler emitted in this unit). The fields (PL_ daPlBase_c's, AC_ dActor_c /
 * dBaseActor_c's, FB_ fBase_c's) from NSMBW-Decomp's class layout (clang, 32-bit big-endian: the same
 * offsets as the code, fBase_c's vtable pointer at 0x60 as CodeWarrior places it); a member inside a
 * class with a vtable stays "member + offset". The StateIDs from the static init's registrations; the
 * addresses the other natives name with their names; .sdata2 constants by value; strings by their text.
 *
 * Converted from the recompiled bodies by a script (not committed), the branches structured (if /
 * else, for (;;) loops with GM_LOOP() on every PowerPC back-edge - also the loops entered at their test,
 * && / || chains for the compiler's short-circuit conditions; a branch into another arm's code repeats
 * that code up to the merge, mostly a return's few statements) - no gotos. Register-exact (gm_i2.h,
 * RT_GM_VERIFY_REGS=1): r0-r12, CR, CTR, XER[CA], f0-f13 and both paired-single halves as the PowerPC
 * code leaves them; framed functions push the PowerPC frame with its prologue replayed (I2_FN) and keep
 * r14-r31 as the PowerPC code holds them at each call (NV_R); calls go out as bl (BL, ICALL: LR = the
 * return address), tail calls as the PowerPC b does. */
#include "gm_i2.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- the natives' shorthands (as gm_wm_actors.h) */
#define F(n)        ctx->f[n].d
#define FU(n)       ctx->f[n].u
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))
/* an indirect call (bctrl: LR = the return address) */
#define ICALL(ra)   (ctx->lr = (ra), ppc_call_indirect(ctx, base, ctx->ctr))
/* a load / store with update (lwzu ...: the address register takes the effective address) */
#define UPD(r, d, op)  do { uint32_t ea_ = R(r) + (d); op; R(r) = ea_; } while (0)
#define UPDX(r, x, op) do { uint32_t ea_ = R(r) + R(x); op; R(r) = ea_; } while (0)
/* addic (XER[CA] = the carry) / slw (a shift over 31: 0) */
static inline uint32_t pb_addic(ppc_context *ctx, int d, uint32_t a, uint32_t k) { uint32_t v = a + k; ctx->r[d] = v; ctx->xer_ca = v < a; return v; }
#define ADDIC(d, a, k) pb_addic(ctx, (d), (a), (k))
static inline uint32_t pb_slw(uint32_t v, uint32_t n) { n &= 63; return n > 31 ? 0 : v << n; }
#define SLW(v, n)   pb_slw((v), (n))
/* the high half of an address as lis leaves it (addi's low half is signed) */
#define LIS(a)      ((((uint32_t)(a)) + 0x8000u) & 0xFFFF0000u)

/* ---- the fields (NSMBW-Decomp's layout, checked against the offsets the code uses) */
#define FB_PARAM                     4      /* u32 mParam */
#define FB_PROF_NAME                 8      /* ProfileName mProfName */
#define FB_VTABLE                    96     /* (fBase_c's vtable pointer) */
#define AC_POS_X                     172    /* class mVec3_c mPos (x; y, z after it) */
#define AC_POS_Y                     176    /* mPos.y */
#define AC_POS_Z                     180    /* mPos.z */
#define AC_LAST_POS_X                184    /* class mVec3_c mLastPos (x; y, z after it) */
#define AC_LAST_POS_Y                188    /* mLastPos.y */
#define AC_LAST_POS_Z                192    /* mLastPos.z */
#define AC_CENTER_OFFS_Y             212    /* mCenterOffs.y */
#define AC_SPEED_X                   232    /* class mVec3_c mSpeed (x; y, z after it) */
#define AC_SPEED_Y                   236    /* mSpeed.y */
#define AC_SPEED_Z                   240    /* mSpeed.z */
#define AC_ANGLE_X                   256    /* class mAng3_c mAngle (x; y, z after it) */
#define AC_ANGLE_ANGLE               258    /* mAngle.mAngle */
#define AC_SPEED_F                   268    /* float mSpeedF */
#define AC_MAX_SPEED_F               272    /* float mMaxSpeedF */
#define AC_ACCEL_Y                   276    /* float mAccelY */
#define AC_MAX_FALL_SPEED            280    /* float mMaxFallSpeed */
#define AC_ACCEL_F                   284    /* float mAccelF */
#define AC_CC                        328    /* class dCc_c mCc */
#define AC_BC                        492    /* class dBc_c mBc */
#define AC_RC                        732    /* class dRc_c mRc */
#define AC_1EB_X                     784    /* class mVec2_c m_1eb (x; y, z after it) */
#define AC_VISIBLE_AREA_SIZE_Y       796    /* mVisibleAreaSize.y */
#define AC_VISIBLE_AREA_OFFSET_Y     804    /* mVisibleAreaOffset.y */
#define AC_DIRECTION                 840    /* u8 mDirection */
#define AC_AREA_NO                   841    /* u8 mAreaNo */
#define AC_EAT_BEHAVIOR              877    /* u8 mEatBehavior */
#define AC_ATTENTION_MODE            896    /* int mAttentionMode */
#define AC_KIND                      908    /* u8 mKind */
#define AC_PLAYER_NO                 909    /* s8 mPlayerNo */
#define AC_EXEC_STOP_MASK            910    /* u8 mExecStopMask */
#define AC_LAYER                     911    /* u8 mLayer */
#define PL_SQUISH_STATE              916    /* SquishState_e mSquishState */
#define PL_SQUISH_KEYFRAME_IDX       920    /* int mSquishKeyframeIdx */
#define PL_SQUISH_SCALE              924    /* float mSquishScale */
#define PL_SQUISH_NO_MOVE_TIMER      928    /* int mSquishNoMoveTimer */
#define PL_SQUISH_COOLDOWN_TIMER     932    /* int mSquishCooldownTimer */
#define PL_BG_PRESS_ACTIVE           944    /* u32 mBgPressActive */
#define PL_BG_PRESS_FLAGS            948    /* u32 mBgPressFlags */
#define PL_VIEW_LIMIT_PADDING        1004   /* float mViewLimitPadding */
#define PL_KIME_POSE_MODE            1008   /* KimePoseMode_e mKimePoseMode */
#define PL_DEMO_STATE                1012   /* s8 mDemoState */
#define PL_DOKAN_ENTER_NEXT_GOTO_ID  1016   /* int mDokanEnterNextGotoID */
#define PL_WARP_POS_X                1020   /* class mVec3_c mWarpPos (x; y, z after it) */
#define PL_WARP_POS_Y                1024   /* mWarpPos.y */
#define PL_WARP_POS_Z                1028   /* mWarpPos.z */
#define PL_DOKAN_MOVE_SPEED_X        1032   /* class mVec2_c mDokanMoveSpeed (x; y, z after it) */
#define PL_DOKAN_MOVE_SPEED_Y        1036   /* mDokanMoveSpeed.y */
#define PL_ROLL_DOKAN_ANGLE          1040   /* short mRollDokanAngle */
#define PL_DOKAN_MODE                1044   /* DemoDokanMode_e mDokanMode */
#define PL_DOKAN_DIR                 1048   /* u8 mDokanDir */
#define PL_DOKAN_BG_CTR              1052   /* dBg_ctr_c * mpDokanBgCtr */
#define PL_DOKAN_COUNTER_L           1056   /* u8 mDokanCounterL */
#define PL_DOKAN_COUNTER_R           1057   /* u8 mDokanCounterR */
#define PL_DOKAN_OFFSET_Y            1060   /* float mDokanOffsetY */
#define PL_DOKAN_SHIFT_XEPSILON      1064   /* float mDokanShiftXEpsilon */
#define PL_RAIL_DOKAN_RAIL_INDEX     1068   /* short mRailDokanRailIndex */
#define PL_RAIL_DOKAN_NEXT_NODE_TIMER 1070   /* short mRailDokanNextNodeTimer */
#define PL_GOAL_DEMO_INDEX           1072   /* int mGoalDemoIndex */
#define PL_GOAL_TOUCH_ORDER          1076   /* int mGoalTouchOrder */
#define PL_GOAL_POLE_END_Y           1080   /* float mGoalPoleEndY */
#define PL_TIMER_A8                  1084   /* int mTimer_a8 */
#define PL_GOAL_JUMP_TARGET_X        1088   /* class mVec3_c mGoalJumpTarget (x; y, z after it) */
#define PL_GOAL_JUMP_TARGET_Y        1092   /* mGoalJumpTarget.y */
#define PL_GOAL_JUMP_TARGET_Z        1096   /* mGoalJumpTarget.z */
#define PL_GOAL_JUMP_FRAME_COUNT     1100   /* int mGoalJumpFrameCount */
#define PL_CONTROL_DEMO_TARGET_POS_X 1104   /* class mVec3_c mControlDemoTargetPos (x; y, z after it) */
#define PL_CONTROL_DEMO_SPEED_F      1116   /* float mControlDemoSpeedF */
#define PL_ITEM_KINOPIO_DIRECTION    1120   /* int mItemKinopioDirection */
#define PL_ITEM_KINOPIO_TURN_TIMER   1124   /* int mItemKinopioTurnTimer */
#define PL_BOSS_DEMO_LAND_TIMER      1128   /* int mBossDemoLandTimer */
#define PL_ENDING_DANCE_KEY_TIMERS   1132   /* int[5] mEndingDanceKeyTimers */
#define PL_ENDING_DANCE_INACTIVITY_TIMER 1152   /* int mEndingDanceInactivityTimer */
#define PL_TIMER_F4                  1160   /* int mTimer_f4 */
#define PL_SLIP_END_TIMER            1164   /* int mSlipEndTimer */
#define PL_AUTO_SLIP_TIMER           1168   /* s8 mAutoSlipTimer */
#define PL_TURN_SMOKE_EFFECT         1172   /* class dEf::followEffect_c mTurnSmokeEffect */
#define PL_TURN_GROUND_TYPE          1448   /* int mTurnGroundType */
#define PL_TURN_EFFECT_FADE          1452   /* u8 mTurnEffectFade */
#define PL_HIT_ATTACK_DROP_EFFECT    1456   /* class mEf::levelEffect_c mHitAttackDropEffect */
#define PL_WAS_STAFF_CREDIT_GROUND_HIP_ATTACK 1752   /* int wasStaffCreditGroundHipAttack */
#define PL_JUMP_DAI_OFFSET_X         1756   /* class mVec3_c mJumpDaiOffset (x; y, z after it) */
#define PL_JUMP_DAI_OFFSET_Y         1760   /* mJumpDaiOffset.y */
#define PL_JUMP_DAI_OFFSET_Z         1764   /* mJumpDaiOffset.z */
#define PL_JUMP_DAI_SPEED_F          1768   /* float mJumpDaiSpeedF */
#define PL_JUMP_DAI_FALL_TIMER       1772   /* int mJumpDaiFallTimer */
#define PL_DEMO_ANIME                1776   /* AnimePlayArg_e mDemoAnime */
#define PL_SMOKE_EFFECT              1784   /* class mEf::levelEffect_c mSmokeEffect */
#define PL_SLIP_SMOKE_EFFECT         2080   /* class mEf::levelEffect_c mSlipSmokeEffect */
#define PL_BRAKE_SMOKE_EFFECT        2376   /* class mEf::levelEffect_c mBrakeSmokeEffect */
#define PL_RUN_EFFECT                2672   /* class mEf::levelEffect_c mRunEffect */
#define PL_QUICKSAND_SPLASH_EFFECT   2968   /* class mEf::levelEffect_c mQuicksandSplashEffect */
#define PL_QUICKSAND_SINK_EFFECT     3264   /* class mEf::levelEffect_c mQuicksandSinkEffect */
#define PL_MDL_MNG                   3560   /* dPyMdlMng_c * mpMdlMng */
#define PL_SND_OBJ                   3564   /* class dAudio::SndObjctPly_c mSndObj */
#define PL_KEY                       3748   /* class dAcPyKey_c mKey */
#define PL_RIDE_ACTOR_ID             4104   /* fBaseID_e mRideActorID */
#define PL_HIP_ATTACK_PLAYER_ID      4112   /* fBaseID_e mHipAttackPlayerID */
#define PL_MODEL_HEIGHT              4144   /* float mModelHeight */
#define PL_AMI_LAYER                 4149   /* u8 mAmiLayer */
#define PL_PLAYER_LAYER              4150   /* u8 mPlayerLayer */
#define PL_LAST_POS_DELTA_X          4152   /* class mVec3_c mLastPosDelta (x; y, z after it) */
#define PL_LAST_POS_DELTA_Y          4156   /* mLastPosDelta.y */
#define PL_LAST_POS_DELTA_Z          4160   /* mLastPosDelta.z */
#define PL_LIFT_RELATED_POS_X        4164   /* class mVec3_c mLiftRelatedPos (x; y, z after it) */
#define PL_LIFT_RELATED_POS_Y        4168   /* mLiftRelatedPos.y */
#define PL_LIFT_RELATED_POS_Z        4172   /* mLiftRelatedPos.z */
#define PL_PREV_SPEED_Y              4180   /* float mPrevSpeedY */
#define PL_TOP_HEIGHT                4184   /* float mTopHeight */
#define PL_AIR_TOP_HEIGHT            4188   /* float mAirTopHeight */
#define PL_NO_GRAVITY_TIMER          4204   /* int mNoGravityTimer */
#define PL_DAMAGE_INVULN_TIMER       4212   /* int mDamageInvulnTimer */
#define PL_POWERUP_CHANGE_INVULN_TIMER 4216   /* int mPowerupChangeInvulnTimer */
#define PL_TIMER_CE8                 4220   /* int mTimer_ce8 */
#define PL_STAR_COUNT                4225   /* s8 mStarCount */
#define PL_PL_COMBO_COUNT            4226   /* s8 mPlComboCount */
#define PL_NEW_FOLLOW_MAME_KURIBO    4228   /* u32 mNewFollowMameKuribo */
#define PL_POWERUP                   4240   /* PLAYER_POWERUP_e mPowerup */
#define PL_BG_PUSH_FORCE_X           4292   /* class mVec3_c mBgPushForce (x; y, z after it) */
#define PL_BG_PUSH_FORCE_Y           4296   /* mBgPushForce.y */
#define PL_BG_PUSH_FORCE_Z           4300   /* mBgPushForce.z */
#define PL_EXTRA_PUSH_FORCE_X        4304   /* float mExtraPushForceX */
#define PL_NOW_BG_CROSS1             4308   /* u32 mNowBgCross1 */
#define PL_NOW_BG_CROSS2             4312   /* u32 mNowBgCross2 */
#define PL_OLD_BG_CROSS1             4316   /* u32 mOldBgCross1 */
#define PL_OLD_BG_CROSS2             4320   /* u32 mOldBgCross2 */
#define PL_BG_FOOT_HISTORY           4324   /* u32[10] mBgFootHistory */
#define PL_STAND_ON_UNIT_TYPE        4364   /* u32 mStandOnUnitType */
#define PL_GROUND_TYPE               4380   /* GroundType_e mGroundType */
#define PL_D8C                       4384   /* float m_d8c */
#define PL_NO_HIT_OBJ_TIMER          4388   /* int mNoHitObjTimer */
#define PL_MOVE_SAKA_ANGLE           4392   /* short mMoveSakaAngle */
#define PL_PREV_MOVE_SAKA_ANGLE      4394   /* short mPrevMoveSakaAngle */
#define PL_STILL_SAKA_ANGLE          4396   /* short mStillSakaAngle */
#define PL_PREV_STILL_SAKA_ANGLE     4398   /* short mPrevStillSakaAngle */
#define PL_ADJACENT_SLOPE_ANGLE      4400   /* short mAdjacentSlopeAngle */
#define PL_AIR_WALK_TIMER            4404   /* int mAirWalkTimer */
#define PL_WATER_HEIGHT              4408   /* float mWaterHeight */
#define PL_PREV_WATER_HEIGHT         4412   /* float mPrevWaterHeight */
#define PL_WATER_DEPTH               4416   /* int mWaterDepth */
#define PL_SINK_SAND_HEIGHT          4420   /* float mSinkSandHeight */
#define PL_IS_BG_DAMAGE              4424   /* _Bool mIsBgDamage */
#define PL_BG_DAMAGE_TYPE            4425   /* s8 mBgDamageType */
#define PL_WATER_TYPE                4426   /* u8 mWaterType */
#define PL_AIR_WATER_HIT_POS_X       4428   /* class mVec3_c mAirWaterHitPos (x; y, z after it) */
#define PL_AIR_WATER_HIT_POS_Y       4432   /* mAirWaterHitPos.y */
#define PL_AIR_WATER_HIT_POS_Z       4436   /* mAirWaterHitPos.z */
#define PL_AIR_WATER_HIT_ANGLE       4440   /* short mAirWaterHitAngle */
#define PL_KANI_HEIGHT               4444   /* float mKaniHeight */
#define PL_RIDE_NUT_HEIGHT           4448   /* float mRideNutHeight */
#define PL_CC1                       4452   /* class dCc_c mCc1 */
#define PL_ATT_CC1                   4616   /* class dCc_c mAttCc1 */
#define PL_ATT_CC2                   4780   /* class dCc_c mAttCc2 */
#define PL_ATT_CC3                   4944   /* class dCc_c mAttCc3 */
#define PL_CC_REV_SPEED_F            5108   /* float mCcRevSpeedF */
#define PL_CC_REV_TOTAL_OFFS_X       5112   /* float mCcRevTotalOffsX */
#define PL_CC_REV_TOTAL_OFFS_Y       5116   /* float mCcRevTotalOffsY */
#define PL_CC_REV_RATE               5120   /* float mCcRevRate */
#define PL_CC_REV_SET                5124   /* _Bool mCcRevSet */
#define PL_CC_HAS_INITIAL_REV_Y      5125   /* _Bool mCcHasInitialRevY */
#define PL_CC_REV_DISABLED_TIMER     5128   /* int mCcRevDisabledTimer */
#define PL_IS_DISP_LIMIT_R           5132   /* u8 mIsDispLimitR */
#define PL_IS_DISP_LIMIT_L           5133   /* u8 mIsDispLimitL */
#define PL_DISP_LIMIT_ADJ_R          5136   /* float mDispLimitAdjR */
#define PL_DISP_LIMIT_ADJ_L          5140   /* float mDispLimitAdjL */
#define PL_DEMO_STATE_MGR            5144   /* class sFStateMgr_c<class daPlBase_c, class sStateMethodUsr_FI_c> mDemoStateMgr */
#define PL_DEMO_STATE_ARG            5204   /* int mDemoStateArg */
#define PL_DEMO_SUBSTATE             5208   /* int mDemoSubstate */
#define PL_DEMO_SUBSTATE_TIMER       5212   /* int mDemoSubstateTimer */
#define PL_IS_DEMO_MODE              5216   /* _Bool mIsDemoMode */
#define PL_STATE_MGR                 5220   /* class sFStateMgr_c<class daPlBase_c, class sStateMethodUsr_FI_c> mStateMgr */
#define PL_STATE_ARG                 5280   /* void * mStateArg */
#define PL_SUBSTATE                  5284   /* int mSubstate */
#define PL_SUBSTATE_TIMER            5288   /* int mSubstateTimer */
#define PL_SUBSTATE_VALUE            5292   /* int mSubstateValue */
#define PL_PRESS_ATTACH_POS_X        5296   /* class mVec3_c mPressAttachPos (x; y, z after it) */
#define PL_PRESS_ATTACH_POS_Y        5300   /* mPressAttachPos.y */
#define PL_WIND_GROUND_TIMER         5308   /* int mWindGroundTimer */
#define PL_WIND_SPEED                5312   /* float mWindSpeed */
#define PL_1134                      5320   /* float m_1134 */
#define PL_1138                      5324   /* float m_1138 */
#define PL_113C                      5328   /* float m_113c */
#define PL_PLAYER_TYPE               5332   /* PLAYER_TYPE_e mPlayerType */
#define VT_EXECUTE_MAIN              212    /* void daPlBase_c::executeMain() (the vtable's slot 51) */
#define VT_IS_ITEM_KINOPIO           224    /* bool daPlBase_c::isItemKinopio() (the vtable's slot 54) */
#define VT_GET_TALL_TYPE             232    /* u8 daPlBase_c::getTallType(s8) (the vtable's slot 56) */
#define VT_GET_HEAD_BG_POINT_DATA    236    /* const sBcMany *daPlBase_c::getHeadBgPointData() (the vtable's slot 57) */
#define VT_GET_WALL_BG_POINT_DATA    240    /* const sBcMany *daPlBase_c::getWallBgPointData() (the vtable's slot 58) */
#define VT_GET_FOOT_BG_POINT_DATA    244    /* const sBcMany *daPlBase_c::getFootBgPointData() (the vtable's slot 59) */
#define VT_GET_STAND_HEAD_BG_POINT_Y 248    /* float daPlBase_c::getStandHeadBgPointY() (the vtable's slot 60) */
#define VT_CHECK_BG_CROSS_SUB        252    /* void daPlBase_c::checkBgCrossSub() (the vtable's slot 61) */
#define VT_POST_BG_CROSS             256    /* void daPlBase_c::postBgCross() (the vtable's slot 62) */
#define VT_GET_SAND_SINK_RATE        260    /* float daPlBase_c::getSandSinkRate() (the vtable's slot 63) */
#define VT_SET_REDUCTION_BOYON       276    /* void daPlBase_c::setReductionBoyon() (the vtable's slot 67) */
#define VT_SET_PRESS_BG_DAMAGE       280    /* bool daPlBase_c::setPressBgDamage(int, int) (the vtable's slot 68) */
#define VT_IS_CHANGE                 288    /* bool daPlBase_c::isChange() (the vtable's slot 70) */
#define VT_CHANGE_NEXT_SCENE         292    /* void daPlBase_c::changeNextScene(int) (the vtable's slot 71) */
#define VT_IS_ENABLE_DOKAN_IN_STATUS 296    /* bool daPlBase_c::isEnableDokanInStatus() (the vtable's slot 72) */
#define VT_INITIAL_NORMAL            620    /* void daPlBase_c::initialNormal() (the vtable's slot 153) */
#define VT_SET_FALL_DOWN_DEMO        632    /* void daPlBase_c::setFallDownDemo() (the vtable's slot 156) */
#define VT_SET_DOKAN_IN              636    /* bool daPlBase_c::setDokanIn(DokanDir_e dir) (the vtable's slot 157) */
#define VT_INIT_DEMO_OUT_DOKAN       640    /* void daPlBase_c::initDemoOutDokan() (the vtable's slot 158) */
#define VT_UPDATE_DEMO_KIME_POSE     644    /* bool daPlBase_c::updateDemoKimePose(ClearType_e clearType) (the vtable's slot 159) */
#define VT_INITIALIZE_DEMO_CONTROL   656    /* void daPlBase_c::initializeDemoControl() (the vtable's slot 162) */
#define VT_CHANGE_STATE              660    /* void daPlBase_c::changeState(const sStateIDIf_c &stateID, void *arg) (the vtable's slot 163) */
#define VT_CHECK_WALK_NEXT_ACTION    884    /* bool daPlBase_c::checkWalkNextAction() (the vtable's slot 219) */
#define VT_SET_WAIT_ACTION_ANM       888    /* void daPlBase_c::setWaitActionAnm(AnmBlend_e) (the vtable's slot 220) */
#define VT_SET_WALK_ACTION_ANM       892    /* void daPlBase_c::setWalkActionAnm(AnmBlend_e) (the vtable's slot 221) */
#define VT_WALK_ACTION_INIT_WAIT     896    /* void daPlBase_c::walkActionInit_Wait(AnmBlend_e) (the vtable's slot 222) */
#define VT_SET_SLIP_ACTION           920    /* void daPlBase_c::setSlipAction() (the vtable's slot 228) */
#define VT_SLIP_ACTION_MOVE          924    /* void daPlBase_c::slipActionMove(int) (the vtable's slot 229) */
#define VT_SET_HIP_ATTACK_ATTACK_START 932    /* void daPlBase_c::setHipAttack_AttackStart() (the vtable's slot 231) */
#define VT_RELEASE_FUNSUI_ACTION     936    /* void daPlBase_c::releaseFunsuiAction() (the vtable's slot 232) */
#define VT_GET_CLOUD_OFFSET_Y        940    /* float daPlBase_c::getCloudOffsetY() (the vtable's slot 233) */
#define VT_GET_GRAVITY_DATA          964    /* const float *daPlBase_c::getGravityData() (the vtable's slot 239) */
#define VT_IS_CARRY                  968    /* bool daPlBase_c::isCarry() (the vtable's slot 240) */
#define VT_IS_LIFT_UP                972    /* bool daPlBase_c::isLiftUp() (the vtable's slot 241) */
#define VT_IS_STAR                   980    /* int daPlBase_c::isStar() (the vtable's slot 243) */
#define VT_END_STAR                  988    /* void daPlBase_c::endStar() (the vtable's slot 245) */
#define VT_IS_NO_DAMAGE              1008   /* bool daPlBase_c::isNoDamage() (the vtable's slot 250) */
#define VT_SET_JUMP                  1020   /* bool daPlBase_c::setJump(float jumpSpeed, float speedF, bool allowSteer, int keyMode, int jumpMode) (the vtable's slot 253) */
#define VT_CLEAR_JUMP_ACTION_INFO    1036   /* void daPlBase_c::clearJumpActionInfo(int) (the vtable's slot 257) */
#define VT_SET_LAND_SE               1044   /* void daPlBase_c::setLandSE() (the vtable's slot 259) */
#define VT_SET_HIP_ATTACK_EFFECT     1056   /* void daPlBase_c::setHipAttackEffect() (the vtable's slot 262) */
#define VT_SET_ZPOSITION_1           1060   /* void daPlBase_c::setZPosition() (the vtable's slot 263) */
#define VT_SET_ZPOSITION_2           1064   /* void daPlBase_c::setZPosition(float) (the vtable's slot 264) */
#define VT_SET_ZPOSITION_DIRECT      1068   /* void daPlBase_c::setZPositionDirect(float) (the vtable's slot 265) */
#define VT_START_PLAYER_VOICE        1076   /* void daPlBase_c::startPlayerVoice(int, int) (the vtable's slot 267) */
#define VT_START_QUAKE_SHOCK         1084   /* void daPlBase_c::startQuakeShock(dQuake_c::TYPE_SHOCK_e) (the vtable's slot 269) */
#define VT_GET_MUKI_ANGLE            1092   /* short daPlBase_c::getMukiAngle(u8 direction) (the vtable's slot 271) */
#define VT_TURN_ANGLE                1096   /* int daPlBase_c::turnAngle() (the vtable's slot 272) */
#define VT_MAX_FALL_SPEED_SET        1100   /* void daPlBase_c::maxFallSpeedSet() (the vtable's slot 273) */
#define VT_SET_DAMAGE2               1104   /* bool daPlBase_c::setDamage2(dActor_c *, daPlBase_c::DamageType_e) (the vtable's slot 274) */
#define STATUS_CAN_EXECUTE           1      /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_NO_ANIM               2      /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_DISABLE_STATE_CHANGE  3      /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_OUT_OF_PLAY           4      /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_STUNNED               6      /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_JUMP                  10     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_SINK_SAND_JUMP        14     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_WAIT_JUMP             18     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_WALL_SLIDE            19     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_BIG_JUMP              20     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_SPRING_JUMP           21     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_PLAYER_JUMP           22     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_17                    23     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_SLOPE_HEAD_PUSH_L     26     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_SLOPE_HEAD_PUSH_R     27     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_HIP_ATTACK_FALL       28     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_HIP_ATTACK_LAND       29     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_HIP_ATTACK_STAND_UP   30     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_SPIN_HIP_ATTACK_FALL  31     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_PRESS_ATTACH          34     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_HIP_ATTACK_DAMAGE_PLAYER 35     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_24                    36     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_PROPEL_NO_ROLL        42     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_SPIN                  43     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_IS_SPIN_HOLD_REQ      44     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_TWIRL                 45     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_WAS_TWIRL             46     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_SLIP_ACTIVE           48     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_31                    49     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_VINE                  51     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_SWIM                  58     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_PENGUIN_SWIM          59     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_PENGUIN_SLIDE         60     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_INITIAL_SLIDE         62     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_40                    64     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_SWIM_AGAINST_JET_H    65     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_SWIM_AGAINST_JET_V    66     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_WIND_AIRBORNE         67     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_45                    69     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_RIDE_YOSHI            75     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_JUMP_DAI_COOLDOWN     77     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_4E                    78     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_51                    81     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_52                    82     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_53                    83     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_RIDE_NUT_2            88     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_RIDE_NUT              89     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_5B                    91     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_5C                    92     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_EXTRA_PUSH_FORCE      93     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_5E                    94     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_5F                    95     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_ENEMY_STAGE_CLEAR     96     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_JUMP_COUNT_INCREASED  97     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_62                    98     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_63                    99     /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_64                    100    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_GOAL_POLE_TOUCHED     101    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_GOAL_POLE_WAIT_BELOW_PLAYER 102    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_GOAL_POLE_CAN_SLIDE   103    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_GOAL_POLE_FINISHED_SLIDE_DOWN 104    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_GOAL_POLE_READY_FOR_JUMP_OFF 105    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_GOAL_POLE_TURN        106    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_6C                    108    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_6D                    109    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_6E                    110    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_GOAL_POLE_NOT_GOAL_NO_MOVE 111    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_71                    113    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_72                    114    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_73                    115    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_74                    116    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_ENDING_DANCE_AUTO     117    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_DEMO_NEXT_GOTO_BLOCK  118    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_77                    119    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_78                    120    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_79                    121    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_7A                    122    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_STOP_EXECUTE          125    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_7E                    126    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_7F                    127    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_80                    128    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_81                    129    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_82                    130    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_83                    131    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_84                    132    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_86                    134    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_AUTO_BOUNCE           135    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_88                    136    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_89                    137    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_QUAKE_BIG             139    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_QUAKE_SMALL           140    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_8D                    141    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_91                    145    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_94                    148    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_95                    149    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_96                    150    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_97                    151    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_98                    152    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_99                    153    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_CAN_SPIN              159    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_A0                    160    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_A4                    164    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_A5                    165    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_A8                    168    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_AA                    170    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_AB                    171    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_FOLLOW_MAME_KURIBO    172    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_HIP_ATTACK            174    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_ITEM_KINOPIO_DISPLAY_OUT 182    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_B7                    183    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_B8                    184    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_DISPLAY_OUT_DEAD      185    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_DISPLAY_OUT_NO_DAMAGE 186    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_INVISIBLE             187    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_INVULNERABLILITY_BLINK 188    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_BE                    190    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_BF                    191    /* daPlBase_c::Status_e (NSMBW-Decomp) */
#define STATUS_C4                    196    /* daPlBase_c::Status_e (NSMBW-Decomp) */

/* ---- the addresses the bodies use */
#define SND_HANDLE_CT                0x80046470u
#define SND_HANDLE_DT                0x80046490u
#define FN_8005B0F0                  0x8005B0F0u /* the function fn_8005B0F0 (as a pointer) */
#define PB_RODATA_802EEA2C           0x802EEA2Cu /* (by use) 0x00000000 */
#define PB_RODATA_802EEA78           0x802EEA78u /* (by use) 0x00000000 */
#define PB_RODATA_802EEAC0           0x802EEAC0u /* (by use) 0x3F8CCCCD (1.1f) */
#define PB_RODATA_802EEACC           0x802EEACCu /* (by use) 0x3F000000 (0.5f) */
#define PB_RODATA_802EEAD8           0x802EEAD8u /* (by use) 0x3F000000 (0.5f) */
#define PB_RODATA_802EEAE4           0x802EEAE4u /* (by use) 0x3F000000 (0.5f) */
#define PB_RODATA_802EEB10           0x802EEB10u /* (by use) 0x41400000 (12f) */
#define PB_RODATA_802EEB20           0x802EEB20u /* (by use) 0x42080000 (34f) */
#define PB_RODATA_802EEB30           0x802EEB30u /* (by use) 0x42200000 (40f) */
#define PB_RODATA_802EEB40           0x802EEB40u /* (by use) 0x42000000 (32f) */
#define PB_RODATA_802EEB50           0x802EEB50u /* (by use) 0x00000014 */
#define PB_RODATA_802EEB60           0x802EEB60u /* (by use) 0x00000000 */
#define PB_RODATA_802EEB70           0x802EEB70u /* (by use) 0x3CA3D70A (0.02f) */
#define POWER_CHANGE_DATA            0x802F5580u /* daPlayerData_c::smc_POWER_CHANGE_DATA (+152 gravity[0], +224 gravity[1]) */
#define SMGR_CHK_VT                  0x802FEAF8u
#define STR_WM_MR_MISSHIT            0x80307C38u /* "Wm_mr_misshit" */
#define PB_DATA_80307C54             0x80307C54u /* (by use) 0x00000000 */
#define STR_WM_MR_SPRISESMOKE        0x80307CA8u /* "Wm_mr_sprisesmoke" */
#define PB_DATA_80307D8C             0x80307D8Cu /* (by use) 0x80307CBC */
#define STR_WM_MR_CMNSNDLANDSMK      0x80307E28u /* "Wm_mr_cmnsndlandsmk" */
#define STR_WM_MR_CMNLANDSMOKE       0x80307E3Cu /* "Wm_mr_cmnlandsmoke" */
#define STR_WM_MR_FOOT_WATER         0x80307E60u /* "Wm_mr_foot_water" */
#define PB_DATA_80307F18             0x80307F18u /* (by use) 0x80307E74 */
#define PB_DATA_80308188             0x80308188u /* (by use) 0x80308098 */
#define PB_DATA_80308248             0x80308248u /* (by use) 0x00000000 */
#define STR_WM_MR_SANDDIVE_S         0x803082A0u /* "Wm_mr_sanddive_s" */
#define STR_WM_MR_SANDDIVE_S_2       0x803082E8u /* "Wm_mr_sanddive_s" */
#define PB_DATA_80308450             0x80308450u /* (by use) 0x8035492C */
#define PB_DATA_80308464             0x80308464u /* (by use) 0x800515CC */
#define PB_DATA_80308488             0x80308488u /* (by use) 0x80054A3C */
#define PB_DATA_803084C8             0x803084C8u /* (by use) 0x00000000 */
#define PB_DATA_80308920             0x80308920u /* (by use) 0x00000000 */
#define PB_DATA_80308950             0x80308950u /* (by use) 0x00000000 */
#define PB_DATA_80308980             0x80308980u /* (by use) 0x00000000 */
#define PB_DATA_80308998             0x80308998u /* (by use) 0x00000000 */
#define PB_DATA_803089B0             0x803089B0u /* (by use) 0x00000000 */
#define PB_DATA_803089C0             0x803089C0u /* (by use) 0x00000000 */
#define SO_PLY_VT_BASE               0x80308A40u /* (while constructed) */
#define PB_DATA_80308A80             0x80308A80u /* (by use) 0x00000000 */
#define PB_DATA_803095A0             0x803095A0u /* (by use) 0x00000000 */
#define DINFO_C_M_STARTGAMEINFO      0x80315B90u /* dInfo_c::m_startGameInfo */
#define LEVEL_EFFECT_VT              0x80329958u /* mEf::levelEffect_c's vtable */
#define PB_BSS_80354210              0x80354210u /* (by use) */
#define SID_NONE                     0x8035421Cu /* daPlBase_c::StateID_None (sFStateID_c, the static init) */
#define SID_WALK                     0x8035425Cu /* daPlBase_c::StateID_Walk (sFStateID_c, the static init) */
#define SID_JUMP                     0x8035429Cu /* daPlBase_c::StateID_Jump (sFStateID_c, the static init) */
#define SID_SITJUMP                  0x803542DCu /* daPlBase_c::StateID_SitJump (sFStateID_c, the static init) */
#define SID_FALL                     0x8035431Cu /* daPlBase_c::StateID_Fall (sFStateID_c, the static init) */
#define SID_LAND                     0x8035435Cu /* daPlBase_c::StateID_Land (sFStateID_c, the static init) */
#define SID_CROUCH                   0x8035439Cu /* daPlBase_c::StateID_Crouch (sFStateID_c, the static init) */
#define SID_SLIP                     0x803543DCu /* daPlBase_c::StateID_Slip (sFStateID_c, the static init) */
#define SID_TURN                     0x8035441Cu /* daPlBase_c::StateID_Turn (sFStateID_c, the static init) */
#define SID_HIPATTACK                0x8035445Cu /* daPlBase_c::StateID_HipAttack (sFStateID_c, the static init) */
#define SID_SWIM                     0x8035449Cu /* daPlBase_c::StateID_Swim (sFStateID_c, the static init) */
#define SID_JUMPDAI                  0x803544DCu /* daPlBase_c::StateID_JumpDai (sFStateID_c, the static init) */
#define SID_PLAYERJUMPDAI            0x8035451Cu /* daPlBase_c::StateID_PlayerJumpDai (sFStateID_c, the static init) */
#define SID_FUNSUI                   0x8035455Cu /* daPlBase_c::StateID_Funsui (sFStateID_c, the static init) */
#define SID_KANI                     0x8035459Cu /* daPlBase_c::StateID_Kani (sFStateID_c, the static init) */
#define SID_CLOUD                    0x803545DCu /* daPlBase_c::StateID_Cloud (sFStateID_c, the static init) */
#define SID_ANIMEPLAY                0x8035461Cu /* daPlBase_c::StateID_AnimePlay (sFStateID_c, the static init) */
#define SID_WAITJUMP                 0x8035465Cu /* daPlBase_c::StateID_WaitJump (sFStateID_c, the static init) */
#define PB_BSS_80354690              0x80354690u /* (by use) */
#define PB_BSS_803546C4              0x803546C4u /* (by use) */
#define PB_BSS_803546F8              0x803546F8u /* (by use) */
#define PB_BSS_8035472C              0x8035472Cu /* (by use) */
#define SID_DEMONONE                 0x8035476Cu /* daPlBase_c::StateID_DemoNone (sFStateID_c, the static init) */
#define SID_DEMOSTARTWAIT            0x803547ACu /* daPlBase_c::StateID_DemoStartWait (sFStateID_c, the static init) */
#define SID_DEMOWAIT                 0x803547ECu /* daPlBase_c::StateID_DemoWait (sFStateID_c, the static init) */
#define SID_DEMOINDOKANU             0x8035482Cu /* daPlBase_c::StateID_DemoInDokanU (sFStateID_c, the static init) */
#define SID_DEMOINDOKAND             0x8035486Cu /* daPlBase_c::StateID_DemoInDokanD (sFStateID_c, the static init) */
#define SID_DEMOINDOKANR             0x803548ACu /* daPlBase_c::StateID_DemoInDokanR (sFStateID_c, the static init) */
#define SID_DEMOINDOKANL             0x803548ECu /* daPlBase_c::StateID_DemoInDokanL (sFStateID_c, the static init) */
#define SID_DEMOOUTDOKANU            0x8035492Cu /* daPlBase_c::StateID_DemoOutDokanU (sFStateID_c, the static init) */
#define SID_DEMOOUTDOKAND            0x8035496Cu /* daPlBase_c::StateID_DemoOutDokanD (sFStateID_c, the static init) */
#define SID_DEMOOUTDOKANR            0x803549ACu /* daPlBase_c::StateID_DemoOutDokanR (sFStateID_c, the static init) */
#define SID_DEMOOUTDOKANL            0x803549ECu /* daPlBase_c::StateID_DemoOutDokanL (sFStateID_c, the static init) */
#define SID_DEMOOUTDOKANROLL         0x80354A2Cu /* daPlBase_c::StateID_DemoOutDokanRoll (sFStateID_c, the static init) */
#define SID_DEMOINWATERTANK          0x80354A6Cu /* daPlBase_c::StateID_DemoInWaterTank (sFStateID_c, the static init) */
#define SID_DEMOOUTWATERTANK         0x80354AACu /* daPlBase_c::StateID_DemoOutWaterTank (sFStateID_c, the static init) */
#define SID_DEMORAILDOKAN            0x80354AECu /* daPlBase_c::StateID_DemoRailDokan (sFStateID_c, the static init) */
#define SID_DEMODOWN                 0x80354B2Cu /* daPlBase_c::StateID_DemoDown (sFStateID_c, the static init) */
#define SID_DEMONEXTGOTOBLOCK        0x80354B6Cu /* daPlBase_c::StateID_DemoNextGotoBlock (sFStateID_c, the static init) */
#define SID_DEMOGOAL                 0x80354BACu /* daPlBase_c::StateID_DemoGoal (sFStateID_c, the static init) */
#define SID_DEMOCONTROL              0x80354BECu /* daPlBase_c::StateID_DemoControl (sFStateID_c, the static init) */
#define PY_MDL_HIO                   0x80370DA0u /* dPyMdlMng_c::m_hio (+8: the scales by player type; the anm rates) */
#define DSTATEBASE_C_MNOSTATE        0x80377A04u /* dStateBase_c::mNoState */
#define PB_SBSS_80429C88             0x80429C88u /* (by use) */
#define PB_SBSS_80429C89             0x80429C89u /* (by use) */
#define PB_SBSS_80429C8A             0x80429C8Au /* (by use) */
#define PB_SBSS_80429C8B             0x80429C8Bu /* (by use) */
#define DAPYDEMOMNG_C_MSPINSTANCE    0x80429C94u /* daPyDemoMng_c::mspInstance */
#define DAPYMNG_C_MNUM               0x80429CA0u /* daPyMng_c::mNum */
#define PY_CREATE_DONE               0x80429CD4u /* (by use: 0 once createCourse has created the course's players) */
#define EXEC_STOP_REQ                0x80429CF8u /* u8 dActor_c::mExecStopReq (r13 - 22920) */
#define PB_SBSS_80429D50             0x80429D50u /* (by use) */
#define DBG_C_M_BG_P                 0x80429DD0u /* dBg_c::m_bg_p */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define CD_P                         0x80429E98u /* dCd_c::m_instance */
#define GAMEKEY_P                    0x80429F50u /* dGameKey_c::m_instance */
#define DINFO_C_MGAMEFLAG            0x80429F80u /* dInfo_c::mGameFlag */
#define FREE_MODE_P                  0x80429FB0u /* (r13 - 22224) */
#define HUD_COUNT_P                  0x80429FC0u /* (by use: +24 u8 on, +28 s16 a counter update clears when no player holds it) */
#define QUAKE_P                      0x8042A008u /* dQuake_c::m_instance */
#define SCOREMNG_P                   0x8042A050u /* dScoreMng_c::m_instance */
#define SCSTAGE_P                    0x8042A1C8u /* dScStage_c::m_instance */
#define DSCSTAGE_C_M_GAMEMODE        0x8042A204u /* dScStage_c::m_gameMode */
#define LOOP_TYPE                    0x8042A208u /* dScStage_c::m_loopType */
#define DSCSTAGE_C_M_ISSTAFFCRED     0x8042A21Fu /* dScStage_c::m_isStaffCredit */
#define FADER_P                      0x8042A440u /* mFader_c::mFader */
#define SND_AUDIO_MGR_P              0x8042A488u /* SndAudioMgr::sInstance */
#define SNDSCENEMGR_P                0x8042A4A8u /* SndSceneMgr::sInstance */
#define DIR_SPEED                    0x8042B840u /* float sc_DirSpeed[2] = { 1, -1 } (r2 - 30784) */
#define F_ONE                        0x8042B874u /* 1.0f (r2 - 30732) */
#define F_ZERO                       0x8042B878u /* 0.0f (r2 - 30728) */
#define F_SIXTEEN                    0x8042B87Cu /* 16.0f (r2 - 30724) */
#define F_2_01172                    0x8042B884u /* 2.01172f (.sdata2) */
#define D_3_05176eNEG_05             0x8042B888u /* 3.051758532137683e-05 (double, .sdata2) */
#define D_3_8147eNEG_07              0x8042B890u /* 3.8146987391129983e-07 (double, .sdata2) */
#define F_0_3                        0x8042B898u /* 0.3f (.sdata2) */
#define F_1_5                        0x8042B89Cu /* 1.5f (.sdata2) */
#define F_3                          0x8042B8A0u /* 3f (.sdata2) */
#define F_10                         0x8042B8A4u /* 10f (.sdata2) */
#define F_MINUS_ONE                  0x8042B8A8u /* -1.0f (r2 - 30680) */
#define F_FOUR                       0x8042B8ACu /* 4.0f (r2 - 30676) */
#define F_4096                       0x8042B8B0u /* 4096f (.sdata2) */
#define D_INT_TO_FLOAT               0x8042B8B8u /* double 0x4330000080000000 (r2 - 30664) */
#define F_0_00390625                 0x8042B8C0u /* 0.00390625f (.sdata2) */
#define F_HALF                       0x8042B8C4u /* 0.5f (r2 - 30652) */
#define F_1_1                        0x8042B8C8u /* 1.1f (.sdata2) */
#define F_2_5                        0x8042B8CCu /* 2.5f (.sdata2) */
#define F_0_1_2                      0x8042B8D0u /* 0.1f (r2 - 30640) */
#define F_MINUS_SIX                  0x8042B8D4u /* -6.0f (r2 - 30636) */
#define F_MINUS_TWO                  0x8042B8D8u /* -2.0f (r2 - 30632) */
#define F_NEG_3                      0x8042B8DCu /* -3f (.sdata2) */
#define F_MAX_FALL                   0x8042B8E0u /* sc_MaxFallSpeed -4.0f (r2 - 30624) */
#define F_3_278                      0x8042B8E4u /* 3.278f (.sdata2) */
#define F_3_828                      0x8042B8E8u /* 3.828f (.sdata2) */
#define F_4_628                      0x8042B8ECu /* 4.628f (.sdata2) */
#define F_4_428                      0x8042B8F0u /* 4.428f (.sdata2) */
#define F_0_7                        0x8042B8F4u /* 0.7f (.sdata2) */
#define F_0_35                       0x8042B8F8u /* 0.35f (.sdata2) */
#define F_0_04                       0x8042B8FCu /* 0.04f (.sdata2) */
#define F_5                          0x8042B900u /* 5f (.sdata2) */
#define F_0_05                       0x8042B904u /* 0.05f (.sdata2) */
#define F_0_09                       0x8042B908u /* 0.09f (.sdata2) */
#define F_0_75                       0x8042B90Cu /* 0.75f (.sdata2) */
#define F_0_004                      0x8042B910u /* 0.004f (.sdata2) */
#define F_0_375                      0x8042B914u /* 0.375f (.sdata2) */
#define F_0_25                       0x8042B918u /* 0.25f (.sdata2) */
#define F_0_9                        0x8042B91Cu /* 0.9f (r2 - 30564) */
#define F_WIND_SCALE                 0x8042B920u /* 1.11111f (r2 - 30560) */
#define F_0_45                       0x8042B924u /* 0.45f (.sdata2) */
#define F_0_55                       0x8042B928u /* 0.55f (.sdata2) */
#define F_JUMPDAI_RED                0x8042B92Cu /* 0.6f (r2 - 30548) */
#define F_0_8                        0x8042B930u /* 0.8f (.sdata2) */
#define F_3700                       0x8042B934u /* 3700f (.sdata2) */
#define F_8                          0x8042B938u /* 8f (.sdata2) */
#define F_58                         0x8042B93Cu /* 58f (.sdata2) */
#define F_2048                       0x8042B950u /* 2048f (.sdata2) */
#define F_DOKAN_Z                    0x8042B954u /* -1800.0f (r2 - 30508) */
#define F_20                         0x8042B958u /* 20f (.sdata2) */
#define F_THIRTY_TWO                 0x8042B95Cu /* 32.0f (r2 - 30500) */
#define F_30                         0x8042B960u /* 30f (.sdata2) */
#define F_12                         0x8042B964u /* 12f (.sdata2) */
#define F_TWO                        0x8042B968u /* 2.0f (r2 - 30488) */
#define F_85                         0x8042B96Cu /* 85f (.sdata2) */
#define F_NEG_34                     0x8042B970u /* -34f (.sdata2) */
#define F_NEG_16                     0x8042B974u /* -16f (.sdata2) */
#define F_NEG_10                     0x8042B978u /* -10f (.sdata2) */
#define F_80                         0x8042B97Cu /* 80f (.sdata2) */
#define F_48                         0x8042B980u /* 48f (.sdata2) */
#define F_NEG_32                     0x8042B984u /* -32f (.sdata2) */
#define F_3000                       0x8042B988u /* 3000f (.sdata2) */
#define F_112                        0x8042B98Cu /* 112f (.sdata2) */
#define F_5500                       0x8042B990u /* 5500f (.sdata2) */
#define F_5_128                      0x8042B994u /* 5.128f (.sdata2) */
#define F_4_928                      0x8042B998u /* 4.928f (.sdata2) */
#define F_NEG_1_9                    0x8042B99Cu /* -1.9f (.sdata2) */
#define F_107                        0x8042B9A0u /* 107f (.sdata2) */
#define F_GOAL_JUMP_ACCEL            0x8042B9A4u /* -0.28f (r2 - 30428) */
#define D_0_025                      0x8042B9A8u /* 0.025000005960464478 (double, .sdata2) */
#define D_2_22507eNEG_308            0x8042B9B0u /* 2.225073858766234e-308 (double, .sdata2) */
#define F_0_98                       0x8042B9B8u /* 0.98f (.sdata2) */
#define F_24                         0x8042B9BCu /* 24f (.sdata2) */
#define F_0_5625                     0x8042B9C0u /* 0.5625f (.sdata2) */
#define F_NEG_0_5625                 0x8042B9C4u /* -0.5625f (.sdata2) */
#define F_EXTRA_PUSH_RATE            0x8042B9C8u /* 0.4f (r2 - 30392) */
#define F_3_628                      0x8042B9CCu /* 3.628f (.sdata2) */
#define D_643_072                    0x8042B9D0u /* 643.072265625 (double, .sdata2) */
#define D_2_122eNEG_314              0x8042B9D8u /* 2.121995792e-314 (double, .sdata2) */
#define F_SIDE_LIMIT_R               0x8042B9E0u /* 0.01f (r2 - 30368) */
#define F_128                        0x8042B9E4u /* 128f (.sdata2) */
#define D_1_35808eNEG_312            0x8042B9E8u /* 1.358077306376e-312 (double, .sdata2) */
#define F_96                         0x8042B9F4u /* 96f (.sdata2) */
#define F_192                        0x8042B9F8u /* 192f (.sdata2) */
#define F_NEG_1420                   0x8042BA00u /* -1420f (.sdata2) */
#define F_NEG_2_5                    0x8042BA0Cu /* -2.5f (.sdata2) */
#define D_0_04375                    0x8042BA10u /* 0.043749988079071045 (double, .sdata2) */
#define F_0_1                        0x8042CA70u /* 0.1f (.sdata2) */

/* 0x800460D0: daPlBase_c::daPlBase_c() - (gm_d_player_conv.c) */
static void pb_ctor(GM_CTX) {
    I2_FN(0x800460D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(30, R(3));
    BL(0x800460ECu, hle___ct__13dStageActor_cFv);
    R(3) = LIS(PB_DATA_803084C8);
    NV_R(23, R(30) + PL_TURN_SMOKE_EFFECT);
    R(3) = PB_DATA_803084C8;
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(3) = R(23);
    BL(0x80046104u, hle___ct__Q23EGG6EffectFv);
    R(3) = LIS(PB_DATA_80308A80);
    NV_R(24, R(30) + PL_HIT_ATTACK_DROP_EFFECT);
    R(3) = PB_DATA_80308A80;
    gm_set_u32(R(23), R(3));
    R(3) = R(24);
    BL(0x8004611Cu, hle___ct__Q23EGG6EffectFv);
    NV_R(23, LIS(LEVEL_EFFECT_VT));
    NV_R(31, 0);
    NV_R(23, LEVEL_EFFECT_VT);
    NV_R(25, R(30) + PL_SMOKE_EFFECT);
    gm_set_u32(R(24), R(23));
    R(3) = R(25);
    gm_set_u32(R(24) + 276, R(31));
    gm_set_u32(R(24) + 280, R(31));
    gm_set_u8(R(24) + 284, R(31));
    gm_set_u8(R(24) + 285, R(31));
    gm_set_u32(R(24) + 288, R(31));
    gm_set_u32(R(24) + 292, R(31));
    BL(0x80046150u, hle___ct__Q23EGG6EffectFv);
    NV_R(24, R(30) + PL_SLIP_SMOKE_EFFECT);
    gm_set_u32(R(25), R(23));
    R(3) = R(24);
    gm_set_u32(R(25) + 276, R(31));
    gm_set_u32(R(25) + 280, R(31));
    gm_set_u8(R(25) + 284, R(31));
    gm_set_u8(R(25) + 285, R(31));
    gm_set_u32(R(25) + 288, R(31));
    gm_set_u32(R(25) + 292, R(31));
    BL(0x80046178u, hle___ct__Q23EGG6EffectFv);
    NV_R(25, R(30) + PL_BRAKE_SMOKE_EFFECT);
    gm_set_u32(R(24), R(23));
    R(3) = R(25);
    gm_set_u32(R(24) + 276, R(31));
    gm_set_u32(R(24) + 280, R(31));
    gm_set_u8(R(24) + 284, R(31));
    gm_set_u8(R(24) + 285, R(31));
    gm_set_u32(R(24) + 288, R(31));
    gm_set_u32(R(24) + 292, R(31));
    BL(0x800461A0u, hle___ct__Q23EGG6EffectFv);
    NV_R(24, R(30) + PL_RUN_EFFECT);
    gm_set_u32(R(25), R(23));
    R(3) = R(24);
    gm_set_u32(R(25) + 276, R(31));
    gm_set_u32(R(25) + 280, R(31));
    gm_set_u8(R(25) + 284, R(31));
    gm_set_u8(R(25) + 285, R(31));
    gm_set_u32(R(25) + 288, R(31));
    gm_set_u32(R(25) + 292, R(31));
    BL(0x800461C8u, hle___ct__Q23EGG6EffectFv);
    NV_R(25, R(30) + PL_QUICKSAND_SPLASH_EFFECT);
    gm_set_u32(R(24), R(23));
    R(3) = R(25);
    gm_set_u32(R(24) + 276, R(31));
    gm_set_u32(R(24) + 280, R(31));
    gm_set_u8(R(24) + 284, R(31));
    gm_set_u8(R(24) + 285, R(31));
    gm_set_u32(R(24) + 288, R(31));
    gm_set_u32(R(24) + 292, R(31));
    BL(0x800461F0u, hle___ct__Q23EGG6EffectFv);
    NV_R(24, R(30) + PL_QUICKSAND_SINK_EFFECT);
    gm_set_u32(R(25), R(23));
    R(3) = R(24);
    gm_set_u32(R(25) + 276, R(31));
    gm_set_u32(R(25) + 280, R(31));
    gm_set_u8(R(25) + 284, R(31));
    gm_set_u8(R(25) + 285, R(31));
    gm_set_u32(R(25) + 288, R(31));
    gm_set_u32(R(25) + 292, R(31));
    BL(0x80046218u, hle___ct__Q23EGG6EffectFv);
    gm_set_u32(R(24), R(23));
    NV_R(25, R(30) + PL_SND_OBJ);
    R(4) = 0;
    gm_set_u32(R(24) + 276, R(31));
    R(3) = R(25);
    gm_set_u32(R(24) + 280, R(31));
    gm_set_u8(R(24) + 284, R(31));
    gm_set_u8(R(24) + 285, R(31));
    gm_set_u32(R(24) + 288, R(31));
    gm_set_u32(R(24) + 292, R(31));
    gm_set_u32(R(30) + PL_MDL_MNG, R(31));
    R(5) = gm_u32(SND_AUDIO_MGR_P);
    R(5) = gm_u32(R(5) + 1468);
    BL(0x80046250u, hle___ct__15NMSndObjectBaseFQ215NMSndObjectBase8OBJ_TYPERQ34nw4r3snd18SoundArchivePlayer);
    LFS(1, F_ONE);
    R(3) = LIS(SO_PLY_VT_BASE);
    LFS(0, F_ZERO);
    R(3) = SO_PLY_VT_BASE;
    R(4) = LIS(SND_HANDLE_CT);
    R(5) = LIS(SND_HANDLE_DT);
    gm_set_u32(R(25), R(3));
    R(3) = R(25) + 116;
    R(4) = SND_HANDLE_CT;
    R(5) = SND_HANDLE_DT;
    STFS(R(25) + 100, 1);
    R(6) = 8;
    R(7) = 6;
    gm_set_u32(R(25) + 104, R(31));
    STFS(R(25) + 108, 1);
    STFS(R(25) + 112, 0);
    BL(0x80046294u, __construct_array_802DC9A0);
    R(3) = R(25);
    R(4) = 0;
    R(5) = 4;
    BL(0x800462A4u, hle_SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii);
    R(4) = LIS(PB_DATA_803089C0);
    R(5) = 6;
    R(4) = PB_DATA_803089C0;
    NV_R(23, 1);
    R(0) = 5;
    gm_set_u32(R(25) + 84, R(5));
    R(3) = R(30) + PL_KEY;
    gm_set_u32(R(25) + 88, R(23));
    gm_set_u32(R(25) + 172, R(0));
    gm_set_u32(R(25) + 176, R(5));
    gm_set_u8(R(25) + 180, R(31));
    gm_set_u32(R(25), R(4));
    BL(0x800462D8u, hle_fn_8005DFD0);
    R(3) = R(30) + PL_CC1;
    BL(0x800462E0u, hle___ct__13ActivePhysicsFv);
    R(3) = R(30) + PL_ATT_CC1;
    BL(0x800462E8u, hle___ct__13ActivePhysicsFv);
    R(3) = R(30) + PL_ATT_CC2;
    BL(0x800462F0u, hle___ct__13ActivePhysicsFv);
    R(3) = R(30) + PL_ATT_CC3;
    BL(0x800462F8u, hle___ct__13ActivePhysicsFv);
    NV_R(24, LIS(PB_DATA_80308950));
    NV_R(25, LIS(SMGR_CHK_VT));
    NV_R(26, LIS(PB_DATA_80308980));
    NV_R(27, LIS(PB_DATA_80308998));
    NV_R(24, PB_DATA_80308950);
    NV_R(25, SMGR_CHK_VT);
    NV_R(26, PB_DATA_80308980);
    NV_R(27, PB_DATA_80308998);
    NV_R(28, LIS(DSTATEBASE_C_MNOSTATE));
    gm_set_u32(R(30) + PL_DEMO_STATE_MGR, R(24));
    R(5) = R(30) + (PL_DEMO_STATE_MGR + 8);
    R(4) = R(30) + (PL_DEMO_STATE_MGR + 4);
    gm_set_u32(R(30) + (PL_DEMO_STATE_MGR + 4), R(25));
    R(3) = R(30) + (PL_DEMO_STATE_MGR + 24);
    R(6) = DSTATEBASE_C_MNOSTATE;
    gm_set_u32(R(30) + (PL_DEMO_STATE_MGR + 8), R(26));
    gm_set_u32(R(30) + (PL_DEMO_STATE_MGR + 12), R(27));
    gm_set_u32(R(30) + (PL_DEMO_STATE_MGR + 16), R(30));
    gm_set_u32(R(30) + (PL_DEMO_STATE_MGR + 20), R(31));
    BL(0x80046348u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    NV_R(29, LIS(PB_DATA_80308920));
    gm_set_u32(R(30) + PL_STATE_MGR, R(24));
    NV_R(29, PB_DATA_80308920);
    R(5) = R(30) + (PL_STATE_MGR + 8);
    gm_set_u32(R(30) + PL_DEMO_STATE_MGR, R(29));
    R(4) = R(30) + (PL_STATE_MGR + 4);
    R(3) = R(30) + (PL_STATE_MGR + 24);
    R(6) = DSTATEBASE_C_MNOSTATE;
    gm_set_u32(R(30) + (PL_STATE_MGR + 4), R(25));
    gm_set_u32(R(30) + (PL_STATE_MGR + 8), R(26));
    gm_set_u32(R(30) + (PL_STATE_MGR + 12), R(27));
    gm_set_u32(R(30) + (PL_STATE_MGR + 16), R(30));
    gm_set_u32(R(30) + (PL_STATE_MGR + 20), R(31));
    BL(0x80046380u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    gm_set_u32(R(30) + PL_STATE_MGR, R(29));
    R(4) = LIS(SID_DEMONONE);
    R(0) = gm_u8(R(30) + AC_PLAYER_NO);
    R(3) = R(30);
    R(6) = gm_u32(SCSTAGE_P);
    R(4) = SID_DEMONONE;
    R(5) = 0;
    R(6) = gm_u8(R(6) + 4623);
    gm_set_u8(R(30) + AC_AREA_NO, R(6));
    R(6) = gm_u32(SCSTAGE_P);
    R(6) = gm_u8(R(6) + 4624);
    gm_set_u8(R(30) + AC_LAYER, R(6));
    gm_set_u8(R(30) + PL_AMI_LAYER, R(23));
    gm_set_u8(R(30) + (AC_BC + 152), R(0));
    BL(0x800463BCu, hle_fn_8004E290);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = LIS(SID_NONE);
    R(3) = R(30);
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    R(4) = SID_NONE;
    ctx->ctr = R(12);
    ICALL(0x800463DCu);
    LFS(0, F_SIXTEEN);
    R(0) = 3;
    gm_set_u32(R(30) + AC_ATTENTION_MODE, R(0));
    R(11) = sp + 48;
    R(3) = R(30);
    STFS(R(30) + PL_VIEW_LIMIT_PADDING, 0);
    gm_set_u8(R(30) + AC_EAT_BEHAVIOR, R(31));
}

/* 0x80046410: an effect member's deleting destructor (EGG::Effect's destructor, then operator delete if
 * the flag says so) (by use; an inline the compiler emitted here) */
static void pb_effect_dtor(GM_CTX) {
    I2_FN(0x80046410u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80046440u, hle___dt__Q23EGG6EffectFv);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80046450u, hle___dl__FPv);
    R(3) = R(30);
}

/* 0x800464F0: NMSndObject<N>'s deleting destructor: the six sound handles destroyed (__destroy_arr),
 * NMSndObjectBase's destructor, operator delete (by use; a template emitted here) */
static void pb_sndObj_dtor_a(GM_CTX) {
    I2_FN(0x800464F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = LIS(SND_HANDLE_DT);
    R(5) = 8;
    R(4) = SND_HANDLE_DT;
    R(6) = 6;
    R(3) = R(3) + 116;
    BL(0x8004652Cu, __destroy_arr_802DCA98);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80046538u, hle___dt__15NMSndObjectBaseFv);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80046548u, hle___dl__FPv);
    R(3) = R(30);
}

/* 0x80046570: NMSndObject<N>'s deleting destructor (another N): the handles destroyed, NMSndObjectBase's
 * destructor, operator delete (by use) */
static void pb_sndObj_dtor_b(GM_CTX) {
    I2_FN(0x80046570u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!(CR_BIT(ctx, 2) || CR_BIT(ctx, 2))) {
        R(4) = LIS(SND_HANDLE_DT);
        R(5) = 8;
        R(4) = SND_HANDLE_DT;
        R(6) = 6;
        R(3) = R(3) + 116;
        BL(0x800465B4u, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x800465C0u, hle___dt__15NMSndObjectBaseFv);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x800465D0u, hle___dl__FPv);
    R(3) = R(30);
}

/* 0x800465F0: NMSndObject<N>'s deleting destructor (another N): the handles destroyed, NMSndObjectBase's
 * destructor, operator delete (by use) */
static void pb_sndObj_dtor_c(GM_CTX) {
    I2_FN(0x800465F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!((CR_BIT(ctx, 2) || CR_BIT(ctx, 2)) || CR_BIT(ctx, 2))) {
        R(4) = LIS(SND_HANDLE_DT);
        R(5) = 8;
        R(4) = SND_HANDLE_DT;
        R(6) = 6;
        R(3) = R(3) + 116;
        BL(0x80046638u, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80046644u, hle___dt__15NMSndObjectBaseFv);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80046654u, hle___dl__FPv);
    R(3) = R(30);
}

/* 0x80046670: an empty class's deleting destructor: operator delete if the flag says so (by use) */
static void pb_empty_dtor_a(GM_CTX) {
    I2_FN(0x80046670u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2) || (cr_cmp_s(ctx, 0, (int32_t)R(4), 0), !CR_BIT(ctx, 1))) {
        R(3) = R(31);
        return;
    }
    BL(0x80046698u, hle___dl__FPv);
    R(3) = R(31);
}

/* 0x800466B0: an empty class's deleting destructor: operator delete if the flag says so (by use) */
static void pb_empty_dtor_b(GM_CTX) {
    I2_FN(0x800466B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2) || (cr_cmp_s(ctx, 0, (int32_t)R(4), 0), !CR_BIT(ctx, 1))) {
        R(3) = R(31);
        return;
    }
    BL(0x800466D8u, hle___dl__FPv);
    R(3) = R(31);
}

/* 0x800466F0: sFStateMgr_c<daPlBase_c, ...>'s deleting destructor: dStateMgrBase_c's destructor, operator
 * delete (by use; the template emitted here) */
static void pb_stateMgr_dtor_a(GM_CTX) {
    I2_FN(0x800466F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    ADDIC(3, R(3), 0x18u);
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80046724u, hle___dt__15dStateMgrBase_cFv);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80046734u, hle___dl__FPv);
    R(3) = R(30);
}

/* 0x80046750: the other state manager's deleting destructor: dStateMgrBase_c's destructor, operator delete
 * (by use) */
static void pb_stateMgr_dtor_b(GM_CTX) {
    I2_FN(0x80046750u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!(CR_BIT(ctx, 2) || (ADDIC(3, R(3), 0x18u), CR0(ctx, R(3)), CR_BIT(ctx, 2)))) {
        R(4) = 0;
        BL(0x80046788u, hle___dt__15dStateMgrBase_cFv);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80046798u, hle___dl__FPv);
    R(3) = R(30);
}

/* 0x800467C0: daPlBase_c::~daPlBase_c() (the vtable's slot 16) - (gm_d_player_conv.c) */
static void pb_dtor(GM_CTX) {
    I2_FN(0x800467C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = LIS(PB_DATA_803084C8);
    R(4) = PB_DATA_803084C8;
    gm_set_u32(R(3) + FB_VTABLE, R(4));
    BL(0x800467F8u, hle_fn_80053540);
    ADDIC(3, R(30), 0x1464u);
    CR0(ctx, R(3));
    R(0) = 0;
    gm_set_u32(R(30) + PL_MDL_MNG, R(0));
    if (!((CR_BIT(ctx, 2) || CR_BIT(ctx, 2))
         || (ADDIC(3, R(3), 0x18u), CR0(ctx, R(3)), CR_BIT(ctx, 2)))) {
        R(4) = 0;
        BL(0x8004681Cu, hle___dt__15dStateMgrBase_cFv);
    }
    ADDIC(0, R(30), 0x1418u);
    CR0(ctx, R(0));
    if (!((CR_BIT(ctx, 2) || CR_BIT(ctx, 2))
         || (ADDIC(3, R(0), 0x18u), CR0(ctx, R(3)), CR_BIT(ctx, 2)))) {
        R(4) = 0;
        BL(0x80046838u, hle___dt__15dStateMgrBase_cFv);
    }
    R(3) = R(30) + PL_ATT_CC3;
    R(4) = -1;
    BL(0x80046844u, hle___dt__13ActivePhysicsFv);
    R(3) = R(30) + PL_ATT_CC2;
    R(4) = -1;
    BL(0x80046850u, hle___dt__13ActivePhysicsFv);
    R(3) = R(30) + PL_ATT_CC1;
    R(4) = -1;
    BL(0x8004685Cu, hle___dt__13ActivePhysicsFv);
    R(3) = R(30) + PL_CC1;
    R(4) = -1;
    BL(0x80046868u, hle___dt__13ActivePhysicsFv);
    R(3) = R(30) + PL_KEY;
    R(4) = -1;
    BL(0x80046874u, hle_fn_8005DFF0);
    ADDIC(29, R(30), 0xDECu);
    CR0(ctx, R(29));
    if (!(((CR_BIT(ctx, 2) || CR_BIT(ctx, 2)) || CR_BIT(ctx, 2)) || CR_BIT(ctx, 2))) {
        R(4) = LIS(SND_HANDLE_DT);
        R(3) = R(29) + 116;
        R(4) = SND_HANDLE_DT;
        R(5) = 8;
        R(6) = 6;
        BL(0x800468A0u, __destroy_arr_802DCA98);
        R(3) = R(29);
        R(4) = 0;
        BL(0x800468ACu, hle___dt__15NMSndObjectBaseFv);
    }
    ADDIC(29, R(30), 0xCC0u);
    CR0(ctx, R(29));
    if (!(CR_BIT(ctx, 2)
         || (R(4) = LIS(LEVEL_EFFECT_VT),
             R(3) = R(29),
             R(4) = LEVEL_EFFECT_VT,
             gm_set_u32(R(29), R(4)),
             BL(0x800468C8u, hle_cleanup__Q23mEf13levelEffect_cFv),
             cr_cmp_s(ctx, 0, (int32_t)R(29), 0),
             CR_BIT(ctx, 2)))) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x800468DCu, hle___dt__Q23EGG6EffectFv);
    }
    ADDIC(29, R(30), 0xB98u);
    CR0(ctx, R(29));
    if (!(CR_BIT(ctx, 2)
         || (R(4) = LIS(LEVEL_EFFECT_VT),
             R(3) = R(29),
             R(4) = LEVEL_EFFECT_VT,
             gm_set_u32(R(29), R(4)),
             BL(0x800468F8u, hle_cleanup__Q23mEf13levelEffect_cFv),
             cr_cmp_s(ctx, 0, (int32_t)R(29), 0),
             CR_BIT(ctx, 2)))) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x8004690Cu, hle___dt__Q23EGG6EffectFv);
    }
    ADDIC(29, R(30), 0xA70u);
    CR0(ctx, R(29));
    if (!(CR_BIT(ctx, 2)
         || (R(4) = LIS(LEVEL_EFFECT_VT),
             R(3) = R(29),
             R(4) = LEVEL_EFFECT_VT,
             gm_set_u32(R(29), R(4)),
             BL(0x80046928u, hle_cleanup__Q23mEf13levelEffect_cFv),
             cr_cmp_s(ctx, 0, (int32_t)R(29), 0),
             CR_BIT(ctx, 2)))) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x8004693Cu, hle___dt__Q23EGG6EffectFv);
    }
    ADDIC(29, R(30), 0x948u);
    CR0(ctx, R(29));
    if (!(CR_BIT(ctx, 2)
         || (R(4) = LIS(LEVEL_EFFECT_VT),
             R(3) = R(29),
             R(4) = LEVEL_EFFECT_VT,
             gm_set_u32(R(29), R(4)),
             BL(0x80046958u, hle_cleanup__Q23mEf13levelEffect_cFv),
             cr_cmp_s(ctx, 0, (int32_t)R(29), 0),
             CR_BIT(ctx, 2)))) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x8004696Cu, hle___dt__Q23EGG6EffectFv);
    }
    ADDIC(29, R(30), 0x820u);
    CR0(ctx, R(29));
    if (!(CR_BIT(ctx, 2)
         || (R(4) = LIS(LEVEL_EFFECT_VT),
             R(3) = R(29),
             R(4) = LEVEL_EFFECT_VT,
             gm_set_u32(R(29), R(4)),
             BL(0x80046988u, hle_cleanup__Q23mEf13levelEffect_cFv),
             cr_cmp_s(ctx, 0, (int32_t)R(29), 0),
             CR_BIT(ctx, 2)))) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x8004699Cu, hle___dt__Q23EGG6EffectFv);
    }
    ADDIC(29, R(30), 0x6F8u);
    CR0(ctx, R(29));
    if (!(CR_BIT(ctx, 2)
         || (R(4) = LIS(LEVEL_EFFECT_VT),
             R(3) = R(29),
             R(4) = LEVEL_EFFECT_VT,
             gm_set_u32(R(29), R(4)),
             BL(0x800469B8u, hle_cleanup__Q23mEf13levelEffect_cFv),
             cr_cmp_s(ctx, 0, (int32_t)R(29), 0),
             CR_BIT(ctx, 2)))) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x800469CCu, hle___dt__Q23EGG6EffectFv);
    }
    ADDIC(29, R(30), 0x5B0u);
    CR0(ctx, R(29));
    if (!(CR_BIT(ctx, 2)
         || (R(4) = LIS(LEVEL_EFFECT_VT),
             R(3) = R(29),
             R(4) = LEVEL_EFFECT_VT,
             gm_set_u32(R(29), R(4)),
             BL(0x800469E8u, hle_cleanup__Q23mEf13levelEffect_cFv),
             cr_cmp_s(ctx, 0, (int32_t)R(29), 0),
             CR_BIT(ctx, 2)))) {
        R(3) = R(29);
        R(4) = 0;
        BL(0x800469FCu, hle___dt__Q23EGG6EffectFv);
    }
    ADDIC(3, R(30), 0x494u);
    CR0(ctx, R(3));
    if (!(CR_BIT(ctx, 2) || CR_BIT(ctx, 2))) {
        R(4) = 0;
        BL(0x80046A10u, hle___dt__Q23EGG6EffectFv);
    }
    R(3) = R(30);
    R(4) = 0;
    BL(0x80046A1Cu, hle___dt__13dStageActor_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(30);
        return;
    }
    R(3) = R(30);
    BL(0x80046A2Cu, hle__Z17FreeFromGameHeap1Pv);
    R(3) = R(30);
}

/* 0x80046AB0: int daPlBase_c::preExecute() (the vtable's slot 7) - (gm_d_player_conv.c) */
static void pb_preExecute(GM_CTX) {
    I2_FN(0x80046AB0u);
    R(4) = STATUS_CAN_EXECUTE;
    NV_R(31, R(3));
    BL(0x80046ACCu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    BL(0x80046AD4u, hle_beforeExecute__13dStageActor_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = STATUS_STOP_EXECUTE;
        BL(0x80046AF0u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = STATUS_CAN_EXECUTE;
            BL(0x80046B0Cu, hle_setFlag__10daPlBase_cFi);
            R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS2);
            R(0) = R(0) & 0x2u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                LFS(2, R(31) + PL_LIFT_RELATED_POS_X);
                LFS(1, R(31) + PL_LIFT_RELATED_POS_Y);
                LFS(0, R(31) + PL_LIFT_RELATED_POS_Z);
                STFS(R(31) + AC_LAST_POS_X, 2);
                STFS(R(31) + AC_LAST_POS_Y, 1);
                STFS(R(31) + AC_LAST_POS_Z, 0);
            }
            R(0) = 0;
            gm_set_u32(R(31) + PL_BG_PRESS_FLAGS, R(0));
            R(3) = R(31);
            R(4) = STATUS_84;
            BL(0x80046B44u, hle_clearFlag__10daPlBase_cFi);
            R(3) = R(31);
            R(4) = STATUS_B7;
            BL(0x80046B50u, hle_clearFlag__10daPlBase_cFi);
            R(3) = R(31);
            R(4) = STATUS_40;
            BL(0x80046B5Cu, hle_clearFlag__10daPlBase_cFi);
            R(3) = R(31);
            R(4) = STATUS_JUMP_COUNT_INCREASED;
            BL(0x80046B68u, hle_clearFlag__10daPlBase_cFi);
            R(3) = R(31);
            R(4) = STATUS_83;
            BL(0x80046B74u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
            R(3) = R(31);
            R(4) = STATUS_82;
            BL(0x80046B88u, hle_setFlag__10daPlBase_cFi);
            R(3) = R(31);
            R(4) = STATUS_83;
            BL(0x80046B94u, hle_clearFlag__10daPlBase_cFi);
            R(3) = 1;
            return;
        }
        R(3) = 0;
        return;
    }
    R(3) = 0;
}

/* 0x80046BB0: int daPlBase_c::execute() (the vtable's slot 6) - (gm_d_player_conv.c) */
static void pb_execute(GM_CTX) {
    I2_FN(0x80046BB0u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    BL(0x80046BD4u, hle_fn_80053120);
    R(3) = R(28);
    R(4) = STATUS_GOAL_POLE_NOT_GOAL_NO_MOVE;
    BL(0x80046BE0u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28) + PL_KEY;
        R(4) = 0;
        BL(0x80046BF4u, hle_setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags);
    }
    R(3) = R(28) + PL_KEY;
    BL(0x80046BFCu, hle_fn_8005E040);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + VT_SET_ZPOSITION_1);
    ctx->ctr = R(12);
    ICALL(0x80046C10u);
    R(3) = R(28);
    BL(0x80046C18u, hle_fn_80053540);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + VT_EXECUTE_MAIN);
    ctx->ctr = R(12);
    ICALL(0x80046C2Cu);
    R(3) = R(28) + PL_KEY;
    BL(0x80046C34u, hle_fn_8005E2B0);
    R(4) = R(28);
    R(3) = sp + 16;
    BL(0x80046C40u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x80046C4Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    LFS(0, sp + 8);
    NV_R(31, 0);
    STFS(R(28) + (PL_SND_OBJ + 164), 0);
    LFS(0, sp + 12);
    STFS(R(28) + (PL_SND_OBJ + 168), 0);
    for (;;) {
        R(4) = R(31);
        R(3) = R(28) + PL_SND_OBJ;
        BL(0x80046C6Cu, hle_GetPlayingSoundCount__Q34nw4r3snd10SoundActorCFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 1)) {
            NV_R(31, R(31) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
            break;
        }
        R(3) = gm_u32(R(28) + (PL_SND_OBJ + 92));
        R(4) = R(28) + (PL_SND_OBJ + 100);
        R(5) = R(28) + (PL_SND_OBJ + 164);
        R(6) = 0;
        BL(0x80046C88u, hle_fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul);
        NV_R(30, R(28));
        NV_R(31, 0);
        for (;;) {
            R(0) = gm_u32(R(28) + (PL_SND_OBJ + 84));
            cr_cmp_u(ctx, 0, R(31), R(0));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                R(4) = gm_u32(R(30) + 3680);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(SND_AUDIO_MGR_P);
                    if (CR_BIT(ctx, 2)) {
                        R(4) = -1;
                    } else {
                        R(4) = gm_u32(R(4) + 156);
                    }
                    BL(0x80046CB8u, hle_get3DCtrlFlag__11SndAudioMgrFUl);
                    NV_R(29, ~(R(3) | R(3)));
                    R(0) = R(29) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(SNDSCENEMGR_P);
                        R(0) = gm_u32(R(3) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                        if ((CR_BIT(ctx, 2)
                             || (cr_cmp_s(ctx, 0, (int32_t)R(0), 2),
                                 !(!CR_BIT(ctx, 2)
                                  || (R(0) = gm_u32(R(3) + 16),
                                      cr_cmp_s(ctx, 0, (int32_t)R(0), 3),
                                      !CR_BIT(ctx, 2)))))
                            && (R(3) = gm_u32(R(30) + 3680),
                                LFS(1, R(28) + (PL_SND_OBJ + 100)),
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                                !CR_BIT(ctx, 2))) {
                            R(4) = 0;
                            BL(0x80046D1Cu, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
                        }
                    } else {
                        R(3) = gm_u32(R(30) + 3680);
                        LFS(1, R(28) + (PL_SND_OBJ + 100));
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x80046CDCu, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
                        }
                    }
                    R(0) = R(29) & 0x8u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = gm_u32(R(30) + 3680);
                        R(3) = gm_u32(SND_AUDIO_MGR_P);
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                        R(3) = gm_u32(R(3) + 256);
                        if (CR_BIT(ctx, 2)) {
                            R(4) = -1;
                        } else {
                            R(4) = gm_u32(R(4) + 156);
                        }
                        R(5) = sp + 32;
                        BL(0x80046D4Cu, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
                        R(4) = gm_u32(R(28) + (PL_SND_OBJ + 104));
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                        if (!CR_BIT(ctx, 0)) {
                            R(3) = gm_u32(R(30) + 3680);
                            R(4) = gm_u32(sp + 44);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 2)) {
                                BL(0x80046D88u, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
                            }
                        } else {
                            R(3) = gm_u32(R(30) + 3680);
                            R(0) = gm_u32(sp + 44);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            R(4) = R(0) + R(4);
                            if (!CR_BIT(ctx, 2)) {
                                BL(0x80046D70u, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
                            }
                        }
                    }
                    R(0) = R(29) & 0x2u;
                    CR0(ctx, R(0));
                    if (!(CR_BIT(ctx, 2)
                         || (R(3) = gm_u32(R(30) + 3680),
                             LFS(1, R(28) + (PL_SND_OBJ + 112)),
                             cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                             CR_BIT(ctx, 2)))) {
                        BL(0x80046DA4u, hle_SetPan__Q44nw4r3snd6detail10BasicSoundFf);
                    }
                }
                NV_R(30, R(30) + 8);
                NV_R(31, R(31) + 1);
                continue;
            }
            break;
        }
        break;
    }
    R(3) = 1;
}

/* 0x80046DF0: void daPlBase_c::executeMain() (the vtable's slot 51) */
static void pb_executeMain(GM_CTX) {
}

/* 0x80046E00: NMSndObject<N>'s position update: the 2D position stored, the pan / volume of each playing
 * sound recalculated (Snd2DCalc, SetVolume) (by use) */
static void pb_sndObj_calcPos(GM_CTX) {
    I2_FN(0x80046E00u);
    gptr sp = gm_frame_sp;
    LFS(1, R(4));
    LFS(0, R(4) + 4);
    NV_R(31, 0);
    NV_R(28, R(3));
    STFS(R(3) + 164, 1);
    STFS(R(3) + 168, 0);
    for (;;) {
        R(3) = R(28);
        R(4) = R(31);
        BL(0x80046E40u, hle_GetPlayingSoundCount__Q34nw4r3snd10SoundActorCFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 1)) {
            NV_R(31, R(31) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
            break;
        }
        R(3) = gm_u32(R(28) + 92);
        R(4) = R(28) + 100;
        R(5) = R(28) + 164;
        R(6) = 0;
        BL(0x80046E5Cu, hle_fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul);
        NV_R(30, R(28));
        NV_R(31, 0);
        for (;;) {
            R(0) = gm_u32(R(28) + 84);
            cr_cmp_u(ctx, 0, R(31), R(0));
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                R(4) = gm_u32(R(30) + 116);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(SND_AUDIO_MGR_P);
                    if (CR_BIT(ctx, 2)) {
                        R(4) = -1;
                    } else {
                        R(4) = gm_u32(R(4) + 156);
                    }
                    BL(0x80046E8Cu, hle_get3DCtrlFlag__11SndAudioMgrFUl);
                    NV_R(29, ~(R(3) | R(3)));
                    R(0) = R(29) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(SNDSCENEMGR_P);
                        R(0) = gm_u32(R(3) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                        if ((CR_BIT(ctx, 2)
                             || (cr_cmp_s(ctx, 0, (int32_t)R(0), 2),
                                 !(!CR_BIT(ctx, 2)
                                  || (R(0) = gm_u32(R(3) + 16),
                                      cr_cmp_s(ctx, 0, (int32_t)R(0), 3),
                                      !CR_BIT(ctx, 2)))))
                            && (R(3) = gm_u32(R(30) + 116),
                                LFS(1, R(28) + 100),
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                                !CR_BIT(ctx, 2))) {
                            R(4) = 0;
                            BL(0x80046EF0u, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
                        }
                    } else {
                        R(3) = gm_u32(R(30) + 116);
                        LFS(1, R(28) + 100);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x80046EB0u, hle_SetVolume__Q44nw4r3snd6detail10BasicSoundFfi);
                        }
                    }
                    R(0) = R(29) & 0x8u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = gm_u32(R(30) + 116);
                        R(3) = gm_u32(SND_AUDIO_MGR_P);
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                        R(3) = gm_u32(R(3) + 256);
                        if (CR_BIT(ctx, 2)) {
                            R(4) = -1;
                        } else {
                            R(4) = gm_u32(R(4) + 156);
                        }
                        R(5) = sp + 8;
                        BL(0x80046F20u, hle_ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo);
                        R(4) = gm_u32(R(28) + 104);
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                        if (!CR_BIT(ctx, 0)) {
                            R(3) = gm_u32(R(30) + 116);
                            R(4) = gm_u32(sp + 20);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 2)) {
                                BL(0x80046F5Cu, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
                            }
                        } else {
                            R(3) = gm_u32(R(30) + 116);
                            R(0) = gm_u32(sp + 20);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            R(4) = R(0) + R(4);
                            if (!CR_BIT(ctx, 2)) {
                                BL(0x80046F44u, hle_SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi);
                            }
                        }
                    }
                    R(0) = R(29) & 0x2u;
                    CR0(ctx, R(0));
                    if (!(CR_BIT(ctx, 2)
                         || (R(3) = gm_u32(R(30) + 116),
                             LFS(1, R(28) + 112),
                             cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                             CR_BIT(ctx, 2)))) {
                        BL(0x80046F78u, hle_SetPan__Q44nw4r3snd6detail10BasicSoundFf);
                    }
                }
                NV_R(30, R(30) + 8);
                NV_R(31, R(31) + 1);
                continue;
            }
            break;
        }
        break;
    }
}

/* 0x80046FC0: void daPlBase_c::postExecute(fBase_c::MAIN_STATE_e status) (the vtable's slot 8) -
 * (gm_d_player_conv.c) */
static void pb_postExecute(GM_CTX) {
    I2_FN(0x80046FC0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        LFS(3, R(3) + AC_POS_Z);
        R(4) = STATUS_SLOPE_HEAD_PUSH_L;
        LFS(0, R(3) + AC_LAST_POS_Z);
        LFS(2, R(3) + AC_POS_Y);
        FS(4, F(0) - F(3));
        LFS(1, R(3) + AC_LAST_POS_Y);
        LFS(0, R(3) + AC_POS_X);
        FS(5, F(1) - F(2));
        LFS(1, R(3) + AC_LAST_POS_X);
        STFS(sp + 16, 4);
        FS(1, F(1) - F(0));
        STFS(sp + 12, 5);
        STFS(sp + 8, 1);
        STFS(R(3) + PL_LAST_POS_DELTA_X, 1);
        STFS(R(3) + PL_LAST_POS_DELTA_Y, 5);
        STFS(R(3) + PL_LAST_POS_DELTA_Z, 4);
        STFS(R(3) + PL_LIFT_RELATED_POS_X, 0);
        STFS(R(3) + PL_LIFT_RELATED_POS_Y, 2);
        STFS(R(3) + PL_LIFT_RELATED_POS_Z, 3);
        BL(0x80047034u, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        R(4) = STATUS_SLOPE_HEAD_PUSH_R;
        BL(0x80047040u, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        R(4) = STATUS_BE;
        BL(0x8004704Cu, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        R(4) = STATUS_RIDE_NUT;
        BL(0x80047058u, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        R(4) = STATUS_62;
        BL(0x80047064u, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        R(4) = STATUS_5B;
        BL(0x80047070u, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        R(4) = STATUS_5C;
        BL(0x8004707Cu, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        R(4) = STATUS_89;
        BL(0x80047088u, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        R(4) = STATUS_QUAKE_BIG;
        BL(0x80047094u, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        R(4) = STATUS_QUAKE_SMALL;
        BL(0x800470A0u, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        R(4) = STATUS_SWIM_AGAINST_JET_H;
        BL(0x800470ACu, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        R(4) = STATUS_SWIM_AGAINST_JET_V;
        BL(0x800470B8u, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        R(4) = STATUS_82;
        BL(0x800470C4u, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        R(4) = STATUS_8D;
        BL(0x800470D0u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!(CR_BIT(ctx, 2)
             || (R(3) = R(30),
                 R(4) = STATUS_8D,
                 BL(0x800470E4u, hle_clearFlag__10daPlBase_cFi),
                 R(3) = R(30),
                 R(4) = STATUS_DISPLAY_OUT_DEAD,
                 BL(0x800470F0u, hle_testFlag__10daPlBase_cFi),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                 CR_BIT(ctx, 2)))) {
            R(3) = R(30);
            R(4) = STATUS_STOP_EXECUTE;
            BL(0x80047104u, hle_setFlag__10daPlBase_cFi);
        }
        R(3) = R(30);
        R(4) = STATUS_WAS_TWIRL;
        BL(0x80047110u, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        R(4) = STATUS_TWIRL;
        BL(0x8004711Cu, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = STATUS_TWIRL;
            BL(0x80047130u, hle_clearFlag__10daPlBase_cFi);
            R(3) = R(30);
            R(4) = STATUS_WAS_TWIRL;
            BL(0x8004713Cu, hle_setFlag__10daPlBase_cFi);
        }
        R(3) = R(30);
        R(4) = STATUS_A4;
        BL(0x80047148u, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(30);
        BL(0x80047150u, hle_fn_80057C80);
        R(3) = R(30);
        BL(0x80047158u, hle_fn_80053AA0);
        R(3) = R(30);
        BL(0x80047160u, hle_fn_80053600);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8004716Cu, hle_afterExecute__13dStageActor_cFi);
}

/* 0x80047260: int daPlBase_c::draw() (the vtable's slot 9) */
static void pb_draw(GM_CTX) {
    R(3) = 1;
}

/* ---- the addresses the functions below use (names from the symbols; constants by value) */
#define D_802EEB8C                  0x802EEB8Cu /* (rodata, by use) */
#define F_1_8                       0x8042BA08u /* 1.8f (.sdata2, r2 -30328) */
#define F_M0_5                      0x8042BA04u /* -0.5f (.sdata2, r2 -30332) */

/* 0x80047430: (by use) daPlBase_c: the member at + 24's virtual function at its slot 24 (a tail call) */
static void pl_member24_vf24(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80047520: short daPlBase_c::getBesideMukiAngle(u8 direction) (the name by its place in NSMBW-Decomp's
 * source) */
static void pb_getBesideMukiAngle(GM_CTX) {
    R(0) = rotl32(R(4), 1) & 0x1FEu;
    R(3) = F_2_01172;
    R(3) = (uint32_t)gm_s16(R(3) + R(0));
}

/* 0x80047530: void daPlBase_c::turnBesideAngle() (the name by its place in NSMBW-Decomp's source) */
static void pb_turnBesideAngle(GM_CTX) {
    I2_FN(0x80047530u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + AC_DIRECTION);
    BL(0x8004754Cu, hle_fn_80047520);
    R(0) = R(3);
    R(3) = R(31) + AC_ANGLE_ANGLE;
    R(4) = (uint32_t)(int16_t)R(0);
    R(5) = 8192;
    BL(0x80047560u, hle_fn_8015F340);
}

/* 0x800475D0: void daPlBase_c::executeState_None() (the vtable's slot 165) */
static void pb_executeState_None(GM_CTX) {
}

/* 0x800475E0: void daPlBase_c::setWaitActionAnm(AnmBlend_e blendMode) (the vtable's slot 220) */
static void pb_setWaitActionAnm(GM_CTX) {
}

/* 0x800475F0: void daPlBase_c::setWalkActionAnm(AnmBlend_e blendMode) (the vtable's slot 221) */
static void pb_setWalkActionAnm(GM_CTX) {
}

/* 0x80047600: void daPlBase_c::walkActionInit_Wait(AnmBlend_e blendMode) (the vtable's slot 222) */
static void pb_walkActionInit_Wait(GM_CTX) {
}

/* 0x80047610: void daPlBase_c::walkAction_Wait() (the vtable's slot 223) */
static void pb_walkAction_Wait(GM_CTX) {
}

/* 0x80047620: void daPlBase_c::walkActionInit_Move(AnmBlend_e blendMode) (the vtable's slot 224) */
static void pb_walkActionInit_Move(GM_CTX) {
}

/* 0x80047630: void daPlBase_c::walkAction_Move() (the vtable's slot 225) - (gm_d_player_conv.c) */
static void pb_walkAction_Move(GM_CTX) {
    I2_FN(0x80047630u);
    LFS(1, F_ZERO);
    NV_R(31, 1);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_SPEED_F);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS2);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 3;
            gm_set_u32(R(3) + PL_TIMER_F4, R(0));
        }
    } else {
        R(4) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
        R(0) = R(4) & 0x800u;
        CR0(ctx, R(0));
        if ((!CR_BIT(ctx, 2)
             || (R(0) = gm_u32(R(3) + PL_TIMER_F4),
                 cr_cmp_s(ctx, 0, (int32_t)R(0), 0),
                 !CR_BIT(ctx, 2)))
            || (LFS(0, R(3) + PL_WIND_SPEED), cr_fcmp(ctx, 0, F(0), F(1)), !CR_BIT(ctx, 2))) {
            R(4) = 0;
            R(3) = R(3) + PL_KEY;
            BL(0x8004768Cu, hle_fn_8005E7A0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = 1;
                R(12) = gm_u32(R(12) + VT_WALK_ACTION_INIT_WAIT);
                ctx->ctr = R(12);
                ICALL(0x800476B4u);
                return;
            }
            NV_R(31, 0);
        } else {
            R(0) = R(4) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(3) + PL_POWERUP);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                if (!CR_BIT(ctx, 2)
                    || (R(4) = gm_u8(R(3) + AC_DIRECTION),
                        R(3) = R(3) + AC_BC,
                        BL(0x800476D8u, hle_getSakaUpDown__5dBc_cFUc),
                        cr_cmp_u(ctx, 0, R(3), 0x1u),
                        !CR_BIT(ctx, 2))) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(4) = 1;
                    R(12) = gm_u32(R(12) + VT_WALK_ACTION_INIT_WAIT);
                    ctx->ctr = R(12);
                    ICALL(0x80047700u);
                    return;
                }
                NV_R(31, 0);
            }
            R(0) = gm_u32(R(30) + PL_NOW_BG_CROSS1);
            R(0) = R(0) & 0x2000000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)
                || (R(3) = R(30) + PL_KEY,
                    R(4) = 0,
                    BL(0x8004771Cu, hle_fn_8005E7A0),
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                    CR_BIT(ctx, 2))) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = 1;
                R(12) = gm_u32(R(12) + VT_WALK_ACTION_INIT_WAIT);
                ctx->ctr = R(12);
                ICALL(0x8004773Cu);
                return;
            }
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(4) = R(31);
    R(12) = gm_u32(R(12) + VT_SET_WALK_ACTION_ANM);
    ctx->ctr = R(12);
    ICALL(0x8004776Cu);
    R(3) = R(30);
    BL(0x80047774u, hle_fn_8004D260);
}

/* 0x80047790: void daPlBase_c::initializeState_Walk() (the vtable's slot 167) */
static void pb_initializeState_Walk(GM_CTX) {
}

/* 0x80047800: void daPlBase_c::calcSpeedOnIceLift() - (gm_d_player_conv.c) */
static void pb_calcSpeedOnIceLift(GM_CTX) {
    I2_FN(0x80047800u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + PL_POWERUP);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if ((CR_BIT(ctx, 2)
         || (R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS2),
             R(0) = R(0) & 0x2u,
             CR0(ctx, R(0)),
             CR_BIT(ctx, 2)))
        || (R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1),
            R(0) = R(0) & 0x800000u,
            CR0(ctx, R(0)),
            CR_BIT(ctx, 2))) {
        return;
    }
    LFS(1, R(3) + (AC_BC + 220));
    LFS(0, F_ONE);
    FU(2) = FU(1) & ~0x8000000000000000ull;
    F(2) = frsp(F(2));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (!CR_BIT(ctx, 1)) {
        return;
    }
    LFS(0, F_ZERO);
    NV_R(31, 0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        NV_R(31, 1);
    }
    R(4) = 0;
    R(3) = R(3) + PL_KEY;
    BL(0x80047874u, hle_fn_8005E7A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(31), 2) & 0x3FCu;
        R(3) = D_3_8147eNEG_07;
        LFS(1, R(30) + AC_SPEED_F);
        LFS(0, R(3) + R(0));
        FS(0, F(1) * F(0));
        STFS(R(30) + AC_SPEED_F, 0);
    } else {
        R(0) = rotl32(R(31), 2) & 0x3FCu;
        R(3) = D_3_05176eNEG_05;
        LFS(1, R(30) + AC_SPEED_F);
        LFS(0, R(3) + R(0));
        FS(0, F(1) * F(0));
        STFS(R(30) + AC_SPEED_F, 0);
    }
    LFS(1, R(30) + AC_SPEED_F);
    LFS(0, F_0_3);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(2) = frsp(F(1));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_1_5);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) {
            FU(2) = FU(0);
        }
    } else {
        FU(2) = FU(0);
    }
    LFS(1, R(30) + AC_SPEED_F);
    LFS(0, F_ZERO);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        STFS(R(30) + AC_SPEED_F, 2);
        return;
    }
    FU(0) = FU(2) ^ 0x8000000000000000ull;
    STFS(R(30) + AC_SPEED_F, 0);
}

/* 0x80047920: void daPlBase_c::calcAccOnIceLift() (the name by its place in NSMBW-Decomp's source) */
static void pb_calcAccOnIceLift(GM_CTX) {
    I2_FN(0x80047920u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS2);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)
        || (R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1),
            R(0) = R(0) & 0x800000u,
            CR0(ctx, R(0)),
            CR_BIT(ctx, 2))) {
        return;
    }
    R(4) = 0;
    R(3) = R(3) + PL_KEY;
    BL(0x80047958u, hle_fn_8005E7A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    LFS(1, R(31) + (AC_BC + 220));
    LFS(0, F_ONE);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        return;
    }
    LFS(1, R(31) + AC_ACCEL_F);
    LFS(0, F_3);
    FS(0, F(0) * F(1));
    STFS(R(31) + AC_ACCEL_F, 0);
}

/* 0x80047A00: void daPlBase_c::finalizeState_Jump() (the vtable's slot 172) - (gm_d_player_conv.c) */
static void pb_finalizeState_Jump(GM_CTX) {
    I2_FN(0x80047A00u);
    R(4) = STATUS_A5;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u16(R(3) + AC_ANGLE_X, R(0));
    BL(0x80047A24u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + PL_SND_OBJ;
        BL(0x80047A34u, hle_stopPlyJumpSound__11SndObjctPlyFv);
    }
    R(3) = R(31);
    R(4) = STATUS_JUMP;
    BL(0x80047A40u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_88;
    BL(0x80047A4Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_A5;
    BL(0x80047A58u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_AB;
    BL(0x80047A64u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_A0;
    BL(0x80047A70u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_JUMP_DAI_COOLDOWN;
    BL(0x80047A7Cu, hle_clearFlag__10daPlBase_cFi);
    R(0) = 0;
    gm_set_u32(R(31) + PL_JUMP_DAI_FALL_TIMER, R(0));
    R(3) = R(31) + PL_KEY;
    R(4) = 3;
    BL(0x80047A90u, hle_fn_8005E460);
    R(3) = R(31) + PL_KEY;
    R(4) = 4;
    BL(0x80047A9Cu, hle_fn_8005E460);
    R(3) = R(31) + PL_KEY;
    R(4) = 1;
    BL(0x80047AA8u, hle_fn_8005E460);
}

/* 0x80047AC0: void daPlBase_c::executeState_Jump() (the vtable's slot 171) - (gm_d_player_conv.c) */
static void pb_executeState_Jump(GM_CTX) {
    I2_FN(0x80047AC0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_JUMP_DAI_FALL_TIMER);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = STATUS_JUMP_DAI_COOLDOWN;
        BL(0x80047AE8u, hle_clearFlag__10daPlBase_cFi);
    }
    R(3) = R(31);
    R(4) = STATUS_A5;
    BL(0x80047AF4u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + PL_KEY;
        BL(0x80047B04u, hle_fn_8005E740);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)
            || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1),
                R(0) = R(0) & 0x2u,
                CR0(ctx, R(0)),
                !CR_BIT(ctx, 2))) {
            R(3) = R(31) + PL_SND_OBJ;
            BL(0x80047B20u, hle_stopPlyJumpSound__11SndObjctPlyFv);
            R(3) = R(31);
            R(4) = STATUS_A5;
            BL(0x80047B2Cu, hle_clearFlag__10daPlBase_cFi);
        }
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_ONE);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = STATUS_A5;
            BL(0x80047B4Cu, hle_clearFlag__10daPlBase_cFi);
        }
    }
    R(3) = R(31);
    R(4) = STATUS_JUMP;
    BL(0x80047B58u, hle_setFlag__10daPlBase_cFi);
}

/* 0x80047BE0: void daPlBase_c::initializeState_SitJump() (the vtable's slot 173) */
static void pb_initializeState_SitJump(GM_CTX) {
}

/* 0x80047BF0: void daPlBase_c::finalizeState_SitJump() (the vtable's slot 175) */
static void pb_finalizeState_SitJump(GM_CTX) {
}

/* 0x80047C00: void daPlBase_c::executeState_SitJump() (the vtable's slot 174) */
static void pb_executeState_SitJump(GM_CTX) {
}

/* 0x80047C10: void daPlBase_c::setFallAction() (the vtable's slot 230) */
static void pb_setFallAction(GM_CTX) {
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = LIS(SID_FALL);
    R(4) = SID_FALL;
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80047C40: void daPlBase_c::initializeState_Fall() (the vtable's slot 176) - (gm_d_player_conv.c) */
static void pb_initializeState_Fall(GM_CTX) {
    I2_FN(0x80047C40u);
    R(4) = STATUS_A0;
    NV_R(31, R(3));
    BL(0x80047C5Cu, hle_setFlag__10daPlBase_cFi);
    R(0) = gm_u32(R(31) + PL_JUMP_DAI_FALL_TIMER);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = STATUS_JUMP_DAI_COOLDOWN;
        BL(0x80047C74u, hle_setFlag__10daPlBase_cFi);
    }
    R(0) = gm_u32(R(31) + PL_STATE_ARG);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + PL_MDL_MNG);
        R(5) = LIS(PY_MDL_HIO);
        R(5) = PY_MDL_HIO;
        LFS(2, F_10);
        R(3) = gm_u32(R(3) + 4);
        R(4) = 6;
        LFS(1, (PY_MDL_HIO + 116));
        R(12) = gm_u32(R(3));
        LFS(3, F_ZERO);
        R(12) = gm_u32(R(12) + 92);
        ctx->ctr = R(12);
        ICALL(0x80047CB0u);
    }
    R(0) = gm_u32(R(31) + PL_OLD_BG_CROSS2);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    LFS(2, R(31) + PL_1134);
    LFS(0, R(31) + AC_SPEED_F);
    LFS(1, F_ZERO);
    FS(0, F(2) * F(0));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 1)) {
        return;
    }
    LFS(0, F_10);
    STFS(R(31) + PL_1138, 2);
    FS(0, F(2) / F(0));
    STFS(R(31) + PL_1134, 1);
    FU(0) = FU(0) & ~0x8000000000000000ull;
    F(0) = frsp(F(0));
    STFS(R(31) + PL_113C, 0);
}

/* 0x80047D80: void daPlBase_c::initializeState_Land() (the vtable's slot 179) */
static void pb_initializeState_Land(GM_CTX) {
}

/* 0x80047D90: void daPlBase_c::finalizeState_Land() (the vtable's slot 181) */
static void pb_finalizeState_Land(GM_CTX) {
}

/* 0x80047DA0: void daPlBase_c::executeState_Land() (the vtable's slot 180) */
static void pb_executeState_Land(GM_CTX) {
}

/* 0x80047DB0: bool daPlBase_c::checkCrouch() (the vtable's slot 226) */
static void pb_checkCrouch(GM_CTX) {
    R(3) = 0;
}

/* 0x80047DC0: bool daPlBase_c::setCancelCrouch() (the vtable's slot 227) - (gm_d_player_conv.c) */
static void pb_setCancelCrouch(GM_CTX) {
    I2_FN(0x80047DC0u);
    NV_R(31, R(3));
    BL(0x80047DD8u, hle_fn_80047EE0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(31) + PL_MDL_MNG);
        R(3) = gm_u32(R(4) + 4);
        R(0) = gm_u32(R(3) + 340);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 21);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(4) + 4);
            R(5) = LIS(PY_MDL_HIO);
            R(5) = PY_MDL_HIO;
            LFS(3, F_ZERO);
            R(12) = gm_u32(R(3));
            R(4) = 21;
            LFS(1, (PY_MDL_HIO + 296));
            R(12) = gm_u32(R(12) + 92);
            LFS(2, (PY_MDL_HIO + 300));
            ctx->ctr = R(12);
            ICALL(0x80047E28u);
            R(3) = gm_u32(R(31) + PL_MDL_MNG);
            LFS(0, F_ONE);
            R(4) = gm_u32(R(3) + 4);
            R(3) = gm_u32(R(3) + 4);
            LFS(1, R(4) + 80);
            R(12) = gm_u32(R(3));
            FS(1, F(1) - F(0));
            R(12) = gm_u32(R(12) + 132);
            ctx->ctr = R(12);
            ICALL(0x80047E50u);
        }
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x4000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + PL_MDL_MNG);
            LFS(0, F_0_1);
            R(3) = gm_u32(R(3) + 4);
            FU(1) = FU(0) ^ 0x8000000000000000ull;
            R(12) = gm_u32(R(3));
            R(12) = gm_u32(R(12) + 140);
            ctx->ctr = R(12);
            ICALL(0x80047E9Cu);
        } else {
            R(3) = gm_u32(R(31) + PL_MDL_MNG);
            LFS(1, F_MINUS_ONE);
            R(3) = gm_u32(R(3) + 4);
            R(12) = gm_u32(R(3));
            R(12) = gm_u32(R(12) + 140);
            ctx->ctr = R(12);
            ICALL(0x80047E78u);
        }
        R(3) = R(31);
        R(4) = STATUS_52;
        BL(0x80047EA8u, hle_setFlag__10daPlBase_cFi);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = LIS(SID_WALK);
        R(3) = R(31);
        R(5) = 1;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        R(4) = SID_WALK;
        ctx->ctr = R(12);
        ICALL(0x80047EC8u);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80047F10: bool daPlBase_c::checkStandUpRoof() - (gm_d_player_conv.c) */
static void pb_checkStandUpRoof(GM_CTX) {
    I2_FN(0x80047F10u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_GET_HEAD_BG_POINT_DATA);
    ctx->ctr = R(12);
    ICALL(0x80047F40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + VT_GET_STAND_HEAD_BG_POINT_Y);
        ctx->ctr = R(12);
        ICALL(0x80047F68u);
        R(4) = gm_u32(R(31) + 4);
        R(0) = 0x43300000u;
        LFS(3, R(30) + AC_POS_Y);
        R(3) = sp + 12;
        R(4) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(4));
        LFS(0, F_FOUR);
        FS(4, F(3) + F(1));
        gm_set_u32(sp + 24, R(0));
        R(4) = sp + 8;
        FS(5, F(0) + F(3));
        FU(2) = ld64(base, D_INT_TO_FLOAT);
        FU(0) = ld64(base, sp + 24);
        LFS(1, F_4096);
        FS(2, F(0) - F(2));
        LFS(3, F_ONE);
        LFS(0, R(30) + AC_POS_X);
        LFS(6, R(30) + AC_POS_Z);
        FS(31, F(4) - F(3));
        FS(1, F(2) / F(1));
        STFS(sp + 16, 5);
        STFS(sp + 20, 6);
        FS(0, F(0) + F(1));
        STFS(sp + 12, 0);
        R(5) = gm_u8(R(30) + AC_LAYER);
        R(6) = gm_u8(R(30) + PL_AMI_LAYER);
        BL(0x80047FD4u, hle_checkTenjou__5dBc_cFPC7mVec3_cPfUcUc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2) || (LFS(0, sp + 8), cr_fcmp(ctx, 0, F(0), F(31)), !CR_BIT(ctx, 0))) {
            R(4) = gm_u32(R(31) + 8);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 24, R(0));
            R(3) = sp + 12;
            R(0) = R(4) ^ 0x80000000u;
            FU(3) = ld64(base, D_INT_TO_FLOAT);
            gm_set_u32(sp + 28, R(0));
            R(4) = sp + 8;
            LFS(1, F_4096);
            FU(2) = ld64(base, sp + 24);
            LFS(0, R(30) + AC_POS_X);
            FS(2, F(2) - F(3));
            FS(1, F(2) / F(1));
            FS(0, F(0) + F(1));
            STFS(sp + 12, 0);
            R(5) = gm_u8(R(30) + AC_LAYER);
            R(6) = gm_u8(R(30) + PL_AMI_LAYER);
            BL(0x80048038u, hle_checkTenjou__5dBc_cFPC7mVec3_cPfUcUc);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2) || (LFS(0, sp + 8), cr_fcmp(ctx, 0, F(0), F(31)), !CR_BIT(ctx, 0))) {
                R(3) = 0;
                return;
            }
            R(3) = 1;
            return;
        }
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80048080: const sBcMany *daPlBase_c::getHeadBgPointData() (the vtable's slot 57) */
static void pb_getHeadBgPointData(GM_CTX) {
    R(3) = 0;
}

/* 0x80048090: float daPlBase_c::getStandHeadBgPointY() (the vtable's slot 60) */
static void pb_getStandHeadBgPointY(GM_CTX) {
    LFS(1, F_ZERO);
}

/* 0x800480A0: void daPlBase_c::initializeState_Crouch() (the vtable's slot 182) */
static void pb_initializeState_Crouch(GM_CTX) {
}

/* 0x800480B0: void daPlBase_c::finalizeState_Crouch() (the vtable's slot 184) */
static void pb_finalizeState_Crouch(GM_CTX) {
}

/* 0x800480C0: void daPlBase_c::executeState_Crouch() (the vtable's slot 183) */
static void pb_executeState_Crouch(GM_CTX) {
}

/* 0x800480D0: void daPlBase_c::initializeState_Slip() (the vtable's slot 185) - (gm_d_player_conv.c) */
static void pb_initializeState_Slip(GM_CTX) {
    I2_FN(0x800480D0u);
    R(5) = LIS(PY_MDL_HIO);
    LFS(3, F_ZERO);
    R(5) = PY_MDL_HIO;
    NV_R(31, 0);
    NV_R(30, R(3));
    gm_set_u32(R(3) + PL_SUBSTATE, R(31));
    R(4) = gm_u32(R(3) + PL_MDL_MNG);
    LFS(1, (PY_MDL_HIO + 308));
    R(3) = gm_u32(R(4) + 4);
    R(4) = 22;
    LFS(2, (PY_MDL_HIO + 312));
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x80048120u);
    R(3) = R(30);
    BL(0x80048128u, hle_fn_8004B460);
    R(0) = 8;
    STFS(R(30) + AC_MAX_SPEED_F, 1);
    R(3) = R(30);
    R(4) = STATUS_SLIP_ACTIVE;
    gm_set_u32(R(30) + PL_SUBSTATE_TIMER, R(0));
    gm_set_u8(R(30) + PL_AUTO_SLIP_TIMER, R(31));
    BL(0x80048144u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(30);
    R(4) = STATUS_97;
    BL(0x80048150u, hle_setFlag__10daPlBase_cFi);
}

/* 0x80048170: void daPlBase_c::finalizeState_Slip() (the vtable's slot 187) - (gm_d_player_conv.c) */
static void pb_finalizeState_Slip(GM_CTX) {
    I2_FN(0x80048170u);
    R(4) = STATUS_SLIP_ACTIVE;
    NV_R(31, R(3));
    BL(0x8004818Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_97;
    BL(0x80048198u, hle_clearFlag__10daPlBase_cFi);
    R(0) = 0;
    gm_set_u16(R(31) + AC_ANGLE_X, R(0));
}

/* 0x800481C0: void daPlBase_c::executeState_Slip() (the vtable's slot 186) - (gm_d_player_conv.c) */
static void pb_executeState_Slip(GM_CTX) {
    I2_FN(0x800481C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x800481DCu, hle_fn_8004C480);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_MAX_FALL_SPEED_SET);
    ctx->ctr = R(12);
    ICALL(0x800481F0u);
    R(3) = R(31);
    BL(0x800481F8u, hle_fn_8004B730);
    R(3) = R(31);
    BL(0x80048200u, hle_fn_8004C450);
    R(3) = R(31) + PL_AUTO_SLIP_TIMER;
    BL(0x80048208u, hle_fn_800483F0);
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    R(4) = 0;
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(31) + AC_DIRECTION);
        R(3) = R(31) + AC_BC;
        BL(0x80048224u, hle_getSakaAngle__5dBc_cFUc);
        R(3) = (uint32_t)(int16_t)R(3);
        R(0) = 0x43300000u;
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(3));
        FU(2) = ld64(base, D_INT_TO_FLOAT);
        gm_set_u32(sp + 8, R(0));
        LFS(0, F_0_3);
        FU(1) = ld64(base, sp + 8);
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        st64(base, sp + 16, FU(0));
        R(4) = gm_u32(sp + 20);
    }
    R(3) = R(31) + AC_ANGLE_X;
    R(4) = (uint32_t)(int16_t)R(4);
    R(5) = 4;
    R(6) = 8192;
    R(7) = 256;
    BL(0x80048270u, hle_fn_8015F200);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_TURN_ANGLE);
    ctx->ctr = R(12);
    ICALL(0x80048284u);
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS2);
    NV_R(30, R(3));
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x800482A8u, hle_fn_80057AD0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!((CR_BIT(ctx, 2)
              || (R(0) = gm_u8(R(31) + PL_AUTO_SLIP_TIMER),
                  R(0) = (uint32_t)(int8_t)R(0),
                  CR0(ctx, R(0)),
                  !CR_BIT(ctx, 2)))
             || (R(3) = R(31),
                 BL(0x800482CCu, hle_fn_8004B380),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                 CR_BIT(ctx, 2)))) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x800482E0u, hle_fn_800488F0);
            return;
        }
    } else {
        R(0) = 9;
        gm_set_u8(R(31) + PL_AUTO_SLIP_TIMER, R(0));
    }
    R(0) = gm_u32(R(31) + PL_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)
            || (R(3) = R(31) + PL_KEY,
                BL(0x80048318u, hle_fn_8005E6F0),
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                !(!CR_BIT(ctx, 2)
                 || (R(3) = R(31) + PL_KEY,
                     BL(0x80048328u, hle_fn_8005E4E0),
                     cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                     !CR_BIT(ctx, 2))))) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(4) = R(30);
            R(12) = gm_u32(R(12) + VT_SLIP_ACTION_MOVE);
            ctx->ctr = R(12);
            ICALL(0x8004836Cu);
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = LIS(SID_FALL);
        R(3) = R(31);
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        R(4) = SID_FALL;
        ctx->ctr = R(12);
        ICALL(0x80048350u);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_ZERO);
        STFS(R(31) + AC_MAX_SPEED_F, 0);
        R(3) = gm_u32(R(31) + PL_MDL_MNG);
        R(3) = gm_u32(R(3) + 4);
        R(3) = R(3) + 40;
        BL(0x80048388u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = LIS(SID_CROUCH);
        R(3) = R(31);
        R(5) = 1;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        R(4) = SID_CROUCH;
        ctx->ctr = R(12);
        ICALL(0x800483B0u);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + PL_MDL_MNG);
        R(3) = gm_u32(R(3) + 4);
        R(3) = R(3) + 40;
        BL(0x800483C4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        R(4) = 1;
        BL(0x800483D8u, hle_fn_800488F0);
        return;
    }
}

/* 0x800483F0: sLib::calcTimer<s8>: counts a timer down to 0 and returns it (gm_d_player_base.c's name) -
 * (gm_d_player_conv.c) */
static void pb_calcTimer_s8(GM_CTX) {
    R(4) = gm_u8(R(3));
    R(0) = (uint32_t)(int8_t)R(4);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(3));
        return;
    }
    R(0) = R(4) + -1;
    gm_set_u8(R(3), R(0));
    R(3) = gm_u8(R(3));
}

/* 0x80048550: void daPlBase_c::setSlipActionEnd() (the name by its place in NSMBW-Decomp's source) */
static void pb_setSlipActionEnd(GM_CTX) {
    I2_FN(0x80048550u);
    R(4) = STATUS_SLIP_ACTIVE;
    NV_R(31, R(3));
    BL(0x8004856Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31) + PL_KEY;
    BL(0x80048574u, hle_fn_8005E830);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    BL(0x80048584u, hle_fn_800484B0);
}

/* 0x800485A0: void daPlBase_c::setSlipActionViewLimitEnd() (the name by its place in NSMBW-Decomp's
 * source) */
static void pb_setSlipActionViewLimitEnd(GM_CTX) {
    I2_FN(0x800485A0u);
    R(4) = STATUS_SLIP_ACTIVE;
    NV_R(31, R(3));
    BL(0x800485BCu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31) + PL_KEY;
    BL(0x800485C4u, hle_fn_8005E830);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(SCSTAGE_P);
        R(0) = gm_u8(R(3) + 4620);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (((!CR_BIT(ctx, 2)
              || (R(0) = gm_u8(R(3) + 4621), cr_cmp_u(ctx, 0, R(0), 0x5u), !CR_BIT(ctx, 2)))
             || (R(0) = gm_u8(R(3) + 4622), cr_cmp_u(ctx, 0, R(0), 0x1u), !CR_BIT(ctx, 2)))
            || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS2),
                R(0) = R(0) & 0x2u,
                CR0(ctx, R(0)),
                CR_BIT(ctx, 2))) {
            return;
        }
        R(3) = R(31);
        BL(0x80048614u, hle_fn_800484B0);
        return;
    }
    R(3) = R(31);
    BL(0x800485D4u, hle_fn_800484B0);
}

/* 0x80048630: void daPlBase_c::slipActionMove(int param) (the vtable's slot 229) - (gm_d_player_conv.c) */
static void pb_slipActionMove(GM_CTX) {
    I2_FN(0x80048630u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    R(4) = STATUS_SLIP_ACTIVE;
    NV_R(30, R(3));
    BL(0x8004865Cu, hle_setFlag__10daPlBase_cFi);
    LFS(1, R(30) + AC_SPEED_F);
    LFS(0, F_ZERO);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + PL_POWERUP);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x8004868Cu, hle_fn_800536B0);
        } else {
            R(3) = R(30);
            BL(0x80048680u, hle_fn_800536A0);
        }
    }
    R(0) = gm_u32(R(30) + PL_OLD_BG_CROSS1);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!((CR_BIT(ctx, 2)
          || (R(4) = (uint32_t)gm_s16(R(30) + PL_PREV_MOVE_SAKA_ANGLE),
              cr_cmp_s(ctx, 0, (int32_t)R(4), 0),
              !CR_BIT(ctx, 1)))
         || (R(3) = (uint32_t)gm_s16(R(30) + PL_STILL_SAKA_ANGLE),
             R(0) = (uint32_t)gm_s16(R(30) + PL_PREV_STILL_SAKA_ANGLE),
             R(0) = (uint32_t)((int32_t)R(3) * (int32_t)R(0)),
             CR0(ctx, R(0)),
             CR_BIT(ctx, 1)))) {
        R(0) = gm_u32(R(30) + PL_NOW_BG_CROSS1);
        R(3) = sp + 10;
        LFS(31, R(30) + AC_SPEED_F);
        R(0) = R(0) & 0xFFFFFFFEu;
        gm_set_u32(R(30) + PL_NOW_BG_CROSS1, R(0));
        gm_set_u16(sp + 10, R(4));
        psq_l(ctx, base, 1, R(3), 1, 3);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x800486DCu, hle_CosFIdx__Q24nw4r4mathFf);
        FS(0, F(31) * F(1));
        STFS(R(30) + AC_MAX_SPEED_F, 31);
        R(0) = (uint32_t)gm_s16(R(30) + PL_PREV_MOVE_SAKA_ANGLE);
        R(3) = sp + 8;
        STFS(R(30) + AC_SPEED_F, 0);
        gm_set_u16(sp + 8, R(0));
        psq_l(ctx, base, 1, R(3), 1, 3);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x80048704u, hle_SinFIdx__Q24nw4r4mathFf);
        FU(0) = FU(31) & ~0x8000000000000000ull;
        F(0) = frsp(F(0));
        FS(0, F(0) * F(1));
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = gm_u32(R(30) + PL_NOW_BG_CROSS1);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + PL_SUBSTATE_TIMER);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = STATUS_98;
            BL(0x800488D0u, hle_clearFlag__10daPlBase_cFi);
            return;
        }
        LFS(0, F_ZERO);
        R(3) = R(30);
        STFS(R(30) + AC_ACCEL_Y, 0);
        R(4) = STATUS_98;
        BL(0x800488C0u, hle_setFlag__10daPlBase_cFi);
        return;
    }
    LFS(1, R(30) + AC_SPEED_F);
    LFS(0, F_ZERO);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2) || (R(0) = R(3) & 0x80000u, CR0(ctx, R(0)), CR_BIT(ctx, 2))) {
        R(3) = R(30);
        BL(0x80048750u, hle_fn_8004B160);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + PL_NOW_BG_CROSS2);
            R(0) = R(0) & 0x80u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + PL_SLIP_END_TIMER);
                R(3) = 0;
                LFS(0, F_ZERO);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                gm_set_u32(R(30) + PL_SUBSTATE_TIMER, R(3));
                STFS(R(30) + AC_MAX_SPEED_F, 0);
                if (!CR_BIT(ctx, 2)) {
                    return;
                }
                LFS(1, R(30) + AC_SPEED_F);
                LFS(0, F_1_1);
                FU(1) = FU(1) & ~0x8000000000000000ull;
                F(1) = frsp(F(1));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    return;
                }
                R(3) = R(30) + PL_KEY;
                BL(0x80048880u, hle_fn_8005E830);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x8004889Cu, hle_fn_80048410);
                    return;
                }
                R(3) = R(30);
                BL(0x80048890u, hle_fn_800484B0);
                return;
            }
            R(3) = 3;
            R(0) = 8;
            gm_set_u32(R(30) + PL_SLIP_END_TIMER, R(3));
            R(3) = R(30);
            gm_set_u32(R(30) + PL_SUBSTATE_TIMER, R(0));
            BL(0x80048788u, hle_fn_8004B460);
            STFS(R(30) + AC_MAX_SPEED_F, 1);
            R(3) = R(30) + AC_BC;
            R(4) = gm_u8(R(30) + AC_DIRECTION);
            BL(0x80048798u, hle_getSakaUpDown__5dBc_cFUc);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(1, F_HALF);
                LFS(0, R(30) + AC_ACCEL_F);
                FS(0, F(1) * F(0));
                STFS(R(30) + AC_ACCEL_F, 0);
            }
            LFS(1, R(30) + AC_SPEED_F);
            LFS(0, F_ONE);
            FU(2) = FU(1) & ~0x8000000000000000ull;
            F(2) = frsp(F(2));
            cr_fcmp(ctx, 0, F(2), F(0));
            if (!(!CR_BIT(ctx, 0)
                 || (LFS(2, R(30) + (AC_CC + 80)),
                     LFS(0, F_ZERO),
                     cr_fcmp(ctx, 0, F(2), F(0)),
                     (!CR_BIT(ctx, 0)
                      || (cr_fcmp(ctx, 0, F(1), F(0)),
                          CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))),
                          !CR_BIT(ctx, 2)))
                     && (LFS(0, R(30) + (AC_CC + 80)),
                         LFS(1, F_ZERO),
                         cr_fcmp(ctx, 0, F(0), F(1)),
                         !CR_BIT(ctx, 1)
                         || (LFS(0, R(30) + AC_SPEED_F),
                             cr_fcmp(ctx, 0, F(0), F(1)),
                             CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))),
                             !CR_BIT(ctx, 2)))))) {
                R(3) = R(30);
                BL(0x80048814u, hle_fn_80048550);
            }
            LFS(1, R(30) + AC_SPEED_F);
            LFS(0, F_ZERO);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            R(4) = gm_u8(R(30) + AC_DIRECTION);
            R(3) = R(30);
            BL(0x80048830u, hle_fn_800557E0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                return;
            }
            R(3) = R(30);
            BL(0x80048840u, hle_fn_80048550);
            return;
        }
        R(3) = R(30);
        BL(0x80048760u, hle_fn_80048550);
        return;
    }
    R(3) = R(30);
    BL(0x80048744u, hle_fn_800485A0);
}

/* 0x800488F0: void daPlBase_c::changeActionSlipEnd(AnmBlend_e param) - (gm_d_player_conv.c) */
static void pb_changeActionSlipEnd(GM_CTX) {
    I2_FN(0x800488F0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + PL_KEY;
    BL(0x80048914u, hle_fn_8005E510);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (((CR_BIT(ctx, 2)
          || (R(4) = gm_u8(R(30) + AC_DIRECTION),
              cr_cmp_s(ctx, 0, (int32_t)R(4), 0),
              !CR_BIT(ctx, 2)))
         || (LFS(1, R(30) + AC_SPEED_F),
             LFS(0, F_ZERO),
             cr_fcmp(ctx, 0, F(1), F(0)),
             !CR_BIT(ctx, 1)))
        && (R(3) = R(30) + PL_KEY,
            BL(0x80048940u, hle_fn_8005E520),
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
            (CR_BIT(ctx, 2)
             || (R(4) = gm_u8(R(30) + AC_DIRECTION),
                 cr_cmp_u(ctx, 0, R(4), 0x1u),
                 !CR_BIT(ctx, 2)))
            || (LFS(1, R(30) + AC_SPEED_F),
                LFS(0, F_ZERO),
                cr_fcmp(ctx, 0, F(1), F(0)),
                !CR_BIT(ctx, 0)))) {
        R(3) = R(30) + PL_KEY;
        BL(0x800489B4u, hle_fn_8005E510);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!(((CR_BIT(ctx, 2)
               || (R(4) = gm_u8(R(30) + AC_DIRECTION),
                   cr_cmp_s(ctx, 0, (int32_t)R(4), 0),
                   !CR_BIT(ctx, 2)))
              || (LFS(1, R(30) + AC_SPEED_F),
                  LFS(0, F_ZERO),
                  cr_fcmp(ctx, 0, F(1), F(0)),
                  !CR_BIT(ctx, 0)))
             && (R(3) = R(30) + PL_KEY,
                 BL(0x800489E0u, hle_fn_8005E520),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                 (CR_BIT(ctx, 2)
                  || (R(4) = gm_u8(R(30) + AC_DIRECTION),
                      cr_cmp_u(ctx, 0, R(4), 0x1u),
                      !CR_BIT(ctx, 2)))
                 || (LFS(1, R(30) + AC_SPEED_F),
                     LFS(0, F_ZERO),
                     cr_fcmp(ctx, 0, F(1), F(0)),
                     !CR_BIT(ctx, 1))))) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
            ctx->ctr = R(12);
            ICALL(0x80048A18u);
            R(0) = gm_u8(R(30) + AC_DIRECTION);
            gm_set_u16(R(30) + AC_ANGLE_ANGLE, R(3));
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(30) + AC_DIRECTION, R(0));
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = LIS(SID_WALK);
        R(3) = R(30);
        R(5) = R(31);
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        R(4) = SID_WALK;
        ctx->ctr = R(12);
        ICALL(0x80048A48u);
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
    ctx->ctr = R(12);
    ICALL(0x80048978u);
    R(0) = gm_u8(R(30) + AC_DIRECTION);
    R(4) = LIS(SID_TURN);
    gm_set_u16(R(30) + AC_ANGLE_ANGLE, R(3));
    R(3) = R(30);
    R(0) = R(0) ^ 0x1u;
    R(4) = SID_TURN;
    gm_set_u8(R(30) + AC_DIRECTION, R(0));
    R(5) = 0;
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    ctx->ctr = R(12);
    ICALL(0x800489A8u);
}

/* 0x80048A60: bool daPlBase_c::checkTurn() - (gm_d_player_conv.c) */
static void pb_checkTurn(GM_CTX) {
    I2_FN(0x80048A60u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_IS_CARRY);
    ctx->ctr = R(12);
    ICALL(0x80048A84u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_74;
    BL(0x80048A98u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    LFS(1, R(31) + AC_SPEED_F);
    LFS(0, F_2_5);
    FU(2) = FU(1) & ~0x8000000000000000ull;
    F(2) = frsp(F(2));
    cr_fcmp(ctx, 0, F(2), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x800000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = LIS(SID_TURN);
        R(3) = R(31);
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        R(4) = SID_TURN;
        ctx->ctr = R(12);
        ICALL(0x80048B64u);
        R(3) = 1;
        return;
    }
    LFS(0, F_ZERO);
    cr_fcmp(ctx, 0, F(1), F(0));
    if ((!CR_BIT(ctx, 0)
         || (R(3) = R(31) + PL_KEY,
             BL(0x80048ADCu, hle_fn_8005E520),
             cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
             CR_BIT(ctx, 2)))
        || (R(0) = gm_u8(R(31) + AC_DIRECTION),
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0),
            !CR_BIT(ctx, 2))) {
        LFS(1, R(31) + AC_SPEED_F);
        LFS(0, F_ZERO);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0;
            return;
        }
        R(3) = R(31) + PL_KEY;
        BL(0x80048B08u, hle_fn_8005E510);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)
            || (R(0) = gm_u8(R(31) + AC_DIRECTION), cr_cmp_u(ctx, 0, R(0), 0x1u), !CR_BIT(ctx, 2))) {
            R(3) = 0;
            return;
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = LIS(SID_TURN);
    R(3) = R(31);
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    R(4) = SID_TURN;
    ctx->ctr = R(12);
    ICALL(0x80048B3Cu);
    R(3) = 1;
}

/* 0x80048C00: void daPlBase_c::initializeState_Turn() (the vtable's slot 188) */
static void pb_initializeState_Turn(GM_CTX) {
}

/* 0x80048C10: void daPlBase_c::finalizeState_Turn() (the vtable's slot 190) */
static void pb_finalizeState_Turn(GM_CTX) {
}

/* 0x80048C20: void daPlBase_c::executeState_Turn() (the vtable's slot 189) */
static void pb_executeState_Turn(GM_CTX) {
}

/* 0x80048C30: bool daPlBase_c::setHipAttackOnEnemy(mVec3_c *) (the vtable's slot 256) */
static void pb_setHipAttackOnEnemy(GM_CTX) {
    R(3) = 0;
}

/* 0x80048C40: void daPlBase_c::setVsPlHipAttackEffect() (the name by its place in NSMBW-Decomp's source) */
static void pb_setVsPlHipAttackEffect(GM_CTX) {
    R(6) = R(3);
    R(3) = gm_u8(R(3) + AC_PLAYER_NO);
    R(4) = LIS(STR_WM_MR_MISSHIT);
    R(5) = 0;
    R(3) = (uint32_t)(int8_t)R(3);
    R(6) = R(6) + AC_POS_X;
    R(4) = STR_WM_MR_MISSHIT;
    R(7) = 0;
    R(8) = 0;
    hle_createPlayerEffect__3dEfFiPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c(ctx, base); return;
}

/* 0x80048C70: void daPlBase_c::setHipAttackEffect() (the vtable's slot 262) - (gm_d_player_conv.c) */
static void pb_setHipAttackEffect(GM_CTX) {
    I2_FN(0x80048C70u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_RIDE_ACTOR_ID);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(4) = -1;
        R(12) = gm_u32(R(12) + VT_GET_TALL_TYPE);
        ctx->ctr = R(12);
        ICALL(0x80048CB0u);
        R(4) = R(3) & 0xFFu;
        R(3) = R(31);
        BL(0x80048CBCu, hle_fn_8004CB30);
    }
    R(0) = gm_u32(R(31) + PL_GROUND_TYPE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 339;
        R(5) = 0;
        BL(0x80048CD8u, hle_PlayPlayerSound);
    }
    R(0) = gm_u32(R(31) + PL_POWERUP);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + PL_GROUND_TYPE);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if ((CR_BIT(ctx, 0) || (cr_cmp_s(ctx, 0, (int32_t)R(0), 6), CR_BIT(ctx, 1)))
            && (cr_cmp_s(ctx, 0, (int32_t)R(0), 8),
                CR_BIT(ctx, 0) || (cr_cmp_s(ctx, 0, (int32_t)R(0), 10), CR_BIT(ctx, 1)))) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
            if (CR_BIT(ctx, 2) || (cr_cmp_s(ctx, 0, (int32_t)R(0), 11), CR_BIT(ctx, 2))) {
                R(3) = R(31);
                R(4) = 262;
                R(5) = 0;
                BL(0x80048D48u, hle_PlayPlayerSound);
                return;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
            if (!CR_BIT(ctx, 2)) {
                return;
            }
        }
        R(3) = R(31);
        R(4) = 261;
        R(5) = 0;
        BL(0x80048D5Cu, hle_PlayPlayerSound);
        return;
    }
    R(3) = R(31);
    R(4) = 263;
    R(5) = 0;
    BL(0x80048CF4u, hle_PlayPlayerSound);
}

/* 0x80048EB0: void daPlBase_c::setHipAttack_KinopioStart() */
static void pb_setHipAttack_KinopioStart(GM_CTX) {
    I2_FN(0x80048EB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_SET_HIP_ATTACK_ATTACK_START);
    ctx->ctr = R(12);
    ICALL(0x80048ED4u);
    R(3) = R(31);
    R(4) = STATUS_7F;
    BL(0x80048EE0u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_7A;
    BL(0x80048EECu, hle_setFlag__10daPlBase_cFi);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_IS_ITEM_KINOPIO);
    ctx->ctr = R(12);
    ICALL(0x80048F00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    R(4) = 1084;
    R(5) = 0;
    BL(0x80048F18u, hle_PlayPlayerSound);
}

/* 0x80049050: void daPlBase_c::setHipAttack_StandNormal() - (gm_d_player_conv.c) */
static void pb_setHipAttack_StandNormal(GM_CTX) {
    I2_FN(0x80049050u);
    R(5) = LIS(PY_MDL_HIO);
    R(4) = 20;
    R(0) = 4;
    R(5) = PY_MDL_HIO;
    LFS(3, F_ZERO);
    NV_R(31, R(3));
    gm_set_u32(R(3) + PL_SUBSTATE_TIMER, R(4));
    R(4) = 18;
    R(6) = gm_u32(R(3) + PL_MDL_MNG);
    gm_set_u32(R(3) + PL_SUBSTATE, R(0));
    R(3) = gm_u32(R(6) + 4);
    LFS(1, (PY_MDL_HIO + 260));
    R(12) = gm_u32(R(3));
    LFS(2, (PY_MDL_HIO + 264));
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x800490A4u);
    R(3) = R(31);
    R(4) = STATUS_HIP_ATTACK_STAND_UP;
    BL(0x800490B0u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_HIP_ATTACK_FALL;
    BL(0x800490BCu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_CAN_SPIN;
    BL(0x800490C8u, hle_setFlag__10daPlBase_cFi);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_GET_GRAVITY_DATA);
    ctx->ctr = R(12);
    ICALL(0x800490DCu);
    LFS(2, R(3));
    LFS(1, F_MINUS_SIX);
    LFS(0, F_ZERO);
    STFS(R(31) + AC_ACCEL_Y, 2);
    STFS(R(31) + AC_MAX_FALL_SPEED, 1);
    STFS(R(31) + AC_SPEED_Y, 0);
}

/* 0x80049180: void daPlBase_c::setHipAttack_ToStoop() (the name by its place in NSMBW-Decomp's source) */
static void pb_setHipAttack_ToStoop(GM_CTX) {
    I2_FN(0x80049180u);
    R(5) = LIS(PY_MDL_HIO);
    LFS(3, F_ZERO);
    R(0) = 6;
    R(5) = PY_MDL_HIO;
    NV_R(31, R(3));
    gm_set_u32(R(3) + PL_SUBSTATE, R(0));
    R(4) = gm_u32(R(3) + PL_MDL_MNG);
    LFS(1, (PY_MDL_HIO + 272));
    R(3) = gm_u32(R(4) + 4);
    R(4) = 19;
    LFS(2, (PY_MDL_HIO + 276));
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x800491CCu);
    R(3) = R(31);
    R(4) = STATUS_HIP_ATTACK_STAND_UP;
    BL(0x800491D8u, hle_clearFlag__10daPlBase_cFi);
}

/* 0x80049270: void daPlBase_c::HipAction_AttackFall() - (gm_d_player_conv.c) */
static void pb_HipAction_AttackFall(GM_CTX) {
    I2_FN(0x80049270u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80049288u, hle_fn_80048D70);
    R(0) = gm_u32(R(31) + PL_SUBSTATE_TIMER);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)
        || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1),
            R(0) = R(0) & 0x1u,
            CR0(ctx, R(0)),
            !CR_BIT(ctx, 2))) {
        R(3) = R(31);
        R(4) = STATUS_7F;
        BL(0x800492ACu, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(31);
        R(4) = STATUS_7A;
        BL(0x800492B8u, hle_clearFlag__10daPlBase_cFi);
    }
    R(3) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + PL_KEY;
        BL(0x800493A4u, hle_fn_8005E500);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = STATUS_C4;
            BL(0x800493B8u, hle_clearFlag__10daPlBase_cFi);
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + VT_SET_HIP_ATTACK_EFFECT);
        ctx->ctr = R(12);
        ICALL(0x800493CCu);
        R(0) = gm_u32(R(31) + PL_POWERUP);
        R(3) = 0;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        if (CR_BIT(ctx, 2)) {
            R(3) = 2;
        }
        R(4) = gm_u8(R(31) + AC_PLAYER_NO);
        BL(0x800493E8u, hle_setHipAttackQuake__9daPyMng_cFiUc);
        R(3) = R(31);
        R(4) = STATUS_HIP_ATTACK_LAND;
        BL(0x800493F4u, hle_setFlag__10daPlBase_cFi);
        R(3) = R(31);
        R(4) = STATUS_91;
        BL(0x80049400u, hle_clearFlag__10daPlBase_cFi);
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS2);
        R(0) = R(0) & 0x100u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80049438u, hle_fn_8004B1C0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, F_ZERO);
                R(0) = 3;
                STFS(R(31) + AC_MAX_SPEED_F, 0);
                STFS(R(31) + AC_SPEED_F, 0);
                STFS(R(31) + AC_SPEED_Y, 0);
                STFS(R(31) + AC_ACCEL_Y, 0);
                gm_set_u32(R(31) + PL_SUBSTATE, R(0));
                return;
            }
            R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
            R(0) = R(0) & 0x8000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31) + AC_BC;
                BL(0x80049454u, hle_getSakaType__5dBc_cFv);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
                if (CR_BIT(ctx, 0)) {
                    R(3) = R(31);
                    BL(0x80049474u, hle_fn_8004B460);
                    LFS(0, F_HALF);
                    FS(0, F(0) * F(1));
                    STFS(R(31) + AC_SPEED_F, 0);
                } else {
                    R(3) = R(31);
                    BL(0x80049464u, hle_fn_8004B460);
                    STFS(R(31) + AC_SPEED_F, 1);
                }
            }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + VT_SET_SLIP_ACTION);
            ctx->ctr = R(12);
            ICALL(0x80049494u);
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = LIS(SID_KANI);
        R(3) = R(31);
        R(5) = 2;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        R(4) = SID_KANI;
        ctx->ctr = R(12);
        ICALL(0x8004942Cu);
        return;
    }
    R(0) = R(3) & 0x4000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_MINUS_SIX);
        STFS(R(31) + AC_MAX_FALL_SPEED, 0);
    } else {
        LFS(0, F_NEG_3);
        STFS(R(31) + AC_MAX_FALL_SPEED, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_GET_GRAVITY_DATA);
    ctx->ctr = R(12);
    ICALL(0x800492F4u);
    LFS(0, R(3));
    R(3) = R(31) + PL_KEY;
    STFS(R(31) + AC_ACCEL_Y, 0);
    R(4) = sp + 8;
    BL(0x80049308u, hle_fn_8005E7A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(sp + 8);
        R(3) = DIR_SPEED;
        LFS(1, F_0_3);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(3) + R(0));
        FS(0, F(1) * F(0));
        STFS(R(31) + AC_MAX_SPEED_F, 0);
    }
    R(3) = R(31) + PL_KEY;
    BL(0x80049334u, hle_fn_8005E500);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!(CR_BIT(ctx, 2)
         || (LFS(1, R(31) + AC_SPEED_Y),
             LFS(0, F_ZERO),
             cr_fcmp(ctx, 0, F(1), F(0)),
             !CR_BIT(ctx, 0)))) {
        R(3) = R(31);
        BL(0x80049354u, hle_fn_80048E10);
    }
    R(3) = R(31);
    R(4) = STATUS_PRESS_ATTACH;
    BL(0x80049360u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31) + PL_KEY;
    BL(0x80049370u, hle_fn_8005E4F0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = LIS(SID_FALL);
    R(3) = R(31);
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    R(4) = SID_FALL;
    ctx->ctr = R(12);
    ICALL(0x80049398u);
}

/* 0x80049540: void daPlBase_c::HipAction_StandNormal() - (gm_d_player_conv.c) */
static void pb_HipAction_StandNormal(GM_CTX) {
    I2_FN(0x80049540u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + PL_MDL_MNG);
    R(3) = gm_u32(R(4) + 4);
    R(0) = gm_u32(R(3) + 340);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(4) + 4);
        R(5) = LIS(PY_MDL_HIO);
        R(5) = PY_MDL_HIO;
        LFS(3, F_ZERO);
        R(12) = gm_u32(R(3));
        R(4) = 18;
        LFS(1, (PY_MDL_HIO + 260));
        R(12) = gm_u32(R(12) + 92);
        LFS(2, (PY_MDL_HIO + 264));
        ctx->ctr = R(12);
        ICALL(0x80049594u);
    }
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + PL_KEY;
        BL(0x800496ACu, hle_fn_8005E830);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        BL(0x800496BCu, hle_fn_80048FA0);
        return;
    }
    R(3) = gm_u32(R(31) + PL_MDL_MNG);
    R(3) = gm_u32(R(3) + 4);
    R(3) = R(3) + 40;
    BL(0x800495B0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80049660u, hle_fn_8004B1C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + VT_TURN_ANGLE);
            ctx->ctr = R(12);
            ICALL(0x800496A0u);
            return;
        }
        R(3) = R(31);
        BL(0x80049670u, hle_fn_8004B460);
        STFS(R(31) + AC_SPEED_F, 1);
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + VT_SET_SLIP_ACTION);
        ctx->ctr = R(12);
        ICALL(0x80049688u);
        return;
    }
    R(3) = R(31) + PL_KEY;
    BL(0x800495C0u, hle_fn_8005E500);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x800495E8u, hle_fn_80048E10);
        R(0) = gm_u32(R(31) + PL_WAS_STAFF_CREDIT_GROUND_HIP_ATTACK);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS2);
            R(0) = R(0) & 0x400000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 15;
                gm_set_u32(R(31) + PL_SUBSTATE_TIMER, R(0));
            }
            R(0) = gm_u8(DSCSTAGE_C_M_ISSTAFFCRED);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!((CR_BIT(ctx, 2)
                  || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1),
                      R(0) = R(0) & 0x1u,
                      CR0(ctx, R(0)),
                      CR_BIT(ctx, 2)))
                 || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS2),
                     R(0) = R(0) & 0x2u,
                     CR0(ctx, R(0)),
                     !CR_BIT(ctx, 2)))) {
                R(0) = 1;
                gm_set_u32(R(31) + PL_WAS_STAFF_CREDIT_GROUND_HIP_ATTACK, R(0));
            }
        }
        R(0) = gm_u32(R(31) + PL_SUBSTATE_TIMER);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        R(4) = STATUS_HIP_ATTACK;
        BL(0x8004964Cu, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(31);
        BL(0x80049654u, hle_fn_80049180);
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_HIP_ATTACK;
    BL(0x800495D4u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    BL(0x800495DCu, hle_fn_80049110);
}

/* 0x80049760: void daPlBase_c::HipAction_ToStoop() (the name by its place in NSMBW-Decomp's source) */
static void pb_HipAction_ToStoop(GM_CTX) {
    I2_FN(0x80049760u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + PL_MDL_MNG);
    R(3) = gm_u32(R(4) + 4);
    R(3) = R(3) + 40;
    BL(0x80049784u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + VT_TURN_ANGLE);
        ctx->ctr = R(12);
        ICALL(0x800497C4u);
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = LIS(SID_CROUCH);
    R(3) = R(31);
    R(5) = 1;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    R(4) = SID_CROUCH;
    ctx->ctr = R(12);
    ICALL(0x800497ACu);
}

/* 0x80049880: void daPlBase_c::finalizeState_HipAttack() (the vtable's slot 193) - (gm_d_player_conv.c) */
static void pb_finalizeState_HipAttack(GM_CTX) {
    I2_FN(0x80049880u);
    LFS(0, F_MAX_FALL);
    R(4) = STATUS_HIP_ATTACK_FALL;
    NV_R(31, R(3));
    STFS(R(3) + AC_MAX_FALL_SPEED, 0);
    BL(0x800498A4u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_A8;
    BL(0x800498B0u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_AA;
    BL(0x800498BCu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_C4;
    BL(0x800498C8u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_PRESS_ATTACH;
    BL(0x800498D4u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_HIP_ATTACK_LAND;
    BL(0x800498E0u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_HIP_ATTACK_STAND_UP;
    BL(0x800498ECu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_CAN_SPIN;
    BL(0x800498F8u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_HIP_ATTACK;
    BL(0x80049904u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_7F;
    BL(0x80049910u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_7A;
    BL(0x8004991Cu, hle_clearFlag__10daPlBase_cFi);
    R(0) = 0;
    gm_set_u32(R(31) + PL_WAS_STAFF_CREDIT_GROUND_HIP_ATTACK, R(0));
}

/* 0x80049940: void daPlBase_c::executeState_HipAttack() (the vtable's slot 192) - (gm_d_player_conv.c) */
static void pb_executeState_HipAttack(GM_CTX) {
    I2_FN(0x80049940u);
    R(4) = STATUS_HIP_ATTACK_LAND;
    NV_R(31, R(3));
    BL(0x8004995Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_HIP_ATTACK_FALL;
    BL(0x80049968u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80049978u, hle_fn_80053700);
    }
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x10000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = STATUS_AA;
        BL(0x80049990u, hle_clearFlag__10daPlBase_cFi);
    }
    R(0) = gm_u32(R(31) + PL_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (CR_BIT(ctx, 0)
        || (R(3) = R(31),
            BL(0x800499A4u, hle_fn_80057AD0),
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
            CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(31) + PL_SUBSTATE);
        R(4) = LIS(PB_DATA_80307C54);
        R(4) = PB_DATA_80307C54;
        R(3) = R(31);
        R(0) = (uint32_t)((int32_t)R(0) * 12);
        R(12) = R(4) + R(0);
        BL(0x800499C8u, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
        R(3) = R(31);
        R(4) = STATUS_PRESS_ATTACH;
        BL(0x800499D8u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        R(4) = STATUS_PRESS_ATTACH;
        BL(0x800499ECu, hle_clearFlag__10daPlBase_cFi);
        LFS(1, R(31) + PL_PRESS_ATTACH_POS_X);
        LFS(0, R(31) + PL_PRESS_ATTACH_POS_Y);
        STFS(R(31) + AC_POS_X, 1);
        STFS(R(31) + AC_POS_Y, 0);
        return;
    }
}

/* 0x80049A10: void daPlBase_c::initializeState_Swim() (the vtable's slot 194) */
static void pb_initializeState_Swim(GM_CTX) {
}

/* 0x80049A20: void daPlBase_c::finalizeState_Swim() (the vtable's slot 196) */
static void pb_finalizeState_Swim(GM_CTX) {
}

/* 0x80049A30: void daPlBase_c::executeState_Swim() (the vtable's slot 195) */
static void pb_executeState_Swim(GM_CTX) {
}

/* 0x80049A40: bool daPlBase_c::setJumpDaiRide() (the name by its place in NSMBW-Decomp's source) */
static void pb_setJumpDaiRide(GM_CTX) {
    I2_FN(0x80049A40u);
    R(4) = STATUS_45;
    NV_R(31, R(3));
    BL(0x80049A5Cu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)
        || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1),
            R(0) = R(0) & 0x2u,
            CR0(ctx, R(0)),
            !CR_BIT(ctx, 2))) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = LIS(SID_JUMPDAI);
    R(3) = R(31);
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    R(4) = SID_JUMPDAI;
    ctx->ctr = R(12);
    ICALL(0x80049A98u);
    R(3) = 1;
}

/* 0x80049AB0: void daPlBase_c::initializeState_JumpDai() (the vtable's slot 197) */
static void pb_initializeState_JumpDai(GM_CTX) {
    I2_FN(0x80049AB0u);
    R(4) = STATUS_SPRING_JUMP;
    NV_R(31, R(3));
    BL(0x80049ACCu, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_86;
    BL(0x80049AD8u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_BIG_JUMP;
    BL(0x80049AE4u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31) + PL_KEY;
    R(4) = 0;
    BL(0x80049AF0u, hle_setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags);
    LFS(3, F_ZERO);
    STFS(R(31) + AC_SPEED_Y, 3);
    R(4) = gm_u32(R(31) + PL_MDL_MNG);
    STFS(R(31) + AC_SPEED_F, 3);
    R(3) = gm_u32(R(4) + 4);
    R(0) = gm_u32(R(3) + 340);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 20);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(4) + 4);
        R(5) = LIS(PY_MDL_HIO);
        R(5) = PY_MDL_HIO;
        R(4) = 7;
        R(12) = gm_u32(R(3));
        LFS(1, (PY_MDL_HIO + 128));
        R(12) = gm_u32(R(12) + 92);
        LFS(2, (PY_MDL_HIO + 132));
        ctx->ctr = R(12);
        ICALL(0x80049B44u);
        return;
    }
    R(0) = 1;
    gm_set_u32(R(31) + PL_SUBSTATE, R(0));
}

/* 0x80049B60: void daPlBase_c::finalizeState_JumpDai() (the vtable's slot 199) */
static void pb_finalizeState_JumpDai(GM_CTX) {
    I2_FN(0x80049B60u);
    R(4) = STATUS_BIG_JUMP;
    NV_R(31, R(3));
    BL(0x80049B7Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_SPRING_JUMP;
    BL(0x80049B88u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31) + PL_KEY;
    R(4) = 0;
    BL(0x80049B94u, hle_fn_8005E460);
}

/* 0x80049BB0: void daPlBase_c::executeState_JumpDai() (the vtable's slot 198) */
static void pb_executeState_JumpDai(GM_CTX) {
    I2_FN(0x80049BB0u);
    R(4) = STATUS_86;
    NV_R(31, R(3));
    BL(0x80049BCCu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + VT_TURN_ANGLE);
        ctx->ctr = R(12);
        ICALL(0x80049C0Cu);
        R(0) = gm_u32(R(31) + PL_SUBSTATE);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = gm_u32(R(31) + PL_MDL_MNG);
        R(3) = gm_u32(R(3) + 4);
        R(3) = R(3) + 40;
        BL(0x80049C28u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 1;
        R(12) = gm_u32(R(12) + VT_SET_WAIT_ACTION_ANM);
        ctx->ctr = R(12);
        ICALL(0x80049C48u);
        R(0) = 1;
        gm_set_u32(R(31) + PL_SUBSTATE, R(0));
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = LIS(SID_FALL);
    R(3) = R(31);
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    R(4) = SID_FALL;
    ctx->ctr = R(12);
    ICALL(0x80049BF4u);
}

/* 0x80049C70: bool daPlBase_c::setPlayerJumpDai(daPlBase_c *other) - (gm_d_player_conv.c) */
static void pb_setPlayerJumpDai(GM_CTX) {
    I2_FN(0x80049C70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + PL_RIDE_ACTOR_ID);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 960);
    ctx->ctr = R(12);
    ICALL(0x80049CB4u);
    LFS(1, R(3) + 4);
    R(3) = R(30) + AC_BC;
    LFS(0, F_FOUR);
    R(4) = sp + 12;
    LFS(3, R(30) + AC_POS_Z);
    R(5) = sp + 8;
    LFS(2, R(30) + AC_POS_X);
    FS(31, F(1) - F(0));
    STFS(sp + 12, 2);
    STFS(sp + 16, 31);
    STFS(sp + 20, 3);
    BL(0x80049CE4u, hle_checkRoofPlayer__5dBc_cFPC7mVec3_cPf);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)
        || (LFS(0, R(30) + PL_MODEL_HEIGHT),
            LFS(1, sp + 8),
            FS(0, F(31) + F(0)),
            cr_fcmp(ctx, 0, F(1), F(0)),
            !CR_BIT(ctx, 0))) {
        R(0) = gm_u32(R(31));
        R(4) = LIS(SID_PLAYERJUMPDAI);
        gm_set_u32(R(30) + PL_RIDE_ACTOR_ID, R(0));
        R(3) = R(30);
        R(4) = SID_PLAYERJUMPDAI;
        R(5) = 0;
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        ctx->ctr = R(12);
        ICALL(0x80049D30u);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80049D60: const mVec3_c *daPlBase_c::getHeadTopPosP() (the vtable's slot 238) */
static void pb_getHeadTopPosP(GM_CTX) {
    R(3) = 0;
}

/* 0x80049E10: void daPlBase_c::initializeState_PlayerJumpDai() (the vtable's slot 200) -
 * (gm_d_player_conv.c) */
static void pb_initializeState_PlayerJumpDai(GM_CTX) {
    I2_FN(0x80049E10u);
    gptr sp = gm_frame_sp;
    R(4) = STATUS_PLAYER_JUMP;
    NV_R(30, R(3));
    BL(0x80049E30u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(30);
    R(4) = STATUS_BIG_JUMP;
    BL(0x80049E3Cu, hle_setFlag__10daPlBase_cFi);
    R(3) = gm_u32(R(30) + PL_RIDE_ACTOR_ID);
    BL(0x80049E44u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 268);
        ctx->ctr = R(12);
        ICALL(0x80049E60u);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 5;
        BL(0x80049E70u, hle_fn_800541E0);
        LFS(3, R(30) + AC_POS_Z);
        LFS(0, R(31) + 180);
        LFS(2, R(30) + AC_POS_Y);
        FS(3, F(3) - F(0));
        LFS(1, R(31) + 176);
        LFS(0, R(31) + 172);
        FS(2, F(2) - F(1));
        LFS(1, R(30) + AC_POS_X);
        STFS(sp + 16, 3);
        FS(0, F(1) - F(0));
        STFS(sp + 12, 2);
        STFS(sp + 8, 0);
        STFS(R(30) + PL_JUMP_DAI_OFFSET_X, 0);
        STFS(R(30) + PL_JUMP_DAI_OFFSET_Y, 2);
        STFS(R(30) + PL_JUMP_DAI_OFFSET_Z, 3);
    }
    LFS(0, R(30) + AC_SPEED_F);
    LFS(3, F_ZERO);
    STFS(R(30) + PL_JUMP_DAI_SPEED_F, 0);
    R(4) = gm_u32(R(30) + PL_MDL_MNG);
    STFS(R(30) + AC_SPEED_F, 3);
    STFS(R(30) + AC_SPEED_Y, 3);
    R(3) = gm_u32(R(4) + 4);
    R(0) = gm_u32(R(3) + 340);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 20);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(4) + 4);
        R(5) = LIS(PY_MDL_HIO);
        R(5) = PY_MDL_HIO;
        R(4) = 7;
        R(12) = gm_u32(R(3));
        LFS(1, (PY_MDL_HIO + 128));
        R(12) = gm_u32(R(12) + 92);
        LFS(2, (PY_MDL_HIO + 132));
        ctx->ctr = R(12);
        ICALL(0x80049EFCu);
    }
    R(3) = R(30) + PL_KEY;
    R(4) = 5;
    BL(0x80049F08u, hle_fn_8005E8B0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(30) + PL_SUBSTATE, R(0));
        R(0) = 0;
        gm_set_u32(R(30) + PL_SUBSTATE_VALUE, R(0));
        return;
    }
    R(0) = 1;
    gm_set_u32(R(30) + PL_SUBSTATE, R(0));
    R(0) = 0;
    gm_set_u32(R(30) + PL_SUBSTATE_VALUE, R(0));
}

/* 0x80049FA0: void daPlBase_c::executeState_PlayerJumpDai() (the vtable's slot 201) - (gm_d_player_conv.c) */
static void pb_executeState_PlayerJumpDai(GM_CTX) {
    I2_FN(0x80049FA0u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + PL_RIDE_ACTOR_ID);
    BL(0x80049FC8u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = R(31);
            R(5) = 5;
            BL(0x8004A040u, hle_fn_800541E0);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + VT_TURN_ANGLE);
            ctx->ctr = R(12);
            ICALL(0x8004A054u);
            R(3) = gm_u32(R(30) + PL_MDL_MNG);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 340);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
            if (!(!CR_BIT(ctx, 2)
                 || (R(3) = R(3) + 40,
                     BL(0x8004A070u, hle_isAnimationDone__Q23m3d6fanm_cFv),
                     cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                     CR_BIT(ctx, 2)))) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = 1;
                R(12) = gm_u32(R(12) + VT_SET_WAIT_ACTION_ANM);
                ctx->ctr = R(12);
                ICALL(0x8004A090u);
            }
            R(0) = gm_u32(R(30) + PL_SUBSTATE);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + PL_SUBSTATE_VALUE);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                if (!CR_BIT(ctx, 0)) {
                    R(3) = R(30);
                    BL(0x8004A0D8u, hle_fn_80056BD0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(30) + PL_KEY;
                        BL(0x8004A114u, hle_fn_8005E740);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(12) = gm_u32(R(30) + FB_VTABLE);
                            R(3) = R(30);
                            LFS(1, F_4_628);
                            R(4) = 1;
                            R(12) = gm_u32(R(12) + VT_SET_JUMP);
                            R(5) = 2;
                            LFS(2, R(30) + PL_JUMP_DAI_SPEED_F);
                            R(6) = 0;
                            ctx->ctr = R(12);
                            ICALL(0x8004A170u);
                            return;
                        }
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(3) = R(30);
                        LFS(1, F_3_828);
                        R(4) = 1;
                        R(12) = gm_u32(R(12) + VT_SET_JUMP);
                        R(5) = 0;
                        LFS(2, R(30) + PL_JUMP_DAI_SPEED_F);
                        R(6) = 2;
                        ctx->ctr = R(12);
                        ICALL(0x8004A144u);
                        return;
                    }
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    LFS(1, F_3_278);
                    R(4) = 1;
                    R(12) = gm_u32(R(12) + VT_SET_JUMP);
                    R(5) = 0;
                    LFS(2, R(30) + PL_JUMP_DAI_SPEED_F);
                    R(6) = 0;
                    ctx->ctr = R(12);
                    ICALL(0x8004A108u);
                    return;
                }
                R(3) = R(30) + PL_KEY;
                BL(0x8004A0BCu, hle_fn_8005E6F0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u32(R(30) + PL_SUBSTATE, R(0));
                }
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(30) + PL_SUBSTATE_VALUE);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                    if (CR_BIT(ctx, 1)) {
                        LFS(31, F_4_428);
                        R(3) = R(30);
                        BL(0x8004A18Cu, hle_fn_80056BD0);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (!CR_BIT(ctx, 2)) {
                            LFS(31, F_3_828);
                        }
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        FU(1) = FU(31);
                        R(3) = R(30);
                        R(4) = 1;
                        R(12) = gm_u32(R(12) + VT_SET_JUMP);
                        R(5) = 1;
                        LFS(2, F_ZERO);
                        R(6) = 2;
                        ctx->ctr = R(12);
                        ICALL(0x8004A1C0u);
                        return;
                    }
                }
            }
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = gm_u32(R(30) + PL_SUBSTATE_VALUE);
            R(5) = 5;
            R(12) = gm_u32(R(12) + 272);
            ctx->ctr = R(12);
            ICALL(0x8004A1E0u);
            R(3) = gm_u32(R(30) + PL_SUBSTATE_VALUE);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + PL_SUBSTATE_VALUE, R(0));
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = LIS(SID_FALL);
        R(3) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        R(4) = SID_FALL;
        ctx->ctr = R(12);
        ICALL(0x8004A024u);
        R(0) = 30;
        gm_set_u32(R(30) + PL_JUMP_DAI_FALL_TIMER, R(0));
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = LIS(SID_FALL);
    R(3) = R(30);
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    R(4) = SID_FALL;
    ctx->ctr = R(12);
    ICALL(0x80049FF4u);
}

/* 0x8004A210: bool daPlBase_c::setFunsui() (the name by its place in NSMBW-Decomp's source) */
static void pb_setFunsui(GM_CTX) {
    I2_FN(0x8004A210u);
    NV_R(30, R(3));
    BL(0x8004A22Cu, hle_fn_8004DD00);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + PL_STATE_MGR);
        R(3) = R(30) + PL_STATE_MGR;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ICALL(0x8004A250u);
        R(12) = gm_u32(R(3));
        NV_R(31, LIS(SID_FUNSUI));
        R(4) = SID_FUNSUI;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ICALL(0x8004A268u);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = SID_FUNSUI;
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        ctx->ctr = R(12);
        ICALL(0x8004A28Cu);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x8004A2C0: bool daPlBase_c::updateFunsuiPos(float x, float y) (the name by its place in NSMBW-Decomp's
 * source) */
static void pb_updateFunsuiPos(GM_CTX) {
    I2_FN(0x8004A2C0u);
    FU(31) = FU(2);
    FU(30) = FU(1);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + PL_STATE_MGR);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + PL_STATE_MGR;
    ICALL(0x8004A2F8u);
    R(12) = gm_u32(R(3));
    R(4) = LIS(SID_FUNSUI);
    R(4) = SID_FUNSUI;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ICALL(0x8004A310u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    STFS(R(31) + AC_POS_X, 30);
    R(3) = 1;
    STFS(R(31) + AC_POS_Y, 31);
}

/* 0x8004A350: bool daPlBase_c::releaseFunsui(float f) (the name by its place in NSMBW-Decomp's source) */
static void pb_releaseFunsui(GM_CTX) {
    I2_FN(0x8004A350u);
    FU(31) = FU(1);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + PL_STATE_MGR);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + PL_STATE_MGR;
    ICALL(0x8004A380u);
    R(12) = gm_u32(R(3));
    R(4) = LIS(SID_FUNSUI);
    R(4) = SID_FUNSUI;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ICALL(0x8004A398u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(0) = 1;
    STFS(R(31) + AC_SPEED_Y, 31);
    R(3) = R(31) + PL_KEY;
    R(4) = 4;
    gm_set_u32(R(31) + PL_SUBSTATE, R(0));
    BL(0x8004A3B8u, hle_setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags);
    R(3) = R(31);
    R(4) = STATUS_7F;
    BL(0x8004A3C4u, hle_clearFlag__10daPlBase_cFi);
    R(3) = 1;
}

/* 0x8004A3E0: void daPlBase_c::releaseFunsuiAction() (the vtable's slot 232) */
static void pb_releaseFunsuiAction(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = LIS(SID_FALL);
    R(4) = SID_FALL;
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x8004A400: void daPlBase_c::initializeState_Funsui() (the vtable's slot 203) */
static void pb_initializeState_Funsui(GM_CTX) {
    I2_FN(0x8004A400u);
    R(4) = STATUS_7F;
    NV_R(31, R(3));
    BL(0x8004A41Cu, hle_setFlag__10daPlBase_cFi);
    LFS(1, R(31) + AC_SPEED_F);
    R(0) = 0;
    LFS(0, F_0_7);
    R(5) = LIS(PY_MDL_HIO);
    LFS(3, F_ZERO);
    R(5) = PY_MDL_HIO;
    FS(0, F(1) * F(0));
    STFS(R(31) + AC_ACCEL_Y, 3);
    R(3) = gm_u32(R(31) + PL_MDL_MNG);
    R(4) = 138;
    STFS(R(31) + AC_SPEED_F, 0);
    STFS(R(31) + AC_SPEED_Y, 3);
    gm_set_u32(R(31) + PL_SUBSTATE, R(0));
    R(3) = gm_u32(R(3) + 4);
    LFS(1, (PY_MDL_HIO + 1700));
    R(12) = gm_u32(R(3));
    LFS(2, (PY_MDL_HIO + 1704));
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x8004A46Cu);
    R(0) = gm_u8(R(31) + AC_PLAYER_NO);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(4) = 50;
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_START_PLAYER_VOICE);
    ctx->ctr = R(12);
    ICALL(0x8004A494u);
    R(0) = gm_u8(R(31) + AC_PLAYER_NO);
    R(5) = 7;
    R(3) = gm_u32(QUAKE_P);
    R(6) = 0;
    R(4) = (uint32_t)(int8_t)R(0);
    R(7) = 0;
    BL(0x8004A4B0u, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
    R(0) = 8;
    gm_set_u32(R(31) + PL_SUBSTATE_TIMER, R(0));
}

/* 0x8004A4D0: void daPlBase_c::finalizeState_Funsui() (the vtable's slot 205) */
static void pb_finalizeState_Funsui(GM_CTX) {
    I2_FN(0x8004A4D0u);
    R(4) = STATUS_7F;
    NV_R(31, R(3));
    BL(0x8004A4ECu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31) + PL_KEY;
    R(4) = 4;
    BL(0x8004A4F8u, hle_fn_8005E460);
}

/* 0x8004A510: void daPlBase_c::executeState_Funsui() (the vtable's slot 204) */
static void pb_executeState_Funsui(GM_CTX) {
    I2_FN(0x8004A510u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + AC_PLAYER_NO);
    R(3) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(3));
    if (!(CR_BIT(ctx, 0)
         || (R(5) = LIS(STR_WM_MR_SPRISESMOKE),
             R(4) = R(31) + PL_SMOKE_EFFECT,
             R(7) = R(31) + AC_POS_X,
             R(6) = 0,
             R(5) = STR_WM_MR_SPRISESMOKE,
             R(8) = 0,
             R(9) = 0,
             BL(0x8004A550u, hle_createPlayerEffect__3dEfFiPQ23mEf13levelEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c),
             R(0) = gm_u32(R(31) + PL_SUBSTATE_TIMER),
             cr_cmp_s(ctx, 0, (int32_t)R(0), 0),
             !CR_BIT(ctx, 2)))) {
        R(0) = 8;
        gm_set_u32(R(31) + PL_SUBSTATE_TIMER, R(0));
        R(0) = gm_u8(R(31) + AC_PLAYER_NO);
        R(5) = 8;
        R(3) = gm_u32(QUAKE_P);
        R(6) = 0;
        R(4) = (uint32_t)(int8_t)R(0);
        R(7) = 0;
        BL(0x8004A580u, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_TURN_ANGLE);
    ctx->ctr = R(12);
    ICALL(0x8004A594u);
    R(0) = gm_u32(R(31) + PL_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x8004A5A8u, hle_fn_8004C480);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + VT_MAX_FALL_SPEED_SET);
        ctx->ctr = R(12);
        ICALL(0x8004A5BCu);
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_ZERO);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)
            || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1),
                R(0) = R(0) & 0x2u,
                CR0(ctx, R(0)),
                !CR_BIT(ctx, 2))) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + VT_RELEASE_FUNSUI_ACTION);
            ctx->ctr = R(12);
            ICALL(0x8004A5F0u);
            return;
        }
    }
    R(3) = R(31) + PL_KEY;
    R(4) = sp + 8;
    BL(0x8004A600u, hle_fn_8005E7A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_ZERO);
        STFS(R(31) + AC_MAX_SPEED_F, 0);
    } else {
        R(0) = gm_u32(sp + 8);
        R(3) = DIR_SPEED;
        LFS(1, F_0_35);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(3) + R(0));
        FS(0, F(1) * F(0));
        STFS(R(31) + AC_MAX_SPEED_F, 0);
    }
    LFS(1, R(31) + AC_SPEED_F);
    LFS(0, F_0_35);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        LFS(0, F_0_04);
        STFS(R(31) + AC_ACCEL_F, 0);
        return;
    }
    LFS(0, F_0_1_2);
    STFS(R(31) + AC_ACCEL_F, 0);
}

/* 0x8004A670: void daPlBase_c::initializeState_Kani() (the vtable's slot 206) */
static void pb_initializeState_Kani(GM_CTX) {
}

/* 0x8004A680: void daPlBase_c::finalizeState_Kani() (the vtable's slot 208) */
static void pb_finalizeState_Kani(GM_CTX) {
}

/* 0x8004A690: void daPlBase_c::executeState_Kani() (the vtable's slot 207) */
static void pb_executeState_Kani(GM_CTX) {
}

/* 0x8004A6A0: bool daPlBase_c::setCloudOn(dActor_c *cloudActor) - (gm_d_player_conv.c) */
static void pb_setCloudOn(GM_CTX) {
    I2_FN(0x8004A6A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(4) = STATUS_7E;
    BL(0x8004A6D0u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(30);
    R(4) = STATUS_VINE;
    BL(0x8004A6E4u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + VT_GET_CLOUD_OFFSET_Y);
        ctx->ctr = R(12);
        ICALL(0x8004A708u);
        LFS(2, R(31) + 176);
        LFS(0, R(30) + AC_POS_Y);
        FS(1, F(2) + F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if ((!CR_BIT(ctx, 2)
             || (LFS(1, R(30) + AC_SPEED_Y),
                 LFS(0, F_ZERO),
                 cr_fcmp(ctx, 0, F(1), F(0)),
                 !CR_BIT(ctx, 0)))
            || (R(0) = gm_u32(R(30) + PL_RIDE_ACTOR_ID),
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0),
                !CR_BIT(ctx, 2))) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(31));
        R(4) = LIS(SID_CLOUD);
        gm_set_u32(R(30) + PL_RIDE_ACTOR_ID, R(0));
        R(3) = R(30);
        R(4) = SID_CLOUD;
        R(5) = 0;
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        ctx->ctr = R(12);
        ICALL(0x8004A764u);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x8004A790: void daPlBase_c::cancelCloudOn() - (gm_d_player_conv.c) */
static void pb_cancelCloudOn(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + PL_RIDE_ACTOR_ID, R(0));
}

/* 0x8004A7A0: float daPlBase_c::getCloudOffsetY() (the vtable's slot 233) */
static void pb_getCloudOffsetY(GM_CTX) {
    LFS(1, F_ZERO);
}

/* 0x8004A7B0: mVec3_c daPlBase_c::getCloudPos() - (gm_d_player_conv.c) */
static void pb_getCloudPos(GM_CTX) {
    I2_FN(0x8004A7B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    LFS(31, R(4) + 180);
    R(12) = gm_u32(R(12) + 940);
    ctx->ctr = R(12);
    ICALL(0x8004A7ECu);
    LFS(0, R(31) + 176);
    LFS(2, R(31) + 172);
    FS(0, F(0) - F(1));
    STFS(R(30), 2);
    STFS(R(30) + FB_PARAM, 0);
    STFS(R(30) + FB_PROF_NAME, 31);
}

/* 0x8004A830: void daPlBase_c::initializeState_Cloud() (the vtable's slot 209) - (gm_d_player_conv.c) */
static void pb_initializeState_Cloud(GM_CTX) {
    I2_FN(0x8004A830u);
    R(4) = 355;
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x8004A850u, hle_PlayPlayerSound);
    R(3) = R(31);
    R(4) = STATUS_4E;
    BL(0x8004A85Cu, hle_setFlag__10daPlBase_cFi);
    LFS(3, F_ZERO);
    R(5) = LIS(PY_MDL_HIO);
    LFS(0, F_0_1_2);
    R(5) = PY_MDL_HIO;
    STFS(R(31) + AC_ACCEL_Y, 3);
    R(4) = 7;
    R(3) = gm_u32(R(31) + PL_MDL_MNG);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_F, 3);
    STFS(R(31) + AC_MAX_SPEED_F, 3);
    R(3) = gm_u32(R(3) + 4);
    LFS(1, (PY_MDL_HIO + 128));
    R(12) = gm_u32(R(3));
    LFS(2, (PY_MDL_HIO + 132));
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x8004A8A0u);
    R(0) = gm_u8(R(31) + (AC_RC + 48));
    R(0) = R(0) | 0x4u;
    gm_set_u8(R(31) + (AC_RC + 48), R(0));
}

/* 0x8004A8C0: void daPlBase_c::finalizeState_Cloud() (the vtable's slot 211) - (gm_d_player_conv.c) */
static void pb_finalizeState_Cloud(GM_CTX) {
    I2_FN(0x8004A8C0u);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u16(R(3) + AC_ANGLE_X, R(0));
    BL(0x8004A8E0u, hle_fn_8004A790);
    R(3) = R(31);
    R(4) = STATUS_4E;
    BL(0x8004A8ECu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_51;
    BL(0x8004A8F8u, hle_clearFlag__10daPlBase_cFi);
    R(0) = gm_u8(R(31) + (AC_RC + 48));
    R(0) = R(0) & 0xFBu;
    CR0(ctx, R(0));
    gm_set_u8(R(31) + (AC_RC + 48), R(0));
}

/* 0x8004A920: bool daPlBase_c::updateCloudMove() - (gm_d_player_conv.c) */
static void pb_updateCloudMove(GM_CTX) {
    I2_FN(0x8004A920u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + PL_RIDE_ACTOR_ID);
    BL(0x8004A940u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + PL_KEY;
        BL(0x8004A97Cu, hle_fn_8005E6F0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = STATUS_82;
            BL(0x8004A9B8u, hle_setFlag__10daPlBase_cFi);
            LFS(0, R(31) + 172);
            R(3) = R(30);
            STFS(R(30) + AC_POS_X, 0);
            LFS(0, R(31) + 176);
            STFS(R(30) + AC_POS_Y, 0);
            LFS(0, R(31) + 180);
            STFS(R(30) + AC_POS_Z, 0);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + VT_GET_CLOUD_OFFSET_Y);
            ctx->ctr = R(12);
            ICALL(0x8004A9E4u);
            LFS(2, R(30) + AC_POS_Y);
            R(3) = R(30);
            LFS(0, F_ZERO);
            R(4) = STATUS_SPIN;
            FS(1, F(2) + F(1));
            STFS(R(30) + AC_SPEED_Y, 0);
            STFS(R(30) + AC_POS_Y, 1);
            BL(0x8004AA04u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0;
                return;
            }
            R(0) = (uint32_t)gm_s16(R(31) + 256);
            gm_set_u16(R(30) + AC_ANGLE_X, R(0));
            R(0) = (uint32_t)gm_s16(R(31) + 258);
            gm_set_u16(R(30) + AC_ANGLE_ANGLE, R(0));
            R(0) = (uint32_t)gm_s16(R(31) + 260);
            gm_set_u16(R(30) + AC_ANGLE_ANGLE, R(0));
            R(0) = gm_u8(R(31) + 840);
            gm_set_u8(R(30) + AC_DIRECTION, R(0));
            R(3) = 0;
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = LIS(SID_JUMP);
        R(3) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        R(4) = SID_JUMP;
        ctx->ctr = R(12);
        ICALL(0x8004A9A4u);
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = LIS(SID_FALL);
    R(3) = R(30);
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    R(4) = SID_FALL;
    ctx->ctr = R(12);
    ICALL(0x8004A96Cu);
    R(3) = 1;
}

/* 0x8004AA50: void daPlBase_c::executeState_Cloud() (the vtable's slot 210) */
static void pb_executeState_Cloud(GM_CTX) {
}

/* 0x8004AA60: void daPlBase_c::initializeState_AnimePlay() (the vtable's slot 212) - (gm_d_player_conv.c) */
static void pb_initializeState_AnimePlay(GM_CTX) {
    R(0) = gm_u32(R(3) + PL_STATE_ARG);
    gm_set_u32(R(3) + PL_DEMO_ANIME, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) return;
    R(4) = 3;
    hle_setFlag__10daPlBase_cFi(ctx, base); return;
}

/* 0x8004AA80: void daPlBase_c::finalizeState_AnimePlay() (the vtable's slot 214) - (gm_d_player_conv.c) */
static void pb_finalizeState_AnimePlay(GM_CTX) {
    I2_FN(0x8004AA80u);
    R(4) = STATUS_DISABLE_STATE_CHANGE;
    NV_R(31, R(3));
    BL(0x8004AA9Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_24;
    BL(0x8004AAA8u, hle_clearFlag__10daPlBase_cFi);
}

/* 0x8004AAC0: void daPlBase_c::executeState_AnimePlay() (the vtable's slot 213) - (gm_d_player_conv.c) */
static void pb_executeState_AnimePlay(GM_CTX) {
    I2_FN(0x8004AAC0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_GET_GRAVITY_DATA);
    ctx->ctr = R(12);
    ICALL(0x8004AAE4u);
    LFS(0, R(3));
    R(3) = R(31);
    STFS(R(31) + AC_ACCEL_Y, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_MAX_FALL_SPEED_SET);
    ctx->ctr = R(12);
    ICALL(0x8004AB00u);
    R(3) = R(31);
    BL(0x8004AB08u, hle_fn_8004B730);
    R(3) = R(31);
    BL(0x8004AB10u, hle_fn_8004C450);
    R(3) = R(31);
    R(4) = STATUS_DISABLE_STATE_CHANGE;
    BL(0x8004AB1Cu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)
        || (R(12) = gm_u32(R(31) + FB_VTABLE),
            R(3) = R(31),
            R(12) = gm_u32(R(12) + VT_CHECK_WALK_NEXT_ACTION),
            ctx->ctr = R(12),
            ICALL(0x8004AB38u),
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
            CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(31) + PL_DEMO_ANIME);
        R(4) = LIS(PB_RODATA_802EEA78);
        R(4) = PB_RODATA_802EEA78;
        R(3) = R(31);
        R(0) = (uint32_t)((int32_t)R(0) * 12);
        R(12) = R(4) + R(0);
        BL(0x8004AB5Cu, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
        return;
    }
}

/* 0x8004AB80: bool daPlBase_c::checkWalkNextAction() (the vtable's slot 219) */
static void pb_checkWalkNextAction(GM_CTX) {
    R(3) = 0;
}

/* 0x8004AB90: void daPlBase_c::DemoAnmNormal() (the name by its place in NSMBW-Decomp's source) */
static void pb_DemoAnmNormal(GM_CTX) {
    I2_FN(0x8004AB90u);
    R(4) = STATUS_24;
    NV_R(31, R(3));
    BL(0x8004ABACu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + VT_TURN_ANGLE);
        ctx->ctr = R(12);
        ICALL(0x8004ABDCu);
    } else {
        R(3) = R(31);
        R(4) = 0;
        R(5) = 10;
        BL(0x8004ABC4u, hle_fn_800474E0);
    }
    R(3) = gm_u32(R(31) + PL_MDL_MNG);
    R(3) = gm_u32(R(3) + 4);
    R(3) = R(3) + 40;
    BL(0x8004ABECu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    BL(0x8004ABFCu, hle_fn_80051FD0);
}

/* 0x8004AC10: void daPlBase_c::DemoAnmBossSetUp() (the name by its place in NSMBW-Decomp's source) -
 * (gm_d_player_conv.c) */
static void pb_DemoAnmBossSetUp(GM_CTX) {
    I2_FN(0x8004AC10u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = gm_u32(R(3) + PL_MDL_MNG);
    R(5) = LIS(PY_MDL_HIO);
    R(5) = PY_MDL_HIO;
    LFS(3, F_ZERO);
    R(3) = gm_u32(R(3) + 4);
    R(4) = 147;
    LFS(1, (PY_MDL_HIO + 1808));
    R(12) = gm_u32(R(3));
    LFS(2, (PY_MDL_HIO + 1812));
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x8004AC60u);
    R(5) = gm_u32(R(31) + PL_SUBSTATE);
    R(3) = R(31);
    R(4) = STATUS_DISABLE_STATE_CHANGE;
    R(0) = R(5) + 1;
    gm_set_u32(R(31) + PL_SUBSTATE, R(0));
    BL(0x8004AC78u, hle_clearFlag__10daPlBase_cFi);
}

/* 0x8004AC90: void daPlBase_c::DemoAnmBossGlad() (the name by its place in NSMBW-Decomp's source) */
static void pb_DemoAnmBossGlad(GM_CTX) {
    I2_FN(0x8004AC90u);
    R(4) = 0;
    R(5) = 10;
    NV_R(31, R(3));
    BL(0x8004ACB0u, hle_fn_800474E0);
    R(3) = gm_u32(R(31) + PL_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = R(3) + 1;
        R(3) = 15;
        gm_set_u32(R(31) + PL_SUBSTATE_TIMER, R(3));
        gm_set_u32(R(31) + PL_SUBSTATE, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + PL_DEMO_ANIME);
                R(4) = 1;
                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                if (CR_BIT(ctx, 2)) {
                    R(4) = 2;
                }
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + VT_UPDATE_DEMO_KIME_POSE);
                ctx->ctr = R(12);
                ICALL(0x8004AD2Cu);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    return;
                }
                R(3) = gm_u32(R(31) + PL_MDL_MNG);
                R(5) = LIS(PY_MDL_HIO);
                R(5) = PY_MDL_HIO;
                LFS(2, F_5);
                R(3) = gm_u32(R(3) + 4);
                R(4) = 0;
                LFS(1, (PY_MDL_HIO + 44));
                R(12) = gm_u32(R(3));
                LFS(3, F_ZERO);
                R(12) = gm_u32(R(12) + 92);
                ctx->ctr = R(12);
                ICALL(0x8004AD64u);
                R(5) = gm_u32(R(31) + PL_SUBSTATE);
                R(3) = R(31);
                R(4) = STATUS_DISABLE_STATE_CHANGE;
                R(0) = R(5) + 1;
                gm_set_u32(R(31) + PL_SUBSTATE, R(0));
                BL(0x8004AD7Cu, hle_clearFlag__10daPlBase_cFi);
                return;
            }
            return;
        }
    }
    R(0) = gm_u32(R(31) + PL_SUBSTATE_TIMER);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    BL(0x8004ACF4u, hle_fn_80051CB0);
    R(3) = gm_u32(R(31) + PL_SUBSTATE);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + PL_SUBSTATE, R(0));
}

/* 0x8004AD90: void daPlBase_c::DemoAnmBossAttention() */
static void pb_DemoAnmBossAttention(GM_CTX) {
    I2_FN(0x8004AD90u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 16;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + PL_MDL_MNG);
    R(3) = gm_u32(PB_SBSS_80429D50);
    R(5) = gm_u32(R(5) + 4);
    LFS(0, R(5) + 212);
    LFS(1, R(5) + 208);
    LFS(2, R(5) + 204);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x8004ADD0u, hle_search__12dAttention_cF7mVec3_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(3);
        R(3) = sp + 8;
        R(12) = gm_u32(R(4) + 96);
        R(12) = gm_u32(R(12) + 112);
        ctx->ctr = R(12);
        ICALL(0x8004ADF0u);
        LFS(1, sp + 8);
        LFS(0, R(31) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(31) + AC_DIRECTION, R(0));
        } else {
            R(0) = 0;
            gm_set_u8(R(31) + AC_DIRECTION, R(0));
        }
    }
    R(0) = gm_u32(R(31) + PL_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + AC_DIRECTION);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + PL_MDL_MNG);
            R(5) = LIS(PY_MDL_HIO);
            R(5) = PY_MDL_HIO;
            LFS(3, F_ZERO);
            R(3) = gm_u32(R(3) + 4);
            R(4) = 144;
            LFS(1, (PY_MDL_HIO + 1772));
            R(12) = gm_u32(R(3));
            LFS(2, (PY_MDL_HIO + 1776));
            R(12) = gm_u32(R(12) + 92);
            ctx->ctr = R(12);
            ICALL(0x8004AEA4u);
        } else {
            R(3) = gm_u32(R(31) + PL_MDL_MNG);
            R(5) = LIS(PY_MDL_HIO);
            R(5) = PY_MDL_HIO;
            LFS(3, F_ZERO);
            R(3) = gm_u32(R(3) + 4);
            R(4) = 145;
            LFS(1, (PY_MDL_HIO + 1784));
            R(12) = gm_u32(R(3));
            LFS(2, (PY_MDL_HIO + 1788));
            R(12) = gm_u32(R(12) + 92);
            ctx->ctr = R(12);
            ICALL(0x8004AE70u);
        }
        R(3) = gm_u32(R(31) + PL_SUBSTATE);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + PL_SUBSTATE, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = gm_u8(R(31) + AC_DIRECTION);
        R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
        ctx->ctr = R(12);
        ICALL(0x8004AECCu);
        R(0) = R(3);
        R(3) = R(31) + AC_ANGLE_ANGLE;
        R(4) = (uint32_t)(int16_t)R(0);
        R(5) = 2048;
        BL(0x8004AEE0u, hle_fn_8015F340);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(5) = gm_u32(R(31) + PL_SUBSTATE);
        R(3) = R(31);
        R(4) = STATUS_DISABLE_STATE_CHANGE;
        R(0) = R(5) + 1;
        gm_set_u32(R(31) + PL_SUBSTATE, R(0));
        BL(0x8004AF00u, hle_clearFlag__10daPlBase_cFi);
        return;
    }
}

/* 0x8004AF20: void daPlBase_c::DemoAnmBossKeyGet() (the name by its place in NSMBW-Decomp's source) */
static void pb_DemoAnmBossKeyGet(GM_CTX) {
    I2_FN(0x8004AF20u);
    R(4) = 0;
    R(5) = 10;
    NV_R(31, R(3));
    BL(0x8004AF40u, hle_fn_800474E0);
    R(3) = gm_u32(R(31) + PL_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = R(3) + 1;
        R(3) = 15;
        gm_set_u32(R(31) + PL_SUBSTATE_TIMER, R(3));
        gm_set_u32(R(31) + PL_SUBSTATE, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
    }
    R(0) = gm_u32(R(31) + PL_SUBSTATE_TIMER);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = gm_u32(R(31) + PL_MDL_MNG);
    R(5) = LIS(PY_MDL_HIO);
    R(5) = PY_MDL_HIO;
    LFS(3, F_ZERO);
    R(3) = gm_u32(R(3) + 4);
    R(4) = 148;
    LFS(1, (PY_MDL_HIO + 1820));
    R(12) = gm_u32(R(3));
    LFS(2, (PY_MDL_HIO + 1824));
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x8004AFA4u);
    R(3) = R(31);
    R(4) = 1;
    BL(0x8004AFB0u, hle_fn_80051D00);
    R(5) = gm_u32(R(31) + PL_SUBSTATE);
    R(3) = R(31);
    R(4) = STATUS_DISABLE_STATE_CHANGE;
    R(0) = R(5) + 1;
    gm_set_u32(R(31) + PL_SUBSTATE, R(0));
    BL(0x8004AFC8u, hle_clearFlag__10daPlBase_cFi);
}

/* 0x8004AFE0: void daPlBase_c::initializeState_WaitJump() (the vtable's slot 215) - (gm_d_player_conv.c) */
static void pb_initializeState_WaitJump(GM_CTX) {
    I2_FN(0x8004AFE0u);
    R(4) = 5;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_START_QUAKE_SHOCK);
    ctx->ctr = R(12);
    ICALL(0x8004B008u);
    R(3) = R(31);
    R(4) = STATUS_WAIT_JUMP;
    BL(0x8004B014u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31) + PL_KEY;
    R(4) = 4;
    BL(0x8004B020u, hle_setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags);
    LFS(3, F_ZERO);
    R(5) = LIS(PY_MDL_HIO);
    STFS(R(31) + AC_SPEED_F, 3);
    R(5) = PY_MDL_HIO;
    R(3) = gm_u32(R(31) + PL_MDL_MNG);
    R(4) = 0;
    LFS(1, (PY_MDL_HIO + 44));
    R(3) = gm_u32(R(3) + 4);
    LFS(2, (PY_MDL_HIO + 48));
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x8004B054u);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(4) = gm_u8(R(31) + AC_DIRECTION);
    R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
    ctx->ctr = R(12);
    ICALL(0x8004B06Cu);
    gm_set_u16(R(31) + AC_ANGLE_ANGLE, R(3));
}

/* 0x8004B0D0: void daPlBase_c::executeState_WaitJump() (the vtable's slot 216) - (gm_d_player_conv.c) */
static void pb_executeState_WaitJump(GM_CTX) {
    I2_FN(0x8004B0D0u);
    NV_R(31, R(3));
    BL(0x8004B0E8u, hle_fn_8004C480);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_MAX_FALL_SPEED_SET);
    ctx->ctr = R(12);
    ICALL(0x8004B0FCu);
    R(3) = R(31);
    BL(0x8004B104u, hle_fn_8004B730);
    R(3) = R(31);
    BL(0x8004B10Cu, hle_fn_8004C310);
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_ZERO);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = LIS(SID_FALL);
    R(3) = R(31);
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    R(4) = SID_FALL;
    ctx->ctr = R(12);
    ICALL(0x8004B140u);
}

/* 0x8004B220: void daPlBase_c::setSlipAction() (the vtable's slot 228) */
static void pb_setSlipAction(GM_CTX) {
    I2_FN(0x8004B220u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_SPEED_F);
    R(3) = R(3) + AC_BC;
    FU(0) = fctiw_bits(F(0), 1);
    st64(base, sp + 8, FU(0));
    R(4) = gm_u32(sp + 12);
    R(4) = R(4) & 0xFFu;
    BL(0x8004B250u, hle_getSakaAngle__5dBc_cFUc);
    gm_set_u16(R(31) + PL_MOVE_SAKA_ANGLE, R(3));
    R(4) = LIS(SID_SLIP);
    R(3) = R(31);
    R(5) = 0;
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = SID_SLIP;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    ctx->ctr = R(12);
    ICALL(0x8004B274u);
}

/* 0x8004B380: bool daPlBase_c::checkSlipEndKey() - (gm_d_player_conv.c) */
static void pb_checkSlipEndKey(GM_CTX) {
    I2_FN(0x8004B380u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(3) + PL_KEY;
    BL(0x8004B3A8u, hle_fn_8005E500);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + AC_BC;
        BL(0x8004B3B8u, hle_getSakaType__5dBc_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + AC_BC;
            BL(0x8004B3E0u, hle_getSakaType__5dBc_cFv);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31) + PL_KEY;
                BL(0x8004B3F0u, hle_fn_8005E510);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)
                    || (R(3) = R(31) + AC_BC,
                        BL(0x8004B400u, hle_getSakaDir__5dBc_cFv),
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                        !CR_BIT(ctx, 2))) {
                    R(3) = R(31) + PL_KEY;
                    BL(0x8004B410u, hle_fn_8005E520);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!(CR_BIT(ctx, 2)
                         || (R(3) = R(31) + AC_BC,
                             BL(0x8004B420u, hle_getSakaDir__5dBc_cFv),
                             cr_cmp_u(ctx, 0, R(3), 0x1u),
                             !CR_BIT(ctx, 2)))) {
                        R(3) = 1;
                        return;
                    }
                } else {
                    R(3) = 1;
                    return;
                }
            }
        } else {
            R(3) = R(31) + PL_KEY;
            BL(0x8004B3C8u, hle_fn_8005E4D0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = R(31) + PL_KEY;
    BL(0x8004B438u, hle_fn_8005E4F0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x8004B5E0: float daPlBase_c::getIceSakaSlipOffSpeed() */
static void pb_getIceSakaSlipOffSpeed(GM_CTX) {
    I2_FN(0x8004B5E0u);
    NV_R(30, R(3));
    R(3) = R(3) + AC_BC;
    BL(0x8004B600u, hle_getSakaDir__5dBc_cFv);
    NV_R(31, rotl32(R(3), 2) & 0xFFFFFFFCu);
    R(3) = R(30) + AC_BC;
    BL(0x8004B60Cu, hle_getSakaType__5dBc_cFv);
    R(0) = (uint32_t)((int32_t)R(3) * 12);
    R(3) = LIS(PB_RODATA_802EEA2C);
    R(3) = PB_RODATA_802EEA2C;
    R(0) = R(31) + R(0);
    LFS(1, R(3) + R(0));
}

/* 0x8004B640: bool daPlBase_c::setSandMoveSpeed() - (gm_d_player_conv.c) */
static void pb_setSandMoveSpeed(GM_CTX) {
    I2_FN(0x8004B640u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(3) + PL_KEY;
    R(4) = sp + 8;
    BL(0x8004B66Cu, hle_fn_8005E7A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_ZERO);
        STFS(R(31) + AC_MAX_SPEED_F, 0);
    } else {
        R(3) = R(31);
        R(4) = STATUS_SPIN;
        BL(0x8004B680u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(sp + 8);
            R(3) = DIR_SPEED;
            LFS(1, F_HALF);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, R(3) + R(0));
            FS(0, F(1) * F(0));
            STFS(R(31) + AC_MAX_SPEED_F, 0);
        } else {
            R(0) = gm_u32(sp + 8);
            R(3) = DIR_SPEED;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, R(3) + R(0));
            STFS(R(31) + AC_MAX_SPEED_F, 0);
        }
    }
    LFS(3, R(31) + AC_SPEED_F);
    LFS(2, R(31) + AC_MAX_SPEED_F);
    LFS(0, F_ZERO);
    FS(1, F(3) * F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        STFS(R(31) + AC_SPEED_F, 0);
        R(3) = 1;
        return;
    }
    FU(0) = FU(2) & ~0x8000000000000000ull;
    FU(1) = FU(3) & ~0x8000000000000000ull;
    F(0) = frsp(F(0));
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = 1;
        return;
    }
    STFS(R(31) + AC_SPEED_F, 2);
    R(3) = 1;
}

/* 0x8004B730: void daPlBase_c::moveSpeedSet() - (gm_d_player_conv.c) */
static void pb_moveSpeedSet(GM_CTX) {
    I2_FN(0x8004B730u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x8004B770u, hle_fn_8004B640);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(29);
    R(4) = STATUS_96;
    BL(0x8004B784u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(29) + PL_KEY;
    R(4) = sp + 8;
    BL(0x8004B798u, hle_fn_8005E7A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_ZERO);
        R(3) = R(29);
        STFS(R(29) + AC_MAX_SPEED_F, 0);
        BL(0x8004B8B8u, hle_fn_8004B160);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x8004B8D8u, hle_fn_8004BF00);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(29);
                BL(0x8004B8E8u, hle_fn_8004B5E0);
                STFS(R(29) + AC_MAX_SPEED_F, 1);
            }
        } else {
            LFS(0, F_ZERO);
            STFS(R(29) + AC_SPEED_F, 0);
        }
    } else {
        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29) + PL_KEY;
            BL(0x8004B844u, hle_fn_8005E610);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                NV_R(31, gm_u32(sp + 8));
                R(3) = R(29);
                BL(0x8004B87Cu, hle_fn_80057650);
                R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
                R(4) = DIR_SPEED;
                LFS(1, R(3));
                LFS(0, R(4) + R(0));
                FS(28, F(0) * F(1));
            } else {
                NV_R(31, gm_u32(sp + 8));
                R(3) = R(29);
                BL(0x8004B858u, hle_fn_80057650);
                R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
                R(4) = DIR_SPEED;
                LFS(1, R(3) + 8);
                LFS(0, R(4) + R(0));
                FS(28, F(0) * F(1));
            }
            R(3) = R(29);
            R(4) = R(31) & 0xFFu;
            BL(0x8004B89Cu, hle_fn_8004B4C0);
            FS(0, F(28) * F(1));
            STFS(R(29) + AC_MAX_SPEED_F, 0);
        } else {
            LFS(0, R(29) + AC_SPEED_F);
            R(3) = R(29);
            R(0) = gm_u32(sp + 8);
            NV_R(31, DIR_SPEED);
            FU(0) = FU(0) & ~0x8000000000000000ull;
            NV_R(30, rotl32(R(0), 2) & 0xFFFFFFFCu);
            F(31) = frsp(F(0));
            BL(0x8004B7CCu, hle_fn_80057650);
            LFS(1, R(3));
            R(3) = R(29);
            LFS(0, R(31) + R(30));
            FS(30, F(0) * F(1));
            BL(0x8004B7E0u, hle_fn_80057650);
            LFS(0, R(31) + R(30));
            LFS(1, R(3) + 8);
            FS(28, F(31) * F(0));
            FS(29, F(0) * F(1));
            FU(0) = FU(29) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            cr_fcmp(ctx, 0, F(31), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)
                || (R(3) = R(29) + PL_KEY,
                    BL(0x8004B80Cu, hle_fn_8005E610),
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                    !CR_BIT(ctx, 2))) {
                STFS(R(29) + AC_MAX_SPEED_F, 29);
            } else {
                FU(0) = FU(30) & ~0x8000000000000000ull;
                F(0) = frsp(F(0));
                cr_fcmp(ctx, 0, F(31), F(0));
                if (!CR_BIT(ctx, 1)) {
                    STFS(R(29) + AC_MAX_SPEED_F, 30);
                } else {
                    STFS(R(29) + AC_MAX_SPEED_F, 28);
                }
            }
        }
    }
    R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(29);
    R(4) = STATUS_88;
    BL(0x8004B904u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    LFS(0, R(29) + AC_SPEED_F);
    R(3) = R(29);
    FU(0) = FU(0) & ~0x8000000000000000ull;
    F(31) = frsp(F(0));
    BL(0x8004B920u, hle_fn_80057650);
    LFS(0, R(3) + 8);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (!CR_BIT(ctx, 1)) {
        return;
    }
    LFS(1, R(29) + AC_SPEED_F);
    LFS(0, F_ZERO);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        R(3) = R(29);
        BL(0x8004B95Cu, hle_fn_80057650);
        LFS(0, R(3) + 8);
        STFS(R(29) + AC_SPEED_F, 0);
        return;
    }
    R(3) = R(29);
    BL(0x8004B944u, hle_fn_80057650);
    LFS(0, R(3) + 8);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(29) + AC_SPEED_F, 0);
}

/* 0x8004B9A0: void daPlBase_c::simpleMoveSpeedSet() - (gm_d_player_conv.c) */
static void pb_simpleMoveSpeedSet(GM_CTX) {
    I2_FN(0x8004B9A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8004B9B8u, hle_fn_8004B640);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31) + PL_KEY;
    R(4) = sp + 8;
    BL(0x8004B9CCu, hle_fn_8005E7A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_ZERO);
        STFS(R(31) + AC_MAX_SPEED_F, 0);
        return;
    }
    R(3) = R(31) + PL_KEY;
    BL(0x8004B9DCu, hle_fn_8005E610);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x8004BA14u, hle_fn_80057650);
        R(0) = gm_u32(sp + 8);
        R(4) = DIR_SPEED;
        LFS(1, R(3));
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(4) + R(0));
        FS(0, F(0) * F(1));
        STFS(R(31) + AC_MAX_SPEED_F, 0);
        return;
    }
    R(3) = R(31);
    BL(0x8004B9ECu, hle_fn_80057650);
    R(0) = gm_u32(sp + 8);
    R(4) = DIR_SPEED;
    LFS(1, R(3) + 8);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(4) + R(0));
    FS(0, F(0) * F(1));
    STFS(R(31) + AC_MAX_SPEED_F, 0);
}

/* 0x8004BAC0: void daPlBase_c::slipPowerSet(int mode) - (gm_d_player_conv.c) */
static void pb_slipPowerSet(GM_CTX) {
    I2_FN(0x8004BAC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8004BAE0u, hle_fn_8004B1A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x8004BC60u, hle_fn_8004BC80);
            return;
        }
        R(3) = R(30);
        R(4) = STATUS_31;
        BL(0x8004BC2Cu, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(0, F_0_09);
            STFS(R(30) + AC_ACCEL_F, 0);
        } else {
            LFS(0, F_0_05);
            STFS(R(30) + AC_ACCEL_F, 0);
        }
        R(3) = R(30);
        R(4) = 1;
        BL(0x8004BC54u, hle_fn_8004C1E0);
        return;
    }
    R(4) = 0;
    gm_set_u32(sp + 12, R(4));
    LFS(0, F_ZERO);
    LFS(1, R(30) + AC_SPEED_F);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(4) = 1;
        gm_set_u32(sp + 12, R(4));
    }
    R(3) = R(30);
    BL(0x8004BB10u, hle_fn_8004B580);
    STFS(R(30) + AC_ACCEL_F, 1);
    R(3) = R(30) + PL_KEY;
    R(4) = sp + 8;
    BL(0x8004BB20u, hle_fn_8005E7A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(sp + 8);
        R(3) = R(30) + AC_BC;
        R(4) = R(0) & 0xFFu;
        BL(0x8004BB38u, hle_getSakaUpDown__5dBc_cFUc);
        R(4) = LIS(PB_RODATA_802EEAC0);
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(4) = PB_RODATA_802EEAC0;
        LFS(0, R(30) + AC_ACCEL_F);
        LFS(1, R(4) + R(0));
        FS(0, F(0) * F(1));
        STFS(R(30) + AC_ACCEL_F, 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30) + PL_KEY;
        R(4) = sp + 12;
        BL(0x8004BB68u, hle_fn_8005E7A0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + AC_DIRECTION);
            R(3) = DIR_SPEED;
            LFS(2, R(30) + AC_SPEED_F);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, F_ZERO);
            LFS(1, R(3) + R(0));
            FS(1, F(2) * F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(3) = R(30);
                BL(0x8004BBD8u, hle_fn_80057650);
                LFS(0, R(3) + 24);
                R(3) = R(30);
                STFS(R(30) + AC_ACCEL_F, 0);
                R(4) = STATUS_89;
                BL(0x8004BBECu, hle_testFlag__10daPlBase_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    return;
                }
                LFS(1, R(30) + AC_ACCEL_F);
                LFS(0, F_3);
                FS(0, F(0) * F(1));
                STFS(R(30) + AC_ACCEL_F, 0);
                return;
            }
        } else {
            R(0) = gm_u32(sp + 12);
            R(3) = R(30);
            R(4) = R(0) & 0xFFu;
            BL(0x8004BB80u, hle_fn_8004B520);
            STFS(R(30) + AC_ACCEL_F, 1);
            R(3) = R(30);
            R(4) = STATUS_89;
            BL(0x8004BB90u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(30) + AC_ACCEL_F);
                LFS(0, F_3);
                FS(0, F(0) * F(1));
                STFS(R(30) + AC_ACCEL_F, 0);
            }
        }
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8004BC14u, hle_fn_8004C1E0);
}

/* 0x8004BC80: void daPlBase_c::normalPowerSet() - (gm_d_player_conv.c) */
static void pb_normalPowerSet(GM_CTX) {
    I2_FN(0x8004BC80u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    LFS(0, R(3) + AC_SPEED_F);
    FU(0) = FU(0) & ~0x8000000000000000ull;
    F(31) = frsp(F(0));
    BL(0x8004BCB8u, hle_fn_80057650);
    LFS(0, R(3) + 8);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(30);
        R(4) = 0;
        BL(0x8004BCDCu, hle_fn_8004BF00);
        NV_R(31, R(3));
        R(3) = R(30);
        R(4) = sp + 8;
        BL(0x8004BCECu, hle_fn_8004BF80);
        R(3) = R(30) + PL_KEY;
        R(4) = 0;
        BL(0x8004BCF8u, hle_fn_8005E7A0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + AC_DIRECTION);
            R(3) = DIR_SPEED;
            LFS(2, R(30) + AC_SPEED_F);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, F_ZERO);
            LFS(1, R(3) + R(0));
            FS(1, F(2) * F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                FU(2) = FU(2) & ~0x8000000000000000ull;
                LFS(1, R(30) + AC_MAX_SPEED_F);
                LFS(0, F_HALF);
                FU(1) = FU(1) & ~0x8000000000000000ull;
                F(30) = frsp(F(2));
                F(31) = frsp(F(1));
                cr_fcmp(ctx, 0, F(30), F(0));
                if (!CR_BIT(ctx, 0)) {
                    R(3) = R(30);
                    BL(0x8004BE38u, hle_fn_80057650);
                    LFS(0, R(3));
                    cr_fcmp(ctx, 0, F(30), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        R(3) = R(30);
                        BL(0x8004BE74u, hle_fn_80057650);
                        LFS(0, R(3) + 4);
                        cr_fcmp(ctx, 0, F(30), F(0));
                        if (!CR_BIT(ctx, 0)) {
                            R(3) = R(30);
                            BL(0x8004BEB4u, hle_fn_80057650);
                            LFS(0, R(3) + 4);
                            cr_fcmp(ctx, 0, F(31), F(0));
                            if (!CR_BIT(ctx, 0)) {
                                LFS(0, sp + 40);
                                STFS(R(30) + AC_ACCEL_F, 0);
                                return;
                            }
                            LFS(0, sp + 8);
                            STFS(R(30) + AC_ACCEL_F, 0);
                            return;
                        }
                        R(3) = R(30);
                        BL(0x8004BE88u, hle_fn_80057650);
                        LFS(0, R(3) + 4);
                        cr_fcmp(ctx, 0, F(31), F(0));
                        if (!CR_BIT(ctx, 0)) {
                            LFS(0, sp + 36);
                            STFS(R(30) + AC_ACCEL_F, 0);
                            return;
                        }
                        LFS(0, sp + 8);
                        STFS(R(30) + AC_ACCEL_F, 0);
                        return;
                    }
                    R(3) = R(30) + PL_KEY;
                    BL(0x8004BE4Cu, hle_fn_8005E610);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        LFS(0, sp + 28);
                        STFS(R(30) + AC_ACCEL_F, 0);
                        return;
                    }
                    LFS(0, sp + 32);
                    STFS(R(30) + AC_ACCEL_F, 0);
                    return;
                }
                LFS(0, sp + 24);
                STFS(R(30) + AC_ACCEL_F, 0);
                return;
            }
            LFS(0, sp + 20);
            R(3) = R(30);
            STFS(R(30) + AC_ACCEL_F, 0);
            R(4) = STATUS_89;
            BL(0x8004BDE8u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                return;
            }
            LFS(1, R(30) + AC_ACCEL_F);
            LFS(0, F_3);
            FS(0, F(0) * F(1));
            STFS(R(30) + AC_ACCEL_F, 0);
            return;
        }
        R(0) = gm_u8(R(30) + AC_DIRECTION);
        R(3) = DIR_SPEED;
        LFS(2, R(30) + AC_SPEED_F);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, F_ZERO);
        LFS(1, R(3) + R(0));
        FS(1, F(2) * F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            FU(0) = FU(2) & ~0x8000000000000000ull;
            R(3) = R(30);
            F(31) = frsp(F(0));
            BL(0x8004BD40u, hle_fn_80057650);
            LFS(0, R(3));
            cr_fcmp(ctx, 0, F(31), F(0));
            if (!CR_BIT(ctx, 0)) {
                LFS(0, sp + 8);
                STFS(R(30) + AC_ACCEL_F, 0);
            } else {
                LFS(0, sp + 12);
                STFS(R(30) + AC_ACCEL_F, 0);
            }
        } else {
            LFS(0, sp + 16);
            STFS(R(30) + AC_ACCEL_F, 0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
        if (!(!CR_BIT(ctx, 2)
             || (LFS(1, R(30) + AC_SPEED_F),
                 LFS(0, F_HALF),
                 FU(1) = FU(1) & ~0x8000000000000000ull,
                 F(1) = frsp(F(1)),
                 cr_fcmp(ctx, 0, F(1), F(0)),
                 !CR_BIT(ctx, 0)))) {
            LFS(0, F_0_004);
            STFS(R(30) + AC_ACCEL_F, 0);
        }
        R(3) = R(30);
        R(4) = STATUS_89;
        BL(0x8004BD94u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        LFS(1, R(30) + AC_ACCEL_F);
        LFS(0, F_3);
        FS(0, F(0) * F(1));
        STFS(R(30) + AC_ACCEL_F, 0);
        return;
    }
    LFS(0, F_0_75);
    STFS(R(30) + AC_ACCEL_F, 0);
}

/* 0x8004BF80: void daPlBase_c::getPowerChangeSpeedData(sPowerChangeSpeedData &data) - (gm_d_player_conv.c) */
static void pb_getPowerChangeSpeedData(GM_CTX) {
    I2_FN(0x8004BF80u);
    NV_R(31, R(4));
    R(4) = 0;
    NV_R(30, R(3));
    BL(0x8004BFA4u, hle_fn_8004BF00);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x8004BFC8u, hle_fn_80057650);
        LFS(0, R(3) + 12);
        STFS(R(31), 0);
        LFS(0, R(3) + 16);
        STFS(R(31) + 4, 0);
        LFS(0, R(3) + 20);
        STFS(R(31) + 8, 0);
        LFS(0, R(3) + 24);
        STFS(R(31) + 12, 0);
        LFS(0, R(3) + 28);
        STFS(R(31) + 16, 0);
        LFS(0, R(3) + 32);
        STFS(R(31) + 20, 0);
        LFS(0, R(3) + 36);
        STFS(R(31) + 24, 0);
        LFS(0, R(3) + 40);
        STFS(R(31) + 28, 0);
        LFS(0, R(3) + 44);
        STFS(R(31) + 32, 0);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x8004C01Cu, hle_fn_80057650);
        LFS(0, R(3) + 48);
        STFS(R(31), 0);
        LFS(0, R(3) + 52);
        STFS(R(31) + 4, 0);
        LFS(0, R(3) + 56);
        STFS(R(31) + 8, 0);
        LFS(0, R(3) + 60);
        STFS(R(31) + 12, 0);
        LFS(0, R(3) + 64);
        STFS(R(31) + 16, 0);
        LFS(0, R(3) + 68);
        STFS(R(31) + 20, 0);
        LFS(0, R(3) + 72);
        STFS(R(31) + 24, 0);
        LFS(0, R(3) + 76);
        STFS(R(31) + 28, 0);
        LFS(0, R(3) + 80);
        STFS(R(31) + 32, 0);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x8004C070u, hle_fn_80057650);
        LFS(0, R(3) + 84);
        STFS(R(31), 0);
        LFS(0, R(3) + 88);
        STFS(R(31) + 4, 0);
        LFS(0, R(3) + 92);
        STFS(R(31) + 8, 0);
        LFS(0, R(3) + 96);
        STFS(R(31) + 12, 0);
        LFS(0, R(3) + 100);
        STFS(R(31) + 16, 0);
        LFS(0, R(3) + 104);
        STFS(R(31) + 20, 0);
        LFS(0, R(3) + 108);
        STFS(R(31) + 24, 0);
        LFS(0, R(3) + 112);
        STFS(R(31) + 28, 0);
        LFS(0, R(3) + 116);
        STFS(R(31) + 32, 0);
        return;
    }
}

/* 0x8004C0D0: void daPlBase_c::getTurnPower(sTurnPowerData &bb) - (gm_d_player_conv.c) */
static void pb_getTurnPower(GM_CTX) {
    I2_FN(0x8004C0D0u);
    NV_R(31, R(3));
    NV_R(30, LIS(POWER_CHANGE_DATA));
    NV_R(30, POWER_CHANGE_DATA);
    NV_R(29, R(4));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_IS_STAR);
    ctx->ctr = R(12);
    ICALL(0x8004C108u);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(4) = 0;
    R(0) = R(0) |R(3);
    R(3) = R(31);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    BL(0x8004C120u, hle_fn_8004BF00);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(31), 4) & 0xFFFFFFF0u;
        R(3) = R(30) + R(0);
        LFS(3, R(3) + 56);
        LFS(2, R(3) + 60);
        LFS(1, R(3) + 64);
        LFS(0, R(3) + 68);
        STFS(R(29), 3);
        STFS(R(29) + 4, 2);
        STFS(R(29) + 8, 1);
        STFS(R(29) + 12, 0);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(31), 4) & 0xFFFFFFF0u;
        R(3) = R(30) + R(0);
        LFS(3, R(3) + 88);
        LFS(2, R(3) + 92);
        LFS(1, R(3) + 96);
        LFS(0, R(3) + 100);
        STFS(R(29), 3);
        STFS(R(29) + 4, 2);
        STFS(R(29) + 8, 1);
        STFS(R(29) + 12, 0);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(31), 4) & 0xFFFFFFF0u;
        R(3) = R(30) + R(0);
        LFS(3, R(3) + 120);
        LFS(2, R(3) + 124);
        LFS(1, R(3) + 128);
        LFS(0, R(3) + 132);
        STFS(R(29), 3);
        STFS(R(29) + 4, 2);
        STFS(R(29) + 8, 1);
        STFS(R(29) + 12, 0);
        return;
    }
}

/* 0x8004C1E0: void daPlBase_c::icePowerChange(int mode) - (gm_d_player_conv.c) */
static void pb_icePowerChange(GM_CTX) {
    I2_FN(0x8004C1E0u);
    NV_R(31, R(4));
    R(4) = 0;
    NV_R(30, R(3));
    BL(0x8004C204u, hle_fn_8004BF00);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if (CR_BIT(ctx, 2)
        || (cr_cmp_s(ctx, 0, (int32_t)R(3), 2),
            !(!CR_BIT(ctx, 2) || (cr_cmp_s(ctx, 0, (int32_t)R(31), 1), !CR_BIT(ctx, 2))))) {
        LFS(2, R(30) + AC_MAX_SPEED_F);
        LFS(1, F_ZERO);
        cr_fcmp(ctx, 0, F(2), F(1));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x8004C2B0u, hle_fn_8004B1A0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)
                || (LFS(1, R(30) + AC_SPEED_F),
                    LFS(0, F_HALF),
                    FU(1) = FU(1) & ~0x8000000000000000ull,
                    F(1) = frsp(F(1)),
                    cr_fcmp(ctx, 0, F(1), F(0)),
                    !CR_BIT(ctx, 0))) {
                LFS(1, F_0_375);
                LFS(0, R(30) + AC_ACCEL_F);
                FS(0, F(1) * F(0));
                STFS(R(30) + AC_ACCEL_F, 0);
                return;
            }
            LFS(0, F_0_004);
            STFS(R(30) + AC_ACCEL_F, 0);
            return;
        }
        LFS(0, R(30) + AC_SPEED_F);
        FS(0, F(0) * F(2));
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            R(3) = R(30);
            BL(0x8004C260u, hle_fn_8004B1A0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(30) + AC_SPEED_F);
                LFS(0, F_HALF);
                FU(1) = FU(1) & ~0x8000000000000000ull;
                F(1) = frsp(F(1));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    return;
                }
                LFS(1, F_0_25);
                LFS(0, R(30) + AC_ACCEL_F);
                FS(0, F(1) * F(0));
                STFS(R(30) + AC_ACCEL_F, 0);
                return;
            }
            LFS(1, F_0_375);
            LFS(0, R(30) + AC_ACCEL_F);
            FS(0, F(1) * F(0));
            STFS(R(30) + AC_ACCEL_F, 0);
            return;
        }
        LFS(1, F_0_375);
        LFS(0, R(30) + AC_ACCEL_F);
        FS(0, F(1) * F(0));
        STFS(R(30) + AC_ACCEL_F, 0);
        return;
    }
}

/* 0x8004C310: void daPlBase_c::airPowerSet() - (gm_d_player_conv.c) */
static void pb_airPowerSet(GM_CTX) {
    I2_FN(0x8004C310u);
    gptr sp = gm_frame_sp;
    NV_R(31, LIS(POWER_CHANGE_DATA));
    NV_R(31, POWER_CHANGE_DATA);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_IS_STAR);
    ctx->ctr = R(12);
    ICALL(0x8004C348u);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(4) = sp + 8;
    R(0) = R(0) |R(3);
    R(3) = R(30) + PL_KEY;
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = (uint32_t)((int32_t)R(0) * 28);
    NV_R(31, R(31) + R(0));
    BL(0x8004C368u, hle_fn_8005E7A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31));
        STFS(R(30) + AC_ACCEL_F, 0);
        return;
    }
    R(0) = gm_u32(sp + 8);
    R(3) = DIR_SPEED;
    LFS(2, R(30) + AC_SPEED_F);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, F_ZERO);
    LFS(1, R(3) + R(0));
    FS(1, F(2) * F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        FU(1) = FU(2) & ~0x8000000000000000ull;
        LFS(0, F_HALF);
        F(31) = frsp(F(1));
        cr_fcmp(ctx, 0, F(31), F(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(30);
            BL(0x8004C3C8u, hle_fn_80057650);
            LFS(0, R(3));
            cr_fcmp(ctx, 0, F(31), F(0));
            if (!CR_BIT(ctx, 0)) {
                R(3) = R(30);
                BL(0x8004C404u, hle_fn_80057650);
                LFS(0, R(3) + 4);
                cr_fcmp(ctx, 0, F(31), F(0));
                if (!CR_BIT(ctx, 0)) {
                    LFS(0, R(31) + 20);
                    STFS(R(30) + AC_ACCEL_F, 0);
                    return;
                }
                LFS(0, R(31) + 16);
                STFS(R(30) + AC_ACCEL_F, 0);
                return;
            }
            R(3) = R(30) + PL_KEY;
            BL(0x8004C3DCu, hle_fn_8005E610);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(31) + 8);
                STFS(R(30) + AC_ACCEL_F, 0);
                return;
            }
            LFS(0, R(31) + 12);
            STFS(R(30) + AC_ACCEL_F, 0);
            return;
        }
        LFS(0, R(31) + 4);
        STFS(R(30) + AC_ACCEL_F, 0);
        return;
    }
    LFS(0, R(31) + 24);
    STFS(R(30) + AC_ACCEL_F, 0);
}

/* 0x8004C560: void daPlBase_c::setButtonJumpGravity() - (gm_d_player_conv.c) */
static void pb_setButtonJumpGravity(GM_CTX) {
    I2_FN(0x8004C560u);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_GET_GRAVITY_DATA);
    ctx->ctr = R(12);
    ICALL(0x8004C58Cu);
    LFS(0, R(3) + 68);
    NV_R(30, 0);
    STFS(R(29) + AC_ACCEL_Y, 0);
    NV_R(31, 0);
    for (;;) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + VT_GET_GRAVITY_DATA);
        ctx->ctr = R(12);
        ICALL(0x8004C5B0u);
        R(3) = R(3) + R(31);
        LFS(0, R(29) + AC_SPEED_Y);
        LFS(1, R(3) + 4);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 1)) {
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 5);
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
            break;
        }
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + VT_GET_GRAVITY_DATA);
        ctx->ctr = R(12);
        ICALL(0x8004C5D8u);
        R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        LFS(0, R(3) + 48);
        STFS(R(29) + AC_ACCEL_Y, 0);
        break;
    }
}

/* 0x8004C620: void daPlBase_c::setNormalJumpGravity() - (gm_d_player_conv.c) */
static void pb_setNormalJumpGravity(GM_CTX) {
    I2_FN(0x8004C620u);
    LFS(0, F_1_5);
    NV_R(29, R(3));
    LFS(1, R(3) + AC_SPEED_Y);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(4) = 4;
        R(3) = R(3) + PL_KEY;
        BL(0x8004C65Cu, hle_fn_8005E460);
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + VT_GET_GRAVITY_DATA);
    ctx->ctr = R(12);
    ICALL(0x8004C670u);
    LFS(0, R(3) + 44);
    NV_R(30, 0);
    STFS(R(29) + AC_ACCEL_Y, 0);
    NV_R(31, 0);
    for (;;) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + VT_GET_GRAVITY_DATA);
        ctx->ctr = R(12);
        ICALL(0x8004C694u);
        R(3) = R(3) + R(31);
        LFS(0, R(29) + AC_SPEED_Y);
        LFS(1, R(3) + 4);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 1)) {
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 5);
            if (CR_BIT(ctx, 0)) {
                GM_LOOP();
                continue;
            }
            break;
        }
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + VT_GET_GRAVITY_DATA);
        ctx->ctr = R(12);
        ICALL(0x8004C6BCu);
        R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        LFS(0, R(3) + 24);
        STFS(R(29) + AC_ACCEL_Y, 0);
        break;
    }
}

/* 0x8004C700: float fn_8004c700(float v) (the name by its place in NSMBW-Decomp's source) -
 * (gm_d_player_conv.c) */
static void pb_fn_8004c700(GM_CTX) {
    LFS(0, F_ZERO);
    R(0) = 0;
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        R(0) = 1;
    }
    LFS(0, F_0_1_2);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) {
        FS(1, F(1) - F(0));
        LFS(0, F_0_9);
        FS(1, F(1) / F(0));
    } else {
        LFS(1, F_ZERO);
    }
    LFS(2, F_0_1_2);
    cr_fcmp(ctx, 0, F(1), F(2));
    if (!CR_BIT(ctx, 0)) {
        LFS(0, F_ONE);
        FS(1, F(1) - F(2));
        FS(0, F(0) - F(2));
        FS(1, F(1) / F(0));
    } else {
        LFS(1, F_ZERO);
    }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_WIND_SCALE);
        FS(1, F(1) * F(0));
        return;
    }
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    LFS(0, F_WIND_SCALE);
    FS(1, F(1) * F(0));
}

/* 0x8004C780: void daPlBase_c::calcWindSpeed() - (gm_d_player_conv.c) */
static void pb_calcWindSpeed(GM_CTX) {
    I2_FN(0x8004C780u);
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = 121;
    BL(0x8004C7B4u, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = STATUS_A0;
        BL(0x8004C7D8u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)
            || (R(0) = gm_u32(R(30) + PL_NOW_BG_CROSS1),
                R(0) = R(0) & 0x18000000u,
                CR0(ctx, R(0)),
                !CR_BIT(ctx, 2))) {
            LFS(0, F_ZERO);
            STFS(R(30) + PL_WIND_SPEED, 0);
            return;
        }
        LFS(1, R(31) + 916);
        BL(0x8004C7F4u, hle_fn_8004C700);
        FU(4) = FU(1) & ~0x8000000000000000ull;
        LFS(0, F_HALF);
        LFS(3, F_3);
        FS(30, F(0) * F(1));
        LFS(2, R(30) + PL_WIND_SPEED);
        F(1) = frsp(F(4));
        LFS(0, F_ZERO);
        cr_fcmp(ctx, 0, F(2), F(0));
        FS(31, F(3) * F(1));
        if (!((!CR_BIT(ctx, 1)
              || (R(0) = gm_u32(R(30) + PL_NOW_BG_CROSS1),
                  R(0) = R(0) & 0x40u,
                  CR0(ctx, R(0)),
                  CR_BIT(ctx, 2)))
             && (LFS(1, R(30) + PL_WIND_SPEED),
                 LFS(0, F_ZERO),
                 cr_fcmp(ctx, 0, F(1), F(0)),
                 !CR_BIT(ctx, 0)
                 || (R(0) = gm_u32(R(30) + PL_NOW_BG_CROSS1),
                     R(0) = R(0) & 0x20u,
                     CR0(ctx, R(0)),
                     CR_BIT(ctx, 2))))) {
            LFS(0, F_ZERO);
            STFS(R(30) + PL_WIND_SPEED, 0);
        }
        R(0) = gm_u32(R(30) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = STATUS_WIND_AIRBORNE;
            BL(0x8004C8DCu, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = STATUS_WIND_AIRBORNE;
                BL(0x8004C8F0u, hle_setFlag__10daPlBase_cFi);
            }
            R(3) = gm_u32(R(30) + PL_WIND_GROUND_TIMER);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(3, R(30) + AC_SPEED_F);
                LFS(2, R(30) + PL_WIND_SPEED);
                LFS(0, F_ZERO);
                FS(1, F(3) * F(2));
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    FS(0, F(2) + F(30));
                    STFS(R(30) + PL_WIND_SPEED, 0);
                } else {
                    FS(0, F(3) + F(30));
                    STFS(R(30) + AC_SPEED_F, 0);
                }
            } else {
                R(0) = R(3) + -1;
                gm_set_u32(R(30) + PL_WIND_GROUND_TIMER, R(0));
            }
        } else {
            R(3) = R(30);
            R(4) = STATUS_WIND_AIRBORNE;
            BL(0x8004C864u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = STATUS_WIND_AIRBORNE;
                BL(0x8004C878u, hle_clearFlag__10daPlBase_cFi);
                LFS(2, R(30) + AC_SPEED_F);
                LFS(1, R(30) + PL_WIND_SPEED);
                LFS(0, F_ZERO);
                FS(1, F(2) + F(1));
                STFS(R(30) + PL_WIND_SPEED, 0);
                STFS(R(30) + AC_SPEED_F, 1);
            }
            R(3) = R(30);
            R(4) = STATUS_5B;
            BL(0x8004C89Cu, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, F_0_55);
                FS(31, F(0) * F(31));
            } else {
                LFS(0, F_0_45);
                FS(31, F(0) * F(31));
            }
            LFS(0, R(30) + PL_WIND_SPEED);
            R(0) = 3;
            gm_set_u32(R(30) + PL_WIND_GROUND_TIMER, R(0));
            FS(0, F(0) + F(30));
            STFS(R(30) + PL_WIND_SPEED, 0);
        }
        LFS(1, R(30) + PL_WIND_SPEED);
        cr_fcmp(ctx, 0, F(1), F(31));
        if (!CR_BIT(ctx, 1)) {
            FU(0) = FU(31) ^ 0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
            STFS(R(30) + PL_WIND_SPEED, 0);
            return;
        }
        STFS(R(30) + PL_WIND_SPEED, 31);
        return;
    }
    LFS(0, F_ZERO);
    STFS(R(30) + PL_WIND_SPEED, 0);
}

/* 0x8004C990: void daPlBase_c::setLandSE() (the vtable's slot 259) - (gm_d_player_conv.c) */
static void pb_setLandSE(GM_CTX) {
    I2_FN(0x8004C990u);
    R(0) = gm_u32(R(3) + PL_POWERUP);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(PB_SBSS_80429C88);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, LIS(PB_BSS_80354690));
            NV_R(30, 248);
            R(11) = PB_BSS_80354690;
            R(10) = 249;
            R(12) = 252;
            R(9) = 247;
            R(8) = 253;
            R(7) = 256;
            R(6) = 254;
            R(5) = 255;
            R(4) = 250;
            R(0) = 1;
            gm_set_u32(PB_BSS_80354690, R(30));
            gm_set_u32((PB_BSS_80354690 + 4), R(12));
            gm_set_u32((PB_BSS_80354690 + 8), R(10));
            gm_set_u32((PB_BSS_80354690 + 12), R(30));
            gm_set_u32((PB_BSS_80354690 + 16), R(9));
            gm_set_u32((PB_BSS_80354690 + 20), R(8));
            gm_set_u32((PB_BSS_80354690 + 24), R(7));
            gm_set_u32((PB_BSS_80354690 + 28), R(6));
            gm_set_u32((PB_BSS_80354690 + 32), R(5));
            gm_set_u32((PB_BSS_80354690 + 36), R(10));
            gm_set_u32((PB_BSS_80354690 + 40), R(30));
            gm_set_u32((PB_BSS_80354690 + 44), R(4));
            gm_set_u32((PB_BSS_80354690 + 48), R(30));
            gm_set_u8(PB_SBSS_80429C88, R(0));
        }
        R(0) = gm_u32(R(3) + PL_GROUND_TYPE);
        R(4) = LIS(PB_BSS_80354690);
        R(4) = PB_BSS_80354690;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(4) + R(0));
        BL(0x8004CA48u, hle_fn_80058110);
        return;
    }
    R(4) = 258;
    BL(0x8004C9B8u, hle_fn_80058110);
}

/* 0x8004CA60: void daPlBase_c::setSlipSE() - (gm_d_player_conv.c) */
static void pb_setSlipSE(GM_CTX) {
    I2_FN(0x8004CA60u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + PL_GROUND_TYPE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(PB_SBSS_80429C89);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(8) = LIS(PB_BSS_803546C4);
            R(9) = 229;
            R(6) = PB_BSS_803546C4;
            R(5) = 233;
            R(7) = 232;
            R(4) = 231;
            R(0) = 1;
            gm_set_u32(PB_BSS_803546C4, R(9));
            gm_set_u32((PB_BSS_803546C4 + 4), R(7));
            gm_set_u32((PB_BSS_803546C4 + 8), R(5));
            gm_set_u32((PB_BSS_803546C4 + 12), R(4));
            gm_set_u32((PB_BSS_803546C4 + 16), R(9));
            gm_set_u32((PB_BSS_803546C4 + 20), R(9));
            gm_set_u32((PB_BSS_803546C4 + 24), R(9));
            gm_set_u32((PB_BSS_803546C4 + 28), R(5));
            gm_set_u32((PB_BSS_803546C4 + 32), R(9));
            gm_set_u32((PB_BSS_803546C4 + 36), R(5));
            gm_set_u32((PB_BSS_803546C4 + 40), R(9));
            gm_set_u32((PB_BSS_803546C4 + 44), R(9));
            gm_set_u32((PB_BSS_803546C4 + 48), R(9));
            gm_set_u8(PB_SBSS_80429C89, R(0));
        }
        R(0) = gm_u32(R(3) + PL_GROUND_TYPE);
        R(4) = LIS(PB_BSS_803546C4);
        R(4) = PB_BSS_803546C4;
        R(5) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(4) + R(0));
        BL(0x8004CB20u, hle_fn_80057F60);
        return;
    }
    LFS(0, R(3) + AC_SPEED_F);
    R(4) = 286;
    R(6) = 0;
    FU(0) = FU(0) & ~0x8000000000000000ull;
    F(0) = frsp(F(0));
    FU(0) = fctiw_bits(F(0), 1);
    st64(base, sp + 8, FU(0));
    R(5) = gm_u32(sp + 12);
    R(5) = (uint32_t)(int16_t)R(5);
    BL(0x8004CAA0u, hle_fn_80057FD0);
}

/* 0x8004CB30: void daPlBase_c::setLandSmokeEffect(int param1) - (gm_d_player_conv.c) */
static void pb_setLandSmokeEffect(GM_CTX) {
    I2_FN(0x8004CB30u);
    gptr sp = gm_frame_sp;
    R(10) = R(3);
    R(0) = gm_u32(R(3) + PL_GROUND_TYPE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
        if (!CR_BIT(ctx, 2)) {
            R(0) = (uint32_t)((int32_t)R(0) * 12);
            R(5) = LIS(PB_DATA_80307D8C);
            R(3) = gm_u8(R(3) + AC_PLAYER_NO);
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(5) = PB_DATA_80307D8C;
            R(0) = R(5) + R(0);
            R(4) = gm_u32(R(4) + R(0));
            R(3) = (uint32_t)(int8_t)R(3);
            R(6) = R(10) + AC_POS_X;
            R(5) = 0;
            R(7) = 0;
            R(8) = 0;
            BL(0x8004CBFCu, hle_createPlayerEffect_change__3dEfFiPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            return;
        }
        R(0) = gm_u32(R(3) + PL_POWERUP);
        LFS(0, F_ONE);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, F_0_8);
            }
        } else {
            LFS(0, F_JUMPDAI_RED);
        }
        STFS(sp + 8, 0);
        R(9) = LIS(PB_DATA_80307D8C);
        R(9) = PB_DATA_80307D8C;
        R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        STFS(sp + 12, 0);
        R(6) = R(10) + AC_POS_X;
        R(8) = sp + 8;
        R(5) = 0;
        STFS(sp + 16, 0);
        R(7) = 0;
        R(0) = gm_u32(R(10) + PL_GROUND_TYPE);
        R(3) = gm_u8(R(3) + AC_PLAYER_NO);
        R(0) = (uint32_t)((int32_t)R(0) * 12);
        R(3) = (uint32_t)(int8_t)R(3);
        R(0) = R(9) + R(0);
        R(4) = gm_u32(R(4) + R(0));
        BL(0x8004CBC4u, hle_createPlayerEffect__3dEfFiPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        return;
    }
    BL(0x8004CB50u, hle_fn_8004CD20);
}

/* 0x8004CC10: void daPlBase_c::setLandSmokeEffectLight() - (gm_d_player_conv.c) */
static void pb_setLandSmokeEffectLight(GM_CTX) {
    I2_FN(0x8004CC10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    BL(0x8004CC40u, hle_isCaveMask__8dMaskMngFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!((CR_BIT(ctx, 2)
          || (R(0) = gm_u8(R(31) + AC_LAYER),
              cr_cmp_s(ctx, 0, (int32_t)R(0), 0),
              !CR_BIT(ctx, 2)))
         || (R(0) = gm_u8(R(31) + PL_AMI_LAYER), cr_cmp_u(ctx, 0, R(0), 0x1u), !CR_BIT(ctx, 2)))) {
        LFS(0, F_3700);
        STFS(sp + 28, 0);
    }
    R(3) = gm_u32(R(31) + PL_MDL_MNG);
    R(4) = LIS(PY_MDL_HIO);
    R(4) = PY_MDL_HIO;
    R(3) = gm_u32(R(3) + 4);
    R(0) = gm_u8(R(3) + 338);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(4) + R(0);
    LFS(0, R(3) + 8);
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    R(3) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    R(0) = R(3) & 0x4000000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(31) + AC_PLAYER_NO);
        R(4) = LIS(STR_WM_MR_CMNLANDSMOKE);
        R(4) = STR_WM_MR_CMNLANDSMOKE;
        R(6) = sp + 20;
        R(3) = (uint32_t)(int8_t)R(3);
        R(8) = sp + 8;
        R(5) = 0;
        R(7) = 0;
        BL(0x8004CD0Cu, hle_createPlayerEffect__3dEfFiPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        return;
    }
    R(0) = gm_u32(R(31) + PL_GROUND_TYPE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0x18000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = gm_u8(R(31) + AC_PLAYER_NO);
        R(4) = LIS(STR_WM_MR_CMNSNDLANDSMK);
        R(4) = STR_WM_MR_CMNSNDLANDSMK;
        R(6) = sp + 20;
        R(3) = (uint32_t)(int8_t)R(3);
        R(8) = sp + 8;
        R(5) = 0;
        R(7) = 0;
        BL(0x8004CCE4u, hle_createPlayerEffect__3dEfFiPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        return;
    }
    R(3) = R(31);
    BL(0x8004CCB4u, hle_fn_8004CD20);
}

/* 0x8004CE70: void daPlBase_c::setSlipOnWaterEffect(mEf::levelEffect_c *effect) - (gm_d_player_conv.c) */
static void pb_setSlipOnWaterEffect(GM_CTX) {
    I2_FN(0x8004CE70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    R(4) = -1;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_GET_TALL_TYPE);
    ctx->ctr = R(12);
    ICALL(0x8004CEA0u);
    R(6) = LIS(PB_RODATA_802EEACC);
    R(5) = LIS(STR_WM_MR_FOOT_WATER);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    LFS(0, F_10);
    R(6) = PB_RODATA_802EEACC;
    R(4) = R(31);
    LFS(2, R(6) + R(0));
    R(5) = STR_WM_MR_FOOT_WATER;
    STFS(sp + 20, 2);
    R(7) = sp + 8;
    FS(1, F(0) * F(2));
    R(9) = sp + 20;
    STFS(sp + 24, 2);
    R(6) = 0;
    R(8) = 0;
    STFS(sp + 28, 2);
    LFS(0, R(30) + AC_POS_Y);
    LFS(3, R(30) + AC_POS_Z);
    LFS(2, R(30) + AC_POS_X);
    FS(0, F(0) + F(1));
    STFS(sp + 8, 2);
    STFS(sp + 12, 0);
    STFS(sp + 16, 3);
    R(3) = gm_u8(R(30) + AC_PLAYER_NO);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x8004CF08u, hle_createPlayerEffect__3dEfFiPQ23mEf13levelEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x8004CF20: void daPlBase_c::setSlipSmokeEffect() - (gm_d_player_conv.c) */
static void pb_setSlipSmokeEffect(GM_CTX) {
    I2_FN(0x8004CF20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_GROUND_TYPE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + PL_MDL_MNG);
        R(4) = sp + 8;
        R(5) = 1;
        R(3) = gm_u32(R(3) + 4);
        BL(0x8004CF60u, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
        R(0) = gm_u32(R(31) + PL_POWERUP);
        R(4) = 0;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 1;
        }
        R(0) = gm_u32(R(31) + PL_GROUND_TYPE);
        R(5) = LIS(PB_DATA_80307F18);
        R(3) = gm_u8(R(31) + AC_PLAYER_NO);
        R(5) = PB_DATA_80307F18;
        R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
        R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(0) = R(5) + R(0);
        R(3) = (uint32_t)(int8_t)R(3);
        R(5) = gm_u32(R(4) + R(0));
        R(4) = R(31) + PL_SLIP_SMOKE_EFFECT;
        R(7) = sp + 8;
        R(6) = 0;
        R(8) = 0;
        R(9) = 0;
        BL(0x8004CFB0u, hle_createPlayerEffect_change__3dEfFiPQ23mEf13levelEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        return;
    }
    R(4) = R(3) + PL_SLIP_SMOKE_EFFECT;
    BL(0x8004CF48u, hle_fn_8004CE70);
}

/* 0x8004D040: void daPlBase_c::setTurnSmokeEffect() - (gm_d_player_conv.c) */
static void pb_setTurnSmokeEffect(GM_CTX) {
    I2_FN(0x8004D040u);
    gptr sp = gm_frame_sp;
    LFS(0, F_ZERO);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_SPEED_F);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(PB_SBSS_80429C8A);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(8) = LIS(PB_BSS_803546F8);
            R(9) = 236;
            R(6) = PB_BSS_803546F8;
            R(5) = 239;
            R(7) = 238;
            R(4) = 237;
            R(3) = 240;
            R(0) = 1;
            gm_set_u32(PB_BSS_803546F8, R(9));
            gm_set_u32((PB_BSS_803546F8 + 4), R(7));
            gm_set_u32((PB_BSS_803546F8 + 8), R(5));
            gm_set_u32((PB_BSS_803546F8 + 12), R(4));
            gm_set_u32((PB_BSS_803546F8 + 16), R(9));
            gm_set_u32((PB_BSS_803546F8 + 20), R(3));
            gm_set_u32((PB_BSS_803546F8 + 24), R(9));
            gm_set_u32((PB_BSS_803546F8 + 28), R(5));
            gm_set_u32((PB_BSS_803546F8 + 32), R(9));
            gm_set_u32((PB_BSS_803546F8 + 36), R(5));
            gm_set_u32((PB_BSS_803546F8 + 40), R(9));
            gm_set_u32((PB_BSS_803546F8 + 44), R(9));
            gm_set_u32((PB_BSS_803546F8 + 48), R(9));
            gm_set_u8(PB_SBSS_80429C8A, R(0));
        }
        R(0) = gm_u32(R(31) + PL_GROUND_TYPE);
        R(4) = LIS(PB_BSS_803546F8);
        R(4) = PB_BSS_803546F8;
        R(3) = R(31);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = 0;
        R(4) = gm_u32(R(4) + R(0));
        BL(0x8004D0E8u, hle_fn_80057F60);
    }
    R(3) = gm_u32(R(31) + PL_MDL_MNG);
    R(4) = sp + 20;
    R(5) = 1;
    R(3) = gm_u32(R(3) + 4);
    BL(0x8004D0FCu, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
    R(0) = gm_u32(R(31) + PL_GROUND_TYPE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + PL_WATER_HEIGHT);
        LFS(0, F_FOUR);
        LFS(2, R(31) + AC_POS_Y);
        FS(0, F(1) - F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 0)) {
            STFS(sp + 24, 1);
        } else {
            R(3) = R(31);
            BL(0x8004D128u, hle_fn_8004D210);
            return;
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(4) = -1;
    R(12) = gm_u32(R(12) + VT_GET_TALL_TYPE);
    ctx->ctr = R(12);
    ICALL(0x8004D148u);
    R(4) = LIS(PB_RODATA_802EEAD8);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    R(4) = PB_RODATA_802EEAD8;
    LFS(0, R(4) + R(0));
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    R(0) = gm_u8(R(31) + PL_TURN_EFFECT_FADE);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)
        || (R(3) = gm_u32(R(31) + PL_TURN_GROUND_TYPE),
            R(0) = gm_u32(R(31) + PL_GROUND_TYPE),
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0)),
            !CR_BIT(ctx, 2))) {
        R(3) = gm_u32(R(31) + PL_GROUND_TYPE);
        R(6) = LIS(PB_DATA_80308188);
        R(0) = gm_u8(R(31) + AC_DIRECTION);
        R(6) = PB_DATA_80308188;
        R(7) = rotl32(R(3), 3) & 0xFFFFFFF8u;
        R(3) = gm_u8(R(31) + AC_PLAYER_NO);
        R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(31) + PL_TURN_SMOKE_EFFECT;
        R(0) = R(6) + R(7);
        R(3) = (uint32_t)(int8_t)R(3);
        R(5) = gm_u32(R(5) + R(0));
        R(7) = sp + 20;
        R(9) = sp + 8;
        R(6) = 0;
        R(8) = 0;
        BL(0x8004D1E4u, hle_createPlayerEffect__3dEfFiPQ23dEf14followEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = gm_u32(R(31) + PL_GROUND_TYPE);
        R(0) = 1;
        gm_set_u32(R(31) + PL_TURN_GROUND_TYPE, R(3));
        gm_set_u8(R(31) + PL_TURN_EFFECT_FADE, R(0));
        return;
    }
    R(12) = gm_u32(R(31) + PL_TURN_SMOKE_EFFECT);
    R(3) = R(31) + PL_TURN_SMOKE_EFFECT;
    R(4) = sp + 20;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    R(6) = 0;
    ctx->ctr = R(12);
    ICALL(0x8004D1A0u);
}

/* 0x8004D260: void daPlBase_c::setRunFootEffect() - (gm_d_player_conv.c) */
static void pb_setRunFootEffect(GM_CTX) {
    I2_FN(0x8004D260u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(4) = STATUS_62;
    BL(0x8004D288u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)
        || (R(0) = gm_u32(R(31) + PL_GROUND_TYPE),
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1),
            (((CR_BIT(ctx, 0)
               || (cr_cmp_s(ctx, 0, (int32_t)R(0), 3), CR_BIT(ctx, 1)))
              && (cr_cmp_s(ctx, 0, (int32_t)R(0), 5), !CR_BIT(ctx, 2)))
             && (cr_cmp_s(ctx, 0, (int32_t)R(0), 7), !CR_BIT(ctx, 2)))
            && (cr_cmp_s(ctx, 0, (int32_t)R(0), 9), !CR_BIT(ctx, 2)))) {
        return;
    }
    R(3) = gm_u32(R(31) + PL_MDL_MNG);
    R(4) = sp + 20;
    R(5) = 1;
    R(3) = gm_u32(R(3) + 4);
    BL(0x8004D2D0u, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(4) = -1;
    R(12) = gm_u32(R(12) + VT_GET_TALL_TYPE);
    ctx->ctr = R(12);
    ICALL(0x8004D2E8u);
    R(6) = LIS(PB_RODATA_802EEAE4);
    R(5) = LIS(PB_DATA_80308248);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    R(4) = R(31) + PL_RUN_EFFECT;
    R(6) = PB_RODATA_802EEAE4;
    R(5) = PB_DATA_80308248;
    LFS(0, R(6) + R(0));
    R(7) = sp + 20;
    STFS(sp + 8, 0);
    R(9) = sp + 8;
    R(6) = 0;
    R(8) = 0;
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    R(0) = gm_u32(R(31) + PL_GROUND_TYPE);
    R(3) = gm_u8(R(31) + AC_PLAYER_NO);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = gm_u32(R(5) + R(0));
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x8004D338u, hle_createPlayerEffect__3dEfFiPQ23mEf13levelEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x8004D350: void daPlBase_c::setSandEffect() - (gm_d_player_conv.c) */
static void pb_setSandEffect(GM_CTX) {
    I2_FN(0x8004D350u);
    gptr sp = gm_frame_sp;
    R(4) = STATUS_4E;
    NV_R(31, LIS(STR_WM_MR_MISSHIT));
    NV_R(31, STR_WM_MR_MISSHIT);
    NV_R(30, R(3));
    BL(0x8004D378u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(30);
    R(4) = STATUS_RIDE_YOSHI;
    BL(0x8004D38Cu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + PL_NOW_BG_CROSS1);
        R(0) = R(3) & 0x18000000u;
        CR0(ctx, R(0));
        if (!((CR_BIT(ctx, 2) || (R(0) = R(3) & 0x20000000u, CR0(ctx, R(0)), !CR_BIT(ctx, 2)))
             && (R(3) = R(30),
                 R(4) = STATUS_SINK_SAND_JUMP,
                 BL(0x8004D3B8u, hle_testFlag__10daPlBase_cFi),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                 CR_BIT(ctx, 2)))) {
            R(3) = gm_u32(R(30) + PL_MDL_MNG);
            R(4) = sp + 32;
            R(5) = 8;
            R(3) = gm_u32(R(3) + 4);
            BL(0x8004D3D4u, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
            R(3) = gm_u8(R(30) + AC_PLAYER_NO);
            R(4) = R(30) + PL_QUICKSAND_SPLASH_EFFECT;
            R(5) = (STR_WM_MR_SANDDIVE_S + 32);
            R(7) = sp + 32;
            R(3) = (uint32_t)(int8_t)R(3);
            R(6) = 0;
            R(8) = 0;
            R(9) = 0;
            BL(0x8004D3F8u, hle_createPlayerEffect__3dEfFiPQ23mEf13levelEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        }
        R(0) = gm_u32(R(30) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x10000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(30);
            R(3) = sp + 20;
            BL(0x8004D410u, hle_Actor_GetVec3WithValuesAdded);
            R(3) = gm_u8(R(30) + AC_PLAYER_NO);
            R(4) = R(30) + PL_QUICKSAND_SINK_EFFECT;
            R(5) = (STR_WM_MR_SANDDIVE_S + 56);
            R(7) = sp + 20;
            R(3) = (uint32_t)(int8_t)R(3);
            R(6) = 0;
            R(8) = 0;
            R(9) = 0;
            BL(0x8004D434u, hle_createPlayerEffect__3dEfFiPQ23mEf13levelEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        }
        R(0) = gm_u32(R(30) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x18000000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)
            || (R(0) = gm_u32(R(30) + PL_OLD_BG_CROSS1),
                R(0) = R(0) & 0x18000000u,
                CR0(ctx, R(0)),
                !CR_BIT(ctx, 2))) {
            return;
        }
        LFS(2, R(30) + PL_SINK_SAND_HEIGHT);
        LFS(0, F_8);
        LFS(1, R(30) + AC_POS_Y);
        FS(0, F(2) - F(0));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)
            || (LFS(1, R(30) + PL_PREV_SPEED_Y),
                LFS(0, F_ZERO),
                cr_fcmp(ctx, 0, F(1), F(0)),
                !CR_BIT(ctx, 0))) {
            return;
        }
        LFS(0, F_MAX_FALL);
        R(3) = 2;
        cr_fcmp(ctx, 0, F(1), F(0));
        if ((CR_BIT(ctx, 0)
             || (LFS(0, F_58),
                 LFS(1, R(30) + PL_AIR_TOP_HEIGHT),
                 FS(0, F(0) + F(2)),
                 cr_fcmp(ctx, 0, F(1), F(0)),
                 CR_BIT(ctx, 1)))
            && (R(0) = gm_u32(R(30) + PL_POWERUP),
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3),
                !CR_BIT(ctx, 2))) {
            LFS(0, F_ZERO);
            R(0) = cntlzw(R(0));
            STFS(R(30) + AC_SPEED_F, 0);
            R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
        }
        LFS(2, R(30) + AC_POS_Z);
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        LFS(1, R(30) + PL_SINK_SAND_HEIGHT);
        R(3) = (STR_WM_MR_SANDDIVE_S + 20);
        LFS(0, R(30) + AC_POS_X);
        R(6) = sp + 8;
        STFS(sp + 8, 0);
        R(5) = 0;
        R(4) = gm_u32(R(3) + R(0));
        R(7) = 0;
        STFS(sp + 12, 1);
        R(8) = 0;
        STFS(sp + 16, 2);
        R(3) = gm_u8(R(30) + AC_PLAYER_NO);
        R(3) = (uint32_t)(int8_t)R(3);
        BL(0x8004D4F4u, hle_createPlayerEffect__3dEfFiPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        return;
    }
}

/* 0x8004D510: bool daPlBase_c::setSandJumpEffect() */
static void pb_setSandJumpEffect(GM_CTX) {
    I2_FN(0x8004D510u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    LFS(2, R(3) + PL_MODEL_HEIGHT);
    LFS(0, R(3) + AC_POS_Y);
    LFS(1, F_SIXTEEN);
    FS(2, F(0) + F(2));
    LFS(0, R(3) + PL_SINK_SAND_HEIGHT);
    FS(1, F(1) + F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    LFS(1, R(3) + AC_POS_Z);
    R(4) = LIS(STR_WM_MR_SANDDIVE_S_2);
    LFS(2, R(3) + AC_POS_X);
    R(4) = STR_WM_MR_SANDDIVE_S_2;
    STFS(sp + 8, 2);
    R(6) = sp + 8;
    R(5) = 0;
    R(7) = 0;
    STFS(sp + 16, 1);
    R(8) = 0;
    STFS(sp + 12, 0);
    R(3) = gm_u8(R(3) + AC_PLAYER_NO);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x8004D580u, hle_createPlayerEffect__3dEfFiPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = 1;
}

/* 0x8004D5C0: void daPlBase_c::setFootSound() - (gm_d_player_conv.c) */
static void pb_setFootSound(GM_CTX) {
    I2_FN(0x8004D5C0u);
    NV_R(31, R(3));
    BL(0x8004D5E4u, hle_fn_8004DD00);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2)
         || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1),
             R(0) = R(0) & 0x1u,
             CR0(ctx, R(0)),
             !CR_BIT(ctx, 2)))
        && (R(0) = gm_u32(DSCSTAGE_C_M_GAMEMODE),
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2),
            !CR_BIT(ctx, 2))) {
        R(3) = gm_u32(R(31) + PL_MDL_MNG);
        R(3) = gm_u32(R(3) + 4);
        BL(0x8004D610u, hle_isFootStepTiming__12dPyMdlBase_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = gm_u32(R(31) + PL_POWERUP);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(PB_SBSS_80429C8B);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                NV_R(29, LIS(PB_BSS_8035472C));
                NV_R(28, 199);
                R(12) = PB_BSS_8035472C;
                R(11) = 203;
                NV_R(30, 207);
                R(10) = 197;
                R(9) = 209;
                R(8) = 215;
                R(7) = 211;
                R(6) = 213;
                R(5) = 217;
                R(4) = 205;
                R(3) = 219;
                R(0) = 1;
                gm_set_u32(PB_BSS_8035472C, R(28));
                gm_set_u32((PB_BSS_8035472C + 4), R(30));
                gm_set_u32((PB_BSS_8035472C + 8), R(11));
                gm_set_u32((PB_BSS_8035472C + 12), R(28));
                gm_set_u32((PB_BSS_8035472C + 16), R(10));
                gm_set_u32((PB_BSS_8035472C + 20), R(9));
                gm_set_u32((PB_BSS_8035472C + 24), R(8));
                gm_set_u32((PB_BSS_8035472C + 28), R(7));
                gm_set_u32((PB_BSS_8035472C + 32), R(6));
                gm_set_u32((PB_BSS_8035472C + 36), R(11));
                gm_set_u32((PB_BSS_8035472C + 40), R(5));
                gm_set_u32((PB_BSS_8035472C + 44), R(4));
                gm_set_u32((PB_BSS_8035472C + 48), R(3));
                gm_set_u8(PB_SBSS_80429C8B, R(0));
            }
            R(0) = gm_u32(R(31) + PL_GROUND_TYPE);
            R(4) = LIS(PB_BSS_8035472C);
            R(4) = PB_BSS_8035472C;
            R(3) = R(31);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = gm_u32(R(4) + R(0));
            BL(0x8004D6CCu, hle_fn_80058110);
            return;
        }
        R(3) = R(31);
        R(4) = 225;
        BL(0x8004D630u, hle_fn_80058110);
        return;
    }
}

/* 0x8004D820: void daPlBase_c::initialDokanUnder() (the vtable's slot 133) - (gm_d_player_conv.c) */
static void pb_initialDokanUnder(GM_CTX) {
    R(4) = LIS(SID_DEMOINDOKAND);
    R(5) = 0;
    R(4) = SID_DEMOINDOKAND;
    hle_fn_8004E290(ctx, base); return;
}

/* 0x8004D840: void daPlBase_c::initialDokanRight() (the vtable's slot 135) - (gm_d_player_conv.c) */
static void pb_initialDokanRight(GM_CTX) {
    R(4) = LIS(SID_DEMOINDOKANR);
    R(5) = 0;
    R(4) = SID_DEMOINDOKANR;
    hle_fn_8004E290(ctx, base); return;
}

/* 0x8004D850: void daPlBase_c::initialDokanLeft() (the vtable's slot 136) */
static void pb_initialDokanLeft(GM_CTX) {
    R(4) = LIS(SID_DEMOINDOKANL);
    R(5) = 0;
    R(4) = SID_DEMOINDOKANL;
    hle_fn_8004E290(ctx, base); return;
}

/* 0x8004D860: void daPlBase_c::initialDokanUnderM() (the vtable's slot 137) */
static void pb_initialDokanUnderM(GM_CTX) {
    R(4) = LIS(SID_DEMOINDOKAND);
    R(5) = 2;
    R(4) = SID_DEMOINDOKAND;
    hle_fn_8004E290(ctx, base); return;
}

/* 0x8004D870: void daPlBase_c::initialDokanUperM() (the vtable's slot 138) */
static void pb_initialDokanUperM(GM_CTX) {
    R(4) = LIS(SID_DEMOINDOKANU);
    R(5) = 2;
    R(4) = SID_DEMOINDOKANU;
    hle_fn_8004E290(ctx, base); return;
}

/* 0x8004D880: void daPlBase_c::initialDokanRightM() (the vtable's slot 139) */
static void pb_initialDokanRightM(GM_CTX) {
    R(4) = LIS(SID_DEMOINDOKANR);
    R(5) = 2;
    R(4) = SID_DEMOINDOKANR;
    hle_fn_8004E290(ctx, base); return;
}

/* 0x8004D890: void daPlBase_c::initialDokanLeftM() (the vtable's slot 140) */
static void pb_initialDokanLeftM(GM_CTX) {
    R(4) = LIS(SID_DEMOINDOKANL);
    R(5) = 2;
    R(4) = SID_DEMOINDOKANL;
    hle_fn_8004E290(ctx, base); return;
}

/* 0x8004D8A0: void daPlBase_c::initialDokanDepth() (the vtable's slot 141) */
static void pb_initialDokanDepth(GM_CTX) {
    R(4) = LIS(SID_DEMOINWATERTANK);
    R(5) = 0;
    R(4) = SID_DEMOINWATERTANK;
    hle_fn_8004E290(ctx, base); return;
}

/* 0x8004D8B0: void daPlBase_c::initialDoor() (the vtable's slot 142) */
static void pb_initialDoor(GM_CTX) {
}

/* 0x8004D8C0: void daPlBase_c::initialJumpRight() (the vtable's slot 145) */
static void pb_initialJumpRight(GM_CTX) {
}

/* 0x8004D8D0: void daPlBase_c::initialJumpLeft() (the vtable's slot 146) */
static void pb_initialJumpLeft(GM_CTX) {
}

/* 0x8004D8E0: void daPlBase_c::initialVine() (the vtable's slot 144) */
static void pb_initialVine(GM_CTX) {
}

/* 0x8004D8F0: void daPlBase_c::initialFall() (the vtable's slot 143) */
static void pb_initialFall(GM_CTX) {
    I2_FN(0x8004D8F0u);
    R(4) = LIS(SID_FALL);
    R(5) = 0;
    R(4) = SID_FALL;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    ctx->ctr = R(12);
    ICALL(0x8004D920u);
    R(4) = LIS(SID_DEMONONE);
    R(3) = R(31);
    R(4) = SID_DEMONONE;
    R(5) = 0;
    BL(0x8004D934u, hle_fn_8004E290);
    LFS(0, F_MINUS_ONE);
    R(3) = R(31);
    STFS(R(31) + AC_SPEED_Y, 0);
    R(4) = 0;
    BL(0x8004D948u, hle_fn_800543E0);
}

/* 0x8004D960: void daPlBase_c::initialHipAttack() (the vtable's slot 147) */
static void pb_initialHipAttack(GM_CTX) {
    I2_FN(0x8004D960u);
    R(4) = LIS(SID_HIPATTACK);
    R(5) = 0;
    R(4) = SID_HIPATTACK;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    ctx->ctr = R(12);
    ICALL(0x8004D990u);
    R(4) = LIS(SID_DEMOWAIT);
    R(3) = R(31);
    R(4) = SID_DEMOWAIT;
    R(5) = 0;
    BL(0x8004D9A4u, hle_fn_8004E290);
}

/* 0x8004D9C0: void daPlBase_c::initialSlip() (the vtable's slot 148) - (gm_d_player_conv.c) */
static void pb_initialSlip(GM_CTX) {
    I2_FN(0x8004D9C0u);
    R(4) = STATUS_INITIAL_SLIDE;
    NV_R(31, R(3));
    BL(0x8004D9DCu, hle_setFlag__10daPlBase_cFi);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_SET_SLIP_ACTION);
    ctx->ctr = R(12);
    ICALL(0x8004D9F0u);
    R(4) = LIS(SID_DEMOWAIT);
    R(3) = R(31);
    R(4) = SID_DEMOWAIT;
    R(5) = 1;
    BL(0x8004DA04u, hle_fn_8004E290);
}

/* 0x8004DA20: void daPlBase_c::initialSwim() (the vtable's slot 149) */
static void pb_initialSwim(GM_CTX) {
}

/* 0x8004DA30: void daPlBase_c::initialTorideBoss() (the vtable's slot 152) - (gm_d_player_conv.c) */
static void pb_initialTorideBoss(GM_CTX) {
    I2_FN(0x8004DA30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_INITIAL_NORMAL);
    ctx->ctr = R(12);
    ICALL(0x8004DA54u);
    R(3) = R(31);
    BL(0x8004DA5Cu, hle_fn_80051E70);
}

/* 0x8004DA70: void daPlBase_c::initialBlockJump() (the vtable's slot 150) */
static void pb_initialBlockJump(GM_CTX) {
}

/* 0x8004DA80: void daPlBase_c::initialBlockJumpBelow() (the vtable's slot 151) */
static void pb_initialBlockJumpBelow(GM_CTX) {
}

/* 0x8004DB40: bool daPlBase_c::isDemoType(DemoType_e type) - (gm_d_player_conv.c) */
static void pb_isDemoType(GM_CTX) {
    I2_FN(0x8004DB40u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        BL(0x8004DB8Cu, hle_fn_8004DE30);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        R(3) = R(31);
        R(4) = STATUS_OUT_OF_PLAY;
        BL(0x8004DBA0u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + VT_IS_CHANGE);
        ctx->ctr = R(12);
        ICALL(0x8004DBC0u);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
    if (CR_BIT(ctx, 2)) {
        R(4) = STATUS_DEMO_NEXT_GOTO_BLOCK;
        BL(0x8004DBD8u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
        R(3) = R(31);
        BL(0x8004DBE8u, hle_fn_8004DE30);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + VT_IS_ITEM_KINOPIO);
        ctx->ctr = R(12);
        ICALL(0x8004DC08u);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        R(3) = R(31);
        R(4) = STATUS_72;
        BL(0x8004DC1Cu, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if ((!CR_BIT(ctx, 2)
             || (R(3) = R(31),
                 R(4) = STATUS_71,
                 BL(0x8004DC30u, hle_testFlag__10daPlBase_cFi),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                 !CR_BIT(ctx, 2)))
            && (R(0) = gm_u8(R(31) + PL_DEMO_STATE), cr_cmp_u(ctx, 0, R(0), 0x4u), !CR_BIT(ctx, 1))) {
            R(3) = 1;
            return;
        }
        R(3) = 0;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 5);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + VT_IS_ITEM_KINOPIO);
        ctx->ctr = R(12);
        ICALL(0x8004DC5Cu);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        R(3) = R(31);
        R(4) = STATUS_72;
        BL(0x8004DC70u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if ((!CR_BIT(ctx, 2)
             || (R(3) = R(31),
                 R(4) = STATUS_71,
                 BL(0x8004DC84u, hle_testFlag__10daPlBase_cFi),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                 !CR_BIT(ctx, 2)))
            && (R(0) = gm_u8(R(31) + PL_DEMO_STATE), cr_cmp_u(ctx, 0, R(0), 0x7u), !CR_BIT(ctx, 1))) {
            R(3) = 1;
            return;
        }
        R(3) = 0;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 6);
    if (CR_BIT(ctx, 2)) {
        R(4) = STATUS_72;
        BL(0x8004DCA8u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if ((!CR_BIT(ctx, 2)
             || (R(3) = R(31),
                 R(4) = STATUS_71,
                 BL(0x8004DCBCu, hle_testFlag__10daPlBase_cFi),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                 !CR_BIT(ctx, 2)))
            && (R(0) = gm_u8(R(31) + PL_DEMO_STATE),
                cr_cmp_s(ctx, 0, (int32_t)R(0), 8),
                CR_BIT(ctx, 2))) {
            R(3) = 1;
            return;
        }
        R(3) = 0;
        return;
    }
    R(3) = 0;
}

/* 0x8004DCF0: bool daPlBase_c::isChange() (the vtable's slot 70) */
static void pb_isChange(GM_CTX) {
    R(3) = 0;
}

/* 0x8004DF70: void daPlBase_c::changeNextScene(int param1) (the vtable's slot 71) - (gm_d_player_conv.c) */
static void pb_changeNextScene(GM_CTX) {
    I2_FN(0x8004DF70u);
    NV_R(30, R(4));
    R(4) = STATUS_64;
    NV_R(29, R(3));
    BL(0x8004DF98u, hle_setFlag__10daPlBase_cFi);
    NV_R(31, 1);
    gm_set_u32(PY_CREATE_DONE, R(31));
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    R(0) = gm_u8(R(29) + AC_PLAYER_NO);
    R(4) = (uint32_t)(int8_t)R(0);
    BL(0x8004DFB0u, hle_setCourseOutList__13daPyDemoMng_cFSc);
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    R(4) = gm_u8(R(29) + AC_PLAYER_NO);
    R(0) = gm_u32(R(3) + 112);
    R(3) = (uint32_t)(int8_t)R(4);
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(HUD_COUNT_P);
        gm_set_u8(R(3) + 25, R(31));
        R(0) = gm_u8(R(29) + AC_PLAYER_NO);
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        R(0) = (uint32_t)(int8_t)R(0);
        gm_set_u32(R(3) + 128, R(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = gm_u8(R(29) + AC_PLAYER_NO);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x8004DFF4u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = STATUS_STOP_EXECUTE;
        BL(0x8004E004u, hle_setFlag__10daPlBase_cFi);
    }
    R(3) = gm_u8(R(29) + AC_PLAYER_NO);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x8004E010u, hle_getYoshi__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(4) = STATUS_STOP_EXECUTE;
    BL(0x8004E020u, hle_setFlag__10daPlBase_cFi);
}

/* 0x8004E050: void daPlBase_c::stopOther() - (gm_d_player_conv.c) */
static void pb_stopOther(GM_CTX) {
    I2_FN(0x8004E050u);
    NV_R(31, R(3));
    BL(0x8004E068u, hle_fn_8004E040);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u8(EXEC_STOP_REQ);
    R(0) = R(0) | 0xFu;
    gm_set_u8(EXEC_STOP_REQ, R(0));
    R(0) = gm_u8(R(31) + AC_PLAYER_NO);
    R(3) = (uint32_t)(int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + AC_KIND);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = gm_u8(R(31) + AC_EXEC_STOP_MASK);
        R(0) = R(0) & 0xFBu;
        CR0(ctx, R(0));
        gm_set_u8(R(31) + AC_EXEC_STOP_MASK, R(0));
        return;
    }
    BL(0x8004E090u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 910);
        R(0) = R(0) & 0xFDu;
        CR0(ctx, R(0));
        gm_set_u8(R(3) + 910, R(0));
    }
    R(3) = gm_u8(R(31) + AC_PLAYER_NO);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x8004E0B0u, hle_getYoshi__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u8(R(3) + 910);
    R(0) = R(0) & 0xFDu;
    CR0(ctx, R(0));
    gm_set_u8(R(3) + 910, R(0));
}

/* 0x8004E280: bool daPlBase_c::setTimeOverDemo() (the vtable's slot 155) */
static void pb_setTimeOverDemo(GM_CTX) {
    R(3) = 0;
}

/* 0x8004E290: void daPlBase_c::changeDemoState(const sStateIDIf_c &stateID, int arg) -
 * (gm_d_player_conv.c) */
static void pb_changeDemoState(GM_CTX) {
    I2_FN(0x8004E290u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(4) = LIS(SID_DEMONONE);
    NV_R(29, R(3));
    R(3) = R(30);
    R(4) = SID_DEMONONE;
    R(12) = gm_u32(R(30));
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ICALL(0x8004E2D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)
        || (R(12) = gm_u32(R(29) + FB_VTABLE),
            R(3) = R(29),
            R(12) = gm_u32(R(12) + VT_IS_ITEM_KINOPIO),
            ctx->ctr = R(12),
            ICALL(0x8004E2ECu),
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
            CR_BIT(ctx, 2))) {
        R(3) = R(29);
        BL(0x8004E314u, hle_fn_8004DE50);
        R(0) = 0;
        gm_set_u32(R(29) + PL_DEMO_SUBSTATE, R(0));
        R(3) = R(29) + PL_DEMO_STATE_MGR;
        R(4) = R(30);
        gm_set_u32(R(29) + PL_DEMO_STATE_ARG, R(31));
        R(12) = gm_u32(R(29) + PL_DEMO_STATE_MGR);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ICALL(0x8004E338u);
        return;
    }
    R(4) = LIS(SID_DEMOCONTROL);
    R(3) = R(29);
    R(4) = SID_DEMOCONTROL;
    R(5) = 5;
    BL(0x8004E308u, hle_fn_8004E290);
}

/* 0x8004E360: bool daPlBase_c::executeDemoState() - (gm_d_player_conv.c) */
static void pb_executeDemoState(GM_CTX) {
    I2_FN(0x8004E360u);
    R(4) = STATUS_79;
    NV_R(31, R(3));
    BL(0x8004E37Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = gm_u32(R(31) + PL_DEMO_SUBSTATE_TIMER);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) + -1;
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE_TIMER, R(0));
    }
    R(12) = gm_u32(R(31) + PL_DEMO_STATE_MGR);
    R(3) = R(31) + PL_DEMO_STATE_MGR;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ICALL(0x8004E3A4u);
    R(3) = R(31);
    R(4) = STATUS_71;
    BL(0x8004E3B0u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + PL_DEMO_STATE_MGR);
        R(3) = R(31) + PL_DEMO_STATE_MGR;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ICALL(0x8004E3CCu);
        R(12) = gm_u32(R(3));
        R(4) = LIS(SID_DEMONONE);
        R(4) = SID_DEMONONE;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ICALL(0x8004E3E4u);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = LIS(SID_DEMOCONTROL);
            R(3) = R(31);
            R(4) = SID_DEMOCONTROL;
            R(5) = 0;
            BL(0x8004E400u, hle_fn_8004E290);
        }
    }
    R(3) = R(31);
    BL(0x8004E408u, hle_fn_8004DE30);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = STATUS_79;
        BL(0x8004E424u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
        R(3) = R(31);
        R(4) = STATUS_77;
        BL(0x8004E438u, hle_setFlag__10daPlBase_cFi);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x8004E4D0: void daPlBase_c::executeState_DemoNone() (the vtable's slot 77) - (gm_d_player_conv.c) */
static void pb_executeState_DemoNone(GM_CTX) {
    I2_FN(0x8004E4D0u);
    NV_R(31, R(3));
    R(3) = gm_u32(FADER_P);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ICALL(0x8004E4F8u);
    R(0) = R(3) + -1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x8004E510u, hle_fn_8004DE30);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x8004E520u, hle_fn_8004DEE0);
        }
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        R(4) = gm_u8(R(31) + AC_PLAYER_NO);
        R(0) = gm_u32(R(3) + 128);
        R(4) = (uint32_t)(int8_t)R(4);
        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = -1;
            gm_set_u32(R(3) + 128, R(0));
        }
    }
    R(3) = R(31);
    BL(0x8004E548u, hle_fn_8004E220);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)
        || (R(3) = R(31),
            R(4) = STATUS_SWIM,
            BL(0x8004E568u, hle_testFlag__10daPlBase_cFi),
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
            !CR_BIT(ctx, 2))) {
        R(3) = R(31) + PL_KEY;
        BL(0x8004E578u, hle_fn_8005E520);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(31) + PL_DOKAN_COUNTER_R, R(0));
        } else {
            R(3) = gm_u8(R(31) + PL_DOKAN_COUNTER_R);
            R(0) = R(3) + 1;
            gm_set_u8(R(31) + PL_DOKAN_COUNTER_R, R(0));
            R(0) = R(0) & 0xFFu;
            cr_cmp_u(ctx, 0, R(0), 0xAu);
            if (CR_BIT(ctx, 1)) {
                R(0) = 10;
                gm_set_u8(R(31) + PL_DOKAN_COUNTER_R, R(0));
            }
        }
        R(3) = R(31) + PL_KEY;
        BL(0x8004E5B4u, hle_fn_8005E510);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(31) + PL_DOKAN_COUNTER_L, R(0));
        } else {
            R(3) = gm_u8(R(31) + PL_DOKAN_COUNTER_L);
            R(0) = R(3) + 1;
            gm_set_u8(R(31) + PL_DOKAN_COUNTER_L, R(0));
            R(0) = R(0) & 0xFFu;
            cr_cmp_u(ctx, 0, R(0), 0xAu);
            if (CR_BIT(ctx, 1)) {
                R(0) = 10;
                gm_set_u8(R(31) + PL_DOKAN_COUNTER_L, R(0));
            }
        }
    } else {
        R(0) = 0;
        gm_set_u8(R(31) + PL_DOKAN_COUNTER_R, R(0));
        gm_set_u8(R(31) + PL_DOKAN_COUNTER_L, R(0));
    }
    R(0) = gm_u32(R(31) + PL_DEMO_SUBSTATE_TIMER);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_IS_ENABLE_DOKAN_IN_STATUS);
    ctx->ctr = R(12);
    ICALL(0x8004E618u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(4) = 1;
    R(12) = gm_u32(R(12) + VT_SET_DOKAN_IN);
    ctx->ctr = R(12);
    ICALL(0x8004E638u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(4) = 0;
    R(12) = gm_u32(R(12) + VT_SET_DOKAN_IN);
    ctx->ctr = R(12);
    ICALL(0x8004E658u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((!CR_BIT(ctx, 2)
         || (R(0) = gm_u8(R(31) + PL_DOKAN_COUNTER_R),
             cr_cmp_u(ctx, 0, R(0), 0xAu),
             !((CR_BIT(ctx, 0)
               || (R(0) = gm_u8(R(31) + AC_DIRECTION),
                   cr_cmp_s(ctx, 0, (int32_t)R(0), 0),
                   !CR_BIT(ctx, 2)))
              || (R(12) = gm_u32(R(31) + FB_VTABLE),
                  R(3) = R(31),
                  R(4) = 3,
                  R(12) = gm_u32(R(12) + VT_SET_DOKAN_IN),
                  ctx->ctr = R(12),
                  ICALL(0x8004E690u),
                  cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                  CR_BIT(ctx, 2)))))
        || (R(0) = gm_u8(R(31) + PL_DOKAN_COUNTER_L),
            cr_cmp_u(ctx, 0, R(0), 0xAu),
            !((CR_BIT(ctx, 0)
              || (R(0) = gm_u8(R(31) + AC_DIRECTION),
                  cr_cmp_u(ctx, 0, R(0), 0x1u),
                  !CR_BIT(ctx, 2)))
             || (R(12) = gm_u32(R(31) + FB_VTABLE),
                 R(3) = R(31),
                 R(4) = 2,
                 R(12) = gm_u32(R(12) + VT_SET_DOKAN_IN),
                 ctx->ctr = R(12),
                 ICALL(0x8004E6C8u),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                 CR_BIT(ctx, 2))))) {
        return;
    }
    R(3) = R(31) + PL_KEY;
    BL(0x8004E6D8u, hle_fn_8005E500);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_A4;
    BL(0x8004E6ECu, hle_setFlag__10daPlBase_cFi);
}

/* 0x8004E7B0: void daPlBase_c::initializeState_DemoWait() (the vtable's slot 82) - (gm_d_player_conv.c) */
static void pb_initializeState_DemoWait(GM_CTX) {
    I2_FN(0x8004E7B0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(31) + AC_PLAYER_NO);
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    R(4) = (uint32_t)(int8_t)R(0);
    BL(0x8004E7D4u, hle_checkDemoNo__13daPyDemoMng_cFSc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
        return;
    }
    R(3) = 1;
    R(0) = 0;
    gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(3));
    gm_set_u32(R(31) + PL_DEMO_SUBSTATE_TIMER, R(0));
}

/* 0x8004E810: void daPlBase_c::finalizeState_DemoWait() (the vtable's slot 84) - (gm_d_player_conv.c) */
static void pb_finalizeState_DemoWait(GM_CTX) {
}

/* 0x8004E820: void daPlBase_c::executeState_DemoWait() (the vtable's slot 83) - (gm_d_player_conv.c) */
static void pb_executeState_DemoWait(GM_CTX) {
    I2_FN(0x8004E820u);
    NV_R(31, R(3));
    R(3) = gm_u32(FADER_P);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ICALL(0x8004E848u);
    R(0) = R(3) + -1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u32(R(31) + PL_DEMO_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + AC_PLAYER_NO);
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        R(4) = (uint32_t)(int8_t)R(0);
        BL(0x8004E880u, hle_checkDemoNo__13daPyDemoMng_cFSc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = 1;
        R(0) = 10;
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(3));
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE_TIMER, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + PL_DEMO_SUBSTATE_TIMER);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        BL(0x8004E8B0u, hle_turnNextDemoNo__13daPyDemoMng_cFv);
        R(0) = gm_u32(R(31) + PL_DEMO_STATE_ARG);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = LIS(SID_DEMONONE);
            R(3) = R(31);
            R(4) = SID_DEMONONE;
            R(5) = 0;
            BL(0x8004E8DCu, hle_fn_8004E290);
            R(3) = R(31);
            BL(0x8004E8E4u, hle_fn_8004DE50);
            R(3) = R(31);
            R(4) = 0;
            BL(0x8004E8F0u, hle_fn_800543E0);
            return;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(4) = LIS(SID_DEMOCONTROL);
            R(3) = R(31);
            R(4) = SID_DEMOCONTROL;
            R(5) = 4;
            BL(0x8004E908u, hle_fn_8004E290);
            return;
        }
        return;
    }
}

/* 0x8004E920: float daPlBase_c::getWaterDokanCenterOffset(float param1) (the name by its place in NSMBW-
 * Decomp's source) */
static void pb_getWaterDokanCenterOffset(GM_CTX) {
    R(0) = gm_u8(R(3) + AC_KIND);
    LFS(4, F_SIXTEEN);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + PL_PLAYER_TYPE);
        R(4) = LIS(PB_RODATA_802EEB10);
        R(4) = PB_RODATA_802EEB10;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(4, R(4) + R(0));
    }
    LFS(3, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_CENTER_OFFS_Y);
    LFS(0, R(3) + AC_POS_Y);
    FS(2, F(3) + F(2));
    FS(2, F(2) - F(0));
    cr_fcmp(ctx, 0, F(2), F(4));
    if (!CR_BIT(ctx, 1)) {
        LFS(0, F_SIXTEEN);
        FS(0, F(0) + F(1));
        FS(1, F(0) - F(2));
        return;
    }
    FU(2) = FU(4);
    LFS(0, F_SIXTEEN);
    FS(0, F(0) + F(1));
    FS(1, F(0) - F(2));
}

/* 0x8004EA80: void daPlBase_c::executeDemoInDokan(u8 dir) - (gm_d_player_conv.c) */
static void pb_executeDemoInDokan(GM_CTX) {
    I2_FN(0x8004EA80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, R(4));
    R(0) = gm_u32(R(3) + PL_DEMO_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(FADER_P);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ICALL(0x8004EAD8u);
        R(0) = R(3) + -1;
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = gm_u8(R(31) + AC_PLAYER_NO);
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        R(4) = (uint32_t)(int8_t)R(0);
        BL(0x8004EAF8u, hle_checkDemoNo__13daPyDemoMng_cFSc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        R(4) = STATUS_INVISIBLE;
        BL(0x8004EB0Cu, hle_clearFlag__10daPlBase_cFi);
        R(3) = 1;
        R(0) = 40;
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(3));
        R(4) = 0;
        LFS(1, R(31) + PL_WARP_POS_X);
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE_TIMER, R(0));
        LFS(2, R(31) + PL_WARP_POS_Y);
        R(3) = gm_u8(R(31) + AC_LAYER);
        BL(0x8004EB30u, hle_checkWater__5dBc_cFffUcPf);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
            R(0) = R(0) | 0x4000u;
            gm_set_u32(R(31) + PL_NOW_BG_CROSS1, R(0));
        }
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x4000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = 196;
            R(5) = 0;
            BL(0x8004EC30u, hle_PlayPlayerSound);
            return;
        }
        R(12) = gm_u32(R(31) + PL_DEMO_STATE_MGR);
        R(3) = R(31) + PL_DEMO_STATE_MGR;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ICALL(0x8004EB64u);
        R(12) = gm_u32(R(3));
        R(4) = LIS(SID_DEMOINDOKANL);
        R(4) = SID_DEMOINDOKANL;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ICALL(0x8004EB7Cu);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + PL_MDL_MNG);
            R(5) = LIS(PY_MDL_HIO);
            R(5) = PY_MDL_HIO;
            LFS(3, F_ZERO);
            R(3) = gm_u32(R(3) + 4);
            R(4) = 132;
            LFS(1, (PY_MDL_HIO + 1628));
            R(12) = gm_u32(R(3));
            LFS(2, (PY_MDL_HIO + 1632));
            R(12) = gm_u32(R(12) + 92);
            ctx->ctr = R(12);
            ICALL(0x8004EBE8u);
            R(0) = gm_u32(R(31) + PL_DEMO_STATE_ARG);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(31) + AC_POS_Y);
                R(3) = R(31);
                BL(0x8004EC00u, hle_fn_8004E920);
                F(0) = frsp(F(1));
                STFS(R(31) + AC_POS_Y, 1);
                STFS(R(31) + PL_WARP_POS_Y, 0);
            }
        } else {
            R(12) = gm_u32(R(31) + PL_DEMO_STATE_MGR);
            R(3) = R(31) + PL_DEMO_STATE_MGR;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ICALL(0x8004EB98u);
            R(12) = gm_u32(R(3));
            R(4) = LIS(SID_DEMOINDOKANR);
            R(4) = SID_DEMOINDOKANR;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ICALL(0x8004EBB0u);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(31) + PL_MDL_MNG);
                R(5) = LIS(PY_MDL_HIO);
                R(5) = PY_MDL_HIO;
                LFS(3, F_ZERO);
                R(3) = gm_u32(R(3) + 4);
                R(4) = 132;
                LFS(1, (PY_MDL_HIO + 1628));
                R(12) = gm_u32(R(3));
                LFS(2, (PY_MDL_HIO + 1632));
                R(12) = gm_u32(R(12) + 92);
                ctx->ctr = R(12);
                ICALL(0x8004EBE8u);
                R(0) = gm_u32(R(31) + PL_DEMO_STATE_ARG);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                if (!CR_BIT(ctx, 2)) {
                    LFS(1, R(31) + AC_POS_Y);
                    R(3) = R(31);
                    BL(0x8004EC00u, hle_fn_8004E920);
                    F(0) = frsp(F(1));
                    STFS(R(31) + AC_POS_Y, 1);
                    STFS(R(31) + PL_WARP_POS_Y, 0);
                }
            }
        }
        R(3) = R(31);
        R(4) = 321;
        R(5) = 0;
        BL(0x8004EC1Cu, hle_PlayPlayerSound);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + PL_DEMO_SUBSTATE_TIMER);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
            BL(0x8004EC48u, hle_turnNextDemoNo__13daPyDemoMng_cFv);
            R(0) = 2;
            gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (CR_BIT(ctx, 2)) {
                R(4) = 0;
                R(3) = R(3) + PL_KEY;
                BL(0x8004ED50u, hle_fn_8005E7A0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    BL(0x8004EDA4u, hle_fn_8004E1A0);
                    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
                    R(0) = R(0) & 0x4000u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        return;
                    }
                    R(0) = gm_u32(R(31) + PL_OLD_BG_CROSS1);
                    R(0) = R(0) | 0x4000u;
                    gm_set_u32(R(31) + PL_OLD_BG_CROSS1, R(0));
                    return;
                }
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(4) = gm_u8(R(31) + AC_DIRECTION);
                R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
                ctx->ctr = R(12);
                ICALL(0x8004ED70u);
                LFS(0, F_2048);
                R(0) = R(3);
                R(3) = R(31) + AC_ANGLE_ANGLE;
                FU(0) = fctiw_bits(F(0), 1);
                R(4) = (uint32_t)(int16_t)R(0);
                st64(base, sp + 8, FU(0));
                R(5) = gm_u32(sp + 12);
                R(5) = (uint32_t)(int16_t)R(5);
                BL(0x8004ED94u, hle_fn_8015F340);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    return;
                }
                R(3) = R(31);
                BL(0x8004EDA4u, hle_fn_8004E1A0);
                R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
                R(0) = R(0) & 0x4000u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    return;
                }
                R(0) = gm_u32(R(31) + PL_OLD_BG_CROSS1);
                R(0) = R(0) | 0x4000u;
                gm_set_u32(R(31) + PL_OLD_BG_CROSS1, R(0));
                return;
            }
            return;
        }
    }
    R(3) = R(31);
    R(4) = STATUS_79;
    BL(0x8004EC5Cu, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_PROPEL_NO_ROLL;
    BL(0x8004EC68u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!((CR_BIT(ctx, 2)
          || (R(0) = R(30) + 254,
              R(0) = R(0) & 0xFFu,
              cr_cmp_u(ctx, 0, R(0), 0x1u),
              CR_BIT(ctx, 1)))
         || (LFS(2, R(31) + AC_POS_X),
             LFS(1, R(31) + PL_WARP_POS_X),
             LFS(0, F_20),
             FS(1, F(2) - F(1)),
             FU(1) = FU(1) & ~0x8000000000000000ull,
             F(1) = frsp(F(1)),
             cr_fcmp(ctx, 0, F(1), F(0)),
             CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))),
             !CR_BIT(ctx, 2)))) {
        R(3) = R(31);
        R(4) = STATUS_PROPEL_NO_ROLL;
        BL(0x8004ECB0u, hle_clearFlag__10daPlBase_cFi);
    }
    R(3) = R(31);
    R(4) = STATUS_5E;
    BL(0x8004ECBCu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!(CR_BIT(ctx, 2)
         || (LFS(2, R(31) + AC_POS_X),
             LFS(1, R(31) + PL_WARP_POS_X),
             LFS(0, F_20),
             FS(1, F(2) - F(1)),
             FU(1) = FU(1) & ~0x8000000000000000ull,
             F(1) = frsp(F(1)),
             cr_fcmp(ctx, 0, F(1), F(0)),
             CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))),
             !CR_BIT(ctx, 2)))) {
        R(3) = R(31);
        R(4) = STATUS_5E;
        BL(0x8004ECF4u, hle_clearFlag__10daPlBase_cFi);
    }
    LFS(1, F_0_75);
    R(3) = R(31);
    LFS(2, F_ZERO);
    BL(0x8004ED04u, hle_fn_8004F1C0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    LFS(1, F_0_75);
    R(3) = R(31);
    LFS(2, F_ZERO);
    BL(0x8004ED1Cu, hle_fn_8004F240);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u32(R(31) + PL_DEMO_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 3;
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
        return;
    }
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    BL(0x8004ED38u, hle_turnNextDemoNo__13daPyDemoMng_cFv);
    R(0) = 3;
    gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
}

/* 0x8004EDE0: void daPlBase_c::initDemoInDokanUD(u8 dir) */
static void pb_initDemoInDokanUD(GM_CTX) {
    I2_FN(0x8004EDE0u);
    R(5) = LIS(PY_MDL_HIO);
    LFS(3, F_ZERO);
    R(5) = PY_MDL_HIO;
    NV_R(31, R(4));
    R(4) = 0;
    NV_R(30, R(3));
    R(6) = gm_u32(R(3) + PL_MDL_MNG);
    LFS(1, (PY_MDL_HIO + 44));
    R(3) = gm_u32(R(6) + 4);
    LFS(2, (PY_MDL_HIO + 48));
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x8004EE34u);
    LFS(2, R(30) + AC_POS_X);
    cr_cmp_u(ctx, 0, R(31), 0x1u);
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(30) + AC_POS_Z);
    STFS(R(30) + PL_WARP_POS_X, 2);
    STFS(R(30) + PL_WARP_POS_Y, 1);
    STFS(R(30) + PL_WARP_POS_Z, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = STATUS_PROPEL_NO_ROLL;
        BL(0x8004EEC4u, hle_setFlag__10daPlBase_cFi);
        R(0) = gm_u8(R(30) + AC_KIND);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + PL_POWERUP);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(31, F_20);
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                if (CR_BIT(ctx, 2)) {
                    LFS(31, F_12);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, R(30) + PL_MODEL_HEIGHT);
                        LFS(0, F_8);
                        FS(31, F(0) + F(1));
                    } else {
                        LFS(31, R(30) + PL_MODEL_HEIGHT);
                    }
                }
            }
        } else {
            LFS(31, F_30);
            R(3) = R(30);
            BL(0x8004EEDCu, hle_getPlayerRideOn__9daYoshi_cCFv);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(3) + 4240);
                R(4) = gm_u32(R(3) + 5332);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = LIS(PB_RODATA_802EEB20);
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    R(3) = PB_RODATA_802EEB20;
                    LFS(31, R(3) + R(0));
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                    if (CR_BIT(ctx, 2)) {
                        LFS(31, F_30);
                    } else {
                        R(3) = LIS(PB_RODATA_802EEB30);
                        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                        R(3) = PB_RODATA_802EEB30;
                        LFS(31, R(3) + R(0));
                    }
                }
            }
        }
        FU(1) = FU(31) ^ 0x8000000000000000ull;
        LFS(2, R(30) + AC_POS_Y);
        LFS(0, F_TWO);
        FS(1, F(1) + F(2));
        FS(0, F(2) + F(0));
        STFS(R(30) + PL_WARP_POS_Y, 1);
        STFS(R(30) + AC_POS_Y, 0);
    } else {
        R(0) = gm_u32(R(30) + PL_DEMO_STATE_ARG);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, F_THIRTY_TWO);
            LFS(0, R(30) + AC_POS_Y);
            FS(0, F(1) + F(0));
            STFS(R(30) + PL_WARP_POS_Y, 0);
        } else {
            LFS(1, F_SIXTEEN);
            LFS(0, R(30) + AC_POS_Y);
            FS(0, F(1) + F(0));
            STFS(R(30) + PL_WARP_POS_Y, 0);
        }
        R(0) = gm_u8(R(30) + AC_KIND);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(30) + AC_POS_Y);
            LFS(0, F_8);
            FS(0, F(1) - F(0));
            STFS(R(30) + AC_POS_Y, 0);
        } else {
            LFS(1, R(30) + AC_POS_Y);
            LFS(0, F_SIXTEEN);
            FS(0, F(1) - F(0));
            STFS(R(30) + AC_POS_Y, 0);
        }
    }
    R(0) = gm_u8(R(30) + AC_KIND);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x8004EFACu, hle_fn_8004E980);
        return;
    }
    R(0) = 0;
    gm_set_u16(R(30) + AC_ANGLE_ANGLE, R(0));
    R(3) = R(30);
    BL(0x8004EFACu, hle_fn_8004E980);
}

/* 0x8004EFD0: void daPlBase_c::initDemoInDokanLR(u8 dir) - (gm_d_player_conv.c) */
static void pb_initDemoInDokanLR(GM_CTX) {
    I2_FN(0x8004EFD0u);
    R(5) = LIS(PY_MDL_HIO);
    LFS(3, F_ZERO);
    R(5) = PY_MDL_HIO;
    NV_R(31, R(4));
    R(4) = 131;
    NV_R(30, R(3));
    R(6) = gm_u32(R(3) + PL_MDL_MNG);
    LFS(1, (PY_MDL_HIO + 1616));
    R(3) = gm_u32(R(6) + 4);
    LFS(2, (PY_MDL_HIO + 1620));
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x8004F01Cu);
    R(3) = R(30);
    R(4) = STATUS_PROPEL_NO_ROLL;
    BL(0x8004F028u, hle_setFlag__10daPlBase_cFi);
    cr_cmp_u(ctx, 0, R(31), 0x3u);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(30) + AC_POS_X);
        LFS(0, F_8);
        FS(0, F(1) - F(0));
        STFS(R(30) + AC_POS_X, 0);
    } else {
        LFS(1, R(30) + AC_POS_X);
        LFS(0, F_8);
        FS(0, F(1) + F(0));
        STFS(R(30) + AC_POS_X, 0);
    }
    R(0) = gm_u8(R(30) + AC_KIND);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + PL_DEMO_STATE_ARG);
        R(3) = LIS(PB_RODATA_802EEB40);
        R(3) = PB_RODATA_802EEB40;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(3) + R(0));
    } else {
        LFS(1, F_THIRTY_TWO);
    }
    cr_cmp_u(ctx, 0, R(31), 0x3u);
    if (CR_BIT(ctx, 2)) {
        FU(1) = FU(1) ^ 0x8000000000000000ull;
    }
    LFS(0, R(30) + AC_POS_X);
    cr_cmp_u(ctx, 0, R(31), 0x3u);
    LFS(2, R(30) + AC_POS_Z);
    FS(0, F(0) + F(1));
    LFS(1, R(30) + AC_POS_Y);
    STFS(R(30) + PL_WARP_POS_Y, 1);
    STFS(R(30) + PL_WARP_POS_X, 0);
    STFS(R(30) + PL_WARP_POS_Z, 2);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(30) + AC_DIRECTION, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(30) + AC_DIRECTION, R(0));
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(4) = gm_u8(R(30) + AC_DIRECTION);
    R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
    ctx->ctr = R(12);
    ICALL(0x8004F0D8u);
    gm_set_u16(R(30) + AC_ANGLE_ANGLE, R(3));
    R(3) = R(30);
    BL(0x8004F0E4u, hle_fn_8004E980);
}

/* 0x8004F130: void daPlBase_c::initializeState_DemoInDokanD() (the vtable's slot 88) -
 * (gm_d_player_conv.c) */
static void pb_initializeState_DemoInDokanD(GM_CTX) {
    R(4) = 1;
    hle_fn_8004EDE0(ctx, base); return;
}

/* 0x8004F140: void daPlBase_c::finalizeState_DemoInDokanD() (the vtable's slot 90) - (gm_d_player_conv.c) */
static void pb_finalizeState_DemoInDokanD(GM_CTX) {
    hle_fn_8004EA20(ctx, base); return;
}

/* 0x8004F150: void daPlBase_c::executeState_DemoInDokanD() (the vtable's slot 89) - (gm_d_player_conv.c) */
static void pb_executeState_DemoInDokanD(GM_CTX) {
    R(4) = 1;
    hle_fn_8004EA80(ctx, base); return;
}

/* 0x8004F160: void daPlBase_c::initializeState_DemoInDokanL() (the vtable's slot 94) */
static void pb_initializeState_DemoInDokanL(GM_CTX) {
    R(4) = 2;
    hle_fn_8004EFD0(ctx, base); return;
}

/* 0x8004F170: void daPlBase_c::finalizeState_DemoInDokanL() (the vtable's slot 96) */
static void pb_finalizeState_DemoInDokanL(GM_CTX) {
    hle_fn_8004EA20(ctx, base); return;
}

/* 0x8004F180: void daPlBase_c::executeState_DemoInDokanL() (the vtable's slot 95) */
static void pb_executeState_DemoInDokanL(GM_CTX) {
    R(4) = 2;
    hle_fn_8004EA80(ctx, base); return;
}

/* 0x8004F190: void daPlBase_c::initializeState_DemoInDokanR() (the vtable's slot 91) -
 * (gm_d_player_conv.c) */
static void pb_initializeState_DemoInDokanR(GM_CTX) {
    R(4) = 3;
    hle_fn_8004EFD0(ctx, base); return;
}

/* 0x8004F1A0: void daPlBase_c::finalizeState_DemoInDokanR() (the vtable's slot 93) - (gm_d_player_conv.c) */
static void pb_finalizeState_DemoInDokanR(GM_CTX) {
    hle_fn_8004EA20(ctx, base); return;
}

/* 0x8004F1B0: void daPlBase_c::executeState_DemoInDokanR() (the vtable's slot 92) - (gm_d_player_conv.c) */
static void pb_executeState_DemoInDokanR(GM_CTX) {
    R(4) = 3;
    hle_fn_8004EA80(ctx, base); return;
}

/* 0x8004F300: bool daPlBase_c::setDokanIn(DokanDir_e dir) (the vtable's slot 157) - (gm_d_player_conv.c) */
static void pb_setDokanIn(GM_CTX) {
    I2_FN(0x8004F300u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    R(4) = STATUS_7E;
    NV_R(29, R(3));
    BL(0x8004F338u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = R(30) + -2;
        NV_R(31, 0);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 1)) {
            LFS(31, F_ZERO);
            R(3) = R(29);
            R(4) = STATUS_SWIM;
            FU(30) = FU(31);
            BL(0x8004F3D0u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(29);
                R(4) = STATUS_17;
                BL(0x8004F3F0u, hle_testFlag__10daPlBase_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    LFS(31, F_8);
                    FU(30) = FU(31);
                }
            } else {
                LFS(31, F_TWO);
                LFS(30, F_MINUS_TWO);
            }
            FU(1) = FU(31);
            R(5) = gm_u8(R(29) + AC_DIRECTION);
            FU(2) = FU(30);
            R(3) = R(29) + AC_BC;
            R(4) = R(29) + PL_WARP_POS_X;
            R(6) = sp + 8;
            BL(0x8004F41Cu, hle_checkDokanLR__5dBc_cFP7mVec3_cUcPiff);
            NV_R(31, R(3));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(29) + PL_KEY;
                BL(0x8004F374u, hle_fn_8005E500);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(29) + AC_BC;
                    R(4) = R(29) + PL_WARP_POS_X;
                    R(5) = sp + 8;
                    BL(0x8004F38Cu, hle_checkDokanDown__5dBc_cFP7mVec3_cPi);
                    NV_R(31, R(3));
                }
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(29) + PL_KEY;
                    BL(0x8004F39Cu, hle_fn_8005E4F0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(29) + AC_BC;
                        R(4) = R(29) + PL_WARP_POS_X;
                        R(5) = sp + 8;
                        BL(0x8004F3B4u, hle_checkDokanUp__5dBc_cFP7mVec3_cPi);
                        NV_R(31, R(3));
                    }
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        R(4) = gm_u32(sp + 8);
        R(3) = R(29);
        R(5) = R(30);
        BL(0x8004F438u, hle_fn_8004F480);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x8004F480: bool daPlBase_c::setDemoOutDokanAction(int entranceNextGotoID, DokanDir_e dir) -
 * (gm_d_player_conv.c) */
static void pb_setDemoOutDokanAction(GM_CTX) {
    I2_FN(0x8004F480u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    gm_set_u32(R(3) + PL_DOKAN_ENTER_NEXT_GOTO_ID, R(4));
    R(3) = gm_u32(SCSTAGE_P);
    R(4) = gm_u32(CD_P);
    R(0) = gm_u8(R(3) + 4622);
    R(0) = (uint32_t)((int32_t)R(0) * 944);
    R(3) = R(4) + R(0);
    R(0) = gm_u32(R(3) + 44);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    }
    R(0) = gm_u32(R(30) + PL_DOKAN_ENTER_NEXT_GOTO_ID);
    R(4) = R(0) & 0xFFu;
    BL(0x8004F4D8u, hle_getNextGotoByID__9dCourse_cFUc);
    R(0) = 1;
    gm_set_u32(R(30) + PL_DOKAN_MODE, R(0));
    NV_R(29, R(3));
    R(4) = gm_u16(R(3) + 16);
    R(0) = R(4) & 0x8u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(4) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 3;
            gm_set_u32(R(30) + PL_DOKAN_MODE, R(0));
        }
    } else {
        R(0) = 2;
        gm_set_u32(R(30) + PL_DOKAN_MODE, R(0));
    }
    R(0) = gm_u32(R(30) + PL_DOKAN_MODE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(SCSTAGE_P);
        R(0) = gm_u32(R(30) + PL_DOKAN_ENTER_NEXT_GOTO_ID);
        R(3) = gm_u32(HUD_COUNT_P);
        R(4) = gm_u8(R(4) + 4622);
        R(5) = R(0) & 0xFFu;
        BL(0x8004F544u, hle_fn_800CFDE0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
            R(0) = gm_u32(R(3) + 92);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(SCSTAGE_P);
                R(6) = 5;
                R(0) = gm_u32(R(30) + PL_DOKAN_ENTER_NEXT_GOTO_ID);
                R(3) = gm_u32(HUD_COUNT_P);
                R(4) = gm_u8(R(4) + 4622);
                R(5) = R(0) & 0xFFu;
                BL(0x8004F588u, hle_fn_800CFCA0);
                R(0) = gm_u8(R(29) + 11);
                cr_cmp_u(ctx, 0, R(0), 0x16u);
                if (!CR_BIT(ctx, 2)) {
                    R(4) = LIS(PB_DATA_80308450);
                    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
                    R(4) = PB_DATA_80308450;
                    R(3) = R(30);
                    R(4) = gm_u32(R(4) + R(0));
                    R(5) = 0;
                    BL(0x8004F5C8u, hle_fn_8004E290);
                    R(3) = 1;
                    return;
                }
                R(4) = LIS(SID_DEMOOUTWATERTANK);
                R(3) = R(30);
                R(4) = SID_DEMOOUTWATERTANK;
                R(5) = 0;
                BL(0x8004F5A8u, hle_fn_8004E290);
                R(3) = 1;
                return;
            }
            R(3) = 0;
            return;
        }
        R(3) = 0;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(3) + 15);
        BL(0x8004F5D8u, hle_GetRail);
        R(4) = LIS(PB_DATA_80308450);
        R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
        R(4) = PB_DATA_80308450;
        R(3) = R(30);
        R(4) = gm_u32(R(4) + R(0));
        R(5) = 0;
        BL(0x8004F5F4u, hle_fn_8004E290);
        R(3) = 1;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 11);
        cr_cmp_u(ctx, 0, R(0), 0x16u);
        if (!CR_BIT(ctx, 2)) {
            R(4) = LIS(PB_DATA_80308450);
            R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
            R(4) = PB_DATA_80308450;
            R(3) = R(30);
            R(4) = gm_u32(R(4) + R(0));
            R(5) = 0;
            BL(0x8004F63Cu, hle_fn_8004E290);
            R(3) = 1;
            return;
        }
        R(4) = LIS(SID_DEMOOUTWATERTANK);
        R(3) = R(30);
        R(5) = R(31);
        R(4) = SID_DEMOOUTWATERTANK;
        BL(0x8004F61Cu, hle_fn_8004E290);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x8004F700: void daPlBase_c::endDemoOutDokan() */
static void pb_endDemoOutDokan(GM_CTX) {
    I2_FN(0x8004F700u);
    R(4) = STATUS_PROPEL_NO_ROLL;
    NV_R(31, R(3));
    BL(0x8004F71Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_5E;
    BL(0x8004F728u, hle_clearFlag__10daPlBase_cFi);
}

/* 0x8004F740: void daPlBase_c::initDemoOutDokanUD(u8 dir) - (gm_d_player_conv.c) */
static void pb_initDemoOutDokanUD(GM_CTX) {
    I2_FN(0x8004F740u);
    R(5) = LIS(SID_WALK);
    NV_R(31, R(4));
    NV_R(30, R(3));
    gm_set_u8(R(3) + PL_DOKAN_DIR, R(4));
    R(4) = SID_WALK;
    R(5) = 0;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    ctx->ctr = R(12);
    ICALL(0x8004F77Cu);
    R(3) = gm_u32(R(30) + PL_MDL_MNG);
    R(4) = 0;
    LFS(1, F_ZERO);
    R(3) = gm_u32(R(3) + 4);
    LFS(2, F_5);
    R(12) = gm_u32(R(3));
    LFS(3, F_85);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x8004F7A4u);
    R(0) = gm_u32(R(30) + PL_DOKAN_MODE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + AC_KIND);
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, F_NEG_10);
                STFS(R(30) + PL_DOKAN_OFFSET_Y, 0);
            } else {
                LFS(0, F_NEG_16);
                STFS(R(30) + PL_DOKAN_OFFSET_Y, 0);
            }
        } else {
            LFS(0, F_TWO);
            STFS(R(30) + PL_DOKAN_OFFSET_Y, 0);
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, F_NEG_34);
            STFS(R(30) + PL_DOKAN_OFFSET_Y, 0);
        } else {
            LFS(0, F_ZERO);
            STFS(R(30) + PL_DOKAN_OFFSET_Y, 0);
        }
    }
    R(0) = gm_u32(R(30) + PL_DOKAN_MODE);
    LFS(0, F_ZERO);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    STFS(R(30) + PL_DOKAN_SHIFT_XEPSILON, 0);
    if (!(!CR_BIT(ctx, 2)
         || (R(0) = gm_u32(DAPYMNG_C_MNUM), cr_cmp_s(ctx, 0, (int32_t)R(0), 1), !CR_BIT(ctx, 2)))) {
        R(3) = R(30);
        BL(0x8004F82Cu, hle_continueFromMpPauseFix1);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + VT_INIT_DEMO_OUT_DOKAN);
    ctx->ctr = R(12);
    ICALL(0x8004F840u);
}

/* 0x8004F860: void daPlBase_c::executeDemoOutDokanUD() - (gm_d_player_conv.c) */
static void pb_executeDemoOutDokanUD(GM_CTX) {
    I2_FN(0x8004F860u);
    gptr sp = gm_frame_sp;
    NV_R(31, LIS(PB_BSS_80354210));
    NV_R(31, PB_BSS_80354210);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + PL_DEMO_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + AC_KIND);
        NV_R(31, 0);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + FB_VTABLE);
            R(4) = gm_u8(R(3) + AC_DIRECTION);
            R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
            ctx->ctr = R(12);
            ICALL(0x8004F8F4u);
            R(0) = R(3);
            R(3) = R(30) + AC_ANGLE_ANGLE;
            R(4) = (uint32_t)(int16_t)R(0);
            R(5) = 8192;
            BL(0x8004F908u, hle_fn_8015F340);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 1);
            }
        } else {
            LFS(0, F_2048);
            R(4) = 0;
            R(3) = R(3) + AC_ANGLE_ANGLE;
            FU(0) = fctiw_bits(F(0), 1);
            st64(base, sp + 8, FU(0));
            R(5) = gm_u32(sp + 12);
            R(5) = (uint32_t)(int16_t)R(5);
            BL(0x8004F8D0u, hle_fn_8015F340);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 1);
            }
        }
        LFS(1, F_ONE);
        R(3) = R(30);
        LFS(2, R(30) + PL_DOKAN_SHIFT_XEPSILON);
        BL(0x8004F924u, hle_fn_8004F1C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2) || (cr_cmp_s(ctx, 0, (int32_t)R(31), 1), !CR_BIT(ctx, 2))) {
            return;
        }
        R(3) = 1;
        R(0) = 10;
        gm_set_u32(R(30) + PL_DEMO_SUBSTATE, R(3));
        gm_set_u32(R(30) + PL_DEMO_SUBSTATE_TIMER, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        LFS(1, F_0_75);
        LFS(2, R(3) + PL_DOKAN_OFFSET_Y);
        BL(0x8004F954u, hle_fn_8004F240);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(30);
        R(4) = STATUS_5E;
        BL(0x8004F968u, hle_setFlag__10daPlBase_cFi);
        R(0) = gm_u32(R(30) + PL_DOKAN_MODE);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = SID_DEMORAILDOKAN;
            R(5) = 0;
            BL(0x8004F990u, hle_fn_8004E290);
            return;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = STATUS_INVISIBLE;
            BL(0x8004F9A0u, hle_setFlag__10daPlBase_cFi);
            R(0) = gm_u8(R(30) + PL_DOKAN_DIR);
            R(3) = 0;
            gm_set_u8(R(30) + AC_LAYER, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(30) + AC_POS_Y);
                LFS(0, F_80);
                FS(0, F(1) - F(0));
                STFS(R(30) + PL_WARP_POS_Y, 0);
                R(0) = 2;
                gm_set_u32(R(30) + PL_DEMO_SUBSTATE, R(0));
                return;
            }
            LFS(1, F_80);
            LFS(0, R(30) + AC_POS_Y);
            FS(0, F(1) + F(0));
            STFS(R(30) + PL_WARP_POS_Y, 0);
            R(0) = 2;
            gm_set_u32(R(30) + PL_DEMO_SUBSTATE, R(0));
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = 1;
        R(12) = gm_u32(R(12) + VT_CHANGE_NEXT_SCENE);
        ctx->ctr = R(12);
        ICALL(0x8004F9FCu);
        R(0) = 3;
        gm_set_u32(R(30) + PL_DEMO_SUBSTATE, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + PL_WARP_POS_Y);
        R(3) = R(3) + AC_POS_Y;
        LFS(2, F_ONE);
        BL(0x8004FA18u, hle_fn_8015F470);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = SID_WALK;
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        ctx->ctr = R(12);
        ICALL(0x8004FA3Cu);
        R(3) = R(30);
        R(4) = SID_DEMOINWATERTANK;
        R(5) = 1;
        BL(0x8004FA4Cu, hle_fn_8004E290);
        return;
    }
}

/* 0x8004FA70: void daPlBase_c::initDemoOutDokanLR(u8 dir) - (gm_d_player_conv.c) */
static void pb_initDemoOutDokanLR(GM_CTX) {
    I2_FN(0x8004FA70u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    gm_set_u8(R(3) + PL_DOKAN_DIR, R(4));
    R(4) = STATUS_SWIM;
    BL(0x8004FA98u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + PL_MDL_MNG);
        R(5) = LIS(PY_MDL_HIO);
        R(5) = PY_MDL_HIO;
        LFS(3, F_ZERO);
        R(3) = gm_u32(R(3) + 4);
        R(4) = 130;
        LFS(1, (PY_MDL_HIO + 1604));
        R(12) = gm_u32(R(3));
        LFS(2, (PY_MDL_HIO + 1608));
        R(12) = gm_u32(R(12) + 92);
        ctx->ctr = R(12);
        ICALL(0x8004FB04u);
    } else {
        R(3) = gm_u32(R(30) + PL_MDL_MNG);
        R(5) = LIS(PY_MDL_HIO);
        R(5) = PY_MDL_HIO;
        LFS(3, F_ZERO);
        R(3) = gm_u32(R(3) + 4);
        R(4) = 132;
        LFS(1, (PY_MDL_HIO + 1628));
        R(12) = gm_u32(R(3));
        LFS(2, (PY_MDL_HIO + 1632));
        R(12) = gm_u32(R(12) + 92);
        ctx->ctr = R(12);
        ICALL(0x8004FAD0u);
    }
    R(3) = R(30);
    R(4) = STATUS_PROPEL_NO_ROLL;
    BL(0x8004FB10u, hle_setFlag__10daPlBase_cFi);
    R(0) = gm_u32(R(30) + PL_DOKAN_MODE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!(!CR_BIT(ctx, 2)
         || (R(0) = gm_u32(DAPYMNG_C_MNUM), cr_cmp_s(ctx, 0, (int32_t)R(0), 1), !CR_BIT(ctx, 2)))) {
        R(3) = R(30);
        BL(0x8004FB30u, hle_continueFromMpPauseFix1);
    }
    R(3) = R(30);
    R(4) = STATUS_SWIM;
    BL(0x8004FB3Cu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)
        || (R(0) = gm_u8(R(30) + AC_KIND), cr_cmp_u(ctx, 0, R(0), 0x2u), CR_BIT(ctx, 2))) {
        cr_cmp_u(ctx, 0, R(31), 0x3u);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(30) + PL_WARP_POS_X);
            LFS(0, F_8);
            FS(0, F(1) - F(0));
            STFS(R(30) + PL_WARP_POS_X, 0);
        } else {
            LFS(1, R(30) + PL_WARP_POS_X);
            LFS(0, F_8);
            FS(0, F(1) + F(0));
            STFS(R(30) + PL_WARP_POS_X, 0);
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + VT_INIT_DEMO_OUT_DOKAN);
    ctx->ctr = R(12);
    ICALL(0x8004FB90u);
}

/* 0x8004FBB0: void daPlBase_c::executeDemoOutDokanLR() - (gm_d_player_conv.c) */
static void pb_executeDemoOutDokanLR(GM_CTX) {
    I2_FN(0x8004FBB0u);
    NV_R(31, R(3));
    NV_R(30, LIS(PB_BSS_80354210));
    NV_R(30, PB_BSS_80354210);
    R(4) = gm_u32(R(3) + PL_MDL_MNG);
    R(3) = gm_u32(R(4) + 4);
    R(3) = R(3) + 40;
    BL(0x8004FBECu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + PL_MDL_MNG);
        R(5) = LIS(PY_MDL_HIO);
        R(5) = PY_MDL_HIO;
        LFS(3, F_ZERO);
        R(3) = gm_u32(R(3) + 4);
        R(4) = 131;
        LFS(1, (PY_MDL_HIO + 1616));
        R(12) = gm_u32(R(3));
        LFS(2, (PY_MDL_HIO + 1620));
        R(12) = gm_u32(R(12) + 92);
        ctx->ctr = R(12);
        ICALL(0x8004FC24u);
    }
    R(0) = gm_u32(R(31) + PL_DEMO_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = gm_u8(R(31) + AC_DIRECTION);
        NV_R(29, 0);
        R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
        ctx->ctr = R(12);
        ICALL(0x8004FC68u);
        R(0) = R(3);
        R(3) = R(31);
        R(4) = (uint32_t)(int16_t)R(0);
        R(5) = 10;
        BL(0x8004FC7Cu, hle_fn_800474E0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(31, F_ZERO);
            R(3) = R(31);
            R(4) = STATUS_SWIM;
            BL(0x8004FC94u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(1, R(31) + PL_WARP_POS_Y);
                R(3) = R(31);
                BL(0x8004FCA8u, hle_fn_8004E920);
                LFS(0, R(31) + PL_WARP_POS_Y);
                FS(31, F(1) - F(0));
            }
            FU(2) = FU(31);
            LFS(1, F_0_75);
            R(3) = R(31);
            BL(0x8004FCC0u, hle_fn_8004F240);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(29, 1);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        LFS(1, F_0_75);
        R(3) = R(31);
        LFS(2, F_ZERO);
        BL(0x8004FCE4u, hle_fn_8004F1C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        R(4) = STATUS_5E;
        BL(0x8004FCF8u, hle_setFlag__10daPlBase_cFi);
        R(0) = gm_u32(R(31) + PL_DOKAN_MODE);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = SID_DEMORAILDOKAN;
            R(5) = 0;
            BL(0x8004FD20u, hle_fn_8004E290);
            return;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = STATUS_INVISIBLE;
            BL(0x8004FD30u, hle_setFlag__10daPlBase_cFi);
            R(4) = gm_u8(R(31) + AC_DIRECTION);
            R(5) = 0;
            R(0) = 1;
            R(3) = DIR_SPEED;
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            LFS(2, F_48);
            LFS(1, R(3) + R(4));
            LFS(0, R(31) + AC_POS_X);
            FS(1, F(2) * F(1));
            gm_set_u8(R(31) + AC_LAYER, R(5));
            gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
            FS(0, F(0) + F(1));
            STFS(R(31) + PL_WARP_POS_X, 0);
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 1;
        R(12) = gm_u32(R(12) + VT_CHANGE_NEXT_SCENE);
        ctx->ctr = R(12);
        ICALL(0x8004FD80u);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + PL_WARP_POS_X);
        R(3) = R(31) + AC_POS_X;
        LFS(2, F_ONE);
        BL(0x8004FD94u, hle_fn_8015F470);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        LFS(1, R(31) + PL_WARP_POS_Y);
        R(0) = 2;
        LFS(0, F_SIXTEEN);
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
        FS(0, F(1) - F(0));
        STFS(R(31) + PL_WARP_POS_Y, 0);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + PL_WARP_POS_Y);
        R(3) = R(31) + AC_POS_Y;
        LFS(2, F_ONE);
        BL(0x8004FDC8u, hle_fn_8015F470);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(4) = gm_u8(R(31) + AC_DIRECTION);
        R(0) = 3;
        R(3) = DIR_SPEED;
        LFS(2, F_THIRTY_TWO);
        R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        LFS(0, R(31) + AC_POS_X);
        LFS(1, R(3) + R(4));
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(R(31) + PL_WARP_POS_X, 0);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + PL_WARP_POS_X);
        R(3) = R(31) + AC_POS_X;
        LFS(2, F_ONE);
        BL(0x8004FE10u, hle_fn_8015F470);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = SID_WALK;
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        ctx->ctr = R(12);
        ICALL(0x8004FE34u);
        R(3) = R(31);
        R(4) = SID_DEMOINWATERTANK;
        R(5) = 1;
        BL(0x8004FE44u, hle_fn_8004E290);
        return;
    }
}

/* 0x8004FE70: void daPlBase_c::initializeState_DemoOutDokanU() (the vtable's slot 97) */
static void pb_initializeState_DemoOutDokanU(GM_CTX) {
    R(4) = 0;
    hle_fn_8004F740(ctx, base); return;
}

/* 0x8004FE80: void daPlBase_c::finalizeState_DemoOutDokanU() (the vtable's slot 99) */
static void pb_finalizeState_DemoOutDokanU(GM_CTX) {
    hle_fn_8004F700(ctx, base); return;
}

/* 0x8004FE90: void daPlBase_c::executeState_DemoOutDokanU() (the vtable's slot 98) */
static void pb_executeState_DemoOutDokanU(GM_CTX) {
    hle_fn_8004F860(ctx, base); return;
}

/* 0x8004FEA0: void daPlBase_c::initializeState_DemoOutDokanD() (the vtable's slot 100) -
 * (gm_d_player_conv.c) */
static void pb_initializeState_DemoOutDokanD(GM_CTX) {
    R(4) = 1;
    hle_fn_8004F740(ctx, base); return;
}

/* 0x8004FEB0: void daPlBase_c::finalizeState_DemoOutDokanD() (the vtable's slot 102) */
static void pb_finalizeState_DemoOutDokanD(GM_CTX) {
    hle_fn_8004F700(ctx, base); return;
}

/* 0x8004FEC0: void daPlBase_c::executeState_DemoOutDokanD() (the vtable's slot 101) - (gm_d_player_conv.c) */
static void pb_executeState_DemoOutDokanD(GM_CTX) {
    hle_fn_8004F860(ctx, base); return;
}

/* 0x8004FED0: void daPlBase_c::initializeState_DemoOutDokanL() (the vtable's slot 106) */
static void pb_initializeState_DemoOutDokanL(GM_CTX) {
    R(4) = 2;
    hle_fn_8004FA70(ctx, base); return;
}

/* 0x8004FEE0: void daPlBase_c::finalizeState_DemoOutDokanL() (the vtable's slot 108) */
static void pb_finalizeState_DemoOutDokanL(GM_CTX) {
    hle_fn_8004F700(ctx, base); return;
}

/* 0x8004FEF0: void daPlBase_c::executeState_DemoOutDokanL() (the vtable's slot 107) */
static void pb_executeState_DemoOutDokanL(GM_CTX) {
    hle_fn_8004FBB0(ctx, base); return;
}

/* 0x8004FF10: void daPlBase_c::finalizeState_DemoOutDokanR() (the vtable's slot 105) */
static void pb_finalizeState_DemoOutDokanR(GM_CTX) {
    hle_fn_8004F700(ctx, base); return;
}

/* 0x8004FF30: void daPlBase_c::initializeState_DemoOutDokanRoll() (the vtable's slot 109) */
static void pb_initializeState_DemoOutDokanRoll(GM_CTX) {
    I2_FN(0x8004FF30u);
    R(4) = 4;
    NV_R(31, R(3));
    BL(0x8004FF4Cu, hle_fn_8004F740);
    LFS(0, F_ZERO);
    R(0) = 1;
    gm_set_u32(R(31) + PL_DOKAN_MODE, R(0));
    R(3) = R(31) + AC_BC;
    R(4) = gm_u32(R(31) + PL_DOKAN_BG_CTR);
    R(5) = R(31) + AC_POS_X;
    STFS(R(31) + PL_DOKAN_MOVE_SPEED_X, 0);
    STFS(R(31) + PL_DOKAN_MOVE_SPEED_Y, 0);
    BL(0x8004FF70u, hle_setRideOnObjBg__5dBc_cFP9dBg_ctr_cRC7mVec3_c);
    R(3) = gm_u32(R(31) + PL_DOKAN_BG_CTR);
    R(4) = R(31) + PL_WARP_POS_X;
    BL(0x8004FF7Cu, hle_addDokanMoveDiff__9dBg_ctr_cFP7mVec3_c);
}

/* 0x8004FF90: void daPlBase_c::finalizeState_DemoOutDokanRoll() (the vtable's slot 111) */
static void pb_finalizeState_DemoOutDokanRoll(GM_CTX) {
}

/* 0x8004FFA0: void daPlBase_c::executeState_DemoOutDokanRoll() (the vtable's slot 110) */
static void pb_executeState_DemoOutDokanRoll(GM_CTX) {
    I2_FN(0x8004FFA0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3) + AC_POS_X;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + PL_DOKAN_BG_CTR);
    R(3) = R(3) + AC_BC;
    BL(0x8004FFD0u, hle_setRideOnObjBg__5dBc_cFP9dBg_ctr_cRC7mVec3_c);
    R(3) = gm_u32(R(30) + PL_DOKAN_BG_CTR);
    R(4) = R(30) + PL_WARP_POS_X;
    BL(0x8004FFDCu, hle_addDokanMoveDiff__9dBg_ctr_cFP7mVec3_c);
    R(0) = gm_u32(R(30) + PL_DEMO_SUBSTATE);
    LFS(2, R(30) + AC_POS_Z);
    LFS(1, R(30) + PL_WARP_POS_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(30) + PL_WARP_POS_X);
    STFS(sp + 60, 0);
    STFS(sp + 64, 1);
    STFS(sp + 68, 2);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + AC_KIND);
        NV_R(31, 0);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = gm_u8(R(30) + AC_DIRECTION);
            R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
            ctx->ctr = R(12);
            ICALL(0x80050064u);
            R(0) = R(3);
            R(3) = R(30) + AC_ANGLE_ANGLE;
            R(4) = (uint32_t)(int16_t)R(0);
            R(5) = 8192;
            BL(0x80050078u, hle_fn_8015F340);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 1);
            }
        } else {
            LFS(0, F_2048);
            R(3) = R(30) + AC_ANGLE_ANGLE;
            R(4) = 0;
            FU(0) = fctiw_bits(F(0), 1);
            st64(base, sp + 168, FU(0));
            R(5) = gm_u32(sp + 172);
            R(5) = (uint32_t)(int16_t)R(5);
            BL(0x8005003Cu, hle_fn_8015F340);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 1);
            }
        }
        LFS(3, sp + 68);
        R(3) = sp + 48;
        LFS(0, R(30) + AC_POS_Z);
        LFS(2, sp + 64);
        FS(3, F(3) - F(0));
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, R(30) + AC_POS_X);
        FS(2, F(2) - F(1));
        LFS(1, sp + 60);
        STFS(sp + 44, 3);
        FS(0, F(1) - F(0));
        STFS(sp + 40, 2);
        STFS(sp + 36, 0);
        STFS(sp + 48, 0);
        STFS(sp + 52, 2);
        STFS(sp + 56, 3);
        BL(0x800500C8u, hle_fn_80170980);
        LFS(3, sp + 56);
        R(3) = sp + 12;
        LFS(2, F_ONE);
        LFS(1, sp + 52);
        LFS(0, sp + 48);
        FS(6, F(3) * F(2));
        FS(7, F(1) * F(2));
        LFS(1, R(30) + AC_POS_Y);
        FS(8, F(0) * F(2));
        LFS(2, R(30) + AC_POS_X);
        LFS(0, R(30) + AC_POS_Z);
        FS(4, F(1) + F(7));
        FS(5, F(2) + F(8));
        LFS(1, sp + 64);
        FS(3, F(0) + F(6));
        LFS(2, sp + 68);
        LFS(0, sp + 60);
        STFS(R(30) + AC_POS_X, 5);
        FS(2, F(3) - F(2));
        STFS(R(30) + AC_POS_Y, 4);
        FS(1, F(4) - F(1));
        FS(0, F(5) - F(0));
        STFS(R(30) + AC_POS_Z, 3);
        STFS(sp + 24, 8);
        STFS(sp + 28, 7);
        STFS(sp + 32, 6);
        STFS(sp + 12, 0);
        STFS(sp + 16, 1);
        STFS(sp + 20, 2);
        BL(0x80050140u, PSVECMag_801C14C0);
        LFS(0, F_ONE);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2) || (cr_cmp_s(ctx, 0, (int32_t)R(31), 1), !CR_BIT(ctx, 2))) {
            return;
        }
        LFS(2, sp + 60);
        R(0) = 1;
        LFS(1, sp + 64);
        LFS(0, sp + 68);
        STFS(R(30) + AC_POS_X, 2);
        STFS(R(30) + AC_POS_Y, 1);
        STFS(R(30) + AC_POS_Z, 0);
        gm_set_u32(R(30) + PL_DEMO_SUBSTATE, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + PL_DOKAN_BG_CTR);
        R(0) = gm_u8(R(30) + AC_DIRECTION);
        R(3) = gm_u32(R(3) + 188);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        R(0) = (uint32_t)gm_s16(R(3));
        if (CR_BIT(ctx, 2)) {
            R(0) = (uint32_t)-(int32_t)R(0);
            R(0) = (uint32_t)(int16_t)R(0);
        }
        R(3) = R(30) + AC_ANGLE_X;
        R(4) = (uint32_t)(int16_t)R(0);
        R(5) = 4;
        R(6) = 4096;
        R(7) = 256;
        BL(0x800501BCu, hle_fn_8015F200);
        LFS(1, F_NEG_32);
        R(3) = R(30) + PL_DOKAN_MOVE_SPEED_Y;
        LFS(0, R(30) + PL_DOKAN_OFFSET_Y);
        LFS(2, F_0_75);
        FS(31, F(1) + F(0));
        FU(1) = FU(31);
        BL(0x800501D8u, hle_fn_8015F470);
        LFS(1, sp + 60);
        R(3) = sp + 120;
        LFS(2, sp + 64);
        LFS(3, sp + 68);
        BL(0x800501ECu, PSMTXTrans_801C0BD0);
        R(5) = gm_u32(R(30) + PL_DOKAN_BG_CTR);
        R(3) = sp + 120;
        R(4) = sp + 8;
        R(5) = gm_u32(R(5) + 188);
        R(0) = (uint32_t)gm_s16(R(5));
        gm_set_u16(sp + 8, R(0));
        BL(0x80050208u, hle_applyRotationZ__4mMtxFPs);
        LFS(1, F_ZERO);
        R(3) = sp + 72;
        LFS(2, R(30) + PL_DOKAN_MOVE_SPEED_Y);
        FU(3) = FU(1);
        BL(0x8005021Cu, PSMTXTrans_801C0BD0);
        R(3) = sp + 120;
        R(4) = sp + 72;
        R(5) = R(3);
        BL(0x8005022Cu, hle_PSMTXConcat);
        R(3) = sp + 120;
        R(4) = R(30) + AC_POS_X;
        BL(0x80050238u, hle_fn_8016F130);
        LFS(0, R(30) + PL_DOKAN_MOVE_SPEED_Y);
        cr_fcmp(ctx, 0, F(0), F(31));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = 1;
        R(12) = gm_u32(R(12) + VT_CHANGE_NEXT_SCENE);
        ctx->ctr = R(12);
        ICALL(0x80050260u);
        R(0) = 3;
        gm_set_u32(R(30) + PL_DEMO_SUBSTATE, R(0));
        R(3) = R(30);
        R(4) = STATUS_INVISIBLE;
        BL(0x80050274u, hle_setFlag__10daPlBase_cFi);
        return;
    }
}

/* 0x800502A0: void daPlBase_c::initializeState_DemoInWaterTank() (the vtable's slot 112) */
static void pb_initializeState_DemoInWaterTank(GM_CTX) {
    I2_FN(0x800502A0u);
    R(4) = STATUS_INVISIBLE;
    NV_R(31, R(3));
    BL(0x800502BCu, hle_setFlag__10daPlBase_cFi);
    R(0) = gm_u32(R(31) + PL_DEMO_STATE_ARG);
    R(5) = LIS(PY_MDL_HIO);
    gm_set_u8(R(31) + AC_DIRECTION, R(0));
    R(5) = PY_MDL_HIO;
    R(3) = gm_u32(R(31) + PL_MDL_MNG);
    R(4) = 131;
    LFS(1, (PY_MDL_HIO + 1616));
    R(3) = gm_u32(R(3) + 4);
    LFS(2, (PY_MDL_HIO + 1620));
    R(12) = gm_u32(R(3));
    LFS(3, F_ZERO);
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x800502F4u);
    R(0) = gm_u32(R(31) + PL_DEMO_STATE_ARG);
    R(4) = 0;
    gm_set_u16(R(31) + AC_ANGLE_ANGLE, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 35;
        gm_set_u32(R(31) + PL_DAMAGE_INVULN_TIMER, R(0));
        R(0) = gm_u8(R(31) + AC_PLAYER_NO);
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        R(4) = (uint32_t)(int8_t)R(0);
        BL(0x80050344u, hle_checkDemoNo__13daPyDemoMng_cFSc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
            return;
        }
        R(3) = R(31);
        BL(0x80050354u, hle_continueFromMpPauseFix1);
        R(0) = 0;
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
        return;
    }
    gm_set_u32(R(31) + PL_DAMAGE_INVULN_TIMER, R(4));
    R(3) = R(31);
    LFS(1, F_3000);
    gm_set_u8(R(31) + AC_LAYER, R(4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_SET_ZPOSITION_2);
    ctx->ctr = R(12);
    ICALL(0x80050328u);
    R(0) = 0;
    gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
}

/* 0x80050370: void daPlBase_c::finalizeState_DemoInWaterTank() (the vtable's slot 114) */
static void pb_finalizeState_DemoInWaterTank(GM_CTX) {
}

/* 0x80050380: void daPlBase_c::executeState_DemoInWaterTank() (the vtable's slot 113) */
static void pb_executeState_DemoInWaterTank(GM_CTX) {
    I2_FN(0x80050380u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_DEMO_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(FADER_P);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ICALL(0x800503C0u);
        R(0) = R(3) + -1;
        R(0) = cntlzw(R(0));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = gm_u8(R(31) + AC_PLAYER_NO);
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        R(4) = (uint32_t)(int8_t)R(0);
        BL(0x800503E0u, hle_checkDemoNo__13daPyDemoMng_cFSc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        R(4) = STATUS_INVISIBLE;
        BL(0x800503F4u, hle_clearFlag__10daPlBase_cFi);
        R(0) = 0;
        R(3) = 1;
        R(4) = 60;
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(3));
        R(3) = R(31);
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE_TIMER, R(4));
        gm_set_u32(R(31) + PL_NOW_BG_CROSS2, R(0));
        gm_set_u32(R(31) + PL_NOW_BG_CROSS1, R(0));
        BL(0x80050418u, hle_fn_80055330);
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x4000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = 196;
            R(5) = 0;
            BL(0x80050488u, hle_PlayPlayerSound);
            return;
        }
        R(3) = gm_u32(R(31) + PL_MDL_MNG);
        R(5) = LIS(PY_MDL_HIO);
        R(5) = PY_MDL_HIO;
        LFS(3, F_ZERO);
        R(3) = gm_u32(R(3) + 4);
        R(4) = 132;
        LFS(1, (PY_MDL_HIO + 1628));
        R(12) = gm_u32(R(3));
        LFS(2, (PY_MDL_HIO + 1632));
        R(12) = gm_u32(R(12) + 92);
        ctx->ctr = R(12);
        ICALL(0x80050454u);
        LFS(1, R(31) + AC_POS_Y);
        R(3) = R(31);
        BL(0x80050460u, hle_fn_8004E920);
        STFS(R(31) + AC_POS_Y, 1);
        R(3) = R(31);
        R(4) = 321;
        R(5) = 0;
        BL(0x80050474u, hle_PlayPlayerSound);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + PL_DEMO_SUBSTATE_TIMER);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        BL(0x8005049Cu, hle_fn_8004E1A0);
        return;
    }
}

/* 0x800504B0: void daPlBase_c::initializeState_DemoOutWaterTank() (the vtable's slot 115) */
static void pb_initializeState_DemoOutWaterTank(GM_CTX) {
    I2_FN(0x800504B0u);
    R(5) = LIS(PY_MDL_HIO);
    LFS(3, F_ZERO);
    R(5) = PY_MDL_HIO;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + PL_MDL_MNG);
    LFS(1, (PY_MDL_HIO + 44));
    R(3) = gm_u32(R(4) + 4);
    R(4) = 0;
    LFS(2, (PY_MDL_HIO + 48));
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x800504F4u);
    LFS(0, F_ZERO);
    R(3) = 0;
    R(0) = -32768;
    STFS(R(31) + AC_SPEED_F, 0);
    STFS(R(31) + AC_MAX_SPEED_F, 0);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    gm_set_u16(R(31) + AC_ANGLE_X, R(3));
    gm_set_u16(R(31) + AC_ANGLE_ANGLE, R(0));
}

/* 0x80050530: void daPlBase_c::finalizeState_DemoOutWaterTank() (the vtable's slot 117) */
static void pb_finalizeState_DemoOutWaterTank(GM_CTX) {
}

/* 0x80050540: void daPlBase_c::executeState_DemoOutWaterTank() (the vtable's slot 116) */
static void pb_executeState_DemoOutWaterTank(GM_CTX) {
    I2_FN(0x80050540u);
    NV_R(31, R(3));
    NV_R(30, LIS(PB_BSS_80354210));
    NV_R(30, PB_BSS_80354210);
    R(0) = gm_u32(R(3) + PL_DEMO_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + PL_WARP_POS_X);
        R(3) = R(3) + AC_POS_X;
        LFS(2, F_ONE);
        BL(0x800505A0u, hle_fn_8015F470);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = gm_u32(R(31) + PL_MDL_MNG);
        R(5) = LIS(PY_MDL_HIO);
        R(5) = PY_MDL_HIO;
        LFS(3, F_ZERO);
        R(3) = gm_u32(R(3) + 4);
        R(4) = 130;
        LFS(1, (PY_MDL_HIO + 1604));
        R(12) = gm_u32(R(3));
        LFS(2, (PY_MDL_HIO + 1608));
        R(12) = gm_u32(R(12) + 92);
        ctx->ctr = R(12);
        ICALL(0x800505D8u);
        R(3) = R(31);
        R(4) = 196;
        R(5) = 0;
        BL(0x800505E8u, hle_PlayPlayerSound);
        R(3) = 60;
        R(0) = 1;
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE_TIMER, R(3));
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + PL_MDL_MNG);
        R(3) = gm_u32(R(3) + 4);
        R(3) = R(3) + 40;
        BL(0x8005060Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + PL_MDL_MNG);
            R(5) = LIS(PY_MDL_HIO);
            R(5) = PY_MDL_HIO;
            LFS(3, F_ZERO);
            R(3) = gm_u32(R(3) + 4);
            R(4) = 131;
            LFS(1, (PY_MDL_HIO + 1616));
            R(12) = gm_u32(R(3));
            LFS(2, (PY_MDL_HIO + 1620));
            R(12) = gm_u32(R(12) + 92);
            ctx->ctr = R(12);
            ICALL(0x80050644u);
        }
        R(0) = gm_u32(R(31) + PL_DEMO_SUBSTATE_TIMER);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        R(4) = STATUS_INVISIBLE;
        BL(0x8005065Cu, hle_setFlag__10daPlBase_cFi);
        R(0) = gm_u32(R(31) + PL_DOKAN_MODE);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(4) = 1;
            R(12) = gm_u32(R(12) + VT_CHANGE_NEXT_SCENE);
            ctx->ctr = R(12);
            ICALL(0x800506FCu);
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        LFS(1, F_DOKAN_Z);
        R(12) = gm_u32(R(12) + VT_SET_ZPOSITION_2);
        ctx->ctr = R(12);
        ICALL(0x80050680u);
        R(0) = gm_u32(R(31) + PL_DEMO_STATE_ARG);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 1)) {
            R(4) = rotl32(R(0), 2) & 0x4u;
            R(3) = DIR_SPEED;
            LFS(2, F_80);
            R(0) = 4;
            LFS(1, R(3) + R(4));
            LFS(0, R(31) + AC_POS_Y);
            FS(1, F(2) * F(1));
            gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
            FS(0, F(0) - F(1));
            STFS(R(31) + PL_WARP_POS_Y, 0);
            return;
        }
        R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = DIR_SPEED;
        LFS(2, F_THIRTY_TWO);
        R(0) = 2;
        LFS(1, R(3) + R(4));
        LFS(0, R(31) + AC_POS_X);
        FS(1, F(2) * F(1));
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
        FS(0, F(0) + F(1));
        STFS(R(31) + PL_WARP_POS_X, 0);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + PL_WARP_POS_X);
        R(3) = R(3) + AC_POS_X;
        LFS(2, F_ONE);
        BL(0x80050710u, hle_fn_8015F470);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        LFS(1, F_SIXTEEN);
        R(3) = R(31);
        LFS(0, R(31) + PL_WARP_POS_Y);
        FS(1, F(1) + F(0));
        BL(0x8005072Cu, hle_fn_8004E920);
        R(0) = 3;
        STFS(R(31) + PL_WARP_POS_Y, 1);
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + PL_WARP_POS_Y);
        R(3) = R(3) + AC_POS_Y;
        LFS(2, F_ONE);
        BL(0x8005074Cu, hle_fn_8015F470);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(4) = gm_u32(R(31) + PL_DEMO_STATE_ARG);
        R(0) = 4;
        R(3) = DIR_SPEED;
        LFS(2, F_48);
        R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        LFS(0, R(31) + AC_POS_X);
        LFS(1, R(3) + R(4));
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
        FS(1, F(2) * F(1));
        FS(0, F(0) + F(1));
        STFS(R(31) + PL_WARP_POS_X, 0);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + PL_WARP_POS_X);
        R(3) = R(3) + AC_POS_X;
        LFS(2, F_ONE);
        BL(0x80050794u, hle_fn_8015F470);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        LFS(1, R(31) + PL_WARP_POS_Y);
        R(3) = R(31) + AC_POS_Y;
        LFS(2, F_ONE);
        BL(0x800507ACu, hle_fn_8015F470);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(4) = gm_u32(R(31) + PL_DEMO_STATE_ARG);
        R(3) = 1;
        R(0) = 0;
        gm_set_u8(R(31) + AC_LAYER, R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        gm_set_u16(R(31) + AC_ANGLE_ANGLE, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = SID_DEMOINDOKANL;
            R(5) = 1;
            BL(0x800507FCu, hle_fn_8004E290);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = SID_DEMOINDOKANR;
                R(5) = 1;
                BL(0x80050810u, hle_fn_8004E290);
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = SID_DEMOINDOKANU;
                    R(5) = 1;
                    BL(0x80050824u, hle_fn_8004E290);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(31);
                        R(4) = SID_DEMOINDOKAND;
                        R(5) = 1;
                        BL(0x80050838u, hle_fn_8004E290);
                    }
                }
            }
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        LFS(1, F_DOKAN_Z);
        R(12) = gm_u32(R(12) + VT_SET_ZPOSITION_2);
        ctx->ctr = R(12);
        ICALL(0x80050850u);
        return;
    }
}

/* 0x80050870: void daPlBase_c::initializeState_DemoRailDokan() (the vtable's slot 118) */
static void pb_initializeState_DemoRailDokan(GM_CTX) {
    I2_FN(0x80050870u);
    gptr sp = gm_frame_sp;
    R(4) = STATUS_INVISIBLE;
    NV_R(31, R(3));
    BL(0x80050890u, hle_setFlag__10daPlBase_cFi);
    R(3) = gm_u32(SCSTAGE_P);
    R(4) = gm_u32(CD_P);
    R(0) = gm_u8(R(3) + 4622);
    R(0) = (uint32_t)((int32_t)R(0) * 944);
    R(3) = R(4) + R(0);
    R(0) = gm_u32(R(3) + 44);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    }
    R(0) = gm_u32(R(31) + PL_DOKAN_ENTER_NEXT_GOTO_ID);
    R(4) = R(0) & 0xFFu;
    BL(0x800508C4u, hle_getNextGotoByID__9dCourse_cFUc);
    NV_R(30, R(3));
    R(3) = gm_u8(R(3) + 15);
    BL(0x800508D0u, hle_GetRail);
    R(4) = gm_u32(SCSTAGE_P);
    R(5) = gm_u32(CD_P);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = (uint32_t)((int32_t)R(0) * 944);
    R(6) = R(5) + R(0);
    R(0) = gm_u32(R(6) + 44);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(6) = 0;
    }
    R(0) = gm_u16(R(30) + 16);
    R(5) = gm_u16(R(3) + 2);
    R(4) = (uint32_t)gm_s16(R(31) + PL_RAIL_DOKAN_RAIL_INDEX);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    R(6) = gm_u32(R(6) + 60);
    R(0) = R(5) + R(4);
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(5) = R(6) + R(0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u16(R(31) + PL_RAIL_DOKAN_RAIL_INDEX, R(0));
    } else {
        R(3) = gm_u16(R(3) + 4);
        R(0) = R(3) + -2;
        gm_set_u16(R(31) + PL_RAIL_DOKAN_RAIL_INDEX, R(0));
    }
    R(4) = (uint32_t)gm_s16(R(5) + 2);
    R(3) = 0x43300000u;
    R(0) = (uint32_t)gm_s16(R(5));
    R(4) = (uint32_t)-(int32_t)R(4);
    gm_set_u32(sp + 16, R(3));
    R(4) = R(4) ^ 0x80000000u;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(4));
    FU(3) = ld64(base, D_INT_TO_FLOAT);
    FU(0) = ld64(base, sp + 16);
    gm_set_u32(sp + 28, R(0));
    FS(2, F(0) - F(3));
    LFS(0, R(31) + AC_POS_Y);
    gm_set_u32(sp + 24, R(3));
    LFS(1, R(31) + AC_POS_X);
    FS(4, F(2) - F(0));
    FU(0) = ld64(base, sp + 24);
    FS(2, F(0) - F(3));
    STFS(sp + 12, 4);
    FS(0, F(4) * F(4));
    FS(1, F(2) - F(1));
    STFS(sp + 8, 1);
    FS(1, F(1) * F(1));
    FS(1, F(1) + F(0));
    BL(0x80050998u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    LFS(2, sp + 12);
    LFS(0, sp + 8);
    FS(3, F(2) / F(1));
    LFS(2, F_TWO);
    LFS(4, F_HALF);
    FS(0, F(0) / F(1));
    FS(3, F(2) * F(3));
    FS(2, F(2) * F(0));
    FS(1, F(1) * F(4));
    STFS(R(31) + PL_DOKAN_MOVE_SPEED_Y, 3);
    STFS(R(31) + PL_DOKAN_MOVE_SPEED_X, 2);
    FU(0) = fctiw_bits(F(1), 1);
    st64(base, sp + 32, FU(0));
    R(0) = gm_u32(sp + 36);
    gm_set_u16(R(31) + PL_RAIL_DOKAN_NEXT_NODE_TIMER, R(0));
}

/* 0x800509F0: void daPlBase_c::finalizeState_DemoRailDokan() (the vtable's slot 120) */
static void pb_finalizeState_DemoRailDokan(GM_CTX) {
    R(4) = 187;
    hle_clearFlag__10daPlBase_cFi(ctx, base); return;
}

/* 0x80050A00: void daPlBase_c::setExitRailDokan() (the name by its place in NSMBW-Decomp's source) */
static void pb_setExitRailDokan(GM_CTX) {
    I2_FN(0x80050A00u);
    NV_R(31, LIS(PB_BSS_80354210));
    NV_R(31, PB_BSS_80354210);
    NV_R(30, R(3));
    R(4) = gm_u32(SCSTAGE_P);
    R(5) = gm_u32(CD_P);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = (uint32_t)((int32_t)R(0) * 944);
    R(3) = R(5) + R(0);
    R(0) = gm_u32(R(3) + 44);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    }
    R(0) = gm_u32(R(30) + PL_DOKAN_ENTER_NEXT_GOTO_ID);
    R(4) = R(0) & 0xFFu;
    BL(0x80050A54u, hle_getNextGotoByID__9dCourse_cFUc);
    R(0) = gm_u8(R(3) + 14);
    gm_set_u8(R(30) + AC_LAYER, R(0));
    R(0) = gm_u8(R(3) + 11);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = SID_DEMOINDOKANU;
        R(5) = 1;
        BL(0x80050A94u, hle_fn_8004E290);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = SID_DEMOINDOKANU;
        R(5) = 1;
        BL(0x80050AA8u, hle_fn_8004E290);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = SID_DEMOINDOKANR;
        R(5) = 1;
        BL(0x80050ABCu, hle_fn_8004E290);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = SID_DEMOINDOKANL;
        R(5) = 1;
        BL(0x80050AD0u, hle_fn_8004E290);
        return;
    }
}

/* 0x80050AF0: void daPlBase_c::executeState_DemoRailDokan() (the vtable's slot 119) */
static void pb_executeState_DemoRailDokan(GM_CTX) {
    I2_FN(0x80050AF0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x43300000u;
    NV_R(31, R(3));
    R(4) = (uint32_t)gm_s16(R(3) + PL_RAIL_DOKAN_NEXT_NODE_TIMER);
    gm_set_u32(sp + 16, R(5));
    R(4) = R(4) + -1;
    R(0) = (uint32_t)(int16_t)R(4);
    CR0(ctx, R(0));
    gm_set_u32(sp + 24, R(5));
    gm_set_u16(R(3) + PL_RAIL_DOKAN_NEXT_NODE_TIMER, R(4));
    if (!CR_BIT(ctx, 0)) {
        LFS(3, R(3) + AC_POS_X);
        LFS(2, R(3) + PL_DOKAN_MOVE_SPEED_X);
        LFS(1, R(3) + AC_POS_Y);
        LFS(0, R(3) + PL_DOKAN_MOVE_SPEED_Y);
        FS(2, F(3) + F(2));
        FS(0, F(1) + F(0));
        STFS(R(3) + AC_POS_X, 2);
        STFS(R(3) + AC_POS_Y, 0);
        return;
    }
    R(3) = gm_u32(SCSTAGE_P);
    R(4) = gm_u32(CD_P);
    R(0) = gm_u8(R(3) + 4622);
    R(0) = (uint32_t)((int32_t)R(0) * 944);
    R(3) = R(4) + R(0);
    R(0) = gm_u32(R(3) + 44);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    }
    R(0) = gm_u32(R(31) + PL_DOKAN_ENTER_NEXT_GOTO_ID);
    R(4) = R(0) & 0xFFu;
    BL(0x80050B5Cu, hle_getNextGotoByID__9dCourse_cFUc);
    NV_R(30, R(3));
    R(3) = gm_u8(R(3) + 15);
    BL(0x80050B68u, hle_GetRail);
    R(4) = gm_u32(SCSTAGE_P);
    R(5) = gm_u32(CD_P);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = (uint32_t)((int32_t)R(0) * 944);
    R(5) = R(5) + R(0);
    R(0) = gm_u32(R(5) + 44);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0;
    }
    R(0) = gm_u16(R(3) + 2);
    R(7) = 0;
    R(4) = (uint32_t)gm_s16(R(31) + PL_RAIL_DOKAN_RAIL_INDEX);
    R(5) = gm_u32(R(5) + 60);
    R(0) = R(0) + R(4);
    FU(1) = ld64(base, D_INT_TO_FLOAT);
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    UPDX(5, 0, R(0) = (uint32_t)(int16_t)ld16(base, ea_));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    FU(0) = ld64(base, sp + 16);
    FS(0, F(0) - F(1));
    STFS(R(31) + AC_POS_X, 0);
    R(0) = (uint32_t)gm_s16(R(5) + 2);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    FU(0) = ld64(base, sp + 24);
    FS(0, F(0) - F(1));
    STFS(R(31) + AC_POS_Y, 0);
    R(0) = gm_u16(R(30) + 16);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(4) + 1;
        gm_set_u16(R(31) + PL_RAIL_DOKAN_RAIL_INDEX, R(0));
        R(6) = (uint32_t)(int16_t)R(0);
        R(0) = gm_u16(R(3) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            R(7) = 1;
        }
    } else {
        R(0) = R(4) + -1;
        gm_set_u16(R(31) + PL_RAIL_DOKAN_RAIL_INDEX, R(0));
        R(6) = (uint32_t)(int16_t)R(0);
        CR0(ctx, R(6));
        if (CR_BIT(ctx, 0)) {
            R(7) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(7), 1);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(SCSTAGE_P);
        R(5) = gm_u32(CD_P);
        R(0) = gm_u8(R(4) + 4622);
        R(0) = (uint32_t)((int32_t)R(0) * 944);
        R(4) = R(5) + R(0);
        R(0) = gm_u32(R(4) + 44);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0;
        }
        R(0) = gm_u16(R(3) + 2);
        R(3) = gm_u32(R(4) + 60);
        R(0) = R(0) + R(6);
        FU(4) = ld64(base, D_INT_TO_FLOAT);
        R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
        LFS(2, R(31) + AC_POS_Y);
        R(4) = R(3) + R(0);
        LFS(0, R(31) + AC_POS_X);
        R(3) = (uint32_t)gm_s16(R(4) + 2);
        R(0) = (uint32_t)gm_s16(R(4));
        R(3) = (uint32_t)-(int32_t)R(3);
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(3));
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        FU(3) = ld64(base, sp + 16);
        FU(1) = ld64(base, sp + 24);
        FS(3, F(3) - F(4));
        FS(1, F(1) - F(4));
        FS(3, F(3) - F(2));
        FS(2, F(1) - F(0));
        STFS(sp + 12, 3);
        FS(0, F(3) * F(3));
        FS(1, F(2) * F(2));
        STFS(sp + 8, 2);
        FS(1, F(1) + F(0));
        BL(0x80050CC8u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        LFS(2, sp + 12);
        LFS(0, sp + 8);
        FS(3, F(2) / F(1));
        LFS(2, F_TWO);
        LFS(4, F_HALF);
        FS(0, F(0) / F(1));
        FS(3, F(2) * F(3));
        FS(2, F(2) * F(0));
        FS(1, F(1) * F(4));
        STFS(R(31) + PL_DOKAN_MOVE_SPEED_Y, 3);
        STFS(R(31) + PL_DOKAN_MOVE_SPEED_X, 2);
        FU(0) = fctiw_bits(F(1), 1);
        st64(base, sp + 32, FU(0));
        R(0) = gm_u32(sp + 36);
        gm_set_u16(R(31) + PL_RAIL_DOKAN_NEXT_NODE_TIMER, R(0));
        return;
    }
    R(3) = R(31);
    BL(0x80050C30u, hle_fn_80050A00);
}

/* 0x80050D40: void daPlBase_c::setObjDokanIn(dBg_ctr_c *bgCtr, mVec3_c &pos, int nextGotoID) (the name by
 * its place in NSMBW-Decomp's source) */
static void pb_setObjDokanIn(GM_CTX) {
    R(7) = R(4);
    gm_set_u32(R(3) + PL_DOKAN_BG_CTR, R(7));
    LFS(2, R(3) + AC_POS_Z);
    R(4) = R(6);
    LFS(1, R(5) + 4);
    LFS(0, R(5));
    R(5) = 4;
    STFS(R(3) + PL_WARP_POS_X, 0);
    STFS(R(3) + PL_WARP_POS_Y, 1);
    STFS(R(3) + PL_WARP_POS_Z, 2);
    R(6) = gm_u32(R(7) + 188);
    R(0) = (uint32_t)gm_s16(R(6));
    gm_set_u16(R(3) + PL_ROLL_DOKAN_ANGLE, R(0));
    hle_fn_8004F480(ctx, base); return;
}

/* 0x80050D80: bool daPlBase_c::isDispOutCheckOn() - (gm_d_player_conv.c) */
static void pb_isDispOutCheckOn(GM_CTX) {
    I2_FN(0x80050D80u);
    R(4) = STATUS_OUT_OF_PLAY;
    NV_R(31, R(3));
    BL(0x80050D9Cu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_STUNNED;
    BL(0x80050DB0u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_53;
    BL(0x80050DC4u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_GOAL_POLE_NOT_GOAL_NO_MOVE;
    BL(0x80050DD8u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_DEMO_NEXT_GOTO_BLOCK;
    BL(0x80050DECu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_8D;
    BL(0x80050E00u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80050E30: void daPlBase_c::initializeState_DemoDown() (the vtable's slot 121) */
static void pb_initializeState_DemoDown(GM_CTX) {
}

/* 0x80050E40: void daPlBase_c::finalizeState_DemoDown() (the vtable's slot 123) */
static void pb_finalizeState_DemoDown(GM_CTX) {
}

/* 0x80050E50: void daPlBase_c::executeState_DemoDown() (the vtable's slot 122) */
static void pb_executeState_DemoDown(GM_CTX) {
}

/* 0x80050E60: int daPlBase_c::setDemoGoal(mVec3_c &landPos, float goalCastleX, u8 goalType) (the vtable's
 * slot 74) */
static void pb_setDemoGoal(GM_CTX) {
    I2_FN(0x80050E60u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(3));
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(6) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    R(0) = gm_u32(R(6) + 16);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(4));
        R(4) = LIS(SID_NONE);
        STFS(R(3) + AC_POS_X, 0);
        R(4) = SID_NONE;
        R(5) = 0;
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        ctx->ctr = R(12);
        ICALL(0x80050ECCu);
        R(4) = LIS(SID_DEMOGOAL);
        R(3) = R(31);
        R(4) = SID_DEMOGOAL;
        R(5) = 0;
        BL(0x80050EE0u, hle_fn_8004E290);
        STFS(R(31) + PL_WARP_POS_X, 31);
        R(4) = gm_u8(R(31) + AC_PLAYER_NO);
        LFS(0, R(29) + 4);
        STFS(R(31) + PL_WARP_POS_Y, 0);
        R(4) = (uint32_t)(int8_t)R(4);
        LFS(1, F_80);
        LFS(0, R(29));
        FS(0, F(1) + F(0));
        STFS(R(31) + PL_WARP_POS_Z, 0);
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        BL(0x80050F0Cu, hle_setGoalDemoList__13daPyDemoMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(31) + PL_GOAL_DEMO_INDEX, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
            R(4) = 1;
            R(5) = 0;
            BL(0x80050F28u, hle_setDemoMode__13daPyDemoMng_cFQ213daPyDemoMng_c6Mode_ei);
            R(5) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
            R(3) = sp + 12;
            LFS(0, F_112);
            R(4) = sp + 8;
            gm_set_u32(R(5) + 20, R(30));
            R(6) = 1;
            FS(1, F(31) - F(0));
            LFS(0, F_5500);
            R(0) = gm_u8(R(31) + AC_PLAYER_NO);
            R(7) = -1;
            R(5) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
            R(0) = (uint32_t)(int8_t)R(0);
            gm_set_u32(R(5) + 128, R(0));
            LFS(2, R(29) + 4);
            STFS(sp + 16, 2);
            STFS(sp + 12, 1);
            STFS(sp + 20, 0);
            R(5) = gm_u8(R(31) + AC_LAYER);
            BL(0x80050F74u, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(1, F_112);
                LFS(0, sp + 8);
                FS(0, F(1) + F(0));
                STFS(sp + 16, 0);
            }
            R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
            LFS(0, sp + 12);
            STFS(R(3) + 72, 0);
            LFS(0, sp + 16);
            STFS(R(3) + 76, 0);
            LFS(0, sp + 20);
            STFS(R(3) + 80, 0);
        }
        R(3) = gm_u8(R(31) + AC_PLAYER_NO);
        NV_R(30, 0);
        R(3) = (uint32_t)(int8_t)R(3);
        BL(0x80050FB8u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!(CR_BIT(ctx, 2)
             || (R(12) = gm_u32(R(3) + 96),
                 R(12) = gm_u32(R(12) + 224),
                 ctx->ctr = R(12),
                 ICALL(0x80050FD0u),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                 CR_BIT(ctx, 2)))) {
            NV_R(30, 1);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
            R(0) = 1;
            R(4) = 8;
            gm_set_u8(R(3) + 66, R(0));
            R(3) = gm_u8(R(31) + AC_PLAYER_NO);
            R(3) = (uint32_t)(int8_t)R(3);
            BL(0x8005102Cu, hle_hideFukidashiForSession__8dGameComFii);
        } else {
            R(0) = gm_u32(R(31) + PL_GOAL_DEMO_INDEX);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!(CR_BIT(ctx, 2)
                 || (BL(0x80050FF4u, hle_getNumInGame__9daPyMng_cFv),
                     R(4) = gm_u32(R(31) + PL_GOAL_DEMO_INDEX),
                     R(0) = R(4) + 1,
                     cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3)),
                     !CR_BIT(ctx, 2)))) {
                R(3) = gm_u32(FREE_MODE_P);
                BL(0x8005100Cu, hle_OneofManySoundPlayers);
            }
        }
        BL(0x80051030u, hle_getItemKinopioNum__9daPyMng_cFv);
        NV_R(30, R(3));
        BL(0x80051038u, hle_getNumInGame__9daPyMng_cFv);
        R(4) = gm_u32(R(31) + PL_GOAL_DEMO_INDEX);
        R(3) = R(3) + R(30);
        R(0) = R(4) + 1;
        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = -1;
            return;
        }
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        BL(0x80051054u, hle_stopBgmGoalDemo__13daPyDemoMng_cFv);
        R(3) = -1;
        return;
    }
    R(3) = -1;
}

/* 0x800510F0: void daPlBase_c::stopGoalOther() */
static void pb_stopGoalOther(GM_CTX) {
    I2_FN(0x800510F0u);
    BL(0x80051104u, hle_fn_8004E040);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u8(EXEC_STOP_REQ);
    NV_R(31, 0);
    R(0) = R(0) | 0xFu;
    gm_set_u8(EXEC_STOP_REQ, R(0));
    for (;;) {
        R(3) = R(31);
        BL(0x80051124u, hle_getCtrlPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!(CR_BIT(ctx, 2)
             || (R(4) = STATUS_GOAL_POLE_TOUCHED,
                 BL(0x80051134u, hle_testFlag__10daPlBase_cFi),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                 CR_BIT(ctx, 2)))) {
            R(3) = R(31);
            BL(0x80051144u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 910);
                R(0) = R(0) & 0xFDu;
                CR0(ctx, R(0));
                gm_set_u8(R(3) + 910, R(0));
            }
            R(3) = R(31);
            BL(0x80051160u, hle_getYoshi__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 910);
                R(0) = R(0) & 0xFDu;
                CR0(ctx, R(0));
                gm_set_u8(R(3) + 910, R(0));
            }
        }
        NV_R(31, R(31) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x800511A0: void daPlBase_c::playGoalOther() */
static void pb_playGoalOther(GM_CTX) {
    I2_FN(0x800511A0u);
    NV_R(31, 0);
    R(0) = gm_u8(EXEC_STOP_REQ);
    R(0) = R(0) & 0xF0u;
    gm_set_u8(EXEC_STOP_REQ, R(0));
    for (;;) {
        R(3) = R(31);
        BL(0x800511C8u, hle_getCtrlPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!(CR_BIT(ctx, 2)
             || (R(4) = STATUS_GOAL_POLE_TOUCHED,
                 BL(0x800511D8u, hle_testFlag__10daPlBase_cFi),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                 !CR_BIT(ctx, 2)))) {
            R(3) = R(31);
            BL(0x800511E8u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 910);
                R(0) = R(0) | 0x2u;
                gm_set_u8(R(3) + 910, R(0));
            }
            R(3) = R(31);
            BL(0x80051204u, hle_getYoshi__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 910);
                R(0) = R(0) | 0x2u;
                gm_set_u8(R(3) + 910, R(0));
            }
        }
        NV_R(31, R(31) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80051240: void daPlBase_c::initDemoGoalBase() (the vtable's slot 160) */
static void pb_initDemoGoalBase(GM_CTX) {
    I2_FN(0x80051240u);
    R(4) = STATUS_GOAL_POLE_TOUCHED;
    NV_R(31, R(3));
    BL(0x8005125Cu, hle_setFlag__10daPlBase_cFi);
    R(0) = gm_u32(R(31) + PL_DEMO_STATE_ARG);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = 31;
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_START_PLAYER_VOICE);
        ctx->ctr = R(12);
        ICALL(0x80051284u);
        R(3) = R(31);
        R(4) = STATUS_7E;
        BL(0x80051290u, hle_setFlag__10daPlBase_cFi);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(4) = 0;
    R(12) = gm_u32(R(12) + VT_CLEAR_JUMP_ACTION_INFO);
    ctx->ctr = R(12);
    ICALL(0x800512A8u);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_END_STAR);
    ctx->ctr = R(12);
    ICALL(0x800512BCu);
    R(3) = R(31);
    R(4) = 0;
    R(5) = 0;
    BL(0x800512CCu, hle_fn_80051AA0);
    R(3) = gm_u32(R(31) + PL_MDL_MNG);
    R(5) = LIS(PY_MDL_HIO);
    R(5) = PY_MDL_HIO;
    LFS(3, F_ZERO);
    R(3) = gm_u32(R(3) + 4);
    R(4) = 85;
    LFS(1, (PY_MDL_HIO + 1064));
    R(12) = gm_u32(R(3));
    LFS(2, (PY_MDL_HIO + 1068));
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x800512FCu);
    R(0) = 0;
    gm_set_u16(R(31) + AC_ANGLE_X, R(0));
    R(3) = R(31);
    LFS(1, F_3000);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_SET_ZPOSITION_DIRECT);
    ctx->ctr = R(12);
    ICALL(0x8005131Cu);
    LFS(1, F_ZERO);
    LFS(0, F_MAX_FALL);
    STFS(R(31) + AC_SPEED_X, 1);
    STFS(R(31) + AC_SPEED_F, 1);
    STFS(R(31) + AC_SPEED_Y, 1);
    STFS(R(31) + AC_ACCEL_Y, 1);
    STFS(R(31) + AC_MAX_FALL_SPEED, 0);
}

/* 0x80051350: void daPlBase_c::clearJumpActionInfo(int) (the vtable's slot 257) */
static void pb_clearJumpActionInfo(GM_CTX) {
}

/* 0x80051360: void daPlBase_c::endStar() (the vtable's slot 245) */
static void pb_endStar(GM_CTX) {
}

/* 0x80051370: void daPlBase_c::finalizeDemoGoalBase() */
static void pb_finalizeDemoGoalBase(GM_CTX) {
    I2_FN(0x80051370u);
    R(4) = STATUS_GOAL_POLE_TOUCHED;
    NV_R(31, R(3));
    BL(0x8005138Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_GOAL_POLE_WAIT_BELOW_PLAYER;
    BL(0x80051398u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_GOAL_POLE_FINISHED_SLIDE_DOWN;
    BL(0x800513A4u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_GOAL_POLE_READY_FOR_JUMP_OFF;
    BL(0x800513B0u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_GOAL_POLE_TURN;
    BL(0x800513BCu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_6C;
    BL(0x800513C8u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_6D;
    BL(0x800513D4u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_6E;
    BL(0x800513E0u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_7E;
    BL(0x800513ECu, hle_clearFlag__10daPlBase_cFi);
}

/* 0x80051410: void daPlBase_c::finalizeState_DemoGoal() (the vtable's slot 129) */
static void pb_finalizeState_DemoGoal(GM_CTX) {
    hle_fn_80051370(ctx, base); return;
}

/* 0x80051490: void daPlBase_c::setDemoGoal_MultiJump() (the name by its place in NSMBW-Decomp's source) */
static void pb_setDemoGoal_MultiJump(GM_CTX) {
    I2_FN(0x80051490u);
    gptr sp = gm_frame_sp;
    R(4) = STATUS_7E;
    NV_R(31, R(3));
    BL(0x800514BCu, hle_clearFlag__10daPlBase_cFi);
    LFS(30, R(31) + AC_POS_Z);
    R(3) = R(31);
    LFS(31, R(31) + AC_POS_Y);
    BL(0x800514CCu, hle_fn_80051420);
    STFS(sp + 8, 1);
    R(3) = sp + 8;
    R(4) = sp + 12;
    R(6) = 1;
    STFS(sp + 12, 31);
    R(7) = -1;
    STFS(sp + 16, 30);
    R(5) = gm_u8(R(31) + AC_LAYER);
    BL(0x800514F0u, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
    R(3) = 16384;
    R(0) = 4;
    gm_set_u16(R(31) + AC_ANGLE_ANGLE, R(3));
    R(5) = LIS(PY_MDL_HIO);
    R(3) = gm_u32(R(31) + PL_MDL_MNG);
    R(5) = PY_MDL_HIO;
    gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
    R(4) = 88;
    LFS(3, F_ZERO);
    R(3) = gm_u32(R(3) + 4);
    LFS(1, (PY_MDL_HIO + 1100));
    R(12) = gm_u32(R(3));
    LFS(2, (PY_MDL_HIO + 1104));
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ICALL(0x80051530u);
    R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
    R(0) = gm_u32(R(3) + 28);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, F_4_928);
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x80051564u, hle_fn_80051B40);
        return;
    }
    LFS(1, F_5_128);
    R(3) = R(31);
    R(4) = sp + 8;
    BL(0x80051550u, hle_fn_80051B40);
}

/* 0x80051590: void daPlBase_c::executeDemoGoal_Pole() */
static void pb_executeDemoGoal_Pole(GM_CTX) {
    I2_FN(0x80051590u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + PL_DEMO_STATE);
    R(0) = (uint32_t)(int8_t)R(0);
    cr_cmp_u(ctx, 0, R(0), 0x8u);
    if (CR_BIT(ctx, 1)) {
        return;
    }
    R(4) = LIS(PB_DATA_80308464);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = PB_DATA_80308464;
    R(4) = gm_u32(R(4) + R(0));
    ctx->ctr = R(4);
    switch (ctx->ctr) {
    case 0x800515CCu: {
        R(4) = -16384;
        R(5) = 10;
        BL(0x800515D8u, hle_fn_800474E0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = gm_u32(R(31) + PL_MDL_MNG);
        R(3) = gm_u32(R(3) + 4);
        R(3) = R(3) + 40;
        BL(0x800515F0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = 1;
        gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
        R(3) = gm_u32(R(31) + PL_MDL_MNG);
        R(5) = LIS(PY_MDL_HIO);
        R(5) = PY_MDL_HIO;
        LFS(3, F_ZERO);
        R(3) = gm_u32(R(3) + 4);
        R(4) = 86;
        LFS(1, (PY_MDL_HIO + 1076));
        R(12) = gm_u32(R(3));
        LFS(2, (PY_MDL_HIO + 1080));
        R(12) = gm_u32(R(12) + 92);
        ctx->ctr = R(12);
        ICALL(0x80051630u);
        R(3) = R(31);
        R(4) = STATUS_GOAL_POLE_WAIT_BELOW_PLAYER;
        BL(0x8005163Cu, hle_setFlag__10daPlBase_cFi);
        return;
    }
    case 0x80051640u: {
        R(4) = STATUS_GOAL_POLE_CAN_SLIDE;
        BL(0x80051648u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(4) = gm_u8(R(31) + AC_PLAYER_NO);
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        R(4) = (uint32_t)(int8_t)R(4);
        BL(0x80051660u, hle_getPoleBelowPlayer__13daPyDemoMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
        if (((CR_BIT(ctx, 2)
              || (BL(0x8005166Cu, hle_getCtrlPlayer__9daPyMng_cFi),
                  cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                  CR_BIT(ctx, 2)))
             || (LFS(2, R(3) + 4144),
                 LFS(0, F_0_7),
                 LFS(1, R(3) + 176),
                 FS(2, F(0) * F(2)),
                 LFS(0, R(31) + AC_POS_Y),
                 FS(1, F(1) + F(2)),
                 cr_fcmp(ctx, 0, F(0), F(1)),
                 CR_BIT(ctx, 1)))
            || (R(4) = STATUS_GOAL_POLE_FINISHED_SLIDE_DOWN,
                BL(0x8005169Cu, hle_testFlag__10daPlBase_cFi),
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                !CR_BIT(ctx, 2))) {
            R(0) = 2;
            gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
            R(3) = R(31);
            R(4) = STATUS_GOAL_POLE_WAIT_BELOW_PLAYER;
            BL(0x800516B8u, hle_clearFlag__10daPlBase_cFi);
            R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
            LFS(0, F_NEG_1_9);
            R(0) = gm_u32(R(3) + 16);
            R(0) = R(0) | 0x1u;
            gm_set_u32(R(3) + 16, R(0));
            STFS(R(31) + AC_SPEED_Y, 0);
            return;
        }
        return;
    }
    case 0x800516D4u: {
        LFS(2, R(3) + AC_POS_Y);
        LFS(1, R(3) + AC_SPEED_Y);
        LFS(0, R(3) + PL_GOAL_POLE_END_Y);
        FS(1, F(2) + F(1));
        STFS(R(3) + AC_POS_Y, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        STFS(R(3) + AC_POS_Y, 0);
        R(4) = STATUS_GOAL_POLE_FINISHED_SLIDE_DOWN;
        BL(0x800516FCu, hle_setFlag__10daPlBase_cFi);
        LFS(3, F_ZERO);
        R(0) = 3;
        STFS(R(31) + AC_SPEED_Y, 3);
        R(5) = LIS(PY_MDL_HIO);
        R(3) = gm_u32(R(31) + PL_MDL_MNG);
        R(5) = PY_MDL_HIO;
        gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
        R(4) = 87;
        R(3) = gm_u32(R(3) + 4);
        LFS(1, (PY_MDL_HIO + 1088));
        R(12) = gm_u32(R(3));
        LFS(2, (PY_MDL_HIO + 1092));
        R(12) = gm_u32(R(12) + 92);
        ctx->ctr = R(12);
        ICALL(0x80051738u);
        return;
    }
    case 0x8005173Cu: {
        R(4) = STATUS_GOAL_POLE_READY_FOR_JUMP_OFF;
        BL(0x80051744u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        BL(0x80051754u, hle_fn_80051490);
        return;
    }
    case 0x80051758u: {
        BL(0x8005175Cu, hle_fn_80051BD0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = 5;
        gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
        R(3) = gm_u32(R(31) + PL_MDL_MNG);
        R(5) = LIS(PY_MDL_HIO);
        R(5) = PY_MDL_HIO;
        LFS(3, F_ZERO);
        R(3) = gm_u32(R(3) + 4);
        R(4) = 89;
        LFS(1, (PY_MDL_HIO + 1112));
        R(12) = gm_u32(R(3));
        LFS(2, (PY_MDL_HIO + 1116));
        R(12) = gm_u32(R(12) + 92);
        ctx->ctr = R(12);
        ICALL(0x8005179Cu);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + VT_SET_LAND_SE);
        ctx->ctr = R(12);
        ICALL(0x800517B0u);
        return;
    }
    case 0x800517B4u: {
        R(3) = gm_u32(R(3) + PL_MDL_MNG);
        R(3) = gm_u32(R(3) + 4);
        R(3) = R(3) + 40;
        BL(0x800517C4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = gm_u32(R(31) + PL_MDL_MNG);
        R(5) = LIS(PY_MDL_HIO);
        R(5) = PY_MDL_HIO;
        LFS(3, F_ZERO);
        R(3) = gm_u32(R(3) + 4);
        R(4) = 143;
        LFS(1, (PY_MDL_HIO + 1760));
        R(12) = gm_u32(R(3));
        LFS(2, (PY_MDL_HIO + 1764));
        R(12) = gm_u32(R(12) + 92);
        ctx->ctr = R(12);
        ICALL(0x800517FCu);
        R(3) = 6;
        R(0) = 5;
        gm_set_u8(R(31) + PL_DEMO_STATE, R(3));
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE_TIMER, R(0));
        return;
    }
    case 0x80051810u: {
        R(0) = gm_u32(R(3) + PL_DEMO_SUBSTATE_TIMER);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(4) = STATUS_GOAL_POLE_TURN;
        BL(0x80051824u, hle_setFlag__10daPlBase_cFi);
        R(0) = 7;
        gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
        return;
    }
    case 0x80051830u: {
        R(4) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        R(0) = gm_u32(R(4) + 16);
        R(0) = R(0) & 0x8u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(4) = 0;
        R(5) = 10;
        BL(0x8005184Cu, hle_fn_800474E0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = 7;
        R(0) = 8;
        gm_set_u32(R(31) + PL_DEMO_SUBSTATE_TIMER, R(3));
        gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
        return;
    }
    case 0x80051868u: {
        R(0) = gm_u32(R(3) + PL_DEMO_SUBSTATE_TIMER);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(4) = 1;
        R(5) = 0;
        BL(0x80051880u, hle_fn_80051AA0);
        return;
    }
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
    }
}

/* 0x80051930: void daPlBase_c::executeDemoGoal_KimePose() */
static void pb_executeDemoGoal_KimePose(GM_CTX) {
    I2_FN(0x80051930u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + PL_KIME_POSE_MODE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!((CR_BIT(ctx, 2)
          || (R(3) = gm_u32(R(3) + PL_MDL_MNG),
              LFS(1, F_107),
              R(3) = gm_u32(R(3) + 4),
              R(3) = R(3) + 40,
              BL(0x80051968u, hle_querySomething__Q23m3d6fanm_cFv),
              cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
              CR_BIT(ctx, 2)))
         || (R(3) = gm_u8(R(30) + AC_PLAYER_NO),
             R(3) = (uint32_t)(int8_t)R(3),
             BL(0x8005197Cu, hle_getPlayer__9daPyMng_cFi),
             cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
             NV_R(31, R(3)),
             CR_BIT(ctx, 2)))) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 224);
        ctx->ctr = R(12);
        ICALL(0x80051998u);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(DINFO_C_MGAMEFLAG);
            R(0) = R(3) & 0x10u;
            CR0(ctx, R(0));
            if (!(CR_BIT(ctx, 2) || (R(0) = R(3) & 0x40u, CR0(ctx, R(0)), CR_BIT(ctx, 2)))) {
                R(0) = gm_u32(R(30) + PL_GOAL_DEMO_INDEX);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(SND_AUDIO_MGR_P);
                    R(4) = 594;
                    R(5) = 1;
                    BL(0x80051A24u, hle_startSystemSe__11SndAudioMgrFUiUl);
                }
                R(0) = gm_u32(R(30) + PL_GOAL_TOUCH_ORDER);
                R(5) = LIS(PB_RODATA_802EEB50);
                R(4) = gm_u8(R(30) + AC_PLAYER_NO);
                R(5) = PB_RODATA_802EEB50;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = gm_u32(FREE_MODE_P);
                R(5) = gm_u32(R(5) + R(0));
                R(4) = (uint32_t)(int8_t)R(4);
                BL(0x80051A48u, hle_fn_800CEA70);
            }
        } else {
            R(3) = gm_u32(R(30) + PL_KIME_POSE_MODE);
            R(0) = R(3) + -2;
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 1)) {
                R(0) = gm_u32(R(31) + 4240);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(5) = gm_u8(R(30) + AC_PLAYER_NO);
                    R(4) = 9;
                    R(3) = gm_u32(SCOREMNG_P);
                    R(6) = 1;
                    R(5) = (uint32_t)(int8_t)R(5);
                    BL(0x800519F0u, hle_fn_800e25a0__11dScoreMng_cFUlii);
                } else {
                    R(5) = gm_u8(R(30) + AC_PLAYER_NO);
                    R(4) = 8;
                    R(3) = gm_u32(SCOREMNG_P);
                    R(6) = 1;
                    R(5) = (uint32_t)(int8_t)R(5);
                    BL(0x800519D4u, hle_fn_800e25a0__11dScoreMng_cFUlii);
                }
            }
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(4) = 0;
    R(12) = gm_u32(R(12) + VT_UPDATE_DEMO_KIME_POSE);
    ctx->ctr = R(12);
    ICALL(0x80051A60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(30);
    R(4) = 1;
    R(5) = 0;
    BL(0x80051A78u, hle_fn_80051AA0);
}

/* 0x80051A90: void daPlBase_c::executeDemoGoal_Run() (the vtable's slot 161) */
static void pb_executeDemoGoal_Run(GM_CTX) {
}

/* 0x80051BD0: bool daPlBase_c::calcGoalJump() (the name by its place in NSMBW-Decomp's source) */
static void pb_calcGoalJump(GM_CTX) {
    I2_FN(0x80051BD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_GOAL_JUMP_FRAME_COUNT);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(0) ^ 0x80000000u;
        R(0) = 0x43300000u;
        LFS(1, R(3) + PL_GOAL_JUMP_TARGET_X);
        UPD(3, 172, F(0) = ctx->ps1[0] = ldfs(base, ea_));
        gm_set_u32(sp + 12, R(4));
        FU(2) = ld64(base, D_INT_TO_FLOAT);
        FS(3, F(1) - F(0));
        gm_set_u32(sp + 8, R(0));
        FU(0) = ld64(base, sp + 8);
        FS(0, F(0) - F(2));
        FS(2, F(3) / F(0));
        BL(0x80051C20u, hle_fn_8015F470);
        R(3) = gm_u32(R(31) + PL_GOAL_JUMP_FRAME_COUNT);
        R(0) = R(3) + -1;
        gm_set_u32(R(31) + PL_GOAL_JUMP_FRAME_COUNT, R(0));
    }
    LFS(2, F_GOAL_JUMP_ACCEL);
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_MAX_FALL);
    FS(1, F(1) + F(2));
    STFS(R(31) + AC_ACCEL_Y, 2);
    STFS(R(31) + AC_SPEED_Y, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    LFS(1, R(31) + AC_POS_Y);
    LFS(2, R(31) + AC_SPEED_Y);
    LFS(0, F_ZERO);
    FS(1, F(1) + F(2));
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(31) + AC_POS_Y, 1);
    if (!CR_BIT(ctx, 0)
        || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1),
            R(0) = R(0) & 0x1u,
            CR0(ctx, R(0)),
            CR_BIT(ctx, 2))) {
        R(3) = 0;
        return;
    }
    LFS(2, R(31) + PL_GOAL_JUMP_TARGET_X);
    R(3) = 1;
    LFS(1, R(31) + PL_GOAL_JUMP_TARGET_Y);
    LFS(0, R(31) + PL_GOAL_JUMP_TARGET_Z);
    STFS(R(31) + AC_POS_X, 2);
    STFS(R(31) + AC_POS_Y, 1);
    STFS(R(31) + AC_POS_Z, 0);
}

/* 0x80051CB0: void daPlBase_c::initDemoKimePose() (the name by its place in NSMBW-Decomp's source) */
static void pb_initDemoKimePose(GM_CTX) {
    I2_FN(0x80051CB0u);
    R(4) = STATUS_6C;
    NV_R(31, R(3));
    BL(0x80051CCCu, hle_setFlag__10daPlBase_cFi);
    R(0) = 0;
    gm_set_u32(R(31) + PL_KIME_POSE_MODE, R(0));
}

/* 0x80051CF0: bool daPlBase_c::updateDemoKimePose(ClearType_e clearType) (the vtable's slot 159) */
static void pb_updateDemoKimePose(GM_CTX) {
    R(3) = 0;
}

/* 0x80051D00: void daPlBase_c::startKimePoseVoice(ClearType_e clearType) */
static void pb_startKimePoseVoice(GM_CTX) {
    I2_FN(0x80051D00u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        BL(0x80051D38u, hle_getControlDemoPlayerNum__13daPyDemoMng_cCFv);
    } else {
        R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
        R(3) = gm_u32(R(3) + 28);
    }
    R(4) = LIS(DINFO_C_M_STARTGAMEINFO);
    R(4) = DINFO_C_M_STARTGAMEINFO;
    R(0) = gm_u32((DINFO_C_M_STARTGAMEINFO + 8));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 2);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (CR_BIT(ctx, 0)) {
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(4) = 61;
                    R(5) = 0;
                    R(12) = gm_u32(R(12) + VT_START_PLAYER_VOICE);
                    ctx->ctr = R(12);
                    ICALL(0x80051E58u);
                    return;
                }
                R(3) = gm_u32(DAPYDEMOMNG_C_MSPINSTANCE);
                R(0) = gm_u32(R(3) + 20);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(4) = 58;
                    R(5) = 0;
                    R(12) = gm_u32(R(12) + VT_START_PLAYER_VOICE);
                    ctx->ctr = R(12);
                    ICALL(0x80051E38u);
                    return;
                }
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = 57;
                R(5) = 0;
                R(12) = gm_u32(R(12) + VT_START_PLAYER_VOICE);
                ctx->ctr = R(12);
                ICALL(0x80051E18u);
                return;
            }
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = 59;
            R(5) = 0;
            R(12) = gm_u32(R(12) + VT_START_PLAYER_VOICE);
            ctx->ctr = R(12);
            ICALL(0x80051DE0u);
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = 62;
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_START_PLAYER_VOICE);
        ctx->ctr = R(12);
        ICALL(0x80051DB8u);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = 60;
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_START_PLAYER_VOICE);
        ctx->ctr = R(12);
        ICALL(0x80051D90u);
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(4) = 59;
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_START_PLAYER_VOICE);
    ctx->ctr = R(12);
    ICALL(0x80051D70u);
}

/* 0x80051E70: bool daPlBase_c::startControlDemo() - (gm_d_player_conv.c) */
static void pb_startControlDemo(GM_CTX) {
    I2_FN(0x80051E70u);
    R(4) = 4;
    NV_R(31, R(3));
    BL(0x80051E8Cu, hle_fn_8004DB40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 6;
        BL(0x80051EA8u, hle_fn_8004DB40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = STATUS_71;
            BL(0x80051ED8u, hle_setFlag__10daPlBase_cFi);
            R(3) = 0;
            return;
        }
        R(4) = LIS(SID_DEMOCONTROL);
        R(3) = R(31);
        R(4) = SID_DEMOCONTROL;
        R(5) = 0;
        BL(0x80051EC4u, hle_fn_8004E290);
        R(3) = 1;
        return;
    }
    R(3) = 1;
}

/* 0x80051EF0: void daPlBase_c::endControlDemo(int p) - (gm_d_player_conv.c) */
static void pb_endControlDemo(GM_CTX) {
    I2_FN(0x80051EF0u);
    R(4) = STATUS_72;
    NV_R(31, R(3));
    BL(0x80051F0Cu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    BL(0x80051F1Cu, hle_fn_8004E1A0);
}

/* 0x80051F30: void daPlBase_c::setControlDemoDir(u8 dir) (the name by its place in NSMBW-Decomp's source) */
static void pb_setControlDemoDir(GM_CTX) {
    I2_FN(0x80051F30u);
    NV_R(31, R(4));
    R(4) = STATUS_72;
    NV_R(30, R(3));
    BL(0x80051F54u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    gm_set_u8(R(30) + AC_DIRECTION, R(31));
    R(3) = R(30) + PL_STATE_MGR;
    R(12) = gm_u32(R(30) + PL_STATE_MGR);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ICALL(0x80051F74u);
    R(12) = gm_u32(R(3));
    NV_R(31, LIS(SID_WALK));
    R(4) = SID_WALK;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ICALL(0x80051F8Cu);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(4) = SID_WALK;
    R(5) = 1;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    ctx->ctr = R(12);
    ICALL(0x80051FB0u);
}

/* 0x80051FD0: void daPlBase_c::setControlDemoWait() (the name by its place in NSMBW-Decomp's source) */
static void pb_setControlDemoWait(GM_CTX) {
    I2_FN(0x80051FD0u);
    R(4) = STATUS_72;
    NV_R(31, R(3));
    BL(0x80051FECu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = 0;
    gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
    R(4) = LIS(SID_WALK);
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = SID_WALK;
    R(5) = 1;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    ctx->ctr = R(12);
    ICALL(0x8005201Cu);
}

/* 0x80052030: bool daPlBase_c::isControlDemoWait() (the name by its place in NSMBW-Decomp's source) */
static void pb_isControlDemoWait(GM_CTX) {
    I2_FN(0x80052030u);
    R(4) = STATUS_72;
    NV_R(31, R(3));
    BL(0x8005204Cu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)
        || (R(0) = gm_u8(R(31) + PL_DEMO_STATE),
            R(0) = (uint32_t)(int8_t)R(0),
            CR0(ctx, R(0)),
            !CR_BIT(ctx, 2))) {
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x80052080: void daPlBase_c::setControlDemoWalk(const float &f1, const float &f2) (the name by its place
 * in NSMBW-Decomp's source) */
static void pb_setControlDemoWalk(GM_CTX) {
    I2_FN(0x80052080u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(4) = STATUS_72;
    NV_R(29, R(3));
    BL(0x800520ACu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    LFS(1, R(31));
    R(0) = 1;
    LFS(0, R(30));
    R(3) = R(29);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    STFS(R(29) + PL_CONTROL_DEMO_TARGET_POS_X, 0);
    gm_set_u8(R(29) + PL_DEMO_STATE, R(0));
    F(0) = frsp(F(1));
    STFS(R(29) + PL_CONTROL_DEMO_SPEED_F, 0);
    BL(0x800520DCu, hle_fn_80057650);
    LFS(1, R(3) + 8);
    LFS(0, R(29) + PL_CONTROL_DEMO_SPEED_F);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 1)) {
        return;
    }
    R(3) = R(29);
    BL(0x800520F4u, hle_fn_80057650);
    LFS(0, R(3) + 8);
    STFS(R(29) + PL_CONTROL_DEMO_SPEED_F, 0);
}

/* 0x80052120: bool daPlBase_c::isControlDemoWalk() (the name by its place in NSMBW-Decomp's source) */
static void pb_isControlDemoWalk(GM_CTX) {
    I2_FN(0x80052120u);
    R(4) = STATUS_72;
    NV_R(31, R(3));
    BL(0x8005213Cu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)
        || (R(0) = gm_u8(R(31) + PL_DEMO_STATE),
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1),
            !CR_BIT(ctx, 2))) {
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x80052170: void daPlBase_c::setControlDemoAnm(int anmNo) (the name by its place in NSMBW-Decomp's
 * source) */
static void pb_setControlDemoAnm(GM_CTX) {
    I2_FN(0x80052170u);
    NV_R(31, R(4));
    R(4) = STATUS_72;
    NV_R(30, R(3));
    BL(0x80052194u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = 2;
    gm_set_u8(R(30) + PL_DEMO_STATE, R(0));
    R(4) = LIS(SID_ANIMEPLAY);
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = SID_ANIMEPLAY;
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    ctx->ctr = R(12);
    ICALL(0x800521C4u);
    R(3) = gm_u32(R(30) + PL_MDL_MNG);
    R(0) = R(31) & 0xFFu;
    R(5) = LIS(PY_MDL_HIO);
    R(4) = R(31);
    R(3) = gm_u32(R(3) + 4);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(5) = PY_MDL_HIO;
    LFS(3, F_ZERO);
    R(12) = gm_u32(R(3));
    R(5) = R(5) + R(0);
    R(12) = gm_u32(R(12) + 92);
    LFS(1, R(5) + 44);
    LFS(2, R(5) + 48);
    ctx->ctr = R(12);
    ICALL(0x80052200u);
}

/* 0x80052220: bool daPlBase_c::isControlDemoAnm(int anmNo) (the name by its place in NSMBW-Decomp's
 * source) */
static void pb_isControlDemoAnm(GM_CTX) {
    I2_FN(0x80052220u);
    NV_R(31, R(4));
    R(4) = STATUS_72;
    NV_R(30, R(3));
    BL(0x80052244u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2)
         || (R(0) = gm_u8(R(30) + PL_DEMO_STATE),
             cr_cmp_s(ctx, 0, (int32_t)R(0), 2),
             !CR_BIT(ctx, 2)))
        || (R(3) = gm_u32(R(30) + PL_MDL_MNG),
            R(3) = gm_u32(R(3) + 4),
            R(0) = gm_u32(R(3) + 340),
            cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0)),
            !CR_BIT(ctx, 2))) {
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x80052290: void daPlBase_c::setControlDemoCutscene(AnimePlayArg_e animID) (the name by its place in
 * NSMBW-Decomp's source) */
static void pb_setControlDemoCutscene(GM_CTX) {
    I2_FN(0x80052290u);
    NV_R(31, R(4));
    R(4) = STATUS_72;
    NV_R(30, R(3));
    BL(0x800522B4u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = 3;
    gm_set_u8(R(30) + PL_DEMO_STATE, R(0));
    R(4) = LIS(SID_ANIMEPLAY);
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(5) = R(31);
    R(4) = SID_ANIMEPLAY;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    ctx->ctr = R(12);
    ICALL(0x800522E4u);
}

/* 0x80052300: void daPlBase_c::setControlDemoKinopioWalk() (the name by its place in NSMBW-Decomp's
 * source) */
static void pb_setControlDemoKinopioWalk(GM_CTX) {
    I2_FN(0x80052300u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + PL_DEMO_STATE_MGR);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + PL_DEMO_STATE_MGR;
    ICALL(0x80052328u);
    R(12) = gm_u32(R(3));
    R(4) = LIS(SID_DEMONONE);
    R(4) = SID_DEMONONE;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ICALL(0x80052340u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)
        || (R(3) = R(31),
            R(4) = 5,
            BL(0x80052354u, hle_fn_8004DB40),
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
            !(CR_BIT(ctx, 2)
             || (R(0) = gm_u8(R(31) + PL_DEMO_STATE),
                 cr_cmp_s(ctx, 0, (int32_t)R(0), 5),
                 CR_BIT(ctx, 2))))) {
        R(4) = LIS(SID_DEMOCONTROL);
        R(3) = R(31);
        R(4) = SID_DEMOCONTROL;
        R(5) = 5;
        BL(0x8005237Cu, hle_fn_8004E290);
        return;
    }
}

/* 0x80052390: void daPlBase_c::setControlDemoKinopioSwim() (the name by its place in NSMBW-Decomp's
 * source) */
static void pb_setControlDemoKinopioSwim(GM_CTX) {
    I2_FN(0x80052390u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + PL_DEMO_STATE_MGR);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + PL_DEMO_STATE_MGR;
    ICALL(0x800523B8u);
    R(12) = gm_u32(R(3));
    R(4) = LIS(SID_DEMONONE);
    R(4) = SID_DEMONONE;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ICALL(0x800523D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)
        || (R(3) = R(31),
            R(4) = 5,
            BL(0x800523E4u, hle_fn_8004DB40),
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
            !(CR_BIT(ctx, 2)
             || (R(0) = gm_u8(R(31) + PL_DEMO_STATE),
                 cr_cmp_s(ctx, 0, (int32_t)R(0), 6),
                 CR_BIT(ctx, 2))))) {
        R(4) = LIS(SID_DEMOCONTROL);
        R(3) = R(31);
        R(4) = SID_DEMOCONTROL;
        R(5) = 6;
        BL(0x8005240Cu, hle_fn_8004E290);
        return;
    }
}

/* 0x80052420: void daPlBase_c::setControlDemoEndingDance() (the name by its place in NSMBW-Decomp's
 * source) */
static void pb_setControlDemoEndingDance(GM_CTX) {
    I2_FN(0x80052420u);
    NV_R(31, R(3));
    BL(0x80052438u, hle_fn_8004DD70);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(4) = LIS(SID_DEMOCONTROL);
    R(3) = R(31);
    R(4) = SID_DEMOCONTROL;
    R(5) = 8;
    BL(0x80052454u, hle_fn_8004E290);
}

/* 0x80052470: bool daPlBase_c::isBossDemoLand() - (gm_d_player_conv.c) */
static void pb_isBossDemoLand(GM_CTX) {
    I2_FN(0x80052470u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = STATUS_BIG_JUMP;
        BL(0x800524A0u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        R(3) = R(31);
        R(4) = STATUS_4E;
        BL(0x800524B4u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if ((!CR_BIT(ctx, 2)
             || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1),
                 R(0) = R(0) & 0x18000000u,
                 CR0(ctx, R(0)),
                 !CR_BIT(ctx, 2)))
            || (R(0) = gm_u32(R(31) + PL_BOSS_DEMO_LAND_TIMER),
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0),
                !CR_BIT(ctx, 2))) {
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80052500: bool daPlBase_c::isHitGroundKinopioWalk(int dir, float f, int i2) */
static void pb_isHitGroundKinopioWalk(GM_CTX) {
    I2_FN(0x80052500u);
    gptr sp = gm_frame_sp;
    LFS(0, D_0_025);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = DIR_SPEED;
    FS(0, F(0) * F(1));
    LFS(2, R(4) + R(0));
    LFS(31, F_FOUR);
    FS(3, F(1) * F(2));
    NV_R(31, R(5));
    cr_fcmp(ctx, 0, F(31), F(0));
    NV_R(30, R(3));
    LFS(2, R(3) + AC_POS_X);
    LFS(5, R(3) + AC_POS_Z);
    LFS(4, R(3) + AC_POS_Y);
    FS(1, F(2) + F(3));
    STFS(sp + 20, 4);
    STFS(sp + 16, 1);
    STFS(sp + 24, 5);
    if (CR_BIT(ctx, 0)) {
        FU(31) = FU(0);
    }
    LFS(0, R(3) + AC_POS_Y);
    R(3) = sp + 16;
    R(4) = sp + 12;
    R(7) = -1;
    FS(0, F(0) + F(31));
    STFS(sp + 20, 0);
    R(5) = gm_u8(R(30) + AC_LAYER);
    R(6) = gm_u8(R(30) + PL_AMI_LAYER);
    BL(0x8005258Cu, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    LFS(0, sp + 12);
    LFS(2, R(30) + AC_POS_Y);
    FS(0, F(0) - F(2));
    FU(0) = FU(0) & ~0x8000000000000000ull;
    F(0) = frsp(F(0));
    cr_fcmp(ctx, 0, F(0), F(31));
    if (!CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    LFS(0, F_FOUR);
    R(4) = sp + 8;
    LFS(1, sp + 16);
    FS(2, F(2) - F(0));
    STFS(sp + 20, 2);
    R(3) = gm_u8(R(30) + AC_LAYER);
    BL(0x800525D4u, hle_checkWater__5dBc_cFffUcPf);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if ((CR_BIT(ctx, 2)
         || (LFS(1, R(30) + PL_LAST_POS_DELTA_Y),
             LFS(0, F_ZERO),
             cr_fcmp(ctx, 0, F(1), F(0)),
             CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))),
             !CR_BIT(ctx, 2)))
        || (LFS(0, sp + 12),
            LFS(2, sp + 8),
            cr_fcmp(ctx, 0, F(0), F(2)),
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))),
            !CR_BIT(ctx, 2))) {
        R(3) = 1;
        return;
    }
    LFS(0, F_FOUR);
    LFS(1, R(30) + AC_POS_Y);
    FS(0, F(2) - F(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80052650: bool daPlBase_c::isHitWallKinopioWalk(int dir) (the name by its place in NSMBW-Decomp's
 * source) */
static void pb_isHitWallKinopioWalk(GM_CTX) {
    I2_FN(0x80052650u);
    NV_R(31, R(4));
    R(4) = R(4) & 0xFFu;
    NV_R(30, R(3));
    BL(0x80052674u, hle_fn_800557E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = D_2_22507eNEG_308;
    R(3) = gm_u32(R(3) + R(0));
    R(0) = gm_u32(R(30) + PL_NOW_BG_CROSS1);
    R(0) = R(0) &R(3);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x800526C0: bool daPlBase_c::checkKinopioWaitBG(int dir) (the name by its place in NSMBW-Decomp's
 * source) */
static void pb_checkKinopioWaitBG(GM_CTX) {
    I2_FN(0x800526C0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x800526E0u, hle_fn_80052650);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, F_10);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 0;
        BL(0x80052704u, hle_fn_80052500);
        R(0) = cntlzw(R(3));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
        return;
    }
    R(3) = 1;
}

/* 0x80052730: void daPlBase_c::initializeState_DemoControl() (the vtable's slot 130) -
 * (gm_d_player_conv.c) */
static void pb_initializeState_DemoControl(GM_CTX) {
    I2_FN(0x80052730u);
    R(4) = STATUS_5F;
    NV_R(30, R(3));
    BL(0x80052750u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = STATUS_5F;
        BL(0x80052764u, hle_clearFlag__10daPlBase_cFi);
    }
    R(3) = R(30) + PL_KEY;
    R(4) = 7;
    BL(0x80052770u, hle_setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags);
    R(3) = R(30);
    R(4) = STATUS_72;
    BL(0x8005277Cu, hle_setFlag__10daPlBase_cFi);
    R(3) = R(30);
    R(4) = STATUS_71;
    BL(0x80052788u, hle_clearFlag__10daPlBase_cFi);
    NV_R(31, 0);
    gm_set_u8(R(30) + PL_IS_DEMO_MODE, R(31));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_INITIALIZE_DEMO_CONTROL);
    ctx->ctr = R(12);
    ICALL(0x800527A4u);
    R(0) = gm_u32(R(30) + PL_DEMO_STATE_ARG);
    gm_set_u8(R(30) + PL_DEMO_STATE, R(0));
    R(0) = R(0) & 0xFFu;
    R(0) = (uint32_t)(int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (CR_BIT(ctx, 2)) {
        R(0) = 60;
        gm_set_u32(R(30) + PL_DEMO_SUBSTATE_TIMER, R(0));
        R(3) = R(30);
        R(4) = STATUS_7A;
        BL(0x800527E4u, hle_setFlag__10daPlBase_cFi);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(30) + AC_DIRECTION);
        R(0) = 150;
        LFS(1, R(30) + AC_POS_X);
        R(3) = R(30);
        LFS(0, F_0_9);
        R(5) = 1;
        STFS(R(30) + PL_CONTROL_DEMO_TARGET_POS_X, 1);
        LFS(1, F_8);
        STFS(R(30) + PL_CONTROL_DEMO_SPEED_F, 0);
        gm_set_u32(R(30) + PL_ITEM_KINOPIO_DIRECTION, R(4));
        gm_set_u32(R(30) + PL_ITEM_KINOPIO_TURN_TIMER, R(0));
        BL(0x80052818u, hle_fn_80052500);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = gm_u32(R(30) + PL_ITEM_KINOPIO_DIRECTION);
        R(0) = R(0) ^ 0x1u;
        gm_set_u32(R(30) + PL_ITEM_KINOPIO_DIRECTION, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(30) + AC_SPEED_F);
        LFS(0, F_ZERO);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(0) = 1;
            gm_set_u32(R(30) + PL_ITEM_KINOPIO_DIRECTION, R(0));
            return;
        }
        gm_set_u32(R(30) + PL_ITEM_KINOPIO_DIRECTION, R(31));
        return;
    }
}

/* 0x80052870: void daPlBase_c::initializeDemoControl() (the vtable's slot 162) */
static void pb_initializeDemoControl(GM_CTX) {
}

/* 0x80052880: void daPlBase_c::finalizeState_DemoControl() (the vtable's slot 132) - (gm_d_player_conv.c) */
static void pb_finalizeState_DemoControl(GM_CTX) {
    I2_FN(0x80052880u);
    R(4) = 7;
    NV_R(31, R(3));
    R(3) = R(3) + PL_KEY;
    BL(0x800528A0u, hle_fn_8005E460);
    R(3) = R(31);
    R(4) = STATUS_72;
    BL(0x800528ACu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_74;
    BL(0x800528B8u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_63;
    BL(0x800528C4u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_73;
    BL(0x800528D0u, hle_clearFlag__10daPlBase_cFi);
    R(0) = gm_u8(R(31) + PL_DEMO_STATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_7A;
    BL(0x800528E8u, hle_clearFlag__10daPlBase_cFi);
}

/* 0x80052900: void daPlBase_c::executeState_DemoControl() (the vtable's slot 131) */
static void pb_executeState_DemoControl(GM_CTX) {
    I2_FN(0x80052900u);
    R(4) = STATUS_74;
    NV_R(31, R(3));
    NV_R(30, LIS(PB_BSS_80354210));
    NV_R(30, PB_BSS_80354210);
    BL(0x80052928u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_73;
    BL(0x80052934u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(31) + AC_SPEED_F);
            LFS(0, F_0_98);
            FS(0, F(1) * F(0));
            STFS(R(31) + AC_SPEED_F, 0);
        } else {
            R(3) = R(31);
            R(4) = STATUS_73;
            BL(0x80052954u, hle_clearFlag__10daPlBase_cFi);
        }
    }
    R(0) = gm_u8(R(31) + PL_DEMO_STATE);
    R(0) = (uint32_t)(int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = STATUS_74;
        BL(0x800529A8u, hle_setFlag__10daPlBase_cFi);
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + PL_STATE_MGR);
            R(3) = R(31) + PL_STATE_MGR;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ICALL(0x80052A48u);
            R(12) = gm_u32(R(3));
            R(4) = SID_FALL;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ICALL(0x80052A5Cu);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(4) = SID_FALL;
                R(5) = 0;
                R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
                ctx->ctr = R(12);
                ICALL(0x80052A80u);
            }
        } else {
            R(12) = gm_u32(R(31) + PL_STATE_MGR);
            R(3) = R(31) + PL_STATE_MGR;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ICALL(0x800529C8u);
            R(12) = gm_u32(R(3));
            R(4) = SID_WALK;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ICALL(0x800529DCu);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + PL_STATE_MGR);
                R(3) = R(31) + PL_STATE_MGR;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ICALL(0x800529F8u);
                R(12) = gm_u32(R(3));
                R(4) = SID_TURN;
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                ICALL(0x80052A0Cu);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(4) = SID_WALK;
                    R(5) = 1;
                    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
                    ctx->ctr = R(12);
                    ICALL(0x80052A30u);
                }
            }
        }
        LFS(2, R(31) + AC_POS_X);
        LFS(1, R(31) + PL_CONTROL_DEMO_TARGET_POS_X);
        LFS(0, R(31) + PL_CONTROL_DEMO_SPEED_F);
        FS(3, F(2) - F(1));
        FU(3) = FU(3) & ~0x8000000000000000ull;
        F(3) = frsp(F(3));
        cr_fcmp(ctx, 0, F(3), F(0));
        if (!CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(2), F(1));
            if (!CR_BIT(ctx, 0)) {
                R(3) = R(31) + PL_KEY;
                R(4) = 8;
                BL(0x80052AE4u, hle_setTransientForcedButtons__14dPlayerInput_cFUi);
                LFS(0, R(31) + PL_CONTROL_DEMO_SPEED_F);
                FU(0) = FU(0) ^ 0x8000000000000000ull;
                STFS(R(31) + AC_SPEED_F, 0);
                return;
            }
            R(3) = R(31) + PL_KEY;
            R(4) = 4;
            BL(0x80052ACCu, hle_setTransientForcedButtons__14dPlayerInput_cFUi);
            LFS(0, R(31) + PL_CONTROL_DEMO_SPEED_F);
            STFS(R(31) + AC_SPEED_F, 0);
            return;
        }
        LFS(0, F_ZERO);
        R(0) = 0;
        gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
        STFS(R(31) + AC_SPEED_F, 0);
        STFS(R(31) + AC_POS_X, 1);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + PL_DEMO_SUBSTATE_TIMER);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        R(4) = SID_DEMONONE;
        R(5) = 0;
        BL(0x80052B10u, hle_fn_8004E290);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
            return;
        }
        R(12) = gm_u32(R(31) + PL_STATE_MGR);
        R(3) = R(31) + PL_STATE_MGR;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ICALL(0x80052B34u);
        R(12) = gm_u32(R(3));
        R(4) = SID_WALK;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ICALL(0x80052B48u);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + PL_STATE_MGR);
            R(3) = R(31) + PL_STATE_MGR;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ICALL(0x80052B64u);
            R(12) = gm_u32(R(3));
            R(4) = SID_TURN;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ICALL(0x80052B78u);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
                return;
            }
        }
        R(3) = R(31);
        R(4) = STATUS_74;
        BL(0x80052B98u, hle_setFlag__10daPlBase_cFi);
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x18000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)
            || (R(3) = R(31),
                R(4) = 0,
                BL(0x80052BB0u, hle_fn_800526C0),
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                !(CR_BIT(ctx, 2)
                 || (R(3) = R(31),
                     R(4) = 1,
                     BL(0x80052BC4u, hle_fn_800526C0),
                     cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                     CR_BIT(ctx, 2))))) {
            LFS(0, F_ZERO);
            R(0) = 7;
            gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
            STFS(R(31) + PL_CONTROL_DEMO_SPEED_F, 0);
            STFS(R(31) + AC_SPEED_F, 0);
            return;
        }
        R(0) = gm_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION);
        R(3) = R(31) + PL_ITEM_KINOPIO_TURN_TIMER;
        NV_R(30, (uint32_t)(int16_t)R(0));
        BL(0x80052BF4u, hle_fn_80052ED0);
        R(4) = gm_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION);
        R(3) = R(31);
        BL(0x80052C00u, hle_fn_80052650);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)
            || (R(0) = gm_u32(R(31) + PL_ITEM_KINOPIO_TURN_TIMER),
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0),
                CR_BIT(ctx, 2))) {
            R(0) = gm_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION);
            R(3) = DIR_SPEED;
            LFS(2, F_24);
            R(4) = R(0) ^ 0x1u;
            LFS(0, R(31) + AC_POS_X);
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            gm_set_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION, R(4));
            LFS(1, R(3) + R(0));
            FS(1, F(2) * F(1));
            FS(0, F(0) + F(1));
            STFS(R(31) + PL_CONTROL_DEMO_TARGET_POS_X, 0);
        } else {
            R(4) = gm_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION);
            R(3) = R(31);
            LFS(1, F_FOUR);
            R(5) = 1;
            BL(0x80052C58u, hle_fn_80052500);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!(!CR_BIT(ctx, 2)
                 || (R(4) = gm_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION),
                     R(3) = R(31),
                     LFS(1, F_8),
                     R(5) = 1,
                     BL(0x80052C74u, hle_fn_80052500),
                     cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                     !CR_BIT(ctx, 2)))) {
                R(0) = gm_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION);
                R(3) = DIR_SPEED;
                LFS(2, F_24);
                R(4) = R(0) ^ 0x1u;
                LFS(0, R(31) + AC_POS_X);
                R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                gm_set_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION, R(4));
                LFS(1, R(3) + R(0));
                FS(1, F(2) * F(1));
                FS(0, F(0) + F(1));
                STFS(R(31) + PL_CONTROL_DEMO_TARGET_POS_X, 0);
            }
        }
        R(0) = gm_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION);
        R(3) = DIR_SPEED;
        LFS(3, F_24);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(31) + PL_CONTROL_DEMO_TARGET_POS_X);
        LFS(2, R(3) + R(0));
        LFS(0, R(31) + AC_POS_X);
        FS(2, F(3) * F(2));
        FS(1, F(1) + F(2));
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(31) + PL_KEY;
            R(4) = 8;
            BL(0x80052D00u, hle_setTransientForcedButtons__14dPlayerInput_cFUi);
            LFS(0, R(31) + PL_CONTROL_DEMO_SPEED_F);
            R(0) = 1;
            gm_set_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION, R(0));
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(31) + AC_SPEED_F, 0);
        } else {
            R(3) = R(31) + PL_KEY;
            R(4) = 4;
            BL(0x80052CE0u, hle_setTransientForcedButtons__14dPlayerInput_cFUi);
            LFS(0, R(31) + PL_CONTROL_DEMO_SPEED_F);
            R(0) = 0;
            STFS(R(31) + AC_SPEED_F, 0);
            gm_set_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION, R(0));
        }
        R(0) = gm_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION);
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = 180;
        gm_set_u32(R(31) + PL_ITEM_KINOPIO_TURN_TIMER, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + PL_STATE_MGR);
        R(3) = R(31) + PL_STATE_MGR;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ICALL(0x80052D40u);
        R(12) = gm_u32(R(3));
        R(4) = SID_SWIM;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ICALL(0x80052D54u);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = STATUS_74;
            BL(0x80052D74u, hle_setFlag__10daPlBase_cFi);
            R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!(CR_BIT(ctx, 2)
                 || (R(4) = gm_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION),
                     R(3) = R(31),
                     BL(0x80052D8Cu, hle_fn_80052650),
                     cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                     CR_BIT(ctx, 2)))) {
                R(0) = gm_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION);
                R(0) = R(0) ^ 0x1u;
                gm_set_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION, R(0));
            }
            R(0) = gm_u32(R(31) + PL_ITEM_KINOPIO_DIRECTION);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31) + PL_KEY;
                R(4) = 8;
                BL(0x80052DD8u, hle_setTransientForcedButtons__14dPlayerInput_cFUi);
                LFS(1, F_NEG_0_5625);
                R(3) = R(31) + AC_SPEED_F;
                LFS(2, F_0_1_2);
                BL(0x80052DE8u, hle_fn_8015F470);
                return;
            }
            R(3) = R(31) + PL_KEY;
            R(4) = 4;
            BL(0x80052DB8u, hle_setTransientForcedButtons__14dPlayerInput_cFUi);
            LFS(1, F_0_5625);
            R(3) = R(31) + AC_SPEED_F;
            LFS(2, F_0_1_2);
            BL(0x80052DC8u, hle_fn_8015F470);
            return;
        }
        R(0) = 0;
        gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
            return;
        }
        R(12) = gm_u32(R(31) + PL_STATE_MGR);
        R(3) = R(31) + PL_STATE_MGR;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ICALL(0x80052E0Cu);
        R(12) = gm_u32(R(3));
        R(4) = SID_WALK;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ICALL(0x80052E20u);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + PL_STATE_MGR);
            R(3) = R(31) + PL_STATE_MGR;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ICALL(0x80052E3Cu);
            R(12) = gm_u32(R(3));
            R(4) = SID_TURN;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ICALL(0x80052E50u);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u8(R(31) + PL_DEMO_STATE, R(0));
                return;
            }
        }
        R(3) = R(31);
        R(4) = STATUS_74;
        BL(0x80052E70u, hle_setFlag__10daPlBase_cFi);
        R(3) = R(31);
        R(4) = STATUS_63;
        BL(0x80052E7Cu, hle_setFlag__10daPlBase_cFi);
        R(3) = R(31);
        R(4) = 0;
        BL(0x80052E88u, hle_fn_800526C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80052EACu, hle_fn_80052300);
            return;
        }
        R(3) = R(31);
        R(4) = 1;
        BL(0x80052E9Cu, hle_fn_800526C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        BL(0x80052EACu, hle_fn_80052300);
        return;
    }
}

/* 0x80052EF0: void daPlBase_c::setDemoOutNextGotoBlock(int nextGotoID, int delay, int fadeType) (the name
 * by its place in NSMBW-Decomp's source) - (gm_d_player_conv.c) */
static void pb_setDemoOutNextGotoBlock(GM_CTX) {
    I2_FN(0x80052EF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(12) = gm_u32(R(3) + PL_DEMO_STATE_MGR);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    R(12) = gm_u32(R(12) + 40);
    NV_R(30, R(6));
    ctx->ctr = R(12);
    R(3) = R(3) + PL_DEMO_STATE_MGR;
    ICALL(0x80052F28u);
    R(12) = gm_u32(R(3));
    NV_R(31, LIS(SID_DEMONEXTGOTOBLOCK));
    R(4) = SID_DEMONEXTGOTOBLOCK;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ICALL(0x80052F40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(11) = sp + 32;
        return;
    }
    R(0) = rotl32(R(30), 8) & 0xFF00u;
    R(3) = R(27);
    R(4) = SID_DEMONEXTGOTOBLOCK;
    R(5) = R(28) |R(0);
    BL(0x80052F5Cu, hle_fn_8004E290);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 3);
    gm_set_u32(R(27) + PL_DEMO_SUBSTATE_TIMER, R(29));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(27);
        R(4) = 196;
        R(5) = 0;
        BL(0x80052F84u, hle_PlayPlayerSound);
        R(11) = sp + 32;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(27) + PL_IS_DEMO_MODE, R(0));
        R(3) = R(27);
        R(4) = STATUS_PENGUIN_SLIDE;
        BL(0x80052F9Cu, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(11) = sp + 32;
            return;
        }
        R(12) = gm_u32(R(27) + FB_VTABLE);
        R(4) = LIS(SID_FALL);
        R(3) = R(27);
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        R(4) = SID_FALL;
        ctx->ctr = R(12);
        ICALL(0x80052FC4u);
        R(11) = sp + 32;
        return;
    }
    R(11) = sp + 32;
}

/* 0x80052FE0: void daPlBase_c::initializeState_DemoNextGotoBlock() (the vtable's slot 124) -
 * (gm_d_player_conv.c) */
static void pb_initializeState_DemoNextGotoBlock(GM_CTX) {
    I2_FN(0x80052FE0u);
    R(4) = 7;
    NV_R(31, R(3));
    R(3) = R(3) + PL_KEY;
    BL(0x80053000u, hle_setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags);
    R(3) = R(31);
    R(4) = STATUS_DEMO_NEXT_GOTO_BLOCK;
    BL(0x8005300Cu, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_7A;
    BL(0x80053018u, hle_setFlag__10daPlBase_cFi);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_INITIALIZE_DEMO_CONTROL);
    ctx->ctr = R(12);
    ICALL(0x8005302Cu);
}

/* 0x80053040: void daPlBase_c::finalizeState_DemoNextGotoBlock() (the vtable's slot 126) */
static void pb_finalizeState_DemoNextGotoBlock(GM_CTX) {
    I2_FN(0x80053040u);
    R(4) = 7;
    NV_R(31, R(3));
    R(3) = R(3) + PL_KEY;
    BL(0x80053060u, hle_fn_8005E460);
    R(3) = R(31);
    R(4) = STATUS_DEMO_NEXT_GOTO_BLOCK;
    BL(0x8005306Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_7A;
    BL(0x80053078u, hle_clearFlag__10daPlBase_cFi);
}

/* 0x80053090: void daPlBase_c::executeState_DemoNextGotoBlock() (the vtable's slot 125) -
 * (gm_d_player_conv.c) */
static void pb_executeState_DemoNextGotoBlock(GM_CTX) {
    I2_FN(0x80053090u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_DEMO_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)
        || (R(0) = gm_u32(R(3) + PL_DEMO_SUBSTATE_TIMER),
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0),
            !CR_BIT(ctx, 2))) {
        return;
    }
    R(3) = gm_u32(R(3) + PL_DEMO_STATE_ARG);
    R(6) = 3;
    R(0) = rotl32(R(3), 24) & 0xFFu;
    R(5) = R(3) & 0xFFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        R(6) = 5;
    }
    R(4) = gm_u32(SCSTAGE_P);
    R(3) = gm_u32(HUD_COUNT_P);
    R(4) = gm_u8(R(4) + 4622);
    BL(0x800530E8u, hle_fn_800CFCA0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(4) = 0;
    R(12) = gm_u32(R(12) + VT_CHANGE_NEXT_SCENE);
    ctx->ctr = R(12);
    ICALL(0x80053100u);
    R(0) = 1;
    gm_set_u32(R(31) + PL_DEMO_SUBSTATE, R(0));
}

/* 0x80053120: void daPlBase_c::updateEndingDance() - (gm_d_player_conv.c) */
static void pb_updateEndingDance(GM_CTX) {
    I2_FN(0x80053120u);
    R(4) = STATUS_ENDING_DANCE_AUTO;
    NV_R(31, R(3));
    BL(0x80053144u, hle_clearFlag__10daPlBase_cFi);
    R(0) = gm_u8(DSCSTAGE_C_M_ISSTAFFCRED);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    R(4) = 4;
    BL(0x8005315Cu, hle_fn_8004DB40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + AC_PLAYER_NO);
        NV_R(30, 0);
        R(3) = gm_u32(GAMEKEY_P);
        R(0) = (uint32_t)(int8_t)R(0);
        R(3) = R(3) + 4;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(3) + R(0));
        R(0) = gm_u32(R(3) + 20);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)
            || (R(0) = gm_u8(R(3) + 140), cr_cmp_s(ctx, 0, (int32_t)R(0), 0), !CR_BIT(ctx, 2))) {
            NV_R(30, 1);
        }
        R(3) = R(31);
        R(4) = 6;
        BL(0x800531ACu, hle_fn_8004DB40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = STATUS_45;
                BL(0x80053214u, hle_testFlag__10daPlBase_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = STATUS_ENDING_DANCE_AUTO;
                    BL(0x80053244u, hle_setFlag__10daPlBase_cFi);
                    R(3) = 2;
                    BL(0x8005324Cu, hle_isBgmAccentSign__6dAudioFUc);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 4;
                        BL(0x80053268u, hle_isBgmAccentSign__6dAudioFUc);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 8;
                            BL(0x80053284u, hle_isBgmAccentSign__6dAudioFUc);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 16;
                                BL(0x800532ACu, hle_isBgmAccentSign__6dAudioFUc);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = 32;
                                    BL(0x800532E0u, hle_isBgmAccentSign__6dAudioFUc);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = 64;
                                        BL(0x80053314u, hle_isBgmAccentSign__6dAudioFUc);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = 128;
                                            BL(0x80053330u, hle_isBgmAccentSign__6dAudioFUc);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                            if (!CR_BIT(ctx, 2)) {
                                                R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
                                                LFS(0, R(31) + AC_POS_X);
                                                LFS(1, R(3) + 72);
                                                cr_fcmp(ctx, 0, F(1), F(0));
                                                if (!CR_BIT(ctx, 1)) {
                                                    R(0) = 1;
                                                    gm_set_u8(R(31) + AC_DIRECTION, R(0));
                                                } else {
                                                    R(0) = 0;
                                                    gm_set_u8(R(31) + AC_DIRECTION, R(0));
                                                }
                                            }
                                        } else {
                                            R(3) = R(31) + PL_KEY;
                                            BL(0x80053324u, hle_fn_8005E980);
                                        }
                                    } else {
                                        R(3) = R(31) + PL_KEY;
                                        R(4) = 256;
                                        BL(0x800532F4u, hle_setTransientForcedButtons__14dPlayerInput_cFUi);
                                        R(3) = R(31) + PL_KEY;
                                        R(4) = 256;
                                        BL(0x80053300u, hle_setPermanentForcedButtons__14dPlayerInput_cFUi);
                                        R(0) = 30;
                                        gm_set_u32(R(31) + (PL_ENDING_DANCE_KEY_TIMERS + 16), R(0));
                                    }
                                } else {
                                    R(3) = R(31) + PL_KEY;
                                    R(4) = 256;
                                    BL(0x800532C0u, hle_setTransientForcedButtons__14dPlayerInput_cFUi);
                                    R(3) = R(31) + PL_KEY;
                                    R(4) = 256;
                                    BL(0x800532CCu, hle_setPermanentForcedButtons__14dPlayerInput_cFUi);
                                    R(0) = 5;
                                    gm_set_u32(R(31) + (PL_ENDING_DANCE_KEY_TIMERS + 12), R(0));
                                }
                            } else {
                                R(3) = R(31) + PL_KEY;
                                R(4) = 1;
                                BL(0x80053298u, hle_setPermanentForcedButtons__14dPlayerInput_cFUi);
                                R(0) = 6;
                                gm_set_u32(R(31) + (PL_ENDING_DANCE_KEY_TIMERS + 8), R(0));
                            }
                        } else {
                            R(0) = 1;
                            gm_set_u8(R(31) + AC_DIRECTION, R(0));
                        }
                    } else {
                        R(0) = 0;
                        gm_set_u8(R(31) + AC_DIRECTION, R(0));
                    }
                    NV_R(30, R(31));
                    NV_R(29, 0);
                    for (;;) {
                        R(0) = gm_u32(R(30) + 1132);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!(CR_BIT(ctx, 2)
                             || (ADDIC(0, R(0), 0xFFFFFFFFu),
                                 CR0(ctx, R(0)),
                                 gm_set_u32(R(30) + 1132, R(0)),
                                 !CR_BIT(ctx, 2)))) {
                            R(0) = R(29) + -3;
                            cr_cmp_u(ctx, 0, R(0), 0x1u);
                            if (!CR_BIT(ctx, 1)) {
                                R(3) = R(31) + PL_KEY;
                                R(4) = 256;
                                BL(0x800533B0u, hle_unsetPermanentForcedButtons__14dPlayerInput_cFUi);
                            } else {
                                cr_cmp_s(ctx, 0, (int32_t)R(29), 2);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = R(31) + PL_KEY;
                                    R(4) = 1;
                                    BL(0x800533A0u, hle_unsetPermanentForcedButtons__14dPlayerInput_cFUi);
                                }
                            }
                        }
                        NV_R(29, R(29) + 1);
                        NV_R(30, R(30) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(29), 5);
                        if (!CR_BIT(ctx, 0)) break;
                        GM_LOOP();
                    }
                    return;
                }
                R(0) = 0;
                gm_set_u32(R(31) + PL_ENDING_DANCE_KEY_TIMERS, R(0));
                gm_set_u32(R(31) + (PL_ENDING_DANCE_KEY_TIMERS + 4), R(0));
                gm_set_u32(R(31) + (PL_ENDING_DANCE_KEY_TIMERS + 8), R(0));
                gm_set_u32(R(31) + (PL_ENDING_DANCE_KEY_TIMERS + 12), R(0));
                gm_set_u32(R(31) + (PL_ENDING_DANCE_KEY_TIMERS + 16), R(0));
                return;
            }
            R(3) = R(31);
            R(4) = 0;
            BL(0x80053204u, hle_fn_80051EF0);
            return;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + PL_ENDING_DANCE_INACTIVITY_TIMER);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + PL_ENDING_DANCE_INACTIVITY_TIMER, R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 180);
            if (CR_BIT(ctx, 0)) {
                return;
            }
            R(3) = R(31);
            BL(0x800531E4u, hle_fn_80052420);
            R(0) = 0;
            gm_set_u32(R(31) + PL_ENDING_DANCE_INACTIVITY_TIMER, R(0));
            return;
        }
        R(0) = 0;
        gm_set_u32(R(31) + PL_ENDING_DANCE_INACTIVITY_TIMER, R(0));
        return;
    }
}

/* 0x800533E0: bool daPlBase_c::setEnemyStageClearDemo() - (gm_d_player_conv.c) */
static void pb_setEnemyStageClearDemo(GM_CTX) {
    I2_FN(0x800533E0u);
    R(4) = STATUS_ENEMY_STAGE_CLEAR;
    NV_R(31, R(3));
    BL(0x800533FCu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS2);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (((CR_BIT(ctx, 2)
          || (R(3) = gm_u32(R(31) + (AC_BC + 88)),
              cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
              CR_BIT(ctx, 2)))
         || (R(3) = gm_u32(R(3)), cr_cmp_s(ctx, 0, (int32_t)R(3), 0), CR_BIT(ctx, 2)))
        || (R(0) = gm_u16(R(3) + 8), cr_cmp_u(ctx, 0, R(0), 0x1D4u), !CR_BIT(ctx, 2))) {
        R(3) = R(31);
        R(4) = 4;
        BL(0x80053448u, hle_fn_8004DB40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = LIS(SID_DEMOCONTROL);
            R(3) = R(31);
            R(4) = SID_DEMOCONTROL;
            R(5) = 0;
            BL(0x80053464u, hle_fn_8004E290);
        }
        LFS(0, F_ZERO);
        R(3) = 1;
        STFS(R(31) + AC_SPEED_Y, 0);
        STFS(R(31) + AC_SPEED_F, 0);
        return;
    }
    R(3) = 0;
}

/* 0x80053540: void daPlBase_c::releaseCcData() - (gm_d_player_conv.c) */
static void pb_releaseCcData(GM_CTX) {
    I2_FN(0x80053540u);
    NV_R(28, R(3));
    R(3) = R(3) + AC_CC;
    BL(0x80053568u, hle_removeFromList__13ActivePhysicsFv);
    NV_R(31, 0xFFBF0000u);
    NV_R(29, 511);
    R(0) = R(31) + -2;
    NV_R(30, 0);
    gm_set_u32(R(28) + (AC_CC + 48), R(29));
    R(3) = R(28) + PL_CC1;
    gm_set_u8(R(28) + (AC_CC + 45), R(30));
    gm_set_u32(R(28) + (AC_CC + 52), R(0));
    BL(0x8005358Cu, hle_removeFromList__13ActivePhysicsFv);
    R(0) = R(31) + -2;
    gm_set_u32(R(28) + (PL_CC1 + 48), R(29));
    R(3) = R(28) + PL_ATT_CC1;
    gm_set_u8(R(28) + (PL_CC1 + 45), R(30));
    gm_set_u32(R(28) + (PL_CC1 + 52), R(0));
    BL(0x800535A4u, hle_removeFromList__13ActivePhysicsFv);
    NV_R(31, 189);
    gm_set_u32(R(28) + (PL_ATT_CC1 + 48), R(31));
    R(3) = R(28) + PL_ATT_CC2;
    gm_set_u8(R(28) + (PL_ATT_CC1 + 45), R(30));
    gm_set_u32(R(28) + (PL_ATT_CC1 + 52), R(30));
    BL(0x800535BCu, hle_removeFromList__13ActivePhysicsFv);
    gm_set_u32(R(28) + (PL_ATT_CC2 + 48), R(31));
    R(3) = R(28) + PL_ATT_CC3;
    gm_set_u8(R(28) + (PL_ATT_CC2 + 45), R(30));
    gm_set_u32(R(28) + (PL_ATT_CC2 + 52), R(30));
    BL(0x800535D0u, hle_removeFromList__13ActivePhysicsFv);
    gm_set_u32(R(28) + (PL_ATT_CC3 + 48), R(31));
    gm_set_u8(R(28) + (PL_ATT_CC3 + 45), R(30));
    gm_set_u32(R(28) + (PL_ATT_CC3 + 52), R(30));
}

/* 0x800536A0: void daPlBase_c::setCcAtSlip() - (gm_d_player_conv.c) */
static void pb_setCcAtSlip(GM_CTX) {
    R(4) = 5;
    hle_fn_80053650(ctx, base); return;
}

/* 0x800536B0: void daPlBase_c::setCcAtPenguinSlip() (the name by its place in NSMBW-Decomp's source) */
static void pb_setCcAtPenguinSlip(GM_CTX) {
    I2_FN(0x800536B0u);
    R(4) = STATUS_PENGUIN_SLIDE;
    NV_R(31, R(3));
    BL(0x800536CCu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    R(4) = 10;
    BL(0x800536E0u, hle_fn_80053650);
    R(0) = 1024;
    gm_set_u32(R(31) + (PL_ATT_CC2 + 52), R(0));
    gm_set_u32(R(31) + (PL_ATT_CC1 + 52), R(0));
}

/* 0x80053740: void daPlBase_c::setCcAtStar() (the name by its place in NSMBW-Decomp's source) */
static void pb_setCcAtStar(GM_CTX) {
    R(0) = gm_u32(R(3) + (PL_ATT_CC2 + 48));
    R(4) = 3;
    gm_set_u8(R(3) + (AC_CC + 45), R(4));
    R(0) = R(0) & 0x7u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        gm_set_u8(R(3) + (PL_CC1 + 45), R(4));
    }
    R(0) = gm_u8(R(3) + (PL_ATT_CC1 + 45));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!(CR_BIT(ctx, 2) || (cr_cmp_u(ctx, 0, R(0), 0xFu), CR_BIT(ctx, 2)))) {
        LFS(0, R(3) + (PL_ATT_CC1 + 32));
        R(0) = 3;
        LFS(1, R(3) + (PL_ATT_CC1 + 28));
        LFS(2, R(3) + (PL_ATT_CC1 + 40));
        LFS(3, R(3) + (PL_ATT_CC1 + 36));
        STFS(R(3) + (PL_ATT_CC3 + 28), 1);
        STFS(R(3) + (PL_ATT_CC3 + 32), 0);
        STFS(R(3) + (PL_ATT_CC3 + 36), 3);
        STFS(R(3) + (PL_ATT_CC3 + 40), 2);
        gm_set_u8(R(3) + (PL_ATT_CC3 + 45), R(0));
    }
    R(4) = 132;
    hle_setFlag__10daPlBase_cFi(ctx, base); return;
}

/* 0x800537A0: void daPlBase_c::setCcAtCannon() (the name by its place in NSMBW-Decomp's source) */
static void pb_setCcAtCannon(GM_CTX) {
    R(4) = 17;
    hle_fn_80053650(ctx, base); return;
}

/* 0x800537B0: void daPlBase_c::entryCollision() - (gm_d_player_conv.c) */
static void pb_entryCollision(GM_CTX) {
    I2_FN(0x800537B0u);
    R(4) = STATUS_OUT_OF_PLAY;
    NV_R(31, R(3));
    BL(0x800537CCu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_STUNNED;
    BL(0x800537E0u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    BL(0x800537F0u, hle_fn_80053490);
    R(0) = gm_u8(R(31) + (PL_ATT_CC1 + 45));
    R(5) = R(3);
    gm_set_u8(R(31) + (AC_CC + 159), R(3));
    cr_cmp_u(ctx, 0, R(0), 0x8u);
    if (CR_BIT(ctx, 2)) {
        R(5) = R(3) ^ 0x3u;
    }
    R(0) = gm_u8(R(31) + AC_LAYER);
    R(3) = R(31);
    gm_set_u8(R(31) + (PL_ATT_CC1 + 159), R(5));
    R(4) = STATUS_74;
    gm_set_u8(R(31) + (PL_ATT_CC3 + 159), R(5));
    gm_set_u8(R(31) + (AC_CC + 160), R(0));
    gm_set_u8(R(31) + (PL_ATT_CC1 + 160), R(0));
    gm_set_u8(R(31) + (PL_ATT_CC3 + 160), R(0));
    BL(0x8005382Cu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(31) + (AC_CC + 56));
        R(0) = R(0) & 0xFFFEu;
        gm_set_u16(R(31) + (AC_CC + 56), R(0));
    } else {
        R(0) = gm_u16(R(31) + (AC_CC + 56));
        R(0) = R(0) | 0x1u;
        gm_set_u16(R(31) + (AC_CC + 56), R(0));
    }
    R(3) = R(31);
    R(4) = STATUS_7A;
    BL(0x8005385Cu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!(!CR_BIT(ctx, 2)
         || (R(3) = R(31) + AC_CC,
             BL(0x8005386Cu, hle_ActivePhysics_AddToList),
             R(3) = R(31),
             R(4) = STATUS_78,
             BL(0x80053878u, hle_testFlag__10daPlBase_cFi),
             cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
             CR_BIT(ctx, 2)))) {
        R(3) = R(31) + PL_CC1;
        BL(0x80053888u, hle_ActivePhysics_AddToList);
    }
    R(0) = gm_u8(R(31) + (PL_ATT_CC1 + 45));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + PL_ATT_CC1;
        BL(0x8005389Cu, hle_ActivePhysics_AddToList);
    }
    R(0) = gm_u8(R(31) + (PL_ATT_CC2 + 45));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + PL_ATT_CC2;
        BL(0x800538B0u, hle_ActivePhysics_AddToList);
    }
    R(0) = gm_u8(R(31) + (PL_ATT_CC3 + 45));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31) + PL_ATT_CC3;
    BL(0x800538C4u, hle_ActivePhysics_AddToList);
}

/* 0x80053940: void daPlBase_c::setCcPlayerRev(dCc_c *cc1, dCc_c *cc2, float revRate, int ccKind) -
 * (gm_d_player_conv.c) */
static void pb_setCcPlayerRev(GM_CTX) {
    I2_FN(0x80053940u);
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + R(0);
    FU(28) = FU(1);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    LFS(30, R(4) + 80);
    LFS(31, R(31) + 268);
    LFS(29, R(4) + 112);
    BL(0x80053998u, hle_fn_800538E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        FU(1) = FU(29) & ~0x8000000000000000ull;
        LFS(0, F_ONE);
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            return;
        }
        R(3) = R(31);
        BL(0x800539FCu, hle_fn_800538E0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = gm_u8(R(30) + PL_CC_REV_SET);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            STFS(R(30) + PL_CC_REV_RATE, 28);
            STFS(R(30) + PL_CC_REV_SPEED_F, 31);
            STFS(R(30) + PL_CC_REV_TOTAL_OFFS_X, 30);
            gm_set_u8(R(30) + PL_CC_REV_SET, R(0));
            return;
        }
        LFS(0, R(30) + PL_CC_REV_RATE);
        FS(3, F(30) * F(28));
        LFS(1, R(30) + PL_CC_REV_TOTAL_OFFS_X);
        FS(2, F(1) * F(0));
        FU(0) = FU(3) & ~0x8000000000000000ull;
        FU(1) = FU(2) & ~0x8000000000000000ull;
        F(0) = frsp(F(0));
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + PL_CC_REV_SPEED_F, 31);
        }
        FS(0, F(2) + F(3));
        LFS(1, F_ONE);
        STFS(R(30) + PL_CC_REV_RATE, 1);
        STFS(R(30) + PL_CC_REV_TOTAL_OFFS_X, 0);
        return;
    }
    R(3) = R(31);
    BL(0x800539A8u, hle_fn_800538E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u8(R(30) + PL_CC_HAS_INITIAL_REV_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        FS(0, F(29) * F(28));
        R(0) = 1;
        gm_set_u8(R(30) + PL_CC_HAS_INITIAL_REV_Y, R(0));
        STFS(R(30) + PL_CC_REV_TOTAL_OFFS_Y, 0);
        return;
    }
    LFS(0, R(30) + PL_CC_REV_TOTAL_OFFS_Y);
    FS(0, F(29) + F(0));
    STFS(R(30) + PL_CC_REV_TOTAL_OFFS_Y, 0);
}

/* 0x80053AD0: bool daPlBase_c::calcCcPlayerRev(float *outShiftX) - (gm_d_player_conv.c) */
static void pb_calcCcPlayerRev(GM_CTX) {
    I2_FN(0x80053AD0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + PL_CC_REV_SET);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    LFS(31, R(3) + PL_CC_REV_RATE);
    R(4) = STATUS_IS_SPIN_HOLD_REQ;
    BL(0x80053B0Cu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)
        || (R(0) = gm_u32(R(30) + PL_CC_REV_DISABLED_TIMER),
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0),
            !CR_BIT(ctx, 2))) {
        LFS(31, F_ZERO);
    }
    R(3) = R(30);
    R(4) = 4;
    BL(0x80053B30u, hle_fn_8004DB40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!(CR_BIT(ctx, 2)
         || (R(0) = gm_u32(R(30) + PL_NOW_BG_CROSS1),
             R(0) = R(0) & 0x1u,
             CR0(ctx, R(0)),
             CR_BIT(ctx, 2)))) {
        LFS(31, F_ZERO);
    }
    LFS(2, R(30) + PL_CC_REV_TOTAL_OFFS_X);
    LFS(0, F_ZERO);
    STFS(R(30) + PL_CC_REV_TOTAL_OFFS_X, 0);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    FS(3, F(2) * F(31));
    LFS(0, F_3);
    cr_fcmp(ctx, 0, F(3), F(0));
    if (!CR_BIT(ctx, 1)) {
        LFS(0, F_NEG_3);
        cr_fcmp(ctx, 0, F(3), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(3) = FU(0);
        }
    } else {
        FU(3) = FU(0);
    }
    LFS(1, R(30) + AC_SPEED_F);
    LFS(0, F_ZERO);
    FS(1, F(1) * F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    STFS(R(31), 3);
    R(3) = R(30);
    R(4) = 4;
    BL(0x80053BACu, hle_fn_8004DB40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(30);
    R(4) = STATUS_5F;
    BL(0x80053BC0u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(3, R(30) + PL_CC_REV_SPEED_F);
        LFS(2, R(30) + AC_SPEED_F);
        LFS(0, F_ZERO);
        FS(1, F(2) * F(3));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)
            || (FU(1) = FU(3) & ~0x8000000000000000ull,
                LFS(0, F_2_5),
                FU(2) = FU(2) & ~0x8000000000000000ull,
                F(1) = frsp(F(1)),
                F(2) = frsp(F(2)),
                FS(1, F(2) + F(1)),
                cr_fcmp(ctx, 0, F(1), F(0)),
                !CR_BIT(ctx, 1))) {
            LFS(1, R(30) + PL_CC_REV_SPEED_F);
            LFS(0, R(30) + AC_SPEED_F);
            FU(1) = FU(1) & ~0x8000000000000000ull;
            FU(2) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(1));
            F(1) = frsp(F(2));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1) || (LFS(0, F_1_5), cr_fcmp(ctx, 0, F(1), F(0)), !CR_BIT(ctx, 1))) {
                R(3) = 0;
                return;
            }
            LFS(0, F_ZERO);
            R(3) = 1;
            STFS(R(30) + AC_SPEED_F, 0);
            return;
        }
        LFS(0, F_EXTRA_PUSH_RATE);
        R(3) = 1;
        FS(0, F(0) * F(3));
        STFS(R(30) + AC_SPEED_F, 0);
        return;
    }
    R(3) = 0;
}

/* 0x80053C80: bool daPlBase_c::isEnableStampPlayerJump(dCc_c *cc1, dCc_c *cc2) - (gm_d_player_conv.c) */
static void pb_isEnableStampPlayerJump(GM_CTX) {
    I2_FN(0x80053C80u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    NV_R(31, gm_u32(R(5) + 4));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + AC_SPEED_Y);
        LFS(0, F_ZERO);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            R(4) = STATUS_HIP_ATTACK_FALL;
            BL(0x80053CECu, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0;
                return;
            }
            R(3) = R(28);
            R(4) = STATUS_SPIN_HIP_ATTACK_FALL;
            BL(0x80053D00u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 972);
                ctx->ctr = R(12);
                ICALL(0x80053D24u);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)
                    || (R(0) = gm_u32(R(31) + 932),
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0),
                        !CR_BIT(ctx, 2))) {
                    R(3) = 0;
                    return;
                }
                R(3) = R(28);
                R(4) = 4;
                BL(0x80053D4Cu, hle_fn_8004DB40);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    return;
                }
                R(3) = R(31);
                R(4) = 4;
                BL(0x80053D60u, hle_fn_8004DB40);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x80053D78u, hle_fn_8008C4D0);
                    LFS(0, F_SIXTEEN);
                    R(3) = R(30);
                    FS(31, F(1) - F(0));
                    BL(0x80053D88u, hle_fn_8008C510);
                    cr_fcmp(ctx, 0, F(31), F(1));
                    if (CR_BIT(ctx, 0)) {
                        R(3) = R(30);
                        BL(0x80053D98u, hle_fn_8008C510);
                        FU(31) = FU(1);
                    }
                    R(3) = R(29);
                    BL(0x80053DA4u, hle_bottom__13ActivePhysicsFv);
                    cr_fcmp(ctx, 0, F(1), F(31));
                    if (!CR_BIT(ctx, 1)) {
                        R(3) = 0;
                        return;
                    }
                    R(3) = 1;
                    return;
                }
                R(3) = 0;
                return;
            }
            R(3) = 0;
            return;
        }
        R(3) = 0;
        return;
    }
    R(3) = 0;
}

/* 0x80053E60: void daPlBase_c::setStampPlayerJump(bool b, float yOffset) - (gm_d_player_conv.c) */
static void pb_setStampPlayerJump(GM_CTX) {
    I2_FN(0x80053E60u);
    FU(30) = FU(1);
    NV_R(31, R(4));
    R(4) = STATUS_SWIM;
    NV_R(30, R(3));
    BL(0x80053E98u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_ONE);
        STFS(R(30) + AC_SPEED_Y, 0);
        return;
    }
    LFS(31, F_3_628);
    R(3) = R(30);
    BL(0x80053EACu, hle_fn_80056BD0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(31, F_3_278);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        FU(1) = FU(31);
        R(3) = R(30);
        R(4) = 1;
        R(12) = gm_u32(R(12) + VT_SET_JUMP);
        R(5) = 0;
        LFS(2, R(30) + AC_SPEED_F);
        R(6) = 0;
        ctx->ctr = R(12);
        ICALL(0x80053F44u);
    } else {
        R(0) = gm_u8(R(30) + AC_PLAYER_NO);
        R(5) = 7;
        R(3) = gm_u32(QUAKE_P);
        R(6) = 0;
        R(4) = (uint32_t)(int8_t)R(0);
        R(7) = 0;
        BL(0x80053EDCu, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
        R(3) = R(30) + PL_KEY;
        BL(0x80053EE4u, hle_fn_8005E740);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(31, D_643_072);
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        FU(1) = FU(31);
        R(3) = R(30);
        R(4) = 1;
        R(12) = gm_u32(R(12) + VT_SET_JUMP);
        R(5) = 1;
        LFS(2, R(30) + AC_SPEED_F);
        R(6) = 0;
        ctx->ctr = R(12);
        ICALL(0x80053F18u);
    }
    LFS(0, R(30) + AC_POS_Y);
    FS(0, F(0) + F(30));
    STFS(R(30) + AC_POS_Y, 0);
}

/* 0x800540F0: void daPlBase_c::calcReductionScale() - (gm_d_player_conv.c) */
static void pb_calcReductionScale(GM_CTX) {
    I2_FN(0x800540F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_SQUISH_STATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = 2;
        gm_set_u32(R(3) + PL_SQUISH_STATE, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + VT_SET_REDUCTION_BOYON);
        ctx->ctr = R(12);
        ICALL(0x80054140u);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + PL_SQUISH_KEYFRAME_IDX);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(4) + -1;
            R(5) = LIS(PB_RODATA_802EEB60);
            R(4) = LIS(PB_RODATA_802EEB70);
            R(3) = R(3) + PL_SQUISH_SCALE;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(5) = PB_RODATA_802EEB60;
            R(4) = PB_RODATA_802EEB70;
            LFS(1, R(5) + R(0));
            LFS(2, R(4) + R(0));
            BL(0x80054178u, hle_fn_8015F470);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(31) + PL_SQUISH_KEYFRAME_IDX);
                R(0) = R(3) + -1;
                gm_set_u32(R(31) + PL_SQUISH_KEYFRAME_IDX, R(0));
            }
        }
        R(0) = gm_u32(R(31) + PL_SQUISH_KEYFRAME_IDX);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = 0;
        gm_set_u32(R(31) + PL_SQUISH_STATE, R(0));
        return;
    }
}

/* 0x80054220: daPlBase_c *daPlBase_c::getHipAttackDamagePlayer() (the name by its place in NSMBW-Decomp's
 * source) */
static void pb_getHipAttackDamagePlayer(GM_CTX) {
    R(3) = gm_u32(R(3) + PL_HIP_ATTACK_PLAYER_ID);
    hle_search__7fBase_cFUi(ctx, base); return;
}

/* 0x80054230: void daPlBase_c::setHipAttackDamagePlayer(daPlBase_c *player) (the name by its place in
 * NSMBW-Decomp's source) */
static void pb_setHipAttackDamagePlayer(GM_CTX) {
    I2_FN(0x80054230u);
    NV_R(31, R(4));
    R(4) = STATUS_HIP_ATTACK_DAMAGE_PLAYER;
    NV_R(30, R(3));
    BL(0x80054254u, hle_setFlag__10daPlBase_cFi);
    R(0) = gm_u32(R(31));
    gm_set_u32(R(30) + PL_HIP_ATTACK_PLAYER_ID, R(0));
}

/* 0x800542C0: void daPlBase_c::setNoHitObjBg(dActor_c *obj, int duration) (the name by its place in NSMBW-
 * Decomp's source) */
static void pb_setNoHitObjBg(GM_CTX) {
    gm_set_u32(R(3) + (AC_BC + 84), R(4));
    gm_set_u32(R(3) + PL_NO_HIT_OBJ_TIMER, R(5));
}

/* 0x800543E0: void daPlBase_c::bgCheck(int i) - (gm_d_player_conv.c) */
static void pb_bgCheck(GM_CTX) {
    I2_FN(0x800543E0u);
    NV_R(31, R(4));
    R(4) = STATUS_AUTO_BOUNCE;
    NV_R(30, R(3));
    BL(0x80054404u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(30);
    R(4) = STATUS_86;
    BL(0x80054410u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(30);
    R(4) = STATUS_IS_SPIN_HOLD_REQ;
    BL(0x8005441Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(30);
    R(4) = STATUS_EXTRA_PUSH_FORCE;
    BL(0x80054428u, hle_clearFlag__10daPlBase_cFi);
    R(0) = gm_u32(R(30) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + AC_POS_Y);
        STFS(R(30) + PL_D8C, 0);
    }
    R(3) = R(30);
    BL(0x80054444u, hle_fn_80054370);
    R(3) = R(30) + PL_AIR_WALK_TIMER;
    BL(0x8005444Cu, hle_fn_80052ED0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x8005445Cu, hle_fn_80055810);
    }
    R(3) = R(30);
    R(4) = STATUS_7E;
    BL(0x80054468u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80054478u, hle_fn_800544F0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + VT_CHECK_BG_CROSS_SUB);
        ctx->ctr = R(12);
        ICALL(0x8005448Cu);
    }
    R(3) = R(30);
    BL(0x80054494u, hle_fn_80055330);
    R(3) = R(30);
    R(4) = STATUS_7E;
    BL(0x800544A0u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x800544B0u, hle_fn_80055530);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + VT_POST_BG_CROSS);
    ctx->ctr = R(12);
    ICALL(0x800544C4u);
}

/* 0x800544F0: void daPlBase_c::checkBgCross() - (gm_d_player_conv.c) */
static void pb_checkBgCross(GM_CTX) {
    I2_FN(0x800544F0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + PL_POWERUP);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (!(!CR_BIT(ctx, 2)
         || (R(0) = gm_u32(R(3) + PL_OLD_BG_CROSS1),
             R(0) = R(0) & 0x60u,
             CR0(ctx, R(0)),
             !CR_BIT(ctx, 2)))) {
        LFS(1, R(3) + AC_LAST_POS_X);
        LFS(0, R(3) + AC_POS_X);
        LFS(31, F_ONE);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(31, F_MINUS_ONE);
        }
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + VT_GET_WALL_BG_POINT_DATA);
        ctx->ctr = R(12);
        ICALL(0x80054558u);
        R(6) = gm_u32(R(3) + 4);
        R(0) = 0x43300000u;
        R(5) = gm_u32(R(3) + 8);
        R(3) = R(29) + AC_BC;
        LFS(0, F_3);
        R(4) = sp + 64;
        R(5) = R(6) + R(5);
        gm_set_u32(sp + 80, R(0));
        R(0) = R(5) ^ 0x80000000u;
        FS(2, F(0) * F(31));
        gm_set_u32(sp + 84, R(0));
        R(5) = sp + 52;
        FU(3) = ld64(base, D_INT_TO_FLOAT);
        R(6) = sp + 24;
        FU(1) = ld64(base, sp + 80);
        LFS(0, R(29) + AC_LAST_POS_X);
        FS(5, F(1) - F(3));
        LFS(4, F_4096);
        FS(6, F(0) - F(2));
        LFS(3, F_HALF);
        LFS(1, R(29) + AC_LAST_POS_Y);
        FS(0, F(5) / F(4));
        LFS(7, R(29) + AC_LAST_POS_Z);
        STFS(sp + 72, 7);
        STFS(sp + 64, 6);
        FS(4, F(0) * F(3));
        FS(0, F(1) + F(4));
        STFS(sp + 68, 0);
        LFS(1, R(29) + AC_POS_Y);
        LFS(0, R(29) + AC_POS_X);
        LFS(3, R(29) + AC_POS_Z);
        FS(1, F(1) + F(4));
        FS(0, F(0) + F(2));
        STFS(sp + 60, 3);
        STFS(sp + 52, 0);
        STFS(sp + 56, 1);
        BL(0x800545ECu, hle_checkWallPlayer__5dBc_cFPC7mVec3_cPC7mVec3_cPf);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!(CR_BIT(ctx, 2)
             || (LFS(1, sp + 24), LFS(0, sp + 64), cr_fcmp(ctx, 0, F(1), F(0)), CR_BIT(ctx, 2)))) {
            LFS(0, F_3);
            FS(0, F(0) * F(31));
            FS(0, F(1) - F(0));
            STFS(R(29) + AC_POS_X, 0);
        }
    }
    R(3) = R(29);
    R(4) = STATUS_80;
    BL(0x80054620u, hle_setFlag__10daPlBase_cFi);
    R(4) = R(29);
    R(3) = R(29) + AC_BC;
    BL(0x8005462Cu, hle_checkBgPlr__5dBc_cFP8dActor_c);
    NV_R(31, R(3));
    R(3) = R(29);
    R(4) = STATUS_80;
    BL(0x8005463Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(29);
    R(4) = STATUS_7F;
    BL(0x80054648u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = R(31) & 0x3C000000u;
    CR0(ctx, R(0));
    R(5) = (uint32_t)gm_s16(R(29) + PL_MOVE_SAKA_ANGLE);
    R(4) = (uint32_t)gm_s16(R(29) + PL_STILL_SAKA_ANGLE);
    R(3) = 0;
    R(0) = gm_u32(R(29) + (AC_BC + 144));
    gm_set_u16(R(29) + PL_PREV_MOVE_SAKA_ANGLE, R(5));
    gm_set_u16(R(29) + PL_PREV_STILL_SAKA_ANGLE, R(4));
    gm_set_u16(R(29) + PL_STILL_SAKA_ANGLE, R(3));
    gm_set_u16(R(29) + PL_MOVE_SAKA_ANGLE, R(3));
    gm_set_u32(R(29) + PL_STAND_ON_UNIT_TYPE, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(31) & 0x4000000u;
        CR0(ctx, R(0));
        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
        R(0) = R(0) | 0x2u;
        gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
            R(0) = R(0) | 0x800000u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
        }
        R(0) = R(31) & 0x40000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
            R(0) = R(0) | 0x80000000u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
        }
        R(0) = R(31) & 0x80000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
            R(0) = R(0) | 0x200000u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
        }
        R(3) = R(29) + AC_BC;
        BL(0x800546CCu, hle_getHeadAttr__5dBc_cFv);
        R(0) = R(3) & 0xFFFFu;
        cr_cmp_u(ctx, 0, R(0), 0x6u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
            R(0) = R(0) | 0x4u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
        }
        R(0) = R(31) & 0x20000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(29) + (AC_BC + 196));
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
            R(0) = R(0) | 0x1000000u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(0) | 0x4000000u;
                gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(0) | 0x2000000u;
                    gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
                }
            }
            R(3) = gm_u32(R(29) + (AC_BC + 92));
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!((CR_BIT(ctx, 2)
                  || (R(3) = gm_u32(R(3)), cr_cmp_s(ctx, 0, (int32_t)R(3), 0), CR_BIT(ctx, 2)))
                 || (R(0) = gm_u16(R(3) + 8),
                     cr_cmp_u(ctx, 0, R(0), 0x205u),
                     !(CR_BIT(ctx, 2) || (cr_cmp_u(ctx, 0, R(0), 0x206u), CR_BIT(ctx, 2)))))) {
                R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
                R(0) = R(0) | 0x8000000u;
                gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
            }
        }
    }
    NV_R(30, R(31) & 0x1FE000u);
    CR0(ctx, R(30));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        R(4) = STATUS_RIDE_NUT_2;
        BL(0x80054A88u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
            R(3) = 0;
            LFS(0, R(29) + PL_RIDE_NUT_HEIGHT);
            R(0) = R(0) | 0x1u;
            STFS(R(29) + AC_POS_Y, 0);
            gm_set_u16(R(29) + PL_MOVE_SAKA_ANGLE, R(3));
            gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
        }
        LFS(2, R(29) + PL_MODEL_HEIGHT);
        R(3) = sp + 28;
        LFS(1, R(29) + AC_POS_Y);
        R(4) = sp + 16;
        LFS(0, F_8);
        R(5) = sp + 12;
        FS(31, F(1) + F(2));
        LFS(2, R(29) + AC_POS_Z);
        LFS(1, R(29) + AC_POS_X);
        R(8) = 8;
        STFS(sp + 28, 1);
        FS(0, F(0) + F(31));
        STFS(sp + 36, 2);
        STFS(sp + 32, 0);
        R(6) = gm_u8(R(29) + AC_LAYER);
        R(7) = gm_u8(R(29) + PL_AMI_LAYER);
        BL(0x80054AF0u, hle_checkGround__5dBc_cFPC7mVec3_cPfPiUcUcSc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!((CR_BIT(ctx, 2)
              || (LFS(1, sp + 32),
                  LFS(0, sp + 16),
                  cr_fcmp(ctx, 0, F(1), F(0)),
                  CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))),
                  !CR_BIT(ctx, 2)))
             || (cr_fcmp(ctx, 0, F(31), F(0)),
                 CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))),
                 !CR_BIT(ctx, 2)))) {
            R(0) = gm_u32(sp + 12);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
                R(0) = R(0) | 0x200u;
                gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
            } else {
                R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
                R(0) = R(0) | 0x400u;
                gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
            }
            LFS(0, sp + 16);
            STFS(R(29) + PL_KANI_HEIGHT, 0);
        }
    } else {
        LFS(1, R(29) + AC_SPEED_F);
        R(3) = R(29) + AC_BC;
        BL(0x80054770u, hle_getSakaAngleBySpeed__5dBc_cFf);
        gm_set_u16(R(29) + PL_MOVE_SAKA_ANGLE, R(3));
        R(3) = R(29) + AC_BC;
        R(4) = 0;
        BL(0x80054780u, hle_getSakaAngle__5dBc_cFUc);
        R(0) = R(31) & 0x4000u;
        CR0(ctx, R(0));
        gm_set_u16(R(29) + PL_STILL_SAKA_ANGLE, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
            R(0) = R(0) | 0x80u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
        }
        R(0) = R(31) & 0x400000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
            R(0) = R(0) | 0x40000000u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
        }
        R(0) = R(31) & 0x800000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
            R(0) = R(0) | 0x400000u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
        }
        R(0) = R(31) & 0x1000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
            R(0) = R(0) | 0x10u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
        }
        R(0) = (uint32_t)gm_s16(R(29) + PL_MOVE_SAKA_ANGLE);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!(!CR_BIT(ctx, 1)
             || (R(3) = gm_u32(R(29) + PL_NOW_BG_CROSS1),
                 R(0) = R(3) & 0x2u,
                 CR0(ctx, R(0)),
                 CR_BIT(ctx, 2)))) {
            LFS(0, F_ZERO);
            R(0) = R(3) | 0x2000000u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
            STFS(R(29) + AC_SPEED_F, 0);
        }
        R(3) = R(29) + AC_BC;
        BL(0x80054804u, hle_getFootAttr__5dBc_cFv);
        R(0) = R(3) & 0xFFFFu;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
            R(0) = R(0) | 0x8000000u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
                R(0) = R(0) | 0x8u;
                gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
                    R(0) = R(0) | 0x80000000u;
                    gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
                        R(0) = R(0) | 0x40000000u;
                        gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
                    }
                }
            }
        }
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, F_ZERO);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = R(31) & 0x200000u;
            CR0(ctx, R(0));
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
            R(0) = R(0) | 0x1u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
                R(0) = R(0) | 0x1u;
                gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
            }
            R(0) = R(31) & 0x18000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
                R(0) = R(0) | 0x2u;
                gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
            }
            LFS(1, R(29) + AC_POS_Y);
            LFS(0, R(29) + AC_LAST_POS_Y);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!(!CR_BIT(ctx, 1)
                 || (R(4) = gm_u32(R(29) + PL_NOW_BG_CROSS2),
                     R(0) = R(4) & 0x80u,
                     CR0(ctx, R(0)),
                     !CR_BIT(ctx, 2)))) {
                R(0) = R(4) | 0x20u;
                gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
            }
            R(0) = R(3) & 0xFFFFu;
            cr_cmp_u(ctx, 0, R(0), 0xFu);
            if (!CR_BIT(ctx, 1)) {
                R(3) = LIS(PB_DATA_80308488);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = PB_DATA_80308488;
                R(3) = gm_u32(R(3) + R(0));
                ctx->ctr = R(3);
                switch (ctx->ctr) {
                case 0x800548F8u: {
                    R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
                    R(3) = 1;
                    gm_set_u32(R(29) + PL_GROUND_TYPE, R(3));
                    R(0) = R(0) | 0x400000u;
                    gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
                    break;
                }
                case 0x80054910u: {
                    R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
                    R(3) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
                    R(0) = R(0) & 0x2u;
                    CR0(ctx, R(0));
                    R(0) = R(3) | 0x4000000u;
                    gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 2;
                        gm_set_u32(R(29) + PL_GROUND_TYPE, R(0));
                    } else {
                        R(0) = 7;
                        gm_set_u32(R(29) + PL_GROUND_TYPE, R(0));
                    }
                    break;
                }
                case 0x80054940u: {
                    R(3) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
                    R(0) = 9;
                    gm_set_u32(R(29) + PL_GROUND_TYPE, R(0));
                    R(0) = R(3) | 0x4000000u;
                    gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
                    break;
                }
                case 0x80054958u: {
                    R(0) = 4;
                    gm_set_u32(R(29) + PL_GROUND_TYPE, R(0));
                    break;
                }
                case 0x80054964u: {
                    R(0) = R(31) & 0x2000000u;
                    CR0(ctx, R(0));
                    R(0) = 3;
                    gm_set_u32(R(29) + PL_GROUND_TYPE, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
                        R(0) = R(0) | 0x800000u;
                        gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
                    } else {
                        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
                        R(0) = R(0) | 0x1000000u;
                        gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
                    }
                    break;
                }
                case 0x80054994u: {
                    R(3) = R(29);
                    R(4) = STATUS_PENGUIN_SLIDE;
                    BL(0x800549A0u, hle_testFlag__10daPlBase_cFi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
                        R(0) = R(0) | 0x100u;
                        gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
                    } else {
                        LFS(1, F_FOUR);
                        R(3) = sp + 40;
                        LFS(0, R(29) + AC_POS_Y);
                        R(4) = sp + 20;
                        LFS(3, R(29) + AC_POS_Z);
                        R(7) = 8;
                        LFS(2, R(29) + AC_POS_X);
                        FS(0, F(1) + F(0));
                        STFS(sp + 40, 2);
                        STFS(sp + 44, 0);
                        STFS(sp + 48, 3);
                        R(5) = gm_u8(R(29) + AC_LAYER);
                        R(6) = gm_u8(R(29) + PL_AMI_LAYER);
                        BL(0x800549E0u, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (!(CR_BIT(ctx, 2)
                             || (LFS(2, sp + 20),
                                 LFS(1, R(29) + AC_POS_Y),
                                 LFS(0, F_TWO),
                                 FS(1, F(2) - F(1)),
                                 FU(1) = FU(1) & ~0x8000000000000000ull,
                                 F(1) = frsp(F(1)),
                                 cr_fcmp(ctx, 0, F(1), F(0)),
                                 !CR_BIT(ctx, 0)))) {
                            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
                            R(0) = R(0) | 0x100u;
                            gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
                        }
                    }
                    break;
                }
                case 0x80054A28u: {
                    R(0) = 6;
                    gm_set_u32(R(29) + PL_GROUND_TYPE, R(0));
                    break;
                }
                case 0x80054A34u: {
                    R(0) = 10;
                    gm_set_u32(R(29) + PL_GROUND_TYPE, R(0));
                    break;
                }
                case 0x80054A3Cu: {
                    break;
                }
                default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
                }
            }
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
            R(0) = R(0) & 0x2u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(31) & 0x40000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 8;
                    gm_set_u32(R(29) + PL_GROUND_TYPE, R(0));
                }
                R(0) = R(31) & 0x80000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 11;
                    gm_set_u32(R(29) + PL_GROUND_TYPE, R(0));
                }
                R(0) = R(31) & 0x100000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 12;
                    gm_set_u32(R(29) + PL_GROUND_TYPE, R(0));
                }
            }
        }
    }
    LFS(1, R(29) + AC_SPEED_Y);
    LFS(0, F_ZERO);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!(!CR_BIT(ctx, 0)
         || (R(3) = R(29),
             R(4) = STATUS_BIG_JUMP,
             BL(0x80054B64u, hle_testFlag__10daPlBase_cFi),
             cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
             !(!CR_BIT(ctx, 2)
              || (R(3) = R(29),
                  R(4) = STATUS_4E,
                  BL(0x80054B78u, hle_testFlag__10daPlBase_cFi),
                  cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                  !CR_BIT(ctx, 2)))))) {
        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
        R(3) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
        R(0) = R(0) | 0x42u;
        gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
        R(0) = R(3) | 0x1u;
        gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u8(R(29) + AC_LAYER);
        R(3) = R(29) + AC_POS_X;
        R(6) = gm_u8(R(29) + PL_AMI_LAYER);
        R(4) = sp + 8;
        BL(0x80054BC4u, hle_checkGroundHalf__5dBc_cFPC7mVec3_cPfUcUc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!(CR_BIT(ctx, 2)
             || (LFS(2, R(29) + AC_POS_Y),
                 LFS(1, F_SIXTEEN),
                 LFS(0, sp + 8),
                 FS(1, F(2) - F(1)),
                 cr_fcmp(ctx, 0, F(1), F(0)),
                 !CR_BIT(ctx, 0)))) {
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
            R(0) = R(0) | 0x40u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
        }
    } else {
        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
        R(0) = R(0) | 0x40u;
        gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
    }
    R(0) = R(31) & 0x100u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2);
        R(0) = R(0) | 0x20000000u;
        gm_set_u32(R(29) + PL_NOW_BG_CROSS2, R(0));
    }
    R(0) = R(31) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)
        || (R(3) = R(29),
            R(4) = STATUS_SLOPE_HEAD_PUSH_L,
            BL(0x80054C18u, hle_testFlag__10daPlBase_cFi),
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
            !CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
        R(0) = R(0) | 0x20u;
        gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
    }
    R(0) = R(31) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)
        || (R(3) = R(29),
            R(4) = STATUS_SLOPE_HEAD_PUSH_R,
            BL(0x80054C40u, hle_testFlag__10daPlBase_cFi),
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
            !CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
        R(0) = R(0) | 0x40u;
        gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
    }
    R(4) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
    R(0) = R(4) & 0x60u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(29) + AC_SPEED_X);
        LFS(0, F_ZERO);
        R(0) = (uint32_t)gm_s16(R(29) + (AC_BC + 200));
        cr_fcmp(ctx, 0, F(1), F(0));
        gm_set_u16(R(29) + PL_ADJACENT_SLOPE_ANGLE, R(0));
        if (!CR_BIT(ctx, 0)) {
            if (!CR_BIT(ctx, 1)) {
                R(0) = gm_u8(R(29) + AC_DIRECTION);
                R(3) = D_2_122eNEG_314;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(0) = gm_u32(R(3) + R(0));
                R(0) = R(31) &R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = R(4) | 0x4u;
                    gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
                }
            } else {
                R(0) = R(4) & 0x40u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = R(4) | 0x4u;
                    gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
                }
            }
        } else {
            R(0) = R(4) & 0x20u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) | 0x4u;
                gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
            }
        }
    }
    R(0) = R(31) & 0xC0u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(29) + (AC_BC + 96));
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 208);
            R(0) = R(0) & 0x800000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
                R(0) = R(0) | 0x800u;
                gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
            }
            R(0) = gm_u32(R(3) + 200);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!(!CR_BIT(ctx, 2)
                 || (R(3) = gm_u32(R(3) + 188),
                     R(0) = (uint32_t)gm_s16(R(3)),
                     cr_cmp_s(ctx, 0, (int32_t)R(0), 0),
                     CR_BIT(ctx, 2)))) {
                R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
                R(0) = R(0) | 0x800u;
                gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
            }
        }
        R(0) = R(31) & 0x80u;
        CR0(ctx, R(0));
        if (!(CR_BIT(ctx, 2)
             || (R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1),
                 R(3) = R(29),
                 R(4) = 1,
                 R(0) = R(0) | 0x80u,
                 gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0)),
                 BL(0x80054D38u, hle_fn_80054EF0),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                 CR_BIT(ctx, 2)))) {
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
            R(0) = R(0) | 0x200u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
        }
        R(0) = R(31) & 0x40u;
        CR0(ctx, R(0));
        if (!(CR_BIT(ctx, 2)
             || (R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1),
                 R(3) = R(29),
                 R(4) = 0,
                 R(0) = R(0) | 0x100u,
                 gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0)),
                 BL(0x80054D6Cu, hle_fn_80054EF0),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                 CR_BIT(ctx, 2)))) {
            R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
            R(0) = R(0) | 0x400u;
            gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
        }
    }
    R(0) = R(31) & 0x2Au;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
        R(0) = R(0) | 0x8u;
        gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
    }
    R(0) = R(31) & 0x15u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
        R(0) = R(0) | 0x10u;
        gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
    }
    R(0) = R(31) & 0x800u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
        R(0) = R(0) | 0x1000u;
        gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
    }
    R(0) = R(31) & 0x1000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
        R(0) = R(0) | 0x2000u;
        gm_set_u32(R(29) + PL_NOW_BG_CROSS1, R(0));
    }
    R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x8000000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29);
        BL(0x80054DE4u, hle_fn_800556F0);
    }
    R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(29) + AC_POS_Y);
        STFS(R(29) + PL_TOP_HEIGHT, 0);
    } else {
        LFS(1, R(29) + PL_TOP_HEIGHT);
        LFS(0, R(29) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(29) + PL_TOP_HEIGHT, 0);
        }
        LFS(0, R(29) + PL_TOP_HEIGHT);
        STFS(R(29) + PL_AIR_TOP_HEIGHT, 0);
    }
    R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!((CR_BIT(ctx, 2)
          || (R(3) = gm_u32(R(29) + PL_NOW_BG_CROSS2),
              R(0) = R(3) & 0x800000u,
              CR0(ctx, R(0)),
              CR_BIT(ctx, 2)))
         || (R(0) = R(3) & 0x80000000u, CR0(ctx, R(0)), !CR_BIT(ctx, 2)))) {
        R(3) = R(29);
        R(4) = 0;
        R(5) = 10;
        BL(0x80054E48u, hle_HurtMarioBecauseOfBeingSquashed);
    }
    R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!(CR_BIT(ctx, 2)
         || (R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2),
             R(0) = R(0) & 0x2u,
             CR0(ctx, R(0)),
             !CR_BIT(ctx, 2)))) {
        R(3) = R(29);
        R(4) = 0;
        R(5) = 9;
        BL(0x80054E70u, hle_HurtMarioBecauseOfBeingSquashed);
    }
    R(3) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
    R(0) = R(3) & 0x20u;
    CR0(ctx, R(0));
    if (!(CR_BIT(ctx, 2) || (R(0) = R(3) & 0x80u, CR0(ctx, R(0)), !CR_BIT(ctx, 2)))) {
        R(3) = R(29);
        R(4) = 0;
        R(5) = 12;
        BL(0x80054E94u, hle_HurtMarioBecauseOfBeingSquashed);
    }
    R(3) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
    R(0) = R(3) & 0x40u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2) || (R(0) = R(3) & 0x100u, CR0(ctx, R(0)), !CR_BIT(ctx, 2))) {
        return;
    }
    R(3) = R(29);
    R(4) = 0;
    R(5) = 11;
    BL(0x80054EB8u, hle_HurtMarioBecauseOfBeingSquashed);
}

/* 0x80054EE0: const sBcMany *daPlBase_c::getWallBgPointData() (the vtable's slot 58) */
static void pb_getWallBgPointData(GM_CTX) {
    R(3) = 0;
}

/* 0x80054F80: void daPlBase_c::postBgCross() (the vtable's slot 62) - (gm_d_player_conv.c) */
static void pb_postBgCross(GM_CTX) {
    I2_FN(0x80054F80u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(3) + AC_SPEED_Y);
        LFS(0, F_ZERO);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (((((CR_BIT(ctx, 1)
                || (R(4) = STATUS_4E,
                    BL(0x80054FB8u, hle_testFlag__10daPlBase_cFi),
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                    !CR_BIT(ctx, 2)))
               && (R(0) = gm_u32(R(31) + PL_OLD_BG_CROSS1),
                   R(0) = R(0) & 0x2u,
                   CR0(ctx, R(0)),
                   CR_BIT(ctx, 2)))
              && (R(3) = gm_u32(R(31) + PL_NOW_BG_CROSS2),
                  R(0) = R(3) & 0x2000000u,
                  CR0(ctx, R(0)),
                  CR_BIT(ctx, 2)))
             && (R(0) = R(3) & 0x80000000u, CR0(ctx, R(0)), CR_BIT(ctx, 2)))
            && (R(0) = R(3) & 0x4u, CR0(ctx, R(0)), CR_BIT(ctx, 2))) {
            R(0) = gm_u32(R(31) + PL_POWERUP);
            R(5) = 0;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (CR_BIT(ctx, 2)) {
                R(5) = 1;
            }
            R(0) = R(3) & 0x200000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(3) & 0x1000000u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 626;
                    R(6) = 0;
                    BL(0x80055060u, hle_fn_80057EE0);
                } else {
                    R(0) = R(3) & 0x4000000u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(31);
                        R(4) = 641;
                        R(6) = 0;
                        BL(0x8005504Cu, hle_fn_80057EE0);
                    } else {
                        R(3) = R(31);
                        R(4) = 626;
                        R(6) = 0;
                        BL(0x80055038u, hle_fn_80057EE0);
                    }
                }
            } else {
                R(3) = R(31);
                R(4) = 627;
                R(6) = 0;
                BL(0x80055014u, hle_fn_80057EE0);
            }
        }
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_ZERO);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = 0;
            STFS(R(31) + AC_SPEED_Y, 0);
            R(3) = R(31);
            R(4) = STATUS_BF;
            gm_set_u32(R(31) + PL_NO_GRAVITY_TIMER, R(0));
            BL(0x80055088u, hle_setFlag__10daPlBase_cFi);
        }
    }
    R(3) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0xC0000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(2, R(31) + (AC_BC + 32));
            LFS(1, R(31) + (AC_BC + 36));
            LFS(0, R(31) + (AC_BC + 40));
            STFS(R(31) + PL_BG_PUSH_FORCE_X, 2);
            STFS(R(31) + PL_BG_PUSH_FORCE_Y, 1);
            STFS(R(31) + PL_BG_PUSH_FORCE_Z, 0);
        }
        R(3) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(0) = R(3) & 0x4000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)
            || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS2),
                R(0) = R(0) & 0x4u,
                CR0(ctx, R(0)),
                !CR_BIT(ctx, 2))) {
            LFS(0, F_ZERO);
            STFS(R(31) + AC_SPEED_Y, 0);
        } else {
            R(0) = R(3) & 0x8000000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x80055120u, hle_fn_8004B1A0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)
                    || (R(3) = R(31),
                        R(4) = STATUS_SLIP_ACTIVE,
                        BL(0x80055134u, hle_testFlag__10daPlBase_cFi),
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                        !CR_BIT(ctx, 2))) {
                    LFS(0, F_ZERO);
                    STFS(R(31) + AC_SPEED_Y, 0);
                } else {
                    LFS(0, F_MINUS_TWO);
                    STFS(R(31) + AC_SPEED_Y, 0);
                }
            } else {
                LFS(0, F_ZERO);
                R(3) = R(31);
                STFS(R(31) + AC_SPEED_Y, 0);
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(12) = gm_u32(R(12) + VT_GET_SAND_SINK_RATE);
                ctx->ctr = R(12);
                ICALL(0x800550FCu);
                LFS(2, R(31) + (AC_BC + 36));
                LFS(0, F_ZERO);
                FS(1, F(2) * F(1));
                STFS(R(31) + PL_BG_PUSH_FORCE_X, 0);
                STFS(R(31) + PL_BG_PUSH_FORCE_Y, 1);
                STFS(R(31) + PL_BG_PUSH_FORCE_Z, 0);
            }
        }
        R(3) = R(31);
        R(4) = STATUS_5F;
        BL(0x8005515Cu, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, F_ZERO);
            STFS(R(31) + AC_SPEED_F, 0);
        }
        R(3) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(0) = R(3) & 0x8000u;
        CR0(ctx, R(0));
        if (!(CR_BIT(ctx, 2) || (R(0) = R(3) & 0x4000u, CR0(ctx, R(0)), !CR_BIT(ctx, 2)))) {
            R(0) = 5;
            gm_set_u32(R(31) + PL_GROUND_TYPE, R(0));
        }
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS2);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (!(((!CR_BIT(ctx, 2)
               || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1),
                   R(0) = R(0) & 0x2u,
                   CR0(ctx, R(0)),
                   CR_BIT(ctx, 2)))
              || (R(3) = R(31) + AC_BC,
                  BL(0x800551A8u, hle_getSakaType__5dBc_cFv),
                  cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                  CR_BIT(ctx, 2)))
             || (R(4) = gm_u8(R(31) + AC_DIRECTION),
                 R(3) = R(31) + AC_BC,
                 BL(0x800551BCu, hle_getSakaUpDown__5dBc_cFUc),
                 cr_cmp_u(ctx, 0, R(3), 0x1u),
                 !CR_BIT(ctx, 2)))) {
            R(0) = gm_u8(R(31) + AC_DIRECTION);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = STATUS_SLOPE_HEAD_PUSH_L;
                BL(0x800551ECu, hle_setFlag__10daPlBase_cFi);
            } else {
                R(3) = R(31);
                R(4) = STATUS_SLOPE_HEAD_PUSH_R;
                BL(0x800551DCu, hle_setFlag__10daPlBase_cFi);
            }
            LFS(1, F_ZERO);
            LFS(0, R(31) + AC_LAST_POS_X);
            STFS(R(31) + AC_SPEED_F, 1);
            STFS(R(31) + AC_POS_X, 0);
        }
    }
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (((!CR_BIT(ctx, 2)
          || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS2),
              R(0) = R(0) & 0x2u,
              CR0(ctx, R(0)),
              !CR_BIT(ctx, 2)))
         || (R(0) = gm_u32(R(31) + PL_OLD_BG_CROSS1),
             R(0) = R(0) & 0x1u,
             CR0(ctx, R(0)),
             CR_BIT(ctx, 2)))
        || (R(0) = gm_u32(R(31) + PL_OLD_BG_CROSS2),
            R(0) = R(0) & 0x2u,
            CR0(ctx, R(0)),
            CR_BIT(ctx, 2))) {
        return;
    }
    LFS(0, R(31) + AC_SPEED_F);
    LFS(2, F_ZERO);
    FU(3) = FU(0) & ~0x8000000000000000ull;
    LFS(1, F_SIDE_LIMIT_R);
    STFS(R(31) + PL_1134, 2);
    F(3) = frsp(F(3));
    cr_fcmp(ctx, 0, F(3), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)
        || (LFS(3, R(31) + AC_1EB_X),
            FS(0, F(3) * F(0)),
            cr_fcmp(ctx, 0, F(0), F(2)),
            !CR_BIT(ctx, 1))) {
        return;
    }
    FU(0) = FU(3) & ~0x8000000000000000ull;
    STFS(R(31) + PL_1134, 3);
    F(2) = frsp(F(0));
    cr_fcmp(ctx, 0, F(2), F(1));
    if (!(!CR_BIT(ctx, 1) || (LFS(0, F_ONE), cr_fcmp(ctx, 0, F(2), F(0)), !CR_BIT(ctx, 0)))) {
        cr_fcmp(ctx, 0, F(3), F(0));
        if (!CR_BIT(ctx, 1)) {
            LFS(3, F_MINUS_ONE);
        } else {
            FU(3) = FU(0);
        }
    }
    LFS(0, R(31) + AC_POS_X);
    FS(0, F(0) + F(3));
    STFS(R(31) + AC_POS_X, 0);
}

/* 0x800552C0: float daPlBase_c::getSandSinkRate() (the vtable's slot 63) */
static void pb_getSandSinkRate(GM_CTX) {
    LFS(1, F_ZERO);
}

/* 0x80055330: void daPlBase_c::checkWater() - (gm_d_player_conv.c) */
static void pb_checkWater(GM_CTX) {
    I2_FN(0x80055330u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, R(3));
    R(4) = R(31) + PL_WATER_HEIGHT;
    LFS(0, R(3) + PL_WATER_HEIGHT);
    gm_set_u8(R(3) + PL_WATER_TYPE, R(0));
    LFS(1, R(3) + AC_POS_X);
    STFS(R(3) + PL_PREV_WATER_HEIGHT, 0);
    LFS(2, R(3) + AC_POS_Y);
    R(5) = gm_u32(DBG_C_M_BG_P);
    R(5) = R(5) + 0x90000u;
    LFS(0, R(5) + -400);
    STFS(R(3) + PL_WATER_HEIGHT, 0);
    R(3) = gm_u8(R(3) + AC_LAYER);
    BL(0x8005537Cu, hle_checkWater__5dBc_cFffUcPf);
    NV_R(30, R(3) & 0xFFu);
    CR0(ctx, R(30));
    if (!((CR_BIT(ctx, 2)
          || (LFS(1, R(31) + AC_POS_Y),
              LFS(0, R(31) + PL_WATER_HEIGHT),
              cr_fcmp(ctx, 0, F(1), F(0)),
              CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))),
              !CR_BIT(ctx, 2)))
         || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1),
             cr_cmp_u(ctx, 0, R(30), 0x2u),
             R(0) = R(0) | 0x8000u,
             gm_set_u32(R(31) + PL_NOW_BG_CROSS1, R(0)),
             !CR_BIT(ctx, 2)))) {
        R(0) = R(0) | 0x40000u;
        gm_set_u32(R(31) + PL_NOW_BG_CROSS1, R(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (CR_BIT(ctx, 2) || (cr_cmp_u(ctx, 0, R(30), 0x2u), CR_BIT(ctx, 2))) {
        R(3) = R(31);
        BL(0x800553CCu, hle_fn_800552D0);
        FU(2) = FU(1);
        LFS(1, R(31) + AC_POS_X);
        R(3) = gm_u8(R(31) + AC_LAYER);
        R(4) = R(31) + PL_WATER_HEIGHT;
        BL(0x800553E0u, hle_checkWater__5dBc_cFffUcPf);
        NV_R(30, R(3) & 0xFFu);
        cr_cmp_u(ctx, 0, R(30), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(0) = R(0) | 0x4000u;
        R(0) = R(0) | 0x10000u;
        gm_set_u32(R(31) + PL_NOW_BG_CROSS1, R(0));
    }
    R(0) = R(30) + -3;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(31);
        R(4) = STATUS_7E;
        BL(0x8005550Cu, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        gm_set_u8(R(31) + PL_WATER_TYPE, R(30));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(3) = sp + 16;
        R(0) = R(0) | 0x40000u;
        gm_set_u32(R(31) + PL_NOW_BG_CROSS1, R(0));
        BL(0x80055430u, hle_getAirWaterHitPos__5dBc_cFP7mVec2_c);
        LFS(1, sp + 20);
        R(3) = sp + 8;
        LFS(0, sp + 16);
        LFS(2, R(31) + AC_POS_Z);
        STFS(R(31) + PL_AIR_WATER_HIT_POS_X, 0);
        STFS(R(31) + PL_AIR_WATER_HIT_POS_Y, 1);
        STFS(R(31) + PL_AIR_WATER_HIT_POS_Z, 2);
        BL(0x80055450u, hle_getAirWaterHitAngle__5dBc_cFPs);
        R(0) = (uint32_t)gm_s16(sp + 8);
        gm_set_u16(R(31) + PL_AIR_WATER_HIT_ANGLE, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80055464u, hle_fn_800552D0);
        LFS(0, R(31) + PL_WATER_HEIGHT);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
            R(0) = R(0) | 0x4000u;
            gm_set_u32(R(31) + PL_NOW_BG_CROSS1, R(0));
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + VT_GET_HEAD_BG_POINT_DATA);
        ctx->ctr = R(12);
        ICALL(0x80055494u);
        R(3) = gm_u32(R(3) + 12);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(0) = R(3) ^ 0x80000000u;
        FU(3) = ld64(base, D_INT_TO_FLOAT);
        gm_set_u32(sp + 28, R(0));
        LFS(2, F_4096);
        FU(0) = ld64(base, sp + 24);
        LFS(1, R(31) + AC_POS_Y);
        FS(3, F(0) - F(3));
        LFS(0, R(31) + PL_WATER_HEIGHT);
        FS(2, F(3) / F(2));
        FS(1, F(1) + F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
            R(0) = R(0) | 0x10000u;
            gm_set_u32(R(31) + PL_NOW_BG_CROSS1, R(0));
        }
        LFS(1, R(31) + AC_POS_X);
        R(5) = 0;
        LFS(2, R(31) + PL_WATER_HEIGHT);
        R(3) = gm_u8(R(31) + AC_LAYER);
        R(4) = gm_u8(R(31) + PL_AMI_LAYER);
        BL(0x800554F8u, hle_checkWaterDepth__5dBc_cFffUcUcPf);
        gm_set_u32(R(31) + PL_WATER_DEPTH, R(3));
        return;
    }
}

/* 0x80055530: void daPlBase_c::checkDamageBg() - (gm_d_player_conv.c) */
static void pb_checkDamageBg(GM_CTX) {
    I2_FN(0x80055530u);
    R(4) = STATUS_OUT_OF_PLAY;
    NV_R(31, R(3));
    BL(0x8005554Cu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_STUNNED;
    BL(0x80055560u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_53;
    BL(0x80055574u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_GOAL_POLE_NOT_GOAL_NO_MOVE;
    BL(0x80055588u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x8005559Cu, hle_fn_8004DDE0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)
            || (R(3) = R(31),
                R(4) = 5,
                BL(0x800555B0u, hle_fn_8004DB40),
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                !CR_BIT(ctx, 2))) {
            R(4) = gm_u8(R(31) + PL_WATER_TYPE);
            R(3) = gm_u8(R(31) + (AC_BC + 224));
            R(0) = gm_u8(R(31) + (AC_BC + 225));
            cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
            gm_set_u8(R(31) + PL_IS_BG_DAMAGE, R(3));
            gm_set_u8(R(31) + PL_BG_DAMAGE_TYPE, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                R(0) = 7;
                gm_set_u8(R(31) + PL_IS_BG_DAMAGE, R(3));
                gm_set_u8(R(31) + PL_BG_DAMAGE_TYPE, R(0));
                return;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                R(0) = 8;
                gm_set_u8(R(31) + PL_IS_BG_DAMAGE, R(3));
                gm_set_u8(R(31) + PL_BG_DAMAGE_TYPE, R(0));
                return;
            }
            return;
        }
        return;
    }
}

/* 0x80055620: bool daPlBase_c::setBgDamage() - (gm_d_player_conv.c) */
static void pb_setBgDamage(GM_CTX) {
    I2_FN(0x80055620u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + PL_IS_BG_DAMAGE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(4) = gm_u8(R(3) + PL_BG_DAMAGE_TYPE);
    R(0) = 0;
    gm_set_u8(R(3) + PL_IS_BG_DAMAGE, R(0));
    NV_R(31, 1);
    R(0) = (uint32_t)(int8_t)R(4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 7);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
        if (CR_BIT(ctx, 2)) {
            NV_R(31, 10);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
            if (CR_BIT(ctx, 2)) {
                NV_R(31, 11);
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if (!CR_BIT(ctx, 2)
        || (R(12) = gm_u32(R(30) + FB_VTABLE),
            R(3) = R(30),
            R(12) = gm_u32(R(12) + VT_IS_NO_DAMAGE),
            ctx->ctr = R(12),
            ICALL(0x800556A4u),
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
            CR_BIT(ctx, 2))) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(5) = R(31);
        R(4) = 0;
        R(12) = gm_u32(R(12) + VT_SET_DAMAGE2);
        ctx->ctr = R(12);
        ICALL(0x800556D0u);
        return;
    }
    R(3) = 0;
}

/* 0x800556F0: bool daPlBase_c::checkSinkSand() */
static void pb_checkSinkSand(GM_CTX) {
    I2_FN(0x800556F0u);
    gptr sp = gm_frame_sp;
    LFS(0, F_128);
    R(7) = 3;
    NV_R(31, R(3));
    R(4) = R(31) + PL_SINK_SAND_HEIGHT;
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    FS(0, F(2) + F(0));
    STFS(sp + 20, 3);
    R(3) = sp + 20;
    STFS(sp + 28, 1);
    STFS(sp + 24, 0);
    R(5) = gm_u8(R(31) + AC_LAYER);
    R(6) = gm_u8(R(31) + PL_AMI_LAYER);
    BL(0x8005573Cu, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    LFS(1, R(31) + PL_SINK_SAND_HEIGHT);
    LFS(0, R(31) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(0) = R(0) | 0x8000000u;
        gm_set_u32(R(31) + PL_NOW_BG_CROSS1, R(0));
    }
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x8005576Cu, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, R(31) + PL_SINK_SAND_HEIGHT);
    LFS(0, sp + 12);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 2) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(0) = R(0) | 0x10000000u;
        gm_set_u32(R(31) + PL_NOW_BG_CROSS1, R(0));
    }
    LFS(2, R(31) + PL_MODEL_HEIGHT);
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, R(31) + PL_SINK_SAND_HEIGHT);
    FS(0, F(0) + F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    R(0) = R(0) | 0x20000000u;
    gm_set_u32(R(31) + PL_NOW_BG_CROSS1, R(0));
    R(3) = 1;
}

/* 0x800557E0: bool daPlBase_c::checkBGCrossWall(u8 direction) (the name by its place in NSMBW-Decomp's
 * source) - (gm_d_player_conv.c) */
static void pb_checkBGCrossWall(GM_CTX) {
    R(0) = rotl32(R(4), 2) & 0x3FCu;
    R(4) = D_1_35808eNEG_312;
    R(4) = gm_u32(R(4) + R(0));
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    R(3) = R(0) &R(4);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80055900: bool daPlBase_c::revSideLimitCommon(float limitX) - (gm_d_player_conv.c) */
static void pb_revSideLimitCommon(GM_CTX) {
    I2_FN(0x80055900u);
    gptr sp = gm_frame_sp;
    FU(30) = FU(1);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_X);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    cr_fcmp(ctx, 0, F(0), F(1));
    NV_R(31, 0);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 1);
    }
    R(3) = R(30);
    R(4) = STATUS_7E;
    BL(0x80055958u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        STFS(R(30) + AC_POS_X, 30);
        R(3) = 1;
        return;
    }
    R(4) = R(31);
    R(3) = R(30) + AC_BC;
    BL(0x8005596Cu, hle_getSakaMoveAngle__5dBc_cFUc);
    NV_R(31, R(3) & 0xFFFFu);
    CR0(ctx, R(31));
    if (CR_BIT(ctx, 2)) {
        STFS(R(30) + AC_POS_X, 30);
        R(3) = 1;
        return;
    }
    gm_set_u16(sp + 10, R(31));
    R(3) = sp + 10;
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x8005598Cu, hle_SinFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 8, R(31));
    R(3) = sp + 8;
    FU(31) = FU(1);
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800559A8u, hle_CosFIdx__Q24nw4r4mathFf);
    FS(1, F(31) / F(1));
    LFS(2, R(30) + AC_POS_X);
    LFS(0, R(30) + AC_POS_Y);
    FS(2, F(30) - F(2));
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(30) + AC_POS_Y, 0);
    STFS(R(30) + AC_POS_X, 30);
    R(3) = 1;
}

/* 0x80055AE0: bool daPlBase_c::checkDispSideLemit() - (gm_d_player_conv.c) */
static void pb_checkDispSideLemit(GM_CTX) {
    I2_FN(0x80055AE0u);
    R(4) = STATUS_B8;
    NV_R(31, R(3));
    BL(0x80055AFCu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_81;
    BL(0x80055B10u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(LOOP_TYPE);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
            LFS(1, R(31) + AC_POS_X);
            BL(0x80055B40u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
            R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
            LFS(2, R(31) + PL_VIEW_LIMIT_PADDING);
            LFS(0, R(3) + 64);
            FS(3, F(1) + F(2));
            R(0) = gm_u8(R(31) + PL_IS_DISP_LIMIT_L);
            FS(1, F(1) + F(0));
            LFS(0, F_ONE);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            FS(1, F(1) - F(2));
            FS(4, F(0) + F(1));
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(31) + AC_POS_X);
                cr_fcmp(ctx, 0, F(0), F(3));
                if (CR_BIT(ctx, 0)) {
                    R(3) = gm_u32(R(31) + PL_OLD_BG_CROSS1);
                    R(0) = R(3) & 0x400u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2) || (R(0) = R(3) & 0x40u, CR0(ctx, R(0)), CR_BIT(ctx, 2))) {
                        FU(1) = FU(3);
                        R(3) = R(31);
                        BL(0x80055BA4u, hle_fn_80055A00);
                        R(3) = 1;
                        return;
                    }
                    FS(0, F(0) - F(3));
                    R(0) = 1;
                    gm_set_u8(R(31) + PL_IS_DISP_LIMIT_L, R(0));
                    STFS(R(31) + PL_DISP_LIMIT_ADJ_L, 0);
                }
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                if (CR_BIT(ctx, 2)) {
                    LFS(0, R(31) + AC_POS_X);
                    cr_fcmp(ctx, 0, F(0), F(3));
                    if (CR_BIT(ctx, 1)) {
                        R(0) = 0;
                        gm_set_u8(R(31) + PL_IS_DISP_LIMIT_L, R(0));
                    }
                    LFS(1, R(31) + AC_POS_X);
                    LFS(0, R(31) + PL_DISP_LIMIT_ADJ_L);
                    FS(1, F(1) - F(3));
                    cr_fcmp(ctx, 0, F(0), F(1));
                    if (CR_BIT(ctx, 0)
                        || (R(0) = gm_u32(R(31) + PL_OLD_BG_CROSS1),
                            R(0) = R(0) & 0x40u,
                            CR0(ctx, R(0)),
                            !CR_BIT(ctx, 2))) {
                        STFS(R(31) + PL_DISP_LIMIT_ADJ_L, 1);
                    }
                    LFS(0, R(31) + PL_DISP_LIMIT_ADJ_L);
                    LFS(2, R(31) + AC_POS_X);
                    FS(1, F(3) + F(0));
                    cr_fcmp(ctx, 0, F(2), F(1));
                    if (CR_BIT(ctx, 0)) {
                        R(3) = R(31);
                        BL(0x80055C14u, hle_fn_80055A00);
                        R(3) = 1;
                        return;
                    }
                }
            }
            R(0) = gm_u8(R(31) + PL_IS_DISP_LIMIT_R);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(31) + AC_POS_X);
                cr_fcmp(ctx, 0, F(0), F(4));
                if (!CR_BIT(ctx, 1)) {
                    R(3) = 0;
                    return;
                }
                R(3) = gm_u32(R(31) + PL_OLD_BG_CROSS1);
                R(0) = R(3) & 0x200u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2) || (R(0) = R(3) & 0x20u, CR0(ctx, R(0)), CR_BIT(ctx, 2))) {
                    FU(1) = FU(4);
                    R(3) = R(31);
                    BL(0x80055C60u, hle_fn_80055A70);
                    R(3) = 1;
                    return;
                }
                LFS(0, R(31) + AC_LAST_POS_X);
                R(0) = 1;
                gm_set_u8(R(31) + PL_IS_DISP_LIMIT_R, R(0));
                FS(0, F(0) - F(4));
                STFS(R(31) + PL_DISP_LIMIT_ADJ_R, 0);
                R(3) = 0;
                return;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(31) + AC_POS_X);
                cr_fcmp(ctx, 0, F(0), F(4));
                if (CR_BIT(ctx, 0)) {
                    R(0) = 0;
                    gm_set_u8(R(31) + PL_IS_DISP_LIMIT_R, R(0));
                }
                LFS(1, R(31) + AC_POS_X);
                LFS(0, R(31) + PL_DISP_LIMIT_ADJ_R);
                FS(1, F(1) - F(4));
                cr_fcmp(ctx, 0, F(0), F(1));
                if (CR_BIT(ctx, 1)
                    || (R(0) = gm_u32(R(31) + PL_OLD_BG_CROSS1),
                        R(0) = R(0) & 0x20u,
                        CR0(ctx, R(0)),
                        !CR_BIT(ctx, 2))) {
                    STFS(R(31) + PL_DISP_LIMIT_ADJ_R, 1);
                }
                LFS(0, R(31) + PL_DISP_LIMIT_ADJ_R);
                LFS(2, R(31) + AC_POS_X);
                FS(1, F(4) + F(0));
                cr_fcmp(ctx, 0, F(2), F(1));
                if (!CR_BIT(ctx, 1)) {
                    R(3) = 0;
                    return;
                }
                R(3) = R(31);
                BL(0x80055CD4u, hle_fn_80055A70);
                R(3) = 1;
                return;
            }
            R(3) = 0;
            return;
        }
        R(3) = 0;
        return;
    }
    R(3) = 0;
}

/* 0x80055DB0: void daPlBase_c::underOverCheck() - (gm_d_player_conv.c) */
static void pb_underOverCheck(GM_CTX) {
    I2_FN(0x80055DB0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(3, R(3) + AC_VISIBLE_AREA_OFFSET_Y);
    LFS(0, R(3) + AC_POS_Y);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    LFS(1, R(4) + 68);
    FS(0, F(0) + F(3));
    LFS(2, R(4) + 60);
    R(12) = gm_u32(R(12) + VT_IS_ITEM_KINOPIO);
    FS(4, F(2) - F(1));
    LFS(1, F_24);
    LFS(2, R(3) + AC_VISIBLE_AREA_SIZE_Y);
    FS(31, F(4) - F(1));
    FS(30, F(0) + F(2));
    ctx->ctr = R(12);
    ICALL(0x80055E18u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 1);
    }
    R(4) = gm_u32(DBG_C_M_BG_P);
    R(3) = R(4) + 0x90000u;
    R(0) = gm_u8(R(3) + 198);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!(!CR_BIT(ctx, 2)
         || (R(0) = gm_u8(R(3) + 121),
             cr_cmp_u(ctx, 0, R(0), 0x1u),
             !((CR_BIT(ctx, 2) || (cr_cmp_u(ctx, 0, R(0), 0x3u), CR_BIT(ctx, 2)))
              || (R(0) = gm_u32(DAPYMNG_C_MNUM),
                  cr_cmp_s(ctx, 0, (int32_t)R(0), 1),
                  CR_BIT(ctx, 1)))))) {
        NV_R(31, 1);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_fcmp(ctx, 0, F(30), F(31));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + VT_SET_FALL_DOWN_DEMO);
        ctx->ctr = R(12);
        ICALL(0x80055EB0u);
        return;
    }
    cr_fcmp(ctx, 0, F(30), F(31));
    if (!CR_BIT(ctx, 0)
        || (R(3) = R(4) + 0x90000u,
            LFS(0, R(3) + -400),
            cr_fcmp(ctx, 0, F(30), F(0)),
            !CR_BIT(ctx, 0))) {
        return;
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + VT_SET_FALL_DOWN_DEMO);
    ctx->ctr = R(12);
    ICALL(0x80055E90u);
}

/* 0x80055EE0: void daPlBase_c::setFallDownDemo() (the vtable's slot 156) */
static void pb_setFallDownDemo(GM_CTX) {
}

/* 0x80055EF0: void daPlBase_c::checkDispOver() - (gm_d_player_conv.c) */
static void pb_checkDispOver(GM_CTX) {
    I2_FN(0x80055EF0u);
    R(4) = STATUS_DISPLAY_OUT_DEAD;
    NV_R(31, R(3));
    BL(0x80055F0Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_DISPLAY_OUT_NO_DAMAGE;
    BL(0x80055F18u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_ITEM_KINOPIO_DISPLAY_OUT;
    BL(0x80055F24u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_OUT_OF_PLAY;
    BL(0x80055F30u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_53;
    BL(0x80055F44u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = STATUS_7E;
        BL(0x80055F5Cu, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80055FDCu, hle_fn_80055FF0);
            return;
        }
        R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        R(4) = gm_u32(SCSTAGE_P);
        LFS(1, R(3) + 60);
        LFS(0, F_96);
        R(0) = gm_u8(R(4) + 4620);
        FS(2, F(0) + F(1));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!((!CR_BIT(ctx, 2)
              || (R(0) = gm_u8(R(4) + 4621), cr_cmp_u(ctx, 0, R(0), 0x17u), !CR_BIT(ctx, 2)))
             || (R(0) = gm_u8(R(4) + 4622), cr_cmp_s(ctx, 0, (int32_t)R(0), 0), !CR_BIT(ctx, 2)))) {
            LFS(0, F_192);
            FS(2, F(0) + F(1));
        }
        LFS(0, R(31) + AC_POS_Y);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (CR_BIT(ctx, 1)) {
            STFS(R(31) + AC_POS_Y, 2);
        }
        R(3) = R(31);
        BL(0x80055FBCu, hle_fn_80055DB0);
        R(3) = R(31);
        BL(0x80055FC4u, hle_fn_80056620);
        R(0) = 0;
        gm_set_u32(R(31) + PL_BG_PRESS_ACTIVE, R(0));
        R(3) = R(31);
        BL(0x80055FD4u, hle_fn_80055620);
        R(3) = R(31);
        BL(0x80055FDCu, hle_fn_80055FF0);
        return;
    }
}

/* 0x80056360: bool daPlBase_c::setBalloonInDispOut(int) (the vtable's slot 69) */
static void pb_setBalloonInDispOut(GM_CTX) {
    R(3) = 0;
}

/* 0x800563C0: bool daPlBase_c::isBgPress(dActor_c *actor) (the name by its place in NSMBW-Decomp's source) */
static void pb_isBgPress(GM_CTX) {
    R(7) = gm_u32(R(3) + PL_BG_PRESS_FLAGS);
    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 2;
        R(6) = R(3) + FB_PARAM;
        R(8) = 1;
        R(5) = 1;
        ctx->ctr = R(0);
        for (;;) {
            R(0) = SLW(R(5), R(8));
            R(0) = R(7) &R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)
                || (R(3) = gm_u32(R(6) + 952),
                    R(0) = gm_u32(R(4)),
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0)),
                    !CR_BIT(ctx, 2))) {
                R(8) = R(8) + 1;
                R(0) = SLW(R(5), R(8));
                R(0) = R(7) &R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)
                    || (R(3) = gm_u32(R(6) + 956),
                        R(0) = gm_u32(R(4)),
                        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0)),
                        !CR_BIT(ctx, 2))) {
                    R(8) = R(8) + 1;
                    R(0) = SLW(R(5), R(8));
                    R(0) = R(7) &R(0);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)
                        || (R(3) = gm_u32(R(6) + 960),
                            R(0) = gm_u32(R(4)),
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0)),
                            !CR_BIT(ctx, 2))) {
                        R(8) = R(8) + 1;
                        R(0) = SLW(R(5), R(8));
                        R(0) = R(7) &R(0);
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)
                            || (R(3) = gm_u32(R(6) + 964),
                                R(0) = gm_u32(R(4)),
                                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0)),
                                !CR_BIT(ctx, 2))) {
                            R(8) = R(8) + 1;
                            R(0) = SLW(R(5), R(8));
                            R(0) = R(7) &R(0);
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)
                                || (R(3) = gm_u32(R(6) + 968),
                                    R(0) = gm_u32(R(4)),
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0)),
                                    !CR_BIT(ctx, 2))) {
                                R(8) = R(8) + 1;
                                R(0) = SLW(R(5), R(8));
                                R(0) = R(7) &R(0);
                                CR0(ctx, R(0));
                                if (CR_BIT(ctx, 2)
                                    || (R(3) = gm_u32(R(6) + 972),
                                        R(0) = gm_u32(R(4)),
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0)),
                                        !CR_BIT(ctx, 2))) {
                                    R(6) = R(6) + 24;
                                    R(8) = R(8) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr != 0) {
                                        GM_LOOP();
                                        continue;
                                    }
                                    R(3) = 0;
                                    return;
                                }
                                R(3) = 1;
                                return;
                            }
                            R(3) = 1;
                            return;
                        }
                        R(3) = 1;
                        return;
                    }
                    R(3) = 1;
                    return;
                }
                R(3) = 1;
                return;
            }
            break;
        }
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x800564F0: bool daPlBase_c::setPressBgDamage(int i1, int i2) (the vtable's slot 68) */
static void pb_setPressBgDamage(GM_CTX) {
    I2_FN(0x800564F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 11);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(4) = 0;
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_SET_DAMAGE2);
        ctx->ctr = R(12);
        ICALL(0x80056554u);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        R(3) = R(31) + AC_BC;
        BL(0x80056564u, hle_clearBgcSaveAll__5dBc_cFv);
        R(0) = gm_u8(R(31) + AC_PLAYER_NO);
        R(5) = 4;
        R(3) = gm_u32(QUAKE_P);
        R(6) = 0;
        R(4) = (uint32_t)(int8_t)R(0);
        R(7) = 0;
        BL(0x80056580u, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = 0;
    R(5) = 11;
    R(12) = gm_u32(R(12) + VT_SET_DAMAGE2);
    ctx->ctr = R(12);
    ICALL(0x80056524u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(31) + AC_BC;
    BL(0x80056534u, hle_clearBgcSaveAll__5dBc_cFv);
    R(3) = 1;
}

/* 0x800565A0: bool daPlBase_c::isEnablePressUD() (the name by its place in NSMBW-Decomp's source) */
static void pb_isEnablePressUD(GM_CTX) {
    R(4) = gm_u32(R(3) + (AC_BC + 88));
    R(5) = gm_u32(R(3) + (AC_BC + 92));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2) || (cr_cmp_s(ctx, 0, (int32_t)R(5), 0), CR_BIT(ctx, 2)))
        || (cr_cmp_u(ctx, 0, R(4), R(5)),
            !(CR_BIT(ctx, 2)
             || (R(3) = gm_u32(R(4) + 224),
                 R(0) = gm_u32(R(5) + 224),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0)),
                 CR_BIT(ctx, 2))))) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x800565E0: bool daPlBase_c::isEnablePressLR() - (gm_d_player_conv.c) */
static void pb_isEnablePressLR(GM_CTX) {
    R(4) = gm_u32(R(3) + (AC_BC + 104));
    R(5) = gm_u32(R(3) + (AC_BC + 100));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((CR_BIT(ctx, 2) || (cr_cmp_s(ctx, 0, (int32_t)R(5), 0), CR_BIT(ctx, 2)))
        || (cr_cmp_u(ctx, 0, R(4), R(5)),
            !(CR_BIT(ctx, 2)
             || (R(3) = gm_u32(R(4) + 224),
                 R(0) = gm_u32(R(5) + 224),
                 cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0)),
                 CR_BIT(ctx, 2))))) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80056620: bool daPlBase_c::checkPressBg() - (gm_d_player_conv.c) */
static void pb_checkPressBg(GM_CTX) {
    I2_FN(0x80056620u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    R(0) = R(4) & 0x80000u;
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2) || (R(0) = R(4) & 0x40u, CR0(ctx, R(0)), CR_BIT(ctx, 2)))
        && (R(0) = R(4) & 0x100000u,
            CR0(ctx, R(0)),
            CR_BIT(ctx, 2) || (R(0) = R(4) & 0x20u, CR0(ctx, R(0)), CR_BIT(ctx, 2)))) {
        R(4) = gm_u32(SCSTAGE_P);
        R(0) = gm_u8(R(4) + 4620);
        cr_cmp_u(ctx, 0, R(0), 0x5u);
        if ((((!CR_BIT(ctx, 2)
               || (R(0) = gm_u8(R(4) + 4621),
                   cr_cmp_u(ctx, 0, R(0), 0x17u),
                   !CR_BIT(ctx, 2)))
              || (R(0) = gm_u8(R(4) + 4622), cr_cmp_u(ctx, 0, R(0), 0x1u), !CR_BIT(ctx, 2)))
             || (LFS(1, R(3) + AC_POS_Y),
                 LFS(0, F_NEG_1420),
                 cr_fcmp(ctx, 0, F(1), F(0)),
                 CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))),
                 !CR_BIT(ctx, 2)))
            || (R(12) = gm_u32(R(31) + FB_VTABLE),
                R(3) = R(31),
                R(4) = 11,
                R(5) = 1,
                R(12) = gm_u32(R(12) + VT_SET_PRESS_BG_DAMAGE),
                ctx->ctr = R(12),
                ICALL(0x800566B8u),
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                CR_BIT(ctx, 2))) {
            R(3) = gm_u32(R(31) + PL_BG_PRESS_ACTIVE);
            R(0) = R(3) & 0x20Au;
            CR0(ctx, R(0));
            if (!((CR_BIT(ctx, 2) || (R(0) = R(3) & 0x414u, CR0(ctx, R(0)), CR_BIT(ctx, 2)))
                 || (R(3) = R(31),
                     BL(0x800566F0u, hle_fn_800565A0),
                     cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                     CR_BIT(ctx, 2)))) {
                R(0) = gm_u32(R(31) + PL_BG_PRESS_ACTIVE);
                R(0) = R(0) & 0x18u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)
                    || (R(12) = gm_u32(R(31) + FB_VTABLE),
                        R(3) = R(31),
                        R(4) = 11,
                        R(5) = 1,
                        R(12) = gm_u32(R(12) + VT_SET_PRESS_BG_DAMAGE),
                        ctx->ctr = R(12),
                        ICALL(0x80056720u),
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                        CR_BIT(ctx, 2))) {
                    R(0) = gm_u32(R(31) + PL_BG_PRESS_ACTIVE);
                    R(0) = R(0) & 0x6u;
                    CR0(ctx, R(0));
                    if (!(CR_BIT(ctx, 2)
                         || (R(12) = gm_u32(R(31) + FB_VTABLE),
                             R(3) = R(31),
                             R(4) = 1,
                             R(5) = 1,
                             R(12) = gm_u32(R(12) + VT_SET_PRESS_BG_DAMAGE),
                             ctx->ctr = R(12),
                             ICALL(0x80056788u),
                             cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                             CR_BIT(ctx, 2)))) {
                        R(0) = gm_u32(R(31) + PL_BG_PRESS_ACTIVE);
                        R(0) = R(0) & 0x2u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(31) + PL_BG_PRESS_FLAGS);
                            R(0) = R(0) | 0x2u;
                            gm_set_u32(R(31) + PL_BG_PRESS_FLAGS, R(0));
                        }
                        R(0) = gm_u32(R(31) + PL_BG_PRESS_ACTIVE);
                        R(0) = R(0) & 0x4u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 1;
                            return;
                        }
                        R(0) = gm_u32(R(31) + PL_BG_PRESS_FLAGS);
                        R(0) = R(0) | 0x4u;
                        gm_set_u32(R(31) + PL_BG_PRESS_FLAGS, R(0));
                        R(3) = 1;
                        return;
                    }
                } else {
                    R(0) = gm_u32(R(31) + PL_BG_PRESS_ACTIVE);
                    R(0) = R(0) & 0x8u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(31) + PL_BG_PRESS_FLAGS);
                        R(0) = R(0) | 0x8u;
                        gm_set_u32(R(31) + PL_BG_PRESS_FLAGS, R(0));
                    }
                    R(0) = gm_u32(R(31) + PL_BG_PRESS_ACTIVE);
                    R(0) = R(0) & 0x10u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 1;
                        return;
                    }
                    R(0) = gm_u32(R(31) + PL_BG_PRESS_FLAGS);
                    R(0) = R(0) | 0x10u;
                    gm_set_u32(R(31) + PL_BG_PRESS_FLAGS, R(0));
                    R(3) = 1;
                    return;
                }
            }
            R(3) = R(31);
            R(4) = STATUS_PENGUIN_SLIDE;
            BL(0x800567D4u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(31) + PL_BG_PRESS_ACTIVE);
                R(0) = R(3) & 0x1140u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2) || (R(0) = R(3) & 0x8A0u, CR0(ctx, R(0)), CR_BIT(ctx, 2))) {
                    R(3) = 0;
                    return;
                }
                R(3) = R(31);
                BL(0x80056800u, hle_fn_800565E0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    return;
                }
                R(0) = gm_u32(R(31) + PL_BG_PRESS_ACTIVE);
                R(0) = R(0) & 0x60u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)
                    || (R(12) = gm_u32(R(31) + FB_VTABLE),
                        R(3) = R(31),
                        R(4) = 11,
                        R(5) = 0,
                        R(12) = gm_u32(R(12) + VT_SET_PRESS_BG_DAMAGE),
                        ctx->ctr = R(12),
                        ICALL(0x80056830u),
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                        CR_BIT(ctx, 2))) {
                    R(0) = gm_u32(R(31) + PL_BG_PRESS_ACTIVE);
                    R(0) = R(0) & 0x180u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 0;
                        return;
                    }
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(4) = 1;
                    R(5) = 0;
                    R(12) = gm_u32(R(12) + VT_SET_PRESS_BG_DAMAGE);
                    ctx->ctr = R(12);
                    ICALL(0x80056898u);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 0;
                        return;
                    }
                    R(0) = gm_u32(R(31) + PL_BG_PRESS_ACTIVE);
                    R(0) = R(0) & 0x80u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(31) + PL_BG_PRESS_FLAGS);
                        R(0) = R(0) | 0x80u;
                        gm_set_u32(R(31) + PL_BG_PRESS_FLAGS, R(0));
                    }
                    R(0) = gm_u32(R(31) + PL_BG_PRESS_ACTIVE);
                    R(0) = R(0) & 0x100u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 1;
                        return;
                    }
                    R(0) = gm_u32(R(31) + PL_BG_PRESS_FLAGS);
                    R(0) = R(0) | 0x100u;
                    gm_set_u32(R(31) + PL_BG_PRESS_FLAGS, R(0));
                    R(3) = 1;
                    return;
                }
                R(0) = gm_u32(R(31) + PL_BG_PRESS_ACTIVE);
                R(0) = R(0) & 0x20u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(31) + PL_BG_PRESS_FLAGS);
                    R(0) = R(0) | 0x20u;
                    gm_set_u32(R(31) + PL_BG_PRESS_FLAGS, R(0));
                }
                R(0) = gm_u32(R(31) + PL_BG_PRESS_ACTIVE);
                R(0) = R(0) & 0x40u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 1;
                    return;
                }
                R(0) = gm_u32(R(31) + PL_BG_PRESS_FLAGS);
                R(0) = R(0) | 0x40u;
                gm_set_u32(R(31) + PL_BG_PRESS_FLAGS, R(0));
                R(3) = 1;
                return;
            }
            R(3) = 0;
            return;
        }
        R(0) = gm_u32(R(31) + PL_BG_PRESS_FLAGS);
        R(3) = 1;
        R(0) = R(0) | 0x8u;
        gm_set_u32(R(31) + PL_BG_PRESS_FLAGS, R(0));
        return;
    }
    R(3) = 1;
}

/* 0x800568F0: void daPlBase_c::setAutoBounce() (the name by its place in NSMBW-Decomp's source) */
static void pb_setAutoBounce(GM_CTX) {
    R(4) = 135;
    hle_setFlag__10daPlBase_cFi(ctx, base); return;
}

/* 0x80056980: void daPlBase_c::setExtraPushForce(float f) (the name by its place in NSMBW-Decomp's source) */
static void pb_setExtraPushForce(GM_CTX) {
    I2_FN(0x80056980u);
    R(4) = STATUS_EXTRA_PUSH_FORCE;
    FU(31) = FU(1);
    NV_R(31, R(3));
    BL(0x800569A4u, hle_setFlag__10daPlBase_cFi);
    STFS(R(31) + PL_EXTRA_PUSH_FORCE_X, 31);
}

/* 0x800569C0: bool daPlBase_c::checkInsideCrossBg(float f) */
static void pb_checkInsideCrossBg(GM_CTX) {
    I2_FN(0x800569C0u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    FU(30) = FU(1);
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    gm_set_u32(sp + 48, R(0));
    R(12) = gm_u32(R(12) + VT_GET_WALL_BG_POINT_DATA);
    gm_set_u32(sp + 56, R(0));
    ctx->ctr = R(12);
    ICALL(0x80056A10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + VT_GET_FOOT_BG_POINT_DATA);
        ctx->ctr = R(12);
        ICALL(0x80056A38u);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(3) + 4);
            NV_R(30, sp + 8);
            R(0) = gm_u32(R(31) + 4);
            NV_R(29, 0);
            R(4) = R(4) ^ 0x80000000u;
            gm_set_u32(sp + 52, R(4));
            R(3) = gm_u32(R(3) + 8);
            R(0) = R(0) ^ 0x80000000u;
            FU(0) = ld64(base, sp + 48);
            FU(4) = ld64(base, D_INT_TO_FLOAT);
            R(3) = R(3) ^ 0x80000000u;
            gm_set_u32(sp + 52, R(0));
            FS(2, F(0) - F(4));
            LFS(3, F_4096);
            FU(0) = ld64(base, sp + 48);
            gm_set_u32(sp + 60, R(3));
            FS(0, F(0) - F(4));
            FS(2, F(2) / F(3));
            FU(1) = ld64(base, sp + 56);
            FS(0, F(0) / F(3));
            STFS(sp + 8, 0);
            FS(0, F(1) - F(4));
            R(0) = gm_u32(R(31) + 8);
            FS(2, F(2) + F(30));
            R(0) = R(0) ^ 0x80000000u;
            FS(1, F(0) / F(3));
            gm_set_u32(sp + 60, R(0));
            FU(0) = ld64(base, sp + 56);
            STFS(sp + 16, 2);
            FS(1, F(1) - F(30));
            FS(0, F(0) - F(4));
            F(30) = frsp(F(2));
            STFS(sp + 20, 1);
            F(31) = frsp(F(1));
            FS(0, F(0) / F(3));
            STFS(sp + 12, 0);
            for (;;) {
                LFS(2, R(28) + AC_POS_X);
                R(3) = R(28) + AC_BC;
                LFS(1, R(28) + AC_POS_Y);
                R(4) = sp + 36;
                LFS(0, R(30));
                FS(4, F(2) + F(30));
                LFS(3, R(28) + AC_POS_Z);
                R(5) = sp + 24;
                FS(0, F(1) + F(0));
                STFS(sp + 44, 3);
                R(6) = 0;
                STFS(sp + 36, 2);
                STFS(sp + 40, 0);
                STFS(sp + 24, 4);
                STFS(sp + 28, 0);
                STFS(sp + 32, 3);
                BL(0x80056B1Cu, hle_checkWallPlayer__5dBc_cFPC7mVec3_cPC7mVec3_cPf);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    LFS(0, sp + 36);
                    R(3) = R(28) + AC_BC;
                    LFS(2, sp + 44);
                    R(4) = sp + 36;
                    FS(0, F(0) + F(31));
                    LFS(1, sp + 40);
                    STFS(sp + 28, 1);
                    R(5) = sp + 24;
                    R(6) = 0;
                    STFS(sp + 24, 0);
                    STFS(sp + 32, 2);
                    BL(0x80056B5Cu, hle_checkWallPlayer__5dBc_cFPC7mVec3_cPC7mVec3_cPf);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        NV_R(29, R(29) + 1);
                        NV_R(30, R(30) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(29), 2);
                        if (CR_BIT(ctx, 0)) {
                            GM_LOOP();
                            continue;
                        }
                        R(3) = 0;
                        break;
                    }
                    R(3) = 1;
                    break;
                }
                R(3) = 1;
                break;
            }
            return;
        }
        R(3) = 0;
        return;
    }
    R(3) = 0;
}

/* 0x80056BB0: const sBcMany *daPlBase_c::getFootBgPointData() (the vtable's slot 59) */
static void pb_getFootBgPointData(GM_CTX) {
    R(3) = 0;
}

/* 0x80056C20: bool daPlBase_c::isLiftUpExceptMame() (the vtable's slot 242) */
static void pb_isLiftUpExceptMame(GM_CTX) {
    R(3) = 0;
}

/* 0x80056D50: void daPlBase_c::calcTimerProc() - (gm_d_player_conv.c) */
static void pb_calcTimerProc(GM_CTX) {
    I2_FN(0x80056D50u);
    NV_R(31, R(3));
    R(3) = R(3) + PL_DAMAGE_INVULN_TIMER;
    BL(0x80056D6Cu, hle_fn_80052ED0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + PL_DAMAGE_INVULN_TIMER);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 60);
        if (!CR_BIT(ctx, 0)) {
            R(0) = R(0) & 0x8u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = STATUS_INVULNERABLILITY_BLINK;
                BL(0x80056DACu, hle_setFlag__10daPlBase_cFi);
            }
        } else {
            R(0) = R(0) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = STATUS_INVULNERABLILITY_BLINK;
                BL(0x80056D94u, hle_setFlag__10daPlBase_cFi);
            }
        }
    }
    R(3) = R(31) + PL_POWERUP_CHANGE_INVULN_TIMER;
    BL(0x80056DB4u, hle_fn_80052ED0);
    R(3) = R(31) + PL_TIMER_CE8;
    BL(0x80056DBCu, hle_fn_80052ED0);
    R(3) = R(31) + PL_NO_GRAVITY_TIMER;
    BL(0x80056DC4u, hle_fn_80052ED0);
    R(3) = R(31) + PL_TIMER_A8;
    BL(0x80056DCCu, hle_fn_80052ED0);
    R(3) = R(31) + PL_SQUISH_NO_MOVE_TIMER;
    BL(0x80056DD4u, hle_fn_80052ED0);
    R(3) = R(31) + PL_SQUISH_COOLDOWN_TIMER;
    BL(0x80056DDCu, hle_fn_80052ED0);
    R(3) = R(31) + PL_JUMP_DAI_FALL_TIMER;
    BL(0x80056DE4u, hle_fn_80052ED0);
    R(3) = R(31) + PL_CC_REV_DISABLED_TIMER;
    BL(0x80056DECu, hle_fn_80052ED0);
    R(3) = R(31) + PL_BOSS_DEMO_LAND_TIMER;
    BL(0x80056DF4u, hle_fn_80052ED0);
    R(3) = R(31) + PL_TIMER_F4;
    BL(0x80056DFCu, hle_fn_80052ED0);
    R(3) = R(31) + PL_SLIP_END_TIMER;
    BL(0x80056E04u, hle_fn_80052ED0);
    R(3) = R(31);
    BL(0x80056E0Cu, hle_fn_800541F0);
    R(3) = R(31);
    BL(0x80056E14u, hle_fn_800542D0);
}

/* 0x80056E40: (by use) daPlBase_c: the walking speed - the target speed by the stick and the slope, the push forces, the run's limit (mSpeedF / mMaxSpeedF) */
static void pl_walkSpeed(GM_CTX) {
    I2_FN(0x80056E40u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 12;
    LFS(31, F_ZERO);
    NV_R(30, R(3));
    STFS(sp + 12, 31);
    BL(0x80056E80u, hle_fn_80053AD0);
    LFS(30, F_ONE);
    NV_R(31, R(3));
    LFS(29, R(30) + 272);
    R(3) = R(30);
    R(4) = 172;
    BL(0x80056E98u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        BL(0x80056EA8u, hle_fn_80057CC0);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 0;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
        if (CR_BIT(ctx, 1)) {
            R(0) = 4;
        }
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = D_802EEB8C;
        LFS(1, R(30) + 272);
        LFS(0, R(3) + R(0));
        FS(29, F(1) * F(0));
    }
    if (CMPS(R(31), 0) != 0) {
        LFS(0, F_M0_5);
        cr_fcmp(ctx, 0, F(29), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(29) = FU(0);
        }
        LFS(0, F_HALF);
        cr_fcmp(ctx, 0, F(29), F(0));
        if (CR_BIT(ctx, 1)) {
            FU(29) = FU(0);
        }
        LFS(0, R(30) + 268);
        FU(1) = FU(29) & ~0x8000000000000000ull;
        FU(2) = FU(0) & ~0x8000000000000000ull;
        F(0) = frsp(F(1));
        F(1) = frsp(F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            LFS(30, F_1_8);
        } else {
            LFS(30, F_ONE);
        }
    }
    LFS(0, R(30) + 284);
    FU(1) = FU(29);
    R(3) = R(30) + 268;
    FS(2, F(0) * F(30));
    BL(0x80056F3Cu, hle_fn_8015F470);
    R(3) = R(30);
    BL(0x80056F44u, hle_fn_8004C780);
    LFS(30, F_5);
    R(3) = R(30);
    R(4) = 136;
    BL(0x80056F54u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        FU(1) = FU(29) & ~0x8000000000000000ull;
        LFS(0, F_5);
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            FU(30) = FU(1);
        }
    }
    LFS(2, R(30) + 268);
    FU(0) = FU(30) ^ 0x8000000000000000ull;
    LFS(1, R(30) + 5312);
    FS(6, F(2) + F(1));
    cr_fcmp(ctx, 0, F(6), F(0));
    if (!CR_BIT(ctx, 0)) {
        cr_fcmp(ctx, 0, F(6), F(30));
        if (CR_BIT(ctx, 1)) {
            FU(6) = FU(30);
        }
    } else {
        FU(6) = FU(0);
    }
    STFS(R(30) + 232, 6);
    LFS(0, F_ZERO);
    LFS(3, sp + 12);
    FS(1, F(6) * F(3));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 172);
        R(3) = sp + 64;
        LFS(5, R(30) + 4144);
        R(4) = sp + 52;
        FS(0, F(0) + F(6));
        LFS(2, F_HALF);
        LFS(1, R(30) + 176);
        R(5) = sp + 8;
        LFS(4, R(30) + 180);
        FS(2, F(5) * F(2));
        FS(0, F(3) + F(0));
        STFS(sp + 72, 4);
        FS(1, F(1) + F(2));
        R(8) = 0;
        STFS(sp + 64, 0);
        FS(0, F(0) + F(6));
        STFS(sp + 68, 1);
        FS(0, F(3) + F(0));
        STFS(sp + 56, 1);
        STFS(sp + 52, 0);
        STFS(sp + 60, 4);
        R(6) = gm_u8(R(30) + 911);
        R(7) = gm_u8(R(30) + 4149);
        BL(0x8005701Cu, hle_checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, F_ZERO);
            STFS(sp + 12, 0);
        }
    }
    LFS(0, sp + 12);
    LFS(3, F_ZERO);
    LFS(2, R(30) + 5316);
    FS(31, F(31) + F(0));
    cr_fcmp(ctx, 0, F(3), F(2));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 4308);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 268);
            FS(0, F(2) * F(1));
            cr_fcmp(ctx, 0, F(0), F(3));
            if (CR_BIT(ctx, 0)) {
                FS(0, F(1) + F(2));
                STFS(R(30) + 268, 0);
            }
            LFS(0, F_ZERO);
            STFS(R(30) + 5316, 0);
        } else {
            FS(31, F(31) + F(2));
        }
    }
    LFS(1, F_ZERO);
    LFS(0, R(30) + 5324);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 4308);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            STFS(R(30) + 5324, 1);
        } else {
            FS(31, F(31) + F(0));
            LFS(2, R(30) + 5328);
            R(3) = R(30) + 5324;
            BL(0x800570A4u, hle_fn_8015F470);
        }
    }
    R(0) = gm_u32(R(30) + 4308);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = 95;
        BL(0x800570C4u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, F_ZERO);
            STFS(R(30) + 268, 0);
        }
    }
    R(0) = gm_u32(R(30) + 4308);
    LFS(0, R(30) + 268);
    R(0) = R(0) & 0x18000000u;
    CR0(ctx, R(0));
    STFS(R(30) + 4176, 0);
    LFS(29, R(30) + 280);
    if (!CR_BIT(ctx, 2)) {
        LFS(29, F_ZERO);
    }
    R(3) = R(30);
    BL(0x800570F8u, hle_fn_8004D350);
    LFS(1, R(30) + 236);
    LFS(0, R(30) + 276);
    LFS(7, R(30) + 4300);
    FS(0, F(1) + F(0));
    LFS(6, R(30) + 4296);
    LFS(5, R(30) + 4292);
    LFS(4, R(30) + 172);
    LFS(3, R(30) + 176);
    cr_fcmp(ctx, 0, F(0), F(29));
    LFS(2, R(30) + 180);
    FS(4, F(4) + F(5));
    FS(3, F(3) + F(6));
    STFS(sp + 28, 5);
    FS(2, F(2) + F(7));
    STFS(sp + 32, 6);
    STFS(sp + 36, 7);
    STFS(R(30) + 172, 4);
    STFS(R(30) + 176, 3);
    STFS(R(30) + 180, 2);
    STFS(R(30) + 4180, 1);
    STFS(R(30) + 236, 0);
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + 236, 29);
    }
    LFS(0, R(30) + 232);
    R(3) = R(30);
    LFS(2, R(30) + 240);
    R(4) = sp + 16;
    LFS(1, R(30) + 236);
    FS(0, F(0) + F(31));
    STFS(sp + 44, 1);
    STFS(sp + 40, 0);
    STFS(sp + 48, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 1);
    STFS(sp + 24, 2);
    BL(0x80057188u, hle_fn_800573F0);
}

/* 0x800571C0: void daPlBase_c::posMoveAnglePenguin(mVec3_c a, unsigned short b) */
static void pb_posMoveAnglePenguin(GM_CTX) {
    I2_FN(0x800571C0u);
    gptr sp = gm_frame_sp;
    LFS(0, F_ZERO);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    LFS(1, R(4) + 4);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    STFS(sp + 32, 0);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    if (!(CR_BIT(ctx, 2) || (cr_fcmp(ctx, 0, F(1), F(0)), !CR_BIT(ctx, 1)))) {
        R(4) = gm_u8(R(3) + AC_DIRECTION);
        R(3) = R(3) + AC_BC;
        BL(0x8005722Cu, hle_getHeadSakaMoveAngle__5dBc_cFUc);
        R(0) = (uint32_t)(int16_t)R(3);
        CR0(ctx, R(0));
        NV_R(28, R(3));
        if (CR_BIT(ctx, 1)) {
            gm_set_u16(sp + 18, R(3));
            R(3) = sp + 18;
            psq_l(ctx, base, 1, R(3), 1, 3);
            LFS(0, F_0_00390625);
            FS(1, F(0) * F(1));
            BL(0x80057250u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(0, R(30) + 4);
            R(3) = DIR_SPEED;
            R(0) = gm_u8(R(29) + AC_DIRECTION);
            FS(1, F(0) * F(1));
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, R(3) + R(0));
            FU(1) = FU(1) & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            FS(0, F(0) * F(1));
            STFS(sp + 32, 0);
        }
        gm_set_u16(sp + 16, R(28));
        R(3) = sp + 16;
        psq_l(ctx, base, 1, R(3), 1, 3);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x80057290u, hle_CosFIdx__Q24nw4r4mathFf);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        LFS(0, R(30) + 4);
        F(1) = frsp(F(1));
        FS(0, F(0) * F(1));
        STFS(sp + 36, 0);
    }
    R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!(CR_BIT(ctx, 2)
         || (LFS(1, R(30) + 4), LFS(0, F_ZERO), cr_fcmp(ctx, 0, F(1), F(0)), !CR_BIT(ctx, 0)))) {
        R(4) = gm_u8(R(29) + AC_DIRECTION);
        R(3) = R(29) + AC_BC;
        BL(0x800572CCu, hle_getSakaMoveAngle__5dBc_cFUc);
        R(0) = (uint32_t)(int16_t)R(3);
        CR0(ctx, R(0));
        NV_R(28, R(3));
        if (CR_BIT(ctx, 0)) {
            gm_set_u16(sp + 14, R(3));
            R(3) = sp + 14;
            psq_l(ctx, base, 1, R(3), 1, 3);
            LFS(0, F_0_00390625);
            FS(1, F(0) * F(1));
            BL(0x800572F0u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(0, R(30) + 4);
            R(3) = DIR_SPEED;
            R(0) = gm_u8(R(29) + AC_DIRECTION);
            FS(1, F(0) * F(1));
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, R(3) + R(0));
            FU(1) = FU(1) & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            FS(0, F(0) * F(1));
            STFS(sp + 32, 0);
        }
        gm_set_u16(sp + 12, R(28));
        R(3) = sp + 12;
        psq_l(ctx, base, 1, R(3), 1, 3);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x80057330u, hle_CosFIdx__Q24nw4r4mathFf);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        LFS(0, R(30) + 4);
        F(1) = frsp(F(1));
        FS(0, F(0) * F(1));
        STFS(sp + 36, 0);
    }
    LFS(0, R(30));
    R(3) = sp + 10;
    FU(0) = FU(0) & ~0x8000000000000000ull;
    gm_set_u16(sp + 10, R(31));
    F(30) = frsp(F(0));
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80057368u, hle_CosFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 8, R(31));
    R(3) = sp + 8;
    FU(31) = FU(1);
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80057384u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(3, F(30) * F(1));
    LFS(2, sp + 36);
    FS(1, F(30) * F(31));
    LFS(0, sp + 32);
    LFS(4, R(30) + 8);
    R(3) = R(29);
    FS(2, F(2) + F(3));
    STFS(sp + 28, 4);
    FS(0, F(0) + F(1));
    R(4) = sp + 20;
    STFS(sp + 24, 2);
    STFS(sp + 20, 0);
    BL(0x800573B8u, hle_fn_8006CD00);
}

/* 0x800573F0: void daPlBase_c::posMoveAnglePlayer(mVec3_c a) - (gm_d_player_conv.c) */
static void pb_posMoveAnglePlayer(GM_CTX) {
    I2_FN(0x800573F0u);
    gptr sp = gm_frame_sp;
    LFS(0, F_ZERO);
    NV_R(29, R(4));
    NV_R(28, R(3));
    LFS(1, R(4));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!(((!CR_BIT(ctx, 1)
           || (R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1),
               R(0) = R(0) & 0x40u,
               CR0(ctx, R(0)),
               CR_BIT(ctx, 2)))
          && (LFS(1, R(4)),
              LFS(0, F_ZERO),
              cr_fcmp(ctx, 0, F(1), F(0)),
              !CR_BIT(ctx, 0)
              || (R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1),
                  R(0) = R(0) & 0x20u,
                  CR0(ctx, R(0)),
                  CR_BIT(ctx, 2))))
         || (LFS(2, R(4)),
             LFS(1, F_2_5),
             FU(0) = FU(2) & ~0x8000000000000000ull,
             F(0) = frsp(F(0)),
             cr_fcmp(ctx, 0, F(0), F(1)),
             !CR_BIT(ctx, 1)))) {
        LFS(0, F_ZERO);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 1)) {
            LFS(0, F_NEG_2_5);
            STFS(R(4), 0);
        } else {
            STFS(R(4), 1);
        }
    }
    LFS(1, R(4));
    NV_R(31, 0);
    LFS(0, F_ZERO);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        NV_R(31, 1);
    }
    R(4) = R(31);
    R(3) = R(3) + AC_BC;
    BL(0x800574CCu, hle_getSakaMoveAngle__5dBc_cFUc);
    R(0) = gm_u32(R(28) + PL_NOW_BG_CROSS1);
    NV_R(30, R(3) & 0xFFFFu);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31);
        R(3) = R(28) + AC_BC;
        BL(0x800574E8u, hle_getHeadSakaMoveAngle__5dBc_cFUc);
        NV_R(30, R(3) & 0xFFFFu);
    }
    R(3) = R(28);
    R(4) = STATUS_PENGUIN_SWIM;
    BL(0x800574F8u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        NV_R(31, 0);
        R(4) = STATUS_WALL_SLIDE;
        BL(0x8005753Cu, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            NV_R(31, gm_u16(R(28) + PL_ADJACENT_SLOPE_ANGLE));
        }
        LFS(0, R(29));
        R(3) = sp + 14;
        LFS(31, R(29) + 4);
        FU(0) = FU(0) & ~0x8000000000000000ull;
        gm_set_u16(sp + 14, R(30));
        F(27) = frsp(F(0));
        psq_l(ctx, base, 1, R(3), 1, 3);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x80057570u, hle_CosFIdx__Q24nw4r4mathFf);
        gm_set_u16(sp + 12, R(31));
        R(3) = sp + 12;
        FU(28) = FU(1);
        psq_l(ctx, base, 1, R(3), 1, 3);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x8005758Cu, hle_SinFIdx__Q24nw4r4mathFf);
        gm_set_u16(sp + 10, R(30));
        R(3) = sp + 10;
        FU(29) = FU(1);
        psq_l(ctx, base, 1, R(3), 1, 3);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x800575A8u, hle_SinFIdx__Q24nw4r4mathFf);
        gm_set_u16(sp + 8, R(31));
        R(3) = sp + 8;
        FU(30) = FU(1);
        psq_l(ctx, base, 1, R(3), 1, 3);
        LFS(0, F_0_00390625);
        FS(1, F(0) * F(1));
        BL(0x800575C4u, hle_CosFIdx__Q24nw4r4mathFf);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        LFS(0, R(29) + 8);
        STFS(sp + 36, 0);
        FS(2, F(27) * F(28));
        FS(0, F(31) * F(29));
        R(3) = R(28);
        F(1) = frsp(F(1));
        R(4) = sp + 28;
        FS(0, F(2) - F(0));
        FS(3, F(27) * F(30));
        FS(1, F(31) * F(1));
        STFS(sp + 28, 0);
        FS(0, F(3) + F(1));
        STFS(sp + 32, 0);
        BL(0x80057600u, hle_fn_8006CD00);
        return;
    }
    LFS(0, R(29) + 8);
    R(3) = R(28);
    LFS(1, R(29) + 4);
    R(5) = R(30);
    LFS(2, R(29));
    R(4) = sp + 16;
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x80057528u, hle_fn_800571C0);
}

/* 0x800576A0: void daPlBase_c::setZPosition() (the vtable's slot 263) - (gm_d_player_conv.c) */
static void pb_setZPosition(GM_CTX) {
    I2_FN(0x800576A0u);
    gptr sp = gm_frame_sp;
    R(4) = STATUS_99;
    NV_R(31, R(3));
    BL(0x800576BCu, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(0) = gm_u8(R(31) + PL_AMI_LAYER);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)
        || (R(0) = gm_u8(R(31) + AC_LAYER), cr_cmp_s(ctx, 0, (int32_t)R(0), 0), !CR_BIT(ctx, 2))) {
        R(3) = gm_u8(R(31) + PL_PLAYER_LAYER);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 8, R(0));
        R(0) = rotl32(R(3), 5) & 0xFFFFFFE0u;
        FU(2) = ld64(base, D_INT_TO_FLOAT);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        LFS(0, F_DOKAN_Z);
        FU(1) = ld64(base, sp + 8);
        FS(1, F(1) - F(2));
        FS(0, F(0) - F(1));
        STFS(R(31) + AC_POS_Z, 0);
        return;
    }
    R(3) = gm_u8(R(31) + PL_PLAYER_LAYER);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 8, R(0));
    R(0) = rotl32(R(3), 5) & 0xFFFFFFE0u;
    FU(2) = ld64(base, D_INT_TO_FLOAT);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    LFS(0, F_3000);
    FU(1) = ld64(base, sp + 8);
    FS(1, F(1) - F(2));
    FS(0, F(0) - F(1));
    STFS(R(31) + AC_POS_Z, 0);
}

/* 0x800578D0: bool daPlBase_c::setDelayHelpJump() - (gm_d_player_conv.c) */
static void pb_setDelayHelpJump(GM_CTX) {
    I2_FN(0x800578D0u);
    NV_R(31, R(3));
    R(3) = R(3) + PL_KEY;
    BL(0x800578ECu, hle_fn_8005E6F0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    LFS(1, R(31) + AC_SPEED_F);
    LFS(0, D_0_04375);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(31) + PL_BG_FOOT_HISTORY);
    R(3) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + (PL_BG_FOOT_HISTORY + 4));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(31);
    R(4) = 1;
    R(5) = 1;
    BL(0x8005794Cu, hle_fn_800579C0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = 1;
}

/* 0x80057980: an empty class's deleting destructor: operator delete if the flag says so (by use) */
static void pb_empty_dtor_c(GM_CTX) {
    I2_FN(0x80057980u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2) || (cr_cmp_s(ctx, 0, (int32_t)R(4), 0), !CR_BIT(ctx, 1))) {
        R(3) = R(31);
        return;
    }
    BL(0x800579A8u, hle___dl__FPv);
    R(3) = R(31);
}

/* 0x800579C0: bool daPlBase_c::startJump(AnmBlend_e blendMode, int jumpType) - (gm_d_player_conv.c) */
static void pb_startJump(GM_CTX) {
    I2_FN(0x800579C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0x4000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(4) = STATUS_AUTO_BOUNCE;
    BL(0x800579F8u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)
            || (R(0) = gm_u32(R(29) + PL_NOW_BG_CROSS2),
                R(0) = R(0) & 0x8000000u,
                CR0(ctx, R(0)),
                !CR_BIT(ctx, 2))) {
            R(3) = gm_u32(R(29) + PL_MDL_MNG);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 352);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)
                || (R(3) = R(29),
                    BL(0x80057A44u, hle_fn_80047EE0),
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
                    CR_BIT(ctx, 2))) {
                R(3) = R(29) + PL_KEY;
                BL(0x80057A60u, hle_fn_8005E6F0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    return;
                }
                LFS(0, F_ZERO);
                R(3) = LIS(PB_DATA_803089B0);
                R(3) = PB_DATA_803089B0;
                gm_set_u32(sp + 8, R(3));
                R(4) = LIS(SID_JUMP);
                R(5) = sp + 8;
                STFS(sp + 12, 0);
                R(3) = R(29);
                R(4) = SID_JUMP;
                gm_set_u32(sp + 16, R(31));
                gm_set_u32(sp + 20, R(30));
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
                ctx->ctr = R(12);
                ICALL(0x80057AA4u);
                R(3) = 1;
                return;
            }
            R(3) = R(29);
            BL(0x80057A54u, hle_fn_80047B70);
            return;
        }
        R(3) = 0;
        return;
    }
    R(3) = 0;
}

/* 0x80057B30: bool daPlBase_c::isNoDamage() (the vtable's slot 250) */
static void pb_isNoDamage(GM_CTX) {
    R(3) = 0;
}

/* 0x80057B40: bool daPlBase_c::setDamage(dActor_c *, daPlBase_c::DamageType_e) (the vtable's slot 251) */
static void pb_setDamage(GM_CTX) {
    R(3) = 0;
}

/* 0x80057B50: bool daPlBase_c::setForcedDamage(dActor_c *, daPlBase_c::DamageType_e) (the vtable's slot
 * 252) */
static void pb_setForcedDamage(GM_CTX) {
    R(3) = 0;
}

/* 0x80057B60: bool daPlBase_c::setDamage2(dActor_c *, daPlBase_c::DamageType_e) (the vtable's slot 274) */
static void pb_setDamage2(GM_CTX) {
    R(3) = 0;
}

/* 0x80057B70: bool daPlBase_c::setJump(float jumpSpeed, float speedF, bool allowSteer, int keyMode, int
 * jumpMode) (the vtable's slot 253) */
static void pb_setJump(GM_CTX) {
    R(3) = 0;
}

/* 0x80057B80: bool daPlBase_c::_setJump(float jumpSpeed, float speedF, bool allowSteer, int keyMode, int
 * jumpMode) (the vtable's slot 254) */
static void pb__setJump(GM_CTX) {
    R(3) = 0;
}

/* 0x80057B90: bool daPlBase_c::setWaitJump(float jumpSpeed) (the vtable's slot 255) - (gm_d_player_conv.c) */
static void pb_setWaitJump(GM_CTX) {
    I2_FN(0x80057B90u);
    FU(31) = FU(1);
    NV_R(31, R(3));
    BL(0x80057BB4u, hle_fn_8004DD00);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(31);
    R(4) = STATUS_OUT_OF_PLAY;
    BL(0x80057BC8u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_ZERO);
        R(4) = LIS(SID_WAITJUMP);
        STFS(R(31) + AC_SPEED_F, 0);
        R(3) = R(31);
        R(4) = SID_WAITJUMP;
        R(5) = 0;
        STFS(R(31) + AC_SPEED_Y, 31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        ctx->ctr = R(12);
        ICALL(0x80057C04u);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80057C30: bool daPlBase_c::setSwimSpeed(float a, float b) (the vtable's slot 258) */
static void pb_setSwimSpeed(GM_CTX) {
    R(3) = 0;
}

/* 0x80057C40: void daPlBase_c::onFollowMameKuribo() (the name by its place in NSMBW-Decomp's source) */
static void pb_onFollowMameKuribo(GM_CTX) {
    I2_FN(0x80057C40u);
    R(4) = STATUS_FOLLOW_MAME_KURIBO;
    NV_R(31, R(3));
    BL(0x80057C5Cu, hle_setFlag__10daPlBase_cFi);
    R(3) = gm_u32(R(31) + PL_NEW_FOLLOW_MAME_KURIBO);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + PL_NEW_FOLLOW_MAME_KURIBO, R(0));
}

/* 0x80057D30: void daPlBase_c::setRideNat(float nutHeight) (the name by its place in NSMBW-Decomp's
 * source) */
static void pb_setRideNat(GM_CTX) {
    I2_FN(0x80057D30u);
    R(4) = STATUS_RIDE_NUT;
    FU(31) = FU(1);
    NV_R(31, R(3));
    BL(0x80057D54u, hle_setFlag__10daPlBase_cFi);
    STFS(R(31) + PL_RIDE_NUT_HEIGHT, 31);
}

/* 0x800580B0: void daPlBase_c::holdPlayerVoice(int a, int b) (the vtable's slot 268) */
static void pb_holdPlayerVoice(GM_CTX) {
    I2_FN(0x800580B0u);
    NV_R(31, R(4));
    R(4) = R(5);
    NV_R(30, R(3));
    BL(0x800580D4u, hle_fn_80057E00);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        return;
    }
    R(4) = R(31);
    R(3) = R(30) + PL_SND_OBJ;
    R(5) = 0;
    BL(0x800580ECu, hle_fn_8019ABB0__11SndObjctPlyFUli);
}

/* 0x80058170: void daPlBase_c::setItemCompleteVoice() (the name by its place in NSMBW-Decomp's source) */
static void pb_setItemCompleteVoice(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = 56;
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_START_PLAYER_VOICE);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80058190: void daPlBase_c::setStar(daPlBase_c::StarSet_e, int) (the vtable's slot 244) */
static void pb_setStar(GM_CTX) {
}

/* 0x800581E0: s8 daPlBase_c::calcStarCount(int max) (the vtable's slot 249) */
static void pb_calcStarCount(GM_CTX) {
    I2_FN(0x800581E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + VT_IS_STAR);
    ctx->ctr = R(12);
    ICALL(0x8005820Cu);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)
        || (R(3) = gm_u8(R(30) + PL_STAR_COUNT),
            R(0) = (uint32_t)(int8_t)R(3),
            cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(31)),
            !CR_BIT(ctx, 0))) {
        R(3) = gm_u8(R(30) + PL_STAR_COUNT);
        return;
    }
    R(0) = R(3) + 1;
    gm_set_u8(R(30) + PL_STAR_COUNT, R(0));
    R(3) = gm_u8(R(30) + PL_STAR_COUNT);
}

/* 0x80058260: s8 daPlBase_c::calcComboCount(int max) (the name by its place in NSMBW-Decomp's source) */
static void pb_calcComboCount(GM_CTX) {
    R(5) = gm_u8(R(3) + PL_PL_COMBO_COUNT);
    R(0) = (uint32_t)(int8_t)R(5);
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(4));
    if (!CR_BIT(ctx, 0)) {
        R(3) = gm_u8(R(3) + PL_PL_COMBO_COUNT);
        return;
    }
    R(0) = R(5) + 1;
    gm_set_u8(R(3) + PL_PL_COMBO_COUNT, R(0));
    R(3) = gm_u8(R(3) + PL_PL_COMBO_COUNT);
}

/* 0x800582F0: mVec3_c daPlBase_c::getAnkleCenterPos() - (gm_d_player_conv.c) */
static void pb_getAnkleCenterPos(GM_CTX) {
    I2_FN(0x800582F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = gm_u32(R(4) + 3560);
    R(4) = sp + 20;
    R(3) = gm_u32(R(5) + 4);
    R(5) = 4;
    BL(0x80058320u, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
    R(3) = gm_u32(R(31) + 3560);
    R(4) = sp + 32;
    R(5) = 7;
    R(3) = gm_u32(R(3) + 4);
    BL(0x80058334u, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
    LFS(3, sp + 28);
    LFS(2, sp + 40);
    LFS(1, sp + 24);
    FS(2, F(3) + F(2));
    LFS(0, sp + 36);
    LFS(5, F_HALF);
    FS(3, F(1) + F(0));
    LFS(1, sp + 20);
    LFS(0, sp + 32);
    FS(4, F(2) * F(5));
    STFS(sp + 16, 2);
    FS(0, F(1) + F(0));
    FS(1, F(3) * F(5));
    STFS(R(30) + FB_PROF_NAME, 4);
    FS(2, F(0) * F(5));
    STFS(R(30) + FB_PARAM, 1);
    STFS(R(30), 2);
    STFS(sp + 12, 3);
    STFS(sp + 8, 0);
}

/* 0x800583A0: void daPlBase_c::calcHeadAttentionAngle() - (gm_d_player_conv.c) */
static void pb_calcHeadAttentionAngle(GM_CTX) {
    I2_FN(0x800583A0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 208;
    NV_R(26, R(3));
    R(4) = STATUS_NO_ANIM;
    BL(0x800583C0u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(11) = sp + 208;
        return;
    }
    R(4) = gm_u32(R(26) + PL_MDL_MNG);
    R(0) = 0;
    R(3) = R(26);
    R(4) = gm_u32(R(4) + 4);
    R(6) = (uint32_t)gm_s16(R(4) + 508);
    R(5) = (uint32_t)gm_s16(R(4) + 510);
    R(4) = (uint32_t)gm_s16(R(4) + 512);
    gm_set_u16(sp + 84, R(4));
    gm_set_u16(sp + 80, R(0));
    gm_set_u16(sp + 82, R(5));
    R(12) = gm_u32(R(26) + FB_VTABLE);
    gm_set_u16(sp + 64, R(6));
    R(12) = gm_u32(R(12) + VT_IS_LIFT_UP);
    gm_set_u16(sp + 66, R(5));
    gm_set_u16(sp + 68, R(4));
    gm_set_u16(sp + 72, R(6));
    gm_set_u16(sp + 74, R(5));
    gm_set_u16(sp + 76, R(4));
    ctx->ctr = R(12);
    ICALL(0x80058418u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (((!CR_BIT(ctx, 2)
          || (R(3) = R(26),
              R(4) = STATUS_94,
              BL(0x8005842Cu, hle_testFlag__10daPlBase_cFi),
              cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
              !CR_BIT(ctx, 2)))
         || (R(3) = R(26),
             R(4) = STATUS_WAS_TWIRL,
             BL(0x80058440u, hle_testFlag__10daPlBase_cFi),
             cr_cmp_s(ctx, 0, (int32_t)R(3), 0),
             !CR_BIT(ctx, 2)))
        || (R(4) = gm_u32(R(26) + PL_MDL_MNG),
            R(3) = gm_u32(R(4) + 4),
            R(3) = gm_u32(R(3) + 352),
            R(0) = R(3) & 0x80u,
            CR0(ctx, R(0)),
            !(!CR_BIT(ctx, 2) || (R(0) = R(3) & 0x100u, CR0(ctx, R(0)), !CR_BIT(ctx, 2))))) {
        R(4) = 0;
        gm_set_u16(sp + 82, R(4));
        R(0) = (uint32_t)gm_s16(sp + 80);
        gm_set_u16(sp + 84, R(4));
        R(3) = gm_u32(R(26) + PL_MDL_MNG);
        gm_set_u16(sp + 28, R(0));
        R(3) = gm_u32(R(3) + 4);
        gm_set_u16(sp + 30, R(4));
        gm_set_u16(R(3) + 508, R(0));
        gm_set_u16(R(3) + 510, R(4));
        gm_set_u16(R(3) + 512, R(4));
        R(3) = gm_u32(R(26) + PL_MDL_MNG);
        gm_set_u16(sp + 32, R(4));
        R(3) = gm_u32(R(3) + 4);
        gm_set_u16(sp + 12, R(0));
        gm_set_u16(sp + 14, R(4));
        gm_set_u16(sp + 16, R(4));
        gm_set_u32(R(3) + 516, R(4));
        R(11) = sp + 208;
        return;
    }
    R(0) = R(3) & 0x100u;
    CR0(ctx, R(0));
    NV_R(31, (uint32_t)gm_s16(R(26) + AC_ANGLE_ANGLE));
    NV_R(30, 0);
    NV_R(29, 0);
    NV_R(28, 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(4) + 4);
        R(4) = sp + 88;
        R(3) = gm_u32(PB_SBSS_80429D50);
        LFS(0, R(5) + 212);
        LFS(1, R(5) + 208);
        LFS(2, R(5) + 204);
        STFS(sp + 88, 2);
        STFS(sp + 92, 1);
        STFS(sp + 96, 0);
        BL(0x800584F0u, hle_search__12dAttention_cF7mVec3_c);
        NV_R(28, R(3));
    } else {
        R(3) = R(26);
        R(4) = STATUS_95;
        BL(0x80058488u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(6) = gm_u32(R(26) + PL_MDL_MNG);
            R(4) = R(26);
            R(3) = gm_u32(PB_SBSS_80429D50);
            R(5) = sp + 100;
            R(6) = gm_u32(R(6) + 4);
            LFS(0, R(6) + 212);
            LFS(1, R(6) + 208);
            LFS(2, R(6) + 204);
            STFS(sp + 100, 2);
            STFS(sp + 104, 1);
            STFS(sp + 108, 0);
            BL(0x800584C0u, hle_searchPlayer__12dAttention_cFPC8dActor_c7mVec3_c);
            NV_R(28, R(3));
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(26) + PL_MDL_MNG);
        R(4) = R(28);
        R(12) = gm_u32(R(28) + 96);
        R(3) = sp + 56;
        R(5) = gm_u32(R(5) + 4);
        R(12) = gm_u32(R(12) + 112);
        LFS(0, R(5) + 212);
        LFS(1, R(5) + 208);
        LFS(2, R(5) + 204);
        STFS(sp + 124, 2);
        STFS(sp + 128, 1);
        STFS(sp + 132, 0);
        ctx->ctr = R(12);
        ICALL(0x80058534u);
        R(12) = gm_u32(R(28) + 96);
        R(4) = R(28);
        R(3) = sp + 48;
        R(12) = gm_u32(R(12) + 112);
        ctx->ctr = R(12);
        ICALL(0x8005854Cu);
        LFS(1, sp + 56);
        LFS(0, sp + 124);
        LFS(2, F_8);
        FS(1, F(1) - F(0));
        LFS(4, sp + 52);
        LFS(3, sp + 128);
        FS(0, F(2) * F(2));
        STFS(sp + 112, 1);
        FS(1, F(1) * F(1));
        FS(3, F(4) - F(3));
        STFS(sp + 120, 2);
        FS(1, F(1) + F(0));
        STFS(sp + 116, 3);
        BL(0x80058584u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        FU(2) = FU(1);
        LFS(1, sp + 116);
        BL(0x80058590u, hle_fn_801611C0);
        R(0) = gm_u32(R(28) + 900);
        R(3) = (uint32_t)(int16_t)R(3);
        R(3) = (uint32_t)-(int32_t)R(3);
        R(4) = 8192;
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        NV_R(27, (uint32_t)(int16_t)R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 3072;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(27), (int32_t)R(4));
        if (CR_BIT(ctx, 1)) {
            NV_R(27, R(4));
        }
        R(3) = (uint32_t)-(int32_t)R(4);
        R(0) = (uint32_t)(int16_t)R(27);
        cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
        if (CR_BIT(ctx, 0)) {
            NV_R(27, (uint32_t)(int16_t)R(3));
        }
        LFS(1, sp + 112);
        LFS(2, sp + 120);
        BL(0x800585DCu, hle_fn_801611C0);
        R(0) = gm_u32(R(28) + 896);
        NV_R(25, (uint32_t)(int16_t)R(3));
        R(3) = (uint32_t)gm_s16(R(26) + AC_ANGLE_ANGLE);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        R(0) = R(25) - R(3);
        NV_R(24, (uint32_t)(int16_t)R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(24);
            BL(0x800586F8u, abs_802DE514);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 16384);
            if (CR_BIT(ctx, 0)) {
                R(3) = gm_u32(R(26) + PL_MDL_MNG);
                R(0) = 1;
                NV_R(30, R(27));
                NV_R(29, 1);
                R(3) = gm_u32(R(3) + 4);
                gm_set_u32(R(3) + 516, R(0));
            }
        } else {
            R(3) = gm_u32(R(26) + PL_MDL_MNG);
            R(0) = 2;
            NV_R(30, 20480);
            R(3) = gm_u32(R(3) + 4);
            gm_set_u32(R(3) + 516, R(0));
            R(3) = gm_u32(R(26) + PL_MDL_MNG);
            R(3) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(3) + 352);
            NV_R(29, R(0) & 0x100u);
            CR0(ctx, R(29));
            if (!CR_BIT(ctx, 2)) {
                NV_R(30, 8192);
            }
            R(3) = R(24);
            BL(0x8005862Cu, abs_802DE514);
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(30));
            if (CR_BIT(ctx, 1)) {
                cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
                if (!CR_BIT(ctx, 1)) {
                    R(0) = (uint32_t)gm_s16(R(26) + AC_ANGLE_ANGLE);
                    R(0) = R(0) - R(30);
                    NV_R(25, (uint32_t)(int16_t)R(0));
                } else {
                    R(0) = (uint32_t)gm_s16(R(26) + AC_ANGLE_ANGLE);
                    R(0) = R(30) + R(0);
                    NV_R(25, (uint32_t)(int16_t)R(0));
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            NV_R(31, R(25));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(3) ^ 0x80000000u;
                NV_R(29, 0x43300000u);
                gm_set_u32(sp + 140, R(0));
                R(3) = sp + 8;
                FU(2) = ld64(base, D_INT_TO_FLOAT);
                gm_set_u32(sp + 136, R(29));
                LFS(0, F_HALF);
                FU(1) = ld64(base, sp + 136);
                FS(1, F(1) - F(2));
                FS(0, F(1) * F(0));
                FU(0) = fctiw_bits(F(0), 1);
                st64(base, sp + 144, FU(0));
                R(0) = gm_u32(sp + 148);
                gm_set_u16(sp + 8, R(0));
                psq_l(ctx, base, 1, R(3), 1, 3);
                LFS(0, F_0_00390625);
                FS(1, F(0) * F(1));
                BL(0x800586B4u, hle_CosFIdx__Q24nw4r4mathFf);
                FU(0) = FU(1) & ~0x8000000000000000ull;
                R(0) = (uint32_t)(int16_t)R(27);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 156, R(0));
                FU(1) = ld64(base, D_INT_TO_FLOAT);
                gm_set_u32(sp + 152, R(29));
                F(2) = frsp(F(0));
                FU(0) = ld64(base, sp + 152);
                FS(0, F(0) - F(1));
                FS(0, F(0) * F(2));
                FU(0) = fctiw_bits(F(0), 1);
                st64(base, sp + 160, FU(0));
                NV_R(30, gm_u32(sp + 164));
            } else {
                NV_R(30, R(27));
            }
            NV_R(29, 1);
        }
    }
    R(3) = sp + 82;
    R(4) = (uint32_t)(int16_t)R(31);
    R(5) = 8;
    R(6) = 1024;
    R(7) = 64;
    BL(0x80058730u, hle_fn_8015F200);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (CR_BIT(ctx, 2)
        || (R(0) = gm_u32(R(28) + 900), R(0) = R(0) & 0x1u, CR0(ctx, R(0)), CR_BIT(ctx, 2))) {
        R(3) = sp + 84;
        R(4) = (uint32_t)(int16_t)R(30);
        R(5) = 8;
        R(6) = 1024;
        R(7) = 64;
        BL(0x80058778u, hle_fn_8015F200);
    } else {
        R(3) = sp + 84;
        R(4) = (uint32_t)(int16_t)R(30);
        R(5) = 8;
        R(6) = 384;
        R(7) = 64;
        BL(0x8005875Cu, hle_fn_8015F200);
    }
    R(5) = gm_u32(R(26) + PL_MDL_MNG);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(3) = (uint32_t)gm_s16(sp + 82);
    R(0) = (uint32_t)gm_s16(sp + 84);
    R(4) = (uint32_t)gm_s16(sp + 80);
    R(5) = gm_u32(R(5) + 4);
    gm_set_u16(sp + 36, R(4));
    gm_set_u16(R(5) + 508, R(4));
    gm_set_u16(R(5) + 510, R(3));
    gm_set_u16(sp + 38, R(3));
    gm_set_u16(sp + 40, R(0));
    gm_set_u16(sp + 20, R(4));
    gm_set_u16(sp + 22, R(3));
    gm_set_u16(sp + 24, R(0));
    gm_set_u16(R(5) + 512, R(0));
    if (!CR_BIT(ctx, 2)
        || (R(0) = (uint32_t)gm_s16(sp + 84), cr_cmp_s(ctx, 0, (int32_t)R(0), 0), !CR_BIT(ctx, 2))) {
        R(11) = sp + 208;
        return;
    }
    R(3) = (uint32_t)gm_s16(R(26) + AC_ANGLE_ANGLE);
    R(0) = (uint32_t)gm_s16(sp + 82);
    R(3) = R(0) - R(3);
    BL(0x800587D4u, abs_802DE514);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 256);
    if (!CR_BIT(ctx, 0)) {
        R(11) = sp + 208;
        return;
    }
    R(3) = gm_u32(R(26) + PL_MDL_MNG);
    R(0) = 0;
    R(3) = gm_u32(R(3) + 4);
    gm_set_u32(R(3) + 516, R(0));
    R(11) = sp + 208;
}

/* 0x80058850: void daPlBase_c::setFlagGetEffect() (the vtable's slot 261) */
static void pb_setFlagGetEffect(GM_CTX) {
}

/* 0x80058860: void daPlBase_c::set1UpKinokoEffect() (the vtable's slot 260) */
static void pb_set1UpKinokoEffect(GM_CTX) {
}

/* 0x80058870: void daPlBase_c::setVirusStar(daPlBase_c *) (the vtable's slot 246) */
static void pb_setVirusStar(GM_CTX) {
}

/* 0x80058880: void daPlBase_c::setRideJrCrownAnm(int) (the vtable's slot 237) */
static void pb_setRideJrCrownAnm(GM_CTX) {
}

/* 0x80058890: void daPlBase_c::setRideJrCrownMtx(const mMtx_c *) (the vtable's slot 236) */
static void pb_setRideJrCrownMtx(GM_CTX) {
}

/* 0x800588A0: bool daPlBase_c::isRideJrCrownOwn(const dActor_c *) (the vtable's slot 235) */
static void pb_isRideJrCrownOwn(GM_CTX) {
    R(3) = 0;
}

/* 0x800588B0: bool daPlBase_c::setRideJrCrown(const dActor_c *) (the vtable's slot 234) */
static void pb_setRideJrCrown(GM_CTX) {
    R(3) = 0;
}

/* 0x800588C0: bool daPlBase_c::isWaitFrameCountMax() (the vtable's slot 218) */
static void pb_isWaitFrameCountMax(GM_CTX) {
    R(3) = 0;
}

/* 0x800588D0: bool daPlBase_c::setDemoCannonWarp(int, short, short) (the vtable's slot 75) */
static void pb_setDemoCannonWarp(GM_CTX) {
    R(3) = 0;
}

/* 0x800588E0: void daPlBase_c::executeLastAll() (the vtable's slot 53) */
static void pb_executeLastAll(GM_CTX) {
}

/* 0x800588F0: void daPlBase_c::executeLastPlayer() (the vtable's slot 52) */
static void pb_executeLastPlayer(GM_CTX) {
}

/* 0x80058900: a this-adjusting thunk (this + 24) to the object's vtable slot + 44 (by use: NMSndObject's
 * second base) */
static void pb_sndObj_thunk_2C(GM_CTX) {
    UPD(3, 24, R(12) = ld32(base, ea_));
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80058910: NMSndObject<N>::startSound(id, remote): SoundStartable::detail_StartSound, then sendRemote
 * (by use) */
static void pb_sndObj_startSound(GM_CTX) {
    I2_FN(0x80058910u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(4) = 0;
    NV_R(28, R(3));
    R(5) = R(28);
    R(0) = gm_u32(R(3) + 84);
    ctx->ctr = R(0);
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    if (!CR_BIT(ctx, 1)) {
        NV_R(31, 0);
    } else {
        for (;;) {
            R(0) = gm_u32(R(5) + 116);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) + 8;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                    continue;
                }
                NV_R(31, 0);
                break;
            }
            R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
            LFS(0, F_ONE);
            R(3) = R(3) + R(0);
            STFS(R(3) + 120, 0);
            NV_R(31, R(3) + 116);
            break;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(28);
    R(4) = R(31);
    R(5) = R(29);
    R(6) = 0;
    BL(0x800589A0u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = gm_u32(R(31));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = R(30);
        BL(0x800589C8u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        R(3) = R(31);
        return;
    }
    R(3) = 0;
}

/* 0x80058A00: NMSndObject<N>'s startSound with a sequence variable: detail_StartSound, sendRemote, then
 * WriteVariable through a SeqSoundHandle if it is a sequence (by use) */
static void pb_sndObj_startSoundVar(GM_CTX) {
    I2_FN(0x80058A00u);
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
    if (!CR_BIT(ctx, 1)) {
        NV_R(31, 0);
    } else {
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(0) = gm_u32(R(5) + 116);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) + 8;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                    continue;
                }
                NV_R(31, 0);
                break;
            }
            R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
            LFS(0, F_ONE);
            R(3) = R(3) + R(0);
            STFS(R(3) + 120, 0);
            NV_R(31, R(3) + 116);
            break;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        R(11) = sp + 48;
        return;
    }
    R(3) = R(27);
    R(4) = R(31);
    R(5) = R(28);
    R(6) = 0;
    BL(0x80058A90u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = gm_u32(R(31));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = R(30);
        BL(0x80058AB8u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        R(3) = gm_u32(SND_AUDIO_MGR_P);
        R(4) = R(28);
        R(3) = gm_u32(R(3) + 256);
        BL(0x80058AC8u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(11) = sp + 48;
            return;
        }
        R(4) = R(31);
        R(3) = sp + 8;
        BL(0x80058ADCu, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
        R(3) = gm_u32(sp + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(29);
            R(4) = 0;
            BL(0x80058AF4u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
        }
        R(3) = sp + 8;
        BL(0x80058AFCu, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
        R(3) = R(31);
        R(11) = sp + 48;
        return;
    }
    R(3) = 0;
    R(11) = sp + 48;
}

/* 0x80058B20: NMSndObject<N>'s startSound at a 2D position: detail_StartSound, setSoundPosition,
 * sendRemote (by use) */
static void pb_sndObj_startSoundPos(GM_CTX) {
    I2_FN(0x80058B20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(0) = gm_u32(R(3) + 84);
    NV_R(28, R(4));
    NV_R(27, R(3));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(4) = 0;
    R(5) = R(27);
    ctx->ctr = R(0);
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    if (!CR_BIT(ctx, 1)) {
        NV_R(31, 0);
    } else {
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(0) = gm_u32(R(5) + 116);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) + 8;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                    continue;
                }
                NV_R(31, 0);
                break;
            }
            R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
            LFS(0, F_ONE);
            R(3) = R(3) + R(0);
            STFS(R(3) + 120, 0);
            NV_R(31, R(3) + 116);
            break;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        R(11) = sp + 32;
        return;
    }
    R(3) = R(27);
    R(4) = R(31);
    R(5) = R(28);
    R(6) = 0;
    BL(0x80058BB0u, hle_detail_StartSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = gm_u32(R(31));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(SND_AUDIO_MGR_P);
        R(4) = R(31);
        R(5) = R(29);
        BL(0x80058BD4u, hle_setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2);
        R(3) = R(27);
        R(4) = R(31);
        R(5) = R(28);
        R(6) = R(30);
        BL(0x80058BE8u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        R(3) = R(31);
        R(11) = sp + 32;
        return;
    }
    R(3) = 0;
    R(11) = sp + 32;
}

/* 0x80058C10: NMSndObject<N>::holdSound(id, remote): detail_HoldSound, then sendRemote (by use) */
static void pb_sndObj_holdSound(GM_CTX) {
    I2_FN(0x80058C10u);
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(6) = R(28);
    R(8) = gm_u32(R(3) + 84);
    ctx->ctr = R(8);
    cr_cmp_u(ctx, 0, R(8), 0x0u);
    if (!CR_BIT(ctx, 1)) {
        NV_R(31, 0);
    } else {
        for (;;) {
            R(7) = gm_u32(R(6) + 116);
            cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
            if (!CR_BIT(ctx, 2)) {
                if (CR_BIT(ctx, 2)) {
                    R(0) = -1;
                } else {
                    R(0) = gm_u32(R(7) + 156);
                }
                cr_cmp_u(ctx, 0, R(4), R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                    R(4) = R(3) + R(0);
                    NV_R(31, R(4) + 116);
                    break;
                }
            }
            R(6) = R(6) + 8;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (ctx->ctr != 0) {
                GM_LOOP();
                continue;
            }
            NV_R(31, 0);
            break;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = R(28);
        R(4) = 0;
        ctx->ctr = R(8);
        cr_cmp_u(ctx, 0, R(8), 0x0u);
        if (!CR_BIT(ctx, 1)) {
            NV_R(31, 0);
        } else {
            for (;;) {
                R(0) = gm_u32(R(5) + 116);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) + 8;
                    R(4) = R(4) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                        continue;
                    }
                    NV_R(31, 0);
                    break;
                }
                R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                LFS(0, F_ONE);
                R(3) = R(3) + R(0);
                STFS(R(3) + 120, 0);
                NV_R(31, R(3) + 116);
                break;
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(28);
    R(4) = R(31);
    R(5) = R(29);
    R(6) = 0;
    BL(0x80058D00u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = gm_u32(R(31));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = R(30);
        BL(0x80058D28u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        R(3) = R(31);
        return;
    }
    R(3) = 0;
}

/* 0x80058D60: NMSndObject<N>'s holdSound with a sequence variable: a free handle found, detail_HoldSound,
 * sendRemote, WriteVariable (by use) */
static void pb_sndObj_holdSoundVar(GM_CTX) {
    I2_FN(0x80058D60u);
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
    if (!CR_BIT(ctx, 1)) {
        NV_R(27, 0);
    } else {
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(7) = gm_u32(R(6) + 116);
            cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
            if (!CR_BIT(ctx, 2)) {
                if (CR_BIT(ctx, 2)) {
                    R(0) = -1;
                } else {
                    R(0) = gm_u32(R(7) + 156);
                }
                cr_cmp_u(ctx, 0, R(4), R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                    R(4) = R(3) + R(0);
                    NV_R(27, R(4) + 116);
                    break;
                }
            }
            R(6) = R(6) + 8;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (ctx->ctr != 0) {
                GM_LOOP();
                continue;
            }
            NV_R(27, 0);
            break;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = R(28);
        R(4) = 0;
        ctx->ctr = R(8);
        cr_cmp_u(ctx, 0, R(8), 0x0u);
        if (!CR_BIT(ctx, 1)) {
            NV_R(27, 0);
        } else {
            for (;;) {
                R(0) = gm_u32(R(5) + 116);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) + 8;
                    R(4) = R(4) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                        continue;
                    }
                    NV_R(27, 0);
                    break;
                }
                R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                LFS(0, F_ONE);
                R(3) = R(3) + R(0);
                STFS(R(3) + 120, 0);
                NV_R(27, R(3) + 116);
                break;
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        R(11) = sp + 48;
        return;
    }
    R(3) = R(28);
    R(4) = R(27);
    R(5) = R(29);
    R(6) = 0;
    BL(0x80058E50u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = gm_u32(R(27));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = R(31);
        BL(0x80058E78u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        R(3) = gm_u32(SND_AUDIO_MGR_P);
        R(4) = R(29);
        R(3) = gm_u32(R(3) + 256);
        BL(0x80058E88u, hle_GetSoundType__Q34nw4r3snd12SoundArchiveCFUl);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27);
            R(11) = sp + 48;
            return;
        }
        R(4) = R(27);
        R(3) = sp + 8;
        BL(0x80058E9Cu, hle___ct__Q34nw4r3snd14SeqSoundHandleFPQ34nw4r3snd11SoundHandle);
        R(3) = gm_u32(sp + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(5) = R(30);
            R(4) = 0;
            BL(0x80058EB4u, hle_WriteVariable__Q44nw4r3snd6detail8SeqSoundFis);
        }
        R(3) = sp + 8;
        BL(0x80058EBCu, hle_DetachSound__Q34nw4r3snd14SeqSoundHandleFv);
        R(3) = R(27);
        R(11) = sp + 48;
        return;
    }
    R(3) = 0;
    R(11) = sp + 48;
}

/* 0x80058EE0: NMSndObject<N>'s holdSound at a 2D position: detail_HoldSound, setSoundPosition, sendRemote
 * (by use) */
static void pb_sndObj_holdSoundPos(GM_CTX) {
    I2_FN(0x80058EE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(8) = gm_u32(R(3) + 84);
    NV_R(30, R(5));
    NV_R(28, R(3));
    NV_R(31, R(6));
    NV_R(29, R(4));
    R(5) = 0;
    R(6) = R(28);
    ctx->ctr = R(8);
    cr_cmp_u(ctx, 0, R(8), 0x0u);
    if (!CR_BIT(ctx, 1)) {
        NV_R(27, 0);
    } else {
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(7) = gm_u32(R(6) + 116);
            cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
            if (!CR_BIT(ctx, 2)) {
                if (CR_BIT(ctx, 2)) {
                    R(0) = -1;
                } else {
                    R(0) = gm_u32(R(7) + 156);
                }
                cr_cmp_u(ctx, 0, R(4), R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = rotl32(R(5), 3) & 0xFFFFFFF8u;
                    R(4) = R(3) + R(0);
                    NV_R(27, R(4) + 116);
                    break;
                }
            }
            R(6) = R(6) + 8;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (ctx->ctr != 0) {
                GM_LOOP();
                continue;
            }
            NV_R(27, 0);
            break;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = R(28);
        R(4) = 0;
        ctx->ctr = R(8);
        cr_cmp_u(ctx, 0, R(8), 0x0u);
        if (!CR_BIT(ctx, 1)) {
            NV_R(27, 0);
        } else {
            for (;;) {
                R(0) = gm_u32(R(5) + 116);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) + 8;
                    R(4) = R(4) + 1;
                    ctx->ctr--;
                    if (ctx->ctr != 0) {
                        GM_LOOP();
                        continue;
                    }
                    NV_R(27, 0);
                    break;
                }
                R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                LFS(0, F_ONE);
                R(3) = R(3) + R(0);
                STFS(R(3) + 120, 0);
                NV_R(27, R(3) + 116);
                break;
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        R(11) = sp + 32;
        return;
    }
    R(3) = R(28);
    R(4) = R(27);
    R(5) = R(29);
    R(6) = 0;
    BL(0x80058FD0u, hle_detail_HoldSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = gm_u32(R(27));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(SND_AUDIO_MGR_P);
        R(4) = R(27);
        R(5) = R(30);
        BL(0x80058FF4u, hle_setSoundPosition__11SndAudioMgrFPQ34nw4r3snd11SoundHandleRCQ34nw4r4math4VEC2);
        R(3) = R(28);
        R(4) = R(27);
        R(5) = R(29);
        R(6) = R(31);
        BL(0x80059008u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        R(3) = R(27);
        R(11) = sp + 32;
        return;
    }
    R(3) = 0;
    R(11) = sp + 32;
}

/* 0x80059030: NMSndObject<N>::prepareSound(id, remote): detail_PrepareSound, then sendRemote (by use) */
static void pb_sndObj_prepareSound(GM_CTX) {
    I2_FN(0x80059030u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(4) = 0;
    NV_R(28, R(3));
    R(5) = R(28);
    R(0) = gm_u32(R(3) + 84);
    ctx->ctr = R(0);
    cr_cmp_u(ctx, 0, R(0), 0x0u);
    if (!CR_BIT(ctx, 1)) {
        NV_R(31, 0);
    } else {
        for (;;) {
            R(0) = gm_u32(R(5) + 116);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) + 8;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (ctx->ctr != 0) {
                    GM_LOOP();
                    continue;
                }
                NV_R(31, 0);
                break;
            }
            R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
            LFS(0, F_ONE);
            R(3) = R(3) + R(0);
            STFS(R(3) + 120, 0);
            NV_R(31, R(3) + 116);
            break;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(3) = R(28);
    R(4) = R(31);
    R(5) = R(29);
    R(6) = 0;
    BL(0x800590C0u, hle_detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo);
    R(0) = gm_u32(R(31));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(31);
        R(5) = R(29);
        R(6) = R(30);
        BL(0x800590E8u, hle_sendRemote__15NMSndObjectBaseFPQ34nw4r3snd11SoundHandleUlUl);
        R(3) = R(31);
        return;
    }
    R(3) = 0;
}

/* 0x800591F0: a this-adjusting thunk (this + 24) to the object's vtable slot + 12 (by use) */
static void pb_sndObj_thunk_0C(GM_CTX) {
    UPD(3, 24, R(12) = ld32(base, ea_));
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80059200: a this-adjusting thunk (this + 24) to the object's vtable slot + 28 (by use) */
static void pb_sndObj_thunk_1C(GM_CTX) {
    UPD(3, 24, R(12) = ld32(base, ea_));
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80059210: a this-adjusting thunk (this + 24) to the object's vtable slot + 32 (by use) */
static void pb_sndObj_thunk_20(GM_CTX) {
    UPD(3, 24, R(12) = ld32(base, ea_));
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80059220: a this-adjusting thunk (this + 24) to the object's vtable slot + 36 (by use) */
static void pb_sndObj_thunk_24(GM_CTX) {
    UPD(3, 24, R(12) = ld32(base, ea_));
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x800592C0: the unit's static initialiser (__sinit_d_a_player_base_cpp): the StateIDs built and
 * registered for destruction - (gm_d_player_conv.c) */
static void pb_sinit(GM_CTX) {
    I2_FN(0x800592C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 1376;
    NV_R(29, LIS(STR_WM_MR_MISSHIT));
    NV_R(28, LIS(PB_BSS_80354210));
    NV_R(29, STR_WM_MR_MISSHIT);
    R(5) = (PB_DATA_80308A80 + 312);
    R(11) = gm_u32((PB_DATA_80308A80 + 312));
    R(4) = (PB_DATA_80308A80 + 324);
    R(3) = (PB_DATA_80308A80 + 336);
    R(10) = gm_u32((PB_DATA_80308A80 + 316));
    NV_R(28, PB_BSS_80354210);
    R(9) = gm_u32((PB_DATA_80308A80 + 320));
    NV_R(25, (PB_DATA_80308A80 + 1644));
    R(8) = gm_u32((PB_DATA_80308A80 + 324));
    R(7) = gm_u32((PB_DATA_80308A80 + 328));
    R(6) = gm_u32((PB_DATA_80308A80 + 332));
    R(5) = gm_u32((PB_DATA_80308A80 + 336));
    R(4) = gm_u32((PB_DATA_80308A80 + 340));
    R(0) = gm_u32((PB_DATA_80308A80 + 344));
    gm_set_u32(sp + 1304, R(11));
    gm_set_u32(sp + 1308, R(10));
    gm_set_u32(sp + 1312, R(9));
    gm_set_u32(sp + 1316, R(8));
    gm_set_u32(sp + 1320, R(7));
    gm_set_u32(sp + 1324, R(6));
    gm_set_u32(sp + 1328, R(5));
    gm_set_u32(sp + 1332, R(4));
    gm_set_u32(sp + 1336, R(0));
    BL(0x80059340u, hle_fn_80047270);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = SID_NONE;
    BL(0x80059350u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_NONE;
    NV_R(25, gm_u32(sp + 1328));
    R(12) = gm_u32(sp + 1332);
    NV_R(30, LIS(PB_DATA_803095A0));
    R(11) = gm_u32(sp + 1336);
    NV_R(30, PB_DATA_803095A0);
    R(10) = gm_u32(sp + 1316);
    NV_R(31, LIS(FN_8005B0F0));
    R(9) = gm_u32(sp + 1320);
    R(4) = FN_8005B0F0;
    R(8) = gm_u32(sp + 1324);
    R(5) = PB_BSS_80354210;
    R(7) = gm_u32(sp + 1304);
    R(6) = gm_u32(sp + 1308);
    R(0) = gm_u32(sp + 1312);
    gm_set_u32((SID_NONE + 12), R(25));
    gm_set_u32((SID_NONE + 16), R(12));
    gm_set_u32((SID_NONE + 20), R(11));
    gm_set_u32((SID_NONE + 24), R(10));
    gm_set_u32((SID_NONE + 28), R(9));
    gm_set_u32((SID_NONE + 32), R(8));
    gm_set_u32((SID_NONE + 36), R(7));
    gm_set_u32((SID_NONE + 40), R(6));
    gm_set_u32((SID_NONE + 44), R(0));
    gm_set_u32(SID_NONE, R(30));
    gm_set_u32((SID_NONE + 48), R(26));
    BL(0x800593BCu, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 348);
    R(4) = (PB_DATA_80308A80 + 360);
    R(3) = (PB_DATA_80308A80 + 372);
    R(11) = gm_u32((PB_DATA_80308A80 + 348));
    R(10) = gm_u32((PB_DATA_80308A80 + 352));
    NV_R(27, (PB_DATA_80308A80 + 1672));
    R(9) = gm_u32((PB_DATA_80308A80 + 356));
    R(8) = gm_u32((PB_DATA_80308A80 + 360));
    R(7) = gm_u32((PB_DATA_80308A80 + 364));
    R(6) = gm_u32((PB_DATA_80308A80 + 368));
    R(5) = gm_u32((PB_DATA_80308A80 + 372));
    R(4) = gm_u32((PB_DATA_80308A80 + 376));
    R(0) = gm_u32((PB_DATA_80308A80 + 380));
    gm_set_u32(sp + 1268, R(11));
    gm_set_u32(sp + 1272, R(10));
    gm_set_u32(sp + 1276, R(9));
    gm_set_u32(sp + 1280, R(8));
    gm_set_u32(sp + 1284, R(7));
    gm_set_u32(sp + 1288, R(6));
    gm_set_u32(sp + 1292, R(5));
    gm_set_u32(sp + 1296, R(4));
    gm_set_u32(sp + 1300, R(0));
    BL(0x80059418u, hle_fn_80047280);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_WALK;
    BL(0x80059428u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_WALK;
    NV_R(25, gm_u32(sp + 1292));
    R(12) = gm_u32(sp + 1296);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 1300);
    R(5) = (SID_NONE + 52);
    R(10) = gm_u32(sp + 1280);
    R(9) = gm_u32(sp + 1284);
    R(8) = gm_u32(sp + 1288);
    R(7) = gm_u32(sp + 1268);
    R(6) = gm_u32(sp + 1272);
    R(0) = gm_u32(sp + 1276);
    gm_set_u32((SID_WALK + 12), R(25));
    gm_set_u32((SID_WALK + 16), R(12));
    gm_set_u32((SID_WALK + 20), R(11));
    gm_set_u32((SID_WALK + 24), R(10));
    gm_set_u32((SID_WALK + 28), R(9));
    gm_set_u32((SID_WALK + 32), R(8));
    gm_set_u32((SID_WALK + 36), R(7));
    gm_set_u32((SID_WALK + 40), R(6));
    gm_set_u32((SID_WALK + 44), R(0));
    gm_set_u32(SID_WALK, R(30));
    gm_set_u32((SID_WALK + 48), R(26));
    BL(0x80059488u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 384);
    R(4) = (PB_DATA_80308A80 + 396);
    R(3) = (PB_DATA_80308A80 + 408);
    R(11) = gm_u32((PB_DATA_80308A80 + 384));
    R(10) = gm_u32((PB_DATA_80308A80 + 388));
    NV_R(27, (PB_DATA_80308A80 + 1700));
    R(9) = gm_u32((PB_DATA_80308A80 + 392));
    R(8) = gm_u32((PB_DATA_80308A80 + 396));
    R(7) = gm_u32((PB_DATA_80308A80 + 400));
    R(6) = gm_u32((PB_DATA_80308A80 + 404));
    R(5) = gm_u32((PB_DATA_80308A80 + 408));
    R(4) = gm_u32((PB_DATA_80308A80 + 412));
    R(0) = gm_u32((PB_DATA_80308A80 + 416));
    gm_set_u32(sp + 1232, R(11));
    gm_set_u32(sp + 1236, R(10));
    gm_set_u32(sp + 1240, R(9));
    gm_set_u32(sp + 1244, R(8));
    gm_set_u32(sp + 1248, R(7));
    gm_set_u32(sp + 1252, R(6));
    gm_set_u32(sp + 1256, R(5));
    gm_set_u32(sp + 1260, R(4));
    gm_set_u32(sp + 1264, R(0));
    BL(0x800594E4u, hle_fn_80047290);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_JUMP;
    BL(0x800594F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_JUMP;
    NV_R(25, gm_u32(sp + 1256));
    R(12) = gm_u32(sp + 1260);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 1264);
    R(5) = (SID_WALK + 52);
    R(10) = gm_u32(sp + 1244);
    R(9) = gm_u32(sp + 1248);
    R(8) = gm_u32(sp + 1252);
    R(7) = gm_u32(sp + 1232);
    R(6) = gm_u32(sp + 1236);
    R(0) = gm_u32(sp + 1240);
    gm_set_u32((SID_JUMP + 12), R(25));
    gm_set_u32((SID_JUMP + 16), R(12));
    gm_set_u32((SID_JUMP + 20), R(11));
    gm_set_u32((SID_JUMP + 24), R(10));
    gm_set_u32((SID_JUMP + 28), R(9));
    gm_set_u32((SID_JUMP + 32), R(8));
    gm_set_u32((SID_JUMP + 36), R(7));
    gm_set_u32((SID_JUMP + 40), R(6));
    gm_set_u32((SID_JUMP + 44), R(0));
    gm_set_u32(SID_JUMP, R(30));
    gm_set_u32((SID_JUMP + 48), R(26));
    BL(0x80059554u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 420);
    R(4) = (PB_DATA_80308A80 + 432);
    R(3) = (PB_DATA_80308A80 + 444);
    R(11) = gm_u32((PB_DATA_80308A80 + 420));
    R(10) = gm_u32((PB_DATA_80308A80 + 424));
    NV_R(27, (PB_DATA_80308A80 + 1728));
    R(9) = gm_u32((PB_DATA_80308A80 + 428));
    R(8) = gm_u32((PB_DATA_80308A80 + 432));
    R(7) = gm_u32((PB_DATA_80308A80 + 436));
    R(6) = gm_u32((PB_DATA_80308A80 + 440));
    R(5) = gm_u32((PB_DATA_80308A80 + 444));
    R(4) = gm_u32((PB_DATA_80308A80 + 448));
    R(0) = gm_u32((PB_DATA_80308A80 + 452));
    gm_set_u32(sp + 1196, R(11));
    gm_set_u32(sp + 1200, R(10));
    gm_set_u32(sp + 1204, R(9));
    gm_set_u32(sp + 1208, R(8));
    gm_set_u32(sp + 1212, R(7));
    gm_set_u32(sp + 1216, R(6));
    gm_set_u32(sp + 1220, R(5));
    gm_set_u32(sp + 1224, R(4));
    gm_set_u32(sp + 1228, R(0));
    BL(0x800595B0u, hle_fn_800472A0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_SITJUMP;
    BL(0x800595C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_SITJUMP;
    NV_R(25, gm_u32(sp + 1220));
    R(12) = gm_u32(sp + 1224);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 1228);
    R(5) = (SID_JUMP + 52);
    R(10) = gm_u32(sp + 1208);
    R(9) = gm_u32(sp + 1212);
    R(8) = gm_u32(sp + 1216);
    R(7) = gm_u32(sp + 1196);
    R(6) = gm_u32(sp + 1200);
    R(0) = gm_u32(sp + 1204);
    gm_set_u32((SID_SITJUMP + 12), R(25));
    gm_set_u32((SID_SITJUMP + 16), R(12));
    gm_set_u32((SID_SITJUMP + 20), R(11));
    gm_set_u32((SID_SITJUMP + 24), R(10));
    gm_set_u32((SID_SITJUMP + 28), R(9));
    gm_set_u32((SID_SITJUMP + 32), R(8));
    gm_set_u32((SID_SITJUMP + 36), R(7));
    gm_set_u32((SID_SITJUMP + 40), R(6));
    gm_set_u32((SID_SITJUMP + 44), R(0));
    gm_set_u32(SID_SITJUMP, R(30));
    gm_set_u32((SID_SITJUMP + 48), R(26));
    BL(0x80059620u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 456);
    R(4) = (PB_DATA_80308A80 + 468);
    R(3) = (PB_DATA_80308A80 + 480);
    R(11) = gm_u32((PB_DATA_80308A80 + 456));
    R(10) = gm_u32((PB_DATA_80308A80 + 460));
    NV_R(27, (PB_DATA_80308A80 + 1756));
    R(9) = gm_u32((PB_DATA_80308A80 + 464));
    R(8) = gm_u32((PB_DATA_80308A80 + 468));
    R(7) = gm_u32((PB_DATA_80308A80 + 472));
    R(6) = gm_u32((PB_DATA_80308A80 + 476));
    R(5) = gm_u32((PB_DATA_80308A80 + 480));
    R(4) = gm_u32((PB_DATA_80308A80 + 484));
    R(0) = gm_u32((PB_DATA_80308A80 + 488));
    gm_set_u32(sp + 1160, R(11));
    gm_set_u32(sp + 1164, R(10));
    gm_set_u32(sp + 1168, R(9));
    gm_set_u32(sp + 1172, R(8));
    gm_set_u32(sp + 1176, R(7));
    gm_set_u32(sp + 1180, R(6));
    gm_set_u32(sp + 1184, R(5));
    gm_set_u32(sp + 1188, R(4));
    gm_set_u32(sp + 1192, R(0));
    BL(0x8005967Cu, hle_fn_800472B0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_FALL;
    BL(0x8005968Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_FALL;
    NV_R(25, gm_u32(sp + 1184));
    R(12) = gm_u32(sp + 1188);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 1192);
    R(5) = (SID_SITJUMP + 52);
    R(10) = gm_u32(sp + 1172);
    R(9) = gm_u32(sp + 1176);
    R(8) = gm_u32(sp + 1180);
    R(7) = gm_u32(sp + 1160);
    R(6) = gm_u32(sp + 1164);
    R(0) = gm_u32(sp + 1168);
    gm_set_u32((SID_FALL + 12), R(25));
    gm_set_u32((SID_FALL + 16), R(12));
    gm_set_u32((SID_FALL + 20), R(11));
    gm_set_u32((SID_FALL + 24), R(10));
    gm_set_u32((SID_FALL + 28), R(9));
    gm_set_u32((SID_FALL + 32), R(8));
    gm_set_u32((SID_FALL + 36), R(7));
    gm_set_u32((SID_FALL + 40), R(6));
    gm_set_u32((SID_FALL + 44), R(0));
    gm_set_u32(SID_FALL, R(30));
    gm_set_u32((SID_FALL + 48), R(26));
    BL(0x800596ECu, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 492);
    R(4) = (PB_DATA_80308A80 + 504);
    R(3) = (PB_DATA_80308A80 + 516);
    R(11) = gm_u32((PB_DATA_80308A80 + 492));
    R(10) = gm_u32((PB_DATA_80308A80 + 496));
    NV_R(27, (PB_DATA_80308A80 + 1784));
    R(9) = gm_u32((PB_DATA_80308A80 + 500));
    R(8) = gm_u32((PB_DATA_80308A80 + 504));
    R(7) = gm_u32((PB_DATA_80308A80 + 508));
    R(6) = gm_u32((PB_DATA_80308A80 + 512));
    R(5) = gm_u32((PB_DATA_80308A80 + 516));
    R(4) = gm_u32((PB_DATA_80308A80 + 520));
    R(0) = gm_u32((PB_DATA_80308A80 + 524));
    gm_set_u32(sp + 1124, R(11));
    gm_set_u32(sp + 1128, R(10));
    gm_set_u32(sp + 1132, R(9));
    gm_set_u32(sp + 1136, R(8));
    gm_set_u32(sp + 1140, R(7));
    gm_set_u32(sp + 1144, R(6));
    gm_set_u32(sp + 1148, R(5));
    gm_set_u32(sp + 1152, R(4));
    gm_set_u32(sp + 1156, R(0));
    BL(0x80059748u, hle_fn_800472C0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_LAND;
    BL(0x80059758u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_LAND;
    NV_R(25, gm_u32(sp + 1148));
    R(12) = gm_u32(sp + 1152);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 1156);
    R(5) = (SID_FALL + 52);
    R(10) = gm_u32(sp + 1136);
    R(9) = gm_u32(sp + 1140);
    R(8) = gm_u32(sp + 1144);
    R(7) = gm_u32(sp + 1124);
    R(6) = gm_u32(sp + 1128);
    R(0) = gm_u32(sp + 1132);
    gm_set_u32((SID_LAND + 12), R(25));
    gm_set_u32((SID_LAND + 16), R(12));
    gm_set_u32((SID_LAND + 20), R(11));
    gm_set_u32((SID_LAND + 24), R(10));
    gm_set_u32((SID_LAND + 28), R(9));
    gm_set_u32((SID_LAND + 32), R(8));
    gm_set_u32((SID_LAND + 36), R(7));
    gm_set_u32((SID_LAND + 40), R(6));
    gm_set_u32((SID_LAND + 44), R(0));
    gm_set_u32(SID_LAND, R(30));
    gm_set_u32((SID_LAND + 48), R(26));
    BL(0x800597B8u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 528);
    R(4) = (PB_DATA_80308A80 + 540);
    R(3) = (PB_DATA_80308A80 + 552);
    R(11) = gm_u32((PB_DATA_80308A80 + 528));
    R(10) = gm_u32((PB_DATA_80308A80 + 532));
    NV_R(27, (PB_DATA_80308A80 + 1812));
    R(9) = gm_u32((PB_DATA_80308A80 + 536));
    R(8) = gm_u32((PB_DATA_80308A80 + 540));
    R(7) = gm_u32((PB_DATA_80308A80 + 544));
    R(6) = gm_u32((PB_DATA_80308A80 + 548));
    R(5) = gm_u32((PB_DATA_80308A80 + 552));
    R(4) = gm_u32((PB_DATA_80308A80 + 556));
    R(0) = gm_u32((PB_DATA_80308A80 + 560));
    gm_set_u32(sp + 1088, R(11));
    gm_set_u32(sp + 1092, R(10));
    gm_set_u32(sp + 1096, R(9));
    gm_set_u32(sp + 1100, R(8));
    gm_set_u32(sp + 1104, R(7));
    gm_set_u32(sp + 1108, R(6));
    gm_set_u32(sp + 1112, R(5));
    gm_set_u32(sp + 1116, R(4));
    gm_set_u32(sp + 1120, R(0));
    BL(0x80059814u, hle_fn_800472D0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_CROUCH;
    BL(0x80059824u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_CROUCH;
    NV_R(25, gm_u32(sp + 1112));
    R(12) = gm_u32(sp + 1116);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 1120);
    R(5) = (SID_LAND + 52);
    R(10) = gm_u32(sp + 1100);
    R(9) = gm_u32(sp + 1104);
    R(8) = gm_u32(sp + 1108);
    R(7) = gm_u32(sp + 1088);
    R(6) = gm_u32(sp + 1092);
    R(0) = gm_u32(sp + 1096);
    gm_set_u32((SID_CROUCH + 12), R(25));
    gm_set_u32((SID_CROUCH + 16), R(12));
    gm_set_u32((SID_CROUCH + 20), R(11));
    gm_set_u32((SID_CROUCH + 24), R(10));
    gm_set_u32((SID_CROUCH + 28), R(9));
    gm_set_u32((SID_CROUCH + 32), R(8));
    gm_set_u32((SID_CROUCH + 36), R(7));
    gm_set_u32((SID_CROUCH + 40), R(6));
    gm_set_u32((SID_CROUCH + 44), R(0));
    gm_set_u32(SID_CROUCH, R(30));
    gm_set_u32((SID_CROUCH + 48), R(26));
    BL(0x80059884u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 564);
    R(4) = (PB_DATA_80308A80 + 576);
    R(3) = (PB_DATA_80308A80 + 588);
    R(11) = gm_u32((PB_DATA_80308A80 + 564));
    R(10) = gm_u32((PB_DATA_80308A80 + 568));
    NV_R(27, (PB_DATA_80308A80 + 1840));
    R(9) = gm_u32((PB_DATA_80308A80 + 572));
    R(8) = gm_u32((PB_DATA_80308A80 + 576));
    R(7) = gm_u32((PB_DATA_80308A80 + 580));
    R(6) = gm_u32((PB_DATA_80308A80 + 584));
    R(5) = gm_u32((PB_DATA_80308A80 + 588));
    R(4) = gm_u32((PB_DATA_80308A80 + 592));
    R(0) = gm_u32((PB_DATA_80308A80 + 596));
    gm_set_u32(sp + 1052, R(11));
    gm_set_u32(sp + 1056, R(10));
    gm_set_u32(sp + 1060, R(9));
    gm_set_u32(sp + 1064, R(8));
    gm_set_u32(sp + 1068, R(7));
    gm_set_u32(sp + 1072, R(6));
    gm_set_u32(sp + 1076, R(5));
    gm_set_u32(sp + 1080, R(4));
    gm_set_u32(sp + 1084, R(0));
    BL(0x800598E0u, hle_fn_800472E0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_SLIP;
    BL(0x800598F0u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_SLIP;
    NV_R(25, gm_u32(sp + 1076));
    R(12) = gm_u32(sp + 1080);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 1084);
    R(5) = (SID_CROUCH + 52);
    R(10) = gm_u32(sp + 1064);
    R(9) = gm_u32(sp + 1068);
    R(8) = gm_u32(sp + 1072);
    R(7) = gm_u32(sp + 1052);
    R(6) = gm_u32(sp + 1056);
    R(0) = gm_u32(sp + 1060);
    gm_set_u32((SID_SLIP + 12), R(25));
    gm_set_u32((SID_SLIP + 16), R(12));
    gm_set_u32((SID_SLIP + 20), R(11));
    gm_set_u32((SID_SLIP + 24), R(10));
    gm_set_u32((SID_SLIP + 28), R(9));
    gm_set_u32((SID_SLIP + 32), R(8));
    gm_set_u32((SID_SLIP + 36), R(7));
    gm_set_u32((SID_SLIP + 40), R(6));
    gm_set_u32((SID_SLIP + 44), R(0));
    gm_set_u32(SID_SLIP, R(30));
    gm_set_u32((SID_SLIP + 48), R(26));
    BL(0x80059950u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 600);
    R(4) = (PB_DATA_80308A80 + 612);
    R(3) = (PB_DATA_80308A80 + 624);
    R(11) = gm_u32((PB_DATA_80308A80 + 600));
    R(10) = gm_u32((PB_DATA_80308A80 + 604));
    NV_R(27, (PB_DATA_80308A80 + 1868));
    R(9) = gm_u32((PB_DATA_80308A80 + 608));
    R(8) = gm_u32((PB_DATA_80308A80 + 612));
    R(7) = gm_u32((PB_DATA_80308A80 + 616));
    R(6) = gm_u32((PB_DATA_80308A80 + 620));
    R(5) = gm_u32((PB_DATA_80308A80 + 624));
    R(4) = gm_u32((PB_DATA_80308A80 + 628));
    R(0) = gm_u32((PB_DATA_80308A80 + 632));
    gm_set_u32(sp + 1016, R(11));
    gm_set_u32(sp + 1020, R(10));
    gm_set_u32(sp + 1024, R(9));
    gm_set_u32(sp + 1028, R(8));
    gm_set_u32(sp + 1032, R(7));
    gm_set_u32(sp + 1036, R(6));
    gm_set_u32(sp + 1040, R(5));
    gm_set_u32(sp + 1044, R(4));
    gm_set_u32(sp + 1048, R(0));
    BL(0x800599ACu, hle_fn_800472F0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_TURN;
    BL(0x800599BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_TURN;
    NV_R(25, gm_u32(sp + 1040));
    R(12) = gm_u32(sp + 1044);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 1048);
    R(5) = (SID_SLIP + 52);
    R(10) = gm_u32(sp + 1028);
    R(9) = gm_u32(sp + 1032);
    R(8) = gm_u32(sp + 1036);
    R(7) = gm_u32(sp + 1016);
    R(6) = gm_u32(sp + 1020);
    R(0) = gm_u32(sp + 1024);
    gm_set_u32((SID_TURN + 12), R(25));
    gm_set_u32((SID_TURN + 16), R(12));
    gm_set_u32((SID_TURN + 20), R(11));
    gm_set_u32((SID_TURN + 24), R(10));
    gm_set_u32((SID_TURN + 28), R(9));
    gm_set_u32((SID_TURN + 32), R(8));
    gm_set_u32((SID_TURN + 36), R(7));
    gm_set_u32((SID_TURN + 40), R(6));
    gm_set_u32((SID_TURN + 44), R(0));
    gm_set_u32(SID_TURN, R(30));
    gm_set_u32((SID_TURN + 48), R(26));
    BL(0x80059A1Cu, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 636);
    R(4) = (PB_DATA_80308A80 + 648);
    R(3) = (PB_DATA_80308A80 + 660);
    R(11) = gm_u32((PB_DATA_80308A80 + 636));
    R(10) = gm_u32((PB_DATA_80308A80 + 640));
    NV_R(27, (PB_DATA_80308A80 + 1896));
    R(9) = gm_u32((PB_DATA_80308A80 + 644));
    R(8) = gm_u32((PB_DATA_80308A80 + 648));
    R(7) = gm_u32((PB_DATA_80308A80 + 652));
    R(6) = gm_u32((PB_DATA_80308A80 + 656));
    R(5) = gm_u32((PB_DATA_80308A80 + 660));
    R(4) = gm_u32((PB_DATA_80308A80 + 664));
    R(0) = gm_u32((PB_DATA_80308A80 + 668));
    gm_set_u32(sp + 980, R(11));
    gm_set_u32(sp + 984, R(10));
    gm_set_u32(sp + 988, R(9));
    gm_set_u32(sp + 992, R(8));
    gm_set_u32(sp + 996, R(7));
    gm_set_u32(sp + 1000, R(6));
    gm_set_u32(sp + 1004, R(5));
    gm_set_u32(sp + 1008, R(4));
    gm_set_u32(sp + 1012, R(0));
    BL(0x80059A78u, hle_fn_80047300);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_HIPATTACK;
    BL(0x80059A88u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_HIPATTACK;
    NV_R(25, gm_u32(sp + 1004));
    R(12) = gm_u32(sp + 1008);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 1012);
    R(5) = (SID_TURN + 52);
    R(10) = gm_u32(sp + 992);
    R(9) = gm_u32(sp + 996);
    R(8) = gm_u32(sp + 1000);
    R(7) = gm_u32(sp + 980);
    R(6) = gm_u32(sp + 984);
    R(0) = gm_u32(sp + 988);
    gm_set_u32((SID_HIPATTACK + 12), R(25));
    gm_set_u32((SID_HIPATTACK + 16), R(12));
    gm_set_u32((SID_HIPATTACK + 20), R(11));
    gm_set_u32((SID_HIPATTACK + 24), R(10));
    gm_set_u32((SID_HIPATTACK + 28), R(9));
    gm_set_u32((SID_HIPATTACK + 32), R(8));
    gm_set_u32((SID_HIPATTACK + 36), R(7));
    gm_set_u32((SID_HIPATTACK + 40), R(6));
    gm_set_u32((SID_HIPATTACK + 44), R(0));
    gm_set_u32(SID_HIPATTACK, R(30));
    gm_set_u32((SID_HIPATTACK + 48), R(26));
    BL(0x80059AE8u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 672);
    R(4) = (PB_DATA_80308A80 + 684);
    R(3) = (PB_DATA_80308A80 + 696);
    R(11) = gm_u32((PB_DATA_80308A80 + 672));
    R(10) = gm_u32((PB_DATA_80308A80 + 676));
    NV_R(27, (PB_DATA_80308A80 + 1928));
    R(9) = gm_u32((PB_DATA_80308A80 + 680));
    R(8) = gm_u32((PB_DATA_80308A80 + 684));
    R(7) = gm_u32((PB_DATA_80308A80 + 688));
    R(6) = gm_u32((PB_DATA_80308A80 + 692));
    R(5) = gm_u32((PB_DATA_80308A80 + 696));
    R(4) = gm_u32((PB_DATA_80308A80 + 700));
    R(0) = gm_u32((PB_DATA_80308A80 + 704));
    gm_set_u32(sp + 944, R(11));
    gm_set_u32(sp + 948, R(10));
    gm_set_u32(sp + 952, R(9));
    gm_set_u32(sp + 956, R(8));
    gm_set_u32(sp + 960, R(7));
    gm_set_u32(sp + 964, R(6));
    gm_set_u32(sp + 968, R(5));
    gm_set_u32(sp + 972, R(4));
    gm_set_u32(sp + 976, R(0));
    BL(0x80059B44u, hle_fn_80047310);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_SWIM;
    BL(0x80059B54u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_SWIM;
    NV_R(25, gm_u32(sp + 968));
    R(12) = gm_u32(sp + 972);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 976);
    R(5) = (SID_HIPATTACK + 52);
    R(10) = gm_u32(sp + 956);
    R(9) = gm_u32(sp + 960);
    R(8) = gm_u32(sp + 964);
    R(7) = gm_u32(sp + 944);
    R(6) = gm_u32(sp + 948);
    R(0) = gm_u32(sp + 952);
    gm_set_u32((SID_SWIM + 12), R(25));
    gm_set_u32((SID_SWIM + 16), R(12));
    gm_set_u32((SID_SWIM + 20), R(11));
    gm_set_u32((SID_SWIM + 24), R(10));
    gm_set_u32((SID_SWIM + 28), R(9));
    gm_set_u32((SID_SWIM + 32), R(8));
    gm_set_u32((SID_SWIM + 36), R(7));
    gm_set_u32((SID_SWIM + 40), R(6));
    gm_set_u32((SID_SWIM + 44), R(0));
    gm_set_u32(SID_SWIM, R(30));
    gm_set_u32((SID_SWIM + 48), R(26));
    BL(0x80059BB4u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 708);
    R(4) = (PB_DATA_80308A80 + 720);
    R(3) = (PB_DATA_80308A80 + 732);
    R(11) = gm_u32((PB_DATA_80308A80 + 708));
    R(10) = gm_u32((PB_DATA_80308A80 + 712));
    NV_R(27, (PB_DATA_80308A80 + 1956));
    R(9) = gm_u32((PB_DATA_80308A80 + 716));
    R(8) = gm_u32((PB_DATA_80308A80 + 720));
    R(7) = gm_u32((PB_DATA_80308A80 + 724));
    R(6) = gm_u32((PB_DATA_80308A80 + 728));
    R(5) = gm_u32((PB_DATA_80308A80 + 732));
    R(4) = gm_u32((PB_DATA_80308A80 + 736));
    R(0) = gm_u32((PB_DATA_80308A80 + 740));
    gm_set_u32(sp + 908, R(11));
    gm_set_u32(sp + 912, R(10));
    gm_set_u32(sp + 916, R(9));
    gm_set_u32(sp + 920, R(8));
    gm_set_u32(sp + 924, R(7));
    gm_set_u32(sp + 928, R(6));
    gm_set_u32(sp + 932, R(5));
    gm_set_u32(sp + 936, R(4));
    gm_set_u32(sp + 940, R(0));
    BL(0x80059C10u, hle_fn_80047320);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_JUMPDAI;
    BL(0x80059C20u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_JUMPDAI;
    NV_R(25, gm_u32(sp + 932));
    R(12) = gm_u32(sp + 936);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 940);
    R(5) = (SID_SWIM + 52);
    R(10) = gm_u32(sp + 920);
    R(9) = gm_u32(sp + 924);
    R(8) = gm_u32(sp + 928);
    R(7) = gm_u32(sp + 908);
    R(6) = gm_u32(sp + 912);
    R(0) = gm_u32(sp + 916);
    gm_set_u32((SID_JUMPDAI + 12), R(25));
    gm_set_u32((SID_JUMPDAI + 16), R(12));
    gm_set_u32((SID_JUMPDAI + 20), R(11));
    gm_set_u32((SID_JUMPDAI + 24), R(10));
    gm_set_u32((SID_JUMPDAI + 28), R(9));
    gm_set_u32((SID_JUMPDAI + 32), R(8));
    gm_set_u32((SID_JUMPDAI + 36), R(7));
    gm_set_u32((SID_JUMPDAI + 40), R(6));
    gm_set_u32((SID_JUMPDAI + 44), R(0));
    gm_set_u32(SID_JUMPDAI, R(30));
    gm_set_u32((SID_JUMPDAI + 48), R(26));
    BL(0x80059C80u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 744);
    R(4) = (PB_DATA_80308A80 + 756);
    R(3) = (PB_DATA_80308A80 + 768);
    R(11) = gm_u32((PB_DATA_80308A80 + 744));
    R(10) = gm_u32((PB_DATA_80308A80 + 748));
    NV_R(27, (PB_DATA_80308A80 + 1984));
    R(9) = gm_u32((PB_DATA_80308A80 + 752));
    R(8) = gm_u32((PB_DATA_80308A80 + 756));
    R(7) = gm_u32((PB_DATA_80308A80 + 760));
    R(6) = gm_u32((PB_DATA_80308A80 + 764));
    R(5) = gm_u32((PB_DATA_80308A80 + 768));
    R(4) = gm_u32((PB_DATA_80308A80 + 772));
    R(0) = gm_u32((PB_DATA_80308A80 + 776));
    gm_set_u32(sp + 872, R(11));
    gm_set_u32(sp + 876, R(10));
    gm_set_u32(sp + 880, R(9));
    gm_set_u32(sp + 884, R(8));
    gm_set_u32(sp + 888, R(7));
    gm_set_u32(sp + 892, R(6));
    gm_set_u32(sp + 896, R(5));
    gm_set_u32(sp + 900, R(4));
    gm_set_u32(sp + 904, R(0));
    BL(0x80059CDCu, hle_fn_80047330);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_PLAYERJUMPDAI;
    BL(0x80059CECu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_PLAYERJUMPDAI;
    NV_R(25, gm_u32(sp + 896));
    R(12) = gm_u32(sp + 900);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 904);
    R(5) = (SID_JUMPDAI + 52);
    R(10) = gm_u32(sp + 884);
    R(9) = gm_u32(sp + 888);
    R(8) = gm_u32(sp + 892);
    R(7) = gm_u32(sp + 872);
    R(6) = gm_u32(sp + 876);
    R(0) = gm_u32(sp + 880);
    gm_set_u32((SID_PLAYERJUMPDAI + 12), R(25));
    gm_set_u32((SID_PLAYERJUMPDAI + 16), R(12));
    gm_set_u32((SID_PLAYERJUMPDAI + 20), R(11));
    gm_set_u32((SID_PLAYERJUMPDAI + 24), R(10));
    gm_set_u32((SID_PLAYERJUMPDAI + 28), R(9));
    gm_set_u32((SID_PLAYERJUMPDAI + 32), R(8));
    gm_set_u32((SID_PLAYERJUMPDAI + 36), R(7));
    gm_set_u32((SID_PLAYERJUMPDAI + 40), R(6));
    gm_set_u32((SID_PLAYERJUMPDAI + 44), R(0));
    gm_set_u32(SID_PLAYERJUMPDAI, R(30));
    gm_set_u32((SID_PLAYERJUMPDAI + 48), R(26));
    BL(0x80059D4Cu, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 780);
    R(4) = (PB_DATA_80308A80 + 792);
    R(3) = (PB_DATA_80308A80 + 804);
    R(11) = gm_u32((PB_DATA_80308A80 + 780));
    R(10) = gm_u32((PB_DATA_80308A80 + 784));
    NV_R(27, (PB_DATA_80308A80 + 2020));
    R(9) = gm_u32((PB_DATA_80308A80 + 788));
    R(8) = gm_u32((PB_DATA_80308A80 + 792));
    R(7) = gm_u32((PB_DATA_80308A80 + 796));
    R(6) = gm_u32((PB_DATA_80308A80 + 800));
    R(5) = gm_u32((PB_DATA_80308A80 + 804));
    R(4) = gm_u32((PB_DATA_80308A80 + 808));
    R(0) = gm_u32((PB_DATA_80308A80 + 812));
    gm_set_u32(sp + 836, R(11));
    gm_set_u32(sp + 840, R(10));
    gm_set_u32(sp + 844, R(9));
    gm_set_u32(sp + 848, R(8));
    gm_set_u32(sp + 852, R(7));
    gm_set_u32(sp + 856, R(6));
    gm_set_u32(sp + 860, R(5));
    gm_set_u32(sp + 864, R(4));
    gm_set_u32(sp + 868, R(0));
    BL(0x80059DA8u, hle_fn_80047340);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_FUNSUI;
    BL(0x80059DB8u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_FUNSUI;
    NV_R(25, gm_u32(sp + 860));
    R(12) = gm_u32(sp + 864);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 868);
    R(5) = (SID_PLAYERJUMPDAI + 52);
    R(10) = gm_u32(sp + 848);
    R(9) = gm_u32(sp + 852);
    R(8) = gm_u32(sp + 856);
    R(7) = gm_u32(sp + 836);
    R(6) = gm_u32(sp + 840);
    R(0) = gm_u32(sp + 844);
    gm_set_u32((SID_FUNSUI + 12), R(25));
    gm_set_u32((SID_FUNSUI + 16), R(12));
    gm_set_u32((SID_FUNSUI + 20), R(11));
    gm_set_u32((SID_FUNSUI + 24), R(10));
    gm_set_u32((SID_FUNSUI + 28), R(9));
    gm_set_u32((SID_FUNSUI + 32), R(8));
    gm_set_u32((SID_FUNSUI + 36), R(7));
    gm_set_u32((SID_FUNSUI + 40), R(6));
    gm_set_u32((SID_FUNSUI + 44), R(0));
    gm_set_u32(SID_FUNSUI, R(30));
    gm_set_u32((SID_FUNSUI + 48), R(26));
    BL(0x80059E18u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 816);
    R(4) = (PB_DATA_80308A80 + 828);
    R(3) = (PB_DATA_80308A80 + 840);
    R(11) = gm_u32((PB_DATA_80308A80 + 816));
    R(10) = gm_u32((PB_DATA_80308A80 + 820));
    NV_R(27, (PB_DATA_80308A80 + 2048));
    R(9) = gm_u32((PB_DATA_80308A80 + 824));
    R(8) = gm_u32((PB_DATA_80308A80 + 828));
    R(7) = gm_u32((PB_DATA_80308A80 + 832));
    R(6) = gm_u32((PB_DATA_80308A80 + 836));
    R(5) = gm_u32((PB_DATA_80308A80 + 840));
    R(4) = gm_u32((PB_DATA_80308A80 + 844));
    R(0) = gm_u32((PB_DATA_80308A80 + 848));
    gm_set_u32(sp + 800, R(11));
    gm_set_u32(sp + 804, R(10));
    gm_set_u32(sp + 808, R(9));
    gm_set_u32(sp + 812, R(8));
    gm_set_u32(sp + 816, R(7));
    gm_set_u32(sp + 820, R(6));
    gm_set_u32(sp + 824, R(5));
    gm_set_u32(sp + 828, R(4));
    gm_set_u32(sp + 832, R(0));
    BL(0x80059E74u, hle_fn_80047350);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_KANI;
    BL(0x80059E84u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_KANI;
    NV_R(25, gm_u32(sp + 824));
    R(12) = gm_u32(sp + 828);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 832);
    R(5) = (SID_FUNSUI + 52);
    R(10) = gm_u32(sp + 812);
    R(9) = gm_u32(sp + 816);
    R(8) = gm_u32(sp + 820);
    R(7) = gm_u32(sp + 800);
    R(6) = gm_u32(sp + 804);
    R(0) = gm_u32(sp + 808);
    gm_set_u32((SID_KANI + 12), R(25));
    gm_set_u32((SID_KANI + 16), R(12));
    gm_set_u32((SID_KANI + 20), R(11));
    gm_set_u32((SID_KANI + 24), R(10));
    gm_set_u32((SID_KANI + 28), R(9));
    gm_set_u32((SID_KANI + 32), R(8));
    gm_set_u32((SID_KANI + 36), R(7));
    gm_set_u32((SID_KANI + 40), R(6));
    gm_set_u32((SID_KANI + 44), R(0));
    gm_set_u32(SID_KANI, R(30));
    gm_set_u32((SID_KANI + 48), R(26));
    BL(0x80059EE4u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 852);
    R(4) = (PB_DATA_80308A80 + 864);
    R(3) = (PB_DATA_80308A80 + 876);
    R(11) = gm_u32((PB_DATA_80308A80 + 852));
    R(10) = gm_u32((PB_DATA_80308A80 + 856));
    NV_R(27, (PB_DATA_80308A80 + 2076));
    R(9) = gm_u32((PB_DATA_80308A80 + 860));
    R(8) = gm_u32((PB_DATA_80308A80 + 864));
    R(7) = gm_u32((PB_DATA_80308A80 + 868));
    R(6) = gm_u32((PB_DATA_80308A80 + 872));
    R(5) = gm_u32((PB_DATA_80308A80 + 876));
    R(4) = gm_u32((PB_DATA_80308A80 + 880));
    R(0) = gm_u32((PB_DATA_80308A80 + 884));
    gm_set_u32(sp + 764, R(11));
    gm_set_u32(sp + 768, R(10));
    gm_set_u32(sp + 772, R(9));
    gm_set_u32(sp + 776, R(8));
    gm_set_u32(sp + 780, R(7));
    gm_set_u32(sp + 784, R(6));
    gm_set_u32(sp + 788, R(5));
    gm_set_u32(sp + 792, R(4));
    gm_set_u32(sp + 796, R(0));
    BL(0x80059F40u, hle_fn_80047360);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_CLOUD;
    BL(0x80059F50u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_CLOUD;
    NV_R(25, gm_u32(sp + 788));
    R(12) = gm_u32(sp + 792);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 796);
    R(5) = (SID_KANI + 52);
    R(10) = gm_u32(sp + 776);
    R(9) = gm_u32(sp + 780);
    R(8) = gm_u32(sp + 784);
    R(7) = gm_u32(sp + 764);
    R(6) = gm_u32(sp + 768);
    R(0) = gm_u32(sp + 772);
    gm_set_u32((SID_CLOUD + 12), R(25));
    gm_set_u32((SID_CLOUD + 16), R(12));
    gm_set_u32((SID_CLOUD + 20), R(11));
    gm_set_u32((SID_CLOUD + 24), R(10));
    gm_set_u32((SID_CLOUD + 28), R(9));
    gm_set_u32((SID_CLOUD + 32), R(8));
    gm_set_u32((SID_CLOUD + 36), R(7));
    gm_set_u32((SID_CLOUD + 40), R(6));
    gm_set_u32((SID_CLOUD + 44), R(0));
    gm_set_u32(SID_CLOUD, R(30));
    gm_set_u32((SID_CLOUD + 48), R(26));
    BL(0x80059FB0u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 888);
    R(4) = (PB_DATA_80308A80 + 900);
    R(3) = (PB_DATA_80308A80 + 912);
    R(11) = gm_u32((PB_DATA_80308A80 + 888));
    R(10) = gm_u32((PB_DATA_80308A80 + 892));
    NV_R(27, (PB_DATA_80308A80 + 2104));
    R(9) = gm_u32((PB_DATA_80308A80 + 896));
    R(8) = gm_u32((PB_DATA_80308A80 + 900));
    R(7) = gm_u32((PB_DATA_80308A80 + 904));
    R(6) = gm_u32((PB_DATA_80308A80 + 908));
    R(5) = gm_u32((PB_DATA_80308A80 + 912));
    R(4) = gm_u32((PB_DATA_80308A80 + 916));
    R(0) = gm_u32((PB_DATA_80308A80 + 920));
    gm_set_u32(sp + 728, R(11));
    gm_set_u32(sp + 732, R(10));
    gm_set_u32(sp + 736, R(9));
    gm_set_u32(sp + 740, R(8));
    gm_set_u32(sp + 744, R(7));
    gm_set_u32(sp + 748, R(6));
    gm_set_u32(sp + 752, R(5));
    gm_set_u32(sp + 756, R(4));
    gm_set_u32(sp + 760, R(0));
    BL(0x8005A00Cu, hle_fn_80047370);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_ANIMEPLAY;
    BL(0x8005A01Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_ANIMEPLAY;
    NV_R(25, gm_u32(sp + 752));
    R(12) = gm_u32(sp + 756);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 760);
    R(5) = (SID_CLOUD + 52);
    R(10) = gm_u32(sp + 740);
    R(9) = gm_u32(sp + 744);
    R(8) = gm_u32(sp + 748);
    R(7) = gm_u32(sp + 728);
    R(6) = gm_u32(sp + 732);
    R(0) = gm_u32(sp + 736);
    gm_set_u32((SID_ANIMEPLAY + 12), R(25));
    gm_set_u32((SID_ANIMEPLAY + 16), R(12));
    gm_set_u32((SID_ANIMEPLAY + 20), R(11));
    gm_set_u32((SID_ANIMEPLAY + 24), R(10));
    gm_set_u32((SID_ANIMEPLAY + 28), R(9));
    gm_set_u32((SID_ANIMEPLAY + 32), R(8));
    gm_set_u32((SID_ANIMEPLAY + 36), R(7));
    gm_set_u32((SID_ANIMEPLAY + 40), R(6));
    gm_set_u32((SID_ANIMEPLAY + 44), R(0));
    gm_set_u32(SID_ANIMEPLAY, R(30));
    gm_set_u32((SID_ANIMEPLAY + 48), R(26));
    BL(0x8005A07Cu, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 924);
    R(4) = (PB_DATA_80308A80 + 936);
    R(3) = (PB_DATA_80308A80 + 948);
    R(11) = gm_u32((PB_DATA_80308A80 + 924));
    R(10) = gm_u32((PB_DATA_80308A80 + 928));
    NV_R(27, (PB_DATA_80308A80 + 2136));
    R(9) = gm_u32((PB_DATA_80308A80 + 932));
    R(8) = gm_u32((PB_DATA_80308A80 + 936));
    R(7) = gm_u32((PB_DATA_80308A80 + 940));
    R(6) = gm_u32((PB_DATA_80308A80 + 944));
    R(5) = gm_u32((PB_DATA_80308A80 + 948));
    R(4) = gm_u32((PB_DATA_80308A80 + 952));
    R(0) = gm_u32((PB_DATA_80308A80 + 956));
    gm_set_u32(sp + 692, R(11));
    gm_set_u32(sp + 696, R(10));
    gm_set_u32(sp + 700, R(9));
    gm_set_u32(sp + 704, R(8));
    gm_set_u32(sp + 708, R(7));
    gm_set_u32(sp + 712, R(6));
    gm_set_u32(sp + 716, R(5));
    gm_set_u32(sp + 720, R(4));
    gm_set_u32(sp + 724, R(0));
    BL(0x8005A0D8u, hle_fn_80047380);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_WAITJUMP;
    BL(0x8005A0E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_WAITJUMP;
    NV_R(25, gm_u32(sp + 716));
    R(12) = gm_u32(sp + 720);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 724);
    R(5) = (SID_ANIMEPLAY + 52);
    R(10) = gm_u32(sp + 704);
    R(9) = gm_u32(sp + 708);
    R(8) = gm_u32(sp + 712);
    R(7) = gm_u32(sp + 692);
    R(6) = gm_u32(sp + 696);
    R(0) = gm_u32(sp + 700);
    gm_set_u32((SID_WAITJUMP + 12), R(25));
    gm_set_u32((SID_WAITJUMP + 16), R(12));
    gm_set_u32((SID_WAITJUMP + 20), R(11));
    gm_set_u32((SID_WAITJUMP + 24), R(10));
    gm_set_u32((SID_WAITJUMP + 28), R(9));
    gm_set_u32((SID_WAITJUMP + 32), R(8));
    gm_set_u32((SID_WAITJUMP + 36), R(7));
    gm_set_u32((SID_WAITJUMP + 40), R(6));
    gm_set_u32((SID_WAITJUMP + 44), R(0));
    gm_set_u32(SID_WAITJUMP, R(30));
    gm_set_u32((SID_WAITJUMP + 48), R(26));
    BL(0x8005A148u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 960);
    R(4) = (PB_DATA_80308A80 + 972);
    R(3) = (PB_DATA_80308A80 + 984);
    R(11) = gm_u32((PB_DATA_80308A80 + 960));
    R(10) = gm_u32((PB_DATA_80308A80 + 964));
    NV_R(27, (PB_DATA_80308A80 + 2168));
    R(9) = gm_u32((PB_DATA_80308A80 + 968));
    R(8) = gm_u32((PB_DATA_80308A80 + 972));
    R(7) = gm_u32((PB_DATA_80308A80 + 976));
    R(6) = gm_u32((PB_DATA_80308A80 + 980));
    R(5) = gm_u32((PB_DATA_80308A80 + 984));
    R(4) = gm_u32((PB_DATA_80308A80 + 988));
    R(0) = gm_u32((PB_DATA_80308A80 + 992));
    gm_set_u32(sp + 656, R(11));
    gm_set_u32(sp + 660, R(10));
    gm_set_u32(sp + 664, R(9));
    gm_set_u32(sp + 668, R(8));
    gm_set_u32(sp + 672, R(7));
    gm_set_u32(sp + 676, R(6));
    gm_set_u32(sp + 680, R(5));
    gm_set_u32(sp + 684, R(4));
    gm_set_u32(sp + 688, R(0));
    BL(0x8005A1A4u, hle_fn_8004D6F0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMONONE;
    BL(0x8005A1B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMONONE;
    NV_R(25, gm_u32(sp + 680));
    R(12) = gm_u32(sp + 684);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 688);
    R(5) = (PB_BSS_8035472C + 52);
    R(10) = gm_u32(sp + 668);
    R(9) = gm_u32(sp + 672);
    R(8) = gm_u32(sp + 676);
    R(7) = gm_u32(sp + 656);
    R(6) = gm_u32(sp + 660);
    R(0) = gm_u32(sp + 664);
    gm_set_u32((SID_DEMONONE + 12), R(25));
    gm_set_u32((SID_DEMONONE + 16), R(12));
    gm_set_u32((SID_DEMONONE + 20), R(11));
    gm_set_u32((SID_DEMONONE + 24), R(10));
    gm_set_u32((SID_DEMONONE + 28), R(9));
    gm_set_u32((SID_DEMONONE + 32), R(8));
    gm_set_u32((SID_DEMONONE + 36), R(7));
    gm_set_u32((SID_DEMONONE + 40), R(6));
    gm_set_u32((SID_DEMONONE + 44), R(0));
    gm_set_u32(SID_DEMONONE, R(30));
    gm_set_u32((SID_DEMONONE + 48), R(26));
    BL(0x8005A214u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 996);
    R(4) = (PB_DATA_80308A80 + 1008);
    R(3) = (PB_DATA_80308A80 + 1020);
    R(11) = gm_u32((PB_DATA_80308A80 + 996));
    R(10) = gm_u32((PB_DATA_80308A80 + 1000));
    NV_R(27, (PB_DATA_80308A80 + 2200));
    R(9) = gm_u32((PB_DATA_80308A80 + 1004));
    R(8) = gm_u32((PB_DATA_80308A80 + 1008));
    R(7) = gm_u32((PB_DATA_80308A80 + 1012));
    R(6) = gm_u32((PB_DATA_80308A80 + 1016));
    R(5) = gm_u32((PB_DATA_80308A80 + 1020));
    R(4) = gm_u32((PB_DATA_80308A80 + 1024));
    R(0) = gm_u32((PB_DATA_80308A80 + 1028));
    gm_set_u32(sp + 620, R(11));
    gm_set_u32(sp + 624, R(10));
    gm_set_u32(sp + 628, R(9));
    gm_set_u32(sp + 632, R(8));
    gm_set_u32(sp + 636, R(7));
    gm_set_u32(sp + 640, R(6));
    gm_set_u32(sp + 644, R(5));
    gm_set_u32(sp + 648, R(4));
    gm_set_u32(sp + 652, R(0));
    BL(0x8005A270u, hle_fn_8004D700);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOSTARTWAIT;
    BL(0x8005A280u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOSTARTWAIT;
    NV_R(25, gm_u32(sp + 644));
    R(12) = gm_u32(sp + 648);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 652);
    R(5) = (SID_DEMONONE + 52);
    R(10) = gm_u32(sp + 632);
    R(9) = gm_u32(sp + 636);
    R(8) = gm_u32(sp + 640);
    R(7) = gm_u32(sp + 620);
    R(6) = gm_u32(sp + 624);
    R(0) = gm_u32(sp + 628);
    gm_set_u32((SID_DEMOSTARTWAIT + 12), R(25));
    gm_set_u32((SID_DEMOSTARTWAIT + 16), R(12));
    gm_set_u32((SID_DEMOSTARTWAIT + 20), R(11));
    gm_set_u32((SID_DEMOSTARTWAIT + 24), R(10));
    gm_set_u32((SID_DEMOSTARTWAIT + 28), R(9));
    gm_set_u32((SID_DEMOSTARTWAIT + 32), R(8));
    gm_set_u32((SID_DEMOSTARTWAIT + 36), R(7));
    gm_set_u32((SID_DEMOSTARTWAIT + 40), R(6));
    gm_set_u32((SID_DEMOSTARTWAIT + 44), R(0));
    gm_set_u32(SID_DEMOSTARTWAIT, R(30));
    gm_set_u32((SID_DEMOSTARTWAIT + 48), R(26));
    BL(0x8005A2E0u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1032);
    R(4) = (PB_DATA_80308A80 + 1044);
    R(3) = (PB_DATA_80308A80 + 1056);
    R(11) = gm_u32((PB_DATA_80308A80 + 1032));
    R(10) = gm_u32((PB_DATA_80308A80 + 1036));
    NV_R(27, (PB_DATA_80308A80 + 2236));
    R(9) = gm_u32((PB_DATA_80308A80 + 1040));
    R(8) = gm_u32((PB_DATA_80308A80 + 1044));
    R(7) = gm_u32((PB_DATA_80308A80 + 1048));
    R(6) = gm_u32((PB_DATA_80308A80 + 1052));
    R(5) = gm_u32((PB_DATA_80308A80 + 1056));
    R(4) = gm_u32((PB_DATA_80308A80 + 1060));
    R(0) = gm_u32((PB_DATA_80308A80 + 1064));
    gm_set_u32(sp + 584, R(11));
    gm_set_u32(sp + 588, R(10));
    gm_set_u32(sp + 592, R(9));
    gm_set_u32(sp + 596, R(8));
    gm_set_u32(sp + 600, R(7));
    gm_set_u32(sp + 604, R(6));
    gm_set_u32(sp + 608, R(5));
    gm_set_u32(sp + 612, R(4));
    gm_set_u32(sp + 616, R(0));
    BL(0x8005A33Cu, hle_fn_8004D710);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOWAIT;
    BL(0x8005A34Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOWAIT;
    NV_R(25, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 616);
    R(5) = (SID_DEMOSTARTWAIT + 52);
    R(10) = gm_u32(sp + 596);
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
    gm_set_u32((SID_DEMOWAIT + 12), R(25));
    gm_set_u32((SID_DEMOWAIT + 16), R(12));
    gm_set_u32((SID_DEMOWAIT + 20), R(11));
    gm_set_u32((SID_DEMOWAIT + 24), R(10));
    gm_set_u32((SID_DEMOWAIT + 28), R(9));
    gm_set_u32((SID_DEMOWAIT + 32), R(8));
    gm_set_u32((SID_DEMOWAIT + 36), R(7));
    gm_set_u32((SID_DEMOWAIT + 40), R(6));
    gm_set_u32((SID_DEMOWAIT + 44), R(0));
    gm_set_u32(SID_DEMOWAIT, R(30));
    gm_set_u32((SID_DEMOWAIT + 48), R(26));
    BL(0x8005A3ACu, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1068);
    R(4) = (PB_DATA_80308A80 + 1080);
    R(3) = (PB_DATA_80308A80 + 1092);
    R(11) = gm_u32((PB_DATA_80308A80 + 1068));
    R(10) = gm_u32((PB_DATA_80308A80 + 1072));
    NV_R(27, (PB_DATA_80308A80 + 2268));
    R(9) = gm_u32((PB_DATA_80308A80 + 1076));
    R(8) = gm_u32((PB_DATA_80308A80 + 1080));
    R(7) = gm_u32((PB_DATA_80308A80 + 1084));
    R(6) = gm_u32((PB_DATA_80308A80 + 1088));
    R(5) = gm_u32((PB_DATA_80308A80 + 1092));
    R(4) = gm_u32((PB_DATA_80308A80 + 1096));
    R(0) = gm_u32((PB_DATA_80308A80 + 1100));
    gm_set_u32(sp + 548, R(11));
    gm_set_u32(sp + 552, R(10));
    gm_set_u32(sp + 556, R(9));
    gm_set_u32(sp + 560, R(8));
    gm_set_u32(sp + 564, R(7));
    gm_set_u32(sp + 568, R(6));
    gm_set_u32(sp + 572, R(5));
    gm_set_u32(sp + 576, R(4));
    gm_set_u32(sp + 580, R(0));
    BL(0x8005A408u, hle_fn_8004D720);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOINDOKANU;
    BL(0x8005A418u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOINDOKANU;
    NV_R(25, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 580);
    R(5) = (SID_DEMOWAIT + 52);
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
    gm_set_u32((SID_DEMOINDOKANU + 12), R(25));
    gm_set_u32((SID_DEMOINDOKANU + 16), R(12));
    gm_set_u32((SID_DEMOINDOKANU + 20), R(11));
    gm_set_u32((SID_DEMOINDOKANU + 24), R(10));
    gm_set_u32((SID_DEMOINDOKANU + 28), R(9));
    gm_set_u32((SID_DEMOINDOKANU + 32), R(8));
    gm_set_u32((SID_DEMOINDOKANU + 36), R(7));
    gm_set_u32((SID_DEMOINDOKANU + 40), R(6));
    gm_set_u32((SID_DEMOINDOKANU + 44), R(0));
    gm_set_u32(SID_DEMOINDOKANU, R(30));
    gm_set_u32((SID_DEMOINDOKANU + 48), R(26));
    BL(0x8005A478u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1104);
    R(4) = (PB_DATA_80308A80 + 1116);
    R(3) = (PB_DATA_80308A80 + 1128);
    R(11) = gm_u32((PB_DATA_80308A80 + 1104));
    R(10) = gm_u32((PB_DATA_80308A80 + 1108));
    NV_R(27, (PB_DATA_80308A80 + 2304));
    R(9) = gm_u32((PB_DATA_80308A80 + 1112));
    R(8) = gm_u32((PB_DATA_80308A80 + 1116));
    R(7) = gm_u32((PB_DATA_80308A80 + 1120));
    R(6) = gm_u32((PB_DATA_80308A80 + 1124));
    R(5) = gm_u32((PB_DATA_80308A80 + 1128));
    R(4) = gm_u32((PB_DATA_80308A80 + 1132));
    R(0) = gm_u32((PB_DATA_80308A80 + 1136));
    gm_set_u32(sp + 512, R(11));
    gm_set_u32(sp + 516, R(10));
    gm_set_u32(sp + 520, R(9));
    gm_set_u32(sp + 524, R(8));
    gm_set_u32(sp + 528, R(7));
    gm_set_u32(sp + 532, R(6));
    gm_set_u32(sp + 536, R(5));
    gm_set_u32(sp + 540, R(4));
    gm_set_u32(sp + 544, R(0));
    BL(0x8005A4D4u, hle_fn_8004D730);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOINDOKAND;
    BL(0x8005A4E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOINDOKAND;
    NV_R(25, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 544);
    R(5) = (SID_DEMOINDOKANU + 52);
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
    gm_set_u32((SID_DEMOINDOKAND + 12), R(25));
    gm_set_u32((SID_DEMOINDOKAND + 16), R(12));
    gm_set_u32((SID_DEMOINDOKAND + 20), R(11));
    gm_set_u32((SID_DEMOINDOKAND + 24), R(10));
    gm_set_u32((SID_DEMOINDOKAND + 28), R(9));
    gm_set_u32((SID_DEMOINDOKAND + 32), R(8));
    gm_set_u32((SID_DEMOINDOKAND + 36), R(7));
    gm_set_u32((SID_DEMOINDOKAND + 40), R(6));
    gm_set_u32((SID_DEMOINDOKAND + 44), R(0));
    gm_set_u32(SID_DEMOINDOKAND, R(30));
    gm_set_u32((SID_DEMOINDOKAND + 48), R(26));
    BL(0x8005A544u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1140);
    R(4) = (PB_DATA_80308A80 + 1152);
    R(3) = (PB_DATA_80308A80 + 1164);
    R(11) = gm_u32((PB_DATA_80308A80 + 1140));
    R(10) = gm_u32((PB_DATA_80308A80 + 1144));
    NV_R(27, (PB_DATA_80308A80 + 2340));
    R(9) = gm_u32((PB_DATA_80308A80 + 1148));
    R(8) = gm_u32((PB_DATA_80308A80 + 1152));
    R(7) = gm_u32((PB_DATA_80308A80 + 1156));
    R(6) = gm_u32((PB_DATA_80308A80 + 1160));
    R(5) = gm_u32((PB_DATA_80308A80 + 1164));
    R(4) = gm_u32((PB_DATA_80308A80 + 1168));
    R(0) = gm_u32((PB_DATA_80308A80 + 1172));
    gm_set_u32(sp + 476, R(11));
    gm_set_u32(sp + 480, R(10));
    gm_set_u32(sp + 484, R(9));
    gm_set_u32(sp + 488, R(8));
    gm_set_u32(sp + 492, R(7));
    gm_set_u32(sp + 496, R(6));
    gm_set_u32(sp + 500, R(5));
    gm_set_u32(sp + 504, R(4));
    gm_set_u32(sp + 508, R(0));
    BL(0x8005A5A0u, hle_fn_8004D740);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOINDOKANR;
    BL(0x8005A5B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOINDOKANR;
    NV_R(25, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 508);
    R(5) = (SID_DEMOINDOKAND + 52);
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32((SID_DEMOINDOKANR + 12), R(25));
    gm_set_u32((SID_DEMOINDOKANR + 16), R(12));
    gm_set_u32((SID_DEMOINDOKANR + 20), R(11));
    gm_set_u32((SID_DEMOINDOKANR + 24), R(10));
    gm_set_u32((SID_DEMOINDOKANR + 28), R(9));
    gm_set_u32((SID_DEMOINDOKANR + 32), R(8));
    gm_set_u32((SID_DEMOINDOKANR + 36), R(7));
    gm_set_u32((SID_DEMOINDOKANR + 40), R(6));
    gm_set_u32((SID_DEMOINDOKANR + 44), R(0));
    gm_set_u32(SID_DEMOINDOKANR, R(30));
    gm_set_u32((SID_DEMOINDOKANR + 48), R(26));
    BL(0x8005A610u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1176);
    R(4) = (PB_DATA_80308A80 + 1188);
    R(3) = (PB_DATA_80308A80 + 1200);
    R(11) = gm_u32((PB_DATA_80308A80 + 1176));
    R(10) = gm_u32((PB_DATA_80308A80 + 1180));
    NV_R(27, (PB_DATA_80308A80 + 2376));
    R(9) = gm_u32((PB_DATA_80308A80 + 1184));
    R(8) = gm_u32((PB_DATA_80308A80 + 1188));
    R(7) = gm_u32((PB_DATA_80308A80 + 1192));
    R(6) = gm_u32((PB_DATA_80308A80 + 1196));
    R(5) = gm_u32((PB_DATA_80308A80 + 1200));
    R(4) = gm_u32((PB_DATA_80308A80 + 1204));
    R(0) = gm_u32((PB_DATA_80308A80 + 1208));
    gm_set_u32(sp + 440, R(11));
    gm_set_u32(sp + 444, R(10));
    gm_set_u32(sp + 448, R(9));
    gm_set_u32(sp + 452, R(8));
    gm_set_u32(sp + 456, R(7));
    gm_set_u32(sp + 460, R(6));
    gm_set_u32(sp + 464, R(5));
    gm_set_u32(sp + 468, R(4));
    gm_set_u32(sp + 472, R(0));
    BL(0x8005A66Cu, hle_fn_8004D750);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOINDOKANL;
    BL(0x8005A67Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOINDOKANL;
    NV_R(25, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 472);
    R(5) = (SID_DEMOINDOKANR + 52);
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32((SID_DEMOINDOKANL + 12), R(25));
    gm_set_u32((SID_DEMOINDOKANL + 16), R(12));
    gm_set_u32((SID_DEMOINDOKANL + 20), R(11));
    gm_set_u32((SID_DEMOINDOKANL + 24), R(10));
    gm_set_u32((SID_DEMOINDOKANL + 28), R(9));
    gm_set_u32((SID_DEMOINDOKANL + 32), R(8));
    gm_set_u32((SID_DEMOINDOKANL + 36), R(7));
    gm_set_u32((SID_DEMOINDOKANL + 40), R(6));
    gm_set_u32((SID_DEMOINDOKANL + 44), R(0));
    gm_set_u32(SID_DEMOINDOKANL, R(30));
    gm_set_u32((SID_DEMOINDOKANL + 48), R(26));
    BL(0x8005A6DCu, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1212);
    R(4) = (PB_DATA_80308A80 + 1224);
    R(3) = (PB_DATA_80308A80 + 1236);
    R(11) = gm_u32((PB_DATA_80308A80 + 1212));
    R(10) = gm_u32((PB_DATA_80308A80 + 1216));
    NV_R(27, (PB_DATA_80308A80 + 2412));
    R(9) = gm_u32((PB_DATA_80308A80 + 1220));
    R(8) = gm_u32((PB_DATA_80308A80 + 1224));
    R(7) = gm_u32((PB_DATA_80308A80 + 1228));
    R(6) = gm_u32((PB_DATA_80308A80 + 1232));
    R(5) = gm_u32((PB_DATA_80308A80 + 1236));
    R(4) = gm_u32((PB_DATA_80308A80 + 1240));
    R(0) = gm_u32((PB_DATA_80308A80 + 1244));
    gm_set_u32(sp + 404, R(11));
    gm_set_u32(sp + 408, R(10));
    gm_set_u32(sp + 412, R(9));
    gm_set_u32(sp + 416, R(8));
    gm_set_u32(sp + 420, R(7));
    gm_set_u32(sp + 424, R(6));
    gm_set_u32(sp + 428, R(5));
    gm_set_u32(sp + 432, R(4));
    gm_set_u32(sp + 436, R(0));
    BL(0x8005A738u, hle_fn_8004D760);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOOUTDOKANU;
    BL(0x8005A748u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOOUTDOKANU;
    NV_R(25, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 436);
    R(5) = (SID_DEMOINDOKANL + 52);
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32((SID_DEMOOUTDOKANU + 12), R(25));
    gm_set_u32((SID_DEMOOUTDOKANU + 16), R(12));
    gm_set_u32((SID_DEMOOUTDOKANU + 20), R(11));
    gm_set_u32((SID_DEMOOUTDOKANU + 24), R(10));
    gm_set_u32((SID_DEMOOUTDOKANU + 28), R(9));
    gm_set_u32((SID_DEMOOUTDOKANU + 32), R(8));
    gm_set_u32((SID_DEMOOUTDOKANU + 36), R(7));
    gm_set_u32((SID_DEMOOUTDOKANU + 40), R(6));
    gm_set_u32((SID_DEMOOUTDOKANU + 44), R(0));
    gm_set_u32(SID_DEMOOUTDOKANU, R(30));
    gm_set_u32((SID_DEMOOUTDOKANU + 48), R(26));
    BL(0x8005A7A8u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1248);
    R(4) = (PB_DATA_80308A80 + 1260);
    R(3) = (PB_DATA_80308A80 + 1272);
    R(11) = gm_u32((PB_DATA_80308A80 + 1248));
    R(10) = gm_u32((PB_DATA_80308A80 + 1252));
    NV_R(27, (PB_DATA_80308A80 + 2448));
    R(9) = gm_u32((PB_DATA_80308A80 + 1256));
    R(8) = gm_u32((PB_DATA_80308A80 + 1260));
    R(7) = gm_u32((PB_DATA_80308A80 + 1264));
    R(6) = gm_u32((PB_DATA_80308A80 + 1268));
    R(5) = gm_u32((PB_DATA_80308A80 + 1272));
    R(4) = gm_u32((PB_DATA_80308A80 + 1276));
    R(0) = gm_u32((PB_DATA_80308A80 + 1280));
    gm_set_u32(sp + 368, R(11));
    gm_set_u32(sp + 372, R(10));
    gm_set_u32(sp + 376, R(9));
    gm_set_u32(sp + 380, R(8));
    gm_set_u32(sp + 384, R(7));
    gm_set_u32(sp + 388, R(6));
    gm_set_u32(sp + 392, R(5));
    gm_set_u32(sp + 396, R(4));
    gm_set_u32(sp + 400, R(0));
    BL(0x8005A804u, hle_fn_8004D770);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOOUTDOKAND;
    BL(0x8005A814u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOOUTDOKAND;
    NV_R(25, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 400);
    R(5) = (SID_DEMOOUTDOKANU + 52);
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32((SID_DEMOOUTDOKAND + 12), R(25));
    gm_set_u32((SID_DEMOOUTDOKAND + 16), R(12));
    gm_set_u32((SID_DEMOOUTDOKAND + 20), R(11));
    gm_set_u32((SID_DEMOOUTDOKAND + 24), R(10));
    gm_set_u32((SID_DEMOOUTDOKAND + 28), R(9));
    gm_set_u32((SID_DEMOOUTDOKAND + 32), R(8));
    gm_set_u32((SID_DEMOOUTDOKAND + 36), R(7));
    gm_set_u32((SID_DEMOOUTDOKAND + 40), R(6));
    gm_set_u32((SID_DEMOOUTDOKAND + 44), R(0));
    gm_set_u32(SID_DEMOOUTDOKAND, R(30));
    gm_set_u32((SID_DEMOOUTDOKAND + 48), R(26));
    BL(0x8005A874u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1284);
    R(4) = (PB_DATA_80308A80 + 1296);
    R(3) = (PB_DATA_80308A80 + 1308);
    R(11) = gm_u32((PB_DATA_80308A80 + 1284));
    R(10) = gm_u32((PB_DATA_80308A80 + 1288));
    NV_R(27, (PB_DATA_80308A80 + 2484));
    R(9) = gm_u32((PB_DATA_80308A80 + 1292));
    R(8) = gm_u32((PB_DATA_80308A80 + 1296));
    R(7) = gm_u32((PB_DATA_80308A80 + 1300));
    R(6) = gm_u32((PB_DATA_80308A80 + 1304));
    R(5) = gm_u32((PB_DATA_80308A80 + 1308));
    R(4) = gm_u32((PB_DATA_80308A80 + 1312));
    R(0) = gm_u32((PB_DATA_80308A80 + 1316));
    gm_set_u32(sp + 332, R(11));
    gm_set_u32(sp + 336, R(10));
    gm_set_u32(sp + 340, R(9));
    gm_set_u32(sp + 344, R(8));
    gm_set_u32(sp + 348, R(7));
    gm_set_u32(sp + 352, R(6));
    gm_set_u32(sp + 356, R(5));
    gm_set_u32(sp + 360, R(4));
    gm_set_u32(sp + 364, R(0));
    BL(0x8005A8D0u, hle_fn_8004D780);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOOUTDOKANR;
    BL(0x8005A8E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOOUTDOKANR;
    NV_R(25, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 364);
    R(5) = (SID_DEMOOUTDOKAND + 52);
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32((SID_DEMOOUTDOKANR + 12), R(25));
    gm_set_u32((SID_DEMOOUTDOKANR + 16), R(12));
    gm_set_u32((SID_DEMOOUTDOKANR + 20), R(11));
    gm_set_u32((SID_DEMOOUTDOKANR + 24), R(10));
    gm_set_u32((SID_DEMOOUTDOKANR + 28), R(9));
    gm_set_u32((SID_DEMOOUTDOKANR + 32), R(8));
    gm_set_u32((SID_DEMOOUTDOKANR + 36), R(7));
    gm_set_u32((SID_DEMOOUTDOKANR + 40), R(6));
    gm_set_u32((SID_DEMOOUTDOKANR + 44), R(0));
    gm_set_u32(SID_DEMOOUTDOKANR, R(30));
    gm_set_u32((SID_DEMOOUTDOKANR + 48), R(26));
    BL(0x8005A940u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1320);
    R(4) = (PB_DATA_80308A80 + 1332);
    R(3) = (PB_DATA_80308A80 + 1344);
    R(11) = gm_u32((PB_DATA_80308A80 + 1320));
    R(10) = gm_u32((PB_DATA_80308A80 + 1324));
    NV_R(27, (PB_DATA_80308A80 + 2520));
    R(9) = gm_u32((PB_DATA_80308A80 + 1328));
    R(8) = gm_u32((PB_DATA_80308A80 + 1332));
    R(7) = gm_u32((PB_DATA_80308A80 + 1336));
    R(6) = gm_u32((PB_DATA_80308A80 + 1340));
    R(5) = gm_u32((PB_DATA_80308A80 + 1344));
    R(4) = gm_u32((PB_DATA_80308A80 + 1348));
    R(0) = gm_u32((PB_DATA_80308A80 + 1352));
    gm_set_u32(sp + 296, R(11));
    gm_set_u32(sp + 300, R(10));
    gm_set_u32(sp + 304, R(9));
    gm_set_u32(sp + 308, R(8));
    gm_set_u32(sp + 312, R(7));
    gm_set_u32(sp + 316, R(6));
    gm_set_u32(sp + 320, R(5));
    gm_set_u32(sp + 324, R(4));
    gm_set_u32(sp + 328, R(0));
    BL(0x8005A99Cu, hle_fn_8004D790);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOOUTDOKANL;
    BL(0x8005A9ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOOUTDOKANL;
    NV_R(25, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 328);
    R(5) = (SID_DEMOOUTDOKANR + 52);
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32((SID_DEMOOUTDOKANL + 12), R(25));
    gm_set_u32((SID_DEMOOUTDOKANL + 16), R(12));
    gm_set_u32((SID_DEMOOUTDOKANL + 20), R(11));
    gm_set_u32((SID_DEMOOUTDOKANL + 24), R(10));
    gm_set_u32((SID_DEMOOUTDOKANL + 28), R(9));
    gm_set_u32((SID_DEMOOUTDOKANL + 32), R(8));
    gm_set_u32((SID_DEMOOUTDOKANL + 36), R(7));
    gm_set_u32((SID_DEMOOUTDOKANL + 40), R(6));
    gm_set_u32((SID_DEMOOUTDOKANL + 44), R(0));
    gm_set_u32(SID_DEMOOUTDOKANL, R(30));
    gm_set_u32((SID_DEMOOUTDOKANL + 48), R(26));
    BL(0x8005AA0Cu, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1356);
    R(4) = (PB_DATA_80308A80 + 1368);
    R(3) = (PB_DATA_80308A80 + 1380);
    R(11) = gm_u32((PB_DATA_80308A80 + 1356));
    R(10) = gm_u32((PB_DATA_80308A80 + 1360));
    NV_R(27, (PB_DATA_80308A80 + 2556));
    R(9) = gm_u32((PB_DATA_80308A80 + 1364));
    R(8) = gm_u32((PB_DATA_80308A80 + 1368));
    R(7) = gm_u32((PB_DATA_80308A80 + 1372));
    R(6) = gm_u32((PB_DATA_80308A80 + 1376));
    R(5) = gm_u32((PB_DATA_80308A80 + 1380));
    R(4) = gm_u32((PB_DATA_80308A80 + 1384));
    R(0) = gm_u32((PB_DATA_80308A80 + 1388));
    gm_set_u32(sp + 260, R(11));
    gm_set_u32(sp + 264, R(10));
    gm_set_u32(sp + 268, R(9));
    gm_set_u32(sp + 272, R(8));
    gm_set_u32(sp + 276, R(7));
    gm_set_u32(sp + 280, R(6));
    gm_set_u32(sp + 284, R(5));
    gm_set_u32(sp + 288, R(4));
    gm_set_u32(sp + 292, R(0));
    BL(0x8005AA68u, hle_fn_8004D7A0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOOUTDOKANROLL;
    BL(0x8005AA78u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOOUTDOKANROLL;
    NV_R(25, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 292);
    R(5) = (SID_DEMOOUTDOKANL + 52);
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32((SID_DEMOOUTDOKANROLL + 12), R(25));
    gm_set_u32((SID_DEMOOUTDOKANROLL + 16), R(12));
    gm_set_u32((SID_DEMOOUTDOKANROLL + 20), R(11));
    gm_set_u32((SID_DEMOOUTDOKANROLL + 24), R(10));
    gm_set_u32((SID_DEMOOUTDOKANROLL + 28), R(9));
    gm_set_u32((SID_DEMOOUTDOKANROLL + 32), R(8));
    gm_set_u32((SID_DEMOOUTDOKANROLL + 36), R(7));
    gm_set_u32((SID_DEMOOUTDOKANROLL + 40), R(6));
    gm_set_u32((SID_DEMOOUTDOKANROLL + 44), R(0));
    gm_set_u32(SID_DEMOOUTDOKANROLL, R(30));
    gm_set_u32((SID_DEMOOUTDOKANROLL + 48), R(26));
    BL(0x8005AAD8u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1392);
    R(4) = (PB_DATA_80308A80 + 1404);
    R(3) = (PB_DATA_80308A80 + 1416);
    R(11) = gm_u32((PB_DATA_80308A80 + 1392));
    R(10) = gm_u32((PB_DATA_80308A80 + 1396));
    NV_R(27, (PB_DATA_80308A80 + 2596));
    R(9) = gm_u32((PB_DATA_80308A80 + 1400));
    R(8) = gm_u32((PB_DATA_80308A80 + 1404));
    R(7) = gm_u32((PB_DATA_80308A80 + 1408));
    R(6) = gm_u32((PB_DATA_80308A80 + 1412));
    R(5) = gm_u32((PB_DATA_80308A80 + 1416));
    R(4) = gm_u32((PB_DATA_80308A80 + 1420));
    R(0) = gm_u32((PB_DATA_80308A80 + 1424));
    gm_set_u32(sp + 224, R(11));
    gm_set_u32(sp + 228, R(10));
    gm_set_u32(sp + 232, R(9));
    gm_set_u32(sp + 236, R(8));
    gm_set_u32(sp + 240, R(7));
    gm_set_u32(sp + 244, R(6));
    gm_set_u32(sp + 248, R(5));
    gm_set_u32(sp + 252, R(4));
    gm_set_u32(sp + 256, R(0));
    BL(0x8005AB34u, hle_fn_8004D7B0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOINWATERTANK;
    BL(0x8005AB44u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOINWATERTANK;
    NV_R(25, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 256);
    R(5) = (SID_DEMOOUTDOKANROLL + 52);
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32((SID_DEMOINWATERTANK + 12), R(25));
    gm_set_u32((SID_DEMOINWATERTANK + 16), R(12));
    gm_set_u32((SID_DEMOINWATERTANK + 20), R(11));
    gm_set_u32((SID_DEMOINWATERTANK + 24), R(10));
    gm_set_u32((SID_DEMOINWATERTANK + 28), R(9));
    gm_set_u32((SID_DEMOINWATERTANK + 32), R(8));
    gm_set_u32((SID_DEMOINWATERTANK + 36), R(7));
    gm_set_u32((SID_DEMOINWATERTANK + 40), R(6));
    gm_set_u32((SID_DEMOINWATERTANK + 44), R(0));
    gm_set_u32(SID_DEMOINWATERTANK, R(30));
    gm_set_u32((SID_DEMOINWATERTANK + 48), R(26));
    BL(0x8005ABA4u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1428);
    R(4) = (PB_DATA_80308A80 + 1440);
    R(3) = (PB_DATA_80308A80 + 1452);
    R(11) = gm_u32((PB_DATA_80308A80 + 1428));
    R(10) = gm_u32((PB_DATA_80308A80 + 1432));
    NV_R(27, (PB_DATA_80308A80 + 2632));
    R(9) = gm_u32((PB_DATA_80308A80 + 1436));
    R(8) = gm_u32((PB_DATA_80308A80 + 1440));
    R(7) = gm_u32((PB_DATA_80308A80 + 1444));
    R(6) = gm_u32((PB_DATA_80308A80 + 1448));
    R(5) = gm_u32((PB_DATA_80308A80 + 1452));
    R(4) = gm_u32((PB_DATA_80308A80 + 1456));
    R(0) = gm_u32((PB_DATA_80308A80 + 1460));
    gm_set_u32(sp + 188, R(11));
    gm_set_u32(sp + 192, R(10));
    gm_set_u32(sp + 196, R(9));
    gm_set_u32(sp + 200, R(8));
    gm_set_u32(sp + 204, R(7));
    gm_set_u32(sp + 208, R(6));
    gm_set_u32(sp + 212, R(5));
    gm_set_u32(sp + 216, R(4));
    gm_set_u32(sp + 220, R(0));
    BL(0x8005AC00u, hle_fn_8004D7C0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOOUTWATERTANK;
    BL(0x8005AC10u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOOUTWATERTANK;
    NV_R(25, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 220);
    R(5) = (SID_DEMOINWATERTANK + 52);
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32((SID_DEMOOUTWATERTANK + 12), R(25));
    gm_set_u32((SID_DEMOOUTWATERTANK + 16), R(12));
    gm_set_u32((SID_DEMOOUTWATERTANK + 20), R(11));
    gm_set_u32((SID_DEMOOUTWATERTANK + 24), R(10));
    gm_set_u32((SID_DEMOOUTWATERTANK + 28), R(9));
    gm_set_u32((SID_DEMOOUTWATERTANK + 32), R(8));
    gm_set_u32((SID_DEMOOUTWATERTANK + 36), R(7));
    gm_set_u32((SID_DEMOOUTWATERTANK + 40), R(6));
    gm_set_u32((SID_DEMOOUTWATERTANK + 44), R(0));
    gm_set_u32(SID_DEMOOUTWATERTANK, R(30));
    gm_set_u32((SID_DEMOOUTWATERTANK + 48), R(26));
    BL(0x8005AC70u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1464);
    R(4) = (PB_DATA_80308A80 + 1476);
    R(3) = (PB_DATA_80308A80 + 1488);
    R(11) = gm_u32((PB_DATA_80308A80 + 1464));
    R(10) = gm_u32((PB_DATA_80308A80 + 1468));
    NV_R(27, (PB_DATA_80308A80 + 2672));
    R(9) = gm_u32((PB_DATA_80308A80 + 1472));
    R(8) = gm_u32((PB_DATA_80308A80 + 1476));
    R(7) = gm_u32((PB_DATA_80308A80 + 1480));
    R(6) = gm_u32((PB_DATA_80308A80 + 1484));
    R(5) = gm_u32((PB_DATA_80308A80 + 1488));
    R(4) = gm_u32((PB_DATA_80308A80 + 1492));
    R(0) = gm_u32((PB_DATA_80308A80 + 1496));
    gm_set_u32(sp + 152, R(11));
    gm_set_u32(sp + 156, R(10));
    gm_set_u32(sp + 160, R(9));
    gm_set_u32(sp + 164, R(8));
    gm_set_u32(sp + 168, R(7));
    gm_set_u32(sp + 172, R(6));
    gm_set_u32(sp + 176, R(5));
    gm_set_u32(sp + 180, R(4));
    gm_set_u32(sp + 184, R(0));
    BL(0x8005ACCCu, hle_fn_8004D7D0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMORAILDOKAN;
    BL(0x8005ACDCu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMORAILDOKAN;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 184);
    R(5) = (SID_DEMOOUTWATERTANK + 52);
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32((SID_DEMOOUTWATERTANK + 76), R(25));
    gm_set_u32((SID_DEMOOUTWATERTANK + 80), R(12));
    gm_set_u32((SID_DEMOOUTWATERTANK + 84), R(11));
    gm_set_u32((SID_DEMOOUTWATERTANK + 88), R(10));
    gm_set_u32((SID_DEMOOUTWATERTANK + 92), R(9));
    gm_set_u32((SID_DEMOOUTWATERTANK + 96), R(8));
    gm_set_u32((SID_DEMOOUTWATERTANK + 100), R(7));
    gm_set_u32((SID_DEMOOUTWATERTANK + 104), R(6));
    gm_set_u32((SID_DEMOOUTWATERTANK + 108), R(0));
    gm_set_u32(SID_DEMORAILDOKAN, R(30));
    gm_set_u32((SID_DEMOOUTWATERTANK + 112), R(26));
    BL(0x8005AD3Cu, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1500);
    R(4) = (PB_DATA_80308A80 + 1512);
    R(3) = (PB_DATA_80308A80 + 1524);
    R(11) = gm_u32((PB_DATA_80308A80 + 1500));
    R(10) = gm_u32((PB_DATA_80308A80 + 1504));
    NV_R(27, (PB_DATA_80308A80 + 2708));
    R(9) = gm_u32((PB_DATA_80308A80 + 1508));
    R(8) = gm_u32((PB_DATA_80308A80 + 1512));
    R(7) = gm_u32((PB_DATA_80308A80 + 1516));
    R(6) = gm_u32((PB_DATA_80308A80 + 1520));
    R(5) = gm_u32((PB_DATA_80308A80 + 1524));
    R(4) = gm_u32((PB_DATA_80308A80 + 1528));
    R(0) = gm_u32((PB_DATA_80308A80 + 1532));
    gm_set_u32(sp + 116, R(11));
    gm_set_u32(sp + 120, R(10));
    gm_set_u32(sp + 124, R(9));
    gm_set_u32(sp + 128, R(8));
    gm_set_u32(sp + 132, R(7));
    gm_set_u32(sp + 136, R(6));
    gm_set_u32(sp + 140, R(5));
    gm_set_u32(sp + 144, R(4));
    gm_set_u32(sp + 148, R(0));
    BL(0x8005AD98u, hle_fn_8004D7E0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMODOWN;
    BL(0x8005ADA8u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMODOWN;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 148);
    R(5) = (SID_DEMOOUTWATERTANK + 116);
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32((SID_DEMODOWN + 12), R(25));
    gm_set_u32((SID_DEMODOWN + 16), R(12));
    gm_set_u32((SID_DEMODOWN + 20), R(11));
    gm_set_u32((SID_DEMODOWN + 24), R(10));
    gm_set_u32((SID_DEMODOWN + 28), R(9));
    gm_set_u32((SID_DEMODOWN + 32), R(8));
    gm_set_u32((SID_DEMODOWN + 36), R(7));
    gm_set_u32((SID_DEMODOWN + 40), R(6));
    gm_set_u32((SID_DEMODOWN + 44), R(0));
    gm_set_u32(SID_DEMODOWN, R(30));
    gm_set_u32((SID_DEMODOWN + 48), R(26));
    BL(0x8005AE08u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1536);
    R(4) = (PB_DATA_80308A80 + 1548);
    R(3) = (PB_DATA_80308A80 + 1560);
    R(11) = gm_u32((PB_DATA_80308A80 + 1536));
    R(10) = gm_u32((PB_DATA_80308A80 + 1540));
    NV_R(27, (PB_DATA_80308A80 + 2740));
    R(9) = gm_u32((PB_DATA_80308A80 + 1544));
    R(8) = gm_u32((PB_DATA_80308A80 + 1548));
    R(7) = gm_u32((PB_DATA_80308A80 + 1552));
    R(6) = gm_u32((PB_DATA_80308A80 + 1556));
    R(5) = gm_u32((PB_DATA_80308A80 + 1560));
    R(4) = gm_u32((PB_DATA_80308A80 + 1564));
    R(0) = gm_u32((PB_DATA_80308A80 + 1568));
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x8005AE64u, hle_fn_8004D7F0);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = SID_DEMONEXTGOTOBLOCK;
    BL(0x8005AE74u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMONEXTGOTOBLOCK;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 112);
    R(5) = (SID_DEMODOWN + 52);
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32((SID_DEMONEXTGOTOBLOCK + 12), R(26));
    gm_set_u32((SID_DEMONEXTGOTOBLOCK + 16), R(12));
    gm_set_u32((SID_DEMONEXTGOTOBLOCK + 20), R(11));
    gm_set_u32((SID_DEMONEXTGOTOBLOCK + 24), R(10));
    gm_set_u32((SID_DEMONEXTGOTOBLOCK + 28), R(9));
    gm_set_u32((SID_DEMONEXTGOTOBLOCK + 32), R(8));
    gm_set_u32((SID_DEMONEXTGOTOBLOCK + 36), R(7));
    gm_set_u32((SID_DEMONEXTGOTOBLOCK + 40), R(6));
    gm_set_u32((SID_DEMONEXTGOTOBLOCK + 44), R(0));
    gm_set_u32(SID_DEMONEXTGOTOBLOCK, R(30));
    gm_set_u32((SID_DEMONEXTGOTOBLOCK + 48), R(25));
    BL(0x8005AED4u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1572);
    R(4) = (PB_DATA_80308A80 + 1584);
    R(3) = (PB_DATA_80308A80 + 1596);
    R(11) = gm_u32((PB_DATA_80308A80 + 1572));
    R(10) = gm_u32((PB_DATA_80308A80 + 1576));
    NV_R(27, (PB_DATA_80308A80 + 2780));
    R(9) = gm_u32((PB_DATA_80308A80 + 1580));
    R(8) = gm_u32((PB_DATA_80308A80 + 1584));
    R(7) = gm_u32((PB_DATA_80308A80 + 1588));
    R(6) = gm_u32((PB_DATA_80308A80 + 1592));
    R(5) = gm_u32((PB_DATA_80308A80 + 1596));
    R(4) = gm_u32((PB_DATA_80308A80 + 1600));
    R(0) = gm_u32((PB_DATA_80308A80 + 1604));
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x8005AF30u, hle_fn_8004D800);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOGOAL;
    BL(0x8005AF40u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOGOAL;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 76);
    R(5) = (SID_DEMONEXTGOTOBLOCK + 52);
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32((SID_DEMOGOAL + 12), R(27));
    gm_set_u32((SID_DEMOGOAL + 16), R(12));
    gm_set_u32((SID_DEMOGOAL + 20), R(11));
    gm_set_u32((SID_DEMOGOAL + 24), R(10));
    gm_set_u32((SID_DEMOGOAL + 28), R(9));
    gm_set_u32((SID_DEMOGOAL + 32), R(8));
    gm_set_u32((SID_DEMOGOAL + 36), R(7));
    gm_set_u32((SID_DEMOGOAL + 40), R(6));
    gm_set_u32((SID_DEMOGOAL + 44), R(0));
    gm_set_u32(SID_DEMOGOAL, R(30));
    gm_set_u32((SID_DEMOGOAL + 48), R(26));
    BL(0x8005AFA0u, __register_global_object_802DC780);
    R(5) = (PB_DATA_80308A80 + 1608);
    R(4) = (PB_DATA_80308A80 + 1620);
    R(3) = (PB_DATA_80308A80 + 1632);
    R(11) = gm_u32((PB_DATA_80308A80 + 1608));
    R(10) = gm_u32((PB_DATA_80308A80 + 1612));
    NV_R(27, (PB_DATA_80308A80 + 2816));
    R(9) = gm_u32((PB_DATA_80308A80 + 1616));
    R(8) = gm_u32((PB_DATA_80308A80 + 1620));
    R(7) = gm_u32((PB_DATA_80308A80 + 1624));
    R(6) = gm_u32((PB_DATA_80308A80 + 1628));
    R(5) = gm_u32((PB_DATA_80308A80 + 1632));
    R(4) = gm_u32((PB_DATA_80308A80 + 1636));
    R(0) = gm_u32((PB_DATA_80308A80 + 1640));
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x8005AFFCu, hle_fn_8004D810);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = SID_DEMOCONTROL;
    BL(0x8005B00Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DEMOCONTROL;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = FN_8005B0F0;
    R(11) = gm_u32(sp + 40);
    R(5) = (SID_DEMOGOAL + 52);
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32((SID_DEMOCONTROL + 12), R(27));
    gm_set_u32((SID_DEMOCONTROL + 16), R(12));
    gm_set_u32((SID_DEMOCONTROL + 20), R(11));
    gm_set_u32((SID_DEMOCONTROL + 24), R(10));
    gm_set_u32((SID_DEMOCONTROL + 28), R(9));
    gm_set_u32((SID_DEMOCONTROL + 32), R(8));
    gm_set_u32((SID_DEMOCONTROL + 36), R(7));
    gm_set_u32((SID_DEMOCONTROL + 40), R(6));
    gm_set_u32((SID_DEMOCONTROL + 44), R(0));
    gm_set_u32(SID_DEMOCONTROL, R(30));
    gm_set_u32((SID_DEMOCONTROL + 48), R(29));
    BL(0x8005B06Cu, __register_global_object_802DC780);
    R(11) = sp + 1376;
}


/* ================================================================== the entry points
   The memory a call may change, for RT_GM_VERIFY: the player object (a dAcPy_c is 0x2D08 bytes);
   the functions of other classes (the sound object's templates ...) their object's first bytes. Calls
   that play sounds / effects / quakes or run another state's methods change more than that: there
   RT_GM_VERIFY's double run checks the registers only, and the strict A/B is the test. */
#define SELF GM_ARG(0)
#define A(i) GM_ARG(i)
#define PL_SIZE 0x2D08
#define PB_MEM SELF, PL_SIZE
#define PB_OBJ_RANGE 0x200
static void pb_selftest(GM_CTX, gptr self);   /* (RT_GM_SELFTEST=plbase: from daPlBase_c::execute) */
static void pb_test_queries(GM_CTX, gptr self);   /* (RT_TEST_PLBASE=<frames>: from daPlBase_c::execute) */
GM_HLE_INT (fn_800460D0, PB_MEM) { pb_ctor(GM_PASS); }
GM_HLE_INT (fn_80046410, A(0), PB_OBJ_RANGE) { pb_effect_dtor(GM_PASS); }
GM_HLE_INT (fn_800464F0, A(0), PB_OBJ_RANGE) { pb_sndObj_dtor_a(GM_PASS); }
GM_HLE_INT (fn_80046570, A(0), PB_OBJ_RANGE) { pb_sndObj_dtor_b(GM_PASS); }
GM_HLE_INT (fn_800465F0, A(0), PB_OBJ_RANGE) { pb_sndObj_dtor_c(GM_PASS); }
GM_HLE_INT (fn_80046670, A(0), PB_OBJ_RANGE) { pb_empty_dtor_a(GM_PASS); }
GM_HLE_INT (fn_800466B0, A(0), PB_OBJ_RANGE) { pb_empty_dtor_b(GM_PASS); }
GM_HLE_INT (fn_800466F0, A(0), PB_OBJ_RANGE) { pb_stateMgr_dtor_a(GM_PASS); }
GM_HLE_INT (fn_80046750, A(0), PB_OBJ_RANGE) { pb_stateMgr_dtor_b(GM_PASS); }
GM_HLE_INT (fn_800467C0, PB_MEM) { pb_dtor(GM_PASS); }
GM_HLE_INT (fn_80046AB0, PB_MEM) { pb_preExecute(GM_PASS); }
GM_HLE_INT (fn_80046BB0, PB_MEM) { pb_selftest(GM_PASS, SELF); pb_test_queries(GM_PASS, SELF); pb_execute(GM_PASS); }
GM_HLE_VOID(fn_80046DF0, PB_MEM) { pb_executeMain(GM_PASS); }
GM_HLE_INT (fn_80046E00, A(0), PB_OBJ_RANGE) { pb_sndObj_calcPos(GM_PASS); }
GM_HLE_VOID(fn_80046FC0, PB_MEM) { pb_postExecute(GM_PASS); }
GM_HLE_INT (fn_80047260, PB_MEM) { pb_draw(GM_PASS); }
GM_HLE_INT (fn_80047520, PB_MEM) { pb_getBesideMukiAngle(GM_PASS); }
GM_HLE_VOID(fn_80047530, PB_MEM) { pb_turnBesideAngle(GM_PASS); }
GM_HLE_VOID(fn_800475D0, PB_MEM) { pb_executeState_None(GM_PASS); }
GM_HLE_VOID(fn_800475E0, PB_MEM) { pb_setWaitActionAnm(GM_PASS); }
GM_HLE_VOID(fn_800475F0, PB_MEM) { pb_setWalkActionAnm(GM_PASS); }
GM_HLE_VOID(fn_80047600, PB_MEM) { pb_walkActionInit_Wait(GM_PASS); }
GM_HLE_VOID(fn_80047610, PB_MEM) { pb_walkAction_Wait(GM_PASS); }
GM_HLE_VOID(fn_80047620, PB_MEM) { pb_walkActionInit_Move(GM_PASS); }
GM_HLE_VOID(fn_80047630, PB_MEM) { pb_walkAction_Move(GM_PASS); }
GM_HLE_VOID(fn_80047790, PB_MEM) { pb_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_80047800, PB_MEM) { pb_calcSpeedOnIceLift(GM_PASS); }
GM_HLE_VOID(fn_80047920, PB_MEM) { pb_calcAccOnIceLift(GM_PASS); }
GM_HLE_VOID(fn_80047A00, PB_MEM) { pb_finalizeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_80047AC0, PB_MEM) { pb_executeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_80047BE0, PB_MEM) { pb_initializeState_SitJump(GM_PASS); }
GM_HLE_VOID(fn_80047BF0, PB_MEM) { pb_finalizeState_SitJump(GM_PASS); }
GM_HLE_VOID(fn_80047C00, PB_MEM) { pb_executeState_SitJump(GM_PASS); }
GM_HLE_VOID(fn_80047C10, PB_MEM) { pb_setFallAction(GM_PASS); }
GM_HLE_VOID(fn_80047C40, PB_MEM) { pb_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_80047D80, PB_MEM) { pb_initializeState_Land(GM_PASS); }
GM_HLE_VOID(fn_80047D90, PB_MEM) { pb_finalizeState_Land(GM_PASS); }
GM_HLE_VOID(fn_80047DA0, PB_MEM) { pb_executeState_Land(GM_PASS); }
GM_HLE_INT (fn_80047DB0, PB_MEM) { pb_checkCrouch(GM_PASS); }
GM_HLE_INT (fn_80047DC0, PB_MEM) { pb_setCancelCrouch(GM_PASS); }
GM_HLE_INT (fn_80047F10, PB_MEM) { pb_checkStandUpRoof(GM_PASS); }
GM_HLE_INT (fn_80048080, PB_MEM) { pb_getHeadBgPointData(GM_PASS); }
GM_HLE_INT (fn_80048090, PB_MEM) { pb_getStandHeadBgPointY(GM_PASS); }
GM_HLE_VOID(fn_800480A0, PB_MEM) { pb_initializeState_Crouch(GM_PASS); }
GM_HLE_VOID(fn_800480B0, PB_MEM) { pb_finalizeState_Crouch(GM_PASS); }
GM_HLE_VOID(fn_800480C0, PB_MEM) { pb_executeState_Crouch(GM_PASS); }
GM_HLE_VOID(fn_800480D0, PB_MEM) { pb_initializeState_Slip(GM_PASS); }
GM_HLE_VOID(fn_80048170, PB_MEM) { pb_finalizeState_Slip(GM_PASS); }
GM_HLE_VOID(fn_800481C0, PB_MEM) { pb_executeState_Slip(GM_PASS); }
GM_HLE_INT (fn_800483F0, A(0), PB_OBJ_RANGE) { pb_calcTimer_s8(GM_PASS); }
GM_HLE_VOID(fn_80048550, PB_MEM) { pb_setSlipActionEnd(GM_PASS); }
GM_HLE_VOID(fn_800485A0, PB_MEM) { pb_setSlipActionViewLimitEnd(GM_PASS); }
GM_HLE_VOID(fn_80048630, PB_MEM) { pb_slipActionMove(GM_PASS); }
GM_HLE_VOID(fn_800488F0, PB_MEM) { pb_changeActionSlipEnd(GM_PASS); }
GM_HLE_INT (fn_80048A60, PB_MEM) { pb_checkTurn(GM_PASS); }
GM_HLE_VOID(fn_80048C00, PB_MEM) { pb_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_80048C10, PB_MEM) { pb_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_80048C20, PB_MEM) { pb_executeState_Turn(GM_PASS); }
GM_HLE_INT (fn_80048C30, PB_MEM) { pb_setHipAttackOnEnemy(GM_PASS); }
GM_HLE_VOID(fn_80048C40, PB_MEM) { pb_setVsPlHipAttackEffect(GM_PASS); }
GM_HLE_VOID(fn_80048C70, PB_MEM) { pb_setHipAttackEffect(GM_PASS); }
GM_HLE_VOID(fn_80048EB0, PB_MEM) { pb_setHipAttack_KinopioStart(GM_PASS); }
GM_HLE_VOID(fn_80049050, PB_MEM) { pb_setHipAttack_StandNormal(GM_PASS); }
GM_HLE_VOID(fn_80049180, PB_MEM) { pb_setHipAttack_ToStoop(GM_PASS); }
GM_HLE_VOID(fn_80049270, PB_MEM) { pb_HipAction_AttackFall(GM_PASS); }
GM_HLE_VOID(fn_80049540, PB_MEM) { pb_HipAction_StandNormal(GM_PASS); }
GM_HLE_VOID(fn_80049760, PB_MEM) { pb_HipAction_ToStoop(GM_PASS); }
GM_HLE_VOID(fn_80049880, PB_MEM) { pb_finalizeState_HipAttack(GM_PASS); }
GM_HLE_VOID(fn_80049940, PB_MEM) { pb_executeState_HipAttack(GM_PASS); }
GM_HLE_VOID(fn_80049A10, PB_MEM) { pb_initializeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_80049A20, PB_MEM) { pb_finalizeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_80049A30, PB_MEM) { pb_executeState_Swim(GM_PASS); }
GM_HLE_INT (fn_80049A40, PB_MEM) { pb_setJumpDaiRide(GM_PASS); }
GM_HLE_VOID(fn_80049AB0, PB_MEM) { pb_initializeState_JumpDai(GM_PASS); }
GM_HLE_VOID(fn_80049B60, PB_MEM) { pb_finalizeState_JumpDai(GM_PASS); }
GM_HLE_VOID(fn_80049BB0, PB_MEM) { pb_executeState_JumpDai(GM_PASS); }
GM_HLE_INT (fn_80049C70, PB_MEM) { pb_setPlayerJumpDai(GM_PASS); }
GM_HLE_INT (fn_80049D60, PB_MEM) { pb_getHeadTopPosP(GM_PASS); }
GM_HLE_VOID(fn_80049E10, PB_MEM) { pb_initializeState_PlayerJumpDai(GM_PASS); }
GM_HLE_VOID(fn_80049FA0, PB_MEM) { pb_executeState_PlayerJumpDai(GM_PASS); }
GM_HLE_INT (fn_8004A210, PB_MEM) { pb_setFunsui(GM_PASS); }
GM_HLE_INT (fn_8004A2C0, PB_MEM) { pb_updateFunsuiPos(GM_PASS); }
GM_HLE_INT (fn_8004A350, PB_MEM) { pb_releaseFunsui(GM_PASS); }
GM_HLE_VOID(fn_8004A3E0, PB_MEM) { pb_releaseFunsuiAction(GM_PASS); }
GM_HLE_VOID(fn_8004A400, PB_MEM) { pb_initializeState_Funsui(GM_PASS); }
GM_HLE_VOID(fn_8004A4D0, PB_MEM) { pb_finalizeState_Funsui(GM_PASS); }
GM_HLE_VOID(fn_8004A510, PB_MEM) { pb_executeState_Funsui(GM_PASS); }
GM_HLE_VOID(fn_8004A670, PB_MEM) { pb_initializeState_Kani(GM_PASS); }
GM_HLE_VOID(fn_8004A680, PB_MEM) { pb_finalizeState_Kani(GM_PASS); }
GM_HLE_VOID(fn_8004A690, PB_MEM) { pb_executeState_Kani(GM_PASS); }
GM_HLE_INT (fn_8004A6A0, PB_MEM) { pb_setCloudOn(GM_PASS); }
GM_HLE_VOID(fn_8004A790, PB_MEM) { pb_cancelCloudOn(GM_PASS); }
GM_HLE_INT (fn_8004A7A0, PB_MEM) { pb_getCloudOffsetY(GM_PASS); }
GM_HLE_INT (fn_8004A7B0, PB_MEM) { pb_getCloudPos(GM_PASS); }
GM_HLE_VOID(fn_8004A830, PB_MEM) { pb_initializeState_Cloud(GM_PASS); }
GM_HLE_VOID(fn_8004A8C0, PB_MEM) { pb_finalizeState_Cloud(GM_PASS); }
GM_HLE_INT (fn_8004A920, PB_MEM) { pb_updateCloudMove(GM_PASS); }
GM_HLE_VOID(fn_8004AA50, PB_MEM) { pb_executeState_Cloud(GM_PASS); }
GM_HLE_VOID(fn_8004AA60, PB_MEM) { pb_initializeState_AnimePlay(GM_PASS); }
GM_HLE_VOID(fn_8004AA80, PB_MEM) { pb_finalizeState_AnimePlay(GM_PASS); }
GM_HLE_VOID(fn_8004AAC0, PB_MEM) { pb_executeState_AnimePlay(GM_PASS); }
GM_HLE_INT (fn_8004AB80, PB_MEM) { pb_checkWalkNextAction(GM_PASS); }
GM_HLE_VOID(fn_8004AB90, PB_MEM) { pb_DemoAnmNormal(GM_PASS); }
GM_HLE_VOID(fn_8004AC10, PB_MEM) { pb_DemoAnmBossSetUp(GM_PASS); }
GM_HLE_VOID(fn_8004AC90, PB_MEM) { pb_DemoAnmBossGlad(GM_PASS); }
GM_HLE_VOID(fn_8004AD90, PB_MEM) { pb_DemoAnmBossAttention(GM_PASS); }
GM_HLE_VOID(fn_8004AF20, PB_MEM) { pb_DemoAnmBossKeyGet(GM_PASS); }
GM_HLE_VOID(fn_8004AFE0, PB_MEM) { pb_initializeState_WaitJump(GM_PASS); }
GM_HLE_VOID(fn_8004B0D0, PB_MEM) { pb_executeState_WaitJump(GM_PASS); }
GM_HLE_VOID(fn_8004B220, PB_MEM) { pb_setSlipAction(GM_PASS); }
GM_HLE_INT (fn_8004B380, PB_MEM) { pb_checkSlipEndKey(GM_PASS); }
GM_HLE_INT (fn_8004B5E0, PB_MEM) { pb_getIceSakaSlipOffSpeed(GM_PASS); }
GM_HLE_INT (fn_8004B640, PB_MEM) { pb_setSandMoveSpeed(GM_PASS); }
GM_HLE_VOID(fn_8004B730, PB_MEM) { pb_moveSpeedSet(GM_PASS); }
GM_HLE_VOID(fn_8004B9A0, PB_MEM) { pb_simpleMoveSpeedSet(GM_PASS); }
GM_HLE_VOID(fn_8004BAC0, PB_MEM) { pb_slipPowerSet(GM_PASS); }
GM_HLE_VOID(fn_8004BC80, PB_MEM) { pb_normalPowerSet(GM_PASS); }
GM_HLE_VOID(fn_8004BF80, PB_MEM) { pb_getPowerChangeSpeedData(GM_PASS); }
GM_HLE_VOID(fn_8004C0D0, PB_MEM) { pb_getTurnPower(GM_PASS); }
GM_HLE_VOID(fn_8004C1E0, PB_MEM) { pb_icePowerChange(GM_PASS); }
GM_HLE_VOID(fn_8004C310, PB_MEM) { pb_airPowerSet(GM_PASS); }
GM_HLE_VOID(fn_8004C560, PB_MEM) { pb_setButtonJumpGravity(GM_PASS); }
GM_HLE_VOID(fn_8004C620, PB_MEM) { pb_setNormalJumpGravity(GM_PASS); }
GM_HLE_INT (fn_8004C700, A(0), PB_OBJ_RANGE) { pb_fn_8004c700(GM_PASS); }
GM_HLE_VOID(fn_8004C780, PB_MEM) { pb_calcWindSpeed(GM_PASS); }
GM_HLE_VOID(fn_8004C990, PB_MEM) { pb_setLandSE(GM_PASS); }
GM_HLE_VOID(fn_8004CA60, PB_MEM) { pb_setSlipSE(GM_PASS); }
GM_HLE_VOID(fn_8004CB30, PB_MEM) { pb_setLandSmokeEffect(GM_PASS); }
GM_HLE_VOID(fn_8004CC10, PB_MEM) { pb_setLandSmokeEffectLight(GM_PASS); }
GM_HLE_VOID(fn_8004CE70, PB_MEM) { pb_setSlipOnWaterEffect(GM_PASS); }
GM_HLE_VOID(fn_8004CF20, PB_MEM) { pb_setSlipSmokeEffect(GM_PASS); }
GM_HLE_VOID(fn_8004D040, PB_MEM) { pb_setTurnSmokeEffect(GM_PASS); }
GM_HLE_VOID(fn_8004D260, PB_MEM) { pb_setRunFootEffect(GM_PASS); }
GM_HLE_VOID(fn_8004D350, PB_MEM) { pb_setSandEffect(GM_PASS); }
GM_HLE_INT (fn_8004D510, PB_MEM) { pb_setSandJumpEffect(GM_PASS); }
GM_HLE_VOID(fn_8004D5C0, PB_MEM) { pb_setFootSound(GM_PASS); }
GM_HLE_VOID(fn_8004D820, PB_MEM) { pb_initialDokanUnder(GM_PASS); }
GM_HLE_VOID(fn_8004D840, PB_MEM) { pb_initialDokanRight(GM_PASS); }
GM_HLE_VOID(fn_8004D850, PB_MEM) { pb_initialDokanLeft(GM_PASS); }
GM_HLE_VOID(fn_8004D860, PB_MEM) { pb_initialDokanUnderM(GM_PASS); }
GM_HLE_VOID(fn_8004D870, PB_MEM) { pb_initialDokanUperM(GM_PASS); }
GM_HLE_VOID(fn_8004D880, PB_MEM) { pb_initialDokanRightM(GM_PASS); }
GM_HLE_VOID(fn_8004D890, PB_MEM) { pb_initialDokanLeftM(GM_PASS); }
GM_HLE_VOID(fn_8004D8A0, PB_MEM) { pb_initialDokanDepth(GM_PASS); }
GM_HLE_VOID(fn_8004D8B0, PB_MEM) { pb_initialDoor(GM_PASS); }
GM_HLE_VOID(fn_8004D8C0, PB_MEM) { pb_initialJumpRight(GM_PASS); }
GM_HLE_VOID(fn_8004D8D0, PB_MEM) { pb_initialJumpLeft(GM_PASS); }
GM_HLE_VOID(fn_8004D8E0, PB_MEM) { pb_initialVine(GM_PASS); }
GM_HLE_VOID(fn_8004D8F0, PB_MEM) { pb_initialFall(GM_PASS); }
GM_HLE_VOID(fn_8004D960, PB_MEM) { pb_initialHipAttack(GM_PASS); }
GM_HLE_VOID(fn_8004D9C0, PB_MEM) { pb_initialSlip(GM_PASS); }
GM_HLE_VOID(fn_8004DA20, PB_MEM) { pb_initialSwim(GM_PASS); }
GM_HLE_VOID(fn_8004DA30, PB_MEM) { pb_initialTorideBoss(GM_PASS); }
GM_HLE_VOID(fn_8004DA70, PB_MEM) { pb_initialBlockJump(GM_PASS); }
GM_HLE_VOID(fn_8004DA80, PB_MEM) { pb_initialBlockJumpBelow(GM_PASS); }
GM_HLE_INT (fn_8004DB40, PB_MEM) { pb_isDemoType(GM_PASS); }
GM_HLE_INT (fn_8004DCF0, PB_MEM) { pb_isChange(GM_PASS); }
GM_HLE_VOID(fn_8004DF70, PB_MEM) { pb_changeNextScene(GM_PASS); }
GM_HLE_VOID(continueFromMpPauseFix1, PB_MEM) { pb_stopOther(GM_PASS); }
GM_HLE_INT (fn_8004E280, PB_MEM) { pb_setTimeOverDemo(GM_PASS); }
GM_HLE_VOID(fn_8004E290, PB_MEM) { pb_changeDemoState(GM_PASS); }
GM_HLE_INT (fn_8004E360, PB_MEM) { pb_executeDemoState(GM_PASS); }
GM_HLE_VOID(fn_8004E4D0, PB_MEM) { pb_executeState_DemoNone(GM_PASS); }
GM_HLE_VOID(fn_8004E7B0, PB_MEM) { pb_initializeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_8004E810, PB_MEM) { pb_finalizeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_8004E820, PB_MEM) { pb_executeState_DemoWait(GM_PASS); }
GM_HLE_INT (fn_8004E920, PB_MEM) { pb_getWaterDokanCenterOffset(GM_PASS); }
GM_HLE_VOID(fn_8004EA80, PB_MEM) { pb_executeDemoInDokan(GM_PASS); }
GM_HLE_VOID(fn_8004EDE0, PB_MEM) { pb_initDemoInDokanUD(GM_PASS); }
GM_HLE_VOID(fn_8004EFD0, PB_MEM) { pb_initDemoInDokanLR(GM_PASS); }
GM_HLE_VOID(fn_8004F130, PB_MEM) { pb_initializeState_DemoInDokanD(GM_PASS); }
GM_HLE_VOID(fn_8004F140, PB_MEM) { pb_finalizeState_DemoInDokanD(GM_PASS); }
GM_HLE_VOID(fn_8004F150, PB_MEM) { pb_executeState_DemoInDokanD(GM_PASS); }
GM_HLE_VOID(fn_8004F160, PB_MEM) { pb_initializeState_DemoInDokanL(GM_PASS); }
GM_HLE_VOID(fn_8004F170, PB_MEM) { pb_finalizeState_DemoInDokanL(GM_PASS); }
GM_HLE_VOID(fn_8004F180, PB_MEM) { pb_executeState_DemoInDokanL(GM_PASS); }
GM_HLE_VOID(fn_8004F190, PB_MEM) { pb_initializeState_DemoInDokanR(GM_PASS); }
GM_HLE_VOID(fn_8004F1A0, PB_MEM) { pb_finalizeState_DemoInDokanR(GM_PASS); }
GM_HLE_VOID(fn_8004F1B0, PB_MEM) { pb_executeState_DemoInDokanR(GM_PASS); }
GM_HLE_INT (fn_8004F300, PB_MEM) { pb_setDokanIn(GM_PASS); }
GM_HLE_INT (fn_8004F480, PB_MEM) { pb_setDemoOutDokanAction(GM_PASS); }
GM_HLE_VOID(fn_8004F700, PB_MEM) { pb_endDemoOutDokan(GM_PASS); }
GM_HLE_VOID(fn_8004F740, PB_MEM) { pb_initDemoOutDokanUD(GM_PASS); }
GM_HLE_VOID(fn_8004F860, PB_MEM) { pb_executeDemoOutDokanUD(GM_PASS); }
GM_HLE_VOID(fn_8004FA70, PB_MEM) { pb_initDemoOutDokanLR(GM_PASS); }
GM_HLE_VOID(fn_8004FBB0, PB_MEM) { pb_executeDemoOutDokanLR(GM_PASS); }
GM_HLE_VOID(fn_8004FE70, PB_MEM) { pb_initializeState_DemoOutDokanU(GM_PASS); }
GM_HLE_VOID(fn_8004FE80, PB_MEM) { pb_finalizeState_DemoOutDokanU(GM_PASS); }
GM_HLE_VOID(fn_8004FE90, PB_MEM) { pb_executeState_DemoOutDokanU(GM_PASS); }
GM_HLE_VOID(fn_8004FEA0, PB_MEM) { pb_initializeState_DemoOutDokanD(GM_PASS); }
GM_HLE_VOID(fn_8004FEB0, PB_MEM) { pb_finalizeState_DemoOutDokanD(GM_PASS); }
GM_HLE_VOID(fn_8004FEC0, PB_MEM) { pb_executeState_DemoOutDokanD(GM_PASS); }
GM_HLE_VOID(fn_8004FED0, PB_MEM) { pb_initializeState_DemoOutDokanL(GM_PASS); }
GM_HLE_VOID(fn_8004FEE0, PB_MEM) { pb_finalizeState_DemoOutDokanL(GM_PASS); }
GM_HLE_VOID(fn_8004FEF0, PB_MEM) { pb_executeState_DemoOutDokanL(GM_PASS); }
GM_HLE_VOID(fn_8004FF10, PB_MEM) { pb_finalizeState_DemoOutDokanR(GM_PASS); }
GM_HLE_VOID(fn_8004FF30, PB_MEM) { pb_initializeState_DemoOutDokanRoll(GM_PASS); }
GM_HLE_VOID(fn_8004FF90, PB_MEM) { pb_finalizeState_DemoOutDokanRoll(GM_PASS); }
GM_HLE_VOID(fn_8004FFA0, PB_MEM) { pb_executeState_DemoOutDokanRoll(GM_PASS); }
GM_HLE_VOID(fn_800502A0, PB_MEM) { pb_initializeState_DemoInWaterTank(GM_PASS); }
GM_HLE_VOID(fn_80050370, PB_MEM) { pb_finalizeState_DemoInWaterTank(GM_PASS); }
GM_HLE_VOID(fn_80050380, PB_MEM) { pb_executeState_DemoInWaterTank(GM_PASS); }
GM_HLE_VOID(fn_800504B0, PB_MEM) { pb_initializeState_DemoOutWaterTank(GM_PASS); }
GM_HLE_VOID(fn_80050530, PB_MEM) { pb_finalizeState_DemoOutWaterTank(GM_PASS); }
GM_HLE_VOID(fn_80050540, PB_MEM) { pb_executeState_DemoOutWaterTank(GM_PASS); }
GM_HLE_VOID(fn_80050870, PB_MEM) { pb_initializeState_DemoRailDokan(GM_PASS); }
GM_HLE_VOID(fn_800509F0, PB_MEM) { pb_finalizeState_DemoRailDokan(GM_PASS); }
GM_HLE_VOID(fn_80050A00, PB_MEM) { pb_setExitRailDokan(GM_PASS); }
GM_HLE_VOID(fn_80050AF0, PB_MEM) { pb_executeState_DemoRailDokan(GM_PASS); }
GM_HLE_VOID(fn_80050D40, PB_MEM) { pb_setObjDokanIn(GM_PASS); }
GM_HLE_INT (fn_80050D80, PB_MEM) { pb_isDispOutCheckOn(GM_PASS); }
GM_HLE_VOID(fn_80050E30, PB_MEM) { pb_initializeState_DemoDown(GM_PASS); }
GM_HLE_VOID(fn_80050E40, PB_MEM) { pb_finalizeState_DemoDown(GM_PASS); }
GM_HLE_VOID(fn_80050E50, PB_MEM) { pb_executeState_DemoDown(GM_PASS); }
GM_HLE_INT (fn_80050E60, PB_MEM) { pb_setDemoGoal(GM_PASS); }
GM_HLE_VOID(fn_800510F0, PB_MEM) { pb_stopGoalOther(GM_PASS); }
GM_HLE_VOID(fn_800511A0, PB_MEM) { pb_playGoalOther(GM_PASS); }
GM_HLE_VOID(fn_80051240, PB_MEM) { pb_initDemoGoalBase(GM_PASS); }
GM_HLE_VOID(fn_80051350, PB_MEM) { pb_clearJumpActionInfo(GM_PASS); }
GM_HLE_VOID(fn_80051360, PB_MEM) { pb_endStar(GM_PASS); }
GM_HLE_VOID(fn_80051370, PB_MEM) { pb_finalizeDemoGoalBase(GM_PASS); }
GM_HLE_VOID(fn_80051410, PB_MEM) { pb_finalizeState_DemoGoal(GM_PASS); }
GM_HLE_VOID(fn_80051490, PB_MEM) { pb_setDemoGoal_MultiJump(GM_PASS); }
GM_HLE_VOID(fn_80051590, PB_MEM) { pb_executeDemoGoal_Pole(GM_PASS); }
GM_HLE_VOID(fn_80051930, PB_MEM) { pb_executeDemoGoal_KimePose(GM_PASS); }
GM_HLE_VOID(fn_80051A90, PB_MEM) { pb_executeDemoGoal_Run(GM_PASS); }
GM_HLE_INT (fn_80051BD0, PB_MEM) { pb_calcGoalJump(GM_PASS); }
GM_HLE_VOID(fn_80051CB0, PB_MEM) { pb_initDemoKimePose(GM_PASS); }
GM_HLE_INT (fn_80051CF0, PB_MEM) { pb_updateDemoKimePose(GM_PASS); }
GM_HLE_VOID(fn_80051D00, PB_MEM) { pb_startKimePoseVoice(GM_PASS); }
GM_HLE_INT (fn_80051E70, PB_MEM) { pb_startControlDemo(GM_PASS); }
GM_HLE_VOID(fn_80051EF0, PB_MEM) { pb_endControlDemo(GM_PASS); }
GM_HLE_VOID(justFaceSpecificDirection__10daPlBase_cFi, PB_MEM) { pb_setControlDemoDir(GM_PASS); }
GM_HLE_VOID(fn_80051FD0, PB_MEM) { pb_setControlDemoWait(GM_PASS); }
GM_HLE_INT (isReadyForDemoControlAction__10daPlBase_cFv, PB_MEM) { pb_isControlDemoWait(GM_PASS); }
GM_HLE_VOID(moveInDirection__10daPlBase_cFPfPf, PB_MEM) { pb_setControlDemoWalk(GM_PASS); }
GM_HLE_INT (fn_80052120, PB_MEM) { pb_isControlDemoWalk(GM_PASS); }
GM_HLE_VOID(setAnimePlayWithAnimID__10daPlBase_cFi, PB_MEM) { pb_setControlDemoAnm(GM_PASS); }
GM_HLE_INT (fn_80052220, PB_MEM) { pb_isControlDemoAnm(GM_PASS); }
GM_HLE_VOID(setAnimePlayStandardType__10daPlBase_cFi, PB_MEM) { pb_setControlDemoCutscene(GM_PASS); }
GM_HLE_VOID(fn_80052300, PB_MEM) { pb_setControlDemoKinopioWalk(GM_PASS); }
GM_HLE_VOID(fn_80052390, PB_MEM) { pb_setControlDemoKinopioSwim(GM_PASS); }
GM_HLE_VOID(fn_80052420, PB_MEM) { pb_setControlDemoEndingDance(GM_PASS); }
GM_HLE_INT (fn_80052470, PB_MEM) { pb_isBossDemoLand(GM_PASS); }
GM_HLE_INT (fn_80052500, PB_MEM) { pb_isHitGroundKinopioWalk(GM_PASS); }
GM_HLE_INT (fn_80052650, PB_MEM) { pb_isHitWallKinopioWalk(GM_PASS); }
GM_HLE_INT (fn_800526C0, PB_MEM) { pb_checkKinopioWaitBG(GM_PASS); }
GM_HLE_VOID(fn_80052730, PB_MEM) { pb_initializeState_DemoControl(GM_PASS); }
GM_HLE_VOID(fn_80052870, PB_MEM) { pb_initializeDemoControl(GM_PASS); }
GM_HLE_VOID(fn_80052880, PB_MEM) { pb_finalizeState_DemoControl(GM_PASS); }
GM_HLE_VOID(fn_80052900, PB_MEM) { pb_executeState_DemoControl(GM_PASS); }
GM_HLE_VOID(fn_80052EF0, PB_MEM) { pb_setDemoOutNextGotoBlock(GM_PASS); }
GM_HLE_VOID(fn_80052FE0, PB_MEM) { pb_initializeState_DemoNextGotoBlock(GM_PASS); }
GM_HLE_VOID(fn_80053040, PB_MEM) { pb_finalizeState_DemoNextGotoBlock(GM_PASS); }
GM_HLE_VOID(fn_80053090, PB_MEM) { pb_executeState_DemoNextGotoBlock(GM_PASS); }
GM_HLE_VOID(fn_80053120, PB_MEM) { pb_updateEndingDance(GM_PASS); }
GM_HLE_INT (fn_800533E0, PB_MEM) { pb_setEnemyStageClearDemo(GM_PASS); }
GM_HLE_VOID(fn_80053540, PB_MEM) { pb_releaseCcData(GM_PASS); }
GM_HLE_VOID(fn_800536A0, PB_MEM) { pb_setCcAtSlip(GM_PASS); }
GM_HLE_VOID(fn_800536B0, PB_MEM) { pb_setCcAtPenguinSlip(GM_PASS); }
GM_HLE_VOID(fn_80053740, PB_MEM) { pb_setCcAtStar(GM_PASS); }
GM_HLE_VOID(fn_800537A0, PB_MEM) { pb_setCcAtCannon(GM_PASS); }
GM_HLE_VOID(fn_800537B0, PB_MEM) { pb_entryCollision(GM_PASS); }
GM_HLE_VOID(fn_80053940, PB_MEM) { pb_setCcPlayerRev(GM_PASS); }
GM_HLE_INT (fn_80053AD0, PB_MEM) { pb_calcCcPlayerRev(GM_PASS); }
GM_HLE_INT (fn_80053C80, PB_MEM) { pb_isEnableStampPlayerJump(GM_PASS); }
GM_HLE_VOID(fn_80053E60, PB_MEM) { pb_setStampPlayerJump(GM_PASS); }
GM_HLE_VOID(fn_800540F0, PB_MEM) { pb_calcReductionScale(GM_PASS); }
GM_HLE_INT (fn_80054220, PB_MEM) { pb_getHipAttackDamagePlayer(GM_PASS); }
GM_HLE_VOID(fn_80054230, PB_MEM) { pb_setHipAttackDamagePlayer(GM_PASS); }
GM_HLE_VOID(fn_800542C0, PB_MEM) { pb_setNoHitObjBg(GM_PASS); }
GM_HLE_VOID(fn_800543E0, PB_MEM) { pb_bgCheck(GM_PASS); }
GM_HLE_VOID(fn_800544F0, PB_MEM) { pb_checkBgCross(GM_PASS); }
GM_HLE_INT (fn_80054EE0, PB_MEM) { pb_getWallBgPointData(GM_PASS); }
GM_HLE_VOID(fn_80054F80, PB_MEM) { pb_postBgCross(GM_PASS); }
GM_HLE_INT (fn_800552C0, PB_MEM) { pb_getSandSinkRate(GM_PASS); }
GM_HLE_VOID(fn_80055330, PB_MEM) { pb_checkWater(GM_PASS); }
GM_HLE_VOID(fn_80055530, PB_MEM) { pb_checkDamageBg(GM_PASS); }
GM_HLE_INT (fn_80055620, PB_MEM) { pb_setBgDamage(GM_PASS); }
GM_HLE_INT (fn_800556F0, PB_MEM) { pb_checkSinkSand(GM_PASS); }
GM_HLE_INT (fn_800557E0, PB_MEM) { pb_checkBGCrossWall(GM_PASS); }
GM_HLE_INT (fn_80055900, PB_MEM) { pb_revSideLimitCommon(GM_PASS); }
GM_HLE_INT (fn_80055AE0, PB_MEM) { pb_checkDispSideLemit(GM_PASS); }
GM_HLE_VOID(fn_80055DB0, PB_MEM) { pb_underOverCheck(GM_PASS); }
GM_HLE_VOID(fn_80055EE0, PB_MEM) { pb_setFallDownDemo(GM_PASS); }
GM_HLE_VOID(fn_80055EF0, PB_MEM) { pb_checkDispOver(GM_PASS); }
GM_HLE_INT (fn_80056360, PB_MEM) { pb_setBalloonInDispOut(GM_PASS); }
GM_HLE_INT (fn_800563C0, PB_MEM) { pb_isBgPress(GM_PASS); }
GM_HLE_INT (fn_800564F0, PB_MEM) { pb_setPressBgDamage(GM_PASS); }
GM_HLE_INT (fn_800565A0, PB_MEM) { pb_isEnablePressUD(GM_PASS); }
GM_HLE_INT (fn_800565E0, PB_MEM) { pb_isEnablePressLR(GM_PASS); }
GM_HLE_INT (fn_80056620, PB_MEM) { pb_checkPressBg(GM_PASS); }
GM_HLE_VOID(fn_800568F0, PB_MEM) { pb_setAutoBounce(GM_PASS); }
GM_HLE_VOID(fn_80056980, PB_MEM) { pb_setExtraPushForce(GM_PASS); }
GM_HLE_INT (fn_800569C0, PB_MEM) { pb_checkInsideCrossBg(GM_PASS); }
GM_HLE_INT (fn_80056BB0, PB_MEM) { pb_getFootBgPointData(GM_PASS); }
GM_HLE_INT (fn_80056C20, PB_MEM) { pb_isLiftUpExceptMame(GM_PASS); }
GM_HLE_VOID(fn_80056D50, PB_MEM) { pb_calcTimerProc(GM_PASS); }
GM_HLE_VOID(fn_800571C0, PB_MEM) { pb_posMoveAnglePenguin(GM_PASS); }
GM_HLE_VOID(fn_800573F0, PB_MEM) { pb_posMoveAnglePlayer(GM_PASS); }
GM_HLE_VOID(fn_800576A0, PB_MEM) { pb_setZPosition(GM_PASS); }
GM_HLE_INT (fn_800578D0, PB_MEM) { pb_setDelayHelpJump(GM_PASS); }
GM_HLE_INT (fn_80057980, A(0), PB_OBJ_RANGE) { pb_empty_dtor_c(GM_PASS); }
GM_HLE_INT (fn_800579C0, PB_MEM) { pb_startJump(GM_PASS); }
GM_HLE_INT (fn_80057B30, PB_MEM) { pb_isNoDamage(GM_PASS); }
GM_HLE_INT (fn_80057B40, PB_MEM) { pb_setDamage(GM_PASS); }
GM_HLE_INT (fn_80057B50, PB_MEM) { pb_setForcedDamage(GM_PASS); }
GM_HLE_INT (fn_80057B60, PB_MEM) { pb_setDamage2(GM_PASS); }
GM_HLE_INT (fn_80057B70, PB_MEM) { pb_setJump(GM_PASS); }
GM_HLE_INT (fn_80057B80, PB_MEM) { pb__setJump(GM_PASS); }
GM_HLE_INT (fn_80057B90, PB_MEM) { pb_setWaitJump(GM_PASS); }
GM_HLE_INT (fn_80057C30, PB_MEM) { pb_setSwimSpeed(GM_PASS); }
GM_HLE_VOID(fn_80057C40, PB_MEM) { pb_onFollowMameKuribo(GM_PASS); }
GM_HLE_VOID(fn_80057D30, PB_MEM) { pb_setRideNat(GM_PASS); }
GM_HLE_VOID(fn_800580B0, PB_MEM) { pb_holdPlayerVoice(GM_PASS); }
GM_HLE_VOID(fn_80058170, PB_MEM) { pb_setItemCompleteVoice(GM_PASS); }
GM_HLE_VOID(fn_80058190, PB_MEM) { pb_setStar(GM_PASS); }
GM_HLE_INT (fn_800581E0, PB_MEM) { pb_calcStarCount(GM_PASS); }
GM_HLE_INT (fn_80058260, PB_MEM) { pb_calcComboCount(GM_PASS); }
GM_HLE_INT (fn_800582F0, PB_MEM) { pb_getAnkleCenterPos(GM_PASS); }
GM_HLE_VOID(fn_800583A0, PB_MEM) { pb_calcHeadAttentionAngle(GM_PASS); }
GM_HLE_VOID(fn_80058850, PB_MEM) { pb_setFlagGetEffect(GM_PASS); }
GM_HLE_VOID(fn_80058860, PB_MEM) { pb_set1UpKinokoEffect(GM_PASS); }
GM_HLE_VOID(fn_80058870, PB_MEM) { pb_setVirusStar(GM_PASS); }
GM_HLE_VOID(fn_80058880, PB_MEM) { pb_setRideJrCrownAnm(GM_PASS); }
GM_HLE_VOID(fn_80058890, PB_MEM) { pb_setRideJrCrownMtx(GM_PASS); }
GM_HLE_INT (fn_800588A0, PB_MEM) { pb_isRideJrCrownOwn(GM_PASS); }
GM_HLE_INT (fn_800588B0, PB_MEM) { pb_setRideJrCrown(GM_PASS); }
GM_HLE_INT (fn_800588C0, PB_MEM) { pb_isWaitFrameCountMax(GM_PASS); }
GM_HLE_INT (fn_800588D0, PB_MEM) { pb_setDemoCannonWarp(GM_PASS); }
GM_HLE_VOID(fn_800588E0, PB_MEM) { pb_executeLastAll(GM_PASS); }
GM_HLE_VOID(fn_800588F0, PB_MEM) { pb_executeLastPlayer(GM_PASS); }
GM_HLE_INT (fn_80058900, A(0), PB_OBJ_RANGE) { pb_sndObj_thunk_2C(GM_PASS); }
GM_HLE_INT (fn_80058910, A(0), PB_OBJ_RANGE) { pb_sndObj_startSound(GM_PASS); }
GM_HLE_INT (fn_80058A00, A(0), PB_OBJ_RANGE) { pb_sndObj_startSoundVar(GM_PASS); }
GM_HLE_INT (fn_80058B20, A(0), PB_OBJ_RANGE) { pb_sndObj_startSoundPos(GM_PASS); }
GM_HLE_INT (fn_80058C10, A(0), PB_OBJ_RANGE) { pb_sndObj_holdSound(GM_PASS); }
GM_HLE_INT (fn_80058D60, A(0), PB_OBJ_RANGE) { pb_sndObj_holdSoundVar(GM_PASS); }
GM_HLE_INT (fn_80058EE0, A(0), PB_OBJ_RANGE) { pb_sndObj_holdSoundPos(GM_PASS); }
GM_HLE_INT (fn_80059030, A(0), PB_OBJ_RANGE) { pb_sndObj_prepareSound(GM_PASS); }
GM_HLE_INT (fn_800591F0, A(0), PB_OBJ_RANGE) { pb_sndObj_thunk_0C(GM_PASS); }
GM_HLE_INT (fn_80059200, A(0), PB_OBJ_RANGE) { pb_sndObj_thunk_1C(GM_PASS); }
GM_HLE_INT (fn_80059210, A(0), PB_OBJ_RANGE) { pb_sndObj_thunk_20(GM_PASS); }
GM_HLE_INT (fn_80059220, A(0), PB_OBJ_RANGE) { pb_sndObj_thunk_24(GM_PASS); }
GM_HLE_INT (fn_800592C0, A(0), PB_OBJ_RANGE) { pb_sinit(GM_PASS); }
GM_HLE_INT(fn_80047430, A(0), PL_SIZE) { pl_member24_vf24(GM_PASS); }
GM_HLE_INT(fn_80056E40, A(0), PL_SIZE) { pl_walkSpeed(GM_PASS); }

/* ================================================================== the self-test (RT_GM_SELFTEST=plbase)
   The 91 methods that read and write only the object itself (no calls, no pointers followed): each
   against its PowerPC version over random objects and arguments, 300 rounds - from daPlBase_c::
   execute's first call (the object is the player running it; its bytes are put back afterwards). */
static gptr pbt_self;
static float pbt_rfloat(void) {
    static const float v[] = { 0.0f, 1.0f, -1.0f, 0.5f, -0.5f, 2.0f, -2.0f, 3.5f, -4.0f, 1e-3f, 2.5f, -0.4999f, 16.0f, -16.0f };
    return gm_rand() % 3 ? v[gm_rand() % 14] : (float)((int32_t)(gm_rand() % 20001) - 10000) / 64.0f;
}
static void pbt_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < 0x14D8; a += 4) {               /* (daPlBase_c's own bytes; a dAcPy_c's rest is left) */
        uint32_t k = gm_rand() % 4;
        if (k == 0) gm_set_f32(pbt_self + a, pbt_rfloat());
        else if (k == 1) gm_set_u32(pbt_self + a, gm_rand() % 8);
        else gm_set_u32(pbt_self + a, gm_rand() & gm_rand());
    }
    for (int i = 1; i <= 4; i++) ctx->f[i].d = ctx->ps1[i] = pbt_rfloat();
}
static const gm_test_t pbt_tests[] = {
    GM_TEST(fn_80046DF0, 0, ""), GM_TEST(fn_80047260, GMV_RET, ""), GM_TEST(fn_80047520, GMV_RET, "b"), GM_TEST(fn_800475D0, 0, ""),
    GM_TEST(fn_800475E0, 0, "k"), GM_TEST(fn_800475F0, 0, "k"), GM_TEST(fn_80047600, 0, "k"), GM_TEST(fn_80047610, 0, ""),
    GM_TEST(fn_80047620, 0, "k"), GM_TEST(fn_80047790, 0, ""), GM_TEST(fn_80047BE0, 0, ""), GM_TEST(fn_80047BF0, 0, ""),
    GM_TEST(fn_80047C00, 0, ""), GM_TEST(fn_80047D80, 0, ""), GM_TEST(fn_80047D90, 0, ""), GM_TEST(fn_80047DA0, 0, ""),
    GM_TEST(fn_80047DB0, GMV_RET, ""), GM_TEST(fn_80048080, GMV_RET, ""), GM_TEST(fn_80048090, GMV_RET, ""), GM_TEST(fn_800480A0, 0, ""),
    GM_TEST(fn_800480B0, 0, ""), GM_TEST(fn_800480C0, 0, ""), GM_TEST(fn_80048C00, 0, ""), GM_TEST(fn_80048C10, 0, ""),
    GM_TEST(fn_80048C20, 0, ""), GM_TEST(fn_80048C30, GMV_RET, "v"), GM_TEST(fn_80049A10, 0, ""), GM_TEST(fn_80049A20, 0, ""),
    GM_TEST(fn_80049A30, 0, ""), GM_TEST(fn_80049D60, GMV_RET, ""), GM_TEST(fn_8004A670, 0, ""), GM_TEST(fn_8004A680, 0, ""),
    GM_TEST(fn_8004A690, 0, ""), GM_TEST(fn_8004A790, 0, ""), GM_TEST(fn_8004A7A0, GMV_RET, ""), GM_TEST(fn_8004AA50, 0, ""),
    GM_TEST(fn_8004AB80, GMV_RET, ""), GM_TEST(fn_8004D8B0, 0, ""), GM_TEST(fn_8004D8C0, 0, ""), GM_TEST(fn_8004D8D0, 0, ""),
    GM_TEST(fn_8004D8E0, 0, ""), GM_TEST(fn_8004DA20, 0, ""), GM_TEST(fn_8004DA70, 0, ""), GM_TEST(fn_8004DA80, 0, ""),
    GM_TEST(fn_8004DCF0, GMV_RET, ""), GM_TEST(fn_8004E280, GMV_RET, ""), GM_TEST(fn_8004E810, 0, ""), GM_TEST(fn_8004E920, GMV_RET, ""),
    GM_TEST(fn_8004FF90, 0, ""), GM_TEST(fn_80050370, 0, ""), GM_TEST(fn_80050530, 0, ""), GM_TEST(fn_80050E30, 0, ""),
    GM_TEST(fn_80050E40, 0, ""), GM_TEST(fn_80050E50, 0, ""), GM_TEST(fn_80051350, 0, "k"), GM_TEST(fn_80051360, 0, ""),
    GM_TEST(fn_80051A90, 0, ""), GM_TEST(fn_80051CF0, GMV_RET, "k"), GM_TEST(fn_80052870, 0, ""), GM_TEST(fn_80053740, 0, ""),
    GM_TEST(fn_800542C0, 0, "vk"), GM_TEST(fn_80054EE0, GMV_RET, ""), GM_TEST(fn_800552C0, GMV_RET, ""), GM_TEST(fn_800557E0, GMV_RET, "b"),
    GM_TEST(fn_80055EE0, 0, ""), GM_TEST(fn_80056360, GMV_RET, "k"), GM_TEST(fn_800563C0, GMV_RET, "v"), GM_TEST(fn_800565A0, GMV_RET, ""),
    GM_TEST(fn_800565E0, GMV_RET, ""), GM_TEST(fn_80056BB0, GMV_RET, ""), GM_TEST(fn_80056C20, GMV_RET, ""), GM_TEST(fn_80057B30, GMV_RET, ""),
    GM_TEST(fn_80057B40, GMV_RET, "vk"), GM_TEST(fn_80057B50, GMV_RET, "vk"), GM_TEST(fn_80057B60, GMV_RET, "vk"), GM_TEST(fn_80057B70, GMV_RET, "bkk"),
    GM_TEST(fn_80057B80, GMV_RET, "bkk"), GM_TEST(fn_80057C30, GMV_RET, ""), GM_TEST(fn_80058190, 0, "kk"), GM_TEST(fn_80058260, GMV_RET, "k"),
    GM_TEST(fn_80058850, 0, ""), GM_TEST(fn_80058860, 0, ""), GM_TEST(fn_80058870, 0, "v"), GM_TEST(fn_80058880, 0, "k"),
    GM_TEST(fn_80058890, 0, "v"), GM_TEST(fn_800588A0, GMV_RET, "v"), GM_TEST(fn_800588B0, GMV_RET, "v"), GM_TEST(fn_800588C0, GMV_RET, ""),
    GM_TEST(fn_800588D0, GMV_RET, "khh"), GM_TEST(fn_800588E0, 0, ""), GM_TEST(fn_800588F0, 0, ""),
};
static void pb_selftest(GM_CTX, gptr self) {
    if (!gm_selftest_wanted("plbase")) return;
    pbt_self = self;
    double f[5], p[5]; for (int i = 0; i < 5; i++) { f[i] = ctx->f[i].d; p[i] = ctx->ps1[i]; }
    const gptr ranges[] = { self, PL_SIZE };
    const gm_selftest_t t = { "plbase", pbt_tests, (int)(sizeof pbt_tests / sizeof *pbt_tests), 300, ranges, 1, pbt_randomize, NULL };
    gm_selftest(GM_PASS, &t);
    for (int i = 0; i < 5; i++) { ctx->f[i].d = f[i]; ctx->ps1[i] = p[i]; }
}

/* ================================================================== the directed test (RT_TEST_PLBASE=<frames>, inert without it)
   The base class's queries no input reaches (they read the object and return; no stores, no calls but
   isStatus): every <frames> frames of player 1's daPlBase_c::execute (its entry point - leave
   fn_80046BB0 out of an orig: list) each is called on the player through its entry point, the empty
   virtuals and the base versions of the state functions dAcPy_c overrides too - arguments: the player
   for a pointer, 0 / 1 / 2 in turn for a number, 1.0f for a float - and its r3 / f1 logged ("plbase"):
   the native run's log and the PowerPC run's (RT_GM_VERIFY=orig:<the list>) must be the same. */
typedef struct { const char *name; void (*fn)(ppc_context *, uint8_t *); const char *args; } pbq_t;
static const pbq_t pb_queries[] = {
    { "executeMain", hle_fn_80046DF0, "" },
    { "draw", hle_fn_80047260, "" },
    { "getBesideMukiAngle", hle_fn_80047520, "i" },
    { "executeState_None", hle_fn_800475D0, "" },
    { "setWaitActionAnm", hle_fn_800475E0, "i" },
    { "setWalkActionAnm", hle_fn_800475F0, "i" },
    { "walkActionInit_Wait", hle_fn_80047600, "i" },
    { "walkAction_Wait", hle_fn_80047610, "" },
    { "walkActionInit_Move", hle_fn_80047620, "i" },
    { "initializeState_Walk", hle_fn_80047790, "" },
    { "initializeState_SitJump", hle_fn_80047BE0, "" },
    { "finalizeState_SitJump", hle_fn_80047BF0, "" },
    { "executeState_SitJump", hle_fn_80047C00, "" },
    { "initializeState_Land", hle_fn_80047D80, "" },
    { "finalizeState_Land", hle_fn_80047D90, "" },
    { "executeState_Land", hle_fn_80047DA0, "" },
    { "checkCrouch", hle_fn_80047DB0, "" },
    { "getHeadBgPointData", hle_fn_80048080, "" },
    { "getStandHeadBgPointY", hle_fn_80048090, "" },
    { "initializeState_Crouch", hle_fn_800480A0, "" },
    { "finalizeState_Crouch", hle_fn_800480B0, "" },
    { "executeState_Crouch", hle_fn_800480C0, "" },
    { "initializeState_Turn", hle_fn_80048C00, "" },
    { "finalizeState_Turn", hle_fn_80048C10, "" },
    { "executeState_Turn", hle_fn_80048C20, "" },
    { "setHipAttackOnEnemy", hle_fn_80048C30, "p" },
    { "setVsPlHipAttackEffect", hle_fn_80048C40, "" },
    { "initializeState_Swim", hle_fn_80049A10, "" },
    { "finalizeState_Swim", hle_fn_80049A20, "" },
    { "executeState_Swim", hle_fn_80049A30, "" },
    { "getHeadTopPosP", hle_fn_80049D60, "" },
    { "initializeState_Kani", hle_fn_8004A670, "" },
    { "finalizeState_Kani", hle_fn_8004A680, "" },
    { "executeState_Kani", hle_fn_8004A690, "" },
    { "getCloudOffsetY", hle_fn_8004A7A0, "" },
    { "executeState_Cloud", hle_fn_8004AA50, "" },
    { "checkWalkNextAction", hle_fn_8004AB80, "" },
    { "initialDokanUnder", hle_fn_8004D820, "" },
    { "initialDokanRight", hle_fn_8004D840, "" },
    { "initialDokanLeft", hle_fn_8004D850, "" },
    { "initialDokanUnderM", hle_fn_8004D860, "" },
    { "initialDokanUperM", hle_fn_8004D870, "" },
    { "initialDokanRightM", hle_fn_8004D880, "" },
    { "initialDokanLeftM", hle_fn_8004D890, "" },
    { "initialDokanDepth", hle_fn_8004D8A0, "" },
    { "initialDoor", hle_fn_8004D8B0, "" },
    { "initialJumpRight", hle_fn_8004D8C0, "" },
    { "initialJumpLeft", hle_fn_8004D8D0, "" },
    { "initialVine", hle_fn_8004D8E0, "" },
    { "initialSwim", hle_fn_8004DA20, "" },
    { "initialBlockJump", hle_fn_8004DA70, "" },
    { "initialBlockJumpBelow", hle_fn_8004DA80, "" },
    { "isChange", hle_fn_8004DCF0, "" },
    { "setTimeOverDemo", hle_fn_8004E280, "" },
    { "finalizeState_DemoWait", hle_fn_8004E810, "" },
    { "getWaterDokanCenterOffset", hle_fn_8004E920, "" },
    { "initializeState_DemoInDokanD", hle_fn_8004F130, "" },
    { "finalizeState_DemoInDokanD", hle_fn_8004F140, "" },
    { "executeState_DemoInDokanD", hle_fn_8004F150, "" },
    { "initializeState_DemoInDokanL", hle_fn_8004F160, "" },
    { "finalizeState_DemoInDokanL", hle_fn_8004F170, "" },
    { "executeState_DemoInDokanL", hle_fn_8004F180, "" },
    { "initializeState_DemoInDokanR", hle_fn_8004F190, "" },
    { "finalizeState_DemoInDokanR", hle_fn_8004F1A0, "" },
    { "executeState_DemoInDokanR", hle_fn_8004F1B0, "" },
    { "initializeState_DemoOutDokanU", hle_fn_8004FE70, "" },
    { "finalizeState_DemoOutDokanU", hle_fn_8004FE80, "" },
    { "executeState_DemoOutDokanU", hle_fn_8004FE90, "" },
    { "initializeState_DemoOutDokanD", hle_fn_8004FEA0, "" },
    { "finalizeState_DemoOutDokanD", hle_fn_8004FEB0, "" },
    { "executeState_DemoOutDokanD", hle_fn_8004FEC0, "" },
    { "initializeState_DemoOutDokanL", hle_fn_8004FED0, "" },
    { "finalizeState_DemoOutDokanL", hle_fn_8004FEE0, "" },
    { "executeState_DemoOutDokanL", hle_fn_8004FEF0, "" },
    { "finalizeState_DemoOutDokanR", hle_fn_8004FF10, "" },
    { "finalizeState_DemoOutDokanRoll", hle_fn_8004FF90, "" },
    { "finalizeState_DemoInWaterTank", hle_fn_80050370, "" },
    { "finalizeState_DemoOutWaterTank", hle_fn_80050530, "" },
    { "finalizeState_DemoRailDokan", hle_fn_800509F0, "" },
    { "isDispOutCheckOn", hle_fn_80050D80, "" },
    { "initializeState_DemoDown", hle_fn_80050E30, "" },
    { "finalizeState_DemoDown", hle_fn_80050E40, "" },
    { "executeState_DemoDown", hle_fn_80050E50, "" },
    { "clearJumpActionInfo", hle_fn_80051350, "i" },
    { "endStar", hle_fn_80051360, "" },
    { "finalizeState_DemoGoal", hle_fn_80051410, "" },
    { "executeDemoGoal_Run", hle_fn_80051A90, "" },
    { "updateDemoKimePose", hle_fn_80051CF0, "i" },
    { "isControlDemoWait", hle_isReadyForDemoControlAction__10daPlBase_cFv, "" },
    { "isControlDemoWalk", hle_fn_80052120, "" },
    { "isControlDemoAnm", hle_fn_80052220, "i" },
    { "isBossDemoLand", hle_fn_80052470, "" },
    { "initializeDemoControl", hle_fn_80052870, "" },
    { "setCcAtSlip", hle_fn_800536A0, "" },
    { "setCcAtCannon", hle_fn_800537A0, "" },
    { "getHipAttackDamagePlayer", hle_fn_80054220, "" },
    { "getWallBgPointData", hle_fn_80054EE0, "" },
    { "getSandSinkRate", hle_fn_800552C0, "" },
    { "checkBGCrossWall", hle_fn_800557E0, "i" },
    { "setFallDownDemo", hle_fn_80055EE0, "" },
    { "setBalloonInDispOut", hle_fn_80056360, "i" },
    { "isBgPress", hle_fn_800563C0, "p" },
    { "isEnablePressUD", hle_fn_800565A0, "" },
    { "isEnablePressLR", hle_fn_800565E0, "" },
    { "setAutoBounce", hle_fn_800568F0, "" },
    { "getFootBgPointData", hle_fn_80056BB0, "" },
    { "isLiftUpExceptMame", hle_fn_80056C20, "" },
    { "isNoDamage", hle_fn_80057B30, "" },
    { "setDamage", hle_fn_80057B40, "pi" },
    { "setForcedDamage", hle_fn_80057B50, "pi" },
    { "setDamage2", hle_fn_80057B60, "pi" },
    { "setJump", hle_fn_80057B70, "iii" },
    { "_setJump", hle_fn_80057B80, "iii" },
    { "setSwimSpeed", hle_fn_80057C30, "" },
    { "setStar", hle_fn_80058190, "ii" },
    { "setFlagGetEffect", hle_fn_80058850, "" },
    { "set1UpKinokoEffect", hle_fn_80058860, "" },
    { "setVirusStar", hle_fn_80058870, "p" },
    { "setRideJrCrownAnm", hle_fn_80058880, "i" },
    { "setRideJrCrownMtx", hle_fn_80058890, "p" },
    { "isRideJrCrownOwn", hle_fn_800588A0, "p" },
    { "setRideJrCrown", hle_fn_800588B0, "p" },
    { "isWaitFrameCountMax", hle_fn_800588C0, "" },
    { "setDemoCannonWarp", hle_fn_800588D0, "iii" },
    { "executeLastAll", hle_fn_800588E0, "" },
    { "executeLastPlayer", hle_fn_800588F0, "" },
};
static void pb_test_queries(GM_CTX, gptr self) {
    static int period = -1;
    if (period < 0) { const char *e = getenv("RT_TEST_PLBASE"); period = e && *e ? atoi(e) : 0; }
    if (period <= 0 || gm_s8(self + AC_PLAYER_NO) != 0) return;
    static uint32_t n;
    if (++n % (uint32_t)period) return;
    ppc_context keep = *ctx;
    uint32_t k = (n / (uint32_t)period) % 3;
    for (size_t i = 0; i < sizeof pb_queries / sizeof *pb_queries; i++) {
        const pbq_t *q = &pb_queries[i];
        ctx->r[3] = self;
        for (int j = 0; q->args[j] && j < 6; j++) ctx->r[4 + j] = q->args[j] == 'p' ? self : k;
        ctx->f[1].d = ctx->ps1[1] = 1.0; ctx->f[2].d = ctx->ps1[2] = 1.0;
        uint32_t sp = ctx->r[1], lr = ctx->lr;
        q->fn(ctx, base);
        double f1 = ctx->f[1].d; uint64_t fb; memcpy(&fb, &f1, 8);
        rt_log("plbase", "%u %s r3 %08X f1 %016llX sp %s", n, q->name, ctx->r[3], (unsigned long long)fb, ctx->r[1] == sp && ctx->lr == lr ? "ok" : "MOVED");
        *ctx = keep; ctx->r[1] = sp;
    }
    *ctx = keep;
}
