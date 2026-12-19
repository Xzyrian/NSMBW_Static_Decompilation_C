/* gm_d_yoshi.c - daYoshi_c, and the player's fireballs and iceballs: the game's own code in the DOL
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_dol-yoshi.md). 338 functions, 185 of
 * them recompiled only before, 153 from gm_pf_family.c.
 *
 *   0x80040920-0x80041860  daFireBall_Base_c, the fireballs' base class
 *   0x8011A410-0x8011B500  daFireBall_Player_c (PL_FIREBALL)
 *   0x801232B0-0x80124C00  daIceBall_c (ICEBALL)
 *   0x8014B2C0-0x801546C0  daYoshi_c (YOSHI): daPlBase_c's virtuals for him, the states without a
 *                          rider (AloneWait, BlockOut, DamageRun, StartRideOn), the flutter jump,
 *                          the tongue (a state machine of its own: EatNone, Eat, EatMouth, EatOut),
 *                          the fruits and the egg
 *
 * Names: the state IDs and their functions are the game's own strings and tables; the virtuals'
 * come from daPlBase_c's vtable order in NSMBW-Decomp's d_a_player_base.hpp, daIceBall_c's from its
 * source order; the symbol map's (config/symbols.txt); "(by use)" is an inference from what the code
 * does. daPlBase_c's fields have the names of gm_pl_base.c.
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
#define YO_SIZE              6088    /* sizeof(daYoshi_c) */
#define ICE_SIZE             1072    /* sizeof(daIceBall_c) */
#define FB_SIZE              1376    /* sizeof(daFireBall_Player_c) */
#define CC_SIZE              164     /* sizeof(dCc_c) */
#define AC_SIZE              920     /* sizeof(dActor_c) */
#define NOTHING              0x80000000u, 4

/* ---- vt:AC */
#define VT_GET_PLR_NO               108     
#define VT_SET_EAT_TONGUE           128     
#define VT_SET_EAT_TONGUE_OFF       132     
#define VT_SET_EAT_MOUTH            136     
#define VT_SET_EAT_SPIT_OUT         140     
#define VT_SET_EAT_GLUP_DOWN        144     
#define VT_EAT_MOVE                 148     
#define VT_REMOVE_CC                152     

/* ---- vt:SM */
#define VT_SM_EXECUTE_STATE         16      /* sStateMgrIf_c::executeState() */
#define VT_SM_CHANGE_STATE          24      /* sStateMgrIf_c::changeState() */
#define VT_SM_GET_STATE_ID          40      /* sStateMgrIf_c::getStateID() */

/* ---- vt:PL */
#define VT_IS_ITEM_KINOPIO          224     /* daPlBase_c::isItemKinopio() (slot 54) */
#define VT_SET_POWERUP              228     /* daPlBase_c::setPowerup() (slot 55) */
#define VT_GET_SAND_SINK_RATE       260     /* daPlBase_c::getSandSinkRate() (slot 63) */
#define VT_SET_REDUCTION_SCALE      264     /* daPlBase_c::setReductionScale() (slot 64) */
#define VT_INIT_STAMP_REDUCTION     268     /* daPlBase_c::initStampReduction() (slot 65) */
#define VT_CALC_JUMP_DAI_REDUCTION_SCALE 272     /* daPlBase_c::calcJumpDaiReductionScale() (slot 66) */
#define VT_SET_REDUCTION_BOYON      276     /* daPlBase_c::setReductionBoyon() (slot 67) */
#define VT_IS_CHANGE                288     /* daPlBase_c::isChange() (slot 70) */
#define VT_SET_TIME_OVER_DEMO       628     /* daPlBase_c::setTimeOverDemo() (slot 155) */
#define VT_SET_FALL_DOWN_DEMO       632     /* daPlBase_c::setFallDownDemo() (slot 156) */
#define VT_CHANGE_STATE             660     /* daPlBase_c::changeState() (slot 163) */
#define VT_CHECK_WALK_NEXT_ACTION   884     /* daPlBase_c::checkWalkNextAction() (slot 219) */
#define VT_SET_WAIT_ACTION_ANM      888     /* daPlBase_c::setWaitActionAnm() (slot 220) */
#define VT_SET_WALK_ACTION_ANM      892     /* daPlBase_c::setWalkActionAnm() (slot 221) */
#define VT_WALK_ACTION_INIT_WAIT    896     /* daPlBase_c::walkActionInit_Wait() (slot 222) */
#define VT_WALK_ACTION_WAIT         900     /* daPlBase_c::walkAction_Wait() (slot 223) */
#define VT_WALK_ACTION_INIT_MOVE    904     /* daPlBase_c::walkActionInit_Move() (slot 224) */
#define VT_WALK_ACTION_MOVE         908     /* daPlBase_c::walkAction_Move() (slot 225) */
#define VT_CHECK_CROUCH             912     /* daPlBase_c::checkCrouch() (slot 226) */
#define VT_SET_CANCEL_CROUCH        916     /* daPlBase_c::setCancelCrouch() (slot 227) */
#define VT_SET_FALL_ACTION          928     /* daPlBase_c::setFallAction() (slot 230) */
#define VT_GET_GRAVITY_DATA         964     /* daPlBase_c::getGravityData() (slot 239) */
#define VT_IS_STAR                  980     /* daPlBase_c::isStar() (slot 243) */
#define VT_END_STAR                 988     /* daPlBase_c::endStar() (slot 245) */
#define VT_SET_VIRUS_STAR           992     /* daPlBase_c::setVirusStar() (slot 246) */
#define VT_CLEAR_STAR_COUNT         996     /* daPlBase_c::clearStarCount() (slot 247) */
#define VT_GET_STAR_COUNT           1000    /* daPlBase_c::getStarCount() (slot 248) */
#define VT_CALC_STAR_COUNT          1004    /* daPlBase_c::calcStarCount() (slot 249) */
#define VT_IS_NO_DAMAGE             1008    /* daPlBase_c::isNoDamage() (slot 250) */
#define VT_SET_DAMAGE               1012    /* daPlBase_c::setDamage() (slot 251) */
#define VT_SET_JUMP_1020            1020    /* daPlBase_c::setJump() (slot 253) */
#define VT_SET_JUMP_1024            1024    /* daPlBase_c::_setJump() (slot 254) */
#define VT_SET_WAIT_JUMP            1028    /* daPlBase_c::setWaitJump() (slot 255) */
#define VT_CLEAR_JUMP_ACTION_INFO   1036    /* daPlBase_c::clearJumpActionInfo() (slot 257) */
#define VT_SET_LAND_SE              1044    /* daPlBase_c::setLandSE() (slot 259) */
#define VT_SET1_UP_KINOKO_EFFECT    1048    /* daPlBase_c::set1UpKinokoEffect() (slot 260) */
#define VT_SET_FLAG_GET_EFFECT      1052    /* daPlBase_c::setFlagGetEffect() (slot 261) */
#define VT_SET_Z_POSITION_1060      1060    /* daPlBase_c::setZPosition() (slot 263) */
#define VT_SET_Z_POSITION_1064      1064    /* daPlBase_c::setZPosition() (slot 264) */
#define VT_SET_Z_POSITION_DIRECT    1068    /* daPlBase_c::setZPositionDirect() (slot 265) */
#define VT_OFF_Z_POS_SET_NONE       1072    /* daPlBase_c::offZPosSetNone() (slot 266) */
#define VT_START_PLAYER_VOICE       1076    /* daPlBase_c::startPlayerVoice() (slot 267) */
#define VT_HOLD_PLAYER_VOICE        1080    /* daPlBase_c::holdPlayerVoice() (slot 268) */
#define VT_GET_MUKI_ANGLE           1092    /* daPlBase_c::getMukiAngle() (slot 271) */
#define VT_TURN_ANGLE               1096    /* daPlBase_c::turnAngle() (slot 272) */
#define VT_MAX_FALL_SPEED_SET       1100    /* daPlBase_c::maxFallSpeedSet() (slot 273) */
#define VT_SET_DAMAGE2              1104    /* daPlBase_c::setDamage2() (slot 274) */

/* ---- vt:MDL */
#define VT_MDL_SET_FUNBARI_RATE     60      /* dPyMdlBase_c::setFunbariRate() */
#define VT_MDL_GET_JOINT_MTX        80      /* dPyMdlBase_c::getJointMtx() */
#define VT_MDL_SET_ANM              92      /* dPyMdlBase_c::setAnm() */
#define VT_MDL_SET_BODY_ANM         100     /* dPyMdlBase_c::setBodyAnm() */
#define VT_MDL_RELEASE_BODY_ANM     104     /* dPyMdlBase_c::releaseBodyAnm() */
#define VT_MDL_SET_FRAME            132     /* dPyMdlBase_c::setFrame() */
#define VT_MDL_SET_RATE             140     /* dPyMdlBase_c::setRate() */
#define VT_MDL_SET_BODY_RATE        144     /* dPyMdlBase_c::setBodyRate() */

/* ---- daYoshi_c's fields (daPlBase_c's and dActor_c's: the names of gm_pl_base.c; its own from d_a_yoshi.hpp and by use) */
#define AC_UNIQUE_ID                0       /* fBaseID_e mUniqueID */
#define AC_PARAM                    4       /* u32 mParam */
#define AC_VTABLE                   96      /* vtable vtable */
#define AC_POS_X                    172     /* class mVec3_c mPos (x; y, z after it) */
#define AC_POS_Y                    176     /* mPos.y */
#define AC_POS_Z                    180     /* mPos.z */
#define AC_LAST_POS_X               184     /* class mVec3_c mLastPos (x; y, z after it) */
#define AC_LAST_POS_Y               188     /* mLastPos.y */
#define AC_LAST_POS_Z               192     /* mLastPos.z */
#define AC_CENTER_OFFS              208     /* mVec3_c mCenterOffs (first: x) */
#define AC_CENTER_OFFS_Y            212     /* mCenterOffs.y */
#define AC_CENTER_OFFS_Z            216     /* f32 mCenterOffs.z */
#define AC_SCALE                    220     /* mVec3_c mScale (first: x) */
#define AC_SCALE_Y                  224     /* f32 mScale.y */
#define AC_SCALE_Z                  228     /* f32 mScale.z */
#define AC_SPEED_Y                  236     /* mSpeed.y */
#define AC_SPEED_MAX                244     /* mVec3_c mSpeedMax (first: x) */
#define AC_ANGLE_X                  256     /* class mAng3_c mAngle (x; y, z after it) */
#define AC_ANGLE_ANGLE              258     /* mAngle.mAngle */
#define AC_ANGLE_Z                  260     /* mAng mAngle.z (first: mAngle) */
#define AC_SPEED_F                  268     /* float mSpeedF */
#define AC_MAX_SPEED_F              272     /* float mMaxSpeedF */
#define AC_ACCEL_Y                  276     /* float mAccelY */
#define AC_MAX_FALL_SPEED           280     /* float mMaxFallSpeed */
#define AC_ACCEL_F                  284     /* float mAccelF */
#define AC_CC                       328     /* class dCc_c mCc */
#define AC_CC_CC_DATA               356     /* sCcDatNewF mCc.mCcData (first: x) */
#define AC_CC_CC_DATA_BASE_OFFSET_Y 360     /* float mCc.mCcData.mBase.mOffset.y */
#define AC_CC_CC_DATA_BASE_SIZE     364     /* mVec2_POD_c mCc.mCcData.mBase.mSize (first: x) */
#define AC_CC_CC_DATA_BASE_SIZE_Y   368     /* float mCc.mCcData.mBase.mSize.y */
#define AC_CC_CC_DATA_ATTACK        373     /* u8 mCc.mCcData.mAttack */
#define AC_CC_CC_DATA_VS_KIND       376     /* u32 mCc.mCcData.mVsKind */
#define AC_CC_CC_DATA_VS_DAMAGE     380     /* u32 mCc.mCcData.mVsDamage */
#define AC_BC                       492     /* class dBc_c mBc */
#define AC_BC_OWNING_PLR_NO         644     /* s8 mBc.mOwningPlrNo */
#define AC_BC_AMI_LINE              721     /* u8 mBc.mAmiLine */
#define AC_BC_LAYER_2D8             728     /* u8 mBc.mLayer */
#define AC_RC_LINE_KIND             778     /* u8 mRc.mLineKind */
#define AC_RC_LAYER                 782     /* u8 mRc.mLayer */
#define AC_VISIBLE_AREA_SIZE        792     /* mVec2_c mVisibleAreaSize (first: x) */
#define AC_VISIBLE_AREA_SIZE_Y      796     /* mVisibleAreaSize.y */
#define AC_VISIBLE_AREA_OFFSET      800     /* mVec2_c mVisibleAreaOffset (first: x) */
#define AC_VISIBLE_AREA_OFFSET_Y    804     /* mVisibleAreaOffset.y */
#define AC_DIRECTION                840     /* u8 mDirection */
#define AC_EAT_BEHAVIOR             877     /* (by use) u8: what eating it does (0 can not be eaten, 2 / 3 kept in the mouth, 4 / 5 fire / ice) */
#define AC_PLAYER_NO                909     /* s8 mPlayerNo */
#define AC_EXEC_STOP_MASK           910     /* u8 mExecStopMask */
#define AC_LAYER                    911     /* u8 mLayer */
#define PL_KIME_POSE_MODE           1008    /* KimePoseMode_e mKimePoseMode */
#define PL_DEMO_STATE               1012    /* s8 mDemoState */
#define PL_MDL_MNG                  3560    /* dPyMdlMng_c * mpMdlMng */
#define PL_SND_OBJ                  3564    /* class dAudio::SndObjctPly_c mSndObj */
#define PL_KEY                      3748    /* class dAcPyKey_c mKey */
#define PL_MODEL_HEIGHT             4144    /* float mModelHeight */
#define PL_AMI_LAYER                4149    /* u8 mAmiLayer */
#define PL_PLAYER_LAYER             4150    /* u8 mPlayerLayer */
#define PL_NOW_BG_CROSS1            4308    /* u32 mNowBgCross1 */
#define PL_NOW_BG_CROSS2            4312    /* u32 mNowBgCross2 */
#define PL_OLD_BG_CROSS1            4316    /* u32 mOldBgCross1 */
#define PL_AIR_WALK_TIMER           4404    /* int mAirWalkTimer */
#define PL_DEMO_SUBSTATE_TIMER      5212    /* int mDemoSubstateTimer */
#define PL_STATE_MGR                5220    /* class sFStateMgr_c<class daPlBase_c, class sStateMethodUsr_FI_c> mStateMgr */
#define PL_STATE_ARG                5280    /* void * mStateArg */
#define PL_SUBSTATE                 5284    /* int mSubstate */
#define PL_SUBSTATE_TIMER           5288    /* int mSubstateTimer */
#define PL_PRESS_ATTACH_POS_X       5296    /* class mVec3_c mPressAttachPos (x; y, z after it) */
#define PL_PRESS_ATTACH_POS_Y       5300    /* mPressAttachPos.y */
#define PL_1138                     5324    /* float m_1138 */
#define YO_MDL_MNG                  5332    /* dPyMdlMng_c (the Yoshi model) */
#define YO_MDL                      5336    /* dYoshiMdl_c * (mMdlMng.mpMdl) */
#define YO_EAT_STATE_MGR            5344    /* the eating states' manager (EatNone, Eat, EatMouth, EatOut) */
#define YO_EAT_STEP                 5404    /* (by use) int: the eating state's step */
#define YO_EAT_ACTOR_ID             5408    /* (by use) fBaseID_e: the actor on the tongue / in the mouth */
#define YO_RIDER_ID                 5412    /* (d_a_yoshi.hpp: m_94) by use the rider's unique ID, 0 without one */
#define YO_FLUTTER_STEP             5420    /* (by use) u8: the flutter jump - 0 rising, 1 falling, 2 fluttering, 4 done */
#define YO_FLUTTER_OK               5421    /* (by use) u8: the flutter jump may start */
#define YO_A0                       5424    /* int (d_a_yoshi.hpp: m_a0; by use: frames left of the spit / swallow) */
#define YO_EAT_DISABLED             5432    /* (by use) int: the tongue can not be used */
#define YO_MOUTH_DISABLED           5436    /* (by use) int */
#define YO_EAT_DIRECTION            5440    /* (by use) u8 */
#define YO_EAT_PLAYER_NO            5441    /* (by use) s8: -1 none */
#define YO_EAT_CALL                 5444    /* (by use) int: 1 while the eaten actor's callback runs */
#define YO_HIT_STOP_TIMER           5452    /* (by use) int: the swallow animation held */
#define YO_HIT_STOP_STEP            5456    /* (by use) int: 0 off, 1 to start, 2 held */
#define YO_HIT_STOP_RATE            5460    /* (by use) float: the animation's rate to put back */
#define YO_TONGUE_HIT_CC            5464    /* (by use) dCc_c *: the nearest thing the tongue touched this frame */
#define YO_TONGUE_HIT_DIST          5468    /* (by use) float: its distance */
#define YO_TONGUE_HIT_KIND          5472    /* (by use) int: 0 it can not be eaten, 1 it can */
#define YO_FRUIT_COUNT              5476    /* int mFruitCount (5: an egg) */
#define YO_5480                     5480    /* (by use) int: another egg is laid when it is not 0 */
#define YO_SWEAT_RUN_EFFECT         5484    /* (by use) the effect Wm_mr_yssweatrun */
#define YO_SWEAT_EFFECT             5780    /* (by use) the effect Wm_mr_yssweat */
#define YO_TONGUE_HIT_SHOWN         6076    /* (by use) int: the tongue's hit effect made */

/* ---- daPlBase_c */
#define AC_KIND                     908     /* u8 mKind */
#define PL_DAMAGE_INVULN_TIMER      4212    /* int mDamageInvulnTimer */
#define PL_POWERUP_CHANGE_INVULN_TIMER 4216    /* int mPowerupChangeInvulnTimer */
#define PL_POWERUP                  4240    /* PLAYER_POWERUP_e mPowerup */

/* ---- dPyMdlBase_c */
#define MDL_ANM                     40      /* m3d::anmChrBlend_c: the legs' / whole body's animation */
#define MDL_BODY_ANM                96      /* (by use) the body's (the mouth's) animation */
#define MDL_PLAYER_NO               336     /* (by use) u8 */
#define MDL_ANM_ID                  340     /* int: the animation's ID */
#define MDL_BODY_ANM_ID             344     /* (by use) int */
#define MDL_FLAGS                   380     /* (by use) u32 */
#define YMDL_TONGUE_STEP            660     /* (by use) int: 0 the tongue in, 1 going out, 2 going back */
#define YMDL_TONGUE_LENGTH          664     /* (by use) float */

/* ---- daIceBall_c's fields (d_a_iceball.hpp) */
#define AC_POS                      172     /* mVec3_c mPos (first: x) */
#define AC_SPEED                    232     /* mVec3_c mSpeed (first: x) */
#define AC_SPEED_Z                  240     /* f32 mSpeed.z */
#define AC_ACTOR_PROPERTIES         288     /* u32 mActorProperties */
#define AC_CC_AMI_LINE              487     /* u8 mCc.mAmiLine */
#define AC_CC_LAYER                 488     /* u8 mCc.mLayer */
#define AC_BC_FLAGS                 628     /* u32 mBc.mFlags */
#define AC_RC                       732     /* dRc_c mRc (first: vtable) */
#define AC_AREA_NO                  841     /* u8 mAreaNo */
#define AC_EAT_STATE                876     /* (by use) u8: 0 free, 1 on the tongue, 2 in the mouth, 3 spat out */
#define ICE_STATE_MGR               916     /* sFStateMgr_c<dActorState_c, sStateMethodUsr_FI_c> mStateMgr (first: vtable) */
#define ICE_ALIVE_TIMER             976     /* u32 mAliveTimer */
#define ICE_HIT_ENTITY              980     /* u32 mHitEntity */
#define ICE_LIQUID_TYPE             988     /* dBc_c::WATER_TYPE_e mLiquidType */
#define ICE_LIQUID_HEIGHT           992     /* float mLiquidHeight */
#define ICE_START_POS               996     /* mVec3_c mStartPos (first: x) */
#define ICE_START_POS_Y             1000    /* f32 mStartPos.y */
#define ICE_START_POS_Z             1004    /* f32 mStartPos.z */
#define ICE_ALLOCATOR               1008    /* dHeapAllocator_c mAllocator (first: vtable) */
#define ICE_LIGHT_MASK              1036    /* dCircleLightMask_c mLightMask (first: vtable) */
#define ICE_LIGHT_MASK_POS          1040    /* mVec3_c mLightMask.mPos (first: x) */
#define ICE_LIGHT_MASK_POS_Y        1044    /* f32 mLightMask.mPos.y */
#define ICE_LIGHT_MASK_POS_Z        1048    /* f32 mLightMask.mPos.z */
#define ICE_LIGHT_MASK_RADIUS       1052    /* float mLightMask.mRadius */

/* ---- daFireBall_Base_c's fields (dActor_c's, the state manager's) */
#define AC_DELETE_REQUESTED         11      /* bool mDeleteRequested */
#define FB_STATE_MGR                916     /* sFStateMgr_c<dActorState_c, sStateMethodUsr_FI_c> mStateMgr (first: vtable) */

/* ---- daFireBall_Player_c */

/* ---- dCc_c's fields (d_cc.hpp) */
#define CC_OWNER                    4       /* dActor_c * mpOwner */
#define CC_CC_DATA_KIND             44      /* u8 mCcData.mKind */
#define CC_CC_DATA_ATTACK           45      /* u8 mCcData.mAttack */
#define CC_CC_DATA_VS_DAMAGE        52      /* u32 mCcData.mVsDamage */
#define CC_COLL_OFFSET_Y            112     /* float[8] mCollOffsetY */
#define CC_INFO                     161     /* u8 mInfo */

/* ---- dActor_c's fields (d_actor.hpp) */
#define AC_PROF_NAME                8       /* ProfileName mProfName */
#define AC_EAT_OWNER_ID             872     /* (by use) fBaseID_e: the Yoshi that eats the actor */

/* ---- daPlBase_c::Status_e (NSMBW-Decomp): what isStatus / onStatus / offStatus take */
#define STATUS_CAN_EXECUTE          1       
#define STATUS_NO_ANIM              2       
#define STATUS_DISABLE_STATE_CHANGE 3       
#define STATUS_OUT_OF_PLAY          4       
#define STATUS_STUNNED              6       
#define STATUS_JUMP                 10      
#define STATUS_STAR_JUMP            12      
#define STATUS_KANI_JUMP            13      
#define STATUS_SINK_SAND_JUMP       14      
#define STATUS_SIT_JUMP             15      
#define STATUS_SLOPE_HEAD_PUSH_L    26      
#define STATUS_SLOPE_HEAD_PUSH_R    27      
#define STATUS_HIP_ATTACK_FALL      28      
#define STATUS_PRESS_ATTACH         34      
#define STATUS_SLIP_ACTIVE          48      
#define STATUS_JUMP_DAI_COOLDOWN    77      
#define STATUS_51                   81      
#define STATUS_53                   83      
#define STATUS_EXTRA_PUSH_FORCE     93      
#define STATUS_62                   98      
#define STATUS_GOAL_POLE_TOUCHED    101     
#define STATUS_6C                   108     
#define STATUS_GOAL_POLE_NOT_GOAL_NO_MOVE 111     
#define STATUS_77                   119     
#define STATUS_78                   120     
#define STATUS_7A                   122     
#define STATUS_7E                   126     
#define STATUS_80                   128     
#define STATUS_82                   130     
#define STATUS_84                   132     
#define STATUS_88                   136     
#define STATUS_QUAKE_BIG            139     
#define STATUS_QUAKE_SMALL          140     
#define STATUS_8D                   141     
#define STATUS_91                   145     
#define STATUS_96                   150     
#define STATUS_97                   151     
#define STATUS_9E                   158     
#define STATUS_CAN_SPIN             159     
#define STATUS_A0                   160     
#define STATUS_A4                   164     
#define STATUS_A7                   167     
#define STATUS_A8                   168     
#define STATUS_AA                   170     
#define STATUS_AB                   171     
#define STATUS_HIP_ATTACK           174     
#define STATUS_B3                   179     
#define STATUS_B8                   184     
#define STATUS_DISPLAY_OUT_DEAD     185     
#define STATUS_INVISIBLE            187     
#define STATUS_BE                   190     
#define STATUS_C4                   196     

/* ---- .sbss */
#define DAPYMNG_C_MSTOPTIMERINFO    0x80429CD8u /* mStopTimerInfo__9daPyMng_c */
#define D_80429CF8                  0x80429CF8u /* (sbss, by use) */
#define DAUDIO_G_PSNDOBJMAP         0x80429D60u /* g_pSndObjMap__6dAudio */
#define DBG_C_M_BG_P                0x80429DD0u /* m_bg_p__5dBg_c */
#define DCD_C_M_INSTANCE            0x80429E98u /* m_instance__5dCd_c */
#define DEFFACTORMNG_C_M_INSTANCE   0x80429EE8u /* m_instance__14dEffActorMng_c */
#define DENEMYMNG_C_M_INSTANCE      0x80429F10u /* m_instance__11dEnemyMng_c */
#define DQUAKE_C_M_INSTANCE         0x8042A008u /* m_instance__8dQuake_c */
#define DSCSTAGE_C_M_INSTANCE       0x8042A1C8u /* m_instance__10dScStage_c */

/* ---- .bss */
#define D_80353F00                  0x80353F00u /* (bss, by use) */
#define SID_FB_MOVE                 0x80353F0Cu /* daFireBall_Base_c::StateID_Move */
#define SID_FB_KILL                 0x80353F4Cu /* daFireBall_Base_c::StateID_Kill */
#define SID_FB_EAT_IN               0x80353F8Cu /* daFireBall_Base_c::StateID_EatIn */
#define SID_FB_EAT_NOW              0x80353FCCu /* daFireBall_Base_c::StateID_EatNow */
#define DPLAYER_STATEID_NONE        0x8035421Cu /* StateID_None__7dPlayer */
#define DPLAYER_STATEID_WALK        0x8035425Cu /* StateID_Walk__7dPlayer */
#define DPLAYER_STATEID_JUMP        0x8035429Cu /* StateID_Jump__7dPlayer */
#define D_803542DC                  0x803542DCu /* (bss, by use) */
#define D_8035431C                  0x8035431Cu /* (bss, by use) */
#define D_8035435C                  0x8035435Cu /* (bss, by use) */
#define D_8035439C                  0x8035439Cu /* (bss, by use) */
#define D_803543DC                  0x803543DCu /* (bss, by use) */
#define D_8035441C                  0x8035441Cu /* (bss, by use) */
#define D_8035445C                  0x8035445Cu /* (bss, by use) */
#define D_8035455C                  0x8035455Cu /* (bss, by use) */
#define D_803545DC                  0x803545DCu /* (bss, by use) */
#define D_8035476C                  0x8035476Cu /* (bss, by use) */
#define DPYMDLMNG_C_M_HIO           0x80370DA0u /* m_hio__11dPyMdlMng_c */
#define D_80375440                  0x80375440u /* (bss, by use) */
#define D_80375540                  0x80375540u /* (bss, by use) */
#define D_80375550                  0x80375550u /* (bss, by use) */
#define D_80375560                  0x80375560u /* (bss, by use) */
#define SID_FP_MOVE                 0x8037556Cu /* daFireBall_Player_c::StateID_Move */
#define D_80375AA8                  0x80375AA8u /* (bss, by use) */
#define D_80375AB8                  0x80375AB8u /* (bss, by use) */
#define SID_ICE_FIRE_MOVE           0x80375AD8u /* daIceBall_c::StateID_FireMove */
#define SID_ICE_MOVE                0x80375B18u /* daIceBall_c::StateID_Move */
#define SID_ICE_EAT_IN              0x80375B58u /* daIceBall_c::StateID_EatIn */
#define SID_ICE_EAT_NOW             0x80375B98u /* daIceBall_c::StateID_EatNow */
#define SID_ICE_KILL                0x80375BD8u /* daIceBall_c::StateID_Kill */
#define D_80376AB8                  0x80376AB8u /* (bss, by use) */
#define SID_ALONE_WAIT              0x80376AC8u /* daYoshi_c::StateID_AloneWait */
#define SID_BLOCK_OUT               0x80376B08u /* daYoshi_c::StateID_BlockOut */
#define SID_DAMAGE_RUN              0x80376B48u /* daYoshi_c::StateID_DamageRun */
#define SID_START_RIDE_ON           0x80376B88u /* daYoshi_c::StateID_StartRideOn */
#define SID_WALK                    0x80376BC4u /* daYoshi_c::StateID_Walk */
#define SID_JUMP                    0x80376C04u /* daYoshi_c::StateID_Jump */
#define SID_FALL                    0x80376C44u /* daYoshi_c::StateID_Fall */
#define SID_LAND                    0x80376C84u /* daYoshi_c::StateID_Land */
#define SID_CROUCH                  0x80376CC4u /* daYoshi_c::StateID_Crouch */
#define SID_SIT_JUMP                0x80376D04u /* daYoshi_c::StateID_SitJump */
#define SID_SLIP                    0x80376D44u /* daYoshi_c::StateID_Slip */
#define SID_TURN                    0x80376D84u /* daYoshi_c::StateID_Turn */
#define SID_HIP_ATTACK              0x80376DC4u /* daYoshi_c::StateID_HipAttack */
#define SID_FUNSUI                  0x80376E04u /* daYoshi_c::StateID_Funsui */
#define SID_CLOUD                   0x80376E44u /* daYoshi_c::StateID_Cloud */
#define SID_EAT_NONE                0x80376E88u /* daYoshi_c::StateID_EatNone */
#define SID_EAT                     0x80376EC8u /* daYoshi_c::StateID_Eat */
#define SID_EAT_OUT                 0x80376F08u /* daYoshi_c::StateID_EatOut */
#define SID_EAT_MOUTH               0x80376F48u /* daYoshi_c::StateID_EatMouth */
#define DSTATEBASE_C_MNOSTATE       0x80377A04u /* mNoState__12dStateBase_c */

/* ---- .data */
#define D_802FEAF8                  0x802FEAF8u /* (data, by use) */
#define VTBL_daFireBall_Base_c      0x80306A20u /* daFireBall_Base_c's vtable */
#define PMF_FB_MOVE                 0x80306B60u /* daFireBall_Base_c::StateID_Move's finalize / execute / initialize (member function pointers) */
#define PMF_FB_KILL                 0x80306B84u /* daFireBall_Base_c::StateID_Kill's finalize / execute / initialize (member function pointers) */
#define PMF_FB_EAT_IN               0x80306BA8u /* daFireBall_Base_c::StateID_EatIn's finalize / execute / initialize (member function pointers) */
#define PMF_FB_EAT_NOW              0x80306BCCu /* daFireBall_Base_c::StateID_EatNow's finalize / execute / initialize (member function pointers) */
#define D_80306C78                  0x80306C78u /* (data, by use) */
#define D_803089B0                  0x803089B0u /* (data, by use) */
#define DCIRCLELIGHTMASK_C___VT     0x80317860u /* __vt__18dCircleLightMask_c */
#define G_PROFILE_PL_FIREBALL       0x80323D18u /* g_profile_PL_FIREBALL */
#define VTBL_daFireBall_Player_c    0x80323D38u /* daFireBall_Player_c's vtable */
#define PMF_FP_MOVE                 0x80323E8Cu /* daFireBall_Player_c::StateID_Move's finalize / execute / initialize (member function pointers) */
#define VTBL_SF_STATE_VID_DA_FIRE_BALL_PLAYER 0x80323ED4u /* sFStateVirtualID_c<daFireBall_Player_c>'s vtable */
#define D_80324760                  0x80324760u /* (data, by use) */
#define VTBL_daIceBall_c            0x80324770u /* daIceBall_c's vtable */
#define PMF_ICE_FIRE_MOVE           0x80324864u /* daIceBall_c::StateID_FireMove's finalize / execute / initialize (member function pointers) */
#define PMF_ICE_MOVE                0x80324888u /* daIceBall_c::StateID_Move's finalize / execute / initialize (member function pointers) */
#define PMF_ICE_EAT_IN              0x803248ACu /* daIceBall_c::StateID_EatIn's finalize / execute / initialize (member function pointers) */
#define PMF_ICE_EAT_NOW             0x803248D0u /* daIceBall_c::StateID_EatNow's finalize / execute / initialize (member function pointers) */
#define PMF_ICE_KILL                0x803248F4u /* daIceBall_c::StateID_Kill's finalize / execute / initialize (member function pointers) */
#define VTBL_SF_STATE_ID_DA_ICE_BALL 0x803249A8u /* sFStateID_c<daIceBall_c>'s vtable */
#define G_PROFILE_YOSHI             0x80326708u /* g_profile_YOSHI */
#define D_80326738                  0x80326738u /* (data, by use) */
#define VTBL_daYoshi_c              0x80326794u /* daYoshi_c's vtable */
#define VTBL_SF_STATE_MGR_DA_YOSHI  0x80326BE8u /* sFStateMgr_c<daYoshi_c>'s vtable */
#define VTBL_S_STATE_MGR_DA_YOSHI   0x80326C18u /* sStateMgr_c<daYoshi_c>'s vtable */
#define VTBL_SF_STATE_FCT_DA_YOSHI  0x80326C48u /* sFStateFct_c<daYoshi_c>'s vtable */
#define VTBL_SF_STATE_DA_YOSHI      0x80326C60u /* sFState_c<daYoshi_c>'s vtable */
#define PMF_ALONE_WAIT              0x80326D08u /* daYoshi_c::StateID_AloneWait's finalize / execute / initialize (member function pointers) */
#define PMF_BLOCK_OUT               0x80326D2Cu /* daYoshi_c::StateID_BlockOut's finalize / execute / initialize (member function pointers) */
#define PMF_DAMAGE_RUN              0x80326D50u /* daYoshi_c::StateID_DamageRun's finalize / execute / initialize (member function pointers) */
#define PMF_START_RIDE_ON           0x80326D74u /* daYoshi_c::StateID_StartRideOn's finalize / execute / initialize (member function pointers) */
#define PMF_WALK                    0x80326D98u /* daYoshi_c::StateID_Walk's finalize / execute / initialize (member function pointers) */
#define PMF_JUMP                    0x80326DBCu /* daYoshi_c::StateID_Jump's finalize / execute / initialize (member function pointers) */
#define PMF_FALL                    0x80326DE0u /* daYoshi_c::StateID_Fall's finalize / execute / initialize (member function pointers) */
#define PMF_LAND                    0x80326E04u /* daYoshi_c::StateID_Land's finalize / execute / initialize (member function pointers) */
#define PMF_CROUCH                  0x80326E28u /* daYoshi_c::StateID_Crouch's finalize / execute / initialize (member function pointers) */
#define PMF_SIT_JUMP                0x80326E4Cu /* daYoshi_c::StateID_SitJump's finalize / execute / initialize (member function pointers) */
#define PMF_SLIP                    0x80326E70u /* daYoshi_c::StateID_Slip's finalize / execute / initialize (member function pointers) */
#define PMF_TURN                    0x80326E94u /* daYoshi_c::StateID_Turn's finalize / execute / initialize (member function pointers) */
#define PMF_HIP_ATTACK              0x80326EB8u /* daYoshi_c::StateID_HipAttack's finalize / execute / initialize (member function pointers) */
#define PMF_FUNSUI                  0x80326EDCu /* daYoshi_c::StateID_Funsui's finalize / execute / initialize (member function pointers) */
#define PMF_CLOUD                   0x80326F00u /* daYoshi_c::StateID_Cloud's finalize / execute / initialize (member function pointers) */
#define PMF_EAT_NONE                0x80326F24u /* daYoshi_c::StateID_EatNone's finalize / execute / initialize (member function pointers) */
#define PMF_EAT                     0x80326F48u /* daYoshi_c::StateID_Eat's finalize / execute / initialize (member function pointers) */
#define PMF_EAT_OUT                 0x80326F6Cu /* daYoshi_c::StateID_EatOut's finalize / execute / initialize (member function pointers) */
#define PMF_EAT_MOUTH               0x80326F90u /* daYoshi_c::StateID_EatMouth's finalize / execute / initialize (member function pointers) */
#define VTBL_SF_STATE_VID_DA_YOSHI  0x803271BCu /* sFStateVirtualID_c<daYoshi_c>'s vtable */
#define VTBL_SF_STATE_ID_DA_YOSHI   0x803271F0u /* sFStateID_c<daYoshi_c>'s vtable */
#define VTBL_MEF_LEVELEFFECT_C      0x80329958u /* __vt__Q23mEf13levelEffect_c */

/* ---- .rodata */
#define D_802EE840                  0x802EE840u /* (rodata, by use) */
#define D_802EE868                  0x802EE868u /* (rodata, by use) */
#define D_802EEEF0                  0x802EEEF0u /* (rodata, by use) */
#define D_802EEF68                  0x802EEF68u /* (rodata, by use) */
#define D_802EEFE0                  0x802EEFE0u /* (rodata, by use) */
#define D_802F4C08                  0x802F4C08u /* (rodata, by use) */
#define D_802F4C30                  0x802F4C30u /* (rodata, by use) */
#define D_802F4C58                  0x802F4C58u /* (rodata, by use) */
#define D_802F4D00                  0x802F4D00u /* (rodata, by use) */
#define D_802F4D58                  0x802F4D58u /* (rodata, by use) */
#define D_802F57F0                  0x802F57F0u /* (rodata, by use) */
#define D_802F5868                  0x802F5868u /* (rodata, by use) */
#define D_802F5898                  0x802F5898u /* (rodata, by use) */
#define D_802F58F8                  0x802F58F8u /* (rodata, by use) */

/* ---- constants */
#define D_8042B840                  0x8042B840u /* (sdata2, by use) */
#define MARIOJUMPMAX                0x8042B848u /* MarioJumpMax */
#define MARIODESCENTRATE            0x8042B864u /* MarioDescentRate */
#define D_8042C1A0                  0x8042C1A0u /* (sdata2, by use) */
#define DPYMDLBASE_C_SCWATERCROUCHANMSPEED 0x8042CA70u /* scWaterCrouchAnmSpeed__12dPyMdlBase_c */
#define D_8042D4F0                  0x8042D4F0u /* (sdata2, by use) */
#define D_8042D6A8                  0x8042D6A8u /* (sdata2, by use) */
#define D_8042D6C0                  0x8042D6C0u /* (sdata2, by use) */
#define D_8042D6C8                  0x8042D6C8u /* (sdata2, by use) */
#define D_8042DA34                  0x8042DA34u /* (sdata2, by use) */
#define D_8042DA40                  0x8042DA40u /* (sdata2, by use) */

/* ---- the float constants */
#define F_NEG_4                     0x8042B728u /* -4f */
#define F_NEG_0_4375                0x8042B72Cu /* -0.4375f */
#define F_0                         0x8042B730u /* 0f */
#define F_64                        0x8042B734u /* 64f */
#define F_32                        0x8042B738u /* 32f */
#define F_120                       0x8042B73Cu /* 120f */
#define F_5500                      0x8042B740u /* 5500f */
#define F_1                         0x8042B744u /* 1f */
#define F_0_6                       0x8042B748u /* 0.6f */
#define F_3_5                       0x8042B84Cu /* 3.5f */
#define F_2_3                       0x8042B850u /* 2.3f */
#define F_70                        0x8042D058u /* 70f */
#define F_0_D4E0                    0x8042D4E0u /* 0f */
#define F_2000                      0x8042D4E4u /* 2000f */
#define F_NEG_1800                  0x8042D4E8u /* -1800f */
#define F_4                         0x8042D4F8u /* 4f */
#define F_5500_D4FC                 0x8042D4FCu /* 5500f */
#define F_NEG_3                     0x8042D500u /* -3f */
#define F_10                        0x8042D504u /* 10f */
#define F_3                         0x8042D508u /* 3f */
#define F_1_D50C                    0x8042D50Cu /* 1f */
#define D_I2F                       0x8042D510u /* 2^52 + 2^31 (int -> float) */
#define F_0_D670                    0x8042D670u /* 0f */
#define F_4_D674                    0x8042D674u /* 4f */
#define F_6                         0x8042D678u /* 6f */
#define F_10_D67C                   0x8042D67Cu /* 10f */
#define F_3_D680                    0x8042D680u /* 3f */
#define F_2000_D684                 0x8042D684u /* 2000f */
#define F_NEG_1800_D688             0x8042D688u /* -1800f */
#define F_64_D68C                   0x8042D68Cu /* 64f */
#define F_32_D690                   0x8042D690u /* 32f */
#define F_2                         0x8042D694u /* 2f */
#define F_6500                      0x8042D698u /* 6500f */
#define F_1_D69C                    0x8042D69Cu /* 1f */
#define F_0_6_D6A0                  0x8042D6A0u /* 0.6f */
#define F_NEG_0_4375_D6B0           0x8042D6B0u /* -0.4375f */
#define F_NEG_4_D6B4                0x8042D6B4u /* -4f */
#define F_NEG_3_D6B8                0x8042D6B8u /* -3f */
#define F_3_7                       0x8042D6D0u /* 3.7f */
#define F_NEG_0_15                  0x8042D6D4u /* -0.15f */
#define F_0_04                      0x8042D6D8u /* 0.04f */
#define F_0_DA18                    0x8042DA18u /* 0f */
#define F_20                        0x8042DA1Cu /* 20f */
#define F_32_DA20                   0x8042DA20u /* 32f */
#define F_31                        0x8042DA24u /* 31f */
#define F_0_5                       0x8042DA28u /* 0.5f */
#define F_NEG_4_DA2C                0x8042DA2Cu /* -4f */
#define F_NEG_0_15_DA30             0x8042DA30u /* -0.15f */
#define F_3072                      0x8042DA38u /* 3072f */
#define F_NEG_3_DA48                0x8042DA48u /* -3f */
#define F_2_DA4C                    0x8042DA4Cu /* 2f */
#define F_0_3                       0x8042DA50u /* 0.3f */
#define F_10_DA54                   0x8042DA54u /* 10f */
#define F_0_01                      0x8042DA58u /* 0.01f */
#define F_4_5                       0x8042DA5Cu /* 4.5f */
#define F_NEG_0_5                   0x8042DA60u /* -0.5f */
#define F_5                         0x8042DA64u /* 5f */
#define F_2_5                       0x8042DA68u /* 2.5f */
#define F_1_5                       0x8042DA6Cu /* 1.5f */
#define F_4_DA70                    0x8042DA70u /* 4f */
#define F_8                         0x8042DA74u /* 8f */
#define F_0_7                       0x8042DA78u /* 0.7f */
#define F_2_8                       0x8042DA7Cu /* 2.8f */
#define F_0_24                      0x8042DA80u /* 0.24f */
#define F_0_18                      0x8042DA84u /* 0.18f */
#define F_NEG_2                     0x8042DA88u /* -2f */
#define F_0_05                      0x8042DA8Cu /* 0.05f */
#define F_NEG_1                     0x8042DA90u /* -1f */
#define F_0_07                      0x8042DA94u /* 0.07f */
#define F_0_2                       0x8042DA98u /* 0.2f */
#define F_2_4                       0x8042DA9Cu /* 2.4f */
#define F_3_DAA0                    0x8042DAA0u /* 3f */
#define F_0_1                       0x8042DAA4u /* 0.1f */
#define F_1_DAA8                    0x8042DAA8u /* 1f */
#define F_9                         0x8042DAACu /* 9f */
#define F_15                        0x8042DAB0u /* 15f */
#define F_27                        0x8042DAB4u /* 27f */
#define F_28                        0x8042DAB8u /* 28f */
#define F_44                        0x8042DABCu /* 44f */
#define F_45                        0x8042DAC0u /* 45f */
#define F_256                       0x8042DAC4u /* 256f */
#define F_NEG_10                    0x8042DAC8u /* -10f */
#define F_700                       0x8042DACCu /* 700f */
#define F_NEG_2900                  0x8042DAD0u /* -2900f */
#define D_I2F_DAD8                  0x8042DAD8u /* 2^52 + 2^31 (int -> float) */
#define F_4096                      0x8042DAE0u /* 4096f */
#define F_16                        0x8042DAE4u /* 16f */
#define F_50                        0x8042DAE8u /* 50f */
#define F_130                       0x8042DAECu /* 130f */

/* ---- strings */
#define STR_WM_MR_FIREBALL_HIT      0x80306A08u /* "Wm_mr_fireball_hit" */
#define STR_WM_MR_FIREBALL_HIT_3D24 0x80323D24u /* "Wm_mr_fireball_hit" */
#define STR_WM_MR_YSSWEATRUN        0x80326714u /* "Wm_mr_yssweatrun" */
#define STR_WM_MR_YSSWEAT           0x80326728u /* "Wm_mr_yssweat" */
#define STR_WM_MR_YSTONGUEHIT       0x80326780u /* "Wm_mr_ystonguehit" */

/* ---- functions passed by address */
#define FN_800418C0                 0x800418C0u /* (a function: a callback) */
#define FN_8011A410                 0x8011A410u /* (a function: a callback) */
#define FN_8011B1B0                 0x8011B1B0u /* (a function: a callback) */
#define FN_80124A80                 0x80124A80u /* (a function: a callback) */
#define FN_80154300                 0x80154300u /* (a function: a callback) */
#define FN_80154360                 0x80154360u /* (a function: a callback) */

static void yo_selftest(GM_CTX);            /* (below: RT_GM_SELFTEST=yoshi) */

/* 0x80040920: (by use): a leaf */
static void yo_40920(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}
/* 0x80040930: (by use): a leaf */
static void yo_40930(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}
/* 0x80040940: (by use): a leaf */
static void yo_40940(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}
/* 0x80040950: (by use): a leaf */
static void yo_40950(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}
/* 0x80040960: daFireBall_Base_c::create() */
static void yo_fb_create(GM_CTX) {
    I2_FN(0x80040960u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + 276);
    VCALL(12, 0x80040984u);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 272);
        VCALL(12, 0x800409B0u);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE);
            R(4) = gm_u32(DCD_C_M_INSTANCE);
            R(0) = gm_u8(R(3) + 4622);
            R(0) = R(0) * 944;
            R(3) = R(4) + R(0);
            if (CMPS(R(0) = gm_u32(R(3) + 44), 0) == 0) {
                R(3) = 0;
            }
            R(4) = R(31) + AC_POS;
            BL(0x800409F8u, hle_fn_8008E770);
            gm_set_u8(R(31) + AC_AREA_NO, R(3));
            R(3) = R(31);
            R(12) = gm_u32(R(31) + AC_VTABLE);
            R(12) = gm_u32(R(12) + 280);
            VCALL(12, 0x80040A10u);
            R(12) = gm_u32(R(31) + AC_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 284);
            VCALL(12, 0x80040A24u);
            R(4) = gm_u32(R(31) + AC_ACTOR_PROPERTIES);
            R(0) = 4;
            LFS(0, F_0);
            R(3) = R(31) + 1004;
            R(4) = R(4) | 0x80u;
            gm_set_u32(R(31) + AC_ACTOR_PROPERTIES, R(4));
            R(4) = R(31) + 976;
            R(5) = 2;
            STFS(R(31) + AC_CENTER_OFFS, 0);
            STFS(R(31) + AC_CENTER_OFFS_Y, 0);
            STFS(R(31) + AC_CENTER_OFFS_Z, 0);
            gm_set_u8(R(31) + AC_EAT_BEHAVIOR, R(0));
            R(12) = gm_u32(R(31) + 1004);
            R(12) = gm_u32(R(12) + 8);
            VCALL(12, 0x80040A64u);
            LFS(1, R(31) + AC_POS);
            R(4) = R(31) + 1048;
            LFS(2, R(31) + AC_POS_Y);
            R(3) = gm_u8(R(31) + AC_LAYER);
            BL(0x80040A78u, hle_checkWater__5dBc_cFffUcPf);
            LFS(2, R(31) + AC_POS);
            LFS(1, R(31) + AC_POS_Y);
            R(4) = SID_FB_MOVE;
            LFS(0, R(31) + AC_POS_Z);
            gm_set_u32(R(31) + 1040, R(3));
            R(3) = R(31) + FB_STATE_MGR;
            STFS(R(31) + 1052, 2);
            STFS(R(31) + 1056, 1);
            STFS(R(31) + 1060, 0);
            R(12) = gm_u32(R(31) + FB_STATE_MGR);
            R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
            VCALL(12, 0x80040AB0u);
            R(3) = 1;
        } else {
            R(3) = R(31);
            BL(0x800409C0u, hle_Delete__7fBase_cFv);
            R(3) = 0;
        }
    } else {
        R(3) = R(31);
        BL(0x80040994u, hle_Delete__7fBase_cFv);
        R(3) = 0;
    }
}
/* 0x80040AD0: (by use): a leaf */
static void yo_40AD0(GM_CTX) {
    R(3) = 1;
}
/* 0x80040AE0: (by use): a leaf */
static void yo_40AE0(GM_CTX) {
    R(3) = 1;
}
/* 0x80040AF0: (by use): a leaf */
static void yo_40AF0(GM_CTX) {
    /* (empty) */
}
/* 0x80040B00: daFireBall_Base_c::preExecute() */
static void yo_fb_preExecute(GM_CTX) {
    I2_FN(0x80040B00u);
    NV_R(30, R(3));
    BL(0x80040B1Cu, hle_beforeExecute__13dStageActor_cFv);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(0) = gm_u8(R(30) + AC_DELETE_REQUESTED), 0) == 0) {
            if (CMPS(R(0) = gm_u32(R(30) + 1032), 0) != 0) {
                R(12) = gm_u32(R(30) + FB_STATE_MGR);
                R(3) = R(30) + FB_STATE_MGR;
                R(12) = gm_u32(R(12) + VT_SM_GET_STATE_ID);
                VCALL(12, 0x80040B60u);
                R(12) = gm_u32(R(3));
                NV_R(31, GM_HA(SID_FB_KILL));
                R(4) = SID_FB_KILL;
                R(12) = gm_u32(R(12) + 20);
                VCALL(12, 0x80040B78u);
                R(0) = 0u - R(3);
                R(0) = R(0) | R(3);
                if (CMPS(R(0) = R(0) >> 31, 0) == 0) {
                    R(12) = gm_u32(R(30) + FB_STATE_MGR);
                    R(3) = R(30) + FB_STATE_MGR;
                    R(4) = SID_FB_KILL;
                    R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
                    VCALL(12, 0x80040BA0u);
                }
            }
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x80040BC0: sStateMgr_c<dActorState_c>::getStateID() const */
static void yo_stmgr_getStateID_40BC0(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80040BD0: daFireBall_Base_c::execute() */
static void yo_fb_execute(GM_CTX) {
    I2_FN(0x80040BD0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_STATE_MGR);
    R(12) = gm_u32(R(12) + VT_SM_EXECUTE_STATE);
    ctx->ctr = R(12);
    R(3) = R(3) + FB_STATE_MGR;
    BCTRL(0x80040BFCu);
    R(12) = gm_u32(R(30) + AC_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 288);
    VCALL(12, 0x80040C10u);
    if (CMPU(R(0) = gm_u8(R(30) + AC_EAT_STATE), 2) != 0) {
        R(12) = gm_u32(R(30) + FB_STATE_MGR);
        R(3) = R(30) + FB_STATE_MGR;
        R(12) = gm_u32(R(12) + VT_SM_GET_STATE_ID);
        VCALL(12, 0x80040C30u);
        R(12) = gm_u32(R(3));
        R(4) = SID_FB_KILL;
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x80040C48u);
        R(0) = 0u - R(3);
        R(0) = R(0) | R(3);
        if (CMPS(R(0) = R(0) >> 31, 0) == 0) {
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 292);
            VCALL(12, 0x80040C6Cu);
            R(3) = R(30);
            BL(0x80040C74u, hle_fn_80040F70);
            NV_R(31, gm_u32(R(30) + 1040));
            R(4) = R(30) + 1048;
            LFS(1, R(30) + AC_POS);
            LFS(2, R(30) + AC_POS_Y);
            R(3) = gm_u8(R(30) + AC_LAYER);
            BL(0x80040C8Cu, hle_checkWater__5dBc_cFffUcPf);
            gm_set_u32(R(30) + 1040, R(3));
            if (CMPS(R(3), 1) != 0) {
                if (CMPS(R(3), 2) != 0) {
                    if (CMPS(R(3), 3) != 0) {
                        if (CMPS(R(3), 4) == 0 && CMPS(R(31), 0) == 0) {
                            R(12) = gm_u32(R(30) + AC_VTABLE);
                            R(3) = R(30);
                            LFS(1, R(30) + 1048);
                            R(12) = gm_u32(R(12) + 304);
                            VCALL(12, 0x80040D3Cu);
                        }
                    } else if (CMPS(R(31), 0) == 0) {
                        R(12) = gm_u32(R(30) + AC_VTABLE);
                        R(3) = R(30);
                        LFS(1, R(30) + 1048);
                        R(12) = gm_u32(R(12) + 300);
                        VCALL(12, 0x80040D10u);
                    }
                } else if (CMPS(R(31), 0) == 0) {
                    R(12) = gm_u32(R(30) + AC_VTABLE);
                    R(3) = R(30);
                    LFS(1, R(30) + AC_POS_Y);
                    R(12) = gm_u32(R(12) + 296);
                    VCALL(12, 0x80040CE4u);
                }
            } else if (CMPS(R(31), 0) == 0) {
                R(12) = gm_u32(R(30) + AC_VTABLE);
                R(3) = R(30);
                LFS(1, R(30) + 1048);
                R(12) = gm_u32(R(12) + 296);
                VCALL(12, 0x80040CB8u);
            }
        }
    }
    R(3) = R(30);
    BL(0x80040D44u, hle_fn_80040DE0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
    } else {
        R(0) = 1;
        gm_set_u32(R(30) + 1032, R(0));
        R(3) = 1;
    }
}
/* 0x80040D70: (by use): a leaf */
static void yo_40D70(GM_CTX) {
    /* (empty) */
}
/* 0x80040D80: (by use): calls fn_800944F0 */
static void yo_40D80(GM_CTX) {
    R(3) = R(3) + 172;
    hle_fn_800944F0(ctx, base);
}
/* 0x80040D90: daFireBall_Base_c::draw() */
static void yo_fb_draw(GM_CTX) {
    I2_FN(0x80040D90u);
    LWZU(12, 3, R(3) + 1004);
    R(12) = gm_u32(R(12) + 16);
    VCALL(12, 0x80040DACu);
    R(3) = 1;
}
/* 0x80040DC0: daFireBall_Base_c::deleteReady() */
static void yo_fb_deleteReady(GM_CTX) {
    /* (empty) */
}
/* 0x80040DD0: daFireBall_Base_c::doDelete() */
static void yo_fb_doDelete(GM_CTX) {
    R(3) = 1;
}
/* 0x80040DE0: (by use) on a daFireBall_Base_c: calls screenCullCheck, outOfZone */
static void yo_40DE0(GM_CTX) {
    I2_FN(0x80040DE0u);
    const gptr sp = gm_frame_sp;
    LFS(1, F_64);
    R(5) = sp + 8;
    LFS(0, F_32);
    NV_R(31, GM_HA(D_802EE868));
    R(4) = D_802EE868;
    NV_R(30, R(3));
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    R(6) = gm_u8(R(3) + AC_AREA_NO);
    R(3) = R(3) + AC_POS;
    BL(0x80040E28u, hle_screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc);
    if (CMPS(R(3), 0) != 0
        || (R(6) = gm_u8(R(30) + AC_AREA_NO),
            R(3) = R(30),
            R(4) = R(30) + AC_POS,
            R(5) = D_802EE868,
            BL(0x80040E44u, hle_outOfZone__13dStageActor_cF7Point3dPfUc),
            CMPS(R(3), 0) != 0)) {
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x80040E70: (by use): calls set */
static void yo_40E70(GM_CTX) {
    I2_FN(0x80040E70u);
    R(7) = D_802EE840;
    R(5) = D_802EE840;
    NV_R(31, R(3));
    R(6) = D_802EE840 + 12;
    R(7) = D_802EE840 + 24;
    R(4) = R(31);
    R(3) = R(3) + 492;
    BL(0x80040EA4u, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    R(0) = R(31) + 732;
    gm_set_u32(R(31) + 572, R(0));
}
/* 0x80040EC0: (by use) on a daFireBall_Player_c: calls createEffect_change */
static void yo_40EC0(GM_CTX) {
    I2_FN(0x80040EC0u);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    NV_R(31, R(3));
    R(3) = STR_WM_MR_FIREBALL_HIT;
    R(5) = R(31) + AC_POS;
    BL(0x80040EF0u, hle_createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(0) = 1;
    gm_set_u32(R(31) + 1032, R(0));
}
/* 0x80040F10: daFireBall_Base_c::setEatTongue() */
static void yo_fb_setEatTongue(GM_CTX) {
    I2_FN(0x80040F10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_REMOVE_CC);
    VCALL(12, 0x80040F34u);
    R(12) = gm_u32(R(31) + FB_STATE_MGR);
    R(3) = R(31) + FB_STATE_MGR;
    R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
    R(4) = SID_FB_EAT_IN;
    VCALL(12, 0x80040F50u);
}
/* 0x80040F70: (by use) on a daFireBall_Base_c: a leaf */
static void yo_40F70(GM_CTX) {
    I2_FN(0x80040F70u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    LFS(2, R(3) + AC_POS_Z);
    R(12) = gm_u32(R(12) + 308);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    VCALL(12, 0x80040FACu);
    LFS(3, sp + 8);
    R(3) = R(31) + 1004;
    LFS(2, sp + 12);
    LFS(0, sp + 16);
    STFS(R(31) + 1008, 3);
    STFS(R(31) + 1012, 2);
    STFS(R(31) + 1016, 0);
    STFS(R(31) + 1020, 1);
    R(12) = gm_u32(R(31) + 1004);
    R(12) = gm_u32(R(12) + 12);
    VCALL(12, 0x80040FDCu);
}
/* 0x80040FF0: (by use): a leaf */
static void yo_40FF0(GM_CTX) {
    LFS(1, F_120);
}
/* 0x80041000: (by use): calls cvtSndObjctPos, startSound, createWaterSplashEff, setWaterInWave; reads
   DAUDIO_G_PSNDOBJMAP, DEFFACTORMNG_C_M_INSTANCE, DBG_C_M_BG_P */
static void yo_41000(GM_CTX) {
    I2_FN(0x80041000u);
    const gptr sp = gm_frame_sp;
    FMR(31, 1);
    NV_R(30, R(3));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + 172;
    BL(0x80041034u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 615;
    R(6) = 0;
    BL(0x80041048u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    LFS(0, R(30) + 172);
    R(4) = sp + 40;
    LFS(1, F_5500);
    R(7) = sp + 28;
    STFS(sp + 40, 0);
    R(6) = -1;
    LFS(0, F_1);
    STFS(sp + 44, 31);
    R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    STFS(sp + 48, 1);
    R(0) = gm_u8(R(30) + 911);
    NV_R(31, R(0) << 16);
    STFS(sp + 28, 0);
    R(5) = R(31) | 0x2u;
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    BL(0x8004108Cu, hle_createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c);
    LFS(0, F_1);
    R(4) = sp + 40;
    STFS(sp + 16, 0);
    R(5) = R(31) | 0x3u;
    R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    R(7) = sp + 16;
    STFS(sp + 20, 0);
    R(6) = -1;
    STFS(sp + 24, 0);
    BL(0x800410B4u, hle_createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(4) = 8;
    LFS(1, R(30) + 172);
    LFS(2, R(30) + 176);
    BL(0x800410C8u, hle_setWaterInWave__5dBg_cFffUc);
    R(0) = 1;
    gm_set_u32(R(30) + 1032, R(0));
}
/* 0x800410F0: (by use): calls cvtSndObjctPos, startSound, createWaterSplashEff, setWaterInWave; reads
   DAUDIO_G_PSNDOBJMAP, DEFFACTORMNG_C_M_INSTANCE, DBG_C_M_BG_P */
static void yo_410F0(GM_CTX) {
    I2_FN(0x800410F0u);
    const gptr sp = gm_frame_sp;
    FMR(31, 1);
    NV_R(30, R(3));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + 172;
    BL(0x80041124u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 644;
    R(6) = 0;
    BL(0x80041138u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    LFS(0, R(30) + 172);
    R(4) = sp + 40;
    LFS(1, F_5500);
    R(7) = sp + 16;
    STFS(sp + 40, 0);
    R(6) = -1;
    LFS(0, F_0_6);
    STFS(sp + 44, 31);
    R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    STFS(sp + 48, 1);
    R(0) = gm_u8(R(30) + 911);
    STFS(sp + 28, 0);
    R(0) = R(0) << 16;
    STFS(sp + 32, 0);
    R(5) = R(0) | 0x4u;
    STFS(sp + 36, 0);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    BL(0x80041188u, hle_createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(4) = 18;
    LFS(1, R(30) + 172);
    LFS(2, R(30) + 176);
    BL(0x8004119Cu, hle_setWaterInWave__5dBg_cFffUc);
    R(0) = 1;
    gm_set_u32(R(30) + 1032, R(0));
}
/* 0x800411D0: (by use): calls cvtSndObjctPos, startSound, createWaterSplashEff, setWaterInWave; reads
   DAUDIO_G_PSNDOBJMAP, DEFFACTORMNG_C_M_INSTANCE, DBG_C_M_BG_P */
static void yo_411D0(GM_CTX) {
    I2_FN(0x800411D0u);
    const gptr sp = gm_frame_sp;
    FMR(31, 1);
    NV_R(30, R(3));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + 172;
    BL(0x80041204u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 643;
    R(6) = 0;
    BL(0x80041218u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    LFS(0, R(30) + 172);
    R(4) = sp + 40;
    LFS(1, F_5500);
    R(7) = sp + 16;
    STFS(sp + 40, 0);
    R(6) = -1;
    LFS(0, F_0_6);
    STFS(sp + 44, 31);
    R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    STFS(sp + 48, 1);
    R(0) = gm_u8(R(30) + 911);
    STFS(sp + 28, 0);
    R(0) = R(0) << 16;
    STFS(sp + 32, 0);
    R(5) = R(0) | 0x6u;
    STFS(sp + 36, 0);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    BL(0x80041268u, hle_createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(4) = 25;
    LFS(1, R(30) + 172);
    LFS(2, R(30) + 176);
    BL(0x8004127Cu, hle_setWaterInWave__5dBg_cFffUc);
    R(0) = 1;
    gm_set_u32(R(30) + 1032, R(0));
}
/* 0x800412B0: void daFireBall_Base_c::initializeState_Move() */
static void yo_fb_initializeState_Move(GM_CTX) {
    /* (empty) */
}
/* 0x800412C0: void daFireBall_Base_c::finalizeState_Move() */
static void yo_fb_finalizeState_Move(GM_CTX) {
    /* (empty) */
}
/* 0x800412D0: void daFireBall_Base_c::executeState_Move() */
static void yo_fb_executeState_Move(GM_CTX) {
    /* (empty) */
}
/* 0x800412E0: void daFireBall_Base_c::initializeState_EatIn() */
static void yo_fb_initializeState_EatIn(GM_CTX) {
    /* (empty) */
}
/* 0x800412F0: void daFireBall_Base_c::finalizeState_EatIn() */
static void yo_fb_finalizeState_EatIn(GM_CTX) {
    /* (empty) */
}
/* 0x80041300: void daFireBall_Base_c::executeState_EatIn() */
static void yo_fb_executeState_EatIn(GM_CTX) {
    if (CMPU(R(0) = gm_u8(R(3) + AC_EAT_STATE), 2) == 0) {
        LWZU(12, 3, R(3) + 916);
        R(4) = SID_FB_EAT_NOW;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}
/* 0x80041330: void daFireBall_Base_c::initializeState_EatNow() */
static void yo_fb_initializeState_EatNow(GM_CTX) {
    /* (empty) */
}
/* 0x80041340: void daFireBall_Base_c::finalizeState_EatNow() */
static void yo_fb_finalizeState_EatNow(GM_CTX) {
    /* (empty) */
}
/* 0x80041350: void daFireBall_Base_c::executeState_EatNow() */
static void yo_fb_executeState_EatNow(GM_CTX) {
    /* (empty) */
}
/* 0x80041360: void daFireBall_Base_c::initializeState_Kill() */
static void yo_fb_initializeState_Kill(GM_CTX) {
    I2_FN(0x80041360u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_REMOVE_CC);
    VCALL(12, 0x80041384u);
    R(0) = 10;
    gm_set_u32(R(31) + 1036, R(0));
}
/* 0x800413A0: void daFireBall_Base_c::finalizeState_Kill() */
static void yo_fb_finalizeState_Kill(GM_CTX) {
    /* (empty) */
}
/* 0x800413B0: void daFireBall_Base_c::executeState_Kill() */
static void yo_fb_executeState_Kill(GM_CTX) {
    R(4) = gm_u32(R(3) + 1036);
    ADDIC(0, 4, -1);
    gm_set_u32(R(3) + 1036, R(0));
    if (CMPS(R(0), 0) <= 0) {
        hle_Delete__7fBase_cFv(ctx, base);
    }
}
/* 0x800413D0: (by use): a leaf */
static void yo_413D0(GM_CTX) {
    /* (empty) */
}
/* 0x800413E0: (by use): a leaf */
static void yo_413E0(GM_CTX) {
    /* (empty) */
}
/* 0x800413F0: daFireBall_Base_c::setEatTongueOff() */
static void yo_fb_setEatTongueOff(GM_CTX) {
    hle_fn_80040EC0(ctx, base);
}
/* 0x80041400: daFireBall_Base_c::~daFireBall_Base_c() */
static void yo_fb_dt(GM_CTX) {
    I2_FN(0x80041400u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29);
    } else {
        ADDIC(31, 3, 1068);
        if (CMPS(R(31), 0) != 0
            && (R(3) = R(31),
                R(4) = VTBL_MEF_LEVELEFFECT_C,
                gm_set_u32(R(31), R(4)),
                BL(0x80041444u, hle_cleanup__Q23mEf13levelEffect_cFv),
                CMPS(R(31), 0) != 0)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80041458u, hle___dt__Q23EGG6EffectFv);
        }
        R(3) = R(29) + 976;
        R(4) = -1;
        BL(0x80041464u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80041470u, hle___dt__13dActorState_cFv);
        if (CMPS(R(30), 0) <= 0) {
            R(3) = R(29);
        } else {
            R(3) = R(29);
            BL(0x80041480u, hle__Z17FreeFromGameHeap1Pv);
            R(3) = R(29);
        }
    }
}
/* 0x800414A0: __dt__18dCircleLightMask_cFv */
static void yo_dt_414A0(GM_CTX) {
    I2_FN(0x800414A0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
    } else {
        BL(0x800414C8u, hle___dl__FPv);
        R(3) = R(31);
    }
}
/* 0x800414E0: the static init: the state IDs */
static void yo_fb_sinit(GM_CTX) {
    I2_FN(0x800414E0u); R11_AT(192);
    const gptr sp = gm_frame_sp;
    NV_R(29, STR_WM_MR_FIREBALL_HIT);
    R(5) = PMF_FB_MOVE;
    R(11) = gm_u32(PMF_FB_MOVE);
    R(4) = STR_WM_MR_FIREBALL_HIT + 356;
    R(3) = STR_WM_MR_FIREBALL_HIT + 368;
    R(10) = gm_u32(STR_WM_MR_FIREBALL_HIT + 348);
    NV_R(28, D_80353F00);
    R(9) = gm_u32(STR_WM_MR_FIREBALL_HIT + 352);
    NV_R(25, STR_WM_MR_FIREBALL_HIT + 488);
    R(8) = gm_u32(STR_WM_MR_FIREBALL_HIT + 356);
    R(7) = gm_u32(STR_WM_MR_FIREBALL_HIT + 360);
    R(6) = gm_u32(STR_WM_MR_FIREBALL_HIT + 364);
    R(5) = gm_u32(STR_WM_MR_FIREBALL_HIT + 368);
    R(4) = gm_u32(STR_WM_MR_FIREBALL_HIT + 372);
    R(0) = gm_u32(STR_WM_MR_FIREBALL_HIT + 376);
    gm_set_u32(sp + 116, R(11));
    gm_set_u32(sp + 120, R(10));
    gm_set_u32(sp + 124, R(9));
    gm_set_u32(sp + 128, R(8));
    gm_set_u32(sp + 132, R(7));
    gm_set_u32(sp + 136, R(6));
    gm_set_u32(sp + 140, R(5));
    gm_set_u32(sp + 144, R(4));
    gm_set_u32(sp + 148, R(0));
    BL(0x80041560u, hle_fn_80040920);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = SID_FB_MOVE;
    BL(0x80041570u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_FB_MOVE;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(11) = gm_u32(sp + 148);
    NV_R(30, D_80306C78);
    R(10) = gm_u32(sp + 128);
    NV_R(31, GM_HA(FN_800418C0));
    R(9) = gm_u32(sp + 132);
    R(4) = FN_800418C0;
    R(8) = gm_u32(sp + 136);
    R(5) = D_80353F00;
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(D_80353F00 + 24, R(25));
    gm_set_u32(D_80353F00 + 28, R(12));
    gm_set_u32(D_80353F00 + 32, R(11));
    gm_set_u32(D_80353F00 + 36, R(10));
    gm_set_u32(D_80353F00 + 40, R(9));
    gm_set_u32(D_80353F00 + 44, R(8));
    gm_set_u32(D_80353F00 + 48, R(7));
    gm_set_u32(D_80353F00 + 52, R(6));
    gm_set_u32(D_80353F00 + 56, R(0));
    gm_set_u32(SID_FB_MOVE, R(30));
    gm_set_u32(D_80353F00 + 60, R(26));
    BL(0x800415DCu, __register_global_object_802DC780);
    R(5) = PMF_FB_KILL;
    R(4) = STR_WM_MR_FIREBALL_HIT + 392;
    R(3) = STR_WM_MR_FIREBALL_HIT + 404;
    R(11) = gm_u32(PMF_FB_KILL);
    R(10) = gm_u32(STR_WM_MR_FIREBALL_HIT + 384);
    NV_R(27, STR_WM_MR_FIREBALL_HIT + 520);
    R(9) = gm_u32(STR_WM_MR_FIREBALL_HIT + 388);
    R(8) = gm_u32(STR_WM_MR_FIREBALL_HIT + 392);
    R(7) = gm_u32(STR_WM_MR_FIREBALL_HIT + 396);
    R(6) = gm_u32(STR_WM_MR_FIREBALL_HIT + 400);
    R(5) = gm_u32(STR_WM_MR_FIREBALL_HIT + 404);
    R(4) = gm_u32(STR_WM_MR_FIREBALL_HIT + 408);
    R(0) = gm_u32(STR_WM_MR_FIREBALL_HIT + 412);
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x80041638u, hle_fn_80040930);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = SID_FB_KILL;
    BL(0x80041648u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_FB_KILL;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = FN_800418C0;
    R(11) = gm_u32(sp + 112);
    R(5) = D_80353F00 + 64;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(D_80353F00 + 88, R(26));
    gm_set_u32(D_80353F00 + 92, R(12));
    gm_set_u32(D_80353F00 + 96, R(11));
    gm_set_u32(D_80353F00 + 100, R(10));
    gm_set_u32(D_80353F00 + 104, R(9));
    gm_set_u32(D_80353F00 + 108, R(8));
    gm_set_u32(D_80353F00 + 112, R(7));
    gm_set_u32(D_80353F00 + 116, R(6));
    gm_set_u32(D_80353F00 + 120, R(0));
    gm_set_u32(SID_FB_KILL, R(30));
    gm_set_u32(D_80353F00 + 124, R(25));
    BL(0x800416A8u, __register_global_object_802DC780);
    R(5) = PMF_FB_EAT_IN;
    R(4) = STR_WM_MR_FIREBALL_HIT + 428;
    R(3) = STR_WM_MR_FIREBALL_HIT + 440;
    R(11) = gm_u32(PMF_FB_EAT_IN);
    R(10) = gm_u32(STR_WM_MR_FIREBALL_HIT + 420);
    NV_R(27, STR_WM_MR_FIREBALL_HIT + 552);
    R(9) = gm_u32(STR_WM_MR_FIREBALL_HIT + 424);
    R(8) = gm_u32(STR_WM_MR_FIREBALL_HIT + 428);
    R(7) = gm_u32(STR_WM_MR_FIREBALL_HIT + 432);
    R(6) = gm_u32(STR_WM_MR_FIREBALL_HIT + 436);
    R(5) = gm_u32(STR_WM_MR_FIREBALL_HIT + 440);
    R(4) = gm_u32(STR_WM_MR_FIREBALL_HIT + 444);
    R(0) = gm_u32(STR_WM_MR_FIREBALL_HIT + 448);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80041704u, hle_fn_80040940);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = SID_FB_EAT_IN;
    BL(0x80041714u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_FB_EAT_IN;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = FN_800418C0;
    R(11) = gm_u32(sp + 76);
    R(5) = D_80353F00 + 128;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(D_80353F00 + 152, R(27));
    gm_set_u32(D_80353F00 + 156, R(12));
    gm_set_u32(D_80353F00 + 160, R(11));
    gm_set_u32(D_80353F00 + 164, R(10));
    gm_set_u32(D_80353F00 + 168, R(9));
    gm_set_u32(D_80353F00 + 172, R(8));
    gm_set_u32(D_80353F00 + 176, R(7));
    gm_set_u32(D_80353F00 + 180, R(6));
    gm_set_u32(D_80353F00 + 184, R(0));
    gm_set_u32(SID_FB_EAT_IN, R(30));
    gm_set_u32(D_80353F00 + 188, R(26));
    BL(0x80041774u, __register_global_object_802DC780);
    R(5) = PMF_FB_EAT_NOW;
    R(4) = STR_WM_MR_FIREBALL_HIT + 464;
    R(3) = STR_WM_MR_FIREBALL_HIT + 476;
    R(11) = gm_u32(PMF_FB_EAT_NOW);
    R(10) = gm_u32(STR_WM_MR_FIREBALL_HIT + 456);
    NV_R(27, STR_WM_MR_FIREBALL_HIT + 588);
    R(9) = gm_u32(STR_WM_MR_FIREBALL_HIT + 460);
    R(8) = gm_u32(STR_WM_MR_FIREBALL_HIT + 464);
    R(7) = gm_u32(STR_WM_MR_FIREBALL_HIT + 468);
    R(6) = gm_u32(STR_WM_MR_FIREBALL_HIT + 472);
    R(5) = gm_u32(STR_WM_MR_FIREBALL_HIT + 476);
    R(4) = gm_u32(STR_WM_MR_FIREBALL_HIT + 480);
    R(0) = gm_u32(STR_WM_MR_FIREBALL_HIT + 484);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x800417D0u, hle_fn_80040950);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = SID_FB_EAT_NOW;
    BL(0x800417E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_FB_EAT_NOW;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = FN_800418C0;
    R(11) = gm_u32(sp + 40);
    R(5) = D_80353F00 + 192;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(D_80353F00 + 216, R(27));
    gm_set_u32(D_80353F00 + 220, R(12));
    gm_set_u32(D_80353F00 + 224, R(11));
    gm_set_u32(D_80353F00 + 228, R(10));
    gm_set_u32(D_80353F00 + 232, R(9));
    gm_set_u32(D_80353F00 + 236, R(8));
    gm_set_u32(D_80353F00 + 240, R(7));
    gm_set_u32(D_80353F00 + 244, R(6));
    gm_set_u32(D_80353F00 + 248, R(0));
    gm_set_u32(SID_FB_EAT_NOW, R(30));
    gm_set_u32(D_80353F00 + 252, R(29));
    BL(0x80041840u, __register_global_object_802DC780);
}
/* 0x8011A410: (by use): calls __dl */
static void yo_1A410(GM_CTX) {
    I2_FN(0x8011A410u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
    } else {
        BL(0x8011A438u, hle___dl__FPv);
        R(3) = R(31);
    }
}
/* 0x8011A450: (by use): calls __destroy_arr */
static void yo_1A450(GM_CTX) {
    R(3) = D_80375440;
    R(5) = 128;
    R(4) = FN_8011A410;
    R(6) = 2;
    __destroy_arr_802DCA98(ctx, base);
}
/* 0x8011A470: (by use) daFireBall_Player_c's build function (PL_FIREBALL's profile) */
static void yo_fp_build(GM_CTX) {
    I2_FN(0x8011A470u);
    R(3) = 1376;
    BL(0x8011A490u, hle_AllocateMemoryBlock);
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        BL(0x8011A4A0u, hle___ct__13dActorState_cFv);
        R(3) = R(30) + 976;
        R(4) = VTBL_daFireBall_Base_c;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x8011A4B4u, hle___ct__16dHeapAllocator_cFv);
        LFS(0, F_0_D4E0);
        R(3) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(30) + 1004, R(3));
        NV_R(29, R(30) + 1068);
        NV_R(31, 0);
        STFS(R(30) + 1020, 0);
        R(0) = 1;
        R(3) = R(29);
        gm_set_u32(R(30) + 1024, R(31));
        gm_set_u32(R(30) + 1028, R(31));
        gm_set_u32(R(30) + 1032, R(31));
        gm_set_u32(R(30) + 1040, R(31));
        gm_set_u32(R(30) + 1044, R(0));
        gm_set_u32(R(30) + 1064, R(31));
        BL(0x8011A4F4u, hle___ct__Q23EGG6EffectFv);
        R(4) = VTBL_MEF_LEVELEFFECT_C;
        gm_set_u32(R(29), R(4));
        R(3) = VTBL_daFireBall_Player_c;
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, R(31));
        gm_set_u8(R(29) + 285, R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(30);
    }
}
/* 0x8011A550: (by use): a leaf */
static void yo_1A550(GM_CTX) {
    /* (empty) */
}
/* 0x8011A560: (by use): a leaf */
static void yo_1A560(GM_CTX) {
    /* (empty) */
}
/* 0x8011A570: (by use): calls yo_fp_isFireBallEnable */
static void yo_1A570(GM_CTX) {
    I2_FN(0x8011A570u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(3) = R(0) & 0x3u;
    R(4) = (R(0) >> 16) & 0x3u;
    BL(0x8011A594u, hle_isFireBallEnable__19daFireBall_Player_cFiQ219daFireBall_Player_c12CreateKind_e);
    R(6) = gm_u32(R(31) + 4);
    R(0) = 60;
    R(4) = R(6) & 0x3u;
    gm_set_u8(R(31) + 909, R(4));
    R(8) = (R(6) << 2) & 0xCu;
    R(7) = D_80375540;
    gm_set_u32(R(31) + 1364, R(4));
    R(5) = D_80375550;
    R(6) = gm_u32(R(7) + R(8));
    R(4) = gm_u32(R(5) + R(8));
    R(6) = R(6) + 1;
    gm_set_u32(R(7) + R(8), R(6));
    R(4) = R(4) + 1;
    gm_set_u32(R(5) + R(8), R(4));
    gm_set_u32(R(31) + 1368, R(0));
}
/* 0x8011A5F0: (by use): calls checkWireNet */
static void yo_1A5F0(GM_CTX) {
    I2_FN(0x8011A5F0u);
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u8(R(3) + 911), 0) != 0) {
        if (CMPU(R(0), 1) == 0) {
            LFS(0, F_NEG_1800);
            STFS(R(3) + 180, 0);
        }
    } else {
        LFS(1, R(3) + 172);
        LFS(2, R(3) + 176);
        R(3) = R(0);
        BL(0x8011A620u, hle_checkWireNet__5dBc_cFffUc);
        if (CMPS(R(3), 0) == 0) {
            LFS(0, F_2000);
            STFS(R(31) + 180, 0);
        } else {
            LFS(1, R(31) + 1060);
            LFS(0, F_0_D4E0);
            if (!F_GE(F(1), F(0))) {
                STFS(R(31) + 180, 1);
            } else {
                LFS(0, F_2000);
                STFS(R(31) + 180, 0);
            }
        }
    }
}
/* 0x8011A680: (by use): calls yo_1A8B0, yo_1A800, createEffect_change, cvtSndObjctPos ...; reads
   DAUDIO_G_PSNDOBJMAP */
static void yo_1A680(GM_CTX) {
    I2_FN(0x8011A680u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_0_D4E0);
    R(4) = sp + 8;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(6) = (R(0) >> 8) & 0x3u;
    R(5) = (R(0) >> 12) & 0x3u;
    R(0) = (R(0) >> 4) & 0x1u;
    gm_set_u8(R(3) + 911, R(6));
    gm_set_u8(R(3) + 488, R(6));
    gm_set_u8(R(3) + 728, R(6));
    gm_set_u8(R(3) + 487, R(5));
    gm_set_u8(R(3) + 721, R(5));
    gm_set_u8(R(3) + 778, R(5));
    gm_set_u8(R(3) + 840, R(0));
    STFS(sp + 8, 0);
    BL(0x8011A6D4u, hle_fn_8011A8B0);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, F_4);
        LFS(0, sp + 8);
        FS(0, F(1) + F(0));
        STFS(R(30) + 176, 0);
    }
    R(3) = R(30);
    BL(0x8011A6F4u, hle_fn_8011A800);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(30) + 840);
        R(4) = D_8042D4F0;
        LFS(3, F_NEG_0_4375);
        R(3) = 1;
        R(0) = R(0) << 2;
        LFS(2, F_NEG_4);
        LFS(4, R(4) + R(0));
        LFS(1, F_NEG_3);
        LFS(0, F_0_D4E0);
        STFS(R(30) + 276, 3);
        STFS(R(30) + 280, 2);
        STFS(R(30) + 232, 4);
        STFS(R(30) + 236, 1);
        STFS(R(30) + 240, 0);
    } else {
        LFS(2, R(30) + 176);
        LFS(1, R(30) + 172);
        R(3) = STR_WM_MR_FIREBALL_HIT_3D24;
        LFS(0, F_5500_D4FC);
        R(5) = sp + 24;
        STFS(sp + 24, 1);
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        STFS(sp + 28, 2);
        STFS(sp + 32, 0);
        BL(0x8011A730u, hle_createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 16;
        R(4) = R(30) + 172;
        BL(0x8011A740u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 614;
        R(6) = 0;
        BL(0x8011A754u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
        R(3) = 0;
    }
}
/* 0x8011A7B0: (by use): calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList */
static void yo_1A7B0(GM_CTX) {
    I2_FN(0x8011A7B0u);
    R(5) = D_802F4C08;
    NV_R(31, R(3));
    R(4) = R(31);
    R(3) = R(3) + 328;
    BL(0x8011A7D8u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x8011A7E0u, hle_ActivePhysics_AddToList);
}
/* 0x8011A800: (by use): calls checkWall, getPlayer */
static void yo_1A800(GM_CTX) {
    I2_FN(0x8011A800u);
    const gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 492;
    BL(0x8011A820u, hle_checkWall__5dBc_cFPf);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u8(R(31) + 909);
        R(3) = (uint32_t)(int8_t)R(3);
        BL(0x8011A83Cu, hle_getPlayer__9daPyMng_cFi);
        LFS(1, R(3) + 172);
        R(3) = sp + 24;
        LFS(2, R(31) + 180);
        R(4) = sp + 12;
        LFS(0, R(31) + 176);
        R(5) = sp + 8;
        STFS(sp + 28, 0);
        R(7) = 1;
        LFS(0, F_0_D4E0);
        R(8) = 0;
        STFS(sp + 24, 1);
        STFS(sp + 32, 2);
        LFS(1, R(31) + 180);
        LFS(2, R(31) + 176);
        LFS(3, R(31) + 172);
        STFS(sp + 12, 3);
        STFS(sp + 16, 2);
        STFS(sp + 20, 1);
        STFS(sp + 8, 0);
        R(6) = gm_u8(R(31) + 911);
        BL(0x8011A890u, hle_checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c);
        R(0) = 0u - R(3);
        R(0) = R(0) | R(3);
        R(3) = R(0) >> 31;
    } else {
        R(3) = 1;
    }
}
/* 0x8011A8B0: (by use): calls checkGround */
static void yo_1A8B0(GM_CTX) {
    I2_FN(0x8011A8B0u);
    const gptr sp = gm_frame_sp;
    LFS(1, F_10);
    R(6) = 1;
    R(7) = -1;
    NV_R(31, R(4));
    R(4) = sp + 8;
    NV_R(30, R(3));
    LFS(0, R(3) + 176);
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 172);
    FS(1, F(1) + F(0));
    LFS(0, F_0_D4E0);
    R(3) = sp + 12;
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 3);
    STFS(sp + 8, 0);
    R(5) = gm_u8(R(30) + 911);
    BL(0x8011A90Cu, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
    if (CMPS(R(3), 0) != 0 && (LFS(2, sp + 8), LFS(0, sp + 16), F_LT(F(2), F(0)))) {
        LFS(1, R(30) + 176);
        LFS(0, F_3);
        FS(0, F(1) - F(0));
        if (F_GE(F(2), F(0))) {
            STFS(R(31), 2);
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}
/* 0x8011A970: (by use): calls cvtSndObjctPos, startSound, createWaterSplashEff, setWaterInWave; reads
   DAUDIO_G_PSNDOBJMAP, DEFFACTORMNG_C_M_INSTANCE, DBG_C_M_BG_P */
static void yo_1A970(GM_CTX) {
    I2_FN(0x8011A970u);
    const gptr sp = gm_frame_sp;
    FMR(31, 1);
    NV_R(30, R(3));
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + 172;
    BL(0x8011A9A4u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 613;
    R(6) = 0;
    BL(0x8011A9B8u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    LFS(2, R(30) + 172);
    FRSP(1, 31);
    LFS(0, F_5500_D4FC);
    STFS(sp + 28, 2);
    STFS(sp + 32, 31);
    STFS(sp + 36, 0);
    LFS(0, R(30) + 176);
    if (!F_EQ(F(1), F(0))) {
        R(0) = gm_u8(R(30) + 911);
        R(0) = R(0) << 16;
        R(5) = R(0) | 0x2u;
    } else {
        R(0) = gm_u8(R(30) + 911);
        R(0) = R(0) << 16;
        R(5) = R(0) | 0x1u;
    }
    LFS(0, F_1_D50C);
    R(4) = sp + 28;
    STFS(sp + 16, 0);
    R(7) = sp + 16;
    R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    R(6) = -1;
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    BL(0x8011AA1Cu, hle_createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(4) = 8;
    LFS(1, R(30) + 172);
    LFS(2, R(30) + 176);
    BL(0x8011AA30u, hle_setWaterInWave__5dBg_cFffUc);
}
/* 0x8011AA50: (by use): calls yo_40EC0, cvtSndObjctPos, startSound; reads DAUDIO_G_PSNDOBJMAP */
static void yo_1AA50(GM_CTX) {
    I2_FN(0x8011AA50u);
    const gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(4) + 52);
    if (CMPS(R(0) = R(0) & 0x2u, 0) != 0) {
        R(0) = gm_u8(R(3) + 161);
        R(5) = gm_u32(R(4) + 4);
        R(0) = R(0) | 0x2u;
        NV_R(30, gm_u32(R(3) + 4));
        gm_set_u8(R(3) + 161, R(0));
        if (CMPU(R(0) = gm_u8(R(5) + 908), 3) != 0) {
            if (CMPU(R(0), 1) != 0) {
                if (CMPU(R(0) = gm_u8(R(4) + 45), 6) != 0) {
                    if (CMPU(R(0) = gm_u8(R(4) + 44), 3) == 0) {
                        R(3) = R(30);
                        BL(0x8011AB30u, hle_fn_80040EC0);
                    }
                } else {
                    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                    R(3) = sp + 8;
                    R(4) = R(30) + 172;
                    BL(0x8011AAFCu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
                    R(3) = R(31);
                    R(5) = sp + 8;
                    R(4) = 616;
                    R(6) = 0;
                    BL(0x8011AB10u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
                    R(3) = R(30);
                    BL(0x8011AB18u, hle_fn_80040EC0);
                }
            }
        } else if (CMPU(R(0) = gm_u16(R(5) + 8), 501) != 0) {
            R(12) = gm_u32(R(5) + 96);
            R(3) = R(5);
            R(12) = gm_u32(R(12) + 548);
            VCALL(12, 0x8011AACCu);
            R(3) = R(30);
            BL(0x8011AAD4u, hle_fn_80040EC0);
        } else {
            LFS(1, R(30) + 236);
            LFS(0, F_0_D4E0);
            if (F_LT(F(1), F(0))) {
                LFS(0, F_4);
                STFS(R(30) + 236, 0);
            }
        }
    }
}
/* 0x8011AB50: daFireBall_Player_c::doDelete() */
static void yo_fp_doDelete(GM_CTX) {
    R(0) = gm_u32(R(3) + 1364);
    R(5) = D_80375540;
    R(6) = R(0) << 2;
    R(4) = gm_u32(R(5) + R(6));
    ADDIC(0, 4, -1);
    gm_set_u32(R(5) + R(6), R(0));
    if (CMPS(R(0), 0) < 0) {
        R(0) = 0;
        gm_set_u32(R(5) + R(6), R(0));
    }
    if (CMPS(R(0) = gm_u32(R(3) + 1368), 0) != 0) {
        R(0) = gm_u32(R(3) + 1364);
        R(5) = D_80375550;
        R(6) = R(0) << 2;
        R(4) = gm_u32(R(5) + R(6));
        ADDIC(0, 4, -1);
        gm_set_u32(R(5) + R(6), R(0));
        if (CMPS(R(0), 0) < 0) {
            R(0) = 0;
            gm_set_u32(R(5) + R(6), R(0));
        }
    }
    hle_fn_80040DD0(ctx, base);   /* daFireBall_Base_c::doDelete */
}
/* 0x8011ABB0: void daFireBall_Player_c::initializeState_Move() */
static void yo_fp_initializeState_Move(GM_CTX) {
    hle_fn_800412B0(ctx, base);   /* daFireBall_Base_c::initializeState_Move */
}
/* 0x8011ABC0: void daFireBall_Player_c::finalizeState_Move() */
static void yo_fp_finalizeState_Move(GM_CTX) {
    hle_fn_800412C0(ctx, base);   /* daFireBall_Base_c::finalizeState_Move */
}
/* 0x8011ABD0: void daFireBall_Player_c::executeState_Move() */
static void yo_fp_executeState_Move(GM_CTX) {
    I2_FN(0x8011ABD0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + 1368), 0) != 0
        && (ADDIC(0, 0, -1), gm_set_u32(R(3) + 1368, R(0)), CMPS(R(0), 0) == 0)) {
        R(0) = gm_u32(R(3) + 1364);
        R(4) = D_80375550;
        R(5) = R(0) << 2;
        R(3) = gm_u32(R(4) + R(5));
        ADDIC(0, 3, -1);
        gm_set_u32(R(4) + R(5), R(0));
        if (CMPS(R(0), 0) < 0) {
            R(0) = 0;
            gm_set_u32(R(4) + R(5), R(0));
        }
    }
    R(3) = R(30);
    BL(0x8011AC30u, hle_fn_8006CE70);
    R(3) = R(30);
    BL(0x8011AC38u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30) + AC_BC;
    BL(0x8011AC40u, hle_checkFoot__5dBc_cFv);
    R(4) = R(3);
    R(3) = R(30) + AC_RC;
    R(5) = 0;
    R(6) = 0;
    BL(0x8011AC54u, hle_check__5dRc_cFUlUlUl);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + AC_BC_FLAGS);
        R(0) = R(0) | 0x8000u;
        gm_set_u32(R(30) + AC_BC_FLAGS, R(0));
    }
    R(3) = R(30) + AC_BC;
    R(4) = 0;
    BL(0x8011AC74u, hle_checkHead__5dBc_cFUl);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30) + AC_BC;
        R(4) = 0;
        BL(0x8011ACB8u, hle_checkWall__5dBc_cFPf);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            BL(0x8011ACF8u, hle_fn_8011AD90);
            if (CMPS(R(3), 0) != 0 || (R(3) = R(30), BL(0x8011AD08u, hle_fn_8011AE20), CMPS(R(3), 0) != 0)) {
                NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(3) = sp + 8;
                R(4) = R(30) + AC_POS;
                BL(0x8011AD20u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 614;
                R(6) = 0;
                BL(0x8011AD34u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
                R(3) = R(30);
                BL(0x8011AD3Cu, hle_fn_80040EC0);
            } else {
                R(3) = R(30);
                BL(0x8011AD48u, hle_fn_8011AE80);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(30) + AC_BC;
                    BL(0x8011AD58u, hle_getSakaDir__5dBc_cFv);
                    NV_R(31, R(3) & 0xFFu);
                    R(3) = R(30) + AC_BC;
                    BL(0x8011AD64u, hle_getSakaType__5dBc_cFv);
                    R(4) = R(3) & 0xFFu;
                    R(3) = R(30);
                    R(5) = R(31);
                    BL(0x8011AD74u, hle_fn_8011AE90);
                }
            }
        } else {
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 16;
            R(4) = R(30) + AC_POS;
            BL(0x8011ACD0u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
            R(3) = R(31);
            R(5) = sp + 16;
            R(4) = 614;
            R(6) = 0;
            BL(0x8011ACE4u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
            R(3) = R(30);
            BL(0x8011ACECu, hle_fn_80040EC0);
        }
    } else {
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 24;
        R(4) = R(30) + AC_POS;
        BL(0x8011AC8Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(31);
        R(5) = sp + 24;
        R(4) = 614;
        R(6) = 0;
        BL(0x8011ACA0u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
        R(3) = R(30);
        BL(0x8011ACA8u, hle_fn_80040EC0);
    }
}
/* 0x8011AD90: (by use) on a daFireBall_Player_c: calls isRideFlag, getFootAttr, getSakaAngle */
static void yo_1AD90(GM_CTX) {
    I2_FN(0x8011AD90u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + AC_BC_FLAGS);
    if (CMPS(R(0) = R(0) & 0x8000u, 0) == 0
        || (R(4) = 512,
            R(3) = R(3) + AC_RC,
            BL(0x8011ADBCu, hle_isRideFlag__5dRc_cFUs),
            CMPS(R(0) = R(3) & 0xFFFFu, 0) == 0)) {
        R(3) = R(31) + AC_BC;
        BL(0x8011ADD4u, hle_getFootAttr__5dBc_cFv);
        if (CMPU(R(0) = R(3) & 0xFFFFu, 3) != 0) {
            R(4) = gm_u8(R(31) + AC_DIRECTION);
            R(3) = R(31) + AC_BC;
            BL(0x8011ADF4u, hle_getSakaAngle__5dBc_cFUc);
            R(5) = (uint32_t)(int16_t)R(3);
            R(0) = 11542;
            SRAWI(4, 5, 31);
            R(3) = 0;
            ADD_CA(0, ~R(0), R(5), 1);
            ADD_CA(3, R(4), R(3), ctx->xer_ca);
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}
/* 0x8011AE20: (by use) on a daFireBall_Player_c: calls getRide */
static void yo_1AE20(GM_CTX) {
    I2_FN(0x8011AE20u);
    NV_R(31, R(3));
    R(3) = R(3) + AC_RC;
    BL(0x8011AE3Cu, hle_getRide__5dRc_cCFv);
    if (CMPS(R(3), 0) == 0
        || (R(3) = R(31) + AC_RC,
            BL(0x8011AE4Cu, hle_getRide__5dRc_cCFv),
            R(0) = gm_u32(R(3) + 60),
            CMPS(R(0) = R(0) & 0x1000u, 0) == 0)) {
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}
/* 0x8011AE80: (by use) on a daFireBall_Player_c: a leaf */
static void yo_1AE80(GM_CTX) {
    R(0) = gm_u32(R(3) + AC_BC_FLAGS);
    R(3) = R(0) & 0x1FE000u;
}
/* 0x8011AE90: (by use) on a daFireBall_Player_c: a leaf */
static void yo_1AE90(GM_CTX) {
    GM_FN(0x8011AE90u); GM_NV_KEEP;                /* (a frame without a saved LR) */
    const gptr sp = gm_frame_sp;
    R(8) = 0;
    if (CMPU(R(7) = gm_u8(R(3) + AC_DIRECTION), R(5)) == 0) {
        R(8) = 1;
    }
    R(0) = 0x43300000u;
    R(6) = D_8042C1A0;
    R(6) = gm_u8(R(6) + R(7));
    LFS(0, F_0_D4E0);
    R(9) = (R(4) << 3) & 0x7F8u;
    R(6) = (uint32_t)(int8_t)R(6);
    gm_set_u32(sp + 8, R(0));
    R(4) = R(6) ^ 0x80000000u;
    LFD(3, D_I2F);
    gm_set_u32(sp + 12, R(4));
    R(8) = (R(8) << 2) & 0x3FCu;
    R(4) = R(8) + R(9);
    R(5) = D_802F4C30;
    LFD(2, sp + 8);
    R(7) = D_802F4C58;
    LFS(4, R(7) + R(4));
    FS(2, F(2) - F(3));
    LFS(1, R(5) + R(4));
    STFS(R(3) + AC_SPEED_Z, 0);
    FS(0, F(2) * F(1));
    STFS(R(3) + AC_SPEED_Y, 4);
    STFS(R(3) + AC_SPEED, 0);
}
/* 0x8011AF20: isFireBallEnable__19daFireBall_Player_cFiQ219daFireBall_Player_c12CreateKind_e */
static void yo_fp_isFireBallEnable(GM_CTX) {
    R(6) = R(3) << 2;
    R(5) = D_80375540;
    if (CMPS(R(0) = gm_u32(R(5) + R(6)), 6) >= 0) {
        R(3) = 0;
    } else if (CMPS(R(4), 1) != 0) {
        R(3) = D_80375550;
        if (CMPS(R(0) = gm_u32(R(3) + R(6)), 2) >= 0) {
            R(3) = 0;
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}
/* 0x8011AF70: daFireBall_Player_c::~daFireBall_Player_c() */
static void yo_fp_dt(GM_CTX) {
    I2_FN(0x8011AF70u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29);
    } else {
        if (!CR_BIT(ctx, 2)) {
            ADDIC(31, 3, 1068);
            if (CMPS(R(31), 0) != 0
                && (R(3) = R(31),
                    R(4) = VTBL_MEF_LEVELEFFECT_C,
                    gm_set_u32(R(31), R(4)),
                    BL(0x8011AFB8u, hle_cleanup__Q23mEf13levelEffect_cFv),
                    CMPS(R(31), 0) != 0)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8011AFCCu, hle___dt__Q23EGG6EffectFv);
            }
            R(3) = R(29) + 976;
            R(4) = -1;
            BL(0x8011AFD8u, hle___dt__16dHeapAllocator_cFv);
            R(3) = R(29);
            R(4) = 0;
            BL(0x8011AFE4u, hle___dt__13dActorState_cFv);
        }
        if (CMPS(R(30), 0) <= 0) {
            R(3) = R(29);
        } else {
            R(3) = R(29);
            BL(0x8011AFF4u, hle__Z17FreeFromGameHeap1Pv);
            R(3) = R(29);
        }
    }
}
/* 0x8011B020: the static init: the state IDs */
static void yo_fp_sinit(GM_CTX) {
    I2_FN(0x8011B020u);
    const gptr sp = gm_frame_sp;
    R(12) = G_PROFILE_PL_FIREBALL;
    R(5) = PMF_FP_MOVE;
    R(4) = G_PROFILE_PL_FIREBALL + 384;
    R(3) = G_PROFILE_PL_FIREBALL + 396;
    NV_R(30, G_PROFILE_PL_FIREBALL + 408);
    R(11) = gm_u32(PMF_FP_MOVE);
    R(10) = gm_u32(G_PROFILE_PL_FIREBALL + 376);
    R(9) = gm_u32(G_PROFILE_PL_FIREBALL + 380);
    R(8) = gm_u32(G_PROFILE_PL_FIREBALL + 384);
    R(7) = gm_u32(G_PROFILE_PL_FIREBALL + 388);
    R(6) = gm_u32(G_PROFILE_PL_FIREBALL + 392);
    R(5) = gm_u32(G_PROFILE_PL_FIREBALL + 396);
    R(4) = gm_u32(G_PROFILE_PL_FIREBALL + 400);
    R(0) = gm_u32(G_PROFILE_PL_FIREBALL + 404);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x8011B0A0u, hle_fn_8011B210);
    NV_R(29, GM_HA(SID_FP_MOVE));
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = SID_FP_MOVE;
    BL(0x8011B0B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_FP_MOVE;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = VTBL_SF_STATE_VID_DA_FIRE_BALL_PLAYER;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = FN_8011B1B0;
    R(8) = gm_u32(sp + 8);
    R(5) = D_80375560;
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SID_FP_MOVE + 12, R(30));
    gm_set_u32(SID_FP_MOVE + 16, R(31));
    gm_set_u32(SID_FP_MOVE + 20, R(12));
    gm_set_u32(SID_FP_MOVE + 24, R(11));
    gm_set_u32(SID_FP_MOVE + 28, R(10));
    gm_set_u32(SID_FP_MOVE + 32, R(9));
    gm_set_u32(SID_FP_MOVE + 36, R(8));
    gm_set_u32(SID_FP_MOVE + 40, R(7));
    gm_set_u32(SID_FP_MOVE + 44, R(0));
    gm_set_u32(SID_FP_MOVE, R(6));
    gm_set_u32(SID_FP_MOVE + 48, R(28));
    BL(0x8011B124u, __register_global_object_802DC780);
}
/* 0x8011B210: (by use): a leaf */
static void yo_1B210(GM_CTX) {
    R(3) = SID_FB_MOVE;
}
/* 0x801232B0: daIceBall_c's build function (ICEBALL's profile) */
static void yo_ice_build(GM_CTX) {
    I2_FN(0x801232B0u);
    R(3) = 1072;
    BL(0x801232C8u, hle_AllocateMemoryBlock);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
    } else {
        BL(0x801232D8u, hle___ct__13dActorState_cFv);
        R(3) = R(31) + 1008;
        R(4) = VTBL_daIceBall_c;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x801232ECu, hle___ct__16dHeapAllocator_cFv);
        LFS(0, F_0_D670);
        R(3) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(31) + 1036, R(3));
        R(0) = 0;
        STFS(R(31) + 1052, 0);
        gm_set_u32(R(31) + 1056, R(0));
        gm_set_u32(R(31) + 1060, R(0));
        R(3) = R(31);
    }
}
/* 0x80123330: daIceBall_c::create() */
static void yo_ice_create(GM_CTX) {
    I2_FN(0x80123330u);
    const gptr sp = gm_frame_sp;
    NV_R(31, D_802F4D00);
    NV_R(30, D_80375AA8);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + AC_PARAM);
    R(0) = R(4) & 0x3u;
    gm_set_u8(R(3) + AC_PLAYER_NO, R(0));
    R(3) = R(0);
    R(4) = (R(4) >> 16) & 0x3u;
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x80123378u, hle_fn_801245C0);   /* daIceBall_c::isIceBallEnable */
    R(0) = gm_u8(R(29) + AC_PLAYER_NO);
    R(4) = 60;
    gm_set_u32(R(29) + ICE_ALIVE_TIMER, R(4));
    R(6) = D_80375AA8;
    R(0) = (uint32_t)(int8_t)R(0);
    R(4) = D_80375AA8 + 16;
    R(7) = R(0) << 2;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = gm_u32(R(6) + R(7));
    R(3) = gm_u32(R(4) + R(7));
    R(0) = R(5) + 1;
    gm_set_u32(R(6) + R(7), R(0));
    R(0) = R(3) + 1;
    gm_set_u32(R(4) + R(7), R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + AC_PARAM);
        R(4) = R(29) + ICE_LIQUID_HEIGHT;
        LFS(1, R(29) + AC_POS);
        R(3) = (R(0) >> 8) & 0x3u;
        R(0) = (R(0) >> 12) & 0x3u;
        gm_set_u8(R(29) + AC_CC_AMI_LINE, R(0));
        LFS(2, R(29) + AC_POS_Y);
        gm_set_u8(R(29) + AC_BC_AMI_LINE, R(0));
        gm_set_u8(R(29) + AC_RC_LINE_KIND, R(0));
        gm_set_u8(R(29) + AC_LAYER, R(3));
        gm_set_u8(R(29) + AC_CC_LAYER, R(3));
        gm_set_u8(R(29) + AC_BC_LAYER_2D8, R(3));
        BL(0x801233F8u, hle_checkWater__5dBc_cFffUcPf);
        R(0) = gm_u32(R(29) + AC_PARAM);
        R(4) = sp + 12;
        gm_set_u32(R(29) + ICE_LIQUID_TYPE, R(3));
        R(3) = R(29);
        R(0) = (R(0) >> 4) & 0x1u;
        LFS(0, F_0_D670);
        gm_set_u8(R(29) + AC_DIRECTION, R(0));
        STFS(sp + 12, 0);
        BL(0x8012341Cu, hle_fn_801237F0);   /* daIceBall_c::checkInitLine */
        if (CMPS(R(3), 0) != 0) {
            LFS(1, F_4_D674);
            LFS(0, sp + 12);
            FS(0, F(1) + F(0));
            STFS(R(29) + AC_POS_Y, 0);
        }
        R(3) = R(29);
        BL(0x8012343Cu, hle_fn_80123740);   /* daIceBall_c::checkInitVanish */
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u32(R(29) + AC_ACTOR_PROPERTIES);
            R(3) = 5;
            LFS(0, F_0_D670);
            R(0) = R(0) | 0x80u;
            STFS(R(29) + AC_CENTER_OFFS, 0);
            STFS(R(29) + AC_CENTER_OFFS_Y, 0);
            STFS(R(29) + AC_CENTER_OFFS_Z, 0);
            gm_set_u8(R(29) + AC_EAT_BEHAVIOR, R(3));
            gm_set_u32(R(29) + AC_ACTOR_PROPERTIES, R(0));
            R(3) = gm_u32(DSCSTAGE_C_M_INSTANCE);
            R(4) = gm_u32(DCD_C_M_INSTANCE);
            R(0) = gm_u8(R(3) + 4622);
            R(0) = R(0) * 944;
            R(3) = R(4) + R(0);
            if (CMPS(R(0) = gm_u32(R(3) + 44), 0) == 0) {
                R(3) = 0;
            }
            R(4) = R(29) + AC_POS;
            BL(0x801234D4u, hle_fn_8008E770);
            gm_set_u8(R(29) + AC_AREA_NO, R(3));
            R(4) = R(29);
            R(3) = R(29) + AC_CC;
            R(5) = D_802F4D00 + 52;
            BL(0x801234E8u, hle_ActivePhysics_InitWithStruct);
            R(0) = gm_u8(R(29) + AC_LAYER);
            R(3) = R(29) + AC_CC;
            gm_set_u8(R(29) + AC_CC_LAYER, R(0));
            BL(0x801234F8u, hle_ActivePhysics_AddToList);
            R(12) = gm_u32(R(29) + ICE_LIGHT_MASK);
            R(3) = R(29) + ICE_LIGHT_MASK;
            R(4) = R(29) + ICE_ALLOCATOR;
            R(5) = 3;
            R(12) = gm_u32(R(12) + 8);
            VCALL(12, 0x80123514u);
            LFS(1, F_4_D674);
            R(3) = sp + 24;
            LFS(0, R(29) + AC_POS_Y);
            R(4) = sp + 8;
            LFS(3, R(29) + AC_POS_Z);
            R(6) = 1;
            LFS(2, R(29) + AC_POS);
            FS(0, F(1) + F(0));
            STFS(sp + 24, 2);
            STFS(sp + 28, 0);
            STFS(sp + 32, 3);
            R(5) = gm_u8(R(29) + AC_LAYER);
            BL(0x80123548u, hle_checkTenjou__5dBc_cFPC7mVec3_cPfUcUc);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, sp + 8);
                LFS(0, F_6);
                LFS(2, R(29) + AC_POS_Y);
                FS(0, F(1) - F(0));
                if (F_GT(F(2), F(0))) {
                    STFS(R(29) + AC_POS_Y, 0);
                }
            }
            R(4) = R(29);
            R(3) = R(29) + AC_BC;
            R(5) = D_802F4D00 + 16;
            R(6) = D_802F4D00 + 28;
            R(7) = D_802F4D00 + 40;
            BL(0x80123584u, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
            LFS(2, R(29) + AC_POS);
            R(0) = 0;
            LFS(1, R(29) + AC_POS_Y);
            R(3) = R(29) + ICE_STATE_MGR;
            LFS(0, R(29) + AC_POS_Z);
            R(4) = SID_ICE_FIRE_MOVE;
            gm_set_u32(R(29) + ICE_HIT_ENTITY, R(0));
            STFS(R(29) + ICE_START_POS, 2);
            STFS(R(29) + ICE_START_POS_Y, 1);
            STFS(R(29) + ICE_START_POS_Z, 0);
            R(12) = gm_u32(R(29) + ICE_STATE_MGR);
            R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
            VCALL(12, 0x801235BCu);
            R(3) = 1;
        } else {
            R(3) = R(29);
            BL(0x8012344Cu, hle_fn_80123A00);   /* daIceBall_c::setDeleteEffect */
            NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 16;
            R(4) = R(29) + AC_POS;
            BL(0x8012345Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
            R(3) = R(30);
            R(5) = sp + 16;
            R(4) = 617;
            R(6) = 0;
            BL(0x80123470u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
            R(3) = R(29);
            BL(0x80123478u, hle_Delete__7fBase_cFv);
            R(3) = 0;
        }
    } else {
        R(3) = R(29);
        BL(0x801233BCu, hle_Delete__7fBase_cFv);
        R(3) = 0;
    }
}
/* 0x801235E0: daIceBall_c::execute() */
static void yo_ice_execute(GM_CTX) {
    I2_FN(0x801235E0u);
    NV_R(30, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + ICE_HIT_ENTITY), 0) != 0) {
        LWZU(12, 3, R(3) + 916);
        R(12) = gm_u32(R(12) + 40);
        VCALL(12, 0x80123614u);
        R(12) = gm_u32(R(3));
        NV_R(31, GM_HA(SID_ICE_KILL));
        R(4) = SID_ICE_KILL;
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x8012362Cu);
        R(0) = 0u - R(3);
        R(0) = R(0) | R(3);
        if (CMPS(R(0) = R(0) >> 31, 0) == 0) {
            R(12) = gm_u32(R(30) + ICE_STATE_MGR);
            R(3) = R(30) + ICE_STATE_MGR;
            R(4) = SID_ICE_KILL;
            R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
            VCALL(12, 0x80123654u);
        }
    }
    R(12) = gm_u32(R(30) + ICE_STATE_MGR);
    R(3) = R(30) + ICE_STATE_MGR;
    R(12) = gm_u32(R(12) + VT_SM_EXECUTE_STATE);
    VCALL(12, 0x80123668u);
    R(3) = R(30);
    BL(0x80123670u, hle_fn_801238B0);   /* daIceBall_c::lightProc */
    R(3) = 1;
}
/* 0x80123690: daIceBall_c::draw() */
static void yo_ice_draw(GM_CTX) {
    I2_FN(0x80123690u);
    LWZU(12, 3, R(3) + 1036);
    R(12) = gm_u32(R(12) + 16);
    VCALL(12, 0x801236ACu);
    R(3) = 1;
}
/* 0x801236C0: daIceBall_c::deleteReady() */
static void yo_ice_deleteReady(GM_CTX) {
    /* (empty) */
}
/* 0x801236D0: daIceBall_c::doDelete() */
static void yo_ice_doDelete(GM_CTX) {
    R(0) = gm_u8(R(3) + AC_PLAYER_NO);
    R(5) = D_80375AA8;
    R(0) = (uint32_t)(int8_t)R(0);
    R(6) = R(0) << 2;
    if (CMPS(R(4) = gm_u32(R(5) + R(6)), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(5) + R(6), R(0));
    }
    if (CMPS(R(0) = gm_u32(R(3) + ICE_ALIVE_TIMER), 0) == 0) {
        R(3) = 1;
    } else {
        R(0) = gm_u8(R(3) + AC_PLAYER_NO);
        R(4) = D_80375AB8;
        R(0) = (uint32_t)(int8_t)R(0);
        R(5) = R(0) << 2;
        if (CMPS(R(3) = gm_u32(R(4) + R(5)), 0) <= 0) {
            R(3) = 1;
        } else {
            R(0) = R(3) - 1;
            gm_set_u32(R(4) + R(5), R(0));
            R(3) = 1;
        }
    }
}
/* 0x80123740: bool daIceBall_c::checkInitVanish() */
static void yo_ice_checkInitVanish(GM_CTX) {
    I2_FN(0x80123740u);
    const gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + AC_BC;
    BL(0x80123760u, hle_checkWall__5dBc_cFPf);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u8(R(31) + AC_PLAYER_NO);
        R(3) = (uint32_t)(int8_t)R(3);
        BL(0x8012377Cu, hle_getPlayer__9daPyMng_cFi);
        LFS(1, R(3) + 172);
        R(3) = sp + 24;
        LFS(2, R(31) + AC_POS_Z);
        R(4) = sp + 12;
        LFS(0, R(31) + AC_POS_Y);
        R(5) = sp + 8;
        STFS(sp + 28, 0);
        R(7) = 1;
        LFS(0, F_0_D670);
        R(8) = 0;
        STFS(sp + 24, 1);
        STFS(sp + 32, 2);
        LFS(1, R(31) + AC_POS_Z);
        LFS(2, R(31) + AC_POS_Y);
        LFS(3, R(31) + AC_POS);
        STFS(sp + 12, 3);
        STFS(sp + 16, 2);
        STFS(sp + 20, 1);
        STFS(sp + 8, 0);
        R(6) = gm_u8(R(31) + AC_LAYER);
        BL(0x801237D0u, hle_checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c);
        R(0) = 0u - R(3);
        R(0) = R(0) | R(3);
        R(3) = R(0) >> 31;
    } else {
        R(3) = 1;
    }
}
/* 0x801237F0: bool daIceBall_c::checkInitLine(float &groundHeight) */
static void yo_ice_checkInitLine(GM_CTX) {
    I2_FN(0x801237F0u);
    const gptr sp = gm_frame_sp;
    LFS(1, F_10_D67C);
    R(6) = 1;
    R(7) = -1;
    NV_R(31, R(4));
    R(4) = sp + 8;
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS);
    FS(1, F(1) + F(0));
    LFS(0, F_0_D670);
    R(3) = sp + 12;
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 3);
    STFS(sp + 8, 0);
    R(5) = gm_u8(R(30) + AC_LAYER);
    BL(0x8012384Cu, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
    if (CMPS(R(3), 0) != 0 && (LFS(2, sp + 8), LFS(0, sp + 16), F_LT(F(2), F(0)))) {
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, F_3_D680);
        FS(0, F(1) - F(0));
        if (F_GE(F(2), F(0))) {
            STFS(R(31), 2);
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}
/* 0x801238B0: void daIceBall_c::lightProc() */
static void yo_ice_lightProc(GM_CTX) {
    I2_FN(0x801238B0u);
    const gptr sp = gm_frame_sp;
    R(4) = D_802F4D00;
    LFS(3, D_802F4D00 + 12);
    LFS(2, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS);
    STFS(R(3) + ICE_LIGHT_MASK_POS, 0);
    STFS(R(3) + ICE_LIGHT_MASK_POS_Y, 1);
    STFS(R(3) + ICE_LIGHT_MASK_POS_Z, 2);
    STFS(R(3) + ICE_LIGHT_MASK_RADIUS, 3);
    LWZU(12, 3, R(3) + 1036);
    STFS(sp + 8, 0);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    VCALL(12, 0x80123900u);
}
/* 0x80123910: daIceBall_c::setEatTongue() */
static void yo_ice_setEatTongue(GM_CTX) {
    I2_FN(0x80123910u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_REMOVE_CC);
    VCALL(12, 0x80123934u);
    R(12) = gm_u32(R(31) + ICE_STATE_MGR);
    R(3) = R(31) + ICE_STATE_MGR;
    R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
    R(4) = SID_ICE_EAT_IN;
    VCALL(12, 0x80123950u);
}
/* 0x80123970: bool daIceBall_c::bgCheck() */
static void yo_ice_bgCheck(GM_CTX) {
    I2_FN(0x80123970u);
    NV_R(31, R(3));
    R(3) = R(3) + AC_BC;
    BL(0x8012398Cu, hle_checkFoot__5dBc_cFv);
    R(4) = R(3);
    R(3) = R(31) + AC_RC;
    R(5) = 0;
    R(6) = 0;
    BL(0x801239A0u, hle_check__5dRc_cFUlUlUl);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + AC_BC_FLAGS);
        R(0) = R(0) | 0x8000u;
        gm_set_u32(R(31) + AC_BC_FLAGS, R(0));
    }
    R(3) = R(31) + AC_BC;
    R(4) = 0;
    BL(0x801239C0u, hle_checkWall__5dBc_cFPf);
    R(3) = R(31) + AC_BC;
    R(4) = 0;
    BL(0x801239CCu, hle_checkHead__5dBc_cFUl);
    R(3) = GM_HA(0x3C1FE03Fu);
    R(4) = gm_u32(R(31) + AC_BC_FLAGS);
    R(0) = 0x3C1FE03Fu;
    if (CMPS(R(0) = R(4) & R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}
/* 0x80123A00: void daIceBall_c::setDeleteEffect() */
static void yo_ice_setDeleteEffect(GM_CTX) {
    R(3) = R(3) + AC_POS;
    hle_SetIceBallMissshitEffect__15EffectManager_cFP7mVec3_c(ctx, base);
}
/* 0x80123A10: static void daIceBall_c::ccCallback_Iceball(dCc_c *self, dCc_c *other) */
static void yo_ice_ccCallback(GM_CTX) {
    I2_FN(0x80123A10u);
    const gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(4) + CC_CC_DATA_VS_DAMAGE);
    if (CMPS(R(0) = R(0) & 0x4u, 0) != 0) {
        R(0) = gm_u8(R(3) + CC_INFO);
        NV_R(31, gm_u32(R(3) + CC_OWNER));
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(3) + CC_INFO, R(0));
        R(3) = gm_u32(R(4) + CC_OWNER);
        if (CMPU(R(0) = gm_u8(R(3) + AC_KIND), 3) != 0) {
            if (CMPU(R(0) = gm_u8(R(4) + CC_CC_DATA_ATTACK), 6) != 0) {
                if (CMPU(R(0) = gm_u8(R(4) + CC_CC_DATA_KIND), 3) == 0) {
                    R(3) = R(31);
                    BL(0x80123B4Cu, hle_fn_80123A00);   /* daIceBall_c::setDeleteEffect */
                    R(0) = 1;
                    gm_set_u32(R(31) + 980, R(0));
                }
            } else {
                if (CMPU(R(0) = gm_u16(R(3) + AC_PROF_NAME), 261) == 0
                    && (R(0) = gm_u32(R(3) + AC_PARAM), CMPS(R(0) = R(0) & 0xFu, 1) == 0)) {
                    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
                    R(3) = sp + 8;
                    R(4) = R(31) + AC_POS;
                    BL(0x80123B10u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
                    R(3) = R(30);
                    R(5) = sp + 8;
                    R(4) = 617;
                    R(6) = 0;
                    BL(0x80123B24u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
                }
                R(3) = R(31);
                BL(0x80123B2Cu, hle_fn_80123A00);   /* daIceBall_c::setDeleteEffect */
                R(0) = 1;
                gm_set_u32(R(31) + 980, R(0));
            }
        } else {
            if (CMPU(R(0) = gm_u16(R(3) + AC_PROF_NAME), 501) == 0) {
                LFS(1, R(31) + AC_SPEED_Y);
                LFS(0, F_0_D670);
                if (F_GE(F(1), F(0))) return;
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 40);
                VCALL(12, 0x80123A84u);
                R(12) = gm_u32(R(3));
                R(4) = SID_ICE_FIRE_MOVE;
                R(12) = gm_u32(R(12) + 20);
                VCALL(12, 0x80123A9Cu);
                R(0) = 0u - R(3);
                R(0) = R(0) | R(3);
                if (CMPS(R(0) = R(0) >> 31, 0) != 0) {
                    R(12) = gm_u32(R(31) + 916);
                    R(3) = R(31) + 916;
                    R(12) = gm_u32(R(12) + 24);
                    R(4) = SID_ICE_MOVE;
                    VCALL(12, 0x80123AC8u);
                    return;
                }
            }
            R(0) = 1;
            gm_set_u32(R(31) + 980, R(0));
        }
    }
}
/* 0x80123B70: void daIceBall_c::chgZpos() */
static void yo_ice_chgZpos(GM_CTX) {
    I2_FN(0x80123B70u);
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u8(R(3) + AC_LAYER), 0) != 0) {
        if (CMPU(R(0), 1) == 0) {
            LFS(0, F_NEG_1800_D688);
            STFS(R(3) + AC_POS_Z, 0);
        }
    } else {
        LFS(1, R(3) + AC_POS);
        LFS(2, R(3) + AC_POS_Y);
        R(3) = R(0);
        BL(0x80123BA0u, hle_checkWireNet__5dBc_cFffUc);
        if (CMPS(R(3), 0) == 0) {
            LFS(0, F_2000_D684);
            STFS(R(31) + AC_POS_Z, 0);
        } else {
            LFS(1, R(31) + ICE_START_POS_Z);
            LFS(0, F_0_D670);
            if (!F_GE(F(1), F(0))) {
                STFS(R(31) + AC_POS_Z, 1);
            } else {
                LFS(0, F_2000_D684);
                STFS(R(31) + AC_POS_Z, 0);
            }
        }
    }
}
/* 0x80123C00: bool daIceBall_c::cullCheck() */
static void yo_ice_cullCheck(GM_CTX) {
    I2_FN(0x80123C00u);
    const gptr sp = gm_frame_sp;
    LFS(1, F_64_D68C);
    R(4) = D_802F4D58;
    LFS(0, F_32_D690);
    R(5) = sp + 8;
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    R(6) = gm_u8(R(3) + AC_AREA_NO);
    R(3) = R(3) + AC_POS;
    BL(0x80123C3Cu, hle_screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc);
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(3) = R(0) >> 31;
}
/* 0x80123C60: daIceBall_c::eatMove() */
static void yo_ice_eatMove(GM_CTX) {
    I2_FN(0x80123C60u);
    NV_R(31, R(3));
    BL(0x80123C78u, hle__vf94__13dStageActor_cFPv);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, F_2);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
}
/* 0x80123CA0: bool daIceBall_c::checkDeleteBg() */
static void yo_ice_checkDeleteBg(GM_CTX) {
    I2_FN(0x80123CA0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + AC_BC_FLAGS);
    R(0) = R(4) & 0x3C000000u;
    if (CMPS(R(0) = RLWIMI(R(0), R(4), 0, 0x3Fu), 0) == 0) {
        if (CMPS(R(0) = R(4) & 0x8000u, 0) == 0
            || (R(4) = 512,
                R(3) = R(3) + AC_RC,
                BL(0x80123CE0u, hle_isRideFlag__5dRc_cFUs),
                CMPS(R(0) = R(3) & 0xFFFFu, 0) == 0)) {
            R(3) = R(31) + AC_BC;
            BL(0x80123CF8u, hle_getFootAttr__5dBc_cFv);
            if (CMPU(R(0) = R(3) & 0xFFFFu, 3) != 0) {
                R(4) = gm_u8(R(31) + AC_DIRECTION);
                R(3) = R(31) + AC_BC;
                BL(0x80123D18u, hle_getSakaAngle__5dBc_cFUc);
                if (CMPS(R(0) = (uint32_t)(int16_t)R(3), 11542) < 0) {
                    R(3) = R(31) + AC_RC;
                    BL(0x80123D34u, hle_getRide__5dRc_cCFv);
                    if (CMPS(R(3), 0) == 0
                        || (R(3) = R(31) + AC_RC,
                            BL(0x80123D44u, hle_getRide__5dRc_cCFv),
                            R(0) = gm_u32(R(3) + 60),
                            CMPS(R(0) = R(0) & 0x1000u, 0) == 0)) {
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
    } else {
        R(3) = 1;
    }
}
/* 0x80123D70: bool daIceBall_c::waterlineCheck() */
static void yo_ice_waterlineCheck(GM_CTX) {
    I2_FN(0x80123D70u);
    NV_R(29, R(3));
    R(4) = R(29) + ICE_LIQUID_HEIGHT;
    NV_R(31, gm_u32(R(3) + ICE_LIQUID_TYPE));
    LFS(1, R(3) + AC_POS);
    LFS(2, R(3) + AC_POS_Y);
    R(3) = gm_u8(R(3) + AC_LAYER);
    BL(0x80123DA4u, hle_checkWater__5dBc_cFffUcPf);
    gm_set_u32(R(29) + ICE_LIQUID_TYPE, R(3));
    NV_R(30, 0);
    if (CMPS(R(3), 1) == 0) {
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(30);
        } else {
            LFS(1, R(29) + ICE_LIQUID_HEIGHT);
            R(3) = R(29);
            BL(0x80123DE4u, hle_fn_80123E60);   /* daIceBall_c::waterSplash */
            R(3) = R(30);
        }
    } else if (CMPS(R(3), 2) == 0) {
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(30);
        } else {
            LFS(1, R(29) + AC_POS_Y);
            R(3) = R(29);
            BL(0x80123DFCu, hle_fn_80123E60);   /* daIceBall_c::waterSplash */
            R(3) = R(30);
        }
    } else if (CMPS(R(3), 3) == 0) {
        if (CMPS(R(31), 0) == 0) {
            LFS(1, R(29) + ICE_LIQUID_HEIGHT);
            R(3) = R(29);
            BL(0x80123E14u, hle_fn_80123F30);   /* daIceBall_c::yoganSplash */
        }
        NV_R(30, 1);
        R(3) = R(30);
    } else if (CMPS(R(3), 4) == 0) {
        if (CMPS(R(31), 0) == 0) {
            LFS(1, R(29) + ICE_LIQUID_HEIGHT);
            R(3) = R(29);
            BL(0x80123E30u, hle_fn_80123FF0);   /* daIceBall_c::poisonSplash */
        }
        NV_R(30, 1);
        R(3) = R(30);
    } else {
        R(3) = R(30);
    }
}
/* 0x80123E60: void daIceBall_c::waterSplash(float height) */
static void yo_ice_waterSplash(GM_CTX) {
    I2_FN(0x80123E60u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_6500);
    R(4) = sp + 28;
    NV_R(30, R(3));
    LFS(2, R(3) + AC_POS);
    R(3) = sp + 8;
    STFS(sp + 28, 2);
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    BL(0x80123E9Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 613;
    R(6) = 0;
    BL(0x80123EB0u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    LFS(1, sp + 32);
    LFS(0, R(30) + AC_POS_Y);
    if (!F_EQ(F(1), F(0))) {
        R(0) = gm_u8(R(30) + AC_LAYER);
        R(0) = R(0) << 16;
        R(5) = R(0) | 0x2u;
    } else {
        R(0) = gm_u8(R(30) + AC_LAYER);
        R(0) = R(0) << 16;
        R(5) = R(0) | 0x1u;
    }
    LFS(0, F_1_D69C);
    R(4) = sp + 28;
    STFS(sp + 16, 0);
    R(7) = sp + 16;
    R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    R(6) = -1;
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    BL(0x80123F00u, hle_createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(4) = 8;
    LFS(1, sp + 28);
    LFS(2, sp + 32);
    BL(0x80123F14u, hle_setWaterInWave__5dBg_cFffUc);
}
/* 0x80123F30: void daIceBall_c::yoganSplash(float height) */
static void yo_ice_yoganSplash(GM_CTX) {
    I2_FN(0x80123F30u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_6500);
    R(4) = sp + 40;
    NV_R(30, R(3));
    LFS(2, R(3) + AC_POS);
    R(3) = sp + 8;
    STFS(sp + 40, 2);
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    BL(0x80123F6Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 644;
    R(6) = 0;
    BL(0x80123F80u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    R(0) = gm_u8(R(30) + AC_LAYER);
    R(4) = sp + 40;
    LFS(0, F_0_6_D6A0);
    R(7) = sp + 16;
    R(0) = R(0) << 16;
    STFS(sp + 28, 0);
    R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    R(5) = R(0) | 0x4u;
    STFS(sp + 32, 0);
    R(6) = -1;
    STFS(sp + 36, 0);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    BL(0x80123FBCu, hle_createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(4) = 18;
    LFS(1, sp + 40);
    LFS(2, sp + 44);
    BL(0x80123FD0u, hle_setWaterInWave__5dBg_cFffUc);
}
/* 0x80123FF0: void daIceBall_c::poisonSplash(float height) */
static void yo_ice_poisonSplash(GM_CTX) {
    I2_FN(0x80123FF0u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_6500);
    R(4) = sp + 40;
    NV_R(30, R(3));
    LFS(2, R(3) + AC_POS);
    R(3) = sp + 8;
    STFS(sp + 40, 2);
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    BL(0x8012402Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 643;
    R(6) = 0;
    BL(0x80124040u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    R(0) = gm_u8(R(30) + AC_LAYER);
    R(4) = sp + 40;
    LFS(0, F_0_6_D6A0);
    R(7) = sp + 16;
    R(0) = R(0) << 16;
    STFS(sp + 28, 0);
    R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    R(5) = R(0) | 0x6u;
    STFS(sp + 32, 0);
    R(6) = -1;
    STFS(sp + 36, 0);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    BL(0x8012407Cu, hle_createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c);
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(4) = 25;
    LFS(1, sp + 40);
    LFS(2, sp + 44);
    BL(0x80124090u, hle_setWaterInWave__5dBg_cFffUc);
}
/* 0x801240B0: void daIceBall_c::initializeState_FireMove() */
static void yo_ice_initializeState_FireMove(GM_CTX) {
    R(0) = gm_u8(R(3) + AC_DIRECTION);
    R(4) = D_8042D6A8;
    LFS(3, F_NEG_0_4375_D6B0);
    R(0) = R(0) << 2;
    LFS(2, F_NEG_4_D6B4);
    LFS(4, R(4) + R(0));
    LFS(1, F_NEG_3_D6B8);
    LFS(0, F_0_D670);
    STFS(R(3) + AC_ACCEL_Y, 3);
    STFS(R(3) + AC_MAX_FALL_SPEED, 2);
    STFS(R(3) + AC_SPEED, 4);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 0);
}
/* 0x801240F0: void daIceBall_c::finalizeState_FireMove() */
static void yo_ice_finalizeState_FireMove(GM_CTX) {
    /* (empty) */
}
/* 0x80124100: void daIceBall_c::executeState_FireMove() */
static void yo_ice_executeState_FireMove(GM_CTX) {
    I2_FN(0x80124100u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = R(3) + AC_POS;
    BL(0x80124120u, hle_SetIceBallEffect__15EffectManager_cFP7mVec3_c);
    if (CMPS(R(0) = gm_u32(R(30) + ICE_ALIVE_TIMER), 0) != 0
        && (ADDIC(0, 0, -1), gm_set_u32(R(30) + ICE_ALIVE_TIMER, R(0)), CMPS(R(0), 0) == 0)) {
        R(0) = gm_u8(R(30) + AC_PLAYER_NO);
        R(4) = D_80375AB8;
        R(0) = (uint32_t)(int8_t)R(0);
        R(5) = R(0) << 2;
        if (CMPS(R(3) = gm_u32(R(4) + R(5)), 0) > 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(4) + R(5), R(0));
        }
    }
    R(3) = R(30);
    BL(0x80124168u, hle_fn_8006CE70);
    R(3) = R(30);
    BL(0x80124170u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30);
    BL(0x80124178u, hle_fn_80123B70);   /* daIceBall_c::chgZpos */
    R(3) = R(30);
    BL(0x80124180u, hle_fn_80123970);   /* daIceBall_c::bgCheck */
    R(0) = gm_u32(R(30) + AC_BC_FLAGS);
    if (CMPS(R(0) = R(0) & 0x1FE000u, 0) == 0) {
        R(3) = R(30);
        BL(0x801241B4u, hle_fn_80123D70);   /* daIceBall_c::waterlineCheck */
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            BL(0x801241D8u, hle_fn_80123CA0);   /* daIceBall_c::checkDeleteBg */
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(30);
                BL(0x80124220u, hle_fn_80123C00);   /* daIceBall_c::cullCheck */
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(30);
                    BL(0x80124230u, hle_Delete__7fBase_cFv);
                }
            } else {
                NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(3) = sp + 8;
                R(4) = R(30) + AC_POS;
                BL(0x801241F0u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 617;
                R(6) = 0;
                BL(0x80124204u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
                R(3) = R(30);
                BL(0x8012420Cu, hle_fn_80123A00);   /* daIceBall_c::setDeleteEffect */
                R(3) = R(30);
                BL(0x80124214u, hle_Delete__7fBase_cFv);
            }
        } else {
            R(3) = R(30);
            BL(0x801241C4u, hle_fn_80123A00);   /* daIceBall_c::setDeleteEffect */
            R(3) = R(30);
            BL(0x801241CCu, hle_Delete__7fBase_cFv);
        }
    } else {
        R(12) = gm_u32(R(30) + ICE_STATE_MGR);
        R(3) = R(30) + ICE_STATE_MGR;
        R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
        R(4) = SID_ICE_MOVE;
        VCALL(12, 0x801241A8u);
    }
}
/* 0x80124250: void daIceBall_c::initializeState_Move() */
static void yo_ice_initializeState_Move(GM_CTX) {
    I2_FN(0x80124250u);
    NV_R(31, R(3));
    R(3) = gm_u8(R(3) + AC_PLAYER_NO);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x80124270u, hle_getPlayer__9daPyMng_cFi);
    R(4) = GM_HA(D_802F4D00);
    LFS(1, R(3) + 232);
    LFS(3, D_802F4D00);
    R(3) = D_802F4D00;
    LFS(2, D_802F4D00 + 4);
    if (!F_GT(F(1), F(3))) {
        FNEG(0, 3);
        if (!F_LT(F(1), F(0))) {
            FS(1, F(2) * F(1));
        } else {
            FNEG(2, 2);
            LFS(0, D_802F4D00 + 8);
            FS(1, F(1) + F(3));
            FS(2, F(2) * F(3));
            FS(0, F(1) * F(0));
            FS(1, F(2) + F(0));
        }
    } else {
        FS(1, F(1) - F(3));
        LFS(0, D_802F4D00 + 8);
        FS(2, F(2) * F(3));
        FS(0, F(1) * F(0));
        FS(1, F(2) + F(0));
    }
    R(0) = gm_u8(R(31) + AC_DIRECTION);
    R(4) = D_8042D6C0;
    LFS(5, F_3_7);
    R(3) = D_8042D6C8;
    R(0) = R(0) << 2;
    LFS(4, F_0_D670);
    LFS(0, R(4) + R(0));
    LFS(3, F_NEG_0_15);
    FS(6, F(1) + F(0));
    LFS(2, R(3) + R(0));
    LFS(1, F_NEG_3_D6B8);
    LFS(0, F_0_04);
    STFS(R(31) + AC_SPEED, 6);
    STFS(R(31) + AC_SPEED_Y, 5);
    STFS(R(31) + AC_SPEED_Z, 4);
    STFS(R(31) + AC_ACCEL_Y, 3);
    STFS(R(31) + AC_SPEED_MAX, 2);
    STFS(R(31) + AC_MAX_FALL_SPEED, 1);
    STFS(R(31) + AC_ACCEL_F, 0);
}
/* 0x80124330: void daIceBall_c::finalizeState_Move() */
static void yo_ice_finalizeState_Move(GM_CTX) {
    /* (empty) */
}
/* 0x80124340: void daIceBall_c::executeState_Move() */
static void yo_ice_executeState_Move(GM_CTX) {
    I2_FN(0x80124340u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = R(3) + AC_POS;
    BL(0x80124360u, hle_SetIceBallEffect__15EffectManager_cFP7mVec3_c);
    if (CMPS(R(0) = gm_u32(R(30) + ICE_ALIVE_TIMER), 0) != 0
        && (ADDIC(0, 0, -1), gm_set_u32(R(30) + ICE_ALIVE_TIMER, R(0)), CMPS(R(0), 0) == 0)) {
        R(0) = gm_u8(R(30) + AC_PLAYER_NO);
        R(4) = D_80375AB8;
        R(0) = (uint32_t)(int8_t)R(0);
        R(5) = R(0) << 2;
        if (CMPS(R(3) = gm_u32(R(4) + R(5)), 0) > 0) {
            R(0) = R(3) - 1;
            gm_set_u32(R(4) + R(5), R(0));
        }
    }
    R(3) = R(30);
    BL(0x801243A8u, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x801243B0u, hle_fn_8006CE70);
    R(3) = R(30);
    BL(0x801243B8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30);
    BL(0x801243C0u, hle_fn_80123B70);   /* daIceBall_c::chgZpos */
    R(3) = R(30);
    BL(0x801243C8u, hle_fn_80123D70);   /* daIceBall_c::waterlineCheck */
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        BL(0x801243ECu, hle_fn_80123970);   /* daIceBall_c::bgCheck */
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30) + AC_RC;
            BL(0x80124434u, hle_getRide__5dRc_cCFv);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(30);
                BL(0x8012447Cu, hle_fn_80123C00);   /* daIceBall_c::cullCheck */
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(30);
                    BL(0x8012448Cu, hle_Delete__7fBase_cFv);
                }
            } else {
                NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
                R(3) = sp + 8;
                R(4) = R(30) + AC_POS;
                BL(0x8012444Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 617;
                R(6) = 0;
                BL(0x80124460u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
                R(3) = R(30);
                BL(0x80124468u, hle_fn_80123A00);   /* daIceBall_c::setDeleteEffect */
                R(3) = R(30);
                BL(0x80124470u, hle_Delete__7fBase_cFv);
            }
        } else {
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 16;
            R(4) = R(30) + AC_POS;
            BL(0x80124404u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
            R(3) = R(31);
            R(5) = sp + 16;
            R(4) = 617;
            R(6) = 0;
            BL(0x80124418u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
            R(3) = R(30);
            BL(0x80124420u, hle_fn_80123A00);   /* daIceBall_c::setDeleteEffect */
            R(3) = R(30);
            BL(0x80124428u, hle_Delete__7fBase_cFv);
        }
    } else {
        R(3) = R(30);
        BL(0x801243D8u, hle_fn_80123A00);   /* daIceBall_c::setDeleteEffect */
        R(3) = R(30);
        BL(0x801243E0u, hle_Delete__7fBase_cFv);
    }
}
/* 0x801244B0: void daIceBall_c::initializeState_EatIn() */
static void yo_ice_initializeState_EatIn(GM_CTX) {
    /* (empty) */
}
/* 0x801244C0: void daIceBall_c::finalizeState_EatIn() */
static void yo_ice_finalizeState_EatIn(GM_CTX) {
    /* (empty) */
}
/* 0x801244D0: void daIceBall_c::executeState_EatIn() */
static void yo_ice_executeState_EatIn(GM_CTX) {
    I2_FN(0x801244D0u);
    NV_R(31, R(3));
    R(3) = R(3) + AC_POS;
    BL(0x801244ECu, hle_SetIceBallEffect__15EffectManager_cFP7mVec3_c);
    if (CMPU(R(0) = gm_u8(R(31) + AC_EAT_STATE), 2) == 0) {
        R(12) = gm_u32(R(31) + ICE_STATE_MGR);
        R(3) = R(31) + ICE_STATE_MGR;
        R(12) = gm_u32(R(12) + VT_SM_CHANGE_STATE);
        R(4) = SID_ICE_EAT_NOW;
        VCALL(12, 0x80124514u);
    }
}
/* 0x80124530: void daIceBall_c::initializeState_EatNow() */
static void yo_ice_initializeState_EatNow(GM_CTX) {
    /* (empty) */
}
/* 0x80124540: void daIceBall_c::finalizeState_EatNow() */
static void yo_ice_finalizeState_EatNow(GM_CTX) {
    /* (empty) */
}
/* 0x80124550: void daIceBall_c::executeState_EatNow() */
static void yo_ice_executeState_EatNow(GM_CTX) {
    /* (empty) */
}
/* 0x80124560: void daIceBall_c::initializeState_Kill() */
static void yo_ice_initializeState_Kill(GM_CTX) {
    I2_FN(0x80124560u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_REMOVE_CC);
    VCALL(12, 0x80124584u);
    R(3) = R(31);
    BL(0x8012458Cu, hle_Delete__7fBase_cFv);
}
/* 0x801245A0: void daIceBall_c::finalizeState_Kill() */
static void yo_ice_finalizeState_Kill(GM_CTX) {
    /* (empty) */
}
/* 0x801245B0: void daIceBall_c::executeState_Kill() */
static void yo_ice_executeState_Kill(GM_CTX) {
    /* (empty) */
}
/* 0x801245C0: static bool daIceBall_c::isIceBallEnable(int playerNo, CreateKind_e kind) */
static void yo_ice_isIceBallEnable(GM_CTX) {
    R(6) = R(3) << 2;
    R(5) = D_80375AA8;
    if (CMPS(R(0) = gm_u32(R(5) + R(6)), 6) >= 0) {
        R(3) = 0;
    } else if (CMPS(R(4), 1) != 0) {
        R(3) = D_80375AB8;
        if (CMPS(R(0) = gm_u32(R(3) + R(6)), 2) >= 0) {
            R(3) = 0;
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}
/* 0x80124610: daIceBall_c::~daIceBall_c() */
static void yo_ice_dt(GM_CTX) {
    I2_FN(0x80124610u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        R(4) = -1;
        R(3) = R(3) + ICE_ALLOCATOR;
        BL(0x80124640u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8012464Cu, hle___dt__13dActorState_cFv);
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8012465Cu, hle__Z17FreeFromGameHeap1Pv);
            R(3) = R(30);
        }
    }
}
/* 0x80124680: the static init: the state IDs, the unit's static objects */
static void yo_ice_sinit(GM_CTX) {
    I2_FN(0x80124680u); R11_AT(224);
    const gptr sp = gm_frame_sp;
    NV_R(28, D_80324760);
    R(3) = PMF_ICE_FIRE_MOVE;
    NV_R(27, gm_u32(PMF_ICE_FIRE_MOVE));
    R(6) = D_80324760 + 272;
    R(5) = D_80324760 + 284;
    R(12) = gm_u32(D_80324760 + 264);
    NV_R(29, D_80375AA8);
    R(11) = gm_u32(D_80324760 + 268);
    R(4) = D_80324760 + 440;
    R(10) = gm_u32(D_80324760 + 272);
    R(3) = SID_ICE_FIRE_MOVE;
    R(9) = gm_u32(D_80324760 + 276);
    R(8) = gm_u32(D_80324760 + 280);
    R(7) = gm_u32(D_80324760 + 284);
    R(6) = gm_u32(D_80324760 + 288);
    R(0) = gm_u32(D_80324760 + 292);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80124704u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_ICE_FIRE_MOVE;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, VTBL_SF_STATE_ID_DA_ICE_BALL);
    R(12) = gm_u32(sp + 180);
    NV_R(31, GM_HA(FN_80124A80));
    R(11) = gm_u32(sp + 184);
    R(4) = FN_80124A80;
    R(10) = gm_u32(sp + 164);
    R(5) = D_80375AA8 + 32;
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(SID_ICE_FIRE_MOVE, R(30));
    gm_set_u32(D_80375AA8 + 60, R(27));
    gm_set_u32(D_80375AA8 + 64, R(12));
    gm_set_u32(D_80375AA8 + 68, R(11));
    gm_set_u32(D_80375AA8 + 72, R(10));
    gm_set_u32(D_80375AA8 + 76, R(9));
    gm_set_u32(D_80375AA8 + 80, R(8));
    gm_set_u32(D_80375AA8 + 84, R(7));
    gm_set_u32(D_80375AA8 + 88, R(6));
    gm_set_u32(D_80375AA8 + 92, R(0));
    BL(0x8012476Cu, __register_global_object_802DC780);
    R(3) = PMF_ICE_MOVE;
    R(6) = D_80324760 + 308;
    R(5) = D_80324760 + 320;
    NV_R(27, gm_u32(PMF_ICE_MOVE));
    R(12) = gm_u32(D_80324760 + 300);
    R(4) = D_80324760 + 472;
    R(11) = gm_u32(D_80324760 + 304);
    R(3) = SID_ICE_MOVE;
    R(10) = gm_u32(D_80324760 + 308);
    R(9) = gm_u32(D_80324760 + 312);
    R(8) = gm_u32(D_80324760 + 316);
    R(7) = gm_u32(D_80324760 + 320);
    R(6) = gm_u32(D_80324760 + 324);
    R(0) = gm_u32(D_80324760 + 328);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x801247CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_ICE_MOVE;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = FN_80124A80;
    R(11) = gm_u32(sp + 148);
    R(5) = D_80375AA8 + 96;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(SID_ICE_MOVE, R(30));
    gm_set_u32(D_80375AA8 + 124, R(27));
    gm_set_u32(D_80375AA8 + 128, R(12));
    gm_set_u32(D_80375AA8 + 132, R(11));
    gm_set_u32(D_80375AA8 + 136, R(10));
    gm_set_u32(D_80375AA8 + 140, R(9));
    gm_set_u32(D_80375AA8 + 144, R(8));
    gm_set_u32(D_80375AA8 + 148, R(7));
    gm_set_u32(D_80375AA8 + 152, R(6));
    gm_set_u32(D_80375AA8 + 156, R(0));
    BL(0x80124828u, __register_global_object_802DC780);
    R(3) = PMF_ICE_EAT_IN;
    R(6) = D_80324760 + 344;
    R(5) = D_80324760 + 356;
    NV_R(27, gm_u32(PMF_ICE_EAT_IN));
    R(12) = gm_u32(D_80324760 + 336);
    R(4) = D_80324760 + 500;
    R(11) = gm_u32(D_80324760 + 340);
    R(3) = SID_ICE_EAT_IN;
    R(10) = gm_u32(D_80324760 + 344);
    R(9) = gm_u32(D_80324760 + 348);
    R(8) = gm_u32(D_80324760 + 352);
    R(7) = gm_u32(D_80324760 + 356);
    R(6) = gm_u32(D_80324760 + 360);
    R(0) = gm_u32(D_80324760 + 364);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80124888u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_ICE_EAT_IN;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = FN_80124A80;
    R(11) = gm_u32(sp + 112);
    R(5) = D_80375AA8 + 160;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(SID_ICE_EAT_IN, R(30));
    gm_set_u32(D_80375AA8 + 188, R(27));
    gm_set_u32(D_80375AA8 + 192, R(12));
    gm_set_u32(D_80375AA8 + 196, R(11));
    gm_set_u32(D_80375AA8 + 200, R(10));
    gm_set_u32(D_80375AA8 + 204, R(9));
    gm_set_u32(D_80375AA8 + 208, R(8));
    gm_set_u32(D_80375AA8 + 212, R(7));
    gm_set_u32(D_80375AA8 + 216, R(6));
    gm_set_u32(D_80375AA8 + 220, R(0));
    BL(0x801248E4u, __register_global_object_802DC780);
    R(3) = PMF_ICE_EAT_NOW;
    R(6) = D_80324760 + 380;
    R(5) = D_80324760 + 392;
    NV_R(27, gm_u32(PMF_ICE_EAT_NOW));
    R(12) = gm_u32(D_80324760 + 372);
    R(4) = D_80324760 + 528;
    R(11) = gm_u32(D_80324760 + 376);
    R(3) = SID_ICE_EAT_NOW;
    R(10) = gm_u32(D_80324760 + 380);
    R(9) = gm_u32(D_80324760 + 384);
    R(8) = gm_u32(D_80324760 + 388);
    R(7) = gm_u32(D_80324760 + 392);
    R(6) = gm_u32(D_80324760 + 396);
    R(0) = gm_u32(D_80324760 + 400);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80124944u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_ICE_EAT_NOW;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = FN_80124A80;
    R(11) = gm_u32(sp + 76);
    R(5) = D_80375AA8 + 224;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(SID_ICE_EAT_NOW, R(30));
    gm_set_u32(D_80375AA8 + 252, R(27));
    gm_set_u32(D_80375AA8 + 256, R(12));
    gm_set_u32(D_80375AA8 + 260, R(11));
    gm_set_u32(D_80375AA8 + 264, R(10));
    gm_set_u32(D_80375AA8 + 268, R(9));
    gm_set_u32(D_80375AA8 + 272, R(8));
    gm_set_u32(D_80375AA8 + 276, R(7));
    gm_set_u32(D_80375AA8 + 280, R(6));
    gm_set_u32(D_80375AA8 + 284, R(0));
    BL(0x801249A0u, __register_global_object_802DC780);
    R(3) = PMF_ICE_KILL;
    R(6) = D_80324760 + 416;
    R(5) = D_80324760 + 428;
    NV_R(27, gm_u32(PMF_ICE_KILL));
    R(12) = gm_u32(D_80324760 + 408);
    R(4) = D_80324760 + 556;
    R(11) = gm_u32(D_80324760 + 412);
    R(3) = SID_ICE_KILL;
    R(10) = gm_u32(D_80324760 + 416);
    R(9) = gm_u32(D_80324760 + 420);
    R(8) = gm_u32(D_80324760 + 424);
    R(7) = gm_u32(D_80324760 + 428);
    R(6) = gm_u32(D_80324760 + 432);
    R(0) = gm_u32(D_80324760 + 436);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80124A00u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_ICE_KILL;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = FN_80124A80;
    R(10) = gm_u32(sp + 20);
    R(5) = D_80375AA8 + 288;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SID_ICE_KILL, R(30));
    gm_set_u32(D_80375AA8 + 316, R(28));
    gm_set_u32(D_80375AA8 + 320, R(12));
    gm_set_u32(D_80375AA8 + 324, R(11));
    gm_set_u32(D_80375AA8 + 328, R(10));
    gm_set_u32(D_80375AA8 + 332, R(9));
    gm_set_u32(D_80375AA8 + 336, R(8));
    gm_set_u32(D_80375AA8 + 340, R(7));
    gm_set_u32(D_80375AA8 + 344, R(6));
    gm_set_u32(D_80375AA8 + 348, R(0));
    BL(0x80124A5Cu, __register_global_object_802DC780);
}
/* 0x8014B2C0: daYoshi_c's build function (YOSHI's profile) */
static void yo_build(GM_CTX) {
    I2_FN(0x8014B2C0u);
    R(3) = 6088;
    BL(0x8014B2D4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8014B2E0u, hle_fn_8014B2F0);   /* daYoshi_c::daYoshi_c */
    }
}
/* 0x8014B2F0: daYoshi_c::daYoshi_c() */
static void yo_ct(GM_CTX) {
    I2_FN(0x8014B2F0u); R11_AT(32);
    NV_R(27, R(3));
    BL(0x8014B30Cu, hle_fn_800460D0);   /* daPlBase_c::daPlBase_c */
    R(3) = R(27) + YO_MDL_MNG;
    R(4) = VTBL_daYoshi_c;
    gm_set_u32(R(27) + AC_VTABLE, R(4));
    R(4) = 5;
    BL(0x8014B324u, hle___ct__11dPyMdlMng_cFQ211dPyMdlMng_c11ModelType_e);
    R(3) = VTBL_S_STATE_MGR_DA_YOSHI;
    R(9) = D_802FEAF8;
    R(8) = VTBL_SF_STATE_FCT_DA_YOSHI;
    R(7) = VTBL_SF_STATE_DA_YOSHI;
    NV_R(30, 0);
    gm_set_u32(R(27) + YO_EAT_STATE_MGR, R(3));
    R(5) = R(27) + 5352;
    R(4) = R(27) + 5348;
    R(3) = R(27) + 5368;
    gm_set_u32(R(27) + 5348, R(9));
    R(6) = DSTATEBASE_C_MNOSTATE;
    gm_set_u32(R(27) + 5352, R(8));
    gm_set_u32(R(27) + 5356, R(7));
    gm_set_u32(R(27) + 5360, R(27));
    gm_set_u32(R(27) + 5364, R(30));
    BL(0x8014B378u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    NV_R(29, R(27) + YO_SWEAT_RUN_EFFECT);
    R(3) = VTBL_SF_STATE_MGR_DA_YOSHI;
    gm_set_u32(R(27) + YO_EAT_STATE_MGR, R(3));
    R(3) = R(29);
    BL(0x8014B390u, hle___ct__Q23EGG6EffectFv);
    NV_R(28, R(27) + YO_SWEAT_EFFECT);
    NV_R(31, VTBL_MEF_LEVELEFFECT_C);
    gm_set_u32(R(29) + (YO_SWEAT_RUN_EFFECT - YO_SWEAT_RUN_EFFECT), R(31));
    R(3) = R(28);
    gm_set_u32(R(29) + 276, R(30));
    gm_set_u32(R(29) + 280, R(30));
    gm_set_u8(R(29) + 284, R(30));
    gm_set_u8(R(29) + 285, R(30));
    gm_set_u32(R(29) + 288, R(30));
    gm_set_u32(R(29) + 292, R(30));
    BL(0x8014B3C0u, hle___ct__Q23EGG6EffectFv);
    gm_set_u32(R(28) + (YO_SWEAT_EFFECT - YO_SWEAT_EFFECT), R(31));
    R(3) = R(27);
    R(4) = 2;
    gm_set_u32(R(28) + 276, R(30));
    gm_set_u32(R(28) + 280, R(30));
    gm_set_u8(R(28) + 284, R(30));
    gm_set_u8(R(28) + 285, R(30));
    gm_set_u32(R(28) + 288, R(30));
    gm_set_u32(R(28) + 292, R(30));
    BL(0x8014B3E8u, hle_fn_800646E0);
    R(0) = R(27) + YO_MDL_MNG;
    R(3) = 4;
    gm_set_u8(R(27) + AC_EXEC_STOP_MASK, R(3));
    R(3) = R(27);
    R(4) = gm_u32(R(27) + YO_MDL);
    gm_set_u8(R(27) + AC_EAT_BEHAVIOR, R(30));
    gm_set_u32(R(27) + PL_MDL_MNG, R(0));
    gm_set_u32(R(4) + 32, R(27));
    BL(0x8014B40Cu, hle_fn_80060F20);
    R(3) = R(27);
}
/* 0x8014B430: sFState_c<daYoshi_c>::the destructor */
static void yo_state_dt(GM_CTX) {
    I2_FN(0x8014B430u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
    } else {
        BL(0x8014B458u, hle___dl__FPv);
        R(3) = R(31);
    }
}
/* 0x8014B470: sFStateFct_c<daYoshi_c>::the destructor */
static void yo_stfct_dt(GM_CTX) {
    I2_FN(0x8014B470u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
    } else {
        BL(0x8014B498u, hle___dl__FPv);
        R(3) = R(31);
    }
}
/* 0x8014B4B0: sStateMgr_c<daYoshi_c>::the destructor */
static void yo_stmgrb_dt(GM_CTX) {
    I2_FN(0x8014B4B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        ADDIC(3, 3, 24);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x8014B4E4u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8014B4F4u, hle___dl__FPv);
            R(3) = R(30);
        }
    }
}
/* 0x8014B510: sFStateMgr_c<daYoshi_c>::the destructor */
static void yo_stmgr_dt(GM_CTX) {
    I2_FN(0x8014B510u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        if (!CR_BIT(ctx, 2) && (ADDIC(3, 3, 24), CMPS(R(3), 0) != 0)) {
            R(4) = 0;
            BL(0x8014B548u, hle___dt__15dStateMgrBase_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8014B558u, hle___dl__FPv);
            R(3) = R(30);
        }
    }
}
/* 0x8014B580: daYoshi_c::~daYoshi_c() */
static void yo_dt_4B580(GM_CTX) {
    I2_FN(0x8014B580u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29);
    } else {
        ADDIC(31, 3, 5780);
        if (CMPS(R(31), 0) != 0
            && (R(3) = R(31),
                R(4) = VTBL_MEF_LEVELEFFECT_C,
                gm_set_u32(R(31), R(4)),
                BL(0x8014B5C4u, hle_cleanup__Q23mEf13levelEffect_cFv),
                CMPS(R(31), 0) != 0)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x8014B5D8u, hle___dt__Q23EGG6EffectFv);
        }
        ADDIC(31, 29, 5484);
        if (CMPS(R(31), 0) != 0
            && (R(3) = R(31),
                R(4) = VTBL_MEF_LEVELEFFECT_C,
                gm_set_u32(R(31), R(4)),
                BL(0x8014B5F4u, hle_cleanup__Q23mEf13levelEffect_cFv),
                CMPS(R(31), 0) != 0)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x8014B608u, hle___dt__Q23EGG6EffectFv);
        }
        ADDIC(0, 29, 5344);
        if (CMPS(R(0), 0) != 0 && !CR_BIT(ctx, 2) && (ADDIC(3, 0, 24), CMPS(R(3), 0) != 0)) {
            R(4) = 0;
            BL(0x8014B624u, hle___dt__15dStateMgrBase_cFv);
        }
        R(3) = R(29) + YO_MDL_MNG;
        R(4) = -1;
        BL(0x8014B630u, hle___dt__11dPyMdlMng_cFv);
        R(3) = R(29);
        R(4) = 0;
        BL(0x8014B63Cu, hle_fn_800467C0);   /* daPlBase_c::~daPlBase_c */
        if (CMPS(R(30), 0) <= 0) {
            R(3) = R(29);
        } else {
            R(3) = R(29);
            BL(0x8014B64Cu, hle__Z17FreeFromGameHeap1Pv);
            R(3) = R(29);
        }
    }
}
/* 0x8014B670: daYoshi_c::create() */
static void yo_create(GM_CTX) {
    I2_FN(0x8014B670u);
    const gptr sp = gm_frame_sp;
    NV_R(31, D_802F57F0);
    NV_R(30, R(3));
    BL(0x8014B694u, hle_fn_8005F990);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, F_32_DA20);
        R(3) = R(30) + YO_MDL_MNG;
        LFS(2, F_0_DA18);
        R(5) = 0;
        LFS(1, F_20);
        R(6) = 0;
        R(0) = gm_u32(R(30) + AC_PARAM);
        STFS(R(30) + AC_VISIBLE_AREA_OFFSET, 2);
        R(4) = R(0) & 0xFu;
        STFS(R(30) + AC_VISIBLE_AREA_OFFSET_Y, 1);
        STFS(R(30) + AC_VISIBLE_AREA_SIZE, 0);
        STFS(R(30) + AC_VISIBLE_AREA_SIZE_Y, 0);
        BL(0x8014B6D8u, hle_create__11dPyMdlMng_cFUcUcQ211dPyMdlMng_c11SceneType_e);
        LFS(2, F_31);
        R(4) = R(30);
        LFS(1, F_0_5);
        R(3) = R(30) + AC_BC;
        LFS(0, F_0_DA18);
        R(5) = D_802F57F0 + 72;
        FS(1, F(2) * F(1));
        STFS(R(30) + PL_MODEL_HEIGHT, 2);
        R(6) = D_802F57F0 + 88;
        R(7) = D_802F57F0 + 104;
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        STFS(R(30) + AC_CENTER_OFFS, 0);
        STFS(R(30) + AC_CENTER_OFFS_Y, 1);
        STFS(R(30) + AC_CENTER_OFFS_Z, 0);
        BL(0x8014B71Cu, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
        R(3) = R(30);
        R(4) = D_802F57F0;
        R(5) = D_802F57F0 + 36;
        BL(0x8014B72Cu, hle_fn_800534B0);
        R(3) = R(30);
        R(4) = 255;
        BL(0x8014B738u, hle_fn_8014EC40);   /* yo_setRiderNo */
        R(0) = -1;
        gm_set_u8(R(30) + YO_EAT_PLAYER_NO, R(0));
        R(3) = R(30);
        R(4) = 1;
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_SET_POWERUP);
        VCALL(12, 0x8014B75Cu);
        R(0) = gm_u32(R(30) + AC_PARAM);
        LFS(1, F_NEG_4_DA2C);
        R(0) = (R(0) >> 16) & 0xFFu;
        LFS(0, F_NEG_0_15_DA30);
        R(6) = D_802EEEF0;
        R(5) = D_802EEF68;
        R(3) = 0;
        R(4) = D_802EEFE0;
        gm_set_u32(R(30) + 4192, R(6));
        gm_set_u32(R(30) + 4196, R(5));
        gm_set_u32(R(30) + 4200, R(4));
        STFS(R(30) + AC_MAX_FALL_SPEED, 1);
        STFS(R(30) + AC_ACCEL_Y, 0);
        gm_set_u32(R(30) + YO_RIDER_ID, R(3));
        if (CMPS(R(0), 1) != 0) {
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(3) = R(30);
            R(5) = 0;
            R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
            R(4) = SID_ALONE_WAIT;
            VCALL(12, 0x8014B7ECu);
        } else {
            R(12) = gm_u32(R(30) + AC_VTABLE);
            R(3) = R(30);
            R(5) = 0;
            R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
            R(4) = SID_BLOCK_OUT;
            VCALL(12, 0x8014B7C8u);
        }
        R(3) = R(30);
        R(4) = SID_EAT_NONE;
        BL(0x8014B7FCu, hle_fn_8014ED00);   /* yo_changeEatState */
        R(3) = R(30);
        R(4) = D_8035476C;
        R(5) = 0;
        BL(0x8014B810u, hle_fn_8004E290);   /* daPlBase_c::changeDemoState */
        R(3) = R(30);
        BL(0x8014B818u, hle_fn_80046A50);
        R(3) = R(30);
        R(4) = STATUS_B8;
        BL(0x8014B824u, hle_setFlag__10daPlBase_cFi);
        R(0) = 4;
        gm_set_u32(R(30) + 3736, R(0));
        R(3) = R(30);
        BL(0x8014B834u, hle_fn_8004D5A0);
        R(3) = 1;
    } else {
        R(3) = 2;
    }
}
/* 0x8014B850: daYoshi_c::doDelete() */
static void yo_doDelete(GM_CTX) {
    I2_FN(0x8014B850u);
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + YO_RIDER_ID), 0) == 0) {
        R(3) = gm_u32(R(3) + YO_EAT_ACTOR_ID);
        BL(0x8014B880u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0 && CMPU(R(0) = gm_u8(R(3) + AC_KIND), 1) != 0) {
            BL(0x8014B898u, hle_Delete__7fBase_cFv);
        }
        R(3) = R(31);
        BL(0x8014B8A0u, hle_fn_80047190);
        R(3) = R(31);
        BL(0x8014B8A8u, hle_fn_8005FA00);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x8014B8C0: daYoshi_c::preExecute() */
static void yo_preExecute(GM_CTX) {
    I2_FN(0x8014B8C0u);
    NV_R(31, R(3));
    BL(0x8014B8D8u, hle_fn_80046AB0);   /* daPlBase_c::preExecute */
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3) = gm_u32(R(31) + 5448), 0) == 0) {
            R(3) = 1;
        } else {
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + 5448, R(0));
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x8014B920: daYoshi_c::changeState() */
static void yo_changeState(GM_CTX) {
    I2_FN(0x8014B920u);
    NV_R(31, D_80376AB8);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + AC_PLAYER_NO);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) < 0) {
        R(12) = gm_u32(R(29));
        R(3) = R(29);
        R(4) = SID_ALONE_WAIT;
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x8014B974u);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(29));
            R(3) = R(29);
            R(4) = SID_BLOCK_OUT;
            R(12) = gm_u32(R(12) + 20);
            VCALL(12, 0x8014B994u);
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(29));
                R(3) = R(29);
                R(4) = SID_DAMAGE_RUN;
                R(12) = gm_u32(R(12) + 20);
                VCALL(12, 0x8014B9B4u);
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(29));
                    R(3) = R(29);
                    R(4) = SID_FUNSUI;
                    R(12) = gm_u32(R(12) + 20);
                    VCALL(12, 0x8014B9D4u);
                    if (CMPS(R(3), 0) == 0) return;
                }
            }
        }
    }
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    BL(0x8014B9ECu, hle_dAcPy_vf294);
}
/* 0x8014BA10: daYoshi_c::getMukiAngle() */
static void yo_getMukiAngle(GM_CTX) {
    R(0) = (R(4) << 1) & 0x1FEu;
    R(3) = D_8042DA34;
    R(3) = (uint32_t)(int32_t)gm_s16(R(3) + R(0));
}
/* 0x8014BA20: daYoshi_c::turnAngle() */
static void yo_turnAngle(GM_CTX) {
    I2_FN(0x8014BA20u);
    const gptr sp = gm_frame_sp;
    R(4) = 176;
    NV_R(31, R(3));
    BL(0x8014BA3Cu, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(4) = gm_u8(R(31) + AC_DIRECTION);
        R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
        VCALL(12, 0x8014BA9Cu);
        LFS(0, F_3072);
        R(0) = R(3);
        R(3) = R(31) + AC_ANGLE_ANGLE;
        FCTIWZ(0, 0);
        R(4) = (uint32_t)(int16_t)R(0);
        STFD(sp + 16, 0);
        R(5) = gm_u32(sp + 20);
        R(5) = (uint32_t)(int16_t)R(5);
        BL(0x8014BAC0u, hle_fn_8015F340);
    } else {
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(4) = gm_u8(R(31) + YO_EAT_DIRECTION);
        R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
        VCALL(12, 0x8014BA5Cu);
        LFS(0, F_3072);
        R(0) = R(3);
        R(3) = R(31) + AC_ANGLE_ANGLE;
        FCTIWZ(0, 0);
        R(4) = (uint32_t)(int16_t)R(0);
        STFD(sp + 8, 0);
        R(5) = gm_u32(sp + 12);
        R(5) = (uint32_t)(int16_t)R(5);
        BL(0x8014BA80u, hle_fn_8015F340);
    }
}
/* 0x8014BAE0: void daYoshi_c::initializeState_AloneWait() */
static void yo_initializeState_AloneWait(GM_CTX) {
    I2_FN(0x8014BAE0u);
    R(4) = 203;
    NV_R(31, R(3));
    BL(0x8014BAFCu, hle_setFlag__10daPlBase_cFi);
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
        R(3) = gm_u32(R(31) + YO_MDL);
        LFS(2, F_0_DA18);
        R(5) = DPYMDLMNG_C_M_HIO;
        R(12) = gm_u32(R(3));
        R(4) = 6;
        FMR(3, 2);
        LFS(1, DPYMDLMNG_C_M_HIO + 116);
        R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
        VCALL(12, 0x8014BB6Cu);
        R(0) = 1;
        gm_set_u32(R(31) + PL_SUBSTATE, R(0));
    } else {
        R(3) = gm_u32(R(31) + YO_MDL);
        R(5) = DPYMDLMNG_C_M_HIO;
        LFS(3, F_0_DA18);
        R(12) = gm_u32(R(3));
        R(4) = 0;
        LFS(1, DPYMDLMNG_C_M_HIO + 44);
        R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
        LFS(2, DPYMDLMNG_C_M_HIO + 48);
        VCALL(12, 0x8014BB34u);
        R(0) = 0;
        gm_set_u32(R(31) + PL_SUBSTATE, R(0));
    }
    R(3) = gm_u32(R(31) + YO_EAT_ACTOR_ID);
    BL(0x8014BB7Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + YO_MDL);
        R(0) = 0;
        gm_set_u32(R(3) + YMDL_TONGUE_STEP, R(0));
    }
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_GET_GRAVITY_DATA);
    VCALL(12, 0x8014BBA4u);
    LFS(3, R(3));
    LFS(2, MARIODESCENTRATE);
    LFS(1, F_0_DA18);
    LFS(0, R(31) + AC_SPEED_Y);
    STFS(R(31) + AC_ACCEL_Y, 3);
    STFS(R(31) + AC_MAX_FALL_SPEED, 2);
    STFS(R(31) + AC_ACCEL_F, 1);
    STFS(R(31) + 5416, 0);
}
/* 0x8014BBE0: void daYoshi_c::finalizeState_AloneWait() */
static void yo_finalizeState_AloneWait(GM_CTX) {
    R(4) = 203;
    hle_clearFlag__10daPlBase_cFi(ctx, base);
}
/* 0x8014BBF0: void daYoshi_c::executeState_AloneWait() */
static void yo_executeState_AloneWait(GM_CTX) {
    I2_FN(0x8014BBF0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_GET_GRAVITY_DATA);
    VCALL(12, 0x8014BC14u);
    LFS(3, R(3));
    R(3) = R(31);
    LFS(2, MARIODESCENTRATE);
    LFS(1, F_0_DA18);
    LFS(0, R(31) + AC_SPEED_Y);
    STFS(R(31) + AC_ACCEL_Y, 3);
    STFS(R(31) + AC_MAX_FALL_SPEED, 2);
    STFS(R(31) + AC_ACCEL_F, 1);
    STFS(R(31) + 5416, 0);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_TURN_ANGLE);
    VCALL(12, 0x8014BC48u);
    R(0) = gm_u32(R(31) + PL_SUBSTATE);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    do {
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + YO_MDL);
            R(3) = R(3) + MDL_ANM;
            BL(0x8014BC74u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 0;
                gm_set_u32(R(31) + PL_SUBSTATE, R(0));
                R(3) = gm_u32(R(31) + YO_MDL);
                R(5) = DPYMDLMNG_C_M_HIO;
                LFS(3, F_0_DA18);
                R(12) = gm_u32(R(3));
                R(4) = 0;
                LFS(1, DPYMDLMNG_C_M_HIO + 44);
                R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
                LFS(2, DPYMDLMNG_C_M_HIO + 48);
                VCALL(12, 0x8014BCB0u);
            }
        } else if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(0), 1) != 0) break;
            LFS(0, R(31) + AC_SPEED_Y);
            R(3) = R(31) + AC_SPEED_F;
            STFS(R(31) + 5416, 0);
            LFS(1, F_0_DA18);
            LFS(2, F_0_01);
            BL(0x8014BDACu, hle_fn_8015F470);
            R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
            if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) break;
            R(0) = 2;
            gm_set_u32(R(31) + PL_SUBSTATE, R(0));
            R(3) = gm_u32(R(31) + YO_MDL);
            R(5) = DPYMDLMNG_C_M_HIO;
            LFS(3, F_0_DA18);
            R(12) = gm_u32(R(3));
            R(4) = 7;
            LFS(1, DPYMDLMNG_C_M_HIO + 128);
            R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
            LFS(2, DPYMDLMNG_C_M_HIO + 132);
            VCALL(12, 0x8014BDECu);
            R(12) = gm_u32(R(31) + AC_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + VT_SET_LAND_SE);
            VCALL(12, 0x8014BE00u);
            break;
        }
        LFS(1, R(31) + 5416);
        LFS(0, F_NEG_3_DA48);
        if (F_LT(F(1), F(0))) {
            LFS(0, F_2_DA4C);
            STFS(R(31) + AC_SPEED_Y, 0);
        }
        LFS(1, F_0_DA18);
        R(3) = R(31) + AC_SPEED_F;
        LFS(2, F_0_3);
        BL(0x8014BCD8u, hle_fn_8015F470);
        BL(0x8014BCDCu, hle_fn_8006A1F0);
        if (CMPU(R(0) = R(3) & 0xFFu, 1) >= 0) {
            R(0) = gm_u8(R(31) + AC_DIRECTION);
            R(4) = 2;
            R(3) = D_8042DA40;
            R(0) = R(0) << 2;
            gm_set_u32(R(31) + PL_SUBSTATE, R(4));
            R(4) = gm_u32(R(3) + R(0));
            R(5) = DPYMDLMNG_C_M_HIO;
            R(3) = gm_u32(R(31) + YO_MDL);
            R(0) = R(4) & 0xFFu;
            LFS(3, F_0_DA18);
            R(0) = R(0) * 12;
            R(12) = gm_u32(R(3));
            R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
            R(5) = R(5) + R(0);
            LFS(1, R(5) + 44);
            LFS(2, R(5) + 48);
            VCALL(12, 0x8014BD34u);
            R(3) = gm_u32(R(31) + YO_MDL);
            LFS(1, F_0_DA18);
            R(12) = gm_u32(R(3));
            R(12) = gm_u32(R(12) + VT_MDL_SET_FRAME);
            VCALL(12, 0x8014BD4Cu);
            return;
        }
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
            R(0) = 1;
            gm_set_u32(R(31) + PL_SUBSTATE, R(0));
            R(3) = gm_u32(R(31) + YO_MDL);
            R(5) = DPYMDLMNG_C_M_HIO;
            LFS(2, F_10_DA54);
            R(12) = gm_u32(R(3));
            R(4) = 6;
            LFS(1, DPYMDLMNG_C_M_HIO + 116);
            R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
            LFS(3, F_0_DA18);
            VCALL(12, 0x8014BD90u);
        }
    } while (0);
    LFS(1, R(31) + AC_SPEED_F);
    LFS(0, F_0_DA18);
    if (!F_EQ(F(1), F(0))
        && (R(4) = gm_u8(R(31) + AC_DIRECTION), R(3) = R(31), BL(0x8014BE1Cu, hle_fn_800557E0), CMPS(R(3), 0) != 0)) {
        R(0) = gm_u8(R(31) + AC_DIRECTION);
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(31) + AC_DIRECTION, R(0));
    }
}
/* 0x8014BE50: void daYoshi_c::initializeState_BlockOut() */
static void yo_initializeState_BlockOut(GM_CTX) {
    I2_FN(0x8014BE50u);
    R(4) = STATUS_7E;
    NV_R(31, 0);
    NV_R(30, R(3));
    gm_set_u8(R(3) + AC_DIRECTION, R(31));
    BL(0x8014BE78u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(30);
    R(4) = STATUS_7A;
    BL(0x8014BE84u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(30);
    R(4) = STATUS_AA;
    BL(0x8014BE90u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(30);
    R(4) = STATUS_97;
    BL(0x8014BE9Cu, hle_setFlag__10daPlBase_cFi);
    R(3) = R(30);
    R(4) = STATUS_A8;
    BL(0x8014BEA8u, hle_setFlag__10daPlBase_cFi);
    LFS(3, F_0_DA18);
    R(0) = 5;
    LFS(2, R(30) + AC_POS_X);
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(30) + AC_POS_Z);
    STFS(R(30) + AC_ACCEL_F, 3);
    R(3) = gm_u32(R(30) + YO_MDL);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_F, 3);
    gm_set_u32(R(30) + PL_SUBSTATE_TIMER, R(0));
    STFS(R(30) + AC_LAST_POS_X, 2);
    STFS(R(30) + AC_LAST_POS_Y, 1);
    STFS(R(30) + AC_LAST_POS_Z, 0);
    gm_set_u32(R(3) + YMDL_TONGUE_STEP, R(31));
    R(0) = gm_u32(R(30) + PL_NOW_BG_CROSS1);
    if (CMPS(R(0) = R(0) & 0x4000u, 0) == 0) {
        LFS(0, MARIODESCENTRATE);
        R(0) = 1;
        STFS(R(30) + AC_SPEED_Y, 3);
        R(3) = gm_u32(R(30) + YO_MDL);
        FMR(2, 3);
        STFS(R(30) + AC_ACCEL_Y, 3);
        R(5) = DPYMDLMNG_C_M_HIO;
        R(4) = 115;
        gm_set_u32(R(30) + PL_SUBSTATE, R(0));
        STFS(R(30) + AC_MAX_FALL_SPEED, 0);
        R(12) = gm_u32(R(3));
        LFS(1, DPYMDLMNG_C_M_HIO + 1424);
        R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
        VCALL(12, 0x8014BF74u);
    } else {
        LFS(2, F_4_5);
        LFS(1, F_NEG_0_5);
        R(5) = DPYMDLMNG_C_M_HIO;
        LFS(0, MARIODESCENTRATE);
        R(4) = 36;
        STFS(R(30) + AC_SPEED_Y, 2);
        R(3) = gm_u32(R(30) + YO_MDL);
        gm_set_u32(R(30) + PL_SUBSTATE, R(31));
        LFS(2, F_10_DA54);
        STFS(R(30) + AC_ACCEL_Y, 1);
        STFS(R(30) + AC_MAX_FALL_SPEED, 0);
        R(12) = gm_u32(R(3));
        LFS(1, DPYMDLMNG_C_M_HIO + 476);
        R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
        VCALL(12, 0x8014BF30u);
    }
    R(3) = R(30);
    R(4) = 193;
    R(5) = 0;
    BL(0x8014BF84u, hle_PlayPlayerSound);
    R(0) = 0;
    gm_set_u16(R(30) + AC_ANGLE_ANGLE, R(0));
}
/* 0x8014BFB0: void daYoshi_c::finalizeState_BlockOut() */
static void yo_finalizeState_BlockOut(GM_CTX) {
    I2_FN(0x8014BFB0u);
    R(4) = STATUS_A8;
    NV_R(31, R(3));
    BL(0x8014BFCCu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_97;
    BL(0x8014BFD8u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_7E;
    BL(0x8014BFE4u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_7A;
    BL(0x8014BFF0u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_AA;
    BL(0x8014BFFCu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_INVISIBLE;
    BL(0x8014C008u, hle_clearFlag__10daPlBase_cFi);
}
/* 0x8014C020: void daYoshi_c::executeState_BlockOut() */
static void yo_executeState_BlockOut(GM_CTX) {
    I2_FN(0x8014C020u);
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + PL_SUBSTATE), 0) == 0) {
        if (CMPS(R(0) = gm_u32(R(3) + PL_SUBSTATE_TIMER), 0) == 0) {
            R(12) = gm_u32(R(3) + AC_VTABLE);
            R(4) = gm_u8(R(3) + AC_DIRECTION);
            R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
            VCALL(12, 0x8014C074u);
            gm_set_u16(R(31) + AC_ANGLE_ANGLE, R(3));
            R(3) = R(31);
            R(5) = 0;
            R(12) = gm_u32(R(31) + AC_VTABLE);
            R(4) = SID_ALONE_WAIT;
            R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
            VCALL(12, 0x8014C098u);
        }
    } else if (CMPS(R(0), 1) == 0) {
        R(3) = gm_u32(R(3) + YO_MDL);
        LFS(1, F_20);
        R(3) = R(3) + MDL_ANM;
        BL(0x8014C0ACu, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            R(4) = STATUS_7A;
            BL(0x8014C0C0u, hle_clearFlag__10daPlBase_cFi);
        }
        R(3) = gm_u32(R(31) + YO_MDL);
        R(3) = R(3) + MDL_ANM;
        BL(0x8014C0CCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 2;
            gm_set_u32(R(31) + PL_SUBSTATE, R(0));
            R(3) = gm_u32(R(31) + YO_MDL);
            LFS(2, F_0_DA18);
            R(5) = DPYMDLMNG_C_M_HIO;
            R(12) = gm_u32(R(3));
            R(4) = 116;
            FMR(3, 2);
            LFS(1, DPYMDLMNG_C_M_HIO + 1436);
            R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
            VCALL(12, 0x8014C108u);
        }
    } else if (CMPS(R(0), 2) == 0
               && (R(3) = gm_u32(R(3) + YO_MDL),
                   R(3) = R(3) + MDL_ANM,
                   BL(0x8014C118u, hle_isAnimationDone__Q23m3d6fanm_cFv),
                   CMPS(R(3), 0) != 0)) {
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(4) = gm_u8(R(31) + AC_DIRECTION);
        R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
        VCALL(12, 0x8014C138u);
        gm_set_u16(R(31) + AC_ANGLE_ANGLE, R(3));
        R(3) = R(31);
        R(5) = 0;
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(4) = SID_ALONE_WAIT;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        VCALL(12, 0x8014C15Cu);
    }
}
/* 0x8014C170: void daYoshi_c::initializeState_DamageRun() */
static void yo_initializeState_DamageRun(GM_CTX) {
    I2_FN(0x8014C170u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(3) + YO_MDL));
    R(3) = gm_u32(R(3) + YO_EAT_ACTOR_ID);
    BL(0x8014C194u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u32(R(31) + YMDL_TONGUE_STEP, R(0));
    }
    R(3) = gm_u32(R(30) + YO_MDL);
    R(5) = DPYMDLMNG_C_M_HIO;
    LFS(3, F_0_DA18);
    R(12) = gm_u32(R(3));
    R(4) = 142;
    LFS(1, DPYMDLMNG_C_M_HIO + 1748);
    R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
    LFS(2, DPYMDLMNG_C_M_HIO + 1752);
    VCALL(12, 0x8014C1D0u);
    R(3) = R(30);
    R(4) = 190;
    R(5) = 0;
    BL(0x8014C1E0u, hle_PlayPlayerSound);
}
/* 0x8014C200: void daYoshi_c::finalizeState_DamageRun() */
static void yo_finalizeState_DamageRun(GM_CTX) {
    I2_FN(0x8014C200u);
    R(4) = STATUS_84;
    NV_R(31, R(3));
    BL(0x8014C21Cu, hle_clearFlag__10daPlBase_cFi);
    LFS(0, F_0_DA18);
    STFS(R(31) + AC_SPEED_F, 0);
}
/* 0x8014C240: void daYoshi_c::executeState_DamageRun() */
static void yo_executeState_DamageRun(GM_CTX) {
    I2_FN(0x8014C240u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_GET_GRAVITY_DATA);
    VCALL(12, 0x8014C264u);
    LFS(1, R(3));
    R(3) = R(31);
    LFS(0, MARIODESCENTRATE);
    STFS(R(31) + AC_ACCEL_Y, 1);
    STFS(R(31) + AC_MAX_FALL_SPEED, 0);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_TURN_ANGLE);
    VCALL(12, 0x8014C288u);
    R(3) = R(31);
    BL(0x8014C290u, hle_fn_8014C330);   /* yo_setRunSweatEffect */
    R(3) = R(31);
    R(4) = STATUS_84;
    BL(0x8014C29Cu, hle_setFlag__10daPlBase_cFi);
    R(4) = gm_u8(R(31) + AC_DIRECTION);
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    R(3) = D_8042B840;
    R(4) = R(4) << 2;
    LFS(1, F_2_DA4C);
    LFS(0, R(3) + R(4));
    FS(1, F(1) * F(0));
    STFS(R(31) + AC_SPEED_F, 1);
    if (CMPS(R(0) = R(0) & 0x18000000u, 0) != 0) {
        LFS(0, F_0_5);
        FS(0, F(1) * F(0));
        STFS(R(31) + AC_SPEED_F, 0);
    }
    if (CMPU(R(4) = gm_u8(R(31) + AC_DIRECTION), 1) == 0) {
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(3) = (R(0) >> 5) & 0x1u;
        R(0) = (R(0) >> 19) & 0x1u;
        if (CMPS(R(0) = R(3) | R(0), 0) != 0) {
            R(0) = gm_u8(R(31) + AC_DIRECTION);
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(31) + AC_DIRECTION, R(0));
            return;
        }
    }
    if (CMPS(R(4), 0) != 0) return;
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    R(3) = (R(0) >> 6) & 0x1u;
    R(0) = (R(0) >> 20) & 0x1u;
    if (CMPS(R(0) = R(3) | R(0), 0) == 0) return;
    R(0) = gm_u8(R(31) + AC_DIRECTION);
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(31) + AC_DIRECTION, R(0));
}
/* 0x8014C330: (by use) the sweat of the run in panic (Wm_mr_yssweatrun) at the head */
static void yo_setRunSweatEffect(GM_CTX) {
    I2_FN(0x8014C330u);
    const gptr sp = gm_frame_sp;
    R(5) = 15;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + YO_MDL);
    BL(0x8014C354u, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
    R(12) = gm_u32(R(31) + YO_SWEAT_RUN_EFFECT);
    R(3) = R(31) + YO_SWEAT_RUN_EFFECT;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = STR_WM_MR_YSSWEATRUN;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    VCALL(12, 0x8014C380u);
}
/* 0x8014C3A0: void daYoshi_c::initializeState_StartRideOn() */
static void yo_initializeState_StartRideOn(GM_CTX) {
    I2_FN(0x8014C3A0u);
    R(4) = STATUS_7A;
    NV_R(31, R(3));
    BL(0x8014C3BCu, hle_setFlag__10daPlBase_cFi);
    R(3) = gm_u32(R(31) + YO_MDL);
    LFS(2, F_0_DA18);
    R(5) = DPYMDLMNG_C_M_HIO;
    R(12) = gm_u32(R(3));
    R(4) = 113;
    FMR(3, 2);
    LFS(1, DPYMDLMNG_C_M_HIO + 1400);
    R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
    VCALL(12, 0x8014C3E8u);
}
/* 0x8014C400: void daYoshi_c::finalizeState_StartRideOn() */
static void yo_finalizeState_StartRideOn(GM_CTX) {
    R(4) = STATUS_7A;
    hle_clearFlag__10daPlBase_cFi(ctx, base);
}
/* 0x8014C410: void daYoshi_c::executeState_StartRideOn() */
static void yo_executeState_StartRideOn(GM_CTX) {
    I2_FN(0x8014C410u);
    NV_R(31, R(3));
    BL(0x8014C428u, hle_fn_8004C480);
    LFS(1, MARIODESCENTRATE);
    R(3) = R(31);
    LFS(0, F_0_DA18);
    STFS(R(31) + AC_MAX_FALL_SPEED, 1);
    STFS(R(31) + AC_MAX_SPEED_F, 0);
    BL(0x8014C440u, hle_fn_8004BA50);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_TURN_ANGLE);
    VCALL(12, 0x8014C454u);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_CHECK_CROUCH);
    VCALL(12, 0x8014C468u);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + PL_KEY;
        BL(0x8014C478u, hle_fn_8005E6F0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u32(R(31) + YO_MDL);
            R(3) = R(3) + MDL_ANM;
            BL(0x8014C4B8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(31) + AC_VTABLE);
                R(3) = R(31);
                R(5) = 1;
                R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
                R(4) = SID_WALK;
                VCALL(12, 0x8014C4E0u);
            }
        } else {
            R(12) = gm_u32(R(31) + AC_VTABLE);
            R(3) = R(31);
            LFS(1, MARIOJUMPMAX);
            R(4) = 1;
            R(12) = gm_u32(R(12) + VT_SET_JUMP_1020);
            R(5) = 0;
            LFS(2, R(31) + AC_SPEED_F);
            R(6) = 1;
            VCALL(12, 0x8014C4A8u);
        }
    }
}
/* 0x8014C500: (by use) back to Walk when the run matches the speed wanted */
static void yo_checkTurnEnd(GM_CTX) {
    I2_FN(0x8014C500u);
    LFS(0, F_0_DA18);
    NV_R(31, R(3));
    LFS(2, R(3) + AC_SPEED_F);
    LFS(1, R(3) + AC_MAX_SPEED_F);
    FS(1, F(2) * F(1));
    if (!F_LT(F(1), F(0)) || (BL(0x8014C530u, hle_fn_80048A60), CMPS(R(3), 0) == 0)) {
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        R(4) = SID_WALK;
        VCALL(12, 0x8014C558u);
    }
}
/* 0x8014C570: daYoshi_c::checkWalkNextAction() */
static void yo_checkWalkNextAction(GM_CTX) {
    I2_FN(0x8014C570u);
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + YO_RIDER_ID), 0) != 0) {
        R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS2);
        if (CMPS(R(0) = R(0) & 0x100u, 0) == 0) {
            BL(0x8014C5CCu, hle_fn_8004B290);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                BL(0x8014C5E4u, hle_fn_80057AD0);
                if (CMPS(R(3), 0) == 0) {
                    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
                    if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
                        LFS(0, F_0_DA18);
                        R(3) = R(31);
                        STFS(R(31) + AC_SPEED_Y, 0);
                        BL(0x8014C610u, hle_fn_800578D0);   /* daPlBase_c::setDelayHelpJump */
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = 1;
                            return;
                        }
                        if (CMPS(R(0) = gm_u32(R(31) + PL_AIR_WALK_TIMER), 0) == 0) {
                            R(12) = gm_u32(R(31) + AC_VTABLE);
                            R(3) = R(31);
                            R(5) = 0;
                            R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
                            R(4) = SID_FALL;
                            VCALL(12, 0x8014C64Cu);
                            R(3) = 1;
                            return;
                        }
                    }
                    R(12) = gm_u32(R(31) + AC_VTABLE);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + VT_CHECK_CROUCH);
                    VCALL(12, 0x8014C668u);
                    if (CMPS(R(3), 0) == 0) {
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
    } else {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(4) = SID_ALONE_WAIT;
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        VCALL(12, 0x8014C5ACu);
        R(3) = 1;
    }
}
/* 0x8014C690: void daYoshi_c::initializeState_Walk() */
static void yo_initializeState_Walk(GM_CTX) {
    I2_FN(0x8014C690u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(3) + PL_STATE_ARG));
    BL(0x8014C6B0u, hle_fn_80047800);   /* daPlBase_c::calcSpeedOnIceLift */
    LFS(1, R(30) + AC_SPEED_F);
    LFS(0, F_0_DA18);
    if (F_EQ(F(1), F(0))) {
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + VT_WALK_ACTION_INIT_WAIT);
        VCALL(12, 0x8014C6F4u);
    } else {
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + VT_WALK_ACTION_INIT_MOVE);
        VCALL(12, 0x8014C6D8u);
    }
    R(3) = R(30);
    R(4) = STATUS_A0;
    BL(0x8014C700u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(30);
    R(4) = 178;
    BL(0x8014C70Cu, hle_setFlag__10daPlBase_cFi);
}
/* 0x8014C730: void daYoshi_c::finalizeState_Walk() */
static void yo_finalizeState_Walk(GM_CTX) {
    I2_FN(0x8014C730u);
    NV_R(31, R(3));
    BL(0x8014C748u, hle_fn_800477A0);
    R(3) = R(31);
    R(4) = STATUS_A0;
    BL(0x8014C754u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = 178;
    BL(0x8014C760u, hle_clearFlag__10daPlBase_cFi);
    R(0) = 0;
    gm_set_u32(R(31) + 1156, R(0));
}
/* 0x8014C780: void daYoshi_c::executeState_Walk() */
static void yo_executeState_Walk(GM_CTX) {
    I2_FN(0x8014C780u);
    NV_R(31, R(3));
    BL(0x8014C798u, hle_fn_800477B0);
    R(3) = R(31);
    BL(0x8014C7A0u, hle_fn_8004C480);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_MAX_FALL_SPEED_SET);
    VCALL(12, 0x8014C7B4u);
    R(3) = R(31);
    BL(0x8014C7BCu, hle_fn_8004B730);   /* daPlBase_c::moveSpeedSet */
    R(3) = R(31);
    BL(0x8014C7C4u, hle_fn_8004C450);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_TURN_ANGLE);
    VCALL(12, 0x8014C7D8u);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_CHECK_WALK_NEXT_ACTION);
    VCALL(12, 0x8014C7ECu);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + PL_KEY;
        R(4) = 0;
        BL(0x8014C800u, hle_fn_8005E7A0);
        if (CMPS(R(3), 0) != 0
            && (R(3) = gm_u8(R(31) + AC_DIRECTION), R(0) = gm_u8(R(31) + 4148), CMPU(R(3), R(0)) != 0)) {
            R(3) = R(31);
            BL(0x8014C820u, hle_getPlayerRideOn__9daYoshi_cCFv);
            if (CMPS(R(3), 0) != 0) {
                R(4) = 6;
                R(3) = R(3) + PL_KEY;
                BL(0x8014C834u, hle_setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags);
            }
            R(3) = R(31);
            BL(0x8014C83Cu, hle_fn_80048A60);   /* daPlBase_c::checkTurn */
            if (CMPS(R(3), 0) != 0) return;
        }
        if (CMPS(R(0) = gm_u32(R(31) + PL_SUBSTATE), 0) == 0) {
            R(12) = gm_u32(R(31) + AC_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + VT_WALK_ACTION_WAIT);
            VCALL(12, 0x8014C870u);
        } else if (CMPS(R(0), 1) == 0) {
            R(12) = gm_u32(R(31) + AC_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + VT_WALK_ACTION_MOVE);
            VCALL(12, 0x8014C888u);
        }
    }
}
/* 0x8014C8A0: daYoshi_c::walkActionInit_Wait() */
static void yo_walkActionInit_Wait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + PL_SUBSTATE, R(0));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_SET_WAIT_ACTION_ANM);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8014C8C0: (by use) the walk's or the wait's start, by the speed */
static void yo_walkAction_InitStopRun(GM_CTX) {
    LFS(1, R(3) + AC_SPEED_F);
    LFS(0, F_0_DA18);
    if (F_EQ(F(1), F(0))) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(4) = 1;
        R(12) = gm_u32(R(12) + VT_SET_WAIT_ACTION_ANM);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(4) = 1;
        R(12) = gm_u32(R(12) + VT_WALK_ACTION_INIT_MOVE);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}
/* 0x8014C900: (by use) the walk's step 1 (the wait) */
static void yo_setWalkAction_Wait(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + PL_SUBSTATE, R(0));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_SET_WALK_ACTION_ANM);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8014C920: daPlBase_c::walkAction_Move */
static void yo_walkAction_Move(GM_CTX) {
    hle_fn_80047630(ctx, base);   /* daPlBase_c::walkAction_Move */
}
/* 0x8014C930: daYoshi_c::setWalkActionAnm() */
static void yo_setWalkActionAnm(GM_CTX) {
    I2_FN(0x8014C930u);
    LFS(30, F_0_DA18);
    NV_R(31, R(3));
    NV_R(29, R(4));
    LFS(0, R(3) + AC_SPEED_F);
    R(5) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    FABS(1, 0);
    FRSP(31, 1);
    if ((CMPS(R(0) = R(5) & 0x40000000u, 0) != 0 && F_GT(F(0), F(30)))
        || (CMPS(R(0) = R(5) & 0x80000000u, 0) != 0 && (LFS(1, R(3) + AC_SPEED_F), LFS(0, F_0_DA18), F_LT(F(1), F(0))))) {
        if (CMPS(R(4), 1) == 0) {
            LFS(30, F_5);
        }
        LFS(0, F_2_5);
        LFS(1, F_2_DA4C);
        FS(0, F(0) * F(31));
        if (!F_LT(F(0), F(1)) && (LFS(1, F_5), !F_GT(F(0), F(1)))) {
            FMR(1, 0);
        }
        R(3) = gm_u32(R(3) + YO_MDL);
        FMR(2, 30);
        LFS(3, F_0_DA18);
        R(4) = 2;
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
        VCALL(12, 0x8014C9FCu);
    } else {
        R(3) = R(31);
        BL(0x8014CA08u, hle_fn_80057650);
        LFS(0, R(3));
        if (!F_LE(F(31), F(0))) {
            R(3) = R(31);
            BL(0x8014CA44u, hle_fn_80057650);
            LFS(0, R(3) + 8);
            if (!F_LT(F(31), F(0))) {
                LFS(0, F_1_5);
                NV_R(30, 4);
                LFS(29, F_0_5);
                FS(0, F(0) * F(31));
                if (!F_LT(F(0), F(29))) {
                    FMR(29, 0);
                }
            } else {
                LFS(0, F_1_5);
                NV_R(30, 3);
                LFS(29, F_0_5);
                FS(0, F(0) * F(31));
                if (!F_LT(F(0), F(29))) {
                    FMR(29, 0);
                }
            }
        } else {
            LFS(0, F_2_5);
            NV_R(30, 2);
            LFS(29, F_2_DA4C);
            FS(0, F(0) * F(31));
            if (!F_LT(F(0), F(29))) {
                FMR(29, 0);
            }
        }
        R(3) = R(31);
        BL(0x8014CA9Cu, hle_fn_8004B1A0);
        if (CMPS(R(3), 0) != 0
            && (R(4) = gm_u8(R(31) + AC_DIRECTION),
                R(3) = R(31) + AC_BC,
                BL(0x8014CAB0u, hle_getSakaUpDown__5dBc_cFUc),
                CMPU(R(3), 1) == 0)) {
            R(0) = gm_u8(R(31) + AC_DIRECTION);
            R(3) = D_8042B840;
            LFS(2, R(31) + AC_SPEED_F);
            R(0) = R(0) << 2;
            LFS(0, F_0_DA18);
            LFS(1, R(3) + R(0));
            FS(1, F(2) * F(1));
            if (F_GE(F(1), F(0))) {
                LFS(0, F_2_DA4C);
                LFS(1, F_4_DA70);
                FS(0, F(0) * F(29));
                if (!F_GT(F(0), F(1))) {
                    FMR(1, 0);
                }
                FMR(29, 1);
            }
        }
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        if (CMPS(R(0) = R(0) & 0x800000u, 0) != 0) {
            R(3) = R(31);
            BL(0x8014CB18u, hle_fn_80057650);
            LFS(0, R(3) + 4);
            if (F_LT(F(31), F(0))) {
                LFS(0, F_8);
                LFS(1, F_4_DA70);
                FS(0, F(0) * F(29));
                if (!F_GT(F(0), F(1))) {
                    FMR(1, 0);
                }
                FMR(29, 1);
            }
            R(3) = R(31) + PL_KEY;
            R(4) = 0;
            BL(0x8014CB50u, hle_fn_8005E7A0);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                BL(0x8014CB60u, hle_fn_80047920);   /* daPlBase_c::calcAccOnIceLift */
                R(12) = gm_u32(R(31) + AC_VTABLE);
                R(3) = R(31);
                R(4) = R(29);
                R(12) = gm_u32(R(12) + VT_SET_WAIT_ACTION_ANM);
                VCALL(12, 0x8014CB78u);
                return;
            }
        }
        R(0) = 0;
        gm_set_u32(R(31) + 1156, R(0));
        R(3) = R(31);
        R(4) = STATUS_62;
        BL(0x8014CB90u, hle_setFlag__10daPlBase_cFi);
        R(3) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        if (CMPS(R(0) = R(3) & 0x18000000u, 0) != 0) {
            if (CMPS(R(0) = R(3) & 0x10000000u, 0) == 0) {
                LFS(0, F_0_7);
                FS(29, F(29) * F(0));
            } else {
                LFS(0, F_0_5);
                FS(29, F(29) * F(0));
            }
        }
        if (CMPS(R(29), 1) == 0) {
            R(0) = R(30) * 12;
            R(3) = DPYMDLMNG_C_M_HIO;
            R(3) = R(3) + R(0);
            LFS(30, R(3) + 48);
        }
        R(3) = gm_u32(R(31) + YO_MDL);
        FMR(1, 29);
        FMR(2, 30);
        R(4) = R(30);
        R(12) = gm_u32(R(3));
        LFS(3, F_0_DA18);
        R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
        VCALL(12, 0x8014CBF8u);
    }
}
/* 0x8014CC30: daYoshi_c::setWaitActionAnm() */
static void yo_setWaitActionAnm(GM_CTX) {
    I2_FN(0x8014CC30u);
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + YO_MDL);
    R(0) = gm_u32(R(5) + 352);
    if (CMPS(R(0) = R(0) & 0x20u, 0) == 0
        || (R(31) = gm_u32(R(5) + MDL_BODY_ANM_ID), LFS(30, F_0_DA18), CMPS(R(31), -1) == 0)) {
        if (CMPS(R(4), 1) != 0) {
            R(3) = gm_u32(R(3) + YO_MDL);
            R(5) = DPYMDLMNG_C_M_HIO;
            LFS(3, F_0_DA18);
            R(12) = gm_u32(R(3));
            R(4) = 0;
            LFS(1, DPYMDLMNG_C_M_HIO + 44);
            R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
            LFS(2, DPYMDLMNG_C_M_HIO + 48);
            VCALL(12, 0x8014CD48u);
        } else {
            R(3) = gm_u32(R(3) + YO_MDL);
            R(5) = DPYMDLMNG_C_M_HIO;
            LFS(2, F_10_DA54);
            R(12) = gm_u32(R(3));
            R(4) = 0;
            LFS(1, DPYMDLMNG_C_M_HIO + 44);
            R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
            LFS(3, F_0_DA18);
            VCALL(12, 0x8014CD18u);
        }
    } else {
        if (CMPS(R(4), 1) == 0) {
            R(0) = R(31) & 0xFFu;
            R(0) = R(0) * 12;
            LFS(0, F_0_DA18);
            R(3) = DPYMDLMNG_C_M_HIO;
            R(3) = R(3) + R(0);
            LFS(30, R(3) + 48);
            if (F_LT(F(30), F(0))) {
                FMR(30, 0);
            }
        }
        R(3) = R(5) + MDL_BODY_ANM;
        BL(0x8014CCB0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = gm_u32(R(30) + YO_MDL);
        FMR(31, 1);
        R(3) = R(3) + MDL_BODY_ANM;
        BL(0x8014CCC0u, hle_getUpdateRate__Q23m3d6banm_cFv);
        R(3) = gm_u32(R(30) + YO_MDL);
        FMR(2, 30);
        FMR(3, 31);
        R(4) = R(31);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
        VCALL(12, 0x8014CCE0u);
    }
}
/* 0x8014CD70: (by use) on a daYoshi_c: calls fn_80057860, fn_8004C480 */
static void yo_4CD70(GM_CTX) {
    I2_FN(0x8014CD70u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    R(0) = R(0) & 0xFFFFFFFEu;
    gm_set_u32(R(3) + PL_NOW_BG_CROSS1, R(0));
    BL(0x8014CD94u, hle_fn_80057860);
    R(3) = R(31);
    BL(0x8014CD9Cu, hle_fn_8004C480);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_MAX_FALL_SPEED_SET);
    VCALL(12, 0x8014CDB0u);
}
/* 0x8014CDD0: (by use) the jump's height by the run's speed (lower in sinking sand) */
static void yo_setJumpSpeed(GM_CTX) {
    I2_FN(0x8014CDD0u);
    LFS(30, F_0_DA18);
    NV_R(31, R(3));
    LFS(0, R(3) + AC_SPEED_F);
    FABS(0, 0);
    FRSP(31, 0);
    BL(0x8014CE08u, hle_fn_80057650);
    LFS(0, R(3) + 8);
    if (F_GE(F(31), F(0)) || (LFS(0, F_2_8), F_GE(F(31), F(0)))) {
        LFS(30, F_0_3);
    } else {
        LFS(0, F_1_5);
        if (!F_GT(F(31), F(0))) {
            LFS(0, F_0_7);
            if (F_GT(F(31), F(0))) {
                LFS(30, F_0_18);
            }
        } else {
            LFS(30, F_0_24);
        }
    }
    R(3) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    if (CMPS(R(0) = R(3) & 0x18000000u, 0) == 0) {
        LFS(0, MARIOJUMPMAX);
        FS(0, F(0) + F(30));
        STFS(R(31) + AC_SPEED_Y, 0);
    } else if (CMPS(R(0) = R(3) & 0x10000000u, 0) == 0) {
        LFS(0, F_3_5);
        STFS(R(31) + AC_SPEED_Y, 0);
    } else {
        LFS(0, F_2_3);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
}
/* 0x8014CEB0: (by use) the jump's animation by its kind (star, cliff, sitting) */
static void yo_setJumpAnm(GM_CTX) {
    I2_FN(0x8014CEB0u);
    R(4) = STATUS_STAR_JUMP;
    NV_R(31, R(3));
    BL(0x8014CECCu, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        R(4) = STATUS_KANI_JUMP;
        BL(0x8014CF10u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            R(4) = STATUS_SIT_JUMP;
            BL(0x8014CF54u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(31) + YO_MDL);
                LFS(2, F_0_DA18);
                R(5) = DPYMDLMNG_C_M_HIO;
                R(12) = gm_u32(R(3));
                R(4) = 5;
                FMR(3, 2);
                LFS(1, DPYMDLMNG_C_M_HIO + 104);
                R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
                VCALL(12, 0x8014CFB8u);
            } else {
                R(3) = gm_u32(R(31) + YO_MDL);
                R(5) = DPYMDLMNG_C_M_HIO;
                LFS(3, F_0_DA18);
                R(12) = gm_u32(R(3));
                R(4) = 118;
                LFS(1, DPYMDLMNG_C_M_HIO + 1460);
                R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
                LFS(2, DPYMDLMNG_C_M_HIO + 1464);
                VCALL(12, 0x8014CF88u);
            }
        } else {
            R(3) = gm_u32(R(31) + YO_MDL);
            LFS(2, F_0_DA18);
            R(5) = DPYMDLMNG_C_M_HIO;
            R(12) = gm_u32(R(3));
            R(4) = 67;
            FMR(3, 2);
            LFS(1, DPYMDLMNG_C_M_HIO + 848);
            R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
            VCALL(12, 0x8014CF44u);
        }
    } else {
        R(3) = gm_u32(R(31) + YO_MDL);
        R(5) = DPYMDLMNG_C_M_HIO;
        LFS(3, F_0_DA18);
        R(12) = gm_u32(R(3));
        R(4) = 117;
        LFS(1, DPYMDLMNG_C_M_HIO + 1448);
        R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
        LFS(2, DPYMDLMNG_C_M_HIO + 1452);
        VCALL(12, 0x8014CF00u);
    }
}
/* 0x8014CFD0: (by use) the flutter jump's sound and sweat */
static void yo_setFlutterEffect(GM_CTX) {
    I2_FN(0x8014CFD0u);
    const gptr sp = gm_frame_sp;
    R(4) = 348;
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x8014CFF0u, hle_fn_80057F60);
    R(3) = gm_u32(R(31) + YO_MDL);
    R(4) = sp + 16;
    R(5) = 15;
    BL(0x8014D000u, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
    R(0) = 0;
    gm_set_u16(sp + 8, R(0));
    gm_set_u16(sp + 10, R(0));
    gm_set_u16(sp + 12, R(0));
    if (CMPU(R(0) = gm_u8(R(31) + AC_DIRECTION), 1) == 0) {
        R(0) = -32768;
        gm_set_u16(sp + 10, R(0));
    }
    R(12) = gm_u32(R(31) + YO_SWEAT_EFFECT);
    R(3) = R(31) + YO_SWEAT_EFFECT;
    R(6) = sp + 16;
    R(12) = gm_u32(R(12) + 160);
    R(4) = STR_WM_MR_YSSWEAT;
    R(7) = sp + 8;
    R(5) = 0;
    R(8) = 0;
    VCALL(12, 0x8014D050u);
}
/* 0x8014D070: (by use) the flutter jump (YO_FLUTTER_STEP) */
static void yo_calcFlutterJump(GM_CTX) {
    I2_FN(0x8014D070u);
    NV_R(31, R(3));
    BL(0x8014D088u, hle_fn_8004C480);
    if (CMPS(R(0) = gm_u8(R(31) + YO_FLUTTER_STEP), 0) == 0) {
        if (CMPS(R(0) = gm_u8(R(31) + YO_FLUTTER_OK), 0) != 0) {
            LFS(1, R(31) + AC_SPEED_Y);
            LFS(0, F_0_DA18);
            if (F_LT(F(1), F(0))) {
                R(3) = R(31);
                R(4) = STATUS_SIT_JUMP;
                BL(0x8014D0DCu, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u32(R(31) + YO_MDL);
                    R(5) = DPYMDLMNG_C_M_HIO;
                    LFS(2, F_10_DA54);
                    R(12) = gm_u32(R(3));
                    R(4) = 6;
                    LFS(1, DPYMDLMNG_C_M_HIO + 116);
                    R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
                    LFS(3, F_0_DA18);
                    VCALL(12, 0x8014D140u);
                } else {
                    R(3) = gm_u32(R(31) + YO_MDL);
                    R(5) = DPYMDLMNG_C_M_HIO;
                    LFS(3, F_0_DA18);
                    R(12) = gm_u32(R(3));
                    R(4) = 119;
                    LFS(1, DPYMDLMNG_C_M_HIO + 1472);
                    R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
                    LFS(2, DPYMDLMNG_C_M_HIO + 1476);
                    VCALL(12, 0x8014D110u);
                }
                R(0) = 1;
                gm_set_u8(R(31) + YO_FLUTTER_STEP, R(0));
            }
        } else {
            R(0) = 4;
            gm_set_u8(R(31) + YO_FLUTTER_STEP, R(0));
        }
    } else if (CMPS(R(0), 1) == 0) {
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_NEG_2);
        if (F_LT(F(1), F(0)) && (R(3) = R(31) + PL_KEY, BL(0x8014D164u, hle_fn_8005E770), CMPS(R(3), 0) != 0)) {
            R(3) = 0;
            R(0) = 2;
            gm_set_u8(R(31) + YO_FLUTTER_OK, R(3));
            R(3) = gm_u32(R(31) + YO_MDL);
            R(5) = DPYMDLMNG_C_M_HIO;
            gm_set_u8(R(31) + YO_FLUTTER_STEP, R(0));
            R(4) = 114;
            LFS(3, F_0_DA18);
            R(12) = gm_u32(R(3));
            LFS(1, DPYMDLMNG_C_M_HIO + 1412);
            R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
            LFS(2, DPYMDLMNG_C_M_HIO + 1416);
            VCALL(12, 0x8014D1A8u);
        }
    } else if (CMPS(R(0), 2) == 0) {
        R(3) = R(31);
        BL(0x8014D1B4u, hle_fn_8014CFD0);   /* yo_setFlutterEffect */
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_DA18);
        if (F_LT(F(1), F(0))) {
            FMR(1, 0);
        }
        R(3) = gm_u32(R(31) + YO_MDL);
        LFS(0, F_0_5);
        R(12) = gm_u32(R(3));
        FS(1, F(1) * F(0));
        R(12) = gm_u32(R(12) + VT_MDL_SET_FUNBARI_RATE);
        VCALL(12, 0x8014D1E4u);
        LFS(1, R(31) + AC_MAX_SPEED_F);
        LFS(2, F_1_5);
        FABS(0, 1);
        FRSP(0, 0);
        if (F_GT(F(0), F(2))) {
            LFS(0, F_0_DA18);
            if (!F_GT(F(1), F(0))) {
                FNEG(0, 2);
                STFS(R(31) + AC_MAX_SPEED_F, 0);
            } else {
                STFS(R(31) + AC_MAX_SPEED_F, 2);
            }
            LFS(0, F_0_05);
            STFS(R(31) + AC_ACCEL_F, 0);
        }
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_NEG_1);
        if (!F_GT(F(1), F(0))) {
            LFS(0, F_0_2);
            STFS(R(31) + AC_ACCEL_Y, 0);
        } else {
            LFS(0, F_0_07);
            STFS(R(31) + AC_ACCEL_Y, 0);
        }
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        if (CMPS(R(0) = R(0) & 0x2u, 0) == 0) {
            R(3) = R(31) + PL_KEY;
            BL(0x8014D264u, hle_fn_8005E770);
            if (CMPS(R(3), 0) == 0 || (LFS(1, R(31) + AC_SPEED_Y), LFS(0, F_2_4), F_GT(F(1), F(0)))) {
                R(3) = gm_u32(R(31) + YO_MDL);
                R(5) = DPYMDLMNG_C_M_HIO;
                LFS(2, F_10_DA54);
                R(12) = gm_u32(R(3));
                R(4) = 6;
                LFS(1, DPYMDLMNG_C_M_HIO + 116);
                R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
                LFS(3, F_0_DA18);
                VCALL(12, 0x8014D2A8u);
                R(0) = 4;
                gm_set_u8(R(31) + YO_FLUTTER_STEP, R(0));
            }
        } else {
            R(0) = 4;
            gm_set_u8(R(31) + YO_FLUTTER_STEP, R(0));
        }
    }
}
/* 0x8014D2D0: (by use) the jump's frame: the ground pound, the flutter, the landing */
static void yo_JumpMain(GM_CTX) {
    I2_FN(0x8014D2D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_TURN_ANGLE);
    VCALL(12, 0x8014D2F4u);
    R(3) = R(31);
    BL(0x8014D2FCu, hle_fn_8014E4E0);   /* yo_checkHipAttackStart */
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        if (CMPS(R(0) = R(0) & 0x60u, 0) != 0) {
            R(3) = R(31) + PL_KEY;
            R(4) = 1;
            BL(0x8014D31Cu, hle_fn_8005E460);
        }
        R(3) = R(31);
        BL(0x8014D324u, hle_fn_8014D070);   /* yo_calcFlutterJump */
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        if (CMPS(R(0) = R(0) & 0x1u, 0) != 0) {
            R(3) = R(31);
            R(4) = 1;
            BL(0x8014D33Cu, hle_fn_8004CE00);
            R(3) = R(31);
            R(4) = STATUS_SIT_JUMP;
            BL(0x8014D348u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(31) + AC_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + VT_CHECK_WALK_NEXT_ACTION);
                VCALL(12, 0x8014D388u);
                if (CMPS(R(3), 0) == 0) {
                    R(0) = 0;
                    gm_set_u16(R(31) + AC_ANGLE_X, R(0));
                    R(3) = R(31);
                    R(4) = STATUS_JUMP;
                    BL(0x8014D3A4u, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) == 0
                        || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS2), CMPS(R(0) = R(0) & 0x20u, 0) == 0)) {
                        LFS(1, R(31) + AC_SPEED_F);
                        LFS(0, F_0_DA18);
                        if (F_EQ(F(1), F(0))) {
                            R(3) = R(31);
                            R(4) = STATUS_KANI_JUMP;
                            BL(0x8014D404u, hle_testFlag__10daPlBase_cFi);
                            if (CMPS(R(3), 0) == 0) {
                                R(3) = gm_u32(R(31) + YO_MDL);
                                R(5) = DPYMDLMNG_C_M_HIO;
                                LFS(3, F_0_DA18);
                                R(12) = gm_u32(R(3));
                                R(4) = 7;
                                LFS(1, DPYMDLMNG_C_M_HIO + 128);
                                R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
                                LFS(2, DPYMDLMNG_C_M_HIO + 132);
                                VCALL(12, 0x8014D468u);
                            } else {
                                R(3) = gm_u32(R(31) + YO_MDL);
                                LFS(2, F_0_DA18);
                                R(5) = DPYMDLMNG_C_M_HIO;
                                R(12) = gm_u32(R(3));
                                R(4) = 69;
                                FMR(3, 2);
                                LFS(1, DPYMDLMNG_C_M_HIO + 872);
                                R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
                                VCALL(12, 0x8014D438u);
                            }
                            R(12) = gm_u32(R(31) + AC_VTABLE);
                            R(3) = R(31);
                            R(5) = 0;
                            R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
                            R(4) = SID_LAND;
                            VCALL(12, 0x8014D488u);
                        } else {
                            R(3) = R(31);
                            BL(0x8014D3F4u, hle_fn_8014C500);   /* yo_checkTurnEnd */
                        }
                    } else {
                        R(12) = gm_u32(R(31) + AC_VTABLE);
                        R(3) = R(31);
                        R(5) = 1;
                        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
                        R(4) = SID_LAND;
                        VCALL(12, 0x8014D3D8u);
                    }
                }
            } else {
                R(12) = gm_u32(R(31) + AC_VTABLE);
                R(3) = R(31);
                R(5) = 2;
                R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
                R(4) = SID_CROUCH;
                VCALL(12, 0x8014D370u);
            }
        }
    }
}
/* 0x8014D4A0: void daYoshi_c::initializeState_Jump() */
static void yo_initializeState_Jump(GM_CTX) {
    I2_FN(0x8014D4A0u);
    NV_R(29, R(3));
    BL(0x8014D4C0u, hle_fn_800479A0);
    NV_R(31, 0);
    gm_set_u8(R(29) + YO_FLUTTER_STEP, R(31));
    R(3) = R(29);
    R(4) = 178;
    BL(0x8014D4D4u, hle_setFlag__10daPlBase_cFi);
    LFS(0, F_0_DA18);
    R(3) = R(29);
    STFS(R(29) + AC_SPEED_MAX, 0);
    R(4) = gm_u8(R(29) + AC_DIRECTION);
    gm_set_u16(R(29) + AC_ANGLE_X, R(31));
    R(12) = gm_u32(R(29) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
    VCALL(12, 0x8014D4F8u);
    gm_set_u16(R(29) + AC_ANGLE_ANGLE, R(3));
    R(3) = R(29);
    R(4) = 1;
    BL(0x8014D508u, hle_fn_8004CD80);
    NV_R(31, gm_u32(R(29) + PL_STATE_ARG));
    NV_R(30, 1);
    if (CMPS(R(31), 0) != 0
        && CMPS(R(30) = gm_u32(R(31) + 8), 2) == 0
        && (R(3) = R(29) + PL_KEY, BL(0x8014D52Cu, hle_fn_8005E740), CMPS(R(3), 0) == 0)) {
        NV_R(30, 0);
    }
    if (CMPS(R(30), 2) == 0) {
        R(3) = R(29);
        R(4) = 245;
        R(5) = 0;
        BL(0x8014D55Cu, hle_PlayPlayerSound);
    } else if (CMPS(R(30), 1) == 0) {
        R(3) = R(29);
        R(4) = 241;
        R(5) = 0;
        BL(0x8014D570u, hle_PlayPlayerSound);
    }
    if (CMPS(R(31), 0) == 0 || (LFS(1, R(31) + 4), LFS(0, F_0_DA18), F_EQ(F(1), F(0)))) {
        R(3) = R(29);
        BL(0x8014D598u, hle_fn_8014CDD0);   /* yo_setJumpSpeed */
    } else {
        STFS(R(29) + AC_SPEED_Y, 1);
    }
    R(3) = R(29);
    BL(0x8014D5A0u, hle_fn_8014CEB0);   /* yo_setJumpAnm */
    R(3) = R(29);
    BL(0x8014D5A8u, hle_fn_8014CD70);
}
/* 0x8014D5D0: void daYoshi_c::finalizeState_Jump() */
static void yo_finalizeState_Jump(GM_CTX) {
    I2_FN(0x8014D5D0u);
    NV_R(31, R(3));
    BL(0x8014D5E8u, hle_fn_80047A00);   /* daPlBase_c::finalizeState_Jump */
    R(3) = R(31);
    R(4) = 178;
    BL(0x8014D5F4u, hle_clearFlag__10daPlBase_cFi);
}
/* 0x8014D610: void daYoshi_c::executeState_Jump() */
static void yo_executeState_Jump(GM_CTX) {
    I2_FN(0x8014D610u);
    NV_R(31, R(3));
    BL(0x8014D628u, hle_fn_80047AC0);   /* daPlBase_c::executeState_Jump */
    R(3) = R(31);
    BL(0x8014D630u, hle_fn_8004C480);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_MAX_FALL_SPEED_SET);
    VCALL(12, 0x8014D644u);
    R(3) = R(31);
    BL(0x8014D64Cu, hle_fn_8004B730);   /* daPlBase_c::moveSpeedSet */
    R(3) = R(31);
    BL(0x8014D654u, hle_fn_8004C450);
    R(3) = R(31);
    BL(0x8014D65Cu, hle_fn_8014D2D0);   /* yo_JumpMain */
}
/* 0x8014D670: (by use) off the ground: Fall, or AloneWait without a rider */
static void yo_checkFallStart(GM_CTX) {
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
        if (CMPS(R(0) = gm_u32(R(3) + YO_RIDER_ID), 0) != 0) {
            R(12) = gm_u32(R(3) + AC_VTABLE);
            R(4) = SID_FALL;
            R(5) = 0;
            R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
            ctx->ctr = R(12);
            ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            R(12) = gm_u32(R(3) + AC_VTABLE);
            R(4) = SID_ALONE_WAIT;
            R(5) = 0;
            R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
            ctx->ctr = R(12);
            ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
}
/* 0x8014D6D0: void daYoshi_c::initializeState_Fall() */
static void yo_initializeState_Fall(GM_CTX) {
    I2_FN(0x8014D6D0u);
    NV_R(31, R(3));
    BL(0x8014D6E8u, hle_fn_80047C40);   /* daPlBase_c::initializeState_Fall */
    R(3) = R(31);
    R(4) = 178;
    BL(0x8014D6F4u, hle_setFlag__10daPlBase_cFi);
    R(0) = 0;
    gm_set_u8(R(31) + YO_FLUTTER_STEP, R(0));
    R(3) = R(31);
    BL(0x8014D704u, hle_fn_8014CD70);
    R(3) = R(31);
    BL(0x8014D70Cu, hle_fn_8004B730);   /* daPlBase_c::moveSpeedSet */
}
/* 0x8014D720: void daYoshi_c::finalizeState_Fall() */
static void yo_finalizeState_Fall(GM_CTX) {
    I2_FN(0x8014D720u);
    NV_R(31, R(3));
    BL(0x8014D738u, hle_fn_80047D10);
    R(3) = R(31);
    R(4) = 178;
    BL(0x8014D744u, hle_clearFlag__10daPlBase_cFi);
}
/* 0x8014D760: void daYoshi_c::executeState_Fall() */
static void yo_executeState_Fall(GM_CTX) {
    I2_FN(0x8014D760u);
    NV_R(31, R(3));
    BL(0x8014D778u, hle_fn_80047D60);
    R(3) = R(31);
    BL(0x8014D780u, hle_fn_8004C480);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_MAX_FALL_SPEED_SET);
    VCALL(12, 0x8014D794u);
    R(3) = R(31);
    BL(0x8014D79Cu, hle_fn_8004B730);   /* daPlBase_c::moveSpeedSet */
    R(3) = R(31);
    BL(0x8014D7A4u, hle_fn_8004C450);
    R(3) = R(31);
    BL(0x8014D7ACu, hle_fn_8014D2D0);   /* yo_JumpMain */
    R(3) = R(31);
    BL(0x8014D7B4u, hle_fn_800578D0);   /* daPlBase_c::setDelayHelpJump */
}
/* 0x8014D7D0: void daYoshi_c::initializeState_Land() */
static void yo_initializeState_Land(GM_CTX) {
    if (CMPS(R(0) = gm_u32(R(3) + PL_SUBSTATE), 1) == 0) {
        LFS(2, F_0_DA18);
        R(4) = 10;
        STFS(R(3) + AC_SPEED_F, 2);
        R(3) = gm_u32(R(3) + YO_MDL);
        FMR(3, 2);
        LFS(1, F_2_DA4C);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}
/* 0x8014D810: void daYoshi_c::finalizeState_Land() */
static void yo_finalizeState_Land(GM_CTX) {
    /* (empty) */
}
/* 0x8014D820: void daYoshi_c::executeState_Land() */
static void yo_executeState_Land(GM_CTX) {
    I2_FN(0x8014D820u);
    NV_R(31, R(3));
    BL(0x8014D838u, hle_fn_8004C480);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_MAX_FALL_SPEED_SET);
    VCALL(12, 0x8014D84Cu);
    R(3) = R(31);
    BL(0x8014D854u, hle_fn_8004B9A0);   /* daPlBase_c::simpleMoveSpeedSet */
    R(3) = R(31);
    BL(0x8014D85Cu, hle_fn_8004C450);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_CHECK_WALK_NEXT_ACTION);
    VCALL(12, 0x8014D870u);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        if (CMPS(R(0) = R(0) & 0x60u, 0) != 0) {
            R(3) = R(31) + PL_KEY;
            R(4) = 1;
            BL(0x8014D890u, hle_fn_8005E460);
        }
        if (CMPS(R(0) = gm_u32(R(31) + PL_SUBSTATE), 0) != 0) {
            LFS(0, F_0_DA18);
            R(3) = R(31) + PL_KEY;
            STFS(R(31) + AC_SPEED_F, 0);
            R(4) = 0;
            BL(0x8014D8E4u, hle_fn_8005E7A0);
            if ((CMPS(R(3), 0) != 0 && (R(3) = gm_u32(R(31) + YO_MDL), R(3) = R(3) + MDL_ANM, BL(0x8014D8F8u, hle_getCurrentFrame__Q23m3d6banm_cFv), LFS(0, F_10_DA54), F_GE(F(1), F(0))))
                || (R(3) = gm_u32(R(31) + YO_MDL),
                    R(3) = R(3) + MDL_ANM,
                    BL(0x8014D914u, hle_isAnimationDone__Q23m3d6fanm_cFv),
                    CMPS(R(3), 0) != 0)) {
                R(3) = R(31);
                BL(0x8014D924u, hle_fn_8014C500);   /* yo_checkTurnEnd */
            }
        } else {
            R(3) = R(31) + PL_KEY;
            R(4) = 0;
            BL(0x8014D8A8u, hle_fn_8005E7A0);
            if (CMPS(R(3), 0) != 0
                || (R(3) = gm_u32(R(31) + YO_MDL),
                    R(3) = R(3) + MDL_ANM,
                    BL(0x8014D8BCu, hle_isAnimationDone__Q23m3d6fanm_cFv),
                    CMPS(R(3), 0) != 0)) {
                R(3) = R(31);
                BL(0x8014D8CCu, hle_fn_8014C500);   /* yo_checkTurnEnd */
            }
        }
    }
}
/* 0x8014D940: void daYoshi_c::initializeState_SitJump() */
static void yo_initializeState_SitJump(GM_CTX) {
    I2_FN(0x8014D940u);
    R(4) = STATUS_CAN_SPIN;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u8(R(3) + YO_FLUTTER_STEP, R(0));
    BL(0x8014D964u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_9E;
    BL(0x8014D970u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_SIT_JUMP;
    BL(0x8014D97Cu, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_JUMP;
    BL(0x8014D988u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = 178;
    BL(0x8014D994u, hle_setFlag__10daPlBase_cFi);
    R(0) = gm_u32(R(31) + PL_STATE_ARG);
    LFS(3, F_0_DA18);
    STFS(R(31) + AC_SPEED_MAX, 3);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(31) + YO_MDL);
        R(5) = DPYMDLMNG_C_M_HIO;
        R(4) = 119;
        R(12) = gm_u32(R(3));
        LFS(1, DPYMDLMNG_C_M_HIO + 1472);
        R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
        LFS(2, DPYMDLMNG_C_M_HIO + 1476);
        VCALL(12, 0x8014D9F4u);
    } else {
        R(3) = R(31);
        R(4) = 241;
        R(5) = 0;
        BL(0x8014D9B8u, hle_PlayPlayerSound);
        R(3) = R(31);
        BL(0x8014D9C0u, hle_fn_8014CDD0);   /* yo_setJumpSpeed */
        R(3) = R(31);
        BL(0x8014D9C8u, hle_fn_8014CEB0);   /* yo_setJumpAnm */
    }
    R(3) = R(31);
    R(4) = 1;
    BL(0x8014DA00u, hle_fn_8004CD80);
    R(3) = R(31);
    BL(0x8014DA08u, hle_fn_8014CD70);
}
/* 0x8014DA20: void daYoshi_c::finalizeState_SitJump() */
static void yo_finalizeState_SitJump(GM_CTX) {
    I2_FN(0x8014DA20u);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u16(R(3) + AC_ANGLE_X, R(0));
    R(4) = gm_u8(R(3) + AC_DIRECTION);
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
    VCALL(12, 0x8014DA50u);
    gm_set_u16(R(31) + AC_ANGLE_ANGLE, R(3));
    R(3) = R(31);
    R(4) = STATUS_JUMP;
    BL(0x8014DA60u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_9E;
    BL(0x8014DA6Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_CAN_SPIN;
    BL(0x8014DA78u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_88;
    BL(0x8014DA84u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_SIT_JUMP;
    BL(0x8014DA90u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = 178;
    BL(0x8014DA9Cu, hle_clearFlag__10daPlBase_cFi);
}
/* 0x8014DAB0: void daYoshi_c::executeState_SitJump() */
static void yo_executeState_SitJump(GM_CTX) {
    I2_FN(0x8014DAB0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8014DAC8u, hle_fn_8004C480);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_MAX_FALL_SPEED_SET);
    VCALL(12, 0x8014DADCu);
    R(3) = R(31);
    BL(0x8014DAE4u, hle_fn_8004B730);   /* daPlBase_c::moveSpeedSet */
    R(3) = R(31);
    BL(0x8014DAECu, hle_fn_8004C310);   /* daPlBase_c::airPowerSet */
    R(3) = R(31);
    BL(0x8014DAF4u, hle_fn_8014D2D0);   /* yo_JumpMain */
    R(3) = gm_u32(R(31) + YO_MDL);
    R(0) = gm_u32(R(3) + 352);
    if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
        R(3) = R(31);
        R(4) = STATUS_SIT_JUMP;
        BL(0x8014DB10u, hle_clearFlag__10daPlBase_cFi);
    }
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_0_DA18);
    if (F_LT(F(1), F(0))) {
        R(3) = R(31);
        R(4) = STATUS_AA;
        BL(0x8014DB2Cu, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(31) + PL_KEY;
        BL(0x8014DB34u, hle_fn_8005E830);
        if (CMPS(R(3), 0) == 0 && (R(3) = R(31), BL(0x8014DB44u, hle_fn_80047F10), CMPS(R(3), 0) == 0)) {
            LFS(0, R(31) + AC_SPEED_Y);
            R(3) = D_803089B0;
            R(6) = 0;
            R(0) = 1;
            gm_set_u32(sp + 8, R(3));
            R(3) = R(31);
            STFS(sp + 12, 0);
            R(4) = SID_JUMP;
            R(5) = sp + 8;
            gm_set_u32(sp + 16, R(6));
            gm_set_u32(sp + 20, R(0));
            R(12) = gm_u32(R(31) + AC_VTABLE);
            R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
            VCALL(12, 0x8014DB90u);
        }
    }
}
/* 0x8014DBB0: (by use) whether a crouch starts */
static void yo_checkCrouchStart(GM_CTX) {
    I2_FN(0x8014DBB0u);
    R(4) = STATUS_51;
    NV_R(31, R(3));
    BL(0x8014DBCCu, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0
        || (R(3) = R(31), R(4) = STATUS_SIT_JUMP, BL(0x8014DBE0u, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) != 0)
        || (R(3) = R(31) + PL_KEY, BL(0x8014DBF0u, hle_fn_8005E830), CMPS(R(3), 0) == 0)
        || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1), CMPS(R(0) = R(0) & 0x18000000u, 0) != 0)
        || (R(3) = R(31), R(4) = STATUS_BE, BL(0x8014DC10u, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) != 0)) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        R(4) = SID_CROUCH;
        VCALL(12, 0x8014DC38u);
        R(3) = 1;
    }
}
/* 0x8014DC60: void daYoshi_c::initializeState_Crouch() */
static void yo_initializeState_Crouch(GM_CTX) {
    I2_FN(0x8014DC60u);
    R(0) = 0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + PL_STATE_ARG);
    gm_set_u32(R(3) + PL_SUBSTATE, R(0));
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
        if (CMPS(R(0) = R(0) & 0x4000u, 0) != 0) {
            R(3) = gm_u32(R(3) + YO_MDL);
            R(4) = 21;
            LFS(1, DPYMDLBASE_C_SCWATERCROUCHANMSPEED);
            R(12) = gm_u32(R(3));
            LFS(2, F_3_DAA0);
            R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
            LFS(3, F_0_DA18);
            VCALL(12, 0x8014DCFCu);
        } else {
            R(3) = gm_u32(R(3) + YO_MDL);
            R(5) = DPYMDLMNG_C_M_HIO;
            LFS(3, F_0_DA18);
            R(12) = gm_u32(R(3));
            R(4) = 21;
            LFS(1, DPYMDLMNG_C_M_HIO + 296);
            R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
            LFS(2, DPYMDLMNG_C_M_HIO + 300);
            VCALL(12, 0x8014DCD4u);
        }
    } else if (CMPS(R(4), 1) == 0) {
        R(3) = gm_u32(R(3) + YO_MDL);
        R(5) = DPYMDLMNG_C_M_HIO;
        LFS(2, F_3_DAA0);
        R(12) = gm_u32(R(3));
        R(4) = 20;
        LFS(1, DPYMDLMNG_C_M_HIO + 284);
        R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
        LFS(3, F_0_DA18);
        VCALL(12, 0x8014DD2Cu);
    } else if (CMPS(R(4), 2) == 0) {
        R(3) = gm_u32(R(3) + YO_MDL);
        R(5) = DPYMDLMNG_C_M_HIO;
        LFS(3, F_0_DA18);
        R(12) = gm_u32(R(3));
        R(4) = 120;
        LFS(1, DPYMDLMNG_C_M_HIO + 1484);
        R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
        LFS(2, DPYMDLMNG_C_M_HIO + 1488);
        VCALL(12, 0x8014DD5Cu);
    }
    R(3) = R(31);
    R(4) = 195;
    R(5) = 1;
    BL(0x8014DD6Cu, hle_PlayPlayerSound);
    R(3) = R(31);
    R(4) = STATUS_51;
    BL(0x8014DD78u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = 178;
    BL(0x8014DD84u, hle_setFlag__10daPlBase_cFi);
}
/* 0x8014DDA0: void daYoshi_c::finalizeState_Crouch() */
static void yo_finalizeState_Crouch(GM_CTX) {
    I2_FN(0x8014DDA0u);
    R(4) = STATUS_AA;
    NV_R(31, R(3));
    BL(0x8014DDBCu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_51;
    BL(0x8014DDC8u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_A0;
    BL(0x8014DDD4u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = 178;
    BL(0x8014DDE0u, hle_clearFlag__10daPlBase_cFi);
}
/* 0x8014DE00: void daYoshi_c::executeState_Crouch() */
static void yo_executeState_Crouch(GM_CTX) {
    I2_FN(0x8014DE00u);
    NV_R(31, R(3));
    BL(0x8014DE18u, hle_fn_8004C480);
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_MAX_FALL_SPEED_SET);
    VCALL(12, 0x8014DE2Cu);
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
        R(3) = R(31);
        BL(0x8014DE54u, hle_fn_8004B9A0);   /* daPlBase_c::simpleMoveSpeedSet */
        R(3) = R(31);
        BL(0x8014DE5Cu, hle_fn_8004C310);   /* daPlBase_c::airPowerSet */
    } else {
        LFS(0, F_0_DA18);
        R(3) = R(31);
        STFS(R(31) + AC_MAX_SPEED_F, 0);
        BL(0x8014DE48u, hle_fn_8004BA50);
    }
    R(12) = gm_u32(R(31) + AC_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + VT_TURN_ANGLE);
    VCALL(12, 0x8014DE70u);
    R(3) = R(31);
    BL(0x8014DE78u, hle_fn_8014DF60);   /* yo_CrouchMain */
    R(3) = gm_u32(R(31) + YO_MDL);
    if ((CMPS(R(0) = gm_u32(R(3) + MDL_ANM_ID), 21) == 0 || CMPS(R(0), 120) == 0)
        && (R(3) = R(3) + MDL_ANM, BL(0x8014DE98u, hle_isAnimationDone__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0)) {
        R(3) = gm_u32(R(31) + YO_MDL);
        R(5) = DPYMDLMNG_C_M_HIO;
        LFS(2, F_10_DA54);
        R(12) = gm_u32(R(3));
        R(4) = 20;
        LFS(1, DPYMDLMNG_C_M_HIO + 284);
        R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
        LFS(3, F_0_DA18);
        VCALL(12, 0x8014DECCu);
    }
}
/* 0x8014DEE0: daPlBase_c::setCancelCrouch */
static void yo_setCancelCrouch(GM_CTX) {
    hle_fn_80047DC0(ctx, base);   /* daPlBase_c::setCancelCrouch */
}
/* 0x8014DEF0: (by use) the crouch slide's smoke and sound */
static void yo_setCrouchSmoke(GM_CTX) {
    I2_FN(0x8014DEF0u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_0_DA18);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_SPEED_F);
    if (!F_EQ(F(1), F(0)) && (R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1), CMPS(R(0) = R(0) & 0x4000u, 0) == 0)) {
        R(3) = gm_u32(R(3) + YO_MDL);
        R(4) = sp + 8;
        R(5) = 1;
        BL(0x8014DF30u, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x8014DF3Cu, hle_fn_8004CFD0);
        R(3) = R(31);
        BL(0x8014DF44u, hle_fn_8004CA60);   /* daPlBase_c::setSlipSE */
    }
}
/* 0x8014DF60: (by use) the crouch's frame */
static void yo_CrouchMain(GM_CTX) {
    I2_FN(0x8014DF60u);
    R(4) = STATUS_A0;
    NV_R(31, R(3));
    BL(0x8014DF7Cu, hle_clearFlag__10daPlBase_cFi);
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    if ((CMPS(R(0) = R(0) & 0x18000000u, 0) == 0 || (R(12) = gm_u32(R(31) + AC_VTABLE), R(3) = R(31), R(12) = gm_u32(R(12) + VT_SET_CANCEL_CROUCH), ctx->ctr = R(12), BCTRL(0x8014DF9Cu), CMPS(R(3), 0) == 0))
        && (R(3) = R(31), BL(0x8014DFACu, hle_fn_80047B70), CMPS(R(3), 0) == 0)
        && (R(3) = R(31), BL(0x8014DFBCu, hle_fn_8004B2F0), CMPS(R(3), 0) == 0)) {
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        if (CMPS(R(0) = R(0) & 0x1u, 0) != 0) {
            R(3) = R(31);
            BL(0x8014DFFCu, hle_fn_8014DEF0);   /* yo_setCrouchSmoke */
            R(3) = R(31) + PL_KEY;
            BL(0x8014E004u, hle_fn_8005E830);
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(31) + AC_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + VT_SET_CANCEL_CROUCH);
                VCALL(12, 0x8014E020u);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            }
        } else {
            R(12) = gm_u32(R(31) + AC_VTABLE);
            R(3) = R(31);
            R(5) = 1;
            R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
            R(4) = SID_SIT_JUMP;
            VCALL(12, 0x8014DFF0u);
        }
    }
}
/* 0x8014E040: void daYoshi_c::initializeState_Slip() */
static void yo_initializeState_Slip(GM_CTX) {
    hle_fn_800480D0(ctx, base);   /* daPlBase_c::initializeState_Slip */
}
/* 0x8014E050: void daYoshi_c::finalizeState_Slip() */
static void yo_finalizeState_Slip(GM_CTX) {
    hle_fn_80048170(ctx, base);   /* daPlBase_c::finalizeState_Slip */
}
/* 0x8014E060: daYoshi_c::slipActionMove() */
static void yo_slipActionMove(GM_CTX) {
    I2_FN(0x8014E060u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + PL_NOW_BG_CROSS1);
    if (CMPS(R(0) = R(0) & 0x1u, 0) != 0) {
        LFS(1, R(3) + AC_SPEED_F);
        LFS(0, F_0_1);
        FABS(1, 1);
        FRSP(1, 1);
        if (F_GT(F(1), F(0))) {
            BL(0x8014E0A4u, hle_fn_8004CF20);   /* daPlBase_c::setSlipSmokeEffect */
            R(3) = R(30);
            BL(0x8014E0ACu, hle_fn_8004CA60);   /* daPlBase_c::setSlipSE */
        }
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8014E0B8u, hle_fn_80048630);   /* daPlBase_c::slipActionMove */
}
/* 0x8014E0D0: void daYoshi_c::executeState_Slip() */
static void yo_executeState_Slip(GM_CTX) {
    hle_fn_800481C0(ctx, base);   /* daPlBase_c::executeState_Slip */
}
/* 0x8014E0E0: (by use) the turn's smoke at the feet */
static void yo_setTurnSmoke(GM_CTX) {
    I2_FN(0x8014E0E0u);
    const gptr sp = gm_frame_sp;
    R(5) = 7;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + YO_MDL);
    BL(0x8014E104u, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
    R(3) = R(31);
    R(4) = sp + 8;
    BL(0x8014E110u, hle_fn_8004CFD0);
    R(3) = R(31);
    BL(0x8014E118u, hle_fn_8004D040);   /* daPlBase_c::setTurnSmokeEffect */
}
/* 0x8014E130: (by use) the turn's speed and acceleration */
static void yo_calcTurnSpeed(GM_CTX) {
    I2_FN(0x8014E130u);
    const gptr sp = gm_frame_sp;
    R(4) = sp + 16;
    NV_R(31, R(3));
    BL(0x8014E14Cu, hle_fn_8004C0D0);   /* daPlBase_c::getTurnPower */
    if (CMPS(R(0) = gm_u32(R(31) + PL_SUBSTATE), 2) == 0) {
        R(3) = R(31) + PL_KEY;
        R(4) = sp + 8;
        BL(0x8014E1D4u, hle_fn_8005E7A0);
        if (CMPS(R(3), 0) == 0) {
            LFS(0, F_0_DA18);
            STFS(R(31) + AC_MAX_SPEED_F, 0);
        } else {
            R(3) = R(31) + PL_KEY;
            BL(0x8014E1E4u, hle_fn_8005E610);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                BL(0x8014E220u, hle_fn_80057650);
                R(0) = gm_u32(sp + 8);
                R(4) = D_8042B840;
                LFS(1, R(3));
                R(0) = R(0) << 2;
                LFS(0, R(4) + R(0));
                FS(0, F(0) * F(1));
                STFS(R(31) + AC_MAX_SPEED_F, 0);
            } else {
                R(3) = R(31);
                BL(0x8014E1F4u, hle_fn_80057650);
                R(0) = gm_u32(sp + 8);
                R(4) = D_8042B840;
                LFS(1, R(3) + 8);
                R(0) = R(0) << 2;
                LFS(0, R(4) + R(0));
                FS(0, F(0) * F(1));
                STFS(R(31) + AC_MAX_SPEED_F, 0);
            }
        }
        LFS(0, sp + 28);
        STFS(R(31) + AC_ACCEL_F, 0);
    } else {
        LFS(0, F_0_DA18);
        R(3) = R(31);
        STFS(R(31) + AC_MAX_SPEED_F, 0);
        BL(0x8014E168u, hle_fn_8004B1A0);
        if (CMPS(R(3), 0) == 0) {
            LFS(0, sp + 16);
            STFS(R(31) + AC_ACCEL_F, 0);
        } else {
            LFS(1, R(31) + AC_SPEED_F);
            LFS(0, F_0_DA18);
            R(4) = gm_u8(R(31) + AC_DIRECTION);
            if (!F_LT(F(1), F(0))) {
                if (CR_BIT(ctx, 1)) {
                    R(4) = 0;
                }
            } else {
                R(4) = 1;
            }
            R(3) = R(31) + AC_BC;
            BL(0x8014E19Cu, hle_getSakaUpDown__5dBc_cFUc);
            if (CMPU(R(3), 1) != 0) {
                LFS(0, sp + 24);
                STFS(R(31) + AC_ACCEL_F, 0);
            } else {
                LFS(0, sp + 20);
                STFS(R(31) + AC_ACCEL_F, 0);
            }
        }
    }
}
/* 0x8014E270: void daYoshi_c::initializeState_Turn() */
static void yo_initializeState_Turn(GM_CTX) {
    I2_FN(0x8014E270u);
    LFS(2, F_0_DA18);
    R(5) = DPYMDLMNG_C_M_HIO;
    FMR(3, 2);
    R(4) = 14;
    NV_R(31, 0);
    NV_R(30, R(3));
    gm_set_u32(R(3) + PL_SUBSTATE, R(31));
    R(3) = gm_u32(R(3) + YO_MDL);
    LFS(1, DPYMDLMNG_C_M_HIO + 212);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
    VCALL(12, 0x8014E2BCu);
    LFS(1, R(30) + AC_SPEED_F);
    R(3) = R(30);
    LFS(0, F_0_DA18);
    if (F_LT(F(1), F(0))) {
        NV_R(31, 1);
    }
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(4) = R(31);
    R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
    VCALL(12, 0x8014E2E8u);
    R(0) = gm_u8(R(30) + AC_DIRECTION);
    gm_set_u16(R(30) + AC_ANGLE_ANGLE, R(3));
    R(3) = R(30);
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(30) + AC_DIRECTION, R(0));
    R(12) = gm_u32(R(30) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_GET_GRAVITY_DATA);
    VCALL(12, 0x8014E30Cu);
    LFS(1, R(3));
    R(3) = R(30);
    LFS(0, MARIODESCENTRATE);
    STFS(R(30) + AC_ACCEL_Y, 1);
    STFS(R(30) + AC_MAX_FALL_SPEED, 0);
    BL(0x8014E324u, hle_fn_8014E130);   /* yo_calcTurnSpeed */
    R(3) = R(30);
    BL(0x8014E32Cu, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 6;
        R(3) = R(3) + PL_KEY;
        BL(0x8014E340u, hle_setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags);
    }
}
/* 0x8014E360: void daYoshi_c::finalizeState_Turn() */
static void yo_finalizeState_Turn(GM_CTX) {
    hle_fn_8004D210(ctx, base);
}
/* 0x8014E370: void daYoshi_c::executeState_Turn() */
static void yo_executeState_Turn(GM_CTX) {
    I2_FN(0x8014E370u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_CHECK_WALK_NEXT_ACTION);
    VCALL(12, 0x8014E394u);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x8014E3A4u, hle_fn_8014E130);   /* yo_calcTurnSpeed */
        if (CMPS(R(0) = gm_u32(R(31) + PL_SUBSTATE), 0) == 0) {
            R(3) = R(31);
            BL(0x8014E3CCu, hle_fn_8014E0E0);   /* yo_setTurnSmoke */
            LFS(1, F_0_DA18);
            LFS(0, R(31) + AC_SPEED_F);
            if (F_EQ(F(1), F(0))) {
                R(3) = 8;
                R(0) = 1;
                gm_set_u32(R(31) + PL_SUBSTATE_TIMER, R(3));
                gm_set_u32(R(31) + PL_SUBSTATE, R(0));
            }
            R(3) = R(31) + PL_KEY;
            R(4) = 0;
            BL(0x8014E3F8u, hle_fn_8005E7A0);
            if (CMPS(R(3), 0) == 0) {
                LFS(1, R(31) + AC_SPEED_F);
                LFS(0, F_0_DA18);
                if (!F_EQ(F(1), F(0))) {
                    if (!F_LT(F(1), F(0))) {
                        R(0) = 0;
                    } else {
                        R(0) = 1;
                    }
                    gm_set_u8(R(31) + AC_DIRECTION, R(0));
                }
                R(3) = R(31);
                BL(0x8014E430u, hle_fn_80048BA0);
            }
        } else if (CMPS(R(0), 1) == 0) {
            R(3) = R(31);
            BL(0x8014E43Cu, hle_fn_8014E0E0);   /* yo_setTurnSmoke */
            R(3) = gm_u8(R(31) + AC_DIRECTION);
            R(0) = gm_u8(R(31) + 4148);
            if (CMPU(R(3), R(0)) == 0) {
                if (CMPS(R(0) = gm_u32(R(31) + PL_SUBSTATE_TIMER), 0) == 0) {
                    R(3) = R(31);
                    BL(0x8014E46Cu, hle_fn_8004D210);
                    R(0) = 2;
                    gm_set_u32(R(31) + PL_SUBSTATE, R(0));
                    R(3) = gm_u32(R(31) + YO_MDL);
                    R(4) = 15;
                    LFS(2, F_0_DA18);
                    R(12) = gm_u32(R(3));
                    FMR(3, 2);
                    LFS(1, F_1_DAA8);
                    R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
                    VCALL(12, 0x8014E498u);
                }
            } else {
                R(3) = R(31);
                BL(0x8014E454u, hle_fn_80048BA0);
            }
        } else if (CMPS(R(0), 2) == 0
                   && (R(3) = gm_u8(R(31) + AC_DIRECTION),
                       R(0) = gm_u8(R(31) + 4148),
                       CMPU(R(3), R(0)) != 0 || (R(3) = gm_u32(R(31) + YO_MDL), R(3) = R(3) + MDL_ANM, BL(0x8014E4B8u, hle_isAnimationDone__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0))) {
            R(3) = R(31);
            BL(0x8014E4C8u, hle_fn_80048BA0);
        }
    }
}
/* 0x8014E4E0: (by use) whether a ground pound starts */
static void yo_checkHipAttackStart(GM_CTX) {
    I2_FN(0x8014E4E0u);
    R(4) = STATUS_A7;
    NV_R(31, R(3));
    BL(0x8014E4FCu, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0
        || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1), CMPS(R(0) = R(0) & 0x1u, 0) != 0)
        || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS2), CMPS(R(0) = R(0) & 0x40u, 0) != 0)
        || (R(3) = R(31) + PL_KEY, BL(0x8014E524u, hle_fn_8005E300), CMPS(R(3), 0) == 0)) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        R(4) = SID_HIP_ATTACK;
        VCALL(12, 0x8014E54Cu);
        R(3) = 1;
    }
}
/* 0x8014E570: (by use) bool: the ground pound held on an enemy at a position */
static void yo_setHipAttackOnEnemy(GM_CTX) {
    I2_FN(0x8014E570u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + PL_STATE_MGR);
    R(12) = gm_u32(R(12) + VT_SM_GET_STATE_ID);
    ctx->ctr = R(12);
    R(3) = R(3) + PL_STATE_MGR;
    BCTRL(0x8014E5A0u);
    R(12) = gm_u32(R(3));
    R(4) = SID_HIP_ATTACK;
    R(12) = gm_u32(R(12) + 16);
    VCALL(12, 0x8014E5B8u);
    if (CMPS(R(3), 0) == 0
        || (R(3) = R(30),
            R(4) = STATUS_HIP_ATTACK_FALL,
            BL(0x8014E5CCu, hle_testFlag__10daPlBase_cFi),
            CMPS(R(3), 0) == 0)) {
        R(3) = 0;
    } else {
        R(3) = R(30);
        R(4) = STATUS_PRESS_ATTACH;
        BL(0x8014E5E0u, hle_setFlag__10daPlBase_cFi);
        LFS(0, R(31));
        R(3) = 1;
        STFS(R(30) + PL_PRESS_ATTACH_POS_X, 0);
        LFS(0, R(31) + 4);
        STFS(R(30) + PL_PRESS_ATTACH_POS_Y, 0);
        LFS(0, R(31) + 8);
        STFS(R(30) + 5304, 0);
    }
}
/* 0x8014E620: void daYoshi_c::initializeState_HipAttack() */
static void yo_initializeState_HipAttack(GM_CTX) {
    I2_FN(0x8014E620u);
    NV_R(31, R(3));
    BL(0x8014E638u, hle_fn_800497E0);
    R(3) = R(31);
    R(4) = STATUS_91;
    BL(0x8014E644u, hle_setFlag__10daPlBase_cFi);
}
/* 0x8014E660: void daYoshi_c::finalizeState_HipAttack() */
static void yo_finalizeState_HipAttack(GM_CTX) {
    I2_FN(0x8014E660u);
    NV_R(31, R(3));
    BL(0x8014E678u, hle_fn_80049880);   /* daPlBase_c::finalizeState_HipAttack */
    R(3) = R(31);
    R(4) = STATUS_91;
    BL(0x8014E684u, hle_clearFlag__10daPlBase_cFi);
}
/* 0x8014E6A0: void daYoshi_c::executeState_HipAttack() */
static void yo_executeState_HipAttack(GM_CTX) {
    hle_fn_80049940(ctx, base);   /* daPlBase_c::executeState_HipAttack */
}
/* 0x8014E6B0: void daYoshi_c::initializeState_Cloud() */
static void yo_initializeState_Cloud(GM_CTX) {
    I2_FN(0x8014E6B0u);
    NV_R(31, R(3));
    BL(0x8014E6C8u, hle_fn_8004A830);   /* daPlBase_c::initializeState_Cloud */
    R(3) = R(31);
    R(4) = 178;
    BL(0x8014E6D4u, hle_setFlag__10daPlBase_cFi);
    R(3) = R(31);
    BL(0x8014E6DCu, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 6;
        BL(0x8014E6ECu, hle_fn_80147250);
    }
}
/* 0x8014E700: void daYoshi_c::finalizeState_Cloud() */
static void yo_finalizeState_Cloud(GM_CTX) {
    I2_FN(0x8014E700u);
    NV_R(31, R(3));
    BL(0x8014E718u, hle_fn_8004A8C0);   /* daPlBase_c::finalizeState_Cloud */
    R(3) = R(31);
    R(4) = 178;
    BL(0x8014E724u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    BL(0x8014E72Cu, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0;
        BL(0x8014E73Cu, hle_fn_80147250);
    }
}
/* 0x8014E750: daYoshi_c::getCloudOffsetY() */
static void yo_getCloudOffsetY(GM_CTX) {
    R(3) = DPYMDLMNG_C_M_HIO;
    LFS(1, DPYMDLMNG_C_M_HIO + 2368);
}
/* 0x8014E760: (by use) */
static void yo_setWaitAction(GM_CTX) {
    I2_FN(0x8014E760u);
    R(4) = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_SET_WAIT_ACTION_ANM);
    VCALL(12, 0x8014E788u);
    R(0) = 1;
    gm_set_u32(R(31) + PL_SUBSTATE, R(0));
}
/* 0x8014E7B0: (by use) the ground pound's start */
static void yo_setHipAttackReady(GM_CTX) {
    I2_FN(0x8014E7B0u);
    R(4) = STATUS_51;
    NV_R(31, R(3));
    BL(0x8014E7CCu, hle_setFlag__10daPlBase_cFi);
    R(3) = gm_u32(R(31) + YO_MDL);
    R(5) = DPYMDLMNG_C_M_HIO;
    LFS(3, F_0_DA18);
    R(12) = gm_u32(R(3));
    R(4) = 21;
    LFS(1, DPYMDLMNG_C_M_HIO + 296);
    R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
    LFS(2, DPYMDLMNG_C_M_HIO + 300);
    VCALL(12, 0x8014E7F8u);
    R(0) = 2;
    gm_set_u32(R(31) + PL_SUBSTATE, R(0));
}
/* 0x8014E820: void daYoshi_c::executeState_Cloud() */
static void yo_executeState_Cloud(GM_CTX) {
    I2_FN(0x8014E820u);
    NV_R(31, R(3));
    BL(0x8014E838u, hle_fn_8004A920);   /* daPlBase_c::updateCloudMove */
    if (CMPS(R(3), 0) == 0) {
        if (CMPS(R(0) = gm_u32(R(31) + PL_SUBSTATE), 0) == 0) {
            R(3) = gm_u32(R(31) + YO_MDL);
            R(3) = R(3) + MDL_ANM;
            BL(0x8014E874u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31);
                BL(0x8014E884u, hle_fn_8014E760);   /* yo_setWaitAction */
            }
        } else if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) == 0) {
                R(3) = R(31) + PL_KEY;
                BL(0x8014E8A8u, hle_fn_8005E830);
                if (CMPS(R(3), 0) != 0) return;
                R(3) = R(31);
                R(4) = STATUS_51;
                BL(0x8014E8BCu, hle_clearFlag__10daPlBase_cFi);
                R(3) = gm_u32(R(31) + YO_MDL);
                LFS(1, F_NEG_1);
                R(12) = gm_u32(R(3));
                R(12) = gm_u32(R(12) + VT_MDL_SET_RATE);
                VCALL(12, 0x8014E8D4u);
                R(0) = 3;
                gm_set_u32(R(31) + PL_SUBSTATE, R(0));
                return;
            }
            if (CMPS(R(0), 3) != 0
                || (R(3) = gm_u32(R(31) + YO_MDL),
                    R(3) = R(3) + MDL_ANM,
                    BL(0x8014E8ECu, hle_isAnimationDone__Q23m3d6fanm_cFv),
                    CMPS(R(3), 0) == 0)) return;
            R(3) = R(31);
            BL(0x8014E8FCu, hle_fn_8014E760);   /* yo_setWaitAction */
            return;
        }
        R(3) = R(31) + PL_KEY;
        BL(0x8014E88Cu, hle_fn_8005E830);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x8014E89Cu, hle_fn_8014E7B0);   /* yo_setHipAttackReady */
        }
    }
}
/* 0x8014E910: void daYoshi_c::initializeState_Funsui() */
static void yo_initializeState_Funsui(GM_CTX) {
    I2_FN(0x8014E910u);
    NV_R(31, R(3));
    BL(0x8014E928u, hle_fn_8004A400);   /* daPlBase_c::initializeState_Funsui */
    R(3) = R(31);
    R(4) = STATUS_91;
    BL(0x8014E934u, hle_setFlag__10daPlBase_cFi);
}
/* 0x8014E950: void daYoshi_c::finalizeState_Funsui() */
static void yo_finalizeState_Funsui(GM_CTX) {
    I2_FN(0x8014E950u);
    NV_R(31, R(3));
    BL(0x8014E968u, hle_fn_8004A4D0);   /* daPlBase_c::finalizeState_Funsui */
    R(3) = R(31);
    R(4) = STATUS_91;
    BL(0x8014E974u, hle_clearFlag__10daPlBase_cFi);
}
/* 0x8014E990: void daYoshi_c::executeState_Funsui() */
static void yo_executeState_Funsui(GM_CTX) {
    hle_fn_8004A510(ctx, base);   /* daPlBase_c::executeState_Funsui */
}
/* 0x8014E9A0: daYoshi_c::releaseFunsuiAction() */
static void yo_releaseFunsuiAction(GM_CTX) {
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_SET_FALL_ACTION);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8014E9B0: getPlayerRideOn__9daYoshi_cCFv */
static void yo_getPlayerRideOn(GM_CTX) {
    if (CMPS(R(3) = gm_u32(R(3) + YO_RIDER_ID), 0) == 0) {
        R(3) = 0;
    } else {
        hle_search__7fBase_cFUi(ctx, base);
    }
}
/* 0x8014E9D0: checkRideOffAble__9daYoshi_cFv */
static void yo_checkRideOffAble(GM_CTX) {
    I2_FN(0x8014E9D0u);
    R(4) = STATUS_91;
    NV_R(31, R(3));
    BL(0x8014E9ECu, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0
        || (R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1), CMPS(R(0) = R(0) & 0x10000000u, 0) != 0)
        || (R(3) = R(31), BL(0x8014EA08u, hle_fn_80150650), CMPS(R(3), 0) != 0)) {
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}
/* 0x8014EA30: daYoshi_c::setRideOnPlayer(player, ...) */
static void yo_setRideOnPlayer(GM_CTX) {
    I2_FN(0x8014EA30u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(4) + 4104);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(30);
        BL(0x8014EA70u, hle_fn_8012E5A0);
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x8014EA84u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u8(R(3));
        R(3) = R(29);
        BL(0x8014EA90u, hle_fn_8014EC40);
        R(3) = R(30);
        BL(0x8014EA98u, hle_fn_80056E30);
        R(5) = gm_u32(R(29) + 5336);
        R(4) = 76;
        gm_set_u32(R(5) + 36, R(3));
        R(3) = R(29);
        R(0) = gm_u32(R(30));
        gm_set_u32(R(29) + 5412, R(0));
        BL(0x8014EAB4u, hle_setFlag__10daPlBase_cFi);
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 660);
        R(4) = SID_START_RIDE_ON;
        ctx->ctr = R(12);
        { ctx->lr = 0x8014EAD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u8(R(30) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        gm_set_u8(R(29) + 840, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 1092);
            ctx->ctr = R(12);
            { ctx->lr = 0x8014EB44u; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u16(R(29) + 258, R(3));
        } else {
            R(3) = R(29);
            R(4) = 193;
            R(5) = 0;
            BL(0x8014EAF4u, hle_PlayPlayerSound);
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            NV_R(31, gm_u32(DQUAKE_C_M_INSTANCE));
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x8014EB0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(3);
            R(3) = R(31);
            R(0) = gm_u8(R(4));
            R(5) = 7;
            R(6) = 0;
            R(7) = 0;
            R(4) = (uint32_t)(int8_t)R(0);
            BL(0x8014EB2Cu, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
        }
        R(3) = R(30);
        R(4) = R(29);
        BL(0x8014EB54u, hle_fn_801399A0);
        R(3) = 1;
        return;
    } else {
        R(3) = 0;
        return;
    }
}

/* 0x8014EB80: setRideOffPlayer__9daYoshi_cFv */
static void yo_setRideOffPlayer(GM_CTX) {
    I2_FN(0x8014EB80u);
    R(0) = 0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + YO_MDL);
    gm_set_u32(R(4) + 36, R(0));
    BL(0x8014EBA4u, hle_fn_8004DD00);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + YO_EAT_ACTOR_ID);
        BL(0x8014EBB4u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0 && (R(3) = R(31), R(4) = 0, BL(0x8014EBC8u, hle_fn_8014EFB0), CMPS(R(3), 0) != 0)) {
            R(3) = R(31);
            R(4) = SID_EAT_OUT;
            BL(0x8014EBE0u, hle_fn_8014ED00);   /* yo_changeEatState */
        }
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(5) = 0;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
        R(4) = SID_ALONE_WAIT;
        VCALL(12, 0x8014EC00u);
    }
    R(3) = R(31);
    R(4) = 255;
    BL(0x8014EC0Cu, hle_fn_8014EC40);   /* yo_setRiderNo */
    R(3) = R(31);
    BL(0x8014EC14u, hle_fn_80060FE0);
    R(3) = R(31);
    R(4) = 76;
    BL(0x8014EC20u, hle_clearFlag__10daPlBase_cFi);
    R(0) = 0;
    gm_set_u32(R(31) + YO_RIDER_ID, R(0));
}
/* 0x8014EC40: (by use) the rider's number taken over: the keys, the sounds, the collision (-1: none) */
static void yo_setRiderNo(GM_CTX) {
    I2_FN(0x8014EC40u);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + YO_MDL);
    gm_set_u8(R(3) + AC_PLAYER_NO, R(4));
    gm_set_u8(R(5) + MDL_PLAYER_NO, R(4));
    R(4) = gm_u8(R(3) + AC_PLAYER_NO);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(4), -1) == 0) {
        R(4) = -1;
        R(0) = 0;
        gm_set_u32(R(3) + PL_KEY, R(4));
        gm_set_u8(R(3) + AC_BC_OWNING_PLR_NO, R(0));
        R(3) = 0;
        BL(0x8014ECACu, hle_getRemotePlayer__6dAudioFi);
        gm_set_u32(R(31) + 3652, R(3));
        R(3) = R(31);
        R(4) = STATUS_GOAL_POLE_TOUCHED;
        BL(0x8014ECBCu, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 4;
            gm_set_u8(R(31) + AC_EXEC_STOP_MASK, R(0));
        }
    } else {
        gm_set_u32(R(3) + PL_KEY, R(0));
        gm_set_u8(R(3) + AC_BC_OWNING_PLR_NO, R(4));
        R(3) = R(4);
        R(3) = (uint32_t)(int8_t)R(3);
        BL(0x8014EC84u, hle_getRemotePlayer__6dAudioFi);
        R(0) = 2;
        gm_set_u32(R(31) + 3652, R(3));
        gm_set_u8(R(31) + AC_EXEC_STOP_MASK, R(0));
    }
}
/* 0x8014ECE0: (by use) the eating state manager's first state */
static void yo_initializeEatState(GM_CTX) {
    LWZU(12, 3, R(3) + 5344);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8014ECF0: sFStateMgr_c<daYoshi_c>::executeState() */
static void yo_stmgr_executeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8014ED00: (by use) the eating state manager: a state change, step 0 */
static void yo_changeEatState(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + YO_EAT_STEP, R(0));
    LWZU(12, 3, R(3) + 5344);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8014ED20: sFStateMgr_c<daYoshi_c>::changeState() */
static void yo_stmgr_changeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8014ED30: void daYoshi_c::initializeState_EatNone() */
static void yo_initializeState_EatNone(GM_CTX) {
    R(4) = 177;
    hle_setFlag__10daPlBase_cFi(ctx, base);
}
/* 0x8014ED40: void daYoshi_c::finalizeState_EatNone() */
static void yo_finalizeState_EatNone(GM_CTX) {
    R(4) = 177;
    hle_clearFlag__10daPlBase_cFi(ctx, base);
}
/* 0x8014ED50: void daYoshi_c::executeState_EatNone() */
static void yo_executeState_EatNone(GM_CTX) {
    I2_FN(0x8014ED50u);
    R(4) = 178;
    NV_R(31, R(3));
    BL(0x8014ED6Cu, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x8014ED7Cu, hle_fn_80151C20);   /* yo_setMouthStatus */
    }
}
/* 0x8014ED90: (by use) an actor caught by the tongue */
static void yo_setEatActor(GM_CTX) {
    I2_FN(0x8014ED90u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + YO_EAT_ACTOR_ID);
    BL(0x8014EDB4u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u8(R(3) + AC_EAT_STATE, R(0));
        gm_set_u32(R(3) + AC_EAT_OWNER_ID, R(0));
    }
    R(0) = gm_u32(R(31));
    R(3) = R(30);
    gm_set_u32(R(30) + YO_EAT_ACTOR_ID, R(0));
    R(4) = 0;
    BL(0x8014EDDCu, hle_fn_8014F630);   /* yo_setEat_Catch */
    R(0) = 1;
    gm_set_u8(R(31) + 876, R(0));
    R(3) = R(30);
    R(4) = R(31);
    R(0) = gm_u32(R(30) + AC_UNIQUE_ID);
    gm_set_u32(R(31) + 872, R(0));
    BL(0x8014EDF8u, hle_fn_801506A0);   /* yo_callEatTongue */
}
/* 0x8014EE10: (by use) bool: the tongue put out, or what is in the mouth spat out */
static void yo_checkEatStart(GM_CTX) {
    I2_FN(0x8014EE10u);
    NV_R(31, R(3));
    R(3) = R(3) + PL_KEY;
    BL(0x8014EE2Cu, hle_fn_8005E630);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = 177;
        BL(0x8014EE40u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0
            || (R(3) = R(31),
                R(4) = STATUS_HIP_ATTACK,
                BL(0x8014EE54u, hle_testFlag__10daPlBase_cFi),
                CMPS(R(3), 0) != 0)) {
            R(3) = 0;
            return;
        }
        R(3) = R(31);
        BL(0x8014EE6Cu, hle_getPlayerRideOn__9daYoshi_cCFv);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 6;
            R(3) = R(3) + PL_KEY;
            BL(0x8014EE80u, hle_setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags);
        }
        R(3) = gm_u32(R(31) + YO_EAT_ACTOR_ID);
        BL(0x8014EE88u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            R(4) = SID_EAT_OUT;
            BL(0x8014EEC4u, hle_fn_8014ED00);   /* yo_changeEatState */
            R(3) = 1;
            return;
        }
        if (CMPS(R(0) = gm_u32(R(31) + YO_EAT_DISABLED), 0) == 0) {
            R(3) = R(31);
            R(4) = SID_EAT;
            BL(0x8014EEACu, hle_fn_8014ED00);   /* yo_changeEatState */
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}
/* 0x8014EEF0: bool daYoshi_c::setFocedEatOutAction(dActor_c *player) */
static void yo_setFocedEatOutAction(GM_CTX) {
    I2_FN(0x8014EEF0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + YO_EAT_STATE_MGR);
    R(12) = gm_u32(R(12) + VT_SM_GET_STATE_ID);
    ctx->ctr = R(12);
    R(3) = R(3) + YO_EAT_STATE_MGR;
    BCTRL(0x8014EF20u);
    R(12) = gm_u32(R(3));
    R(4) = SID_EAT_NONE;
    R(12) = gm_u32(R(12) + 16);
    VCALL(12, 0x8014EF38u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(30) + YO_EAT_ACTOR_ID);
        BL(0x8014EF50u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) == 0
            || (R(3) = gm_u32(R(30) + YO_EAT_ACTOR_ID),
                BL(0x8014EF60u, hle_search__7fBase_cFUi),
                CMPU(R(3), R(31)) != 0)) {
            R(3) = 0;
        } else {
            R(3) = R(30);
            R(4) = SID_EAT_OUT;
            BL(0x8014EF78u, hle_fn_8014ED00);   /* yo_changeEatState */
            R(3) = 1;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x8014EFA0: sFStateMgr_c<daYoshi_c>::getStateID() */
static void yo_stmgr_getStateID_4EFA0(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8014EFB0: (by use) bool: what is in the mouth let go (a player always) */
static void yo_cancelEat(GM_CTX) {
    I2_FN(0x8014EFB0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + YO_EAT_STATE_MGR);
    R(12) = gm_u32(R(12) + VT_SM_GET_STATE_ID);
    ctx->ctr = R(12);
    R(3) = R(3) + YO_EAT_STATE_MGR;
    BCTRL(0x8014EFE4u);
    R(12) = gm_u32(R(3));
    R(4) = SID_EAT_OUT;
    R(12) = gm_u32(R(12) + 16);
    VCALL(12, 0x8014EFFCu);
    if (CMPS(R(3), 0) != 0) {
        NV_R(30, 1);
    }
    R(3) = gm_u32(R(29) + YO_EAT_ACTOR_ID);
    BL(0x8014F010u, hle_search__7fBase_cFUi);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        if (CMPS(R(30), 0) != 0) {
            if (CMPU(R(0) = gm_u8(R(3) + AC_KIND), 1) == 0) {
                R(0) = 10;
                gm_set_u32(R(3) + 1084, R(0));
            }
        } else {
            if (CMPU(R(0) = gm_u8(R(3) + AC_KIND), 1) != 0) {
                R(3) = 0;
                return;
            }
            R(12) = gm_u32(R(3) + AC_VTABLE);
            R(12) = gm_u32(R(12) + 224);
            VCALL(12, 0x8014F048u);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 0;
                return;
            }
        }
        R(0) = 3;
        gm_set_u8(R(31) + AC_EAT_STATE, R(0));
        R(3) = R(29);
        R(4) = R(31);
        BL(0x8014F080u, hle_fn_801507C0);   /* yo_callEatSpitOut */
        R(3) = R(29);
        BL(0x8014F088u, hle_fn_80150020);   /* yo_playSpitSound */
        R(3) = R(29);
        BL(0x8014F090u, hle_fn_80150150);   /* yo_releaseEatActor */
        R(3) = 1;
    }
}
/* 0x8014F0C0: void daYoshi_c::initializeState_Eat() */
static void yo_initializeState_Eat(GM_CTX) {
    I2_FN(0x8014F0C0u);
    R(4) = 176;
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + AC_PLAYER_NO);
    gm_set_u8(R(3) + YO_EAT_PLAYER_NO, R(0));
    BL(0x8014F0E8u, hle_setFlag__10daPlBase_cFi);
    R(0) = gm_u8(R(30) + AC_DIRECTION);
    gm_set_u8(R(30) + YO_EAT_DIRECTION, R(0));
    R(3) = (uint32_t)(int32_t)gm_s16(R(30) + AC_ANGLE_ANGLE);
    BL(0x8014F0F8u, abs_802DE514);
    R(12) = gm_u32(R(30) + AC_VTABLE);
    NV_R(31, R(3));
    R(3) = R(30);
    R(4) = gm_u8(R(30) + YO_EAT_DIRECTION);
    R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
    VCALL(12, 0x8014F114u);
    R(3) = (uint32_t)(int16_t)R(3);
    BL(0x8014F11Cu, abs_802DE514);
    if (CMPS(R(3), R(31)) > 0) {
        R(3) = R(30);
        BL(0x8014F138u, hle_fn_8014F3D0);   /* yo_setEat_Turn */
    } else {
        R(3) = R(30);
        BL(0x8014F12Cu, hle_fn_8014F470);   /* yo_setEat_Tongue */
    }
    R(3) = 10;
    R(0) = 0;
    gm_set_u32(R(30) + YO_A0, R(3));
    gm_set_u32(R(30) + YO_TONGUE_HIT_SHOWN, R(0));
}
/* 0x8014F160: (by use) the tongue's end: what is on it let go */
static void yo_finalizeEat(GM_CTX) {
    I2_FN(0x8014F160u);
    R(0) = -1;
    NV_R(30, R(3));
    gm_set_u8(R(3) + YO_EAT_PLAYER_NO, R(0));
    NV_R(31, gm_u32(R(3) + YO_MDL));
    R(3) = gm_u32(R(3) + YO_EAT_ACTOR_ID);
    BL(0x8014F18Cu, hle_search__7fBase_cFUi);
    R(4) = R(3);
    if (CMPS(R(3), 0) != 0 && CMPU(R(0) = gm_u8(R(3) + AC_EAT_STATE), 1) == 0) {
        R(3) = R(30);
        BL(0x8014F1ACu, hle_fn_80150700);   /* yo_callEatTongueOff */
        R(3) = R(30);
        BL(0x8014F1B4u, hle_fn_80150150);   /* yo_releaseEatActor */
    }
    R(3) = gm_u32(R(30) + YO_EAT_ACTOR_ID);
    BL(0x8014F1BCu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u32(R(31) + YMDL_TONGUE_STEP, R(0));
    }
    if (CMPS(R(0) = gm_u32(R(30) + YO_FRUIT_COUNT), 5) >= 0) {
        R(0) = 4;
        gm_set_u32(R(30) + YO_FRUIT_COUNT, R(0));
    }
}
/* 0x8014F200: void daYoshi_c::finalizeState_Eat() */
static void yo_finalizeState_Eat(GM_CTX) {
    I2_FN(0x8014F200u);
    R(4) = 175;
    NV_R(31, R(3));
    BL(0x8014F21Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = 176;
    BL(0x8014F228u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_B3;
    BL(0x8014F234u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_DISABLE_STATE_CHANGE;
    BL(0x8014F240u, hle_clearFlag__10daPlBase_cFi);
    R(3) = gm_u32(R(31) + YO_MDL);
    LFS(1, F_0_DA18);
    R(0) = gm_u32(R(3) + MDL_FLAGS);
    R(0) = R(0) & 0xFFFFFFF7u;
    gm_set_u32(R(3) + MDL_FLAGS, R(0));
    R(3) = gm_u32(R(31) + YO_MDL);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + VT_MDL_RELEASE_BODY_ANM);
    VCALL(12, 0x8014F268u);
    R(3) = R(31);
    BL(0x8014F270u, hle_fn_8014F160);   /* yo_finalizeEat */
}
/* 0x8014F290: (by use) bool: the swallow animation held for some frames */
static void yo_calcHitStop(GM_CTX) {
    I2_FN(0x8014F290u);
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + YO_HIT_STOP_STEP), 1) == 0) {
        R(3) = gm_u32(R(3) + YO_MDL);
        LFS(1, F_9);
        R(3) = R(3) + MDL_BODY_ANM;
        BL(0x8014F2CCu, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(31) + YO_MDL);
            R(0) = 2;
            gm_set_u32(R(31) + YO_HIT_STOP_STEP, R(0));
            R(3) = R(3) + MDL_BODY_ANM;
            BL(0x8014F2E8u, hle_getUpdateRate__Q23m3d6banm_cFv);
            STFS(R(31) + YO_HIT_STOP_RATE, 1);
            R(3) = gm_u32(R(31) + YO_MDL);
            BL(0x8014F2F4u, hle_fn_800D5BE0);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(31) + YO_MDL);
                LFS(1, F_0_DA18);
                R(12) = gm_u32(R(3));
                R(12) = gm_u32(R(12) + VT_MDL_SET_RATE);
                VCALL(12, 0x8014F330u);
            } else {
                R(3) = gm_u32(R(31) + YO_MDL);
                LFS(1, F_0_DA18);
                R(12) = gm_u32(R(3));
                R(12) = gm_u32(R(12) + VT_MDL_SET_BODY_RATE);
                VCALL(12, 0x8014F314u);
            }
        }
    } else if (CMPS(R(0), 2) == 0) {
        if (CMPS(R(4) = gm_u32(R(3) + YO_HIT_STOP_TIMER), 0) != 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + YO_HIT_STOP_TIMER, R(0));
        }
        if (CMPS(R(0) = gm_u32(R(3) + YO_HIT_STOP_TIMER), 0) == 0) {
            R(0) = 0;
            gm_set_u32(R(3) + YO_HIT_STOP_STEP, R(0));
            R(3) = gm_u32(R(3) + YO_MDL);
            BL(0x8014F364u, hle_fn_800D5BE0);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(31) + YO_MDL);
                LFS(1, R(31) + YO_HIT_STOP_RATE);
                R(12) = gm_u32(R(3));
                R(12) = gm_u32(R(12) + VT_MDL_SET_RATE);
                VCALL(12, 0x8014F3A0u);
            } else {
                R(3) = gm_u32(R(31) + YO_MDL);
                LFS(1, R(31) + YO_HIT_STOP_RATE);
                R(12) = gm_u32(R(3));
                R(12) = gm_u32(R(12) + VT_MDL_SET_BODY_RATE);
                VCALL(12, 0x8014F384u);
            }
        }
    }
    R(3) = gm_u32(R(31) + YO_HIT_STOP_STEP);
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(3) = R(0) >> 31;
}
/* 0x8014F3D0: (by use) the tongue's step 0: turn first */
static void yo_setEat_Turn(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + YO_EAT_STEP, R(0));
}
/* 0x8014F3E0: (by use) step 0: the turn finished, the tongue goes out */
static void yo_executeEat_Turn(GM_CTX) {
    I2_FN(0x8014F3E0u);
    NV_R(30, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + YO_RIDER_ID), 0) != 0) {
        R(3) = (uint32_t)(int32_t)gm_s16(R(3) + AC_ANGLE_ANGLE);
        BL(0x8014F41Cu, abs_802DE514);
        R(12) = gm_u32(R(30) + AC_VTABLE);
        NV_R(31, R(3));
        R(3) = R(30);
        R(4) = gm_u8(R(30) + YO_EAT_DIRECTION);
        R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
        VCALL(12, 0x8014F438u);
        R(3) = (uint32_t)(int16_t)R(3);
        BL(0x8014F440u, abs_802DE514);
        if (CMPS(R(3), R(31)) <= 0) {
            R(3) = R(30);
            BL(0x8014F450u, hle_fn_8014F470);   /* yo_setEat_Tongue */
        }
    } else {
        R(4) = SID_EAT_NONE;
        BL(0x8014F410u, hle_fn_8014ED00);   /* yo_changeEatState */
    }
}
/* 0x8014F470: (by use) step 1: the tongue out */
static void yo_setEat_Tongue(GM_CTX) {
    I2_FN(0x8014F470u);
    R(4) = 175;
    NV_R(31, R(3));
    BL(0x8014F48Cu, hle_setFlag__10daPlBase_cFi);
    R(3) = gm_u32(R(31) + YO_MDL);
    R(0) = gm_u32(R(3) + MDL_FLAGS);
    R(0) = R(0) | 0x8u;
    gm_set_u32(R(3) + MDL_FLAGS, R(0));
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
        R(3) = gm_u32(R(31) + YO_MDL);
        R(5) = DPYMDLMNG_C_M_HIO;
        R(4) = 96;
        R(12) = gm_u32(R(3));
        LFS(3, DPYMDLMNG_C_M_HIO + 2380);
        R(12) = gm_u32(R(12) + VT_MDL_SET_BODY_ANM);
        LFS(2, DPYMDLMNG_C_M_HIO + 2376);
        LFS(1, DPYMDLMNG_C_M_HIO + 2372);
        VCALL(12, 0x8014F504u);
    } else {
        R(3) = gm_u32(R(31) + YO_MDL);
        LFS(2, F_0_DA18);
        R(5) = DPYMDLMNG_C_M_HIO;
        R(12) = gm_u32(R(3));
        R(4) = 96;
        FMR(3, 2);
        LFS(1, DPYMDLMNG_C_M_HIO + 1196);
        R(12) = gm_u32(R(12) + VT_MDL_SET_BODY_ANM);
        VCALL(12, 0x8014F4D4u);
    }
    R(6) = gm_u32(R(31) + YO_MDL);
    R(0) = 1;
    LFS(0, F_70);
    R(3) = R(31);
    gm_set_u32(R(6) + YMDL_TONGUE_STEP, R(0));
    R(4) = 346;
    R(5) = 0;
    STFS(R(6) + YMDL_TONGUE_LENGTH, 0);
    gm_set_u32(R(31) + YO_EAT_STEP, R(0));
    BL(0x8014F52Cu, hle_PlayPlayerSound);
}
/* 0x8014F540: (by use) step 1 */
static void yo_executeEat_Tongue(GM_CTX) {
    I2_FN(0x8014F540u);
    NV_R(31, R(3));
    BL(0x8014F558u, hle_fn_80151AC0);   /* yo_setTongueStatus */
    R(3) = gm_u32(R(31) + YO_MDL);
    R(3) = R(3) + MDL_BODY_ANM;
    BL(0x8014F564u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x8014F574u, hle_fn_8014FC50);   /* yo_setEat_Miss */
    }
}
/* 0x8014F590: (by use) the actor from the tongue into the mouth */
static void yo_setEatMouthIn(GM_CTX) {
    I2_FN(0x8014F590u);
    R(4) = 176;
    NV_R(31, R(3));
    BL(0x8014F5ACu, hle_clearFlag__10daPlBase_cFi);
    R(3) = gm_u32(R(31) + YO_EAT_ACTOR_ID);
    BL(0x8014F5B4u, hle_search__7fBase_cFUi);
    R(4) = R(3);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 2;
        gm_set_u8(R(3) + AC_EAT_STATE, R(0));
        R(3) = R(31);
        BL(0x8014F5D0u, hle_fn_80150760);   /* yo_callEatMouth */
    }
    R(5) = gm_u32(R(31) + YO_MDL);
    R(0) = 2;
    R(3) = R(31);
    R(4) = 175;
    gm_set_u32(R(5) + YMDL_TONGUE_STEP, R(0));
    BL(0x8014F5E8u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    BL(0x8014F5F0u, hle_fn_80150650);   /* yo_isLayEgg */
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = STATUS_B3;
        BL(0x8014F604u, hle_setFlag__10daPlBase_cFi);
        R(3) = R(31);
        R(4) = STATUS_DISABLE_STATE_CHANGE;
        BL(0x8014F610u, hle_setFlag__10daPlBase_cFi);
        R(3) = R(31);
        R(4) = 198;
        BL(0x8014F61Cu, hle_setFlag__10daPlBase_cFi);
    }
}
/* 0x8014F630: (by use) steps 2 - 4: what was caught is swallowed, kept or (with five fruits) an egg */
static void yo_setEat_Catch(GM_CTX) {
    I2_FN(0x8014F630u);
    R(0) = 0;
    LFS(31, F_0_DA18);
    NV_R(31, R(4));
    NV_R(30, R(3));
    gm_set_u32(R(3) + YO_HIT_STOP_TIMER, R(0));
    gm_set_u32(R(3) + YO_HIT_STOP_STEP, R(0));
    if (CMPS(R(4), 0) != 0) {
        LFS(31, F_15);
    } else {
        R(3) = gm_u32(R(3) + YO_MDL);
        if (CMPS(R(0) = gm_u32(R(3) + MDL_ANM_ID), 99) == 0) {
            R(3) = R(3) + MDL_BODY_ANM;
            BL(0x8014F684u, hle_getCurrentFrame__Q23m3d6banm_cFv);
            FMR(31, 1);
        }
    }
    R(3) = gm_u32(R(30) + YO_EAT_ACTOR_ID);
    BL(0x8014F698u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        if (CMPU(R(0) = gm_u8(R(3) + AC_EAT_BEHAVIOR), 3) == 0 || CMPS(R(31), 1) == 0) {
            R(3) = R(30);
            BL(0x8014F6BCu, hle_fn_80150650);   /* yo_isLayEgg */
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(30) + YO_MDL);
                LFS(2, F_0_DA18);
                R(5) = DPYMDLMNG_C_M_HIO;
                R(12) = gm_u32(R(3));
                R(4) = 100;
                FMR(3, 2);
                LFS(1, DPYMDLMNG_C_M_HIO + 1244);
                R(12) = gm_u32(R(12) + VT_MDL_SET_BODY_ANM);
                VCALL(12, 0x8014F748u);
            } else {
                R(3) = gm_u32(R(30) + YO_MDL);
                LFS(1, F_0_DA18);
                R(0) = gm_u32(R(3) + MDL_FLAGS);
                R(0) = R(0) & 0xFFFFFFF7u;
                gm_set_u32(R(3) + MDL_FLAGS, R(0));
                R(3) = gm_u32(R(30) + YO_MDL);
                R(12) = gm_u32(R(3));
                R(12) = gm_u32(R(12) + VT_MDL_RELEASE_BODY_ANM);
                VCALL(12, 0x8014F6ECu);
                R(3) = gm_u32(R(30) + YO_MDL);
                R(5) = DPYMDLMNG_C_M_HIO;
                LFS(3, F_0_DA18);
                R(12) = gm_u32(R(3));
                R(4) = 101;
                LFS(1, DPYMDLMNG_C_M_HIO + 1256);
                R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
                LFS(2, DPYMDLMNG_C_M_HIO + 1260);
                VCALL(12, 0x8014F718u);
            }
            R(3) = gm_u32(R(30) + YO_MDL);
            FMR(1, 31);
            R(12) = gm_u32(R(3));
            R(12) = gm_u32(R(12) + VT_MDL_SET_FRAME);
            VCALL(12, 0x8014F760u);
            R(0) = 4;
            gm_set_u32(R(30) + YO_EAT_STEP, R(0));
        } else if (CMPU(R(0), 2) != 0) {
            R(3) = gm_u32(R(30) + YO_MDL);
            LFS(2, F_0_DA18);
            R(5) = DPYMDLMNG_C_M_HIO;
            R(12) = gm_u32(R(3));
            R(4) = 98;
            FMR(3, 2);
            LFS(1, DPYMDLMNG_C_M_HIO + 1220);
            R(12) = gm_u32(R(12) + VT_MDL_SET_BODY_ANM);
            VCALL(12, 0x8014F7F0u);
            R(3) = gm_u32(R(30) + YO_MDL);
            FMR(1, 31);
            R(12) = gm_u32(R(3));
            R(12) = gm_u32(R(12) + VT_MDL_SET_FRAME);
            VCALL(12, 0x8014F808u);
            R(0) = 2;
            gm_set_u32(R(30) + YO_EAT_STEP, R(0));
        } else {
            R(3) = gm_u32(R(30) + YO_MDL);
            LFS(2, F_0_DA18);
            R(5) = DPYMDLMNG_C_M_HIO;
            R(12) = gm_u32(R(3));
            R(4) = 100;
            FMR(3, 2);
            LFS(1, DPYMDLMNG_C_M_HIO + 1244);
            R(12) = gm_u32(R(12) + VT_MDL_SET_BODY_ANM);
            VCALL(12, 0x8014F7A0u);
            R(3) = gm_u32(R(30) + YO_MDL);
            FMR(1, 31);
            R(12) = gm_u32(R(3));
            R(12) = gm_u32(R(12) + VT_MDL_SET_FRAME);
            VCALL(12, 0x8014F7B8u);
            R(0) = 3;
            gm_set_u32(R(30) + YO_EAT_STEP, R(0));
        }
    }
    R(3) = R(30);
    R(4) = 191;
    R(5) = 0;
    BL(0x8014F820u, hle_PlayPlayerSound);
}
/* 0x8014F840: (by use) step 3: it stays in the mouth (a fire / ice ball made of it) */
static void yo_executeEat_Keep(GM_CTX) {
    I2_FN(0x8014F840u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + YO_EAT_ACTOR_ID);
    BL(0x8014F860u, hle_search__7fBase_cFUi);
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + YO_MDL);
        R(3) = R(3) + MDL_BODY_ANM;
        BL(0x8014F894u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        LFS(0, F_9);
        FS(0, F(0) - F(1));
        FCTIWZ(0, 0);
        STFD(sp + 8, 0);
        if (CMPS(R(0) = gm_u32(sp + 12), 10) < 0) {
            gm_set_u32(R(31) + YO_A0, R(0));
        }
        R(3) = gm_u32(R(31) + YO_MDL);
        LFS(1, F_9);
        R(3) = R(3) + MDL_BODY_ANM;
        BL(0x8014F8C4u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(31) + YO_A0, R(0));
            R(3) = R(31);
            BL(0x8014F8DCu, hle_fn_8014F590);   /* yo_setEatMouthIn */
        }
        R(3) = gm_u32(R(31) + YO_MDL);
        R(3) = R(3) + MDL_BODY_ANM;
        BL(0x8014F8E8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            if (CMPU(R(0) = gm_u8(R(30) + AC_EAT_BEHAVIOR), 4) != 0) {
                if (CMPU(R(0), 5) == 0) {
                    R(3) = R(30);
                    BL(0x8014F948u, hle_Delete__7fBase_cFv);
                    R(0) = gm_u8(R(31) + AC_PLAYER_NO);
                    R(3) = 0;
                    gm_set_u32(R(31) + YO_EAT_ACTOR_ID, R(3));
                    R(3) = 19;
                    R(0) = (uint32_t)(int8_t)R(0);
                    R(5) = 0;
                    R(0) = R(0) << 4;
                    R(6) = 0;
                    R(4) = R(0) | 0x1u;
                    R(7) = 0;
                    BL(0x8014F974u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                    R(0) = gm_u32(R(3));
                    gm_set_u32(R(31) + YO_EAT_ACTOR_ID, R(0));
                }
            } else {
                R(3) = R(30);
                BL(0x8014F904u, hle_Delete__7fBase_cFv);
                R(0) = gm_u8(R(31) + AC_PLAYER_NO);
                R(3) = 0;
                gm_set_u32(R(31) + YO_EAT_ACTOR_ID, R(3));
                R(3) = 19;
                R(0) = (uint32_t)(int8_t)R(0);
                R(5) = 0;
                R(4) = R(0) << 4;
                R(6) = 0;
                R(7) = 0;
                BL(0x8014F92Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                R(0) = gm_u32(R(3));
                gm_set_u32(R(31) + YO_EAT_ACTOR_ID, R(0));
            }
            R(3) = R(31);
            R(4) = SID_EAT_NONE;
            BL(0x8014F98Cu, hle_fn_8014ED00);   /* yo_changeEatState */
        }
    } else {
        R(0) = 0;
        gm_set_u32(R(31) + YO_EAT_ACTOR_ID, R(0));
        R(3) = R(31);
        R(4) = SID_EAT_NONE;
        BL(0x8014F884u, hle_fn_8014ED00);   /* yo_changeEatState */
    }
}
/* 0x8014F9B0: (by use) step 2 */
static void yo_executeEat_Swallow(GM_CTX) {
    I2_FN(0x8014F9B0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + YO_EAT_ACTOR_ID);
    BL(0x8014F9D0u, hle_search__7fBase_cFUi);
    R(4) = gm_u32(R(30) + YO_MDL);
    NV_R(31, R(3));
    R(3) = R(4) + MDL_BODY_ANM;
    BL(0x8014F9E0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, F_9);
    FS(0, F(0) - F(1));
    FCTIWZ(0, 0);
    STFD(sp + 8, 0);
    if (CMPU(R(0) = gm_u32(sp + 12), 9) <= 0) {
        gm_set_u32(R(30) + YO_A0, R(0));
    }
    R(3) = R(30);
    BL(0x8014FA08u, hle_fn_8014F290);   /* yo_calcHitStop */
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + YO_MDL);
        LFS(1, F_10_DA54);
        R(3) = R(3) + MDL_BODY_ANM;
        BL(0x8014FA20u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u32(R(30) + YO_MDL);
            LFS(1, F_27);
            R(3) = R(3) + MDL_BODY_ANM;
            BL(0x8014FA44u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) == 0) {
                R(3) = gm_u32(R(30) + YO_MDL);
                R(3) = R(3) + MDL_BODY_ANM;
                BL(0x8014FA8Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
                LFS(0, F_28);
                if (F_GE(F(1), F(0))) {
                    R(3) = R(30);
                    R(4) = SID_EAT_NONE;
                    BL(0x8014FAACu, hle_fn_8014ED00);   /* yo_changeEatState */
                }
            } else {
                R(3) = R(30);
                R(4) = R(31);
                BL(0x8014FA58u, hle_fn_80150830);   /* yo_callEatGlupDown */
                R(3) = R(30);
                BL(0x8014FA60u, hle_fn_80150150);   /* yo_releaseEatActor */
                R(3) = R(30);
                R(4) = 189;
                R(5) = 0;
                BL(0x8014FA70u, hle_PlayPlayerSound);
                R(3) = gm_u32(R(30) + YO_MDL);
                R(0) = 0;
                gm_set_u32(R(3) + YMDL_TONGUE_STEP, R(0));
            }
        } else {
            R(3) = R(30);
            BL(0x8014FA30u, hle_fn_8014F590);   /* yo_setEatMouthIn */
        }
    }
}
/* 0x8014FAD0: (by use) step 4's end: the fruit swallowed, the egg */
static void yo_executeEat_FruitEnd(GM_CTX) {
    I2_FN(0x8014FAD0u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + YO_EAT_ACTOR_ID);
    BL(0x8014FAF0u, hle_search__7fBase_cFUi);
    R(4) = gm_u32(R(30) + YO_MDL);
    NV_R(31, R(3));
    LFS(1, F_44);
    R(3) = R(4) + MDL_BODY_ANM;
    BL(0x8014FB04u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        BL(0x8014FB48u, hle_fn_80150650);   /* yo_isLayEgg */
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u32(R(30) + YO_MDL);
            R(3) = R(3) + MDL_BODY_ANM;
            BL(0x8014FB7Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
            LFS(0, F_45);
            if (F_GE(F(1), F(0))) {
                R(3) = R(30);
                R(4) = SID_EAT_NONE;
                BL(0x8014FB9Cu, hle_fn_8014ED00);   /* yo_changeEatState */
            }
        } else {
            R(3) = gm_u32(R(30) + YO_MDL);
            R(3) = R(3) + MDL_BODY_ANM;
            BL(0x8014FB5Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                BL(0x8014FB6Cu, hle_fn_801504D0);   /* yo_setLayEggEnd */
            }
        }
    } else {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x8014FB18u, hle_fn_80150830);   /* yo_callEatGlupDown */
        R(3) = R(30);
        BL(0x8014FB20u, hle_fn_80150150);   /* yo_releaseEatActor */
        R(3) = R(30);
        R(4) = 189;
        R(5) = 0;
        BL(0x8014FB30u, hle_PlayPlayerSound);
        R(3) = gm_u32(R(30) + YO_MDL);
        R(0) = 0;
        gm_set_u32(R(3) + YMDL_TONGUE_STEP, R(0));
    }
}
/* 0x8014FBC0: (by use) step 4 */
static void yo_executeEat_Fruit(GM_CTX) {
    I2_FN(0x8014FBC0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + YO_MDL);
    R(3) = R(4) + MDL_BODY_ANM;
    BL(0x8014FBE0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, F_9);
    FS(0, F(0) - F(1));
    FCTIWZ(0, 0);
    STFD(sp + 8, 0);
    if (CMPU(R(0) = gm_u32(sp + 12), 9) <= 0) {
        gm_set_u32(R(31) + YO_A0, R(0));
    }
    R(3) = R(31);
    BL(0x8014FC08u, hle_fn_8014F290);   /* yo_calcHitStop */
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + YO_MDL);
        LFS(1, F_10_DA54);
        R(3) = R(3) + MDL_BODY_ANM;
        BL(0x8014FC20u, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x8014FC3Cu, hle_fn_8014FAD0);   /* yo_executeEat_FruitEnd */
        } else {
            R(3) = R(31);
            BL(0x8014FC30u, hle_fn_8014F590);   /* yo_setEatMouthIn */
        }
    }
}
/* 0x8014FC50: (by use) step 5: nothing caught */
static void yo_setEat_Miss(GM_CTX) {
    I2_FN(0x8014FC50u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + YO_MDL);
    if (CMPS(R(0) = gm_u32(R(4) + MDL_BODY_ANM_ID), 99) == 0) {
        R(0) = 5;
        gm_set_u32(R(31) + YO_EAT_STEP, R(0));
    } else {
        R(3) = gm_u32(R(3) + YO_MDL);
        LFS(2, F_0_DA18);
        R(5) = DPYMDLMNG_C_M_HIO;
        R(12) = gm_u32(R(3));
        R(4) = 99;
        FMR(3, 2);
        LFS(1, DPYMDLMNG_C_M_HIO + 1232);
        R(12) = gm_u32(R(12) + VT_MDL_SET_BODY_ANM);
        VCALL(12, 0x8014FCA0u);
        R(0) = 5;
        gm_set_u32(R(31) + YO_EAT_STEP, R(0));
    }
}
/* 0x8014FCC0: (by use) step 5 */
static void yo_executeEat_Miss(GM_CTX) {
    I2_FN(0x8014FCC0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + YO_MDL);
    R(3) = R(4) + MDL_BODY_ANM;
    BL(0x8014FCE0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, F_8);
    if (F_LT(F(1), F(0))) {
        R(3) = R(31);
        BL(0x8014FCF4u, hle_fn_80151AC0);   /* yo_setTongueStatus */
    }
    R(3) = gm_u32(R(31) + YO_MDL);
    LFS(1, F_9);
    R(3) = R(3) + MDL_BODY_ANM;
    BL(0x8014FD04u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = 176;
        BL(0x8014FD18u, hle_clearFlag__10daPlBase_cFi);
        R(3) = gm_u32(R(31) + YO_MDL);
        R(0) = 0;
        gm_set_u32(R(3) + YMDL_TONGUE_STEP, R(0));
    }
    R(3) = gm_u32(R(31) + YO_MDL);
    R(3) = R(3) + MDL_BODY_ANM;
    BL(0x8014FD30u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = SID_EAT_NONE;
        BL(0x8014FD48u, hle_fn_8014ED00);   /* yo_changeEatState */
    }
}
/* 0x8014FD60: void daYoshi_c::executeState_Eat() */
static void yo_executeState_Eat(GM_CTX) {
    I2_FN(0x8014FD60u);
    if (CMPS(R(0) = gm_u32(R(3) + YO_RIDER_ID), 0) == 0) {
        R(0) = gm_u8(R(3) + AC_DIRECTION);
        gm_set_u8(R(3) + YO_EAT_DIRECTION, R(0));
    }
    R(0) = gm_u32(R(3) + YO_EAT_STEP);
    R(4) = D_80326738;
    R(0) = R(0) * 12;
    R(12) = R(4) + R(0);
    BL(0x8014FD98u, __ptmf_scall_802DCBFC);
}
/* 0x8014FDB0: void daYoshi_c::initializeState_EatMouth() */
static void yo_initializeState_EatMouth(GM_CTX) {
    I2_FN(0x8014FDB0u);
    R(4) = 180;
    NV_R(31, R(3));
    BL(0x8014FDCCu, hle_setFlag__10daPlBase_cFi);
    R(3) = gm_u8(R(31) + AC_PLAYER_NO);
    R(0) = 0;
    R(4) = gm_u8(R(31) + AC_DIRECTION);
    gm_set_u8(R(31) + YO_EAT_PLAYER_NO, R(3));
    R(3) = gm_u32(R(31) + YO_EAT_ACTOR_ID);
    gm_set_u8(R(31) + YO_EAT_DIRECTION, R(4));
    gm_set_u32(R(31) + YO_A0, R(0));
    BL(0x8014FDECu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + AC_UNIQUE_ID);
        R(4) = R(3);
        gm_set_u32(R(3) + AC_EAT_OWNER_ID, R(0));
        R(3) = R(31);
        BL(0x8014FE08u, hle_fn_801506A0);   /* yo_callEatTongue */
    }
    R(3) = R(31);
    BL(0x8014FE10u, hle_fn_8014F590);   /* yo_setEatMouthIn */
    R(5) = gm_u32(R(31) + YO_MDL);
    R(3) = R(31);
    R(4) = 1;
    R(0) = gm_u32(R(5) + MDL_FLAGS);
    R(0) = R(0) | 0x8u;
    gm_set_u32(R(5) + MDL_FLAGS, R(0));
    BL(0x8014FE2Cu, hle_fn_8014F630);   /* yo_setEat_Catch */
    R(3) = R(31);
    BL(0x8014FE34u, hle_fn_80150650);   /* yo_isLayEgg */
    if (CMPS(R(3), 0) == 0) {
        R(0) = 5;
        gm_set_u32(R(31) + 5448, R(0));
    }
}
/* 0x8014FE60: void daYoshi_c::finalizeState_EatMouth() */
static void yo_finalizeState_EatMouth(GM_CTX) {
    I2_FN(0x8014FE60u);
    R(4) = 180;
    NV_R(31, R(3));
    BL(0x8014FE7Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = gm_u32(R(31) + YO_MDL);
    LFS(1, F_0_DA18);
    R(0) = gm_u32(R(3) + MDL_FLAGS);
    R(0) = R(0) & 0xFFFFFFF7u;
    gm_set_u32(R(3) + MDL_FLAGS, R(0));
    R(3) = gm_u32(R(31) + YO_MDL);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + VT_MDL_RELEASE_BODY_ANM);
    VCALL(12, 0x8014FEA4u);
    R(3) = R(31);
    BL(0x8014FEACu, hle_fn_8014F160);   /* yo_finalizeEat */
    R(0) = 30;
    gm_set_u32(R(31) + YO_MOUTH_DISABLED, R(0));
    R(3) = R(31);
    R(4) = STATUS_B3;
    BL(0x8014FEC0u, hle_clearFlag__10daPlBase_cFi);
}
/* 0x8014FEE0: void daYoshi_c::executeState_EatMouth() */
static void yo_executeState_EatMouth(GM_CTX) {
    if (CMPS(R(0) = gm_u32(R(3) + YO_RIDER_ID), 0) == 0) {
        R(0) = gm_u8(R(3) + AC_DIRECTION);
        gm_set_u8(R(3) + YO_EAT_DIRECTION, R(0));
    }
    hle_fn_8014FAD0(ctx, base);   /* yo_executeEat_FruitEnd */
}
/* 0x8014FF00: void daYoshi_c::initializeState_EatOut() */
static void yo_initializeState_EatOut(GM_CTX) {
    I2_FN(0x8014FF00u);
    LFS(2, F_0_DA18);
    R(5) = DPYMDLMNG_C_M_HIO;
    FMR(3, 2);
    R(4) = 97;
    NV_R(31, R(3));
    R(6) = gm_u32(R(3) + YO_MDL);
    R(0) = gm_u32(R(6) + MDL_FLAGS);
    R(0) = R(0) | 0x10u;
    gm_set_u32(R(6) + MDL_FLAGS, R(0));
    R(3) = gm_u32(R(3) + YO_MDL);
    LFS(1, DPYMDLMNG_C_M_HIO + 1208);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + VT_MDL_SET_BODY_ANM);
    VCALL(12, 0x8014FF50u);
    R(3) = 0;
    R(0) = 30;
    gm_set_u32(R(31) + 5428, R(3));
    gm_set_u32(R(31) + YO_EAT_DISABLED, R(0));
}
/* 0x8014FF80: void daYoshi_c::finalizeState_EatOut() */
static void yo_finalizeState_EatOut(GM_CTX) {
    I2_FN(0x8014FF80u);
    LFS(1, F_0_DA18);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + YO_MDL);
    R(0) = gm_u32(R(4) + MDL_FLAGS);
    R(0) = R(0) & 0xFFFFFFEFu;
    gm_set_u32(R(4) + MDL_FLAGS, R(0));
    R(3) = gm_u32(R(3) + YO_MDL);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + VT_MDL_RELEASE_BODY_ANM);
    VCALL(12, 0x8014FFBCu);
    if (CMPS(R(0) = gm_u32(R(31) + 5428), 0) == 0
        && (R(3) = gm_u32(R(31) + YO_EAT_ACTOR_ID), BL(0x8014FFD0u, hle_search__7fBase_cFUi), CMPS(R(3), 0) != 0)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x8014FFE4u, hle_fn_8014EFB0);   /* yo_cancelEat */
    }
    R(3) = gm_u32(R(31) + YO_EAT_ACTOR_ID);
    BL(0x8014FFECu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(31) + YO_MDL);
        R(0) = 0;
        gm_set_u32(R(3) + YMDL_TONGUE_STEP, R(0));
    }
}
/* 0x80150020: (by use) the sound of spitting (by what is spat) */
static void yo_playSpitSound(GM_CTX) {
    I2_FN(0x80150020u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + YO_EAT_ACTOR_ID);
    BL(0x8015003Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        if (CMPU(R(0) = gm_u16(R(3) + AC_PROF_NAME), 19) != 0) {
            R(3) = R(31);
            R(4) = 192;
            R(5) = 0;
            BL(0x80150074u, hle_PlayPlayerSound);
        } else {
            R(3) = R(31);
            R(4) = 349;
            R(5) = 0;
            BL(0x80150060u, hle_PlayPlayerSound);
        }
    }
}
/* 0x80150090: void daYoshi_c::executeState_EatOut() */
static void yo_executeState_EatOut(GM_CTX) {
    I2_FN(0x80150090u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_TURN_ANGLE);
    VCALL(12, 0x801500B4u);
    R(3) = gm_u32(R(31) + YO_MDL);
    LFS(1, F_8);
    R(3) = R(3) + MDL_BODY_ANM;
    BL(0x801500C4u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0
        && (R(0) = 1,
            gm_set_u32(R(31) + 5428, R(0)),
            R(3) = gm_u32(R(31) + YO_EAT_ACTOR_ID),
            BL(0x801500DCu, hle_search__7fBase_cFUi),
            R(4) = R(3),
            CMPS(R(3), 0) != 0)
        && (R(0) = 4,
            gm_set_u8(R(3) + AC_EAT_STATE, R(0)),
            R(3) = R(31),
            BL(0x801500F8u, hle_fn_801507C0),
            CMPS(R(3), 0) != 0)) {
        R(3) = R(31);
        BL(0x80150108u, hle_fn_80150020);   /* yo_playSpitSound */
        R(3) = R(31);
        BL(0x80150110u, hle_fn_80150150);   /* yo_releaseEatActor */
    }
    R(3) = gm_u32(R(31) + YO_MDL);
    R(3) = R(3) + MDL_BODY_ANM;
    BL(0x8015011Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = SID_EAT_NONE;
        BL(0x80150134u, hle_fn_8014ED00);   /* yo_changeEatState */
    }
}
/* 0x80150150: (by use) bool: the actor in the mouth forgotten */
static void yo_releaseEatActor(GM_CTX) {
    I2_FN(0x80150150u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + YO_EAT_ACTOR_ID);
    BL(0x8015016Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = 0;
        gm_set_u8(R(3) + AC_EAT_STATE, R(0));
        gm_set_u32(R(3) + AC_EAT_OWNER_ID, R(0));
        R(3) = 1;
        R(4) = gm_u32(R(31) + YO_MDL);
        gm_set_u32(R(31) + YO_EAT_ACTOR_ID, R(0));
        gm_set_u32(R(4) + YMDL_TONGUE_STEP, R(0));
    }
}
/* 0x801501B0: (by use) the tongue's nearest hit cleared */
static void yo_clearTongueHit(GM_CTX) {
    LFS(0, F_256);
    R(4) = 0;
    R(0) = 1;
    gm_set_u32(R(3) + YO_TONGUE_HIT_CC, R(4));
    STFS(R(3) + YO_TONGUE_HIT_DIST, 0);
    gm_set_u32(R(3) + YO_TONGUE_HIT_KIND, R(0));
}
/* 0x801501D0: (by use) bool: the tongue's collider touched another's: the nearest is kept */
static void yo_setTongueHit(GM_CTX) {
    I2_FN(0x801501D0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + YO_EAT_ACTOR_ID);
    BL(0x801501F8u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(29) + YO_EAT_STATE_MGR);
        R(3) = R(29) + YO_EAT_STATE_MGR;
        R(12) = gm_u32(R(12) + VT_SM_GET_STATE_ID);
        VCALL(12, 0x8015021Cu);
        R(12) = gm_u32(R(3));
        R(4) = SID_EAT_NONE;
        R(12) = gm_u32(R(12) + 16);
        VCALL(12, 0x80150234u);
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(31) = gm_u32(R(30) + CC_OWNER), 0) != 0) {
                if (CMPS(R(0) = gm_u8(R(31) + AC_EAT_STATE), 0) == 0) {
                    R(3) = R(30);
                    BL(0x80150274u, hle_fn_8008C570);
                    LFS(2, R(29) + AC_POS_X);
                    LFS(0, R(29) + YO_TONGUE_HIT_DIST);
                    FS(1, F(2) - F(1));
                    FABS(1, 1);
                    FRSP(1, 1);
                    if (!F_GT(F(0), F(1))) {
                        R(3) = 0;
                    } else {
                        gm_set_u32(R(29) + YO_TONGUE_HIT_CC, R(30));
                        STFS(R(29) + YO_TONGUE_HIT_DIST, 1);
                        if (CMPS(R(0) = gm_u8(R(31) + AC_EAT_BEHAVIOR), 0) == 0) {
                            R(0) = 0;
                            gm_set_u32(R(29) + YO_TONGUE_HIT_KIND, R(0));
                        } else {
                            R(0) = 1;
                            gm_set_u32(R(29) + YO_TONGUE_HIT_KIND, R(0));
                        }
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
    } else {
        R(3) = 0;
    }
}
/* 0x801502E0: (by use) what the tongue touched this frame is caught, or stops it */
static void yo_calcTongueHit(GM_CTX) {
    I2_FN(0x801502E0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + YO_TONGUE_HIT_CC), 0) != 0) {
        NV_R(31, gm_u32(R(3) + YO_MDL));
        R(3) = R(0);
        BL(0x80150320u, hle_fn_8008C570);
        R(0) = gm_u32(R(30) + YO_TONGUE_HIT_KIND);
        FMR(30, 1);
        if (CMPS(R(0), 1) != 0) {
            R(3) = R(30);
            BL(0x80150358u, hle_fn_8014FC50);   /* yo_setEat_Miss */
            LFS(0, R(30) + AC_POS_X);
            if (!F_LT(F(30), F(0))) {
                R(3) = gm_u32(R(30) + YO_TONGUE_HIT_CC);
                BL(0x8015037Cu, hle_fn_8008C550);
                FMR(31, 1);
            } else {
                R(3) = gm_u32(R(30) + YO_TONGUE_HIT_CC);
                BL(0x8015036Cu, hle_fn_8008C530);
                FMR(31, 1);
            }
            LFS(30, R(30) + AC_POS_Z);
            R(3) = R(30) + AC_CC;
            BL(0x8015038Cu, hle_fn_8008C510);
            STFS(sp + 8, 31);
            R(3) = R(30);
            R(4) = sp + 8;
            STFS(sp + 12, 1);
            STFS(sp + 16, 30);
            BL(0x801503A4u, hle_fn_80152880);   /* yo_setTongueHitEffect */
            FMR(1, 31);
            R(3) = R(31);
            BL(0x801503B0u, hle_fn_800FFDB0);
        } else {
            R(4) = gm_u32(R(30) + YO_TONGUE_HIT_CC);
            R(3) = R(30);
            R(4) = gm_u32(R(4) + 4);
            BL(0x80150340u, hle_fn_8014ED90);   /* yo_setEatActor */
            FMR(1, 30);
            R(3) = R(31);
            BL(0x8015034Cu, hle_fn_800FFDB0);
        }
        R(3) = R(30);
        BL(0x801503B8u, hle_fn_801501B0);   /* yo_clearTongueHit */
    }
}
/* 0x801503E0: (by use) bool: an actor taken into the mouth without the tongue */
static void yo_setEatMouthDirect(GM_CTX) {
    I2_FN(0x801503E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + YO_MOUTH_DISABLED), 0) == 0) {
        R(3) = gm_u32(R(3) + YO_EAT_ACTOR_ID);
        BL(0x80150418u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(30) + YO_EAT_STATE_MGR);
            R(3) = R(30) + YO_EAT_STATE_MGR;
            R(12) = gm_u32(R(12) + VT_SM_GET_STATE_ID);
            VCALL(12, 0x8015043Cu);
            R(12) = gm_u32(R(3));
            R(4) = SID_EAT_NONE;
            R(12) = gm_u32(R(12) + 16);
            VCALL(12, 0x80150454u);
            if (CMPS(R(3), 0) != 0) {
                if (CMPS(R(31), 0) != 0) {
                    if (CMPS(R(0) = gm_u8(R(31) + AC_EAT_STATE), 0) == 0) {
                        if (CMPS(R(0) = gm_u8(R(31) + AC_EAT_BEHAVIOR), 0) == 0) {
                            R(3) = 0;
                        } else {
                            R(0) = gm_u32(R(31) + AC_UNIQUE_ID);
                            gm_set_u32(R(30) + YO_EAT_ACTOR_ID, R(0));
                            R(3) = R(30);
                            R(4) = SID_EAT_MOUTH;
                            BL(0x801504ACu, hle_fn_8014ED00);   /* yo_changeEatState */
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
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x801504D0: (by use) the egg laid, EatNone */
static void yo_setLayEggEnd(GM_CTX) {
    I2_FN(0x801504D0u);
    NV_R(31, R(3));
    BL(0x801504E8u, hle_fn_80150540);   /* yo_layEgg */
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = SID_EAT_NONE;
        BL(0x80150500u, hle_fn_8014ED00);   /* yo_changeEatState */
        R(3) = R(31);
        R(4) = STATUS_B3;
        BL(0x8015050Cu, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(31);
        R(4) = STATUS_DISABLE_STATE_CHANGE;
        BL(0x80150518u, hle_clearFlag__10daPlBase_cFi);
        R(3) = R(31);
        R(4) = 199;
        BL(0x80150524u, hle_setFlag__10daPlBase_cFi);
    }
}
/* 0x80150540: (by use) bool: an egg at five fruits */
static void yo_layEgg(GM_CTX) {
    I2_FN(0x80150540u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80150558u, hle_fn_80150650);   /* yo_isLayEgg */
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(31) + YO_MDL);
        R(4) = sp + 72;
        R(5) = 8;
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + VT_MDL_GET_JOINT_MTX);
        VCALL(12, 0x8015057Cu);
        LFS(2, F_0_DA18);
        R(3) = sp + 24;
        LFS(1, F_NEG_10);
        FMR(3, 2);
        BL(0x80150590u, PSMTXTrans_801C0BD0);
        R(3) = sp + 72;
        R(4) = sp + 24;
        R(5) = R(3);
        BL(0x801505A0u, hle_PSMTXConcat);
        R(3) = sp + 72;
        R(4) = sp + 8;
        BL(0x801505ACu, hle_fn_8016F130);
        if (CMPS(R(0) = gm_u32(R(31) + YO_FRUIT_COUNT), 5) >= 0) {
            R(3) = gm_u32(R(31) + AC_PARAM);
            R(4) = sp + 8;
            R(6) = gm_u8(R(31) + AC_DIRECTION);
            R(0) = gm_u8(R(31) + AC_PLAYER_NO);
            R(5) = R(3) & 0xFu;
            R(3) = gm_u32(DENEMYMNG_C_M_INSTANCE);
            R(6) = R(6) ^ 0x1u;
            R(7) = (uint32_t)(int8_t)R(0);
            BL(0x801505DCu, hle_fn_800A7540);
            R(0) = 0;
            gm_set_u32(R(31) + YO_FRUIT_COUNT, R(0));
            R(3) = 1;
            return;
        }
        if (CMPS(R(8) = gm_u32(R(31) + YO_5480), 0) > 0) {
            R(3) = gm_u32(R(31) + AC_PARAM);
            R(4) = sp + 8;
            R(6) = gm_u8(R(31) + AC_DIRECTION);
            R(0) = gm_u8(R(31) + AC_PLAYER_NO);
            R(5) = R(3) & 0xFu;
            R(3) = gm_u32(DENEMYMNG_C_M_INSTANCE);
            R(6) = R(6) ^ 0x1u;
            R(7) = (uint32_t)(int8_t)R(0);
            BL(0x8015061Cu, hle_fn_800A7550);
            R(0) = 0;
            gm_set_u32(R(31) + YO_5480, R(0));
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}
/* 0x80150650: (by use) bool: five fruits (or 5480 > 0) */
static void yo_isLayEgg(GM_CTX) {
    if (CMPS(R(0) = gm_u32(R(3) + YO_FRUIT_COUNT), 5) < 0) {
        R(3) = gm_u32(R(3) + YO_5480);
        R(0) = 0u - R(3);
        R(0) = R(0) & ~R(3);
        R(3) = R(0) >> 31;
    } else {
        R(3) = 1;
    }
}
/* 0x80150680: (by use) one more fruit, 5 at most */
static void yo_addFruit(GM_CTX) {
    R(4) = gm_u32(R(3) + YO_FRUIT_COUNT);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + YO_FRUIT_COUNT, R(0));
    if (CMPS(R(0), 5) > 0) {
        R(0) = 5;
        gm_set_u32(R(3) + YO_FRUIT_COUNT, R(0));
    }
}
/* 0x801506A0: (by use) the actor's setEatTongue */
static void yo_callEatTongue(GM_CTX) {
    I2_FN(0x801506A0u);
    NV_R(31, R(3));
    if (CMPS(R(4), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + YO_EAT_CALL, R(0));
        R(3) = R(4);
        R(4) = R(31);
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_SET_EAT_TONGUE);
        VCALL(12, 0x801506DCu);
        R(0) = 0;
        gm_set_u32(R(31) + YO_EAT_CALL, R(0));
    }
}
/* 0x80150700: (by use) the actor's setEatTongueOff */
static void yo_callEatTongueOff(GM_CTX) {
    I2_FN(0x80150700u);
    NV_R(31, R(3));
    if (CMPS(R(4), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + YO_EAT_CALL, R(0));
        R(3) = R(4);
        R(4) = R(31);
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_SET_EAT_TONGUE_OFF);
        VCALL(12, 0x8015073Cu);
        R(0) = 0;
        gm_set_u32(R(31) + YO_EAT_CALL, R(0));
    }
}
/* 0x80150760: (by use) the actor's setEatMouth */
static void yo_callEatMouth(GM_CTX) {
    I2_FN(0x80150760u);
    NV_R(31, R(3));
    if (CMPS(R(4), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + YO_EAT_CALL, R(0));
        R(3) = R(4);
        R(4) = R(31);
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_SET_EAT_MOUTH);
        VCALL(12, 0x8015079Cu);
        R(0) = 0;
        gm_set_u32(R(31) + YO_EAT_CALL, R(0));
    }
}
/* 0x801507C0: (by use) bool: the actor's setEatSpitOut */
static void yo_callEatSpitOut(GM_CTX) {
    I2_FN(0x801507C0u);
    R(5) = 0;
    NV_R(31, R(3));
    if (CMPS(R(4), 0) == 0) {
        R(0) = 0u - R(5);
        R(0) = R(0) | R(5);
        R(3) = R(0) >> 31;
    } else {
        R(0) = 1;
        gm_set_u32(R(3) + YO_EAT_CALL, R(0));
        R(3) = R(4);
        R(4) = R(31);
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_SET_EAT_SPIT_OUT);
        VCALL(12, 0x80150800u);
        R(0) = 0;
        gm_set_u32(R(31) + YO_EAT_CALL, R(0));
        R(5) = R(3);
        R(0) = 0u - R(5);
        R(0) = R(0) | R(5);
        R(3) = R(0) >> 31;
    }
}
/* 0x80150830: (by use) bool: the actor's setEatGlupDown */
static void yo_callEatGlupDown(GM_CTX) {
    I2_FN(0x80150830u);
    R(5) = 0;
    NV_R(31, R(3));
    if (CMPS(R(4), 0) == 0) {
        R(0) = 0u - R(5);
        R(0) = R(0) | R(5);
        R(3) = R(0) >> 31;
    } else {
        R(0) = 1;
        gm_set_u32(R(3) + YO_EAT_CALL, R(0));
        R(3) = R(4);
        R(4) = R(31);
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_SET_EAT_GLUP_DOWN);
        VCALL(12, 0x80150870u);
        R(0) = 0;
        gm_set_u32(R(31) + YO_EAT_CALL, R(0));
        R(5) = R(3);
        R(0) = 0u - R(5);
        R(0) = R(0) | R(5);
        R(3) = R(0) >> 31;
    }
}
/* 0x801508A0: daYoshi_c::executeMain() */
static void yo_executeMain(GM_CTX) {
    I2_FN(0x801508A0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_IS_CHANGE);
    VCALL(12, 0x801508C4u);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        R(4) = STATUS_NO_ANIM;
        BL(0x801508D8u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31) + YO_MDL_MNG;
            BL(0x801508E8u, hle_play__11dPyMdlMng_cFv);
        }
        R(3) = R(31);
        BL(0x801508F0u, hle_fn_8004D5C0);   /* daPlBase_c::setFootSound */
        R(0) = gm_u8(R(31) + AC_DIRECTION);
        R(3) = R(31);
        gm_set_u8(R(31) + 4148, R(0));
        R(4) = STATUS_96;
        BL(0x80150904u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0
            && (R(3) = R(31), R(4) = STATUS_97, BL(0x80150918u, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) == 0)
            && (R(3) = R(31) + PL_KEY, R(4) = sp + 8, BL(0x8015092Cu, hle_fn_8005E7A0), CMPS(R(3), 0) != 0)) {
            R(0) = gm_u32(sp + 8);
            gm_set_u8(R(31) + AC_DIRECTION, R(0));
        }
        R(3) = R(31);
        BL(0x80150944u, hle_fn_8004E360);   /* daPlBase_c::executeDemoState */
        if (CMPS(R(3), 0) == 0
            && (R(3) = gm_u8(D_80429CF8), R(0) = gm_u8(R(31) + AC_EXEC_STOP_MASK), CMPS(R(0) = R(3) & R(0), 0) == 0)) {
            R(3) = R(31);
            BL(0x80150964u, hle_fn_80057D70);
            R(3) = R(31);
            BL(0x8015096Cu, hle_fn_80056D50);   /* daPlBase_c::calcTimerProc */
            if (CMPS(R(3) = gm_u32(R(31) + YO_EAT_DISABLED), 0) != 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(31) + YO_EAT_DISABLED, R(0));
            }
            if (CMPS(R(3) = gm_u32(R(31) + YO_MOUTH_DISABLED), 0) != 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(31) + YO_MOUTH_DISABLED, R(0));
            }
            R(3) = R(31);
            BL(0x8015099Cu, hle_fn_80150AB0);   /* yo_checkQuakeEat */
            R(3) = R(31);
            BL(0x801509A4u, hle_fn_8014ECE0);   /* yo_initializeEatState */
            R(3) = R(31);
            R(4) = STATUS_B3;
            BL(0x801509B0u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                BL(0x801509C0u, hle_fn_80047440);
                R(3) = R(31);
                BL(0x801509C8u, hle_fn_80056E40);
            }
            R(3) = R(31);
            BL(0x801509D0u, hle_fn_80151D00);   /* yo_setBodyCc */
            R(12) = gm_u32(R(31) + AC_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + VT_IS_STAR);
            VCALL(12, 0x801509E4u);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31);
                BL(0x801509F4u, hle_fn_80053740);   /* daPlBase_c::setCcAtStar */
            }
            R(3) = R(31);
            BL(0x801509FCu, hle_fn_80151630);   /* yo_setBgPointData */
            R(3) = R(31);
            R(4) = 1;
            BL(0x80150A08u, hle_fn_800543E0);   /* daPlBase_c::bgCheck */
            R(3) = R(31);
            BL(0x80150A10u, hle_fn_80055EF0);   /* daPlBase_c::checkDispOver */
            if (CMPS(R(0) = gm_u32(R(31) + YO_RIDER_ID), 0) == 0) {
                LFS(1, R(31) + AC_VISIBLE_AREA_OFFSET_Y);
                LFS(0, R(31) + AC_POS_Y);
                R(3) = gm_u32(DBG_C_M_BG_P);
                FS(0, F(0) + F(1));
                LFS(1, R(31) + AC_VISIBLE_AREA_SIZE_Y);
                R(3) = R(3) + 0x90000u;
                LFS(2, R(3) - 400);
                FS(0, F(0) + F(1));
                if (F_LT(F(0), F(2))) {
                    R(3) = R(31);
                    BL(0x80150A4Cu, hle_Delete__7fBase_cFv);
                    return;
                }
            }
            R(3) = R(31);
            R(4) = STATUS_77;
            BL(0x80150A5Cu, hle_setFlag__10daPlBase_cFi);
            if (CMPS(R(0) = gm_u32(R(31) + YO_RIDER_ID), 0) != 0
                && CMPS(R(0) = gm_u8(R(31) + 3773), 0) != 0
                && (R(3) = R(31), BL(0x80150A7Cu, hle_getPlayerRideOn__9daYoshi_cCFv), CMPS(R(3), 0) != 0)) {
                R(4) = 6;
                R(3) = R(3) + PL_KEY;
                BL(0x80150A90u, hle_setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags);
            }
        }
    }
}
/* 0x80150AB0: (by use) with a rider: the big quake's damage, the small one's hop, else the tongue */
static void yo_checkQuakeEat(GM_CTX) {
    I2_FN(0x80150AB0u);
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + YO_RIDER_ID), 0) != 0) {
        R(4) = STATUS_QUAKE_BIG;
        BL(0x80150AD8u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            R(4) = STATUS_QUAKE_SMALL;
            BL(0x80150B18u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                BL(0x80150B5Cu, hle_fn_8014EE10);   /* yo_checkEatStart */
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            } else {
                R(3) = R(31);
                R(4) = STATUS_QUAKE_SMALL;
                BL(0x80150B2Cu, hle_clearFlag__10daPlBase_cFi);
                R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
                if (CMPS(R(0) = R(0) & 0x1u, 0) != 0) {
                    R(12) = gm_u32(R(31) + AC_VTABLE);
                    R(3) = R(31);
                    LFS(1, F_4_DA70);
                    R(12) = gm_u32(R(12) + VT_SET_WAIT_JUMP);
                    VCALL(12, 0x80150B50u);
                }
            }
        } else {
            R(3) = R(31);
            R(4) = STATUS_QUAKE_BIG;
            BL(0x80150AECu, hle_clearFlag__10daPlBase_cFi);
            R(12) = gm_u32(R(31) + AC_VTABLE);
            R(3) = R(31);
            R(4) = 0;
            R(5) = 4;
            R(12) = gm_u32(R(12) + VT_SET_DAMAGE);
            VCALL(12, 0x80150B08u);
        }
    }
}
/* 0x80150B80: daYoshi_c::executeLastPlayer() */
static void yo_executeLastPlayer(GM_CTX) {
    I2_FN(0x80150B80u);
    const gptr sp = gm_frame_sp;
    R(4) = STATUS_CAN_EXECUTE;
    NV_R(31, R(3));
    BL(0x80150B9Cu, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80150BACu, hle_fn_80054280);
        LFS(0, R(31) + AC_POS_Z);
        R(3) = R(31) + YO_MDL_MNG;
        LFS(1, R(31) + AC_POS_Y);
        R(4) = sp + 28;
        LFS(2, R(31) + AC_POS_X);
        R(5) = sp + 8;
        STFS(sp + 28, 2);
        R(6) = sp + 16;
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        LFS(0, R(31) + AC_SCALE_Z);
        LFS(1, R(31) + AC_SCALE_Y);
        LFS(2, R(31) + AC_SCALE);
        STFS(sp + 16, 2);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        R(0) = (uint32_t)(int32_t)gm_s16(R(31) + AC_ANGLE_X);
        gm_set_u16(sp + 8, R(0));
        R(0) = (uint32_t)(int32_t)gm_s16(R(31) + AC_ANGLE_ANGLE);
        gm_set_u16(sp + 10, R(0));
        R(0) = (uint32_t)(int32_t)gm_s16(R(31) + AC_ANGLE_Z);
        gm_set_u16(sp + 12, R(0));
        BL(0x80150C08u, hle_calc__11dPyMdlMng_cF7mVec3_c7mAng3_c7mVec3_c);
        R(3) = R(31);
        R(4) = 123;
        BL(0x80150C14u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            R(4) = 123;
            BL(0x80150C28u, hle_clearFlag__10daPlBase_cFi);
            R(3) = R(31);
            BL(0x80150C30u, hle_fn_80151AD0);   /* yo_setTongueCc */
            R(3) = R(31);
            BL(0x80150C38u, hle_fn_801501B0);   /* yo_clearTongueHit */
        }
        R(3) = R(31);
        R(4) = 124;
        BL(0x80150C44u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            R(4) = 124;
            BL(0x80150C58u, hle_clearFlag__10daPlBase_cFi);
            R(3) = R(31);
            BL(0x80150C60u, hle_fn_80151C30);   /* yo_setMouthCc */
        }
        R(3) = R(31);
        R(4) = STATUS_77;
        BL(0x80150C6Cu, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x80150C7Cu, hle_fn_800537B0);   /* daPlBase_c::entryCollision */
            R(3) = R(31);
            R(4) = STATUS_77;
            BL(0x80150C88u, hle_clearFlag__10daPlBase_cFi);
            R(3) = R(31);
            R(4) = STATUS_78;
            BL(0x80150C94u, hle_clearFlag__10daPlBase_cFi);
        }
        R(3) = gm_u32(R(31) + YO_EAT_ACTOR_ID);
        BL(0x80150C9Cu, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + AC_VTABLE);
            R(4) = R(31);
            R(12) = gm_u32(R(12) + VT_EAT_MOVE);
            VCALL(12, 0x80150CB8u);
        }
    }
}
/* 0x80150CD0: daYoshi_c::executeLastAll() */
static void yo_executeLastAll(GM_CTX) {
    I2_FN(0x80150CD0u);
    R(4) = STATUS_CAN_EXECUTE;
    NV_R(31, R(3));
    BL(0x80150CECu, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80150CFCu, hle_fn_801502E0);   /* yo_calcTongueHit */
        R(3) = R(31);
        BL(0x80150D04u, hle_fn_800583A0);   /* daPlBase_c::calcHeadAttentionAngle */
        R(3) = R(31) + YO_MDL_MNG;
        BL(0x80150D0Cu, hle_calc2__11dPyMdlMng_cFv);
        R(3) = R(31);
        R(4) = 198;
        BL(0x80150D18u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            R(4) = 198;
            BL(0x80150D2Cu, hle_clearFlag__10daPlBase_cFi);
            R(3) = R(31);
            BL(0x80150D34u, hle_continueFromMpPauseFix1);
            R(0) = gm_u8(R(31) + AC_PLAYER_NO);
            R(3) = 1;
            R(4) = gm_u32(DAPYMNG_C_MSTOPTIMERINFO);
            R(0) = (uint32_t)(int8_t)R(0);
            SLW(0, 3, 0);
            R(0) = R(4) | R(0);
            gm_set_u32(DAPYMNG_C_MSTOPTIMERINFO, R(0));
        }
        R(3) = R(31);
        R(4) = 199;
        BL(0x80150D5Cu, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            R(4) = 199;
            BL(0x80150D70u, hle_clearFlag__10daPlBase_cFi);
            R(3) = R(31);
            BL(0x80150D78u, hle_fn_8004E100);
            R(0) = gm_u8(R(31) + AC_PLAYER_NO);
            R(3) = 1;
            R(4) = gm_u32(DAPYMNG_C_MSTOPTIMERINFO);
            R(0) = (uint32_t)(int8_t)R(0);
            SLW(0, 3, 0);
            R(0) = R(4) & ~R(0);
            gm_set_u32(DAPYMNG_C_MSTOPTIMERINFO, R(0));
        }
    }
}
/* 0x80150DB0: daYoshi_c::draw() */
static void yo_draw(GM_CTX) {
    I2_FN(0x80150DB0u);
    R(3) = R(3) + YO_MDL_MNG;
    BL(0x80150DC4u, hle_draw__11dPyMdlMng_cFv);
    R(3) = 1;
}
/* 0x80150DE0: daYoshi_c::getPlrNo() */
static void yo_getPlrNo(GM_CTX) {
    if (CMPS(R(0) = gm_u32(R(3) + YO_EAT_CALL), 1) != 0
        || (R(0) = gm_u8(R(3) + YO_EAT_PLAYER_NO), CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) == 0)) {
        R(3) = R(3) + AC_PLAYER_NO;
    } else {
        R(3) = R(3) + YO_EAT_PLAYER_NO;
    }
}
/* 0x80150E10: void daYoshi_c::setZPosition(): the rider's depth, or the layer's */
static void yo_setZPosition(GM_CTX) {
    I2_FN(0x80150E10u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + YO_RIDER_ID), 0) == 0) {
        if (CMPU(R(0) = gm_u8(R(3) + PL_AMI_LAYER), 1) != 0 || CMPS(R(0) = gm_u8(R(3) + AC_LAYER), 0) != 0) {
            R(4) = gm_u8(R(3) + PL_PLAYER_LAYER);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 8, R(0));
            R(0) = R(4) << 5;
            LFD(2, D_I2F_DAD8);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(0));
            LFS(0, F_NEG_2900);
            LFD(1, sp + 8);
            FS(1, F(1) - F(2));
            FS(0, F(0) - F(1));
            STFS(R(3) + AC_POS_Z, 0);
        } else {
            R(4) = gm_u8(R(3) + PL_PLAYER_LAYER);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 8, R(0));
            R(0) = R(4) << 5;
            LFD(2, D_I2F_DAD8);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(0));
            LFS(0, F_700);
            LFD(1, sp + 8);
            FS(1, F(1) - F(2));
            FS(0, F(0) - F(1));
            STFS(R(3) + AC_POS_Z, 0);
        }
    } else {
        BL(0x80150E34u, hle_getPlayerRideOn__9daYoshi_cCFv);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(3) + AC_POS_Z);
            STFS(R(31) + AC_POS_Z, 0);
        }
    }
}
/* 0x80150EE0: void daYoshi_c::setZPosition(float): the rider's set, then its own */
static void yo_setZPosition_f(GM_CTX) {
    I2_FN(0x80150EE0u);
    FMR(31, 1);
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + YO_RIDER_ID), 0) != 0
        && (BL(0x80150F0Cu, hle_getPlayerRideOn__9daYoshi_cCFv), CMPS(R(3), 0) != 0)) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        FMR(1, 31);
        R(12) = gm_u32(R(12) + VT_SET_Z_POSITION_1064);
        VCALL(12, 0x80150F28u);
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + VT_SET_Z_POSITION_1060);
        VCALL(12, 0x80150F3Cu);
    }
}
/* 0x80150F60: daYoshi_c::setZPositionDirect() */
static void yo_setZPositionDirect(GM_CTX) {
    I2_FN(0x80150F60u);
    FMR(31, 1);
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + YO_RIDER_ID), 0) != 0
        && (BL(0x80150F8Cu, hle_getPlayerRideOn__9daYoshi_cCFv), CMPS(R(3), 0) != 0)) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        FMR(1, 31);
        R(12) = gm_u32(R(12) + VT_SET_Z_POSITION_DIRECT);
        VCALL(12, 0x80150FA8u);
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + VT_SET_Z_POSITION_1060);
        VCALL(12, 0x80150FBCu);
    }
}
/* 0x80150FE0: daYoshi_c::offZPosSetNone() */
static void yo_offZPosSetNone(GM_CTX) {
    I2_FN(0x80150FE0u);
    if (CMPS(R(0) = gm_u32(R(3) + YO_RIDER_ID), 0) != 0
        && (BL(0x80150FFCu, hle_getPlayerRideOn__9daYoshi_cCFv), CMPS(R(3), 0) != 0)) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_OFF_Z_POS_SET_NONE);
        VCALL(12, 0x80151014u);
    }
}
/* 0x80151030: daYoshi_c::setJump() */
static void yo_setJump(GM_CTX) {
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_SET_JUMP_1024);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80151040: daYoshi_c::_setJump() */
static void yo__setJump(GM_CTX) {
    I2_FN(0x80151040u); R11_AT(48);
    const gptr sp = gm_frame_sp;
    FMR(30, 1);
    FMR(31, 2);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(31, D_80376AB8);
    BL(0x80151088u, hle_fn_8004DD00);
    if (CMPS(R(3), 0) != 0
        || (R(3) = R(26),
            R(4) = STATUS_OUT_OF_PLAY,
            BL(0x8015109Cu, hle_testFlag__10daPlBase_cFi),
            CMPS(R(3), 0) != 0)) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(26) + AC_VTABLE);
        R(3) = R(26);
        R(4) = 0;
        R(12) = gm_u32(R(12) + VT_CLEAR_JUMP_ACTION_INFO);
        VCALL(12, 0x801510C4u);
        LFS(0, F_0_DA18);
        NV_R(30, 0);
        STFS(R(26) + AC_SPEED_F, 31);
        if (F_LE(F(30), F(0))) {
            R(3) = R(26);
            R(4) = STATUS_80;
            BL(0x801510E8u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) == 0) {
                R(0) = gm_u32(R(26) + PL_NOW_BG_CROSS1);
                if (CMPS(R(0) = R(0) & 0x1u, 0) != 0) {
                    NV_R(30, 0);
                }
            } else {
                R(0) = gm_u32(R(26) + PL_OLD_BG_CROSS1);
                if (CMPS(R(0) = R(0) & 0x1u, 0) != 0) {
                    NV_R(30, 1);
                }
            }
        }
        if (CMPS(R(30), 0) == 0) {
            R(3) = R(26);
            NV_R(30, 0);
            R(4) = STATUS_SIT_JUMP;
            BL(0x8015112Cu, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                NV_R(30, 1);
            }
            LFS(0, F_0_DA18);
            if (!F_EQ(F(0), F(30))) {
                R(0) = 1;
                R(3) = D_803089B0;
                gm_set_u32(sp + 8, R(3));
                R(3) = R(26);
                R(4) = SID_JUMP;
                STFS(sp + 12, 30);
                R(5) = sp + 8;
                gm_set_u32(sp + 16, R(29));
                gm_set_u32(sp + 20, R(0));
                R(12) = gm_u32(R(26) + AC_VTABLE);
                R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
                VCALL(12, 0x8015119Cu);
            } else {
                R(12) = gm_u32(R(26) + AC_VTABLE);
                R(3) = R(26);
                R(4) = SID_FALL;
                R(5) = 0;
                R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
                VCALL(12, 0x80151160u);
            }
            R(3) = R(26);
            R(4) = STATUS_AB;
            BL(0x801511A8u, hle_setFlag__10daPlBase_cFi);
            R(3) = R(26);
            R(4) = STATUS_88;
            BL(0x801511B4u, hle_setFlag__10daPlBase_cFi);
            if (CMPS(R(30), 0) != 0) {
                R(12) = gm_u32(R(26) + AC_VTABLE);
                R(3) = R(26);
                R(4) = SID_SIT_JUMP;
                R(5) = 1;
                R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
                VCALL(12, 0x801511D8u);
            }
        }
        R(3) = R(26);
        R(4) = STATUS_A7;
        BL(0x801511E4u, hle_clearFlag__10daPlBase_cFi);
        R(0) = gm_u32(R(26) + PL_NOW_BG_CROSS1);
        R(0) = R(0) & 0xFFFFFFFEu;
        gm_set_u32(R(26) + PL_NOW_BG_CROSS1, R(0));
        if (CMPS(R(27), 0) == 0) {
            R(3) = R(26) + PL_KEY;
            R(4) = 1;
            BL(0x80151204u, hle_setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags);
            R(3) = R(26);
            R(4) = STATUS_A7;
            BL(0x80151210u, hle_setFlag__10daPlBase_cFi);
        }
        if (CMPS(R(28), 1) != 0) {
            if (CMPS(R(28), 2) == 0) {
                R(3) = R(26) + PL_KEY;
                R(4) = 4;
                BL(0x8015123Cu, hle_setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags);
            }
        } else {
            R(3) = R(26) + PL_KEY;
            R(4) = 3;
            BL(0x80151224u, hle_setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags);
        }
        R(3) = 1;
    }
}
/* 0x80151270: daYoshi_c::isNoDamage() */
static void yo_isNoDamage(GM_CTX) {
    I2_FN(0x80151270u);
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + YO_RIDER_ID), 0) == 0
        || (BL(0x80151294u, hle_fn_8004DD00), CMPS(R(3), 0) != 0)
        || (R(3) = R(31), R(4) = 4, BL(0x801512A8u, hle_fn_8004DB40), CMPS(R(3), 0) != 0)
        || (R(3) = R(31),
            R(4) = STATUS_DISPLAY_OUT_DEAD,
            BL(0x801512BCu, hle_testFlag__10daPlBase_cFi),
            CMPS(R(3), 0) != 0)
        || (R(3) = R(31), R(4) = STATUS_84, BL(0x801512D0u, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) != 0)) {
        R(3) = 1;
    } else {
        R(3) = R(31);
        BL(0x801512E8u, hle_getPlayerRideOn__9daYoshi_cCFv);
        if (CMPS(R(3), 0) == 0
            || (R(4) = gm_u32(R(3) + PL_DAMAGE_INVULN_TIMER),
                R(0) = gm_u32(R(3) + PL_POWERUP_CHANGE_INVULN_TIMER),
                CMPS(R(0) = R(4) | R(0), 0) == 0)) {
            R(3) = 0;
        } else {
            R(3) = 1;
        }
    }
}
/* 0x80151320: daYoshi_c::setDamage() */
static void yo_setDamage(GM_CTX) {
    I2_FN(0x80151320u);
    NV_R(31, R(3));
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(12) = gm_u32(R(3) + AC_VTABLE);
    R(12) = gm_u32(R(12) + VT_IS_NO_DAMAGE);
    VCALL(12, 0x80151354u);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        NV_R(31, gm_u8(R(31) + AC_PLAYER_NO));
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(4) = R(29);
        R(5) = R(30);
        NV_R(31, (uint32_t)(int8_t)R(31));
        R(12) = gm_u32(R(12) + VT_SET_DAMAGE2);
        VCALL(12, 0x80151388u);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(DQUAKE_C_M_INSTANCE);
            R(4) = R(31);
            R(5) = 4;
            R(6) = 0;
            R(7) = 0;
            BL(0x801513A8u, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
        }
        R(3) = 0;
    } else {
        R(3) = 0;
    }
}
/* 0x801513D0: daYoshi_c::setForcedDamage() */
static void yo_setForcedDamage(GM_CTX) {
    I2_FN(0x801513D0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x801513F8u, hle_fn_8004DD00);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(29) + AC_VTABLE);
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        R(12) = gm_u32(R(12) + VT_SET_DAMAGE2);
        VCALL(12, 0x80151424u);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(29) + AC_PLAYER_NO);
            R(5) = 4;
            R(3) = gm_u32(DQUAKE_C_M_INSTANCE);
            R(6) = 0;
            R(4) = (uint32_t)(int8_t)R(0);
            R(7) = 0;
            BL(0x80151448u, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
        }
        R(3) = 0;
    } else {
        R(3) = 0;
    }
}
/* 0x80151470: daYoshi_c::setDamage2() */
static void yo_setDamage2(GM_CTX) {
    I2_FN(0x80151470u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(4) = STATUS_OUT_OF_PLAY;
    NV_R(28, R(3));
    BL(0x801514A0u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0
        || (R(3) = R(28), R(4) = STATUS_STUNNED, BL(0x801514B4u, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) != 0)) {
        R(3) = 0;
    } else {
        if (CMPS(R(0) = gm_u32(R(28) + YO_RIDER_ID), 0) != 0
            && (R(3) = R(28), BL(0x801514D8u, hle_getPlayerRideOn__9daYoshi_cCFv), R(31) = R(3), CMPS(R(3), 0) != 0)) {
            R(3) = R(28);
            R(4) = 0;
            BL(0x801514F0u, hle_fn_8014EFB0);   /* yo_cancelEat */
            if (CMPU(R(0) = R(30) - 3, 3) <= 0) {
                R(12) = gm_u32(R(31) + AC_VTABLE);
                R(3) = R(31);
                R(4) = R(29);
                R(5) = R(30);
                R(12) = gm_u32(R(12) + VT_SET_DAMAGE);
                VCALL(12, 0x80151524u);
            } else if (CMPS(R(30), 17) == 0) {
                R(12) = gm_u32(R(28) + AC_VTABLE);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + VT_SET_REDUCTION_SCALE);
                VCALL(12, 0x8015153Cu);
            } else {
                R(0) = 127;
                gm_set_u32(R(31) + PL_DAMAGE_INVULN_TIMER, R(0));
                LFS(1, F_1_DAA8);
                R(3) = R(31);
                R(12) = gm_u32(R(31) + AC_VTABLE);
                R(4) = 1;
                LFS(0, MARIOJUMPMAX);
                R(5) = 2;
                R(12) = gm_u32(R(12) + VT_SET_JUMP_1020);
                R(6) = 0;
                FS(1, F(1) + F(0));
                LFS(2, F_0_DA18);
                VCALL(12, 0x80151578u);
                R(12) = gm_u32(R(28) + AC_VTABLE);
                R(3) = R(28);
                R(5) = 0;
                R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
                R(4) = SID_DAMAGE_RUN;
                VCALL(12, 0x80151598u);
            }
        }
        R(3) = 1;
    }
}
/* 0x801515C0: (by use) the background sensors of this Yoshi (the model's flag: in the cannon / small) */
static void yo_getBgPointData(GM_CTX) {
    R(4) = gm_u32(R(3) + YO_MDL);
    R(3) = D_802F5868;
    R(0) = gm_u32(R(4) + 352);
    if (CMPS(R(0) = R(0) & 0x1u, 0) != 0) {
        R(3) = D_802F5898;
    }
}
/* 0x801515F0: daYoshi_c::getStandHeadBgPointY() */
static void yo_getStandHeadBgPointY(GM_CTX) {
    GM_FRAME(16);                              /* (the frame is made after the first instructions) */
    const gptr sp = gm_frame_sp;
    R(3) = 0x0001B000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 8, R(0));
    R(0) = R(3) ^ 0x80000000u;
    LFD(2, D_I2F_DAD8);
    gm_set_u32(sp + 12, R(0));
    LFS(0, F_4096);
    LFD(1, sp + 8);
    FS(1, F(1) - F(2));
    FS(1, F(1) / F(0));
}
/* 0x80151630: (by use) the background sensors set on mBc, by the state, the star, the rider */
static void yo_setBgPointData(GM_CTX) {
    I2_FN(0x80151630u);
    R(4) = STATUS_B8;
    NV_R(30, R(3));
    BL(0x80151650u, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(30);
    BL(0x80151658u, hle_fn_801515C0);   /* yo_getBgPointData */
    R(0) = gm_u32(R(3));
    gm_set_u32(R(30) + 4260, R(0));
    R(0) = gm_u32(R(3) + 4);
    gm_set_u32(R(30) + 4264, R(0));
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(30) + 4268, R(0));
    R(0) = gm_u32(R(3) + 12);
    gm_set_u32(R(30) + 4272, R(0));
    R(0) = gm_u32(R(3) + 16);
    gm_set_u32(R(30) + 4244, R(0));
    R(0) = gm_u32(R(3) + 20);
    gm_set_u32(R(30) + 4248, R(0));
    R(0) = gm_u32(R(3) + 24);
    gm_set_u32(R(30) + 4252, R(0));
    R(0) = gm_u32(R(3) + 28);
    gm_set_u32(R(30) + 4256, R(0));
    R(0) = gm_u32(R(3) + 32);
    gm_set_u32(R(30) + 4276, R(0));
    R(0) = gm_u32(R(3) + 36);
    gm_set_u32(R(30) + 4280, R(0));
    R(0) = gm_u32(R(3) + 40);
    gm_set_u32(R(30) + 4284, R(0));
    R(0) = gm_u32(R(3) + 44);
    R(3) = R(30);
    gm_set_u32(R(30) + 4288, R(0));
    BL(0x801516C0u, hle_getPlayerRideOn__9daYoshi_cCFv);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + PL_STATE_MGR);
        R(3) = R(30) + PL_STATE_MGR;
        R(12) = gm_u32(R(12) + VT_SM_GET_STATE_ID);
        VCALL(12, 0x80151700u);
        R(12) = gm_u32(R(3));
        R(4) = SID_HIP_ATTACK;
        R(12) = gm_u32(R(12) + 16);
        VCALL(12, 0x80151718u);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(30) + YO_MDL);
            if (CMPS(R(0) = gm_u32(R(3) + MDL_ANM_ID), 17) == 0) {
                LFS(1, R(30) + AC_SPEED_Y);
                LFS(0, F_0_DA18);
                if (F_LT(F(1), F(0))) {
                    R(0) = gm_u32(R(30) + 4260);
                    R(3) = R(30);
                    R(4) = STATUS_C4;
                    R(0) = R(0) | 0x500000u;
                    gm_set_u32(R(30) + 4260, R(0));
                    BL(0x80151764u, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = gm_u32(R(30) + 4260);
                        R(0) = R(0) | 0x800000u;
                        gm_set_u32(R(30) + 4260, R(0));
                    }
                }
            } else if (CMPS(R(0), 18) == 0
                       && (R(3) = R(30),
                           R(4) = STATUS_C4,
                           BL(0x80151788u, hle_testFlag__10daPlBase_cFi),
                           CMPS(R(3), 0) != 0)) {
                R(0) = gm_u32(R(30) + 4260);
                R(0) = R(0) | 0x900000u;
                gm_set_u32(R(30) + 4260, R(0));
            }
        }
        R(3) = R(30);
        R(4) = STATUS_SLIP_ACTIVE;
        BL(0x801517A8u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(30) + 4260);
            R(0) = R(0) | 0x10000u;
            gm_set_u32(R(30) + 4260, R(0));
        }
        R(3) = R(30);
        R(4) = STATUS_A4;
        BL(0x801517C8u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(30) + 4260);
            R(0) = R(0) | 0x8u;
            gm_set_u32(R(30) + 4260, R(0));
        }
        R(3) = R(30);
        R(4) = STATUS_EXTRA_PUSH_FORCE;
        BL(0x801517E8u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(30) + 4260);
            R(0) = R(0) | 0x20u;
            gm_set_u32(R(30) + 4260, R(0));
        }
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + VT_IS_STAR);
        VCALL(12, 0x80151810u);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(30) + 4276);
            R(0) = gm_u32(R(30) + 4244);
            R(3) = R(3) | 0x2000000u;
            gm_set_u32(R(30) + 4276, R(3));
            R(0) = R(0) | 0x2000000u;
            gm_set_u32(R(30) + 4244, R(0));
        }
        R(3) = R(30);
        R(4) = STATUS_82;
        BL(0x8015183Cu, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(30) + 4244);
            R(0) = R(0) | 0x4000000u;
            gm_set_u32(R(30) + 4244, R(0));
        }
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + VT_IS_ITEM_KINOPIO);
        VCALL(12, 0x80151864u);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            R(4) = STATUS_B8;
            BL(0x80151878u, hle_setFlag__10daPlBase_cFi);
        }
    } else {
        R(0) = 2049;
        gm_set_u32(R(30) + 4260, R(0));
        R(3) = R(30);
        R(4) = STATUS_B8;
        gm_set_u32(R(30) + 4244, R(0));
        gm_set_u32(R(30) + 4276, R(0));
        BL(0x801516E8u, hle_setFlag__10daPlBase_cFi);
    }
    R(4) = R(30);
    R(3) = R(30) + AC_BC;
    R(5) = R(30) + 4260;
    R(6) = R(30) + 4244;
    R(7) = R(30) + 4276;
    BL(0x80151890u, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    R(3) = R(30);
    BL(0x80151898u, hle_fn_80053490);
    gm_set_u8(R(30) + AC_BC_AMI_LINE, R(3));
    R(3) = R(30);
    BL(0x801518A4u, hle_fn_80053490);
    R(0) = gm_u8(R(30) + AC_LAYER);
    gm_set_u8(R(30) + AC_RC_LINE_KIND, R(3));
    gm_set_u8(R(30) + AC_BC_LAYER_2D8, R(0));
    gm_set_u8(R(30) + AC_RC_LAYER, R(0));
}
/* 0x801518D0: daYoshi_c::postBgCross() */
static void yo_postBgCross(GM_CTX) {
    I2_FN(0x801518D0u);
    NV_R(31, R(3));
    BL(0x801518E8u, hle_fn_80054F80);   /* daPlBase_c::postBgCross */
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS2);
    if (CMPS(R(0) = R(0) & 0x20000000u, 0) == 0
        && (R(3) = R(31),
            R(4) = STATUS_SLOPE_HEAD_PUSH_L,
            BL(0x80151900u, hle_testFlag__10daPlBase_cFi),
            CMPS(R(3), 0) == 0)
        && (R(3) = R(31),
            R(4) = STATUS_SLOPE_HEAD_PUSH_R,
            BL(0x80151914u, hle_testFlag__10daPlBase_cFi),
            CMPS(R(3), 0) == 0)) {
        R(3) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        if ((CMPS(R(0) = R(3) & 0x20u, 0) != 0 && (LFS(1, R(31) + AC_SPEED_F), LFS(0, F_0_DA18), F_LT(F(1), F(0))))
            || (CMPS(R(0) = R(3) & 0x40u, 0) != 0 && (LFS(1, R(31) + AC_SPEED_F), LFS(0, F_0_DA18), F_GT(F(1), F(0))))) {
            LFS(0, F_0_DA18);
            STFS(R(31) + AC_SPEED_F, 0);
            STFS(R(31) + AC_MAX_SPEED_F, 0);
            STFS(R(31) + 5316, 0);
            STFS(R(31) + PL_1138, 0);
        }
    }
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    if (CMPS(R(0) = R(0) & 0x1u, 0) != 0
        || (R(3) = R(31), R(4) = STATUS_53, BL(0x8015197Cu, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) != 0)
        || (R(3) = R(31), R(4) = STATUS_STUNNED, BL(0x80151990u, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) != 0)
        || (R(3) = R(31),
            R(4) = STATUS_OUT_OF_PLAY,
            BL(0x801519A4u, hle_testFlag__10daPlBase_cFi),
            CMPS(R(3), 0) != 0)) {
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS2);
        if (CMPS(R(0) = R(0) & 0x40000000u, 0) == 0) {
            R(3) = R(31);
            BL(0x801519C0u, hle_fn_800581A0);
        }
    }
    R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
    if (CMPS(R(0) = R(0) & 0x1u, 0) != 0) {
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(4) = 1;
        R(12) = gm_u32(R(12) + VT_CLEAR_JUMP_ACTION_INFO);
        VCALL(12, 0x801519E4u);
        R(3) = R(31) + PL_KEY;
        R(4) = 3;
        BL(0x801519F0u, hle_fn_8005E460);
        R(3) = R(31) + PL_KEY;
        R(4) = 4;
        BL(0x801519FCu, hle_fn_8005E460);
    }
}
/* 0x80151A10: daYoshi_c::getSandSinkRate() */
static void yo_getSandSinkRate(GM_CTX) {
    I2_FN(0x80151A10u);
    R(0) = gm_u32(R(3) + YO_RIDER_ID);
    LFS(31, F_0_5);
    if (CMPS(R(0), 0) == 0 || (BL(0x80151A38u, hle_getPlayerRideOn__9daYoshi_cCFv), CMPS(R(3), 0) == 0)) {
        FMR(1, 31);
    } else {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_GET_SAND_SINK_RATE);
        VCALL(12, 0x80151A50u);
        FMR(31, 1);
        FMR(1, 31);
    }
}
/* 0x80151A70: daYoshi_c::clearJumpActionInfo() */
static void yo_clearJumpActionInfo(GM_CTX) {
    I2_FN(0x80151A70u);
    R(4) = STATUS_SINK_SAND_JUMP;
    NV_R(31, R(3));
    BL(0x80151A8Cu, hle_clearFlag__10daPlBase_cFi);
    R(3) = R(31);
    R(4) = STATUS_A7;
    BL(0x80151A98u, hle_clearFlag__10daPlBase_cFi);
    R(0) = 1;
    gm_set_u8(R(31) + YO_FLUTTER_OK, R(0));
}
/* 0x80151AC0: (by use) status 123 */
static void yo_setTongueStatus(GM_CTX) {
    R(4) = 123;
    hle_setFlag__10daPlBase_cFi(ctx, base);
}
/* 0x80151AD0: (by use) the tongue's collider (+ 4644): between the mouth and its tip */
static void yo_setTongueCc(GM_CTX) {
    I2_FN(0x80151AD0u);
    const gptr sp = gm_frame_sp;
    R(5) = 23;
    R(4) = sp + 56;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + YO_MDL);
    BL(0x80151AF4u, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
    R(3) = gm_u32(R(31) + YO_MDL);
    R(4) = sp + 44;
    R(5) = 17;
    BL(0x80151B04u, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
    LFS(3, sp + 60);
    LFS(2, sp + 48);
    LFS(1, sp + 56);
    FS(5, F(3) + F(2));
    LFS(0, sp + 44);
    LFS(10, F_0_5);
    FS(6, F(1) + F(0));
    LFS(1, R(31) + AC_POS_Y);
    FS(8, F(5) * F(10));
    LFS(0, R(31) + AC_POS_X);
    FS(9, F(6) * F(10));
    LFS(2, sp + 64);
    FS(11, F(8) - F(1));
    LFS(1, sp + 52);
    LFS(3, R(31) + AC_POS_Z);
    FS(0, F(9) - F(0));
    FS(4, F(2) + F(1));
    STFS(R(31) + 4648, 11);
    LFS(2, F_0_DA18);
    STFS(R(31) + 4644, 0);
    FS(7, F(4) * F(10));
    LFS(1, sp + 56);
    LFS(0, sp + 44);
    STFS(sp + 20, 6);
    FS(0, F(1) - F(0));
    FS(1, F(7) - F(3));
    STFS(sp + 24, 5);
    FABS(0, 0);
    STFS(sp + 28, 4);
    STFS(sp + 8, 9);
    FRSP(0, 0);
    STFS(sp + 12, 8);
    FS(0, F(0) * F(10));
    STFS(sp + 16, 7);
    STFS(sp + 36, 11);
    STFS(sp + 40, 1);
    STFS(sp + 32, 0);
    if (!F_EQ(F(2), F(0))) {
        LFS(1, sp + 60);
        LFS(0, sp + 48);
        FS(0, F(1) - F(0));
        FABS(0, 0);
        FRSP(0, 0);
        FS(1, F(0) * F(10));
        STFS(sp + 36, 1);
        if (!F_EQ(F(2), F(1))) {
            LFS(0, F_8);
            if (F_LT(F(1), F(0))) {
                STFS(sp + 36, 0);
            }
            LFS(1, F_4_DA70);
            R(0) = 15;
            LFS(0, sp + 32);
            R(3) = gm_u32(R(31) + 4664);
            FS(0, F(1) + F(0));
            LFS(1, sp + 36);
            R(3) = R(3) | 0x42u;
            STFS(R(31) + 4656, 1);
            STFS(R(31) + 4652, 0);
            gm_set_u32(R(31) + 4664, R(3));
            gm_set_u8(R(31) + 4661, R(0));
        }
    }
}
/* 0x80151C20: (by use) status 124 */
static void yo_setMouthStatus(GM_CTX) {
    R(4) = 124;
    hle_setFlag__10daPlBase_cFi(ctx, base);
}
/* 0x80151C30: (by use) the mouth's collider (+ 4644) */
static void yo_setMouthCc(GM_CTX) {
    I2_FN(0x80151C30u);
    const gptr sp = gm_frame_sp;
    R(5) = 17;
    R(4) = sp + 72;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + YO_MDL);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + VT_MDL_GET_JOINT_MTX);
    VCALL(12, 0x80151C60u);
    LFS(1, F_5);
    R(3) = sp + 24;
    LFS(2, F_3_DAA0);
    LFS(3, F_0_DA18);
    BL(0x80151C74u, PSMTXTrans_801C0BD0);
    R(3) = sp + 72;
    R(4) = sp + 24;
    R(5) = R(3);
    BL(0x80151C84u, hle_PSMTXConcat);
    R(3) = sp + 72;
    R(4) = sp + 8;
    BL(0x80151C90u, hle_fn_8016F130);
    LFS(1, sp + 8);
    R(0) = 16;
    LFS(0, R(31) + AC_POS_X);
    LFS(3, sp + 12);
    FS(4, F(1) - F(0));
    LFS(2, sp + 16);
    LFS(0, F_4_DA70);
    STFS(sp + 8, 4);
    LFS(1, R(31) + AC_POS_Y);
    FS(3, F(3) - F(1));
    STFS(sp + 12, 3);
    LFS(1, R(31) + AC_POS_Z);
    FS(1, F(2) - F(1));
    STFS(sp + 16, 1);
    R(3) = gm_u32(R(31) + 4664);
    STFS(R(31) + 4644, 4);
    R(3) = R(3) | 0x42u;
    STFS(R(31) + 4648, 3);
    STFS(R(31) + 4652, 0);
    STFS(R(31) + 4656, 0);
    gm_set_u32(R(31) + 4664, R(3));
    gm_set_u8(R(31) + 4661, R(0));
}
/* 0x80151D00: (by use) the body's collider by the model and the rider */
static void yo_setBodyCc(GM_CTX) {
    I2_FN(0x80151D00u);
    R(5) = D_802F57F0;
    R(6) = D_802F57F0 + 216;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + YO_MDL);
    R(4) = gm_u32(R(4) + 352);
    if (CMPS(R(0) = R(4) & 0x1u, 0) == 0) {
        if (CMPS(R(0) = R(4) & 0x10u, 0) != 0) {
            R(6) = D_802F57F0 + 248;
        }
    } else {
        R(6) = D_802F57F0 + 232;
    }
    LFS(0, R(6));
    STFS(R(3) + AC_CC_CC_DATA, 0);
    R(0) = gm_u32(R(3) + YO_RIDER_ID);
    LFS(0, R(6) + 4);
    STFS(R(3) + AC_CC_CC_DATA_BASE_OFFSET_Y, 0);
    LFS(3, R(3) + PL_MODEL_HEIGHT);
    LFS(0, F_0_5);
    LFS(2, R(6) + 12);
    LFS(1, R(6) + 8);
    FS(3, F(3) * F(0));
    LFS(0, F_0_DA18);
    STFS(R(3) + AC_CC_CC_DATA_BASE_SIZE, 1);
    STFS(R(3) + AC_CC_CC_DATA_BASE_SIZE_Y, 2);
    STFS(R(3) + AC_CENTER_OFFS, 0);
    STFS(R(3) + AC_CENTER_OFFS_Y, 3);
    STFS(R(3) + AC_CENTER_OFFS_Z, 0);
    if (CMPS(R(0), 0) == 0) {
        LWZU(12, 3, R(3) + 5220);
        R(12) = gm_u32(R(12) + 40);
        VCALL(12, 0x80151D9Cu);
        R(12) = gm_u32(R(3));
        R(4) = SID_ALONE_WAIT;
        R(12) = gm_u32(R(12) + 16);
        VCALL(12, 0x80151DB4u);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 265;
            gm_set_u32(R(31) + AC_CC_CC_DATA_VS_KIND, R(0));
        } else {
            R(0) = 269;
            gm_set_u32(R(31) + AC_CC_CC_DATA_VS_KIND, R(0));
        }
        R(0) = gm_u32(R(31) + PL_NOW_BG_CROSS1);
        R(4) = 0;
        LFS(1, F_0_DA18);
        R(3) = 0x400000u;
        LFS(0, F_16);
        gm_set_u8(R(31) + AC_CC_CC_DATA_ATTACK, R(4));
        gm_set_u32(R(31) + AC_CC_CC_DATA_VS_DAMAGE, R(3));
        STFS(R(31) + AC_CC_CC_DATA, 1);
        STFS(R(31) + AC_CC_CC_DATA_BASE_OFFSET_Y, 0);
        if (CMPS(R(0) = R(0) & 0x18000000u, 0) == 0) {
            LFS(1, F_8);
            LFS(0, F_4_DA70);
            STFS(R(31) + AC_CC_CC_DATA_BASE_SIZE, 1);
            STFS(R(31) + AC_CC_CC_DATA_BASE_SIZE_Y, 0);
        } else {
            LFS(0, F_4_DA70);
            STFS(R(31) + AC_CC_CC_DATA_BASE_SIZE, 0);
            STFS(R(31) + AC_CC_CC_DATA_BASE_SIZE_Y, 0);
        }
        LFS(1, F_0_DA18);
        LFS(0, F_8);
        STFS(R(31) + AC_CENTER_OFFS, 1);
        STFS(R(31) + AC_CENTER_OFFS_Y, 0);
        STFS(R(31) + AC_CENTER_OFFS_Z, 1);
    }
}
/* 0x80151E50: (by use) bool: the collision callback's first part: another player's ground pound (he may get on) or
   fireball */
static void yo_cc_ccPlayerAttack(GM_CTX) {
    I2_FN(0x80151E50u); R11_AT(32);
    NV_R(30, gm_u32(R(3) + CC_OWNER));
    NV_R(27, R(4));
    NV_R(29, gm_u32(R(4) + CC_OWNER));
    R(3) = gm_u32(R(30) + 5412);
    R(0) = gm_u32(R(29) + AC_UNIQUE_ID);
    if (CMPS(R(3), R(0)) != 0) {
        R(12) = gm_u32(R(30) + AC_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + VT_GET_PLR_NO);
        VCALL(12, 0x80151E9Cu);
        R(0) = gm_u8(R(3));
        R(3) = (uint32_t)(int8_t)R(0);
        BL(0x80151EA8u, hle_getPlayer__9daPyMng_cFi);
        NV_R(28, R(3));
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u8(R(27) + CC_CC_DATA_ATTACK);
            if (CMPU(R(0) = R(3) - 19, 2) <= 0) {
                R(12) = gm_u32(R(29) + AC_VTABLE);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + VT_GET_PLR_NO);
                VCALL(12, 0x80151FB8u);
                R(12) = gm_u32(R(28) + 96);
                R(0) = gm_u8(R(3));
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 108);
                NV_R(31, (uint32_t)(int8_t)R(0));
                VCALL(12, 0x80151FD4u);
                R(0) = gm_u8(R(3));
                if (CMPS(R(0) = (uint32_t)(int8_t)R(0), R(31)) != 0) {
                    R(4) = gm_u8(R(27) + CC_CC_DATA_ATTACK);
                    R(3) = R(28);
                    BL(0x80151FF0u, hle_fn_80141640);
                }
                R(3) = 1;
                return;
            }
            if (CMPS(R(3), 7) == 0 || CMPS(R(3), 13) == 0) {
                R(12) = gm_u32(R(28) + 96);
                R(3) = R(28);
                R(4) = R(29);
                R(5) = 4;
                R(12) = gm_u32(R(12) + 1012);
                VCALL(12, 0x80151EF0u);
                if (CMPS(R(3), 0) != 0) {
                    if (CMPS(R(0) = gm_u8(R(27) + CC_CC_DATA_KIND), 0) != 0) {
                        if (CMPU(R(0) = gm_u8(R(27) + CC_CC_DATA_ATTACK), 7) == 0) {
                            R(3) = R(29);
                            BL(0x80151F9Cu, hle_fn_80048C40);   /* daPlBase_c::setVsPlHipAttackEffect */
                        }
                    } else {
                        R(12) = gm_u32(R(29) + AC_VTABLE);
                        R(3) = R(29);
                        NV_R(31, gm_u32(DQUAKE_C_M_INSTANCE));
                        R(12) = gm_u32(R(12) + VT_GET_PLR_NO);
                        VCALL(12, 0x80151F1Cu);
                        R(4) = R(3);
                        R(3) = R(31);
                        R(0) = gm_u8(R(4));
                        R(5) = 4;
                        R(6) = 0;
                        R(7) = 0;
                        R(4) = (uint32_t)(int8_t)R(0);
                        BL(0x80151F3Cu, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
                        R(3) = R(30);
                        R(4) = R(29);
                        R(5) = 0;
                        BL(0x80151F4Cu, hle_fn_8014eb70__9daYoshi_cFP7dAcPy_ci);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = gm_u8(R(30) + AC_DIRECTION);
                            R(3) = R(30);
                            gm_set_u8(R(29) + AC_DIRECTION, R(0));
                            R(4) = 1;
                            LFS(1, MARIOJUMPMAX);
                            R(5) = 2;
                            R(12) = gm_u32(R(30) + AC_VTABLE);
                            R(6) = 0;
                            LFS(2, R(30) + AC_SPEED_F);
                            R(12) = gm_u32(R(12) + 1020);
                            VCALL(12, 0x80151F84u);
                        }
                    }
                }
                R(3) = 1;
                return;
            }
        }
        R(3) = 0;
    } else {
        R(3) = 0;
    }
}
/* 0x80152020: (by use) bool: the callback's second part: jumping off another player's head */
static void yo_cc_jumpOnPlayer(GM_CTX) {
    I2_FN(0x80152020u);
    LFS(0, F_0_DA18);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(3) + CC_OWNER));
    NV_R(30, gm_u32(R(4) + CC_OWNER));
    LFS(1, R(31) + AC_SPEED_Y);
    if (F_LE(F(1), F(0))
        && (R(3) = R(31),
            R(4) = STATUS_JUMP_DAI_COOLDOWN,
            BL(0x8015206Cu, hle_testFlag__10daPlBase_cFi),
            CMPS(R(3), 0) == 0)
        && (R(3) = R(31), R(4) = 4, BL(0x80152080u, hle_fn_8004DB40), CMPS(R(3), 0) == 0)
        && (R(3) = R(31), R(4) = R(28), R(5) = R(29), BL(0x80152098u, hle_fn_80053C80), CMPS(R(3), 0) != 0)) {
        R(3) = R(30);
        R(4) = STATUS_JUMP;
        BL(0x801520ACu, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0 && (LFS(1, R(30) + AC_SPEED_Y), LFS(0, F_0_DA18), F_GT(F(1), F(0)))) {
            LFS(1, R(28) + CC_COLL_OFFSET_Y);
            R(3) = R(31);
            R(4) = 1;
            BL(0x801520D4u, hle_fn_80053E60);   /* daPlBase_c::setStampPlayerJump */
            R(3) = R(30);
            BL(0x801520DCu, hle_fn_80053DF0);
            R(3) = 1;
            return;
        }
        R(3) = R(31);
        R(4) = R(30);
        BL(0x801520F0u, hle_fn_80049C70);   /* daPlBase_c::setPlayerJumpDai */
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}
/* 0x80152130: (by use) the collision callback with a player or a Yoshi */
static void yo_cc_ccPlayer(GM_CTX) {
    I2_FN(0x80152130u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(3) + CC_OWNER));
    NV_R(31, gm_u32(R(4) + CC_OWNER));
    if (CMPS(R(0) = gm_u32(R(30) + 5412), 0) != 0
        && (CMPU(R(3) = gm_u8(R(4) + CC_CC_DATA_KIND), 2) != 0 || CMPS(R(0) = gm_u32(R(31) + 5412), 0) != 0)
        && ((CMPS(R(3), 0) != 0 && CMPU(R(3), 2) != 0) || (R(0) = gm_u32(R(31) + 936), CMPU(R(30), R(0)) != 0 && (R(0) = gm_u32(R(30) + 936), CMPU(R(31), R(0)) != 0)))
        && (R(3) = R(28), R(4) = R(29), BL(0x801521B8u, hle_fn_80151E50), CMPS(R(3), 0) == 0)) {
        if (CMPS(R(0) = gm_u8(R(29) + CC_CC_DATA_KIND), 0) == 0 && CMPU(R(0) = gm_u8(R(31) + AC_KIND), 1) == 0) {
            R(3) = R(30);
            R(4) = R(31);
            BL(0x801521E4u, hle_fn_80047580);
            if (CMPS(R(3), 0) != 0
                || (R(3) = R(28), R(4) = R(29), BL(0x801521F8u, hle_fn_80152020), CMPS(R(3), 0) != 0)) return;
            R(12) = gm_u32(R(31) + AC_VTABLE);
            R(3) = R(31);
            R(4) = -1;
            R(12) = gm_u32(R(12) + 232);
            VCALL(12, 0x80152218u);
            R(0) = (R(3) << 2) & 0x3FCu;
            R(4) = D_802F58F8;
            R(3) = R(30);
            LFS(1, R(4) + R(0));
            R(4) = R(28);
            R(5) = R(29);
            R(6) = 0;
            BL(0x8015223Cu, hle_fn_80053940);   /* daPlBase_c::setCcPlayerRev */
        }
        if (CMPU(R(0) = gm_u8(R(29) + CC_CC_DATA_KIND), 2) == 0
            && (R(3) = R(30), R(4) = R(31), BL(0x80152254u, hle_fn_80047580), CMPS(R(3), 0) == 0)
            && (R(3) = R(28), R(4) = R(29), BL(0x80152268u, hle_fn_80152020), CMPS(R(3), 0) == 0)) {
            LFS(1, F_0_5);
            R(3) = R(30);
            R(4) = R(28);
            R(5) = R(29);
            R(6) = 2;
            BL(0x80152288u, hle_fn_80053940);   /* daPlBase_c::setCcPlayerRev */
        }
    }
}
/* 0x801522B0: (by use) the tongue's / mouth's collision callback */
static void yo_cc_ccEat(GM_CTX) {
    I2_FN(0x801522B0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + CC_OWNER));
    R(3) = R(31);
    BL(0x801522DCu, hle_fn_8004DD00);
    if (CMPS(R(3), 0) == 0) {
        if (CMPU(R(0) = gm_u8(R(29) + CC_CC_DATA_ATTACK), 15) != 0
            || (R(3) = R(31), R(4) = R(30), BL(0x801522FCu, hle_fn_801501D0), CMPS(R(3), 0) == 0)) {
            if (CMPU(R(0) = gm_u8(R(29) + CC_CC_DATA_ATTACK), 16) == 0
                && (R(4) = gm_u32(R(30) + CC_OWNER),
                    R(3) = R(31),
                    BL(0x8015232Cu, hle_fn_801503E0),
                    CMPS(R(3), 0) != 0)) {
                R(0) = gm_u8(R(30) + CC_INFO);
                R(0) = R(0) | 0x2u;
                gm_set_u8(R(30) + CC_INFO, R(0));
            }
        } else {
            R(0) = gm_u8(R(30) + CC_INFO);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(30) + CC_INFO, R(0));
        }
    }
}
/* 0x80152360: daYoshi_c::setReductionScale() */
static void yo_setReductionScale(GM_CTX) {
    I2_FN(0x80152360u);
    BL(0x80152370u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_SET_REDUCTION_SCALE);
        VCALL(12, 0x80152388u);
    }
}
/* 0x801523A0: daYoshi_c::initStampReduction() */
static void yo_initStampReduction(GM_CTX) {
    I2_FN(0x801523A0u);
    BL(0x801523B0u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_INIT_STAMP_REDUCTION);
        VCALL(12, 0x801523C8u);
    }
}
/* 0x801523E0: daYoshi_c::calcJumpDaiReductionScale() */
static void yo_calcJumpDaiReductionScale(GM_CTX) {
    I2_FN(0x801523E0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    BL(0x80152400u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(4) = R(30);
        R(5) = R(31);
        R(12) = gm_u32(R(12) + VT_CALC_JUMP_DAI_REDUCTION_SCALE);
        VCALL(12, 0x80152420u);
    }
}
/* 0x80152440: daYoshi_c::setReductionBoyon() */
static void yo_setReductionBoyon(GM_CTX) {
    I2_FN(0x80152440u);
    BL(0x80152450u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_SET_REDUCTION_BOYON);
        VCALL(12, 0x80152468u);
    }
}
/* 0x80152480: getTongueTipMtx__9daYoshi_cFP6mMtx_c */
static void yo_getTongueTipMtx(GM_CTX) {
    I2_FN(0x80152480u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    R(4) = gm_u32(R(3) + YO_MDL);
    R(3) = sp + 8;
    BL(0x801524A0u, hle_fn_800FF680);
    LFS(0, sp + 8);
    R(3) = 1;
    STFS(R(31), 0);
    LFS(0, sp + 12);
    STFS(R(31) + 4, 0);
    LFS(0, sp + 16);
    STFS(R(31) + 8, 0);
    LFS(0, sp + 20);
    STFS(R(31) + 12, 0);
    LFS(0, sp + 24);
    STFS(R(31) + 16, 0);
    LFS(0, sp + 28);
    STFS(R(31) + 20, 0);
    LFS(0, sp + 32);
    STFS(R(31) + 24, 0);
    LFS(0, sp + 36);
    STFS(R(31) + 28, 0);
    LFS(0, sp + 40);
    STFS(R(31) + 32, 0);
    LFS(0, sp + 44);
    STFS(R(31) + 36, 0);
    LFS(0, sp + 48);
    STFS(R(31) + 40, 0);
    LFS(0, sp + 52);
    STFS(R(31) + 44, 0);
}
/* 0x80152520: getMouthMtx__9daYoshi_cFP6mMtx_c */
static void yo_getMouthMtx(GM_CTX) {
    I2_FN(0x80152520u);
    R(5) = 16;
    R(3) = gm_u32(R(3) + YO_MDL);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + VT_MDL_GET_JOINT_MTX);
    VCALL(12, 0x80152544u);
    R(3) = 1;
}
/* 0x80152560: daYoshi_c::isStar() */
static void yo_isStar(GM_CTX) {
    I2_FN(0x80152560u);
    BL(0x80152570u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_IS_STAR);
        VCALL(12, 0x80152588u);
    }
}
/* 0x801525A0: daYoshi_c::setStar() */
static void yo_setStar(GM_CTX) {
    I2_FN(0x801525A0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x801525C8u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(30);
        R(5) = R(31);
        BL(0x801525DCu, hle_fn_80145BD0);
    }
    if (CMPS(R(30), 0) == 0
        && (R(3) = gm_u32(R(29) + YO_EAT_ACTOR_ID),
            BL(0x801525ECu, hle_search__7fBase_cFUi),
            R(4) = R(3),
            CMPS(R(3), 0) != 0)
        && CMPU(R(0) = gm_u8(R(3) + AC_KIND), 1) == 0) {
        R(12) = gm_u32(R(29) + AC_VTABLE);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + VT_SET_VIRUS_STAR);
        VCALL(12, 0x80152618u);
    }
}
/* 0x80152640: daYoshi_c::endStar() */
static void yo_endStar(GM_CTX) {
    I2_FN(0x80152640u);
    BL(0x80152650u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_END_STAR);
        VCALL(12, 0x80152668u);
    }
}
/* 0x80152680: daYoshi_c::setVirusStar() */
static void yo_setVirusStar(GM_CTX) {
    I2_FN(0x80152680u);
    NV_R(31, R(4));
    BL(0x80152698u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + VT_SET_VIRUS_STAR);
        VCALL(12, 0x801526B4u);
    }
}
/* 0x801526D0: daYoshi_c::clearStarCount() */
static void yo_clearStarCount(GM_CTX) {
    I2_FN(0x801526D0u);
    BL(0x801526E0u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_CLEAR_STAR_COUNT);
        VCALL(12, 0x801526F8u);
    }
}
/* 0x80152710: daYoshi_c::getStarCount() */
static void yo_getStarCount(GM_CTX) {
    I2_FN(0x80152710u);
    BL(0x80152720u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_GET_STAR_COUNT);
        VCALL(12, 0x80152738u);
    }
}
/* 0x80152750: daYoshi_c::calcStarCount() */
static void yo_calcStarCount(GM_CTX) {
    I2_FN(0x80152750u);
    NV_R(31, R(4));
    BL(0x80152768u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + VT_CALC_STAR_COUNT);
        VCALL(12, 0x80152784u);
    }
}
/* 0x801527A0: daYoshi_c::isChange() */
static void yo_isChange(GM_CTX) {
    I2_FN(0x801527A0u);
    if (CMPS(R(0) = gm_u32(R(3) + YO_RIDER_ID), 0) == 0
        || (BL(0x801527BCu, hle_getPlayerRideOn__9daYoshi_cCFv), CMPS(R(3), 0) == 0)) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_IS_CHANGE);
        VCALL(12, 0x801527D4u);
    }
}
/* 0x801527F0: daYoshi_c::setLandSE() */
static void yo_setLandSE(GM_CTX) {
    R(4) = 259;
    hle_fn_80058110(ctx, base);
}
/* 0x80152800: daYoshi_c::set1UpKinokoEffect() */
static void yo_set1UpKinokoEffect(GM_CTX) {
    I2_FN(0x80152800u);
    BL(0x80152810u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_SET1_UP_KINOKO_EFFECT);
        VCALL(12, 0x80152828u);
    }
}
/* 0x80152840: daYoshi_c::setFlagGetEffect() */
static void yo_setFlagGetEffect(GM_CTX) {
    I2_FN(0x80152840u);
    BL(0x80152850u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_SET_FLAG_GET_EFFECT);
        VCALL(12, 0x80152868u);
    }
}
/* 0x80152880: (by use) the tongue's hit effect and sound, once */
static void yo_setTongueHitEffect(GM_CTX) {
    I2_FN(0x80152880u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + YO_TONGUE_HIT_SHOWN), 0) == 0) {
        R(0) = 1;
        gm_set_u32(R(3) + YO_TONGUE_HIT_SHOWN, R(0));
        R(0) = 0;
        gm_set_u16(sp + 8, R(0));
        gm_set_u16(sp + 10, R(0));
        gm_set_u16(sp + 12, R(0));
        if (CMPU(R(0) = gm_u8(R(3) + AC_DIRECTION), 1) == 0) {
            R(0) = -32768;
            gm_set_u16(sp + 10, R(0));
        }
        R(5) = R(4);
        R(3) = STR_WM_MR_YSTONGUEHIT;
        R(6) = sp + 8;
        R(4) = 0;
        R(7) = 0;
        BL(0x801528E8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(12) = gm_u32(R(31) + PL_SND_OBJ);
        R(3) = R(31) + PL_SND_OBJ;
        R(4) = 345;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 36);
        VCALL(12, 0x80152904u);
    }
}
/* 0x80152920: daYoshi_c::startPlayerVoice() */
static void yo_startPlayerVoice(GM_CTX) {
    I2_FN(0x80152920u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    BL(0x80152940u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(4) = R(30);
        R(5) = R(31);
        R(12) = gm_u32(R(12) + VT_START_PLAYER_VOICE);
        VCALL(12, 0x80152960u);
    }
}
/* 0x80152980: daYoshi_c::holdPlayerVoice() */
static void yo_holdPlayerVoice(GM_CTX) {
    I2_FN(0x80152980u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x801529A8u, hle_getPlayerRideOn__9daYoshi_cCFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(29) + AC_VTABLE);
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        R(12) = gm_u32(R(12) + VT_HOLD_PLAYER_VOICE);
        VCALL(12, 0x801529CCu);
    }
}
/* 0x801529F0: daYoshi_c::setCreateAction() */
static void yo_setCreateAction(GM_CTX) {
    hle_fn_8004DB00(ctx, base);
}
/* 0x80152A00: daYoshi_c::setTimeOverDemo() */
static void yo_setTimeOverDemo(GM_CTX) {
    I2_FN(0x80152A00u);
    R(4) = STATUS_53;
    NV_R(31, R(3));
    BL(0x80152A1Cu, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) == 0
        && (R(3) = R(31),
            R(4) = STATUS_GOAL_POLE_NOT_GOAL_NO_MOVE,
            BL(0x80152A30u, hle_testFlag__10daPlBase_cFi),
            CMPS(R(3), 0) == 0)
        && (R(3) = R(31),
            R(4) = STATUS_OUT_OF_PLAY,
            BL(0x80152A44u, hle_testFlag__10daPlBase_cFi),
            CMPS(R(3), 0) == 0)
        && (R(3) = R(31), R(4) = STATUS_STUNNED, BL(0x80152A58u, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) == 0)) {
        R(3) = R(31);
        R(4) = STATUS_B3;
        BL(0x80152A6Cu, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(0) = gm_u32(R(31) + YO_RIDER_ID), 0) == 0
                || (R(3) = R(31), BL(0x80152A90u, hle_getPlayerRideOn__9daYoshi_cCFv), CMPS(R(3), 0) == 0)) {
                R(3) = 0;
                return;
            }
            R(12) = gm_u32(R(3) + AC_VTABLE);
            R(12) = gm_u32(R(12) + VT_SET_TIME_OVER_DEMO);
            VCALL(12, 0x80152AA8u);
            return;
        }
    }
    R(3) = 0;
}
/* 0x80152AD0: daYoshi_c::setFallDownDemo() */
static void yo_setFallDownDemo(GM_CTX) {
    I2_FN(0x80152AD0u);
    NV_R(31, R(3));
    BL(0x80152AE8u, hle_fn_80050D80);   /* daPlBase_c::isDispOutCheckOn */
    if (CMPS(R(3), 0) != 0
        && CMPS(R(0) = gm_u32(R(31) + YO_RIDER_ID), 0) != 0
        && (R(3) = R(31), BL(0x80152B04u, hle_getPlayerRideOn__9daYoshi_cCFv), CMPS(R(3), 0) != 0)) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(12) = gm_u32(R(12) + VT_SET_FALL_DOWN_DEMO);
        VCALL(12, 0x80152B1Cu);
    }
}
/* 0x80152B30: daYoshi_c::setBalloonInDispOut() */
static void yo_setBalloonInDispOut(GM_CTX) {
    I2_FN(0x80152B30u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80152B50u, hle_fn_80050D80);   /* daPlBase_c::isDispOutCheckOn */
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = STATUS_8D;
        BL(0x80152B6Cu, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(0) = gm_u32(R(30) + YO_RIDER_ID), 0) != 0) {
                R(3) = gm_u32(R(30) + YO_EAT_ACTOR_ID);
                BL(0x80152B90u, hle_search__7fBase_cFUi);
                if (CMPS(R(3), 0) != 0 && CMPU(R(0) = gm_u8(R(3) + AC_KIND), 1) == 0) {
                    R(4) = R(31);
                    BL(0x80152BACu, hle_fn_801391F0);
                }
                R(3) = R(30);
                BL(0x80152BB4u, hle_getPlayerRideOn__9daYoshi_cCFv);
                if (CMPS(R(3), 0) != 0
                    && CMPU(R(0) = gm_u8(R(3) + AC_KIND), 1) == 0
                    && (R(4) = R(31), BL(0x80152BD0u, hle_fn_801391F0), CMPS(R(3), 0) != 0)) {
                    R(12) = gm_u32(R(30) + AC_VTABLE);
                    R(3) = R(30);
                    R(5) = 0;
                    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
                    R(4) = SID_DAMAGE_RUN;
                    VCALL(12, 0x80152BF8u);
                    R(3) = 1;
                    return;
                }
            }
            R(3) = 0;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x80152C20: daYoshi_c::changeNextScene() */
static void yo_changeNextScene(GM_CTX) {
    I2_FN(0x80152C20u);
    NV_R(31, R(3));
    BL(0x80152C38u, hle_fn_8004DF70);   /* daPlBase_c::changeNextScene */
    R(3) = gm_u32(R(31) + YO_EAT_ACTOR_ID);
    BL(0x80152C40u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0 && CMPU(R(0) = gm_u8(R(3) + AC_KIND), 1) == 0) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 292);
        VCALL(12, 0x80152C68u);
    }
}
/* 0x80152C80: daYoshi_c::isEnableDokanInStatus() */
static void yo_isEnableDokanInStatus(GM_CTX) {
    I2_FN(0x80152C80u);
    NV_R(31, R(3));
    BL(0x80152C98u, hle_fn_8004F260);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = 175;
        BL(0x80152CB4u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0
            || (R(3) = R(31), R(4) = STATUS_B3, BL(0x80152CC8u, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) != 0)) {
            R(3) = 0;
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x80152CF0: daYoshi_c::setDemoGoal() */
static void yo_setDemoGoal(GM_CTX) {
    I2_FN(0x80152CF0u); R11_AT(40);
    FMR(31, 1);
    NV_R(29, R(5));
    NV_R(27, R(3));
    NV_R(28, R(4));
    BL(0x80152D1Cu, hle_fn_80050E60);   /* daPlBase_c::setDemoGoal */
    R(3) = gm_u32(R(27) + YO_EAT_ACTOR_ID);
    NV_R(30, -1);
    BL(0x80152D28u, hle_search__7fBase_cFUi);
    NV_R(31, R(3));
    R(3) = R(27);
    R(4) = 1;
    BL(0x80152D38u, hle_fn_8014EFB0);   /* yo_cancelEat */
    if (CMPS(R(3), 0) != 0 && CMPU(R(0) = gm_u8(R(31) + AC_KIND), 1) == 0) {
        R(12) = gm_u32(R(31) + AC_VTABLE);
        FMR(1, 31);
        R(3) = R(31);
        R(4) = R(28);
        R(12) = gm_u32(R(12) + 304);
        R(5) = R(29);
        VCALL(12, 0x80152D6Cu);
        R(12) = gm_u32(R(31) + AC_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + VT_GET_PLR_NO);
        VCALL(12, 0x80152D80u);
        NV_R(30, gm_u8(R(3)));
        NV_R(30, (uint32_t)(int8_t)R(30));
    }
    R(3) = R(27);
    R(4) = SID_EAT_NONE;
    BL(0x80152D98u, hle_fn_8014ED00);   /* yo_changeEatState */
    R(12) = gm_u32(R(27) + AC_VTABLE);
    R(3) = R(27);
    R(5) = 0;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    R(4) = DPLAYER_STATEID_NONE;
    VCALL(12, 0x80152DB8u);
    R(3) = R(30);
}
/* 0x80152DE0: daYoshi_c::setHideNotGoalPlayer() */
static void yo_setHideNotGoalPlayer(GM_CTX) {
    I2_FN(0x80152DE0u);
    NV_R(31, R(3));
    BL(0x80152DF8u, hle_fn_80051080);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(31);
        BL(0x80152E08u, hle_getPlayerRideOn__9daYoshi_cCFv);
        if (CMPS(R(3), 0) != 0) {
            R(4) = STATUS_GOAL_POLE_NOT_GOAL_NO_MOVE;
            BL(0x80152E18u, hle_setFlag__10daPlBase_cFi);
        }
        R(3) = 1;
    }
}
/* 0x80152E40: daYoshi_c::initDemoGoalBase() */
static void yo_initDemoGoalBase(GM_CTX) {
    hle_fn_80051240(ctx, base);   /* daPlBase_c::initDemoGoalBase */
}
/* 0x80152E50: daYoshi_c::executeDemoGoal_Run() */
static void yo_executeDemoGoal_Run(GM_CTX) {
    I2_FN(0x80152E50u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + PL_DEMO_STATE);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) == 0) {
        if (CMPS(R(0) = gm_u32(R(3) + YO_RIDER_ID), 0) != 0
            && (BL(0x80152E98u, hle_getPlayerRideOn__9daYoshi_cCFv), CMPS(R(3), 0) != 0)) {
            R(4) = R(30);
            BL(0x80152EA8u, hle_fn_8013FD70);
            NV_R(31, 0);
            gm_set_u16(R(30) + AC_ANGLE_ANGLE, R(31));
            R(3) = gm_u32(R(30) + YO_MDL);
            R(5) = DPYMDLMNG_C_M_HIO;
            LFS(2, F_10_DA54);
            R(12) = gm_u32(R(3));
            R(4) = 0;
            LFS(1, DPYMDLMNG_C_M_HIO + 44);
            R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
            LFS(3, F_0_DA18);
            VCALL(12, 0x80152EDCu);
            R(3) = 1;
            R(0) = 70;
            gm_set_u8(R(30) + PL_DEMO_STATE, R(3));
            gm_set_u8(R(30) + AC_DIRECTION, R(31));
            gm_set_u32(R(30) + PL_DEMO_SUBSTATE_TIMER, R(0));
        }
    } else if (CMPS(R(0), 1) == 0) {
        if (CMPS(R(0) = gm_u32(R(3) + PL_DEMO_SUBSTATE_TIMER), 20) < 0) {
            R(12) = gm_u32(R(3) + AC_VTABLE);
            R(4) = gm_u8(R(3) + AC_DIRECTION);
            R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
            VCALL(12, 0x80152F14u);
            R(0) = R(3);
            R(3) = R(30) + AC_ANGLE_ANGLE;
            R(4) = (uint32_t)(int16_t)R(0);
            R(5) = 1024;
            BL(0x80152F28u, hle_fn_8015F340);
        }
        if (CMPS(R(0) = gm_u32(R(30) + PL_DEMO_SUBSTATE_TIMER), 0) == 0) {
            R(3) = gm_u32(R(30) + YO_MDL);
            R(5) = DPYMDLMNG_C_M_HIO;
            LFS(3, F_0_DA18);
            R(12) = gm_u32(R(3));
            R(4) = 164;
            LFS(1, DPYMDLMNG_C_M_HIO + 2012);
            R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
            LFS(2, DPYMDLMNG_C_M_HIO + 2016);
            VCALL(12, 0x80152F60u);
            R(0) = 2;
            gm_set_u8(R(30) + PL_DEMO_STATE, R(0));
        }
    } else if (CMPS(R(0), 2) == 0) {
        R(12) = gm_u32(R(3) + AC_VTABLE);
        R(4) = gm_u8(R(3) + AC_DIRECTION);
        R(12) = gm_u32(R(12) + VT_GET_MUKI_ANGLE);
        VCALL(12, 0x80152F80u);
        R(0) = R(3);
        R(3) = R(30) + AC_ANGLE_ANGLE;
        R(4) = (uint32_t)(int16_t)R(0);
        R(5) = 1024;
        BL(0x80152F94u, hle_fn_8015F340);
    }
}
/* 0x80152FB0: daYoshi_c::updateDemoKimePose() */
static void yo_updateDemoKimePose(GM_CTX) {
    I2_FN(0x80152FB0u);
    NV_R(31, 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80152FDCu, hle_getPlayerRideOn__9daYoshi_cCFv);
    NV_R(28, R(3));
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, gm_u32(R(3) + PL_MDL_MNG));
    }
    R(3) = gm_u32(R(29) + PL_KIME_POSE_MODE);
    if (CMPU(R(0) = R(3) - 2, 1) > 0) {
        if (CMPS(R(3), 0) == 0) {
            R(0) = 1;
            gm_set_u32(R(29) + PL_KIME_POSE_MODE, R(0));
            R(3) = gm_u32(R(29) + YO_MDL);
            LFS(2, F_0_DA18);
            R(5) = DPYMDLMNG_C_M_HIO;
            R(12) = gm_u32(R(3));
            R(4) = 0;
            FMR(3, 2);
            LFS(1, DPYMDLMNG_C_M_HIO + 44);
            R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
            VCALL(12, 0x80153044u);
            R(4) = 90;
            if (CMPS(R(31), 0) != 0) {
                R(3) = gm_u32(R(31) + 4);
                if (CMPS(R(0) = gm_u8(R(3) + 337), 0) == 0 || CMPU(R(0), 1) == 0) {
                    if (CMPS(R(0) = gm_u32(R(28) + PL_POWERUP), 4) != 0) {
                        if (CMPS(R(0), 5) != 0) {
                            R(0) = 1;
                            gm_set_u32(R(29) + PL_KIME_POSE_MODE, R(0));
                            R(4) = 90;
                        } else {
                            R(0) = 2;
                            gm_set_u32(R(29) + PL_KIME_POSE_MODE, R(0));
                            R(4) = 94;
                        }
                    } else {
                        R(0) = 2;
                        gm_set_u32(R(29) + PL_KIME_POSE_MODE, R(0));
                        R(4) = 93;
                    }
                } else {
                    R(0) = 3;
                    gm_set_u32(R(29) + PL_KIME_POSE_MODE, R(0));
                    R(4) = 95;
                }
            }
            R(3) = gm_u32(R(29) + YO_MDL);
            LFS(2, F_0_DA18);
            R(0) = R(4) * 12;
            R(12) = gm_u32(R(3));
            R(5) = DPYMDLMNG_C_M_HIO;
            FMR(3, 2);
            R(12) = gm_u32(R(12) + VT_MDL_SET_ANM);
            R(5) = R(5) + R(0);
            LFS(1, R(5) + 44);
            VCALL(12, 0x801530E8u);
            R(3) = R(29);
            R(4) = R(30);
            BL(0x801530F4u, hle_fn_80051D00);   /* daPlBase_c::startKimePoseVoice */
        } else if (CMPS(R(3), 1) != 0) {
            R(3) = 0;
            return;
        }
        if (CMPS(R(31), 0) != 0) {
            NV_R(28, gm_u32(R(31) + 4));
            LFS(1, F_50);
            R(3) = R(28) + 40;
            BL(0x8015310Cu, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(28);
                R(4) = 1;
                BL(0x80153120u, hle_setHeadID__11dMarioMdl_cFQ211dMarioMdl_c10HeadType_e);
            }
            R(3) = gm_u32(R(31) + 4);
            LFS(1, F_130);
            R(3) = R(3) + 40;
            BL(0x80153130u, hle_querySomething__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(28);
                R(4) = 0;
                BL(0x80153144u, hle_setHeadID__11dMarioMdl_cFQ211dMarioMdl_c10HeadType_e);
            }
        }
    }
    R(3) = gm_u32(R(29) + YO_MDL);
    R(3) = R(3) + MDL_ANM;
    BL(0x80153150u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29);
        R(4) = STATUS_6C;
        BL(0x80153164u, hle_clearFlag__10daPlBase_cFi);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}
/* 0x80153190: daYoshi_c::isSpinLiftUpEnable() */
static void yo_isSpinLiftUpEnable(GM_CTX) {
    R(3) = 0;
}
/* 0x801531A0: daYoshi_c::getHeadTopPosP() */
static void yo_getHeadTopPosP(GM_CTX) {
    I2_FN(0x801531A0u);
    BL(0x801531B0u, hle_fn_80056E30);
    R(3) = R(3) + 192;
}
/* 0x801531D0: daYoshi_c::getFootBgPointData() */
static void yo_getFootBgPointData(GM_CTX) {
    hle_fn_801515C0(ctx, base);   /* yo_getBgPointData */
}
/* 0x801531E0: daYoshi_c::getWallBgPointData() */
static void yo_getWallBgPointData(GM_CTX) {
    I2_FN(0x801531E0u);
    BL(0x801531F0u, hle_fn_801515C0);   /* yo_getBgPointData */
    R(3) = R(3) + 32;
}
/* 0x80153210: daYoshi_c::getHeadBgPointData() */
static void yo_getHeadBgPointData(GM_CTX) {
    I2_FN(0x80153210u);
    BL(0x80153220u, hle_fn_801515C0);   /* yo_getBgPointData */
    R(3) = R(3) + 16;
}
/* 0x80153240: sFStateFct_c<daYoshi_c>::build() */
static void yo_stfct_build(GM_CTX) {
    I2_FN(0x80153240u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31));
    R(12) = gm_u32(R(12) + 12);
    VCALL(12, 0x80153270u);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    }
}
/* 0x801532A0: sFStateFct_c<daYoshi_c>::dispose() */
static void yo_stfct_dispose(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4), R(0));
}
/* 0x801532B0: sFState_c<daYoshi_c>::initialize() */
static void yo_state_initialize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x801532D0: sFState_c<daYoshi_c>::execute() */
static void yo_state_execute(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x801532F0: sFState_c<daYoshi_c>::finalize() */
static void yo_state_finalize(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80153310: sFStateMgr_c<daYoshi_c>::initializeState() */
static void yo_stmgr_initializeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80153320: sFStateMgr_c<daYoshi_c>::finalizeState() */
static void yo_stmgr_finalizeState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80153330: sFStateMgr_c<daYoshi_c>::refreshState() */
static void yo_stmgr_refreshState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80153340: sFStateMgr_c<daYoshi_c>::getState() */
static void yo_stmgr_getState(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80153350: sFStateMgr_c<daYoshi_c>::getNewStateID() */
static void yo_stmgr_getNewStateID(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80153360: sFStateMgr_c<daYoshi_c>::getOldStateID() */
static void yo_stmgr_getOldStateID(GM_CTX) {
    LWZU(12, 3, R(3) + 24);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80153400: the static init: the state IDs */
static void yo_sinit(GM_CTX) {
    I2_FN(0x80153400u); R11_AT(736);
    const gptr sp = gm_frame_sp;
    NV_R(26, G_PROFILE_YOSHI);
    R(3) = PMF_ALONE_WAIT;
    NV_R(23, gm_u32(PMF_ALONE_WAIT));
    R(6) = G_PROFILE_YOSHI + 1548;
    R(5) = G_PROFILE_YOSHI + 1560;
    R(12) = gm_u32(G_PROFILE_YOSHI + 1540);
    NV_R(27, D_80376AB8);
    R(11) = gm_u32(G_PROFILE_YOSHI + 1544);
    R(4) = G_PROFILE_YOSHI + 2220;
    R(10) = gm_u32(G_PROFILE_YOSHI + 1548);
    R(3) = SID_ALONE_WAIT;
    R(9) = gm_u32(G_PROFILE_YOSHI + 1552);
    R(8) = gm_u32(G_PROFILE_YOSHI + 1556);
    R(7) = gm_u32(G_PROFILE_YOSHI + 1560);
    R(6) = gm_u32(G_PROFILE_YOSHI + 1564);
    R(0) = gm_u32(G_PROFILE_YOSHI + 1568);
    gm_set_u32(sp + 656, R(23));
    gm_set_u32(sp + 660, R(12));
    gm_set_u32(sp + 664, R(11));
    gm_set_u32(sp + 668, R(10));
    gm_set_u32(sp + 672, R(9));
    gm_set_u32(sp + 676, R(8));
    gm_set_u32(sp + 680, R(7));
    gm_set_u32(sp + 684, R(6));
    gm_set_u32(sp + 688, R(0));
    BL(0x80153484u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_ALONE_WAIT;
    NV_R(23, gm_u32(sp + 680));
    NV_R(28, VTBL_SF_STATE_ID_DA_YOSHI);
    R(12) = gm_u32(sp + 684);
    NV_R(29, GM_HA(FN_80154300));
    R(11) = gm_u32(sp + 688);
    R(4) = FN_80154300;
    R(10) = gm_u32(sp + 668);
    R(5) = D_80376AB8;
    R(9) = gm_u32(sp + 672);
    R(8) = gm_u32(sp + 676);
    R(7) = gm_u32(sp + 656);
    R(6) = gm_u32(sp + 660);
    R(0) = gm_u32(sp + 664);
    gm_set_u32(SID_ALONE_WAIT, R(28));
    gm_set_u32(D_80376AB8 + 28, R(23));
    gm_set_u32(D_80376AB8 + 32, R(12));
    gm_set_u32(D_80376AB8 + 36, R(11));
    gm_set_u32(D_80376AB8 + 40, R(10));
    gm_set_u32(D_80376AB8 + 44, R(9));
    gm_set_u32(D_80376AB8 + 48, R(8));
    gm_set_u32(D_80376AB8 + 52, R(7));
    gm_set_u32(D_80376AB8 + 56, R(6));
    gm_set_u32(D_80376AB8 + 60, R(0));
    BL(0x801534ECu, __register_global_object_802DC780);
    R(3) = PMF_BLOCK_OUT;
    R(6) = G_PROFILE_YOSHI + 1584;
    R(5) = G_PROFILE_YOSHI + 1596;
    NV_R(23, gm_u32(PMF_BLOCK_OUT));
    R(12) = gm_u32(G_PROFILE_YOSHI + 1576);
    R(4) = G_PROFILE_YOSHI + 2252;
    R(11) = gm_u32(G_PROFILE_YOSHI + 1580);
    R(3) = SID_BLOCK_OUT;
    R(10) = gm_u32(G_PROFILE_YOSHI + 1584);
    R(9) = gm_u32(G_PROFILE_YOSHI + 1588);
    R(8) = gm_u32(G_PROFILE_YOSHI + 1592);
    R(7) = gm_u32(G_PROFILE_YOSHI + 1596);
    R(6) = gm_u32(G_PROFILE_YOSHI + 1600);
    R(0) = gm_u32(G_PROFILE_YOSHI + 1604);
    gm_set_u32(sp + 620, R(23));
    gm_set_u32(sp + 624, R(12));
    gm_set_u32(sp + 628, R(11));
    gm_set_u32(sp + 632, R(10));
    gm_set_u32(sp + 636, R(9));
    gm_set_u32(sp + 640, R(8));
    gm_set_u32(sp + 644, R(7));
    gm_set_u32(sp + 648, R(6));
    gm_set_u32(sp + 652, R(0));
    BL(0x8015354Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_BLOCK_OUT;
    NV_R(23, gm_u32(sp + 644));
    R(12) = gm_u32(sp + 648);
    R(4) = FN_80154300;
    R(11) = gm_u32(sp + 652);
    R(5) = D_80376AB8 + 64;
    R(10) = gm_u32(sp + 632);
    R(9) = gm_u32(sp + 636);
    R(8) = gm_u32(sp + 640);
    R(7) = gm_u32(sp + 620);
    R(6) = gm_u32(sp + 624);
    R(0) = gm_u32(sp + 628);
    gm_set_u32(SID_BLOCK_OUT, R(28));
    gm_set_u32(D_80376AB8 + 92, R(23));
    gm_set_u32(D_80376AB8 + 96, R(12));
    gm_set_u32(D_80376AB8 + 100, R(11));
    gm_set_u32(D_80376AB8 + 104, R(10));
    gm_set_u32(D_80376AB8 + 108, R(9));
    gm_set_u32(D_80376AB8 + 112, R(8));
    gm_set_u32(D_80376AB8 + 116, R(7));
    gm_set_u32(D_80376AB8 + 120, R(6));
    gm_set_u32(D_80376AB8 + 124, R(0));
    BL(0x801535A8u, __register_global_object_802DC780);
    R(3) = PMF_DAMAGE_RUN;
    R(6) = G_PROFILE_YOSHI + 1620;
    R(5) = G_PROFILE_YOSHI + 1632;
    NV_R(23, gm_u32(PMF_DAMAGE_RUN));
    R(12) = gm_u32(G_PROFILE_YOSHI + 1612);
    R(4) = G_PROFILE_YOSHI + 2280;
    R(11) = gm_u32(G_PROFILE_YOSHI + 1616);
    R(3) = SID_DAMAGE_RUN;
    R(10) = gm_u32(G_PROFILE_YOSHI + 1620);
    R(9) = gm_u32(G_PROFILE_YOSHI + 1624);
    R(8) = gm_u32(G_PROFILE_YOSHI + 1628);
    R(7) = gm_u32(G_PROFILE_YOSHI + 1632);
    R(6) = gm_u32(G_PROFILE_YOSHI + 1636);
    R(0) = gm_u32(G_PROFILE_YOSHI + 1640);
    gm_set_u32(sp + 584, R(23));
    gm_set_u32(sp + 588, R(12));
    gm_set_u32(sp + 592, R(11));
    gm_set_u32(sp + 596, R(10));
    gm_set_u32(sp + 600, R(9));
    gm_set_u32(sp + 604, R(8));
    gm_set_u32(sp + 608, R(7));
    gm_set_u32(sp + 612, R(6));
    gm_set_u32(sp + 616, R(0));
    BL(0x80153608u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_DAMAGE_RUN;
    NV_R(23, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = FN_80154300;
    R(11) = gm_u32(sp + 616);
    R(5) = D_80376AB8 + 128;
    R(10) = gm_u32(sp + 596);
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
    gm_set_u32(SID_DAMAGE_RUN, R(28));
    gm_set_u32(D_80376AB8 + 156, R(23));
    gm_set_u32(D_80376AB8 + 160, R(12));
    gm_set_u32(D_80376AB8 + 164, R(11));
    gm_set_u32(D_80376AB8 + 168, R(10));
    gm_set_u32(D_80376AB8 + 172, R(9));
    gm_set_u32(D_80376AB8 + 176, R(8));
    gm_set_u32(D_80376AB8 + 180, R(7));
    gm_set_u32(D_80376AB8 + 184, R(6));
    gm_set_u32(D_80376AB8 + 188, R(0));
    BL(0x80153664u, __register_global_object_802DC780);
    R(3) = PMF_START_RIDE_ON;
    R(6) = G_PROFILE_YOSHI + 1656;
    R(5) = G_PROFILE_YOSHI + 1668;
    NV_R(23, gm_u32(PMF_START_RIDE_ON));
    R(12) = gm_u32(G_PROFILE_YOSHI + 1648);
    R(4) = G_PROFILE_YOSHI + 2312;
    R(11) = gm_u32(G_PROFILE_YOSHI + 1652);
    R(3) = SID_START_RIDE_ON;
    R(10) = gm_u32(G_PROFILE_YOSHI + 1656);
    R(9) = gm_u32(G_PROFILE_YOSHI + 1660);
    R(8) = gm_u32(G_PROFILE_YOSHI + 1664);
    R(7) = gm_u32(G_PROFILE_YOSHI + 1668);
    R(6) = gm_u32(G_PROFILE_YOSHI + 1672);
    R(0) = gm_u32(G_PROFILE_YOSHI + 1676);
    gm_set_u32(sp + 548, R(23));
    gm_set_u32(sp + 552, R(12));
    gm_set_u32(sp + 556, R(11));
    gm_set_u32(sp + 560, R(10));
    gm_set_u32(sp + 564, R(9));
    gm_set_u32(sp + 568, R(8));
    gm_set_u32(sp + 572, R(7));
    gm_set_u32(sp + 576, R(6));
    gm_set_u32(sp + 580, R(0));
    BL(0x801536C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_START_RIDE_ON;
    NV_R(23, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = FN_80154300;
    R(11) = gm_u32(sp + 580);
    R(5) = D_80376AB8 + 192;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
    gm_set_u32(SID_START_RIDE_ON, R(28));
    gm_set_u32(D_80376AB8 + 220, R(23));
    gm_set_u32(D_80376AB8 + 224, R(12));
    gm_set_u32(D_80376AB8 + 228, R(11));
    gm_set_u32(D_80376AB8 + 232, R(10));
    gm_set_u32(D_80376AB8 + 236, R(9));
    gm_set_u32(D_80376AB8 + 240, R(8));
    gm_set_u32(D_80376AB8 + 244, R(7));
    gm_set_u32(D_80376AB8 + 248, R(6));
    gm_set_u32(D_80376AB8 + 252, R(0));
    BL(0x80153720u, __register_global_object_802DC780);
    R(5) = PMF_WALK;
    R(4) = G_PROFILE_YOSHI + 1692;
    R(3) = G_PROFILE_YOSHI + 1704;
    R(11) = gm_u32(PMF_WALK);
    R(10) = gm_u32(G_PROFILE_YOSHI + 1684);
    NV_R(30, G_PROFILE_YOSHI + 2344);
    R(9) = gm_u32(G_PROFILE_YOSHI + 1688);
    R(8) = gm_u32(G_PROFILE_YOSHI + 1692);
    R(7) = gm_u32(G_PROFILE_YOSHI + 1696);
    R(6) = gm_u32(G_PROFILE_YOSHI + 1700);
    R(5) = gm_u32(G_PROFILE_YOSHI + 1704);
    R(4) = gm_u32(G_PROFILE_YOSHI + 1708);
    R(0) = gm_u32(G_PROFILE_YOSHI + 1712);
    gm_set_u32(sp + 512, R(11));
    gm_set_u32(sp + 516, R(10));
    gm_set_u32(sp + 520, R(9));
    gm_set_u32(sp + 524, R(8));
    gm_set_u32(sp + 528, R(7));
    gm_set_u32(sp + 532, R(6));
    gm_set_u32(sp + 536, R(5));
    gm_set_u32(sp + 540, R(4));
    gm_set_u32(sp + 544, R(0));
    BL(0x8015377Cu, hle_fn_80154460);
    NV_R(24, R(3));
    R(4) = R(30);
    R(3) = SID_WALK;
    BL(0x8015378Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_WALK;
    NV_R(23, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(11) = gm_u32(sp + 544);
    NV_R(30, VTBL_SF_STATE_VID_DA_YOSHI);
    R(10) = gm_u32(sp + 524);
    NV_R(31, GM_HA(FN_80154360));
    R(9) = gm_u32(sp + 528);
    R(4) = FN_80154360;
    R(8) = gm_u32(sp + 532);
    R(5) = D_80376AB8 + 256;
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
    gm_set_u32(D_80376AB8 + 280, R(23));
    gm_set_u32(D_80376AB8 + 284, R(12));
    gm_set_u32(D_80376AB8 + 288, R(11));
    gm_set_u32(D_80376AB8 + 292, R(10));
    gm_set_u32(D_80376AB8 + 296, R(9));
    gm_set_u32(D_80376AB8 + 300, R(8));
    gm_set_u32(D_80376AB8 + 304, R(7));
    gm_set_u32(D_80376AB8 + 308, R(6));
    gm_set_u32(D_80376AB8 + 312, R(0));
    gm_set_u32(SID_WALK, R(30));
    gm_set_u32(D_80376AB8 + 316, R(24));
    BL(0x801537F8u, __register_global_object_802DC780);
    R(5) = PMF_JUMP;
    R(4) = G_PROFILE_YOSHI + 1728;
    R(3) = G_PROFILE_YOSHI + 1740;
    R(11) = gm_u32(PMF_JUMP);
    R(10) = gm_u32(G_PROFILE_YOSHI + 1720);
    NV_R(25, G_PROFILE_YOSHI + 2368);
    R(9) = gm_u32(G_PROFILE_YOSHI + 1724);
    R(8) = gm_u32(G_PROFILE_YOSHI + 1728);
    R(7) = gm_u32(G_PROFILE_YOSHI + 1732);
    R(6) = gm_u32(G_PROFILE_YOSHI + 1736);
    R(5) = gm_u32(G_PROFILE_YOSHI + 1740);
    R(4) = gm_u32(G_PROFILE_YOSHI + 1744);
    R(0) = gm_u32(G_PROFILE_YOSHI + 1748);
    gm_set_u32(sp + 476, R(11));
    gm_set_u32(sp + 480, R(10));
    gm_set_u32(sp + 484, R(9));
    gm_set_u32(sp + 488, R(8));
    gm_set_u32(sp + 492, R(7));
    gm_set_u32(sp + 496, R(6));
    gm_set_u32(sp + 500, R(5));
    gm_set_u32(sp + 504, R(4));
    gm_set_u32(sp + 508, R(0));
    BL(0x80153854u, hle_fn_80154450);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = SID_JUMP;
    BL(0x80153864u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_JUMP;
    NV_R(23, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = FN_80154360;
    R(11) = gm_u32(sp + 508);
    R(5) = D_80376AB8 + 320;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(D_80376AB8 + 344, R(23));
    gm_set_u32(D_80376AB8 + 348, R(12));
    gm_set_u32(D_80376AB8 + 352, R(11));
    gm_set_u32(D_80376AB8 + 356, R(10));
    gm_set_u32(D_80376AB8 + 360, R(9));
    gm_set_u32(D_80376AB8 + 364, R(8));
    gm_set_u32(D_80376AB8 + 368, R(7));
    gm_set_u32(D_80376AB8 + 372, R(6));
    gm_set_u32(D_80376AB8 + 376, R(0));
    gm_set_u32(SID_JUMP, R(30));
    gm_set_u32(D_80376AB8 + 380, R(24));
    BL(0x801538C4u, __register_global_object_802DC780);
    R(5) = PMF_FALL;
    R(4) = G_PROFILE_YOSHI + 1764;
    R(3) = G_PROFILE_YOSHI + 1776;
    R(11) = gm_u32(PMF_FALL);
    R(10) = gm_u32(G_PROFILE_YOSHI + 1756);
    NV_R(25, G_PROFILE_YOSHI + 2392);
    R(9) = gm_u32(G_PROFILE_YOSHI + 1760);
    R(8) = gm_u32(G_PROFILE_YOSHI + 1764);
    R(7) = gm_u32(G_PROFILE_YOSHI + 1768);
    R(6) = gm_u32(G_PROFILE_YOSHI + 1772);
    R(5) = gm_u32(G_PROFILE_YOSHI + 1776);
    R(4) = gm_u32(G_PROFILE_YOSHI + 1780);
    R(0) = gm_u32(G_PROFILE_YOSHI + 1784);
    gm_set_u32(sp + 440, R(11));
    gm_set_u32(sp + 444, R(10));
    gm_set_u32(sp + 448, R(9));
    gm_set_u32(sp + 452, R(8));
    gm_set_u32(sp + 456, R(7));
    gm_set_u32(sp + 460, R(6));
    gm_set_u32(sp + 464, R(5));
    gm_set_u32(sp + 468, R(4));
    gm_set_u32(sp + 472, R(0));
    BL(0x80153920u, hle_fn_80154440);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = SID_FALL;
    BL(0x80153930u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_FALL;
    NV_R(23, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = FN_80154360;
    R(11) = gm_u32(sp + 472);
    R(5) = D_80376AB8 + 384;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(D_80376AB8 + 408, R(23));
    gm_set_u32(D_80376AB8 + 412, R(12));
    gm_set_u32(D_80376AB8 + 416, R(11));
    gm_set_u32(D_80376AB8 + 420, R(10));
    gm_set_u32(D_80376AB8 + 424, R(9));
    gm_set_u32(D_80376AB8 + 428, R(8));
    gm_set_u32(D_80376AB8 + 432, R(7));
    gm_set_u32(D_80376AB8 + 436, R(6));
    gm_set_u32(D_80376AB8 + 440, R(0));
    gm_set_u32(SID_FALL, R(30));
    gm_set_u32(D_80376AB8 + 444, R(24));
    BL(0x80153990u, __register_global_object_802DC780);
    R(5) = PMF_LAND;
    R(4) = G_PROFILE_YOSHI + 1800;
    R(3) = G_PROFILE_YOSHI + 1812;
    R(11) = gm_u32(PMF_LAND);
    R(10) = gm_u32(G_PROFILE_YOSHI + 1792);
    NV_R(25, G_PROFILE_YOSHI + 2416);
    R(9) = gm_u32(G_PROFILE_YOSHI + 1796);
    R(8) = gm_u32(G_PROFILE_YOSHI + 1800);
    R(7) = gm_u32(G_PROFILE_YOSHI + 1804);
    R(6) = gm_u32(G_PROFILE_YOSHI + 1808);
    R(5) = gm_u32(G_PROFILE_YOSHI + 1812);
    R(4) = gm_u32(G_PROFILE_YOSHI + 1816);
    R(0) = gm_u32(G_PROFILE_YOSHI + 1820);
    gm_set_u32(sp + 404, R(11));
    gm_set_u32(sp + 408, R(10));
    gm_set_u32(sp + 412, R(9));
    gm_set_u32(sp + 416, R(8));
    gm_set_u32(sp + 420, R(7));
    gm_set_u32(sp + 424, R(6));
    gm_set_u32(sp + 428, R(5));
    gm_set_u32(sp + 432, R(4));
    gm_set_u32(sp + 436, R(0));
    BL(0x801539ECu, hle_fn_80154430);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = SID_LAND;
    BL(0x801539FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_LAND;
    NV_R(23, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = FN_80154360;
    R(11) = gm_u32(sp + 436);
    R(5) = D_80376AB8 + 448;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32(D_80376AB8 + 472, R(23));
    gm_set_u32(D_80376AB8 + 476, R(12));
    gm_set_u32(D_80376AB8 + 480, R(11));
    gm_set_u32(D_80376AB8 + 484, R(10));
    gm_set_u32(D_80376AB8 + 488, R(9));
    gm_set_u32(D_80376AB8 + 492, R(8));
    gm_set_u32(D_80376AB8 + 496, R(7));
    gm_set_u32(D_80376AB8 + 500, R(6));
    gm_set_u32(D_80376AB8 + 504, R(0));
    gm_set_u32(SID_LAND, R(30));
    gm_set_u32(D_80376AB8 + 508, R(24));
    BL(0x80153A5Cu, __register_global_object_802DC780);
    R(5) = PMF_CROUCH;
    R(4) = G_PROFILE_YOSHI + 1836;
    R(3) = G_PROFILE_YOSHI + 1848;
    R(11) = gm_u32(PMF_CROUCH);
    R(10) = gm_u32(G_PROFILE_YOSHI + 1828);
    NV_R(25, G_PROFILE_YOSHI + 2440);
    R(9) = gm_u32(G_PROFILE_YOSHI + 1832);
    R(8) = gm_u32(G_PROFILE_YOSHI + 1836);
    R(7) = gm_u32(G_PROFILE_YOSHI + 1840);
    R(6) = gm_u32(G_PROFILE_YOSHI + 1844);
    R(5) = gm_u32(G_PROFILE_YOSHI + 1848);
    R(4) = gm_u32(G_PROFILE_YOSHI + 1852);
    R(0) = gm_u32(G_PROFILE_YOSHI + 1856);
    gm_set_u32(sp + 368, R(11));
    gm_set_u32(sp + 372, R(10));
    gm_set_u32(sp + 376, R(9));
    gm_set_u32(sp + 380, R(8));
    gm_set_u32(sp + 384, R(7));
    gm_set_u32(sp + 388, R(6));
    gm_set_u32(sp + 392, R(5));
    gm_set_u32(sp + 396, R(4));
    gm_set_u32(sp + 400, R(0));
    BL(0x80153AB8u, hle_fn_80154420);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = SID_CROUCH;
    BL(0x80153AC8u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_CROUCH;
    NV_R(23, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = FN_80154360;
    R(11) = gm_u32(sp + 400);
    R(5) = D_80376AB8 + 512;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(D_80376AB8 + 536, R(23));
    gm_set_u32(D_80376AB8 + 540, R(12));
    gm_set_u32(D_80376AB8 + 544, R(11));
    gm_set_u32(D_80376AB8 + 548, R(10));
    gm_set_u32(D_80376AB8 + 552, R(9));
    gm_set_u32(D_80376AB8 + 556, R(8));
    gm_set_u32(D_80376AB8 + 560, R(7));
    gm_set_u32(D_80376AB8 + 564, R(6));
    gm_set_u32(D_80376AB8 + 568, R(0));
    gm_set_u32(SID_CROUCH, R(30));
    gm_set_u32(D_80376AB8 + 572, R(24));
    BL(0x80153B28u, __register_global_object_802DC780);
    R(5) = PMF_SIT_JUMP;
    R(4) = G_PROFILE_YOSHI + 1872;
    R(3) = G_PROFILE_YOSHI + 1884;
    R(11) = gm_u32(PMF_SIT_JUMP);
    R(10) = gm_u32(G_PROFILE_YOSHI + 1864);
    NV_R(25, G_PROFILE_YOSHI + 2468);
    R(9) = gm_u32(G_PROFILE_YOSHI + 1868);
    R(8) = gm_u32(G_PROFILE_YOSHI + 1872);
    R(7) = gm_u32(G_PROFILE_YOSHI + 1876);
    R(6) = gm_u32(G_PROFILE_YOSHI + 1880);
    R(5) = gm_u32(G_PROFILE_YOSHI + 1884);
    R(4) = gm_u32(G_PROFILE_YOSHI + 1888);
    R(0) = gm_u32(G_PROFILE_YOSHI + 1892);
    gm_set_u32(sp + 332, R(11));
    gm_set_u32(sp + 336, R(10));
    gm_set_u32(sp + 340, R(9));
    gm_set_u32(sp + 344, R(8));
    gm_set_u32(sp + 348, R(7));
    gm_set_u32(sp + 352, R(6));
    gm_set_u32(sp + 356, R(5));
    gm_set_u32(sp + 360, R(4));
    gm_set_u32(sp + 364, R(0));
    BL(0x80153B84u, hle_fn_80154410);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = SID_SIT_JUMP;
    BL(0x80153B94u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_SIT_JUMP;
    NV_R(23, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = FN_80154360;
    R(11) = gm_u32(sp + 364);
    R(5) = D_80376AB8 + 576;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(D_80376AB8 + 600, R(23));
    gm_set_u32(D_80376AB8 + 604, R(12));
    gm_set_u32(D_80376AB8 + 608, R(11));
    gm_set_u32(D_80376AB8 + 612, R(10));
    gm_set_u32(D_80376AB8 + 616, R(9));
    gm_set_u32(D_80376AB8 + 620, R(8));
    gm_set_u32(D_80376AB8 + 624, R(7));
    gm_set_u32(D_80376AB8 + 628, R(6));
    gm_set_u32(D_80376AB8 + 632, R(0));
    gm_set_u32(SID_SIT_JUMP, R(30));
    gm_set_u32(D_80376AB8 + 636, R(24));
    BL(0x80153BF4u, __register_global_object_802DC780);
    R(5) = PMF_SLIP;
    R(4) = G_PROFILE_YOSHI + 1908;
    R(3) = G_PROFILE_YOSHI + 1920;
    R(11) = gm_u32(PMF_SLIP);
    R(10) = gm_u32(G_PROFILE_YOSHI + 1900);
    NV_R(25, G_PROFILE_YOSHI + 2496);
    R(9) = gm_u32(G_PROFILE_YOSHI + 1904);
    R(8) = gm_u32(G_PROFILE_YOSHI + 1908);
    R(7) = gm_u32(G_PROFILE_YOSHI + 1912);
    R(6) = gm_u32(G_PROFILE_YOSHI + 1916);
    R(5) = gm_u32(G_PROFILE_YOSHI + 1920);
    R(4) = gm_u32(G_PROFILE_YOSHI + 1924);
    R(0) = gm_u32(G_PROFILE_YOSHI + 1928);
    gm_set_u32(sp + 296, R(11));
    gm_set_u32(sp + 300, R(10));
    gm_set_u32(sp + 304, R(9));
    gm_set_u32(sp + 308, R(8));
    gm_set_u32(sp + 312, R(7));
    gm_set_u32(sp + 316, R(6));
    gm_set_u32(sp + 320, R(5));
    gm_set_u32(sp + 324, R(4));
    gm_set_u32(sp + 328, R(0));
    BL(0x80153C50u, hle_fn_80154400);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = SID_SLIP;
    BL(0x80153C60u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_SLIP;
    NV_R(23, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = FN_80154360;
    R(11) = gm_u32(sp + 328);
    R(5) = D_80376AB8 + 640;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(D_80376AB8 + 664, R(23));
    gm_set_u32(D_80376AB8 + 668, R(12));
    gm_set_u32(D_80376AB8 + 672, R(11));
    gm_set_u32(D_80376AB8 + 676, R(10));
    gm_set_u32(D_80376AB8 + 680, R(9));
    gm_set_u32(D_80376AB8 + 684, R(8));
    gm_set_u32(D_80376AB8 + 688, R(7));
    gm_set_u32(D_80376AB8 + 692, R(6));
    gm_set_u32(D_80376AB8 + 696, R(0));
    gm_set_u32(SID_SLIP, R(30));
    gm_set_u32(D_80376AB8 + 700, R(24));
    BL(0x80153CC0u, __register_global_object_802DC780);
    R(5) = PMF_TURN;
    R(4) = G_PROFILE_YOSHI + 1944;
    R(3) = G_PROFILE_YOSHI + 1956;
    R(11) = gm_u32(PMF_TURN);
    R(10) = gm_u32(G_PROFILE_YOSHI + 1936);
    NV_R(25, G_PROFILE_YOSHI + 2520);
    R(9) = gm_u32(G_PROFILE_YOSHI + 1940);
    R(8) = gm_u32(G_PROFILE_YOSHI + 1944);
    R(7) = gm_u32(G_PROFILE_YOSHI + 1948);
    R(6) = gm_u32(G_PROFILE_YOSHI + 1952);
    R(5) = gm_u32(G_PROFILE_YOSHI + 1956);
    R(4) = gm_u32(G_PROFILE_YOSHI + 1960);
    R(0) = gm_u32(G_PROFILE_YOSHI + 1964);
    gm_set_u32(sp + 260, R(11));
    gm_set_u32(sp + 264, R(10));
    gm_set_u32(sp + 268, R(9));
    gm_set_u32(sp + 272, R(8));
    gm_set_u32(sp + 276, R(7));
    gm_set_u32(sp + 280, R(6));
    gm_set_u32(sp + 284, R(5));
    gm_set_u32(sp + 288, R(4));
    gm_set_u32(sp + 292, R(0));
    BL(0x80153D1Cu, hle_fn_801543F0);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = SID_TURN;
    BL(0x80153D2Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_TURN;
    NV_R(23, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = FN_80154360;
    R(11) = gm_u32(sp + 292);
    R(5) = D_80376AB8 + 704;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(D_80376AB8 + 728, R(23));
    gm_set_u32(D_80376AB8 + 732, R(12));
    gm_set_u32(D_80376AB8 + 736, R(11));
    gm_set_u32(D_80376AB8 + 740, R(10));
    gm_set_u32(D_80376AB8 + 744, R(9));
    gm_set_u32(D_80376AB8 + 748, R(8));
    gm_set_u32(D_80376AB8 + 752, R(7));
    gm_set_u32(D_80376AB8 + 756, R(6));
    gm_set_u32(D_80376AB8 + 760, R(0));
    gm_set_u32(SID_TURN, R(30));
    gm_set_u32(D_80376AB8 + 764, R(24));
    BL(0x80153D8Cu, __register_global_object_802DC780);
    R(5) = PMF_HIP_ATTACK;
    R(4) = G_PROFILE_YOSHI + 1980;
    R(3) = G_PROFILE_YOSHI + 1992;
    R(11) = gm_u32(PMF_HIP_ATTACK);
    R(10) = gm_u32(G_PROFILE_YOSHI + 1972);
    NV_R(25, G_PROFILE_YOSHI + 2544);
    R(9) = gm_u32(G_PROFILE_YOSHI + 1976);
    R(8) = gm_u32(G_PROFILE_YOSHI + 1980);
    R(7) = gm_u32(G_PROFILE_YOSHI + 1984);
    R(6) = gm_u32(G_PROFILE_YOSHI + 1988);
    R(5) = gm_u32(G_PROFILE_YOSHI + 1992);
    R(4) = gm_u32(G_PROFILE_YOSHI + 1996);
    R(0) = gm_u32(G_PROFILE_YOSHI + 2000);
    gm_set_u32(sp + 224, R(11));
    gm_set_u32(sp + 228, R(10));
    gm_set_u32(sp + 232, R(9));
    gm_set_u32(sp + 236, R(8));
    gm_set_u32(sp + 240, R(7));
    gm_set_u32(sp + 244, R(6));
    gm_set_u32(sp + 248, R(5));
    gm_set_u32(sp + 252, R(4));
    gm_set_u32(sp + 256, R(0));
    BL(0x80153DE8u, hle_fn_801543E0);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = SID_HIP_ATTACK;
    BL(0x80153DF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_HIP_ATTACK;
    NV_R(23, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = FN_80154360;
    R(11) = gm_u32(sp + 256);
    R(5) = D_80376AB8 + 768;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(D_80376AB8 + 792, R(23));
    gm_set_u32(D_80376AB8 + 796, R(12));
    gm_set_u32(D_80376AB8 + 800, R(11));
    gm_set_u32(D_80376AB8 + 804, R(10));
    gm_set_u32(D_80376AB8 + 808, R(9));
    gm_set_u32(D_80376AB8 + 812, R(8));
    gm_set_u32(D_80376AB8 + 816, R(7));
    gm_set_u32(D_80376AB8 + 820, R(6));
    gm_set_u32(D_80376AB8 + 824, R(0));
    gm_set_u32(SID_HIP_ATTACK, R(30));
    gm_set_u32(D_80376AB8 + 828, R(24));
    BL(0x80153E58u, __register_global_object_802DC780);
    R(5) = PMF_FUNSUI;
    R(4) = G_PROFILE_YOSHI + 2016;
    R(3) = G_PROFILE_YOSHI + 2028;
    R(11) = gm_u32(PMF_FUNSUI);
    R(10) = gm_u32(G_PROFILE_YOSHI + 2008);
    NV_R(25, G_PROFILE_YOSHI + 2576);
    R(9) = gm_u32(G_PROFILE_YOSHI + 2012);
    R(8) = gm_u32(G_PROFILE_YOSHI + 2016);
    R(7) = gm_u32(G_PROFILE_YOSHI + 2020);
    R(6) = gm_u32(G_PROFILE_YOSHI + 2024);
    R(5) = gm_u32(G_PROFILE_YOSHI + 2028);
    R(4) = gm_u32(G_PROFILE_YOSHI + 2032);
    R(0) = gm_u32(G_PROFILE_YOSHI + 2036);
    gm_set_u32(sp + 188, R(11));
    gm_set_u32(sp + 192, R(10));
    gm_set_u32(sp + 196, R(9));
    gm_set_u32(sp + 200, R(8));
    gm_set_u32(sp + 204, R(7));
    gm_set_u32(sp + 208, R(6));
    gm_set_u32(sp + 212, R(5));
    gm_set_u32(sp + 216, R(4));
    gm_set_u32(sp + 220, R(0));
    BL(0x80153EB4u, hle_fn_801543D0);
    NV_R(23, R(3));
    R(4) = R(25);
    R(3) = SID_FUNSUI;
    BL(0x80153EC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_FUNSUI;
    NV_R(24, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = FN_80154360;
    R(11) = gm_u32(sp + 220);
    R(5) = D_80376AB8 + 832;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(D_80376AB8 + 856, R(24));
    gm_set_u32(D_80376AB8 + 860, R(12));
    gm_set_u32(D_80376AB8 + 864, R(11));
    gm_set_u32(D_80376AB8 + 868, R(10));
    gm_set_u32(D_80376AB8 + 872, R(9));
    gm_set_u32(D_80376AB8 + 876, R(8));
    gm_set_u32(D_80376AB8 + 880, R(7));
    gm_set_u32(D_80376AB8 + 884, R(6));
    gm_set_u32(D_80376AB8 + 888, R(0));
    gm_set_u32(SID_FUNSUI, R(30));
    gm_set_u32(D_80376AB8 + 892, R(23));
    BL(0x80153F24u, __register_global_object_802DC780);
    R(5) = PMF_CLOUD;
    R(4) = G_PROFILE_YOSHI + 2052;
    R(3) = G_PROFILE_YOSHI + 2064;
    R(11) = gm_u32(PMF_CLOUD);
    R(10) = gm_u32(G_PROFILE_YOSHI + 2044);
    NV_R(25, G_PROFILE_YOSHI + 2604);
    R(9) = gm_u32(G_PROFILE_YOSHI + 2048);
    R(8) = gm_u32(G_PROFILE_YOSHI + 2052);
    R(7) = gm_u32(G_PROFILE_YOSHI + 2056);
    R(6) = gm_u32(G_PROFILE_YOSHI + 2060);
    R(5) = gm_u32(G_PROFILE_YOSHI + 2064);
    R(4) = gm_u32(G_PROFILE_YOSHI + 2068);
    R(0) = gm_u32(G_PROFILE_YOSHI + 2072);
    gm_set_u32(sp + 152, R(11));
    gm_set_u32(sp + 156, R(10));
    gm_set_u32(sp + 160, R(9));
    gm_set_u32(sp + 164, R(8));
    gm_set_u32(sp + 168, R(7));
    gm_set_u32(sp + 172, R(6));
    gm_set_u32(sp + 176, R(5));
    gm_set_u32(sp + 180, R(4));
    gm_set_u32(sp + 184, R(0));
    BL(0x80153F80u, hle_fn_801543C0);
    NV_R(24, R(3));
    R(4) = R(25);
    R(3) = SID_CLOUD;
    BL(0x80153F90u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_CLOUD;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = FN_80154360;
    R(11) = gm_u32(sp + 184);
    R(5) = D_80376AB8 + 896;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(D_80376AB8 + 920, R(25));
    gm_set_u32(D_80376AB8 + 924, R(12));
    gm_set_u32(D_80376AB8 + 928, R(11));
    gm_set_u32(D_80376AB8 + 932, R(10));
    gm_set_u32(D_80376AB8 + 936, R(9));
    gm_set_u32(D_80376AB8 + 940, R(8));
    gm_set_u32(D_80376AB8 + 944, R(7));
    gm_set_u32(D_80376AB8 + 948, R(6));
    gm_set_u32(D_80376AB8 + 952, R(0));
    gm_set_u32(SID_CLOUD, R(30));
    gm_set_u32(D_80376AB8 + 956, R(24));
    BL(0x80153FF0u, __register_global_object_802DC780);
    R(3) = PMF_EAT_NONE;
    R(6) = G_PROFILE_YOSHI + 2088;
    R(5) = G_PROFILE_YOSHI + 2100;
    NV_R(25, gm_u32(PMF_EAT_NONE));
    R(12) = gm_u32(G_PROFILE_YOSHI + 2080);
    R(4) = G_PROFILE_YOSHI + 2632;
    R(11) = gm_u32(G_PROFILE_YOSHI + 2084);
    R(3) = SID_EAT_NONE;
    R(10) = gm_u32(G_PROFILE_YOSHI + 2088);
    R(9) = gm_u32(G_PROFILE_YOSHI + 2092);
    R(8) = gm_u32(G_PROFILE_YOSHI + 2096);
    R(7) = gm_u32(G_PROFILE_YOSHI + 2100);
    R(6) = gm_u32(G_PROFILE_YOSHI + 2104);
    R(0) = gm_u32(G_PROFILE_YOSHI + 2108);
    gm_set_u32(sp + 116, R(25));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80154050u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_EAT_NONE;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = FN_80154300;
    R(11) = gm_u32(sp + 148);
    R(5) = D_80376AB8 + 960;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(SID_EAT_NONE, R(28));
    gm_set_u32(D_80376AB8 + 988, R(25));
    gm_set_u32(D_80376AB8 + 992, R(12));
    gm_set_u32(D_80376AB8 + 996, R(11));
    gm_set_u32(D_80376AB8 + 1000, R(10));
    gm_set_u32(D_80376AB8 + 1004, R(9));
    gm_set_u32(D_80376AB8 + 1008, R(8));
    gm_set_u32(D_80376AB8 + 1012, R(7));
    gm_set_u32(D_80376AB8 + 1016, R(6));
    gm_set_u32(D_80376AB8 + 1020, R(0));
    BL(0x801540ACu, __register_global_object_802DC780);
    R(3) = PMF_EAT;
    R(6) = G_PROFILE_YOSHI + 2124;
    R(5) = G_PROFILE_YOSHI + 2136;
    NV_R(25, gm_u32(PMF_EAT));
    R(12) = gm_u32(G_PROFILE_YOSHI + 2116);
    R(4) = G_PROFILE_YOSHI + 2660;
    R(11) = gm_u32(G_PROFILE_YOSHI + 2120);
    R(3) = SID_EAT;
    R(10) = gm_u32(G_PROFILE_YOSHI + 2124);
    R(9) = gm_u32(G_PROFILE_YOSHI + 2128);
    R(8) = gm_u32(G_PROFILE_YOSHI + 2132);
    R(7) = gm_u32(G_PROFILE_YOSHI + 2136);
    R(6) = gm_u32(G_PROFILE_YOSHI + 2140);
    R(0) = gm_u32(G_PROFILE_YOSHI + 2144);
    gm_set_u32(sp + 80, R(25));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x8015410Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_EAT;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = FN_80154300;
    R(11) = gm_u32(sp + 112);
    R(5) = D_80376AB8 + 1024;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(SID_EAT, R(28));
    gm_set_u32(D_80376AB8 + 1052, R(25));
    gm_set_u32(D_80376AB8 + 1056, R(12));
    gm_set_u32(D_80376AB8 + 1060, R(11));
    gm_set_u32(D_80376AB8 + 1064, R(10));
    gm_set_u32(D_80376AB8 + 1068, R(9));
    gm_set_u32(D_80376AB8 + 1072, R(8));
    gm_set_u32(D_80376AB8 + 1076, R(7));
    gm_set_u32(D_80376AB8 + 1080, R(6));
    gm_set_u32(D_80376AB8 + 1084, R(0));
    BL(0x80154168u, __register_global_object_802DC780);
    R(3) = PMF_EAT_OUT;
    R(6) = G_PROFILE_YOSHI + 2160;
    R(5) = G_PROFILE_YOSHI + 2172;
    NV_R(25, gm_u32(PMF_EAT_OUT));
    R(12) = gm_u32(G_PROFILE_YOSHI + 2152);
    R(4) = G_PROFILE_YOSHI + 2684;
    R(11) = gm_u32(G_PROFILE_YOSHI + 2156);
    R(3) = SID_EAT_OUT;
    R(10) = gm_u32(G_PROFILE_YOSHI + 2160);
    R(9) = gm_u32(G_PROFILE_YOSHI + 2164);
    R(8) = gm_u32(G_PROFILE_YOSHI + 2168);
    R(7) = gm_u32(G_PROFILE_YOSHI + 2172);
    R(6) = gm_u32(G_PROFILE_YOSHI + 2176);
    R(0) = gm_u32(G_PROFILE_YOSHI + 2180);
    gm_set_u32(sp + 44, R(25));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x801541C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_EAT_OUT;
    NV_R(25, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = FN_80154300;
    R(11) = gm_u32(sp + 76);
    R(5) = D_80376AB8 + 1088;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(SID_EAT_OUT, R(28));
    gm_set_u32(D_80376AB8 + 1116, R(25));
    gm_set_u32(D_80376AB8 + 1120, R(12));
    gm_set_u32(D_80376AB8 + 1124, R(11));
    gm_set_u32(D_80376AB8 + 1128, R(10));
    gm_set_u32(D_80376AB8 + 1132, R(9));
    gm_set_u32(D_80376AB8 + 1136, R(8));
    gm_set_u32(D_80376AB8 + 1140, R(7));
    gm_set_u32(D_80376AB8 + 1144, R(6));
    gm_set_u32(D_80376AB8 + 1148, R(0));
    BL(0x80154224u, __register_global_object_802DC780);
    R(3) = PMF_EAT_MOUTH;
    R(6) = G_PROFILE_YOSHI + 2196;
    R(5) = G_PROFILE_YOSHI + 2208;
    NV_R(25, gm_u32(PMF_EAT_MOUTH));
    R(12) = gm_u32(G_PROFILE_YOSHI + 2188);
    R(4) = G_PROFILE_YOSHI + 2712;
    R(11) = gm_u32(G_PROFILE_YOSHI + 2192);
    R(3) = SID_EAT_MOUTH;
    R(10) = gm_u32(G_PROFILE_YOSHI + 2196);
    R(9) = gm_u32(G_PROFILE_YOSHI + 2200);
    R(8) = gm_u32(G_PROFILE_YOSHI + 2204);
    R(7) = gm_u32(G_PROFILE_YOSHI + 2208);
    R(6) = gm_u32(G_PROFILE_YOSHI + 2212);
    R(0) = gm_u32(G_PROFILE_YOSHI + 2216);
    gm_set_u32(sp + 8, R(25));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80154284u, hle___ct__12dStateBase_cFPCc);
    R(3) = SID_EAT_MOUTH;
    NV_R(25, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = FN_80154300;
    R(11) = gm_u32(sp + 40);
    R(5) = D_80376AB8 + 1152;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(SID_EAT_MOUTH, R(28));
    gm_set_u32(D_80376AB8 + 1180, R(25));
    gm_set_u32(D_80376AB8 + 1184, R(12));
    gm_set_u32(D_80376AB8 + 1188, R(11));
    gm_set_u32(D_80376AB8 + 1192, R(10));
    gm_set_u32(D_80376AB8 + 1196, R(9));
    gm_set_u32(D_80376AB8 + 1200, R(8));
    gm_set_u32(D_80376AB8 + 1204, R(7));
    gm_set_u32(D_80376AB8 + 1208, R(6));
    gm_set_u32(D_80376AB8 + 1212, R(0));
    BL(0x801542E0u, __register_global_object_802DC780);
}
/* 0x801543C0: (by use): a leaf */
static void yo_543C0(GM_CTX) {
    R(3) = D_803545DC;
}
/* 0x801543D0: (by use): a leaf */
static void yo_543D0(GM_CTX) {
    R(3) = D_8035455C;
}
/* 0x801543E0: (by use): a leaf */
static void yo_543E0(GM_CTX) {
    R(3) = D_8035445C;
}
/* 0x801543F0: (by use): a leaf */
static void yo_543F0(GM_CTX) {
    R(3) = D_8035441C;
}
/* 0x80154400: (by use): a leaf */
static void yo_54400(GM_CTX) {
    R(3) = D_803543DC;
}
/* 0x80154410: (by use): a leaf */
static void yo_54410(GM_CTX) {
    R(3) = D_803542DC;
}
/* 0x80154420: (by use): a leaf */
static void yo_54420(GM_CTX) {
    R(3) = D_8035439C;
}
/* 0x80154430: (by use): a leaf */
static void yo_54430(GM_CTX) {
    R(3) = D_8035435C;
}
/* 0x80154440: (by use): a leaf */
static void yo_54440(GM_CTX) {
    R(3) = D_8035431C;
}
/* 0x80154450: (by use): a leaf */
static void yo_54450(GM_CTX) {
    R(3) = DPLAYER_STATEID_JUMP;
}
/* 0x80154460: (by use): a leaf */
static void yo_54460(GM_CTX) {
    R(3) = DPLAYER_STATEID_WALK;
}

/* ================================================================== the entry points (name, the memory it may change) */
GM_HLE_INT(fn_80040920, NOTHING) { yo_40920(GM_PASS); }
GM_HLE_INT(fn_80040930, NOTHING) { yo_40930(GM_PASS); }
GM_HLE_INT(fn_80040940, NOTHING) { yo_40940(GM_PASS); }
GM_HLE_INT(fn_80040950, NOTHING) { yo_40950(GM_PASS); }
GM_HLE_INT(fn_80040960, A(0), FB_SIZE) { yo_fb_create(GM_PASS); }
GM_HLE_INT(fn_80040AD0, NOTHING) { yo_40AD0(GM_PASS); }
GM_HLE_INT(fn_80040AE0, NOTHING) { yo_40AE0(GM_PASS); }
GM_HLE_INT(fn_80040AF0, NOTHING) { yo_40AF0(GM_PASS); }
GM_HLE_INT(fn_80040B00, A(0), FB_SIZE) { yo_fb_preExecute(GM_PASS); }
GM_HLE_INT(getStateID__sStateMgr_dActorState_c, NOTHING) { yo_stmgr_getStateID_40BC0(GM_PASS); }
GM_HLE_INT(fn_80040BD0, A(0), FB_SIZE) { yo_fb_execute(GM_PASS); }
GM_HLE_INT(fn_80040D70, NOTHING) { yo_40D70(GM_PASS); }
GM_HLE_INT(fn_80040D80, NOTHING) { yo_40D80(GM_PASS); }
GM_HLE_INT(fn_80040D90, A(0), FB_SIZE) { yo_fb_draw(GM_PASS); }
GM_HLE_INT(fn_80040DC0, A(0), FB_SIZE) { yo_fb_deleteReady(GM_PASS); }
GM_HLE_INT(fn_80040DD0, A(0), FB_SIZE) { yo_fb_doDelete(GM_PASS); }
GM_HLE_INT(fn_80040DE0, A(0), FB_SIZE) { yo_40DE0(GM_PASS); }
GM_HLE_INT(fn_80040E70, A(0), 576) { yo_40E70(GM_PASS); }
GM_HLE_INT(fn_80040EC0, A(0), FB_SIZE) { yo_40EC0(GM_PASS); }
GM_HLE_INT(fn_80040F10, A(0), FB_SIZE) { yo_fb_setEatTongue(GM_PASS); }
GM_HLE_INT(fn_80040F70, A(0), FB_SIZE) { yo_40F70(GM_PASS); }
GM_HLE_INT(fn_80040FF0, NOTHING) { yo_40FF0(GM_PASS); }
GM_HLE_INT(fn_80041000, A(0), 1036) { yo_41000(GM_PASS); }
GM_HLE_INT(fn_800410F0, A(0), 1036) { yo_410F0(GM_PASS); }
GM_HLE_INT(fn_800411D0, A(0), 1036) { yo_411D0(GM_PASS); }
GM_HLE_INT(fn_800412B0, A(0), FB_SIZE) { yo_fb_initializeState_Move(GM_PASS); }
GM_HLE_INT(fn_800412C0, A(0), FB_SIZE) { yo_fb_finalizeState_Move(GM_PASS); }
GM_HLE_INT(fn_800412D0, A(0), FB_SIZE) { yo_fb_executeState_Move(GM_PASS); }
GM_HLE_INT(fn_800412E0, A(0), FB_SIZE) { yo_fb_initializeState_EatIn(GM_PASS); }
GM_HLE_INT(fn_800412F0, A(0), FB_SIZE) { yo_fb_finalizeState_EatIn(GM_PASS); }
GM_HLE_INT(fn_80041300, A(0), FB_SIZE) { yo_fb_executeState_EatIn(GM_PASS); }
GM_HLE_INT(fn_80041330, A(0), FB_SIZE) { yo_fb_initializeState_EatNow(GM_PASS); }
GM_HLE_INT(fn_80041340, A(0), FB_SIZE) { yo_fb_finalizeState_EatNow(GM_PASS); }
GM_HLE_INT(fn_80041350, A(0), FB_SIZE) { yo_fb_executeState_EatNow(GM_PASS); }
GM_HLE_INT(fn_80041360, A(0), FB_SIZE) { yo_fb_initializeState_Kill(GM_PASS); }
GM_HLE_INT(fn_800413A0, A(0), FB_SIZE) { yo_fb_finalizeState_Kill(GM_PASS); }
GM_HLE_INT(fn_800413B0, A(0), FB_SIZE) { yo_fb_executeState_Kill(GM_PASS); }
GM_HLE_INT(fn_800413D0, NOTHING) { yo_413D0(GM_PASS); }
GM_HLE_INT(fn_800413E0, NOTHING) { yo_413E0(GM_PASS); }
GM_HLE_INT(fn_800413F0, A(0), FB_SIZE) { yo_fb_setEatTongueOff(GM_PASS); }
GM_HLE_INT(fn_80041400, A(0), FB_SIZE) { yo_fb_dt(GM_PASS); }
GM_HLE_INT(__dt__18dCircleLightMask_cFv, NOTHING) { yo_dt_414A0(GM_PASS); }
GM_HLE_INT(fn_800414E0, SID_FB_MOVE, 244) { yo_fb_sinit(GM_PASS); }
GM_HLE_INT(fn_8011A410, NOTHING) { yo_1A410(GM_PASS); }
GM_HLE_INT(fn_8011A450, NOTHING) { yo_1A450(GM_PASS); }
GM_HLE_INT(fn_8011A470, NOTHING) { yo_fp_build(GM_PASS); }
GM_HLE_INT(fn_8011A550, NOTHING) { yo_1A550(GM_PASS); }
GM_HLE_INT(fn_8011A560, NOTHING) { yo_1A560(GM_PASS); }
GM_HLE_INT(fn_8011A570, A(0), 1372) { yo_1A570(GM_PASS); }
GM_HLE_INT(fn_8011A5F0, A(0), 184) { yo_1A5F0(GM_PASS); }
GM_HLE_INT(fn_8011A680, A(0), 915) { yo_1A680(GM_PASS); }
GM_HLE_INT(fn_8011A7B0, NOTHING) { yo_1A7B0(GM_PASS); }
GM_HLE_INT(fn_8011A800, NOTHING) { yo_1A800(GM_PASS); }
GM_HLE_INT(fn_8011A8B0, A(1), 4) { yo_1A8B0(GM_PASS); }
GM_HLE_INT(fn_8011A970, NOTHING) { yo_1A970(GM_PASS); }
GM_HLE_INT(fn_8011AA50, A(0), 165) { yo_1AA50(GM_PASS); }
GM_HLE_INT(fn_8011AB50, A(0), FB_SIZE) { yo_fp_doDelete(GM_PASS); }
GM_HLE_INT(fn_8011ABB0, A(0), FB_SIZE) { yo_fp_initializeState_Move(GM_PASS); }
GM_HLE_INT(fn_8011ABC0, A(0), FB_SIZE) { yo_fp_finalizeState_Move(GM_PASS); }
GM_HLE_INT(fn_8011ABD0, A(0), FB_SIZE) { yo_fp_executeState_Move(GM_PASS); }
GM_HLE_INT(fn_8011AD90, A(0), FB_SIZE) { yo_1AD90(GM_PASS); }
GM_HLE_INT(fn_8011AE20, A(0), FB_SIZE) { yo_1AE20(GM_PASS); }
GM_HLE_INT(fn_8011AE80, A(0), FB_SIZE) { yo_1AE80(GM_PASS); }
GM_HLE_INT(fn_8011AE90, A(0), FB_SIZE) { yo_1AE90(GM_PASS); }
GM_HLE_INT(isFireBallEnable__19daFireBall_Player_cFiQ219daFireBall_Player_c12CreateKind_e, NOTHING) { yo_fp_isFireBallEnable(GM_PASS); }
GM_HLE_INT(fn_8011AF70, A(0), FB_SIZE) { yo_fp_dt(GM_PASS); }
GM_HLE_INT(fn_8011B020, SID_FP_MOVE, 52) { yo_fp_sinit(GM_PASS); }
GM_HLE_INT(fn_8011B210, NOTHING) { yo_1B210(GM_PASS); }
GM_HLE_INT(fn_801232B0, NOTHING) { yo_ice_build(GM_PASS); }
GM_HLE_INT(fn_80123330, A(0), ICE_SIZE) { yo_ice_create(GM_PASS); }
GM_HLE_INT(fn_801235E0, A(0), ICE_SIZE) { yo_ice_execute(GM_PASS); }
GM_HLE_INT(fn_80123690, A(0), ICE_SIZE) { yo_ice_draw(GM_PASS); }
GM_HLE_INT(fn_801236C0, A(0), ICE_SIZE) { yo_ice_deleteReady(GM_PASS); }
GM_HLE_INT(fn_801236D0, A(0), ICE_SIZE) { yo_ice_doDelete(GM_PASS); }
GM_HLE_INT(fn_80123740, A(0), ICE_SIZE) { yo_ice_checkInitVanish(GM_PASS); }
GM_HLE_INT(fn_801237F0, A(0), ICE_SIZE, A(1), 4) { yo_ice_checkInitLine(GM_PASS); }
GM_HLE_INT(fn_801238B0, A(0), ICE_SIZE) { yo_ice_lightProc(GM_PASS); }
GM_HLE_INT(fn_80123910, A(0), ICE_SIZE) { yo_ice_setEatTongue(GM_PASS); }
GM_HLE_INT(fn_80123970, A(0), ICE_SIZE) { yo_ice_bgCheck(GM_PASS); }
GM_HLE_INT(fn_80123A00, A(0), ICE_SIZE) { yo_ice_setDeleteEffect(GM_PASS); }
GM_HLE_INT(fn_80123A10, A(0), CC_SIZE, A(1), CC_SIZE) { yo_ice_ccCallback(GM_PASS); }
GM_HLE_INT(fn_80123B70, A(0), ICE_SIZE) { yo_ice_chgZpos(GM_PASS); }
GM_HLE_INT(fn_80123C00, A(0), ICE_SIZE) { yo_ice_cullCheck(GM_PASS); }
GM_HLE_INT(fn_80123C60, A(0), ICE_SIZE) { yo_ice_eatMove(GM_PASS); }
GM_HLE_INT(fn_80123CA0, A(0), ICE_SIZE) { yo_ice_checkDeleteBg(GM_PASS); }
GM_HLE_INT(fn_80123D70, A(0), ICE_SIZE) { yo_ice_waterlineCheck(GM_PASS); }
GM_HLE_INT(fn_80123E60, A(0), ICE_SIZE) { yo_ice_waterSplash(GM_PASS); }
GM_HLE_INT(fn_80123F30, A(0), ICE_SIZE) { yo_ice_yoganSplash(GM_PASS); }
GM_HLE_INT(fn_80123FF0, A(0), ICE_SIZE) { yo_ice_poisonSplash(GM_PASS); }
GM_HLE_INT(fn_801240B0, A(0), ICE_SIZE) { yo_ice_initializeState_FireMove(GM_PASS); }
GM_HLE_INT(fn_801240F0, A(0), ICE_SIZE) { yo_ice_finalizeState_FireMove(GM_PASS); }
GM_HLE_INT(fn_80124100, A(0), ICE_SIZE) { yo_ice_executeState_FireMove(GM_PASS); }
GM_HLE_INT(fn_80124250, A(0), ICE_SIZE) { yo_ice_initializeState_Move(GM_PASS); }
GM_HLE_INT(fn_80124330, A(0), ICE_SIZE) { yo_ice_finalizeState_Move(GM_PASS); }
GM_HLE_INT(fn_80124340, A(0), ICE_SIZE) { yo_ice_executeState_Move(GM_PASS); }
GM_HLE_INT(fn_801244B0, A(0), ICE_SIZE) { yo_ice_initializeState_EatIn(GM_PASS); }
GM_HLE_INT(fn_801244C0, A(0), ICE_SIZE) { yo_ice_finalizeState_EatIn(GM_PASS); }
GM_HLE_INT(fn_801244D0, A(0), ICE_SIZE) { yo_ice_executeState_EatIn(GM_PASS); }
GM_HLE_INT(fn_80124530, A(0), ICE_SIZE) { yo_ice_initializeState_EatNow(GM_PASS); }
GM_HLE_INT(fn_80124540, A(0), ICE_SIZE) { yo_ice_finalizeState_EatNow(GM_PASS); }
GM_HLE_INT(fn_80124550, A(0), ICE_SIZE) { yo_ice_executeState_EatNow(GM_PASS); }
GM_HLE_INT(fn_80124560, A(0), ICE_SIZE) { yo_ice_initializeState_Kill(GM_PASS); }
GM_HLE_INT(fn_801245A0, A(0), ICE_SIZE) { yo_ice_finalizeState_Kill(GM_PASS); }
GM_HLE_INT(fn_801245B0, A(0), ICE_SIZE) { yo_ice_executeState_Kill(GM_PASS); }
GM_HLE_INT(fn_801245C0, NOTHING) { yo_ice_isIceBallEnable(GM_PASS); }
GM_HLE_INT(fn_80124610, A(0), ICE_SIZE) { yo_ice_dt(GM_PASS); }
GM_HLE_INT(fn_80124680, SID_ICE_FIRE_MOVE, 304) { yo_ice_sinit(GM_PASS); }
GM_HLE_INT(fn_8014B2C0, NOTHING) { yo_build(GM_PASS); }
GM_HLE_INT(fn_8014B2F0, A(0), YO_SIZE) { yo_ct(GM_PASS); }
GM_HLE_INT(fn_8014B430, NOTHING) { yo_state_dt(GM_PASS); }
GM_HLE_INT(fn_8014B470, NOTHING) { yo_stfct_dt(GM_PASS); }
GM_HLE_INT(fn_8014B4B0, NOTHING) { yo_stmgrb_dt(GM_PASS); }
GM_HLE_INT(fn_8014B510, NOTHING) { yo_stmgr_dt(GM_PASS); }
GM_HLE_INT(fn_8014B580, A(0), YO_SIZE) { yo_dt_4B580(GM_PASS); }
GM_HLE_INT(fn_8014B670, A(0), YO_SIZE) { yo_create(GM_PASS); }
GM_HLE_INT(fn_8014B850, A(0), YO_SIZE) { yo_doDelete(GM_PASS); }
GM_HLE_INT(fn_8014B8C0, A(0), YO_SIZE) { yo_selftest(GM_PASS); yo_preExecute(GM_PASS); }
GM_HLE_INT(YoshiStateOrig, A(0), YO_SIZE) { yo_changeState(GM_PASS); }
GM_HLE_INT(fn_8014BA10, A(0), YO_SIZE) { yo_getMukiAngle(GM_PASS); }
GM_HLE_INT(fn_8014BA20, A(0), YO_SIZE) { yo_turnAngle(GM_PASS); }
GM_HLE_INT(fn_8014BAE0, A(0), YO_SIZE) { yo_initializeState_AloneWait(GM_PASS); }
GM_HLE_INT(fn_8014BBE0, A(0), YO_SIZE) { yo_finalizeState_AloneWait(GM_PASS); }
GM_HLE_INT(fn_8014BBF0, A(0), YO_SIZE) { yo_executeState_AloneWait(GM_PASS); }
GM_HLE_INT(fn_8014BE50, A(0), YO_SIZE) { yo_initializeState_BlockOut(GM_PASS); }
GM_HLE_INT(fn_8014BFB0, A(0), YO_SIZE) { yo_finalizeState_BlockOut(GM_PASS); }
GM_HLE_INT(fn_8014C020, A(0), YO_SIZE) { yo_executeState_BlockOut(GM_PASS); }
GM_HLE_INT(fn_8014C170, A(0), YO_SIZE) { yo_initializeState_DamageRun(GM_PASS); }
GM_HLE_INT(fn_8014C200, A(0), YO_SIZE) { yo_finalizeState_DamageRun(GM_PASS); }
GM_HLE_INT(fn_8014C240, A(0), YO_SIZE) { yo_executeState_DamageRun(GM_PASS); }
GM_HLE_INT(fn_8014C330, A(0), YO_SIZE) { yo_setRunSweatEffect(GM_PASS); }
GM_HLE_INT(fn_8014C3A0, A(0), YO_SIZE) { yo_initializeState_StartRideOn(GM_PASS); }
GM_HLE_INT(fn_8014C400, A(0), YO_SIZE) { yo_finalizeState_StartRideOn(GM_PASS); }
GM_HLE_INT(fn_8014C410, A(0), YO_SIZE) { yo_executeState_StartRideOn(GM_PASS); }
GM_HLE_INT(fn_8014C500, A(0), YO_SIZE) { yo_checkTurnEnd(GM_PASS); }
GM_HLE_INT(fn_8014C570, A(0), YO_SIZE) { yo_checkWalkNextAction(GM_PASS); }
GM_HLE_INT(fn_8014C690, A(0), YO_SIZE) { yo_initializeState_Walk(GM_PASS); }
GM_HLE_INT(fn_8014C730, A(0), YO_SIZE) { yo_finalizeState_Walk(GM_PASS); }
GM_HLE_INT(fn_8014C780, A(0), YO_SIZE) { yo_executeState_Walk(GM_PASS); }
GM_HLE_INT(fn_8014C8A0, A(0), YO_SIZE) { yo_walkActionInit_Wait(GM_PASS); }
GM_HLE_INT(fn_8014C8C0, A(0), YO_SIZE) { yo_walkAction_InitStopRun(GM_PASS); }
GM_HLE_INT(fn_8014C900, A(0), YO_SIZE) { yo_setWalkAction_Wait(GM_PASS); }
GM_HLE_INT(fn_8014C920, A(0), YO_SIZE) { yo_walkAction_Move(GM_PASS); }
GM_HLE_INT(fn_8014C930, A(0), YO_SIZE) { yo_setWalkActionAnm(GM_PASS); }
GM_HLE_INT(fn_8014CC30, A(0), YO_SIZE) { yo_setWaitActionAnm(GM_PASS); }
GM_HLE_INT(fn_8014CD70, A(0), YO_SIZE) { yo_4CD70(GM_PASS); }
GM_HLE_INT(fn_8014CDD0, A(0), YO_SIZE) { yo_setJumpSpeed(GM_PASS); }
GM_HLE_INT(fn_8014CEB0, A(0), YO_SIZE) { yo_setJumpAnm(GM_PASS); }
GM_HLE_INT(fn_8014CFD0, A(0), YO_SIZE) { yo_setFlutterEffect(GM_PASS); }
GM_HLE_INT(fn_8014D070, A(0), YO_SIZE) { yo_calcFlutterJump(GM_PASS); }
GM_HLE_INT(fn_8014D2D0, A(0), YO_SIZE) { yo_JumpMain(GM_PASS); }
GM_HLE_INT(fn_8014D4A0, A(0), YO_SIZE) { yo_initializeState_Jump(GM_PASS); }
GM_HLE_INT(fn_8014D5D0, A(0), YO_SIZE) { yo_finalizeState_Jump(GM_PASS); }
GM_HLE_INT(fn_8014D610, A(0), YO_SIZE) { yo_executeState_Jump(GM_PASS); }
GM_HLE_INT(fn_8014D670, A(0), YO_SIZE) { yo_checkFallStart(GM_PASS); }
GM_HLE_INT(fn_8014D6D0, A(0), YO_SIZE) { yo_initializeState_Fall(GM_PASS); }
GM_HLE_INT(fn_8014D720, A(0), YO_SIZE) { yo_finalizeState_Fall(GM_PASS); }
GM_HLE_INT(fn_8014D760, A(0), YO_SIZE) { yo_executeState_Fall(GM_PASS); }
GM_HLE_INT(fn_8014D7D0, A(0), YO_SIZE) { yo_initializeState_Land(GM_PASS); }
GM_HLE_INT(fn_8014D810, A(0), YO_SIZE) { yo_finalizeState_Land(GM_PASS); }
GM_HLE_INT(fn_8014D820, A(0), YO_SIZE) { yo_executeState_Land(GM_PASS); }
GM_HLE_INT(fn_8014D940, A(0), YO_SIZE) { yo_initializeState_SitJump(GM_PASS); }
GM_HLE_INT(fn_8014DA20, A(0), YO_SIZE) { yo_finalizeState_SitJump(GM_PASS); }
GM_HLE_INT(fn_8014DAB0, A(0), YO_SIZE) { yo_executeState_SitJump(GM_PASS); }
GM_HLE_INT(fn_8014DBB0, A(0), YO_SIZE) { yo_checkCrouchStart(GM_PASS); }
GM_HLE_INT(fn_8014DC60, A(0), YO_SIZE) { yo_initializeState_Crouch(GM_PASS); }
GM_HLE_INT(fn_8014DDA0, A(0), YO_SIZE) { yo_finalizeState_Crouch(GM_PASS); }
GM_HLE_INT(fn_8014DE00, A(0), YO_SIZE) { yo_executeState_Crouch(GM_PASS); }
GM_HLE_INT(fn_8014DEE0, A(0), YO_SIZE) { yo_setCancelCrouch(GM_PASS); }
GM_HLE_INT(fn_8014DEF0, A(0), YO_SIZE) { yo_setCrouchSmoke(GM_PASS); }
GM_HLE_INT(fn_8014DF60, A(0), YO_SIZE) { yo_CrouchMain(GM_PASS); }
GM_HLE_INT(fn_8014E040, A(0), YO_SIZE) { yo_initializeState_Slip(GM_PASS); }
GM_HLE_INT(fn_8014E050, A(0), YO_SIZE) { yo_finalizeState_Slip(GM_PASS); }
GM_HLE_INT(fn_8014E060, A(0), YO_SIZE) { yo_slipActionMove(GM_PASS); }
GM_HLE_INT(fn_8014E0D0, A(0), YO_SIZE) { yo_executeState_Slip(GM_PASS); }
GM_HLE_INT(fn_8014E0E0, A(0), YO_SIZE) { yo_setTurnSmoke(GM_PASS); }
GM_HLE_INT(fn_8014E130, A(0), YO_SIZE) { yo_calcTurnSpeed(GM_PASS); }
GM_HLE_INT(fn_8014E270, A(0), YO_SIZE) { yo_initializeState_Turn(GM_PASS); }
GM_HLE_INT(fn_8014E360, A(0), YO_SIZE) { yo_finalizeState_Turn(GM_PASS); }
GM_HLE_INT(fn_8014E370, A(0), YO_SIZE) { yo_executeState_Turn(GM_PASS); }
GM_HLE_INT(fn_8014E4E0, A(0), YO_SIZE) { yo_checkHipAttackStart(GM_PASS); }
GM_HLE_INT(fn_8014E570, A(0), YO_SIZE) { yo_setHipAttackOnEnemy(GM_PASS); }
GM_HLE_INT(fn_8014E620, A(0), YO_SIZE) { yo_initializeState_HipAttack(GM_PASS); }
GM_HLE_INT(fn_8014E660, A(0), YO_SIZE) { yo_finalizeState_HipAttack(GM_PASS); }
GM_HLE_INT(fn_8014E6A0, A(0), YO_SIZE) { yo_executeState_HipAttack(GM_PASS); }
GM_HLE_INT(fn_8014E6B0, A(0), YO_SIZE) { yo_initializeState_Cloud(GM_PASS); }
GM_HLE_INT(fn_8014E700, A(0), YO_SIZE) { yo_finalizeState_Cloud(GM_PASS); }
GM_HLE_INT(fn_8014E750, A(0), YO_SIZE) { yo_getCloudOffsetY(GM_PASS); }
GM_HLE_INT(fn_8014E760, A(0), YO_SIZE) { yo_setWaitAction(GM_PASS); }
GM_HLE_INT(fn_8014E7B0, A(0), YO_SIZE) { yo_setHipAttackReady(GM_PASS); }
GM_HLE_INT(fn_8014E820, A(0), YO_SIZE) { yo_executeState_Cloud(GM_PASS); }
GM_HLE_INT(fn_8014E910, A(0), YO_SIZE) { yo_initializeState_Funsui(GM_PASS); }
GM_HLE_INT(fn_8014E950, A(0), YO_SIZE) { yo_finalizeState_Funsui(GM_PASS); }
GM_HLE_INT(fn_8014E990, A(0), YO_SIZE) { yo_executeState_Funsui(GM_PASS); }
GM_HLE_INT(fn_8014E9A0, A(0), YO_SIZE) { yo_releaseFunsuiAction(GM_PASS); }
GM_HLE_INT(getPlayerRideOn__9daYoshi_cCFv, A(0), YO_SIZE) { yo_getPlayerRideOn(GM_PASS); }
GM_HLE_INT(checkRideOffAble__9daYoshi_cFv, A(0), YO_SIZE) { yo_checkRideOffAble(GM_PASS); }
GM_HLE_INT(setRideOffPlayer__9daYoshi_cFv, A(0), YO_SIZE) { yo_setRideOffPlayer(GM_PASS); }
GM_HLE_INT(fn_8014EC40, A(0), YO_SIZE) { yo_setRiderNo(GM_PASS); }
GM_HLE_INT(fn_8014ECE0, A(0), YO_SIZE) { yo_initializeEatState(GM_PASS); }
GM_HLE_INT(fn_8014ECF0, NOTHING) { yo_stmgr_executeState(GM_PASS); }
GM_HLE_INT(fn_8014ED00, A(0), YO_SIZE) { yo_changeEatState(GM_PASS); }
GM_HLE_INT(fn_8014ED20, NOTHING) { yo_stmgr_changeState(GM_PASS); }
GM_HLE_INT(fn_8014ED30, A(0), YO_SIZE) { yo_initializeState_EatNone(GM_PASS); }
GM_HLE_INT(fn_8014ED40, A(0), YO_SIZE) { yo_finalizeState_EatNone(GM_PASS); }
GM_HLE_INT(fn_8014ED50, A(0), YO_SIZE) { yo_executeState_EatNone(GM_PASS); }
GM_HLE_INT(fn_8014ED90, A(0), YO_SIZE, A(1), 880) { yo_setEatActor(GM_PASS); }
GM_HLE_INT(fn_8014EE10, A(0), YO_SIZE) { yo_checkEatStart(GM_PASS); }
GM_HLE_INT(fn_8014f030__9daYoshi_cFP7dAcPy_c, A(0), YO_SIZE) { yo_setFocedEatOutAction(GM_PASS); }
GM_HLE_INT(fn_8014EFA0, NOTHING) { yo_stmgr_getStateID_4EFA0(GM_PASS); }
GM_HLE_INT(fn_8014EFB0, A(0), YO_SIZE) { yo_cancelEat(GM_PASS); }
GM_HLE_INT(fn_8014F0C0, A(0), YO_SIZE) { yo_initializeState_Eat(GM_PASS); }
GM_HLE_INT(fn_8014F160, A(0), YO_SIZE) { yo_finalizeEat(GM_PASS); }
GM_HLE_INT(fn_8014F200, A(0), YO_SIZE) { yo_finalizeState_Eat(GM_PASS); }
GM_HLE_INT(fn_8014F290, A(0), YO_SIZE) { yo_calcHitStop(GM_PASS); }
GM_HLE_INT(fn_8014F3D0, A(0), YO_SIZE) { yo_setEat_Turn(GM_PASS); }
GM_HLE_INT(fn_8014F3E0, A(0), YO_SIZE) { yo_executeEat_Turn(GM_PASS); }
GM_HLE_INT(fn_8014F470, A(0), YO_SIZE) { yo_setEat_Tongue(GM_PASS); }
GM_HLE_INT(fn_8014F540, A(0), YO_SIZE) { yo_executeEat_Tongue(GM_PASS); }
GM_HLE_INT(fn_8014F590, A(0), YO_SIZE) { yo_setEatMouthIn(GM_PASS); }
GM_HLE_INT(fn_8014F630, A(0), YO_SIZE, A(2), 384) { yo_setEat_Catch(GM_PASS); }
GM_HLE_INT(fn_8014F840, A(0), YO_SIZE) { yo_executeEat_Keep(GM_PASS); }
GM_HLE_INT(fn_8014F9B0, A(0), YO_SIZE) { yo_executeEat_Swallow(GM_PASS); }
GM_HLE_INT(fn_8014FAD0, A(0), YO_SIZE) { yo_executeEat_FruitEnd(GM_PASS); }
GM_HLE_INT(fn_8014FBC0, A(0), YO_SIZE) { yo_executeEat_Fruit(GM_PASS); }
GM_HLE_INT(fn_8014FC50, A(0), YO_SIZE) { yo_setEat_Miss(GM_PASS); }
GM_HLE_INT(fn_8014FCC0, A(0), YO_SIZE) { yo_executeEat_Miss(GM_PASS); }
GM_HLE_INT(fn_8014FD60, A(0), YO_SIZE) { yo_executeState_Eat(GM_PASS); }
GM_HLE_INT(fn_8014FDB0, A(0), YO_SIZE) { yo_initializeState_EatMouth(GM_PASS); }
GM_HLE_INT(fn_8014FE60, A(0), YO_SIZE) { yo_finalizeState_EatMouth(GM_PASS); }
GM_HLE_INT(fn_8014FEE0, A(0), YO_SIZE) { yo_executeState_EatMouth(GM_PASS); }
GM_HLE_INT(fn_8014FF00, A(0), YO_SIZE) { yo_initializeState_EatOut(GM_PASS); }
GM_HLE_INT(fn_8014FF80, A(0), YO_SIZE) { yo_finalizeState_EatOut(GM_PASS); }
GM_HLE_INT(fn_80150020, A(0), YO_SIZE) { yo_playSpitSound(GM_PASS); }
GM_HLE_INT(fn_80150090, A(0), YO_SIZE) { yo_executeState_EatOut(GM_PASS); }
GM_HLE_INT(fn_80150150, A(0), YO_SIZE) { yo_releaseEatActor(GM_PASS); }
GM_HLE_INT(fn_801501B0, A(0), YO_SIZE) { yo_clearTongueHit(GM_PASS); }
GM_HLE_INT(fn_801501D0, A(0), YO_SIZE) { yo_setTongueHit(GM_PASS); }
GM_HLE_INT(fn_801502E0, A(0), YO_SIZE) { yo_calcTongueHit(GM_PASS); }
GM_HLE_INT(fn_801503E0, A(0), YO_SIZE) { yo_setEatMouthDirect(GM_PASS); }
GM_HLE_INT(fn_801504D0, A(0), YO_SIZE) { yo_setLayEggEnd(GM_PASS); }
GM_HLE_INT(fn_80150540, A(0), YO_SIZE) { yo_layEgg(GM_PASS); }
GM_HLE_INT(fn_80150650, A(0), YO_SIZE) { yo_isLayEgg(GM_PASS); }
GM_HLE_INT(fn_80150680, A(0), YO_SIZE) { yo_addFruit(GM_PASS); }
GM_HLE_INT(fn_801506A0, A(0), YO_SIZE) { yo_callEatTongue(GM_PASS); }
GM_HLE_INT(fn_80150700, A(0), YO_SIZE) { yo_callEatTongueOff(GM_PASS); }
GM_HLE_INT(fn_80150760, A(0), YO_SIZE) { yo_callEatMouth(GM_PASS); }
GM_HLE_INT(fn_801507C0, A(0), YO_SIZE) { yo_callEatSpitOut(GM_PASS); }
GM_HLE_INT(fn_80150830, A(0), YO_SIZE) { yo_callEatGlupDown(GM_PASS); }
GM_HLE_INT(fn_801508A0, A(0), YO_SIZE) { yo_executeMain(GM_PASS); }
GM_HLE_INT(fn_80150AB0, A(0), YO_SIZE) { yo_checkQuakeEat(GM_PASS); }
GM_HLE_INT(fn_80150B80, A(0), YO_SIZE) { yo_executeLastPlayer(GM_PASS); }
GM_HLE_INT(fn_80150CD0, A(0), YO_SIZE, DAPYMNG_C_MSTOPTIMERINFO, 4) { yo_executeLastAll(GM_PASS); }
GM_HLE_INT(fn_80150DB0, A(0), YO_SIZE) { yo_draw(GM_PASS); }
GM_HLE_INT(fn_80150DE0, A(0), YO_SIZE) { yo_getPlrNo(GM_PASS); }
GM_HLE_INT(fn_80150E10, A(0), YO_SIZE) { yo_setZPosition(GM_PASS); }
GM_HLE_INT(fn_80150EE0, A(0), YO_SIZE) { yo_setZPosition_f(GM_PASS); }
GM_HLE_INT(fn_80150F60, A(0), YO_SIZE) { yo_setZPositionDirect(GM_PASS); }
GM_HLE_INT(fn_80150FE0, A(0), YO_SIZE) { yo_offZPosSetNone(GM_PASS); }
GM_HLE_INT(fn_80151030, A(0), YO_SIZE) { yo_setJump(GM_PASS); }
GM_HLE_INT(fn_80151040, A(0), YO_SIZE) { yo__setJump(GM_PASS); }
GM_HLE_INT(fn_80151270, A(0), YO_SIZE) { yo_isNoDamage(GM_PASS); }
GM_HLE_INT(fn_80151320, A(0), YO_SIZE) { yo_setDamage(GM_PASS); }
GM_HLE_INT(fn_801513D0, A(0), YO_SIZE) { yo_setForcedDamage(GM_PASS); }
GM_HLE_INT(fn_80151470, A(0), YO_SIZE) { yo_setDamage2(GM_PASS); }
GM_HLE_INT(fn_801515C0, A(0), YO_SIZE) { yo_getBgPointData(GM_PASS); }
GM_HLE_INT(fn_801515F0, A(0), YO_SIZE) { yo_getStandHeadBgPointY(GM_PASS); }
GM_HLE_INT(fn_80151630, A(0), YO_SIZE) { yo_setBgPointData(GM_PASS); }
GM_HLE_INT(fn_801518D0, A(0), YO_SIZE) { yo_postBgCross(GM_PASS); }
GM_HLE_INT(fn_80151A10, A(0), YO_SIZE) { yo_getSandSinkRate(GM_PASS); }
GM_HLE_INT(fn_80151A70, A(0), YO_SIZE) { yo_clearJumpActionInfo(GM_PASS); }
GM_HLE_INT(fn_80151AC0, A(0), YO_SIZE) { yo_setTongueStatus(GM_PASS); }
GM_HLE_INT(fn_80151AD0, A(0), YO_SIZE) { yo_setTongueCc(GM_PASS); }
GM_HLE_INT(fn_80151C20, A(0), YO_SIZE) { yo_setMouthStatus(GM_PASS); }
GM_HLE_INT(fn_80151C30, A(0), YO_SIZE) { yo_setMouthCc(GM_PASS); }
GM_HLE_INT(fn_80151D00, A(0), YO_SIZE) { yo_setBodyCc(GM_PASS); }
GM_HLE_INT(fn_80151E50, A(0), CC_SIZE) { yo_cc_ccPlayerAttack(GM_PASS); }
GM_HLE_INT(fn_80152020, A(0), CC_SIZE) { yo_cc_jumpOnPlayer(GM_PASS); }
GM_HLE_INT(fn_80152130, A(0), CC_SIZE) { yo_cc_ccPlayer(GM_PASS); }
GM_HLE_INT(fn_801522B0, A(0), CC_SIZE, A(1), CC_SIZE) { yo_cc_ccEat(GM_PASS); }
GM_HLE_INT(fn_80152360, A(0), YO_SIZE) { yo_setReductionScale(GM_PASS); }
GM_HLE_INT(fn_801523A0, A(0), YO_SIZE) { yo_initStampReduction(GM_PASS); }
GM_HLE_INT(fn_801523E0, A(0), YO_SIZE) { yo_calcJumpDaiReductionScale(GM_PASS); }
GM_HLE_INT(fn_80152440, A(0), YO_SIZE) { yo_setReductionBoyon(GM_PASS); }
GM_HLE_INT(getTongueTipMtx__9daYoshi_cFP6mMtx_c, A(0), YO_SIZE, A(1), 48) { yo_getTongueTipMtx(GM_PASS); }
GM_HLE_INT(getMouthMtx__9daYoshi_cFP6mMtx_c, A(0), YO_SIZE) { yo_getMouthMtx(GM_PASS); }
GM_HLE_INT(fn_80152560, A(0), YO_SIZE) { yo_isStar(GM_PASS); }
GM_HLE_INT(fn_801525A0, A(0), YO_SIZE) { yo_setStar(GM_PASS); }
GM_HLE_INT(fn_80152640, A(0), YO_SIZE) { yo_endStar(GM_PASS); }
GM_HLE_INT(fn_80152680, A(0), YO_SIZE) { yo_setVirusStar(GM_PASS); }
GM_HLE_INT(fn_801526D0, A(0), YO_SIZE) { yo_clearStarCount(GM_PASS); }
GM_HLE_INT(fn_80152710, A(0), YO_SIZE) { yo_getStarCount(GM_PASS); }
GM_HLE_INT(fn_80152750, A(0), YO_SIZE) { yo_calcStarCount(GM_PASS); }
GM_HLE_INT(fn_801527A0, A(0), YO_SIZE) { yo_isChange(GM_PASS); }
GM_HLE_INT(fn_801527F0, A(0), YO_SIZE) { yo_setLandSE(GM_PASS); }
GM_HLE_INT(fn_80152800, A(0), YO_SIZE) { yo_set1UpKinokoEffect(GM_PASS); }
GM_HLE_INT(fn_80152840, A(0), YO_SIZE) { yo_setFlagGetEffect(GM_PASS); }
GM_HLE_INT(fn_80152880, A(0), YO_SIZE) { yo_setTongueHitEffect(GM_PASS); }
GM_HLE_INT(fn_80152920, A(0), YO_SIZE) { yo_startPlayerVoice(GM_PASS); }
GM_HLE_INT(fn_80152980, A(0), YO_SIZE) { yo_holdPlayerVoice(GM_PASS); }
GM_HLE_INT(fn_801529F0, A(0), YO_SIZE) { yo_setCreateAction(GM_PASS); }
GM_HLE_INT(fn_80152A00, A(0), YO_SIZE) { yo_setTimeOverDemo(GM_PASS); }
GM_HLE_INT(fn_80152AD0, A(0), YO_SIZE) { yo_setFallDownDemo(GM_PASS); }
GM_HLE_INT(fn_80152B30, A(0), YO_SIZE) { yo_setBalloonInDispOut(GM_PASS); }
GM_HLE_INT(fn_80152C20, A(0), YO_SIZE) { yo_changeNextScene(GM_PASS); }
GM_HLE_INT(fn_80152C80, A(0), YO_SIZE) { yo_isEnableDokanInStatus(GM_PASS); }
GM_HLE_INT(fn_80152CF0, A(0), YO_SIZE) { yo_setDemoGoal(GM_PASS); }
GM_HLE_INT(fn_80152DE0, A(0), YO_SIZE) { yo_setHideNotGoalPlayer(GM_PASS); }
GM_HLE_INT(fn_80152E40, A(0), YO_SIZE) { yo_initDemoGoalBase(GM_PASS); }
GM_HLE_INT(fn_80152E50, A(0), YO_SIZE) { yo_executeDemoGoal_Run(GM_PASS); }
GM_HLE_INT(fn_80152FB0, A(0), YO_SIZE) { yo_updateDemoKimePose(GM_PASS); }
GM_HLE_INT(fn_80153190, A(0), YO_SIZE) { yo_isSpinLiftUpEnable(GM_PASS); }
GM_HLE_INT(fn_801531A0, A(0), YO_SIZE) { yo_getHeadTopPosP(GM_PASS); }
GM_HLE_INT(fn_801531D0, A(0), YO_SIZE) { yo_getFootBgPointData(GM_PASS); }
GM_HLE_INT(fn_801531E0, A(0), YO_SIZE) { yo_getWallBgPointData(GM_PASS); }
GM_HLE_INT(fn_80153210, A(0), YO_SIZE) { yo_getHeadBgPointData(GM_PASS); }
GM_HLE_INT(fn_80153240, A(0), 16) { yo_stfct_build(GM_PASS); }
GM_HLE_INT(fn_801532A0, A(1), 4) { yo_stfct_dispose(GM_PASS); }
GM_HLE_INT(fn_801532B0, NOTHING) { yo_state_initialize(GM_PASS); }
GM_HLE_INT(fn_801532D0, NOTHING) { yo_state_execute(GM_PASS); }
GM_HLE_INT(fn_801532F0, NOTHING) { yo_state_finalize(GM_PASS); }
GM_HLE_INT(fn_80153310, NOTHING) { yo_stmgr_initializeState(GM_PASS); }
GM_HLE_INT(fn_80153320, NOTHING) { yo_stmgr_finalizeState(GM_PASS); }
GM_HLE_INT(fn_80153330, NOTHING) { yo_stmgr_refreshState(GM_PASS); }
GM_HLE_INT(fn_80153340, NOTHING) { yo_stmgr_getState(GM_PASS); }
GM_HLE_INT(fn_80153350, NOTHING) { yo_stmgr_getNewStateID(GM_PASS); }
GM_HLE_INT(fn_80153360, NOTHING) { yo_stmgr_getOldStateID(GM_PASS); }
GM_HLE_INT(fn_80153400, SID_ALONE_WAIT, 1200) { yo_sinit(GM_PASS); }
GM_HLE_INT(fn_801543C0, NOTHING) { yo_543C0(GM_PASS); }
GM_HLE_INT(fn_801543D0, NOTHING) { yo_543D0(GM_PASS); }
GM_HLE_INT(fn_801543E0, NOTHING) { yo_543E0(GM_PASS); }
GM_HLE_INT(fn_801543F0, NOTHING) { yo_543F0(GM_PASS); }
GM_HLE_INT(fn_80154400, NOTHING) { yo_54400(GM_PASS); }
GM_HLE_INT(fn_80154410, NOTHING) { yo_54410(GM_PASS); }
GM_HLE_INT(fn_80154420, NOTHING) { yo_54420(GM_PASS); }
GM_HLE_INT(fn_80154430, NOTHING) { yo_54430(GM_PASS); }
GM_HLE_INT(fn_80154440, NOTHING) { yo_54440(GM_PASS); }
GM_HLE_INT(fn_80154450, NOTHING) { yo_54450(GM_PASS); }
GM_HLE_INT(fn_80154460, NOTHING) { yo_54460(GM_PASS); }
GM_HLE_INT(fn_8014eb70__9daYoshi_cFP7dAcPy_ci, A(0), YO_SIZE) { yo_setRideOnPlayer(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=yoshi)
   The leaves that work on their arguments alone (no calls, no loops, every address an argument's or
   a constant's plus an offset, nothing stored at a fixed address, no float arguments) over a scratch
   object whose words are small numbers, pointers into the scratch, floats or anything; run once,
   from daYoshi_c::preExecute. */
#define YO_SCRATCH          0x80380000u
#define YO_SCRATCH_LEN      0x2000
static const gm_test_t yo_tests[] = {
    GM_TEST(fn_80040920, 0, "!"), GM_TEST(fn_80040930, 0, "!"), GM_TEST(fn_80040940, 0, "!"),
    GM_TEST(fn_80040950, 0, "!"), GM_TEST(fn_80040AD0, 0, "!"), GM_TEST(fn_80040AE0, 0, "!"),
    GM_TEST(fn_80040AF0, 0, "!"), GM_TEST(fn_80040D70, 0, "!"), GM_TEST(fn_80040DC0, 0, "!"),
    GM_TEST(fn_80040DD0, 0, "!"), GM_TEST(fn_800412B0, 0, "!"), GM_TEST(fn_800412C0, 0, "!"),
    GM_TEST(fn_800412D0, 0, "!"), GM_TEST(fn_800412E0, 0, "!"), GM_TEST(fn_800412F0, 0, "!"),
    GM_TEST(fn_80041330, 0, "!"), GM_TEST(fn_80041340, 0, "!"), GM_TEST(fn_80041350, 0, "!"),
    GM_TEST(fn_800413A0, 0, "!"), GM_TEST(fn_800413D0, 0, "!"), GM_TEST(fn_800413E0, 0, "!"),
    GM_TEST(fn_8011A550, 0, "!"), GM_TEST(fn_8011A560, 0, "!"), GM_TEST(fn_8011AE80, 0, "!P"),
    GM_TEST(fn_8011B210, 0, "!"), GM_TEST(fn_801236C0, 0, "!"), GM_TEST(fn_801240F0, 0, "!"),
    GM_TEST(fn_80124330, 0, "!"), GM_TEST(fn_801244B0, 0, "!"), GM_TEST(fn_801244C0, 0, "!"),
    GM_TEST(fn_80124530, 0, "!"), GM_TEST(fn_80124540, 0, "!"), GM_TEST(fn_80124550, 0, "!"),
    GM_TEST(fn_801245A0, 0, "!"), GM_TEST(fn_801245B0, 0, "!"), GM_TEST(fn_8014D810, 0, "!"),
    GM_TEST(fn_80153190, 0, "!"), GM_TEST(fn_801532A0, 0, "!iP"), GM_TEST(fn_801543C0, 0, "!"),
    GM_TEST(fn_801543D0, 0, "!"), GM_TEST(fn_801543E0, 0, "!"), GM_TEST(fn_801543F0, 0, "!"),
    GM_TEST(fn_80154400, 0, "!"), GM_TEST(fn_80154410, 0, "!"), GM_TEST(fn_80154420, 0, "!"),
    GM_TEST(fn_80154430, 0, "!"), GM_TEST(fn_80154440, 0, "!"), GM_TEST(fn_80154450, 0, "!"),
    GM_TEST(fn_80154460, 0, "!"),
};
static void yo_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < YO_SCRATCH_LEN; a += 4) {
        const uint32_t v = gm_rand(), k = gm_rand() % 5;
        gm_set_u32(YO_SCRATCH + a, k == 0 ? YO_SCRATCH + (v & 0xFFC) : k == 1 ? v & 7 : k == 2 ? v & 0xFFFF
                                    : k == 3 ? 0x3F000000u + (v & 0x80FFFFFFu) : v);
    }
}
static uint32_t yo_arg(char k) {
    if (k == 'P') return YO_SCRATCH + 0x400 * (gm_rand() % 4);
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void yo_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("yoshi")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { YO_SCRATCH, YO_SCRATCH_LEN };
    const gm_selftest_t t = { "yoshi", yo_tests, (int)(sizeof yo_tests / sizeof *yo_tests), 300, r, 1, yo_randomize, yo_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
