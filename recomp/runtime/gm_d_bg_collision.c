/* gm_d_bg_collision.c - collision and the rest of the background: the game's own code in the DOL
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_dol-bg-collision.md). 302 functions,
 * 293 of them recompiled only before, 9 from gm_pf_family.c.
 *
 *   0x80043430-0x80044940  two object base classes players stand on (StandOnTopCollider)
 *   0x8006CF40-0x80076BB0  dBc_c, an actor against the background: the foot, head and wall sensors
 *                          against the tiles and against the collision objects (dBg_ctr_c), slopes,
 *                          pipes, vines, poles, water, and the static queries every actor uses
 *   0x80084690-0x8008C200  the tilemaps' random tiles and drawing, the light blocks' texture,
 *                          m3d::capture_c and the background renderers, the stage camera
 *   0x8008C200-0x8008DED0  dCc_c, an actor against an actor: the shapes' tests (the rest)
 *   0x800D90C0-0x800D9760  dRail_c (the rest)
 *   0x801546C0-0x80156EA0  BG_GM, the background's actor
 *
 * Names: the symbol map's (config/symbols.txt), NSMBW-Decomp's headers (d_bc.hpp, d_cc.hpp,
 * d_rail.hpp, d_bg_ctr.hpp) and its d_cc.cpp / d_rail.cpp order; "(by use)" is an inference from
 * what the code does, with the calls and globals of the functions not read further. Offsets no
 * header names stay numbers. The port's hooks in the range stay where they are (LoadAnimTile,
 * rt_lyt.c; fn_80154F60, rt_menu.c).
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
#define BC_SIZE              240     /* sizeof(dBc_c) */
#define CC_SIZE              164     /* sizeof(dCc_c) */
#define RAIL_SIZE            52      /* sizeof(dRail_c) */
#define CTR_SIZE             228     /* sizeof(dBg_ctr_c) */
#define NOTHING              0x80000000u, 4

/* ---- dBc_c's fields (NSMBW-Decomp's d_bc.hpp) */
#define BC_VTABLE                   0       /* vtable vtable */
#define BC_OWNER                    4       /* dActor_c * mpOwner */
#define BC_SENSOR_FOOT              8       /* sBcSensorIf_c * mpSensorFoot */
#define BC_SENSOR_HEAD              12      /* sBcSensorIf_c * mpSensorHead */
#define BC_SENSOR_WALL              16      /* sBcSensorIf_c * mpSensorWall */
#define BC_OWNER_POS                20      /* mVec3_c * mpOwnerPos */
#define BC_OWNER_LAST_POS           24      /* mVec3_c * mpOwnerLastPos */
#define BC_OWNER_SPEED              28      /* mVec3_c * mpOwnerSpeed */
#define BC_PUSH_FORCE               32      /* mVec3_c mPushForce (first: x) */
#define BC_PUSH_FORCE_Y             36      /* f32 mPushForce.y */
#define BC_PUSH_FORCE_Z             40      /* f32 mPushForce.z */
#define BC_OWNER_POS_DELTA          44      /* mVec2_c mOwnerPosDelta (first: x) */
#define BC_OWNER_POS_DELTA_Y        48      /* f32 mOwnerPosDelta.y */
#define BC_34                       52      /* mVec2_c m_34 (first: x) */
#define BC_34_Y                     56      /* f32 m_34.y */
#define BC_3C                       60      /* mVec2_c m_3c (first: x) */
#define BC_3C_Y                     64      /* f32 m_3c.y */
#define BC_4C                       76      /* float m_4c */
#define BC_RC                       80      /* dRc_c * mpRc */
#define BC_CTR_HEAD                 88      /* dBg_ctr_c * mpCtrHead */
#define BC_CTR_FOOT                 92      /* dBg_ctr_c * mpCtrFoot */
#define BC_CTR_WALL                 96      /* dBg_ctr_c * mpCtrWall */
#define BC_CTR_WALLS                100     /* dBg_ctr_c *[2] mpCtrWalls */
#define BC_TRIGGERED_HEAD_SENSOR    108     /* dBc_c * mTriggeredHeadSensor */
#define BC_TRIGGERED_FOOT_SENSOR    112     /* dBc_c * mTriggeredFootSensor */
#define BC_TRIGGERED_WALL_SENSOR    116     /* dBc_c * mTriggeredWallSensor */
#define BC_TRIGGERED_WALL_SENSORS_LR 120     /* dBc_c *[2] mTriggeredWallSensorsLR */
#define BC_LINK_W                   128     /* dBg_ctr_c *[2] mLinkW */
#define BC_FLAGS                    136     /* u32 mFlags */
#define BC_PREV_FLAGS               140     /* u32 mPrevFlags */
#define BC_LAST_UNIT_TYPE           144     /* u32 mLastUnitType */
#define BC_LAST_UNIT_KIND           148     /* u32 mLastUnitKind */
#define BC_OWNING_PLR_NO            152     /* s8 mOwningPlrNo */
#define BC_RIDE_PLR_NO              153     /* s8 mRidePlrNo */
#define BC_PLAYER_FLAGS             188     /* u8 mPlayerFlags */
#define BC_C4                       196     /* int m_c4 */
#define BC_ADJACENT_SLOPE_ANGLE     200     /* mAng mAdjacentSlopeAngle (first: mAngle) */
#define BC_FENCE_TYPE               204     /* int mFenceType */
#define BC_FENCE_COLLISION          208     /* dBg_ctr_c * mpFenceCollision */
#define BC_ICE_SPEED                220     /* float mIceSpeed */
#define BC_E0                       224     /* bool m_e0 */
#define BC_E1                       225     /* u8 m_e1 */
#define BC_E2                       226     /* u8 m_e2 */
#define BC_MOVING_LEFT              227     /* bool mMovingLeft */
#define BC_GROUNDED                 228     /* bool mGrounded */
#define BC_AMI_LINE                 229     /* u8 mAmiLine */
#define BC_LAYER                    232     /* u8 * mpLayer */
#define BC_LAYER_EC                 236     /* u8 mLayer */

/* ---- dCc_c's fields (d_cc.hpp) */
#define CC_CC_DATA_BASE_SIZE        36      /* mVec2_POD_c mCcData.mBase.mSize (first: x) */
#define CC_CC_DATA_BASE_SIZE_Y      40      /* float mCcData.mBase.mSize.y */
#define CC_CC_DATA_KIND             44      /* u8 mCcData.mKind */
#define CC_TRP_OFFSETS              64      /* float[4] mTrpOffsets */
#define CC_COLL_POS                 144     /* mVec2_c mCollPos (first: x) */
#define CC_COLL_POS_Y               148     /* f32 mCollPos.y */
#define CC_COLLIDED_WITH            152     /* u16 mCollidedWith */
#define CC_ATT_RECEIVED             156     /* u16 mAttReceived */
#define CC_SHAPE                    158     /* u8 mShape */

/* ---- dRail_c's fields (d_rail.hpp) */
#define RAIL_VTABLE                 0       /* vtable vtable */
#define RAIL_NODES                  4       /* sRailNodeData * mpNodes */
#define RAIL_TARGET_POS             8       /* mVec2_c mTargetPos (first: x) */
#define RAIL_TARGET_POS_Y           12      /* f32 mTargetPos.y */
#define RAIL_POS                    16      /* mVec3_c * mpPos */
#define RAIL_SPEED                  20      /* mVec3_c * mpSpeed */
#define RAIL_SPEED_F                24      /* float * mpSpeedF */
#define RAIL_COUNT                  28      /* u16 mCount */
#define RAIL_IDX_CURR               30      /* short mIdxCurr */
#define RAIL_IDX_NEXT               32      /* short mIdxNext */
#define RAIL_DELAY_TIMER            34      /* u16 mDelayTimer */
#define RAIL_ANGLE                  36      /* u16 mAngle */
#define RAIL_FLAGS                  38      /* u16 mFlags */
#define RAIL_NODE_FLAGS             40      /* u16 mNodeFlags */
#define RAIL_REVERSE                42      /* u8 mReverse */
#define RAIL_ANGLE_CALC_TIMER       44      /* int mAngleCalcTimer */
#define RAIL_BOUNCE                 48      /* bool mBounce */

/* ---- dActor_c's fields (d_actor.hpp) */
#define AC_POS                      172     /* mVec3_c mPos (first: x) */
#define AC_POS_Y                    176     /* f32 mPos.y */
#define AC_SPEED_Y                  236     /* f32 mSpeed.y */
#define AC_KIND                     908     /* u8 mKind */
#define AC_LAYER                    911     /* u8 mLayer */

/* ---- dBg_ctr_c's fields (d_bg_ctr.hpp) */
#define CTR_TRIGGERED_HEAD          12      /* dBc_c * mpTriggeredHead */
#define CTR_TRIGGERED_FOOT          16      /* dBc_c * mpTriggeredFoot */
#define CTR_DC                      220     /* bool m_dc */
#define CTR_E0                      224     /* int m_e0 */

/* ---- daPlBase_c::Status_e (NSMBW-Decomp): what isStatus / onStatus / offStatus take */
#define STATUS_OUT_OF_PLAY          4       
#define STATUS_BIG_JUMP             20      
#define STATUS_HIP_ATTACK_FALL      28      
#define STATUS_SWIM                 58      
#define STATUS_45                   69      
#define STATUS_53                   83      
#define STATUS_5C                   92      
#define STATUS_GOAL_POLE_TOUCHED    101     

/* ---- .sbss */
#define D_80429C78                  0x80429C78u /* (sbss, by use) */
#define D_80429CE8                  0x80429CE8u /* (sbss, by use) */
#define DACTORMNG_C_M_INSTANCE      0x80429D40u /* m_instance__11dActorMng_c */
#define DAUDIO_G_PSNDOBJMAP         0x80429D60u /* g_pSndObjMap__6dAudio */
#define D_80429DA8                  0x80429DA8u /* (sbss, by use) */
#define D_80429DAA                  0x80429DAAu /* (sbss, by use) */
#define D_80429DAC                  0x80429DACu /* (sbss, by use) */
#define D_80429DB0                  0x80429DB0u /* (sbss, by use) */
#define D_80429DB8                  0x80429DB8u /* (sbss, by use) */
#define DBG_C_M_BG_P                0x80429DD0u /* m_bg_p__5dBg_c */
#define PHYSICS_GLOBALLISTHEAD      0x80429DE0u /* globalListHead__7Physics */
#define BGDATCLASS                  0x80429DF0u /* BGDatClass */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* ms_Instance_p__14dBgParameter_c */
#define D_80429E10                  0x80429E10u /* (sbss, by use) */
#define D_80429E18                  0x80429E18u /* (sbss, by use) */
#define D_80429E20                  0x80429E20u /* (sbss, by use) */
#define D_80429E24                  0x80429E24u /* (sbss, by use) */
#define D_80429E28                  0x80429E28u /* (sbss, by use) */
#define D_80429E30                  0x80429E30u /* (sbss, by use) */
#define D_80429E38                  0x80429E38u /* (sbss, by use) */
#define D_80429E3C                  0x80429E3Cu /* (sbss, by use) */
#define D_80429E40                  0x80429E40u /* (sbss, by use) */
#define D_80429E48                  0x80429E48u /* (sbss, by use) */
#define D_80429E4C                  0x80429E4Cu /* (sbss, by use) */
#define D_80429E50                  0x80429E50u /* (sbss, by use) */
#define D_80429E58                  0x80429E58u /* (sbss, by use) */
#define D_80429E5C                  0x80429E5Cu /* (sbss, by use) */
#define D_80429E68                  0x80429E68u /* (sbss, by use) */
#define D_80429E70                  0x80429E70u /* (sbss, by use) */
#define D_80429E78                  0x80429E78u /* (sbss, by use) */
#define D_80429E80                  0x80429E80u /* (sbss, by use) */
#define DCD_C_M_INSTANCE            0x80429E98u /* m_instance__5dCd_c */
#define DEFFACTORMNG_C_M_INSTANCE   0x80429EE8u /* m_instance__14dEffActorMng_c */
#define DINFO_C_MGAMEFLAG           0x80429F80u /* mGameFlag__7dInfo_c */
#define D_80429FA0                  0x80429FA0u /* (sbss, by use) */
#define D_80429FC0                  0x80429FC0u /* (sbss, by use) */
#define DQUAKE_C_M_INSTANCE         0x8042A008u /* m_instance__8dQuake_c */
#define DVDCLASS                    0x8042A038u /* DVDClass */
#define D_8042A0D0                  0x8042A0D0u /* (sbss, by use) */
#define GLOBALSCREENWIDTH           0x8042A0ECu /* GlobalScreenWidth */
#define GLOBALSCREENHEIGHT          0x8042A0F0u /* GlobalScreenHeight */
#define DWATERENTRYMNG_C_M_INSTANCE 0x8042A100u /* m_instance__16dWaterEntryMng_c */
#define DSCSTAGE_C_M_INSTANCE       0x8042A1C8u /* m_instance__10dScStage_c */
#define DSCSTAGE_C_M_LOOPTYPE       0x8042A208u /* m_loopType__10dScStage_c */
#define D_8042A21C                  0x8042A21Cu /* (sbss, by use) */
#define MVIDEO_M_VIDEO              0x8042A480u /* m_video__6mVideo */
#define EGG_HEAP_SCURRENTHEAP       0x8042AE10u /* sCurrentHeap__Q23EGG4Heap */

/* ---- .bss */
#define D_80355F08                  0x80355F08u /* (bss, by use) */
#define D_80355F14                  0x80355F14u /* (bss, by use) */
#define D_80355F20                  0x80355F20u /* (bss, by use) */
#define D_80355F60                  0x80355F60u /* (bss, by use) */
#define MHEAP_GAMEHEAPS             0x80377C48u /* gameHeaps__5mHeap */
#define D_80377DC8                  0x80377DC8u /* (bss, by use) */
#define D_804278E8                  0x804278E8u /* (bss, by use) */
#define D_80427940                  0x80427940u /* (bss, by use) */
#define D_80427948                  0x80427948u /* (bss, by use) */
#define D_80427958                  0x80427958u /* (bss, by use) */
#define D_80427960                  0x80427960u /* (bss, by use) */
#define D_80427968                  0x80427968u /* (bss, by use) */
#define D_80427970                  0x80427970u /* (bss, by use) */
#define D_80427978                  0x80427978u /* (bss, by use) */
#define D_8042797C                  0x8042797Cu /* (bss, by use) */
#define D_80427980                  0x80427980u /* (bss, by use) */
#define D_80427984                  0x80427984u /* (bss, by use) */
#define D_80427988                  0x80427988u /* (bss, by use) */
#define D_8042798C                  0x8042798Cu /* (bss, by use) */
#define D_80427990                  0x80427990u /* (bss, by use) */
#define D_80427994                  0x80427994u /* (bss, by use) */
#define D_80427998                  0x80427998u /* (bss, by use) */
#define D_8042799C                  0x8042799Cu /* (bss, by use) */
#define D_804279A0                  0x804279A0u /* (bss, by use) */
#define D_804279A4                  0x804279A4u /* (bss, by use) */
#define D_804279A8                  0x804279A8u /* (bss, by use) */
#define D_804279B0                  0x804279B0u /* (bss, by use) */
#define D_804279B8                  0x804279B8u /* (bss, by use) */
#define D_804279C0                  0x804279C0u /* (bss, by use) */
#define D_804279C8                  0x804279C8u /* (bss, by use) */
#define D_804279D0                  0x804279D0u /* (bss, by use) */
#define D_804279D8                  0x804279D8u /* (bss, by use) */
#define D_804279E0                  0x804279E0u /* (bss, by use) */
#define D_804279E8                  0x804279E8u /* (bss, by use) */
#define D_804279F0                  0x804279F0u /* (bss, by use) */
#define D_804279F8                  0x804279F8u /* (bss, by use) */
#define D_804279FC                  0x804279FCu /* (bss, by use) */
#define D_80427A00                  0x80427A00u /* (bss, by use) */

/* ---- .data */
#define D_802FE428                  0x802FE428u /* (data, by use) */
#define D_8030F288                  0x8030F288u /* (data, by use) */
#define D_8030F3D0                  0x8030F3D0u /* (data, by use) */
#define D_80310348                  0x80310348u /* (data, by use) */
#define D_80310398                  0x80310398u /* (data, by use) */
#define D_80310460                  0x80310460u /* (data, by use) */
#define D_803104D8                  0x803104D8u /* (data, by use) */
#define D_80310538                  0x80310538u /* (data, by use) */
#define D_803105D4                  0x803105D4u /* (data, by use) */
#define D_803106B8                  0x803106B8u /* (data, by use) */
#define D_80310778                  0x80310778u /* (data, by use) */
#define D_803108F8                  0x803108F8u /* (data, by use) */
#define D_80310904                  0x80310904u /* (data, by use) */
#define D_80310A18                  0x80310A18u /* (data, by use) */
#define D_80310A78                  0x80310A78u /* (data, by use) */
#define D_80310A88                  0x80310A88u /* (data, by use) */
#define D_80310B70                  0x80310B70u /* (data, by use) */
#define D_80310B80                  0x80310B80u /* (data, by use) */
#define D_80310CB0                  0x80310CB0u /* (data, by use) */
#define D_80310CD0                  0x80310CD0u /* (data, by use) */
#define D_80310CF4                  0x80310CF4u /* (data, by use) */
#define D_80310D18                  0x80310D18u /* (data, by use) */
#define D_80310D40                  0x80310D40u /* (data, by use) */
#define D_80310D60                  0x80310D60u /* (data, by use) */
#define D_80310D80                  0x80310D80u /* (data, by use) */
#define D_80310DA0                  0x80310DA0u /* (data, by use) */
#define D_80310DA4                  0x80310DA4u /* (data, by use) */
#define BGGMEFFECTRENDERER___VT     0x80311608u /* __vt__18BGGMEffectRenderer */
#define D_80327228                  0x80327228u /* (data, by use) */
#define VTBL_BG_GM                  0x80327248u /* BG_GM's vtable */
#define VTBL_EGG_LOOKATCAMERA       0x80350078u /* __vt__Q23EGG12LookAtCamera */
#define EGG_SCREEN_STVMODEINFO      0x803504E0u /* sTVModeInfo__Q23EGG6Screen */

/* ---- .rodata */
#define D_802EF3F0                  0x802EF3F0u /* (rodata, by use) */
#define D_802EF488                  0x802EF488u /* (rodata, by use) */
#define D_802EF520                  0x802EF520u /* (rodata, by use) */
#define D_802EF534                  0x802EF534u /* (rodata, by use) */
#define D_802EF548                  0x802EF548u /* (rodata, by use) */
#define D_802EF570                  0x802EF570u /* (rodata, by use) */
#define D_802EF598                  0x802EF598u /* (rodata, by use) */
#define D_802EF5E0                  0x802EF5E0u /* (rodata, by use) */
#define D_802EF5F0                  0x802EF5F0u /* (rodata, by use) */
#define D_802EF600                  0x802EF600u /* (rodata, by use) */
#define D_802EF610                  0x802EF610u /* (rodata, by use) */
#define D_802EF628                  0x802EF628u /* (rodata, by use) */
#define D_802EF638                  0x802EF638u /* (rodata, by use) */
#define D_802EF648                  0x802EF648u /* (rodata, by use) */
#define D_802EFEE8                  0x802EFEE8u /* (rodata, by use) */
#define D_802EFF20                  0x802EFF20u /* (rodata, by use) */
#define D_802F0050                  0x802F0050u /* (rodata, by use) */
#define D_802F0060                  0x802F0060u /* (rodata, by use) */
#define D_802F0090                  0x802F0090u /* (rodata, by use) */
#define D_802F00C0                  0x802F00C0u /* (rodata, by use) */
#define D_802F00D0                  0x802F00D0u /* (rodata, by use) */
#define NW4R_G3D_SCNMDLSIMPLE_TYPE_NAME 0x802F8FD8u /* TYPE_NAME__Q34nw4r3g3d12ScnMdlSimple */
#define NW4R_G3D_SCNMDL_TYPE_NAME   0x802F8FF0u /* TYPE_NAME__Q34nw4r3g3d6ScnMdl */

/* ---- constants */
#define D_8042B7C8                  0x8042B7C8u /* (sdata2, by use) */
#define D_8042BCB0                  0x8042BCB0u /* (sdata2, by use) */
#define D_8042BCB8                  0x8042BCB8u /* (sdata2, by use) */
#define D_8042BCC0                  0x8042BCC0u /* (sdata2, by use) */
#define D_8042BF08                  0x8042BF08u /* (sdata2, by use) */
#define D_8042BF0C                  0x8042BF0Cu /* (sdata2, by use) */
#define D_8042BF10                  0x8042BF10u /* (sdata2, by use) */
#define D_8042BF14                  0x8042BF14u /* (sdata2, by use) */
#define D_8042BF2C                  0x8042BF2Cu /* (sdata2, by use) */
#define D_8042BF48                  0x8042BF48u /* (sdata2, by use) */
#define D_8042BF78                  0x8042BF78u /* (sdata2, by use) */
#define D_8042BFE0                  0x8042BFE0u /* (sdata2, by use) */
#define D_8042BFE4                  0x8042BFE4u /* (sdata2, by use) */

/* ---- the float constants */
#define F_0_5                       0x8042B7ACu /* 0.5f */
#define F_0                         0x8042B7B0u /* 0f */
#define F_1                         0x8042B7B4u /* 1f */
#define F_6500                      0x8042B7B8u /* 6500f */
#define F_48                        0x8042B7BCu /* 48f */
#define F_160                       0x8042B7C0u /* 160f */
#define F_16                        0x8042B7C4u /* 16f */
#define F_32_B7D0                   0x8042B7D0u /* 32f */
#define F_0_125                     0x8042B7DCu /* 0.125f */
#define F_16384                     0x8042B7E0u /* 16384f */
#define F_0_B7E4                    0x8042B7E4u /* 0f */
#define F_0_00390625                0x8042B7E8u /* 0.00390625f */
#define F_16_B7EC                   0x8042B7ECu /* 16f */
#define F_32                        0x8042B7F0u /* 32f */
#define F_8                         0x8042B7F4u /* 8f */
#define D_I2F                       0x8042B7F8u /* 2^52 + 2^31 (int -> float) */
#define F_1_B800                    0x8042B800u /* 1f */
#define F_0_BC40                    0x8042BC40u /* 0f */
#define F_8_BC44                    0x8042BC44u /* 8f */
#define D_I2F_BC48                  0x8042BC48u /* 2^52 + 2^31 (int -> float) */
#define D_16                        0x8042BC50u /* 16 (double) */
#define F_16_BC58                   0x8042BC58u /* 16f */
#define F_0_25                      0x8042BC5Cu /* 0.25f */
#define F_2                         0x8042BC60u /* 2f */
#define F_0_125_BC64                0x8042BC64u /* 0.125f */
#define F_1_BC68                    0x8042BC68u /* 1f */
#define F_0_03                      0x8042BC6Cu /* 0.03f */
#define F_0_01                      0x8042BC70u /* 0.01f */
#define F_4096                      0x8042BC74u /* 4096f */
#define F_0_1                       0x8042BC78u /* 0.1f */
#define D_U2F                       0x8042BC80u /* 2^52 (unsigned -> float) */
#define F_NEG_2                     0x8042BC88u /* -2f */
#define F_0_5_BC8C                  0x8042BC8Cu /* 0.5f */
#define F_4                         0x8042BC90u /* 4f */
#define F_NEG_4                     0x8042BC94u /* -4f */
#define F_0_6                       0x8042BC98u /* 0.6f */
#define F_1_5                       0x8042BC9Cu /* 1.5f */
#define F_NEG_0_21                  0x8042BCA0u /* -0.21f */
#define F_NEG_1                     0x8042BCA4u /* -1f */
#define F_NEG_0_5                   0x8042BCA8u /* -0.5f */
#define F_0_0625                    0x8042BCACu /* 0.0625f */
#define F_0_00390625_BCC8           0x8042BCC8u /* 0.00390625f */
#define F_31                        0x8042BCCCu /* 31f */
#define F_32_BCD0                   0x8042BCD0u /* 32f */
#define F_1_8                       0x8042BCD4u /* 1.8f */
#define F_256                       0x8042BCD8u /* 256f */
#define F_5500                      0x8042BCDCu /* 5500f */
#define D_12743                     0x8042BCE0u /* 12743 (double) */
#define F_7                         0x8042BCE8u /* 7f */
#define D_3640                      0x8042BCF0u /* 3640 (double) */
#define D_29128                     0x8042BCF8u /* 29128 (double) */
#define F_0_9                       0x8042BD00u /* 0.9f */
#define F_1500                      0x8042BD04u /* 1500f */
#define F_80                        0x8042BD08u /* 80f */
#define F_2500                      0x8042BF18u /* 2500f */
#define F_3600                      0x8042BF1Cu /* 3600f */
#define F_5                         0x8042BF20u /* 5f */
#define F_0_BF24                    0x8042BF24u /* 0f */
#define F_NEG_3500                  0x8042BF28u /* -3500f */
#define F_0_BF38                    0x8042BF38u /* 0f */
#define F_8_BF3C                    0x8042BF3Cu /* 8f */
#define F_16_BF40                   0x8042BF40u /* 16f */
#define D_I2F_BF50                  0x8042BF50u /* 2^52 + 2^31 (int -> float) */
#define F_0_05                      0x8042BF58u /* 0.05f */
#define F_0_01_BF5C                 0x8042BF5Cu /* 0.01f */
#define F_2_BF60                    0x8042BF60u /* 2f */
#define F_0_BF64                    0x8042BF64u /* 0f */
#define F_0_1_BF68                  0x8042BF68u /* 0.1f */
#define F_0_00390625_BF6C           0x8042BF6Cu /* 0.00390625f */
#define D_I2F_BF70                  0x8042BF70u /* 2^52 + 2^31 (int -> float) */
#define F_3600_BF80                 0x8042BF80u /* 3600f */
#define F_7750                      0x8042BF84u /* 7750f */
#define D_8000                      0x8042BF88u /* 8000 (double) */
#define D_NEG_3500                  0x8042BF90u /* -3500 (double) */
#define F_0_5_BF98                  0x8042BF98u /* 0.5f */
#define F_0_BF9C                    0x8042BF9Cu /* 0f */
#define F_1_37                      0x8042BFA0u /* 1.37f */
#define F_1_BFA4                    0x8042BFA4u /* 1f */
#define F_0_BFA8                    0x8042BFA8u /* 0f */
#define F_10                        0x8042BFACu /* 10f */
#define F_1_BFB0                    0x8042BFB0u /* 1f */
#define F_832                       0x8042BFB4u /* 832f */
#define F_0_5_BFB8                  0x8042BFB8u /* 0.5f */
#define D_U2F_BFC0                  0x8042BFC0u /* 2^52 (unsigned -> float) */
#define F_NEG_128                   0x8042BFC8u /* -128f */
#define F_1_5_BFCC                  0x8042BFCCu /* 1.5f */
#define F_NEG_10000                 0x8042BFD0u /* -10000f */
#define D_I2F_BFD8                  0x8042BFD8u /* 2^52 + 2^31 (int -> float) */
#define F_32_BFE8                   0x8042BFE8u /* 32f */
#define F_20000                     0x8042BFECu /* 20000f */
#define F_2000                      0x8042BFF0u /* 2000f */
#define F_NEG_6900                  0x8042BFF4u /* -6900f */
#define F_NEG_6890                  0x8042BFF8u /* -6890f */
#define F_0_C000                    0x8042C000u /* 0f */
#define F_0_00390625_C004           0x8042C004u /* 0.00390625f */
#define F_0_5_C008                  0x8042C008u /* 0.5f */
#define F_1_C00C                    0x8042C00Cu /* 1f */
#define F_2_C010                    0x8042C010u /* 2f */
#define D_I2F_C018                  0x8042C018u /* 2^52 + 2^31 (int -> float) */
#define F_0_CC20                    0x8042CC20u /* 0f */
#define D_I2F_CC28                  0x8042CC28u /* 2^52 + 2^31 (int -> float) */
#define F_0_00390625_CC30           0x8042CC30u /* 0.00390625f */
#define F_0_DAF0                    0x8042DAF0u /* 0f */
#define F_NEG_3700                  0x8042DAF4u /* -3700f */
#define F_NEG_3600                  0x8042DAF8u /* -3600f */
#define F_1_DAFC                    0x8042DAFCu /* 1f */
#define F_0_5_DB00                  0x8042DB00u /* 0.5f */
#define F_NEG_999999_9              0x8042DB04u /* -999999.9f */
#define F_2_DB08                    0x8042DB08u /* 2f */
#define D_1                         0x8042DB10u /* 1 (double) */
#define F_NEG_8192                  0x8042DB18u /* -8192f */
#define F_999999_9                  0x8042DBA8u /* 999999.9f */

/* ---- strings */
#define STR_WM_EN_SPSMOKE           0x8030F354u /* "Wm_en_spsmoke" */
#define STR_PA1_CHIKA               0x8030FE60u /* "Pa1_chika" */
#define STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN 0x80310920u /* "BG_tex/belt_conveyor_L_anime.bin" */
#define STR_OBJ_COIN                0x80310C38u /* "obj_coin" */

/* ---- functions passed by address */
#define FN_hidh_conn_dereg          0x800890F0u /* (a function: a callback) */
#define FN_80089120                 0x80089120u /* (a function: a callback) */
#define FN_8008BBD0                 0x8008BBD0u /* (a function: a callback) */

static void bc_selftest(GM_CTX);            /* (below: RT_GM_SELFTEST=bgcollision) */

/* 0x800437D0: (by use) a vector cleared and a rate read from the actor manager */
static void bc_cameraShakeRate(GM_CTX) {
    I2_FN(0x800437D0u);
    LFS(0, F_0_5);
    NV_R(31, R(4));
    R(4) = 0;
    STFS(R(3), 0);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
    R(3) = gm_u32(DACTORMNG_C_M_INSTANCE);
    BL(0x80043800u, fn_800665D0);
    STFS(R(31), 1);
}
/* 0x80043820: (by use): calls bc_checkWater, createWaterSplashEff, setWaterInWave; reads
   DBGPARAMETER_C_MS_INSTANCE_P, DEFFACTORMNG_C_M_INSTANCE, DBG_C_M_BG_P */
static void bc_43820(GM_CTX) {
    I2_FN(0x80043820u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_0);
    R(4) = sp + 8;
    FMR(31, 2);
    FMR(30, 1);
    NV_R(31, R(3));
    STFS(sp + 8, 0);
    LFS(2, R(3) + 176);
    R(3) = gm_u8(R(3) + 911);
    BL(0x80043864u, hle_checkWater__5dBc_cFffUcPf);
    R(4) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    R(0) = 0;
    LFS(0, R(4) + 60);
    LFS(1, R(4) + 68);
    if (CMPS(R(3), 3) == 0
        && (FS(1, F(0) - F(1)), LFS(0, sp + 8), F_LE(F(1), F(0)))
        && (LFS(1, R(31) + 236), LFS(0, F_0), F_LT(F(1), F(0)))) {
        R(0) = 1;
    }
    if (CMPS(R(3) = gm_u8(R(31) + 976), 0) != 0 || CMPS(R(0), 0) == 0) {
        if (CMPS(R(3), 0) != 0 && CMPS(R(0), 0) == 0) {
            R(0) = 0;
            gm_set_u8(R(31) + 976, R(0));
        }
    } else {
        LFS(0, F_48);
        LFS(1, F_1);
        R(0) = gm_u8(R(31) + 911);
        cr_fcmp(ctx, 0, F(31), F(0));
        LFS(2, sp + 8);
        LFS(0, F_6500);
        R(0) = R(0) << 16;
        STFS(sp + 48, 1);
        R(5) = R(0) | 0x4u;
        STFS(sp + 52, 1);
        STFS(sp + 56, 1);
        STFS(sp + 36, 30);
        STFS(sp + 40, 2);
        STFS(sp + 44, 0);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            STFS(sp + 12, 1);
            R(4) = sp + 36;
            R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
            R(7) = sp + 12;
            STFS(sp + 16, 1);
            R(6) = -1;
            STFS(sp + 20, 1);
            BL(0x80043950u, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
            R(3) = gm_u32(DBG_C_M_BG_P);
            R(4) = 14;
            LFS(1, sp + 36);
            LFS(2, sp + 40);
            BL(0x80043964u, hle_setWaterInWave__5dBg_cFffUc);
        } else {
            STFS(sp + 24, 1);
            R(4) = sp + 36;
            R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
            R(7) = sp + 24;
            STFS(sp + 28, 1);
            R(6) = -1;
            STFS(sp + 32, 1);
            BL(0x80043918u, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
            R(3) = gm_u32(DBG_C_M_BG_P);
            R(4) = 16;
            LFS(1, sp + 36);
            LFS(2, sp + 40);
            BL(0x8004392Cu, hle_setWaterInWave__5dBg_cFffUc);
        }
        R(0) = 1;
        gm_set_u8(R(31) + 976, R(0));
    }
}
/* 0x800439B0: (by use) the controllers of the players in the mask r4 shaken */
static void bc_shockPlayers(GM_CTX) {
    I2_FN(0x800439B0u);
    NV_R(31, 1);
    NV_R(30, 0);
    NV_R(29, R(4));
    for (;;) {
        if (CMPS(R(0) = R(29) & R(31), 0) != 0) {
            R(3) = gm_u32(DQUAKE_C_M_INSTANCE);
            R(4) = (uint32_t)(int8_t)R(30);
            R(5) = 7;
            R(6) = 2;
            R(7) = 0;
            R(8) = 0;
            BL(0x800439F8u, fn_800D8B00);
        }
        NV_R(30, R(30) + 1);
        NV_R(31, (R(31) << 1) & 0xFEu);
        if (CMPS(R(30), 4) >= 0) return;
        GM_LOOP();
    }
}
/* 0x80043A30: (by use): calls getCtrlPlayer, testFlag, bc_isFoot */
static void bc_43A30(GM_CTX) {
    I2_FN(0x80043A30u);
    NV_R(31, 0);
    NV_R(29, R(3));
    R(3) = (uint32_t)(int8_t)R(4);
    BL(0x80043A58u, hle_getCtrlPlayer__9daPyMng_cFi);
    LFS(2, F_160);
    NV_R(30, R(3));
    LFS(1, R(29) + 176);
    LFS(3, R(3) + 176);
    FS(0, F(2) + F(1));
    if (F_GT(F(3), F(0)) || (FS(0, F(1) - F(2)), F_LT(F(3), F(0)))) {
        NV_R(31, 1);
    }
    R(3) = R(30);
    R(4) = STATUS_GOAL_POLE_TOUCHED;
    BL(0x80043A90u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, 1);
    }
    R(3) = R(30);
    R(4) = STATUS_45;
    BL(0x80043AA8u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, 1);
    }
    R(3) = R(30);
    R(4) = STATUS_OUT_OF_PLAY;
    BL(0x80043AC0u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, 1);
    }
    R(3) = R(30);
    R(4) = STATUS_SWIM;
    BL(0x80043AD8u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, 1);
    }
    if (CMPS(R(0) = gm_u32(R(29) + 1076), 0) != 0) {
        if (CMPS(R(0), 1) != 0) {
            if (CMPS(R(0), 2) != 0) {
                LFS(2, R(29) + 172);
                LFS(1, R(29) + 1080);
                LFS(3, R(30) + 172);
                FS(0, F(2) + F(1));
                if (F_GE(F(3), F(0)) || (FS(0, F(2) - F(1)), F_LE(F(3), F(0)))) {
                    R(3) = R(30) + 492;
                    BL(0x80043C28u, hle_isFoot__5dBc_cFv);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(31, 1);
                    }
                } else {
                    R(3) = R(30) + 492;
                    BL(0x80043C40u, hle_isFoot__5dBc_cFv);
                    if (CMPS(R(3), 0) != 0
                        && (R(3) = gm_u32(R(30) + 628), CMPS(R(0) = R(3) & 0x15u, 0) == 0)
                        && CMPS(R(0) = R(3) & 0x2Au, 0) == 0) {
                        NV_R(31, 1);
                    }
                }
            } else {
                LFS(2, F_16);
                R(0) = 0;
                LFS(1, R(29) + 176);
                LFS(3, R(30) + 176);
                FS(0, F(2) + F(1));
                if (F_GE(F(3), F(0)) || (FS(0, F(1) - F(2)), F_LE(F(3), F(0)))) {
                    R(0) = 1;
                }
                LFS(2, R(29) + 172);
                LFS(1, R(29) + 1080);
                LFS(3, R(30) + 172);
                FS(0, F(2) + F(1));
                if (F_GE(F(3), F(0)) || (FS(0, F(2) - F(1)), F_LE(F(3), F(0)))) {
                    R(0) = 1;
                }
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(30) + 492;
                    BL(0x80043BD0u, hle_isFoot__5dBc_cFv);
                    if (CMPS(R(3), 0) != 0
                        && (R(3) = gm_u32(R(30) + 628), CMPS(R(0) = R(3) & 0x15u, 0) == 0)
                        && CMPS(R(0) = R(3) & 0x2Au, 0) == 0) {
                        NV_R(31, 1);
                    }
                } else {
                    R(3) = R(30) + 492;
                    BL(0x80043BB8u, hle_isFoot__5dBc_cFv);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(31, 1);
                    }
                }
            }
        } else {
            R(3) = R(30) + 492;
            BL(0x80043B18u, hle_isFoot__5dBc_cFv);
            if (CMPS(R(3), 0) != 0
                && (R(3) = gm_u32(R(30) + 628), CMPS(R(0) = R(3) & 0x15u, 0) == 0)
                && CMPS(R(0) = R(3) & 0x2Au, 0) == 0) {
                NV_R(31, 1);
            }
        }
    } else {
        R(3) = R(30) + 492;
        BL(0x80043AF8u, hle_isFoot__5dBc_cFv);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, 1);
        }
    }
    R(3) = R(30);
    R(4) = STATUS_53;
    BL(0x80043C6Cu, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
    } else {
        NV_R(31, 1);
        R(3) = R(31);
    }
}
/* 0x80043CA0: (by use) the eight riders' numbers cleared (-1) */
static void bc_riders_clear(GM_CTX) {
    R(0) = -1;
    gm_set_u8(R(3) + 1090, R(0));
    gm_set_u8(R(3) + 1091, R(0));
    gm_set_u8(R(3) + 1092, R(0));
    gm_set_u8(R(3) + 1093, R(0));
    gm_set_u8(R(3) + 1094, R(0));
    gm_set_u8(R(3) + 1095, R(0));
    gm_set_u8(R(3) + 1096, R(0));
    gm_set_u8(R(3) + 1097, R(0));
}
/* 0x80043CD0: (by use): a leaf */
static void bc_43CD0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1090);
    R(4) = (uint32_t)(int8_t)R(4);
    R(0) = (uint32_t)(int8_t)R(0);
    if (CMPS(R(4), R(0)) != 0) {
        R(0) = gm_u8(R(3) + 1091);
        R(0) = (uint32_t)(int8_t)R(0);
        if (CMPS(R(4), R(0)) != 0) {
            R(0) = gm_u8(R(3) + 1092);
            R(0) = (uint32_t)(int8_t)R(0);
            if (CMPS(R(4), R(0)) != 0) {
                R(0) = gm_u8(R(3) + 1093);
                R(0) = (uint32_t)(int8_t)R(0);
                if (CMPS(R(4), R(0)) != 0) {
                    R(0) = gm_u8(R(3) + 1094);
                    R(0) = (uint32_t)(int8_t)R(0);
                    if (CMPS(R(4), R(0)) != 0) {
                        R(0) = gm_u8(R(3) + 1095);
                        R(0) = (uint32_t)(int8_t)R(0);
                        if (CMPS(R(4), R(0)) != 0) {
                            R(0) = gm_u8(R(3) + 1096);
                            R(0) = (uint32_t)(int8_t)R(0);
                            if (CMPS(R(4), R(0)) != 0) {
                                R(0) = gm_u8(R(3) + 1097);
                                R(0) = (uint32_t)(int8_t)R(0);
                                if (CMPS(R(4), R(0)) != 0) {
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
/* 0x80043DA0: (by use): a leaf */
static void bc_43DA0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1090);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0) {
        R(0) = gm_u8(R(3) + 1091);
        if (CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0) {
            R(0) = gm_u8(R(3) + 1092);
            if (CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0) {
                R(0) = gm_u8(R(3) + 1093);
                if (CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0) {
                    R(0) = gm_u8(R(3) + 1094);
                    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0) {
                        R(0) = gm_u8(R(3) + 1095);
                        if (CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0) {
                            R(0) = gm_u8(R(3) + 1096);
                            if (CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0) {
                                R(0) = gm_u8(R(3) + 1097);
                                if (CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) == 0) {
                                    gm_set_u8(R(3) + 1097, R(4));
                                }
                            } else {
                                gm_set_u8(R(3) + 1096, R(4));
                            }
                        } else {
                            gm_set_u8(R(3) + 1095, R(4));
                        }
                    } else {
                        gm_set_u8(R(3) + 1094, R(4));
                    }
                } else {
                    gm_set_u8(R(3) + 1093, R(4));
                }
            } else {
                gm_set_u8(R(3) + 1092, R(4));
            }
        } else {
            gm_set_u8(R(3) + 1091, R(4));
        }
    } else {
        gm_set_u8(R(3) + 1090, R(4));
    }
}
/* 0x80043E60: (by use) the riders after r4 moved up one */
static void bc_riders_shift(GM_CTX) {
    SUBFIC(0, 4, 7);
    R(5) = -1;
    ctx->ctr = R(0);
    if (CMPS(R(4), 7) < 0) {
        for (;;) {
            R(7) = R(3) + R(4);
            R(6) = gm_u8(R(7) + 1091);
            if (CMPS(R(0) = (uint32_t)(int8_t)R(6), -1) == 0) return;
            gm_set_u8(R(7) + 1090, R(6));
            gm_set_u8(R(7) + 1091, R(5));
            R(4) = R(4) + 1;
            if (--ctx->ctr == 0) return;
            GM_LOOP();
        }
    }
}
/* 0x80043EB0: (by use) a rider taken out of the list */
static void bc_riders_remove(GM_CTX) {
    R(0) = 8;
    R(6) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(5) = R(3) + R(6);
        R(0) = gm_u8(R(5) + 1090);
        R(0) = (uint32_t)(int8_t)R(0);
        if (CMPS(R(4), R(0)) == 0) break;
        R(6) = R(6) + 1;
        if (--ctx->ctr == 0) return;
        GM_LOOP();
    }
    R(0) = -1;
    gm_set_u8(R(5) + 1090, R(0));
    R(0) = gm_u8(R(5) + 1091);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0) {
        R(4) = R(6);
        hle_fn_80043E60(ctx, base);   /* bc_riders_shift */
    }
}
/* 0x80043F10: (by use): calls bc_riders_remove */
static void bc_43F10(GM_CTX) {
    I2_FN(0x80043F10u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80043F30u, hle_fn_80043EB0);   /* bc_riders_remove */
    R(0) = gm_u8(R(30) + 1090);
    R(5) = 0;
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0
        && (R(0) = gm_u8(R(30) + 1091), R(5) = 1, CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0)
        && (R(0) = gm_u8(R(30) + 1092), R(5) = 2, CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0)
        && (R(0) = gm_u8(R(30) + 1093), R(5) = 3, CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0)) {
        R(0) = gm_u8(R(30) + 1094);
        R(5) = 4;
        if (CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0
            && (R(0) = gm_u8(R(30) + 1095), R(5) = 5, CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0)
            && (R(0) = gm_u8(R(30) + 1096), R(5) = 6, CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0)
            && (R(0) = gm_u8(R(30) + 1097), R(5) = 7, CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0)) {
            R(5) = 8;
        }
    }
    if (CMPS(R(5), 6) > 0) {
        R(5) = 6;
    }
    R(3) = R(5) + 1;
    if (CMPS(R(5), 0) < 0) {
        gm_set_u8(R(30) + 1090, R(31));
    } else {
        R(0) = R(3) >> 3;
        ctx->ctr = R(0);
        if (CMPS(R(0), 0) != 0) {
            for (;;) {
                R(4) = R(30) + R(5);
                R(5) = R(5) - 1;
                R(0) = gm_u8(R(4) + 1090);
                gm_set_u8(R(4) + 1091, R(0));
                R(4) = R(30) + R(5);
                R(5) = R(5) - 1;
                R(0) = gm_u8(R(4) + 1090);
                gm_set_u8(R(4) + 1091, R(0));
                R(4) = R(30) + R(5);
                R(5) = R(5) - 1;
                R(0) = gm_u8(R(4) + 1090);
                gm_set_u8(R(4) + 1091, R(0));
                R(4) = R(30) + R(5);
                R(5) = R(5) - 1;
                R(0) = gm_u8(R(4) + 1090);
                gm_set_u8(R(4) + 1091, R(0));
                R(4) = R(30) + R(5);
                R(5) = R(5) - 1;
                R(0) = gm_u8(R(4) + 1090);
                gm_set_u8(R(4) + 1091, R(0));
                R(4) = R(30) + R(5);
                R(5) = R(5) - 1;
                R(0) = gm_u8(R(4) + 1090);
                gm_set_u8(R(4) + 1091, R(0));
                R(4) = R(30) + R(5);
                R(5) = R(5) - 1;
                R(0) = gm_u8(R(4) + 1090);
                gm_set_u8(R(4) + 1091, R(0));
                R(4) = R(30) + R(5);
                R(5) = R(5) - 1;
                R(0) = gm_u8(R(4) + 1090);
                gm_set_u8(R(4) + 1091, R(0));
                if (--ctx->ctr == 0) break;
                GM_LOOP();
            }
            if (CMPS(R(3) = R(3) & 0x7u, 0) == 0) {
                gm_set_u8(R(30) + 1090, R(31));
                return;
            }
        }
        ctx->ctr = R(3);
        for (;;) {
            R(4) = R(30) + R(5);
            R(5) = R(5) - 1;
            R(0) = gm_u8(R(4) + 1090);
            gm_set_u8(R(4) + 1091, R(0));
            if (--ctx->ctr == 0) break;
            GM_LOOP();
        }
        gm_set_u8(R(30) + 1090, R(31));
    }
}
/* 0x800440C0: (by use): calls getCtrlPlayer, bc_riders_remove, bc_43CD0, bc_43DA0 */
static void bc_440C0(GM_CTX) {
    I2_FN(0x800440C0u); R11_AT(32);
    R(0) = gm_u8(R(3) + 1088);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(31, 0);
    if (CMPU(R(0), R(4)) == 0) {
        R(0) = R(27) | R(31);
        gm_set_u8(R(26) + 1088, R(0));
        R(3) = gm_u8(R(26) + 1090);
    } else {
        NV_R(30, 1);
        NV_R(29, 0);
        for (;;) {
            R(3) = R(29);
            NV_R(28, 0);
            BL(0x80044100u, hle_getCtrlPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0
                && (R(12) = gm_u32(R(3) + 96),
                    R(12) = gm_u32(R(12) + 224),
                    ctx->ctr = R(12),
                    BCTRL(0x80044118u),
                    CMPS(R(3), 0) != 0)) {
                NV_R(28, 1);
            }
            if (CMPS(R(28), 0) == 0) {
                if (CMPS(R(3) = R(27) & R(30), 0) == 0
                    || (R(0) = gm_u8(R(26) + 1088), CMPS(R(0) = R(0) & R(30), 0) != 0)) {
                    if (CMPS(R(3), 0) == 0 && (R(0) = gm_u8(R(26) + 1088), CMPS(R(0) = R(0) & R(30), 0) != 0)) {
                        R(12) = gm_u32(R(26) + 96);
                        R(3) = R(26);
                        R(4) = (uint32_t)(int8_t)R(29);
                        R(12) = gm_u32(R(12) + 224);
                        VCALL(12, 0x80044190u);
                        if (CMPS(R(3), 0) == 0) {
                            NV_R(31, R(31) | R(30));
                        } else {
                            R(3) = R(26);
                            R(4) = R(29) & 0xFFu;
                            BL(0x800441A4u, hle_fn_80043EB0);   /* bc_riders_remove */
                        }
                    }
                } else {
                    R(3) = R(26);
                    R(4) = R(29) & 0xFFu;
                    BL(0x8004414Cu, hle_fn_80043CD0);
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = R(26);
                        R(4) = R(29) & 0xFFu;
                        BL(0x80044160u, hle_fn_80043DA0);
                    }
                }
            }
            NV_R(29, R(29) + 1);
            NV_R(30, (R(30) << 1) & 0xFEu);
            if (CMPS(R(29), 4) >= 0) break;
            GM_LOOP();
        }
        R(0) = R(27) | R(31);
        gm_set_u8(R(26) + 1088, R(0));
        R(3) = gm_u8(R(26) + 1090);
    }
}
/* 0x800441E0: (by use): calls testFlag, setFlag, bc_440C0 */
static void bc_441E0(GM_CTX) {
    I2_FN(0x800441E0u); R11_AT(48);
    NV_R(26, gm_u32(R(3) + 992));
    NV_R(29, R(3));
    NV_R(30, R(4));
    NV_R(31, 0);
    NV_R(27, D_8042B7C8);
    NV_R(28, 40);
    for (;;) {
        if (CMPS(R(26), 0) == 0) break;
        GM_LOOP();
        NV_R(24, gm_u32(R(26) + 4));
        if (CMPU(R(0) = gm_u8(R(24) + 908), 1) == 0 || CMPU(R(0), 2) == 0) {
            NV_R(25, 0);
            if (CMPS(R(24), 0) != 0
                && (R(12) = gm_u32(R(24) + 96),
                    R(3) = R(24),
                    R(12) = gm_u32(R(12) + 224),
                    ctx->ctr = R(12),
                    BCTRL(0x80044248u),
                    CMPS(R(3), 0) != 0)) {
                NV_R(25, 1);
            }
            if (CMPS(R(25), 0) == 0
                && (R(3) = R(24), R(4) = STATUS_45, BL(0x80044268u, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) == 0)) {
                R(3) = R(24);
                R(4) = STATUS_5C;
                BL(0x8004427Cu, hle_setFlag__10daPlBase_cFi);
                R(12) = gm_u32(R(24) + 96);
                R(3) = R(24);
                R(12) = gm_u32(R(12) + 108);
                VCALL(12, 0x80044290u);
                R(0) = gm_u8(R(3));
                R(3) = R(24);
                R(12) = gm_u32(R(24) + 96);
                R(0) = (uint32_t)(int8_t)R(0);
                R(0) = gm_u8(R(27) + R(0));
                R(12) = gm_u32(R(12) + 108);
                NV_R(31, R(31) | R(0));
                VCALL(12, 0x800442B4u);
                R(0) = gm_u8(R(3));
                R(0) = (uint32_t)(int8_t)R(0);
                R(3) = R(29) + R(0);
                gm_set_u8(R(3) + 1104, R(28));
            }
        }
        NV_R(26, gm_u32(R(26) + 12));
    }
    R(0) = 2;
    R(5) = 1;
    R(6) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(4) = R(29) + R(6);
        R(3) = gm_u8(R(4) + 1104);
        if (CMPS(R(0) = (uint32_t)(int8_t)R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u8(R(4) + 1104, R(0));
        }
        R(0) = R(31) & 0xFFu;
        if (CMPS(R(0) = R(0) & R(5), 0) == 0
            && (R(0) = gm_u8(R(4) + 1104), CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) != 0)) {
            R(0) = R(31) | R(5);
            NV_R(31, R(0) & 0xFFu);
        }
        R(6) = R(6) + 1;
        R(5) = (R(5) << 1) & 0xFEu;
        R(4) = R(29) + R(6);
        R(3) = gm_u8(R(4) + 1104);
        if (CMPS(R(0) = (uint32_t)(int8_t)R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u8(R(4) + 1104, R(0));
        }
        R(0) = R(31) & 0xFFu;
        if (CMPS(R(0) = R(0) & R(5), 0) == 0
            && (R(0) = gm_u8(R(4) + 1104), CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) != 0)) {
            R(0) = R(31) | R(5);
            NV_R(31, R(0) & 0xFFu);
        }
        R(5) = (R(5) << 1) & 0xFEu;
        R(6) = R(6) + 1;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = R(29);
    R(4) = R(31) & 0xFFu;
    BL(0x80044370u, hle_fn_800440C0);
    gm_set_u8(R(30), R(3));
    R(3) = R(31);
}
/* 0x80044390: (by use) the actor's destructor (its StandOnTopCollider at + 976) */
static void bc_lift_dt(GM_CTX) {
    I2_FN(0x80044390u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        ADDIC(3, 3, 976);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x800443C4u, __dt__13BasicColliderFv_800DAE00);
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x800443D0u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x800443E0u, hle__Z17FreeFromGameHeap1Pv);
            R(3) = R(30);
        }
    }
}
/* 0x80044400: __dt__18StandOnTopColliderFv */
static void bc_dt_44400(GM_CTX) {
    I2_FN(0x80044400u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0 || (R(4) = 0, BL(0x8004442Cu, __dt__13BasicColliderFv_800DAE00), CMPS(R(31), 0) <= 0)) {
        R(3) = R(30);
    } else {
        R(3) = R(30);
        BL(0x8004443Cu, __dl__FPv_802B9280);
        R(3) = R(30);
    }
}
/* 0x80044460: (by use): calls fn_8016A960, bc_tex48_size, fn_802B9260, bc_tex48_init ...; reads
   EGG_HEAP_SCURRENTHEAP */
static void bc_44460(GM_CTX) {
    I2_FN(0x80044460u);
    const gptr sp = gm_frame_sp;
    R(4) = 8192;
    R(6) = D_804278E8;
    R(7) = 32;
    R(8) = 0;
    NV_R(29, R(3));
    R(3) = R(3) + 936;
    R(5) = gm_u32(EGG_HEAP_SCURRENTHEAP);
    BL(0x80044498u, hle_fn_8016A960);
    NV_R(31, gm_u32(D_80429E10));
    R(3) = R(31);
    BL(0x800444A4u, hle_fn_80087CA0);   /* bc_tex48_size */
    R(0) = R(3) + 1;
    R(4) = 32;
    R(3) = R(0) & 0xFFFFFFFEu;
    BL(0x800444B4u, fn_802B9260);
    NV_R(30, R(3));
    R(3) = R(31);
    R(4) = R(30);
    BL(0x800444C4u, hle_fn_80087CF0);   /* bc_tex48_init */
    R(4) = R(30);
    R(3) = R(29) + 968;
    R(7) = R(29) + 936;
    R(5) = 128;
    R(6) = -1;
    BL(0x800444DCu, fn_8000E840);
    R(3) = sp + 12;
    BL(0x800444E4u, fn_8010A2C0);
    R(0) = gm_u8(sp + 12);
    R(3) = sp + 8;
    gm_set_u8(R(29) + 1008, R(0));
    R(0) = gm_u8(sp + 13);
    gm_set_u8(R(29) + 1009, R(0));
    R(0) = gm_u8(sp + 14);
    gm_set_u8(R(29) + 1010, R(0));
    R(0) = gm_u8(sp + 15);
    gm_set_u8(R(29) + 1011, R(0));
    BL(0x8004450Cu, fn_8010A350);
    R(0) = gm_u8(sp + 8);
    R(3) = R(29) + 936;
    gm_set_u8(R(29) + 1012, R(0));
    R(0) = gm_u8(sp + 9);
    gm_set_u8(R(29) + 1013, R(0));
    R(0) = gm_u8(sp + 10);
    gm_set_u8(R(29) + 1014, R(0));
    R(0) = gm_u8(sp + 11);
    gm_set_u8(R(29) + 1015, R(0));
    BL(0x80044534u, hle_fn_8016A9B0);
}
/* 0x80044550: (by use): calls CosFIdx, SinFIdx */
static void bc_44550(GM_CTX) {
    I2_FN(0x80044550u); R11_AT(64);
    const gptr sp = gm_frame_sp;
    R(4) = (uint32_t)(int32_t)gm_s16(R(3) + 1102);
    R(0) = 0x43300000u;
    LFS(0, F_0_B7E4);
    NV_R(29, R(3) + 1028);
    R(4) = R(4) - 16384;
    gm_set_u32(sp + 24, R(0));
    R(0) = (uint32_t)(int16_t)R(4);
    LFD(3, D_I2F);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    LFS(1, F_0_125);
    NV_R(26, R(3));
    LFD(2, sp + 24);
    NV_R(28, R(29) + 64);
    STFS(R(3) + 916, 0);
    NV_R(31, sp + 18);
    FS(29, F(2) - F(3));
    LFS(28, F_16384);
    STFS(R(3) + 920, 0);
    NV_R(30, sp + 16);
    LFS(30, D_80429C78);
    FS(29, F(29) * F(1));
    STFS(R(3) + 924, 0);
    LFS(31, F_0_00390625);
    for (;;) {
        FCTIWZ(0, 28);
        STFS(R(29), 30);
        STFD(sp + 24, 0);
        NV_R(27, gm_u32(sp + 28));
        gm_set_u16(R(29) + 4, R(27));
        gm_set_u16(sp + 18, R(27));
        psq_l(ctx, base, 0, R(31), 1, 3);
        FS(1, F(31) * F(0));
        BL(0x80044608u, hle_CosFIdx__Q24nw4r4mathFf);
        FS(1, F(30) * F(1));
        LFS(0, R(26) + 916);
        FS(0, F(0) + F(1));
        STFS(R(26) + 916, 0);
        gm_set_u16(sp + 16, R(27));
        psq_l(ctx, base, 0, R(30), 1, 3);
        FS(1, F(31) * F(0));
        BL(0x80044628u, hle_SinFIdx__Q24nw4r4mathFf);
        FS(1, F(30) * F(1));
        LFS(0, R(26) + 920);
        NV_R(29, R(29) + 8);
        FS(28, F(28) + F(29));
        FS(0, F(0) + F(1));
        STFS(R(26) + 920, 0);
        if (CMPU(R(29), R(28)) >= 0) break;
        GM_LOOP();
    }
    FCTIWZ(1, 28);
    LFS(0, F_16_B7EC);
    STFS(R(29), 0);
    R(3) = sp + 14;
    STFD(sp + 24, 1);
    NV_R(27, gm_u32(sp + 28));
    gm_set_u16(R(29) + 4, R(27));
    LFS(1, R(26) + 920);
    LFS(0, R(26) + 916);
    STFS(R(26) + 928, 0);
    STFS(R(26) + 932, 1);
    gm_set_u16(sp + 14, R(27));
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80044688u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(2, F_32);
    R(3) = sp + 12;
    LFS(0, R(26) + 928);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(26) + 928, 0);
    gm_set_u16(sp + 12, R(27));
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800446B4u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, F_32);
    R(3) = sp + 10;
    LFS(0, R(26) + 932);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(26) + 932, 0);
    gm_set_u16(sp + 10, R(27));
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800446E0u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(2, F_8);
    R(3) = sp + 8;
    LFS(0, R(26) + 916);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(26) + 916, 0);
    gm_set_u16(sp + 8, R(27));
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x8004470Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, F_8);
    LFS(0, R(26) + 920);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(26) + 920, 0);
}
/* 0x80044760: (by use) the actor's create */
static void bc_lift_create(GM_CTX) {
    I2_FN(0x80044760u);
    NV_R(31, R(3));
    BL(0x80044778u, hle_fn_80044460);
    R(0) = 16384;
    gm_set_u16(R(31) + 1102, R(0));
    R(3) = R(31);
    BL(0x80044788u, hle_fn_80044550);
    LFS(0, F_0_B7E4);
    R(3) = R(31) + 1028;
    R(0) = 9;
    gm_set_u32(R(31) + 1016, R(3));
    R(3) = 1;
    STFS(R(31) + 1020, 0);
    gm_set_u8(R(31) + 1024, R(0));
}
/* 0x800447C0: (by use) the actor's draw: matrix, model */
static void bc_lift_draw(GM_CTX) {
    I2_FN(0x800447C0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + 172);
    LFS(2, R(3) + 176);
    LFS(3, R(3) + 180);
    R(3) = R(3) + 124;
    BL(0x800447E8u, PSMTXTrans_801C0BD0);
    LFS(1, F_1_B800);
    R(3) = sp + 8;
    FMR(2, 1);
    FMR(3, 1);
    BL(0x800447FCu, PSMTXScale_801C0C60);
    R(3) = R(31) + 124;
    R(4) = sp + 8;
    R(5) = R(3);
    BL(0x8004480Cu, PSMTXConcat_801C0540);
    R(3) = R(31) + 968;
    R(4) = R(31) + 124;
    BL(0x80044818u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(12) = gm_u32(R(31) + 968);
    R(3) = R(31) + 968;
    R(12) = gm_u32(R(12) + 20);
    VCALL(12, 0x8004482Cu);
    R(3) = 1;
}
/* 0x80044850: (by use) the actor's doDelete: the model */
static void bc_lift_doDelete(GM_CTX) {
    I2_FN(0x80044850u);
    NV_R(31, R(3));
    BL(0x80044868u, hle_fn_8016A5D0);
    if (CMPU(R(0) = gm_u32(R(31) + 956), R(3)) == 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 968);
        R(3) = R(31) + 968;
        R(12) = gm_u32(R(12) + 16);
        VCALL(12, 0x80044888u);
        R(3) = 1;
    }
}
/* 0x800448A0: (by use) the actor's destructor (the model, the heap) */
static void bc_lift_dt2(GM_CTX) {
    I2_FN(0x800448A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        ADDIC(3, 3, 968);
        if (CMPS(R(3), 0) != 0 && !CR_BIT(ctx, 2) && !CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x800448DCu, hle___dt__Q23m3d9scnLeaf_cFv);
        }
        R(3) = R(30) + 936;
        R(4) = -1;
        BL(0x800448E8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x800448F4u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x80044904u, hle__Z17FreeFromGameHeap1Pv);
            R(3) = R(30);
        }
    }
}
/* 0x80044920: the static init: 32 x 0.125 */
static void bc_lift_sinit(GM_CTX) {
    LFS(1, F_32_B7D0);
    LFS(0, F_0_125);
    FS(0, F(1) * F(0));
    STFS(D_80429C78, 0);
}
/* 0x8006CF40: __ct__5dBc_cFv */
static void bc_ct(GM_CTX) {
    I2_FN(0x8006CF40u);
    R(4) = D_8030F3D0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + BC_VTABLE, R(4));
    BL(0x8006CF64u, hle_init__5dBc_cFv);
    R(5) = 0;
    R(0) = R(31) + BC_LAYER_EC;
    R(4) = 1;
    gm_set_u32(R(31) + BC_RC, R(5));
    R(3) = R(31);
    gm_set_u8(R(31) + BC_AMI_LINE, R(4));
    gm_set_u8(R(31) + BC_LAYER_EC, R(5));
    gm_set_u32(R(31) + BC_LAYER, R(0));
}
/* 0x8006CFA0: __dt__5dBc_cFv */
static void bc_dt_6CFA0(GM_CTX) {
    I2_FN(0x8006CFA0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
    } else {
        BL(0x8006CFC8u, __dl__FPv_802B9280);
        R(3) = R(31);
    }
}
/* 0x8006CFE0: init__5dBc_cFv */
static void bc_init(GM_CTX) {
    R(4) = 0;
    R(0) = -1;
    gm_set_u32(R(3) + BC_SENSOR_FOOT, R(4));
    gm_set_u32(R(3) + BC_SENSOR_HEAD, R(4));
    gm_set_u32(R(3) + BC_SENSOR_WALL, R(4));
    gm_set_u8(R(3) + BC_OWNING_PLR_NO, R(0));
    gm_set_u8(R(3) + BC_RIDE_PLR_NO, R(0));
    hle_clear2__14collisionMgr_cFv(ctx, base);
}
/* 0x8006D000: clear2__14collisionMgr_cFv */
static void bc_clear2(GM_CTX) {
    I2_FN(0x8006D000u);
    R(5) = D_802EF548;
    R(4) = D_802EF570;
    R(5) = (uint32_t)(int32_t)gm_s16(D_802EF548 + 20);
    R(7) = 0;
    R(4) = (uint32_t)(int32_t)gm_s16(D_802EF570 + 20);
    R(6) = 10;
    R(0) = 2;
    gm_set_u32(R(3) + BC_FLAGS, R(7));
    NV_R(31, R(3));
    gm_set_u8(R(3) + 189, R(6));
    gm_set_u16(R(3) + 190, R(5));
    gm_set_u8(R(3) + 192, R(6));
    gm_set_u16(R(3) + 194, R(4));
    gm_set_u16(R(3) + BC_ADJACENT_SLOPE_ANGLE, R(7));
    gm_set_u8(R(3) + BC_E2, R(0));
    gm_set_u8(R(3) + 164, R(7));
    gm_set_u8(R(3) + 172, R(7));
    gm_set_u8(R(3) + 184, R(7));
    gm_set_u8(R(3) + 185, R(7));
    BL(0x8006D068u, hle_Clear3__14collisionMgr_cFv);
    LFS(0, F_0_BC40);
    STFS(R(31) + BC_PUSH_FORCE, 0);
    STFS(R(31) + BC_PUSH_FORCE_Y, 0);
    STFS(R(31) + BC_PUSH_FORCE_Z, 0);
}
/* 0x8006D090: set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c */
static void bc_set(GM_CTX) {
    I2_FN(0x8006D090u);
    R(0) = R(3) + BC_LAYER_EC;
    NV_R(31, R(4));
    NV_R(30, R(3));
    gm_set_u32(R(3) + BC_OWNER, R(4));
    gm_set_u32(R(3) + BC_SENSOR_FOOT, R(5));
    gm_set_u32(R(3) + BC_SENSOR_HEAD, R(6));
    gm_set_u32(R(3) + BC_SENSOR_WALL, R(7));
    gm_set_u32(R(3) + BC_LAYER, R(0));
    if (CMPS(R(4), 0) != 0) {
        R(6) = R(4) + 172;
        R(5) = R(4) + 184;
        R(0) = R(4) + 232;
        gm_set_u32(R(3) + BC_OWNER_POS, R(6));
        gm_set_u32(R(3) + BC_OWNER_LAST_POS, R(5));
        gm_set_u32(R(3) + BC_OWNER_SPEED, R(0));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + 96);
        R(12) = gm_u32(R(12) + 108);
        VCALL(12, 0x8006D0F8u);
        R(3) = gm_u8(R(3));
        R(0) = R(31) + 911;
        gm_set_u8(R(30) + BC_OWNING_PLR_NO, R(3));
        gm_set_u32(R(30) + BC_LAYER, R(0));
    }
}
/* 0x8006D120: (by use) bool: a float raised by 8 up to a limit */
static void bc_addClamp8(GM_CTX) {
    LFS(2, R(3));
    if (!F_GE(F(2), F(1))) {
        LFS(0, F_8_BC44);
        FS(0, F(2) + F(0));
        STFS(R(3), 0);
        if (!F_GT(F(0), F(1))) {
            R(3) = 0;
        } else {
            STFS(R(3), 1);
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}
/* 0x8006D160: (by use) a unit type's bit 1 */
static void bc_unitIsSolidBit(GM_CTX) {
    R(3) = (R(3) >> 1) & 0x1u;
}
/* 0x8006D170: (by use) on a dBc_c: calls bc_getActingPlrNo, bc_unitIsSolidBit, bc_88B30, fn_80060250 ...; reads
   DAUDIO_G_PSNDOBJMAP, DBG_C_M_BG_P */
static void bc_6D170(GM_CTX) {
    I2_FN(0x8006D170u); R11_AT(128);
    const gptr sp = gm_frame_sp;
    LFS(1, R(7) + 4);
    NV_R(29, R(3));
    NV_R(25, R(4));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(30, R(7));
    NV_R(31, R(8));
    BL(0x8006D1A4u, hle_fn_80070530);   /* bc_getActingPlrNo */
    R(0) = (uint32_t)(int8_t)R(3);
    NV_R(28, R(3));
    if (CMPS(R(0), -1) != 0) {
        R(3) = R(25);
        BL(0x8006D1C4u, hle_fn_8006D160);   /* bc_unitIsSolidBit */
        if (CMPS(R(3), 0) != 0) {
            if (CMPS(R(0) = R(27) & 0x40000u, 0) != 0) {
                if (CMPU(R(27) = R(26) & 0xFFu, 2) == 0) {
                    R(3) = 1;
                    return;
                }
                LFS(0, R(30) + 8);
                R(3) = (uint32_t)(int8_t)R(28);
                LFS(1, R(30) + 4);
                LFS(2, R(30));
                STFS(sp + 40, 2);
                STFS(sp + 44, 1);
                STFS(sp + 48, 0);
                BL(0x8006D208u, hle_fn_80060250);
                R(4) = (uint32_t)(int8_t)R(28);
                R(3) = 100;
                BL(0x8006D214u, hle_addScore__9daPyMng_cFii);
                if (CMPU(R(27), 4) != 0) {
                    R(3) = sp + 40;
                    BL(0x8006D230u, fn_80094370);
                } else {
                    R(3) = sp + 40;
                    BL(0x8006D224u, fn_80094390);
                }
                LFS(0, R(30) + 4);
                R(4) = 0x43300000u;
                LFS(1, R(30));
                R(3) = (uint32_t)(int8_t)R(28);
                FCTIWZ(2, 0);
                LFS(0, F_0_BC40);
                FCTIWZ(1, 1);
                gm_set_u32(sp + 64, R(4));
                LFD(3, D_I2F_BC48);
                STFD(sp + 56, 2);
                LFS(2, F_8_BC44);
                STFD(sp + 72, 1);
                R(5) = gm_u32(sp + 60);
                R(0) = gm_u32(sp + 76);
                R(5) = R(5) & 0xFFF0u;
                gm_set_u32(sp + 80, R(4));
                R(0) = R(0) & 0xFFF0u;
                R(4) = (uint32_t)(int16_t)R(5);
                STFS(sp + 36, 0);
                R(0) = (uint32_t)(int16_t)R(0);
                R(4) = R(4) ^ 0x80000000u;
                gm_set_u32(sp + 68, R(4));
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 84, R(0));
                LFD(1, sp + 64);
                LFD(0, sp + 80);
                FS(1, F(1) - F(3));
                FS(0, F(0) - F(3));
                FS(1, F(1) - F(2));
                FS(0, F(2) + F(0));
                STFS(sp + 32, 1);
                STFS(sp + 28, 0);
                BL(0x8006D2B4u, getRemotePlayer__6dAudioFi_80069530);
                NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
                NV_R(28, R(3));
                R(3) = sp + 8;
                R(4) = sp + 28;
                BL(0x8006D2C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(27);
                R(6) = R(28);
                R(5) = sp + 8;
                R(4) = 567;
                BL(0x8006D2DCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                if (CMPS(R(31), 0) != 0) {
                    LFS(0, R(30) + 4);
                    R(7) = 0;
                    LFS(1, R(30));
                    FNEG(0, 0);
                    R(3) = gm_u32(DBG_C_M_BG_P);
                    FCTIWZ(1, 1);
                    R(6) = gm_u8(R(29) + BC_LAYER_EC);
                    FCTIWZ(0, 0);
                    STFD(sp + 80, 1);
                    STFD(sp + 72, 0);
                    R(4) = gm_u32(sp + 84);
                    R(0) = gm_u32(sp + 76);
                    R(4) = R(4) & 0xFFF0u;
                    R(5) = R(0) & 0xFFF0u;
                    BL(0x8006D320u, hle_placeTile__8BgGmBaseFUsUsii);
                }
                R(3) = 1;
                return;
            }
            if (CMPS(R(0) = R(27) & 0x20000u, 0) != 0) {
                if (CMPU(R(5) = R(26) & 0xFFu, 2) == 0) {
                    R(3) = 1;
                    return;
                }
                LFS(0, R(30));
                R(4) = sp + 16;
                R(3) = gm_u32(D_80429E18);
                FCTIWZ(0, 0);
                STFD(sp + 80, 0);
                R(0) = gm_u32(sp + 84);
                R(0) = R(0) & 0xFFF0u;
                gm_set_u32(sp + 16, R(0));
                LFS(0, R(30) + 4);
                FNEG(0, 0);
                gm_set_u8(sp + 24, R(5));
                gm_set_u8(sp + 25, R(28));
                FCTIWZ(0, 0);
                STFD(sp + 72, 0);
                R(0) = gm_u32(sp + 76);
                R(0) = R(0) & 0xFFF0u;
                gm_set_u32(sp + 20, R(0));
                BL(0x8006D38Cu, hle_fn_80088B30);
                R(3) = 1;
                return;
            }
        }
        R(3) = 0;
    } else {
        R(3) = 0;
    }
}
/* 0x8006D3B0: (by use) bool: a coin-like unit (kinds 40 - 42) told to dBg_c */
static void bc_checkCoinUnit(GM_CTX) {
    I2_FN(0x8006D3B0u);
    const gptr sp = gm_frame_sp;
    R(8) = R(3);
    if (CMPS(R(4), 0) != 0
        || (R(4) = R(5) & 0xFFu, R(0) = R(4) + 216, CMPU(R(0) = R(0) & 0xFFu, 2) > 0)
        || CMPS(R(0) = R(6) & 0x80000u, 0) == 0) {
        R(3) = 0;
    } else {
        LFS(0, R(7) + 4);
        LFS(1, R(7));
        FNEG(0, 0);
        R(3) = gm_u32(DBG_C_M_BG_P);
        FCTIWZ(1, 1);
        R(7) = gm_u8(R(8) + BC_LAYER_EC);
        FCTIWZ(0, 0);
        STFD(sp + 8, 1);
        STFD(sp + 16, 0);
        R(5) = gm_u32(sp + 12);
        R(0) = gm_u32(sp + 20);
        R(5) = R(5) & 0xFFF0u;
        R(6) = R(0) & 0xFFF0u;
        BL(0x8006D41Cu, hle_fn_80078250);
        R(3) = 1;
    }
}
/* 0x8006D440: Clear3__14collisionMgr_cFv */
static void bc_Clear3(GM_CTX) {
    R(4) = -1;
    R(0) = 0;
    gm_set_u8(R(3) + BC_E1, R(4));
    gm_set_u8(R(3) + BC_E0, R(0));
}
/* 0x8006D460: (by use) on a dBc_c: calls getUnitType, getUnitKind, fmod */
static void bc_6D460(GM_CTX) {
    I2_FN(0x8006D460u); R11_AT(48);
    const gptr sp = gm_frame_sp;
    FMR(31, 1);
    NV_R(31, R(3));
    FMR(30, 2);
    R(3) = gm_u8(R(3) + BC_LAYER_EC);
    NV_R(27, R(4));
    BL(0x8006D49Cu, hle_getUnitType__5dBc_cFffUc);
    FMR(1, 31);
    NV_R(29, R(3));
    FMR(2, 30);
    R(3) = gm_u8(R(31) + BC_LAYER_EC);
    BL(0x8006D4B0u, hle_getUnitKind__5dBc_cFffUc);
    NV_R(30, R(3) & 0xFFu);
    NV_R(28, 0);
    if (CMPS(R(0) = R(29) & 0x1000u, 0) != 0) {
        cr_cmp_u(ctx, 1, R(30), 0x3u);
        if (!CR_BIT(ctx, 4)) {
            if (CMPU(R(0) = R(30) - 4, 2) > 0) {
                NV_R(28, 1);
            } else {
                FCTIWZ(0, 31);
                R(0) = 0x43300000u;
                R(3) = gm_u32(R(31) + BC_OWNER_POS);
                FNEG(1, 30);
                STFD(sp + 8, 0);
                LFS(0, R(3));
                R(3) = gm_u32(sp + 12);
                gm_set_u32(sp + 16, R(0));
                FS(30, F(31) - F(0));
                R(0) = R(3) & 0xFFF0u;
                LFD(4, D_I2F_BC48);
                R(0) = (uint32_t)(int16_t)R(0);
                LFS(0, F_8_BC44);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                LFD(2, D_16);
                LFD(3, sp + 16);
                FS(3, F(3) - F(4));
                FS(31, F(0) + F(3));
                BL(0x8006D570u, hle_fmod);
                FRSP(2, 1);
                LFS(4, F_0_BC40);
                if (CMPU(R(30), 4) == 0) {
                    LFS(1, F_16_BC58);
                    LFS(0, F_0_25);
                    FS(1, F(1) - F(2));
                    FS(4, F(1) * F(0));
                } else if (CMPU(R(30), 5) == 0) {
                    LFS(0, F_16_BC58);
                    LFS(1, F_0_125_BC64);
                    FS(2, F(0) - F(2));
                    LFS(0, F_2);
                    FS(1, F(2) * F(1));
                    FS(4, F(0) + F(1));
                } else if (CMPU(R(30), 6) == 0) {
                    LFS(1, F_16_BC58);
                    LFS(0, F_0_125_BC64);
                    FS(1, F(1) - F(2));
                    FS(4, F(1) * F(0));
                }
                R(3) = gm_u32(R(31) + BC_OWNER_POS);
                FABS(1, 30);
                LFS(0, F_1_BC68);
                LFS(2, R(3));
                FS(1, F(4) + F(1));
                FS(3, F(31) - F(2));
                FS(0, F(1) - F(0));
                FABS(1, 3);
                if (F_LT(F(1), F(0))) {
                    LFS(0, F_0_BC40);
                    if (!F_LT(F(30), F(0))) {
                        FS(0, F(31) + F(4));
                        if (F_LE(F(2), F(0))) {
                            NV_R(28, 1);
                        }
                    } else {
                        FS(0, F(31) - F(4));
                        if (F_GE(F(2), F(0))) {
                            NV_R(28, 1);
                        }
                    }
                }
            }
        } else if (CMPU(R(30), R(27)) == 0
                   && (CMPU(R(30), 2) == 0 || CR_BIT(ctx, 6) || (CMPU(R(30), 1) == 0 && (LFS(1, R(31) + BC_OWNER_POS_DELTA), LFS(0, F_0_BC40), F_LT(F(1), F(0)))) || (CMPS(R(30), 0) == 0 && (LFS(1, R(31) + BC_OWNER_POS_DELTA), LFS(0, F_0_BC40), F_GT(F(1), F(0)))))) {
            NV_R(28, 1);
        }
    }
    if (CMPS(R(28), 0) == 0) {
        R(0) = R(27) << 2;
        R(3) = D_802EF5E0;
        R(0) = gm_u32(R(3) + R(0));
        if (CMPS(R(0) = R(29) & R(0), 0) != 0) {
            R(0) = gm_u8(R(31) + BC_E0);
            R(0) = R(0) | 0x80u;
            gm_set_u8(R(31) + BC_E0, R(0));
        }
        R(3) = 0;
    } else {
        R(0) = gm_u8(R(31) + BC_E1);
        R(3) = 1;
        SLW(3, 3, 27);
        R(4) = gm_u8(R(31) + BC_E0);
        R(0) = (uint32_t)(int8_t)R(0);
        R(3) = R(3) & 0xFFu;
        R(3) = R(4) | R(3);
        gm_set_u8(R(31) + BC_E0, R(3));
        if (CMPU(R(0), R(30)) < 0) {
            gm_set_u8(R(31) + BC_E1, R(30));
        }
        R(3) = 1;
    }
}
/* 0x8006D6D0: (by use) a unit hit by the actor: the player's number, then hitUnitNo */
static void bc_hitUnit(GM_CTX) {
    I2_FN(0x8006D6D0u);
    FMR(31, 2);
    FMR(30, 1);
    FMR(1, 31);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x8006D710u, hle_fn_80070530);   /* bc_getActingPlrNo */
    NV_R(31, R(3));
    R(3) = R(28);
    BL(0x8006D71Cu, hle_fn_80070C80);
    FMR(1, 30);
    R(0) = R(3);
    FMR(2, 31);
    R(5) = gm_u8(R(28) + BC_LAYER_EC);
    R(3) = R(29);
    R(4) = R(30);
    R(6) = (uint32_t)(int8_t)R(31);
    R(7) = R(0) & 0xFFu;
    BL(0x8006D740u, hle_fn_8006D770);
}
/* 0x8006D770: (by use): calls getUnitType, getUnitKind, bc_88970 */
static void bc_6D770(GM_CTX) {
    I2_FN(0x8006D770u); R11_AT(80);
    const gptr sp = gm_frame_sp;
    FMR(30, 1);
    FMR(31, 2);
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, R(7));
    if (CMPS(R(0) = R(3) & 0x4000u, 0) != 0) {
        R(3) = R(28);
        BL(0x8006D7BCu, hle_getUnitType__5dBc_cFffUc);
        FMR(1, 30);
        NV_R(31, R(3));
        FMR(2, 31);
        R(3) = R(28);
        BL(0x8006D7D0u, hle_getUnitKind__5dBc_cFffUc);
        if (CMPS(R(31), 0) == 0 || CMPS(R(0) = R(31) & 0x2u, 0) != 0 || CMPS(R(0) = R(31) & 0x2000u, 0) != 0) {
            R(3) = 0;
        } else {
            R(4) = -1;
            if (CMPS(R(0) = R(31) & 0x10u, 0) != 0) {
                R(4) = 1;
            }
            if (CMPS(R(0) = R(31) & 0x4u, 0) != 0) {
                R(4) = 0;
            }
            if (CMPS(R(0) = R(31) & 0x8u, 0) != 0) {
                R(4) = 2;
            }
            if (CMPS(R(4), -1) != 0) {
                FNEG(0, 31);
                gm_set_u32(sp + 16, R(3));
                FCTIWZ(1, 30);
                R(3) = gm_u32(D_80429E18);
                gm_set_u32(sp + 20, R(4));
                R(4) = sp + 8;
                FCTIWZ(0, 0);
                STFD(sp + 32, 1);
                STFD(sp + 40, 0);
                R(0) = gm_u32(sp + 36);
                R(5) = gm_u32(sp + 44);
                R(0) = R(0) & 0xFFF0u;
                gm_set_u32(sp + 8, R(0));
                R(0) = R(5) & 0xFFF0u;
                R(0) = 0u - R(0);
                gm_set_u32(sp + 12, R(0));
                gm_set_u8(sp + 24, R(27));
                gm_set_u8(sp + 25, R(29));
                gm_set_u8(sp + 26, R(30));
                BL(0x8006D878u, hle_fn_80088970);
                R(3) = 1;
            } else {
                R(3) = 0;
            }
        }
    } else {
        R(3) = 0;
    }
}
/* 0x8006D8A0: (by use) on a dBc_c: calls bc_getActingPlrNo, getUnitType, getUnitKind, fn_80070C80 ... */
static void bc_6D8A0(GM_CTX) {
    I2_FN(0x8006D8A0u); R11_AT(64);
    const gptr sp = gm_frame_sp;
    FMR(31, 2);
    NV_R(27, R(3));
    FMR(30, 1);
    NV_R(28, R(4));
    NV_R(29, R(5));
    FMR(1, 31);
    BL(0x8006D8D8u, hle_fn_80070530);   /* bc_getActingPlrNo */
    FMR(1, 30);
    NV_R(30, R(3));
    FMR(2, 31);
    R(3) = gm_u8(R(27) + BC_LAYER_EC);
    BL(0x8006D8ECu, hle_getUnitType__5dBc_cFffUc);
    FMR(1, 30);
    NV_R(31, R(3));
    FMR(2, 31);
    R(3) = gm_u8(R(27) + BC_LAYER_EC);
    BL(0x8006D900u, hle_getUnitKind__5dBc_cFffUc);
    if (CMPS(R(0) = R(31) & 0x4u, 0) != 0) {
        if (CMPU(R(29), 2) != 0 && CMPS(R(0) = R(31) & 0x2000u, 0) != 0) {
            R(3) = 0;
            return;
        }
        if (CMPS(R(0) = R(28) & 0x100000u, 0) != 0) {
            FNEG(0, 31);
            gm_set_u32(sp + 16, R(3));
            FCTIWZ(1, 30);
            R(0) = 0;
            gm_set_u8(sp + 20, R(29));
            R(3) = R(27);
            FCTIWZ(0, 0);
            STFD(sp + 24, 1);
            STFD(sp + 32, 0);
            R(5) = gm_u32(sp + 28);
            R(4) = gm_u32(sp + 36);
            R(5) = R(5) & 0xFFF0u;
            gm_set_u32(sp + 8, R(5));
            R(4) = R(4) & 0xFFF0u;
            R(4) = 0u - R(4);
            gm_set_u32(sp + 12, R(4));
            gm_set_u8(sp + 21, R(0));
            gm_set_u8(sp + 22, R(30));
            BL(0x8006D974u, hle_fn_80070C80);
            gm_set_u8(sp + 23, R(3));
            R(4) = sp + 8;
            R(3) = gm_u32(D_80429E18);
            BL(0x8006D984u, hle_fn_800883E0);
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}
/* 0x8006D9B0: (by use) on a dBc_c: calls bc_getActingPlrNo, getUnitType, getUnitKind, fn_80070C80 ... */
static void bc_6D9B0(GM_CTX) {
    I2_FN(0x8006D9B0u); R11_AT(80);
    const gptr sp = gm_frame_sp;
    FMR(31, 2);
    NV_R(27, R(3));
    FMR(30, 1);
    NV_R(28, R(4));
    NV_R(31, R(5));
    FMR(1, 31);
    BL(0x8006D9E8u, hle_fn_80070530);   /* bc_getActingPlrNo */
    FMR(1, 30);
    NV_R(29, R(3));
    FMR(2, 31);
    R(3) = gm_u8(R(27) + BC_LAYER_EC);
    BL(0x8006D9FCu, hle_getUnitType__5dBc_cFffUc);
    FMR(1, 30);
    NV_R(30, R(3));
    FMR(2, 31);
    R(3) = gm_u8(R(27) + BC_LAYER_EC);
    BL(0x8006DA10u, hle_getUnitKind__5dBc_cFffUc);
    FNEG(0, 31);
    R(0) = R(30) & 0x10u;
    CR0(ctx, R(0));
    FCTIWZ(1, 30);
    R(6) = 0;
    FCTIWZ(0, 0);
    STFD(sp + 40, 1);
    STFD(sp + 48, 0);
    R(4) = gm_u32(sp + 44);
    R(0) = gm_u32(sp + 52);
    R(5) = R(4) & 0xFFF0u;
    R(4) = R(0) & 0xFFF0u;
    if (CR_BIT(ctx, 2)) {
        R(3) = R(6);
    } else if (CMPS(R(0) = R(28) & 0x800000u, 0) == 0) {
        if (CMPS(R(0) = R(28) & 0x400000u, 0) == 0) {
            R(3) = R(6);
        } else {
            gm_set_u32(sp + 16, R(3));
            R(4) = 0u - R(4);
            R(0) = 1;
            R(3) = R(27);
            gm_set_u32(sp + 8, R(5));
            gm_set_u32(sp + 12, R(4));
            gm_set_u8(sp + 20, R(31));
            gm_set_u8(sp + 21, R(0));
            gm_set_u8(sp + 22, R(29));
            BL(0x8006DAE0u, hle_fn_80070C80);
            gm_set_u8(sp + 23, R(3));
            R(4) = sp + 8;
            R(3) = gm_u32(D_80429E18);
            BL(0x8006DAF0u, hle_fn_800883E0);
            R(0) = (R(31) << 2) & 0xCu;
            R(3) = D_802EF5F0;
            R(6) = gm_u32(R(3) + R(0));
            R(3) = R(6);
        }
    } else {
        gm_set_u32(sp + 32, R(3));
        R(4) = 0u - R(4);
        R(0) = 0;
        R(3) = R(27);
        gm_set_u32(sp + 24, R(5));
        gm_set_u32(sp + 28, R(4));
        gm_set_u8(sp + 36, R(31));
        gm_set_u8(sp + 37, R(0));
        gm_set_u8(sp + 38, R(29));
        BL(0x8006DA70u, hle_fn_80070C80);
        gm_set_u8(sp + 39, R(3));
        R(4) = sp + 24;
        R(3) = gm_u32(D_80429E18);
        BL(0x8006DA80u, hle_fn_800883E0);
        if (CMPS(R(3), 0) == 0) {
            R(0) = (R(31) << 2) & 0xCu;
            R(3) = D_802EF600;
            R(6) = gm_u32(R(3) + R(0));
            R(3) = R(6);
        } else {
            R(0) = (R(31) << 2) & 0xCu;
            R(3) = D_802EF5F0;
            R(6) = gm_u32(R(3) + R(0));
            R(3) = R(6);
        }
    }
}
/* 0x8006DB30: checkFoot__5dBc_cFv */
static void bc_checkFoot(GM_CTX) {
    I2_FN(0x8006DB30u);
    NV_R(30, R(3));
    if (CMPS(R(8) = gm_u32(R(3) + BC_SENSOR_FOOT), 0) != 0) {
        R(4) = gm_u8(R(3) + BC_E0);
        R(5) = 0;
        R(0) = gm_u8(R(3) + BC_PLAYER_FLAGS);
        R(6) = 16;
        R(4) = R(4) & 0xFBu;
        CR0(ctx, R(4));
        R(7) = gm_u8(R(3) + 164);
        R(0) = R(0) & 0xFBu;
        CR0(ctx, R(0));
        LFS(0, F_0_BC40);
        gm_set_u8(R(3) + 165, R(7));
        gm_set_u8(R(3) + 164, R(6));
        gm_set_u32(R(3) + 160, R(5));
        gm_set_u8(R(3) + BC_E0, R(4));
        gm_set_u32(R(3) + BC_LAST_UNIT_TYPE, R(5));
        gm_set_u32(R(3) + BC_LAST_UNIT_KIND, R(5));
        STFS(R(3) + BC_ICE_SPEED, 0);
        gm_set_u8(R(3) + BC_PLAYER_FLAGS, R(0));
        NV_R(29, gm_u32(R(8)));
        R(4) = R(29);
        BL(0x8006DBACu, hle_fn_8006E720);
        NV_R(31, R(3));
        if (CMPS(R(0) = R(3) & 0x6000u, 0) == 0) {
            R(4) = 10;
            R(3) = D_802EF548;
            R(0) = 2;
            R(3) = (uint32_t)(int32_t)gm_s16(D_802EF548 + 20);
            gm_set_u8(R(30) + 189, R(4));
            gm_set_u16(R(30) + 190, R(3));
            gm_set_u8(R(30) + BC_E2, R(0));
            if (CMPS(R(5) = R(29) & 0x1u, 0) == 0) {
                R(4) = gm_u32(R(30) + BC_SENSOR_FOOT);
                R(3) = R(30);
                R(5) = R(29);
                BL(0x8006DBFCu, hle_fn_8006DD50);
                NV_R(31, R(3));
            } else if (CMPS(R(5), 1) == 0) {
                R(4) = gm_u32(R(30) + BC_SENSOR_FOOT);
                R(3) = R(30);
                R(5) = R(29);
                BL(0x8006DC14u, hle_fn_8006DE10);
                NV_R(31, R(3));
            }
        }
        if (CMPS(R(0) = R(29) & 0x4u, 0) == 0
            && (LFS(1, F_0_BC40),
                R(3) = R(30),
                R(4) = R(29),
                R(12) = D_80355F08,
                BL(0x8006DC38u, __ptmf_scall_802DCBFC),
                CMPS(R(3), 0) != 0)) {
            NV_R(31, R(31) & 0xFFE01FFFu);
            NV_R(31, R(31) | R(3));
        }
        R(3) = gm_u8(R(30) + BC_E0);
        if (CMPS(R(0) = R(3) & 0x80u, 0) != 0) {
            R(0) = R(3) & 0x7Bu;
            CR0(ctx, R(0));
            gm_set_u8(R(30) + BC_E0, R(0));
        }
        if (CMPS(R(0) = R(31) & 0x10000u, 0) == 0) {
            LFS(0, F_0_BC40);
            STFS(R(30) + 216, 0);
        } else if (CMPU(R(0) = gm_u8(R(30) + 164), 1) != 0 || CMPS(R(0) = R(29) & 0x10u, 0) != 0) {
            LFS(0, F_1_BC68);
            STFS(R(30) + 216, 0);
        } else if (CMPS(R(0) = R(29) & 0x20u, 0) == 0) {
            LFS(1, F_1_BC68);
            R(3) = R(30) + 216;
            LFS(2, F_0_01);
            BL(0x8006DCB4u, fn_8015F470);
        } else {
            LFS(1, F_1_BC68);
            R(3) = R(30) + 216;
            LFS(2, F_0_03);
            BL(0x8006DCA0u, fn_8015F470);
        }
        R(3) = gm_u32(R(30) + BC_FLAGS);
        R(0) = 0;
        gm_set_u8(R(30) + BC_MOVING_LEFT, R(0));
        NV_R(31, R(31) & 0x3FFE000u);
        R(0) = R(3) & 0xFC001FFFu;
        R(3) = gm_u32(R(30) + BC_OWNER_SPEED);
        R(0) = R(0) | R(31);
        gm_set_u32(R(30) + BC_FLAGS, R(0));
        LFS(0, F_0_BC40);
        LFS(1, R(3));
        if (F_LT(F(1), F(0))) {
            R(0) = 1;
            gm_set_u8(R(30) + BC_MOVING_LEFT, R(0));
        }
        R(0) = gm_u8(R(30) + 164);
        LFS(0, F_0_BC40);
        R(4) = D_8030F288;
        R(0) = R(0) * 12;
        STFS(R(30) + BC_PUSH_FORCE, 0);
        R(3) = R(30);
        STFS(R(30) + BC_PUSH_FORCE_Y, 0);
        R(12) = R(4) + R(0);
        STFS(R(30) + BC_PUSH_FORCE_Z, 0);
        BL(0x8006DD24u, __ptmf_scall_802DCBFC);
        R(3) = R(31);
    } else {
        R(3) = 0;
    }
}
/* 0x8006DD50: (by use) on a dBc_c: calls bc_6DFC0, bc_6E490 */
static void bc_6DD50(GM_CTX) {
    I2_FN(0x8006DD50u);
    const gptr sp = gm_frame_sp;
    R(6) = 0x43300000u;
    LFD(3, D_I2F_BC48);
    LFS(1, F_4096);
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(7) = gm_u32(R(4) + 8);
    R(0) = gm_u32(R(4) + 4);
    R(4) = R(7) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(4));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 16, R(6));
    R(4) = R(30);
    LFD(0, sp + 16);
    gm_set_u32(sp + 28, R(0));
    FS(0, F(0) - F(3));
    gm_set_u32(sp + 24, R(6));
    FS(2, F(0) / F(1));
    LFD(0, sp + 24);
    STFS(sp + 12, 2);
    FS(0, F(0) - F(3));
    FS(1, F(0) / F(1));
    STFS(sp + 8, 1);
    BL(0x8006DDC4u, hle_fn_8006DFC0);
    NV_R(31, R(3) & 0xFF7FFFFFu);
    R(0) = 0x0000FFFFu;
    gm_set_u16(D_80429DAA, R(0));
    LFS(1, sp + 8);
    R(3) = R(29);
    gm_set_u16(D_80429DA8, R(0));
    R(4) = R(30);
    LFS(2, sp + 12);
    BL(0x8006DDECu, hle_fn_8006E490);
    R(3) = R(31) | R(3);
}
/* 0x8006DE10: (by use) on a dBc_c: calls bc_6DFC0, bc_addClamp8, bc_6E490 */
static void bc_6DE10(GM_CTX) {
    I2_FN(0x8006DE10u);
    const gptr sp = gm_frame_sp;
    R(6) = 0x43300000u;
    LFD(3, D_I2F_BC48);
    LFS(2, F_4096);
    NV_R(31, 0);
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(0) = gm_u32(R(4) + 12);
    gm_set_u32(sp + 16, R(6));
    R(0) = R(0) ^ 0x80000000u;
    R(5) = gm_u32(R(4) + 8);
    gm_set_u32(sp + 20, R(0));
    R(3) = gm_u32(R(4) + 4);
    LFD(0, sp + 16);
    gm_set_u32(sp + 24, R(6));
    FS(0, F(0) - F(3));
    FS(31, F(0) / F(2));
    if (CMPS(R(3), R(5)) >= 0) {
        R(0) = R(5) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        R(0) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        LFD(1, sp + 24);
        LFD(0, sp + 16);
        FS(1, F(1) - F(3));
        FS(0, F(0) - F(3));
        FS(30, F(1) / F(2));
        FS(29, F(0) / F(2));
    } else {
        R(0) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        R(0) = R(5) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        LFD(1, sp + 24);
        LFD(0, sp + 16);
        FS(1, F(1) - F(3));
        FS(0, F(0) - F(3));
        FS(30, F(1) / F(2));
        FS(29, F(0) / F(2));
    }
    STFS(sp + 8, 30);
    NV_R(30, 1);
    for (;;) {
        FMR(2, 31);
        LFS(1, sp + 8);
        R(3) = R(28);
        R(4) = R(29);
        BL(0x8006DEFCu, hle_fn_8006DFC0);
        if (CMPS(R(0) = R(3) & 0x1000000u, 0) == 0) {
            NV_R(30, 0);
        }
        FMR(1, 29);
        NV_R(31, R(31) | R(3));
        R(3) = sp + 8;
        BL(0x8006DF18u, hle_fn_8006D120);   /* bc_addClamp8 */
        if (CMPS(R(3), 0) != 0) break;
        GM_LOOP();
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, R(31) & 0xFEFFFFFFu);
    }
    R(0) = R(31) & 0x800000u;
    CR0(ctx, R(0));
    R(3) = GM_HA(0x0000FFFFu);
    R(0) = 0x0000FFFFu;
    gm_set_u16(D_80429DAA, R(0));
    gm_set_u16(D_80429DA8, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_1_BC68);
        NV_R(31, R(31) & 0xFF7FFFFFu);
        FS(30, F(30) - F(0));
        FS(29, F(29) + F(0));
    }
    STFS(sp + 8, 30);
    for (;;) {
        FMR(2, 31);
        LFS(1, sp + 8);
        R(3) = R(28);
        R(4) = R(29);
        BL(0x8006DF6Cu, hle_fn_8006E490);
        FMR(1, 29);
        NV_R(31, R(31) | R(3));
        R(3) = sp + 8;
        BL(0x8006DF7Cu, hle_fn_8006D120);   /* bc_addClamp8 */
        if (CMPS(R(3), 0) != 0) break;
        GM_LOOP();
    }
    R(3) = R(31);
}
/* 0x8006DFC0: (by use) on a dBc_c: calls getUnitType, getUnitKind, bc_unitIsSolidBit, bc_checkCoinUnit ... */
static void bc_6DFC0(GM_CTX) {
    I2_FN(0x8006DFC0u); R11_AT(96);
    const gptr sp = gm_frame_sp;
    R(5) = gm_u32(R(3) + BC_OWNER_POS);
    NV_R(24, R(3));
    FMR(29, 2);
    R(3) = gm_u8(R(3) + BC_LAYER_EC);
    LFS(3, R(5));
    NV_R(25, R(4));
    LFS(0, R(5) + 4);
    FS(30, F(3) + F(1));
    FS(31, F(0) + F(2));
    FMR(1, 30);
    FMR(2, 31);
    BL(0x8006E01Cu, hle_getUnitType__5dBc_cFffUc);
    FMR(1, 30);
    NV_R(30, R(3));
    FMR(2, 31);
    R(3) = gm_u8(R(24) + BC_LAYER_EC);
    BL(0x8006E030u, hle_getUnitKind__5dBc_cFffUc);
    NV_R(29, R(3));
    if (CMPS(R(30), 0) != 0 || CMPS(R(3), 0) != 0) {
        if (CMPS(R(0) = gm_u32(R(24) + BC_LAST_UNIT_TYPE), 0) == 0) {
            gm_set_u32(R(24) + BC_LAST_UNIT_TYPE, R(30));
            gm_set_u32(R(24) + BC_LAST_UNIT_KIND, R(3));
        }
        LFS(0, F_0_BC40);
        R(3) = R(30);
        STFS(sp + 8, 30);
        STFS(sp + 12, 31);
        STFS(sp + 16, 0);
        BL(0x8006E078u, hle_fn_8006D160);   /* bc_unitIsSolidBit */
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(24);
            R(4) = R(30);
            R(5) = R(29);
            R(6) = R(25);
            R(7) = sp + 8;
            BL(0x8006E0BCu, hle_fn_8006D3B0);   /* bc_checkCoinUnit */
            if (CMPS(R(3), 0) == 0) {
                FMR(1, 30);
                R(3) = R(24);
                FMR(2, 31);
                R(4) = R(25);
                R(5) = 3;
                BL(0x8006E0E4u, hle_fn_8006D6D0);   /* bc_hitUnit */
                if (CMPS(R(3), 0) == 0) {
                    if (CMPS(R(0) = R(30) & 0x4u, 0) == 0 || CMPS(R(0) = R(30) & 0x2000u, 0) == 0) {
                        if (CMPS(R(0) = R(30) & 0x20u, 0) != 0
                            && CMPU(R(0) = R(29) & 0xFFu, 10) == 0
                            && CMPS(R(0) = R(30) & 0x8000u, 0) == 0) {
                            R(0) = R(30) & 0xFFFFFFDFu;
                            NV_R(30, R(0) | 0x1u);
                        }
                        FMR(1, 30);
                        R(3) = R(24);
                        FMR(2, 31);
                        R(4) = 2;
                        BL(0x8006E150u, hle_fn_8006D460);
                        R(3) = GM_HA(0x00008899u);
                        NV_R(28, 0);
                        R(4) = 0x00008899u;
                        NV_R(31, 0x00008000u);
                        if (CMPS(R(0) = R(25) & 0x8000u, 0) != 0) {
                            R(4) = R(4) | 0x80000u;
                            NV_R(31, R(31) | 0x80000u);
                        }
                        if (CMPS(R(0) = R(30) & R(4), 0) != 0) {
                            if (CMPS(R(0) = R(4) & R(31), 0) != 0 && CMPS(R(0) = R(30) & 0x20u, 0) != 0) {
                                R(3) = 0;
                                return;
                            }
                            if (CMPS(R(0) = R(30) & 0x400u, 0) != 0 && CMPS(R(0) = R(25) & 0x2000u, 0) != 0) {
                                R(3) = 0;
                                return;
                            }
                            if (CMPS(R(0) = R(30) & 0x14u, 0) != 0) {
                                NV_R(28, R(28) | 0x800000u);
                            }
                            if (CMPS(R(0) = R(30) & 0x10000u, 0) != 0
                                && CMPS(R(0) = R(30) & 0x1u, 0) != 0
                                && (CMPS(R(0) = R(29) & 0xFFu, 8) == 0 || CMPS(R(0), 10) == 0 || CMPS(R(0), 12) == 0)) {
                                NV_R(28, R(28) | 0x1000000u);
                            }
                            if (CMPS(R(0) = R(30) & 0x10u, 0) == 0 || CMPS(R(0) = R(25) & 0x800000u, 0) == 0) {
                                R(0) = 0;
                            } else {
                                R(0) = 1;
                            }
                            if (CMPS(R(0), 0) != 0 && CMPS(R(0) = R(25) & 0x10000000u, 0) != 0) {
                                R(3) = 0;
                                return;
                            }
                            FMR(1, 30);
                            R(3) = gm_u8(R(24) + BC_LAYER_EC);
                            FMR(2, 31);
                            NV_R(27, 0);
                            NV_R(26, 15);
                            BL(0x8006E230u, hle_fn_80070A40);
                            if (CMPS(R(3), 0) == 0) {
                                NV_R(26, 7);
                                NV_R(27, 1);
                            } else if (CMPS(R(3), 2) == 0) {
                                NV_R(26, 15);
                                NV_R(27, 1);
                            }
                            if (CMPS(R(31) = R(30) & R(31), 0) != 0 && CMPU(R(0) = (R(29) >> 16) & 0xFFu, 3) != 0) {
                                FNEG(1, 31);
                                R(3) = gm_u32(R(24) + BC_OWNER_LAST_POS);
                                R(0) = 0x43300000u;
                                gm_set_u32(sp + 32, R(0));
                                LFS(0, R(3) + 4);
                                FCTIWZ(3, 1);
                                FS(1, F(0) + F(29));
                                LFD(2, D_I2F_BC48);
                                STFD(sp + 24, 3);
                                LFS(0, F_1_BC68);
                                R(0) = gm_u32(sp + 28);
                                FNEG(3, 1);
                                R(0) = R(0) & 0xFFF0u;
                                R(0) = (uint32_t)(int16_t)R(0);
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(sp + 36, R(0));
                                LFD(1, sp + 32);
                                FS(1, F(1) - F(2));
                                FS(0, F(0) + F(1));
                                if (F_GT(F(3), F(0))
                                    && (R(3) = gm_u32(R(24) + BC_FLAGS),
                                        CMPS(R(0) = R(3) & 0x200000u, 0) == 0 || CMPS(R(0) = R(3) & 0x4000u, 0) == 0 || CMPS(R(0) = R(3) & 0x20000000u, 0) == 0)) {
                                    NV_R(27, 0);
                                }
                            }
                            if (CMPS(R(27), 0) != 0) {
                                if (CMPS(R(0) = R(30) & 0x2000000u, 0) != 0
                                    && CMPS(R(0) = gm_u8(R(24) + BC_GROUNDED), 0) == 0) {
                                    FNEG(0, 31);
                                    R(0) = 0x43300000u;
                                    FCTIWZ(3, 30);
                                    gm_set_u32(sp + 40, R(0));
                                    LFD(2, D_U2F);
                                    FCTIWZ(1, 0);
                                    STFD(sp + 32, 3);
                                    LFS(0, F_0_1);
                                    STFD(sp + 24, 1);
                                    R(3) = gm_u32(sp + 36);
                                    R(0) = gm_u32(sp + 28);
                                    NV_R(30, R(3) & 0xFFF0u);
                                    R(5) = gm_u8(R(24) + BC_LAYER_EC);
                                    R(0) = R(0) & 0xFFFFFFF0u;
                                    gm_set_u32(sp + 44, R(0));
                                    R(3) = R(30);
                                    LFD(1, sp + 40);
                                    FS(1, F(1) - F(2));
                                    FS(0, F(1) - F(0));
                                    FCTIWZ(0, 0);
                                    STFD(sp + 48, 0);
                                    R(0) = gm_u32(sp + 52);
                                    NV_R(23, R(0) & 0xFFF0u);
                                    R(4) = R(23);
                                    BL(0x8006E360u, hle_fn_80070C40);
                                    R(5) = gm_u8(R(24) + BC_LAYER_EC);
                                    NV_R(27, R(3));
                                    R(3) = R(30);
                                    R(4) = R(23);
                                    BL(0x8006E374u, hle_fn_80070C60);
                                    if (CMPS(R(0) = R(27) & 0x20u, 0) != 0
                                        && CMPU(R(0) = R(3) & 0xFFu, 10) != 0
                                        && CMPU(R(0) = (R(3) >> 16) & 0xFFu, 10) != 0) {
                                        R(3) = 0;
                                        return;
                                    }
                                }
                                if (CMPS(R(31), 0) != 0) {
                                    NV_R(28, R(28) | 0x200000u);
                                }
                                R(3) = R(24);
                                R(4) = R(29);
                                BL(0x8006E3B4u, hle_fn_80070630);   /* bc_updateFootAttr7 */
                                if (CMPS(R(3), 0) != 0 && CMPS(R(0) = R(25) & 0x80000000u, 0) == 0) {
                                    FNEG(4, 31);
                                    R(0) = 0x43300000u;
                                    gm_set_u32(sp + 40, R(0));
                                    LFS(0, F_0_BC40);
                                    FCTIWZ(3, 4);
                                    LFS(2, R(24) + BC_OWNER_POS_DELTA_Y);
                                    LFD(1, D_U2F);
                                    STFD(sp + 48, 3);
                                    cr_fcmp(ctx, 0, F(0), F(2));
                                    R(0) = gm_u32(sp + 52);
                                    R(0) = R(0) & ~R(26);
                                    R(0) = R(0) & 0xFFFFu;
                                    gm_set_u32(sp + 44, R(0));
                                    LFD(0, sp + 40);
                                    FS(0, F(0) - F(1));
                                    FS(0, F(0) - F(4));
                                    FNEG(3, 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        LFS(1, F_1_BC68);
                                        LFS(0, F_2);
                                        FS(1, F(2) - F(1));
                                        FNEG(1, 1);
                                        if (F_LT(F(1), F(0))) {
                                            FMR(1, 0);
                                        }
                                        if (!F_GT(F(3), F(1))) {
                                            LFS(0, F_0_BC40);
                                            if (F_LT(F(3), F(0))) {
                                                FMR(3, 0);
                                            }
                                        } else {
                                            FMR(3, 1);
                                        }
                                    }
                                    R(3) = gm_u32(R(24) + BC_OWNER_POS);
                                    LFS(0, R(3) + 4);
                                    FS(0, F(0) + F(3));
                                    STFS(R(3) + 4, 0);
                                }
                                NV_R(28, R(28) | 0x2000u);
                            }
                        }
                        R(3) = R(28);
                    } else {
                        R(3) = 0;
                    }
                } else {
                    R(3) = 0x400000u;
                    if (CMPS(R(0) = R(25) & 0x10000000u, 0) == 0) {
                        R(3) = R(3) | 0x2000u;
                    }
                }
            } else {
                R(3) = 0;
            }
        } else {
            R(3) = R(24);
            R(4) = R(30);
            R(5) = R(29);
            R(6) = R(25);
            R(7) = sp + 8;
            R(8) = 1;
            BL(0x8006E09Cu, hle_fn_8006D170);
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x8006E490: (by use) on a dBc_c: calls bc_isNewUnitPos, getUnitType, getUnitKind, bc_88CF0 ... */
static void bc_6E490(GM_CTX) {
    I2_FN(0x8006E490u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(5) = gm_u32(R(3) + BC_OWNER_POS);
    LFS(3, R(5));
    LFS(0, R(5) + 4);
    FS(31, F(3) + F(1));
    FS(30, F(0) + F(2));
    FMR(1, 31);
    FMR(2, 30);
    BL(0x8006E4E0u, hle_fn_800704D0);   /* bc_isNewUnitPos */
    if (CMPS(R(3), 0) != 0) {
        FMR(1, 31);
        R(3) = gm_u8(R(29) + BC_LAYER_EC);
        FMR(2, 30);
        BL(0x8006E500u, hle_getUnitType__5dBc_cFffUc);
        FMR(1, 31);
        NV_R(31, R(3));
        FMR(2, 30);
        R(3) = gm_u8(R(29) + BC_LAYER_EC);
        BL(0x8006E514u, hle_getUnitKind__5dBc_cFffUc);
        FNEG(0, 30);
        FCTIWZ(1, 31);
        FCTIWZ(0, 0);
        STFD(sp + 16, 1);
        STFD(sp + 24, 0);
        R(5) = gm_u32(sp + 20);
        R(6) = gm_u32(sp + 28);
        if (CMPS(R(0) = R(31) & 0x20000u, 0) != 0) {
            R(4) = gm_u32(R(29) + BC_OWNER_SPEED);
            LFS(0, F_0_BC40);
            LFS(1, R(4) + 4);
            if (F_LE(F(1), F(0)) && CMPS(R(0) = R(30) & 0x200000u, 0) != 0) {
                R(4) = R(5) & 0xFFF0u;
                R(5) = 0x43300000u;
                R(0) = R(6) & 0xFFF0u;
                gm_set_u32(sp + 24, R(5));
                R(6) = R(4) ^ 0x80000000u;
                LFD(2, D_I2F_BC48);
                R(4) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 28, R(6));
                R(0) = (R(3) >> 16) & 0xFFu;
                LFD(0, sp + 24);
                gm_set_u32(sp + 20, R(4));
                FS(1, F(0) - F(2));
                gm_set_u32(sp + 16, R(5));
                LFD(0, sp + 16);
                STFS(sp + 8, 1);
                FS(0, F(0) - F(2));
                STFS(sp + 12, 0);
                if (CMPU(R(0), 8) != 0) {
                    R(3) = gm_u32(D_80429E18);
                    R(4) = sp + 8;
                    BL(0x8006E5B0u, hle_fn_80088CF0);
                }
            }
        }
        FMR(1, 31);
        R(3) = R(29);
        FMR(2, 30);
        R(4) = R(30);
        NV_R(31, 0);
        R(5) = 3;
        BL(0x8006E5CCu, hle_fn_8006D8A0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, R(31) | 0x800000u);
        }
        FMR(1, 31);
        R(3) = R(29);
        FMR(2, 30);
        R(4) = R(30);
        R(5) = 3;
        BL(0x8006E5F0u, hle_fn_8006D9B0);
        R(3) = R(31) | R(3);
    } else {
        R(3) = 0;
    }
}
/* 0x8006E620: (by use) on a dBc_c: calls fn_80070C40, fn_80070C60 */
static void bc_6E620(GM_CTX) {
    I2_FN(0x8006E620u);
    const gptr sp = gm_frame_sp;
    FCTIWZ(1, 1);
    FCTIWZ(0, 2);
    FMR(31, 2);
    NV_R(30, R(5));
    NV_R(29, R(4));
    STFD(sp + 16, 0);
    NV_R(28, R(3));
    R(0) = gm_u32(sp + 20);
    STFD(sp + 8, 1);
    R(5) = gm_u8(R(28) + BC_LAYER_EC);
    R(4) = R(0) & 0xFFF0u;
    R(3) = gm_u32(sp + 12);
    NV_R(31, R(3) & 0xFFF0u);
    R(3) = R(31);
    BL(0x8006E67Cu, hle_fn_80070C40);
    FCTIWZ(0, 31);
    gm_set_u32(R(29), R(3));
    R(3) = R(31);
    STFD(sp + 24, 0);
    R(5) = gm_u8(R(28) + BC_LAYER_EC);
    R(0) = gm_u32(sp + 28);
    R(4) = R(0) & 0xFFF0u;
    BL(0x8006E69Cu, hle_fn_80070C60);
    gm_set_u32(R(30), R(3));
    R(5) = 0;
    R(4) = gm_u32(R(29));
    if (CMPS(R(0) = R(4) & 0x20u, 0) == 0) {
        if (CMPS(R(0) = R(4) & 0x8899u, 0) == 0 || (R(5) = 1, CMPS(R(0) = R(4) & 0x100000u, 0) == 0)) {
            R(3) = R(5);
        } else {
            R(5) = 3;
            R(3) = R(5);
        }
    } else {
        R(0) = R(3) & 0xFFu;
        R(5) = 2;
        if (CMPU(R(0), 10) != 0 || (R(5) = 1, CMPS(R(0) = R(4) & 0x8000u, 0) == 0)) {
            R(3) = R(5);
        } else {
            R(5) = 3;
            R(3) = R(5);
        }
    }
}
/* 0x8006E720: (by use) on a dBc_c: calls bc_6E620, fmod, bc_checkGround_757B0, getUnitType ... */
static void bc_6E720(GM_CTX) {
    I2_FN(0x8006E720u); R11_AT(96);
    const gptr sp = gm_frame_sp;
    R(0) = 0;
    gm_set_u8(R(3) + BC_GROUNDED, R(0));
    R(7) = gm_u32(R(3) + BC_SENSOR_FOOT);
    R(6) = 0x43300000u;
    R(5) = gm_u32(R(3) + BC_FLAGS);
    NV_R(26, R(3));
    R(0) = gm_u32(R(7));
    NV_R(27, R(4));
    gm_set_u32(sp + 40, R(6));
    NV_R(31, R(5) & 0x6000u);
    gm_set_u32(sp + 48, R(6));
    if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
        R(0) = gm_u32(R(7) + 8);
        LFD(2, D_I2F_BC48);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 44, R(0));
        LFS(0, F_4096);
        LFD(1, sp + 40);
        FS(1, F(1) - F(2));
        FS(31, F(1) / F(0));
    } else if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u32(R(7) + 12);
        LFD(2, D_I2F_BC48);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 52, R(0));
        LFS(0, F_4096);
        LFD(1, sp + 48);
        FS(1, F(1) - F(2));
        FS(31, F(1) / F(0));
    }
    R(6) = gm_u32(R(3) + BC_OWNER_POS);
    R(3) = R(26);
    R(4) = sp + 20;
    R(5) = sp + 16;
    LFS(0, R(6) + 4);
    LFS(30, R(6));
    FS(0, F(0) + F(31));
    FMR(1, 30);
    FNEG(29, 0);
    FMR(2, 29);
    BL(0x8006E804u, hle_fn_8006E620);
    NV_R(29, 0);
    gm_set_u32(sp + 12, R(29));
    NV_R(30, R(3));
    gm_set_u32(sp + 8, R(29));
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 1) == 0 || CMPS(R(3), 3) == 0) {
            FCTIWZ(2, 29);
            LFD(3, D_U2F);
            LFS(0, F_0_1);
            FMR(1, 30);
            STFD(sp + 56, 2);
            R(3) = R(26);
            R(0) = gm_u32(sp + 60);
            R(4) = sp + 12;
            R(5) = sp + 8;
            R(0) = R(0) & 0xFFFFFFF0u;
            gm_set_u32(sp + 52, R(0));
            LFD(2, sp + 48);
            FS(2, F(2) - F(3));
            FS(28, F(2) - F(0));
            FMR(2, 28);
            BL(0x8006E90Cu, hle_fn_8006E620);
            R(3) = gm_u32(sp + 12);
            if (CMPS(R(0) = R(3) & 0x20u, 0) != 0 && CMPS(R(0) = R(3) & 0x8000u, 0) != 0 && CMPS(R(30), 3) != 0) {
                R(0) = R(3) & 0xFFFFFFDFu;
                gm_set_u32(sp + 12, R(0));
            }
            R(0) = gm_u32(sp + 12);
            if (CMPS(R(0) = R(0) & 0x20u, 0) != 0
                && (R(0) = gm_u32(sp + 20), CMPS(R(0) = R(0) & 0x2000000u, 0) != 0)) {
                NV_R(29, 1);
            }
        }
    } else {
        FCTIWZ(0, 29);
        LFD(2, D_U2F);
        FMR(1, 30);
        R(3) = R(26);
        STFD(sp + 56, 0);
        R(4) = sp + 12;
        R(0) = gm_u32(sp + 60);
        R(5) = sp + 8;
        R(6) = R(0) & 0xFFFFFFF0u;
        R(0) = R(6) + 16;
        gm_set_u32(sp + 44, R(0));
        LFD(0, sp + 40);
        FS(28, F(0) - F(2));
        FMR(2, 28);
        BL(0x8006E858u, hle_fn_8006E620);
        R(0) = gm_u32(sp + 12);
        if (CMPS(R(0) = R(0) & 0x8899u, 0) != 0
            && (R(0) = gm_u32(R(26) + BC_FLAGS), CMPS(R(0) = R(0) & 0x4000u, 0) != 0)
            && CMPS(R(0) = R(27) & 0x10000u, 0) == 0
            && CMPU(R(0) = gm_u8(R(26) + BC_E2), 1) == 0) {
            FMR(1, 29);
            LFD(2, D_16);
            BL(0x8006E890u, hle_fmod);
            FRSP(2, 1);
            LFS(1, F_16_BC58);
            LFS(0, F_NEG_2);
            FS(1, F(2) - F(1));
            if (F_GT(F(1), F(0))) {
                R(3) = gm_u32(R(26) + BC_OWNER_POS);
                LFS(0, R(3) + 4);
                FS(0, F(0) + F(1));
                STFS(R(3) + 4, 0);
            }
        }
    }
    R(3) = gm_u32(sp + 12);
    if (CMPS(R(0) = R(3) & 0x20u, 0) != 0) {
        R(0) = gm_u32(sp + 8);
        FMR(29, 28);
        gm_set_u32(sp + 20, R(3));
        NV_R(30, 2);
        gm_set_u32(sp + 16, R(0));
    }
    if (CMPS(R(30), 2) == 0 || CMPS(R(30), 3) == 0) {
        R(0) = gm_u32(sp + 16);
        FMR(1, 30);
        LFD(2, D_16);
        NV_R(28, R(0) & 0xFFu);
        BL(0x8006E998u, hle_fmod);
        FCTIWZ(0, 29);
        R(6) = R(28) << 3;
        FRSP(2, 1);
        R(5) = D_802EF3F0;
        STFD(sp + 56, 0);
        R(4) = R(5) + R(6);
        R(0) = gm_u32(sp + 60);
        LFS(1, R(4) + 4);
        R(3) = gm_u32(R(26) + BC_OWNER_POS);
        R(0) = R(0) & 0xFFFFFFF0u;
        FS(2, F(2) * F(1));
        gm_set_u32(sp + 44, R(0));
        LFS(1, R(5) + R(6));
        LFS(0, R(3) + 4);
        FS(1, F(1) + F(2));
        LFD(3, D_U2F);
        LFD(2, sp + 40);
        FS(0, F(0) + F(31));
        R(0) = gm_u32(sp + 20);
        FS(2, F(2) - F(3));
        FNEG(0, 0);
        FS(28, F(2) + F(1));
        if (CMPS(R(0) = R(0) & 0x8000u, 0) == 0) {
            R(3) = gm_u32(R(26) + BC_OWNER_SPEED);
            LFS(1, F_0_BC40);
            LFS(2, R(3) + 4);
            if (F_LE(F(2), F(1)) && CMPS(R(31), 0) != 0) {
                LFS(1, F_4);
                FS(0, F(0) + F(1));
            }
            LFS(1, F_0_6);
            FS(1, F(28) - F(1));
            if (F_LT(F(0), F(1))) {
                R(3) = 0;
                return;
            }
        } else {
            R(3) = gm_u32(R(26) + BC_OWNER_SPEED);
            LFS(2, F_0_5_BC8C);
            LFS(3, R(3));
            LFS(1, F_1_BC68);
            FABS(3, 3);
            FRSP(3, 3);
            FS(2, F(2) + F(3));
            if (F_LT(F(2), F(1))) {
                FMR(2, 1);
            }
            LFS(4, R(3) + 4);
            if (F_GT(F(4), F(2))) {
                R(3) = 0;
                return;
            }
            if (CMPS(R(31), 0) == 0) {
                LFS(1, F_1_BC68);
                FS(1, F(28) - F(1));
                if (F_LT(F(0), F(1))) {
                    R(3) = 0;
                    return;
                }
                LFS(1, F_NEG_4);
                if (F_LT(F(4), F(1))) {
                    FMR(4, 1);
                }
                LFS(1, F_0_5_BC8C);
                if (F_GT(F(4), F(1))) {
                    FMR(4, 1);
                }
                LFS(3, R(3));
                FNEG(2, 4);
                LFS(1, F_1_BC68);
                FABS(3, 3);
                FRSP(3, 3);
                FS(1, F(1) + F(3));
                FS(1, F(2) + F(1));
                FS(1, F(28) + F(1));
                if (F_GT(F(0), F(1))) {
                    R(3) = 0;
                    return;
                }
            } else {
                LFS(1, F_0_BC40);
                if (F_LE(F(4), F(1))) {
                    LFS(1, F_4);
                    FS(0, F(0) + F(1));
                }
                LFS(1, F_1_BC68);
                FS(1, F(28) - F(1));
                if (F_LT(F(0), F(1))) {
                    R(3) = 0;
                    return;
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        do {
            if (CR_BIT(ctx, 2) && CMPS(R(29), 0) == 0) {
                if (CMPS(R(30), 3) == 0 && (LFS(1, F_8_BC44), FS(1, F(1) + F(28)), F_GT(F(0), F(1)))) {
                    R(3) = 0;
                    return;
                }
                R(5) = gm_u32(R(26) + BC_OWNER_LAST_POS);
                R(3) = sp + 24;
                LFS(0, F_0_BC40);
                R(4) = sp + 28;
                LFS(1, R(5) + 4);
                R(6) = 1;
                LFS(2, R(5));
                R(7) = -1;
                FS(1, F(1) + F(31));
                STFS(sp + 24, 2);
                STFS(sp + 28, 1);
                STFS(sp + 32, 0);
                R(5) = gm_u8(R(26) + BC_LAYER_EC);
                BL(0x8006EB80u, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 0;
                    return;
                }
                LFS(1, sp + 24);
                LFS(2, sp + 28);
                R(3) = gm_u8(R(26) + BC_LAYER_EC);
                BL(0x8006EBA0u, hle_getUnitType__5dBc_cFffUc);
                if (CMPS(R(0) = R(3) & 0x8021u, 0) == 0) {
                    R(3) = 0;
                    return;
                }
                LFS(2, F_16_BC58);
                LFS(3, sp + 28);
                FS(0, F(2) + F(28));
                FNEG(0, 0);
                if (F_LT(F(3), F(0))) {
                    R(3) = 0;
                    return;
                }
                R(3) = gm_u32(R(26) + BC_OWNER_LAST_POS);
                FCTIWZ(0, 3);
                LFS(1, R(3) + 4);
                STFD(sp + 64, 0);
                FS(0, F(1) + F(31));
                R(0) = gm_u32(sp + 68);
                FCTIWZ(0, 0);
                STFD(sp + 56, 0);
                if (CMPS(R(3) = gm_u32(sp + 60), R(0)) >= 0) {
                    FS(0, F(2) + F(3));
                    FCTIWZ(0, 0);
                    STFD(sp + 64, 0);
                    R(0) = gm_u32(sp + 68);
                    if (CMPS(R(3), R(0)) <= 0) break;
                }
                R(3) = 0;
                return;
            }
        } while (0);
        R(3) = R(26);
        BL(0x8006EC24u, hle_getSakaDir__5dBc_cFv);
        NV_R(31, (uint32_t)(int32_t)gm_s16(R(26) + 190));
        NV_R(30, R(3));
        R(3) = R(26);
        R(4) = R(28);
        R(5) = R(27);
        BL(0x8006EC3Cu, hle_fn_8006EDB0);   /* bc_slopeDownFlag */
        if (CMPS(R(3), 0) == 0) {
            NV_R(29, 16384);
            if (CMPU(R(28), 10) == 0) {
                NV_R(29, 8192);
            }
            R(0) = gm_u32(sp + 20);
            if (CMPS(R(0) = R(0) & 0x8000u, 0) != 0) {
                NV_R(29, R(29) | 0x200000u);
            }
            R(0) = R(27) & 0x80000000u;
            CR0(ctx, R(0));
            R(4) = D_802EF548;
            R(5) = 10;
            R(3) = (uint32_t)(int32_t)gm_s16(D_802EF548 + 20);
            R(0) = 2;
            gm_set_u8(R(26) + 189, R(5));
            gm_set_u16(R(26) + 190, R(3));
            gm_set_u8(R(26) + BC_E2, R(0));
            if (CR_BIT(ctx, 2)) {
                FNEG(0, 28);
                R(0) = (R(28) << 1) & 0x1FEu;
                R(3) = gm_u32(R(26) + BC_OWNER_POS);
                R(0) = (uint32_t)(int32_t)gm_s16(R(4) + R(0));
                FS(0, F(0) - F(31));
                STFS(R(3) + 4, 0);
                gm_set_u8(R(26) + 189, R(28));
                gm_set_u16(R(26) + 190, R(0));
                if (CMPU(R(28), 10) != 0) {
                    R(3) = gm_u32(R(26) + BC_OWNER_SPEED);
                    R(4) = 0;
                    LFS(0, F_0_BC40);
                    LFS(1, R(3));
                    if (F_LT(F(1), F(0))) {
                        R(4) = 1;
                    }
                    R(3) = R(26);
                    BL(0x8006ECE0u, hle_getSakaUpDown__5dBc_cFUc);
                    gm_set_u8(R(26) + BC_E2, R(3));
                }
            }
            R(4) = gm_u32(sp + 16);
            R(3) = R(26);
            BL(0x8006ECF0u, hle_fn_80070650);   /* bc_updateFootAttr */
            if (CMPS(R(31), 0) != 0
                && (R(3) = R(26), BL(0x8006ED00u, hle_getSakaDir__5dBc_cFv), CMPU(R(30), R(3)) != 0)) {
                R(0) = gm_u8(R(26) + BC_PLAYER_FLAGS);
                R(0) = R(0) | 0x4u;
                gm_set_u8(R(26) + BC_PLAYER_FLAGS, R(0));
            }
            if (CMPU(R(0) = gm_u8(R(26) + 164), 7) == 0) {
                R(3) = gm_u32(R(26) + BC_OWNER_SPEED);
                LFS(0, F_0_BC40);
                STFS(R(3) + 4, 0);
            }
            FCTIWZ(1, 30);
            R(0) = gm_u32(R(26) + BC_LAST_UNIT_TYPE);
            FCTIWZ(0, 29);
            R(4) = 1;
            STFD(sp + 64, 1);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            STFD(sp + 56, 0);
            R(3) = gm_u32(sp + 68);
            R(0) = gm_u32(sp + 60);
            gm_set_u8(R(26) + BC_GROUNDED, R(4));
            gm_set_u16(R(26) + 154, R(3));
            gm_set_u16(R(26) + 156, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(sp + 20);
                gm_set_u32(R(26) + BC_LAST_UNIT_TYPE, R(0));
            }
            R(3) = R(29);
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x8006EDB0: (by use) the flag 0x2000: the actor runs down a slope */
static void bc_slopeDownFlag(GM_CTX) {
    I2_FN(0x8006EDB0u);
    LFS(0, F_0_BC40);
    R(8) = R(4);
    R(7) = 0;
    R(6) = gm_u32(R(3) + BC_OWNER_SPEED);
    LFS(1, R(6));
    if (F_LT(F(1), F(0))) {
        R(7) = 1;
    }
    R(0) = gm_u32(R(3) + BC_FLAGS);
    if (CMPS(R(0) = R(0) & 0x4000u, 0) == 0) {
        R(3) = D_802EF520;
        if (CMPU(R(0) = gm_u8(R(3) + R(4)), 4) != 0
            || (LFS(1, R(6)), LFS(0, F_1_5), FABS(1, 1), !F_GT(F(1), F(0)))
            || (R(3) = D_802EF534, CMPU(R(0) = gm_u8(R(3) + R(4)), R(7)) != 0)) {
            R(3) = 0;
        } else {
            R(3) = 8192;
        }
    } else if (CMPS(R(0) = R(5) & 0x10000u, 0) == 0
               || CMPU(R(0) = gm_u8(R(3) + BC_E2), 1) != 0
               || (R(0) = gm_u8(R(3) + BC_MOVING_LEFT), CMPU(R(7), R(0)) != 0)
               || (R(4) = R(7), R(5) = R(8), BL(0x8006EE14u, hle_fn_80070870), CMPU(R(3), 1) == 0)) {
        R(3) = 0;
    } else {
        R(3) = 8192;
    }
}
/* 0x8006EE90: (by use) empty */
static void bc_empty_6EE90(GM_CTX) {
    /* (empty) */
}
/* 0x8006EEA0: (by use) the push force down a slope the sensor slides on */
static void bc_slideDown(GM_CTX) {
    R(4) = gm_u32(R(3) + BC_SENSOR_FOOT);
    R(0) = gm_u32(R(4));
    if (CMPS(R(0) = R(0) & 0x1000u, 0) == 0) {
        R(4) = gm_u32(R(3) + BC_OWNER_SPEED);
        LFS(0, F_0_BC40);
        LFS(1, R(4) + 4);
        if (F_LE(F(1), F(0))) {
            LFS(0, F_NEG_0_21);
            STFS(R(3) + BC_PUSH_FORCE_Y, 0);
        }
    }
}
/* 0x8006EEE0: (by use) the push force of a belt to the right (the unit's bit: fast) */
static void bc_beltRight(GM_CTX) {
    R(0) = gm_u32(R(3) + BC_LAST_UNIT_KIND);
    if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
        LFS(0, F_0_5_BC8C);
        STFS(R(3) + BC_PUSH_FORCE, 0);
    } else {
        LFS(0, F_1_BC68);
        STFS(R(3) + BC_PUSH_FORCE, 0);
    }
}
/* 0x8006EF10: (by use) the push force of a belt to the left */
static void bc_beltLeft(GM_CTX) {
    R(0) = gm_u32(R(3) + BC_LAST_UNIT_KIND);
    if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
        LFS(0, F_NEG_0_5);
        STFS(R(3) + BC_PUSH_FORCE, 0);
    } else {
        LFS(0, F_NEG_1);
        STFS(R(3) + BC_PUSH_FORCE, 0);
    }
}
/* 0x8006EF40: checkHead__5dBc_cFUl */
static void bc_checkHead(GM_CTX) {
    I2_FN(0x8006EF40u);
    NV_R(30, R(3));
    R(7) = gm_u32(R(3) + BC_SENSOR_HEAD);
    cr_cmp_s(ctx, 1, (int32_t)R(7), 0);
    if (!CR_BIT(ctx, 6)) {
        NV_R(31, 0);
        R(0) = 0x0000FFFFu;
        gm_set_u16(D_80429DAA, R(0));
        R(5) = 16;
        gm_set_u16(D_80429DA8, R(0));
        R(6) = gm_u8(R(3) + 172);
        R(0) = gm_u8(R(3) + BC_E0);
        gm_set_u8(R(3) + 173, R(6));
        R(0) = R(0) & 0xF7u;
        CR0(ctx, R(0));
        gm_set_u8(R(3) + 172, R(5));
        gm_set_u32(R(3) + 168, R(31));
        gm_set_u8(R(3) + BC_E0, R(0));
        if (!CR_BIT(ctx, 6)) {
            NV_R(29, gm_u32(R(7)));
            if (CMPS(R(0) = R(4) & 0x1FE000u, 0) != 0) {
                if (CMPS(R(0) = R(4) & 0x20000u, 0) == 0) {
                    if (CMPS(R(0) = R(4) & 0x10000u, 0) == 0) {
                        R(0) = R(4) & 0x8000u;
                        CR0(ctx, R(0));
                        R(0) = R(29) | 0x80000000u;
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = R(29) | 0x40000000u;
                        }
                        NV_R(29, R(0));
                    } else {
                        NV_R(29, R(29) | 0x20000000u);
                    }
                } else {
                    NV_R(29, R(29) | 0x80000000u);
                }
            }
            R(3) = R(30);
            R(4) = R(29);
            BL(0x8006EFF4u, hle_fn_8006F7E0);
            NV_R(31, R(3));
            if (CMPS(R(3), 0) == 0) {
                R(4) = 10;
                R(3) = D_802EF570;
                R(0) = (uint32_t)(int32_t)gm_s16(D_802EF570 + 20);
                gm_set_u8(R(30) + 192, R(4));
                gm_set_u16(R(30) + 194, R(0));
                if (CMPS(R(5) = R(29) & 0x1u, 0) == 0) {
                    R(4) = gm_u32(R(30) + BC_SENSOR_HEAD);
                    R(3) = R(30);
                    R(5) = R(29);
                    BL(0x8006F03Cu, hle_fn_8006F0E0);
                    NV_R(31, R(3));
                } else if (CMPS(R(5), 1) == 0) {
                    R(4) = gm_u32(R(30) + BC_SENSOR_HEAD);
                    R(3) = R(30);
                    R(5) = R(29);
                    BL(0x8006F054u, hle_fn_8006F1D0);
                    NV_R(31, R(3));
                }
                if (CMPS(R(0) = R(29) & 0x4u, 0) == 0
                    && (LFS(1, F_0_BC40),
                        R(3) = R(30),
                        R(4) = R(29),
                        R(12) = D_80355F14,
                        BL(0x8006F078u, __ptmf_scall_802DCBFC),
                        CMPS(R(3), 0) != 0)) {
                    NV_R(31, R(31) & 0xC3FFFFFFu);
                    NV_R(31, R(31) | R(3));
                }
            }
        }
        R(3) = gm_u8(R(30) + BC_E0);
        if (CMPS(R(0) = R(3) & 0x80u, 0) != 0) {
            R(0) = R(3) & 0x77u;
            CR0(ctx, R(0));
            gm_set_u8(R(30) + BC_E0, R(0));
        }
        R(3) = gm_u32(R(30) + BC_FLAGS);
        NV_R(31, R(31) & 0xFC000000u);
        R(0) = R(31);
        R(0) = RLWIMI(R(0), R(3), 0, 0x3FFFFFFu);
        gm_set_u32(R(30) + BC_FLAGS, R(0));
        R(3) = R(31);
    } else {
        R(3) = 0;
    }
}
/* 0x8006F0E0: (by use) on a dBc_c: calls bc_6F3E0, bc_6F600, bc_6F750 */
static void bc_6F0E0(GM_CTX) {
    I2_FN(0x8006F0E0u);
    const gptr sp = gm_frame_sp;
    R(6) = 0x43300000u;
    LFD(5, D_I2F_BC48);
    LFS(4, F_4096);
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(0) = gm_u32(R(4) + 4);
    R(7) = gm_u32(R(4) + 8);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 16, R(6));
    R(4) = R(7) ^ 0x80000000u;
    R(5) = gm_u32(R(3) + BC_OWNER_POS);
    gm_set_u32(sp + 20, R(4));
    R(4) = R(30);
    LFS(2, R(5) + 4);
    LFD(0, sp + 16);
    gm_set_u32(sp + 28, R(0));
    FS(0, F(0) - F(5));
    gm_set_u32(sp + 24, R(6));
    FS(3, F(0) / F(4));
    LFD(1, sp + 24);
    LFS(0, R(5));
    FS(1, F(1) - F(5));
    FS(2, F(2) + F(3));
    FS(1, F(1) / F(4));
    STFS(sp + 12, 2);
    FS(1, F(0) + F(1));
    STFS(sp + 8, 1);
    BL(0x8006F168u, hle_fn_8006F3E0);
    NV_R(31, R(3) & 0x7FFFFFFFu);
    R(0) = 0x0000FFFFu;
    gm_set_u16(D_80429DAA, R(0));
    LFS(1, sp + 8);
    R(3) = R(29);
    gm_set_u16(D_80429DA8, R(0));
    R(4) = R(30);
    LFS(2, sp + 12);
    BL(0x8006F190u, hle_fn_8006F600);
    NV_R(31, R(31) | R(3));
    LFS(1, sp + 12);
    R(3) = R(29);
    R(5) = R(30);
    R(4) = R(31);
    BL(0x8006F1A8u, hle_fn_8006F750);
    R(3) = R(31);
}
/* 0x8006F1D0: (by use) on a dBc_c: calls bc_6F3E0, bc_addClamp8, bc_6F600, bc_6F750 */
static void bc_6F1D0(GM_CTX) {
    I2_FN(0x8006F1D0u); R11_AT(64);
    const gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(4) + 12);
    R(6) = 0x43300000u;
    NV_R(29, R(3));
    NV_R(30, R(5));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 24, R(6));
    LFD(3, D_I2F_BC48);
    NV_R(31, 0);
    gm_set_u32(sp + 28, R(0));
    LFS(2, F_4096);
    LFD(0, sp + 24);
    R(5) = gm_u32(R(4) + 8);
    FS(0, F(0) - F(3));
    R(3) = gm_u32(R(4) + 4);
    gm_set_u32(sp + 32, R(6));
    FS(31, F(0) / F(2));
    if (CMPS(R(3), R(5)) >= 0) {
        R(0) = R(5) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        R(0) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        LFD(1, sp + 32);
        LFD(0, sp + 24);
        FS(1, F(1) - F(3));
        FS(0, F(0) - F(3));
        FS(30, F(1) / F(2));
        FS(29, F(0) / F(2));
    } else {
        R(0) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        R(0) = R(5) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        LFD(1, sp + 32);
        LFD(0, sp + 24);
        FS(1, F(1) - F(3));
        FS(0, F(0) - F(3));
        FS(30, F(1) / F(2));
        FS(29, F(0) / F(2));
    }
    STFS(sp + 8, 30);
    NV_R(28, 0);
    NV_R(27, 0);
    for (;;) {
        R(5) = gm_u32(R(29) + BC_OWNER_POS);
        R(3) = R(29);
        LFS(1, sp + 8);
        R(4) = R(30);
        LFS(2, R(5));
        LFS(0, R(5) + 4);
        FS(1, F(2) + F(1));
        FS(2, F(0) + F(31));
        STFS(sp + 16, 1);
        STFS(sp + 20, 2);
        BL(0x8006F2D0u, hle_fn_8006F3E0);
        NV_R(31, R(31) | R(3));
        if (CMPS(R(0) = R(31) & 0x40000000u, 0) != 0) {
            NV_R(27, R(27) + 1);
        }
        if (CMPS(R(0) = R(31) & 0x3C000000u, 0) != 0) {
            NV_R(28, R(28) + 1);
        }
        FMR(1, 29);
        R(3) = sp + 8;
        BL(0x8006F2F8u, hle_fn_8006D120);   /* bc_addClamp8 */
        if (CMPS(R(3), 0) != 0) break;
        GM_LOOP();
    }
    R(0) = R(31) & 0x80000000u;
    CR0(ctx, R(0));
    R(3) = GM_HA(0x0000FFFFu);
    R(0) = 0x0000FFFFu;
    gm_set_u16(D_80429DAA, R(0));
    gm_set_u16(D_80429DA8, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_1_BC68);
        NV_R(31, R(31) & 0x7FFFFFFFu);
        FS(30, F(30) - F(0));
        FS(29, F(29) + F(0));
    }
    STFS(sp + 8, 30);
    for (;;) {
        R(5) = gm_u32(R(29) + BC_OWNER_POS);
        R(3) = R(29);
        LFS(1, sp + 8);
        R(4) = R(30);
        LFS(2, R(5));
        LFS(0, R(5) + 4);
        FS(1, F(2) + F(1));
        FS(2, F(0) + F(31));
        STFS(sp + 16, 1);
        STFS(sp + 20, 2);
        BL(0x8006F358u, hle_fn_8006F600);
        NV_R(31, R(31) | R(3));
        if (CMPS(R(0) = R(31) & 0x40000000u, 0) != 0) {
            NV_R(27, R(27) + 1);
        }
        FMR(1, 29);
        R(3) = sp + 8;
        BL(0x8006F374u, hle_fn_8006D120);   /* bc_addClamp8 */
        if (CMPS(R(3), 0) != 0) break;
        GM_LOOP();
    }
    R(6) = gm_u32(R(29) + BC_OWNER_POS);
    R(3) = R(29);
    R(4) = R(31);
    R(5) = R(30);
    LFS(0, R(6) + 4);
    FS(1, F(0) + F(31));
    BL(0x8006F398u, hle_fn_8006F750);
    if (CMPS(R(28), R(27)) == 0) {
        R(3) = R(31);
    } else {
        NV_R(31, R(31) & 0xBFFFFFFFu);
        R(3) = R(31);
    }
}
/* 0x8006F3E0: (by use) on a dBc_c: calls bc_isNewUnitPos, getUnitType, getUnitKind, bc_unitIsSolidBit ... */
static void bc_6F3E0(GM_CTX) {
    I2_FN(0x8006F3E0u); R11_AT(48);
    const gptr sp = gm_frame_sp;
    FMR(30, 1);
    NV_R(27, R(3));
    FMR(31, 2);
    NV_R(28, R(4));
    BL(0x8006F418u, hle_fn_800704D0);   /* bc_isNewUnitPos */
    if (CMPS(R(3), 0) != 0) {
        FMR(1, 30);
        R(3) = gm_u8(R(27) + BC_LAYER_EC);
        FMR(2, 31);
        BL(0x8006F438u, hle_getUnitType__5dBc_cFffUc);
        FMR(1, 30);
        NV_R(31, R(3));
        FMR(2, 31);
        R(3) = gm_u8(R(27) + BC_LAYER_EC);
        BL(0x8006F44Cu, hle_getUnitKind__5dBc_cFffUc);
        NV_R(30, R(3));
        if (CMPS(R(31), 0) != 0 || CMPS(R(3), 0) != 0) {
            LFS(0, F_0_BC40);
            R(3) = R(31);
            STFS(sp + 8, 30);
            STFS(sp + 12, 31);
            STFS(sp + 16, 0);
            BL(0x8006F480u, hle_fn_8006D160);   /* bc_unitIsSolidBit */
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(27);
                R(4) = R(31);
                R(5) = R(30);
                R(6) = R(28);
                R(7) = sp + 8;
                BL(0x8006F4C4u, hle_fn_8006D3B0);   /* bc_checkCoinUnit */
                if (CMPS(R(3), 0) == 0) {
                    R(3) = gm_u32(R(27) + BC_OWNER_SPEED);
                    LFS(0, F_0_BC40);
                    LFS(1, R(3) + 4);
                    if (F_GT(F(1), F(0))) {
                        FMR(1, 30);
                        R(3) = R(27);
                        FMR(2, 31);
                        R(4) = R(28);
                        R(5) = 2;
                        BL(0x8006F500u, hle_fn_8006D6D0);   /* bc_hitUnit */
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = 0x40000000u;
                            return;
                        }
                    }
                    FMR(1, 30);
                    R(3) = R(27);
                    FMR(2, 31);
                    R(4) = 3;
                    BL(0x8006F524u, hle_fn_8006D460);
                    NV_R(29, 0);
                    if (CMPS(R(0) = R(31) & 0x4899u, 0) != 0) {
                        if (CMPS(R(0) = R(31) & 0x14u, 0) != 0) {
                            NV_R(29, R(29) | 0x80000000u);
                        }
                        if (CMPS(R(0) = R(31) & 0x10u, 0) == 0 || CMPS(R(0) = R(28) & 0x800000u, 0) == 0) {
                            R(0) = 0;
                        } else {
                            R(0) = 1;
                        }
                        if (CMPS(R(0), 0) != 0 && CMPS(R(0) = R(28) & 0x10000000u, 0) != 0) {
                            R(3) = 0;
                            return;
                        }
                        if (CMPS(R(0) = R(31) & 0x2000u, 0) == 0
                            || (R(3) = gm_u32(R(27) + BC_OWNER_SPEED),
                                LFS(0, F_0_BC40),
                                LFS(1, R(3) + 4),
                                F_GT(F(1), F(0)))) {
                            FMR(1, 30);
                            R(3) = gm_u8(R(27) + BC_LAYER_EC);
                            FMR(2, 31);
                            BL(0x8006F59Cu, hle_fn_80070A40);
                            if (CMPS(R(3), 0) == 0) {
                                R(3) = R(27);
                                R(4) = R(30);
                                NV_R(29, R(29) | 0x10000000u);
                                BL(0x8006F5C0u, hle_fn_800706A0);   /* bc_updateHeadAttr */
                            } else if (CMPS(R(3), 2) == 0) {
                                R(3) = R(27);
                                R(4) = R(30);
                                NV_R(29, R(29) | 0x4000000u);
                                BL(0x8006F5D4u, hle_fn_800706A0);   /* bc_updateHeadAttr */
                            }
                        }
                    }
                    R(3) = R(29);
                } else {
                    R(3) = 0;
                }
            } else {
                R(3) = R(27);
                R(4) = R(31);
                R(5) = R(30);
                R(6) = R(28);
                R(7) = sp + 8;
                R(8) = 1;
                BL(0x8006F4A4u, hle_fn_8006D170);
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x8006F600: (by use) on a dBc_c: calls bc_isNewUnitPos, getUnitType, getUnitKind, bc_6D8A0 ... */
static void bc_6F600(GM_CTX) {
    I2_FN(0x8006F600u);
    const gptr sp = gm_frame_sp;
    FMR(31, 2);
    FMR(30, 1);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8006F63Cu, hle_fn_800704D0);   /* bc_isNewUnitPos */
    if (CMPS(R(3), 0) != 0) {
        FMR(1, 30);
        R(3) = gm_u8(R(29) + BC_LAYER_EC);
        FMR(2, 31);
        BL(0x8006F65Cu, hle_getUnitType__5dBc_cFffUc);
        FMR(1, 30);
        NV_R(31, R(3));
        FMR(2, 31);
        R(3) = gm_u8(R(29) + BC_LAYER_EC);
        BL(0x8006F670u, hle_getUnitKind__5dBc_cFffUc);
        FNEG(0, 31);
        R(0) = R(31) & 0x2000u;
        CR0(ctx, R(0));
        FCTIWZ(0, 0);
        STFD(sp + 8, 0);
        R(0) = gm_u32(sp + 12);
        if (CR_BIT(ctx, 2)
            || (R(3) = gm_u32(R(29) + BC_OWNER_SPEED),
                LFS(0, F_0_BC40),
                LFS(1, R(3) + 4),
                F_GT(F(1), F(0)) && CMPS(R(0) = R(0) & 0xFu, 8) >= 0)) {
            R(3) = gm_u32(R(29) + BC_OWNER_SPEED);
            LFS(0, F_0_BC40);
            LFS(1, R(3) + 4);
            if (!F_LT(F(1), F(0)) || CMPS(R(0) = R(30) & 0x4000000u, 0) != 0) {
                FMR(1, 30);
                R(3) = R(29);
                FMR(2, 31);
                R(4) = R(30);
                NV_R(31, 0);
                R(5) = 2;
                BL(0x8006F6F0u, hle_fn_8006D8A0);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(31, R(31) | 0x84000000u);
                }
                FMR(1, 30);
                R(3) = R(29);
                FMR(2, 31);
                R(4) = R(30);
                R(5) = 2;
                BL(0x8006F714u, hle_fn_8006D9B0);
                R(3) = R(31) | R(3);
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
/* 0x8006F750: (by use) on a dBc_c: a leaf */
static void bc_6F750(GM_CTX) {
    GM_FRAME(32);                              /* (the frame is made after the first instructions) */
    const gptr sp = gm_frame_sp;
    if (CMPS(R(0) = R(5) & 0x80000000u, 0) == 0 && CMPS(R(0) = R(4) & 0x14000000u, 0) != 0) {
        R(0) = R(4) & 0x10000000u;
        R(4) = 15;
        if (CMPS(R(0), 0) != 0) {
            R(4) = 7;
        }
        FCTIWZ(0, 1);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 16, R(0));
        LFD(4, D_I2F_BC48);
        STFD(sp + 8, 0);
        LFS(2, F_0_1);
        R(0) = gm_u32(sp + 12);
        LFS(0, F_0_BC40);
        R(0) = (uint32_t)(int16_t)R(0);
        R(0) = R(0) & ~R(4);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        LFD(3, sp + 16);
        FS(3, F(3) - F(4));
        FS(2, F(2) + F(3));
        FS(1, F(2) - F(1));
        if (F_LT(F(1), F(0))) {
            R(3) = gm_u32(R(3) + BC_OWNER_POS);
            LFS(0, R(3) + 4);
            FS(0, F(0) + F(1));
            STFS(R(3) + 4, 0);
        }
    }
}
/* 0x8006F7E0: (by use) on a dBc_c: calls getUnitType, fn_80070C40, getUnitKind, fmod ... */
static void bc_6F7E0(GM_CTX) {
    I2_FN(0x8006F7E0u);
    const gptr sp = gm_frame_sp;
    R(5) = 0x43300000u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(6) = gm_u32(R(3) + BC_SENSOR_HEAD);
    gm_set_u32(sp + 8, R(5));
    R(0) = gm_u32(R(6));
    gm_set_u32(sp + 16, R(5));
    if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
        R(0) = gm_u32(R(6) + 8);
        LFD(2, D_I2F_BC48);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        LFS(0, F_4096);
        LFD(1, sp + 8);
        FS(1, F(1) - F(2));
        FS(31, F(1) / F(0));
    } else if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u32(R(6) + 12);
        LFD(2, D_I2F_BC48);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        LFS(0, F_4096);
        LFD(1, sp + 16);
        FS(1, F(1) - F(2));
        FS(31, F(1) / F(0));
    }
    R(4) = gm_u32(R(3) + BC_OWNER_POS);
    R(3) = gm_u8(R(3) + BC_LAYER_EC);
    LFS(0, R(4) + 4);
    LFS(29, R(4));
    FS(30, F(0) + F(31));
    FMR(1, 29);
    FMR(2, 30);
    BL(0x8006F8A8u, hle_getUnitType__5dBc_cFffUc);
    NV_R(29, R(3));
    if (CMPS(R(0) = R(3) & 0x1u, 0) != 0) {
        FNEG(1, 30);
        R(5) = gm_u8(R(30) + BC_LAYER_EC);
        FCTIWZ(0, 29);
        FCTIWZ(1, 1);
        STFD(sp + 32, 0);
        STFD(sp + 24, 1);
        R(3) = gm_u32(sp + 36);
        R(0) = gm_u32(sp + 28);
        R(3) = R(3) & 0xFFFFu;
        R(4) = R(0) & 0xFFF0u;
        R(0) = R(4) + 16;
        NV_R(28, R(0) & 0xFFFFu);
        R(4) = R(28);
        BL(0x8006F8ECu, hle_fn_80070C40);
        if (CMPS(R(0) = R(3) & 0x40u, 0) != 0) {
            R(0) = (uint32_t)(int16_t)R(28);
            LFD(1, D_I2F_BC48);
            R(0) = 0u - R(0);
            NV_R(29, R(3));
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(0));
            LFD(0, sp + 8);
            FS(30, F(0) - F(1));
        }
    }
    if (CMPS(R(0) = R(29) & 0x40u, 0) != 0) {
        FMR(1, 29);
        R(3) = gm_u8(R(30) + BC_LAYER_EC);
        FMR(2, 30);
        BL(0x8006F92Cu, hle_getUnitKind__5dBc_cFffUc);
        FMR(1, 29);
        LFD(2, D_16);
        NV_R(28, R(3));
        NV_R(29, R(3) & 0xFFu);
        BL(0x8006F940u, hle_fmod);
        LFS(0, F_0_0625);
        FRSP(3, 1);
        R(0) = (R(29) << 3) & 0x7F8u;
        FS(1, F(30) * F(0));
        R(4) = D_802EF488;
        R(3) = R(4) + R(0);
        LFS(0, R(3) + 4);
        FCTIWZ(2, 1);
        LFD(4, D_I2F_BC48);
        FS(1, F(3) * F(0));
        LFS(0, R(4) + R(0));
        STFD(sp + 32, 2);
        LFS(2, F_16_BC58);
        R(0) = gm_u32(sp + 36);
        FS(1, F(0) + F(1));
        LFS(0, F_0_1);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        FNEG(1, 1);
        LFD(3, sp + 16);
        FS(3, F(3) - F(4));
        FS(2, F(2) * F(3));
        FS(2, F(2) + F(1));
        FS(0, F(2) - F(0));
        if (F_GE(F(30), F(0))) {
            if (CMPS(R(0) = R(31) & 0x80000000u, 0) == 0) {
                FS(0, F(2) - F(31));
                R(4) = gm_u32(R(30) + BC_OWNER_POS);
                R(0) = (R(29) << 1) & 0x1FEu;
                STFS(R(4) + 4, 0);
                R(3) = D_802EF570;
                R(0) = (uint32_t)(int32_t)gm_s16(R(3) + R(0));
                gm_set_u8(R(30) + 192, R(29));
                gm_set_u16(R(30) + 194, R(0));
            }
            cr_cmp_u(ctx, 0, R(29), 0xAu);
            NV_R(29, 0x8000000u);
            if (CR_BIT(ctx, 2)) {
                NV_R(29, 0x4000000u);
            }
            R(3) = R(30);
            R(4) = R(28);
            BL(0x8006F9F8u, hle_fn_800706A0);   /* bc_updateHeadAttr */
            R(3) = R(29);
            return;
        }
    }
    R(3) = 0;
}
/* 0x8006FA40: checkWall__5dBc_cFPf */
static void bc_checkWall_6FA40(GM_CTX) {
    if (CMPS(R(0) = gm_u32(R(3) + BC_SENSOR_WALL), 0) != 0) {
        R(0) = gm_u8(R(3) + BC_E0);
        R(0) = R(0) & 0xFCu;
        gm_set_u8(R(3) + BC_E0, R(0));
        if (CMPS(R(4), 0) == 0) {
            R(4) = gm_u32(R(3) + BC_OWNER_SPEED);
            LFS(1, R(4));
        } else {
            LFS(1, R(4));
        }
        LFS(0, F_0_BC40);
        R(4) = 0;
        if (F_LT(F(1), F(0))) {
            R(4) = 1;
        }
        R(5) = 0;
        hle_fn_8006FAA0(ctx, base);
    } else {
        R(3) = 0;
    }
}
/* 0x8006FAA0: (by use) on a dBc_c: calls bc_6FBF0, bc_6FCF0, __ptmf_scall */
static void bc_6FAA0(GM_CTX) {
    I2_FN(0x8006FAA0u);
    NV_R(30, R(3));
    NV_R(28, R(4));
    if (CMPS(R(6) = gm_u32(R(3) + BC_SENSOR_WALL), 0) != 0) {
        R(0) = R(4) << 2;
        R(8) = gm_u32(R(6));
        R(7) = R(3) + R(0);
        R(6) = R(3) + R(4);
        R(0) = gm_u32(R(7) + 176);
        NV_R(29, R(8) | R(5));
        gm_set_u8(R(6) + 186, R(0));
        R(4) = 16;
        R(0) = 0;
        gm_set_u8(R(6) + 184, R(4));
        NV_R(31, 0);
        gm_set_u32(R(7) + 176, R(0));
        gm_set_u16(R(3) + BC_ADJACENT_SLOPE_ANGLE, R(0));
        if (CMPS(R(5) = R(29) & 0x1u, 0) == 0) {
            R(4) = gm_u32(R(3) + BC_SENSOR_WALL);
            R(5) = R(28);
            R(6) = R(29);
            BL(0x8006FB30u, hle_fn_8006FBF0);
            NV_R(31, R(3));
        } else if (CMPS(R(5), 1) == 0) {
            R(4) = gm_u32(R(3) + BC_SENSOR_WALL);
            R(5) = R(28);
            R(6) = R(29);
            BL(0x8006FB48u, hle_fn_8006FCF0);
            NV_R(31, R(3));
        }
        if (CMPS(R(0) = R(29) & 0x4u, 0) == 0) {
            LFS(1, F_0_BC40);
            R(3) = R(30);
            R(4) = R(29);
            R(5) = R(28);
            R(12) = D_80355F20;
            BL(0x8006FB70u, __ptmf_scall_802DCBFC);
            if (CMPS(R(3), 0) != 0) {
                NV_R(31, R(3));
            }
        }
        R(3) = gm_u8(R(30) + BC_E0);
        R(4) = D_8042BCB0;
        R(4) = gm_u8(R(4) + R(28));
        if (CMPS(R(0) = R(3) & 0x80u, 0) != 0) {
            R(0) = 128;
            R(0) = ~(R(4) | R(0));
            R(0) = R(0) & 0xFFu;
            R(0) = R(3) & R(0);
            gm_set_u8(R(30) + BC_E0, R(0));
        }
        R(0) = gm_u8(R(30) + BC_E0);
        if (CMPS(R(0) = R(0) & R(4), 0) != 0) {
            NV_R(31, 0);
        }
        R(3) = gm_u32(R(30) + BC_FLAGS);
        NV_R(31, R(31) & 0x1FFFu);
        R(0) = R(31);
        R(0) = RLWIMI(R(0), R(3), 0, 0xFFFFE000u);
        gm_set_u32(R(30) + BC_FLAGS, R(0));
        R(3) = R(31);
    } else {
        R(3) = 0;
    }
}
/* 0x8006FBF0: (by use) on a dBc_c: calls bc_70130 */
static void bc_6FBF0(GM_CTX) {
    I2_FN(0x8006FBF0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    if (CMPS(R(5), 1) != 0) {
        R(5) = gm_u32(R(4) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(0) = R(5) ^ 0x80000000u;
        LFD(2, D_I2F_BC48);
        gm_set_u32(sp + 28, R(0));
        LFS(0, F_4096);
        LFD(1, sp + 24);
        FS(1, F(1) - F(2));
        FS(1, F(1) / F(0));
    } else {
        R(5) = gm_u32(R(4) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 16, R(0));
        R(0) = R(5) ^ 0x80000000u;
        LFD(3, D_I2F_BC48);
        gm_set_u32(sp + 20, R(0));
        LFS(1, F_4096);
        LFD(2, sp + 16);
        LFS(0, F_1_BC68);
        FS(2, F(2) - F(3));
        FS(1, F(2) / F(1));
        FS(0, F(0) + F(1));
        FNEG(1, 0);
    }
    R(4) = gm_u32(R(4) + 8);
    R(0) = 0x43300000u;
    R(7) = gm_u32(R(3) + BC_OWNER_POS);
    R(5) = R(31);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(4));
    LFS(0, R(7));
    R(4) = R(6);
    gm_set_u32(sp + 32, R(0));
    FS(1, F(0) + F(1));
    LFD(3, D_I2F_BC48);
    LFD(0, sp + 32);
    LFS(2, F_4096);
    FS(3, F(0) - F(3));
    LFS(0, R(7) + 4);
    STFS(sp + 8, 1);
    FS(2, F(3) / F(2));
    FS(2, F(0) + F(2));
    STFS(sp + 12, 2);
    BL(0x8006FCBCu, hle_fn_80070130);
    if (CMPS(R(0) = R(3) & 0xCu, 0) != 0) {
        R(0) = 16;
        SLW(0, 0, 31);
        R(3) = R(3) | R(0);
    }
}
/* 0x8006FCF0: (by use) on a dBc_c: calls bc_70130, bc_addClamp8 */
static void bc_6FCF0(GM_CTX) {
    I2_FN(0x8006FCF0u); R11_AT(64);
    const gptr sp = gm_frame_sp;
    R(8) = gm_u32(R(4) + 8);
    R(0) = 0x43300000u;
    R(7) = gm_u32(R(4) + 4);
    NV_R(29, R(3));
    gm_set_u32(sp + 24, R(0));
    NV_R(30, R(5));
    NV_R(31, R(6));
    gm_set_u32(sp + 32, R(0));
    if (CMPS(R(7), R(8)) >= 0) {
        R(0) = R(8) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        R(0) = R(7) ^ 0x80000000u;
        LFD(3, D_I2F_BC48);
        gm_set_u32(sp + 36, R(0));
        LFD(1, sp + 24);
        LFD(0, sp + 32);
        FS(1, F(1) - F(3));
        LFS(2, F_4096);
        FS(0, F(0) - F(3));
        FS(1, F(1) / F(2));
        STFS(sp + 8, 1);
        FS(31, F(0) / F(2));
    } else {
        R(0) = R(7) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        R(0) = R(8) ^ 0x80000000u;
        LFD(3, D_I2F_BC48);
        gm_set_u32(sp + 36, R(0));
        LFD(1, sp + 24);
        LFD(0, sp + 32);
        FS(1, F(1) - F(3));
        LFS(2, F_4096);
        FS(0, F(0) - F(3));
        FS(1, F(1) / F(2));
        STFS(sp + 8, 1);
        FS(31, F(0) / F(2));
    }
    if (CMPS(R(5), 0) != 0) {
        R(3) = gm_u32(R(4) + 12);
        LFD(2, D_I2F_BC48);
        R(0) = R(3) + 4096;
        LFS(0, F_4096);
        R(0) = 0u - R(0);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        LFD(1, sp + 32);
        FS(1, F(1) - F(2));
        FS(30, F(1) / F(0));
    } else {
        R(0) = gm_u32(R(4) + 12);
        LFD(2, D_I2F_BC48);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        LFS(0, F_4096);
        LFD(1, sp + 24);
        FS(1, F(1) - F(2));
        FS(30, F(1) / F(0));
    }
    NV_R(28, 0);
    NV_R(27, 1);
    for (;;) {
        R(6) = gm_u32(R(29) + BC_OWNER_POS);
        R(3) = R(29);
        LFS(0, sp + 8);
        R(4) = R(31);
        LFS(1, R(6));
        R(5) = R(30);
        LFS(2, R(6) + 4);
        FS(1, F(1) + F(30));
        FS(2, F(2) + F(0));
        STFS(sp + 16, 1);
        STFS(sp + 20, 2);
        BL(0x8006FE34u, hle_fn_80070130);
        NV_R(28, R(28) | R(3));
        if (CMPS(R(0) = R(3) & 0xCu, 0) == 0) {
            NV_R(27, 0);
        }
        FMR(1, 31);
        R(3) = sp + 8;
        BL(0x8006FE50u, hle_fn_8006D120);   /* bc_addClamp8 */
        if (CMPS(R(3), 0) != 0) break;
        GM_LOOP();
    }
    if (CMPS(R(27), 1) != 0) {
        R(3) = R(28);
    } else {
        R(0) = 16;
        SLW(0, 0, 30);
        NV_R(28, R(28) | R(0));
        R(3) = R(28);
    }
}
/* 0x8006FEA0: (by use) on a dBc_c: calls getUnitType, getUnitKind, fn_802390D0, fn_8015F470 */
static void bc_6FEA0(GM_CTX) {
    I2_FN(0x8006FEA0u); R11_AT(176);
    const gptr sp = gm_frame_sp;
    R(4) = gm_u32(R(3) + BC_OWNER_POS);
    LFS(31, F_0_BC40);
    LFS(0, R(4));
    FMR(29, 1);
    STFS(sp + 8, 0);
    FMR(30, 2);
    NV_R(30, R(3));
    LFD(26, D_I2F_BC48);
    LFS(0, R(4));
    STFS(sp + 60, 0);
    NV_R(28, D_802EF488);
    LFS(27, F_16_BC58);
    NV_R(31, D_802EF3F0);
    STFS(sp + 64, 2);
    NV_R(29, 0x43300000u);
    R(7) = gm_u32(sp + 60);
    STFS(sp + 68, 31);
    R(6) = gm_u32(sp + 64);
    STFS(sp + 48, 1);
    R(5) = gm_u32(sp + 68);
    STFS(sp + 52, 2);
    R(4) = gm_u32(sp + 48);
    STFS(sp + 56, 31);
    R(3) = gm_u32(sp + 52);
    R(0) = gm_u32(sp + 56);
    gm_set_u32(sp + 96, R(7));
    LFS(28, F_0_1);
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(3));
    gm_set_u32(sp + 116, R(0));
    for (;;) {
        LFS(0, sp + 8);
        if (F_EQ(F(0), F(29))) break;
        GM_LOOP();
        FMR(2, 30);
        LFS(1, sp + 8);
        R(3) = gm_u8(R(30) + BC_LAYER_EC);
        BL(0x8006FF80u, hle_getUnitType__5dBc_cFffUc);
        FMR(2, 30);
        NV_R(27, R(3));
        LFS(1, sp + 8);
        R(3) = gm_u8(R(30) + BC_LAYER_EC);
        BL(0x8006FF94u, hle_getUnitKind__5dBc_cFffUc);
        if (CMPS(R(0) = R(27) & 0x60u, 0) != 0) {
            R(3) = (R(3) << 3) & 0x7F8u;
            R(4) = R(31) + R(3);
            LFS(2, R(4) + 4);
            if (CMPS(R(0) = R(27) & 0x40u, 0) != 0) {
                R(4) = R(28) + R(3);
                LFS(0, R(4) + 4);
                FNEG(2, 0);
            }
            LFS(1, sp + 48);
            LFS(0, sp + 60);
            FS(0, F(1) - F(0));
            FS(0, F(2) * F(0));
            if (F_LT(F(0), F(31))) {
                FNEG(2, 30);
                LFS(1, sp + 8);
                LFS(0, R(4) + 4);
                R(3) = sp + 96;
                FCTIWZ(1, 1);
                STFS(sp + 32, 31);
                FCTIWZ(2, 2);
                STFD(sp + 136, 1);
                LFS(1, R(4));
                FS(0, F(27) * F(0));
                STFD(sp + 120, 2);
                R(4) = sp + 72;
                R(7) = gm_u32(sp + 124);
                R(5) = 0;
                R(0) = gm_u32(sp + 140);
                R(6) = 0;
                R(7) = R(7) & 0xFFF0u;
                gm_set_u32(sp + 128, R(29));
                R(7) = R(7) ^ 0x80000000u;
                R(0) = R(0) & 0xFFF0u;
                gm_set_u32(sp + 132, R(7));
                R(0) = (uint32_t)(int16_t)R(0);
                R(7) = R(0) ^ 0x80000000u;
                R(9) = gm_u32(sp + 32);
                LFD(2, sp + 128);
                STFS(sp + 20, 31);
                FS(2, F(2) - F(26));
                R(0) = gm_u32(sp + 20);
                gm_set_u32(sp + 148, R(7));
                FS(1, F(2) + F(1));
                gm_set_u32(sp + 144, R(29));
                FNEG(2, 1);
                LFD(1, sp + 144);
                STFS(sp + 44, 31);
                FS(1, F(1) - F(26));
                FRSP(3, 2);
                STFS(sp + 40, 2);
                FS(2, F(27) + F(1));
                STFS(sp + 24, 1);
                FS(0, F(3) - F(0));
                STFS(sp + 28, 3);
                R(11) = gm_u32(sp + 24);
                STFS(sp + 12, 2);
                R(10) = gm_u32(sp + 28);
                STFS(sp + 16, 0);
                R(8) = gm_u32(sp + 12);
                R(7) = gm_u32(sp + 16);
                STFS(sp + 36, 1);
                gm_set_u32(sp + 72, R(11));
                gm_set_u32(sp + 76, R(10));
                gm_set_u32(sp + 80, R(9));
                gm_set_u32(sp + 84, R(8));
                gm_set_u32(sp + 88, R(7));
                gm_set_u32(sp + 92, R(0));
                BL(0x800700B0u, hle_fn_802390D0);
                if (F_GT(F(28), F(1))) {
                    R(3) = 1;
                    return;
                }
            }
        }
        FMR(1, 29);
        LFS(2, F_16_BC58);
        R(3) = sp + 8;
        BL(0x800700D0u, fn_8015F470);
    }
    R(3) = 0;
}
/* 0x80070130: (by use) on a dBc_c: calls getUnitType, getUnitKind, bc_6FEA0, bc_unitIsSolidBit ... */
static void bc_70130(GM_CTX) {
    I2_FN(0x80070130u); R11_AT(80);
    const gptr sp = gm_frame_sp;
    FMR(30, 1);
    NV_R(27, R(3));
    FMR(31, 2);
    R(3) = gm_u8(R(3) + BC_LAYER_EC);
    NV_R(28, R(4));
    NV_R(29, R(5));
    BL(0x80070170u, hle_getUnitType__5dBc_cFffUc);
    FMR(1, 30);
    NV_R(26, R(3));
    FMR(2, 31);
    R(3) = gm_u8(R(27) + BC_LAYER_EC);
    BL(0x80070184u, hle_getUnitKind__5dBc_cFffUc);
    NV_R(31, R(3));
    if (CMPS(R(26), 0) != 0 || CMPS(R(3), 0) != 0) {
        FMR(1, 30);
        R(3) = R(27);
        FMR(2, 31);
        BL(0x800701B0u, hle_fn_8006FEA0);
        if (CMPS(R(3), 0) == 0) {
            LFS(0, F_0_BC40);
            R(3) = R(26);
            STFS(sp + 8, 30);
            STFS(sp + 12, 31);
            STFS(sp + 16, 0);
            BL(0x800701D8u, hle_fn_8006D160);   /* bc_unitIsSolidBit */
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(27);
                R(4) = R(26);
                R(5) = R(31);
                R(6) = R(28);
                R(7) = sp + 8;
                BL(0x8007021Cu, hle_fn_8006D3B0);   /* bc_checkCoinUnit */
                if (CMPS(R(3), 0) == 0) {
                    FMR(1, 30);
                    R(3) = R(27);
                    FMR(2, 31);
                    R(4) = R(28);
                    R(5) = R(29) & 0xFFu;
                    BL(0x80070244u, hle_fn_8006D6D0);   /* bc_hitUnit */
                    if (CMPS(R(3), 0) == 0) {
                        FMR(1, 30);
                        R(3) = R(27);
                        FMR(2, 31);
                        R(4) = R(28);
                        R(5) = R(29) & 0xFFu;
                        NV_R(30, 0);
                        BL(0x80070270u, hle_fn_8006D8A0);
                        if (CMPS(R(3), 0) != 0) {
                            NV_R(30, R(30) | 0x200u);
                        }
                        FMR(1, 30);
                        R(3) = R(27);
                        FMR(2, 31);
                        R(4) = R(28);
                        R(5) = R(29) & 0xFFu;
                        BL(0x80070294u, hle_fn_8006D9B0);
                        if (CMPS(R(3), 0) == 0 || (R(30) = R(30) | R(3), CMPS(R(0) = R(28) & 0x10000000u, 0) == 0)) {
                            if (CMPS(R(0) = R(26) & 0x819u, 0) != 0) {
                                FMR(1, 30);
                                R(3) = gm_u8(R(27) + BC_LAYER_EC);
                                FMR(2, 31);
                                NV_R(26, 0);
                                NV_R(25, 0);
                                BL(0x800702D0u, hle_fn_80070A40);
                                if (CMPS(R(3), 0) == 0) {
                                    NV_R(25, 7);
                                    NV_R(26, 1);
                                } else if (CMPS(R(3), 2) == 0) {
                                    NV_R(25, 15);
                                    NV_R(26, 1);
                                }
                                if (CMPS(R(26), 0) != 0) {
                                    R(4) = gm_u32(R(27) + BC_OWNER_POS);
                                    LFS(2, F_4096);
                                    R(5) = (R(25) << 12) & 0xFFFF000u;
                                    LFS(0, R(4));
                                    FS(1, F(2) * F(30));
                                    FS(0, F(2) * F(0));
                                    FCTIWZ(1, 1);
                                    FCTIWZ(0, 0);
                                    STFD(sp + 24, 1);
                                    STFD(sp + 32, 0);
                                    R(3) = gm_u32(sp + 28);
                                    R(0) = gm_u32(sp + 36);
                                    R(6) = R(0) & 0xFFFFF000u;
                                    if (CMPS(R(29), 0) == 0) {
                                        LFS(1, F_0_BC40);
                                        R(0) = R(3) & R(5);
                                        LFS(0, R(27) + BC_OWNER_POS_DELTA);
                                        R(5) = 0u - R(0);
                                        if (!F_EQ(F(1), F(0))) {
                                            FNEG(0, 0);
                                            FS(0, F(2) * F(0));
                                            FCTIWZ(0, 0);
                                            STFD(sp + 32, 0);
                                            if (CMPS(R(0) = gm_u32(sp + 36), -8192) > 0) {
                                                R(0) = -8192;
                                            }
                                            if (CMPS(R(5), R(0)) < 0) {
                                                R(5) = R(0);
                                            }
                                        }
                                        R(6) = R(6) + 3840;
                                    } else {
                                        LFS(1, F_0_BC40);
                                        R(0) = R(5) & R(3);
                                        LFS(0, R(27) + BC_OWNER_POS_DELTA);
                                        R(5) = R(5) - R(0);
                                        if (!F_EQ(F(1), F(0))) {
                                            FNEG(0, 0);
                                            FS(0, F(2) * F(0));
                                            FCTIWZ(0, 0);
                                            STFD(sp + 32, 0);
                                            if (CMPS(R(0) = gm_u32(sp + 36), 8192) < 0) {
                                                R(0) = 8192;
                                            }
                                            if (CMPS(R(5), R(0)) > 0) {
                                                R(5) = R(0);
                                            }
                                        }
                                    }
                                    R(6) = R(6) + R(5);
                                    if (CMPS(R(5), 0) != 0 && CMPS(R(0) = R(28) & 0x80000000u, 0) == 0) {
                                        R(3) = R(6) ^ 0x80000000u;
                                        R(0) = 0x43300000u;
                                        gm_set_u32(sp + 36, R(3));
                                        LFD(2, D_I2F_BC48);
                                        gm_set_u32(sp + 32, R(0));
                                        LFS(0, F_4096);
                                        LFD(1, sp + 32);
                                        FS(1, F(1) - F(2));
                                        FS(0, F(1) / F(0));
                                        STFS(R(4), 0);
                                    }
                                    if (CMPS(R(5), 0) != 0) {
                                        R(0) = R(30) | 0x1u;
                                        if (CMPS(R(29), 0) != 0) {
                                            R(0) = R(30) | 0x2u;
                                        }
                                        NV_R(30, R(0));
                                    }
                                    NV_R(28, R(30) | 0x4u);
                                    if (CMPS(R(29), 0) != 0) {
                                        NV_R(28, R(30) | 0x8u);
                                    }
                                    NV_R(26, gm_u8(R(27) + BC_RIDE_PLR_NO));
                                    NV_R(30, R(28));
                                    if (CMPS(R(0) = (uint32_t)(int8_t)R(26), -1) != 0) {
                                        FMR(1, 31);
                                        R(3) = R(27);
                                        BL(0x80070454u, hle_fn_80070530);   /* bc_getActingPlrNo */
                                        R(3) = (uint32_t)(int8_t)R(3);
                                        R(0) = (uint32_t)(int8_t)R(26);
                                        NV_R(30, R(28) | 0x1000u);
                                        if (CMPS(R(3), R(0)) == 0) {
                                            NV_R(30, R(28) | 0x800u);
                                        }
                                    }
                                    R(3) = R(27);
                                    R(4) = R(31);
                                    R(5) = R(29);
                                    BL(0x8007047Cu, hle_fn_800706E0);   /* bc_updateWallAttr */
                                }
                            }
                            FMR(1, 30);
                            R(0) = R(29) << 2;
                            R(3) = D_80427940;
                            FMR(2, 31);
                            R(4) = gm_u32(R(3) + R(0));
                            R(3) = R(27);
                            BL(0x80070498u, hle_fn_8006D460);
                            R(3) = R(30);
                        } else {
                            R(3) = 0;
                        }
                    } else {
                        R(3) = 256;
                    }
                } else {
                    R(3) = 0;
                }
            } else {
                R(3) = R(27);
                R(4) = R(26);
                R(5) = R(31);
                R(6) = R(28);
                R(7) = sp + 8;
                R(8) = 1;
                BL(0x800701FCu, hle_fn_8006D170);
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x800704D0: (by use) bool: another unit than the last one looked at (0x80429DA8) */
static void bc_isNewUnitPos(GM_CTX) {
    GM_FN(0x800704D0u); GM_NV_KEEP;                /* (a frame without a saved LR) */
    const gptr sp = gm_frame_sp;
    FCTIWZ(1, 1);
    FNEG(0, 2);
    STFD(sp + 8, 1);
    R(0) = gm_u16(D_80429DA8);
    FCTIWZ(0, 0);
    R(3) = gm_u32(sp + 12);
    R(3) = R(3) & 0xFFF0u;
    STFD(sp + 16, 0);
    cr_cmp_u(ctx, 0, R(0), R(3));
    R(0) = gm_u32(sp + 20);
    R(4) = R(0) & 0xFFF0u;
    if (!CR_BIT(ctx, 2) || CMPU(R(0) = gm_u16(D_80429DAA), R(4)) != 0) {
        gm_set_u16(D_80429DA8, R(3));
        R(3) = 1;
        gm_set_u16(D_80429DAA, R(4));
    } else {
        R(3) = 0;
    }
}
/* 0x80070530: (by use) s8: the player number that acts - the one riding, if it is higher than f1 */
static void bc_getActingPlrNo(GM_CTX) {
    I2_FN(0x80070530u);
    FMR(31, 1);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + BC_RIDE_PLR_NO);
    if (CMPS(R(3) = (uint32_t)(int8_t)R(0), -1) == 0
        || (BL(0x80070564u, hle_getPlayer__9daPyMng_cFi), CMPS(R(3), 0) == 0)
        || (LFS(0, R(3) + 176), !F_GT(F(31), F(0)))) {
        R(0) = gm_u8(R(31) + BC_OWNING_PLR_NO);
        R(3) = (uint32_t)(int8_t)R(0);
    } else {
        R(0) = gm_u8(R(31) + BC_RIDE_PLR_NO);
        R(3) = (uint32_t)(int8_t)R(0);
    }
}
/* 0x800705B0: (by use) the actor that acts: that player, or the owner */
static void bc_getActingActor(GM_CTX) {
    I2_FN(0x800705B0u);
    R(0) = gm_u8(R(3) + BC_RIDE_PLR_NO);
    R(4) = gm_u32(R(3) + BC_OWNER);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) == 0) {
        R(3) = R(4);
    } else {
        BL(0x800705D4u, hle_fn_80070530);   /* bc_getActingPlrNo */
        R(3) = (uint32_t)(int8_t)R(3);
        BL(0x800705DCu, hle_getPlayer__9daPyMng_cFi);
        R(4) = R(3);
        R(3) = R(4);
    }
}
/* 0x80070600: (by use) the foot's attribute (+ 160, its kind + 164) */
static void bc_setFootAttr(GM_CTX) {
    R(6) = R(4) & 0xFFu;
    R(7) = (R(4) << 16) & 0xFF0000u;
    SUBFIC(5, 6, 3);
    gm_set_u8(R(3) + 164, R(4));
    R(0) = R(6) - 3;
    gm_set_u32(R(3) + 160, R(7));
    R(0) = R(5) | R(0);
    R(3) = R(0) >> 31;
}
/* 0x80070630: (by use) the same as updateFootAttr, kind 7 as 0 */
static void bc_updateFootAttr7(GM_CTX) {
    if (CMPU(R(0) = (R(4) >> 16) & 0xFFu, 7) == 0) {
        R(4) = R(4) & 0xFF00FFFFu;
    }
    hle_fn_80070650(ctx, base);   /* bc_updateFootAttr */
}
/* 0x80070650: (by use) bool: the foot's attribute, if its kind comes first in the order */
static void bc_updateFootAttr(GM_CTX) {
    R(6) = gm_u8(R(3) + 164);
    R(5) = D_802EF598;
    R(0) = (R(4) >> 14) & 0x3FCu;
    R(6) = R(6) << 2;
    R(0) = gm_u32(R(5) + R(0));
    R(5) = gm_u32(R(5) + R(6));
    R(6) = (R(4) >> 16) & 0xFFu;
    if (CMPS(R(5), R(0)) > 0) {
        gm_set_u8(R(3) + 164, R(6));
        gm_set_u32(R(3) + 160, R(4));
    }
    if (CMPU(R(0) = gm_u8(R(3) + 164), 3) != 0) {
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x800706A0: (by use) the head's attribute (+ 168, + 172) the same way */
static void bc_updateHeadAttr(GM_CTX) {
    R(6) = gm_u8(R(3) + 172);
    R(5) = D_802EF598;
    R(0) = (R(4) >> 14) & 0x3FCu;
    R(6) = R(6) << 2;
    R(0) = gm_u32(R(5) + R(0));
    R(5) = gm_u32(R(5) + R(6));
    R(6) = (R(4) >> 16) & 0xFFu;
    if (CMPS(R(5), R(0)) > 0) {
        gm_set_u8(R(3) + 172, R(6));
        gm_set_u32(R(3) + 168, R(4));
    }
}
/* 0x800706E0: (by use) a wall's attribute (+ 176, + 184) the same way */
static void bc_updateWallAttr(GM_CTX) {
    R(8) = R(3) + R(5);
    R(7) = gm_u8(R(8) + 184);
    R(6) = D_802EF598;
    R(0) = (R(4) >> 14) & 0x3FCu;
    R(9) = (R(4) >> 16) & 0xFFu;
    R(7) = R(7) << 2;
    R(0) = gm_u32(R(6) + R(0));
    if (CMPS(R(6) = gm_u32(R(6) + R(7)), R(0)) > 0) {
        R(0) = R(5) << 2;
        gm_set_u8(R(8) + 184, R(9));
        R(3) = R(3) + R(0);
        gm_set_u32(R(3) + 176, R(4));
    }
}
/* 0x80070720: getFootAttr__5dBc_cFv */
static void bc_getFootAttr(GM_CTX) {
    R(0) = gm_u32(R(3) + 160);
    R(3) = (R(0) >> 16) & 0xFFu;
}
/* 0x80070730: getHeadAttr__5dBc_cFv */
static void bc_getHeadAttr(GM_CTX) {
    R(0) = gm_u32(R(3) + 168);
    R(3) = (R(0) >> 16) & 0xFFu;
}
/* 0x80070740: getWallAttr__5dBc_cFi */
static void bc_getWallAttr(GM_CTX) {
    R(0) = R(4) << 2;
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 176);
    R(3) = (R(0) >> 16) & 0xFFu;
}
/* 0x80070760: getSakaType__5dBc_cFv */
static void bc_getSakaType(GM_CTX) {
    I2_FN(0x80070760u);
    R(4) = 0;
    BL(0x80070774u, hle_getSakaAngle__5dBc_cFUc);
    R(3) = (uint32_t)(int16_t)R(3);
    BL(0x8007077Cu, abs_802DE514);
    if (CMPS(R(4) = (uint32_t)(int16_t)R(3), 1277) >= 0) {
        if (CMPS(R(4), 3698) >= 0) {
            if (CMPS(R(4), 6517) >= 0) {
                R(3) = 9867;
                R(0) = R(4) >> 31;
                ADD_CA(3, ~R(3), R(4), 1);
                R(3) = 0;
                ADD_CA(3, ~R(0), R(3), ctx->xer_ca);
                R(3) = R(3) + 4;
            } else {
                R(3) = 2;
            }
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x800707E0: getSakaDir__5dBc_cFv */
static void bc_getSakaDir(GM_CTX) {
    I2_FN(0x800707E0u);
    R(4) = 0;
    BL(0x800707F4u, hle_getSakaAngle__5dBc_cFUc);
    R(3) = (uint32_t)(int16_t)R(3);
    R(0) = 0u - R(3);
    R(0) = R(0) & ~R(3);
    R(3) = R(0) >> 31;
}
/* 0x80070820: getSakaUpDown__5dBc_cFUc */
static void bc_getSakaUpDown(GM_CTX) {
    I2_FN(0x80070820u);
    NV_R(31, R(4));
    BL(0x80070838u, hle_getSakaDir__5dBc_cFv);
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(3) = R(0) >> 31;
    if (CMPU(R(31), 1) == 0) {
        R(3) = R(3) ^ 0x1u;
    }
}
/* 0x80070870: (by use) whether a slope kind goes up (1) or down (0) in a direction, 2 flat */
static void bc_getSakaUpDownKind(GM_CTX) {
    R(0) = R(5) << 1;
    R(3) = D_802EF548;
    if (CMPS(R(0) = (uint32_t)(int32_t)gm_s16(R(3) + R(0)), 0) != 0) {
        if (CMPU(R(4), 1) == 0) {
            R(0) = 0u - R(0);
            R(0) = (uint32_t)(int16_t)R(0);
        }
        if (CMPS(R(0) = (uint32_t)(int16_t)R(0), 0) <= 0) {
            R(3) = 0;
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 2;
    }
}
/* 0x800708C0: getSakaAngle__5dBc_cFUc */
static void bc_getSakaAngle(GM_CTX) {
    R(0) = gm_u32(R(3) + BC_FLAGS);
    R(5) = 0;
    if (CMPS(R(0) = R(0) & 0x8000u, 0) == 0) {
        R(5) = (uint32_t)(int32_t)gm_s16(R(3) + 190);
    } else if (CMPS(R(3) = gm_u32(R(3) + BC_RC), 0) != 0) {
        R(5) = (uint32_t)(int32_t)gm_s16(R(3) + 44);
    }
    if (CMPU(R(4), 1) != 0) {
        R(3) = R(5);
    } else {
        R(0) = 0u - R(5);
        R(5) = (uint32_t)(int16_t)R(0);
        R(3) = R(5);
    }
}
/* 0x80070900: getSakaAngleBySpeed__5dBc_cFf */
static void bc_getSakaAngleBySpeed(GM_CTX) {
    LFS(0, F_0_BC40);
    if (!F_GE(F(1), F(0))) {
        R(4) = 1;
        hle_getSakaAngle__5dBc_cFUc(ctx, base);
    } else {
        R(4) = 0;
        hle_getSakaAngle__5dBc_cFUc(ctx, base);
    }
}
/* 0x80070920: getSakaMoveAngle__5dBc_cFUc */
static void bc_getSakaMoveAngle(GM_CTX) {
    I2_FN(0x80070920u);
    NV_R(31, R(4));
    R(4) = 0;
    BL(0x8007093Cu, hle_getSakaAngle__5dBc_cFUc);
    if (CMPU(R(31), 1) == 0) {
        R(0) = R(3) - 32768;
        R(3) = (uint32_t)(int16_t)R(0);
    }
}
/* 0x80070960: (by use) the ceiling's slope angle in a direction */
static void bc_getHeadSakaAngle(GM_CTX) {
    R(3) = (uint32_t)(int32_t)gm_s16(R(3) + 194);
    if (CMPU(R(4), 1) == 0) {
        R(0) = 0u - R(3);
        R(3) = (uint32_t)(int16_t)R(0);
    }
}
/* 0x80070980: getHeadSakaMoveAngle__5dBc_cFUc */
static void bc_getHeadSakaMoveAngle(GM_CTX) {
    I2_FN(0x80070980u);
    NV_R(31, R(4));
    R(4) = 0;
    BL(0x8007099Cu, hle_fn_80070960);   /* bc_getHeadSakaAngle */
    if (CMPU(R(31), 1) == 0) {
        R(0) = R(3) - 32768;
        R(3) = (uint32_t)(int16_t)R(0);
    }
}
/* 0x800709C0: checkBg__5dBc_cFffUcUcUl */
static void bc_checkBg(GM_CTX) {
    I2_FN(0x800709C0u);
    FMR(31, 2);
    FMR(30, 1);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x800709F8u, hle_getUnitType__5dBc_cFffUc);
    if (CMPS(R(0) = R(31) & R(3), 0) == 0) {
        FMR(1, 30);
        R(3) = R(30);
        FMR(2, 31);
        R(4) = R(29);
        BL(0x80070A1Cu, hle_fn_80076630);   /* bc_isInsideCtr */
    } else {
        R(3) = 1;
    }
}
/* 0x80070A40: (by use): calls getUnitType, getUnitKind */
static void bc_70A40(GM_CTX) {
    I2_FN(0x80070A40u);
    const gptr sp = gm_frame_sp;
    FMR(31, 2);
    FMR(30, 1);
    NV_R(30, R(3));
    BL(0x80070A6Cu, hle_getUnitType__5dBc_cFffUc);
    FMR(1, 30);
    NV_R(31, R(3));
    FMR(2, 31);
    R(3) = R(30);
    BL(0x80070A80u, hle_getUnitKind__5dBc_cFffUc);
    if (CMPS(R(0) = R(31) & 0x800u, 0) == 0) {
        R(3) = 2;
    } else {
        FCTIWZ(0, 30);
        R(5) = 0;
        STFD(sp + 8, 0);
        R(0) = gm_u32(sp + 12);
        if (CMPS(R(0) = R(0) & 0x8u, 0) != 0) {
            R(5) = R(5) | 0x1u;
        }
        FNEG(0, 31);
        FCTIWZ(0, 0);
        STFD(sp + 16, 0);
        R(0) = gm_u32(sp + 20);
        if (CMPS(R(0) = R(0) & 0x8u, 0) != 0) {
            R(5) = R(5) | 0x2u;
        }
        R(4) = 1;
        R(0) = R(3) & 0xFFu;
        SLW(3, 4, 5);
        if (CMPS(R(0) = R(3) & R(0), 0) == 0) {
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    }
}
/* 0x80070B10: (by use) bool: water at a position */
static void bc_isWaterUnit(GM_CTX) {
    I2_FN(0x80070B10u);
    FMR(31, 2);
    FMR(30, 1);
    NV_R(31, R(3));
    BL(0x80070B38u, hle_fn_80070A40);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
    } else if (CMPS(R(3), 2) != 0
               || (FMR(1, 30),
                   R(3) = R(31),
                   FMR(2, 31),
                   BL(0x80070B64u, hle_getUnitType__5dBc_cFffUc),
                   CMPS(R(0) = R(3) & 0x819u, 0) == 0)) {
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}
/* 0x80070CA0: checkRide__5dBc_cFv */
static void bc_checkRide(GM_CTX) {
    R(0) = gm_u32(R(3) + BC_FLAGS);
    R(3) = R(0) & 0x18000u;
}
/* 0x80070CB0: isFoot__5dBc_cFv */
static void bc_isFoot(GM_CTX) {
    R(0) = gm_u32(R(3) + BC_FLAGS);
    R(3) = R(0) & 0x1FE000u;
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(3) = R(0) >> 31;
}
/* 0x80070CD0: (by use) on a dBc_c: calls fn_80056900, check, bc_getSakaType, getRide ... */
static void bc_70CD0(GM_CTX) {
    I2_FN(0x80070CD0u); R11_AT(32);
    R(6) = gm_u32(R(3) + BC_RC);
    NV_R(28, R(3));
    NV_R(30, R(4));
    NV_R(27, R(5));
    NV_R(29, 0);
    if (CMPS(R(6), 0) == 0) {
        R(3) = R(29);
    } else {
        NV_R(31, gm_u8(R(6) + 48));
        R(3) = R(30);
        BL(0x80070D0Cu, hle_fn_80056900);
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, R(31) | 0x1u);
        }
        R(3) = gm_u32(R(28) + BC_RC);
        R(4) = R(27);
        R(5) = R(31);
        R(6) = 0;
        BL(0x80070D2Cu, check__5dRc_cFUlUlUl_800D9940);
        if (CMPS(R(3), 0) == 0 || CMPS(R(0) = R(31) & 0x1u, 0) != 0) {
            R(3) = R(29);
        } else {
            R(0) = gm_u32(R(28) + BC_FLAGS);
            R(3) = R(28);
            NV_R(29, R(29) | 0x8000u);
            R(0) = R(0) | 0x8000u;
            gm_set_u32(R(28) + BC_FLAGS, R(0));
            BL(0x80070D54u, hle_getSakaType__5dBc_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(28) + BC_FLAGS);
                NV_R(29, R(29) | 0x4000u);
                R(0) = R(0) | 0x4000u;
                gm_set_u32(R(28) + BC_FLAGS, R(0));
            }
            R(3) = gm_u32(R(28) + BC_RC);
            BL(0x80070D74u, getRide__5dRc_cCFv_800D9900);
            NV_R(31, R(3));
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(29);
            } else {
                R(0) = gm_u32(R(3) + 60);
                if (CMPS(R(0) = R(0) & 0x8000u, 0) != 0) {
                    R(0) = gm_u32(R(28) + BC_FLAGS);
                    NV_R(29, R(29) | 0x40000u);
                    R(0) = R(0) | 0x40000u;
                    gm_set_u32(R(28) + BC_FLAGS, R(0));
                }
                R(0) = gm_u32(R(3) + 60);
                if (CMPS(R(0) = R(0) & 0x20000u, 0) != 0) {
                    R(0) = gm_u32(R(28) + BC_FLAGS);
                    NV_R(29, R(29) | 0x80000u);
                    R(0) = R(0) | 0x80000u;
                    gm_set_u32(R(28) + BC_FLAGS, R(0));
                }
                R(0) = gm_u32(R(3) + 60);
                if (CMPS(R(0) = R(0) & 0x40000u, 0) != 0) {
                    R(0) = gm_u32(R(28) + BC_FLAGS);
                    NV_R(29, R(29) | 0x100000u);
                    R(0) = R(0) | 0x100000u;
                    gm_set_u32(R(28) + BC_FLAGS, R(0));
                }
                R(0) = gm_u32(R(3) + 60);
                if (CMPS(R(0) = R(0) & 0x100000u, 0) != 0) {
                    R(0) = gm_u32(R(28) + BC_FLAGS);
                    NV_R(29, R(29) | 0x20000u);
                    R(0) = R(0) | 0x20000u;
                    gm_set_u32(R(28) + BC_FLAGS, R(0));
                }
                R(3) = R(30);
                R(4) = STATUS_HIP_ATTACK_FALL;
                BL(0x80070DFCu, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(31) + 70);
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(31) + 70, R(0));
                }
                if (CMPS(R(0) = gm_u8(R(31) + 71), 0) != 0) {
                    R(3) = R(28);
                    R(4) = (R(0) << 16) & 0xFF0000u;
                    BL(0x80070E28u, hle_fn_80070650);   /* bc_updateFootAttr */
                }
                R(0) = gm_u32(R(31) + 60);
                if (CMPS(R(0) = R(0) & 0x200u, 0) != 0) {
                    R(0) = gm_u32(R(28) + BC_FLAGS);
                    NV_R(29, R(29) & 0xFFFF3FFFu);
                    R(0) = R(0) & 0xFFFF3FFFu;
                    gm_set_u32(R(28) + BC_FLAGS, R(0));
                }
                R(0) = 0;
                gm_set_u32(R(28) + BC_CTR_HEAD, R(0));
                R(3) = R(29);
            }
        }
    }
}
/* 0x80070E70: (by use) the player's foot, then head */
static void bc_checkFootHeadPlr(GM_CTX) {
    I2_FN(0x80070E70u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80070E94u, hle_checkFoot__5dBc_cFv);
    NV_R(31, R(3));
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80070EA8u, hle_fn_80070CD0);
    NV_R(31, R(31) | R(3));
    R(3) = R(30);
    R(4) = STATUS_BIG_JUMP;
    BL(0x80070EB8u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, R(31) | 0x8000u);
    }
    R(3) = R(29);
    R(4) = R(31);
    BL(0x80070ED0u, hle_checkHead__5dBc_cFUl);
    R(3) = R(31) | R(3);
}
/* 0x80070EF0: (by use) on a dBc_c: calls bc_71060, bc_6FAA0 */
static void bc_70EF0(GM_CTX) {
    I2_FN(0x80070EF0u); R11_AT(32);
    LFS(1, R(3) + BC_OWNER_POS_DELTA);
    NV_R(29, R(3));
    LFS(0, F_0_BC40);
    NV_R(27, R(4));
    R(3) = gm_u32(R(3) + BC_SENSOR_WALL);
    NV_R(30, 0);
    NV_R(31, gm_u32(R(3)));
    if (F_LT(F(1), F(0))) {
        NV_R(30, 1);
    }
    R(3) = R(29);
    R(4) = R(30);
    BL(0x80070F38u, hle_fn_80071060);
    NV_R(30, R(30) ^ 0x1u);
    NV_R(28, R(3));
    R(3) = R(29);
    R(4) = R(30) & 0xFFu;
    BL(0x80070F4Cu, hle_fn_80071060);
    R(0) = gm_u8(R(29) + BC_PLAYER_FLAGS);
    R(4) = R(28) | R(3);
    if (CMPS(R(0) = R(0) & 0x8u, 0) != 0) {
        R(4) = (R(4) >> 4) & 0x3u;
    }
    if (CMPU(R(3) = R(4) & 0x3u, 3) == 0 || (R(0) = gm_u32(R(29) + BC_FLAGS), CMPS(R(0) = R(0) & 0x400u, 0) != 0)) {
        LFS(1, R(27) + 172);
        NV_R(31, R(31) | 0x80000000u);
        LFS(0, F_1_BC68);
        FS(0, F(1) + F(0));
        STFS(R(27) + 172, 0);
    }
    if (CMPU(R(3), 3) != 0) {
        if (CMPS(R(4), 0) == 0) {
            R(0) = gm_u32(R(29) + BC_FLAGS);
            R(0) = R(0) & 0xFFFFFBFFu;
            gm_set_u32(R(29) + BC_FLAGS, R(0));
        }
    } else {
        R(0) = gm_u32(R(29) + BC_FLAGS);
        R(0) = R(0) | 0x400u;
        gm_set_u32(R(29) + BC_FLAGS, R(0));
    }
    NV_R(30, R(30) ^ 0x1u);
    R(3) = D_8042BCB8;
    R(4) = R(30) << 2;
    R(6) = gm_u32(R(29) + BC_PREV_FLAGS);
    R(0) = gm_u32(R(3) + R(4));
    R(5) = R(31);
    if (CMPS(R(0) = R(6) & R(0), 0) != 0
        && (R(3) = D_8042BCC0, R(0) = gm_u32(R(3) + R(4)), CMPS(R(0) = R(6) & R(0), 0) == 0)) {
        R(5) = R(31) | 0x80000000u;
    }
    R(3) = R(29);
    R(4) = R(30);
    BL(0x80070FF8u, hle_fn_8006FAA0);
    NV_R(28, R(3));
    if (CMPS(R(0) = R(3) & 0x3Fu, 0) != 0 && CMPS(R(0) = R(3) & 0xC0u, 0) == 0) {
        NV_R(31, R(31) | 0x80000000u);
    }
    R(6) = gm_u32(R(29) + BC_SENSOR_WALL);
    R(3) = R(29);
    R(4) = R(30) ^ 0x1u;
    R(5) = R(31) & 0xFDFFFFFFu;
    R(0) = gm_u32(R(6));
    R(0) = R(0) & 0xFDFFFFFFu;
    gm_set_u32(R(6), R(0));
    BL(0x80071030u, hle_fn_8006FAA0);
    R(0) = gm_u32(R(29) + BC_FLAGS);
    R(3) = R(28) | R(3);
    R(0) = R(0) | R(3);
    gm_set_u32(R(29) + BC_FLAGS, R(0));
}
/* 0x80071060: (by use) on a dBc_c: calls bc_isWaterUnit, bc_addClamp8 */
static void bc_71060(GM_CTX) {
    I2_FN(0x80071060u); R11_AT(64);
    const gptr sp = gm_frame_sp;
    R(7) = gm_u32(R(3) + BC_SENSOR_WALL);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    NV_R(30, R(3));
    R(6) = gm_u32(R(7) + 8);
    NV_R(31, R(4));
    R(5) = gm_u32(R(7) + 4);
    gm_set_u32(sp + 24, R(0));
    if (CMPS(R(5), R(6)) >= 0) {
        R(0) = R(6) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        R(0) = R(5) ^ 0x80000000u;
        LFD(3, D_I2F_BC48);
        gm_set_u32(sp + 28, R(0));
        LFD(1, sp + 16);
        LFD(0, sp + 24);
        FS(2, F(1) - F(3));
        LFS(1, F_4096);
        FS(0, F(0) - F(3));
        FS(3, F(2) / F(1));
        FS(4, F(0) / F(1));
    } else {
        R(0) = R(5) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        R(0) = R(6) ^ 0x80000000u;
        LFD(3, D_I2F_BC48);
        gm_set_u32(sp + 28, R(0));
        LFD(1, sp + 16);
        LFD(0, sp + 24);
        FS(2, F(1) - F(3));
        LFS(1, F_4096);
        FS(0, F(0) - F(3));
        FS(3, F(2) / F(1));
        FS(4, F(0) / F(1));
    }
    if (CMPU(R(4), 1) != 0) {
        R(5) = gm_u32(R(7) + 12);
        LFD(2, D_I2F_BC48);
        R(0) = R(5) - 4096;
        LFS(0, F_4096);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        LFD(1, sp + 24);
        FS(1, F(1) - F(2));
        FS(2, F(1) / F(0));
    } else {
        R(0) = gm_u32(R(7) + 12);
        LFD(2, D_I2F_BC48);
        R(0) = 0u - R(0);
        LFS(0, F_4096);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        LFD(1, sp + 16);
        FS(1, F(1) - F(2));
        FS(2, F(1) / F(0));
    }
    R(3) = gm_u32(R(3) + BC_OWNER_POS);
    NV_R(28, 1);
    SLW(29, 28, 4);
    NV_R(27, 0);
    LFS(0, R(3) + 4);
    LFS(1, R(3));
    FS(0, F(0) + F(3));
    FS(31, F(1) + F(2));
    STFS(sp + 8, 0);
    LFS(0, R(3) + 4);
    FS(30, F(0) + F(4));
    for (;;) {
        FMR(1, 31);
        LFS(2, sp + 8);
        R(3) = gm_u8(R(30) + BC_LAYER_EC);
        BL(0x800711A0u, hle_fn_80070B10);   /* bc_isWaterUnit */
        if (CMPS(R(3), 0) != 0) {
            NV_R(27, R(27) | R(29));
        }
        if (CMPS(R(3), 0) == 0) {
            NV_R(28, 0);
        }
        FMR(1, 30);
        R(3) = sp + 8;
        BL(0x800711C4u, hle_fn_8006D120);   /* bc_addClamp8 */
        if (CMPS(R(3), 0) != 0) break;
        GM_LOOP();
    }
    if (CMPS(R(28), 1) != 0) {
        R(3) = R(27);
    } else {
        R(0) = 16;
        SLW(0, 0, 31);
        NV_R(27, R(27) | R(0));
        R(3) = R(27);
    }
}
/* 0x80071210: checkBgPlr__5dBc_cFP8dActor_c */
static void bc_checkBgPlr(GM_CTX) {
    I2_FN(0x80071210u);
    const gptr sp = gm_frame_sp;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + BC_FLAGS);
    gm_set_u32(R(3) + BC_PREV_FLAGS, R(0));
    R(0) = gm_u8(R(4) + 911);
    gm_set_u8(R(3) + BC_LAYER_EC, R(0));
    BL(0x80071258u, hle_Clear3__14collisionMgr_cFv);
    R(4) = gm_u32(R(28) + BC_OWNER_POS);
    R(3) = gm_u32(R(28) + BC_OWNER_LAST_POS);
    LFS(2, R(4));
    LFS(1, R(3));
    LFS(0, F_0_BC40);
    FS(1, F(2) - F(1));
    STFS(R(28) + BC_OWNER_POS_DELTA, 1);
    LFS(2, R(4) + 4);
    LFS(1, R(3) + 4);
    FS(1, F(2) - F(1));
    STFS(R(28) + BC_OWNER_POS_DELTA_Y, 1);
    if (!F_GT(F(1), F(0))) {
        LFS(0, F_NEG_1);
        if (F_GT(F(1), F(0))) {
            STFS(R(28) + BC_OWNER_POS_DELTA_Y, 0);
        }
    } else {
        LFS(0, F_1_BC68);
        if (F_LT(F(1), F(0))) {
            STFS(R(28) + BC_OWNER_POS_DELTA_Y, 0);
        }
    }
    R(3) = R(28);
    R(4) = R(29);
    BL(0x800712BCu, hle_fn_80070E70);   /* bc_checkFootHeadPlr */
    R(5) = gm_u32(R(28) + BC_OWNER_POS);
    NV_R(31, R(3));
    R(3) = R(28);
    R(4) = R(29);
    LFS(30, R(5));
    BL(0x800712D4u, hle_fn_80070EF0);
    NV_R(31, R(31) | R(3));
    if (CMPS(R(0) = R(31) & 0x18000u, 0) != 0
        && (R(3) = gm_u32(R(28) + BC_OWNER_POS), LFS(0, R(3)), !F_EQ(F(30), F(0)))) {
        R(4) = 0;
        if (F_LT(F(0), F(30))) {
            R(4) = 1;
        }
        R(3) = R(28);
        BL(0x80071308u, hle_getSakaMoveAngle__5dBc_cFUc);
        if (CMPS(R(30) = R(3) & 0xFFFFu, 0) != 0) {
            gm_set_u16(sp + 10, R(30));
            R(3) = sp + 10;
            psq_l(ctx, base, 1, R(3), 1, 3);
            LFS(0, F_0_00390625_BCC8);
            FS(1, F(0) * F(1));
            BL(0x80071328u, hle_SinFIdx__Q24nw4r4mathFf);
            gm_set_u16(sp + 8, R(30));
            R(3) = sp + 8;
            FMR(31, 1);
            psq_l(ctx, base, 1, R(3), 1, 3);
            LFS(0, F_0_00390625_BCC8);
            FS(1, F(0) * F(1));
            BL(0x80071344u, hle_CosFIdx__Q24nw4r4mathFf);
            FS(1, F(31) / F(1));
            R(3) = gm_u32(R(28) + BC_OWNER_POS);
            LFS(2, R(3));
            LFS(0, R(3) + 4);
            FS(2, F(2) - F(30));
            FS(1, F(2) * F(1));
            FS(0, F(0) + F(1));
            STFS(R(3) + 4, 0);
        }
    }
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(31);
    BL(0x80071374u, hle_fn_800713B0);
    R(3) = R(31);
}
/* 0x800713B0: (by use) on a dBc_c: calls getRide, fn_80056900, check2 */
static void bc_713B0(GM_CTX) {
    I2_FN(0x800713B0u);
    NV_R(31, R(4));
    NV_R(30, R(5));
    NV_R(29, R(3));
    if (CMPS(R(6) = gm_u32(R(3) + BC_RC), 0) == 0
        || (R(3) = gm_u32(R(3) + BC_FLAGS), CMPS(R(0) = R(3) & 0x3u, 0) == 0)
        || CMPS(R(0) = R(3) & 0x8000u, 0) == 0) {
        R(3) = 0;
    } else {
        if (CMPU(R(0) = gm_u8(R(6) + 47), 4) == 0
            && (R(3) = R(6), BL(0x80071410u, getRide__5dRc_cCFv_800D9900), CMPS(R(3), 0) != 0)) {
            R(4) = (uint32_t)(int32_t)gm_s16(R(3) + 112);
            R(0) = (uint32_t)(int32_t)gm_s16(R(3) + 64);
            R(0) = R(0) - R(4);
            if (CMPS(R(0) = (uint32_t)(int16_t)R(0), 0) <= 0) {
                R(3) = gm_u32(R(29) + BC_FLAGS);
                if (CMPS(R(0) = R(3) & 0x2u, 0) != 0 && CMPS(R(0) = R(3) & 0x80u, 0) == 0) {
                    R(3) = 1;
                    return;
                }
            } else {
                R(3) = gm_u32(R(29) + BC_FLAGS);
                if (CMPS(R(0) = R(3) & 0x1u, 0) != 0 && CMPS(R(0) = R(3) & 0x40u, 0) == 0) {
                    R(3) = 1;
                    return;
                }
            }
        }
        R(3) = R(31);
        NV_R(31, 0);
        BL(0x80071470u, hle_fn_80056900);
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, R(31) | 0x1u);
        }
        R(3) = gm_u32(R(29) + BC_RC);
        R(4) = R(30) & 0x1F0000u;
        R(5) = R(31);
        R(6) = 0;
        R(4) = RLWIMI(R(4), R(30), 0, 0x6000u);
        BL(0x80071494u, check2__5dRc_cFUlUlUl_800D9A30);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u32(R(29) + BC_FLAGS);
            R(0) = R(0) & 0xFFFF7FFFu;
            gm_set_u32(R(29) + BC_FLAGS, R(0));
        }
        R(3) = 1;
    }
}
/* 0x800714D0: checkDokanDown__5dBc_cFP7mVec3_cPi */
static void bc_checkDokanDown(GM_CTX) {
    I2_FN(0x800714D0u);
    const gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(7) = gm_u32(R(3) + BC_SENSOR_FOOT);
    gm_set_u32(sp + 8, R(0));
    R(6) = gm_u32(R(7) + 8);
    R(4) = gm_u32(R(7) + 4);
    gm_set_u32(sp + 16, R(0));
    if (CMPS(R(4), R(6)) >= 0) {
        R(0) = R(6) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        R(0) = R(4) ^ 0x80000000u;
        LFD(3, D_I2F_BC48);
        gm_set_u32(sp + 20, R(0));
        LFD(1, sp + 8);
        LFD(0, sp + 16);
        FS(2, F(1) - F(3));
        LFS(1, F_4096);
        FS(0, F(0) - F(3));
        FS(31, F(2) / F(1));
        FS(30, F(0) / F(1));
    } else {
        R(0) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        R(0) = R(6) ^ 0x80000000u;
        LFD(3, D_I2F_BC48);
        gm_set_u32(sp + 20, R(0));
        LFD(1, sp + 8);
        LFD(0, sp + 16);
        FS(2, F(1) - F(3));
        LFS(1, F_4096);
        FS(0, F(0) - F(3));
        FS(31, F(2) / F(1));
        FS(30, F(0) / F(1));
    }
    FS(1, F(30) - F(31));
    LFS(0, F_31);
    FABS(1, 1);
    FRSP(1, 1);
    if (!F_GT(F(1), F(0))) {
        R(4) = gm_u32(R(3) + BC_OWNER_POS);
        R(3) = gm_u8(R(3) + BC_LAYER_EC);
        LFS(0, R(4));
        LFS(2, R(4) + 4);
        FS(1, F(0) + F(31));
        BL(0x800715C4u, hle_getUnitType__5dBc_cFffUc);
        R(4) = gm_u32(R(28) + BC_OWNER_POS);
        NV_R(31, R(3));
        R(3) = gm_u8(R(28) + BC_LAYER_EC);
        LFS(0, R(4));
        LFS(2, R(4) + 4);
        FS(1, F(0) + F(31));
        BL(0x800715E0u, hle_getUnitKind__5dBc_cFffUc);
        R(0) = R(31) & 0x10000u;
        NV_R(31, R(3) & 0xFFu);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(28) + BC_OWNER_POS);
            LFS(1, R(3));
            LFS(0, R(3) + 4);
            FS(1, F(1) + F(31));
            FNEG(0, 0);
            FCTIWZ(1, 1);
            FCTIWZ(0, 0);
            STFD(sp + 24, 1);
            STFD(sp + 32, 0);
            R(0) = gm_u32(sp + 28);
            R(4) = gm_u32(sp + 36);
            R(5) = R(0) & 0xFFF0u;
            if (CMPS(R(31), 0) == 0) {
                R(5) = R(5) + 32;
            } else if (CMPU(R(31), 1) == 0) {
                R(5) = R(5) + 16;
            } else {
                if (CMPU(R(31), 16) != 0) {
                    R(3) = 0;
                    return;
                }
                R(0) = gm_u8(R(28) + BC_PLAYER_FLAGS);
                R(5) = R(5) + 16;
                if (CMPS(R(0) = R(0) & 0x8u, 0) == 0) {
                    R(3) = 0;
                    return;
                }
            }
            LFS(0, R(3));
            R(3) = R(5) & 0xFFFFu;
            FS(0, F(0) + F(30));
            FCTIWZ(0, 0);
            STFD(sp + 32, 0);
            R(0) = gm_u32(sp + 36);
            if (CMPU(R(0) = R(0) & 0xFFFFu, R(3)) < 0) {
                if (CMPU(R(31), 16) != 0) {
                    R(0) = R(3) - 16;
                    LFD(1, D_I2F_BC48);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 20, R(0));
                    LFD(0, sp + 16);
                    FS(0, F(0) - F(1));
                    STFS(R(29), 0);
                } else {
                    R(0) = R(3) - 8;
                    LFD(1, D_I2F_BC48);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 12, R(0));
                    LFD(0, sp + 8);
                    FS(0, F(0) - F(1));
                    STFS(R(29), 0);
                }
                R(0) = R(4) & 0xFFF0u;
                LFD(2, D_I2F_BC48);
                R(0) = 0u - R(0);
                LFS(1, R(29));
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(0));
                R(5) = R(30);
                LFD(0, sp + 8);
                FS(2, F(0) - F(2));
                STFS(R(29) + 4, 2);
                R(3) = gm_u32(R(28) + BC_OWNER_POS);
                LFS(0, R(3) + 8);
                STFS(R(29) + 8, 0);
                R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
                R(3) = gm_u32(D_80429FC0);
                R(4) = gm_u8(R(4) + 4622);
                BL(0x8007171Cu, hle_fn_800CFEA0);
                if (CMPS(R(3), 0) != 0) {
                    if (CMPU(R(31), 16) != 0) {
                        R(0) = 0;
                        gm_set_u8(R(28) + 237, R(0));
                        LFS(0, F_32_BCD0);
                        LFS(1, R(29) + 4);
                        FS(0, F(1) - F(0));
                        STFS(R(29) + 4, 0);
                    } else {
                        R(0) = 1;
                        gm_set_u8(R(28) + 237, R(0));
                        LFS(0, F_16_BC58);
                        LFS(1, R(29) + 4);
                        FS(0, F(1) - F(0));
                        STFS(R(29) + 4, 0);
                    }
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
/* 0x800717A0: checkDokanUp__5dBc_cFP7mVec3_cPi */
static void bc_checkDokanUp(GM_CTX) {
    I2_FN(0x800717A0u); R11_AT(64);
    const gptr sp = gm_frame_sp;
    R(7) = gm_u32(R(3) + BC_SENSOR_HEAD);
    R(0) = 0x43300000u;
    NV_R(29, R(4));
    gm_set_u32(sp + 8, R(0));
    R(6) = gm_u32(R(7) + 8);
    NV_R(28, R(3));
    R(4) = gm_u32(R(7) + 4);
    NV_R(30, R(5));
    gm_set_u32(sp + 16, R(0));
    if (CMPS(R(4), R(6)) >= 0) {
        R(0) = R(6) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        R(0) = R(4) ^ 0x80000000u;
        LFD(3, D_I2F_BC48);
        gm_set_u32(sp + 20, R(0));
        LFD(1, sp + 8);
        LFD(0, sp + 16);
        FS(2, F(1) - F(3));
        LFS(1, F_4096);
        FS(0, F(0) - F(3));
        FS(3, F(2) / F(1));
        FS(31, F(0) / F(1));
    } else {
        R(0) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        R(0) = R(6) ^ 0x80000000u;
        LFD(3, D_I2F_BC48);
        gm_set_u32(sp + 20, R(0));
        LFD(1, sp + 8);
        LFD(0, sp + 16);
        FS(2, F(1) - F(3));
        LFS(1, F_4096);
        FS(0, F(0) - F(3));
        FS(3, F(2) / F(1));
        FS(31, F(0) / F(1));
    }
    FS(1, F(31) - F(3));
    LFS(0, F_31);
    FABS(1, 1);
    FRSP(1, 1);
    if (!F_GT(F(1), F(0))) {
        R(0) = gm_u32(R(7) + 12);
        R(3) = gm_u32(R(3) + BC_OWNER_POS);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        LFS(2, R(3));
        LFD(1, D_I2F_BC48);
        LFD(0, sp + 8);
        FS(4, F(2) + F(3));
        LFS(2, F_4096);
        FS(3, F(0) - F(1));
        LFS(1, R(3) + 4);
        FCTIWZ(4, 4);
        LFS(0, F_1_BC68);
        R(5) = gm_u8(R(28) + BC_LAYER_EC);
        FS(2, F(3) / F(2));
        STFD(sp + 24, 4);
        NV_R(27, gm_u32(sp + 28));
        R(3) = R(27) & 0xFFFFu;
        FS(1, F(1) + F(2));
        FS(0, F(0) + F(1));
        FNEG(0, 0);
        FCTIWZ(0, 0);
        STFD(sp + 32, 0);
        NV_R(26, gm_u32(sp + 36));
        R(4) = R(26) & 0xFFFFu;
        BL(0x800718D4u, hle_fn_80070C40);
        if (CMPS(R(0) = R(3) & 0x10000u, 0) != 0) {
            R(5) = gm_u8(R(28) + BC_LAYER_EC);
            R(3) = R(27) & 0xFFFFu;
            R(4) = R(26) & 0xFFFFu;
            BL(0x800718F4u, hle_fn_80070C60);
            NV_R(31, R(3) & 0xFFu);
            R(3) = R(27) & 0xFFF0u;
            if (CMPU(R(31), 2) == 0) {
                R(3) = R(3) + 32;
            } else if (CMPU(R(31), 3) == 0) {
                R(3) = R(3) + 16;
            } else {
                if (CMPU(R(31), 18) != 0) {
                    R(3) = 0;
                    return;
                }
                R(0) = gm_u8(R(28) + BC_PLAYER_FLAGS);
                R(3) = R(3) + 16;
                if (CMPS(R(0) = R(0) & 0x8u, 0) == 0) {
                    R(3) = 0;
                    return;
                }
            }
            R(4) = gm_u32(R(28) + BC_OWNER_POS);
            R(3) = R(3) & 0xFFFFu;
            LFS(0, R(4));
            FS(0, F(0) + F(31));
            FCTIWZ(0, 0);
            STFD(sp + 32, 0);
            R(0) = gm_u32(sp + 36);
            if (CMPU(R(0) = R(0) & 0xFFFFu, R(3)) < 0) {
                if (CMPU(R(31), 18) != 0) {
                    R(0) = R(3) - 16;
                    LFD(1, D_I2F_BC48);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 12, R(0));
                    LFD(0, sp + 8);
                    FS(0, F(0) - F(1));
                    STFS(R(29), 0);
                } else {
                    R(0) = R(3) - 8;
                    LFD(1, D_I2F_BC48);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 20, R(0));
                    LFD(0, sp + 16);
                    FS(0, F(0) - F(1));
                    STFS(R(29), 0);
                }
                R(0) = R(26) & 0xFFF0u;
                LFD(2, D_I2F_BC48);
                R(0) = 0u - R(0);
                LFS(1, R(29));
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                R(5) = R(30);
                LFD(0, sp + 16);
                FS(2, F(0) - F(2));
                STFS(R(29) + 4, 2);
                R(3) = gm_u32(R(28) + BC_OWNER_POS);
                LFS(0, R(3) + 8);
                STFS(R(29) + 8, 0);
                R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
                R(3) = gm_u32(D_80429FC0);
                R(4) = gm_u8(R(4) + 4622);
                BL(0x800719F8u, hle_fn_800CFEA0);
                if (CMPS(R(3), 0) != 0) {
                    if (CMPU(R(31), 18) != 0) {
                        R(0) = 0;
                        gm_set_u8(R(28) + 237, R(0));
                        LFS(0, F_16_BC58);
                        LFS(1, R(29) + 4);
                        FS(0, F(1) - F(0));
                        STFS(R(29) + 4, 0);
                    } else {
                        R(0) = 1;
                        gm_set_u8(R(28) + 237, R(0));
                    }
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
/* 0x80071A60: checkDokanLR__5dBc_cFP7mVec3_cUcPiff */
static void bc_checkDokanLR(GM_CTX) {
    I2_FN(0x80071A60u); R11_AT(112);
    const gptr sp = gm_frame_sp;
    R(8) = gm_u32(R(3) + BC_SENSOR_WALL);
    R(0) = 0x43300000u;
    NV_R(26, R(4));
    gm_set_u32(sp + 32, R(0));
    R(7) = gm_u32(R(8) + 8);
    NV_R(25, R(3));
    R(4) = gm_u32(R(8) + 4);
    NV_R(27, R(5));
    gm_set_u32(sp + 40, R(0));
    NV_R(28, R(6));
    if (CMPS(R(4), R(7)) >= 0) {
        R(0) = R(7) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        LFD(5, D_I2F_BC48);
        LFD(0, sp + 32);
        LFS(4, F_4096);
        FS(3, F(0) - F(5));
        R(4) = gm_u32(R(3) + BC_OWNER_POS);
        LFS(0, R(4) + 4);
        FS(3, F(3) / F(4));
        FS(0, F(0) + F(3));
        FS(0, F(1) + F(0));
        STFS(sp + 24, 0);
        R(0) = gm_u32(R(8) + 4);
        LFS(0, R(4) + 4);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 44, R(0));
        LFD(1, sp + 40);
        FS(1, F(1) - F(5));
        FS(1, F(1) / F(4));
        FS(0, F(0) + F(1));
        FS(0, F(2) + F(0));
        STFS(sp + 28, 0);
    } else {
        R(0) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        LFD(5, D_I2F_BC48);
        LFD(0, sp + 32);
        LFS(4, F_4096);
        FS(3, F(0) - F(5));
        R(4) = gm_u32(R(3) + BC_OWNER_POS);
        LFS(0, R(4) + 4);
        FS(3, F(3) / F(4));
        FS(0, F(0) + F(3));
        FS(0, F(1) + F(0));
        STFS(sp + 24, 0);
        R(0) = gm_u32(R(8) + 8);
        LFS(0, R(4) + 4);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 44, R(0));
        LFD(1, sp + 40);
        FS(1, F(1) - F(5));
        FS(1, F(1) / F(4));
        FS(0, F(0) + F(1));
        FS(0, F(2) + F(0));
        STFS(sp + 28, 0);
    }
    R(3) = gm_u32(R(3) + BC_OWNER_POS);
    LFS(31, R(3));
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u32(R(8) + 12);
        NV_R(31, 10);
        LFD(3, D_I2F_BC48);
        NV_R(30, 11);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 44, R(0));
        LFS(0, F_4096);
        NV_R(29, 26);
        LFD(2, sp + 40);
        LFS(1, F_1_BC68);
        FS(2, F(2) - F(3));
        FS(0, F(2) / F(0));
        FS(0, F(1) + F(0));
        FS(0, F(1) + F(0));
        FNEG(0, 0);
        FS(31, F(31) + F(0));
    } else {
        R(0) = gm_u32(R(8) + 12);
        NV_R(31, 8);
        LFD(3, D_I2F_BC48);
        NV_R(30, 9);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        LFS(1, F_4096);
        NV_R(29, 24);
        LFD(2, sp + 32);
        LFS(0, F_1_BC68);
        FS(2, F(2) - F(3));
        FS(1, F(2) / F(1));
        FS(0, F(0) + F(1));
        FS(31, F(31) + F(0));
    }
    NV_R(24, sp + 24);
    NV_R(23, sp + 16);
    NV_R(22, sp + 8);
    NV_R(21, 0);
    for (;;) {
        FMR(1, 31);
        LFS(2, R(24));
        R(3) = gm_u8(R(25) + BC_LAYER_EC);
        BL(0x80071C0Cu, hle_getUnitKind__5dBc_cFffUc);
        R(0) = R(3) & 0xFFu;
        gm_set_u32(R(23), R(0));
        FMR(1, 31);
        LFS(2, R(24));
        R(3) = gm_u8(R(25) + BC_LAYER_EC);
        BL(0x80071C24u, hle_getUnitType__5dBc_cFffUc);
        NV_R(21, R(21) + 1);
        gm_set_u32(R(22), R(3));
        NV_R(24, R(24) + 4);
        NV_R(23, R(23) + 4);
        NV_R(22, R(22) + 4);
        if (CMPS(R(21), 2) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(sp + 8);
    if (CMPS(R(0) = R(0) & 0x10000u, 0) != 0) {
        if (CMPU(R(0) = gm_u32(sp + 16), R(29)) != 0) {
            if (CMPU(R(0), R(30)) != 0) {
                R(3) = 0;
                return;
            }
            if (CMPU(R(0) = gm_u32(sp + 20), R(31)) != 0 && CMPU(R(0), R(30)) != 0) {
                R(3) = 0;
                return;
            }
        } else {
            R(0) = gm_u8(R(25) + BC_PLAYER_FLAGS);
            if (CMPS(R(0) = R(0) & 0x8u, 0) == 0) {
                R(3) = 0;
                return;
            }
            if (CMPU(R(0) = gm_u32(sp + 20), R(29)) != 0) {
                R(3) = 0;
                return;
            }
        }
        FCTIWZ(1, 31);
        LFD(3, D_I2F_BC48);
        LFS(0, F_1_BC68);
        R(5) = R(28);
        STFD(sp + 48, 1);
        R(0) = gm_u32(sp + 52);
        R(0) = R(0) & 0xFFF0u;
        R(0) = (uint32_t)(int16_t)R(0);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 36, R(0));
        LFD(1, sp + 32);
        FS(1, F(1) - F(3));
        STFS(R(26), 1);
        LFS(2, sp + 24);
        FNEG(2, 2);
        FCTIWZ(2, 2);
        STFD(sp + 56, 2);
        R(0) = gm_u32(sp + 60);
        R(3) = R(0) & 0xFFF0u;
        R(0) = R(3) + 16;
        R(0) = (uint32_t)(int16_t)R(0);
        R(0) = 0u - R(0);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 44, R(0));
        LFD(2, sp + 40);
        FS(2, F(2) - F(3));
        STFS(R(26) + 4, 2);
        FS(2, F(0) + F(2));
        R(3) = gm_u32(R(25) + BC_OWNER_POS);
        LFS(0, R(3) + 8);
        STFS(R(26) + 8, 0);
        R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
        R(3) = gm_u32(D_80429FC0);
        R(4) = gm_u8(R(4) + 4622);
        BL(0x80071D40u, hle_fn_800CFEA0);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            if (CMPU(R(0) = gm_u32(sp + 16), R(29)) != 0) {
                R(0) = 0;
                gm_set_u8(R(25) + 237, R(0));
                if (CMPS(R(27), 0) == 0) {
                    LFS(1, R(26));
                    LFS(0, F_16_BC58);
                    FS(0, F(1) + F(0));
                    STFS(R(26), 0);
                }
            } else {
                R(0) = 1;
                gm_set_u8(R(25) + 237, R(0));
                LFS(0, F_8_BC44);
                LFS(1, R(26));
                FS(0, F(1) + F(0));
                STFS(R(26), 0);
            }
            R(3) = 1;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x80071DC0: checkVineCollision__5dBc_cFP12sBcPointData */
static void bc_checkVineCollision(GM_CTX) {
    I2_FN(0x80071DC0u); R11_AT(160);
    const gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + BC_OWNER);
    R(5) = 0x43300000u;
    gm_set_u32(sp + 80, R(5));
    NV_R(27, R(3));
    gm_set_u32(sp + 88, R(5));
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(4) + 8);
        if (CMPS(R(5) = gm_u32(R(4) + 4), R(0)) >= 0) {
            R(0) = R(5) ^ 0x80000000u;
            gm_set_u32(sp + 92, R(0));
            LFD(2, D_I2F_BC48);
            LFD(1, sp + 88);
            LFS(0, F_4096);
            FS(1, F(1) - F(2));
            FS(31, F(1) / F(0));
        } else {
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 84, R(0));
            LFD(2, D_I2F_BC48);
            LFD(1, sp + 80);
            LFS(0, F_4096);
            FS(1, F(1) - F(2));
            FS(31, F(1) / F(0));
        }
        R(0) = gm_u32(R(4) + 12);
        R(4) = gm_u32(R(3) + BC_OWNER_POS);
        NV_R(31, 0);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 84, R(0));
        LFS(5, R(4) + 4);
        NV_R(22, sp + 8);
        LFD(1, D_I2F_BC48);
        NV_R(23, D_802EF610);
        LFD(0, sp + 80);
        FS(30, F(5) + F(31));
        LFS(3, R(4));
        NV_R(30, 0);
        FS(2, F(0) - F(1));
        LFS(0, F_4096);
        LFS(1, F_0_BC40);
        LFS(4, F_1_BC68);
        NV_R(28, 0);
        FS(6, F(2) / F(0));
        LFS(0, F_1_8);
        NV_R(24, 2);
        STFS(sp + 12, 30);
        NV_R(25, 1);
        STFS(sp + 16, 1);
        FS(2, F(4) + F(6));
        STFS(sp + 28, 1);
        FS(6, F(3) + F(6));
        FS(4, F(4) + F(5));
        STFS(sp + 36, 30);
        FS(2, F(3) - F(2));
        FS(0, F(0) + F(30));
        STFS(sp + 8, 6);
        STFS(sp + 20, 6);
        STFS(sp + 24, 4);
        STFS(sp + 32, 2);
        STFS(sp + 40, 1);
        STFS(sp + 44, 2);
        STFS(sp + 48, 4);
        STFS(sp + 52, 1);
        STFS(sp + 56, 6);
        STFS(sp + 60, 0);
        STFS(sp + 64, 1);
        STFS(sp + 68, 2);
        STFS(sp + 72, 0);
        STFS(sp + 76, 1);
        gm_set_u32(R(3) + BC_FENCE_TYPE, R(31));
        for (;;) {
            R(3) = gm_u32(R(27) + BC_OWNER);
            LFS(1, R(22));
            LFS(2, R(22) + 4);
            R(3) = gm_u8(R(3) + AC_LAYER);
            BL(0x80071F24u, hle_getUnitType__5dBc_cFffUc);
            R(4) = gm_u32(R(27) + BC_OWNER);
            NV_R(26, R(3));
            LFS(1, R(22));
            LFS(2, R(22) + 4);
            R(3) = gm_u8(R(4) + AC_LAYER);
            BL(0x80071F3Cu, hle_getUnitKind__5dBc_cFffUc);
            R(3) = R(3) & 0xFFu;
            if (CMPS(R(0) = R(26) & 0x400u, 0) != 0) {
                R(0) = gm_u32(R(23));
                NV_R(31, R(31) | R(0));
                if (CMPU(R(3), 1) != 0) {
                    if (CMPU(R(3), 2) >= 0) {
                        gm_set_u32(R(27) + BC_FENCE_TYPE, R(24));
                    }
                } else {
                    gm_set_u32(R(27) + BC_FENCE_TYPE, R(25));
                }
            }
            NV_R(28, R(28) + 1);
            NV_R(23, R(23) + 4);
            NV_R(22, R(22) + 12);
            if (CMPS(R(28), 6) >= 0) break;
            GM_LOOP();
        }
        NV_R(29, gm_u32(PHYSICS_GLOBALLISTHEAD));
        NV_R(28, 0);
        NV_R(26, 0);
        NV_R(25, 2);
        NV_R(24, 0x802F0000u);
        for (;;) {
            if (CMPS(R(29), 0) == 0) break;
            GM_LOOP();
            R(3) = gm_u8(R(27) + BC_AMI_LINE);
            R(0) = gm_u8(R(29) + 221);
            if (CMPS(R(0) = R(3) & R(0), 0) != 0
                && (R(3) = gm_u32(R(27) + BC_LAYER), R(0) = gm_u8(R(29) + 222), CMPU(R(3) = gm_u8(R(3)), R(0)) == 0)
                && CMPS(R(0) = gm_u32(R(29) + 212), 0) == 0
                && (R(3) = gm_u32(R(29) + 204), CMPU(R(0) = R(3) - 8, 1) <= 0)) {
                NV_R(23, D_802EF610);
                NV_R(22, sp + 8);
                NV_R(21, 0);
                for (;;) {
                    R(0) = gm_u32(R(23));
                    if (CMPS(R(0) = R(31) & R(0), 0) == 0
                        && (LFS(1, F_0_BC40),
                            R(3) = R(29),
                            R(4) = R(22),
                            BL(0x80072000u, hle_fn_80080670),
                            CMPS(R(3), 0) != 0)
                        && CMPS(R(0) = gm_u32(R(29)), 0) != 0) {
                        R(0) = gm_u32(R(29) + 204);
                        R(3) = gm_u32(R(23));
                        NV_R(31, R(31) | R(3));
                        if (CMPS(R(0), 8) != 0) {
                            gm_set_u32(R(27) + BC_FENCE_TYPE, R(26));
                        } else {
                            gm_set_u32(R(27) + BC_FENCE_TYPE, R(25));
                        }
                        NV_R(30, 1);
                        NV_R(28, R(29));
                    }
                    NV_R(21, R(21) + 1);
                    NV_R(22, R(22) + 12);
                    NV_R(23, R(23) + 4);
                    if (CMPS(R(21), 6) >= 0) break;
                    GM_LOOP();
                }
            }
            if (CMPU(R(0) = R(31) & 0x3Fu, 63) == 0) break;
            NV_R(29, gm_u32(R(29) + 4));
        }
        R(0) = gm_u8(R(27) + BC_PLAYER_FLAGS);
        if (CMPS(R(0) = R(0) & 0x1u, 0) != 0 && CMPS(R(31), 0) != 0) {
            if (CMPS(R(0) = R(31) & 0x3u, 0) == 0) {
                if (CMPS(R(30), 0) != 0) {
                    R(3) = gm_u32(R(27) + BC_OWNER_POS);
                    LFS(0, R(27) + 212);
                    LFS(1, R(3) + 4);
                    if (F_GT(F(1), F(0))) {
                        STFS(R(3) + 4, 0);
                    }
                } else {
                    FCTIWZ(0, 30);
                    LFD(1, D_I2F_BC48);
                    R(3) = gm_u32(R(27) + BC_OWNER_POS);
                    STFD(sp + 96, 0);
                    R(0) = gm_u32(sp + 100);
                    R(0) = R(0) & 0xFFF0u;
                    R(0) = (uint32_t)(int16_t)R(0);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 92, R(0));
                    LFD(0, sp + 88);
                    FS(0, F(0) - F(1));
                    FS(0, F(0) - F(31));
                    FCTIWZ(0, 0);
                    STFD(sp + 104, 0);
                    R(0) = gm_u32(sp + 108);
                    R(0) = (uint32_t)(int16_t)R(0);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 84, R(0));
                    LFD(0, sp + 80);
                    FS(0, F(0) - F(1));
                    STFS(R(3) + 4, 0);
                }
            }
            if (CMPS(R(28), 0) != 0
                && (R(3) = gm_u32(R(27) + BC_OWNER), CMPU(R(0) = gm_u8(R(3) + AC_KIND), 1) == 0)) {
                R(3) = R(28);
                R(4) = R(27);
                BL(0x80072120u, hle_fn_800803F0);
                R(3) = gm_u32(R(27) + BC_OWNER_POS);
                LFS(0, R(28) + 88);
                LFS(1, R(3));
                FS(0, F(1) - F(0));
                STFS(R(27) + BC_34, 0);
                LFS(1, R(3) + 4);
                LFS(0, R(28) + 92);
                FS(0, F(1) - F(0));
                STFS(R(27) + BC_34_Y, 0);
            }
        }
        R(4) = gm_u32(R(27) + BC_OWNER_POS);
        R(3) = R(31);
        LFS(0, R(4) + 4);
        STFS(R(27) + 212, 0);
        gm_set_u32(R(27) + BC_FENCE_COLLISION, R(28));
    } else {
        R(3) = 0;
    }
}
/* 0x80072180: checkPoleCollision__5dBc_cFP12sBcPointData */
static void bc_checkPoleCollision(GM_CTX) {
    I2_FN(0x80072180u);
    const gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, R(3));
    R(5) = gm_u32(R(4) + 8);
    R(6) = gm_u32(R(4) + 4);
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 24, R(0));
    if (CMPS(R(6), R(5)) >= 0) {
        R(0) = R(6) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        LFD(2, D_I2F_BC48);
        LFD(0, sp + 24);
        LFS(1, F_4096);
        FS(2, F(0) - F(2));
        R(3) = gm_u32(R(3) + BC_OWNER_POS);
        LFS(0, R(3) + 4);
        FS(1, F(2) / F(1));
        FS(31, F(0) + F(1));
    } else {
        R(0) = R(5) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        LFD(2, D_I2F_BC48);
        LFD(0, sp + 16);
        LFS(1, F_4096);
        FS(2, F(0) - F(2));
        R(3) = gm_u32(R(3) + BC_OWNER_POS);
        LFS(0, R(3) + 4);
        FS(1, F(2) / F(1));
        FS(31, F(0) + F(1));
    }
    R(0) = gm_u32(R(4) + 12);
    LFD(5, D_I2F_BC48);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    LFS(3, F_4096);
    LFD(0, sp + 24);
    gm_set_u32(sp + 20, R(0));
    FS(1, F(0) - F(5));
    LFS(0, F_1_BC68);
    LFD(4, sp + 16);
    LFS(2, R(3));
    FS(1, F(1) / F(3));
    FS(0, F(0) + F(1));
    FS(4, F(4) - F(5));
    FS(0, F(2) - F(0));
    FS(1, F(4) / F(3));
    STFS(sp + 8, 0);
    FS(30, F(2) + F(1));
    for (;;) {
        FMR(2, 31);
        LFS(1, sp + 8);
        R(3) = gm_u8(R(31) + BC_LAYER_EC);
        BL(0x8007226Cu, hle_getUnitKind__5dBc_cFffUc);
        if (CMPU(R(0) = (R(3) >> 16) & 0xFFu, 9) != 0) break;
        FMR(1, 30);
        R(3) = sp + 8;
        BL(0x8007228Cu, hle_fn_8006D120);   /* bc_addClamp8 */
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
        GM_LOOP();
    }
    R(3) = 0;
}
/* 0x800722C0: (by use) on a dBc_c: calls fn_80080E40, fn_80080900, fn_80080670; reads PHYSICS_GLOBALLISTHEAD */
static void bc_722C0(GM_CTX) {
    I2_FN(0x800722C0u); R11_AT(64);
    const gptr sp = gm_frame_sp;
    LFS(0, R(4) + 8);
    NV_R(26, R(3));
    LFS(1, R(4) + 4);
    NV_R(27, R(4));
    LFS(2, R(4));
    NV_R(31, 0);
    STFS(sp + 24, 2);
    NV_R(29, 0);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    R(3) = gm_u32(R(3) + BC_SENSOR_WALL);
    LFS(1, R(4));
    LFS(0, R(4) + 12);
    NV_R(30, gm_u32(R(3)));
    if (F_GT(F(1), F(0))) {
        NV_R(29, 1);
    }
    NV_R(28, gm_u32(PHYSICS_GLOBALLISTHEAD));
    for (;;) {
        if (CMPS(R(28), 0) == 0) break;
        GM_LOOP();
        R(3) = 1;
        if (CMPS(R(29), 0) != 0) {
            LFS(1, R(28) + 160);
            LFS(0, R(27));
            LFS(2, R(28) + 164);
            cr_fcmp(ctx, 0, F(1), F(0));
            STFS(sp + 8, 1);
            STFS(sp + 12, 2);
            R(0) = ctx->cr;
            if (CMPS(R(0) = (R(0) >> 30) & 0x1u, 0) != 0) {
                R(3) = 0;
            }
        } else {
            LFS(1, R(28) + 160);
            LFS(0, R(27));
            LFS(2, R(28) + 164);
            cr_fcmp(ctx, 0, F(1), F(0));
            STFS(sp + 16, 1);
            STFS(sp + 20, 2);
            R(0) = ctx->cr;
            if (CMPS(R(0) = R(0) >> 31, 0) != 0) {
                R(3) = 0;
            }
        }
        if (CMPS(R(3), 0) != 0
            && (R(3) = R(28),
                R(4) = R(26),
                R(5) = R(30),
                R(6) = 0,
                BL(0x8007239Cu, hle_fn_80080E40),
                CMPS(R(3), 0) != 0)
            && CMPS(R(0) = gm_u32(R(28) + 212), 0) == 0
            && (R(3) = gm_u32(R(28) + 204), CMPU(R(0) = R(3) - 5, 4) > 0)) {
            R(3) = R(28);
            R(4) = R(27);
            R(5) = 0;
            R(6) = 1;
            BL(0x800723D4u, hle_fn_80080900);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, F_0_BC40);
                R(3) = R(28);
                R(4) = sp + 24;
                BL(0x800723ECu, hle_fn_80080670);
                if (CMPS(R(3), 0) != 0) {
                    LFS(2, R(27));
                    LFS(1, R(27) + 4);
                    LFS(0, R(27) + 8);
                    STFS(R(27) + 12, 2);
                    STFS(R(27) + 16, 1);
                    STFS(R(27) + 20, 0);
                }
                NV_R(31, 1);
            }
        }
        NV_R(28, gm_u32(R(28) + 4));
    }
    R(0) = 0u - R(31);
    R(0) = R(0) | R(31);
    R(3) = R(0) >> 31;
}
/* 0x80072440: checkWallPlayer__5dBc_cFPC7mVec3_cPC7mVec3_cPf */
static void bc_checkWallPlayer(GM_CTX) {
    I2_FN(0x80072440u); R11_AT(112);
    const gptr sp = gm_frame_sp;
    LFS(31, F_0_BC40);
    NV_R(26, R(6));
    LFS(1, R(4) + 4);
    NV_R(25, R(3));
    LFS(0, R(4));
    R(4) = sp + 40;
    LFS(3, R(5) + 4);
    NV_R(31, 0);
    LFS(2, R(5));
    STFS(sp + 24, 0);
    STFS(sp + 28, 1);
    R(9) = gm_u32(sp + 24);
    STFS(sp + 32, 31);
    R(8) = gm_u32(sp + 28);
    STFS(sp + 12, 2);
    R(7) = gm_u32(sp + 32);
    STFS(sp + 16, 3);
    R(6) = gm_u32(sp + 12);
    STFS(sp + 20, 31);
    R(5) = gm_u32(sp + 16);
    R(0) = gm_u32(sp + 20);
    gm_set_u32(sp + 40, R(9));
    gm_set_u32(sp + 44, R(8));
    gm_set_u32(sp + 48, R(7));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(5));
    gm_set_u32(sp + 60, R(0));
    BL(0x800724E4u, hle_fn_800722C0);
    if (CMPS(R(3), 0) != 0) {
        LFS(3, sp + 52);
        NV_R(31, 1);
        LFS(0, sp + 24);
        R(0) = 0;
        LFS(2, sp + 56);
        LFS(1, sp + 60);
        STFS(sp + 12, 3);
        LFS(31, sp + 52);
        STFS(sp + 16, 2);
        STFS(sp + 20, 1);
        if (F_EQ(F(0), F(3)) && (LFS(0, sp + 28), F_EQ(F(0), F(2))) && (LFS(0, sp + 32), F_EQ(F(0), F(1)))) {
            R(0) = 1;
        }
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(26), 0) != 0) {
                STFS(R(26), 31);
            }
            R(3) = 1;
            return;
        }
    }
    LFS(0, sp + 24);
    LFS(30, sp + 28);
    LFS(1, sp + 16);
    LFS(29, sp + 12);
    STFS(sp + 8, 0);
    FS(1, F(1) - F(30));
    FS(0, F(29) - F(0));
    R(3) = gm_u32(DBG_C_M_BG_P);
    FS(0, F(1) / F(0));
    FABS(0, 0);
    FRSP(28, 0);
    BL(0x80072584u, hle_fn_800789A0);
    R(3) = gm_u32(DBG_C_M_BG_P);
    FCTIWZ(0, 1);
    R(3) = R(3) + 0x90000u;
    STFD(sp + 64, 0);
    LFS(0, R(3) - 400);
    NV_R(28, gm_u32(sp + 68));
    FCTIWZ(0, 0);
    NV_R(30, R(28));
    STFD(sp + 72, 0);
    NV_R(27, gm_u32(sp + 76));
    NV_R(29, R(27));
    for (;;) {
        LFS(0, sp + 8);
        if (F_EQ(F(0), F(29))) break;
        GM_LOOP();
        FMR(1, 29);
        LFS(2, F_1_BC68);
        R(3) = sp + 8;
        BL(0x800725C4u, fn_8015F470);
        LFS(0, sp + 8);
        R(3) = (uint32_t)(int16_t)R(28);
        FCTIWZ(0, 0);
        STFD(sp + 72, 0);
        R(0) = gm_u32(sp + 76);
        R(0) = (uint32_t)(int16_t)R(0);
        SRAWI(0, 0, 3);
        if (CMPS(R(3), R(0)) == 0) {
            FCTIWZ(0, 30);
            R(3) = (uint32_t)(int16_t)R(27);
            STFD(sp + 72, 0);
            R(0) = gm_u32(sp + 76);
            R(0) = (uint32_t)(int16_t)R(0);
            SRAWI(0, 0, 3);
            if (CMPS(R(3), R(0)) == 0) {
                FS(30, F(30) + F(28));
                continue;
            }
        }
        LFS(1, sp + 8);
        FCTIWZ(0, 30);
        FMR(2, 30);
        R(3) = gm_u8(R(25) + BC_LAYER_EC);
        FCTIWZ(3, 1);
        STFD(sp + 64, 0);
        STFD(sp + 72, 3);
        R(0) = gm_u32(sp + 68);
        R(4) = gm_u32(sp + 76);
        R(0) = (uint32_t)(int16_t)R(0);
        R(4) = (uint32_t)(int16_t)R(4);
        SRAWI(28, 4, 3);
        SRAWI(27, 0, 3);
        BL(0x80072640u, hle_fn_80070A40);
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(26), 0) != 0) {
                LFS(0, sp + 8);
                STFS(R(26), 0);
            }
            R(3) = 1;
            return;
        }
        if (CMPS(R(3), 2) == 0) {
            LFS(0, sp + 8);
            R(3) = (uint32_t)(int16_t)R(30);
            FCTIWZ(0, 0);
            STFD(sp + 72, 0);
            R(0) = gm_u32(sp + 76);
            R(0) = (uint32_t)(int16_t)R(0);
            SRAWI(0, 0, 4);
            if (CMPS(R(3), R(0)) == 0) {
                FCTIWZ(0, 30);
                R(3) = (uint32_t)(int16_t)R(29);
                STFD(sp + 72, 0);
                R(0) = gm_u32(sp + 76);
                R(0) = (uint32_t)(int16_t)R(0);
                SRAWI(0, 0, 4);
                if (CMPS(R(3), R(0)) == 0) {
                    FS(30, F(30) + F(28));
                    continue;
                }
            }
            LFS(1, sp + 8);
            FCTIWZ(0, 30);
            FMR(2, 30);
            R(3) = gm_u8(R(25) + BC_LAYER_EC);
            FCTIWZ(3, 1);
            STFD(sp + 64, 0);
            STFD(sp + 72, 3);
            R(0) = gm_u32(sp + 68);
            R(4) = gm_u32(sp + 76);
            R(0) = (uint32_t)(int16_t)R(0);
            R(4) = (uint32_t)(int16_t)R(4);
            SRAWI(30, 4, 4);
            SRAWI(29, 0, 4);
            BL(0x800726E8u, hle_getUnitType__5dBc_cFffUc);
            FMR(2, 30);
            NV_R(24, R(3));
            LFS(1, sp + 8);
            R(3) = gm_u8(R(25) + BC_LAYER_EC);
            BL(0x800726FCu, hle_getUnitKind__5dBc_cFffUc);
            if (CMPS(R(0) = R(24) & 0x819u, 0) != 0) {
                if (CMPS(R(26), 0) != 0) {
                    LFS(0, sp + 8);
                    STFS(R(26), 0);
                }
                R(3) = 1;
                return;
            }
        }
        FS(30, F(30) + F(28));
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        if (CMPS(R(26), 0) != 0) {
            STFS(R(26), 31);
        }
        R(3) = 1;
    }
}
/* 0x80072790: (by use) on a dBc_c: calls fn_80080E40, fn_80080900, fn_80080670; reads PHYSICS_GLOBALLISTHEAD */
static void bc_72790(GM_CTX) {
    I2_FN(0x80072790u); R11_AT(64);
    const gptr sp = gm_frame_sp;
    LFS(0, R(4) + 8);
    NV_R(27, R(3));
    LFS(1, R(4) + 4);
    NV_R(28, R(4));
    LFS(2, R(4));
    NV_R(31, 0);
    STFS(sp + 16, 2);
    NV_R(29, gm_u32(PHYSICS_GLOBALLISTHEAD));
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    R(3) = gm_u32(R(3) + BC_SENSOR_HEAD);
    NV_R(30, gm_u32(R(3)));
    for (;;) {
        if (CMPS(R(29), 0) == 0) break;
        GM_LOOP();
        LFS(2, R(29) + 164);
        LFS(0, R(28) + 4);
        LFS(1, R(29) + 160);
        cr_fcmp(ctx, 0, F(2), F(0));
        STFS(sp + 8, 1);
        STFS(sp + 12, 2);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        if (CMPS(R(0) = (R(0) >> 29) & 0x1u, 0) != 0
            && (R(3) = R(29),
                R(4) = R(27),
                R(5) = R(30),
                R(6) = 0,
                BL(0x80072814u, hle_fn_80080E40),
                CMPS(R(3), 0) != 0)
            && CMPS(R(0) = gm_u32(R(29) + 212), 0) == 0
            && (R(3) = gm_u32(R(29) + 204), CMPU(R(0) = R(3) - 5, 4) > 0)) {
            R(3) = R(29);
            R(4) = R(28);
            R(5) = 0;
            R(6) = 1;
            BL(0x8007284Cu, hle_fn_80080900);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, F_0_BC40);
                R(3) = R(29);
                R(4) = sp + 16;
                BL(0x80072864u, hle_fn_80080670);
                if (CMPS(R(3), 0) != 0) {
                    LFS(2, R(28));
                    LFS(1, R(28) + 4);
                    LFS(0, R(28) + 8);
                    STFS(R(28) + 12, 2);
                    STFS(R(28) + 16, 1);
                    STFS(R(28) + 20, 0);
                }
                NV_R(31, 1);
            }
        }
        NV_R(29, gm_u32(R(29) + 4));
    }
    R(0) = 0u - R(31);
    R(0) = R(0) | R(31);
    R(3) = R(0) >> 31;
}
/* 0x800728C0: checkRoofPlayer__5dBc_cFPC7mVec3_cPf */
static void bc_checkRoofPlayer(GM_CTX) {
    I2_FN(0x800728C0u); R11_AT(128);
    const gptr sp = gm_frame_sp;
    LFS(2, R(4) + 4);
    R(10) = 0x43300000u;
    LFS(0, F_256);
    NV_R(30, R(5));
    LFS(29, F_0_BC40);
    NV_R(28, R(3));
    LFS(1, R(4));
    FS(0, F(0) + F(2));
    STFS(sp + 20, 1);
    NV_R(29, R(4));
    R(4) = sp + 32;
    NV_R(31, 0);
    STFS(sp + 24, 2);
    R(9) = gm_u32(sp + 20);
    STFS(sp + 28, 29);
    R(8) = gm_u32(sp + 24);
    STFS(sp + 8, 1);
    R(7) = gm_u32(sp + 28);
    STFS(sp + 12, 0);
    R(6) = gm_u32(sp + 8);
    STFS(sp + 16, 29);
    R(5) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 64, R(10));
    gm_set_u32(sp + 32, R(9));
    gm_set_u32(sp + 36, R(8));
    gm_set_u32(sp + 40, R(7));
    gm_set_u32(sp + 44, R(6));
    gm_set_u32(sp + 48, R(5));
    gm_set_u32(sp + 52, R(0));
    BL(0x80072984u, hle_fn_80072790);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, sp + 44);
        NV_R(31, 1);
        LFS(1, sp + 48);
        LFS(0, sp + 52);
        STFS(sp + 8, 2);
        LFS(29, sp + 48);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
    }
    LFS(28, R(29));
    LFS(27, R(29) + 4);
    LFS(26, sp + 12);
    LFD(30, D_I2F_BC48);
    LFS(31, F_8_BC44);
    for (;;) {
        if (!F_GE(F(26), F(27))) break;
        GM_LOOP();
        FMR(1, 28);
        R(3) = gm_u8(R(28) + BC_LAYER_EC);
        FMR(2, 27);
        BL(0x800729D4u, hle_getUnitType__5dBc_cFffUc);
        FMR(1, 28);
        NV_R(27, R(3));
        FMR(2, 27);
        R(3) = gm_u8(R(28) + BC_LAYER_EC);
        BL(0x800729E8u, hle_getUnitKind__5dBc_cFffUc);
        FNEG(0, 27);
        R(0) = R(27) & 0x40u;
        CR0(ctx, R(0));
        FCTIWZ(0, 0);
        STFD(sp + 72, 0);
        R(0) = gm_u32(sp + 76);
        NV_R(26, R(0) & 0xFFF0u);
        if (!CR_BIT(ctx, 2)) {
            LFS(5, F_4096);
            LFS(0, R(29) + 4);
            R(0) = (R(3) << 3) & 0x7F8u;
            R(4) = D_802EF488;
            LFD(4, D_I2F_BC48);
            FS(3, F(5) * F(0));
            LFS(0, R(4) + R(0));
            R(3) = R(4) + R(0);
            LFD(1, D_U2F);
            FS(2, F(5) * F(0));
            LFS(0, R(3) + 4);
            FCTIWZ(3, 3);
            NV_R(31, 1);
            FCTIWZ(2, 2);
            STFD(sp + 72, 3);
            R(0) = gm_u32(sp + 76);
            STFD(sp + 80, 2);
            R(0) = R(0) & 0xFFFFu;
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 68, R(0));
            R(0) = gm_u32(sp + 84);
            LFD(2, sp + 64);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 60, R(0));
            FS(2, F(2) - F(4));
            LFD(3, sp + 56);
            FS(3, F(3) - F(4));
            gm_set_u32(sp + 60, R(26));
            FS(2, F(2) * F(0));
            LFD(0, sp + 56);
            FS(2, F(3) + F(2));
            FS(1, F(0) - F(1));
            FCTIWZ(0, 2);
            STFD(sp + 88, 0);
            R(0) = gm_u32(sp + 92);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 68, R(0));
            LFD(0, sp + 64);
            FS(0, F(0) - F(4));
            FS(0, F(0) / F(5));
            FS(0, F(1) + F(0));
            FNEG(29, 0);
            break;
        }
        if (CMPS(R(0) = R(27) & 0x4899u, 0) != 0) {
            FMR(1, 28);
            R(3) = gm_u8(R(28) + BC_LAYER_EC);
            FMR(2, 27);
            BL(0x80072ACCu, hle_fn_80070A40);
            if (CMPS(R(3), 0) == 0) {
                FNEG(0, 27);
                NV_R(31, 1);
                FCTIWZ(0, 0);
                STFD(sp + 88, 0);
                R(0) = gm_u32(sp + 92);
                R(3) = R(0) & 0xFFF8u;
                R(0) = R(3) + 8;
                R(0) = 0u - R(0);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 60, R(0));
                LFD(0, sp + 56);
                FS(29, F(0) - F(30));
            } else if (CMPS(R(3), 2) == 0) {
                R(0) = R(26) + 16;
                NV_R(31, 1);
                R(0) = 0u - R(0);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 68, R(0));
                LFD(0, sp + 64);
                FS(29, F(0) - F(30));
            }
            if (CMPS(R(31), 1) == 0) break;
        }
        FS(27, F(27) + F(31));
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        LFS(0, sp + 24);
        if (F_LT(F(29), F(0))) {
            FMR(29, 0);
        }
        if (CMPS(R(30), 0) != 0) {
            STFS(R(30), 29);
        }
        R(3) = 1;
    }
}
/* 0x80072BC0: checkFootEnm__5dBc_cFv */
static void bc_checkFootEnm(GM_CTX) {
    I2_FN(0x80072BC0u);
    const gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + BC_SENSOR_FOOT), 0) != 0) {
        NV_R(31, gm_u32(R(3) + BC_FLAGS));
        BL(0x80072BF8u, hle_checkFoot__5dBc_cFv);
        R(0) = gm_u32(R(29) + BC_RC);
        NV_R(30, R(3));
        if (CMPS(R(0), 0) != 0
            && (R(3) = R(0),
                R(4) = R(30),
                R(5) = 0,
                R(6) = 0,
                BL(0x80072C1Cu, check__5dRc_cFUlUlUl_800D9940),
                CMPS(R(3), 0) != 0)) {
            R(0) = gm_u32(R(29) + BC_FLAGS);
            R(3) = R(29);
            NV_R(30, R(30) | 0x8000u);
            R(0) = R(0) | 0x8000u;
            gm_set_u32(R(29) + BC_FLAGS, R(0));
            BL(0x80072C3Cu, hle_getFootAttr__5dBc_cFv);
            if (CMPU(R(0) = R(3) & 0xFFFFu, 12) == 0
                && CMPS(R(0) = R(31) & 0x8000u, 0) == 0
                && CMPS(R(4) = gm_u32(R(29) + BC_OWNER), 0) != 0) {
                LFS(1, R(4) + AC_POS_Y);
                LFS(2, R(4) + AC_POS);
                R(3) = STR_WM_EN_SPSMOKE;
                LFS(0, F_5500);
                R(5) = sp + 8;
                STFS(sp + 8, 2);
                R(4) = 0;
                R(6) = 0;
                R(7) = 0;
                STFS(sp + 12, 1);
                STFS(sp + 16, 0);
                BL(0x80072C90u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            }
        }
        R(3) = R(30);
    } else {
        R(3) = 0;
    }
}
/* 0x80072CB0: checkWallEnm__5dBc_cFPf */
static void bc_checkWallEnm(GM_CTX) {
    I2_FN(0x80072CB0u);
    NV_R(31, R(3));
    if (CMPS(R(0) = gm_u32(R(3) + BC_SENSOR_WALL), 0) != 0) {
        BL(0x80072CDCu, hle_checkWall__5dBc_cFPf);
        R(4) = gm_u32(R(31) + BC_OWNER_POS);
        LFS(0, R(4));
        STFS(R(31) + BC_4C, 0);
    } else {
        R(3) = 0;
    }
}
/* 0x80072D00: (by use): a leaf */
static void bc_72D00(GM_CTX) {
    GM_FN(0x80072D00u); GM_NV_KEEP;                /* (a frame without a saved LR) */
    R(4) = D_8030F288;
    R(5) = R(3) * 12;
    R(0) = D_8030F288 + 220;
    R(3) = D_8030F288 + 256;
    R(7) = R(0) + R(5);
    R(0) = D_8030F288 + 292;
    NV_R(29, D_80355F08);
    R(4) = R(3) + R(5);
    R(10) = gm_u32(R(3) + R(5));
    R(6) = R(0) + R(5);
    R(5) = gm_u32(R(5) + R(0));
    R(12) = D_80355F08;
    NV_R(30, gm_u32(R(7)));
    R(8) = D_80355F08 + 12;
    NV_R(31, gm_u32(R(7) + 4));
    R(3) = D_80355F08 + 24;
    R(11) = gm_u32(R(7) + 8);
    R(9) = gm_u32(R(4) + 4);
    R(7) = gm_u32(R(4) + 8);
    R(4) = gm_u32(R(6) + 4);
    R(0) = gm_u32(R(6) + 8);
    gm_set_u32(D_80355F08, R(30));
    gm_set_u32(D_80355F08 + 4, R(31));
    gm_set_u32(D_80355F08 + 8, R(11));
    gm_set_u32(D_80355F08 + 12, R(10));
    gm_set_u32(D_80355F08 + 16, R(9));
    gm_set_u32(D_80355F08 + 20, R(7));
    gm_set_u32(D_80355F08 + 24, R(5));
    gm_set_u32(D_80355F08 + 28, R(4));
    gm_set_u32(D_80355F08 + 32, R(0));
}
/* 0x80072DB0: (by use) on a dBc_c: a leaf */
static void bc_72DB0(GM_CTX) {
    GM_FN(0x80072DB0u); GM_NV_KEEP;                /* (a frame without a saved LR) */
    const gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(3) = gm_u32(R(3) + BC_SENSOR_FOOT);
    gm_set_u32(sp + 8, R(0));
    gm_set_u32(sp + 16, R(0));
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(3));
        if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
            R(0) = gm_u32(R(3) + 4);
            LFD(2, D_I2F_BC48);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(0));
            LFS(1, F_4096);
            LFD(0, sp + 8);
            FS(0, F(0) - F(2));
            FS(0, F(0) / F(1));
            STFS(R(4), 0);
            R(0) = gm_u32(R(3) + 4);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            LFD(0, sp + 16);
            FS(0, F(0) - F(2));
            FS(0, F(0) / F(1));
            STFS(R(4) + 4, 0);
            R(0) = gm_u32(R(3) + 8);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(0));
            LFD(0, sp + 8);
            FS(0, F(0) - F(2));
            FS(0, F(0) / F(1));
            STFS(R(4) + 8, 0);
        } else if (CMPS(R(0), 1) == 0) {
            R(5) = gm_u32(R(3) + 8);
            if (CMPS(R(0) = gm_u32(R(3) + 4), R(5)) >= 0) {
                R(0) = R(5) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                LFD(2, D_I2F_BC48);
                LFD(0, sp + 16);
                LFS(1, F_4096);
                FS(0, F(0) - F(2));
                FS(0, F(0) / F(1));
                STFS(R(4), 0);
                R(0) = gm_u32(R(3) + 4);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(0));
                LFD(0, sp + 8);
                FS(0, F(0) - F(2));
                FS(0, F(0) / F(1));
                STFS(R(4) + 4, 0);
            } else {
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                LFD(2, D_I2F_BC48);
                LFD(0, sp + 16);
                LFS(1, F_4096);
                FS(0, F(0) - F(2));
                FS(0, F(0) / F(1));
                STFS(R(4), 0);
                R(0) = gm_u32(R(3) + 8);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(0));
                LFD(0, sp + 8);
                FS(0, F(0) - F(2));
                FS(0, F(0) / F(1));
                STFS(R(4) + 4, 0);
            }
            R(0) = gm_u32(R(3) + 12);
            LFD(2, D_I2F_BC48);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            LFS(0, F_4096);
            LFD(1, sp + 16);
            FS(1, F(1) - F(2));
            FS(0, F(1) / F(0));
            STFS(R(4) + 8, 0);
        }
        R(3) = 1;
    }
}
/* 0x80072F10: (by use) on a dBc_c: a leaf */
static void bc_72F10(GM_CTX) {
    GM_FN(0x80072F10u); GM_NV_KEEP;                /* (a frame without a saved LR) */
    const gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(3) = gm_u32(R(3) + BC_SENSOR_HEAD);
    gm_set_u32(sp + 8, R(0));
    gm_set_u32(sp + 16, R(0));
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(3));
        if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
            R(0) = gm_u32(R(3) + 4);
            LFD(2, D_I2F_BC48);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(0));
            LFS(1, F_4096);
            LFD(0, sp + 8);
            FS(0, F(0) - F(2));
            FS(0, F(0) / F(1));
            STFS(R(4), 0);
            R(0) = gm_u32(R(3) + 4);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            LFD(0, sp + 16);
            FS(0, F(0) - F(2));
            FS(0, F(0) / F(1));
            STFS(R(4) + 4, 0);
            R(0) = gm_u32(R(3) + 8);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(0));
            LFD(0, sp + 8);
            FS(0, F(0) - F(2));
            FS(0, F(0) / F(1));
            STFS(R(4) + 8, 0);
        } else if (CMPS(R(0), 1) == 0) {
            R(5) = gm_u32(R(3) + 8);
            if (CMPS(R(0) = gm_u32(R(3) + 4), R(5)) >= 0) {
                R(0) = R(5) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                LFD(2, D_I2F_BC48);
                LFD(0, sp + 16);
                LFS(1, F_4096);
                FS(0, F(0) - F(2));
                FS(0, F(0) / F(1));
                STFS(R(4), 0);
                R(0) = gm_u32(R(3) + 4);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(0));
                LFD(0, sp + 8);
                FS(0, F(0) - F(2));
                FS(0, F(0) / F(1));
                STFS(R(4) + 4, 0);
            } else {
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                LFD(2, D_I2F_BC48);
                LFD(0, sp + 16);
                LFS(1, F_4096);
                FS(0, F(0) - F(2));
                FS(0, F(0) / F(1));
                STFS(R(4), 0);
                R(0) = gm_u32(R(3) + 8);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(0));
                LFD(0, sp + 8);
                FS(0, F(0) - F(2));
                FS(0, F(0) / F(1));
                STFS(R(4) + 4, 0);
            }
            R(0) = gm_u32(R(3) + 12);
            LFD(2, D_I2F_BC48);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            LFS(0, F_4096);
            LFD(1, sp + 16);
            FS(1, F(1) - F(2));
            FS(0, F(1) / F(0));
            STFS(R(4) + 8, 0);
        }
        R(3) = 1;
    }
}
/* 0x80073070: (by use) on a dBc_c: a leaf */
static void bc_73070(GM_CTX) {
    GM_FN(0x80073070u); GM_NV_KEEP;                /* (a frame without a saved LR) */
    const gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(3) = gm_u32(R(3) + BC_SENSOR_WALL);
    gm_set_u32(sp + 8, R(0));
    gm_set_u32(sp + 16, R(0));
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(3));
        if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
            R(0) = gm_u32(R(3) + 4);
            LFD(2, D_I2F_BC48);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(0));
            LFS(1, F_4096);
            LFD(0, sp + 8);
            FS(0, F(0) - F(2));
            FS(0, F(0) / F(1));
            STFS(R(4), 0);
            R(0) = gm_u32(R(3) + 8);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            LFD(0, sp + 16);
            FS(0, F(0) - F(2));
            FS(0, F(0) / F(1));
            STFS(R(4) + 4, 0);
            R(0) = gm_u32(R(3) + 8);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(0));
            LFD(0, sp + 8);
            FS(0, F(0) - F(2));
            FS(0, F(0) / F(1));
            STFS(R(4) + 8, 0);
        } else if (CMPS(R(0), 1) == 0) {
            R(0) = gm_u32(R(3) + 12);
            LFD(2, D_I2F_BC48);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            LFS(1, F_4096);
            LFD(0, sp + 16);
            FS(0, F(0) - F(2));
            FS(0, F(0) / F(1));
            STFS(R(4), 0);
            R(6) = gm_u32(R(3) + 8);
            if (CMPS(R(0) = gm_u32(R(3) + 4), R(6)) >= 0) {
                R(0) = R(6) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(0));
                LFD(0, sp + 8);
                FS(0, F(0) - F(2));
                FS(0, F(0) / F(1));
                STFS(R(4) + 4, 0);
                R(0) = gm_u32(R(3) + 4);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                LFD(0, sp + 16);
                FS(0, F(0) - F(2));
                FS(0, F(0) / F(1));
                STFS(R(4) + 8, 0);
            } else {
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(0));
                LFD(0, sp + 8);
                FS(0, F(0) - F(2));
                FS(0, F(0) / F(1));
                STFS(R(4) + 4, 0);
                R(0) = gm_u32(R(3) + 8);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                LFD(0, sp + 16);
                FS(0, F(0) - F(2));
                FS(0, F(0) / F(1));
                STFS(R(4) + 8, 0);
            }
        }
        if (CMPS(R(5), 0) != 0) {
            LFS(1, R(4));
            LFS(0, F_1_BC68);
            FNEG(1, 1);
            FS(0, F(1) - F(0));
            STFS(R(4), 0);
        }
        R(3) = 1;
    }
}
/* 0x800731E0: setRideOnObjBg__5dBc_cFP9dBg_ctr_cRC7mVec3_c */
static void bc_setRideOnObjBg(GM_CTX) {
    gm_set_u32(R(3) + BC_CTR_HEAD, R(4));
    LFS(2, R(5));
    LFS(0, R(4) + 88);
    LFS(1, R(5) + 4);
    FS(0, F(2) - F(0));
    STFS(R(3) + BC_34, 0);
    LFS(0, R(4) + 92);
    FS(0, F(1) - F(0));
    STFS(R(3) + BC_34_Y, 0);
}
/* 0x80073210: (by use) the foot against the collision objects (also one screen loop away) */
static void bc_checkFootObj(GM_CTX) {
    I2_FN(0x80073210u);
    LFS(1, F_0_BC40);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80073234u, hle_fn_80073670);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(DBG_C_M_BG_P);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = R(5) + 0x90000u;
        LFS(1, R(5) - 352);
        BL(0x80073254u, hle_fn_80073670);
    }
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(DBG_C_M_BG_P);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = R(5) + 0x90000u;
        LFS(0, R(5) - 352);
        FNEG(1, 0);
        BL(0x80073278u, hle_fn_80073670);
    }
}
/* 0x80073290: (by use) on a dBc_c: calls fn_80080880, fn_80080670, fn_801611C0, abs ... */
static void bc_73290(GM_CTX) {
    I2_FN(0x80073290u); R11_AT(96);
    const gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(4) + 200);
    FMR(29, 1);
    NV_R(28, R(3));
    NV_R(29, R(4));
    NV_R(30, R(5));
    NV_R(31, R(6));
    if (CMPS(R(0), 1) != 0) {
        R(7) = gm_u32(R(4) + 188);
        if (CMPS(R(27) = (uint32_t)(int32_t)gm_s16(R(7)), 0) != 0) {
            LFS(1, R(5) + 4);
            FMR(3, 29);
            LFS(0, R(5));
            R(3) = R(29);
            LFS(4, R(5) + 8);
            FS(2, F(1) + F(0));
            LFS(1, F_0_5_BC8C);
            LFS(0, F_0_BC40);
            STFS(R(5) + 4, 4);
            FS(1, F(2) * F(1));
            STFS(R(5) + 8, 0);
            FMR(2, 1);
            STFS(R(5), 1);
            BL(0x80073484u, hle_fn_80080880);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0;
                return;
            }
            FMR(1, 29);
            R(3) = R(29);
            R(4) = R(30);
            BL(0x800734A4u, hle_fn_80080670);
            if (CMPS(R(3), 0) != 0) {
                R(0) = (R(27) >> 12) & 0xCu;
                R(4) = D_802EF628;
                LFS(0, R(30));
                R(0) = gm_u32(R(4) + R(0));
                R(5) = (R(27) >> 14) & 0x3u;
                R(0) = R(0) << 3;
                R(3) = R(29) + R(0);
                LFS(3, R(3) + 96);
                LFS(2, R(3) + 100);
                STFS(sp + 40, 3);
                STFS(sp + 44, 2);
                if (!F_LT(F(3), F(0))) {
                    R(0) = R(5) - 1;
                    R(0) = (R(0) << 2) & 0xCu;
                    R(0) = gm_u32(R(4) + R(0));
                    R(0) = R(0) << 3;
                    R(3) = R(29) + R(0);
                    LFS(1, R(3) + 100);
                    LFS(0, R(3) + 96);
                    FS(4, F(1) - F(2));
                    FS(1, F(0) - F(3));
                    STFS(sp + 20, 4);
                    FNEG(2, 4);
                    STFS(sp + 16, 1);
                    STFS(sp + 32, 1);
                    STFS(sp + 36, 4);
                    BL(0x80073570u, hle_fn_801611C0);
                    R(3) = (uint32_t)(int16_t)R(3);
                    BL(0x80073578u, abs_802DE514);
                    R(0) = R(3) - 16384;
                    R(0) = 0u - R(0);
                    NV_R(27, (uint32_t)(int16_t)R(0));
                } else {
                    R(0) = R(5) + 1;
                    R(0) = (R(0) << 2) & 0xCu;
                    R(0) = gm_u32(R(4) + R(0));
                    R(0) = R(0) << 3;
                    R(3) = R(29) + R(0);
                    LFS(1, R(3) + 100);
                    LFS(0, R(3) + 96);
                    FS(4, F(1) - F(2));
                    FS(1, F(0) - F(3));
                    STFS(sp + 28, 4);
                    FNEG(2, 4);
                    STFS(sp + 24, 1);
                    STFS(sp + 32, 1);
                    STFS(sp + 36, 4);
                    BL(0x80073520u, hle_fn_801611C0);
                    R(3) = (uint32_t)(int16_t)R(3);
                    BL(0x80073528u, abs_802DE514);
                    R(0) = R(3) - 16384;
                    NV_R(27, (uint32_t)(int16_t)R(0));
                }
                R(3) = R(27) ^ 0x80000000u;
                R(0) = 0x43300000u;
                gm_set_u32(sp + 68, R(3));
                LFD(2, D_I2F_BC48);
                gm_set_u32(sp + 64, R(0));
                LFD(0, D_12743);
                LFD(1, sp + 64);
                F(1) = F(1) - F(2);
                FABS(1, 1);
                if (F_LT(F(1), F(0)) && (LFS(1, F_0_BC40), LFS(0, sp + 32), !F_EQ(F(1), F(0)))) {
                    FABS(3, 0);
                    LFS(2, R(30));
                    LFS(0, sp + 40);
                    R(3) = sp + 32;
                    LFS(1, sp + 36);
                    FS(2, F(2) - F(0));
                    FRSP(3, 3);
                    LFS(0, sp + 44);
                    FABS(2, 2);
                    FRSP(2, 2);
                    FS(1, F(1) * F(2));
                    FS(29, F(1) / F(3));
                    FS(29, F(29) + F(0));
                    BL(0x800735F8u, hle_normalise__Q23EGG8Vector2fFv);
                    gm_set_u16(sp + 8, R(27));
                    R(3) = sp + 8;
                    psq_l(ctx, base, 1, R(3), 1, 3);
                    LFS(0, F_0_00390625_BCC8);
                    FS(1, F(0) * F(1));
                    BL(0x80073610u, hle_CosFIdx__Q24nw4r4mathFf);
                    gm_set_u16(R(28) + 190, R(27));
                    R(3) = 1;
                    R(4) = gm_u32(R(28) + BC_OWNER_POS);
                    LFS(1, R(4) + 8);
                    LFS(0, R(4));
                    STFS(R(31), 0);
                    STFS(R(31) + 4, 29);
                    STFS(R(31) + 8, 1);
                    return;
                }
            }
        } else {
            LFS(2, R(4) + 100);
            LFS(0, R(5) + 8);
            if (F_LE(F(0), F(2)) && (LFS(2, R(4) + 116), F_GE(F(0), F(2)))) {
                LFS(0, R(4) + 112);
                LFS(2, R(5));
                FS(0, F(1) + F(0));
                if (F_LE(F(2), F(0))) {
                    LFS(0, R(4) + 96);
                    LFS(2, R(5) + 4);
                    FS(0, F(1) + F(0));
                    if (F_GE(F(2), F(0))) {
                        R(0) = 0;
                        gm_set_u16(R(3) + 190, R(0));
                        R(5) = gm_u32(R(3) + BC_OWNER_POS);
                        R(3) = 1;
                        LFS(2, R(4) + 100);
                        LFS(1, R(5) + 8);
                        LFS(0, R(5));
                        STFS(R(6), 0);
                        STFS(R(6) + 4, 2);
                        STFS(R(6) + 8, 1);
                        return;
                    }
                }
            }
        }
    } else {
        LFS(2, R(5));
        R(3) = R(29);
        LFS(0, R(5) + 4);
        R(4) = sp + 48;
        LFS(4, R(5) + 8);
        FS(3, F(2) + F(0));
        LFS(2, F_0_5_BC8C);
        LFS(0, F_0_BC40);
        STFS(sp + 52, 4);
        FS(2, F(3) * F(2));
        STFS(sp + 56, 0);
        STFS(sp + 48, 2);
        BL(0x80073310u, hle_fn_80080670);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(29) + 88);
            LFS(0, sp + 48);
            LFS(2, R(29) + 144);
            FS(29, F(1) - F(0));
            LFS(31, F_0_BC40);
            FS(1, F(2) * F(2));
            FS(0, F(29) * F(29));
            FS(30, F(1) - F(0));
            if (!F_LE(F(30), F(31))) {
                FMR(1, 30);
                BL(0x80073350u, hle_FrSqrt__Q24nw4r4mathFf);
                FS(31, F(30) * F(1));
            }
            FMR(1, 29);
            FMR(2, 31);
            BL(0x80073360u, hle_fn_801611C0);
            R(4) = (uint32_t)(int16_t)R(3);
            R(0) = 0x43300000u;
            R(4) = R(4) ^ 0x80000000u;
            gm_set_u32(sp + 68, R(4));
            LFD(2, D_I2F_BC48);
            gm_set_u32(sp + 64, R(0));
            LFD(0, D_12743);
            LFD(1, sp + 64);
            F(1) = F(1) - F(2);
            FABS(1, 1);
            if (F_LT(F(1), F(0))) {
                gm_set_u16(R(28) + 190, R(3));
                R(3) = 1;
                R(4) = gm_u32(R(28) + BC_OWNER_POS);
                LFS(0, R(29) + 92);
                LFS(2, R(4) + 8);
                LFS(1, R(4));
                FS(0, F(31) + F(0));
                STFS(R(31), 1);
                STFS(R(31) + 4, 0);
                STFS(R(31) + 8, 2);
                return;
            }
        }
    }
    R(3) = 0;
}
/* 0x80073670: (by use) on a dBc_c: calls bc_72DB0, fn_80080E40, bc_73290, bc_getSakaType ...; reads
   PHYSICS_GLOBALLISTHEAD */
static void bc_73670(GM_CTX) {
    I2_FN(0x80073670u); R11_AT(128);
    const gptr sp = gm_frame_sp;
    FMR(30, 1);
    NV_R(28, R(4));
    NV_R(27, R(3));
    R(4) = sp + 84;
    BL(0x800736B0u, hle_fn_80072DB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(27) + BC_OWNER_POS);
        NV_R(31, 0);
        LFS(0, sp + 92);
        LFS(2, R(3) + 4);
        LFS(3, R(3));
        FS(5, F(0) + F(2));
        LFS(1, sp + 88);
        LFS(0, sp + 84);
        FS(4, F(1) + F(3));
        LFS(1, R(3) + 8);
        FS(0, F(0) + F(3));
        STFS(sp + 72, 3);
        NV_R(29, gm_u32(PHYSICS_GLOBALLISTHEAD));
        STFS(sp + 76, 2);
        LFS(31, F_0_5_BC8C);
        STFS(sp + 80, 1);
        LFS(29, F_0_BC40);
        STFS(sp + 60, 0);
        STFS(sp + 64, 4);
        STFS(sp + 68, 5);
        for (;;) {
            if (CMPS(R(29), 0) == 0) break;
            GM_LOOP();
            R(3) = R(29);
            R(4) = R(27);
            R(5) = R(28);
            R(6) = 3;
            BL(0x80073728u, hle_fn_80080E40);
            if (CMPS(R(3), 0) != 0) {
                LFS(0, sp + 68);
                FMR(1, 30);
                LFS(2, sp + 64);
                R(3) = R(27);
                LFS(3, sp + 60);
                R(4) = R(29);
                STFS(sp + 24, 3);
                R(5) = sp + 24;
                R(6) = sp + 36;
                STFS(sp + 28, 2);
                STFS(sp + 32, 0);
                BL(0x80073760u, hle_fn_80073290);
                if (CMPS(R(3), 0) != 0) {
                    LFS(1, R(29) + 96);
                    LFS(0, R(29) + 112);
                    LFS(2, R(29) + 100);
                    FS(1, F(1) + F(0));
                    LFS(0, R(29) + 116);
                    FS(0, F(2) + F(0));
                    STFS(sp + 8, 1);
                    FS(2, F(1) * F(31));
                    STFS(sp + 56, 29);
                    FS(1, F(0) * F(31));
                    FS(3, F(2) + F(30));
                    STFS(sp + 12, 0);
                    STFS(sp + 48, 3);
                    STFS(sp + 52, 1);
                    R(3) = gm_u32(R(29) + 204);
                    STFS(sp + 16, 2);
                    STFS(sp + 20, 1);
                    if (CMPU(R(0) = R(3) - 5, 2) > 0) {
                        NV_R(30, 0x10000u);
                        if (CMPS(R(0) = R(28) & 0x8000000u, 0) == 0
                            || (R(0) = gm_u32(R(29) + 208), CMPS(R(0) = R(0) & 0x20u, 0) == 0)) {
                            if (CMPS(R(0) = R(28) & 0x4000u, 0) == 0
                                || (R(0) = gm_u32(R(29) + 208), CMPS(R(0) = R(0) & 0x40u, 0) == 0)) {
                                R(0) = gm_u32(R(29) + 208);
                                if (CMPS(R(0) = R(0) & 0x200u, 0) != 0 && CMPS(R(0) = R(28) & 0x100000u, 0) != 0) {
                                    R(0) = gm_u32(R(29) + 216);
                                    NV_R(30, R(30) | 0x800000u);
                                    R(0) = R(0) | 0x20u;
                                    gm_set_u32(R(29) + 216, R(0));
                                }
                                R(0) = gm_u32(R(29) + 208);
                                if (CMPS(R(0) = R(0) & 0x80u, 0) != 0) {
                                    if (CMPS(R(0) = R(28) & 0x800000u, 0) == 0) {
                                        if (CMPS(R(0) = R(28) & 0x400000u, 0) != 0) {
                                            R(0) = gm_u32(R(29) + 216);
                                            NV_R(30, R(30) | 0x800000u);
                                            R(0) = R(0) | 0x20u;
                                            gm_set_u32(R(29) + 216, R(0));
                                        }
                                    } else {
                                        R(0) = gm_u32(R(29) + 216);
                                        NV_R(30, R(30) | 0x400000u);
                                        R(0) = R(0) | 0x8u;
                                        gm_set_u32(R(29) + 216, R(0));
                                    }
                                }
                                R(0) = gm_u32(R(29) + 208);
                                if (CMPS(R(0) = R(0) & 0x100u, 0) != 0 && CMPS(R(0) = R(28) & 0xC00000u, 0) != 0) {
                                    R(0) = gm_u32(R(29) + 216);
                                    NV_R(30, R(30) | 0x400000u);
                                    R(0) = R(0) | 0x8u;
                                    gm_set_u32(R(29) + 216, R(0));
                                }
                                R(3) = R(27);
                                BL(0x800738B4u, hle_getSakaType__5dBc_cFv);
                                if (CMPS(R(3), 0) != 0) {
                                    NV_R(30, R(30) | 0x4000u);
                                }
                                if (CMPS(R(0) = R(28) & 0x8u, 0) != 0 && CMPS(R(0) = gm_u32(R(29) + 204), 10) == 0) {
                                    R(0) = gm_u32(R(29) + 216);
                                    R(0) = R(0) | 0x10u;
                                    gm_set_u32(R(29) + 216, R(0));
                                }
                                if (CMPS(R(0) = R(28) & 0x10000000u, 0) != 0
                                    && CMPS(R(0) = R(30) & 0x400000u, 0) != 0) {
                                    NV_R(30, R(30) & 0xFFFEFFFFu);
                                }
                                R(3) = R(29);
                                R(4) = R(28);
                                BL(0x80073900u, hle_fn_80081030);
                                if (CMPS(R(3), 0) != 0) {
                                    R(3) = gm_u32(R(29) + 208);
                                    if (CMPS(R(0) = R(3) & 0x400000u, 0) != 0) {
                                        NV_R(30, R(30) | 0x20000u);
                                    }
                                    if (CMPS(R(0) = R(3) & 0x4u, 0) != 0) {
                                        R(3) = R(27);
                                        R(4) = 1;
                                        BL(0x8007392Cu, hle_fn_80070600);   /* bc_setFootAttr */
                                    }
                                    R(0) = gm_u32(R(29) + 208);
                                    if (CMPS(R(0) = R(0) & 0x8u, 0) != 0) {
                                        R(3) = R(27);
                                        R(4) = 1;
                                        BL(0x80073944u, hle_fn_80070600);   /* bc_setFootAttr */
                                        NV_R(30, R(30) | 0x2000000u);
                                    }
                                    R(0) = gm_u32(R(29) + 208);
                                    if (CMPS(R(0) = R(0) & 0x10u, 0) != 0) {
                                        R(3) = R(27);
                                        R(4) = 10;
                                        BL(0x80073960u, hle_fn_80070600);   /* bc_setFootAttr */
                                    }
                                    LFS(1, sp + 40);
                                    LFS(0, sp + 92);
                                    LFS(2, sp + 76);
                                    FS(0, F(1) - F(0));
                                    if (F_LT(F(2), F(0))) {
                                        STFS(sp + 76, 0);
                                    }
                                }
                            } else {
                                R(0) = gm_u32(R(29) + 216);
                                NV_R(30, 0x400000u);
                                R(0) = R(0) | 0x2u;
                                gm_set_u32(R(29) + 216, R(0));
                            }
                        } else {
                            R(0) = gm_u32(R(29) + 216);
                            NV_R(30, 0x400000u);
                            R(0) = R(0) | 0x4u;
                            gm_set_u32(R(29) + 216, R(0));
                        }
                        if (CMPS(R(0) = gm_u32(R(27) + BC_OWNER), 0) != 0) {
                            R(3) = R(27);
                            R(4) = R(29);
                            R(5) = sp + 36;
                            BL(0x80073998u, hle_setRideOnObjBg__5dBc_cFP9dBg_ctr_cRC7mVec3_c);
                        }
                        NV_R(31, R(31) | R(30));
                    } else {
                        R(3) = R(27);
                        R(4) = R(29);
                        R(6) = R(28);
                        R(5) = sp + 48;
                        BL(0x800737CCu, hle_fn_80074FF0);   /* bc_hitCtrUnit */
                    }
                    LFS(1, sp + 40);
                    R(3) = R(27);
                    BL(0x800739A8u, hle_fn_800705B0);   /* bc_getActingActor */
                    NV_R(30, R(3));
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = gm_u32(R(29) + 204);
                        R(0) = R(3) - 1;
                        R(4) = R(3) - 2;
                        R(3) = cntlzw(R(3));
                        R(0) = cntlzw(R(0));
                        R(4) = cntlzw(R(4));
                        R(3) = R(3) >> 5;
                        R(0) = R(0) >> 5;
                        R(4) = R(4) >> 5;
                        R(0) = R(3) | R(0);
                        if (CMPS(R(0) = R(4) | R(0), 0) != 0
                            && (R(3) = R(29), R(4) = R(30), BL(0x800739F0u, hle_fn_80080D00), CMPS(R(3), 0) != 0)) {
                            R(12) = gm_u32(R(30) + 96);
                            R(3) = R(30);
                            R(4) = R(29);
                            R(12) = gm_u32(R(12) + 104);
                            VCALL(12, 0x80073A10u);
                            if (CMPS(R(3), 0) != 0) {
                                R(0) = gm_u8(R(30) + 842);
                                R(0) = R(0) | 0x4u;
                                gm_set_u8(R(30) + 842, R(0));
                            }
                        }
                        if (CMPS(R(12) = gm_u32(R(29) + 64), 0) != 0) {
                            R(4) = R(30);
                            R(3) = gm_u32(R(29));
                            VCALL(12, 0x80073A40u);
                        }
                    }
                }
            }
            NV_R(29, gm_u32(R(29) + 4));
        }
        if (CMPS(R(31), 0) != 0) {
            R(3) = gm_u32(R(27) + BC_OWNER_POS);
            LFS(1, F_8_BC44);
            LFS(0, R(3) + 4);
            LFS(2, sp + 76);
            FS(0, F(1) + F(0));
            if (F_GE(F(2), F(0))) {
                STFS(sp + 76, 0);
            }
            LFS(0, sp + 72);
            STFS(R(3), 0);
            LFS(0, sp + 76);
            R(3) = gm_u32(R(27) + BC_OWNER_POS);
            STFS(R(3) + 4, 0);
        }
        R(3) = R(31);
    } else {
        R(3) = 0;
    }
}
/* 0x80073AC0: (by use) the position on a collision object kept (mPlayerFlags bit 1) */
static void bc_setCtrOffset(GM_CTX) {
    I2_FN(0x80073AC0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + BC_PLAYER_FLAGS);
    if (CMPS(R(0) = R(0) & 0x2u, 0) != 0 && CMPS(R(4), 0) != 0) {
        R(3) = R(30);
        R(4) = R(29);
        BL(0x80073B04u, hle_fn_80080530);
        LFS(2, R(31));
        LFS(0, R(30) + 88);
        LFS(1, R(31) + 4);
        FS(0, F(2) - F(0));
        STFS(R(29) + BC_3C, 0);
        LFS(0, R(30) + 92);
        FS(0, F(1) - F(0));
        STFS(R(29) + BC_3C_Y, 0);
    }
}
/* 0x80073B40: (by use) the head against the collision objects (also one screen loop away) */
static void bc_checkHeadObj(GM_CTX) {
    I2_FN(0x80073B40u);
    LFS(1, F_0_BC40);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80073B64u, hle_fn_80073FC0);
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(DBG_C_M_BG_P);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = R(5) + 0x90000u;
        LFS(1, R(5) - 352);
        BL(0x80073B84u, hle_fn_80073FC0);
    }
    if (CMPS(R(3), 0) == 0) {
        R(5) = gm_u32(DBG_C_M_BG_P);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = R(5) + 0x90000u;
        LFS(0, R(5) - 352);
        FNEG(1, 0);
        BL(0x80073BA8u, hle_fn_80073FC0);
    }
}
/* 0x80073BC0: (by use) on a dBc_c: calls fn_80080880, fn_80080670, fn_801611C0, abs ... */
static void bc_73BC0(GM_CTX) {
    I2_FN(0x80073BC0u); R11_AT(112);
    const gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(4) + 200);
    FMR(30, 1);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    if (CMPS(R(0), 1) != 0) {
        R(7) = gm_u32(R(4) + 188);
        if (CMPS(R(24) = (uint32_t)(int32_t)gm_s16(R(7)), 0) != 0) {
            FMR(3, 30);
            LFS(1, R(5));
            LFS(2, R(5) + 4);
            R(3) = R(26);
            BL(0x80073D90u, hle_fn_80080880);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0;
                return;
            }
            LFS(1, R(27) + 8);
            LFS(0, R(27));
            NV_R(30, (R(24) >> 14) & 0x3u);
            LFS(31, F_0_BC40);
            NV_R(31, D_802EF638);
            STFS(sp + 48, 0);
            NV_R(29, 0);
            LFD(28, D_I2F_BC48);
            NV_R(24, 0x43300000u);
            STFS(sp + 52, 1);
            LFD(29, D_12743);
            STFS(sp + 56, 31);
            STFS(sp + 8, 0);
            for (;;) {
                LFS(0, sp + 8);
                FMR(1, 30);
                STFS(sp + 48, 0);
                R(3) = R(26);
                R(4) = sp + 48;
                BL(0x80073DF0u, hle_fn_80080670);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = (R(30) << 2) & 0x3FCu;
                    LFS(0, sp + 48);
                    R(0) = gm_u32(R(31) + R(0));
                    R(0) = R(0) << 3;
                    R(3) = R(26) + R(0);
                    LFS(3, R(3) + 96);
                    LFS(2, R(3) + 100);
                    STFS(sp + 40, 3);
                    STFS(sp + 44, 2);
                    if (!F_LT(F(3), F(0))) {
                        R(0) = R(30) + 1;
                        R(0) = (R(0) << 2) & 0xCu;
                        R(0) = gm_u32(R(31) + R(0));
                        R(0) = R(0) << 3;
                        R(3) = R(26) + R(0);
                        LFS(1, R(3) + 100);
                        LFS(0, R(3) + 96);
                        FS(4, F(1) - F(2));
                        FS(1, F(0) - F(3));
                        STFS(sp + 20, 4);
                        FNEG(2, 4);
                        STFS(sp + 16, 1);
                        STFS(sp + 32, 1);
                        STFS(sp + 36, 4);
                        BL(0x80073EB0u, hle_fn_801611C0);
                        R(3) = (uint32_t)(int16_t)R(3);
                        BL(0x80073EB8u, abs_802DE514);
                        R(0) = R(3) - 16384;
                        R(0) = 0u - R(0);
                        R(3) = (uint32_t)(int16_t)R(0);
                    } else {
                        R(0) = R(30) - 1;
                        R(0) = (R(0) << 2) & 0xCu;
                        R(0) = gm_u32(R(31) + R(0));
                        R(0) = R(0) << 3;
                        R(3) = R(26) + R(0);
                        LFS(1, R(3) + 100);
                        LFS(0, R(3) + 96);
                        FS(4, F(1) - F(2));
                        FS(1, F(0) - F(3));
                        STFS(sp + 28, 4);
                        FNEG(2, 4);
                        STFS(sp + 24, 1);
                        STFS(sp + 32, 1);
                        STFS(sp + 36, 4);
                        BL(0x80073E60u, hle_fn_801611C0);
                        R(3) = (uint32_t)(int16_t)R(3);
                        BL(0x80073E68u, abs_802DE514);
                        R(0) = R(3) - 16384;
                        R(3) = (uint32_t)(int16_t)R(0);
                    }
                    R(0) = R(3) ^ 0x80000000u;
                    gm_set_u32(sp + 76, R(0));
                    gm_set_u32(sp + 72, R(24));
                    LFD(0, sp + 72);
                    F(0) = F(0) - F(28);
                    FABS(0, 0);
                    if (F_LT(F(0), F(29)) && (LFS(0, sp + 32), !F_EQ(F(31), F(0)))) {
                        FABS(3, 0);
                        LFS(2, sp + 48);
                        LFS(0, sp + 40);
                        LFS(1, sp + 36);
                        FS(2, F(2) - F(0));
                        FRSP(3, 3);
                        LFS(0, sp + 44);
                        FABS(2, 2);
                        FRSP(2, 2);
                        FS(1, F(1) * F(2));
                        FS(1, F(1) / F(3));
                        FS(1, F(1) + F(0));
                        STFS(sp + 36, 1);
                        if (CMPS(R(29), 0) == 0 || (LFS(0, R(28) + 4), F_GT(F(0), F(1)))) {
                            gm_set_u16(R(25) + 194, R(3));
                            NV_R(29, 1);
                            R(3) = gm_u32(R(25) + BC_OWNER_POS);
                            LFS(1, sp + 36);
                            LFS(2, R(3) + 8);
                            LFS(0, R(3));
                            STFS(R(28), 0);
                            STFS(R(28) + 4, 1);
                            STFS(R(28) + 8, 2);
                        }
                    }
                }
                LFS(1, R(27) + 4);
                R(3) = sp + 8;
                BL(0x80073F68u, hle_fn_8006D120);   /* bc_addClamp8 */
                if (CMPS(R(3), 0) != 0) break;
                GM_LOOP();
            }
            R(0) = 0u - R(29);
            R(0) = R(0) | R(29);
            R(3) = R(0) >> 31;
            return;
        }
        LFS(2, R(4) + 100);
        LFS(0, R(5) + 8);
        if (F_LE(F(0), F(2)) && (LFS(2, R(4) + 116), F_GT(F(0), F(2)))) {
            LFS(0, R(4) + 112);
            LFS(2, R(5));
            FS(0, F(1) + F(0));
            if (F_LE(F(2), F(0)) && (LFS(0, R(4) + 96), LFS(2, R(5) + 4), FS(0, F(1) + F(0)), F_GT(F(2), F(0)))) {
                R(0) = 0;
                gm_set_u16(R(3) + 194, R(0));
                R(5) = gm_u32(R(3) + BC_OWNER_POS);
                R(3) = 1;
                LFS(2, R(4) + 116);
                LFS(1, R(5) + 8);
                LFS(0, R(5));
                STFS(R(6), 0);
                STFS(R(6) + 4, 2);
                STFS(R(6) + 8, 1);
                return;
            }
        }
    } else {
        LFS(2, R(5));
        R(3) = R(26);
        LFS(0, R(5) + 4);
        R(4) = sp + 60;
        LFS(4, R(5) + 8);
        FS(3, F(2) + F(0));
        LFS(2, F_0_5_BC8C);
        LFS(0, F_0_BC40);
        STFS(sp + 64, 4);
        FS(2, F(3) * F(2));
        STFS(sp + 68, 0);
        STFS(sp + 60, 2);
        BL(0x80073C48u, hle_fn_80080670);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(26) + 88);
            LFS(0, sp + 60);
            LFS(2, R(26) + 144);
            FS(30, F(1) - F(0));
            LFS(28, F_0_BC40);
            FS(1, F(2) * F(2));
            FS(0, F(30) * F(30));
            FS(29, F(1) - F(0));
            if (!F_LE(F(29), F(28))) {
                FMR(1, 29);
                BL(0x80073C88u, hle_FrSqrt__Q24nw4r4mathFf);
                FS(28, F(29) * F(1));
            }
            FMR(1, 30);
            FMR(2, 28);
            BL(0x80073C98u, hle_fn_801611C0);
            R(4) = (uint32_t)(int16_t)R(3);
            R(0) = 0x43300000u;
            R(4) = R(4) ^ 0x80000000u;
            gm_set_u32(sp + 76, R(4));
            LFD(2, D_I2F_BC48);
            gm_set_u32(sp + 72, R(0));
            LFD(0, D_12743);
            LFD(1, sp + 72);
            F(1) = F(1) - F(2);
            FABS(1, 1);
            if (F_LT(F(1), F(0))) {
                gm_set_u16(R(25) + 194, R(3));
                R(3) = 1;
                R(4) = gm_u32(R(25) + BC_OWNER_POS);
                LFS(0, R(26) + 92);
                LFS(2, R(4) + 8);
                LFS(1, R(4));
                FS(0, F(0) - F(28));
                STFS(R(28), 1);
                STFS(R(28) + 4, 0);
                STFS(R(28) + 8, 2);
                return;
            }
        }
    }
    R(3) = 0;
}
/* 0x80073FC0: (by use) on a dBc_c: calls bc_72F10, fn_80080E40, bc_73BC0, fn_80081030 ...; reads
   PHYSICS_GLOBALLISTHEAD */
static void bc_73FC0(GM_CTX) {
    I2_FN(0x80073FC0u); R11_AT(128);
    const gptr sp = gm_frame_sp;
    FMR(30, 1);
    NV_R(25, R(4));
    NV_R(24, R(3));
    R(4) = sp + 72;
    BL(0x80074000u, hle_fn_80072F10);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(24) + BC_OWNER_POS);
        NV_R(28, 0);
        LFS(0, sp + 80);
        NV_R(30, 2);
        LFS(3, R(3) + 4);
        NV_R(29, 0);
        LFS(4, R(3));
        NV_R(31, 1);
        LFS(1, sp + 76);
        FS(5, F(0) + F(3));
        LFS(0, sp + 72);
        LFS(2, R(3) + 8);
        FS(1, F(1) + F(4));
        FS(0, F(0) + F(4));
        STFS(sp + 60, 4);
        NV_R(26, gm_u32(PHYSICS_GLOBALLISTHEAD));
        STFS(sp + 64, 3);
        LFS(31, F_0_5_BC8C);
        STFS(sp + 68, 2);
        LFS(29, F_0_BC40);
        STFS(sp + 48, 0);
        STFS(sp + 52, 1);
        STFS(sp + 56, 5);
        for (;;) {
            if (CMPS(R(26), 0) == 0) break;
            GM_LOOP();
            R(3) = R(26);
            R(4) = R(24);
            R(5) = R(25);
            R(6) = 2;
            BL(0x80074084u, hle_fn_80080E40);
            if (CMPS(R(3), 0) != 0) {
                FMR(1, 30);
                R(3) = R(24);
                R(4) = R(26);
                R(5) = sp + 48;
                R(6) = sp + 24;
                BL(0x800740A4u, hle_fn_80073BC0);
                if (CMPS(R(3), 0) != 0) {
                    LFS(1, R(26) + 96);
                    LFS(0, R(26) + 112);
                    LFS(2, R(26) + 100);
                    FS(1, F(1) + F(0));
                    LFS(0, R(26) + 116);
                    FS(0, F(2) + F(0));
                    STFS(sp + 8, 1);
                    FS(2, F(1) * F(31));
                    STFS(sp + 44, 29);
                    FS(1, F(0) * F(31));
                    FS(3, F(2) + F(30));
                    STFS(sp + 12, 0);
                    STFS(sp + 36, 3);
                    STFS(sp + 40, 1);
                    R(3) = gm_u32(R(26) + 204);
                    STFS(sp + 16, 2);
                    STFS(sp + 20, 1);
                    if (CMPU(R(0) = R(3) - 5, 2) > 0) {
                        gm_set_u32(R(24) + BC_C4, R(29));
                        NV_R(27, 0x20000000u);
                        R(0) = gm_u32(R(26) + 208);
                        if (CMPS(R(0) = R(0) & 0x1000000u, 0) != 0) {
                            gm_set_u32(R(24) + BC_C4, R(30));
                        }
                        R(0) = gm_u32(R(26) + 208);
                        if (CMPS(R(0) = R(0) & 0x2000000u, 0) != 0) {
                            gm_set_u32(R(24) + BC_C4, R(31));
                        }
                        if (CMPS(R(0) = R(25) & 0x8000000u, 0) == 0
                            || (R(0) = gm_u32(R(26) + 208), CMPS(R(0) = R(0) & 0x20u, 0) == 0)) {
                            if (CMPS(R(0) = R(25) & 0x4000u, 0) == 0
                                || (R(3) = gm_u32(R(26) + 208),
                                    CMPS(R(0) = R(3) & 0x40u, 0) == 0 && CMPS(R(0) = R(3) & 0x100u, 0) == 0)) {
                                if (CMPS(R(3) = gm_u32(R(24) + BC_OWNER), 0) != 0
                                    && (LFS(0, R(3) + AC_SPEED_Y),
                                        F_GT(F(0), F(29)) || CMPS(R(0) = R(25) & 0x4000000u, 0) != 0)) {
                                    R(0) = gm_u32(R(26) + 208);
                                    if (CMPS(R(0) = R(0) & 0x200u, 0) != 0
                                        && CMPS(R(0) = R(25) & 0x100000u, 0) != 0) {
                                        R(0) = gm_u32(R(26) + 216);
                                        NV_R(27, R(27) | 0x80000000u);
                                        R(0) = R(0) | 0x20u;
                                        gm_set_u32(R(26) + 216, R(0));
                                    }
                                    R(0) = gm_u32(R(26) + 208);
                                    if (CMPS(R(0) = R(0) & 0x80u, 0) != 0) {
                                        if (CMPS(R(0) = R(25) & 0x800000u, 0) == 0) {
                                            if (CMPS(R(0) = R(25) & 0x400000u, 0) != 0) {
                                                R(0) = gm_u32(R(26) + 216);
                                                NV_R(27, R(27) | 0x80000000u);
                                                R(0) = R(0) | 0x20u;
                                                gm_set_u32(R(26) + 216, R(0));
                                            }
                                        } else {
                                            R(0) = gm_u32(R(26) + 216);
                                            NV_R(27, R(27) | 0x40000000u);
                                            R(0) = R(0) | 0x8u;
                                            gm_set_u32(R(26) + 216, R(0));
                                        }
                                    }
                                    R(0) = gm_u32(R(26) + 208);
                                    if (CMPS(R(0) = R(0) & 0x100u, 0) != 0
                                        && CMPS(R(0) = R(25) & 0xC00000u, 0) != 0) {
                                        R(0) = gm_u32(R(26) + 216);
                                        NV_R(27, R(27) | 0x40000000u);
                                        R(0) = R(0) | 0x8u;
                                        gm_set_u32(R(26) + 216, R(0));
                                    }
                                    R(0) = gm_u32(R(26) + 208);
                                    if (CMPS(R(0) = R(0) & 0x400u, 0) != 0
                                        && CMPS(R(0) = R(25) & 0x2000000u, 0) != 0) {
                                        R(0) = gm_u32(R(26) + 216);
                                        NV_R(27, R(27) | 0x100u);
                                        R(0) = R(0) | 0x8u;
                                        gm_set_u32(R(26) + 216, R(0));
                                    }
                                }
                                if (CMPS(R(0) = R(25) & 0x10000000u, 0) != 0
                                    && CMPS(R(0) = R(27) & 0x40000000u, 0) != 0) {
                                    NV_R(27, R(27) & 0xFBFFFFFFu);
                                }
                                R(3) = R(26);
                                R(4) = R(25);
                                BL(0x80074280u, hle_fn_80081030);
                                if (CMPS(R(3), 0) != 0) {
                                    LFS(1, sp + 28);
                                    LFS(0, sp + 80);
                                    FS(0, F(1) - F(0));
                                    STFS(sp + 64, 0);
                                }
                            } else {
                                R(0) = gm_u32(R(26) + 216);
                                NV_R(27, 0x40000000u);
                                R(0) = R(0) | 0x2u;
                                gm_set_u32(R(26) + 216, R(0));
                            }
                        } else {
                            R(0) = gm_u32(R(26) + 216);
                            NV_R(27, 0x40000000u);
                            R(0) = R(0) | 0x4u;
                            gm_set_u32(R(26) + 216, R(0));
                        }
                        if (CMPS(R(0) = gm_u32(R(24) + BC_OWNER), 0) != 0) {
                            gm_set_u32(R(24) + BC_CTR_FOOT, R(26));
                        }
                        NV_R(28, R(28) | R(27));
                    } else {
                        R(3) = R(24);
                        R(4) = R(26);
                        R(6) = R(25);
                        R(5) = sp + 36;
                        BL(0x80074110u, hle_fn_80074FF0);   /* bc_hitCtrUnit */
                    }
                    LFS(1, sp + 28);
                    R(3) = R(24);
                    BL(0x800742B8u, hle_fn_800705B0);   /* bc_getActingActor */
                    NV_R(27, R(3));
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = gm_u32(R(26) + 204);
                        R(0) = R(3) - 1;
                        R(4) = R(3) - 2;
                        R(3) = cntlzw(R(3));
                        R(0) = cntlzw(R(0));
                        R(4) = cntlzw(R(4));
                        R(3) = R(3) >> 5;
                        R(0) = R(0) >> 5;
                        R(4) = R(4) >> 5;
                        R(0) = R(3) | R(0);
                        if (CMPS(R(0) = R(4) | R(0), 0) != 0
                            && (R(3) = R(26), R(4) = R(27), BL(0x80074300u, hle_fn_80080D40), CMPS(R(3), 0) != 0)) {
                            R(12) = gm_u32(R(27) + 96);
                            R(3) = R(27);
                            R(4) = R(26);
                            R(12) = gm_u32(R(12) + 104);
                            VCALL(12, 0x80074320u);
                            if (CMPS(R(3), 0) != 0) {
                                R(0) = gm_u8(R(27) + 842);
                                R(0) = R(0) | 0x8u;
                                gm_set_u8(R(27) + 842, R(0));
                            }
                        }
                        if (CMPS(R(12) = gm_u32(R(26) + 68), 0) != 0) {
                            R(4) = R(27);
                            R(3) = gm_u32(R(26));
                            VCALL(12, 0x80074350u);
                        }
                    }
                }
            }
            NV_R(26, gm_u32(R(26) + 4));
        }
        if (CMPS(R(28), 0) != 0) {
            R(3) = gm_u32(R(24) + BC_OWNER_POS);
            LFS(0, F_8_BC44);
            LFS(1, R(3) + 4);
            LFS(2, sp + 64);
            FS(0, F(1) - F(0));
            if (F_LE(F(2), F(0))) {
                STFS(sp + 64, 0);
            }
            LFS(0, sp + 60);
            STFS(R(3), 0);
            LFS(0, sp + 64);
            R(3) = gm_u32(R(24) + BC_OWNER_POS);
            STFS(R(3) + 4, 0);
        }
        R(3) = R(28);
    } else {
        R(3) = 0;
    }
}
/* 0x800743D0: (by use) the walls against the collision objects (also one screen loop away) */
static void bc_checkWallObj(GM_CTX) {
    I2_FN(0x800743D0u);
    LFS(1, F_0_BC40);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x800743FCu, hle_fn_80074AF0);
    if (CMPS(R(3), 0) == 0) {
        R(6) = gm_u32(DBG_C_M_BG_P);
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        R(6) = R(6) + 0x90000u;
        LFS(1, R(6) - 352);
        BL(0x80074420u, hle_fn_80074AF0);
    }
    if (CMPS(R(3), 0) == 0) {
        R(6) = gm_u32(DBG_C_M_BG_P);
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        R(6) = R(6) + 0x90000u;
        LFS(0, R(6) - 352);
        FNEG(1, 0);
        BL(0x80074448u, hle_fn_80074AF0);
    }
}
/* 0x80074470: (by use) on a dBc_c: calls fn_8015F470, fn_80080880, fn_80080670, fn_80237ED0 ... */
static void bc_74470(GM_CTX) {
    I2_FN(0x80074470u); R11_AT(128);
    const gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(4) + 200);
    FMR(30, 1);
    R(8) = gm_u32(R(4) + 188);
    NV_R(24, R(3));
    NV_R(25, R(4));
    NV_R(23, (uint32_t)(int32_t)gm_s16(R(8)));
    NV_R(26, R(5));
    NV_R(27, R(6));
    NV_R(28, R(7));
    if (CMPS(R(0), 1) == 0 || CMPS(R(23), 0) != 0) {
        R(0) = gm_u32(R(3) + BC_FLAGS);
        if (CMPS(R(0) = R(0) & 0x10000u, 0) == 0) {
            LFS(1, R(6) + 8);
            R(3) = R(6) + 4;
            LFS(2, F_7);
            BL(0x80074558u, fn_8015F470);
        } else if (CMPS(R(3) = gm_u32(R(3) + BC_CTR_HEAD), 0) != 0) {
            if (CMPU(R(3), R(4)) == 0) {
                R(3) = 0;
                return;
            }
            R(0) = gm_u32(R(4) + 224);
            if (CMPS(R(4) = (uint32_t)(int8_t)R(0), -1) != 0
                && (R(0) = gm_u32(R(3) + CTR_E0), CMPS(R(4), R(0)) == 0)) {
                LFS(1, R(6) + 8);
                R(3) = R(6) + 4;
                LFS(2, F_7);
                BL(0x80074544u, fn_8015F470);
            }
        }
    }
    R(0) = gm_u32(R(25) + 200);
    NV_R(29, 0);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(23), 0) != 0) {
            LFS(1, R(27));
            FMR(3, 30);
            R(3) = R(25);
            FMR(2, 1);
            BL(0x80074790u, hle_fn_80080880);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 0;
                return;
            }
            LFS(1, R(27) + 4);
            R(3) = GM_HA(D_802EF648);
            LFS(0, R(27));
            NV_R(30, (R(23) >> 14) & 0x3u);
            LFS(31, F_0_BC40);
            NV_R(31, D_802EF648);
            STFS(sp + 48, 0);
            NV_R(23, 0x43300000u);
            LFD(27, D_I2F_BC48);
            STFS(sp + 52, 1);
            LFD(28, D_3640);
            STFS(sp + 56, 31);
            LFD(29, D_29128);
            STFS(sp + 8, 1);
            for (;;) {
                LFS(0, sp + 8);
                FMR(1, 30);
                STFS(sp + 52, 0);
                R(3) = R(25);
                R(4) = sp + 48;
                BL(0x800747F0u, hle_fn_80080670);
                if (CMPS(R(3), 0) != 0) {
                    if (CMPS(R(26), 0) != 0) {
                        R(3) = R(30) + 2;
                        LFS(0, sp + 52);
                        R(0) = (R(3) << 2) & 0xCu;
                        R(0) = gm_u32(R(31) + R(0));
                        R(4) = R(3) & 0x3u;
                        R(0) = R(0) << 3;
                        R(3) = R(25) + R(0);
                        LFS(1, R(3) + 100);
                        LFS(2, R(3) + 96);
                        STFS(sp + 24, 2);
                        STFS(sp + 28, 1);
                        if (!F_LT(F(1), F(0))) {
                            R(0) = R(4) + 1;
                            STFS(sp + 44, 1);
                            R(0) = (R(0) << 2) & 0xCu;
                            R(0) = gm_u32(R(31) + R(0));
                            STFS(sp + 40, 2);
                            R(0) = R(0) << 3;
                            R(3) = R(25) + R(0);
                            LFS(1, R(3) + 96);
                            LFS(0, R(3) + 100);
                            STFS(sp + 32, 1);
                            STFS(sp + 36, 0);
                        } else {
                            R(0) = R(4) - 1;
                            STFS(sp + 36, 1);
                            R(0) = (R(0) << 2) & 0xCu;
                            R(0) = gm_u32(R(31) + R(0));
                            STFS(sp + 32, 2);
                            R(0) = R(0) << 3;
                            R(3) = R(25) + R(0);
                            LFS(1, R(3) + 96);
                            LFS(0, R(3) + 100);
                            STFS(sp + 40, 1);
                            STFS(sp + 44, 0);
                        }
                    } else {
                        R(0) = (R(30) << 2) & 0x3FCu;
                        LFS(0, sp + 52);
                        R(0) = gm_u32(R(31) + R(0));
                        R(0) = R(0) << 3;
                        R(3) = R(25) + R(0);
                        LFS(1, R(3) + 100);
                        LFS(2, R(3) + 96);
                        STFS(sp + 24, 2);
                        STFS(sp + 28, 1);
                        if (!F_LT(F(1), F(0))) {
                            R(0) = R(30) - 1;
                            STFS(sp + 36, 1);
                            R(0) = (R(0) << 2) & 0xCu;
                            R(0) = gm_u32(R(31) + R(0));
                            STFS(sp + 32, 2);
                            R(0) = R(0) << 3;
                            R(3) = R(25) + R(0);
                            LFS(1, R(3) + 96);
                            LFS(0, R(3) + 100);
                            STFS(sp + 40, 1);
                            STFS(sp + 44, 0);
                        } else {
                            R(0) = R(30) + 1;
                            STFS(sp + 44, 1);
                            R(0) = (R(0) << 2) & 0xCu;
                            R(0) = gm_u32(R(31) + R(0));
                            STFS(sp + 40, 2);
                            R(0) = R(0) << 3;
                            R(3) = R(25) + R(0);
                            LFS(1, R(3) + 96);
                            LFS(0, R(3) + 100);
                            STFS(sp + 32, 1);
                            STFS(sp + 36, 0);
                        }
                    }
                    LFS(2, sp + 36);
                    LFS(0, sp + 44);
                    LFS(1, sp + 32);
                    FS(2, F(2) - F(0));
                    LFS(0, sp + 40);
                    FS(1, F(1) - F(0));
                    STFS(sp + 20, 2);
                    STFS(sp + 16, 1);
                    if (!F_EQ(F(31), F(2))
                        && (FNEG(2, 2),
                            BL(0x8007494Cu, hle_fn_80237ED0),
                            R(22) = (uint32_t)(int16_t)R(3),
                            R(0) = R(22) - 3641,
                            CMPU(R(0) = R(0) & 0xFFFFu, 0x638Eu) > 0)) {
                        LFS(1, sp + 52);
                        LFS(0, sp + 44);
                        LFS(3, sp + 20);
                        FS(2, F(1) - F(0));
                        LFS(1, sp + 16);
                        FABS(3, 3);
                        LFS(0, sp + 40);
                        FABS(4, 2);
                        FRSP(2, 3);
                        FRSP(3, 4);
                        FS(1, F(1) * F(3));
                        FS(1, F(1) / F(2));
                        FS(1, F(1) + F(0));
                        if (CMPS(R(29), 0) == 0
                            || (CMPS(R(26), 0) == 0 && (LFS(0, R(28)), F_GT(F(0), F(1))))
                            || (CMPS(R(26), 1) == 0 && (LFS(0, R(28)), F_LT(F(0), F(1))))) {
                            gm_set_u16(R(24) + BC_ADJACENT_SLOPE_ANGLE, R(22));
                            R(3) = gm_u32(R(24) + BC_OWNER_POS);
                            LFS(25, R(3) + 8);
                            LFS(26, R(3) + 4);
                            BL(0x800749D8u, hle_getLoopPosX__10dScStage_cFf);
                            STFS(R(28), 1);
                            STFS(R(28) + 4, 26);
                            STFS(R(28) + 8, 25);
                        }
                        LFS(1, sp + 52);
                        LFS(0, R(27) + 4);
                        if (F_EQ(F(1), F(0))) {
                            NV_R(29, R(29) | 0x4u);
                        }
                        LFS(1, sp + 52);
                        LFS(0, R(27) + 8);
                        if (F_EQ(F(1), F(0))) {
                            NV_R(29, R(29) | 0x2u);
                        }
                        LFS(1, sp + 52);
                        LFS(0, R(27) + 4);
                        if (!F_EQ(F(1), F(0)) && (LFS(0, R(27) + 8), !F_EQ(F(1), F(0)))) {
                            NV_R(29, R(29) | 0x1u);
                        }
                        R(0) = R(22) ^ 0x80000000u;
                        gm_set_u32(sp + 76, R(0));
                        gm_set_u32(sp + 72, R(23));
                        LFD(0, sp + 72);
                        F(0) = F(0) - F(27);
                        FABS(0, 0);
                        if (!F_LE(F(0), F(28))) {
                            gm_set_u32(sp + 76, R(0));
                            gm_set_u32(sp + 72, R(23));
                            LFD(0, sp + 72);
                            F(0) = F(0) - F(27);
                            FABS(0, 0);
                            if (!F_GT(F(0), F(29))) {
                                LFS(1, R(27) + 8);
                                R(3) = sp + 8;
                                BL(0x80074A8Cu, hle_fn_8006D120);   /* bc_addClamp8 */
                                if (CMPS(R(3), 0) != 0) break;
                                GM_LOOP();
                                continue;
                            }
                        }
                        R(3) = R(24);
                        R(4) = R(25);
                        R(5) = R(28);
                        NV_R(29, R(29) | 0x8u);
                        BL(0x80074A80u, hle_fn_80073AC0);   /* bc_setCtrOffset */
                    }
                }
                LFS(1, R(27) + 8);
                R(3) = sp + 8;
                BL(0x80074A8Cu, hle_fn_8006D120);   /* bc_addClamp8 */
                if (CMPS(R(3), 0) != 0) break;
                GM_LOOP();
            }
        } else {
            LFS(0, R(25) + 96);
            LFS(1, R(27));
            FS(0, F(30) + F(0));
            if (F_GE(F(1), F(0)) && (LFS(0, R(25) + 112), FS(0, F(30) + F(0)), F_LE(F(1), F(0)))) {
                LFS(1, R(25) + 100);
                LFS(0, R(27) + 8);
                if (F_LE(F(0), F(1)) && (LFS(1, R(25) + 116), F_GE(F(0), F(1)))) {
                    NV_R(29, R(29) | 0x2u);
                }
                LFS(1, R(25) + 100);
                LFS(0, R(27) + 4);
                if (F_LE(F(0), F(1)) && (LFS(1, R(25) + 116), F_GE(F(0), F(1)))) {
                    NV_R(29, R(29) | 0x4u);
                }
                LFS(1, R(25) + 100);
                LFS(0, R(27) + 8);
                if (F_GE(F(0), F(1)) && (LFS(1, R(25) + 116), LFS(0, R(27) + 4), F_LE(F(0), F(1)))) {
                    NV_R(29, 1);
                }
            }
            if (CMPS(R(26), 1) != 0) {
                LFS(1, R(25) + 96);
            } else {
                LFS(1, R(25) + 112);
            }
            R(3) = gm_u32(R(24) + BC_OWNER_POS);
            LFS(28, R(3) + 8);
            LFS(27, R(3) + 4);
            BL(0x8007474Cu, hle_getLoopPosX__10dScStage_cFf);
            R(0) = R(29) & 0x6u;
            STFS(R(28), 1);
            STFS(R(28) + 4, 27);
            STFS(R(28) + 8, 28);
            if (CMPS(R(0), 6) == 0) {
                R(3) = R(24);
                R(4) = R(25);
                R(5) = R(28);
                NV_R(29, R(29) | 0x8u);
                BL(0x80074778u, hle_fn_80073AC0);   /* bc_setCtrOffset */
            }
        }
    } else {
        LFS(1, R(27) + 4);
        LFS(0, R(27));
        LFS(27, F_0_BC40);
        STFS(sp + 60, 0);
        STFS(sp + 64, 1);
        STFS(sp + 68, 27);
        STFS(sp + 12, 1);
        for (;;) {
            LFS(0, sp + 12);
            FMR(1, 30);
            STFS(sp + 64, 0);
            R(3) = R(25);
            R(4) = sp + 60;
            BL(0x8007459Cu, hle_fn_80080670);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(25) + 92);
                LFS(0, sp + 64);
                LFS(2, R(25) + 144);
                FS(0, F(1) - F(0));
                FS(1, F(2) * F(2));
                FS(0, F(0) * F(0));
                FS(28, F(1) - F(0));
                if (!F_LE(F(28), F(27))) {
                    FMR(1, 28);
                    BL(0x800745DCu, hle_FrSqrt__Q24nw4r4mathFf);
                    FS(1, F(28) * F(1));
                } else {
                    FMR(1, 27);
                }
                if (CMPS(R(26), 1) != 0) {
                    LFS(0, R(25) + 88);
                    FS(1, F(0) - F(1));
                } else {
                    LFS(0, R(25) + 88);
                    FS(1, F(1) + F(0));
                }
                R(3) = gm_u32(R(24) + BC_OWNER_POS);
                LFS(29, R(3) + 8);
                LFS(28, R(3) + 4);
                BL(0x8007460Cu, hle_getLoopPosX__10dScStage_cFf);
                STFS(R(28), 1);
                STFS(R(28) + 4, 28);
                STFS(R(28) + 8, 29);
                LFS(1, sp + 64);
                LFS(0, R(27) + 4);
                if (F_EQ(F(1), F(0))) {
                    NV_R(29, R(29) | 0x4u);
                }
                LFS(1, sp + 64);
                LFS(0, R(27) + 8);
                if (F_EQ(F(1), F(0))) {
                    NV_R(29, R(29) | 0x2u);
                }
                LFS(1, sp + 64);
                LFS(0, R(27) + 4);
                if (!F_EQ(F(1), F(0)) && (LFS(0, R(27) + 8), !F_EQ(F(1), F(0)))) {
                    NV_R(29, R(29) | 0x1u);
                }
            }
            LFS(1, R(27) + 8);
            R(3) = sp + 12;
            BL(0x8007466Cu, hle_fn_8006D120);   /* bc_addClamp8 */
            if (CMPS(R(3), 0) != 0) break;
            GM_LOOP();
        }
    }
    R(3) = R(29);
}
/* 0x80074AF0: (by use) on a dBc_c: calls bc_73070, fn_80080E40, bc_74470, fn_80081030 ...; reads
   PHYSICS_GLOBALLISTHEAD */
static void bc_74AF0(GM_CTX) {
    I2_FN(0x80074AF0u); R11_AT(144);
    const gptr sp = gm_frame_sp;
    FMR(30, 1);
    NV_R(22, R(4));
    NV_R(21, R(3));
    NV_R(23, R(5));
    R(4) = sp + 84;
    BL(0x80074B44u, hle_fn_80073070);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(21) + BC_OWNER_POS);
        NV_R(26, 0);
        NV_R(24, gm_u32(PHYSICS_GLOBALLISTHEAD));
        NV_R(30, 16);
        LFS(0, R(3) + 8);
        NV_R(28, 4);
        LFS(1, R(3) + 4);
        NV_R(29, 64);
        LFS(2, R(3));
        NV_R(31, 1);
        STFS(sp + 72, 2);
        NV_R(20, D_80427948);
        LFS(31, F_0_5_BC8C);
        STFS(sp + 76, 1);
        LFS(27, F_0_BC40);
        STFS(sp + 80, 0);
        LFS(29, F_0_9);
        LFS(28, F_1_BC68);
        for (;;) {
            if (CMPS(R(24), 0) == 0) break;
            GM_LOOP();
            R(3) = R(24);
            R(4) = R(21);
            R(5) = R(22);
            R(6) = R(23) & 0xFFu;
            BL(0x80074BB4u, hle_fn_80080E40);
            if (CMPS(R(3), 0) != 0) {
                LFS(3, sp + 92);
                FMR(1, 30);
                LFS(2, sp + 76);
                R(3) = R(21);
                LFS(0, sp + 88);
                R(4) = R(24);
                FS(4, F(3) + F(2));
                FS(3, F(0) + F(2));
                LFS(2, sp + 84);
                LFS(0, sp + 72);
                R(5) = R(23);
                STFS(sp + 64, 3);
                FS(0, F(2) + F(0));
                STFS(sp + 68, 4);
                R(6) = sp + 24;
                R(7) = sp + 36;
                STFS(sp + 60, 0);
                STFS(sp + 24, 0);
                STFS(sp + 28, 3);
                STFS(sp + 32, 4);
                BL(0x80074C10u, hle_fn_80074470);
                NV_R(27, R(3));
                if (CMPS(R(3), 0) != 0) {
                    LFS(1, R(24) + 96);
                    NV_R(25, 0);
                    LFS(0, R(24) + 112);
                    LFS(2, R(24) + 100);
                    FS(1, F(1) + F(0));
                    LFS(0, R(24) + 116);
                    FS(0, F(2) + F(0));
                    STFS(sp + 8, 1);
                    FS(2, F(1) * F(31));
                    STFS(sp + 56, 27);
                    FS(1, F(0) * F(31));
                    FS(3, F(2) + F(30));
                    STFS(sp + 12, 0);
                    STFS(sp + 48, 3);
                    STFS(sp + 52, 1);
                    R(4) = gm_u32(R(24) + 204);
                    STFS(sp + 16, 2);
                    STFS(sp + 20, 1);
                    if (CMPU(R(0) = R(4) - 5, 2) > 0) {
                        R(0) = R(3) & 0x8u;
                        CR0(ctx, R(0));
                        SLW(25, 28, 23);
                        SLW(0, 29, 23);
                        NV_R(25, R(25) | R(0));
                        if (!CR_BIT(ctx, 2)) {
                            SLW(0, 30, 23);
                            NV_R(25, R(25) | R(0));
                        }
                        if (CMPS(R(0) = R(22) & 0x8000000u, 0) == 0
                            || (R(0) = gm_u32(R(24) + 208), CMPS(R(0) = R(0) & 0x20u, 0) == 0)) {
                            if (CMPS(R(0) = R(22) & 0x4000u, 0) == 0
                                || (R(0) = gm_u32(R(24) + 208), CMPS(R(0) = R(0) & 0x40u, 0) == 0)) {
                                R(0) = gm_u32(R(24) + 208);
                                if (CMPS(R(0) = R(0) & 0x200u, 0) != 0 && CMPS(R(0) = R(22) & 0x100000u, 0) != 0) {
                                    R(0) = gm_u32(R(24) + 216);
                                    NV_R(25, R(25) | 0x200u);
                                    R(0) = R(0) | 0x20u;
                                    gm_set_u32(R(24) + 216, R(0));
                                }
                                R(0) = gm_u32(R(24) + 208);
                                if (CMPS(R(0) = R(0) & 0x100u, 0) != 0 && CMPS(R(0) = R(22) & 0xC00000u, 0) != 0) {
                                    R(0) = gm_u32(R(24) + 216);
                                    NV_R(25, R(25) | 0x100u);
                                    R(0) = R(0) | 0x8u;
                                    gm_set_u32(R(24) + 216, R(0));
                                }
                                R(0) = gm_u32(R(24) + 208);
                                if (CMPS(R(0) = R(0) & 0x80u, 0) != 0) {
                                    if (CMPS(R(0) = R(22) & 0x800000u, 0) == 0) {
                                        if (CMPS(R(0) = R(22) & 0x400000u, 0) != 0) {
                                            R(0) = gm_u32(R(24) + 216);
                                            NV_R(25, R(25) | 0x200u);
                                            R(0) = R(0) | 0x20u;
                                            gm_set_u32(R(24) + 216, R(0));
                                        }
                                    } else {
                                        R(0) = gm_u32(R(24) + 216);
                                        NV_R(25, R(25) | 0x100u);
                                        R(0) = R(0) | 0x8u;
                                        gm_set_u32(R(24) + 216, R(0));
                                    }
                                }
                                R(0) = gm_u32(R(24) + 208);
                                if (CMPS(R(0) = R(0) & 0x400u, 0) != 0 && CMPS(R(0) = R(22) & 0x2000000u, 0) != 0) {
                                    R(0) = gm_u32(R(24) + 216);
                                    NV_R(25, R(25) | 0x100u);
                                    R(0) = R(0) | 0x8u;
                                    gm_set_u32(R(24) + 216, R(0));
                                }
                                SLW(3, 31, 23);
                                NV_R(25, R(25) | R(3));
                                if (CMPS(R(0) = R(22) & 0x10000000u, 0) != 0 && CMPS(R(0) = R(25) & 0x100u, 0) != 0) {
                                    NV_R(25, R(25) & ~R(3));
                                }
                                R(3) = R(24);
                                R(4) = R(22);
                                BL(0x80074DC8u, hle_fn_80081030);
                                if (CMPS(R(3), 0) != 0) {
                                    if (CMPS(R(23), 0) == 0) {
                                        LFS(1, sp + 36);
                                        LFS(0, sp + 60);
                                        FS(1, F(29) + F(1));
                                        FS(1, F(0) - F(1));
                                        if (F_GE(F(1), F(27))) {
                                            LFS(0, sp + 72);
                                            FS(0, F(0) - F(1));
                                            STFS(sp + 72, 0);
                                        }
                                    } else {
                                        LFS(1, sp + 36);
                                        LFS(0, sp + 60);
                                        FS(1, F(1) - F(28));
                                        FS(1, F(0) - F(1));
                                        if (F_LE(F(1), F(27))) {
                                            LFS(0, sp + 72);
                                            FS(0, F(0) - F(1));
                                            STFS(sp + 72, 0);
                                        }
                                    }
                                }
                                R(0) = gm_u8(R(21) + BC_RIDE_PLR_NO);
                                if (CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) != 0) {
                                    R(0) = R(25) | 0x1000u;
                                    if (CMPS(R(27), 2) == 0) {
                                        R(0) = R(25) | 0x800u;
                                    }
                                    NV_R(25, R(0));
                                }
                            } else {
                                R(0) = gm_u32(R(24) + 216);
                                NV_R(25, 256);
                                R(0) = R(0) | 0x2u;
                                gm_set_u32(R(24) + 216, R(0));
                            }
                        } else {
                            R(0) = gm_u32(R(24) + 216);
                            NV_R(25, 256);
                            R(0) = R(0) | 0x4u;
                            gm_set_u32(R(24) + 216, R(0));
                        }
                        if (CMPS(R(0) = gm_u32(R(21) + BC_OWNER), 0) != 0) {
                            R(0) = R(23) << 2;
                            gm_set_u32(R(21) + BC_CTR_WALL, R(24));
                            R(3) = R(21) + R(0);
                            gm_set_u32(R(3) + 100, R(24));
                        }
                    } else {
                        R(3) = R(21);
                        R(4) = R(24);
                        R(6) = R(22);
                        R(5) = sp + 48;
                        BL(0x80074C84u, hle_fn_80074FF0);   /* bc_hitCtrUnit */
                    }
                    R(0) = gm_u8(R(21) + BC_RIDE_PLR_NO);
                    NV_R(26, R(26) | R(25));
                    NV_R(25, gm_u32(R(21) + BC_OWNER));
                    if (CMPS(R(3) = (uint32_t)(int8_t)R(0), -1) != 0 && CMPS(R(27), 2) == 0) {
                        BL(0x80074E90u, hle_getPlayer__9daPyMng_cFi);
                        NV_R(25, R(3));
                    }
                    if (CMPS(R(25), 0) != 0) {
                        R(3) = gm_u32(R(24) + 204);
                        R(0) = R(3) - 1;
                        R(4) = R(3) - 2;
                        R(3) = cntlzw(R(3));
                        R(0) = cntlzw(R(0));
                        R(4) = cntlzw(R(4));
                        R(3) = R(3) >> 5;
                        R(0) = R(0) >> 5;
                        R(4) = R(4) >> 5;
                        R(0) = R(3) | R(0);
                        if (CMPS(R(0) = R(4) | R(0), 0) != 0
                            && (R(3) = R(24),
                                R(4) = R(25),
                                R(5) = R(23) & 0xFFu,
                                BL(0x80074EDCu, hle_fn_80080D80),
                                CMPS(R(3), 0) != 0)) {
                            R(12) = gm_u32(R(25) + 96);
                            R(3) = R(25);
                            R(4) = R(24);
                            R(12) = gm_u32(R(12) + 104);
                            VCALL(12, 0x80074EFCu);
                            if (CMPS(R(3), 0) != 0) {
                                R(0) = (R(23) << 2) & 0x4u;
                                R(3) = gm_u8(R(25) + 842);
                                R(0) = gm_u32(R(20) + R(0));
                                R(0) = R(0) & 0xFFu;
                                R(0) = R(3) | R(0);
                                gm_set_u8(R(25) + 842, R(0));
                            }
                        }
                        if (CMPS(R(12) = gm_u32(R(24) + 72), 0) != 0) {
                            R(4) = R(25);
                            R(5) = R(23) & 0xFFu;
                            R(3) = gm_u32(R(24));
                            VCALL(12, 0x80074F3Cu);
                        }
                    }
                }
            }
            NV_R(24, gm_u32(R(24) + 4));
        }
        if (CMPS(R(26), 0) != 0) {
            R(3) = gm_u32(R(21) + BC_OWNER_POS);
            LFS(1, R(3));
            BL(0x80074F5Cu, hle_getLoopPosX__10dScStage_cFf);
            LFS(0, F_8_BC44);
            LFS(2, sp + 72);
            FS(0, F(0) + F(1));
            if (F_GE(F(2), F(0))) {
                STFS(sp + 72, 0);
            }
            LFS(0, F_8_BC44);
            LFS(2, sp + 72);
            FS(0, F(1) - F(0));
            if (F_LE(F(2), F(0))) {
                STFS(sp + 72, 0);
            }
            R(3) = gm_u32(R(21) + BC_OWNER_POS);
            LFS(0, sp + 72);
            STFS(R(3), 0);
            LFS(0, sp + 76);
            R(3) = gm_u32(R(21) + BC_OWNER_POS);
            STFS(R(3) + 4, 0);
        }
        R(3) = R(26);
    } else {
        R(3) = 0;
    }
}
/* 0x80074FF0: (by use) bool: a block object hit from below */
static void bc_hitCtrUnit(GM_CTX) {
    I2_FN(0x80074FF0u);
    R(7) = R(5);
    R(5) = 0;
    NV_R(31, R(4));
    if (CMPS(R(0) = gm_u32(R(4) + 204), 6) == 0) {
        R(5) = 2;
    }
    if (CMPS(R(0), 7) == 0) {
        R(5) = 4;
    }
    R(4) = 2;
    R(8) = 0;
    BL(0x80075034u, hle_fn_8006D170);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(31) + 216);
        R(3) = 1;
        gm_set_u32(R(31) + 212, R(3));
        R(3) = 1;
        R(0) = R(0) | 0x1u;
        gm_set_u32(R(31) + 216, R(0));
    }
}
/* 0x80075070: clearBgcSaveAll__5dBc_cFv */
static void bc_clearBgcSaveAll(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + BC_CTR_HEAD, R(0));
    gm_set_u32(R(3) + BC_CTR_FOOT, R(0));
    gm_set_u32(R(3) + BC_CTR_WALL, R(0));
    gm_set_u32(R(3) + BC_CTR_WALLS, R(0));
    gm_set_u32(R(3) + BC_CTR_WALLS + 4, R(0));
}
/* 0x80075090: checkLink__5dBc_cFv */
static void bc_checkLink(GM_CTX) {
    I2_FN(0x80075090u);
    R(5) = 0;
    R(0) = 0;
    NV_R(28, R(3));
    gm_set_u32(R(3) + BC_TRIGGERED_HEAD_SENSOR, R(0));
    if (CMPS(R(4) = gm_u32(R(3) + BC_CTR_HEAD), 0) != 0 && CMPU(R(0) = gm_u8(R(4) + CTR_DC), 1) == 0) {
        R(0) = gm_u32(R(4) + CTR_TRIGGERED_HEAD);
        gm_set_u32(R(3) + BC_TRIGGERED_HEAD_SENSOR, R(0));
        R(4) = gm_u32(R(3) + BC_CTR_HEAD);
        gm_set_u32(R(4) + CTR_TRIGGERED_HEAD, R(3));
    }
    gm_set_u32(R(3) + BC_TRIGGERED_FOOT_SENSOR, R(5));
    if (CMPS(R(4) = gm_u32(R(3) + BC_CTR_FOOT), 0) != 0 && CMPU(R(0) = gm_u8(R(4) + CTR_DC), 1) == 0) {
        R(0) = gm_u32(R(4) + CTR_TRIGGERED_FOOT);
        gm_set_u32(R(3) + BC_TRIGGERED_FOOT_SENSOR, R(0));
        R(4) = gm_u32(R(3) + BC_CTR_FOOT);
        gm_set_u32(R(4) + CTR_TRIGGERED_FOOT, R(3));
    }
    gm_set_u32(R(3) + BC_TRIGGERED_WALL_SENSOR, R(5));
    R(0) = 0;
    gm_set_u32(R(3) + BC_TRIGGERED_WALL_SENSORS_LR, R(0));
    NV_R(31, R(28));
    NV_R(29, 0);
    gm_set_u32(R(3) + BC_LINK_W, R(0));
    gm_set_u32(R(3) + BC_TRIGGERED_WALL_SENSORS_LR + 4, R(0));
    gm_set_u32(R(3) + BC_LINK_W + 4, R(0));
    for (;;) {
        if (CMPS(R(30) = gm_u32(R(31) + 100), 0) != 0
            && CMPU(R(0) = gm_u8(R(30) + 220), 1) == 0
            && (R(5) = gm_u32(R(30) + 20),
                R(3) = R(28),
                R(4) = R(30),
                BL(0x8007517Cu, hle_fn_800751C0),
                CMPS(R(3), 0) != 0)) {
            gm_set_u32(R(30) + 20, R(28));
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(29), 2) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(28);
    BL(0x800751A0u, hle_clearBgcSaveAll__5dBc_cFv);
}
/* 0x800751C0: (by use) bool: a wall link added (two at most) */
static void bc_setLinkW(GM_CTX) {
    if (CMPU(R(0) = gm_u32(R(3) + BC_LINK_W), R(4)) != 0) {
        if (CMPU(R(0) = gm_u32(R(3) + BC_LINK_W + 4), R(4)) != 0) {
            R(0) = 2;
            R(6) = R(3);
            R(7) = 0;
            ctx->ctr = R(0);
            for (;;) {
                if (CMPS(R(0) = gm_u32(R(6) + 120), 0) == 0) break;
                R(6) = R(6) + 4;
                R(7) = R(7) + 1;
                if (--ctx->ctr == 0) {
                    R(3) = 0;
                    return;
                }
                GM_LOOP();
            }
            R(0) = R(7) << 2;
            R(6) = R(3) + R(0);
            R(3) = 1;
            gm_set_u32(R(6) + 120, R(5));
            gm_set_u32(R(6) + 128, R(4));
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x80075230: dBc_c *dBc_c::getLinkW(dBg_ctr_c *) */
static void bc_getLinkW(GM_CTX) {
    R(0) = 2;
    R(5) = R(3);
    R(6) = 0;
    ctx->ctr = R(0);
    for (;;) {
        if (CMPU(R(0) = gm_u32(R(5) + 128), R(4)) == 0) break;
        R(5) = R(5) + 4;
        R(6) = R(6) + 1;
        if (--ctx->ctr == 0) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
    }
    R(0) = R(6) << 2;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 120);
}
/* 0x80075270: checkWater__5dBc_cFffUcPf */
static void bc_checkWater(GM_CTX) {
    I2_FN(0x80075270u);
    const gptr sp = gm_frame_sp;
    R(0) = 0;
    FMR(29, 2);
    FMR(28, 1);
    NV_R(31, R(4));
    NV_R(29, R(3));
    gm_set_u32(D_80429DAC, R(0));
    R(6) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(5) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    if ((CMPU(R(0) = gm_u8(R(6) + 4620), 7) == 0 && CMPU(R(0) = gm_u8(R(6) + 4621), 2) == 0)
        || (CMPU(R(0) = gm_u8(R(6) + 4620), 7) == 0 && CMPU(R(0) = gm_u8(R(6) + 4621), 23) == 0 && CMPU(R(0) = gm_u8(R(6) + 4622), 3) == 0)) {
        if (CMPS(R(4), 0) != 0) {
            LFS(3, R(5) + 56);
            LFS(0, F_0_125_BC64);
            FS(1, F(1) - F(3));
            FS(0, F(1) * F(0));
            FCTIWZ(0, 0);
            STFD(sp + 32, 0);
            if (CMPU(R(0) = gm_u32(sp + 36), 79) <= 0) {
                R(3) = gm_u32(DBG_C_M_BG_P);
                R(0) = R(0) << 2;
                R(3) = R(3) + 0x90000u;
                R(3) = R(3) + R(0);
                LFS(0, R(3) - 308);
                STFS(R(4), 0);
                if (F_GE(F(0), F(2))) {
                    R(3) = 3;
                    return;
                }
            }
        }
        R(3) = 0;
    } else {
        R(3) = gm_u32(DBG_C_M_BG_P);
        R(3) = R(3) + 0x90000u;
        LFS(0, R(3) - 316);
        if (!F_GE(F(0), F(2))) {
            STFS(sp + 24, 1);
            R(8) = R(29);
            R(3) = gm_u32(DWATERENTRYMNG_C_M_INSTANCE);
            R(4) = sp + 24;
            STFS(sp + 28, 2);
            R(5) = sp + 16;
            R(6) = sp + 12;
            R(7) = sp + 8;
            BL(0x800753BCu, queryPosition__15dWaterManager_cFP7Point2dP7Point2dPfPsi_800EB930);
            if (CMPS(R(30) = (uint32_t)(int8_t)R(3), -1) != 0) {
                LFS(30, F_1_BC68);
                LFS(0, sp + 12);
                FS(0, F(30) + F(0));
                STFS(sp + 28, 0);
                for (;;) {
                    R(3) = gm_u32(DWATERENTRYMNG_C_M_INSTANCE);
                    R(8) = R(29);
                    R(4) = sp + 24;
                    R(6) = sp + 12;
                    R(5) = 0;
                    R(7) = 0;
                    BL(0x80075404u, queryPosition__15dWaterManager_cFP7Point2dP7Point2dPfPsi_800EB930);
                    R(0) = (uint32_t)(int8_t)R(3);
                    if (CMPS(R(30), R(0)) != 0) break;
                    GM_LOOP();
                    LFS(0, sp + 12);
                    FS(0, F(30) + F(0));
                    STFS(sp + 28, 0);
                }
                if (CMPS(R(31), 0) != 0) {
                    LFS(0, sp + 12);
                    STFS(R(31), 0);
                }
                if (CMPU(R(0) = R(30) - 3, 2) <= 0) {
                    LFS(1, sp + 16);
                    R(5) = D_80429DB0;
                    LFS(0, sp + 20);
                    R(0) = 2;
                    R(4) = (uint32_t)(int32_t)gm_s16(sp + 8);
                    R(3) = 2;
                    STFS(D_80429DB0, 1);
                    STFS(D_80429DB0 + 4, 0);
                    gm_set_u16(D_80429DB8, R(4));
                    gm_set_u32(D_80429DAC, R(0));
                    return;
                }
                if (CMPS(R(30), 0) == 0) {
                    R(3) = 1;
                    return;
                }
                if (CMPS(R(30), 1) == 0) {
                    R(3) = 3;
                    return;
                }
                if (CMPS(R(30), 2) == 0) {
                    R(3) = 4;
                    return;
                }
            }
            FMR(1, 28);
            R(3) = R(29);
            FMR(2, 29);
            BL(0x8007549Cu, hle_getUnitType__5dBc_cFffUc);
            if (CMPS(R(0) = R(3) & 0x200u, 0) == 0) {
                R(3) = 0;
            } else {
                if (CMPS(R(31), 0) != 0) {
                    LFS(30, F_16_BC58);
                    LFS(31, F_0_BC40);
                    for (;;) {
                        if (!F_LT(F(29), F(31))) break;
                        GM_LOOP();
                        FS(29, F(29) + F(30));
                        R(3) = R(29);
                        FMR(1, 28);
                        FMR(2, 29);
                        BL(0x800754CCu, hle_getUnitType__5dBc_cFffUc);
                        if (CMPS(R(0) = R(3) & 0x200u, 0) == 0) break;
                    }
                    LFS(0, F_16_BC58);
                    R(0) = 0x43300000u;
                    gm_set_u32(sp + 40, R(0));
                    FS(0, F(29) - F(0));
                    LFD(1, D_I2F_BC48);
                    FCTIWZ(0, 0);
                    STFD(sp + 32, 0);
                    R(0) = gm_u32(sp + 36);
                    R(0) = R(0) & 0xFFF0u;
                    R(0) = 0u - R(0);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 44, R(0));
                    LFD(0, sp + 40);
                    FS(0, F(0) - F(1));
                    STFS(R(31), 0);
                }
                R(3) = 1;
            }
        } else {
            if (CMPS(R(4), 0) != 0) {
                STFS(R(4), 0);
            }
            R(3) = gm_u32(DBG_C_M_BG_P);
            R(3) = R(3) + 0x90000u;
            R(3) = gm_u8(R(3) + 44);
        }
    }
}
/* 0x80075560: (by use): calls queryPosition, getUnitType; reads DBG_C_M_BG_P, DWATERENTRYMNG_C_M_INSTANCE */
static void bc_75560(GM_CTX) {
    I2_FN(0x80075560u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_256);
    R(0) = 0;
    FS(30, F(2) - F(0));
    FMR(29, 2);
    FMR(28, 1);
    NV_R(31, 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(5) = gm_u32(DBG_C_M_BG_P);
    gm_set_u32(D_80429DAC, R(0));
    R(5) = R(5) + 0x90000u;
    if (CMPS(R(0) = gm_u8(R(5) + 44), 0) != 0 && (LFS(0, R(5) - 316), F_LT(F(30), F(0)))) {
        FMR(30, 0);
        NV_R(31, R(0));
    }
    STFS(sp + 24, 1);
    LFS(31, F_16_BC58);
    STFS(sp + 28, 2);
    for (;;) {
        LFS(0, sp + 28);
        if (!F_GT(F(0), F(30))) break;
        GM_LOOP();
        R(3) = gm_u32(DWATERENTRYMNG_C_M_INSTANCE);
        R(8) = R(29);
        R(4) = sp + 24;
        R(5) = sp + 16;
        R(6) = sp + 12;
        R(7) = sp + 8;
        BL(0x80075610u, queryPosition__15dWaterManager_cFP7Point2dP7Point2dPfPsi_800EB930);
        if (CMPS(R(3) = (uint32_t)(int8_t)R(3), -1) != 0) {
            if (CMPU(R(0) = R(3) - 3, 2) <= 0 || CMPU(R(3), 2) <= 0) {
                LFS(1, sp + 16);
                R(4) = D_80429DB0;
                LFS(0, sp + 20);
                R(0) = 2;
                R(3) = (uint32_t)(int32_t)gm_s16(sp + 8);
                NV_R(31, 2);
                STFS(D_80429DB0, 1);
                STFS(D_80429DB0 + 4, 0);
                gm_set_u16(D_80429DB8, R(3));
                gm_set_u32(D_80429DAC, R(0));
            }
            LFS(30, sp + 12);
            break;
        }
        LFS(0, sp + 28);
        FS(0, F(0) - F(31));
        STFS(sp + 28, 0);
    }
    LFS(31, F_16_BC58);
    for (;;) {
        if (!F_GT(F(29), F(30))) break;
        GM_LOOP();
        FMR(1, 28);
        R(3) = R(29);
        FMR(2, 29);
        BL(0x80075690u, hle_getUnitType__5dBc_cFffUc);
        if (CMPS(R(0) = R(3) & 0x200u, 0) != 0) {
            FCTIWZ(0, 29);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 40, R(0));
            NV_R(31, 1);
            LFD(1, D_I2F_BC48);
            STFD(sp + 32, 0);
            R(0) = gm_u32(sp + 36);
            R(0) = R(0) & 0xFFF0u;
            R(0) = 0u - R(0);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 44, R(0));
            LFD(0, sp + 40);
            FS(30, F(0) - F(1));
            break;
        }
        FS(29, F(29) - F(31));
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        if (CMPS(R(30), 0) != 0) {
            STFS(R(30), 30);
        }
        if (CMPS(R(31), 2) != 0) {
            R(0) = 0;
            gm_set_u32(D_80429DAC, R(0));
        }
        R(3) = R(31);
    }
}
/* 0x80075750: getAirWaterHitPos__5dBc_cFP7mVec2_c */
static void bc_getAirWaterHitPos(GM_CTX) {
    if (CMPS(R(0) = gm_u32(D_80429DAC), 2) != 0) {
        R(3) = 0;
    } else {
        LFS(0, D_80429DB0);
        R(4) = D_80429DB0;
        STFS(R(3), 0);
        LFS(0, D_80429DB0 + 4);
        STFS(R(3) + 4, 0);
        R(3) = 1;
    }
}
/* 0x80075780: getAirWaterHitAngle__5dBc_cFPs */
static void bc_getAirWaterHitAngle(GM_CTX) {
    if (CMPS(R(0) = gm_u32(D_80429DAC), 2) != 0) {
        R(3) = 0;
    } else {
        R(0) = (uint32_t)(int32_t)gm_s16(D_80429DB8);
        gm_set_u16(R(3), R(0));
        R(3) = 1;
    }
}
/* 0x800757B0: checkGround__5dBc_cFPC7mVec3_cPfUcUcSc */
static void bc_checkGround_757B0(GM_CTX) {
    R(9) = R(5);
    R(8) = R(6);
    R(0) = R(7);
    R(5) = 0;
    R(6) = R(9);
    R(7) = R(8);
    R(8) = (uint32_t)(int8_t)R(0);
    R(9) = 0;
    R(10) = 0;
    hle_checkGroundAngle__5dBc_cFPC7mVec3_cPfPsUcUcScPii(ctx, base);
}
/* 0x800757E0: checkGround__5dBc_cFPC7mVec3_cPfPiUcUcSc */
static void bc_checkGround_757E0(GM_CTX) {
    R(9) = R(5);
    R(8) = (uint32_t)(int8_t)R(8);
    R(5) = 0;
    R(10) = 0;
    hle_checkGroundAngle__5dBc_cFPC7mVec3_cPfPsUcUcScPii(ctx, base);
}
/* 0x80075800: checkGroundHalf__5dBc_cFPC7mVec3_cPfUcUc */
static void bc_checkGroundHalf(GM_CTX) {
    R(7) = R(6);
    R(6) = R(5);
    R(5) = 0;
    R(8) = -1;
    R(9) = 0;
    R(10) = 1;
    hle_checkGroundAngle__5dBc_cFPC7mVec3_cPfPsUcUcScPii(ctx, base);
}
/* 0x80075820: checkGroundAngle__5dBc_cFPC7mVec3_cPfPsUcUcScPii */
static void bc_checkGroundAngle(GM_CTX) {
    I2_FN(0x80075820u); R11_AT(160);
    const gptr sp = gm_frame_sp;
    LFS(2, R(3) + 4);
    R(11) = 0x43300000u;
    LFS(0, F_256);
    R(0) = 0;
    LFS(1, R(3) + 8);
    NV_R(20, R(4));
    LFS(3, R(3));
    FS(0, F(2) - F(0));
    gm_set_u32(sp + 64, R(11));
    NV_R(19, R(3));
    NV_R(21, R(5));
    NV_R(25, R(8));
    gm_set_u32(sp + 72, R(11));
    LFS(31, F_0_BC40);
    NV_R(22, R(6));
    gm_set_u16(sp + 8, R(0));
    NV_R(18, R(7));
    NV_R(23, R(9));
    NV_R(24, R(10));
    STFS(sp + 28, 3);
    R(3) = sp + 28;
    R(4) = sp + 12;
    R(5) = sp + 8;
    STFS(sp + 32, 2);
    R(8) = (uint32_t)(int8_t)R(8);
    NV_R(28, 0);
    NV_R(27, 0);
    STFS(sp + 36, 1);
    STFS(sp + 16, 3);
    STFS(sp + 24, 1);
    STFS(sp + 20, 0);
    BL(0x800758ECu, fn_800DAA10);
    if (CMPS(R(3), 0) != 0) {
        LFS(31, sp + 12);
        STFS(sp + 20, 31);
        NV_R(27, (uint32_t)(int32_t)gm_s16(sp + 8));
        if (CMPS(R(23), 0) != 0) {
            R(0) = 2;
            gm_set_u32(R(23), R(0));
        }
        NV_R(28, 1);
    }
    if (CMPS(R(0) = (uint32_t)(int8_t)R(25), -1) == 0) {
        LFS(0, F_0_BC40);
        R(5) = R(18);
        STFS(sp + 36, 0);
        R(6) = R(22);
        R(11) = gm_u32(sp + 28);
        R(3) = sp + 40;
        STFS(sp + 24, 0);
        R(4) = sp + 8;
        R(10) = gm_u32(sp + 32);
        R(9) = gm_u32(sp + 36);
        R(8) = gm_u32(sp + 16);
        R(7) = gm_u32(sp + 20);
        R(0) = gm_u32(sp + 24);
        gm_set_u32(sp + 40, R(11));
        gm_set_u32(sp + 44, R(10));
        gm_set_u32(sp + 48, R(9));
        gm_set_u32(sp + 52, R(8));
        gm_set_u32(sp + 56, R(7));
        gm_set_u32(sp + 60, R(0));
        BL(0x80075970u, hle_fn_800766F0);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, sp + 52);
            LFS(1, sp + 56);
            LFS(0, sp + 60);
            STFS(sp + 16, 2);
            LFS(31, sp + 56);
            STFS(sp + 20, 1);
            NV_R(27, (uint32_t)(int32_t)gm_s16(sp + 8));
            STFS(sp + 24, 0);
            if (CMPS(R(23), 0) != 0) {
                R(0) = 1;
                gm_set_u32(R(23), R(0));
            }
            NV_R(28, 1);
        }
    }
    LFS(30, R(19));
    NV_R(30, (uint32_t)(int8_t)R(25));
    LFS(29, R(19) + 4);
    NV_R(18, 0);
    LFS(28, sp + 20);
    NV_R(31, 0x90000u);
    LFD(25, D_I2F_BC48);
    LFS(26, F_4);
    LFS(27, F_8_BC44);
    for (;;) {
        if (!F_LE(F(28), F(29))) break;
        GM_LOOP();
        FMR(1, 30);
        R(3) = R(22);
        FMR(2, 29);
        BL(0x800759E4u, hle_getUnitType__5dBc_cFffUc);
        FMR(1, 30);
        NV_R(29, R(3));
        FMR(2, 29);
        R(3) = R(22);
        BL(0x800759F8u, hle_getUnitKind__5dBc_cFffUc);
        FNEG(0, 29);
        NV_R(25, 0);
        FCTIWZ(0, 0);
        STFD(sp + 80, 0);
        R(0) = gm_u32(sp + 84);
        NV_R(26, R(0) & 0xFFF0u);
        if (CMPS(R(24), 1) == 0 && CMPS(R(0) = R(29) & 0x8000u, 0) != 0) {
            NV_R(25, 1);
        }
        if (CMPS(R(30), -1) == 0 || (R(0) = (R(3) >> 16) & 0xFFu, CMPS(R(30), R(0)) == 0)) {
            if (CMPS(R(0) = R(29) & 0x20u, 0) != 0) {
                LFS(5, F_4096);
                LFS(0, R(19));
                R(0) = (R(3) << 3) & 0x7F8u;
                R(4) = D_802EF3F0;
                LFD(4, D_I2F_BC48);
                FS(3, F(5) * F(0));
                LFS(0, R(4) + R(0));
                R(4) = R(4) + R(0);
                LFD(1, D_U2F);
                FS(2, F(5) * F(0));
                LFS(0, R(4) + 4);
                FCTIWZ(3, 3);
                FCTIWZ(2, 2);
                R(4) = R(3) & 0xFFu;
                STFD(sp + 80, 3);
                R(0) = gm_u32(sp + 84);
                STFD(sp + 88, 2);
                R(0) = R(0) & 0xFFFFu;
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 76, R(0));
                R(0) = gm_u32(sp + 92);
                LFD(2, sp + 72);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 68, R(0));
                FS(2, F(2) - F(4));
                LFD(3, sp + 64);
                FS(3, F(3) - F(4));
                gm_set_u32(sp + 68, R(26));
                FS(2, F(2) * F(0));
                LFD(0, sp + 64);
                FS(2, F(3) + F(2));
                FS(1, F(0) - F(1));
                FCTIWZ(0, 2);
                STFD(sp + 96, 0);
                R(0) = gm_u32(sp + 100);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 76, R(0));
                LFD(0, sp + 72);
                FS(0, F(0) - F(4));
                FS(0, F(0) / F(5));
                FS(0, F(1) + F(0));
                FNEG(2, 0);
                if (CMPS(R(25), 1) == 0
                    && (LFS(0, F_4), LFS(1, R(19) + 4), FS(0, F(2) - F(0)), F_LT(F(1), F(0)))) break;
                R(0) = R(4) << 1;
                R(3) = D_802EF548;
                FMR(31, 2);
                NV_R(27, (uint32_t)(int32_t)gm_s16(R(3) + R(0)));
                if (CMPS(R(23), 0) != 0) {
                    R(0) = 0;
                    gm_set_u32(R(23), R(0));
                }
                NV_R(28, 1);
                break;
            }
            R(0) = 0x00088899u;
            if (CMPS(R(0) = R(29) & R(0), 0) != 0) {
                FMR(1, 30);
                R(3) = R(22);
                FMR(2, 29);
                BL(0x80075B50u, hle_fn_80070A40);
                if (CMPS(R(3), 0) == 0) {
                    FNEG(0, 29);
                    FCTIWZ(0, 0);
                    STFD(sp + 96, 0);
                    R(0) = gm_u32(sp + 100);
                    R(0) = R(0) & 0xFFF8u;
                    R(0) = 0u - R(0);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 68, R(0));
                    LFD(0, sp + 64);
                    FS(2, F(0) - F(25));
                    if (CMPS(R(25), 1) != 0 || (FS(0, F(2) - F(26)), LFS(1, R(19) + 4), !F_LT(F(1), F(0)))) {
                        FMR(31, 2);
                        NV_R(27, 0);
                        if (CMPS(R(23), 0) != 0) {
                            gm_set_u32(R(23), R(18));
                        }
                        NV_R(28, 1);
                    }
                } else if (CMPS(R(3), 2) == 0) {
                    R(0) = 0u - R(26);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 76, R(0));
                    LFD(0, sp + 72);
                    FS(2, F(0) - F(25));
                    if (CMPS(R(25), 1) != 0 || (FS(0, F(2) - F(26)), LFS(1, R(19) + 4), !F_LT(F(1), F(0)))) {
                        FMR(31, 2);
                        NV_R(27, 0);
                        if (CMPS(R(23), 0) != 0) {
                            gm_set_u32(R(23), R(18));
                        }
                        NV_R(28, 1);
                    }
                }
                if (CMPS(R(28), 1) == 0) break;
            }
        }
        FS(29, F(29) - F(27));
    }
    if (CMPS(R(28), 0) == 0) {
        R(3) = 0;
    } else {
        if (CMPS(R(20), 0) != 0) {
            STFS(R(20), 31);
        }
        if (CMPS(R(21), 0) != 0) {
            gm_set_u16(R(21), R(27));
        }
        R(3) = 1;
    }
}
/* 0x80075CA0: checkTenjou__5dBc_cFPC7mVec3_cPfUcUc */
static void bc_checkTenjou(GM_CTX) {
    I2_FN(0x80075CA0u); R11_AT(128);
    const gptr sp = gm_frame_sp;
    LFS(3, R(3) + 4);
    R(0) = 0x43300000u;
    LFS(0, F_256);
    NV_R(28, R(3));
    LFS(2, R(3) + 8);
    NV_R(29, R(4));
    FS(1, F(3) + F(0));
    LFS(0, F_0_BC40);
    LFS(4, R(3));
    NV_R(30, R(5));
    gm_set_u32(sp + 56, R(0));
    gm_set_u32(sp + 64, R(0));
    STFS(sp + 20, 4);
    STFS(sp + 24, 3);
    STFS(sp + 28, 2);
    STFS(sp + 8, 4);
    STFS(sp + 16, 2);
    STFS(sp + 12, 1);
    if (F_GE(F(1), F(0))) {
        STFS(sp + 12, 0);
    }
    LFS(29, F_0_BC40);
    R(5) = R(6);
    STFS(sp + 28, 29);
    R(6) = R(30);
    R(11) = gm_u32(sp + 20);
    R(3) = sp + 32;
    STFS(sp + 16, 29);
    NV_R(31, 0);
    R(10) = gm_u32(sp + 24);
    R(4) = 0;
    R(9) = gm_u32(sp + 28);
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(sp + 32, R(11));
    gm_set_u32(sp + 36, R(10));
    gm_set_u32(sp + 40, R(9));
    gm_set_u32(sp + 44, R(8));
    gm_set_u32(sp + 48, R(7));
    gm_set_u32(sp + 52, R(0));
    BL(0x80075D90u, hle_fn_800766F0);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, sp + 44);
        NV_R(31, 1);
        LFS(1, sp + 48);
        LFS(0, sp + 52);
        STFS(sp + 8, 2);
        LFS(29, sp + 48);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
    }
    LFS(28, R(28));
    LFS(27, R(28) + 4);
    LFS(26, sp + 12);
    LFD(30, D_I2F_BC48);
    LFS(31, F_8_BC44);
    for (;;) {
        if (!F_GE(F(26), F(27))) break;
        GM_LOOP();
        FMR(1, 28);
        R(3) = R(30);
        FMR(2, 27);
        BL(0x80075DE0u, hle_getUnitType__5dBc_cFffUc);
        FMR(1, 28);
        NV_R(27, R(3));
        FMR(2, 27);
        R(3) = R(30);
        BL(0x80075DF4u, hle_getUnitKind__5dBc_cFffUc);
        FNEG(0, 27);
        R(0) = R(27) & 0x40u;
        CR0(ctx, R(0));
        FCTIWZ(0, 0);
        STFD(sp + 72, 0);
        R(0) = gm_u32(sp + 76);
        NV_R(26, R(0) & 0xFFF0u);
        if (!CR_BIT(ctx, 2)) {
            LFS(5, F_4096);
            LFS(0, R(28) + 4);
            R(0) = (R(3) << 3) & 0x7F8u;
            R(4) = D_802EF488;
            LFD(4, D_I2F_BC48);
            FS(3, F(5) * F(0));
            LFS(0, R(4) + R(0));
            R(3) = R(4) + R(0);
            LFD(1, D_U2F);
            FS(2, F(5) * F(0));
            LFS(0, R(3) + 4);
            FCTIWZ(3, 3);
            NV_R(31, 1);
            FCTIWZ(2, 2);
            STFD(sp + 72, 3);
            R(0) = gm_u32(sp + 76);
            STFD(sp + 80, 2);
            R(0) = R(0) & 0xFFFFu;
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 68, R(0));
            R(0) = gm_u32(sp + 84);
            LFD(2, sp + 64);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 60, R(0));
            FS(2, F(2) - F(4));
            LFD(3, sp + 56);
            FS(3, F(3) - F(4));
            gm_set_u32(sp + 60, R(26));
            FS(2, F(2) * F(0));
            LFD(0, sp + 56);
            FS(2, F(3) + F(2));
            FS(1, F(0) - F(1));
            FCTIWZ(0, 2);
            STFD(sp + 88, 0);
            R(0) = gm_u32(sp + 92);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 68, R(0));
            LFD(0, sp + 64);
            FS(0, F(0) - F(4));
            FS(0, F(0) / F(5));
            FS(0, F(1) + F(0));
            FNEG(29, 0);
            break;
        }
        if (CMPS(R(0) = R(27) & 0x4899u, 0) != 0) {
            FMR(1, 28);
            R(3) = R(30);
            FMR(2, 27);
            BL(0x80075ED8u, hle_fn_80070A40);
            if (CMPS(R(3), 0) == 0) {
                FNEG(0, 27);
                NV_R(31, 1);
                FCTIWZ(0, 0);
                STFD(sp + 88, 0);
                R(0) = gm_u32(sp + 92);
                R(3) = R(0) & 0xFFF8u;
                R(0) = R(3) + 8;
                R(0) = 0u - R(0);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 60, R(0));
                LFD(0, sp + 56);
                FS(29, F(0) - F(30));
            } else if (CMPS(R(3), 2) == 0) {
                R(0) = R(26) + 16;
                NV_R(31, 1);
                R(0) = 0u - R(0);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 68, R(0));
                LFD(0, sp + 64);
                FS(29, F(0) - F(30));
            }
            if (CMPS(R(31), 1) == 0) break;
        }
        FS(27, F(27) + F(31));
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        LFS(0, sp + 24);
        if (F_LT(F(29), F(0))) {
            FMR(29, 0);
        }
        if (CMPS(R(29), 0) != 0) {
            STFS(R(29), 29);
        }
        R(3) = 1;
    }
}
/* 0x80075FD0: checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c */
static void bc_checkWall_75FD0(GM_CTX) {
    I2_FN(0x80075FD0u); R11_AT(224);
    const gptr sp = gm_frame_sp;
    LFS(29, F_0_BC40);
    NV_R(20, R(5));
    LFS(0, R(3) + 4);
    R(5) = R(7);
    LFS(1, R(3));
    NV_R(19, R(3));
    LFS(2, R(4) + 4);
    NV_R(22, R(8));
    LFS(3, R(4));
    NV_R(21, R(6));
    STFS(sp + 76, 1);
    R(3) = sp + 112;
    NV_R(28, 0);
    NV_R(27, 0);
    STFS(sp + 80, 0);
    R(4) = 0;
    R(11) = gm_u32(sp + 76);
    STFS(sp + 64, 3);
    R(10) = gm_u32(sp + 80);
    STFS(sp + 68, 2);
    R(8) = gm_u32(sp + 64);
    STFS(sp + 84, 29);
    R(7) = gm_u32(sp + 68);
    STFS(sp + 72, 29);
    R(9) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 72);
    gm_set_u32(sp + 112, R(11));
    gm_set_u32(sp + 116, R(10));
    gm_set_u32(sp + 120, R(9));
    gm_set_u32(sp + 124, R(8));
    gm_set_u32(sp + 128, R(7));
    gm_set_u32(sp + 132, R(0));
    BL(0x800760A8u, hle_fn_800766F0);
    if (CMPS(R(3), 0) != 0) {
        LFS(3, sp + 124);
        NV_R(28, R(3));
        LFS(0, sp + 76);
        NV_R(27, 1);
        LFS(2, sp + 128);
        R(0) = 0;
        LFS(1, sp + 132);
        STFS(sp + 64, 3);
        LFS(29, sp + 124);
        STFS(sp + 68, 2);
        STFS(sp + 72, 1);
        if (F_EQ(F(0), F(3)) && (LFS(0, sp + 80), F_EQ(F(0), F(2))) && (LFS(0, sp + 84), F_EQ(F(0), F(1)))) {
            R(0) = 1;
        }
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(20), 0) != 0) {
                STFS(R(20), 29);
            }
            if (CMPS(R(22), 0) != 0) {
                gm_set_u32(R(22), R(3));
            }
            R(3) = 1;
            return;
        }
    }
    LFS(0, sp + 76);
    LFS(28, sp + 80);
    LFS(1, sp + 68);
    LFS(27, sp + 64);
    STFS(sp + 12, 0);
    FS(1, F(1) - F(28));
    FS(0, F(27) - F(0));
    R(3) = gm_u32(DBG_C_M_BG_P);
    FS(0, F(1) / F(0));
    FABS(0, 0);
    FRSP(30, 0);
    BL(0x80076158u, hle_fn_800789A0);
    R(3) = gm_u32(DBG_C_M_BG_P);
    FCTIWZ(0, 1);
    R(3) = R(3) + 0x90000u;
    STFD(sp + 136, 0);
    LFS(0, R(3) - 400);
    NV_R(24, gm_u32(sp + 140));
    NV_R(30, D_802EF488);
    FCTIWZ(0, 0);
    LFD(24, D_I2F_BC48);
    LFS(25, F_16_BC58);
    NV_R(26, R(24));
    STFD(sp + 144, 0);
    NV_R(29, D_802EF3F0);
    NV_R(23, gm_u32(sp + 148));
    NV_R(31, 0x43300000u);
    LFS(26, F_0_1);
    LFS(31, F_0_BC40);
    NV_R(25, R(23));
    for (;;) {
        LFS(0, sp + 12);
        if (F_EQ(F(0), F(27))) break;
        GM_LOOP();
        FMR(1, 27);
        LFS(2, F_1_BC68);
        R(3) = sp + 12;
        BL(0x800761BCu, fn_8015F470);
        LFS(0, sp + 12);
        R(3) = (uint32_t)(int16_t)R(24);
        FCTIWZ(0, 0);
        STFD(sp + 144, 0);
        R(0) = gm_u32(sp + 148);
        R(0) = (uint32_t)(int16_t)R(0);
        SRAWI(0, 0, 3);
        if (CMPS(R(3), R(0)) == 0) {
            FCTIWZ(0, 28);
            R(3) = (uint32_t)(int16_t)R(23);
            STFD(sp + 144, 0);
            R(0) = gm_u32(sp + 148);
            R(0) = (uint32_t)(int16_t)R(0);
            SRAWI(0, 0, 3);
            if (CMPS(R(3), R(0)) == 0) {
                FS(28, F(28) + F(30));
                continue;
            }
        }
        LFS(1, sp + 12);
        FCTIWZ(0, 28);
        FMR(2, 28);
        R(3) = R(21);
        FCTIWZ(3, 1);
        STFD(sp + 136, 0);
        STFD(sp + 144, 3);
        R(0) = gm_u32(sp + 140);
        R(4) = gm_u32(sp + 148);
        R(0) = (uint32_t)(int16_t)R(0);
        R(4) = (uint32_t)(int16_t)R(4);
        SRAWI(24, 4, 3);
        SRAWI(23, 0, 3);
        BL(0x80076238u, hle_fn_80070A40);
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(20), 0) != 0) {
                LFS(0, sp + 12);
                STFS(R(20), 0);
            }
            R(3) = 1;
            return;
        }
        if (CMPS(R(3), 2) == 0) {
            LFS(0, sp + 12);
            R(3) = (uint32_t)(int16_t)R(26);
            FCTIWZ(0, 0);
            STFD(sp + 144, 0);
            R(0) = gm_u32(sp + 148);
            R(0) = (uint32_t)(int16_t)R(0);
            SRAWI(0, 0, 4);
            if (CMPS(R(3), R(0)) == 0) {
                FCTIWZ(0, 28);
                R(3) = (uint32_t)(int16_t)R(25);
                STFD(sp + 144, 0);
                R(0) = gm_u32(sp + 148);
                R(0) = (uint32_t)(int16_t)R(0);
                SRAWI(0, 0, 4);
                if (CMPS(R(3), R(0)) == 0) {
                    FS(28, F(28) + F(30));
                    continue;
                }
            }
            LFS(1, sp + 12);
            FCTIWZ(0, 28);
            FMR(2, 28);
            R(3) = R(21);
            FCTIWZ(3, 1);
            STFD(sp + 136, 0);
            STFD(sp + 144, 3);
            R(0) = gm_u32(sp + 140);
            R(4) = gm_u32(sp + 148);
            R(0) = (uint32_t)(int16_t)R(0);
            R(4) = (uint32_t)(int16_t)R(4);
            SRAWI(26, 4, 4);
            SRAWI(25, 0, 4);
            BL(0x800762E0u, hle_getUnitType__5dBc_cFffUc);
            FMR(2, 28);
            NV_R(18, R(3));
            LFS(1, sp + 12);
            R(3) = R(21);
            BL(0x800762F4u, hle_getUnitKind__5dBc_cFffUc);
            if (CMPS(R(0) = R(18) & 0x819u, 0) != 0) {
                if (CMPS(R(20), 0) != 0) {
                    LFS(0, sp + 12);
                    STFS(R(20), 0);
                }
                R(3) = 1;
                return;
            }
            if (CMPS(R(0) = R(18) & 0x60u, 0) != 0) {
                R(3) = (R(3) << 3) & 0x7F8u;
                R(6) = R(29) + R(3);
                LFS(2, R(6) + 4);
                if (CMPS(R(0) = R(18) & 0x40u, 0) != 0) {
                    R(6) = R(30) + R(3);
                    LFS(0, R(6) + 4);
                    FNEG(2, 0);
                }
                LFS(1, sp + 64);
                LFS(0, sp + 76);
                FS(0, F(1) - F(0));
                FS(0, F(2) * F(0));
                if (F_LT(F(0), F(31))) {
                    LFS(0, R(19) + 4);
                    R(3) = sp + 112;
                    LFS(3, sp + 72);
                    R(4) = sp + 88;
                    FNEG(2, 0);
                    LFS(1, sp + 12);
                    LFS(0, R(6) + 4);
                    R(5) = sp + 8;
                    FCTIWZ(1, 1);
                    STFS(sp + 36, 3);
                    FCTIWZ(2, 2);
                    STFD(sp + 152, 1);
                    LFS(1, R(6));
                    FS(0, F(25) * F(0));
                    STFD(sp + 144, 2);
                    R(6) = 0;
                    R(7) = gm_u32(sp + 148);
                    R(0) = gm_u32(sp + 156);
                    R(7) = R(7) & 0xFFF0u;
                    gm_set_u32(sp + 136, R(31));
                    R(7) = R(7) ^ 0x80000000u;
                    R(0) = R(0) & 0xFFF0u;
                    gm_set_u32(sp + 140, R(7));
                    R(0) = (uint32_t)(int16_t)R(0);
                    R(7) = R(0) ^ 0x80000000u;
                    R(9) = gm_u32(sp + 36);
                    LFD(2, sp + 136);
                    STFS(sp + 24, 3);
                    FS(2, F(2) - F(24));
                    R(0) = gm_u32(sp + 24);
                    gm_set_u32(sp + 164, R(7));
                    FS(1, F(2) + F(1));
                    gm_set_u32(sp + 160, R(31));
                    FNEG(2, 1);
                    LFD(1, sp + 160);
                    STFS(sp + 60, 3);
                    FS(1, F(1) - F(24));
                    FRSP(3, 2);
                    STFS(sp + 56, 2);
                    FS(2, F(25) + F(1));
                    STFS(sp + 28, 1);
                    FS(0, F(3) - F(0));
                    STFS(sp + 32, 3);
                    R(11) = gm_u32(sp + 28);
                    STFS(sp + 16, 2);
                    R(10) = gm_u32(sp + 32);
                    STFS(sp + 20, 0);
                    R(8) = gm_u32(sp + 16);
                    R(7) = gm_u32(sp + 20);
                    STFS(sp + 52, 1);
                    gm_set_u32(sp + 88, R(11));
                    gm_set_u32(sp + 92, R(10));
                    gm_set_u32(sp + 96, R(9));
                    gm_set_u32(sp + 100, R(8));
                    gm_set_u32(sp + 104, R(7));
                    gm_set_u32(sp + 108, R(0));
                    BL(0x80076438u, hle_fn_802390D0);
                    if (F_GT(F(26), F(1))) {
                        if (CMPS(R(20), 0) != 0) {
                            LFS(2, sp + 64);
                            LFS(1, sp + 76);
                            LFS(0, sp + 8);
                            FS(6, F(2) - F(1));
                            LFS(5, sp + 72);
                            LFS(4, sp + 84);
                            LFS(3, sp + 68);
                            FS(1, F(6) * F(0));
                            LFS(2, sp + 80);
                            LFS(0, sp + 76);
                            FS(4, F(5) - F(4));
                            FS(2, F(3) - F(2));
                            STFS(sp + 40, 6);
                            FS(0, F(0) + F(1));
                            STFS(sp + 44, 2);
                            STFS(sp + 48, 4);
                            STFS(R(20), 0);
                        }
                        R(3) = 1;
                        return;
                    }
                }
            }
        }
        FS(28, F(28) + F(30));
    }
    if (CMPS(R(27), 0) == 0) {
        R(3) = 0;
    } else {
        if (CMPS(R(20), 0) != 0) {
            STFS(R(20), 29);
        }
        if (CMPS(R(22), 0) != 0) {
            gm_set_u32(R(22), R(28));
        }
        R(3) = 1;
    }
}
/* 0x80076530: checkWaterDepth__5dBc_cFffUcUcPf */
static void bc_checkWaterDepth(GM_CTX) {
    I2_FN(0x80076530u);
    const gptr sp = gm_frame_sp;
    R(6) = R(4);
    LFS(0, F_1500);
    R(4) = sp + 8;
    R(7) = -1;
    FMR(31, 2);
    NV_R(31, R(5));
    R(5) = R(3);
    R(3) = sp + 12;
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 0);
    BL(0x80076578u, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(DBG_C_M_BG_P);
        LFS(0, F_80);
        R(3) = R(3) + 0x90000u;
        LFS(1, R(3) + 60);
        FS(0, F(1) - F(0));
        STFS(sp + 8, 0);
    }
    LFS(0, sp + 8);
    FS(1, F(31) - F(0));
    if (CMPS(R(31), 0) != 0) {
        STFS(R(31), 1);
    }
    LFS(0, F_0_BC40);
    if (!F_LE(F(1), F(0))) {
        if (!F_GT(F(1), F(0)) || (LFS(0, F_8_BC44), !F_LE(F(1), F(0)))) {
            LFS(0, F_8_BC44);
            if (!F_GT(F(1), F(0)) || (LFS(0, F_32_BCD0), !F_LE(F(1), F(0)))) {
                R(3) = 3;
            } else {
                R(3) = 2;
            }
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x80076630: (by use) static bool: a point inside a collision object of a layer */
static void bc_isInsideCtr(GM_CTX) {
    I2_FN(0x80076630u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_0_BC40);
    NV_R(30, R(4));
    NV_R(29, R(3));
    STFS(sp + 8, 1);
    NV_R(31, gm_u32(PHYSICS_GLOBALLISTHEAD));
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(31) + 221);
        if (CMPS(R(0) = R(29) & R(0), 0) != 0
            && (R(0) = gm_u8(R(31) + 222), CMPU(R(30), R(0)) == 0)
            && CMPS(R(0) = gm_u32(R(31) + 212), 0) == 0
            && (R(3) = gm_u32(R(31) + 204), CMPU(R(0) = R(3) - 5, 4) > 0)
            && (LFS(1, F_0_BC40), R(3) = R(31), R(4) = sp + 8, BL(0x800766ACu, hle_fn_80080670), CMPS(R(3), 0) != 0)) {
            R(3) = 1;
            return;
        }
        NV_R(31, gm_u32(R(31) + 4));
    }
    R(3) = 0;
}
/* 0x800766F0: (by use): calls fn_80080900, fn_80080670; reads PHYSICS_GLOBALLISTHEAD */
static void bc_766F0(GM_CTX) {
    I2_FN(0x800766F0u); R11_AT(48);
    const gptr sp = gm_frame_sp;
    LFS(0, R(3) + 8);
    NV_R(26, R(3));
    LFS(1, R(3) + 4);
    NV_R(27, R(4));
    LFS(2, R(3));
    NV_R(28, R(5));
    STFS(sp + 8, 2);
    NV_R(29, R(6));
    NV_R(30, gm_u32(PHYSICS_GLOBALLISTHEAD));
    NV_R(31, 0);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(30) + 221);
        if (CMPS(R(0) = R(28) & R(0), 0) != 0
            && (R(0) = gm_u8(R(30) + 222), CMPU(R(29), R(0)) == 0)
            && CMPS(R(0) = gm_u32(R(30) + 212), 0) == 0
            && (R(3) = gm_u32(R(30) + 204), CMPU(R(0) = R(3) - 5, 4) > 0)
            && (R(3) = R(30),
                R(4) = R(26),
                R(5) = R(27),
                R(6) = 1,
                BL(0x80076780u, hle_fn_80080900),
                CMPS(R(3), 0) != 0)) {
            LFS(1, F_0_BC40);
            R(3) = R(30);
            R(4) = sp + 8;
            BL(0x80076798u, hle_fn_80080670);
            if (CMPS(R(3), 0) != 0) {
                LFS(2, R(26));
                LFS(1, R(26) + 4);
                LFS(0, R(26) + 8);
                STFS(R(26) + 12, 2);
                STFS(R(26) + 16, 1);
                STFS(R(26) + 20, 0);
            }
            NV_R(31, gm_u32(R(30)));
        }
        NV_R(30, gm_u32(R(30) + 4));
    }
    R(3) = R(31);
}
/* 0x800767F0: checkWireNet__5dBc_cFffUc */
static void bc_checkWireNet(GM_CTX) {
    I2_FN(0x800767F0u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_0_BC40);
    NV_R(30, R(3));
    STFS(sp + 8, 1);
    FRSP(1, 1);
    STFS(sp + 12, 2);
    FRSP(2, 2);
    STFS(sp + 16, 0);
    BL(0x80076824u, hle_getUnitType__5dBc_cFffUc);
    LFS(1, sp + 8);
    NV_R(31, R(3));
    LFS(2, sp + 12);
    R(3) = R(30);
    BL(0x80076838u, hle_getUnitKind__5dBc_cFffUc);
    if (CMPS(R(0) = R(31) & 0x400u, 0) == 0 || CMPU(R(3), 2) < 0) {
        NV_R(31, gm_u32(PHYSICS_GLOBALLISTHEAD));
        for (;;) {
            if (CMPS(R(31), 0) == 0) break;
            GM_LOOP();
            R(0) = gm_u8(R(31) + 222);
            if (CMPU(R(30), R(0)) == 0
                && CMPS(R(0) = gm_u32(R(31) + 212), 0) == 0
                && CMPS(R(0) = gm_u32(R(31) + 204), 8) == 0
                && (LFS(1, F_0_BC40),
                    R(3) = R(31),
                    R(4) = sp + 8,
                    BL(0x8007688Cu, hle_fn_80080670),
                    CMPS(R(3), 0) != 0)
                && CMPS(R(0) = gm_u32(R(31)), 0) != 0) {
                R(3) = 1;
                return;
            }
            NV_R(31, gm_u32(R(31) + 4));
        }
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}
/* 0x80084690: (by use): calls fn_80083EC0, fn_80083E20, bc_86B20, fn_80083FC0 */
static void bc_84690(GM_CTX) {
    I2_FN(0x80084690u); R11_AT(48);
    const gptr sp = gm_frame_sp;
    R(8) = gm_u32(R(4) + 3072);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    R(3) = gm_u8(R(8));
    NV_R(30, R(6));
    NV_R(31, R(7));
    if (CMPU(R(0) = R(3) - 128, 19) <= 0) {
        R(0) = R(0) << 2;
        R(3) = D_80310348;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {                        /* (the jump table) */
        case 0x800846E4u: {
            NV_R(25, 0);
            for (;;) {
                R(0) = gm_u32(R(31) + 8);
                if (CMPS(R(25), R(0)) >= 0) break;
                GM_LOOP();
                if (CMPS(R(3) = R(30) - R(25), 0) < 0) break;
                R(0) = gm_u16(R(28) + 3096);
                NV_R(24, 0);
                R(0) = R(0) + R(3);
                gm_set_u16(R(28) + 3086, R(0));
                R(0) = gm_u32(R(31) + 8);
                R(3) = gm_u32(R(31));
                R(0) = R(0) - R(25);
                R(0) = R(0) << 2;
                R(3) = R(3) + R(0);
                R(6) = gm_u32(R(3) - 4);
                gm_set_u32(sp + 8, R(6));
                for (;;) {
                    R(0) = gm_u32(R(31) + 4);
                    if (CMPS(R(24), R(0)) >= 0) break;
                    GM_LOOP();
                    R(0) = gm_u16(R(28) + 3098);
                    if (CMPS(R(5) = R(29) + R(24), R(0)) >= 0) break;
                    R(0) = gm_u16(R(28) + 3094);
                    R(3) = R(27);
                    R(4) = R(28);
                    R(0) = R(0) + R(5);
                    gm_set_u16(R(28) + 3084, R(0));
                    R(5) = gm_u32(sp + 8);
                    R(5) = R(5) + 1;
                    BL(0x80084754u, hle_fn_80083EC0);
                    R(3) = R(27);
                    R(4) = R(28);
                    BL(0x80084760u, hle_fn_80083E20);
                    if (CMPU(R(0) = gm_u16(R(28) + 3082), 0xFFFFu) != 0) {
                        R(3) = R(27);
                        R(4) = R(28);
                        BL(0x80084778u, hle_fn_80086B20);
                    }
                    R(3) = gm_u32(sp + 8);
                    NV_R(24, R(24) + 1);
                    R(6) = R(3) + 3;
                    gm_set_u32(sp + 8, R(6));
                }
                NV_R(25, R(25) + 1);
            }
            R(3) = gm_u32(R(31) + 4);
            R(0) = gm_u16(R(28) + 3098);
            if (CMPS(R(3) = R(29) + R(3), R(0)) < 0 && CMPS(R(0) = gm_u32(R(31) + 24), 0) != 0) {
                R(3) = gm_u32(R(31) + 32);
                NV_R(25, 0);
                NV_R(24, R(3) - 1);
                for (;;) {
                    R(0) = gm_u32(R(31) + 8);
                    if (CMPS(R(25), R(0)) >= 0) break;
                    GM_LOOP();
                    if (CMPS(R(7) = R(30) - R(25), 0) < 0) break;
                    R(5) = gm_u32(R(31) + 4);
                    R(0) = R(24) << 2;
                    R(4) = gm_u16(R(28) + 3096);
                    R(3) = R(27);
                    R(6) = gm_u16(R(28) + 3094);
                    R(5) = R(5) + R(29);
                    R(4) = R(4) + R(7);
                    gm_set_u16(R(28) + 3086, R(4));
                    R(5) = R(6) + R(5);
                    gm_set_u16(R(28) + 3084, R(5));
                    R(4) = R(28);
                    R(5) = sp + 8;
                    R(6) = gm_u32(R(31) + 24);
                    R(6) = gm_u32(R(6) + R(0));
                    gm_set_u32(sp + 8, R(6));
                    R(0) = gm_u16(R(28) + 3098);
                    R(6) = gm_u32(R(31) + 4);
                    R(0) = R(0) - R(29);
                    R(6) = R(0) - R(6);
                    BL(0x8008482Cu, hle_fn_80083FC0);
                    if (CMPS(R(24), 0) != 0) {
                        NV_R(24, R(24) - 1);
                    } else {
                        R(3) = gm_u32(R(31) + 32);
                        NV_R(24, R(3) - 1);
                    }
                    NV_R(25, R(25) + 1);
                }
            }
            if (CMPS(R(29), 0) <= 0 || CMPS(R(0) = gm_u32(R(31) + 12), 0) == 0) return;
            R(3) = gm_u32(R(31) + 20);
            NV_R(24, 0);
            NV_R(25, R(3) - 1);
            for (;;) {
                R(0) = gm_u32(R(31) + 8);
                if (CMPS(R(24), R(0)) >= 0) return;
                GM_LOOP();
                if (CMPS(R(5) = R(30) - R(24), 0) < 0) return;
                R(3) = gm_u16(R(28) + 3096);
                R(0) = R(25) << 2;
                R(4) = gm_u16(R(28) + 3094);
                R(3) = R(3) + R(5);
                gm_set_u16(R(28) + 3084, R(4));
                gm_set_u16(R(28) + 3086, R(3));
                R(3) = gm_u32(R(31) + 12);
                R(6) = gm_u32(R(3) + R(0));
                gm_set_u32(sp + 8, R(6));
                R(6) = gm_u16(R(28) + 3098);
                if (CMPS(R(29), R(6)) <= 0) {
                    R(3) = R(27);
                    R(4) = R(28);
                    R(6) = R(29);
                    R(5) = sp + 8;
                    BL(0x800848D8u, hle_fn_80083FC0);
                } else {
                    R(3) = R(27);
                    R(4) = R(28);
                    R(5) = sp + 8;
                    BL(0x800848C0u, hle_fn_80083FC0);
                }
                if (CMPS(R(25), 0) != 0) {
                    NV_R(25, R(25) - 1);
                } else {
                    R(3) = gm_u32(R(31) + 20);
                    NV_R(25, R(3) - 1);
                }
                NV_R(24, R(24) + 1);
            }
        }
        case 0x80084904u: {
            NV_R(25, 0);
            for (;;) {
                R(0) = gm_u32(R(31) + 8);
                if (CMPS(R(25), R(0)) >= 0) break;
                GM_LOOP();
                if (CMPS(R(5) = R(30) - R(25), 0) < 0) break;
                R(0) = gm_u32(R(31) + 4);
                R(4) = gm_u16(R(28) + 3094);
                R(3) = R(0) + R(29);
                R(0) = gm_u16(R(28) + 3096);
                R(3) = R(3) + R(4);
                R(3) = R(3) - 1;
                R(0) = R(0) + R(5);
                gm_set_u16(R(28) + 3084, R(3));
                gm_set_u16(R(28) + 3086, R(0));
                R(4) = gm_u32(R(31) + 4);
                R(0) = gm_u32(R(31) + 8);
                R(3) = gm_u32(R(31));
                SUBFIC(5, 4, 1);
                R(0) = R(0) - R(25);
                NV_R(24, R(4) - 1);
                R(0) = R(0) << 2;
                R(4) = R(5) << 2;
                R(3) = R(3) + R(0);
                R(0) = gm_u32(R(3) - 4);
                R(3) = R(5) - R(4);
                R(6) = R(3) + R(0);
                gm_set_u32(sp + 8, R(6));
                for (;;) {
                    if (CMPS(R(24), 0) < 0) break;
                    GM_LOOP();
                    if (CMPS(R(0) = R(29) + R(24), 0) < 0) break;
                    R(3) = R(27);
                    R(4) = R(28);
                    R(5) = R(6) + 1;
                    BL(0x80084988u, hle_fn_80083EC0);
                    R(3) = R(27);
                    R(4) = R(28);
                    BL(0x80084994u, hle_fn_80083E20);
                    if (CMPU(R(0) = gm_u16(R(28) + 3082), 0xFFFFu) != 0) {
                        R(3) = R(27);
                        R(4) = R(28);
                        BL(0x800849ACu, hle_fn_80086B20);
                    }
                    R(3) = gm_u16(R(28) + 3084);
                    NV_R(24, R(24) - 1);
                    R(0) = R(3) - 1;
                    gm_set_u16(R(28) + 3084, R(0));
                    R(3) = gm_u32(sp + 8);
                    R(6) = R(3) - 3;
                    gm_set_u32(sp + 8, R(6));
                }
                NV_R(25, R(25) + 1);
            }
            if (CMPS(R(29), 0) > 0 && CMPS(R(0) = gm_u32(R(31) + 24), 0) != 0) {
                R(3) = gm_u32(R(31) + 32);
                NV_R(24, 0u - R(29));
                NV_R(25, 0);
                NV_R(26, R(3) - 1);
                for (;;) {
                    R(0) = gm_u32(R(31) + 8);
                    if (CMPS(R(25), R(0)) >= 0) break;
                    GM_LOOP();
                    if (CMPS(R(5) = R(30) - R(25), 0) < 0) break;
                    R(3) = gm_u16(R(28) + 3096);
                    R(0) = R(26) << 2;
                    R(4) = gm_u16(R(28) + 3094);
                    R(3) = R(3) + R(5);
                    gm_set_u16(R(28) + 3084, R(4));
                    gm_set_u16(R(28) + 3086, R(3));
                    R(3) = gm_u32(R(31) + 24);
                    R(6) = gm_u32(R(3) + R(0));
                    gm_set_u32(sp + 8, R(6));
                    R(0) = gm_u16(R(28) + 3098);
                    if (CMPS(R(29), R(0)) <= 0) {
                        R(3) = R(27);
                        R(4) = R(28);
                        R(6) = R(24);
                        R(5) = sp + 8;
                        BL(0x80084A6Cu, hle_fn_80083FC0);
                    } else {
                        R(3) = R(27);
                        R(4) = R(28);
                        R(5) = sp + 8;
                        R(6) = 0u - R(0);
                        BL(0x80084A54u, hle_fn_80083FC0);
                    }
                    if (CMPS(R(26), 0) != 0) {
                        NV_R(26, R(26) - 1);
                    } else {
                        R(3) = gm_u32(R(31) + 32);
                        NV_R(26, R(3) - 1);
                    }
                    NV_R(25, R(25) + 1);
                }
            }
            R(3) = gm_u32(R(31) + 4);
            R(0) = gm_u16(R(28) + 3098);
            if (CMPS(R(3) = R(29) + R(3), R(0)) >= 0 || CMPS(R(0) = gm_u32(R(31) + 12), 0) == 0) return;
            R(3) = gm_u32(R(31) + 20);
            NV_R(25, 0);
            NV_R(24, R(3) - 1);
            for (;;) {
                R(0) = gm_u32(R(31) + 8);
                if (CMPS(R(25), R(0)) >= 0) return;
                GM_LOOP();
                if (CMPS(R(4) = R(30) - R(25), 0) < 0) return;
                R(3) = gm_u32(R(31) + 12);
                R(0) = R(24) << 2;
                R(6) = gm_u32(R(3) + R(0));
                gm_set_u32(sp + 8, R(6));
                R(0) = gm_u16(R(28) + 3096);
                R(0) = R(0) + R(4);
                gm_set_u16(R(28) + 3086, R(0));
                R(0) = gm_u32(R(31) + 4);
                if (CMPS(R(6) = R(29) + R(0), 0) >= 0) {
                    R(5) = gm_u16(R(28) + 3094);
                    R(3) = R(27);
                    R(0) = gm_u16(R(28) + 3098);
                    R(4) = R(28);
                    R(5) = R(5) + R(6);
                    gm_set_u16(R(28) + 3084, R(5));
                    R(0) = R(0) - R(29);
                    R(6) = gm_u32(R(31) + 4);
                    R(5) = sp + 8;
                    R(6) = R(0) - R(6);
                    BL(0x80084B40u, hle_fn_80083FC0);
                } else {
                    R(0) = gm_u16(R(28) + 3094);
                    R(3) = R(27);
                    gm_set_u16(R(28) + 3084, R(0));
                    R(4) = R(28);
                    R(6) = gm_u16(R(28) + 3098);
                    R(5) = sp + 8;
                    BL(0x80084B10u, hle_fn_80083FC0);
                }
                if (CMPS(R(24), 0) != 0) {
                    NV_R(24, R(24) - 1);
                } else {
                    R(3) = gm_u32(R(31) + 20);
                    NV_R(24, R(3) - 1);
                }
                NV_R(25, R(25) + 1);
            }
        }
        case 0x80084B6Cu: {
            NV_R(25, 0);
            NV_R(26, 0);
            for (;;) {
                R(0) = gm_u32(R(31) + 8);
                if (CMPS(R(25), R(0)) >= 0) break;
                GM_LOOP();
                R(0) = gm_u16(R(28) + 3100);
                if (CMPS(R(4) = R(30) + R(25), R(0)) >= 0) break;
                R(3) = gm_u16(R(28) + 3094);
                NV_R(24, 0);
                R(0) = gm_u16(R(28) + 3096);
                R(3) = R(3) + R(29);
                gm_set_u16(R(28) + 3084, R(3));
                R(0) = R(0) + R(4);
                gm_set_u16(R(28) + 3086, R(0));
                R(3) = gm_u32(R(31));
                R(6) = gm_u32(R(3) + R(26));
                gm_set_u32(sp + 8, R(6));
                for (;;) {
                    R(0) = gm_u32(R(31) + 4);
                    if (CMPS(R(24), R(0)) >= 0) break;
                    GM_LOOP();
                    R(0) = gm_u16(R(28) + 3098);
                    if (CMPS(R(3) = R(29) + R(24), R(0)) >= 0) break;
                    R(3) = R(27);
                    R(4) = R(28);
                    R(5) = R(6) + 1;
                    BL(0x80084BD4u, hle_fn_80083EC0);
                    R(3) = R(27);
                    R(4) = R(28);
                    BL(0x80084BE0u, hle_fn_80083E20);
                    if (CMPU(R(0) = gm_u16(R(28) + 3082), 0xFFFFu) != 0) {
                        R(3) = R(27);
                        R(4) = R(28);
                        BL(0x80084BF8u, hle_fn_80086B20);
                    }
                    R(3) = gm_u16(R(28) + 3084);
                    NV_R(24, R(24) + 1);
                    R(0) = R(3) + 1;
                    gm_set_u16(R(28) + 3084, R(0));
                    R(3) = gm_u32(sp + 8);
                    R(6) = R(3) + 3;
                    gm_set_u32(sp + 8, R(6));
                }
                NV_R(26, R(26) + 4);
                NV_R(25, R(25) + 1);
            }
            R(3) = gm_u32(R(31) + 4);
            R(0) = gm_u16(R(28) + 3098);
            if (CMPS(R(3) = R(29) + R(3), R(0)) < 0 && CMPS(R(0) = gm_u32(R(31) + 24), 0) != 0) {
                NV_R(24, 0);
                NV_R(25, 0);
                for (;;) {
                    R(0) = gm_u32(R(31) + 8);
                    if (CMPS(R(25), R(0)) >= 0) break;
                    GM_LOOP();
                    R(0) = gm_u16(R(28) + 3100);
                    if (CMPS(R(7) = R(30) + R(25), R(0)) >= 0) break;
                    R(5) = gm_u32(R(31) + 4);
                    R(0) = R(24) << 2;
                    R(4) = gm_u16(R(28) + 3096);
                    R(3) = R(27);
                    R(6) = gm_u16(R(28) + 3094);
                    R(5) = R(5) + R(29);
                    R(4) = R(4) + R(7);
                    gm_set_u16(R(28) + 3086, R(4));
                    R(5) = R(6) + R(5);
                    gm_set_u16(R(28) + 3084, R(5));
                    R(4) = R(28);
                    R(5) = sp + 8;
                    R(6) = gm_u32(R(31) + 24);
                    R(6) = gm_u32(R(6) + R(0));
                    gm_set_u32(sp + 8, R(6));
                    R(0) = gm_u16(R(28) + 3098);
                    R(6) = gm_u32(R(31) + 4);
                    R(0) = R(0) - R(29);
                    R(6) = R(0) - R(6);
                    BL(0x80084CC0u, hle_fn_80083FC0);
                    R(0) = gm_u32(R(31) + 32);
                    if (CMPS(R(24) = R(24) + 1, R(0)) == 0) {
                        NV_R(24, 0);
                    }
                    NV_R(25, R(25) + 1);
                }
            }
            if (CMPS(R(29), 0) <= 0 || CMPS(R(0) = gm_u32(R(31) + 12), 0) == 0) return;
            NV_R(25, 0);
            NV_R(24, 0);
            for (;;) {
                R(0) = gm_u32(R(31) + 8);
                if (CMPS(R(24), R(0)) >= 0) return;
                GM_LOOP();
                R(0) = gm_u16(R(28) + 3100);
                if (CMPS(R(5) = R(30) + R(24), R(0)) >= 0) return;
                R(3) = gm_u16(R(28) + 3096);
                R(0) = R(25) << 2;
                R(4) = gm_u16(R(28) + 3094);
                R(3) = R(3) + R(5);
                gm_set_u16(R(28) + 3084, R(4));
                gm_set_u16(R(28) + 3086, R(3));
                R(3) = gm_u32(R(31) + 12);
                R(6) = gm_u32(R(3) + R(0));
                gm_set_u32(sp + 8, R(6));
                R(6) = gm_u16(R(28) + 3098);
                if (CMPS(R(29), R(6)) <= 0) {
                    R(3) = R(27);
                    R(4) = R(28);
                    R(6) = R(29);
                    R(5) = sp + 8;
                    BL(0x80084D6Cu, hle_fn_80083FC0);
                } else {
                    R(3) = R(27);
                    R(4) = R(28);
                    R(5) = sp + 8;
                    BL(0x80084D54u, hle_fn_80083FC0);
                }
                R(0) = gm_u32(R(31) + 20);
                if (CMPS(R(25) = R(25) + 1, R(0)) == 0) {
                    NV_R(25, 0);
                }
                NV_R(24, R(24) + 1);
            }
        }
        case 0x80084D94u: {
            NV_R(25, 0);
            NV_R(26, 0);
            for (;;) {
                R(0) = gm_u32(R(31) + 8);
                if (CMPS(R(25), R(0)) >= 0) break;
                GM_LOOP();
                R(0) = gm_u16(R(28) + 3100);
                if (CMPS(R(5) = R(30) + R(25), R(0)) >= 0) break;
                R(0) = gm_u32(R(31) + 4);
                R(4) = gm_u16(R(28) + 3094);
                R(3) = R(0) + R(29);
                R(0) = gm_u16(R(28) + 3096);
                R(3) = R(3) + R(4);
                R(3) = R(3) - 1;
                R(0) = R(0) + R(5);
                gm_set_u16(R(28) + 3084, R(3));
                gm_set_u16(R(28) + 3086, R(0));
                R(4) = gm_u32(R(31) + 4);
                R(3) = gm_u32(R(31));
                SUBFIC(5, 4, 1);
                NV_R(24, R(4) - 1);
                R(4) = R(5) << 2;
                R(0) = gm_u32(R(3) + R(26));
                R(3) = R(5) - R(4);
                R(6) = R(3) + R(0);
                gm_set_u32(sp + 8, R(6));
                for (;;) {
                    if (CMPS(R(24), 0) < 0) break;
                    GM_LOOP();
                    if (CMPS(R(0) = R(29) + R(24), 0) < 0) break;
                    R(3) = R(27);
                    R(4) = R(28);
                    R(5) = R(6) + 1;
                    BL(0x80084E14u, hle_fn_80083EC0);
                    R(3) = R(27);
                    R(4) = R(28);
                    BL(0x80084E20u, hle_fn_80083E20);
                    if (CMPU(R(0) = gm_u16(R(28) + 3082), 0xFFFFu) != 0) {
                        R(3) = R(27);
                        R(4) = R(28);
                        BL(0x80084E38u, hle_fn_80086B20);
                    }
                    R(3) = gm_u16(R(28) + 3084);
                    NV_R(24, R(24) - 1);
                    R(0) = R(3) - 1;
                    gm_set_u16(R(28) + 3084, R(0));
                    R(3) = gm_u32(sp + 8);
                    R(6) = R(3) - 3;
                    gm_set_u32(sp + 8, R(6));
                }
                NV_R(26, R(26) + 4);
                NV_R(25, R(25) + 1);
            }
            if (CMPS(R(29), 0) > 0 && CMPS(R(0) = gm_u32(R(31) + 24), 0) != 0) {
                NV_R(26, 0u - R(29));
                NV_R(24, 0);
                NV_R(25, 0);
                for (;;) {
                    R(0) = gm_u32(R(31) + 8);
                    if (CMPS(R(25), R(0)) >= 0) break;
                    GM_LOOP();
                    R(0) = gm_u16(R(28) + 3100);
                    if (CMPS(R(5) = R(30) + R(25), R(0)) >= 0) break;
                    R(3) = gm_u16(R(28) + 3096);
                    R(0) = R(24) << 2;
                    R(4) = gm_u16(R(28) + 3094);
                    R(3) = R(3) + R(5);
                    gm_set_u16(R(28) + 3084, R(4));
                    gm_set_u16(R(28) + 3086, R(3));
                    R(3) = gm_u32(R(31) + 24);
                    R(6) = gm_u32(R(3) + R(0));
                    gm_set_u32(sp + 8, R(6));
                    R(0) = gm_u16(R(28) + 3098);
                    if (CMPS(R(29), R(0)) <= 0) {
                        R(3) = R(27);
                        R(4) = R(28);
                        R(6) = R(26);
                        R(5) = sp + 8;
                        BL(0x80084F00u, hle_fn_80083FC0);
                    } else {
                        R(3) = R(27);
                        R(4) = R(28);
                        R(5) = sp + 8;
                        R(6) = 0u - R(0);
                        BL(0x80084EE8u, hle_fn_80083FC0);
                    }
                    R(0) = gm_u32(R(31) + 32);
                    if (CMPS(R(24) = R(24) + 1, R(0)) == 0) {
                        NV_R(24, 0);
                    }
                    NV_R(25, R(25) + 1);
                }
            }
            R(3) = gm_u32(R(31) + 4);
            R(0) = gm_u16(R(28) + 3098);
            if (CMPS(R(3) = R(29) + R(3), R(0)) >= 0 || CMPS(R(0) = gm_u32(R(31) + 12), 0) == 0) return;
            NV_R(24, 0);
            NV_R(25, 0);
            for (;;) {
                R(0) = gm_u32(R(31) + 8);
                if (CMPS(R(25), R(0)) >= 0) return;
                GM_LOOP();
                R(0) = gm_u16(R(28) + 3100);
                if (CMPS(R(4) = R(30) + R(25), R(0)) >= 0) return;
                R(3) = gm_u32(R(31) + 12);
                R(0) = R(24) << 2;
                R(6) = gm_u32(R(3) + R(0));
                gm_set_u32(sp + 8, R(6));
                R(0) = gm_u16(R(28) + 3096);
                R(0) = R(0) + R(4);
                gm_set_u16(R(28) + 3086, R(0));
                R(0) = gm_u32(R(31) + 4);
                if (CMPS(R(6) = R(29) + R(0), 0) >= 0) {
                    R(5) = gm_u16(R(28) + 3094);
                    R(3) = R(27);
                    R(0) = gm_u16(R(28) + 3098);
                    R(4) = R(28);
                    R(5) = R(5) + R(6);
                    gm_set_u16(R(28) + 3084, R(5));
                    R(0) = R(0) - R(29);
                    R(6) = gm_u32(R(31) + 4);
                    R(5) = sp + 8;
                    R(6) = R(0) - R(6);
                    BL(0x80084FD4u, hle_fn_80083FC0);
                } else {
                    R(0) = gm_u16(R(28) + 3094);
                    R(3) = R(27);
                    gm_set_u16(R(28) + 3084, R(0));
                    R(4) = R(28);
                    R(6) = gm_u16(R(28) + 3098);
                    R(5) = sp + 8;
                    BL(0x80084FA4u, hle_fn_80083FC0);
                }
                R(0) = gm_u32(R(31) + 20);
                if (CMPS(R(24) = R(24) + 1, R(0)) == 0) {
                    NV_R(24, 0);
                }
                NV_R(25, R(25) + 1);
            }
        }
        case 0x80084FFCu: {
            R(3) = gm_u32(R(7) + 16);
            R(0) = gm_u16(R(4) + 3098);
            if (CMPS(R(3) = R(5) + R(3), R(0)) <= 0 && CMPS(R(0) = gm_u32(R(7) + 12), 0) != 0) {
                R(3) = gm_u32(R(7) + 20);
                NV_R(25, 0);
                NV_R(24, R(3) - 1);
                for (;;) {
                    if (CMPS(R(24), 0) < 0) break;
                    GM_LOOP();
                    if (CMPS(R(6) = R(30) - R(24), 0) < 0) break;
                    R(5) = gm_u16(R(28) + 3094);
                    R(0) = R(25) << 2;
                    R(4) = gm_u16(R(28) + 3096);
                    R(3) = R(27);
                    R(5) = R(5) + R(29);
                    gm_set_u16(R(28) + 3084, R(5));
                    R(5) = R(4) + R(6);
                    R(4) = R(28);
                    gm_set_u16(R(28) + 3086, R(5));
                    R(5) = sp + 8;
                    R(6) = gm_u32(R(31) + 12);
                    R(6) = gm_u32(R(6) + R(0));
                    gm_set_u32(sp + 8, R(6));
                    R(6) = gm_u32(R(31) + 16);
                    BL(0x80085070u, hle_fn_80083FC0);
                    R(0) = gm_u32(R(31) + 20);
                    if (CMPS(R(25) = R(25) + 1, R(0)) == 0) {
                        NV_R(25, 0);
                    }
                    NV_R(24, R(24) - 1);
                }
            }
            R(4) = gm_u32(R(31) + 4);
            R(0) = gm_u16(R(28) + 3098);
            if (CMPS(R(3) = R(29) + R(4), R(0)) <= 0) {
                NV_R(25, 0);
                for (;;) {
                    R(0) = gm_u32(R(31) + 8);
                    if (CMPS(R(25), R(0)) >= 0) break;
                    GM_LOOP();
                    R(0) = gm_u32(R(31) + 20);
                    R(0) = R(30) - R(0);
                    if (CMPS(R(3) = R(0) - R(25), 0) < 0) break;
                    R(0) = gm_u16(R(28) + 3096);
                    NV_R(24, 0);
                    R(0) = R(0) + R(3);
                    gm_set_u16(R(28) + 3086, R(0));
                    R(0) = gm_u32(R(31) + 8);
                    R(3) = gm_u32(R(31));
                    R(0) = R(0) - R(25);
                    R(0) = R(0) << 2;
                    R(3) = R(3) + R(0);
                    R(6) = gm_u32(R(3) - 4);
                    gm_set_u32(sp + 8, R(6));
                    for (;;) {
                        R(4) = gm_u32(R(31) + 4);
                        if (CMPS(R(24), R(4)) >= 0) break;
                        GM_LOOP();
                        R(0) = gm_u16(R(28) + 3098);
                        if (CMPS(R(5) = R(29) + R(24), R(0)) >= 0) break;
                        R(0) = gm_u16(R(28) + 3094);
                        R(3) = R(27);
                        R(4) = R(28);
                        R(0) = R(0) + R(5);
                        gm_set_u16(R(28) + 3084, R(0));
                        R(5) = gm_u32(sp + 8);
                        R(5) = R(5) + 1;
                        BL(0x8008511Cu, hle_fn_80083EC0);
                        R(3) = R(27);
                        R(4) = R(28);
                        BL(0x80085128u, hle_fn_80083E20);
                        if (CMPU(R(0) = gm_u16(R(28) + 3082), 0xFFFFu) != 0) {
                            R(3) = R(27);
                            R(4) = R(28);
                            BL(0x80085140u, hle_fn_80086B20);
                        }
                        R(3) = gm_u32(sp + 8);
                        NV_R(24, R(24) + 1);
                        R(6) = R(3) + 3;
                        gm_set_u32(sp + 8, R(6));
                    }
                    NV_R(25, R(25) + 1);
                }
            }
            R(0) = gm_u16(R(28) + 3098);
            if (CMPS(R(3) = R(29) + R(4), R(0)) > 0 || CMPS(R(0) = gm_u32(R(31) + 24), 0) == 0) return;
            R(0) = gm_u16(R(28) + 3094);
            NV_R(25, 0);
            R(0) = R(0) + R(3);
            gm_set_u16(R(28) + 3084, R(0));
            R(3) = gm_u32(R(31) + 32);
            NV_R(24, R(3) - 1);
            for (;;) {
                R(0) = gm_u32(R(31) + 8);
                if (CMPS(R(25), R(0)) >= 0) return;
                GM_LOOP();
                R(0) = gm_u32(R(31) + 20);
                R(0) = R(30) - R(0);
                if (CMPS(R(6) = R(0) - R(25), 0) < 0) return;
                R(5) = gm_u16(R(28) + 3096);
                R(0) = R(24) << 2;
                R(3) = R(27);
                R(4) = R(28);
                R(5) = R(5) + R(6);
                gm_set_u16(R(28) + 3086, R(5));
                R(5) = sp + 8;
                R(6) = gm_u32(R(31) + 24);
                R(6) = gm_u32(R(6) + R(0));
                gm_set_u32(sp + 8, R(6));
                R(6) = gm_u32(R(31) + 4);
                BL(0x800851E4u, hle_fn_80083FC0);
                if (CMPS(R(24), 0) != 0) {
                    NV_R(24, R(24) - 1);
                } else {
                    R(3) = gm_u32(R(31) + 32);
                    NV_R(24, R(3) - 1);
                }
                NV_R(25, R(25) + 1);
            }
        }
        case 0x80085210u: {
            R(3) = gm_u32(R(7) + 4);
            R(0) = gm_u16(R(4) + 3098);
            if (CMPS(R(3) = R(5) + R(3), R(0)) <= 0) {
                NV_R(25, 0);
                NV_R(26, 0);
                for (;;) {
                    R(0) = gm_u32(R(31) + 8);
                    if (CMPS(R(25), R(0)) >= 0) break;
                    GM_LOOP();
                    R(0) = gm_u16(R(28) + 3100);
                    if (CMPS(R(5) = R(30) + R(25), R(0)) >= 0) break;
                    R(0) = gm_u32(R(31) + 4);
                    R(4) = gm_u16(R(28) + 3094);
                    R(3) = R(0) + R(29);
                    R(0) = gm_u16(R(28) + 3096);
                    R(3) = R(3) + R(4);
                    R(3) = R(3) - 1;
                    R(0) = R(0) + R(5);
                    gm_set_u16(R(28) + 3084, R(3));
                    gm_set_u16(R(28) + 3086, R(0));
                    R(4) = gm_u32(R(31) + 4);
                    R(3) = gm_u32(R(31));
                    SUBFIC(5, 4, 1);
                    NV_R(24, R(4) - 1);
                    R(4) = R(5) << 2;
                    R(0) = gm_u32(R(3) + R(26));
                    R(3) = R(5) - R(4);
                    R(6) = R(3) + R(0);
                    gm_set_u32(sp + 8, R(6));
                    for (;;) {
                        if (CMPS(R(24), 0) < 0) break;
                        GM_LOOP();
                        if (CMPS(R(0) = R(29) + R(24), 0) < 0) break;
                        R(3) = R(27);
                        R(4) = R(28);
                        R(5) = R(6) + 1;
                        BL(0x800852A4u, hle_fn_80083EC0);
                        R(3) = R(27);
                        R(4) = R(28);
                        BL(0x800852B0u, hle_fn_80083E20);
                        if (CMPU(R(0) = gm_u16(R(28) + 3082), 0xFFFFu) != 0) {
                            R(3) = R(27);
                            R(4) = R(28);
                            BL(0x800852C8u, hle_fn_80086B20);
                        }
                        R(3) = gm_u16(R(28) + 3084);
                        NV_R(24, R(24) - 1);
                        R(0) = R(3) - 1;
                        gm_set_u16(R(28) + 3084, R(0));
                        R(3) = gm_u32(sp + 8);
                        R(6) = R(3) - 3;
                        gm_set_u32(sp + 8, R(6));
                    }
                    NV_R(26, R(26) + 4);
                    NV_R(25, R(25) + 1);
                }
            }
            R(3) = gm_u32(R(31) + 16);
            R(0) = gm_u16(R(28) + 3098);
            if (CMPS(R(3) = R(29) + R(3), R(0)) > 0 || CMPS(R(0) = gm_u32(R(31) + 12), 0) == 0) return;
            NV_R(24, 0);
            NV_R(25, 0);
            for (;;) {
                R(0) = gm_u32(R(31) + 20);
                if (CMPS(R(25), R(0)) >= 0) return;
                GM_LOOP();
                R(3) = gm_u32(R(31) + 8);
                R(6) = R(30) + R(25);
                R(0) = gm_u16(R(28) + 3100);
                if (CMPS(R(3) = R(3) + R(6), R(0)) >= 0) return;
                R(5) = gm_u16(R(28) + 3094);
                R(0) = R(24) << 2;
                R(4) = gm_u16(R(28) + 3096);
                R(3) = R(27);
                R(5) = R(5) + R(29);
                gm_set_u16(R(28) + 3084, R(5));
                R(6) = R(4) + R(6);
                R(4) = R(28);
                R(7) = gm_u32(R(31) + 8);
                R(5) = sp + 8;
                R(6) = R(7) + R(6);
                gm_set_u16(R(28) + 3086, R(6));
                R(6) = gm_u32(R(31) + 12);
                R(6) = gm_u32(R(6) + R(0));
                gm_set_u32(sp + 8, R(6));
                R(6) = gm_u32(R(31) + 16);
                BL(0x80085388u, hle_fn_80083FC0);
                R(0) = gm_u32(R(31) + 20);
                if (CMPS(R(24) = R(24) + 1, R(0)) == 0) {
                    NV_R(24, 0);
                }
                NV_R(25, R(25) + 1);
            }
        }
        case 0x800853B0u: {
            R(3) = gm_u32(R(7) + 4);
            R(0) = gm_u16(R(4) + 3098);
            if (CMPS(R(3) = R(5) + R(3), R(0)) <= 0) {
                NV_R(25, 0);
                NV_R(26, 0);
                for (;;) {
                    R(0) = gm_u32(R(31) + 8);
                    if (CMPS(R(25), R(0)) >= 0) break;
                    GM_LOOP();
                    R(3) = gm_u32(R(31) + 20);
                    R(5) = R(30) + R(25);
                    R(0) = gm_u16(R(28) + 3100);
                    if (CMPS(R(3) = R(3) + R(5), R(0)) >= 0) break;
                    R(0) = gm_u32(R(31) + 4);
                    R(4) = gm_u16(R(28) + 3094);
                    R(3) = R(0) + R(29);
                    R(0) = gm_u16(R(28) + 3096);
                    R(3) = R(3) + R(4);
                    R(3) = R(3) - 1;
                    gm_set_u16(R(28) + 3084, R(3));
                    R(0) = R(0) + R(5);
                    R(3) = gm_u32(R(31) + 20);
                    R(0) = R(3) + R(0);
                    gm_set_u16(R(28) + 3086, R(0));
                    R(4) = gm_u32(R(31) + 4);
                    R(3) = gm_u32(R(31));
                    SUBFIC(5, 4, 1);
                    NV_R(24, R(4) - 1);
                    R(4) = R(5) << 2;
                    R(0) = gm_u32(R(3) + R(26));
                    R(3) = R(5) - R(4);
                    R(6) = R(3) + R(0);
                    gm_set_u32(sp + 8, R(6));
                    for (;;) {
                        if (CMPS(R(24), 0) < 0) break;
                        GM_LOOP();
                        if (CMPS(R(0) = R(29) + R(24), 0) < 0) break;
                        R(3) = R(27);
                        R(4) = R(28);
                        R(5) = R(6) + 1;
                        BL(0x80085454u, hle_fn_80083EC0);
                        R(3) = R(27);
                        R(4) = R(28);
                        BL(0x80085460u, hle_fn_80083E20);
                        if (CMPU(R(0) = gm_u16(R(28) + 3082), 0xFFFFu) != 0) {
                            R(3) = R(27);
                            R(4) = R(28);
                            BL(0x80085478u, hle_fn_80086B20);
                        }
                        R(3) = gm_u16(R(28) + 3084);
                        NV_R(24, R(24) - 1);
                        R(0) = R(3) - 1;
                        gm_set_u16(R(28) + 3084, R(0));
                        R(3) = gm_u32(sp + 8);
                        R(6) = R(3) - 3;
                        gm_set_u32(sp + 8, R(6));
                    }
                    NV_R(26, R(26) + 4);
                    NV_R(25, R(25) + 1);
                }
            }
            R(3) = gm_u32(R(31) + 4);
            R(0) = gm_u16(R(28) + 3098);
            if (CMPS(R(3) = R(29) + R(3), R(0)) <= 0 && CMPS(R(0) = gm_u32(R(31) + 12), 0) != 0) {
                NV_R(24, 0);
                NV_R(26, 0);
                for (;;) {
                    R(0) = gm_u32(R(31) + 20);
                    if (CMPS(R(26), R(0)) >= 0) break;
                    GM_LOOP();
                    R(0) = gm_u16(R(28) + 3100);
                    if (CMPS(R(6) = R(30) + R(26), R(0)) >= 0) break;
                    R(5) = gm_u16(R(28) + 3094);
                    R(0) = R(24) << 2;
                    R(4) = gm_u16(R(28) + 3096);
                    R(3) = R(27);
                    R(5) = R(5) + R(29);
                    gm_set_u16(R(28) + 3084, R(5));
                    R(5) = R(4) + R(6);
                    R(4) = R(28);
                    gm_set_u16(R(28) + 3086, R(5));
                    R(5) = sp + 8;
                    R(6) = gm_u32(R(31) + 12);
                    R(6) = gm_u32(R(6) + R(0));
                    gm_set_u32(sp + 8, R(6));
                    R(6) = gm_u32(R(31) + 16);
                    BL(0x80085528u, hle_fn_80083FC0);
                    R(0) = gm_u32(R(31) + 20);
                    if (CMPS(R(24) = R(24) + 1, R(0)) == 0) {
                        NV_R(24, 0);
                    }
                    NV_R(26, R(26) + 1);
                }
            }
            R(3) = gm_u32(R(31) + 4);
            R(0) = gm_u16(R(28) + 3098);
            if (CMPS(R(3) = R(29) + R(3), R(0)) > 0 || CMPS(R(0) = gm_u32(R(31) + 24), 0) == 0) return;
            NV_R(24, 0);
            NV_R(26, 0);
            for (;;) {
                R(0) = gm_u32(R(31) + 8);
                if (CMPS(R(26), R(0)) >= 0) return;
                GM_LOOP();
                R(0) = gm_u16(R(28) + 3100);
                if (CMPS(R(7) = R(30) + R(26), R(0)) >= 0) return;
                R(5) = gm_u32(R(31) + 4);
                R(0) = R(24) << 2;
                R(4) = gm_u16(R(28) + 3096);
                R(3) = R(27);
                R(6) = gm_u16(R(28) + 3094);
                R(5) = R(5) + R(29);
                R(4) = R(4) + R(7);
                gm_set_u16(R(28) + 3086, R(4));
                R(5) = R(6) + R(5);
                gm_set_u16(R(28) + 3084, R(5));
                R(4) = R(28);
                R(5) = sp + 8;
                R(6) = gm_u32(R(31) + 24);
                R(6) = gm_u32(R(6) + R(0));
                gm_set_u32(sp + 8, R(6));
                R(6) = gm_u32(R(31) + 16);
                BL(0x800855CCu, hle_fn_80083FC0);
                R(0) = gm_u32(R(31) + 32);
                if (CMPS(R(24) = R(24) + 1, R(0)) == 0) {
                    NV_R(24, 0);
                }
                NV_R(26, R(26) + 1);
            }
        }
        case 0x800855F4u: {
            R(3) = gm_u32(R(7) + 16);
            R(0) = gm_u16(R(4) + 3098);
            if (CMPS(R(3) = R(5) + R(3), R(0)) <= 0 && CMPS(R(0) = gm_u32(R(7) + 12), 0) != 0) {
                R(3) = gm_u32(R(7) + 20);
                NV_R(24, 0);
                NV_R(26, R(3) - 1);
                for (;;) {
                    if (CMPS(R(26), 0) < 0) break;
                    GM_LOOP();
                    R(0) = gm_u32(R(31) + 8);
                    R(8) = R(30) - R(26);
                    if (CMPS(R(0) = R(8) - R(0), 0) < 0) break;
                    R(4) = gm_u16(R(28) + 3094);
                    R(0) = R(24) << 2;
                    R(7) = gm_u16(R(28) + 3096);
                    R(3) = R(27);
                    R(4) = R(4) + R(29);
                    gm_set_u16(R(28) + 3084, R(4));
                    R(4) = R(28);
                    R(5) = sp + 8;
                    R(6) = gm_u32(R(31) + 8);
                    R(6) = R(8) - R(6);
                    R(6) = R(7) + R(6);
                    gm_set_u16(R(28) + 3086, R(6));
                    R(6) = gm_u32(R(31) + 12);
                    R(6) = gm_u32(R(6) + R(0));
                    gm_set_u32(sp + 8, R(6));
                    R(6) = gm_u32(R(31) + 16);
                    BL(0x80085678u, hle_fn_80083FC0);
                    R(0) = gm_u32(R(31) + 20);
                    if (CMPS(R(24) = R(24) + 1, R(0)) == 0) {
                        NV_R(24, 0);
                    }
                    NV_R(26, R(26) - 1);
                }
            }
            R(3) = gm_u32(R(31) + 4);
            R(0) = gm_u16(R(28) + 3098);
            if (CMPS(R(3) = R(29) + R(3), R(0)) > 0) return;
            NV_R(26, 0);
            for (;;) {
                R(0) = gm_u32(R(31) + 8);
                if (CMPS(R(26), R(0)) >= 0) return;
                GM_LOOP();
                if (CMPS(R(3) = R(30) - R(26), 0) < 0) return;
                R(0) = gm_u16(R(28) + 3096);
                NV_R(25, 0);
                R(0) = R(0) + R(3);
                gm_set_u16(R(28) + 3086, R(0));
                R(0) = gm_u32(R(31) + 8);
                R(3) = gm_u32(R(31));
                R(0) = R(0) - R(26);
                R(0) = R(0) << 2;
                R(3) = R(3) + R(0);
                R(6) = gm_u32(R(3) - 4);
                gm_set_u32(sp + 8, R(6));
                for (;;) {
                    R(0) = gm_u32(R(31) + 4);
                    if (CMPS(R(25), R(0)) >= 0) break;
                    GM_LOOP();
                    R(5) = gm_u16(R(28) + 3094);
                    R(0) = R(25) + R(29);
                    R(3) = R(27);
                    R(4) = R(28);
                    R(0) = R(5) + R(0);
                    gm_set_u16(R(28) + 3084, R(0));
                    R(5) = gm_u32(sp + 8);
                    R(5) = R(5) + 1;
                    BL(0x80085710u, hle_fn_80083EC0);
                    R(3) = R(27);
                    R(4) = R(28);
                    BL(0x8008571Cu, hle_fn_80083E20);
                    if (CMPU(R(0) = gm_u16(R(28) + 3082), 0xFFFFu) != 0) {
                        R(3) = R(27);
                        R(4) = R(28);
                        BL(0x80085734u, hle_fn_80086B20);
                    }
                    R(3) = gm_u32(sp + 8);
                    NV_R(25, R(25) + 1);
                    R(6) = R(3) + 3;
                    gm_set_u32(sp + 8, R(6));
                }
                NV_R(26, R(26) + 1);
            }
        }
        case 0x80085760u: {
            return;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
}
/* 0x80085780: (by use): calls fn_80083FC0 */
static void bc_85780(GM_CTX) {
    I2_FN(0x80085780u); R11_AT(48);
    const gptr sp = gm_frame_sp;
    R(5) = gm_u32(R(4) + 3072);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u8(R(5) + R(30));
        R(6) = R(5) + R(30);
        if (CMPS(R(0) = R(3) & 0x2u, 2) == 0 || CMPU(R(3), 255) == 0) break;
        for (;;) {
            if (CMPU(R(0) = gm_u8(R(6)), 254) == 0) break;
            R(6) = R(6) + 3;
            NV_R(30, R(30) + 3);
            GM_LOOP();
        }
        NV_R(30, R(30) + 1);
        GM_LOOP();
    }
    if (CMPU(R(0) = gm_u8(R(6)), 255) == 0) {
        R(3) = gm_u16(R(4) + 3094);
        NV_R(25, 0);
        R(0) = gm_u16(R(4) + 3096);
        NV_R(24, 0);
        gm_set_u16(R(4) + 3084, R(3));
        gm_set_u16(R(4) + 3086, R(0));
        gm_set_u32(sp + 8, R(25));
        for (;;) {
            R(0) = gm_u16(R(27) + 3100);
            if (CMPS(R(24), R(0)) >= 0) return;
            GM_LOOP();
            R(6) = gm_u16(R(27) + 3098);
            R(3) = R(26);
            R(4) = R(27);
            R(5) = sp + 8;
            BL(0x800859ACu, hle_fn_80083FC0);
            R(3) = gm_u32(sp + 8);
            R(0) = R(3) + 1;
            gm_set_u32(sp + 8, R(0));
            if (CMPS(R(0), R(30)) >= 0) {
                gm_set_u32(sp + 8, R(25));
            }
            NV_R(24, R(24) + 1);
        }
    }
    NV_R(29, R(30));
    for (;;) {
        if (CMPU(R(0) = gm_u8(R(6)), 254) == 0) break;
        R(6) = R(6) + 3;
        NV_R(29, R(29) + 3);
        GM_LOOP();
    }
    NV_R(29, R(29) + 1);
    for (;;) {
        R(3) = gm_u8(R(5) + R(29));
        R(6) = R(5) + R(29);
        if (CMPS(R(0) = R(3) & 0x2u, 2) != 0 || CMPU(R(3), 255) == 0) break;
        for (;;) {
            if (CMPU(R(0) = gm_u8(R(6)), 254) == 0) break;
            R(6) = R(6) + 3;
            NV_R(29, R(29) + 3);
            GM_LOOP();
        }
        NV_R(29, R(29) + 1);
        GM_LOOP();
    }
    NV_R(28, R(29));
    R(7) = 0;
    for (;;) {
        if (CMPU(R(0) = gm_u8(R(6)), 254) == 0) {
            R(7) = R(7) + 1;
        }
        if (CMPU(R(0), 255) == 0) break;
        R(6) = R(6) + 1;
        NV_R(28, R(28) + 1);
        GM_LOOP();
    }
    R(3) = gm_u16(R(4) + 3094);
    NV_R(25, 0);
    R(0) = gm_u16(R(4) + 3096);
    NV_R(31, 0);
    R(5) = gm_u16(R(4) + 3100);
    gm_set_u16(R(4) + 3084, R(3));
    NV_R(24, R(5) - R(7));
    gm_set_u16(R(4) + 3086, R(0));
    gm_set_u32(sp + 8, R(25));
    for (;;) {
        R(0) = gm_u16(R(27) + 3100);
        if (CMPS(R(31), R(0)) >= 0) break;
        GM_LOOP();
        if (CMPS(R(25), R(30)) >= 0) break;
        R(6) = gm_u16(R(27) + 3098);
        R(3) = R(26);
        R(4) = R(27);
        R(5) = sp + 8;
        BL(0x800858C8u, hle_fn_80083FC0);
        R(3) = gm_u32(sp + 8);
        NV_R(31, R(31) + 1);
        NV_R(25, R(3) + 1);
        gm_set_u32(sp + 8, R(25));
    }
    gm_set_u32(sp + 8, R(30));
    for (;;) {
        R(0) = gm_u16(R(27) + 3100);
        if (CMPS(R(31), R(0)) >= 0) break;
        GM_LOOP();
        if (CMPS(R(31), R(24)) >= 0) break;
        R(6) = gm_u16(R(27) + 3098);
        R(3) = R(26);
        R(4) = R(27);
        R(5) = sp + 8;
        BL(0x80085908u, hle_fn_80083FC0);
        R(3) = gm_u32(sp + 8);
        R(0) = R(3) + 1;
        gm_set_u32(sp + 8, R(0));
        if (CMPS(R(0), R(29)) >= 0) {
            gm_set_u32(sp + 8, R(30));
        }
        NV_R(31, R(31) + 1);
    }
    gm_set_u32(sp + 8, R(29));
    NV_R(25, R(29));
    for (;;) {
        R(0) = gm_u16(R(27) + 3100);
        if (CMPS(R(31), R(0)) >= 0) return;
        GM_LOOP();
        if (CMPS(R(25), R(28)) >= 0) return;
        R(6) = gm_u16(R(27) + 3098);
        R(3) = R(26);
        R(4) = R(27);
        R(5) = sp + 8;
        BL(0x80085958u, hle_fn_80083FC0);
        R(3) = gm_u32(sp + 8);
        NV_R(31, R(31) + 1);
        NV_R(25, R(3) + 1);
        gm_set_u32(sp + 8, R(25));
    }
}
/* 0x800859F0: (by use): calls bc_84690 */
static void bc_859F0(GM_CTX) {
    I2_FN(0x800859F0u);
    const gptr sp = gm_frame_sp;
    R(5) = 0;
    R(9) = 0;
    R(8) = 0;
    R(7) = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 20, R(5));
    gm_set_u32(sp + 8, R(5));
    gm_set_u32(sp + 16, R(5));
    gm_set_u32(sp + 12, R(5));
    gm_set_u32(sp + 28, R(5));
    gm_set_u32(sp + 24, R(5));
    gm_set_u32(sp + 40, R(5));
    gm_set_u32(sp + 36, R(5));
    for (;;) {
        R(3) = gm_u32(R(4) + 3072);
        if (CMPU(R(6) = gm_u8(R(3) + R(7)), 255) == 0) break;
        GM_LOOP();
        if (CMPU(R(6), 254) != 0) {
            if (CMPS(R(0) = R(6) & 0x80u, 0) == 0) {
                R(8) = R(8) + 1;
                R(7) = R(7) + 3;
            } else {
                if (CMPU(R(6), 132) != 0) {
                    R(3) = R(6) - 133;
                    SUBFIC(0, 6, 133);
                    R(0) = ~(R(3) | R(0));
                    SRAWI(0, 0, 31);
                    R(9) = R(0) & 0x2u;
                } else {
                    R(9) = 1;
                }
                R(0) = R(9) * 12;
                R(3) = sp + 8;
                R(8) = 0;
                R(7) = R(7) + 1;
                R(3) = R(3) + R(0);
                gm_set_u32(R(3) + 8, R(5));
                gm_set_u32(R(3) + 4, R(5));
            }
        } else {
            R(0) = R(9) * 12;
            R(6) = sp + 8;
            R(7) = R(7) + 1;
            R(6) = R(6) + R(0);
            gm_set_u32(R(6) + 4, R(8));
            R(8) = 0;
            R(3) = gm_u32(R(6) + 8);
            R(0) = R(3) + 1;
            gm_set_u32(R(6) + 8, R(0));
        }
    }
    if (CMPS(R(0) = gm_u32(sp + 16), 0) > 0) {
        gm_set_u32(sp + 8, R(4));
    }
    if (CMPS(R(0) = gm_u32(sp + 28), 0) > 0) {
        R(0) = R(4) + 1024;
        gm_set_u32(sp + 20, R(0));
    }
    if (CMPS(R(0) = gm_u32(sp + 40), 0) > 0) {
        R(0) = R(4) + 2048;
        gm_set_u32(sp + 32, R(0));
    }
    R(5) = sp + 8;
    R(8) = 0;
    R(9) = 0;
    R(7) = 0;
    for (;;) {
        R(3) = gm_u32(R(4) + 3072);
        if (CMPU(R(6) = gm_u8(R(3) + R(7)), 255) == 0) break;
        GM_LOOP();
        if (CMPU(R(6), 254) != 0) {
            if (CMPS(R(0) = R(6) & 0x80u, 0) == 0) {
                R(7) = R(7) + 3;
            } else {
                if (CMPU(R(6), 132) != 0) {
                    R(3) = R(6) - 133;
                    SUBFIC(0, 6, 133);
                    R(0) = ~(R(3) | R(0));
                    SRAWI(0, 0, 31);
                    R(8) = R(0) & 0x2u;
                } else {
                    R(8) = 1;
                }
                R(0) = R(8) * 12;
                R(7) = R(7) + 1;
                R(9) = 0;
                R(3) = gm_u32(R(5) + R(0));
                gm_set_u32(R(3), R(7));
            }
        } else {
            R(0) = R(8) * 12;
            R(3) = sp + 8;
            R(9) = R(9) + 1;
            R(7) = R(7) + 1;
            R(3) = R(3) + R(0);
            R(0) = gm_u32(R(3) + 8);
            if (CMPS(R(9), R(0)) < 0) {
                R(3) = gm_u32(R(3));
                R(0) = R(9) << 2;
                gm_set_u32(R(3) + R(0), R(7));
            }
        }
    }
    R(3) = gm_u8(R(3));
    if (CMPU(R(0) = R(3) - 128, 19) <= 0) {
        R(0) = R(0) << 2;
        R(3) = D_80310398;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {                        /* (the jump table) */
        case 0x80085BE8u: {
            R(3) = gm_u16(R(4) + 3100);
            NV_R(28, 0);
            NV_R(29, R(3) - 1);
            for (;;) {
                if (CMPS(R(29), 0) < 0) return;
                GM_LOOP();
                R(3) = R(30);
                R(4) = R(31);
                R(5) = R(28);
                R(6) = R(29);
                R(7) = sp + 8;
                BL(0x80085C10u, hle_fn_80084690);
                R(3) = gm_u32(sp + 12);
                R(0) = gm_u32(sp + 16);
                NV_R(28, R(28) + R(3));
                NV_R(29, R(29) - R(0));
            }
        }
        case 0x80085C2Cu: {
            R(3) = gm_u16(R(4) + 3100);
            R(5) = gm_u32(sp + 12);
            R(0) = gm_u16(R(4) + 3098);
            NV_R(29, R(3) - 1);
            NV_R(28, R(0) - R(5));
            for (;;) {
                if (CMPS(R(29), 0) < 0) return;
                GM_LOOP();
                R(3) = R(30);
                R(4) = R(31);
                R(5) = R(28);
                R(6) = R(29);
                R(7) = sp + 8;
                BL(0x80085C5Cu, hle_fn_80084690);
                R(3) = gm_u32(sp + 12);
                R(0) = gm_u32(sp + 16);
                NV_R(28, R(28) - R(3));
                NV_R(29, R(29) - R(0));
            }
        }
        case 0x80085C78u: {
            NV_R(29, 0);
            NV_R(28, 0);
            for (;;) {
                R(0) = gm_u16(R(31) + 3100);
                if (CMPS(R(29), R(0)) >= 0) return;
                GM_LOOP();
                R(3) = R(30);
                R(4) = R(31);
                R(5) = R(28);
                R(6) = R(29);
                R(7) = sp + 8;
                BL(0x80085C9Cu, hle_fn_80084690);
                R(3) = gm_u32(sp + 12);
                R(0) = gm_u32(sp + 16);
                NV_R(28, R(28) + R(3));
                NV_R(29, R(29) + R(0));
            }
        }
        case 0x80085CBCu: {
            R(3) = gm_u32(sp + 12);
            NV_R(29, 0);
            R(0) = gm_u16(R(4) + 3098);
            NV_R(28, R(0) - R(3));
            for (;;) {
                R(0) = gm_u16(R(31) + 3100);
                if (CMPS(R(29), R(0)) >= 0) return;
                GM_LOOP();
                R(3) = R(30);
                R(4) = R(31);
                R(5) = R(28);
                R(6) = R(29);
                R(7) = sp + 8;
                BL(0x80085CE8u, hle_fn_80084690);
                R(3) = gm_u32(sp + 12);
                R(0) = gm_u32(sp + 16);
                NV_R(28, R(28) - R(3));
                NV_R(29, R(29) + R(0));
            }
        }
        case 0x80085D08u: {
            R(3) = gm_u16(R(4) + 3100);
            NV_R(28, 0);
            NV_R(29, R(3) - 1);
            for (;;) {
                if (CMPS(R(29), 0) < 0) return;
                GM_LOOP();
                R(3) = R(30);
                R(4) = R(31);
                R(5) = R(28);
                R(6) = R(29);
                R(7) = sp + 8;
                BL(0x80085D30u, hle_fn_80084690);
                R(3) = gm_u32(sp + 12);
                R(0) = gm_u32(sp + 16);
                NV_R(28, R(28) + R(3));
                NV_R(29, R(29) - R(0));
            }
        }
        case 0x80085D4Cu: {
            NV_R(29, 0);
            NV_R(28, 0);
            for (;;) {
                R(0) = gm_u16(R(31) + 3100);
                if (CMPS(R(29), R(0)) >= 0) return;
                GM_LOOP();
                R(3) = R(30);
                R(4) = R(31);
                R(5) = R(28);
                R(6) = R(29);
                R(7) = sp + 8;
                BL(0x80085D70u, hle_fn_80084690);
                R(3) = gm_u32(sp + 12);
                R(0) = gm_u32(sp + 16);
                NV_R(28, R(28) + R(3));
                NV_R(29, R(29) + R(0));
            }
        }
        case 0x80085D90u: {
            NV_R(29, 0);
            NV_R(28, 0);
            for (;;) {
                R(0) = gm_u16(R(31) + 3100);
                if (CMPS(R(29), R(0)) >= 0) return;
                GM_LOOP();
                R(3) = R(30);
                R(4) = R(31);
                R(5) = R(28);
                R(6) = R(29);
                R(7) = sp + 8;
                BL(0x80085DB4u, hle_fn_80084690);
                R(3) = gm_u32(sp + 12);
                R(0) = gm_u32(sp + 16);
                NV_R(28, R(28) + R(3));
                NV_R(29, R(29) + R(0));
            }
        }
        case 0x80085DD4u: {
            R(3) = gm_u16(R(4) + 3100);
            NV_R(28, 0);
            NV_R(29, R(3) - 1);
            for (;;) {
                if (CMPS(R(29), 0) < 0) return;
                GM_LOOP();
                R(3) = R(30);
                R(4) = R(31);
                R(5) = R(28);
                R(6) = R(29);
                R(7) = sp + 8;
                BL(0x80085DFCu, hle_fn_80084690);
                R(3) = gm_u32(sp + 12);
                R(0) = gm_u32(sp + 16);
                NV_R(28, R(28) + R(3));
                NV_R(29, R(29) - R(0));
            }
        }
        case 0x80085E14u: {
            return;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
}
/* 0x80085E40: (by use) a unit number within its tileset */
static void bc_unitBaseNo(GM_CTX) {
    R(0) = gm_u16(R(4) + 3088);
    R(3) = R(0) & 0x3FFu;
    if (CMPS(R(5), 1) != 0) {
        if (CMPS(R(5), 2) == 0) {
            R(0) = R(3) - 256;
            R(3) = R(0) & 0xFFFFu;
        } else if (CMPS(R(5), 3) == 0) {
            R(0) = R(3) - 512;
            R(3) = R(0) & 0xFFFFu;
        }
    }
}
/* 0x80085E80: randomiseNormalTerrain__FP12TilemapClassP8BGRenderi */
static void bc_randomiseNormalTerrain(GM_CTX) {
    I2_FN(0x80085E80u);
    NV_R(31, STR_PA1_CHIKA);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80085EB4u, hle_fn_80085E40);   /* bc_unitBaseNo */
    R(0) = R(3) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0x121u);
    do {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 0)) {
                if (CMPU(R(0), 305) == 0) break;
                if (!CR_BIT(ctx, 0)) {
                    if (CMPU(R(0), 321) == 0) break;
                    if (!CR_BIT(ctx, 0) || CMPU(R(0), 320) < 0) return;
                } else if (CMPU(R(0), 304) < 0) {
                    if (CMPU(R(0), 296) >= 0) return;
                    R(3) = R(28);
                    R(4) = R(29);
                    R(7) = R(30);
                    R(5) = STR_PA1_CHIKA + 1440;
                    R(6) = 6;
                    BL(0x80085F8Cu, hle_fn_80086EC0);
                    return;
                }
            } else {
                if (CMPU(R(0), 273) == 0) break;
                if (!CR_BIT(ctx, 0)) {
                    if (CMPU(R(0), 288) < 0) {
                        if (CMPU(R(0), 280) >= 0) return;
                        R(3) = R(28);
                        R(4) = R(29);
                        R(7) = R(30);
                        R(5) = STR_PA1_CHIKA + 1428;
                        R(6) = 6;
                        BL(0x80085F70u, hle_fn_80086D10);
                        return;
                    }
                } else {
                    if (CMPU(R(0), 264) < 0) {
                        if (CMPU(R(0), 258) < 0) return;
                        R(3) = R(28);
                        R(4) = R(29);
                        R(7) = R(30);
                        R(5) = STR_PA1_CHIKA + 1416;
                        R(6) = 6;
                        BL(0x80085F54u, hle_fn_80086EC0);
                        return;
                    }
                    if (CMPU(R(0), 272) < 0) return;
                }
            }
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = D_80427958;
            R(6) = 4;
            BL(0x80085FA8u, hle_fn_80086FE0);
            return;
        }
    } while (0);
    R(3) = R(28);
    R(4) = R(29);
    R(7) = R(30);
    R(5) = D_80427960;
    R(6) = 4;
    BL(0x80085FC4u, hle_fn_80086FE0);
}
/* 0x80085FF0: randomiseSubTerrain__FP12TilemapClassP8BGRenderi */
static void bc_randomiseSubTerrain(GM_CTX) {
    I2_FN(0x80085FF0u);
    NV_R(31, STR_PA1_CHIKA);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80086024u, hle_fn_80085E40);   /* bc_unitBaseNo */
    R(0) = R(3) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0x129u);
    do {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 0)) {
                if (CMPU(R(0), 313) == 0) break;
                if (!CR_BIT(ctx, 0)) {
                    if (CMPU(R(0), 329) == 0) break;
                    if (!CR_BIT(ctx, 0) || CMPU(R(0), 328) < 0) return;
                } else if (CMPU(R(0), 312) < 0) {
                    if (CMPU(R(0), 304) >= 0) return;
                    R(3) = R(28);
                    R(4) = R(29);
                    R(7) = R(30);
                    R(5) = STR_PA1_CHIKA + 1476;
                    R(6) = 6;
                    BL(0x800860FCu, hle_fn_80086EC0);
                    return;
                }
            } else {
                if (CMPU(R(0), 281) == 0) break;
                if (!CR_BIT(ctx, 0)) {
                    if (CMPU(R(0), 296) < 0) {
                        if (CMPU(R(0), 288) >= 0) return;
                        R(3) = R(28);
                        R(4) = R(29);
                        R(7) = R(30);
                        R(5) = STR_PA1_CHIKA + 1464;
                        R(6) = 6;
                        BL(0x800860E0u, hle_fn_80086D10);
                        return;
                    }
                } else {
                    if (CMPU(R(0), 272) < 0) {
                        if (CMPU(R(0), 266) < 0) return;
                        R(3) = R(28);
                        R(4) = R(29);
                        R(7) = R(30);
                        R(5) = STR_PA1_CHIKA + 1452;
                        R(6) = 6;
                        BL(0x800860C4u, hle_fn_80086EC0);
                        return;
                    }
                    if (CMPU(R(0), 280) < 0) return;
                }
            }
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = D_80427968;
            R(6) = 4;
            BL(0x80086118u, hle_fn_80086FE0);
            return;
        }
    } while (0);
    R(3) = R(28);
    R(4) = R(29);
    R(7) = R(30);
    R(5) = D_80427970;
    R(6) = 4;
    BL(0x80086134u, hle_fn_80086FE0);
}
/* 0x80086160: randomiseNohara__FP12TilemapClassP8BGRenderi */
static void bc_randomiseNohara(GM_CTX) {
    I2_FN(0x80086160u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80086188u, hle_randomiseNormalTerrain__FP12TilemapClassP8BGRenderi);
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80086198u, hle_randomiseSubTerrain__FP12TilemapClassP8BGRenderi);
}
/* 0x800861C0: randomiseSabaku__FP12TilemapClassP8BGRenderi */
static void bc_randomiseSabaku(GM_CTX) {
    hle_fn_80085E40(ctx, base);   /* bc_unitBaseNo */
}
/* 0x800861D0: randomiseGake__FP12TilemapClassP8BGRenderi */
static void bc_randomiseGake(GM_CTX) {
    I2_FN(0x800861D0u);
    NV_R(31, STR_PA1_CHIKA);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80086204u, hle_randomiseNormalTerrain__FP12TilemapClassP8BGRenderi);
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    BL(0x80086214u, hle_randomiseSubTerrain__FP12TilemapClassP8BGRenderi);
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    BL(0x80086224u, hle_fn_80085E40);   /* bc_unitBaseNo */
    R(3) = R(3) & 0xFFFFu;
    if (CMPU(R(0) = R(3) - 412, 77) <= 0) {
        R(0) = R(0) << 2;
        R(3) = D_80310778;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {                        /* (the jump table) */
        case 0x8008624Cu: {
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = D_804279B8;
            R(6) = 4;
            BL(0x80086264u, hle_fn_80086FE0);
            return;
        }
        case 0x80086268u: {
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = D_804279C0;
            R(6) = 4;
            BL(0x80086280u, hle_fn_80086FE0);
            return;
        }
        case 0x80086284u: {
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = D_804279C8;
            R(6) = 4;
            BL(0x8008629Cu, hle_fn_80086FE0);
            return;
        }
        case 0x800862A0u: {
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = D_804279D0;
            R(6) = 4;
            BL(0x800862B8u, hle_fn_80086FE0);
            return;
        }
        case 0x800862BCu: {
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = STR_PA1_CHIKA + 1548;
            R(6) = 6;
            BL(0x800862D4u, hle_fn_80086EC0);
            return;
        }
        case 0x800862D8u: {
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = STR_PA1_CHIKA + 1560;
            R(6) = 6;
            BL(0x800862F0u, hle_fn_80086D10);
            return;
        }
        case 0x800862F4u: {
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = STR_PA1_CHIKA + 1572;
            R(6) = 6;
            BL(0x8008630Cu, hle_fn_80086EC0);
            return;
        }
        case 0x80086310u: {
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = D_804279D8;
            R(6) = 4;
            BL(0x80086328u, hle_fn_80086FE0);
            return;
        }
        case 0x8008632Cu: {
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = D_804279E0;
            R(6) = 4;
            BL(0x80086344u, hle_fn_80086FE0);
            return;
        }
        case 0x80086344u: {
            return;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
}
/* 0x80086370: randomiseKaigan__FP12TilemapClassP8BGRenderi */
static void bc_randomiseKaigan(GM_CTX) {
    I2_FN(0x80086370u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(0) = gm_u16(R(4) + 3088);
    NV_R(31, R(0) & 0x3FFu);
    BL(0x8008639Cu, hle_randomiseNormalTerrain__FP12TilemapClassP8BGRenderi);
    if (CMPS(R(30), 1) == 0) {
        NV_R(30, 0);
    } else if (CMPS(R(30), 2) == 0) {
        R(0) = R(31) - 256;
        NV_R(30, 256);
        NV_R(31, R(0) & 0xFFFFu);
    } else if (CMPS(R(30), 3) == 0) {
        R(0) = R(31) - 512;
        NV_R(30, 512);
        NV_R(31, R(0) & 0xFFFFu);
    }
    R(3) = R(31) + 0x10000u;
    R(0) = R(3) - 264;
    if (CMPU(R(0) = R(0) & 0xFFFFu, 1) > 0) {
        R(0) = R(3) - 280;
        if (CMPU(R(0) = R(0) & 0xFFFFu, 1) > 0) {
            R(0) = R(3) - 266;
            if (CMPU(R(0) = R(0) & 0xFFFFu, 1) > 0) {
                R(0) = R(3) - 282;
                if (CMPU(R(0) = R(0) & 0xFFFFu, 1) > 0) {
                    R(0) = R(3) - 432;
                    if (CMPU(R(0) = R(0) & 0xFFFFu, 1) > 0) {
                        R(0) = R(3) - 448;
                        if (CMPU(R(0) = R(0) & 0xFFFFu, 1) > 0) {
                            R(0) = R(3) - 434;
                            if (CMPU(R(0) = R(0) & 0xFFFFu, 1) > 0) {
                                if (CMPU(R(0) = R(31) & 0xFFFFu, 450) == 0 || CMPU(R(0), 0x1C3Bu) == 0) {
                                    R(3) = 2;
                                    BL(0x8008654Cu, hle_MakeRandomNumberForTiles__Fi);
                                    R(0) = R(3) << 1;
                                    R(3) = D_80427994;
                                    R(0) = gm_u16(R(3) + R(0));
                                    R(0) = R(0) - R(30);
                                    gm_set_u16(R(29) + 3088, R(0));
                                }
                            } else {
                                R(3) = 2;
                                BL(0x80086518u, hle_MakeRandomNumberForTiles__Fi);
                                R(0) = R(3) << 1;
                                R(3) = D_80427990;
                                R(0) = gm_u16(R(3) + R(0));
                                R(0) = R(0) - R(30);
                                gm_set_u16(R(29) + 3088, R(0));
                            }
                        } else {
                            R(3) = 2;
                            BL(0x800864E8u, hle_MakeRandomNumberForTiles__Fi);
                            R(0) = R(3) << 1;
                            R(3) = D_8042798C;
                            R(0) = gm_u16(R(3) + R(0));
                            R(0) = R(0) - R(30);
                            gm_set_u16(R(29) + 3088, R(0));
                        }
                    } else {
                        R(3) = 2;
                        BL(0x800864B8u, hle_MakeRandomNumberForTiles__Fi);
                        R(0) = R(3) << 1;
                        R(3) = D_80427988;
                        R(0) = gm_u16(R(3) + R(0));
                        R(0) = R(0) - R(30);
                        gm_set_u16(R(29) + 3088, R(0));
                    }
                } else {
                    R(3) = 2;
                    BL(0x80086488u, hle_MakeRandomNumberForTiles__Fi);
                    R(0) = R(3) << 1;
                    R(3) = D_80427984;
                    R(0) = gm_u16(R(3) + R(0));
                    R(0) = R(0) - R(30);
                    gm_set_u16(R(29) + 3088, R(0));
                }
            } else {
                R(3) = 2;
                BL(0x80086458u, hle_MakeRandomNumberForTiles__Fi);
                R(0) = R(3) << 1;
                R(3) = D_80427980;
                R(0) = gm_u16(R(3) + R(0));
                R(0) = R(0) - R(30);
                gm_set_u16(R(29) + 3088, R(0));
            }
        } else {
            R(3) = 2;
            BL(0x80086428u, hle_MakeRandomNumberForTiles__Fi);
            R(0) = R(3) << 1;
            R(3) = D_8042797C;
            R(0) = gm_u16(R(3) + R(0));
            R(0) = R(0) - R(30);
            gm_set_u16(R(29) + 3088, R(0));
        }
    } else {
        R(3) = 2;
        BL(0x800863F8u, hle_MakeRandomNumberForTiles__Fi);
        R(0) = R(3) << 1;
        R(3) = D_80427978;
        R(0) = gm_u16(R(3) + R(0));
        R(0) = R(0) - R(30);
        gm_set_u16(R(29) + 3088, R(0));
    }
    R(3) = R(31) + 0x10000u;
    R(0) = R(3) - 436;
    if (CMPU(R(0) = R(0) & 0xFFFFu, 1) > 0) {
        R(0) = R(3) - 452;
        if (CMPU(R(0) = R(0) & 0xFFFFu, 1) > 0) {
            R(0) = R(3) - 438;
            if (CMPU(R(0) = R(0) & 0xFFFFu, 1) > 0) {
                R(0) = R(3) - 454;
                if (CMPU(R(0) = R(0) & 0xFFFFu, 1) > 0) {
                    if (CMPU(R(0) = R(31) & 0xFFFFu, 296) < 0 || CMPU(R(0), 298) > 0) {
                        if (CMPU(R(0) = R(31) & 0xFFFFu, 314) >= 0 && CMPU(R(0), 317) <= 0) {
                            R(3) = 4;
                            BL(0x80086674u, hle_MakeRandomNumberForTiles__Fi);
                            R(0) = R(3) << 1;
                            R(3) = D_804279B0;
                            R(0) = gm_u16(R(3) + R(0));
                            R(0) = R(0) - R(30);
                            gm_set_u16(R(29) + 3088, R(0));
                        }
                    } else {
                        R(3) = 3;
                        BL(0x80086640u, hle_MakeRandomNumberForTiles__Fi);
                        R(0) = R(3) << 1;
                        R(3) = D_804279A8;
                        R(0) = gm_u16(R(3) + R(0));
                        R(0) = R(0) - R(30);
                        gm_set_u16(R(29) + 3088, R(0));
                    }
                } else {
                    R(3) = 2;
                    BL(0x8008660Cu, hle_MakeRandomNumberForTiles__Fi);
                    R(0) = R(3) << 1;
                    R(3) = D_804279A4;
                    R(0) = gm_u16(R(3) + R(0));
                    R(0) = R(0) - R(30);
                    gm_set_u16(R(29) + 3088, R(0));
                }
            } else {
                R(3) = 2;
                BL(0x800865DCu, hle_MakeRandomNumberForTiles__Fi);
                R(0) = R(3) << 1;
                R(3) = D_804279A0;
                R(0) = gm_u16(R(3) + R(0));
                R(0) = R(0) - R(30);
                gm_set_u16(R(29) + 3088, R(0));
            }
        } else {
            R(3) = 2;
            BL(0x800865ACu, hle_MakeRandomNumberForTiles__Fi);
            R(0) = R(3) << 1;
            R(3) = D_8042799C;
            R(0) = gm_u16(R(3) + R(0));
            R(0) = R(0) - R(30);
            gm_set_u16(R(29) + 3088, R(0));
        }
    } else {
        R(3) = 2;
        BL(0x8008657Cu, hle_MakeRandomNumberForTiles__Fi);
        R(0) = R(3) << 1;
        R(3) = D_80427998;
        R(0) = gm_u16(R(3) + R(0));
        R(0) = R(0) - R(30);
        gm_set_u16(R(29) + 3088, R(0));
    }
}
/* 0x800866B0: randomiseDoukutu__FP12TilemapClassP8BGRenderi */
static void bc_randomiseDoukutu(GM_CTX) {
    hle_randomiseNormalTerrain__FP12TilemapClassP8BGRenderi(ctx, base);
}
/* 0x800866C0: randomiseShiroBoss1__FP12TilemapClassP8BGRenderi */
static void bc_randomiseShiroBoss1(GM_CTX) {
    I2_FN(0x800866C0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x800866E8u, hle_randomiseNormalTerrain__FP12TilemapClassP8BGRenderi);
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x800866F8u, hle_fn_80085E40);   /* bc_unitBaseNo */
    if (CMPU(R(0) = R(3) & 0xFFFFu, 352) >= 0 && CMPU(R(0), 357) <= 0) {
        R(3) = R(29);
        R(4) = R(30);
        R(7) = R(31);
        R(5) = D_80310460;
        R(6) = 6;
        BL(0x80086728u, hle_fn_80086EC0);
    }
}
/* 0x80086750: randomiseObake__FP12TilemapClassP8BGRenderi */
static void bc_randomiseObake(GM_CTX) {
    /* (empty) */
}
/* 0x80086760: randomiseObakeSoto__FP12TilemapClassP8BGRenderi */
static void bc_randomiseObakeSoto(GM_CTX) {
    I2_FN(0x80086760u);
    NV_R(31, STR_PA1_CHIKA);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80086794u, hle_fn_80085E40);   /* bc_unitBaseNo */
    R(0) = R(3) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0x15Eu);
    do {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 0)) {
                if (CMPU(R(0), 367) != 0) {
                    if (!CR_BIT(ctx, 0)) {
                        if (CMPU(R(0), 383) != 0) {
                            if (!CR_BIT(ctx, 0) || CMPU(R(0), 382) < 0) return;
                            break;
                        }
                    } else {
                        if (CMPU(R(0), 366) >= 0) break;
                        if (CMPU(R(0), 352) >= 0) return;
                    }
                }
            } else {
                if (CMPU(R(0), 298) < 0) {
                    if (CMPU(R(0), 282) >= 0) {
                        if (CMPU(R(0), 288) >= 0) return;
                        R(3) = R(28);
                        R(4) = R(29);
                        R(7) = R(30);
                        R(5) = STR_PA1_CHIKA + 1596;
                        R(6) = 6;
                        BL(0x80086864u, hle_fn_80086D10);
                        return;
                    }
                    if (CMPU(R(0), 272) >= 0 || CMPU(R(0), 266) < 0) return;
                    R(3) = R(28);
                    R(4) = R(29);
                    R(7) = R(30);
                    R(5) = STR_PA1_CHIKA + 1584;
                    R(6) = 6;
                    BL(0x80086848u, hle_fn_80086EC0);
                    return;
                }
                if (CMPU(R(0), 334) == 0) break;
                if (CR_BIT(ctx, 0)) {
                    if (CMPU(R(0), 304) >= 0) return;
                    R(3) = R(28);
                    R(4) = R(29);
                    R(7) = R(30);
                    R(5) = STR_PA1_CHIKA + 1608;
                    R(6) = 6;
                    BL(0x80086880u, hle_fn_80086EC0);
                    return;
                }
                if (CMPU(R(0), 336) >= 0) return;
            }
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = D_804279F0;
            R(6) = 4;
            BL(0x800868B8u, hle_fn_80086FE0);
            return;
        }
    } while (0);
    R(3) = R(28);
    R(4) = R(29);
    R(7) = R(30);
    R(5) = D_804279E8;
    R(6) = 4;
    BL(0x8008689Cu, hle_fn_80086FE0);
}
/* 0x800868E0: randomiseKoriChika__FP12TilemapClassP8BGRenderi */
static void bc_randomiseKoriChika(GM_CTX) {
    I2_FN(0x800868E0u);
    NV_R(31, STR_PA1_CHIKA);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80086914u, hle_randomiseNormalTerrain__FP12TilemapClassP8BGRenderi);
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    BL(0x80086924u, hle_fn_80085E40);   /* bc_unitBaseNo */
    if (CMPU(R(0) = R(3) & 0xFFFFu, 410) >= 0) {
        if (CMPU(R(0), 432) >= 0) {
            if (CMPU(R(0), 448) < 0 && CMPU(R(0), 442) >= 0) {
                R(3) = R(28);
                R(4) = R(29);
                R(7) = R(30);
                R(5) = STR_PA1_CHIKA + 2700;
                R(6) = 6;
                BL(0x80086A40u, hle_fn_80086EC0);
            }
        } else if (CMPU(R(0), 426) >= 0) {
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = STR_PA1_CHIKA + 2688;
            R(6) = 6;
            BL(0x80086A24u, hle_fn_80086D10);
        } else if (CMPU(R(0), 416) < 0) {
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = STR_PA1_CHIKA + 2676;
            R(6) = 6;
            BL(0x80086A08u, hle_fn_80086EC0);
        }
    } else if (CMPU(R(0), 384) >= 0) {
        if (CMPU(R(0), 400) < 0 && CMPU(R(0), 394) >= 0) {
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = STR_PA1_CHIKA + 2664;
            R(6) = 6;
            BL(0x800869ECu, hle_fn_80086EC0);
        }
    } else if (CMPU(R(0), 368) >= 0) {
        if (CMPU(R(0), 378) >= 0) {
            R(3) = R(28);
            R(4) = R(29);
            R(7) = R(30);
            R(5) = STR_PA1_CHIKA + 2652;
            R(6) = 6;
            BL(0x800869D0u, hle_fn_80086D10);
        }
    } else if (CMPU(R(0), 362) >= 0) {
        R(3) = R(28);
        R(4) = R(29);
        R(7) = R(30);
        R(5) = STR_PA1_CHIKA + 2640;
        R(6) = 6;
        BL(0x800869B4u, hle_fn_80086EC0);
    }
}
/* 0x80086A60: randomisePa2Kori__FP12TilemapClassP8BGRenderi */
static void bc_randomisePa2Kori(GM_CTX) {
    I2_FN(0x80086A60u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80086A88u, hle_randomiseNormalTerrain__FP12TilemapClassP8BGRenderi);
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80086A98u, hle_fn_80085E40);   /* bc_unitBaseNo */
    if (CMPU(R(0) = R(3) & 0xFFFFu, 416) < 0 || CMPU(R(0), 421) > 0) {
        if (CMPU(R(0) = R(3) & 0xFFFFu, 432) >= 0 && CMPU(R(0), 437) <= 0) {
            R(3) = R(29);
            R(4) = R(30);
            R(7) = R(31);
            R(5) = D_80310904;
            R(6) = 6;
            BL(0x80086AFCu, hle_fn_80086EC0);
        }
    } else {
        R(3) = R(29);
        R(4) = R(30);
        R(7) = R(31);
        R(5) = D_803108F8;
        R(6) = 6;
        BL(0x80086AC8u, hle_fn_80086EC0);
    }
}
/* 0x80086B20: (by use): calls __ptmf_test, __ptmf_scall, fn_80081900, fn_80083EE0; reads DINFO_C_MGAMEFLAG */
static void bc_86B20(GM_CTX) {
    I2_FN(0x80086B20u);
    const gptr sp = gm_frame_sp;
    R(7) = 0x80300000u;
    NV_R(31, 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    LWZU(6, 7, R(7) - 11480);
    gm_set_u32(sp + 12, R(6));
    R(5) = gm_u32(R(7) + 4);
    R(0) = gm_u32(R(7) + 8);
    gm_set_u32(sp + 16, R(5));
    gm_set_u32(sp + 20, R(0));
    R(0) = gm_u16(R(4) + 3088);
    if (CMPU(R(0) = R(0) & 0x3FFu, 256) >= 0) {
        if (CMPU(R(0), 512) >= 0) {
            if (CMPU(R(0), 768) >= 0) {
                if (CMPU(R(0), 1024) < 0 && CMPS(R(0) = gm_u32(R(3) + 3096), 0) >= 0) {
                    R(0) = R(0) * 12;
                    NV_R(31, 3);
                    R(3) = D_80355F60;
                    R(5) = R(3) + R(0);
                    R(4) = gm_u32(R(3) + R(0));
                    R(3) = gm_u32(R(5) + 4);
                    R(0) = gm_u32(R(5) + 8);
                    gm_set_u32(sp + 12, R(4));
                    gm_set_u32(sp + 16, R(3));
                    gm_set_u32(sp + 20, R(0));
                }
            } else if (CMPS(R(0) = gm_u32(R(3) + 3092), 0) >= 0) {
                R(0) = R(0) * 12;
                NV_R(31, 2);
                R(3) = D_803106B8;
                R(5) = R(3) + R(0);
                R(4) = gm_u32(R(3) + R(0));
                R(3) = gm_u32(R(5) + 4);
                R(0) = gm_u32(R(5) + 8);
                gm_set_u32(sp + 12, R(4));
                gm_set_u32(sp + 16, R(3));
                gm_set_u32(sp + 20, R(0));
            }
        } else if (CMPS(R(0) = gm_u32(R(3) + 3088), 0) >= 0) {
            R(0) = R(0) * 12;
            NV_R(31, 1);
            R(3) = D_803104D8;
            R(5) = R(3) + R(0);
            R(4) = gm_u32(R(3) + R(0));
            R(3) = gm_u32(R(5) + 4);
            R(0) = gm_u32(R(5) + 8);
            gm_set_u32(sp + 12, R(4));
            gm_set_u32(sp + 16, R(3));
            gm_set_u32(sp + 20, R(0));
        }
    }
    R(3) = sp + 12;
    BL(0x80086C40u, __ptmf_test_802DCB90);
    if (CMPS(R(3), 0) != 0 && CMPS(R(0) = gm_u8(R(29) + 3112), 0) != 0) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        R(12) = sp + 12;
        BL(0x80086C68u, __ptmf_scall_802DCBFC);
    }
    R(0) = 0;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    R(3) = gm_u16(R(30) + 3088);
    BL(0x80086C80u, hle_fn_80081900);
    if (CMPS(R(3), 0) != 0) {
        R(5) = gm_u16(sp + 8);
        R(3) = R(29);
        R(4) = R(30);
        BL(0x80086C98u, hle_fn_80083EE0);
    }
    R(3) = gm_u16(R(30) + 3082);
    R(0) = gm_u16(R(30) + 3088);
    R(3) = R(3) << 2;
    R(3) = R(29) + R(3);
    R(3) = gm_u32(R(3) + 4);
    if (CMPU(R(0), 61) == 0
        && (R(4) = gm_u32(DINFO_C_MGAMEFLAG), CMPS(R(0) = R(4) & 0x10u, 0) == 0 || CMPS(R(0) = R(4) & 0x40u, 0) == 0)) {
        R(0) = 0;
        gm_set_u16(R(30) + 3088, R(0));
    }
    if (CMPS(R(4) = gm_u16(R(30) + 3088), 0) != 0) {
        R(0) = gm_u16(R(30) + 3102);
        R(0) = R(0) << 1;
        gm_set_u16(R(3) + R(0), R(4));
    }
}
/* 0x80086D10: (by use): calls getPointerToTile, MakeRandomNumberForTiles */
static void bc_86D10(GM_CTX) {
    I2_FN(0x80086D10u); R11_AT(48);
    const gptr sp = gm_frame_sp;
    R(9) = gm_u16(R(4) + 3086);
    NV_R(27, R(3));
    R(8) = gm_u32(D_8042BF08);
    NV_R(28, R(4));
    R(0) = gm_u32(D_8042BF0C);
    gm_set_u32(sp + 8, R(8));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    gm_set_u32(sp + 12, R(0));
    if (CMPS(R(9), 0) != 0) {
        R(4) = gm_u16(R(4) + 3084);
        R(0) = R(9) - 1;
        R(5) = (R(0) << 4) & 0xFFF0u;
        R(6) = 0;
        R(4) = (R(4) << 4) & 0xFFF0u;
        R(7) = 1;
        BL(0x80086D70u, hle_getPointerToTile__12TilemapClassFiiPUib);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u16(R(3));
            gm_set_u16(sp + 8, R(0));
        }
    }
    if (CMPU(R(3) = gm_u16(R(28) + 3086), 511) < 0) {
        R(4) = gm_u16(R(28) + 3084);
        R(0) = R(3) + 1;
        R(3) = R(27);
        R(6) = 0;
        R(4) = (R(4) << 4) & 0xFFF0u;
        R(5) = (R(0) << 4) & 0xFFF0u;
        R(7) = 1;
        BL(0x80086DACu, hle_getPointerToTile__12TilemapClassFiiPUib);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u16(R(3));
            gm_set_u16(sp + 10, R(0));
        }
    }
    if (CMPS(R(3) = gm_u16(R(28) + 3084), 0) != 0) {
        R(0) = gm_u16(R(28) + 3086);
        R(4) = R(3) - 1;
        R(3) = R(27);
        R(6) = 0;
        R(4) = (R(4) << 4) & 0xFFF0u;
        R(5) = (R(0) << 4) & 0xFFF0u;
        R(7) = 1;
        BL(0x80086DE8u, hle_getPointerToTile__12TilemapClassFiiPUib);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u16(R(3));
            gm_set_u16(sp + 12, R(0));
        }
    }
    if (CMPU(R(3) = gm_u16(R(28) + 3084), 1023) < 0) {
        R(0) = gm_u16(R(28) + 3086);
        R(4) = R(3) + 1;
        R(3) = R(27);
        R(6) = 0;
        R(4) = (R(4) << 4) & 0xFFF0u;
        R(5) = (R(0) << 4) & 0xFFF0u;
        R(7) = 1;
        BL(0x80086E24u, hle_getPointerToTile__12TilemapClassFiiPUib);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u16(R(3));
            gm_set_u16(sp + 14, R(0));
        }
    }
    NV_R(24, 0);
    if (CMPS(R(31), 2) == 0) {
        NV_R(24, 256);
    } else if (CMPS(R(31), 3) == 0) {
        NV_R(24, 512);
    }
    NV_R(31, gm_u16(sp + 10));
    NV_R(26, gm_u16(sp + 12));
    NV_R(25, gm_u16(sp + 14));
    NV_R(27, gm_u16(sp + 8));
    for (;;) {
        R(3) = R(30);
        BL(0x80086E70u, hle_MakeRandomNumberForTiles__Fi);
        R(0) = R(3) << 1;
        R(0) = gm_u16(R(29) + R(0));
        R(0) = R(0) + R(24);
        gm_set_u16(R(28) + 3088, R(0));
        if (CMPU(R(0) = R(0) & 0xFFFFu, R(27)) == 0) {
            GM_LOOP();
        } else if (CMPU(R(0), R(31)) == 0) {
            GM_LOOP();
        } else if (CMPU(R(0), R(26)) == 0) {
            GM_LOOP();
        } else {
            if (CMPU(R(0), R(25)) != 0) return;
            GM_LOOP();
        }
    }
}
/* 0x80086EC0: (by use): calls getPointerToTile, MakeRandomNumberForTiles */
static void bc_86EC0(GM_CTX) {
    I2_FN(0x80086EC0u); R11_AT(48);
    const gptr sp = gm_frame_sp;
    R(8) = gm_u16(R(4) + 3084);
    NV_R(26, R(3));
    R(0) = gm_u32(D_8042BF10);
    NV_R(29, R(4));
    gm_set_u32(sp + 8, R(0));
    NV_R(30, R(5));
    NV_R(31, R(6));
    NV_R(27, R(7));
    if (CMPS(R(8), 0) != 0) {
        R(0) = gm_u16(R(29) + 3086);
        R(4) = R(8) - 1;
        R(4) = (R(4) << 4) & 0xFFF0u;
        R(6) = 0;
        R(5) = (R(0) << 4) & 0xFFF0u;
        R(7) = 1;
        BL(0x80086F18u, hle_getPointerToTile__12TilemapClassFiiPUib);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u16(R(3));
            gm_set_u16(sp + 8, R(0));
        }
    }
    if (CMPU(R(3) = gm_u16(R(29) + 3084), 1023) < 0) {
        R(0) = gm_u16(R(29) + 3086);
        R(4) = R(3) + 1;
        R(3) = R(26);
        R(6) = 0;
        R(4) = (R(4) << 4) & 0xFFF0u;
        R(5) = (R(0) << 4) & 0xFFF0u;
        R(7) = 1;
        BL(0x80086F54u, hle_getPointerToTile__12TilemapClassFiiPUib);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u16(R(3));
            gm_set_u16(sp + 10, R(0));
        }
    }
    NV_R(26, 0);
    if (CMPS(R(27), 2) == 0) {
        NV_R(26, 256);
    } else if (CMPS(R(27), 3) == 0) {
        NV_R(26, 512);
    }
    NV_R(27, gm_u16(sp + 10));
    NV_R(28, gm_u16(sp + 8));
    for (;;) {
        R(3) = R(31);
        BL(0x80086F98u, hle_MakeRandomNumberForTiles__Fi);
        R(0) = R(3) << 1;
        R(0) = gm_u16(R(30) + R(0));
        R(0) = R(0) + R(26);
        gm_set_u16(R(29) + 3088, R(0));
        if (CMPU(R(0) = R(0) & 0xFFFFu, R(28)) == 0) {
            GM_LOOP();
        } else {
            if (CMPU(R(0), R(27)) != 0) return;
            GM_LOOP();
        }
    }
}
/* 0x80086FE0: (by use): calls getPointerToTile, MakeRandomNumberForTiles */
static void bc_86FE0(GM_CTX) {
    I2_FN(0x80086FE0u); R11_AT(48);
    const gptr sp = gm_frame_sp;
    R(8) = gm_u16(R(4) + 3086);
    NV_R(26, R(3));
    R(0) = gm_u32(D_8042BF14);
    NV_R(29, R(4));
    gm_set_u32(sp + 8, R(0));
    NV_R(30, R(5));
    NV_R(31, R(6));
    NV_R(27, R(7));
    if (CMPS(R(8), 0) != 0) {
        R(4) = gm_u16(R(4) + 3084);
        R(0) = R(8) - 1;
        R(5) = (R(0) << 4) & 0xFFF0u;
        R(6) = 0;
        R(4) = (R(4) << 4) & 0xFFF0u;
        R(7) = 1;
        BL(0x80087038u, hle_getPointerToTile__12TilemapClassFiiPUib);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u16(R(3));
            gm_set_u16(sp + 8, R(0));
        }
    }
    if (CMPU(R(3) = gm_u16(R(29) + 3086), 511) < 0) {
        R(4) = gm_u16(R(29) + 3084);
        R(0) = R(3) + 1;
        R(3) = R(26);
        R(6) = 0;
        R(4) = (R(4) << 4) & 0xFFF0u;
        R(5) = (R(0) << 4) & 0xFFF0u;
        R(7) = 1;
        BL(0x80087074u, hle_getPointerToTile__12TilemapClassFiiPUib);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u16(R(3));
            gm_set_u16(sp + 10, R(0));
        }
    }
    NV_R(26, 0);
    if (CMPS(R(27), 2) == 0) {
        NV_R(26, 256);
    } else if (CMPS(R(27), 3) == 0) {
        NV_R(26, 512);
    }
    NV_R(27, gm_u16(sp + 10));
    NV_R(28, gm_u16(sp + 8));
    for (;;) {
        R(3) = R(31);
        BL(0x800870B8u, hle_MakeRandomNumberForTiles__Fi);
        R(0) = R(3) << 1;
        R(0) = gm_u16(R(30) + R(0));
        R(0) = R(0) + R(26);
        gm_set_u16(R(29) + 3088, R(0));
        if (CMPU(R(0) = R(0) & 0xFFFFu, R(28)) == 0) {
            GM_LOOP();
        } else {
            if (CMPU(R(0), R(27)) != 0) return;
            GM_LOOP();
        }
    }
}
/* 0x80087100: (by use): a leaf */
static void bc_87100(GM_CTX) {
    GM_FN(0x80087100u); GM_NV_KEEP;                /* (a frame without a saved LR) */
    const gptr sp = gm_frame_sp;
    R(7) = 0x80300000u;
    LWZU(6, 7, R(7) - 11480);
    R(3) = D_803104D8;
    R(4) = D_803106B8;
    gm_set_u32(sp + 8, R(6));
    R(5) = gm_u32(R(7) + 4);
    R(0) = gm_u32(R(7) + 8);
    gm_set_u32(sp + 12, R(5));
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(D_803104D8 + 96, R(6));
    gm_set_u32(D_803104D8 + 100, R(5));
    gm_set_u32(D_803104D8 + 104, R(0));
    gm_set_u32(D_803104D8 + 108, R(6));
    gm_set_u32(D_803104D8 + 112, R(5));
    gm_set_u32(D_803104D8 + 116, R(0));
    gm_set_u32(D_803104D8 + 120, R(6));
    gm_set_u32(D_803104D8 + 124, R(5));
    gm_set_u32(D_803104D8 + 128, R(0));
    gm_set_u32(D_803104D8 + 168, R(6));
    gm_set_u32(D_803104D8 + 172, R(5));
    gm_set_u32(D_803104D8 + 176, R(0));
    gm_set_u32(D_803104D8 + 252, R(6));
    gm_set_u32(D_803104D8 + 256, R(5));
    gm_set_u32(D_803104D8 + 260, R(0));
    gm_set_u32(D_803104D8 + 264, R(6));
    gm_set_u32(D_803104D8 + 268, R(5));
    gm_set_u32(D_803104D8 + 272, R(0));
    gm_set_u32(D_803104D8 + 276, R(6));
    gm_set_u32(D_803104D8 + 280, R(5));
    gm_set_u32(D_803104D8 + 284, R(0));
    gm_set_u32(D_803104D8 + 288, R(6));
    gm_set_u32(D_803104D8 + 292, R(5));
    gm_set_u32(D_803104D8 + 296, R(0));
    gm_set_u32(D_803104D8 + 300, R(6));
    gm_set_u32(D_803104D8 + 304, R(5));
    gm_set_u32(D_803104D8 + 308, R(0));
    gm_set_u32(D_803104D8 + 312, R(6));
    gm_set_u32(D_803104D8 + 316, R(5));
    gm_set_u32(D_803104D8 + 320, R(0));
    gm_set_u32(D_803104D8 + 324, R(6));
    gm_set_u32(D_803104D8 + 328, R(5));
    gm_set_u32(D_803104D8 + 332, R(0));
    gm_set_u32(D_803104D8 + 336, R(6));
    gm_set_u32(D_803104D8 + 340, R(5));
    gm_set_u32(D_803104D8 + 344, R(0));
    gm_set_u32(D_803104D8 + 348, R(6));
    gm_set_u32(D_803104D8 + 352, R(5));
    gm_set_u32(D_803104D8 + 356, R(0));
    gm_set_u32(D_803104D8 + 360, R(6));
    gm_set_u32(D_803104D8 + 364, R(5));
    gm_set_u32(D_803104D8 + 368, R(0));
    gm_set_u32(D_803104D8 + 372, R(6));
    gm_set_u32(D_803104D8 + 376, R(5));
    gm_set_u32(D_803104D8 + 380, R(0));
    gm_set_u32(D_803104D8 + 396, R(6));
    gm_set_u32(D_803104D8 + 400, R(5));
    gm_set_u32(D_803104D8 + 404, R(0));
    gm_set_u32(D_803104D8 + 408, R(6));
    gm_set_u32(D_803104D8 + 412, R(5));
    gm_set_u32(D_803104D8 + 416, R(0));
    gm_set_u32(D_803104D8 + 420, R(6));
    gm_set_u32(D_803104D8 + 424, R(5));
    gm_set_u32(D_803104D8 + 428, R(0));
    gm_set_u32(D_803104D8 + 432, R(6));
    gm_set_u32(D_803104D8 + 436, R(5));
    gm_set_u32(D_803104D8 + 440, R(0));
    gm_set_u32(D_803104D8 + 444, R(6));
    gm_set_u32(D_803104D8 + 448, R(5));
    gm_set_u32(D_803104D8 + 452, R(0));
    gm_set_u32(D_803106B8 + 12, R(6));
    gm_set_u32(D_803106B8 + 16, R(5));
    gm_set_u32(D_803106B8 + 20, R(0));
    gm_set_u32(D_803106B8 + 36, R(6));
    gm_set_u32(D_803106B8 + 40, R(5));
    gm_set_u32(D_803106B8 + 44, R(0));
    gm_set_u32(D_803106B8 + 60, R(6));
    gm_set_u32(D_803106B8 + 64, R(5));
    gm_set_u32(D_803106B8 + 68, R(0));
    gm_set_u32(D_803106B8 + 72, R(6));
    gm_set_u32(D_803106B8 + 76, R(5));
    gm_set_u32(D_803106B8 + 80, R(0));
    gm_set_u32(D_803106B8 + 84, R(6));
    gm_set_u32(D_803106B8 + 88, R(5));
    gm_set_u32(D_803106B8 + 92, R(0));
    R(3) = 0x80350000u;
    STWU(6, 3, R(3) + 24416);
    gm_set_u32(D_803106B8 + 96, R(6));
    gm_set_u32(D_803106B8 + 100, R(5));
    gm_set_u32(D_803106B8 + 104, R(0));
    gm_set_u32(D_803106B8 + 108, R(6));
    gm_set_u32(D_803106B8 + 112, R(5));
    gm_set_u32(D_803106B8 + 116, R(0));
    gm_set_u32(D_803106B8 + 168, R(6));
    gm_set_u32(D_803106B8 + 172, R(5));
    gm_set_u32(D_803106B8 + 176, R(0));
    gm_set_u32(R(3) + 4, R(5));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 12, R(6));
    gm_set_u32(R(3) + 16, R(5));
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u32(R(3) + 24, R(6));
    gm_set_u32(R(3) + 28, R(5));
    gm_set_u32(R(3) + 32, R(0));
    gm_set_u32(R(3) + 36, R(6));
    gm_set_u32(R(3) + 40, R(5));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(3) + 48, R(6));
    gm_set_u32(R(3) + 52, R(5));
    gm_set_u32(R(3) + 56, R(0));
    gm_set_u32(R(3) + 60, R(6));
    gm_set_u32(R(3) + 64, R(5));
    gm_set_u32(R(3) + 68, R(0));
}
/* 0x800872E0: (by use) float: how deep the far background is drawn */
static void bc_farClipZ(GM_CTX) {
    I2_FN(0x800872E0u);
    BL(0x800872F0u, isCaveMask__8dMaskMngFv_800CD2C0);
    if (CMPS(R(3), 0) == 0) {
        if (CMPS(R(3) = gm_u32(D_80429FA0), 0) == 0 || CMPU(R(0) = gm_u8(R(3) + 32), 1) != 0) {
            LFS(1, F_3600);
        } else {
            LFS(1, F_2500);
        }
    } else {
        LFS(1, F_2500);
    }
}
/* 0x80087340: (by use) float */
static void bc_waterNearZ(GM_CTX) {
    R(3) = gm_u32(D_80429E10);
    if (CMPS(R(0) = gm_u8(R(3) + 84), 0) == 0) {
        LFS(1, F_0_BF24);
    } else {
        LFS(1, F_5);
    }
}
/* 0x80087360: (by use) float */
static void bc_waterFarZ(GM_CTX) {
    R(3) = gm_u32(D_80429E10);
    if (CMPS(R(0) = gm_u8(R(3) + 84), 0) == 0) {
        LFS(1, F_NEG_3500);
    } else {
        LFS(1, F_0_BF24);
    }
}
/* 0x80087380: (by use) the light blocks' texture drawer (an m3d scnLeaf): the constructor */
static void bc_coinGlow_ct(GM_CTX) {
    I2_FN(0x80087380u);
    NV_R(31, R(3));
    BL(0x80087398u, hle___ct__Q23m3d9scnLeaf_cFv);
    R(3) = R(31) + 8;
    R(4) = D_80310A18;
    gm_set_u32(R(31), R(4));
    BL(0x800873ACu, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    R(5) = GM_HA(D_80377DC8);
    gm_set_u32(R(31) + 36, R(0));
    R(4) = D_80377DC8;
    R(3) = R(31);
    gm_set_u32(R(31) + 40, R(0));
    gm_set_u32(R(31) + 44, R(0));
    gm_set_u32(R(31) + 52, R(0));
    LFS(0, D_80377DC8 + 8);
    LFS(1, D_80377DC8 + 4);
    LFS(2, D_80377DC8);
    STFS(R(31) + 56, 2);
    STFS(R(31) + 60, 1);
    STFS(R(31) + 64, 0);
    gm_set_u32(R(31) + 80, R(0));
    gm_set_u32(D_80429E10, R(31));
    gm_set_u8(R(31) + 48, R(0));
    gm_set_u8(R(31) + 49, R(0));
    gm_set_u8(R(31) + 50, R(0));
    gm_set_u8(R(31) + 51, R(0));
}
/* 0x80087410: (by use): calls fn_8016A5D0, free, bc_coinGlow_clear, __dt ... */
static void bc_87410(GM_CTX) {
    I2_FN(0x80087410u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        R(4) = D_80310A18;
        gm_set_u32(R(3), R(4));
        BL(0x80087444u, hle_fn_8016A5D0);
        if (CMPU(R(0) = gm_u32(R(30) + 28), R(3)) != 0) {
            R(3) = R(30);
            BL(0x80087458u, hle_free__Q23m3d9scnLeaf_cFv);
        }
        R(3) = R(30);
        BL(0x80087460u, hle_fn_80087C30);   /* bc_coinGlow_clear */
        if (CMPS(R(3) = gm_u32(R(30) + 36), 0) != 0) {
            R(4) = 0;
            BL(0x80087474u, hle_free__Q23EGG4HeapFPvPQ23EGG4Heap);
            R(0) = 0;
            gm_set_u32(R(30) + 36, R(0));
        }
        if (CMPS(R(3) = gm_u32(R(30) + 40), 0) != 0) {
            R(4) = 0;
            BL(0x80087490u, hle_free__Q23EGG4HeapFPvPQ23EGG4Heap);
            R(0) = 0;
            gm_set_u32(R(30) + 40, R(0));
        }
        if (CMPS(R(3) = gm_u32(R(30) + 44), 0) != 0) {
            R(4) = 0;
            BL(0x800874ACu, hle_free__Q23EGG4HeapFPvPQ23EGG4Heap);
            R(0) = 0;
            gm_set_u32(R(30) + 44, R(0));
        }
        R(0) = 0;
        gm_set_u32(D_80429E10, R(0));
        R(3) = R(30) + 8;
        R(4) = -1;
        BL(0x800874C8u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x800874E0u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x800874F0u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x80087510: (by use): calls fn_8016A960, bc_coinGlow_checkUse, fn_80007510, fn_8016A0F0 ...; reads
   DSCSTAGE_C_M_INSTANCE, DVDCLASS, BGDATCLASS ... */
static void bc_87510(GM_CTX) {
    I2_FN(0x80087510u); R11_AT(176);
    const gptr sp = gm_frame_sp;
    NV_R(26, R(4));
    NV_R(30, STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN);
    NV_R(25, R(3));
    R(5) = R(26);
    NV_R(29, D_802EFEE8);
    R(6) = STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 148;
    R(4) = 1024;
    R(7) = 32;
    R(8) = 0;
    R(3) = R(3) + 8;
    BL(0x80087558u, hle_fn_8016A960);
    R(3) = R(25);
    BL(0x80087560u, hle_fn_80087ED0);   /* bc_coinGlow_checkUse */
    R(3) = R(25);
    R(4) = R(25) + 8;
    R(5) = 0;
    BL(0x80087570u, hle_fn_80007510);
    R(3) = R(25);
    R(4) = 7;
    R(5) = 1;
    BL(0x80087580u, hle_fn_8016A0F0);
    R(3) = R(25);
    R(4) = 0;
    R(5) = -1;
    BL(0x80087590u, hle_fn_8016A2A0);
    R(12) = gm_u32(R(26));
    R(3) = R(26);
    R(6) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(4) = 0x200000u;
    R(12) = gm_u32(R(12) + 20);
    R(5) = 32;
    NV_R(31, gm_u32(DVDCLASS));
    NV_R(28, gm_u8(R(6) + 4622));
    VCALL(12, 0x800875B8u);
    gm_set_u32(R(25) + 36, R(3));
    NV_R(27, 0);
    for (;;) {
        R(3) = gm_u32(BGDATCLASS);
        R(4) = R(28);
        R(5) = R(27);
        BL(0x800875D0u, hle_GetTilesetName__FPvii);
        R(0) = gm_u8(R(3));
        NV_R(26, R(3));
        if (CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) != 0) {
            R(5) = R(26);
            R(3) = sp + 16;
            R(4) = D_804279FC;
            CRCLR_6();
            BL(0x800875F4u, sprintf_802E17DC);
            R(6) = R(26);
            R(3) = sp + 80;
            R(5) = STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 176;
            R(4) = 64;
            CRCLR_6();
            BL(0x8008760Cu, snprintf_802E16E8);
            R(3) = R(31) + 4;
            R(4) = sp + 16;
            R(5) = sp + 80;
            R(6) = sp + 12;
            R(7) = sp + 8;
            BL(0x80087624u, hle_fn_800DF270);
            R(4) = gm_u32(R(25) + 36);
            R(0) = R(27) << 19;
            R(5) = gm_u32(sp + 12);
            R(6) = gm_u32(sp + 8);
            R(4) = R(4) + R(0);
            BL(0x8008763Cu, hle_fn_800DF3B0);
        }
        if (CMPS(R(27) = R(27) + 1, 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(25);
    R(6) = STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 200;
    R(7) = D_802EFEE8;
    R(4) = 0;
    R(5) = 49;
    R(8) = 0;
    BL(0x80087664u, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(3) = R(25);
    R(6) = STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 224;
    R(4) = 0;
    R(5) = 48;
    R(7) = D_8042BF2C;
    R(8) = 0;
    BL(0x80087680u, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(6) = gm_u32(STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 108);
    R(3) = R(25);
    R(7) = D_802EFEE8 + 20;
    R(4) = 1;
    R(5) = 320;
    R(8) = 1;
    BL(0x8008769Cu, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    NV_R(31, STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 108);
    R(3) = R(25);
    R(6) = gm_u32(STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 112);
    R(7) = D_802EFEE8 + 20;
    R(4) = 1;
    R(5) = 321;
    R(8) = 1;
    BL(0x800876BCu, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(6) = gm_u32(STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 116);
    R(3) = R(25);
    R(7) = D_802EFEE8 + 20;
    R(4) = 1;
    R(5) = 322;
    R(8) = 1;
    BL(0x800876D8u, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(6) = gm_u32(STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 108);
    R(3) = R(25);
    R(7) = D_802EFEE8 + 20;
    R(4) = 1;
    R(5) = 323;
    R(8) = 0;
    BL(0x800876F4u, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(6) = gm_u32(STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 112);
    R(3) = R(25);
    R(7) = D_802EFEE8 + 20;
    R(4) = 1;
    R(5) = 324;
    R(8) = 0;
    BL(0x80087710u, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(6) = gm_u32(STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 116);
    R(3) = R(25);
    R(7) = D_802EFEE8 + 20;
    R(4) = 1;
    R(5) = 325;
    R(8) = 0;
    BL(0x8008772Cu, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(6) = gm_u32(STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 108);
    R(3) = R(25);
    R(7) = D_802EFEE8 + 32;
    R(4) = 1;
    R(5) = 336;
    R(8) = 1;
    BL(0x80087748u, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(6) = gm_u32(STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 112);
    R(3) = R(25);
    R(7) = D_802EFEE8 + 32;
    R(4) = 1;
    R(5) = 337;
    R(8) = 1;
    BL(0x80087764u, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(6) = gm_u32(STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 116);
    R(3) = R(25);
    R(7) = D_802EFEE8 + 32;
    R(4) = 1;
    R(5) = 338;
    R(8) = 1;
    BL(0x80087780u, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(6) = gm_u32(STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 108);
    R(3) = R(25);
    R(7) = D_802EFEE8 + 32;
    R(4) = 1;
    R(5) = 339;
    R(8) = 0;
    BL(0x8008779Cu, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(6) = gm_u32(STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 112);
    R(3) = R(25);
    R(7) = D_802EFEE8 + 32;
    R(4) = 1;
    R(5) = 340;
    R(8) = 0;
    BL(0x800877B8u, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(6) = gm_u32(STR_BG_TEX_BELT_CONVEYOR_L_ANIME_BIN + 116);
    R(3) = R(25);
    R(7) = D_802EFEE8 + 32;
    R(4) = 1;
    R(5) = 341;
    R(8) = 0;
    BL(0x800877D4u, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(3) = R(25);
    R(4) = 0;
    R(5) = 47;
    R(6) = 0;
    R(7) = 0;
    R(8) = 0;
    BL(0x800877F0u, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(3) = R(25);
    R(4) = 0;
    R(5) = 30;
    R(6) = 0;
    R(7) = 0;
    R(8) = 0;
    BL(0x8008780Cu, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(3) = R(25);
    R(4) = 0;
    R(5) = 62;
    R(6) = 0;
    R(7) = 0;
    R(8) = 0;
    BL(0x80087828u, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(6) = gm_u32(D_804279F8);
    R(3) = R(25);
    R(7) = D_802EFEE8 + 44;
    R(4) = 0;
    R(5) = 31;
    R(8) = 0;
    BL(0x80087844u, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    R(0) = gm_u32(DINFO_C_MGAMEFLAG);
    if (CMPS(R(0) = R(0) & 0x40u, 0) != 0) {
        R(6) = gm_u32(D_804279F8);
        R(3) = R(25);
        R(7) = D_802EFEE8 + 44;
        R(4) = 0;
        R(5) = 61;
        R(8) = 0;
        BL(0x8008786Cu, hle__Z22BgTexMng__LoadAnimTilePvisPcS0_c);
    }
    R(3) = R(25) + 8;
    BL(0x80087874u, hle_fn_8016A9B0);
    R(3) = 1;
}
/* 0x80087890: (by use) every entry of its list stepped */
static void bc_coinGlow_execute(GM_CTX) {
    I2_FN(0x80087890u);
    NV_R(31, gm_u32(R(3) + 52));
    for (;;) {
        if (CMPS(R(31), 0) == 0) return;
        GM_LOOP();
        R(3) = R(31);
        BL(0x800878B0u, hle_fn_800879A0);
        NV_R(31, gm_u32(R(31)));
    }
}
/* 0x800878D0: (by use) calls the virtual at + 20 */
static void bc_coinGlow_drawOpa(GM_CTX) {
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x800878E0: (by use) every entry of its list drawn */
static void bc_coinGlow_draw(GM_CTX) {
    I2_FN(0x800878E0u);
    NV_R(30, R(3));
    if (CMPS(R(31) = gm_u32(R(3) + 52), 0) != 0) {
        BL(0x80087908u, fn_8010AAA0);
        for (;;) {
            R(4) = gm_u32(R(30) + 36);
            R(3) = R(31);
            BL(0x80087914u, hle_fn_80087A40);
            if (CMPS(R(31) = gm_u32(R(31)), 0) == 0) break;
            GM_LOOP();
        }
        BL(0x80087924u, fn_8010ACC0);
    }
}
/* 0x80087940: (by use) an entry: the constructor */
static void bc_coinGlow_entry_ct(GM_CTX) {
    R(0) = 0;
    gm_set_u16(R(3) + 4, R(4));
    gm_set_u8(R(3) + 6, R(0));
    gm_set_u8(R(3) + 8, R(0));
    gm_set_u32(R(3) + 12, R(5));
    gm_set_u32(R(3) + 16, R(6));
    gm_set_u8(R(3) + 20, R(7));
    if (CMPS(R(6), 0) != 0) {
        gm_set_u8(R(3) + 7, R(0));
        for (;;) {
            R(4) = gm_u32(R(3) + 16);
            R(0) = gm_u8(R(3) + 7);
            R(4) = R(4) + R(0);
            if (CMPS(R(0) = gm_u8(R(4) + 1), 0) == 0) return;
            GM_LOOP();
            R(4) = gm_u8(R(3) + 7);
            R(0) = R(4) + 1;
            gm_set_u8(R(3) + 7, R(0));
        }
    }
}
/* 0x800879A0: (by use): a leaf */
static void bc_879A0(GM_CTX) {
    if (CMPS(R(5) = gm_u32(R(3) + 16), 0) != 0) {
        R(0) = gm_u8(R(3) + 20);
        R(6) = gm_u8(R(3) + 6);
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u8(R(3) + 8);
            R(0) = gm_u8(R(5) + R(6));
            if (CMPU(R(4), R(0)) < 0) {
                R(4) = gm_u8(R(3) + 8);
                R(0) = R(4) + 1;
                gm_set_u8(R(3) + 8, R(0));
            } else {
                ADDIC(6, 6, -1);
                R(0) = 0;
                gm_set_u8(R(3) + 8, R(0));
                if (CMPS(R(6), 0) < 0) {
                    R(6) = gm_u8(R(3) + 7);
                }
                gm_set_u8(R(3) + 6, R(6));
                R(4) = gm_u8(R(3) + 8);
                R(0) = R(4) + 1;
                gm_set_u8(R(3) + 8, R(0));
            }
        } else {
            R(4) = gm_u8(R(3) + 8);
            R(0) = gm_u8(R(5) + R(6));
            if (CMPU(R(4), R(0)) < 0) {
                R(4) = gm_u8(R(3) + 8);
                R(0) = R(4) + 1;
                gm_set_u8(R(3) + 8, R(0));
            } else {
                R(0) = 0;
                gm_set_u8(R(3) + 8, R(0));
                R(6) = R(6) + 1;
                if (CMPS(R(0) = gm_u8(R(5) + R(6)), 0) == 0) {
                    R(6) = 0;
                }
                gm_set_u8(R(3) + 6, R(6));
                R(4) = gm_u8(R(3) + 8);
                R(0) = R(4) + 1;
                gm_set_u8(R(3) + 8, R(0));
            }
        }
    }
}
/* 0x80087A40: (by use): calls bc_getTexObj, fn_8010AD00 */
static void bc_87A40(GM_CTX) {
    I2_FN(0x80087A40u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u16(R(3) + 4);
    R(3) = gm_u32(D_80429E24);
    if (CMPS(R(0), 30) == 0 || CMPS(R(0), 62) == 0) {
        R(4) = 0;
        BL(0x80087A88u, hle_fn_80089DC0);   /* bc_getTexObj */
        R(4) = gm_u16(R(30) + 4);
        R(5) = R(3);
        R(3) = R(31);
        R(6) = 0;
        BL(0x80087A9Cu, fn_8010AD00);
    } else if (CMPS(R(0), 47) == 0) {
        R(4) = 1;
        BL(0x80087AA8u, hle_fn_80089DC0);   /* bc_getTexObj */
        R(4) = gm_u16(R(30) + 4);
        R(5) = R(3);
        R(3) = R(31);
        R(6) = 0;
        BL(0x80087ABCu, fn_8010AD00);
    } else {
        R(5) = gm_u32(R(30) + 12);
        R(3) = R(31);
        R(6) = gm_u8(R(30) + 6);
        R(4) = R(0);
        BL(0x80087AD4u, fn_8010AD00);
    }
}
/* 0x80087AF0: (by use) an entry added to the list */
static void bc_coinGlow_add(GM_CTX) {
    I2_FN(0x80087AF0u); R11_AT(32);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    R(3) = 24;
    BL(0x80087B20u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(27) + 52);
        gm_set_u32(R(3), R(0));
        gm_set_u32(R(27) + 52, R(3));
    } else {
        R(4) = R(28);
        R(5) = R(29);
        R(6) = R(30);
        R(7) = R(31);
        BL(0x80087B3Cu, hle_fn_80087940);   /* bc_coinGlow_entry_ct */
        R(0) = gm_u32(R(27) + 52);
        gm_set_u32(R(3), R(0));
        gm_set_u32(R(27) + 52, R(3));
    }
}
/* 0x80087C30: (by use) the list deleted */
static void bc_coinGlow_clear(GM_CTX) {
    I2_FN(0x80087C30u);
    NV_R(31, 0);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 52);
    for (;;) {
        if (CMPS(R(4), 0) == 0) break;
        GM_LOOP();
        NV_R(30, gm_u32(R(4)));
        R(3) = R(4);
        gm_set_u32(R(4), R(31));
        BL(0x80087C68u, __dl__FPv_802B9280);
        R(4) = R(30);
    }
    R(0) = 0;
    gm_set_u32(R(29) + 52, R(0));
}
/* 0x80087CA0: (by use) the size of a 48 x 48 texture */
static void bc_tex48_size(GM_CTX) {
    R(4) = 2;
    R(5) = 2;
    hle_fn_80087CB0(ctx, base);   /* bc_tex_size */
}
/* 0x80087CB0: (by use) the size of an r4 x r5 unit texture */
static void bc_tex_size(GM_CTX) {
    I2_FN(0x80087CB0u);
    R(3) = R(4) * 24;
    R(6) = 0;
    R(7) = 0;
    R(0) = R(5) * 24;
    R(5) = 5;
    R(3) = R(3) & 0xFFFFu;
    R(4) = R(0) & 0xFFFFu;
    BL(0x80087CDCu, GXGetTexBufferSize_801C6BA0);
    R(3) = R(3) + 32;
}
/* 0x80087CF0: (by use) a 48 x 48 texture set up */
static void bc_tex48_init(GM_CTX) {
    I2_FN(0x80087CF0u);
    R(5) = 2;
    R(6) = 48;
    R(7) = 48;
    NV_R(31, R(4));
    R(4) = 5;
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x80087D24u, fn_8000EFC0);
    R(0) = 1;
    gm_set_u8(R(31) + 20, R(0));
    R(3) = R(30);
    R(4) = R(31) + 32;
    gm_set_u8(R(31) + 21, R(0));
    R(6) = 96;
    R(7) = 2;
    R(8) = 2;
    R(5) = gm_u32(R(30) + 36);
    BL(0x80087D4Cu, hle_fn_80087D70);
}
/* 0x80087D70: (by use): a leaf */
static void bc_87D70(GM_CTX) {
    GM_FN(0x80087D70u); GM_NV_KEEP;                /* (a frame without a saved LR) */
    R(12) = 0;
    R(10) = 0;
    R(0) = 4;
    for (;;) {
        if (CMPS(R(12), R(8)) >= 0) return;
        GM_LOOP();
        NV_R(31, 1);
        R(11) = 32;
        for (;;) {
            NV_R(30, 0);
            for (;;) {
                if (CMPS(R(30), R(7)) >= 0) break;
                GM_LOOP();
                R(3) = R(30) + R(10);
                R(9) = R(6) + R(3);
                R(3) = (R(9) << 3) & 0x1F00u;
                R(9) = R(9) & 0x1Fu;
                R(3) = R(3) + R(11);
                R(3) = R(9) + R(3);
                R(3) = R(3) << 8;
                R(9) = R(5) + R(3);
                ctx->ctr = R(0);
                R(9) = R(9) + 32;
                for (;;) {
                    R(3) = gm_u16(R(9));
                    gm_set_u16(R(4), R(3));
                    R(3) = gm_u16(R(9) + 2);
                    gm_set_u16(R(4) + 2, R(3));
                    R(3) = gm_u16(R(9) + 4);
                    gm_set_u16(R(4) + 4, R(3));
                    R(3) = gm_u16(R(9) + 6);
                    gm_set_u16(R(4) + 6, R(3));
                    R(3) = gm_u16(R(9) + 8);
                    gm_set_u16(R(4) + 8, R(3));
                    R(3) = gm_u16(R(9) + 10);
                    gm_set_u16(R(4) + 10, R(3));
                    R(3) = gm_u16(R(9) + 12);
                    gm_set_u16(R(4) + 12, R(3));
                    R(3) = gm_u16(R(9) + 14);
                    gm_set_u16(R(4) + 14, R(3));
                    R(3) = gm_u16(R(9) + 16);
                    gm_set_u16(R(4) + 16, R(3));
                    R(3) = gm_u16(R(9) + 18);
                    gm_set_u16(R(4) + 18, R(3));
                    R(3) = gm_u16(R(9) + 20);
                    gm_set_u16(R(4) + 20, R(3));
                    R(3) = gm_u16(R(9) + 22);
                    gm_set_u16(R(4) + 22, R(3));
                    R(3) = gm_u16(R(9) + 24);
                    gm_set_u16(R(4) + 24, R(3));
                    R(3) = gm_u16(R(9) + 26);
                    gm_set_u16(R(4) + 26, R(3));
                    R(3) = gm_u16(R(9) + 28);
                    gm_set_u16(R(4) + 28, R(3));
                    R(3) = gm_u16(R(9) + 30);
                    gm_set_u16(R(4) + 30, R(3));
                    R(3) = gm_u16(R(9) + 32);
                    gm_set_u16(R(4) + 32, R(3));
                    R(3) = gm_u16(R(9) + 34);
                    gm_set_u16(R(4) + 34, R(3));
                    R(3) = gm_u16(R(9) + 36);
                    gm_set_u16(R(4) + 36, R(3));
                    R(3) = gm_u16(R(9) + 38);
                    gm_set_u16(R(4) + 38, R(3));
                    R(3) = gm_u16(R(9) + 40);
                    gm_set_u16(R(4) + 40, R(3));
                    R(3) = gm_u16(R(9) + 42);
                    gm_set_u16(R(4) + 42, R(3));
                    R(3) = gm_u16(R(9) + 44);
                    gm_set_u16(R(4) + 44, R(3));
                    R(3) = gm_u16(R(9) + 46);
                    R(9) = R(9) + 48;
                    gm_set_u16(R(4) + 46, R(3));
                    R(4) = R(4) + 48;
                    if (--ctx->ctr == 0) break;
                    GM_LOOP();
                }
                NV_R(30, R(30) + 1);
            }
            NV_R(31, R(31) + 1);
            R(11) = R(11) + 32;
            if (CMPS(R(31), 7) >= 0) break;
            GM_LOOP();
        }
        R(10) = R(10) + 16;
        R(12) = R(12) + 1;
    }
}
/* 0x80087ED0: (by use) + 84: whether the course needs it */
static void bc_coinGlow_checkUse(GM_CTX) {
    I2_FN(0x80087ED0u);
    R(4) = 24;
    R(5) = 4;
    NV_R(31, R(3));
    R(3) = 8;
    BL(0x80087EF4u, hle_fn_80081BE0);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 84, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 84, R(0));
    }
}
/* 0x80087F30: (by use) empty */
static void bc_empty_87F30(GM_CTX) {
    /* (empty) */
}
/* 0x80087F40: (by use): calls create, addScore, cvtSndObjctPos, startSound; reads DAUDIO_G_PSNDOBJMAP */
static void bc_87F40(GM_CTX) {
    I2_FN(0x80087F40u);
    const gptr sp = gm_frame_sp;
    R(3) = 0;
    R(0) = gm_u8(R(4) + 11);
    NV_R(31, R(4));
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), -1) == 0) {
        R(0) = 0;
        R(3) = 1;
    }
    R(7) = gm_u8(R(4) + 8);
    R(5) = (R(0) << 16) & 0x30000u;
    R(6) = gm_u8(R(4) + 10);
    R(3) = R(3) << 18;
    R(0) = gm_u8(R(4) + 9);
    R(8) = R(7) << 4;
    R(6) = (R(6) << 24) & 0x3000000u;
    LFS(2, R(4) + 4);
    R(7) = R(0) << 8;
    R(0) = gm_u16(R(4) + 12);
    R(8) = R(8) | R(7);
    LFS(1, R(4));
    R(8) = R(8) | R(6);
    LFS(0, F_0_BF38);
    R(8) = R(8) | R(5);
    R(0) = R(0) << 20;
    R(8) = R(8) | R(3);
    STFS(sp + 16, 1);
    R(4) = R(8) | R(0);
    R(5) = sp + 16;
    STFS(sp + 20, 2);
    R(3) = 71;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 24, 0);
    BL(0x80087FD8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(0) = gm_u8(R(31) + 11);
    if (CMPS(R(4) = (uint32_t)(int8_t)R(0), 0) >= 0) {
        R(3) = 10;
        BL(0x80087FECu, hle_addScore__9daPyMng_cFii);
    }
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x80087FFCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 628;
    R(6) = 0;
    BL(0x80088010u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}
/* 0x80088030: (by use): calls addScore, spawnTile, cvtSndObjctPos, startSound; reads DEFFACTORMNG_C_M_INSTANCE,
   DAUDIO_G_PSNDOBJMAP */
static void bc_88030(GM_CTX) {
    I2_FN(0x80088030u);
    const gptr sp = gm_frame_sp;
    LFS(1, R(4) + 4);
    LFS(0, F_16_BF40);
    FS(0, F(1) - F(0));
    LFS(3, R(4));
    LFS(1, F_8_BF3C);
    NV_R(29, R(5));
    R(0) = gm_u8(R(4) + 9);
    FS(1, F(3) + F(1));
    LFS(2, F_0_BF38);
    NV_R(30, (uint32_t)(int8_t)R(0));
    R(0) = gm_u16(R(4) + 10);
    NV_R(31, gm_u8(R(4) + 8));
    STFS(sp + 24, 2);
    NV_R(31, RLWIMI(R(31), R(0), 8, 0xFFFF00u));
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    if (CMPS(R(30), 0) >= 0) {
        R(4) = R(30);
        R(3) = 10;
        BL(0x80088098u, hle_addScore__9daPyMng_cFii);
    }
    if (CMPS(R(30), 0) < 0) {
        NV_R(30, 0);
    }
    R(3) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    R(5) = R(31);
    R(6) = R(30);
    R(4) = sp + 16;
    BL(0x800880B8u, spawnTile__17dEffectBreakMgr_cFP7Point3dUic_800925F0);
    if (CMPS(R(29), 0) == 0) {
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        R(4) = sp + 16;
        BL(0x800880D0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 628;
        R(6) = 0;
        BL(0x800880E4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
}
/* 0x80088100: (by use): calls getLoopPosX; reads DSCSTAGE_C_M_LOOPTYPE */
static void bc_88100(GM_CTX) {
    I2_FN(0x80088100u);
    LFS(31, R(4) + 8);
    LFS(30, R(4) + 4);
    NV_R(31, R(4));
    if (CMPS(R(0) = gm_u32(DSCSTAGE_C_M_LOOPTYPE), 1) == 0) {
        FMR(1, 31);
        BL(0x80088140u, hle_getLoopPosX__10dScStage_cFf);
        FMR(31, 1);
        FMR(1, 30);
        BL(0x8008814Cu, hle_getLoopPosX__10dScStage_cFf);
        FMR(30, 1);
    }
    R(0) = gm_u8(R(31) + 13);
    R(3) = 0;
    if (CMPU(R(0), 3) != 0) {
        if (CMPS(R(0) = gm_u8(R(31) + 14), 0) != 0) {
            R(4) = gm_u32(R(31));
            R(0) = gm_u32(R(4) + 4240);
            if (CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) != 0 || CMPU(R(0) = gm_u8(R(31) + 12), 2) != 0) {
                if (F_LT(F(30), F(31))) {
                    R(3) = 1;
                }
            } else {
                R(0) = gm_u8(R(4) + 840);
                R(4) = D_8042BF48;
                R(0) = R(0) << 2;
                LFS(0, R(4) + R(0));
                FS(31, F(31) + F(0));
                if (F_LT(F(30), F(31))) {
                    R(3) = 1;
                }
            }
        }
    } else if (CMPU(R(0) = gm_u8(R(31) + 12), 1) != 0) {
        if (CMPU(R(0), 3) == 0 && F_LT(F(30), F(31))) {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}
/* 0x80088210: (by use) an item block's content by its number */
static void bc_itemKind(GM_CTX) {
    if (CMPU(R(4), 49) != 0) {
        if (CMPU(R(4), 48) != 0) {
            if (CMPU(R(4), 50) != 0) {
                if (CMPU(R(0) = R(4) - 3, 7) <= 0 || CMPU(R(4), 13) == 0) {
                    R(3) = 4;
                } else {
                    R(3) = 0;
                }
            } else {
                R(3) = 2;
            }
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x80088270: (by use) how many players are not in state fn_80060AB0 */
static void bc_numPlayersLeft(GM_CTX) {
    I2_FN(0x80088270u);
    NV_R(31, 0);
    NV_R(30, 0);
    for (;;) {
        BL(0x800882A8u, hle_getNumInGame__9daPyMng_cFv);
        if (CMPS(R(30), R(3)) >= 0) break;
        GM_LOOP();
        BL(0x80088294u, hle_fn_80060AB0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, R(31) + 1);
        }
        NV_R(30, R(30) + 1);
    }
    BL(0x800882B4u, hle_fn_8005FB00);
    if (CMPS(R(3) = R(3) - R(31), 0) < 0) {
        R(3) = 0;
    }
}
/* 0x800882E0: (by use): calls getPlayer, fn_8013AAA0, create */
static void bc_882E0(GM_CTX) {
    I2_FN(0x800882E0u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_0_BF38);
    NV_R(28, R(4));
    LFS(2, R(4) + 4);
    LFS(1, R(4));
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    R(0) = gm_u32(R(4) + 8);
    NV_R(30, gm_u8(R(4) + 17));
    NV_R(31, R(0) & 0x1Fu);
    R(3) = (uint32_t)(int8_t)R(30);
    BL(0x8008832Cu, hle_getPlayer__9daPyMng_cFi);
    NV_R(29, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 224);
        VCALL(12, 0x80088348u);
        if (CMPS(R(3), 0) != 0 && (R(3) = R(29), BL(0x80088358u, hle_fn_8013AAA0), CMPS(R(3), 0) != 0)) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 108);
            VCALL(12, 0x80088370u);
            NV_R(30, gm_u8(R(3)));
        }
        R(5) = gm_u32(R(28) + 12);
        R(0) = (uint32_t)(int8_t)R(30);
        R(3) = gm_u8(R(28) + 18);
        R(4) = R(0) << 16;
        R(5) = R(5) << 5;
        R(0) = gm_u8(R(28) + 16);
        NV_R(31, R(31) | R(5));
        R(3) = (R(3) << 24) & 0x3000000u;
        NV_R(31, R(31) | R(4));
        R(0) = R(0) << 18;
        NV_R(31, R(31) | R(3));
        R(5) = sp + 8;
        R(4) = R(31) | R(0);
        R(3) = 59;
        R(6) = 0;
        R(7) = 0;
        BL(0x800883B8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    }
}
/* 0x800883E0: (by use): calls getLoopPosX, fn_80077610, bc_itemKind, fn_800775A0 ...; reads DBG_C_M_BG_P */
static void bc_883E0(GM_CTX) {
    I2_FN(0x800883E0u); R11_AT(208);
    const gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(4));
    R(5) = 0x43300000u;
    gm_set_u32(sp + 120, R(5));
    R(0) = R(0) ^ 0x80000000u;
    LFD(1, D_I2F_BF50);
    gm_set_u32(sp + 124, R(0));
    NV_R(16, R(3));
    NV_R(17, R(4));
    NV_R(29, D_802EFF20);
    LFD(0, sp + 120);
    gm_set_u32(sp + 128, R(5));
    FS(1, F(0) - F(1));
    BL(0x8008842Cu, hle_getLoopPosX__10dScStage_cFf);
    FCTIWZ(0, 1);
    NV_R(25, gm_u32(R(17) + 4));
    R(3) = gm_u32(DBG_C_M_BG_P);
    R(6) = 0;
    STFD(sp + 136, 0);
    NV_R(28, 0u - R(25));
    NV_R(26, gm_u32(sp + 140));
    R(5) = R(28) & 0xFFFFu;
    R(4) = R(26) & 0xFFFFu;
    BL(0x80088454u, hle_fn_80077610);
    NV_R(27, R(3) & 0xFFFFu);
    R(3) = R(16);
    R(4) = R(27);
    BL(0x80088464u, hle_fn_80088210);   /* bc_itemKind */
    NV_R(22, gm_u8(R(17) + 12));
    NV_R(24, R(3));
    NV_R(23, gm_u8(R(17) + 14));
    if (CMPU(R(22), 1) <= 0) {
        NV_R(22, 2);
    }
    if (CMPS(R(0) = (uint32_t)(int8_t)R(23), -1) != 0) {
        R(3) = gm_u32(DBG_C_M_BG_P);
        R(4) = R(26) & 0xFFFFu;
        R(5) = R(28) & 0xFFFFu;
        NV_R(21, 0);
        NV_R(20, 0);
        R(6) = 0;
        R(7) = 1;
        BL(0x800884F0u, hle_fn_800775A0);
        NV_R(19, (R(3) >> 10) & 0x3Fu);
        NV_R(18, 0);
        if (CMPU(R(24), 4) != 0) {
            if (CMPU(R(24), 3) == 0) {
                NV_R(24, 0);
            }
        } else {
            NV_R(19, R(27) - 3);
            NV_R(24, 0);
            NV_R(18, 0x800000u);
        }
        R(3) = (uint32_t)(int8_t)R(23);
        BL(0x80088524u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0
            || (R(23) = 0, R(3) = 0, BL(0x80088538u, hle_getPlayer__9daPyMng_cFi), CMPS(R(3), 0) != 0)) {
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 224);
            VCALL(12, 0x80088558u);
            if (CMPS(R(3), 0) != 0) {
                NV_R(23, 0);
            }
            R(3) = (uint32_t)(int8_t)R(23);
            BL(0x8008856Cu, hle_getPlayer__9daPyMng_cFi);
            NV_R(27, R(3));
            if (CMPS(R(3), 0) != 0) {
                R(0) = R(26) ^ 0x80000000u;
                gm_set_u32(sp + 132, R(0));
                LFD(2, D_I2F_BF50);
                NV_R(30, 0);
                LFD(1, sp + 128);
                R(4) = sp + 80;
                LFS(0, F_8_BF3C);
                FS(1, F(1) - F(2));
                gm_set_u32(sp + 80, R(3));
                FS(0, F(0) + F(1));
                STFS(sp + 84, 0);
                LFS(0, R(3) + 172);
                R(3) = R(16);
                STFS(sp + 88, 0);
                gm_set_u8(sp + 92, R(22));
                R(0) = gm_u8(R(17) + 15);
                gm_set_u8(sp + 93, R(0));
                gm_set_u8(sp + 94, R(30));
                BL(0x800885CCu, hle_fn_80088100);
                NV_R(31, R(3));
                if (CMPU(R(24), 1) != 0) {
                    if (CMPU(R(24), 2) == 0) {
                        R(3) = gm_u32(DBG_C_M_BG_P);
                        R(4) = R(26) & 0xFFFFu;
                        R(5) = R(28) & 0xFFFFu;
                        R(6) = 0;
                        R(7) = 0;
                        BL(0x8008877Cu, hle_placeTile__8BgGmBaseFUsUsii);
                        R(0) = R(26) ^ 0x80000000u;
                        gm_set_u32(sp + 124, R(0));
                        R(0) = R(25) ^ 0x80000000u;
                        LFD(2, D_I2F_BF50);
                        gm_set_u32(sp + 132, R(0));
                        R(3) = R(16);
                        LFD(1, sp + 120);
                        R(4) = sp + 24;
                        LFD(0, sp + 128);
                        FS(1, F(1) - F(2));
                        FS(0, F(0) - F(2));
                        STFS(sp + 24, 1);
                        STFS(sp + 28, 0);
                        R(0) = gm_u8(R(17) + 12);
                        gm_set_u8(sp + 32, R(0));
                        gm_set_u8(sp + 33, R(30));
                        R(0) = gm_u8(R(17) + 15);
                        gm_set_u8(sp + 34, R(0));
                        gm_set_u8(sp + 35, R(23));
                        gm_set_u16(sp + 36, R(30));
                        BL(0x800887D0u, hle_fn_80087F40);
                        R(3) = 0;
                        return;
                    }
                    if (CMPS(R(18), 0) == 0) {
                        R(0) = R(19) << 2;
                        R(3) = D_802EFF20;
                        if (CMPU(R(29) = gm_u32(R(3) + R(0)), 27) == 0) {
                            R(12) = gm_u32(R(27) + 96);
                            R(3) = R(27);
                            R(12) = gm_u32(R(12) + 980);
                            VCALL(12, 0x80088818u);
                            R(0) = 0u - R(3);
                            R(0) = R(0) | R(3);
                            SRAWI(3, 0, 31);
                            NV_R(29, R(3) + 2);
                        }
                    } else {
                        R(0) = R(19) << 2;
                        R(3) = D_802EFF20 + 176;
                        NV_R(29, gm_u32(R(3) + R(0)));
                    }
                } else {
                    R(0) = R(19) << 2;
                    R(3) = D_802EFF20 + 240;
                    if (CMPU(R(29) = gm_u32(R(3) + R(0)), 15) == 0 || CMPU(R(29), 31) == 0) {
                        if (CMPS(R(0) = gm_u8(R(17) + 13), 0) == 0) {
                            R(3) = gm_u32(DBG_C_M_BG_P);
                            R(4) = R(26) & 0xFFFFu;
                            R(5) = R(28) & 0xFFFFu;
                            R(6) = 0;
                            R(7) = 0;
                            BL(0x80088618u, hle_placeTile__8BgGmBaseFUsUsii);
                            if (CMPU(R(29), 15) != 0) {
                                R(0) = R(26) ^ 0x80000000u;
                                gm_set_u32(sp + 124, R(0));
                                R(0) = R(25) ^ 0x80000000u;
                                LFD(2, D_I2F_BF50);
                                gm_set_u32(sp + 132, R(0));
                                R(0) = 0;
                                LFD(1, sp + 120);
                                R(3) = R(16);
                                LFD(0, sp + 128);
                                R(4) = sp + 52;
                                FS(1, F(1) - F(2));
                                R(5) = 0;
                                FS(0, F(0) - F(2));
                                STFS(sp + 52, 1);
                                STFS(sp + 56, 0);
                                R(6) = gm_u8(R(17) + 12);
                                gm_set_u8(sp + 60, R(6));
                                gm_set_u8(sp + 61, R(23));
                                gm_set_u16(sp + 62, R(0));
                                BL(0x800886CCu, hle_fn_80088030);
                            } else {
                                R(0) = R(26) ^ 0x80000000u;
                                gm_set_u32(sp + 124, R(0));
                                R(0) = R(25) ^ 0x80000000u;
                                LFD(2, D_I2F_BF50);
                                gm_set_u32(sp + 132, R(0));
                                R(5) = 0;
                                LFD(1, sp + 120);
                                R(3) = R(16);
                                LFD(0, sp + 128);
                                R(4) = sp + 64;
                                FS(1, F(1) - F(2));
                                FS(0, F(0) - F(2));
                                STFS(sp + 64, 1);
                                STFS(sp + 68, 0);
                                R(0) = gm_u8(R(17) + 12);
                                gm_set_u8(sp + 72, R(0));
                                gm_set_u8(sp + 73, R(5));
                                R(0) = gm_u8(R(17) + 15);
                                gm_set_u8(sp + 74, R(0));
                                gm_set_u8(sp + 75, R(23));
                                gm_set_u16(sp + 76, R(5));
                                BL(0x80088678u, hle_fn_80087F40);
                            }
                            R(3) = 0;
                            return;
                        }
                        if (CMPU(R(29), 31) == 0) {
                            NV_R(29, 15);
                        }
                    }
                    if (CMPU(R(29), 4) == 0) {
                        R(0) = R(26) ^ 0x80000000u;
                        gm_set_u32(sp + 124, R(0));
                        R(0) = R(25) ^ 0x80000000u;
                        LFS(0, F_0_BF38);
                        gm_set_u32(sp + 132, R(0));
                        R(4) = sp + 40;
                        LFD(3, D_I2F_BF50);
                        R(5) = 0;
                        LFD(2, sp + 120);
                        R(6) = 0;
                        LFD(1, sp + 128);
                        FS(2, F(2) - F(3));
                        STFS(sp + 48, 0);
                        FS(0, F(1) - F(3));
                        R(3) = gm_u32(D_8042A0D0);
                        STFS(sp + 40, 2);
                        STFS(sp + 44, 0);
                        BL(0x80088730u, fn_800E76A0);
                        R(0) = R(3) - 2;
                        NV_R(20, 1);
                        if (CMPU(R(0), 1) <= 0
                            && (cr_cmp_s(ctx, 0, (int32_t)R(3), 3),
                                R(3) = GM_HA(0x00008000u),
                                R(21) = 0x00008000u,
                                CR_BIT(ctx, 2))) {
                            NV_R(29, 5);
                            NV_R(20, 0);
                        }
                    }
                }
                if (CMPU(R(29), 12) == 0) {
                    if (CMPU(R(24), 1) != 0) {
                        BL(0x8008885Cu, hle_getNumInGame__9daPyMng_cFv);
                        NV_R(19, R(3));
                        R(3) = R(16);
                        BL(0x80088868u, hle_fn_80088270);   /* bc_numPlayersLeft */
                        if (CMPS(R(3), R(19)) >= 0) {
                            NV_R(29, 24);
                        }
                    } else {
                        BL(0x8008883Cu, hle_fn_8005FB00);
                        if (CMPS(R(3), 0) != 0 && (BL(0x80088848u, hle_fn_80060AB0), CMPS(R(3), 0) == 0)) {
                            NV_R(29, 24);
                        }
                    }
                }
                R(0) = gm_u32(R(27) + 4240);
                if (CMPS(R(0) = (uint32_t)(int8_t)R(0), 3) != 0 || CMPS(R(20), 0) != 0) {
                    R(3) = gm_u32(DBG_C_M_BG_P);
                    R(4) = R(26) & 0xFFFFu;
                    R(5) = R(28) & 0xFFFFu;
                    R(6) = 0;
                    R(7) = 0;
                    BL(0x800888C0u, hle_placeTile__8BgGmBaseFUsUsii);
                } else {
                    R(3) = gm_u32(DBG_C_M_BG_P);
                    R(4) = R(26) & 0xFFFFu;
                    R(5) = R(28) & 0xFFFFu;
                    R(6) = 0;
                    R(7) = 14;
                    BL(0x800888A4u, hle_placeTile__8BgGmBaseFUsUsii);
                }
                R(0) = R(26) ^ 0x80000000u;
                gm_set_u32(sp + 124, R(0));
                R(0) = R(25) ^ 0x80000000u;
                LFS(0, F_0_BF38);
                gm_set_u32(sp + 132, R(0));
                R(8) = R(31) << 31;
                LFD(3, D_I2F_BF50);
                R(0) = (uint32_t)(int8_t)R(23);
                LFD(2, sp + 120);
                R(8) = RLWIMI(R(8), R(29), 0, 0x1Fu);
                LFD(1, sp + 128);
                R(3) = R(24) << 5;
                FS(2, F(2) - F(3));
                STFS(sp + 16, 0);
                FS(0, F(1) - F(3));
                R(8) = R(8) | R(3);
                STFS(sp + 8, 2);
                R(8) = R(8) | R(21);
                STFS(sp + 12, 0);
                R(0) = R(0) << 16;
                R(8) = R(8) | R(0);
                R(5) = sp + 8;
                R(4) = gm_u8(R(17) + 15);
                R(0) = (R(22) << 18) & 0x3FC0000u;
                R(3) = 59;
                R(6) = 0;
                R(4) = (R(4) << 24) & 0x3000000u;
                R(7) = 0;
                R(8) = R(8) | R(4);
                R(8) = R(8) | R(0);
                R(4) = R(8) | R(18);
                BL(0x80088940u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                if (CMPU(R(29), 15) != 0) {
                    R(3) = 1;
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
        if (CMPU(R(0) = R(3) - 1, 1) <= 0) {
            gm_set_u32(sp + 96, R(26));
            R(4) = sp + 96;
            gm_set_u32(sp + 100, R(25));
            R(0) = gm_u32(R(17) + 8);
            gm_set_u32(sp + 104, R(0));
            gm_set_u32(sp + 108, R(3));
            R(3) = R(16);
            R(0) = gm_u8(R(17) + 12);
            gm_set_u8(sp + 112, R(0));
            gm_set_u8(sp + 113, R(23));
            R(0) = gm_u8(R(17) + 15);
            gm_set_u8(sp + 114, R(0));
            BL(0x800884C8u, hle_fn_80088970);
        }
        R(3) = 0;
    }
}
/* 0x80088970: (by use): calls getLoopPosX, placeTile, bc_87F40, bc_88030; reads DBG_C_M_BG_P */
static void bc_88970(GM_CTX) {
    I2_FN(0x80088970u); R11_AT(96);
    const gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(4));
    R(5) = 0x43300000u;
    gm_set_u32(sp + 40, R(5));
    NV_R(29, R(3));
    R(0) = R(0) ^ 0x80000000u;
    LFD(1, D_I2F_BF50);
    gm_set_u32(sp + 44, R(0));
    NV_R(30, R(4));
    LFD(0, sp + 40);
    gm_set_u32(sp + 48, R(5));
    FS(1, F(0) - F(1));
    BL(0x800889B4u, hle_getLoopPosX__10dScStage_cFf);
    FCTIWZ(0, 1);
    R(0) = gm_u32(R(30) + 12);
    NV_R(27, gm_u32(R(30) + 4));
    NV_R(31, 0);
    STFD(sp + 56, 0);
    NV_R(28, gm_u32(sp + 60));
    R(5) = 0;
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(0), 2) == 0) {
            R(4) = gm_u32(R(30) + 8);
            R(3) = D_802F0050;
            R(0) = R(4) << 1;
            NV_R(31, gm_u16(R(3) + R(0)));
            if (CMPU(R(4), 4) == 0) {
                R(5) = 1;
            }
        }
    } else {
        NV_R(31, 3);
    }
    if (CMPS(R(5), 0) != 0) {
        R(0) = 0u - R(27);
        R(3) = gm_u32(DBG_C_M_BG_P);
        R(4) = R(28) & 0xFFFFu;
        R(6) = 0;
        R(5) = R(0) & 0xFFFFu;
        R(7) = 11;
        BL(0x80088A4Cu, hle_placeTile__8BgGmBaseFUsUsii);
    } else {
        R(0) = 0u - R(27);
        R(3) = gm_u32(DBG_C_M_BG_P);
        R(4) = R(28) & 0xFFFFu;
        R(6) = 0;
        R(5) = R(0) & 0xFFFFu;
        R(7) = 0;
        BL(0x80088A2Cu, hle_placeTile__8BgGmBaseFUsUsii);
    }
    if (CMPU(R(7) = gm_u8(R(30) + 16), 2) != 0 || CMPU(R(0) = gm_u32(R(30) + 8), 1) == 0) {
        R(0) = R(28) ^ 0x80000000u;
        gm_set_u32(sp + 52, R(0));
        R(0) = R(27) ^ 0x80000000u;
        R(6) = gm_u8(R(30) + 16);
        gm_set_u32(sp + 44, R(0));
        R(3) = R(29);
        LFD(2, D_I2F_BF50);
        R(4) = sp + 24;
        LFD(1, sp + 48);
        R(5) = 0;
        LFD(0, sp + 40);
        FS(1, F(1) - F(2));
        R(0) = gm_u8(R(30) + 17);
        FS(0, F(0) - F(2));
        gm_set_u8(sp + 32, R(6));
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        gm_set_u8(sp + 33, R(0));
        gm_set_u16(sp + 34, R(31));
        BL(0x80088AB4u, hle_fn_80088030);
    } else {
        R(0) = R(28) ^ 0x80000000u;
        gm_set_u32(sp + 52, R(0));
        R(0) = R(27) ^ 0x80000000u;
        R(5) = gm_u8(R(30) + 18);
        gm_set_u32(sp + 44, R(0));
        R(6) = 1;
        LFD(2, D_I2F_BF50);
        R(3) = R(29);
        LFD(1, sp + 48);
        R(4) = sp + 8;
        LFD(0, sp + 40);
        FS(1, F(1) - F(2));
        R(0) = gm_u8(R(30) + 17);
        FS(0, F(0) - F(2));
        gm_set_u8(sp + 16, R(7));
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        gm_set_u8(sp + 17, R(6));
        gm_set_u8(sp + 18, R(5));
        gm_set_u8(sp + 19, R(0));
        gm_set_u16(sp + 20, R(31));
        BL(0x80088B10u, hle_fn_80087F40);
    }
}
/* 0x80088B30: (by use): calls getLoopPosX, getUnitType, getUnitKind, placeTile ...; reads DBG_C_M_BG_P */
static void bc_88B30(GM_CTX) {
    I2_FN(0x80088B30u);
    const gptr sp = gm_frame_sp;
    R(3) = gm_u32(R(4));
    R(0) = 0x43300000u;
    LFD(1, D_I2F_BF50);
    gm_set_u32(sp + 24, R(0));
    R(0) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    LFD(0, sp + 24);
    FS(1, F(0) - F(1));
    NV_R(29, R(4));
    BL(0x80088B80u, hle_getLoopPosX__10dScStage_cFf);
    R(0) = gm_u8(R(29) + 9);
    FMR(31, 1);
    if (CMPS(R(30) = (uint32_t)(int8_t)R(0), -1) == 0) {
        NV_R(30, 3);
    }
    R(3) = gm_u32(R(29) + 4);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 32, R(0));
    FMR(1, 31);
    R(0) = 0u - R(3);
    LFD(2, D_I2F_BF50);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(0));
    R(3) = 0;
    LFD(0, sp + 32);
    FS(30, F(0) - F(2));
    FMR(2, 30);
    BL(0x80088BCCu, hle_getUnitType__5dBc_cFffUc);
    FMR(1, 31);
    NV_R(31, R(3));
    FMR(2, 30);
    R(3) = 0;
    BL(0x80088BE0u, hle_getUnitKind__5dBc_cFffUc);
    R(3) = R(3) & 0xFFu;
    R(4) = 0;
    if (CMPS(R(31), 0) == 0 || CMPS(R(0) = R(31) & 0x1Cu, 0) != 0) {
        if (CMPS(R(3), 0) != 0) {
            R(4) = 1;
        }
    } else {
        R(4) = 1;
    }
    if (CMPS(R(4), 0) != 0) {
        FCTIWZ(0, 31);
        R(0) = gm_u32(R(29) + 4);
        R(3) = gm_u32(DBG_C_M_BG_P);
        R(6) = 0;
        STFD(sp + 32, 0);
        R(5) = R(0) & 0xFFFFu;
        R(4) = gm_u32(sp + 36);
        R(7) = 0;
        R(4) = R(4) & 0xFFFFu;
        BL(0x80088C3Cu, hle_placeTile__8BgGmBaseFUsUsii);
    }
    R(4) = gm_u32(R(29) + 4);
    R(3) = 0x43300000u;
    R(0) = gm_u8(R(29) + 8);
    R(4) = 0u - R(4);
    LFS(0, F_0_BF38);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(4));
    LFD(2, D_I2F_BF50);
    gm_set_u32(sp + 32, R(3));
    LFD(1, sp + 32);
    STFS(sp + 8, 31);
    FS(1, F(1) - F(2));
    STFS(sp + 16, 0);
    STFS(sp + 12, 1);
    if (CMPU(R(0), 4) != 0) {
        R(0) = (R(30) << 12) & 0xF000u;
        R(5) = sp + 8;
        R(4) = R(0) | 0x9u;
        R(3) = 401;
        R(6) = 0;
        R(7) = 0;
        BL(0x80088CB8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    } else {
        R(0) = (R(30) << 12) & 0xF000u;
        R(5) = sp + 8;
        R(4) = R(0) | 0x10000u;
        R(3) = 407;
        R(6) = 0;
        R(7) = 0;
        BL(0x80088C98u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    }
}
/* 0x80088CF0: (by use): calls getLoopPosX, placeTile, create; reads DBG_C_M_BG_P */
static void bc_88CF0(GM_CTX) {
    I2_FN(0x80088CF0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    if (CMPS(R(0) = gm_u32(R(3)), 0) == 0) {
        LFS(1, R(4));
        BL(0x80088D18u, hle_getLoopPosX__10dScStage_cFf);
        LFS(4, R(31) + 4);
        FCTIWZ(0, 1);
        LFS(3, F_0_BF38);
        R(6) = 0;
        FCTIWZ(2, 4);
        STFD(sp + 32, 0);
        FNEG(0, 4);
        STFD(sp + 24, 2);
        R(7) = 0;
        R(4) = gm_u32(sp + 36);
        R(0) = gm_u32(sp + 28);
        STFS(sp + 8, 1);
        R(4) = R(4) & 0xFFFFu;
        R(3) = gm_u32(DBG_C_M_BG_P);
        R(5) = R(0) & 0xFFFFu;
        STFS(sp + 12, 0);
        STFS(sp + 16, 3);
        BL(0x80088D60u, hle_placeTile__8BgGmBaseFUsUsii);
        R(5) = sp + 8;
        R(3) = 468;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80088D78u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    }
}
/* 0x80088D90: (by use): calls fn_800D80D0 */
static void bc_88D90(GM_CTX) {
    I2_FN(0x80088D90u);
    NV_R(31, R(3));
    BL(0x80088DA8u, hle_fn_800D80D0);
    LFS(0, R(31) + 44);
    FS(0, F(0) + F(1));
    STFS(R(31) + 44, 0);
}
/* 0x80088DD0: (by use): calls fn_800D80B0, fn_800DF860, rndInt, bc_88E80 */
static void bc_88DD0(GM_CTX) {
    I2_FN(0x80088DD0u);
    const gptr sp = gm_frame_sp;
    LFS(4, F_0_BF64);
    FMR(5, 4);
    LFS(1, F_0_05);
    NV_R(31, R(3));
    LFS(2, F_0_01_BF5C);
    LFS(3, F_2_BF60);
    LFS(6, F_0_1_BF68);
    BL(0x80088E00u, hle_fn_800D80B0);
    R(0) = 128;
    gm_set_u32(sp + 8, R(0));
    R(3) = R(31) + 24;
    R(4) = 64;
    R(5) = 32;
    R(6) = 2;
    R(7) = 2048;
    R(8) = 0;
    R(9) = 0;
    R(10) = 8;
    BL(0x80088E2Cu, fn_800DF860);
    LFS(0, F_0_BF64);
    R(0) = 0;
    STFS(R(31) + 44, 0);
    R(3) = 0x10000u;
    STFS(R(31) + 48, 0);
    gm_set_u16(R(31) + 52, R(0));
    gm_set_u8(R(31) + 58, R(0));
    gm_set_u8(R(31) + 59, R(0));
    BL(0x80088E50u, hle_rndInt__8dGameComFUl);
    gm_set_u16(R(31) + 54, R(3));
    R(3) = 0x10000u;
    BL(0x80088E5Cu, hle_rndInt__8dGameComFUl);
    gm_set_u16(R(31) + 56, R(3));
    R(3) = R(31);
    BL(0x80088E68u, hle_fn_80088E80);
}
/* 0x80088E80: (by use): calls fn_800DF890, fn_8015F140, SinFIdx, bc_88D90 */
static void bc_88E80(GM_CTX) {
    I2_FN(0x80088E80u);
    const gptr sp = gm_frame_sp;
    LFS(31, F_0_BF64);
    NV_R(31, R(3));
    if (CMPS(R(5) = gm_u8(R(3) + 58), 0) != 0 && (LFS(31, R(3) + 68), CMPU(R(5), 2) >= 0)) {
        R(4) = R(5) - 1;
        R(0) = 0x43300000u;
        R(4) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(4));
        LFD(2, D_I2F_BF70);
        gm_set_u32(sp + 16, R(0));
        LFS(0, F_2_BF60);
        LFD(1, sp + 16);
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        FS(31, F(31) + F(0));
    }
    R(0) = gm_u8(R(3) + 59);
    if (CMPU(R(5), R(0)) > 0) {
        R(4) = (uint32_t)(int32_t)gm_s16(R(3) + 24);
        R(0) = (uint32_t)(int32_t)gm_s16(R(3) + 38);
        R(0) = R(4) + R(0);
        gm_set_u16(R(3) + 24, R(0));
    }
    R(3) = R(3) + 24;
    BL(0x80088F08u, fn_800DF890);
    FMR(1, 31);
    LFS(2, R(31) + 76);
    LFS(3, R(31) + 72);
    R(3) = R(31) + 48;
    LFS(4, R(31) + 80);
    BL(0x80088F20u, hle_fn_8015F140);
    R(4) = (uint32_t)(int32_t)gm_s16(R(31) + 54);
    R(3) = sp + 10;
    R(0) = (uint32_t)(int32_t)gm_s16(R(31) + 84);
    R(4) = R(4) + R(0);
    gm_set_u16(R(31) + 54, R(4));
    gm_set_u16(sp + 10, R(4));
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625_BF6C);
    FS(1, F(0) * F(1));
    BL(0x80088F48u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(31) + 60);
    R(3) = R(31);
    LFS(0, R(31) + 48);
    FS(1, F(1) * F(2));
    FS(0, F(1) - F(0));
    STFS(R(31) + 44, 0);
    BL(0x80088F64u, hle_fn_80088D90);
    R(4) = (uint32_t)(int32_t)gm_s16(R(31) + 56);
    R(3) = sp + 8;
    R(0) = (uint32_t)(int32_t)gm_s16(R(31) + 86);
    R(4) = R(4) + R(0);
    gm_set_u16(R(31) + 56, R(4));
    gm_set_u16(sp + 8, R(4));
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625_BF6C);
    FS(1, F(0) * F(1));
    BL(0x80088F8Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + 64);
    R(0) = gm_u8(R(31) + 58);
    FS(0, F(1) * F(0));
    gm_set_u8(R(31) + 59, R(0));
    FCTIWZ(0, 0);
    STFD(sp + 16, 0);
    R(0) = gm_u32(sp + 20);
    gm_set_u16(R(31) + 52, R(0));
}
/* 0x80088FD0: __dt__Q23m3d9capture_cFv */
static void bc_dt_88FD0(GM_CTX) {
    I2_FN(0x80088FD0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0
        || (R(4) = D_80310A78, gm_set_u32(R(3), R(4)), BL(0x80089004u, fn_801693A0), CMPS(R(31), 0) <= 0)) {
        R(3) = R(30);
    } else {
        R(3) = R(30);
        BL(0x80089014u, __dl__FPv_802B9280);
        R(3) = R(30);
    }
}
/* 0x80089030: (by use) the area's BGM as 0 - 5 */
static void bc_getBgmKind(GM_CTX) {
    I2_FN(0x80089030u);
    R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(3) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = R(0) * 944;
    R(3) = R(3) + R(0);
    if (CMPS(R(0) = gm_u32(R(3) + 44), 0) == 0) {
        R(3) = 0;
    }
    R(4) = gm_u8(R(4) + 4623);
    BL(0x8008906Cu, hle_fn_8008E6B0);
    if (CMPS(R(0) = R(3) & 0xFFFFu, 4) == 0) {
        R(3) = 1;
    } else if (CMPS(R(0), 5) == 0) {
        R(3) = 2;
    } else if (CMPS(R(0), 2) == 0) {
        R(3) = 3;
    } else if (CMPS(R(0), 18) == 0) {
        R(3) = 4;
    } else if (CMPS(R(0), 19) == 0) {
        R(3) = 5;
    } else {
        R(3) = 0;
    }
}
/* 0x800890E0: (by use) a field setter (the symbol map's name is only a signature match) */
static void bc_setField_890E0(GM_CTX) {
    R(3) = D_80310A88;
    R(3) = D_80310A88 + 12;
}
/* 0x800890F0: (by use) (the symbol map's name is only a signature match) */
static void bc_getField_890F0(GM_CTX) {
    I2_FN(0x800890F0u);
    R(3) = 1;
    BL(0x80089104u, GXSetAlphaUpdate_801C8E40);
    R(3) = 1;
    BL(0x8008910Cu, GXSetColorUpdate_801C8E10);
}
/* 0x80089120: (by use) GX alpha and colour update on */
static void bc_gxUpdateOn(GM_CTX) {
    I2_FN(0x80089120u);
    R(3) = 1;
    BL(0x80089134u, GXSetAlphaUpdate_801C8E40);
    R(3) = 1;
    BL(0x8008913Cu, GXSetColorUpdate_801C8E10);
}
/* 0x80089150: (by use): calls __ct */
static void bc_89150(GM_CTX) {
    I2_FN(0x80089150u);
    R(4) = D_80310B70;
    NV_R(31, R(3));
    gm_set_u32(R(3), R(4));
    R(3) = R(3) + 4;
    BL(0x80089178u, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 32, R(0));
    R(3) = R(31);
    gm_set_u32(R(31) + 36, R(0));
    gm_set_u32(R(31) + 40, R(0));
    gm_set_u32(R(31) + 52, R(0));
    gm_set_u32(R(31) + 56, R(0));
    gm_set_u32(R(31) + 60, R(0));
    gm_set_u32(R(31) + 128, R(0));
    gm_set_u32(R(31) + 132, R(0));
    gm_set_u32(R(31) + 136, R(0));
    gm_set_u32(R(31) + 144, R(0));
    gm_set_u8(R(31) + 148, R(0));
    gm_set_u32(R(31) + 44, R(0));
    gm_set_u32(R(31) + 48, R(0));
    gm_set_u32(R(31) + 64, R(0));
    gm_set_u32(R(31) + 68, R(0));
    gm_set_u32(R(31) + 72, R(0));
    gm_set_u32(R(31) + 76, R(0));
    gm_set_u32(R(31) + 80, R(0));
    gm_set_u32(R(31) + 84, R(0));
    gm_set_u32(R(31) + 88, R(0));
    gm_set_u32(R(31) + 92, R(0));
    gm_set_u32(R(31) + 96, R(0));
    gm_set_u32(R(31) + 100, R(0));
    gm_set_u32(R(31) + 104, R(0));
    gm_set_u32(R(31) + 108, R(0));
    gm_set_u32(R(31) + 112, R(0));
    gm_set_u32(R(31) + 116, R(0));
    gm_set_u32(R(31) + 120, R(0));
    gm_set_u32(R(31) + 124, R(0));
    gm_set_u32(D_80429E24, R(31));
}
/* 0x80089210: (by use): calls fn_8016A5D0, fn_8016A880, __dt, __dl */
static void bc_89210(GM_CTX) {
    I2_FN(0x80089210u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(28);
    } else {
        R(4) = D_80310B70;
        gm_set_u32(R(3), R(4));
        BL(0x8008924Cu, hle_fn_8016A5D0);
        if (CMPU(R(0) = gm_u32(R(28) + 24), R(3)) != 0) {
            NV_R(30, 0);
            NV_R(31, 0);
            for (;;) {
                R(3) = R(28) + R(31);
                if (CMPS(R(3) = gm_u32(R(3) + 44), 0) != 0) {
                    R(12) = gm_u32(R(3));
                    R(12) = gm_u32(R(12) + 16);
                    VCALL(12, 0x80089280u);
                }
                NV_R(30, R(30) + 1);
                NV_R(31, R(31) + 4);
                if (CMPS(R(30), 2) >= 0) break;
                GM_LOOP();
            }
            R(3) = R(28) + 4;
            BL(0x80089298u, hle_fn_8016A880);
        }
        R(0) = 0;
        gm_set_u32(R(28) + 112, R(0));
        R(3) = R(28) + 4;
        R(4) = -1;
        gm_set_u32(R(28) + 116, R(0));
        gm_set_u32(R(28) + 120, R(0));
        gm_set_u32(R(28) + 124, R(0));
        gm_set_u32(D_80429E24, R(0));
        BL(0x800892BCu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(29), 0) <= 0) {
            R(3) = R(28);
        } else {
            R(3) = R(28);
            BL(0x800892CCu, __dl__FPv_802B9280);
            R(3) = R(28);
        }
    }
}
/* 0x800892F0: (by use): calls fn_8016A960, fn_80081BE0, __nw, __ct ...; reads DVDCLASS, DBG_C_M_BG_P */
static void bc_892F0(GM_CTX) {
    I2_FN(0x800892F0u); R11_AT(96);
    const gptr sp = gm_frame_sp;
    R(4) = MHEAP_GAMEHEAPS;
    NV_R(28, R(3));
    R(5) = gm_u32(MHEAP_GAMEHEAPS + 8);
    NV_R(30, D_80310A88);
    R(7) = 32;
    R(4) = 0x0000C000u;
    R(8) = 0;
    R(6) = D_80310A88 + 64;
    R(3) = R(3) + 4;
    BL(0x80089340u, hle_fn_8016A960);
    R(3) = 1;
    R(4) = 42;
    R(5) = 1;
    BL(0x80089350u, hle_fn_80081BE0);
    NV_R(31, R(3));
    R(3) = 16;
    BL(0x8008935Cu, __nw__FUl_802B9210);
    NV_R(27, R(3));
    if (CMPS(R(3), 0) != 0) {
        BL(0x8008936Cu, hle___ct__Q23m3d9scnLeaf_cFv);
        R(0) = 0;
        R(3) = D_80310D60;
        gm_set_u32(R(27), R(3));
        gm_set_u32(R(27) + 8, R(0));
        gm_set_u32(R(27) + 12, R(0));
    }
    gm_set_u32(R(28) + 32, R(27));
    R(3) = R(27);
    R(4) = R(28) + 4;
    R(7) = FN_hidh_conn_dereg;
    R(5) = 1;
    R(6) = -1;
    R(8) = 0;
    BL(0x800893A8u, hle_fn_8008A5E0);
    if (CMPS(R(31), 0) != 0) {
        R(3) = 16;
        BL(0x800893B8u, __nw__FUl_802B9210);
        NV_R(27, R(3));
        if (CMPS(R(3), 0) != 0) {
            BL(0x800893C8u, hle___ct__Q23m3d9scnLeaf_cFv);
            R(0) = 0;
            R(3) = D_80310D60;
            gm_set_u32(R(27), R(3));
            gm_set_u32(R(27) + 8, R(0));
            gm_set_u32(R(27) + 12, R(0));
        }
        gm_set_u32(R(28) + 152, R(27));
        R(3) = R(27);
        R(4) = R(28) + 4;
        R(7) = FN_80089120;
        R(5) = 18;
        R(6) = -1;
        R(8) = 0;
        BL(0x80089404u, hle_fn_8008A5E0);
    }
    R(3) = 20;
    BL(0x8008940Cu, __nw__FUl_802B9210);
    NV_R(27, R(3));
    if (CMPS(R(3), 0) != 0) {
        BL(0x8008941Cu, hle___ct__Q23m3d9scnLeaf_cFv);
        R(0) = 0;
        R(3) = D_80310D80;
        gm_set_u32(R(27), R(3));
        gm_set_u32(R(27) + 12, R(0));
    }
    gm_set_u32(R(28) + 36, R(27));
    R(3) = R(27);
    R(4) = R(28) + 4;
    R(5) = 5;
    R(6) = 6;
    R(7) = 0;
    BL(0x8008944Cu, hle_fn_8008A2E0);
    R(3) = 20;
    BL(0x80089454u, __nw__FUl_802B9210);
    NV_R(27, R(3));
    if (CMPS(R(3), 0) != 0) {
        BL(0x80089464u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(0) = 0;
        R(3) = D_80310D80;
        gm_set_u32(R(27), R(3));
        gm_set_u32(R(27) + 12, R(0));
    }
    gm_set_u32(R(28) + 40, R(27));
    R(3) = R(27);
    R(4) = R(28) + 4;
    R(5) = 9;
    R(6) = 39;
    R(7) = 0;
    BL(0x80089494u, hle_fn_8008A2E0);
    BL(0x80089498u, hle_fn_800872E0);   /* bc_farClipZ */
    FMR(31, 1);
    R(3) = 24;
    BL(0x800894A4u, __nw__FUl_802B9210);
    NV_R(27, R(3));
    if (CMPS(R(3), 0) != 0) {
        BL(0x800894B4u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(0) = 255;
        R(3) = D_80310D18;
        gm_set_u32(R(27), R(3));
        gm_set_u32(R(27) + 16, R(0));
    }
    FMR(1, 31);
    gm_set_u32(R(28) + 52, R(27));
    R(5) = gm_u32(R(28) + 36);
    R(3) = R(27);
    R(4) = R(28) + 4;
    R(6) = -1;
    R(7) = 130;
    R(8) = 1;
    BL(0x800894ECu, hle_fn_8008B030);
    R(3) = 24;
    BL(0x800894F4u, __nw__FUl_802B9210);
    NV_R(27, R(3));
    if (CMPS(R(3), 0) != 0) {
        BL(0x80089504u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(0) = 255;
        R(3) = D_80310D18;
        gm_set_u32(R(27), R(3));
        gm_set_u32(R(27) + 16, R(0));
    }
    gm_set_u32(R(28) + 56, R(27));
    R(3) = R(27);
    R(5) = gm_u32(R(28) + 40);
    R(4) = R(28) + 4;
    LFS(1, F_3600_BF80);
    R(6) = -1;
    R(7) = 131;
    R(8) = 0;
    BL(0x8008953Cu, hle_fn_8008B030);
    R(3) = sp + 12;
    BL(0x80089544u, fn_800CD330);
    R(3) = gm_u32(R(28) + 56);
    R(0) = gm_u8(sp + 12);
    NV_R(23, R(28));
    gm_set_u8(R(3) + 16, R(0));
    NV_R(27, D_80310D40);
    NV_R(25, 0);
    NV_R(24, D_8042BF78);
    R(0) = gm_u8(sp + 13);
    gm_set_u8(R(3) + 17, R(0));
    R(0) = gm_u8(sp + 14);
    gm_set_u8(R(3) + 18, R(0));
    R(0) = gm_u8(sp + 15);
    gm_set_u8(R(3) + 19, R(0));
    for (;;) {
        R(3) = 40;
        BL(0x80089584u, __nw__FUl_802B9210);
        NV_R(29, R(3));
        if (CMPS(R(3), 0) != 0) {
            BL(0x80089594u, hle___ct__Q23m3d9scnLeaf_cFv);
            gm_set_u32(R(29), R(27));
            R(3) = R(29) + 8;
            BL(0x800895A0u, hle_fn_8016A2F0);
        }
        gm_set_u32(R(23) + 44, R(29));
        R(3) = R(29);
        R(4) = R(28) + 4;
        R(5) = gm_u32(R(24));
        BL(0x800895B4u, hle_fn_8008A6D0);
        NV_R(25, R(25) + 1);
        NV_R(24, R(24) + 4);
        NV_R(23, R(23) + 4);
        if (CMPS(R(25), 2) >= 0) break;
        GM_LOOP();
    }
    R(3) = 144;
    BL(0x800895D0u, __nw__FUl_802B9210);
    NV_R(27, R(3));
    if (CMPS(R(3), 0) != 0) {
        BL(0x800895E0u, hle_fn_802C3630);
        R(4) = D_80310B80;
        gm_set_u32(R(27) + 4, R(4));
        R(0) = D_80310B80 + 12;
        gm_set_u32(R(27) + 16, R(0));
        R(3) = D_80310B80 + 28;
        R(0) = D_80310B80 + 80;
        gm_set_u32(R(27) + 20, R(3));
        gm_set_u32(R(27) + 24, R(0));
    }
    gm_set_u32(R(28) + 60, R(27));
    R(3) = R(27);
    R(4) = R(28) + 4;
    BL(0x80089614u, hle_fn_802C32B0);
    R(3) = gm_u32(R(28) + 60);
    R(4) = 0;
    R(5) = 16;
    R(6) = 1;
    R(3) = R(3) + 8;
    BL(0x8008962Cu, hle_fn_802C8000);
    R(3) = gm_u32(R(28) + 60);
    R(4) = 1;
    R(5) = 17;
    R(6) = 1;
    R(3) = R(3) + 8;
    BL(0x80089644u, hle_fn_802C8000);
    R(3) = gm_u32(R(28) + 60);
    R(4) = 2;
    R(5) = 18;
    R(6) = 1;
    R(3) = R(3) + 8;
    BL(0x8008965Cu, hle_fn_802C8000);
    R(3) = gm_u32(DVDCLASS);
    R(5) = D_80310A88 + 96;
    R(4) = D_80310A88 + 112;
    R(3) = R(3) + 4;
    BL(0x80089670u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3);
    R(3) = sp + 16;
    BL(0x8008967Cu, hle_fn_802C7B70);
    R(4) = gm_u32(R(28) + 60);
    NV_R(29, 0);
    R(0) = gm_u16(R(4) + 28);
    R(0) = R(0) | 0x8u;
    gm_set_u16(R(4) + 28, R(0));
    R(0) = gm_u32(sp + 20);
    R(3) = gm_u32(sp + 16);
    gm_set_u32(R(4) + 60, R(3));
    gm_set_u32(R(4) + 64, R(0));
    R(0) = gm_u32(sp + 28);
    R(3) = gm_u32(sp + 24);
    gm_set_u32(R(4) + 68, R(3));
    gm_set_u32(R(4) + 72, R(0));
    R(0) = gm_u32(sp + 36);
    R(3) = gm_u32(sp + 32);
    gm_set_u32(R(4) + 76, R(3));
    gm_set_u32(R(4) + 80, R(0));
    R(0) = gm_u32(sp + 44);
    R(3) = gm_u32(sp + 40);
    gm_set_u32(R(4) + 84, R(3));
    gm_set_u32(R(4) + 88, R(0));
    BL(0x800896D4u, hle_fn_80089030);   /* bc_getBgmKind */
    if (CMPS(R(3), 1) == 0) {
        R(3) = gm_u32(DVDCLASS);
        R(5) = D_80310A88 + 124;
        R(4) = D_80310A88 + 112;
        R(3) = R(3) + 4;
        BL(0x8008971Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
        NV_R(29, R(3));
    } else if (CMPS(R(3), 2) == 0) {
        R(3) = gm_u32(DVDCLASS);
        R(5) = D_80310A88 + 148;
        R(4) = D_80310A88 + 112;
        R(3) = R(3) + 4;
        BL(0x80089738u, hle__Z19RetrieveFileFromArcPvPcS0_);
        NV_R(29, R(3));
    } else if (CMPS(R(3), 3) == 0) {
        R(3) = gm_u32(DVDCLASS);
        R(5) = D_80310A88 + 172;
        R(4) = D_80310A88 + 112;
        R(3) = R(3) + 4;
        BL(0x80089754u, hle__Z19RetrieveFileFromArcPvPcS0_);
        NV_R(29, R(3));
    } else if (CMPS(R(3), 4) == 0) {
        R(3) = gm_u32(DVDCLASS);
        R(5) = D_80310A88 + 192;
        R(4) = D_80310A88 + 112;
        R(3) = R(3) + 4;
        BL(0x80089770u, hle__Z19RetrieveFileFromArcPvPcS0_);
        NV_R(29, R(3));
    } else if (CMPS(R(3), 5) == 0) {
        R(3) = gm_u32(DVDCLASS);
        R(5) = D_80310A88 + 212;
        R(4) = D_80310A88 + 112;
        R(3) = R(3) + 4;
        BL(0x8008978Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
        NV_R(29, R(3));
    } else if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(28) + 60);
        R(0) = 2;
        LFS(0, F_7750);
        STFS(R(3) + 36, 0);
        LFS(0, D_80429E20);
        R(3) = gm_u32(R(28) + 60);
        STFS(R(3) + 40, 0);
        R(3) = gm_u32(R(28) + 60);
        gm_set_u32(R(3) + 52, R(0));
        R(3) = gm_u32(R(28) + 60);
        gm_set_u32(R(3) + 32, R(0));
        R(3) = gm_u32(R(28) + 60);
        R(0) = gm_u8(R(3));
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3), R(0));
    }
    if (CMPS(R(29), 0) == 0) {
        R(3) = gm_u32(R(28) + 60);
        R(0) = gm_u8(R(3));
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3), R(0));
    } else {
        R(3) = gm_u32(R(28) + 60);
        R(4) = R(29);
        R(3) = R(3) + 24;
        BL(0x800897E8u, hle_fn_80089EC0);
    }
    NV_R(25, R(28));
    NV_R(24, D_802F0060);
    NV_R(23, D_802F0090);
    NV_R(27, BGGMEFFECTRENDERER___VT);
    NV_R(22, 0);
    NV_R(29, -1);
    for (;;) {
        R(3) = 12;
        BL(0x80089828u, __nw__FUl_802B9210);
        NV_R(26, R(3));
        if (CMPS(R(3), 0) != 0) {
            BL(0x80089838u, hle___ct__Q23m3d9scnLeaf_cFv);
            gm_set_u32(R(26), R(27));
            gm_set_u32(R(26) + 8, R(29));
        }
        gm_set_u32(R(25) + 64, R(26));
        R(3) = R(26);
        R(4) = R(28) + 4;
        R(6) = gm_u32(R(23));
        R(12) = gm_u32(R(26));
        R(5) = -1;
        R(7) = gm_u32(R(24));
        R(12) = gm_u32(R(12) + 32);
        VCALL(12, 0x80089868u);
        NV_R(22, R(22) + 1);
        NV_R(24, R(24) + 4);
        NV_R(23, R(23) + 4);
        NV_R(25, R(25) + 4);
        if (CMPS(R(22), 12) >= 0) break;
        GM_LOOP();
    }
    NV_R(26, gm_u32(DBG_C_M_BG_P));
    R(3) = R(28) + 4;
    R(4) = 0;
    R(5) = 512;
    R(6) = 127;
    BL(0x80089898u, fn_8000F4B0);
    gm_set_u32(R(28) + 112, R(3));
    R(3) = R(26);
    R(4) = 2;
    BL(0x800898A8u, hle_fn_80077980);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(28) + 4;
        R(4) = 0;
        R(5) = 512;
        R(6) = 2;
        BL(0x800898C4u, fn_8000F4B0);
        gm_set_u32(R(28) + 116, R(3));
        BL(0x800898CCu, isCaveMask__8dMaskMngFv_800CD2C0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 40;
            BL(0x800898DCu, __nw__FUl_802B9210);
            NV_R(26, R(3));
            if (CMPS(R(3), 0) != 0) {
                BL(0x800898ECu, hle___ct__Q23m3d9scnLeaf_cFv);
                R(3) = R(26) + 8;
                R(4) = D_802FE428;
                gm_set_u32(R(26), R(4));
                BL(0x80089900u, hle___ct__12mAllocator_cFv);
                R(0) = 0;
                gm_set_u32(R(26) + 36, R(0));
            }
            gm_set_u32(R(28) + 124, R(26));
            R(3) = R(26);
            R(4) = gm_u32(R(28) + 116);
            R(5) = gm_u32(R(28) + 24);
            BL(0x8008991Cu, fn_8000F370);
            R(3) = gm_u32(R(28) + 124);
            R(4) = 7;
            R(5) = -1;
            BL(0x8008992Cu, hle_fn_8016A2A0);
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = 16;
        BL(0x8008993Cu, __nw__FUl_802B9210);
        NV_R(26, R(3));
        if (CMPS(R(3), 0) != 0) {
            BL(0x8008994Cu, hle___ct__Q23m3d9scnLeaf_cFv);
            R(0) = 0;
            R(3) = D_80310D60;
            gm_set_u32(R(26), R(3));
            gm_set_u32(R(26) + 8, R(0));
            gm_set_u32(R(26) + 12, R(0));
        }
        gm_set_u32(R(28) + 128, R(26));
        R(3) = R(26);
        R(4) = R(28) + 4;
        R(7) = FN_hidh_conn_dereg;
        R(5) = 10;
        R(6) = -1;
        R(8) = 0;
        BL(0x80089988u, hle_fn_8008A5E0);
        R(3) = 12;
        BL(0x80089990u, __nw__FUl_802B9210);
        NV_R(26, R(3));
        if (CMPS(R(3), 0) != 0) {
            BL(0x800899A0u, hle___ct__Q23m3d9scnLeaf_cFv);
            R(3) = D_80310CB0;
            gm_set_u32(R(26), R(3));
        }
        gm_set_u32(R(28) + 132, R(26));
        R(3) = R(26);
        R(4) = R(28) + 4;
        R(5) = 11;
        BL(0x800899C0u, hle_fn_8008BE60);
        R(3) = 20;
        BL(0x800899C8u, __nw__FUl_802B9210);
        NV_R(26, R(3));
        if (CMPS(R(3), 0) != 0) {
            BL(0x800899D8u, hle___ct__Q23m3d9scnLeaf_cFv);
            R(0) = 0;
            R(3) = D_80310D80;
            gm_set_u32(R(26), R(3));
            gm_set_u32(R(26) + 12, R(0));
        }
        gm_set_u32(R(28) + 136, R(26));
        R(3) = R(26);
        R(4) = R(28) + 4;
        R(5) = 12;
        R(6) = 39;
        R(7) = 2;
        BL(0x80089A08u, hle_fn_8008A2E0);
        R(3) = 24;
        BL(0x80089A10u, __nw__FUl_802B9210);
        NV_R(26, R(3));
        if (CMPS(R(3), 0) != 0) {
            BL(0x80089A20u, hle___ct__Q23m3d9scnLeaf_cFv);
            R(0) = 255;
            gm_set_u32(R(26) + 16, R(0));
            R(3) = D_80310CF4;
            gm_set_u32(R(26), R(3));
        }
        gm_set_u32(R(28) + 140, R(26));
        R(3) = R(26);
        R(5) = gm_u32(R(28) + 136);
        R(4) = R(28) + 4;
        R(6) = 13;
        R(7) = -1;
        BL(0x80089A50u, hle_fn_8008B2E0);
        R(3) = 24;
        BL(0x80089A58u, __nw__FUl_802B9210);
        NV_R(26, R(3));
        if (CMPS(R(3), 0) != 0) {
            BL(0x80089A68u, hle___ct__Q23m3d9scnLeaf_cFv);
            R(0) = 255;
            gm_set_u32(R(26) + 16, R(0));
            R(3) = D_80310CD0;
            gm_set_u32(R(26), R(3));
        }
        gm_set_u32(R(28) + 144, R(26));
        R(3) = R(26);
        R(5) = gm_u32(R(28) + 136);
        R(4) = R(28) + 4;
        R(6) = 23;
        R(7) = -1;
        BL(0x80089A98u, hle_fn_8008B500);
        R(3) = gm_u32(D_80310A88);
        R(0) = 1;
        gm_set_u32(sp + 8, R(3));
        R(4) = gm_u32(R(28) + 144);
        R(3) = gm_u8(sp + 8);
        gm_set_u8(R(4) + 16, R(3));
        R(3) = gm_u8(sp + 9);
        gm_set_u8(R(4) + 17, R(3));
        R(3) = gm_u8(sp + 10);
        gm_set_u8(R(4) + 18, R(3));
        R(3) = gm_u8(sp + 11);
        gm_set_u8(R(4) + 19, R(3));
        gm_set_u8(R(28) + 148, R(0));
    }
    R(3) = R(28) + 4;
    BL(0x80089AD4u, hle_fn_8016A9B0);
    R(3) = 1;
}
/* 0x80089B00: (by use): calls __dt, __dl */
static void bc_89B00(GM_CTX) {
    I2_FN(0x80089B00u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        if (!CR_BIT(ctx, 2) && !CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80089B34u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x80089B44u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x80089B60: (by use): calls fn_802C38E0 */
static void bc_89B60(GM_CTX) {
    if (CMPS(R(3) = gm_u32(R(3) + 60), 0) != 0) {
        hle_fn_802C38E0(ctx, base);
    }
}
/* 0x80089B80: (by use): calls fn_80077980, isCaveMask, fn_80164B10, fn_802C80C0 ...; reads DBG_C_M_BG_P */
static void bc_89B80(GM_CTX) {
    I2_FN(0x80089B80u);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(30, R(28));
    NV_R(31, gm_u32(DBG_C_M_BG_P));
    for (;;) {
        R(3) = gm_u32(R(30) + 44);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x80089BC0u);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 2) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(31);
    R(4) = 2;
    BL(0x80089BDCu, hle_fn_80077980);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(28) + 32);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x80089BF8u);
        R(3) = gm_u32(R(28) + 36);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x80089C0Cu);
        R(3) = gm_u32(R(28) + 52);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x80089C20u);
        BL(0x80089C24u, isCaveMask__8dMaskMngFv_800CD2C0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(28) + 40);
            R(12) = gm_u32(R(3));
            R(12) = gm_u32(R(12) + 20);
            VCALL(12, 0x80089C40u);
            R(3) = gm_u32(R(28) + 56);
            R(12) = gm_u32(R(3));
            R(12) = gm_u32(R(12) + 20);
            VCALL(12, 0x80089C54u);
        }
    }
    if (CMPS(R(0) = gm_u32(R(28) + 60), 0) != 0) {
        BL(0x80089C64u, hle_fn_80164B10);
        R(5) = gm_u32(R(28) + 60);
        R(4) = R(3);
        R(3) = R(5) + 8;
        BL(0x80089C74u, hle_fn_802C80C0);
    }
    NV_R(30, R(28));
    NV_R(29, 0);
    for (;;) {
        if (CMPS(R(3) = gm_u32(R(30) + 64), 0) != 0) {
            R(12) = gm_u32(R(3));
            R(12) = gm_u32(R(12) + 20);
            VCALL(12, 0x80089C98u);
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 12) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(3) = gm_u32(R(28) + 112), 0) != 0) {
        BL(0x80089CB8u, hle_InsertIntoScene__Q24nw4r3g3dFPv);
    }
    R(3) = R(31);
    R(4) = 2;
    BL(0x80089CC4u, hle_fn_80077980);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3) = gm_u32(R(28) + 116), 0) != 0) {
            BL(0x80089CDCu, hle_InsertIntoScene__Q24nw4r3g3dFPv);
        }
        BL(0x80089CE0u, isCaveMask__8dMaskMngFv_800CD2C0);
        if (CMPS(R(3), 0) != 0 && CMPS(R(3) = gm_u32(R(28) + 124), 0) != 0) {
            R(12) = gm_u32(R(3));
            R(12) = gm_u32(R(12) + 20);
            VCALL(12, 0x80089D04u);
        }
    }
    if (CMPS(R(0) = gm_u8(R(28) + 148), 0) != 0 && (R(3) = D_80310A88, CMPS(R(0) = gm_u8(D_80310A88 + 9), 0) == 0)) {
        R(3) = gm_u32(R(28) + 128);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x80089D38u);
        R(3) = gm_u32(R(28) + 132);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x80089D4Cu);
        R(3) = gm_u32(R(28) + 136);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x80089D60u);
        R(3) = gm_u32(R(28) + 140);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x80089D74u);
        R(3) = gm_u32(R(28) + 144);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x80089D88u);
        R(3) = gm_u32(R(28) + 152);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x80089D9Cu);
    }
}
/* 0x80089DC0: (by use) a texture object of entry r4 */
static void bc_getTexObj(GM_CTX) {
    R(0) = R(4) << 2;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 44);
    R(3) = gm_u32(R(3) + 20);
    R(3) = R(3) + 32;
}
/* 0x80089DE0: (by use) the light set r4 */
static void bc_getLight(GM_CTX) {
    if (CMPU(R(4), 1) > 0) {
        R(3) = gm_u32(R(3) + 112);
    } else {
        R(0) = R(4) << 2;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 112);
    }
}
/* 0x80089E00: (by use): a leaf */
static void bc_89E00(GM_CTX) {
    /* (empty) */
}
/* 0x80089E10: (by use): a leaf */
static void bc_89E10(GM_CTX) {
    /* (empty) */
}
/* 0x80089E20: (by use): a leaf */
static void bc_89E20(GM_CTX) {
    /* (empty) */
}
/* 0x80089E30: (by use): a leaf */
static void bc_89E30(GM_CTX) {
    /* (empty) */
}
/* 0x80089E40: (by use): a leaf */
static void bc_89E40(GM_CTX) {
    R(3) = 3;
}
/* 0x80089E50: (by use) the stage camera's destructor (EGG::LookAtCamera) */
static void bc_cam_dt(GM_CTX) {
    I2_FN(0x80089E50u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0 || (R(4) = 0, BL(0x80089E7Cu, fn_802C3790), CMPS(R(31), 0) <= 0)) {
        R(3) = R(30);
    } else {
        R(3) = R(30);
        BL(0x80089E8Cu, __dl__FPv_802B9280);
        R(3) = R(30);
    }
}
/* 0x80089EB0: (by use): a leaf */
static void bc_89EB0(GM_CTX) {
    R(3) = 80;
}
/* 0x80089EC0: (by use): a leaf */
static void bc_89EC0(GM_CTX) {
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x80089ED0: (by use): a leaf */
static void bc_89ED0(GM_CTX) {
    I2_FN(0x80089ED0u); R11_AT(80);
    const gptr sp = gm_frame_sp;
    LFD(1, D_8000);
    LFD(0, D_NEG_3500);
    FABS(1, 1);
    R(0) = gm_u8(D_80429E28);
    FABS(2, 0);
    LFS(3, F_0_5_BF98);
    FRSP(0, 1);
    FRSP(1, 2);
    FS(0, F(1) + F(0));
    FS(0, F(0) * F(3));
    STFS(D_80429E20, 0);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) == 0) {
        NV_R(26, 78);
        NV_R(27, 96);
        LFS(2, F_0_BF9C);
        NV_R(29, 128);
        NV_R(30, 255);
        NV_R(31, 0);
        LFS(1, F_1_37);
        NV_R(28, 0x80310000u);
        LFS(0, F_1_BFA4);
        R(0) = 1;
        STFS(sp + 44, 3);
        STFS(sp + 48, 2);
        R(12) = gm_u32(sp + 44);
        STFS(sp + 52, 1);
        R(11) = gm_u32(sp + 48);
        STFS(sp + 32, 3);
        R(10) = gm_u32(sp + 52);
        STFS(sp + 36, 2);
        R(9) = gm_u32(sp + 32);
        STFS(sp + 40, 2);
        R(8) = gm_u32(sp + 36);
        STFS(sp + 24, 3);
        R(7) = gm_u32(sp + 40);
        STFS(sp + 28, 3);
        R(6) = gm_u32(sp + 24);
        STFS(sp + 16, 3);
        R(5) = gm_u32(sp + 28);
        STFS(sp + 20, 0);
        R(4) = gm_u32(sp + 16);
        gm_set_u8(sp + 12, R(26));
        R(3) = gm_u32(sp + 20);
        gm_set_u8(sp + 13, R(27));
        gm_set_u8(sp + 14, R(26));
        gm_set_u8(sp + 15, R(29));
        NV_R(29, gm_u32(sp + 12));
        STWU(29, 28, R(28) + 2696);
        gm_set_u8(sp + 8, R(30));
        gm_set_u8(sp + 9, R(30));
        gm_set_u8(sp + 10, R(31));
        gm_set_u8(sp + 11, R(31));
        NV_R(31, gm_u32(sp + 8));
        gm_set_u32(R(28) + 4, R(31));
        gm_set_u32(R(28) + 12, R(12));
        gm_set_u32(R(28) + 16, R(11));
        gm_set_u32(R(28) + 20, R(10));
        gm_set_u32(R(28) + 24, R(9));
        gm_set_u32(R(28) + 28, R(8));
        gm_set_u32(R(28) + 32, R(7));
        gm_set_u32(R(28) + 48, R(6));
        gm_set_u32(R(28) + 52, R(5));
        gm_set_u32(R(28) + 56, R(4));
        gm_set_u32(R(28) + 60, R(3));
        gm_set_u8(D_80429E28, R(0));
    }
}
/* 0x8008A010: a thunk: this - 8 */
static void bc_cam_dt_m8(GM_CTX) {
    R(3) = R(3) - 8;
    hle_fn_80089E50(ctx, base);   /* bc_cam_dt */
}
/* 0x8008A020: a thunk: this - 20 */
static void bc_cam_dt_m20(GM_CTX) {
    R(3) = R(3) - 20;
    hle_fn_80089E50(ctx, base);   /* bc_cam_dt */
}
/* 0x8008A030: a thunk: this - 24 */
static void bc_cam_dt_m24(GM_CTX) {
    R(3) = R(3) - 24;
    hle_fn_80089E50(ctx, base);   /* bc_cam_dt */
}
/* 0x8008A040: (by use): calls fn_802C50B0 */
static void bc_8A040(GM_CTX) {
    R(3) = R(3) - 24;
    hle_fn_802C50B0(ctx, base);
}
/* 0x8008A050: (by use): calls fn_802C52A0 */
static void bc_8A050(GM_CTX) {
    R(3) = R(3) - 24;
    fn_802C52A0(ctx, base);
}
/* 0x8008A060: (by use): calls fn_802C51D0 */
static void bc_8A060(GM_CTX) {
    R(3) = R(3) - 24;
    fn_802C51D0(ctx, base);
}
/* 0x8008A070: (by use): calls fn_802C3490 */
static void bc_8A070(GM_CTX) {
    R(3) = R(3) - 8;
    hle_fn_802C3490(ctx, base);
}
/* 0x8008A080: (by use): calls fn_802C3460 */
static void bc_8A080(GM_CTX) {
    R(3) = R(3) - 20;
    hle_fn_802C3460(ctx, base);
}
/* 0x8008A090: (by use): calls fn_802BF930, bc_setField_890E0, fn_802BEA00, fn_802BFDA0 ... */
static void bc_8A090(GM_CTX) {
    I2_FN(0x8008A090u);
    const gptr sp = gm_frame_sp;
    FMR(29, 1);
    NV_R(31, R(3));
    R(3) = sp + 72;
    BL(0x8008A0C8u, fn_802BF930);
    LFS(2, F_0_BFA8);
    LFS(1, F_10);
    R(3) = VTBL_EGG_LOOKATCAMERA;
    LFS(0, F_1_BFB0);
    gm_set_u32(sp + 184, R(3));
    STFS(sp + 284, 2);
    STFS(sp + 288, 1);
    STFS(sp + 292, 2);
    STFS(sp + 296, 2);
    STFS(sp + 300, 2);
    STFS(sp + 304, 2);
    STFS(sp + 308, 2);
    STFS(sp + 312, 0);
    STFS(sp + 316, 2);
    BL(0x8008A108u, hle_dataARAMDefaultGetInfo);
    LFS(0, R(3));
    STFS(sp + 284, 0);
    LFS(0, R(3) + 4);
    STFS(sp + 288, 0);
    LFS(0, R(3) + 8);
    STFS(sp + 292, 0);
    BL(0x8008A124u, hle_dataARAMDefaultGetInfo);
    LFS(0, R(3) + 12);
    STFS(sp + 296, 0);
    LFS(1, F_0_BFA8);
    LFS(0, R(3) + 16);
    STFS(sp + 300, 0);
    LFS(0, F_1_BFB0);
    LFS(2, R(3) + 20);
    R(3) = sp + 184;
    STFS(sp + 304, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 1);
    STFS(sp + 308, 1);
    STFS(sp + 312, 0);
    STFS(sp + 316, 1);
    BL(0x8008A164u, hle_fn_802BEA00);
    FMR(1, 29);
    R(3) = sp + 72;
    BL(0x8008A170u, fn_802BFDA0);
    BL(0x8008A174u, hle_dataARAMDefaultGetInfo);
    LFS(1, R(3) + 32);
    R(3) = sp + 72;
    BL(0x8008A180u, fn_802BFE10);
    R(3) = 2;
    BL(0x8008A188u, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 72;
    R(4) = sp + 8;
    BL(0x8008A198u, fn_802BFE90);
    R(3) = sp + 184;
    R(4) = sp + 8;
    BL(0x8008A1A4u, hle_assignToNW4RCamera__Q23EGG12LookAtCameraFRQ34nw4r3g3d6Camera);
    BL(0x8008A1A8u, hle_dataARAMDefaultGetInfo);
    LFS(29, R(3) + 48);
    BL(0x8008A1B0u, hle_dataARAMDefaultGetInfo);
    LFS(30, R(3) + 44);
    BL(0x8008A1B8u, hle_dataARAMDefaultGetInfo);
    LFS(31, R(3) + 40);
    BL(0x8008A1C0u, hle_dataARAMDefaultGetInfo);
    FMR(2, 31);
    LFS(1, R(3) + 36);
    FMR(3, 30);
    R(3) = sp + 8;
    FMR(4, 29);
    BL(0x8008A1D8u, hle_fn_80253D00);
    R(4) = R(31);
    R(3) = sp + 8;
    BL(0x8008A1E4u, hle_fn_802541F0);
    R(3) = sp + 8;
    R(4) = sp + 24;
    BL(0x8008A1F0u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    R(3) = R(31);
    R(5) = R(31);
    R(4) = sp + 24;
    BL(0x8008A200u, PSMTXConcat_801C0540);
}
/* 0x8008A230: (by use) the projection, viewport and scissor kept */
static void bc_gxState_save(GM_CTX) {
    I2_FN(0x8008A230u);
    NV_R(31, R(3));
    BL(0x8008A248u, GXGetProjectionv_801C9900);
    R(3) = R(31) + 28;
    BL(0x8008A250u, GXGetViewportv_801C9C40);
    R(3) = R(31) + 52;
    R(4) = R(31) + 56;
    R(5) = R(31) + 60;
    R(6) = R(31) + 64;
    BL(0x8008A264u, GXGetScissor_801C9CD0);
}
/* 0x8008A280: (by use) the projection, viewport and scissor put back */
static void bc_gxState_restore(GM_CTX) {
    I2_FN(0x8008A280u);
    NV_R(31, R(3));
    BL(0x8008A298u, GXSetProjectionv_801C98B0);
    LFS(1, R(31) + 28);
    LFS(2, R(31) + 32);
    LFS(3, R(31) + 36);
    LFS(4, R(31) + 40);
    LFS(5, R(31) + 44);
    LFS(6, R(31) + 48);
    BL(0x8008A2B4u, hle_GXSetViewport);
    R(3) = gm_u32(R(31) + 52);
    R(4) = gm_u32(R(31) + 56);
    R(5) = gm_u32(R(31) + 60);
    R(6) = gm_u32(R(31) + 64);
    BL(0x8008A2C8u, hle_GXSetScissor);
}
/* 0x8008A2E0: (by use): calls fn_80007510, fn_8016A2A0, fn_8016A0F0 */
static void bc_8A2E0(GM_CTX) {
    I2_FN(0x8008A2E0u);
    NV_R(31, R(7));
    NV_R(30, R(6));
    NV_R(29, R(5));
    R(5) = 0;
    NV_R(28, R(3));
    BL(0x8008A314u, hle_fn_80007510);
    if (CMPS(R(3), 0) != 0) {
        gm_set_u32(R(28) + 8, R(30));
        R(3) = R(28);
        R(4) = R(29);
        R(5) = -1;
        gm_set_u32(R(28) + 16, R(31));
        BL(0x8008A33Cu, hle_fn_8016A2A0);
        R(3) = R(28);
        R(4) = 7;
        R(5) = 1;
        BL(0x8008A34Cu, hle_fn_8016A0F0);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x8008A370: (by use): calls bc_8A380 */
static void bc_8A370(GM_CTX) {
    R(4) = gm_u32(R(3) + 16);
    R(5) = 1;
    hle_fn_8008A380(ctx, base);
}
/* 0x8008A380: (by use): calls ChangeAlphaUpdate, GXSetZMode, GetAspectRatio, fn_802D3700 ...; reads MVIDEO_M_VIDEO
   */
static void bc_8A380(GM_CTX) {
    I2_FN(0x8008A380u); R11_AT(96);
    const gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    NV_R(29, R(3));
    NV_R(30, R(4));
    gm_set_u32(sp + 24, R(0));
    NV_R(31, R(5));
    R(3) = 1;
    BL(0x8008A3C4u, hle_ChangeAlphaUpdate__Fb);
    R(3) = 1;
    R(4) = 7;
    R(5) = 1;
    BL(0x8008A3D4u, GXSetZMode_801C8E70);
    R(3) = gm_u32(MVIDEO_M_VIDEO);
    LFD(2, D_U2F_BFC0);
    R(4) = gm_u32(R(3));
    R(3) = gm_u16(R(4) + 4);
    R(0) = gm_u16(R(4) + 6);
    gm_set_u32(sp + 20, R(3));
    gm_set_u32(sp + 28, R(0));
    LFD(1, sp + 16);
    LFD(0, sp + 24);
    FS(31, F(1) - F(2));
    FS(30, F(0) - F(2));
    BL(0x8008A404u, hle_GetAspectRatio__8dGameComFv);
    if (CMPS(R(0) = R(3) & 0xFFu, 0) != 0) {
        FCTIWZ(1, 31);
        NV_R(27, 0);
        FCTIWZ(0, 30);
        NV_R(28, 0);
        STFD(sp + 48, 1);
        STFD(sp + 40, 0);
        NV_R(26, gm_u32(sp + 52));
        NV_R(25, gm_u32(sp + 44));
    } else {
        LFS(0, F_832);
        R(3) = EGG_SCREEN_STVMODEINFO;
        FCTIWZ(1, 31);
        FS(5, F(31) / F(0));
        R(0) = gm_u16(EGG_SCREEN_STVMODEINFO + 14);
        gm_set_u32(sp + 20, R(0));
        NV_R(28, 0);
        LFD(4, D_U2F_BFC0);
        LFD(0, sp + 16);
        FS(3, F(0) - F(4));
        gm_set_u32(sp + 28, R(0));
        LFS(2, F_0_5_BFB8);
        LFD(0, sp + 24);
        STFD(sp + 40, 1);
        FS(3, F(5) * F(3));
        FS(0, F(0) - F(4));
        NV_R(26, gm_u32(sp + 44));
        FS(1, F(30) - F(3));
        FS(0, F(5) * F(0));
        FS(1, F(2) * F(1));
        FCTIWZ(0, 0);
        FCTIWZ(1, 1);
        STFD(sp + 48, 0);
        STFD(sp + 32, 1);
        NV_R(25, gm_u32(sp + 52));
        NV_R(27, gm_u32(sp + 36));
    }
    R(6) = R(27) & 0x1u;
    R(3) = (R(26) << 2) & 0xCu;
    R(0) = (R(25) << 2) & 0xCu;
    R(4) = D_802F00C0;
    R(5) = R(28) & 0x1u;
    R(3) = gm_u32(R(4) + R(3));
    R(0) = gm_u32(R(4) + R(0));
    NV_R(27, R(27) + R(6));
    R(3) = R(3) & 0xFFFFu;
    NV_R(28, R(28) + R(5));
    R(0) = R(0) & 0xFFFFu;
    NV_R(22, 0);
    NV_R(26, R(26) + R(3));
    NV_R(25, R(25) + R(0));
    NV_R(24, R(26));
    NV_R(23, R(25));
    if (CMPS(R(30), 2) == 0) {
        NV_R(24, (R(26) >> 1) & 0x7FFFu);
        NV_R(23, (R(25) >> 1) & 0x7FFFu);
        NV_R(22, 1);
    } else if (CMPS(R(30), 1) == 0) {
        NV_R(24, (R(26) >> 1) & 0x7FFFu);
        NV_R(23, (R(25) >> 1) & 0x7FFFu);
        NV_R(26, R(24));
        NV_R(25, R(23));
    }
    if (CMPS(R(31), 0) != 0) {
        R(5) = gm_u32(R(29) + 8);
        R(3) = R(24) & 0xFFFFu;
        R(4) = R(23) & 0xFFFFu;
        BL(0x8008A52Cu, hle_fn_802D3700);
        gm_set_u32(R(29) + 12, R(3));
    }
    R(3) = 3;
    BL(0x8008A538u, GXSetCopyClamp_801C5B00);
    R(3) = R(28) & 0xFFFFu;
    R(4) = R(27) & 0xFFFFu;
    R(5) = R(26) & 0xFFFFu;
    R(6) = R(25) & 0xFFFFu;
    BL(0x8008A54Cu, hle_GXSetTexCopySrc);
    R(5) = gm_u32(R(29) + 8);
    R(6) = R(22);
    R(3) = R(24) & 0xFFFFu;
    R(4) = R(23) & 0xFFFFu;
    BL(0x8008A560u, GXSetTexCopyDst_801C59D0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    BL(0x8008A574u, GXSetCopyFilter_801C5F40);
    R(3) = sp + 8;
    BL(0x8008A57Cu, hle_fn_800E48A0);
    R(0) = gm_u32(sp + 8);
    gm_set_u32(sp + 12, R(0));
    R(3) = sp + 12;
    R(4) = 0x00FFFFFFu;
    BL(0x8008A594u, fn_801C5EC0);
    R(3) = gm_u32(R(29) + 12);
    R(4) = 1;
    R(3) = gm_u32(R(3) + 16);
    BL(0x8008A5A4u, GXCopyTex_801C6290);
    BL(0x8008A5A8u, GXPixModeSync_801C4F70);
    BL(0x8008A5ACu, GXInvalidateTexAll_801C76C0);
    R(3) = 0;
    BL(0x8008A5B4u, hle_ChangeAlphaUpdate__Fb);
}
/* 0x8008A5E0: (by use): calls fn_80007510, fn_8016A2A0, fn_8016A0F0 */
static void bc_8A5E0(GM_CTX) {
    I2_FN(0x8008A5E0u); R11_AT(32);
    NV_R(28, R(5));
    NV_R(27, R(3));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, R(8));
    R(5) = 0;
    BL(0x8008A610u, hle_fn_80007510);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(27);
        R(4) = R(28);
        R(5) = R(29);
        BL(0x8008A630u, hle_fn_8016A2A0);
        if (CMPS(R(28), 0) >= 0) {
            gm_set_u32(R(27) + 8, R(30));
        } else {
            R(3) = R(27);
            R(4) = 6;
            R(5) = 1;
            BL(0x8008A648u, hle_fn_8016A0F0);
        }
        if (CMPS(R(29), 0) >= 0) {
            gm_set_u32(R(27) + 12, R(31));
        } else {
            R(3) = R(27);
            R(4) = 7;
            R(5) = 1;
            BL(0x8008A668u, hle_fn_8016A0F0);
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x8008A690: (by use): a leaf */
static void bc_8A690(GM_CTX) {
    if (CMPS(R(12) = gm_u32(R(3) + 8), 0) != 0) {
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}
/* 0x8008A6B0: (by use): a leaf */
static void bc_8A6B0(GM_CTX) {
    if (CMPS(R(12) = gm_u32(R(3) + 12), 0) != 0) {
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}
/* 0x8008A6D0: (by use): calls fn_80007510, bc_8AF10, bc_8AF80, fn_8016A2A0 ... */
static void bc_8A6D0(GM_CTX) {
    I2_FN(0x8008A6D0u);
    NV_R(31, R(5));
    R(5) = 0;
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8008A6FCu, hle_fn_80007510);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 32;
        gm_set_u32(R(29) + 36, R(31));
        R(3) = R(29);
        gm_set_u32(R(29) + 24, R(0));
        BL(0x8008A720u, hle_fn_8008AF10);
        R(3) = R(29);
        R(4) = R(30);
        BL(0x8008A72Cu, hle_fn_8008AF80);
        R(3) = R(29);
        R(4) = 0;
        R(5) = 127;
        BL(0x8008A73Cu, hle_fn_8016A2A0);
        R(3) = R(29);
        R(4) = 7;
        R(5) = 1;
        BL(0x8008A74Cu, hle_fn_8016A0F0);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x8008A770: (by use): a leaf */
static void bc_8A770(GM_CTX) {
    LWZU(12, 3, R(3) + 8);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8008A780: (by use): calls PSMTXTrans, applyRotationY, SetMtx */
static void bc_8A780(GM_CTX) {
    I2_FN(0x8008A780u);
    const gptr sp = gm_frame_sp;
    LFS(1, F_0_BFA8);
    FMR(2, 1);
    LFS(3, F_NEG_128);
    NV_R(30, R(3));
    R(3) = sp + 16;
    NV_R(29, R(4));
    BL(0x8008A7B4u, PSMTXTrans_801C0BD0);
    R(4) = D_80429E80;
    R(3) = sp + 16;
    R(0) = (uint32_t)(int32_t)gm_s16(D_80429E80 + 2);
    R(4) = sp + 8;
    gm_set_u16(sp + 8, R(0));
    BL(0x8008A7CCu, hle_applyRotationY__4mMtxFPs);
    NV_R(31, gm_u32(R(30) + 12));
    NV_R(30, 0);
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = NW4R_G3D_SCNMDL_TYPE_NAME;
        gm_set_u32(sp + 12, R(4));
        R(4) = sp + 12;
        R(12) = gm_u32(R(31));
        R(12) = gm_u32(R(12) + 8);
        VCALL(12, 0x8008A800u);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, 0);
    }
    R(3) = R(31);
    R(5) = sp + 16;
    R(4) = 0;
    BL(0x8008A82Cu, hle_SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34);
    LFS(0, F_1_5_BFCC);
    R(3) = R(31);
    STFS(R(31) + 220, 0);
    R(4) = 1;
    R(5) = 0;
    R(6) = 0;
    STFS(R(31) + 224, 0);
    STFS(R(31) + 228, 0);
    R(12) = gm_u32(R(31));
    R(12) = gm_u32(R(12) + 12);
    VCALL(12, 0x8008A85Cu);
    R(12) = gm_u32(R(31));
    R(3) = R(31);
    R(6) = R(29);
    R(4) = 4;
    R(12) = gm_u32(R(12) + 12);
    R(5) = 0;
    VCALL(12, 0x8008A87Cu);
    R(12) = gm_u32(R(31));
    R(3) = R(31);
    R(4) = 2;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 12);
    R(6) = 0;
    VCALL(12, 0x8008A89Cu);
    R(12) = gm_u32(R(31));
    R(3) = R(31);
    R(4) = 6;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 12);
    R(6) = 0;
    VCALL(12, 0x8008A8BCu);
}
/* 0x8008A8E0: (by use): calls GXSetZMode, GXSetTexCopySrc, GXSetTexCopyDst, GXSetCopyFilter ... */
static void bc_8A8E0(GM_CTX) {
    I2_FN(0x8008A8E0u);
    const gptr sp = gm_frame_sp;
    R(4) = 7;
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 20);
    R(3) = 1;
    NV_R(31, R(5) + 32);
    R(5) = 1;
    BL(0x8008A910u, GXSetZMode_801C8E70);
    LFS(1, R(30) + 28);
    LFS(0, R(30) + 32);
    FCTIWZ(1, 1);
    R(0) = gm_u32(R(30) + 24);
    FCTIWZ(0, 0);
    STFD(sp + 16, 1);
    R(5) = R(0) & 0xFFFFu;
    R(6) = R(5);
    STFD(sp + 24, 0);
    R(3) = gm_u32(sp + 20);
    R(4) = gm_u32(sp + 28);
    R(3) = R(3) & 0xFFFFu;
    R(4) = R(4) & 0xFFFFu;
    BL(0x8008A948u, hle_GXSetTexCopySrc);
    R(0) = gm_u32(R(30) + 24);
    R(5) = 5;
    R(6) = 0;
    R(3) = R(0) & 0xFFFFu;
    R(4) = R(3);
    BL(0x8008A960u, GXSetTexCopyDst_801C59D0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    BL(0x8008A974u, GXSetCopyFilter_801C5F40);
    R(3) = sp + 8;
    BL(0x8008A97Cu, hle_fn_800E48A0);
    R(0) = gm_u32(sp + 8);
    gm_set_u32(sp + 12, R(0));
    R(3) = sp + 12;
    R(4) = 0x00FFFFFFu;
    BL(0x8008A994u, fn_801C5EC0);
    R(3) = R(31);
    R(4) = 1;
    BL(0x8008A9A0u, GXCopyTex_801C6290);
    BL(0x8008A9A4u, GXPixModeSync_801C4F70);
    BL(0x8008A9A8u, GXInvalidateTexAll_801C76C0);
}
/* 0x8008A9C0: (by use): calls GXClearVtxDesc, GXSetVtxDesc, GXSetVtxAttrFmt, GXSetNumChans ... */
static void bc_8A9C0(GM_CTX) {
    I2_FN(0x8008A9C0u);
    const gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 24, R(0));
    BL(0x8008A9F4u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8008AA00u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8008AA18u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 1;
    BL(0x8008AA20u, GXSetNumChans_801C6AC0);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 2;
    R(9) = 2;
    BL(0x8008AA40u, GXSetChanCtrl_801C6AF0);
    R(3) = 0;
    BL(0x8008AA48u, GXSetNumTexGens_801C4A20);
    R(3) = 0;
    BL(0x8008AA50u, GXSetNumIndStages_801C8110);
    R(3) = 1;
    BL(0x8008AA58u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8008AA60u, GXSetTevDirect_801C8130);
    R(3) = 0;
    R(4) = 255;
    R(5) = 255;
    R(6) = 4;
    BL(0x8008AA74u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 15;
    R(5) = 12;
    R(6) = 2;
    R(7) = 15;
    BL(0x8008AA8Cu, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8008AAA8u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 7;
    BL(0x8008AAC0u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8008AADCu, GXSetTevAlphaOp_801C83D0);
    R(3) = 1;
    BL(0x8008AAE4u, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 0;
    R(6) = 15;
    BL(0x8008AAF8u, GXSetBlendMode_801C8DC0);
    R(3) = 1;
    R(4) = 7;
    R(5) = 1;
    BL(0x8008AB08u, GXSetZMode_801C8E70);
    R(3) = 7;
    R(4) = 0;
    R(5) = 0;
    R(6) = 7;
    R(7) = 0;
    BL(0x8008AB20u, GXSetAlphaCompare_801C86C0);
    R(3) = 1;
    BL(0x8008AB28u, hle_ChangeAlphaUpdate__Fb);
    R(3) = 1;
    BL(0x8008AB30u, hle_ChangeColorUpdate__Fb);
    LFS(1, F_0_BFA8);
    R(0) = 0;
    gm_set_u32(sp + 12, R(0));
    R(4) = sp + 12;
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x8008AB54u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8008AB64u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0;
    BL(0x8008AB6Cu, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x8008AB74u, GXSetDither_801C8F90);
    R(3) = 0;
    BL(0x8008AB7Cu, GXSetClipMode_801C9D60);
    R(3) = R(31);
    R(4) = 0;
    BL(0x8008AB88u, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x8008AB90u, GXSetCurrentMtx_801C9A60);
    R(0) = gm_u32(R(30));
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(0));
    R(3) = 1;
    BL(0x8008ABA4u, GXSetTevColor_801C8430);
    R(3) = 128;
    R(4) = 0;
    R(5) = 4;
    BL(0x8008ABB4u, GXBegin_801C5570);
    R(0) = gm_u32(R(29) + 24);
    R(3) = GM_HA(0xCC008000u);
    LFD(5, D_I2F_BFD8);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    LFS(3, F_0_5_BFB8);
    LFD(0, sp + 16);
    gm_set_u32(sp + 28, R(0));
    FS(4, F(0) - F(5));
    LFS(7, F_NEG_10000);
    gm_set_u32(sp + 20, R(0));
    LFD(1, sp + 24);
    LFD(0, sp + 16);
    FNEG(4, 4);
    FS(2, F(1) - F(5));
    gm_set_u32(sp + 28, R(0));
    FS(1, F(0) - F(5));
    LFD(0, sp + 24);
    FS(6, F(3) * F(2));
    FNEG(1, 1);
    FS(0, F(0) - F(5));
    STFS(0xCC008000u, 6);
    FS(2, F(3) * F(4));
    FS(1, F(3) * F(1));
    FS(0, F(3) * F(0));
    STFS(0xCC008000u, 1);
    STFS(0xCC008000u, 7);
    STFS(0xCC008000u, 2);
    STFS(0xCC008000u, 1);
    STFS(0xCC008000u, 7);
    STFS(0xCC008000u, 2);
    STFS(0xCC008000u, 0);
    STFS(0xCC008000u, 7);
    STFS(0xCC008000u, 6);
    STFS(0xCC008000u, 0);
    STFS(0xCC008000u, 7);
}
/* 0x8008AC60: (by use): calls bc_gxState_save, GetRenderModeObj, C_MTXOrtho, GXSetProjection ... */
static void bc_8AC60(GM_CTX) {
    I2_FN(0x8008AC60u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 288;
    BL(0x8008AC98u, hle_fn_8008A230);   /* bc_gxState_save */
    BL(0x8008AC9Cu, hle_GetRenderModeObj__Q34nw4r3g3d8G3DStateFv);
    R(0) = gm_u32(R(31) + 24);
    R(4) = 0x43300000u;
    LFS(5, F_0_BFA8);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 372, R(0));
    LFD(3, D_I2F_BFD8);
    gm_set_u32(sp + 368, R(4));
    LFD(9, D_U2F_BFC0);
    LFD(0, sp + 368);
    STFS(R(31) + 28, 5);
    FS(31, F(0) - F(3));
    LFS(2, F_0_5_BFB8);
    R(5) = gm_u16(R(3) + 6);
    R(3) = sp + 176;
    gm_set_u32(sp + 380, R(0));
    FNEG(0, 31);
    gm_set_u32(sp + 376, R(4));
    FS(4, F(2) * F(31));
    LFS(7, F_32_BFE8);
    LFD(1, sp + 376);
    gm_set_u32(sp + 364, R(5));
    FS(30, F(1) - F(3));
    LFS(6, F_20000);
    gm_set_u32(sp + 360, R(4));
    FS(3, F(2) * F(0));
    LFD(8, sp + 360);
    FNEG(0, 30);
    FS(1, F(2) * F(30));
    FS(8, F(8) - F(9));
    FS(2, F(2) * F(0));
    FS(0, F(7) + F(8));
    STFS(R(31) + 32, 0);
    BL(0x8008AD20u, C_MTXOrtho_801C1350);
    R(3) = sp + 176;
    R(4) = 1;
    BL(0x8008AD2Cu, hle_GXSetProjection);
    FMR(3, 31);
    LFS(1, R(31) + 28);
    FMR(4, 30);
    LFS(2, R(31) + 32);
    LFS(5, F_0_BFA8);
    LFS(6, F_1_BFB0);
    BL(0x8008AD48u, hle_GXSetViewport);
    FMR(1, 30);
    BL(0x8008AD50u, __cvt_fp2unsigned_802DCC4C);
    FMR(1, 31);
    NV_R(30, R(3));
    BL(0x8008AD5Cu, __cvt_fp2unsigned_802DCC4C);
    LFS(1, R(31) + 32);
    NV_R(29, R(3));
    BL(0x8008AD68u, __cvt_fp2unsigned_802DCC4C);
    LFS(1, R(31) + 28);
    NV_R(28, R(3));
    BL(0x8008AD74u, __cvt_fp2unsigned_802DCC4C);
    R(4) = R(28);
    R(5) = R(29);
    R(6) = R(30);
    BL(0x8008AD84u, hle_GXSetScissor);
    R(3) = 0x80370000u;
    LWZU(28, 3, R(3) + 32236);
    R(6) = 0x80370000u;
    LWZU(12, 6, R(6) + 32224);
    R(9) = 0x80370000u;
    LWZU(8, 9, R(9) + 32200);
    NV_R(29, gm_u32(R(3) + 4));
    R(4) = sp + 64;
    NV_R(30, gm_u32(R(3) + 8));
    R(3) = sp + 240;
    R(11) = gm_u32(R(6) + 4);
    R(5) = sp + 52;
    R(10) = gm_u32(R(6) + 8);
    R(6) = sp + 40;
    R(7) = gm_u32(R(9) + 4);
    R(0) = gm_u32(R(9) + 8);
    gm_set_u32(sp + 64, R(28));
    gm_set_u32(sp + 68, R(29));
    gm_set_u32(sp + 72, R(30));
    gm_set_u32(sp + 52, R(12));
    gm_set_u32(sp + 56, R(11));
    gm_set_u32(sp + 60, R(10));
    gm_set_u32(sp + 40, R(8));
    gm_set_u32(sp + 44, R(7));
    gm_set_u32(sp + 48, R(0));
    BL(0x8008ADECu, C_MTXLookAt_801C0DA0);
    R(0) = gm_u32(R(31) + 36);
    R(4) = sp + 32;
    LFS(0, sp + 272);
    R(3) = sp + 128;
    STFS(sp + 8, 0);
    R(0) = R(0) << 2;
    R(6) = gm_u32(D_8042BFE0);
    LFS(0, sp + 276);
    STFS(sp + 12, 0);
    R(5) = gm_u32(D_8042BFE4);
    LFS(0, sp + 280);
    STFS(sp + 16, 0);
    LFS(0, sp + 284);
    STFS(sp + 20, 0);
    gm_set_u32(sp + 32, R(6));
    LFS(1, sp + 240);
    gm_set_u32(sp + 36, R(5));
    LFS(2, sp + 244);
    NV_R(30, gm_u32(R(4) + R(0)));
    LFS(3, sp + 248);
    LFS(4, sp + 252);
    LFS(5, sp + 256);
    LFS(6, sp + 260);
    LFS(7, sp + 264);
    LFS(8, sp + 268);
    BL(0x8008AE54u, hle_fn_802BE580);
    gm_set_u32(sp + 24, R(30));
    R(4) = sp + 24;
    R(3) = R(31);
    R(5) = sp + 128;
    BL(0x8008AE68u, hle_fn_8008A9C0);
    R(3) = 2047;
    BL(0x8008AE70u, hle_Invalidate__Q34nw4r3g3d8G3DStateFUl);
    LFS(0, sp + 272);
    R(3) = sp + 80;
    STFS(sp + 8, 0);
    LFS(0, sp + 276);
    STFS(sp + 12, 0);
    LFS(0, sp + 280);
    STFS(sp + 16, 0);
    LFS(0, sp + 284);
    STFS(sp + 20, 0);
    LFS(1, sp + 240);
    LFS(2, sp + 244);
    LFS(3, sp + 248);
    LFS(4, sp + 252);
    LFS(5, sp + 256);
    LFS(6, sp + 260);
    LFS(7, sp + 264);
    LFS(8, sp + 268);
    BL(0x8008AEB8u, hle_fn_802BE580);
    R(3) = R(31);
    R(4) = sp + 80;
    BL(0x8008AEC4u, hle_fn_8008A780);
    R(3) = R(31);
    BL(0x8008AECCu, hle_fn_8008A8E0);
    R(3) = sp + 288;
    BL(0x8008AED4u, hle_fn_8008A280);   /* bc_gxState_restore */
    R(3) = 0;
    BL(0x8008AEDCu, hle_ChangeAlphaUpdate__Fb);
}
/* 0x8008AF10: (by use): calls GXGetTexBufferSize, fn_802B9260, fn_8000EFC0 */
static void bc_8AF10(GM_CTX) {
    I2_FN(0x8008AF10u);
    R(5) = 5;
    R(6) = 0;
    R(7) = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 24);
    R(3) = R(0) & 0xFFFFu;
    R(4) = R(3);
    BL(0x8008AF40u, GXGetTexBufferSize_801C6BA0);
    R(4) = 32;
    R(3) = R(3) + 32;
    BL(0x8008AF4Cu, fn_802B9260);
    R(0) = gm_u32(R(31) + 24);
    R(4) = 5;
    gm_set_u32(R(31) + 20, R(3));
    R(5) = 0;
    R(6) = R(0) & 0xFFFFu;
    R(7) = R(6);
    BL(0x8008AF68u, fn_8000EFC0);
}
/* 0x8008AF80: (by use): calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl, fn_8016A3A0, sub_80064BF0; reads DVDCLASS
   */
static void bc_8AF80(GM_CTX) {
    I2_FN(0x8008AF80u);
    const gptr sp = gm_frame_sp;
    NV_R(31, D_802F00D0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 36);
    R(5) = gm_u32(DVDCLASS);
    R(0) = R(0) * 12;
    R(3) = R(5) + 4;
    R(5) = R(31) + R(0);
    R(4) = gm_u32(R(31) + R(0));
    R(5) = gm_u32(R(5) + 4);
    BL(0x8008AFC8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 12;
    R(0) = gm_u32(R(29) + 36);
    R(0) = R(0) * 12;
    R(4) = R(31) + R(0);
    R(4) = gm_u32(R(4) + 8);
    BL(0x8008AFE4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(5) = R(30);
    R(3) = R(29) + 8;
    R(4) = sp + 8;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8008B004u, hle_fn_8016A3A0);
    R(3) = R(29) + 8;
    BL(0x8008B00Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
}
/* 0x8008B030: (by use): calls fn_80007510, fn_8016A2A0, fn_8016A0F0 */
static void bc_8B030(GM_CTX) {
    I2_FN(0x8008B030u); R11_AT(40);
    FMR(31, 1);
    NV_R(28, R(5));
    NV_R(27, R(3));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, R(8));
    R(5) = 0;
    BL(0x8008B068u, hle_fn_80007510);
    if (CMPS(R(3), 0) != 0) {
        gm_set_u32(R(27) + 8, R(28));
        R(3) = R(27);
        R(4) = R(29);
        R(5) = R(30);
        STFS(R(27) + 12, 31);
        gm_set_u8(R(27) + 20, R(31));
        BL(0x8008B094u, hle_fn_8016A2A0);
        if (CMPS(R(29), 0) < 0) {
            R(3) = R(27);
            R(4) = 6;
            R(5) = 1;
            BL(0x8008B0ACu, hle_fn_8016A0F0);
        }
        if (CMPS(R(30), 0) < 0) {
            R(3) = R(27);
            R(4) = 7;
            R(5) = 1;
            BL(0x8008B0C4u, hle_fn_8016A0F0);
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x8008B0F0: (by use): a leaf */
static void bc_8B0F0(GM_CTX) {
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8008B100: (by use): a leaf */
static void bc_8B100(GM_CTX) {
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8008B110: (by use): calls fn_802C17E0, fn_802C3000, fn_802C3020, GXSetAlphaCompare ... */
static void bc_8B110(GM_CTX) {
    I2_FN(0x8008B110u);
    const gptr sp = gm_frame_sp;
    R(4) = 1;
    R(5) = 0;
    NV_R(30, R(3));
    R(3) = 0;
    BL(0x8008B138u, hle_fn_802C17E0);
    R(3) = 1;
    BL(0x8008B140u, hle_fn_802C3000);
    R(3) = 0;
    BL(0x8008B148u, hle_fn_802C3020);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    R(6) = 7;
    R(7) = 0;
    BL(0x8008B160u, GXSetAlphaCompare_801C86C0);
    R(3) = 0;
    BL(0x8008B168u, GXSetZCompLoc_801C8EB0);
    R(0) = gm_u8(R(30) + 20);
    R(3) = gm_u32(R(30) + 8);
    NV_R(31, gm_u32(R(3) + 12));
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 9, R(0));
    }
    R(3) = R(31);
    R(4) = sp + 16;
    BL(0x8008B190u, hle_fn_802C0BA0);
    R(3) = sp + 16;
    R(4) = 0;
    R(5) = 0;
    BL(0x8008B1A0u, fn_801C7130);
    R(3) = sp + 16;
    R(4) = 0;
    BL(0x8008B1ACu, GXLoadTexObj_801C74C0);
    if (CMPS(R(0) = gm_u8(R(30) + 20), 0) == 0) {
        R(3) = 0;
        R(4) = 0;
        R(5) = 1;
        BL(0x8008B1C8u, GXSetTevSwapMode_801C8600);
        R(3) = 1;
        R(4) = 0;
        R(5) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x8008B1E0u, GXSetTevSwapModeTable_801C8640);
        R(3) = 0;
        R(4) = 15;
        R(5) = 15;
        R(6) = 15;
        R(7) = 2;
        BL(0x8008B1F8u, GXSetTevColorIn_801C82F0);
        R(3) = 0;
        R(4) = 0;
        R(5) = 0;
        R(6) = 0;
        R(7) = 1;
        R(8) = 0;
        BL(0x8008B214u, GXSetTevColorOp_801C8370);
        R(3) = 0;
        R(4) = 7;
        R(5) = 4;
        R(6) = 1;
        R(7) = 7;
        BL(0x8008B22Cu, GXSetTevAlphaIn_801C8330);
        R(3) = 0;
        R(4) = 0;
        R(5) = 0;
        R(6) = 0;
        R(7) = 1;
        R(8) = 0;
        BL(0x8008B248u, GXSetTevAlphaOp_801C83D0);
        R(0) = gm_u32(R(30) + 16);
        R(4) = sp + 8;
        gm_set_u32(sp + 8, R(0));
        R(3) = 1;
        BL(0x8008B25Cu, GXSetTevColor_801C8430);
        R(3) = 1;
        R(4) = 3;
        R(5) = 0;
        BL(0x8008B26Cu, GXSetZMode_801C8E70);
    }
    LFS(1, R(30) + 12);
    R(3) = 0;
    R(4) = 1;
    BL(0x8008B27Cu, fn_8000EDF0);
    R(3) = R(31);
    BL(0x8008B284u, hle_fn_802D3370);
    R(3) = gm_u32(R(30) + 8);
    R(0) = 0;
    gm_set_u32(R(3) + 12, R(0));
    if (CMPS(R(0) = gm_u8(R(30) + 20), 0) == 0) {
        R(3) = 0;
        R(4) = 0;
        R(5) = 0;
        BL(0x8008B2ACu, GXSetTevSwapMode_801C8600);
        R(3) = 1;
        R(4) = 0;
        R(5) = 0;
        R(6) = 0;
        R(7) = 3;
        BL(0x8008B2C4u, GXSetTevSwapModeTable_801C8640);
    }
}
/* 0x8008B2E0: (by use): calls bc_8B030 */
static void bc_8B2E0(GM_CTX) {
    LFS(1, F_0_BFA8);
    R(8) = 1;
    hle_fn_8008B030(ctx, base);
}
/* 0x8008B2F0: (by use): calls GXSetAlphaUpdate, fn_802C17E0, fn_802C3000, GXSetAlphaCompare ... */
static void bc_8B2F0(GM_CTX) {
    I2_FN(0x8008B2F0u);
    const gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    R(3) = 1;
    BL(0x8008B318u, GXSetAlphaUpdate_801C8E40);
    R(3) = 0;
    R(4) = 1;
    R(5) = 0;
    BL(0x8008B328u, hle_fn_802C17E0);
    R(3) = 1;
    BL(0x8008B330u, hle_fn_802C3000);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    R(6) = 7;
    R(7) = 0;
    BL(0x8008B348u, GXSetAlphaCompare_801C86C0);
    R(3) = 0;
    BL(0x8008B350u, GXSetZCompLoc_801C8EB0);
    R(3) = gm_u32(R(28) + 8);
    NV_R(31, 1);
    R(4) = sp + 56;
    NV_R(30, gm_u32(R(3) + 12));
    gm_set_u8(R(30) + 9, R(31));
    R(3) = R(30);
    BL(0x8008B36Cu, hle_fn_802C0BA0);
    R(3) = sp + 56;
    R(4) = 1;
    R(5) = 1;
    BL(0x8008B37Cu, fn_801C7130);
    R(3) = sp + 56;
    R(4) = 0;
    BL(0x8008B388u, GXLoadTexObj_801C74C0);
    R(3) = 0;
    R(4) = 15;
    R(5) = 15;
    R(6) = 15;
    R(7) = 8;
    BL(0x8008B3A0u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8008B3BCu, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 4;
    BL(0x8008B3D4u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8008B3F0u, GXSetTevAlphaOp_801C83D0);
    R(3) = 1;
    R(4) = 3;
    R(5) = 0;
    BL(0x8008B400u, GXSetZMode_801C8E70);
    R(3) = 1;
    R(4) = 1;
    R(5) = 1;
    R(6) = 0;
    BL(0x8008B414u, GXSetBlendMode_801C8DC0);
    LFS(2, F_1_5_BFCC);
    R(0) = gm_u8(D_80429E30);
    FNEG(0, 2);
    LFS(1, F_0_BFA8);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    STFS(sp + 36, 1);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    STFS(sp + 48, 1);
    STFS(sp + 52, 2);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) == 0) {
        LFS(0, F_1_BFB0);
        R(3) = D_80429E38;
        STFS(D_80429E38, 0);
        STFS(D_80429E38 + 4, 0);
        gm_set_u8(D_80429E30, R(31));
    }
    NV_R(31, sp + 24);
    NV_R(29, 0);
    for (;;) {
        R(9) = gm_u32(D_80429E38);
        R(5) = sp + 16;
        R(8) = gm_u32(D_80429E3C);
        R(6) = sp + 8;
        R(7) = gm_u32(R(31));
        R(3) = 0;
        R(0) = gm_u32(R(31) + 4);
        R(4) = 1;
        gm_set_u32(sp + 8, R(9));
        LFS(1, F_2000);
        gm_set_u32(sp + 12, R(8));
        gm_set_u32(sp + 16, R(7));
        gm_set_u32(sp + 20, R(0));
        BL(0x8008B4A0u, fn_8000EEB0);
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 8);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30);
    BL(0x8008B4B8u, hle_fn_802D3370);
    R(3) = gm_u32(R(28) + 8);
    R(4) = 0;
    R(5) = 1;
    BL(0x8008B4C8u, hle_fn_8008A380);
    R(3) = 0;
    BL(0x8008B4D0u, GXSetAlphaUpdate_801C8E40);
}
/* 0x8008B4F0: (by use): a leaf */
static void bc_8B4F0(GM_CTX) {
    /* (empty) */
}
/* 0x8008B500: (by use): calls bc_8B030 */
static void bc_8B500(GM_CTX) {
    LFS(1, F_0_BFA8);
    R(8) = 1;
    hle_fn_8008B030(ctx, base);
}
/* 0x8008B510: (by use): a leaf */
static void bc_8B510(GM_CTX) {
    R(12) = gm_u32(R(3));
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* 0x8008B520: (by use): calls fn_802C17E0, fn_802C3000, GXSetAlphaCompare, GXSetZCompLoc ... */
static void bc_8B520(GM_CTX) {
    I2_FN(0x8008B520u); R11_AT(272);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = 0;
    R(4) = 1;
    R(5) = 0;
    BL(0x8008B550u, hle_fn_802C17E0);
    R(3) = 1;
    BL(0x8008B558u, hle_fn_802C3000);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    R(6) = 7;
    R(7) = 0;
    BL(0x8008B570u, GXSetAlphaCompare_801C86C0);
    R(3) = 0;
    BL(0x8008B578u, GXSetZCompLoc_801C8EB0);
    R(3) = gm_u32(R(30) + 8);
    NV_R(21, 1);
    R(4) = sp + 48;
    NV_R(31, gm_u32(R(3) + 12));
    gm_set_u8(R(31) + 9, R(21));
    R(3) = R(31);
    BL(0x8008B594u, hle_fn_802C0BA0);
    R(3) = sp + 48;
    R(4) = 1;
    R(5) = 1;
    BL(0x8008B5A4u, fn_801C7130);
    R(3) = sp + 48;
    R(4) = 0;
    BL(0x8008B5B0u, GXLoadTexObj_801C74C0);
    R(3) = 0;
    R(4) = 15;
    R(5) = 15;
    R(6) = 15;
    R(7) = 2;
    BL(0x8008B5C8u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8008B5E4u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 4;
    R(6) = 1;
    R(7) = 7;
    BL(0x8008B5FCu, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8008B618u, GXSetTevAlphaOp_801C83D0);
    R(0) = gm_u32(R(30) + 16);
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(0));
    R(3) = 1;
    BL(0x8008B62Cu, GXSetTevColor_801C8430);
    R(3) = 1;
    R(4) = 3;
    R(5) = 0;
    BL(0x8008B63Cu, GXSetZMode_801C8E70);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 0;
    BL(0x8008B650u, GXSetBlendMode_801C8DC0);
    R(0) = gm_u8(D_80429E40);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) == 0) {
        LFS(0, F_0_BFA8);
        R(3) = D_80429E48;
        STFS(D_80429E48, 0);
        STFS(D_80429E48 + 4, 0);
        gm_set_u8(D_80429E40, R(21));
    }
    R(0) = gm_u8(D_80429E50);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) == 0) {
        LFS(0, F_1_BFB0);
        R(3) = D_80429E58;
        R(0) = 1;
        STFS(D_80429E58, 0);
        STFS(D_80429E58 + 4, 0);
        gm_set_u8(D_80429E50, R(0));
    }
    BL(0x8008B698u, hle_dataARAMDefaultGetInfo);
    LFS(1, R(3) + 24);
    R(3) = sp + 176;
    LFS(31, F_NEG_6900);
    BL(0x8008B6A8u, hle_fn_8008A090);
    NV_R(29, gm_u32(D_80429E58));
    FMR(1, 31);
    NV_R(28, gm_u32(D_80429E5C));
    R(4) = sp + 128;
    NV_R(27, gm_u32(D_80429E48));
    R(5) = sp + 40;
    NV_R(26, gm_u32(D_80429E4C));
    NV_R(25, gm_u32(sp + 176));
    R(6) = sp + 32;
    NV_R(24, gm_u32(sp + 180));
    R(3) = 0;
    NV_R(23, gm_u32(sp + 184));
    NV_R(22, gm_u32(sp + 188));
    NV_R(21, gm_u32(sp + 192));
    R(12) = gm_u32(sp + 196);
    R(11) = gm_u32(sp + 200);
    R(10) = gm_u32(sp + 204);
    R(9) = gm_u32(sp + 208);
    R(8) = gm_u32(sp + 212);
    R(7) = gm_u32(sp + 216);
    R(0) = gm_u32(sp + 220);
    gm_set_u32(sp + 32, R(29));
    gm_set_u32(sp + 36, R(28));
    gm_set_u32(sp + 40, R(27));
    gm_set_u32(sp + 44, R(26));
    gm_set_u32(sp + 128, R(25));
    gm_set_u32(sp + 132, R(24));
    gm_set_u32(sp + 136, R(23));
    gm_set_u32(sp + 140, R(22));
    gm_set_u32(sp + 144, R(21));
    gm_set_u32(sp + 148, R(12));
    gm_set_u32(sp + 152, R(11));
    gm_set_u32(sp + 156, R(10));
    gm_set_u32(sp + 160, R(9));
    gm_set_u32(sp + 164, R(8));
    gm_set_u32(sp + 168, R(7));
    gm_set_u32(sp + 172, R(0));
    BL(0x8008B740u, fn_8000EF20);
    BL(0x8008B744u, hle_dataARAMDefaultGetInfo);
    LFS(1, R(3) + 28);
    R(3) = sp + 176;
    LFS(31, F_NEG_6890);
    BL(0x8008B754u, hle_fn_8008A090);
    R(3) = 1;
    R(4) = 6;
    R(5) = 0;
    BL(0x8008B764u, GXSetZMode_801C8E70);
    NV_R(21, gm_u32(D_80429E58));
    FMR(1, 31);
    NV_R(22, gm_u32(D_80429E5C));
    R(4) = sp + 80;
    NV_R(23, gm_u32(D_80429E48));
    R(5) = sp + 24;
    NV_R(24, gm_u32(D_80429E4C));
    NV_R(25, gm_u32(sp + 176));
    R(6) = sp + 16;
    NV_R(26, gm_u32(sp + 180));
    R(3) = 0;
    NV_R(27, gm_u32(sp + 184));
    NV_R(28, gm_u32(sp + 188));
    NV_R(29, gm_u32(sp + 192));
    R(12) = gm_u32(sp + 196);
    R(11) = gm_u32(sp + 200);
    R(10) = gm_u32(sp + 204);
    R(9) = gm_u32(sp + 208);
    R(8) = gm_u32(sp + 212);
    R(7) = gm_u32(sp + 216);
    R(0) = gm_u32(sp + 220);
    gm_set_u32(sp + 16, R(21));
    gm_set_u32(sp + 20, R(22));
    gm_set_u32(sp + 24, R(23));
    gm_set_u32(sp + 28, R(24));
    gm_set_u32(sp + 80, R(25));
    gm_set_u32(sp + 84, R(26));
    gm_set_u32(sp + 88, R(27));
    gm_set_u32(sp + 92, R(28));
    gm_set_u32(sp + 96, R(29));
    gm_set_u32(sp + 100, R(12));
    gm_set_u32(sp + 104, R(11));
    gm_set_u32(sp + 108, R(10));
    gm_set_u32(sp + 112, R(9));
    gm_set_u32(sp + 116, R(8));
    gm_set_u32(sp + 120, R(7));
    gm_set_u32(sp + 124, R(0));
    BL(0x8008B7FCu, fn_8000EF20);
    R(3) = R(31);
    BL(0x8008B804u, hle_fn_802D3370);
    R(3) = gm_u32(R(30) + 8);
    R(0) = 0;
    gm_set_u32(R(3) + 12, R(0));
}
/* 0x8008B830: (by use): calls Invalidate, GXSetNumChans, GXSetChanCtrl, GXSetNumTexGens ... */
static void bc_8B830(GM_CTX) {
    I2_FN(0x8008B830u);
    const gptr sp = gm_frame_sp;
    R(3) = 2047;
    BL(0x8008B844u, hle_Invalidate__Q34nw4r3g3d8G3DStateFUl);
    R(3) = 1;
    BL(0x8008B84Cu, GXSetNumChans_801C6AC0);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x8008B86Cu, GXSetChanCtrl_801C6AF0);
    R(3) = 0;
    BL(0x8008B874u, GXSetNumTexGens_801C4A20);
    R(3) = 1;
    BL(0x8008B87Cu, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8008B884u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8008B894u, GXSetTevSwapMode_801C8600);
    R(3) = 0;
    R(4) = 3;
    R(5) = 3;
    R(6) = 3;
    R(7) = 3;
    BL(0x8008B8ACu, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 255;
    R(5) = 255;
    R(6) = 4;
    BL(0x8008B8C0u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 15;
    R(5) = 15;
    R(6) = 15;
    R(7) = 2;
    BL(0x8008B8D8u, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8008B8F4u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 1;
    BL(0x8008B90Cu, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8008B928u, GXSetTevAlphaOp_801C83D0);
    R(3) = 1;
    BL(0x8008B930u, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 1;
    R(6) = 15;
    BL(0x8008B944u, GXSetBlendMode_801C8DC0);
    R(3) = 0;
    R(4) = 7;
    R(5) = 0;
    BL(0x8008B954u, GXSetZMode_801C8E70);
    R(3) = 7;
    R(4) = 0;
    R(5) = 0;
    R(6) = 7;
    R(7) = 0;
    BL(0x8008B96Cu, GXSetAlphaCompare_801C86C0);
    LFS(1, F_0_BFA8);
    R(0) = 0;
    gm_set_u32(sp + 16, R(0));
    R(4) = sp + 16;
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x8008B990u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8008B9A0u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 2;
    BL(0x8008B9A8u, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x8008B9B0u, GXSetDither_801C8F90);
    R(3) = 1;
    BL(0x8008B9B8u, GXSetClipMode_801C9D60);
    R(5) = 255;
    R(0) = 64;
    gm_set_u8(sp + 8, R(5));
    R(4) = sp + 12;
    R(3) = 1;
    gm_set_u8(sp + 9, R(5));
    gm_set_u8(sp + 10, R(5));
    gm_set_u8(sp + 11, R(0));
    R(0) = gm_u32(sp + 8);
    gm_set_u32(sp + 12, R(0));
    BL(0x8008B9E4u, GXSetTevColor_801C8430);
}
/* 0x8008BA00: (by use): calls Invalidate, GXSetNumChans, GXSetChanCtrl, GXSetNumTexGens ... */
static void bc_8BA00(GM_CTX) {
    I2_FN(0x8008BA00u);
    const gptr sp = gm_frame_sp;
    R(3) = 2047;
    BL(0x8008BA18u, hle_Invalidate__Q34nw4r3g3d8G3DStateFUl);
    R(3) = 1;
    BL(0x8008BA20u, GXSetNumChans_801C6AC0);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x8008BA40u, GXSetChanCtrl_801C6AF0);
    R(3) = 0;
    BL(0x8008BA48u, GXSetNumTexGens_801C4A20);
    R(3) = 1;
    BL(0x8008BA50u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8008BA58u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8008BA68u, GXSetTevSwapMode_801C8600);
    R(3) = 0;
    R(4) = 3;
    R(5) = 3;
    R(6) = 3;
    R(7) = 3;
    BL(0x8008BA80u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 255;
    R(5) = 255;
    R(6) = 4;
    BL(0x8008BA94u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 15;
    R(5) = 15;
    R(6) = 15;
    R(7) = 15;
    BL(0x8008BAACu, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8008BAC8u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 5;
    BL(0x8008BAE0u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8008BAFCu, GXSetTevAlphaOp_801C83D0);
    R(3) = 1;
    BL(0x8008BB04u, GXSetZCompLoc_801C8EB0);
    R(3) = 1;
    R(4) = 1;
    R(5) = 1;
    R(6) = 15;
    BL(0x8008BB18u, GXSetBlendMode_801C8DC0);
    R(3) = 0;
    R(4) = 7;
    R(5) = 0;
    BL(0x8008BB28u, GXSetZMode_801C8E70);
    R(3) = 7;
    R(4) = 0;
    R(5) = 0;
    R(6) = 7;
    R(7) = 0;
    BL(0x8008BB40u, GXSetAlphaCompare_801C86C0);
    LFS(1, F_0_BFA8);
    NV_R(31, 0);
    gm_set_u32(sp + 16, R(31));
    R(4) = sp + 16;
    FMR(2, 1);
    R(3) = 0;
    FMR(3, 1);
    FMR(4, 1);
    BL(0x8008BB64u, GXSetFog_801C8920);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8008BB74u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 2;
    BL(0x8008BB7Cu, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x8008BB84u, GXSetDither_801C8F90);
    R(3) = 1;
    BL(0x8008BB8Cu, GXSetClipMode_801C9D60);
    R(0) = 255;
    gm_set_u8(sp + 8, R(31));
    R(4) = sp + 12;
    R(3) = 1;
    gm_set_u8(sp + 9, R(31));
    gm_set_u8(sp + 10, R(31));
    gm_set_u8(sp + 11, R(0));
    R(0) = gm_u32(sp + 8);
    gm_set_u32(sp + 12, R(0));
    BL(0x8008BBB4u, GXSetTevColor_801C8430);
}
/* 0x8008BBD0: (by use): calls memcmp, bc_8B830, strcmp, fn_8023B900 ... */
static void bc_8BBD0(GM_CTX) {
    I2_FN(0x8008BBD0u); R11_AT(64);
    const gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 208);
    NV_R(29, R(3));
    NV_R(25, R(4));
    NV_R(28, STR_OBJ_COIN);
    if (CMPS(R(0), 127) == 0) {
        NV_R(27, 0);
        if (CMPS(R(3), 0) != 0) {
            R(4) = sp + 8;
            R(5) = NW4R_G3D_SCNMDLSIMPLE_TYPE_NAME;
            gm_set_u32(sp + 8, R(5));
            R(12) = gm_u32(R(3));
            R(12) = gm_u32(R(12) + 8);
            VCALL(12, 0x8008BC2Cu);
            if (CMPS(R(3), 0) != 0) {
                NV_R(27, 1);
            }
        }
        if (CMPS(R(27), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(29);
        }
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
            return;
        }
        if (CMPS(R(25), 0) != 0) {
            R(3) = gm_u32(R(3) + 232);
            NV_R(31, 0);
            gm_set_u32(sp + 16, R(3));
            if (CMPS(R(0) = gm_u32(R(3) + 72), 0) == 0) {
                NV_R(27, 0);
            } else {
                NV_R(27, R(3) + R(0));
            }
            NV_R(26, gm_u32(R(25) + 8));
            R(3) = R(27);
            NV_R(30, 0);
            R(4) = D_80427A00;
            R(5) = 6;
            BL(0x8008BCA0u, hle_memcmp__FPCvPCvUi);
            if (CMPS(R(3), 0) != 0) {
                if (CMPS(R(26), 1) != 0) {
                    BL(0x8008BCD0u, hle_fn_8008B830);
                    R(0) = 1;
                    gm_set_u32(R(25) + 8, R(0));
                    NV_R(30, 1);
                }
                R(3) = R(27);
                R(4) = STR_OBJ_COIN + 48;
                BL(0x8008BCE8u, hle_strcmp);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(27);
                    R(4) = STR_OBJ_COIN + 84;
                    BL(0x8008BD3Cu, hle_strcmp);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(27);
                        R(4) = STR_OBJ_COIN + 96;
                        BL(0x8008BD90u, hle_strcmp);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = R(27);
                            R(4) = STR_OBJ_COIN + 108;
                            BL(0x8008BDC4u, hle_strcmp);
                            if (CMPS(R(3), 0) == 0) {
                                R(3) = sp + 16;
                                R(4) = STR_OBJ_COIN + 60;
                                BL(0x8008BDD8u, fn_8023B900);
                                R(0) = gm_u32(R(3) + 52);
                                NV_R(31, R(3));
                                R(0) = R(0) | 0x2u;
                                gm_set_u32(R(3) + 52, R(0));
                            }
                        } else {
                            R(3) = sp + 16;
                            R(4) = STR_OBJ_COIN + 60;
                            BL(0x8008BDA4u, fn_8023B900);
                            R(0) = gm_u32(R(3) + 52);
                            NV_R(31, R(3));
                            R(0) = R(0) | 0x2u;
                            gm_set_u32(R(3) + 52, R(0));
                        }
                    } else {
                        if (CMPS(R(0) = gm_u32(D_80429CE8), 0) == 0) {
                            R(3) = sp + 16;
                            R(4) = STR_OBJ_COIN + 72;
                            BL(0x8008BD70u, fn_8023B900);
                            NV_R(31, R(3));
                        } else {
                            R(3) = sp + 16;
                            R(4) = STR_OBJ_COIN + 60;
                            BL(0x8008BD5Cu, fn_8023B900);
                            NV_R(31, R(3));
                        }
                        R(0) = gm_u32(R(31) + 52);
                        R(0) = R(0) | 0x2u;
                        gm_set_u32(R(31) + 52, R(0));
                    }
                } else {
                    if (CMPS(R(0) = gm_u32(D_80429CE8), 0) == 0) {
                        R(3) = sp + 16;
                        R(4) = STR_OBJ_COIN + 72;
                        BL(0x8008BD1Cu, fn_8023B900);
                        NV_R(31, R(3));
                    } else {
                        R(3) = sp + 16;
                        R(4) = STR_OBJ_COIN + 60;
                        BL(0x8008BD08u, fn_8023B900);
                        NV_R(31, R(3));
                    }
                    R(0) = gm_u32(R(31) + 52);
                    R(0) = R(0) | 0x2u;
                    gm_set_u32(R(31) + 52, R(0));
                }
            } else if (CMPS(R(26), 2) != 0) {
                BL(0x8008BCB4u, hle_fn_8008BA00);
                R(0) = 2;
                gm_set_u32(R(25) + 8, R(0));
                NV_R(30, 1);
            }
            R(0) = 12;
            gm_set_u32(sp + 12, R(0));
            R(3) = R(29);
            R(6) = sp + 12;
            R(12) = gm_u32(R(29));
            R(4) = 6;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 12);
            VCALL(12, 0x8008BE10u);
            if (CMPS(R(31), 0) != 0) {
                R(0) = gm_u32(R(31) + 52);
                R(0) = R(0) & 0xFFFFFFFDu;
                gm_set_u32(R(31) + 52, R(0));
            }
            if (CMPS(R(30), 0) != 0) {
                R(3) = 0;
                R(4) = 0;
                R(5) = 1;
                R(6) = 2;
                R(7) = 3;
                BL(0x8008BE44u, GXSetTevSwapModeTable_801C8640);
            }
        }
    }
    R(3) = 0;
}
/* 0x8008BE60: (by use): calls fn_80007510, fn_8016A2A0, fn_8016A0F0 */
static void bc_8BE60(GM_CTX) {
    I2_FN(0x8008BE60u);
    NV_R(31, R(5));
    R(5) = 0;
    NV_R(30, R(3));
    BL(0x8008BE84u, hle_fn_80007510);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(30);
        R(4) = R(31);
        R(5) = -1;
        BL(0x8008BEA4u, hle_fn_8016A2A0);
        R(3) = R(30);
        R(4) = 7;
        R(5) = 1;
        BL(0x8008BEB4u, hle_fn_8016A0F0);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x8008BED0: (by use): calls Invalidate, fn_80164B10, GXSetClipMode */
static void bc_8BED0(GM_CTX) {
    I2_FN(0x8008BED0u);
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 8, R(0));
    R(3) = 2047;
    BL(0x8008BEF4u, hle_Invalidate__Q34nw4r3g3d8G3DStateFUl);
    BL(0x8008BEF8u, hle_fn_80164B10);
    R(12) = gm_u32(R(3));
    R(5) = R(31);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 28);
    R(4) = FN_8008BBD0;
    VCALL(12, 0x8008BF18u);
    R(3) = 0;
    BL(0x8008BF20u, GXSetClipMode_801C9D60);
}
/* 0x8008BF40: (by use): a leaf */
static void bc_8BF40(GM_CTX) {
    /* (empty) */
}
/* 0x8008BF50: (by use): calls __dt, __dl */
static void bc_8BF50(GM_CTX) {
    I2_FN(0x8008BF50u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        if (!CR_BIT(ctx, 2) && !CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8008BF84u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8008BF94u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x8008BFB0: (by use): a leaf */
static void bc_8BFB0(GM_CTX) {
    /* (empty) */
}
/* 0x8008BFC0: (by use): calls __dt, __dl */
static void bc_8BFC0(GM_CTX) {
    I2_FN(0x8008BFC0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        if (!CR_BIT(ctx, 2) && !CR_BIT(ctx, 2) && !CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8008BFF8u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8008C008u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x8008C030: (by use): calls __dt, __dl */
static void bc_8C030(GM_CTX) {
    I2_FN(0x8008C030u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        if (!CR_BIT(ctx, 2) && !CR_BIT(ctx, 2) && !CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8008C068u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8008C078u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x8008C0A0: (by use): a leaf */
static void bc_8C0A0(GM_CTX) {
    /* (empty) */
}
/* 0x8008C0B0: (by use): calls fn_8016A340, __dt, __dl */
static void bc_8C0B0(GM_CTX) {
    I2_FN(0x8008C0B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        R(4) = -1;
        R(3) = R(3) + 8;
        BL(0x8008C0E0u, hle_fn_8016A340);
        if (CMPS(R(30), 0) != 0 && !CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x8008C0F8u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8008C108u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x8008C130: (by use): calls __dt, __dl */
static void bc_8C130(GM_CTX) {
    I2_FN(0x8008C130u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        if (!CR_BIT(ctx, 2) && !CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8008C164u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8008C174u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x8008C190: (by use): a leaf */
static void bc_8C190(GM_CTX) {
    /* (empty) */
}
/* 0x8008C1A0: (by use): calls __dt, __dl */
static void bc_8C1A0(GM_CTX) {
    I2_FN(0x8008C1A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        if (!CR_BIT(ctx, 2) && !CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8008C1D4u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x8008C1E4u, __dl__FPv_802B9280);
            R(3) = R(30);
        }
    }
}
/* 0x8008C4B0: u16 dCc_c::isHit(u16 mask) const */
static void bc_cc_isHit(GM_CTX) {
    R(0) = gm_u16(R(3) + CC_COLLIDED_WITH);
    R(3) = R(0) & R(4);
}
/* 0x8008C4C0: u16 dCc_c::isHitAtDmg(u16 mask) const */
static void bc_cc_isHitAtDmg(GM_CTX) {
    R(0) = gm_u16(R(3) + CC_ATT_RECEIVED);
    R(3) = R(0) & R(4);
}
/* 0x8008C590: bool dCc_c::isInside(dCc_c *other) */
static void bc_cc_isInside(GM_CTX) {
    I2_FN(0x8008C590u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPU(R(0) = gm_u8(R(3) + CC_SHAPE), 1) != 0) {
        R(3) = R(31);
        BL(0x8008C634u, hle_fn_8008C570);
        FMR(31, 1);
        R(3) = R(30);
        BL(0x8008C640u, hle_fn_8008C570);
        LFS(2, R(30) + CC_CC_DATA_BASE_SIZE);
        FS(1, F(1) - F(31));
        LFS(0, R(31) + CC_CC_DATA_BASE_SIZE);
        FS(0, F(2) - F(0));
        FABS(1, 1);
        FABS(0, 0);
        FRSP(1, 1);
        FRSP(0, 0);
        if (!F_GT(F(1), F(0))) {
            R(3) = R(31);
            BL(0x8008C678u, hle_fn_8008C510);
            FMR(31, 1);
            R(3) = R(30);
            BL(0x8008C684u, hle_fn_8008C510);
            LFS(2, R(30) + CC_CC_DATA_BASE_SIZE_Y);
            FS(1, F(1) - F(31));
            LFS(0, R(31) + CC_CC_DATA_BASE_SIZE_Y);
            FS(0, F(2) - F(0));
            FABS(1, 1);
            FABS(0, 0);
            FRSP(1, 1);
            FRSP(0, 0);
            cr_fcmp(ctx, 0, F(1), F(0));
            R(0) = ctx->cr;
            R(0) = (R(0) >> 30) & 0x1u;
            R(0) = cntlzw(R(0));
            R(3) = R(0) >> 5;
        } else {
            R(3) = 0;
        }
    } else {
        BL(0x8008C5C4u, hle_fn_8008C510);
        FMR(31, 1);
        R(3) = R(30);
        BL(0x8008C5D0u, hle_fn_8008C570);
        STFS(sp + 24, 1);
        R(3) = R(31);
        STFS(sp + 28, 31);
        BL(0x8008C5E0u, hle_fn_8008C510);
        FMR(31, 1);
        R(3) = R(31);
        BL(0x8008C5ECu, hle_fn_8008C570);
        FRSP(3, 31);
        LFS(4, sp + 28);
        FRSP(0, 1);
        LFS(2, sp + 24);
        STFS(sp + 16, 1);
        FS(3, F(4) - F(3));
        FS(1, F(2) - F(0));
        STFS(sp + 20, 31);
        STFS(sp + 8, 1);
        FS(0, F(3) * F(3));
        FS(1, F(1) * F(1));
        STFS(sp + 12, 3);
        FS(1, F(1) + F(0));
        BL(0x8008C624u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        R(3) = 1;
    }
}
/* 0x8008CDA0: bool dCc_c::_hitCheckCircle(dCc_c *c1, dCc_c *c2) */
static void bc_cc_hitCheckCircle(GM_CTX) {
    I2_FN(0x8008CDA0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8008CDD4u, hle_fn_8008C510);
    FMR(31, 1);
    R(3) = R(29);
    BL(0x8008CDE0u, hle_fn_8008C570);
    STFS(sp + 32, 1);
    R(3) = R(30);
    STFS(sp + 36, 31);
    BL(0x8008CDF0u, hle_fn_8008C510);
    FMR(31, 1);
    R(3) = R(30);
    BL(0x8008CDFCu, hle_fn_8008C570);
    FRSP(4, 31);
    LFS(3, sp + 36);
    FRSP(2, 1);
    LFS(0, sp + 32);
    LFS(5, R(29) + CC_CC_DATA_BASE_SIZE);
    FS(6, F(4) - F(3));
    FS(7, F(2) - F(0));
    LFS(2, R(30) + CC_CC_DATA_BASE_SIZE);
    LFS(3, R(29) + CC_CC_DATA_BASE_SIZE_Y);
    FS(4, F(5) + F(2));
    LFS(0, R(30) + CC_CC_DATA_BASE_SIZE_Y);
    FS(2, F(7) * F(7));
    FS(5, F(3) + F(0));
    LFS(3, F_0_5_C008);
    FS(0, F(6) * F(6));
    STFS(sp + 24, 1);
    FS(4, F(4) + F(5));
    STFS(sp + 28, 31);
    FS(1, F(2) + F(0));
    FS(31, F(4) * F(3));
    STFS(sp + 16, 7);
    STFS(sp + 20, 6);
    BL(0x8008CE58u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    if (!F_LE(F(1), F(31))) {
        R(3) = 0;
    } else {
        LFS(1, sp + 16);
        LFS(0, sp + 20);
        FS(1, F(1) * F(1));
        FS(0, F(0) * F(0));
        FS(1, F(1) + F(0));
        BL(0x8008CE7Cu, sqrt__Q23EGG7Math_f_Ff_802BE470);
        LFS(0, sp + 16);
        FS(31, F(31) - F(1));
        LFS(1, sp + 20);
        FABS(0, 0);
        FRSP(2, 0);
        BL(0x8008CE94u, hle_fn_801611C0);
        gm_set_u16(sp + 10, R(3));
        R(4) = sp + 10;
        NV_R(31, R(3));
        psq_l(ctx, base, 1, R(4), 1, 3);
        LFS(0, F_0_00390625_C004);
        FS(1, F(0) * F(1));
        BL(0x8008CEB0u, hle_CosFIdx__Q24nw4r4mathFf);
        gm_set_u16(sp + 8, R(31));
        R(3) = sp + 8;
        FS(30, F(31) * F(1));
        psq_l(ctx, base, 1, R(3), 1, 3);
        LFS(0, F_0_00390625_C004);
        FS(1, F(0) * F(1));
        BL(0x8008CECCu, hle_SinFIdx__Q24nw4r4mathFf);
        R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
        FNEG(0, 31);
        LFS(5, sp + 32);
        FNEG(3, 30);
        R(0) = R(0) << 2;
        LFS(4, sp + 36);
        R(3) = R(29) + R(0);
        STFS(R(3) + 80, 30);
        FS(6, F(0) * F(1));
        LFS(1, sp + 24);
        R(3) = 1;
        R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
        FNEG(2, 6);
        LFS(0, sp + 28);
        R(0) = R(0) << 2;
        R(4) = R(29) + R(0);
        STFS(R(4) + 112, 6);
        R(0) = gm_u8(R(29) + CC_CC_DATA_KIND);
        STFS(R(29) + CC_COLL_POS, 5);
        R(0) = R(0) << 2;
        STFS(R(29) + CC_COLL_POS_Y, 4);
        R(4) = R(30) + R(0);
        STFS(R(4) + 80, 3);
        R(0) = gm_u8(R(29) + CC_CC_DATA_KIND);
        R(0) = R(0) << 2;
        R(4) = R(30) + R(0);
        STFS(R(4) + 112, 2);
        STFS(R(30) + CC_COLL_POS, 1);
        STFS(R(30) + CC_COLL_POS_Y, 0);
    }
}
/* 0x8008CF80: bool dCc_c::_hitCheckBoxCircle(dCc_c *c1, dCc_c *c2) */
static void bc_cc_hitCheckBoxCircle(GM_CTX) {
    I2_FN(0x8008CF80u);
    const gptr sp = gm_frame_sp;
    R(5) = 0x43300000u;
    R(0) = gm_u8(R(3) + CC_SHAPE);
    gm_set_u32(sp + 56, R(5));
    gm_set_u32(sp + 64, R(5));
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, R(4));
        NV_R(30, R(3));
    } else {
        NV_R(31, R(3));
        NV_R(30, R(4));
    }
    R(3) = R(30);
    BL(0x8008CFE0u, hle_fn_8008C510);
    FMR(30, 1);
    R(3) = R(30);
    BL(0x8008CFECu, hle_fn_8008C570);
    STFS(sp + 48, 1);
    R(3) = R(31);
    STFS(sp + 52, 30);
    BL(0x8008CFFCu, hle_fn_8008C510);
    FMR(30, 1);
    R(3) = R(31);
    BL(0x8008D008u, hle_fn_8008C570);
    STFS(sp + 40, 1);
    R(3) = R(30);
    LFS(31, R(30) + CC_CC_DATA_BASE_SIZE);
    STFS(sp + 44, 30);
    BL(0x8008D01Cu, hle_fn_8008C570);
    FMR(30, 1);
    R(3) = R(31);
    BL(0x8008D028u, hle_fn_8008C570);
    if (!F_LT(F(1), F(30))) {
        NV_R(29, 1);
    } else {
        NV_R(29, 0);
    }
    R(3) = R(30);
    BL(0x8008D044u, hle_fn_8008C510);
    FMR(30, 1);
    R(3) = R(31);
    BL(0x8008D050u, hle_fn_8008C510);
    if (!F_LT(F(1), F(30))) {
        NV_R(28, 1);
    } else {
        NV_R(28, 0);
    }
    R(3) = R(31);
    BL(0x8008D06Cu, hle_fn_8008C570);
    LFS(0, R(31) + CC_CC_DATA_BASE_SIZE);
    R(3) = R(31);
    FS(0, F(0) + F(1));
    STFS(sp + 32, 0);
    BL(0x8008D080u, hle_fn_8008C570);
    LFS(0, R(31) + CC_CC_DATA_BASE_SIZE);
    R(3) = R(31);
    FS(0, F(1) - F(0));
    STFS(sp + 36, 0);
    BL(0x8008D094u, hle_fn_8008C510);
    LFS(0, R(31) + CC_CC_DATA_BASE_SIZE_Y);
    R(3) = R(31);
    FS(0, F(0) + F(1));
    STFS(sp + 24, 0);
    BL(0x8008D0A8u, hle_fn_8008C510);
    LFS(0, R(31) + CC_CC_DATA_BASE_SIZE_Y);
    LFS(2, sp + 52);
    FS(0, F(1) - F(0));
    STFS(sp + 28, 0);
    if (F_LT(F(0), F(2)) && (LFS(0, sp + 24), F_LT(F(2), F(0)))) {
        R(4) = R(29) ^ 0x80000000u;
        gm_set_u32(sp + 60, R(4));
        LFD(3, D_I2F_C018);
        R(0) = R(29) << 2;
        LFD(0, sp + 56);
        R(3) = sp + 32;
        LFS(7, F_2_C010);
        FS(2, F(0) - F(3));
        LFS(8, F_1_C00C);
        LFS(1, sp + 48);
        LFS(0, R(3) + R(0));
        FS(2, F(7) * F(2));
        FS(0, F(1) - F(0));
        FS(1, F(8) - F(2));
        FS(0, F(1) * F(0));
        if (F_LT(F(0), F(31))) {
            gm_set_u32(sp + 68, R(4));
            FS(6, F(31) - F(0));
            R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
            R(3) = 1;
            LFD(0, sp + 64);
            R(0) = R(0) << 2;
            LFS(5, F_0_5_C008);
            FS(0, F(0) - F(3));
            R(4) = R(30) + R(0);
            LFS(4, F_0_C000);
            LFS(3, sp + 48);
            FS(7, F(7) * F(0));
            LFS(2, sp + 52);
            LFS(1, sp + 40);
            LFS(0, sp + 44);
            FS(7, F(8) - F(7));
            FS(6, F(7) * F(6));
            FS(5, F(6) * F(5));
            STFS(R(4) + 80, 5);
            R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
            R(0) = R(0) << 2;
            R(4) = R(30) + R(0);
            STFS(R(4) + 112, 4);
            STFS(R(30) + CC_COLL_POS, 3);
            STFS(R(30) + CC_COLL_POS_Y, 2);
            R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
            R(0) = R(0) << 2;
            R(4) = R(30) + R(0);
            LFS(2, R(4) + 80);
            R(4) = R(31) + R(0);
            FNEG(2, 2);
            STFS(R(4) + 80, 2);
            R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
            R(0) = R(0) << 2;
            R(4) = R(31) + R(0);
            STFS(R(4) + 112, 4);
            STFS(R(31) + CC_COLL_POS, 1);
            STFS(R(31) + CC_COLL_POS_Y, 0);
            return;
        }
    }
    LFS(0, sp + 36);
    LFS(1, sp + 48);
    if (F_LT(F(0), F(1)) && (LFS(0, sp + 32), F_LT(F(1), F(0)))) {
        R(4) = R(28) ^ 0x80000000u;
        gm_set_u32(sp + 60, R(4));
        LFD(4, D_I2F_C018);
        R(0) = R(28) << 2;
        LFD(0, sp + 56);
        R(3) = sp + 24;
        LFS(3, F_2_C010);
        FS(2, F(0) - F(4));
        LFS(6, F_1_C00C);
        LFS(1, sp + 52);
        LFS(0, R(3) + R(0));
        FS(2, F(3) * F(2));
        FS(0, F(1) - F(0));
        FS(1, F(6) - F(2));
        FS(0, F(1) * F(0));
        if (F_LT(F(0), F(31))) {
            gm_set_u32(sp + 68, R(4));
            FS(5, F(31) - F(0));
            R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
            R(3) = 1;
            LFD(0, sp + 64);
            R(0) = R(0) << 2;
            LFS(7, F_0_C000);
            FS(0, F(0) - F(4));
            R(4) = R(30) + R(0);
            STFS(R(4) + 80, 7);
            LFS(4, F_0_5_C008);
            FS(0, F(3) * F(0));
            R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
            LFS(3, sp + 48);
            R(0) = R(0) << 2;
            LFS(2, sp + 52);
            FS(6, F(6) - F(0));
            R(4) = R(30) + R(0);
            LFS(1, sp + 40);
            LFS(0, sp + 44);
            FS(5, F(6) * F(5));
            FS(4, F(5) * F(4));
            STFS(R(4) + 112, 4);
            STFS(R(30) + CC_COLL_POS, 3);
            STFS(R(30) + CC_COLL_POS_Y, 2);
            R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
            R(0) = R(0) << 2;
            R(4) = R(31) + R(0);
            STFS(R(4) + 80, 7);
            R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
            R(0) = R(0) << 2;
            R(4) = R(30) + R(0);
            LFS(2, R(4) + 112);
            R(4) = R(31) + R(0);
            FNEG(2, 2);
            STFS(R(4) + 112, 2);
            STFS(R(31) + CC_COLL_POS, 1);
            STFS(R(31) + CC_COLL_POS_Y, 0);
            return;
        }
    }
    R(0) = R(28) << 2;
    R(3) = sp + 24;
    LFS(3, R(3) + R(0));
    R(0) = R(29) << 2;
    R(3) = sp + 32;
    LFS(1, sp + 52);
    LFS(2, R(3) + R(0));
    R(3) = sp + 8;
    LFS(0, sp + 48);
    FS(1, F(1) - F(3));
    STFS(sp + 16, 2);
    FS(0, F(0) - F(2));
    STFS(sp + 20, 3);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    BL(0x8008D2E8u, hle_normalise__Q23EGG8Vector2fFv);
    if (!F_LT(F(1), F(31))) {
        R(3) = 0;
    } else {
        FS(2, F(31) - F(1));
        LFS(1, F_0_5_C008);
        R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
        R(3) = 1;
        LFS(0, sp + 8);
        FS(5, F(2) * F(1));
        R(0) = R(0) << 2;
        LFS(3, sp + 48);
        R(4) = R(30) + R(0);
        LFS(2, sp + 52);
        FS(0, F(0) * F(5));
        LFS(1, sp + 40);
        STFS(R(4) + 80, 0);
        LFS(0, sp + 44);
        LFS(4, sp + 12);
        R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
        FS(4, F(4) * F(5));
        R(0) = R(0) << 2;
        R(4) = R(30) + R(0);
        STFS(R(4) + 112, 4);
        STFS(R(30) + CC_COLL_POS, 3);
        STFS(R(30) + CC_COLL_POS_Y, 2);
        R(4) = gm_u8(R(30) + CC_CC_DATA_KIND);
        R(0) = gm_u8(R(31) + CC_CC_DATA_KIND);
        R(4) = R(4) << 2;
        R(4) = R(30) + R(4);
        R(0) = R(0) << 2;
        LFS(2, R(4) + 80);
        R(4) = R(31) + R(0);
        FNEG(2, 2);
        STFS(R(4) + 80, 2);
        R(4) = gm_u8(R(30) + CC_CC_DATA_KIND);
        R(0) = gm_u8(R(31) + CC_CC_DATA_KIND);
        R(4) = R(4) << 2;
        R(4) = R(30) + R(4);
        R(0) = R(0) << 2;
        LFS(2, R(4) + 112);
        R(4) = R(31) + R(0);
        FNEG(2, 2);
        STFS(R(4) + 112, 2);
        STFS(R(31) + CC_COLL_POS, 1);
        STFS(R(31) + CC_COLL_POS_Y, 0);
    }
}
/* 0x8008D3D0: int dCc_c::_lineCheckUD(mVec2_c p1, mVec2_c p2, float x, float y) */
static void bc_cc_lineCheckUD(GM_CTX) {
    GM_FN(0x8008D3D0u); GM_NV_KEEP;                /* (a frame without a saved LR) */
    const gptr sp = gm_frame_sp;
    LFS(3, R(3));
    if (F_GT(F(3), F(1)) || (LFS(0, R(4)), F_LT(F(0), F(1)))) {
        R(3) = -1;
    } else {
        LFS(4, R(4) + 4);
        FS(5, F(1) - F(3));
        LFS(0, R(3) + 4);
        LFS(3, R(4));
        FS(4, F(4) - F(0));
        LFS(1, R(3));
        LFS(0, R(3) + 4);
        FS(3, F(3) - F(1));
        STFS(sp + 12, 4);
        FS(1, F(5) * F(4));
        STFS(sp + 8, 3);
        FS(1, F(1) / F(3));
        FS(0, F(1) + F(0));
        if (!F_LT(F(0), F(2))) {
            R(3) = 3;
        } else {
            R(3) = 2;
        }
    }
}
/* 0x8008D450: bool dCc_c::_hitCheckDaikeiUD_R(dCc_c *ccBox, dCc_c *ccTrp) */
static void bc_cc_hitCheckDaikeiUD_R(GM_CTX) {
    R(0) = R(3);
    R(3) = R(4);
    R(4) = R(0);
    hle_fn_8008D460(ctx, base);   /* dCc_c::_hitCheckDaikeiUD */
}
/* 0x8008D460: bool dCc_c::_hitCheckDaikeiUD(dCc_c *ccTrp, dCc_c *ccBox) */
static void bc_cc_hitCheckDaikeiUD(GM_CTX) {
    I2_FN(0x8008D460u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8008D4B0u, hle_fn_8008C510);
    FMR(28, 1);
    R(3) = R(30);
    BL(0x8008D4BCu, hle_fn_8008C570);
    STFS(sp + 112, 1);
    R(3) = R(31);
    STFS(sp + 116, 28);
    BL(0x8008D4CCu, hle_fn_8008C510);
    FMR(28, 1);
    R(3) = R(31);
    BL(0x8008D4D8u, hle_fn_8008C570);
    FRSP(0, 1);
    LFS(2, sp + 112);
    LFS(4, R(30) + CC_CC_DATA_BASE_SIZE);
    LFS(3, R(31) + CC_CC_DATA_BASE_SIZE);
    FS(0, F(2) - F(0));
    STFS(sp + 104, 1);
    FS(1, F(4) + F(3));
    STFS(sp + 108, 28);
    FABS(0, 0);
    FRSP(0, 0);
    if (!F_GE(F(0), F(1))) {
        R(3) = R(31);
        BL(0x8008D51Cu, hle_fn_8008C550);
        FMR(31, 1);
        R(3) = R(31);
        BL(0x8008D528u, hle_fn_8008C530);
        FMR(30, 1);
        R(3) = R(31);
        BL(0x8008D534u, hle_fn_8008C4D0);
        FMR(29, 1);
        R(3) = R(31);
        BL(0x8008D540u, hle_bottom__13ActivePhysicsFv);
        FMR(28, 1);
        LFS(1, R(30) + CC_TRP_OFFSETS);
        LFS(0, sp + 116);
        R(3) = R(30);
        FS(27, F(0) + F(1));
        BL(0x8008D558u, hle_fn_8008C550);
        LFS(2, R(30) + CC_TRP_OFFSETS + 4);
        R(3) = R(30);
        LFS(0, sp + 116);
        STFS(sp + 96, 1);
        FS(26, F(0) + F(2));
        STFS(sp + 100, 27);
        BL(0x8008D574u, hle_fn_8008C550);
        LFS(2, R(30) + CC_TRP_OFFSETS + 8);
        R(3) = R(30);
        LFS(0, sp + 116);
        STFS(sp + 88, 1);
        FS(27, F(0) + F(2));
        STFS(sp + 92, 26);
        BL(0x8008D590u, hle_fn_8008C530);
        LFS(2, R(30) + CC_TRP_OFFSETS + 12);
        R(3) = R(30);
        LFS(0, sp + 116);
        STFS(sp + 80, 1);
        FS(26, F(0) + F(2));
        STFS(sp + 84, 27);
        BL(0x8008D5ACu, hle_fn_8008C530);
        LFS(0, sp + 100);
        STFS(sp + 72, 1);
        STFS(sp + 76, 26);
        if (!F_LT(F(0), F(28)) || (FRSP(0, 27), !F_LT(F(0), F(28)))) {
            LFS(0, sp + 92);
            if (!F_GT(F(0), F(29)) || (LFS(0, sp + 76), !F_GT(F(0), F(29)))) {
                LFS(0, sp + 96);
                if (!F_LE(F(31), F(0)) || (LFS(0, sp + 80), !F_LE(F(0), F(30)))) {
                    LFS(0, sp + 100);
                    FMR(1, 31);
                    LFS(3, sp + 96);
                    FMR(2, 28);
                    LFS(4, sp + 84);
                    R(3) = sp + 64;
                    LFS(5, sp + 80);
                    STFS(sp + 64, 3);
                    R(4) = sp + 56;
                    STFS(sp + 68, 0);
                    STFS(sp + 56, 5);
                    STFS(sp + 60, 4);
                    BL(0x8008D648u, hle_fn_8008D3D0);   /* dCc_c::_lineCheckUD */
                    SUBFIC(4, 3, 3);
                    R(0) = R(3) - 3;
                    R(0) = R(4) | R(0);
                    if (CMPS(R(0) = R(0) >> 31, 0) != 0) {
                        LFS(0, sp + 100);
                        FMR(1, 30);
                        LFS(3, sp + 96);
                        FMR(2, 28);
                        LFS(4, sp + 84);
                        R(3) = sp + 40;
                        LFS(5, sp + 80);
                        STFS(sp + 40, 3);
                        R(4) = sp + 48;
                        STFS(sp + 44, 0);
                        STFS(sp + 48, 5);
                        STFS(sp + 52, 4);
                        BL(0x8008D690u, hle_fn_8008D3D0);   /* dCc_c::_lineCheckUD */
                        SUBFIC(4, 3, 3);
                        R(0) = R(3) - 3;
                        R(0) = R(4) | R(0);
                        R(0) = R(0) >> 31;
                    }
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = 0;
                        return;
                    }
                    LFS(0, sp + 92);
                    FMR(1, 31);
                    LFS(3, sp + 88);
                    FMR(2, 29);
                    LFS(4, sp + 76);
                    R(3) = sp + 32;
                    LFS(5, sp + 72);
                    STFS(sp + 32, 3);
                    R(4) = sp + 24;
                    STFS(sp + 36, 0);
                    STFS(sp + 24, 5);
                    STFS(sp + 28, 4);
                    BL(0x8008D6E4u, hle_fn_8008D3D0);   /* dCc_c::_lineCheckUD */
                    SUBFIC(4, 3, 2);
                    R(0) = R(3) - 2;
                    R(0) = R(4) | R(0);
                    if (CMPS(R(0) = R(0) >> 31, 0) != 0) {
                        LFS(0, sp + 92);
                        FMR(1, 30);
                        LFS(3, sp + 88);
                        FMR(2, 29);
                        LFS(4, sp + 76);
                        R(3) = sp + 8;
                        LFS(5, sp + 72);
                        STFS(sp + 8, 3);
                        R(4) = sp + 16;
                        STFS(sp + 12, 0);
                        STFS(sp + 16, 5);
                        STFS(sp + 20, 4);
                        BL(0x8008D72Cu, hle_fn_8008D3D0);   /* dCc_c::_lineCheckUD */
                        SUBFIC(4, 3, 2);
                        R(0) = R(3) - 2;
                        R(0) = R(4) | R(0);
                        R(0) = R(0) >> 31;
                    }
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = 0;
                        return;
                    }
                }
                R(0) = gm_u8(R(31) + CC_CC_DATA_KIND);
                R(3) = R(30);
                LFS(0, F_0_C000);
                R(0) = R(0) << 2;
                R(4) = R(30) + R(0);
                STFS(R(4) + 80, 0);
                R(0) = gm_u8(R(31) + CC_CC_DATA_KIND);
                R(0) = R(0) << 2;
                R(4) = R(30) + R(0);
                STFS(R(4) + 112, 0);
                BL(0x8008D778u, hle_fn_8008C510);
                FMR(28, 1);
                R(3) = R(30);
                BL(0x8008D784u, hle_fn_8008C570);
                R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
                R(3) = R(31);
                STFS(R(30) + CC_COLL_POS, 1);
                R(0) = R(0) << 2;
                LFS(0, F_0_C000);
                STFS(R(30) + CC_COLL_POS_Y, 28);
                R(4) = R(31) + R(0);
                STFS(R(4) + 80, 0);
                R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
                R(0) = R(0) << 2;
                R(4) = R(31) + R(0);
                STFS(R(4) + 112, 0);
                BL(0x8008D7B8u, hle_fn_8008C510);
                FMR(28, 1);
                R(3) = R(31);
                BL(0x8008D7C4u, hle_fn_8008C570);
                STFS(R(31) + CC_COLL_POS, 1);
                R(3) = 1;
                STFS(R(31) + CC_COLL_POS_Y, 28);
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
/* 0x8008D820: int dCc_c::_lineCheckLR(mVec2_c p1, mVec2_c p2, float x, float y) */
static void bc_cc_lineCheckLR(GM_CTX) {
    GM_FN(0x8008D820u); GM_NV_KEEP;                /* (a frame without a saved LR) */
    const gptr sp = gm_frame_sp;
    LFS(0, R(3) + 4);
    if (F_LT(F(0), F(2)) || (LFS(0, R(4) + 4), F_GT(F(0), F(2)))) {
        R(3) = -1;
    } else {
        FS(6, F(2) - F(0));
        LFS(3, R(3));
        LFS(0, R(4));
        LFS(4, R(3) + 4);
        FS(5, F(3) - F(0));
        LFS(2, R(4) + 4);
        LFS(0, R(4));
        FS(3, F(4) - F(2));
        STFS(sp + 8, 5);
        FS(2, F(6) * F(5));
        STFS(sp + 12, 3);
        FS(2, F(2) / F(3));
        FS(0, F(2) + F(0));
        cr_fcmp(ctx, 0, F(0), F(1));
        R(0) = ctx->cr;
        R(0) = R(0) >> 31;
        R(0) = cntlzw(R(0));
        R(3) = R(0) >> 5;
    }
}
/* 0x8008D8A0: bool dCc_c::_hitCheckDaikeiLR_R(dCc_c *ccBox, dCc_c *ccTrp) */
static void bc_cc_hitCheckDaikeiLR_R(GM_CTX) {
    R(0) = R(3);
    R(3) = R(4);
    R(4) = R(0);
    hle_fn_8008D8B0(ctx, base);   /* dCc_c::_hitCheckDaikeiLR */
}
/* 0x8008D8B0: bool dCc_c::_hitCheckDaikeiLR(dCc_c *ccTrp, dCc_c *ccBox) */
static void bc_cc_hitCheckDaikeiLR(GM_CTX) {
    I2_FN(0x8008D8B0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8008D8F0u, hle_fn_8008C510);
    FMR(28, 1);
    R(3) = R(30);
    BL(0x8008D8FCu, hle_fn_8008C570);
    STFS(sp + 112, 1);
    R(3) = R(31);
    STFS(sp + 116, 28);
    BL(0x8008D90Cu, hle_fn_8008C510);
    FMR(28, 1);
    R(3) = R(31);
    BL(0x8008D918u, hle_fn_8008C570);
    FRSP(0, 28);
    LFS(2, sp + 116);
    LFS(4, R(30) + CC_CC_DATA_BASE_SIZE_Y);
    LFS(3, R(31) + CC_CC_DATA_BASE_SIZE_Y);
    FS(0, F(2) - F(0));
    STFS(sp + 104, 1);
    FS(1, F(4) + F(3));
    STFS(sp + 108, 28);
    FABS(0, 0);
    FRSP(0, 0);
    if (!F_GE(F(0), F(1))) {
        R(3) = R(31);
        BL(0x8008D95Cu, hle_fn_8008C550);
        FMR(31, 1);
        R(3) = R(31);
        BL(0x8008D968u, hle_fn_8008C530);
        FMR(30, 1);
        R(3) = R(31);
        BL(0x8008D974u, hle_fn_8008C4D0);
        FMR(29, 1);
        R(3) = R(31);
        BL(0x8008D980u, hle_bottom__13ActivePhysicsFv);
        FMR(28, 1);
        R(3) = R(30);
        BL(0x8008D98Cu, hle_fn_8008C4D0);
        LFS(2, R(30) + CC_TRP_OFFSETS);
        R(3) = R(30);
        LFS(0, sp + 112);
        STFS(sp + 100, 1);
        FS(0, F(0) + F(2));
        STFS(sp + 96, 0);
        BL(0x8008D9A8u, hle_fn_8008C4D0);
        LFS(2, R(30) + CC_TRP_OFFSETS + 4);
        R(3) = R(30);
        LFS(0, sp + 112);
        STFS(sp + 92, 1);
        FS(0, F(0) + F(2));
        STFS(sp + 88, 0);
        BL(0x8008D9C4u, hle_bottom__13ActivePhysicsFv);
        LFS(2, R(30) + CC_TRP_OFFSETS + 8);
        R(3) = R(30);
        LFS(0, sp + 112);
        STFS(sp + 84, 1);
        FS(0, F(0) + F(2));
        STFS(sp + 80, 0);
        BL(0x8008D9E0u, hle_bottom__13ActivePhysicsFv);
        LFS(3, R(30) + CC_TRP_OFFSETS + 12);
        LFS(2, sp + 112);
        LFS(0, sp + 96);
        FS(2, F(2) + F(3));
        STFS(sp + 76, 1);
        STFS(sp + 72, 2);
        if (!F_GT(F(0), F(30)) || (LFS(0, sp + 80), !F_GT(F(0), F(30)))) {
            LFS(0, sp + 88);
            if (!F_LT(F(0), F(31)) || (LFS(0, sp + 72), !F_LT(F(0), F(31)))) {
                LFS(0, sp + 84);
                if (!F_LE(F(28), F(0)) || (LFS(0, sp + 100), !F_LE(F(0), F(29)))) {
                    LFS(0, sp + 100);
                    FMR(1, 30);
                    LFS(3, sp + 96);
                    FMR(2, 29);
                    LFS(4, sp + 84);
                    R(3) = sp + 64;
                    LFS(5, sp + 80);
                    STFS(sp + 64, 3);
                    R(4) = sp + 56;
                    STFS(sp + 68, 0);
                    STFS(sp + 56, 5);
                    STFS(sp + 60, 4);
                    BL(0x8008DA88u, hle_fn_8008D820);   /* dCc_c::_lineCheckLR */
                    R(0) = 0u - R(3);
                    R(0) = R(0) | R(3);
                    if (CMPS(R(0) = R(0) >> 31, 0) != 0) {
                        LFS(0, sp + 100);
                        FMR(1, 30);
                        LFS(3, sp + 96);
                        FMR(2, 28);
                        LFS(4, sp + 84);
                        R(3) = sp + 40;
                        LFS(5, sp + 80);
                        STFS(sp + 40, 3);
                        R(4) = sp + 48;
                        STFS(sp + 44, 0);
                        STFS(sp + 48, 5);
                        STFS(sp + 52, 4);
                        BL(0x8008DACCu, hle_fn_8008D820);   /* dCc_c::_lineCheckLR */
                        R(0) = 0u - R(3);
                        R(0) = R(0) | R(3);
                        R(0) = R(0) >> 31;
                    }
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = 0;
                        return;
                    }
                    LFS(0, sp + 92);
                    FMR(1, 31);
                    LFS(3, sp + 88);
                    FMR(2, 29);
                    LFS(4, sp + 76);
                    R(3) = sp + 32;
                    LFS(5, sp + 72);
                    STFS(sp + 32, 3);
                    R(4) = sp + 24;
                    STFS(sp + 36, 0);
                    STFS(sp + 24, 5);
                    STFS(sp + 28, 4);
                    BL(0x8008DB1Cu, hle_fn_8008D820);   /* dCc_c::_lineCheckLR */
                    SUBFIC(4, 3, 1);
                    R(0) = R(3) - 1;
                    R(0) = R(4) | R(0);
                    if (CMPS(R(0) = R(0) >> 31, 0) != 0) {
                        LFS(0, sp + 92);
                        FMR(1, 31);
                        LFS(3, sp + 88);
                        FMR(2, 28);
                        LFS(4, sp + 76);
                        R(3) = sp + 8;
                        LFS(5, sp + 72);
                        STFS(sp + 8, 3);
                        R(4) = sp + 16;
                        STFS(sp + 12, 0);
                        STFS(sp + 16, 5);
                        STFS(sp + 20, 4);
                        BL(0x8008DB64u, hle_fn_8008D820);   /* dCc_c::_lineCheckLR */
                        SUBFIC(4, 3, 1);
                        R(0) = R(3) - 1;
                        R(0) = R(4) | R(0);
                        R(0) = R(0) >> 31;
                    }
                    if (CMPS(R(0), 0) != 0) {
                        R(3) = 0;
                        return;
                    }
                }
                R(0) = gm_u8(R(31) + CC_CC_DATA_KIND);
                R(3) = R(30);
                LFS(0, F_0_C000);
                R(0) = R(0) << 2;
                R(4) = R(30) + R(0);
                STFS(R(4) + 80, 0);
                R(0) = gm_u8(R(31) + CC_CC_DATA_KIND);
                R(0) = R(0) << 2;
                R(4) = R(30) + R(0);
                STFS(R(4) + 112, 0);
                BL(0x8008DBB0u, hle_fn_8008C510);
                FMR(28, 1);
                R(3) = R(30);
                BL(0x8008DBBCu, hle_fn_8008C570);
                R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
                R(3) = R(31);
                STFS(R(30) + CC_COLL_POS, 1);
                R(0) = R(0) << 2;
                LFS(0, F_0_C000);
                STFS(R(30) + CC_COLL_POS_Y, 28);
                R(4) = R(31) + R(0);
                STFS(R(4) + 80, 0);
                R(0) = gm_u8(R(30) + CC_CC_DATA_KIND);
                R(0) = R(0) << 2;
                R(4) = R(31) + R(0);
                STFS(R(4) + 112, 0);
                BL(0x8008DBF0u, hle_fn_8008C510);
                FMR(28, 1);
                R(3) = R(31);
                BL(0x8008DBFCu, hle_fn_8008C570);
                STFS(R(31) + CC_COLL_POS, 1);
                R(3) = 1;
                STFS(R(31) + CC_COLL_POS_Y, 28);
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
/* 0x8008DC40: (by use): a leaf */
static void bc_8DC40(GM_CTX) {
    R(0) = gm_u8(D_80429E68);
    if (CMPS(R(0) = (uint32_t)(int8_t)R(0), 0) == 0) {
        R(0) = 1;
        R(4) = D_80310DA0;
        R(5) = 0x00A000A0u;
        R(3) = 0xA00000A0u;
        gm_set_u32(D_80310DA0 + 4, R(5));
        gm_set_u32(D_80310DA0 + 8, R(3));
        gm_set_u8(D_80429E68, R(0));
    }
}
/* 0x8008DC80: (by use): a leaf */
static void bc_8DC80(GM_CTX) {
    gm_set_u32(D_80429E70, R(3));
}
/* 0x8008DC90: (by use): calls bc_8DCF0, __dl */
static void bc_8DC90(GM_CTX) {
    I2_FN(0x8008DC90u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0
        || (BL(0x8008DCB8u, hle_fn_8008DCF0), R(0) = 0, gm_set_u32(D_80429E70, R(0)), CMPS(R(31), 0) <= 0)) {
        R(3) = R(30);
    } else {
        R(3) = R(30);
        BL(0x8008DCD0u, __dl__FPv_802B9280);
        R(3) = R(30);
    }
}
/* 0x8008DCF0: (by use): calls fn_80160F60, __dl */
static void bc_8DCF0(GM_CTX) {
    I2_FN(0x8008DCF0u);
    NV_R(30, gm_u32(D_80429E78));
    for (;;) {
        if (CMPS(R(30), 0) == 0) return;
        GM_LOOP();
        NV_R(31, gm_u32(R(30) + 8));
        NV_R(30, gm_u32(R(30) + 4));
        if (CMPS(R(31), 0) != 0) {
            R(4) = R(31);
            R(3) = D_80429E78;
            BL(0x8008DD28u, hle_fn_80160F60);
            R(3) = R(31);
            BL(0x8008DD30u, __dl__FPv_802B9280);
        }
    }
}
/* 0x8008DD50: (by use): a leaf */
static void bc_8DD50(GM_CTX) {
    R(8) = gm_u32(D_80429E78);
    R(3) = 0;
    gm_set_u16(R(6), R(3));
    for (;;) {
        if (CMPS(R(8), 0) == 0) return;
        GM_LOOP();
        R(7) = gm_u32(R(8) + 8);
        LFS(0, R(4));
        LFS(1, R(7) + 12);
        R(8) = gm_u32(R(8) + 4);
        if (F_EQ(F(0), F(1))
            && (LFS(1, R(7) + 16), LFS(0, R(4) + 4), F_EQ(F(0), F(1)))
            && (R(0) = gm_u8(R(7) + 26), CMPU(R(5), R(0)) == 0)) break;
    }
    R(0) = (uint32_t)(int32_t)gm_s16(R(7) + 24);
    R(3) = 1;
    gm_set_u16(R(6), R(0));
}
/* 0x8008DDB0: (by use): calls __nw, fn_80160FE0 */
static void bc_8DDB0(GM_CTX) {
    I2_FN(0x8008DDB0u);
    R(8) = 0;
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(4));
    R(7) = gm_u32(D_80429E78);
    for (;;) {
        if (CMPS(R(7), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(7) + 8);
        LFS(0, R(4));
        LFS(1, R(3) + 12);
        R(7) = gm_u32(R(7) + 4);
        if (F_EQ(F(0), F(1))
            && (LFS(1, R(3) + 16), LFS(0, R(4) + 4), F_EQ(F(0), F(1)))
            && (R(0) = gm_u8(R(3) + 26), CMPU(R(5), R(0)) == 0)) {
            gm_set_u16(R(3) + 24, R(6));
            R(8) = 1;
            break;
        }
    }
    if (CMPS(R(8), 0) == 0) {
        R(3) = 28;
        BL(0x8008DE40u, __nw__FUl_802B9210);
        NV_R(31, R(3));
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(3), R(0));
            R(4) = R(31);
            gm_set_u32(R(3) + 4, R(0));
            gm_set_u32(R(3) + 8, R(3));
            R(3) = D_80429E78;
            BL(0x8008DE68u, hle_fn_80160FE0);
        }
        if (CMPS(R(31), 0) != 0) {
            LFS(0, R(28));
            STFS(R(31) + 12, 0);
            LFS(0, R(28) + 4);
            STFS(R(31) + 16, 0);
            LFS(0, R(28) + 8);
            STFS(R(31) + 20, 0);
            gm_set_u8(R(31) + 26, R(29));
            gm_set_u16(R(31) + 24, R(30));
        }
    }
}
/* 0x8008DEB0: (by use): a leaf */
static void bc_8DEB0(GM_CTX) {
    R(3) = D_80429E78;
    R(0) = 0;
    gm_set_u32(D_80429E78, R(0));
    gm_set_u32(D_80429E78 + 4, R(0));
}
/* 0x800D9130: bool dRail_c::set(u8 id, mVec3_c *pos, mVec3_c *speed, float *speedF, u16 startIndex, u8 reverse) */
static void bc_rail_set(GM_CTX) {
    I2_FN(0x800D9130u); R11_AT(64);
    const gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    NV_R(25, 0);
    gm_set_u16(R(3) + RAIL_COUNT, R(25));
    R(3) = R(4);
    NV_R(27, R(5));
    NV_R(28, R(6));
    gm_set_u32(R(26) + RAIL_NODES, R(25));
    NV_R(29, R(7));
    NV_R(30, R(8));
    NV_R(31, R(9));
    BL(0x800D9170u, hle_GetRail);
    if (CMPS(R(3), 0) != 0) {
        R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
        R(5) = gm_u32(DCD_C_M_INSTANCE);
        R(0) = gm_u8(R(4) + 4622);
        R(0) = R(0) * 944;
        R(4) = R(5) + R(0);
        if (CMPS(R(0) = gm_u32(R(4) + 44), 0) == 0) {
            R(4) = R(25);
        }
        R(5) = gm_u16(R(3) + 4);
        R(0) = gm_u16(R(3) + 2);
        R(4) = gm_u32(R(4) + 60);
        R(0) = R(0) << 4;
        R(6) = R(4) + R(0);
        if (CMPU(R(5), R(30)) <= 0) {
            NV_R(30, 0);
        }
        gm_set_u16(R(26) + RAIL_COUNT, R(5));
        R(0) = 0x43300000u;
        R(4) = (R(30) << 4) & 0xFFFF0u;
        LFD(1, D_I2F_CC28);
        gm_set_u32(R(26) + RAIL_POS, R(27));
        R(5) = R(6) + R(4);
        R(4) = (uint32_t)(int32_t)gm_s16(R(6) + R(4));
        gm_set_u32(sp + 8, R(0));
        R(4) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(4));
        LFD(0, sp + 8);
        gm_set_u32(sp + 16, R(0));
        FS(0, F(0) - F(1));
        STFS(R(27), 0);
        R(0) = (uint32_t)(int32_t)gm_s16(R(5) + 2);
        R(4) = gm_u32(R(26) + RAIL_POS);
        R(0) = 0u - R(0);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        LFD(0, sp + 16);
        FS(0, F(0) - F(1));
        STFS(R(4) + 4, 0);
        gm_set_u32(R(26) + RAIL_SPEED, R(28));
        gm_set_u32(R(26) + RAIL_SPEED_F, R(29));
        gm_set_u32(R(26) + RAIL_NODES, R(6));
        gm_set_u16(R(26) + RAIL_IDX_CURR, R(30));
        gm_set_u16(R(26) + RAIL_IDX_NEXT, R(30));
        R(0) = gm_u16(R(6) + 12);
        gm_set_u16(R(26) + RAIL_DELAY_TIMER, R(0));
        gm_set_u8(R(26) + RAIL_REVERSE, R(31));
        R(0) = gm_u16(R(3) + 6);
        R(3) = R(26);
        gm_set_u16(R(26) + RAIL_FLAGS, R(0));
        R(0) = gm_u16(R(5) + 14);
        gm_set_u16(R(26) + RAIL_NODE_FLAGS, R(0));
        BL(0x800D9258u, hle_fn_800D9290);   /* dRail_c::calcNextPoint */
        R(3) = R(26);
        BL(0x800D9260u, hle_fn_800D9370);   /* dRail_c::calcTargetPos */
        R(12) = gm_u32(R(26) + RAIL_VTABLE);
        R(3) = R(26);
        R(12) = gm_u32(R(12) + 12);
        VCALL(12, 0x800D9274u);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}
/* 0x800D9290: bool dRail_c::calcNextPoint() */
static void bc_rail_calcNextPoint(GM_CTX) {
    R(5) = gm_u8(R(3) + RAIL_REVERSE);
    R(7) = 0;
    if (CMPS(R(5), 0) == 0) {
        R(4) = (uint32_t)(int32_t)gm_s16(R(3) + RAIL_IDX_NEXT);
        R(6) = gm_u16(R(3) + RAIL_COUNT);
        R(0) = R(4) + 1;
        gm_set_u16(R(3) + RAIL_IDX_NEXT, R(0));
        if (CMPS(R(0) = (uint32_t)(int16_t)R(0), R(6)) < 0) {
            R(3) = R(7);
        } else {
            R(0) = gm_u16(R(3) + RAIL_FLAGS);
            if (CMPS(R(0) = R(0) & 0x2u, 0) == 0) {
                if (CMPS(R(0) = gm_u8(R(3) + RAIL_BOUNCE), 0) == 0) {
                    R(0) = R(6) - 1;
                    gm_set_u16(R(3) + RAIL_IDX_NEXT, R(0));
                    R(7) = 1;
                    R(3) = R(7);
                } else {
                    R(4) = R(5) ^ 0x1u;
                    R(0) = R(6) - 2;
                    gm_set_u8(R(3) + RAIL_REVERSE, R(4));
                    gm_set_u16(R(3) + RAIL_IDX_NEXT, R(0));
                    R(3) = R(7);
                }
            } else {
                R(0) = 0;
                gm_set_u16(R(3) + RAIL_IDX_NEXT, R(0));
                R(3) = R(7);
            }
        }
    } else {
        R(4) = (uint32_t)(int32_t)gm_s16(R(3) + RAIL_IDX_NEXT);
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + RAIL_IDX_NEXT, R(0));
        if (CMPS(R(0) = (uint32_t)(int16_t)R(0), 0) >= 0) {
            R(3) = R(7);
        } else {
            R(0) = gm_u16(R(3) + RAIL_FLAGS);
            if (CMPS(R(0) = R(0) & 0x2u, 0) == 0) {
                if (CMPS(R(0) = gm_u8(R(3) + RAIL_BOUNCE), 0) == 0) {
                    R(0) = 0;
                    gm_set_u16(R(3) + RAIL_IDX_NEXT, R(0));
                    R(7) = 1;
                    R(3) = R(7);
                } else {
                    R(4) = R(5) ^ 0x1u;
                    R(0) = 1;
                    gm_set_u8(R(3) + RAIL_REVERSE, R(4));
                    gm_set_u16(R(3) + RAIL_IDX_NEXT, R(0));
                    R(3) = R(7);
                }
            } else {
                R(4) = gm_u16(R(3) + RAIL_COUNT);
                R(0) = R(4) - 1;
                gm_set_u16(R(3) + RAIL_IDX_NEXT, R(0));
                R(3) = R(7);
            }
        }
    }
}
/* 0x800D9370: void dRail_c::calcTargetPos() */
static void bc_rail_calcTargetPos(GM_CTX) {
    I2_FN(0x800D9370u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    if (CMPS(R(6) = gm_u32(R(3) + RAIL_NODES), 0) != 0) {
        R(4) = (uint32_t)(int32_t)gm_s16(R(3) + RAIL_IDX_NEXT);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 8, R(0));
        R(4) = R(4) << 4;
        LFD(1, D_I2F_CC28);
        R(5) = (uint32_t)(int32_t)gm_s16(R(6) + R(4));
        R(4) = R(6) + R(4);
        gm_set_u32(sp + 16, R(0));
        R(0) = R(5) ^ 0x80000000u;
        R(5) = gm_u32(R(3) + RAIL_POS);
        gm_set_u32(sp + 12, R(0));
        LFD(0, sp + 8);
        FS(3, F(0) - F(1));
        STFS(R(3) + RAIL_TARGET_POS, 3);
        R(0) = (uint32_t)(int32_t)gm_s16(R(4) + 2);
        R(0) = 0u - R(0);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        LFD(0, sp + 16);
        FS(2, F(0) - F(1));
        STFS(R(3) + RAIL_TARGET_POS_Y, 2);
        LFS(1, R(5) + 4);
        LFS(0, R(5));
        FS(1, F(2) - F(1));
        FS(2, F(3) - F(0));
        BL(0x800D93F8u, hle_fn_801611C0);
        R(0) = 8;
        gm_set_u16(R(31) + RAIL_ANGLE, R(3));
        gm_set_u32(R(31) + RAIL_ANGLE_CALC_TIMER, R(0));
    }
}
/* 0x800D9420: void dRail_c::calcSpeed() */
static void bc_rail_calcSpeed(GM_CTX) {
    I2_FN(0x800D9420u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_0_CC20);
    NV_R(31, R(3));
    R(0) = (uint32_t)(int32_t)gm_s16(R(3) + RAIL_IDX_CURR);
    R(4) = gm_u32(R(3) + RAIL_NODES);
    R(0) = R(0) << 4;
    R(5) = gm_u32(R(3) + RAIL_SPEED_F);
    R(4) = R(4) + R(0);
    LFS(2, R(4) + 8);
    LFS(1, R(4) + 4);
    cr_fcmp(ctx, 0, F(0), F(2));
    LFS(0, R(5));
    if (!CR_BIT(ctx, 2)) {
        if (!F_LT(F(0), F(1))) {
            if (CR_BIT(ctx, 1) && (FS(0, F(0) - F(2)), F_LT(F(0), F(1)))) {
                FMR(0, 1);
            }
        } else {
            FS(0, F(0) + F(2));
            if (F_GT(F(0), F(1))) {
                FMR(0, 1);
            }
        }
    } else {
        FMR(0, 1);
    }
    STFS(R(5), 0);
    if (CMPS(R(4) = gm_u32(R(3) + RAIL_ANGLE_CALC_TIMER), 0) <= 0) {
        R(0) = 8;
        gm_set_u32(R(3) + RAIL_ANGLE_CALC_TIMER, R(0));
        R(4) = gm_u32(R(3) + RAIL_POS);
        LFS(3, R(3) + RAIL_TARGET_POS_Y);
        LFS(1, R(4) + 4);
        LFS(2, R(3) + RAIL_TARGET_POS);
        LFS(0, R(4));
        FS(1, F(3) - F(1));
        FS(2, F(2) - F(0));
        BL(0x800D94DCu, hle_fn_801611C0);
        gm_set_u16(R(31) + RAIL_ANGLE, R(3));
    } else {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + RAIL_ANGLE_CALC_TIMER, R(0));
    }
    R(0) = (uint32_t)(int32_t)gm_s16(R(31) + RAIL_ANGLE);
    R(3) = sp + 10;
    gm_set_u16(sp + 10, R(0));
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625_CC30);
    FS(1, F(0) * F(1));
    BL(0x800D94FCu, hle_CosFIdx__Q24nw4r4mathFf);
    R(4) = gm_u32(R(31) + RAIL_SPEED_F);
    R(5) = sp + 8;
    R(3) = gm_u32(R(31) + RAIL_SPEED);
    LFS(0, R(4));
    FS(0, F(0) * F(1));
    STFS(R(3), 0);
    R(0) = (uint32_t)(int32_t)gm_s16(R(31) + RAIL_ANGLE);
    gm_set_u16(sp + 8, R(0));
    psq_l(ctx, base, 1, R(5), 1, 3);
    LFS(0, F_0_00390625_CC30);
    FS(1, F(0) * F(1));
    BL(0x800D952Cu, hle_SinFIdx__Q24nw4r4mathFf);
    R(4) = gm_u32(R(31) + RAIL_SPEED_F);
    R(3) = gm_u32(R(31) + RAIL_SPEED);
    LFS(2, R(4));
    LFS(0, F_0_CC20);
    FS(1, F(2) * F(1));
    STFS(R(3) + 4, 1);
    R(3) = gm_u32(R(31) + RAIL_SPEED);
    STFS(R(3) + 8, 0);
}
/* 0x800D9560: bool dRail_c::execute() */
static void bc_rail_execute(GM_CTX) {
    I2_FN(0x800D9560u);
    R(4) = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + RAIL_NODES);
    gm_set_u16(R(3) + RAIL_NODE_FLAGS, R(4));
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u16(R(3) + RAIL_FLAGS);
        if (CMPS(R(0) = R(5) & 0x8u, 0) == 0) {
            if (CMPS(R(4) = gm_u16(R(3) + RAIL_DELAY_TIMER), 0) == 0) {
                R(0) = R(5) & 0xFFFBu;
                CR0(ctx, R(0));
                R(5) = gm_u32(R(3) + RAIL_SPEED);
                R(4) = gm_u32(R(3) + RAIL_POS);
                NV_R(30, 0);
                gm_set_u16(R(3) + RAIL_FLAGS, R(0));
                LFS(1, R(4));
                LFS(0, R(5));
                FS(0, F(1) + F(0));
                STFS(R(4), 0);
                LFS(1, R(4) + 4);
                LFS(0, R(5) + 4);
                FS(0, F(1) + F(0));
                STFS(R(4) + 4, 0);
                LFS(1, R(4) + 8);
                LFS(0, R(5) + 8);
                FS(0, F(1) + F(0));
                STFS(R(4) + 8, 0);
                BL(0x800D960Cu, hle_fn_800D96D0);   /* dRail_c::checkArrive */
                if (CMPS(R(3), 0) != 0) {
                    R(4) = (uint32_t)(int32_t)gm_s16(R(31) + RAIL_IDX_NEXT);
                    R(3) = gm_u32(R(31) + RAIL_NODES);
                    R(0) = R(4) << 4;
                    R(3) = R(3) + R(0);
                    R(0) = gm_u16(R(3) + 14);
                    gm_set_u16(R(31) + RAIL_NODE_FLAGS, R(0));
                    if (CMPS(R(0) = R(0) & 0x1u, 0) == 0) {
                        gm_set_u16(R(31) + RAIL_IDX_CURR, R(4));
                        R(3) = R(31);
                        BL(0x800D9650u, hle_fn_800D9290);   /* dRail_c::calcNextPoint */
                        if (CMPS(R(3), 0) == 0) {
                            R(3) = R(31);
                            BL(0x800D9670u, hle_fn_800D9370);   /* dRail_c::calcTargetPos */
                            R(0) = (uint32_t)(int32_t)gm_s16(R(31) + RAIL_IDX_CURR);
                            R(4) = gm_u32(R(31) + RAIL_NODES);
                            R(3) = R(0) << 4;
                            R(0) = gm_u16(R(31) + RAIL_FLAGS);
                            R(3) = R(4) + R(3);
                            R(3) = gm_u16(R(3) + 12);
                            R(0) = R(0) | 0x4u;
                            gm_set_u16(R(31) + RAIL_DELAY_TIMER, R(3));
                            gm_set_u16(R(31) + RAIL_FLAGS, R(0));
                        } else {
                            R(0) = gm_u16(R(31) + RAIL_FLAGS);
                            R(0) = R(0) | 0xCu;
                            gm_set_u16(R(31) + RAIL_FLAGS, R(0));
                        }
                    } else {
                        R(0) = gm_u16(R(31) + RAIL_FLAGS);
                        R(0) = R(0) | 0xCu;
                        gm_set_u16(R(31) + RAIL_FLAGS, R(0));
                    }
                    NV_R(30, 1);
                }
                R(12) = gm_u32(R(31) + RAIL_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 12);
                VCALL(12, 0x800D96ACu);
                R(3) = R(30);
            } else {
                R(0) = R(4) - 1;
                gm_set_u16(R(3) + RAIL_DELAY_TIMER, R(0));
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}
/* 0x800D96D0: bool dRail_c::checkArrive() */
static void bc_rail_checkArrive(GM_CTX) {
    R(4) = gm_u32(R(3) + RAIL_POS);
    LFS(3, R(3) + RAIL_TARGET_POS);
    LFS(0, R(4));
    LFS(2, R(3) + RAIL_TARGET_POS_Y);
    LFS(1, R(4) + 4);
    FS(3, F(3) - F(0));
    R(5) = gm_u32(R(3) + RAIL_SPEED_F);
    FS(2, F(2) - F(1));
    LFS(0, R(5));
    FS(1, F(3) * F(3));
    FS(3, F(0) * F(0));
    FS(0, F(2) * F(2));
    FS(0, F(1) + F(0));
    cr_fcmp(ctx, 0, F(0), F(3));
    R(3) = ctx->cr;
    R(3) = R(3) >> 31;
}
/* 0x800D9720: dRail_c::~dRail_c() */
static void bc_rail_dt(GM_CTX) {
    I2_FN(0x800D9720u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0 || CMPS(R(4), 0) <= 0) {
        R(3) = R(31);
    } else {
        BL(0x800D9748u, __dl__FPv_802B9280);
        R(3) = R(31);
    }
}
/* 0x801546C0: (by use): calls AllocateMemoryBlock, fn_80077060, fn_800D85D0, bc_89150 ... */
static void bc_546C0(GM_CTX) {
    I2_FN(0x801546C0u);
    R(3) = 0x00090BE4u;
    BL(0x801546DCu, hle_AllocateMemoryBlock);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
    } else {
        BL(0x801546ECu, hle_fn_80077060);
        R(3) = R(31) + 0x90000u;
        R(4) = VTBL_BG_GM;
        gm_set_u32(R(31) + 96, R(4));
        R(3) = R(3) + 2732;
        BL(0x80154704u, fn_800D85D0);
        R(3) = R(31) + 0x90000u;
        R(3) = R(3) + 2752;
        BL(0x80154710u, hle_fn_80089150);
        R(3) = R(31) + 0x90000u;
        R(3) = R(3) + 2912;
        BL(0x8015471Cu, hle_fn_8007E180);
        R(3) = R(31) + 0x90000u;
        R(3) = R(3) + 2980;
        BL(0x80154728u, fn_800CD390);
        R(3) = R(31);
    }
}
/* 0x80154740: BG_GM::create() */
static void bc_bggm_create(GM_CTX) {
    I2_FN(0x80154740u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x8015475Cu, hle_fn_80076FD0);
    R(0) = gm_u8(D_8042A21C);
    R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(3) = gm_u32(D_80429FC0);
    if (CMPS(R(0), 0) == 0 && CMPS(R(0) = gm_u32(R(3) + 20), 2) != 0) {
        R(3) = gm_u32(BGDATCLASS);
        R(4) = gm_u8(R(4) + 4622);
        BL(0x80154788u, hle_fn_80081780);
    }
    R(3) = R(30);
    BL(0x80154790u, hle_fn_801548A0);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(30);
        R(4) = R(31) & 0xFFFFu;
        R(5) = 1;
        BL(0x801547A4u, hle_fn_80154A70);
        if (CMPS(R(31) = R(31) + 1, 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30) + 0x90000u;
    NV_R(31, 0);
    gm_set_u8(R(3) + 292, R(31));
    R(3) = R(30);
    BL(0x801547C4u, hle_fn_80077A00);
    R(3) = R(30);
    BL(0x801547CCu, hle_fn_80077B40);
    R(3) = R(30) + 0x90000u;
    R(3) = R(3) + 2980;
    BL(0x801547D8u, fn_800CD470);
    R(3) = R(30) + 0x90000u;
    R(3) = R(3) + 2980;
    BL(0x801547E4u, fn_800CD520);
    LFS(1, F_0_DAF0);
    R(5) = sp + 8;
    LFS(0, F_NEG_3700);
    R(3) = 125;
    STFS(sp + 8, 1);
    R(4) = 511;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80154810u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    LFS(0, F_NEG_3600);
    R(5) = sp + 8;
    STFS(sp + 16, 0);
    R(3) = 125;
    R(4) = 767;
    R(6) = 0;
    R(7) = 0;
    BL(0x80154830u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(3) = R(30) + 0x90000u;
    R(3) = R(3) + 2732;
    BL(0x8015483Cu, fn_800D8640);
    R(3) = R(30) + 0x90000u;
    R(3) = R(3) + 2752;
    BL(0x80154848u, hle_fn_800892F0);
    R(3) = R(30) + 0x90000u;
    R(3) = R(3) + 2912;
    BL(0x80154854u, hle_fn_8007E2C0);
    R(3) = R(30) + 0x90000u;
    R(3) = R(3) + 2912;
    BL(0x80154860u, hle_fn_8007E3D0);
    R(4) = R(30) + 0x90000u;
    LFS(0, F_0_DAF0);
    R(0) = 1;
    gm_set_u32(R(4) + 3028, R(0));
    R(3) = 1;
    STFS(R(4) + 3036, 0);
    gm_set_u16(R(4) + 2504, R(31));
    gm_set_u16(R(4) + 3040, R(31));
    gm_set_u8(R(4) + 2508, R(31));
}
/* 0x801548A0: (by use) on a BG_GM: calls fn_8008E530, fn_8008E560, fn_8008E590, fn_80078EB0 ...; reads
   DSCSTAGE_C_M_INSTANCE, DCD_C_M_INSTANCE, DBGPARAMETER_C_MS_INSTANCE_P ... */
static void bc_548A0(GM_CTX) {
    I2_FN(0x801548A0u);
    NV_R(31, R(3));
    R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(3) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = gm_u8(R(4) + 4622);
    NV_R(29, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    R(0) = R(0) * 944;
    NV_R(30, R(3) + R(0));
    if (CMPS(R(0) = gm_u32(R(30) + 44), 0) == 0) {
        NV_R(30, 0);
    }
    NV_R(28, gm_u8(R(4) + 4623));
    R(3) = R(30);
    LFS(31, GLOBALSCREENWIDTH);
    LFS(30, GLOBALSCREENHEIGHT);
    R(4) = R(28);
    BL(0x80154914u, hle_fn_8008E530);
    R(5) = R(31) + 0x90000u;
    R(4) = R(28);
    gm_set_u8(R(5) + 254, R(3));
    R(3) = R(30);
    BL(0x80154928u, hle_fn_8008E560);
    R(5) = R(31) + 0x90000u;
    R(4) = R(28);
    gm_set_u8(R(5) + 255, R(3));
    R(3) = R(30);
    BL(0x8015493Cu, hle_fn_8008E590);
    R(4) = R(31) + 0x90000u;
    gm_set_u8(R(4) + 256, R(3));
    R(3) = R(31);
    BL(0x8015494Cu, hle_fn_80078EB0);
    R(4) = R(31) + 0x90000u;
    R(3) = R(31);
    STFS(R(4) + 152, 1);
    BL(0x8015495Cu, hle_fn_80078EB0);
    LFS(2, F_1_DAFC);
    R(5) = R(31) + 0x90000u;
    LFS(0, F_0_5_DB00);
    R(3) = R(30);
    FS(1, F(2) / F(1));
    R(4) = R(28);
    STFS(R(5) + 12, 1);
    FS(1, F(2) / F(1));
    FS(1, F(31) * F(1));
    STFS(R(29) + 64, 1);
    FS(1, F(0) * F(1));
    LFS(3, R(5) + 12);
    FS(2, F(2) / F(3));
    FS(2, F(30) * F(2));
    STFS(R(29) + 68, 2);
    FS(0, F(0) * F(2));
    LFS(2, R(29) + 56);
    FS(1, F(2) + F(1));
    STFS(R(29) + 72, 1);
    LFS(1, R(29) + 60);
    FS(0, F(1) - F(0));
    STFS(R(29) + 76, 0);
    BL(0x801549B8u, hle_fn_8008E4D0);
    R(0) = R(3);
    R(3) = R(30);
    R(4) = R(0) & 0xFFu;
    BL(0x801549C8u, hle_fn_8008E500);
    R(5) = R(31) + 0x90000u;
    R(4) = R(28);
    gm_set_u8(R(5) + 257, R(3));
    R(3) = R(30);
    BL(0x801549DCu, hle_fn_8008E4D0);
    R(0) = R(3);
    R(3) = R(30);
    R(4) = R(0) & 0xFFu;
    BL(0x801549ECu, hle_fn_8008E710);
    R(5) = R(31) + 0x90000u;
    R(4) = R(28);
    gm_set_u8(R(5) + 258, R(3));
    R(3) = R(30);
    BL(0x80154A00u, hle_fn_8008E4D0);
    R(0) = R(3);
    R(3) = R(30);
    R(4) = R(0) & 0xFFu;
    BL(0x80154A10u, hle_fn_8008E710);
    R(4) = R(31) + 0x90000u;
    LFS(1, F_NEG_999999_9);
    gm_set_u8(R(4) + 259, R(3));
    LFS(0, F_0_DAF0);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    STFS(R(3) + 88, 1);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    STFS(R(3) + 92, 1);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    STFS(R(3) + 120, 0);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    STFS(R(3) + 124, 0);
}
/* 0x80154A70: (by use) on a BG_GM: calls fn_8008E410, fn_800789A0, fn_80078B40, fn_80077B00 ...; reads
   DSCSTAGE_C_M_INSTANCE, DCD_C_M_INSTANCE, GLOBALSCREENWIDTH ... */
static void bc_54A70(GM_CTX) {
    I2_FN(0x80154A70u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(DSCSTAGE_C_M_INSTANCE);
    R(3) = gm_u32(DCD_C_M_INSTANCE);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = R(0) * 944;
    R(3) = R(3) + R(0);
    if (CMPS(R(0) = gm_u32(R(3) + 44), 0) == 0) {
        R(3) = 0;
    }
    R(4) = gm_u8(R(4) + 4623);
    R(5) = sp + 8;
    BL(0x80154AC8u, hle_fn_8008E410);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + 0x90000u;
        LFS(0, sp + 8);
        STFS(R(3) - 412, 0);
        LFS(1, sp + 8);
        LFS(0, sp + 16);
        FS(0, F(1) + F(0));
        STFS(R(3) - 408, 0);
        LFS(0, sp + 12);
        STFS(R(3) - 404, 0);
        LFS(1, sp + 12);
        LFS(0, sp + 20);
        FS(0, F(1) - F(0));
        STFS(R(3) - 400, 0);
    }
    R(3) = R(31);
    BL(0x80154B0Cu, hle_fn_800789A0);
    FMR(31, 1);
    R(3) = R(31);
    BL(0x80154B18u, hle_fn_80078B40);
    R(4) = R(31) + 0x90000u;
    FS(0, F(1) - F(31));
    LFS(2, R(4) - 400);
    R(3) = R(31);
    LFS(3, R(4) - 404);
    LFS(4, R(4) - 412);
    LFS(5, R(4) - 408);
    FS(1, F(3) - F(2));
    STFS(R(4) - 352, 0);
    STFS(R(4) - 348, 1);
    STFS(R(4) + 48, 4);
    STFS(R(4) + 52, 5);
    STFS(R(4) + 56, 3);
    STFS(R(4) + 60, 2);
    STFS(R(4) + 64, 4);
    STFS(R(4) + 68, 5);
    STFS(R(4) + 72, 3);
    STFS(R(4) + 76, 2);
    STFS(R(4) + 80, 4);
    STFS(R(4) + 84, 5);
    STFS(R(4) + 88, 3);
    STFS(R(4) + 92, 2);
    LFS(30, GLOBALSCREENWIDTH);
    BL(0x80154B78u, hle_fn_800789A0);
    FMR(31, 1);
    R(3) = R(31);
    BL(0x80154B84u, hle_fn_80078B40);
    R(3) = R(31) + 0x90000u;
    FS(0, F(1) - F(31));
    LFS(1, R(3) - 400);
    LFS(2, R(3) - 404);
    FS(4, F(0) / F(30));
    LFS(3, GLOBALSCREENHEIGHT);
    FS(0, F(2) - F(1));
    FS(0, F(0) / F(3));
    if (!F_LT(F(4), F(0))) {
        FMR(4, 0);
    }
    LFS(0, F_2_DB08);
    if (F_GT(F(4), F(0))) {
        FMR(4, 0);
    }
    LFD(0, D_1);
    R(4) = R(31) + 0x90000u;
    R(0) = gm_u8(R(4) + 258);
    F(1) = F(0) / F(4);
    LFS(0, F_1_DAFC);
    STFS(R(4) + 24, 0);
    FRSP(0, 1);
    STFS(R(4) + 40, 0);
    if (CMPU(R(0), 7) <= 0) {
        R(0) = R(0) << 2;
        R(3) = D_80327228;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {                        /* (the jump table) */
        case 0x80154C04u: {
            R(3) = 0;
            R(0) = 3;
            gm_set_u8(R(4) + 121, R(3));
            gm_set_u8(R(4) + 122, R(0));
            break;
        }
        case 0x80154C18u: {
            R(3) = 0;
            R(0) = 1;
            gm_set_u8(R(4) + 121, R(3));
            gm_set_u8(R(4) + 122, R(0));
            break;
        }
        case 0x80154C2Cu: {
            R(3) = 2;
            R(0) = 3;
            gm_set_u8(R(4) + 121, R(3));
            gm_set_u8(R(4) + 122, R(0));
            break;
        }
        case 0x80154C40u: {
            R(3) = 2;
            R(0) = 1;
            gm_set_u8(R(4) + 121, R(3));
            gm_set_u8(R(4) + 122, R(0));
            break;
        }
        case 0x80154C54u: {
            R(3) = 3;
            R(0) = 0;
            gm_set_u8(R(4) + 121, R(3));
            gm_set_u8(R(4) + 122, R(0));
            break;
        }
        case 0x80154C68u: {
            R(3) = 3;
            R(0) = 2;
            gm_set_u8(R(4) + 121, R(3));
            gm_set_u8(R(4) + 122, R(0));
            break;
        }
        case 0x80154C7Cu: {
            R(3) = 1;
            R(0) = 0;
            gm_set_u8(R(4) + 121, R(3));
            gm_set_u8(R(4) + 122, R(0));
            break;
        }
        case 0x80154C90u: {
            R(3) = 1;
            R(0) = 2;
            gm_set_u8(R(4) + 121, R(3));
            gm_set_u8(R(4) + 122, R(0));
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    R(3) = R(31) + 0x90000u;
    R(0) = 0;
    gm_set_u8(R(3) + 44, R(0));
    R(3) = R(31);
    BL(0x80154CB4u, hle_fn_80077B00);
    R(4) = R(31) + 0x90000u;
    LFS(0, F_NEG_8192);
    STFS(R(4) - 316, 0);
    R(3) = R(31);
    STFS(R(4) - 312, 0);
    BL(0x80154CCCu, hle_fn_8007BEF0);
    R(3) = R(31);
    BL(0x80154CD4u, hle_fn_80079B60);
}
/* 0x80154D00: BG_GM::doDelete() */
static void bc_bggm_doDelete(GM_CTX) {
    I2_FN(0x80154D00u);
    NV_R(31, R(3));
    R(3) = R(3) + 0x90000u;
    R(3) = R(3) + 2732;
    BL(0x80154D20u, fn_800D8780);
    R(3) = R(31);
    BL(0x80154D28u, hle_fn_80077D80);
    R(3) = R(31);
    BL(0x80154D30u, hle_fn_80077020);
    R(3) = 1;
}
/* 0x80154D50: BG_GM::draw() */
static void bc_bggm_draw(GM_CTX) {
    I2_FN(0x80154D50u);
    NV_R(28, R(3));
    R(3) = R(3) + 0x90000u;
    R(3) = R(3) + 2980;
    BL(0x80154D7Cu, fn_800CD600);
    R(3) = R(28) + 0x90000u;
    R(3) = R(3) + 2640;
    BL(0x80154D88u, hle_fn_800878D0);   /* bc_coinGlow_drawOpa */
    NV_R(30, R(28));
    NV_R(29, 0);
    NV_R(31, 1);
    for (;;) {
        R(3) = R(30) + 0x90000u;
        if (CMPS(R(4) = gm_u32(R(3) + 2624), 0) != 0) {
            gm_set_u8(R(4) + 54, R(31));
            R(3) = gm_u32(R(3) + 2624);
            R(12) = gm_u32(R(3));
            R(12) = gm_u32(R(12) + 20);
            VCALL(12, 0x80154DBCu);
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 3) >= 0) break;
        GM_LOOP();
    }
    BL(0x80154DD0u, isCaveMask__8dMaskMngFv_800CD2C0);
    if (CMPS(R(3), 0) != 0 && (R(3) = R(28) + 0x90000u, CMPS(R(3) = gm_u32(R(3) + 2636), 0) != 0)) {
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 20);
        VCALL(12, 0x80154DF8u);
    }
    R(3) = R(28) + 0x90000u;
    R(3) = R(3) + 2752;
    BL(0x80154E04u, hle_fn_80089B80);
    R(3) = R(28) + 0x90000u;
    R(3) = R(3) + 2980;
    BL(0x80154E10u, fn_800CD610);
    R(4) = R(28) + 0x90000u;
    R(0) = 0;
    gm_set_u32(R(4) + 3032, R(0));
    R(3) = 1;
    gm_set_u8(R(4) + 3042, R(0));
}
/* 0x80154E50: (by use): calls getPlayer, testFlag */
static void bc_54E50(GM_CTX) {
    I2_FN(0x80154E50u);
    const gptr sp = gm_frame_sp;
    FMR(31, 2);
    FMR(30, 1);
    NV_R(31, 1);
    NV_R(30, 0);
    NV_R(28, 0);
    for (;;) {
        R(3) = R(28);
        BL(0x80154E98u, hle_getPlayer__9daPyMng_cFi);
        NV_R(29, R(3));
        if (CMPS(R(3), 0) != 0
            && (R(4) = STATUS_53, BL(0x80154EACu, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) == 0)
            && (R(0) = gm_u8(R(29) + 5436), CMPS(R(0) = (uint32_t)(int8_t)R(0), 1) != 0)
            && CMPS(R(0), 3) != 0) {
            LFS(1, R(29) + 5424);
            LFS(2, R(29) + 5420);
            LFS(0, R(29) + 5428);
            STFS(sp + 8, 2);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            if (F_LT(F(1), F(30)) && F_GT(F(1), F(31))) {
                R(12) = gm_u32(R(29) + 96);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 108);
                VCALL(12, 0x80154F08u);
                R(0) = gm_u8(R(3));
                R(3) = (uint32_t)(int8_t)R(0);
                R(0) = R(3) + 1;
                SLW(0, 31, 0);
                NV_R(30, R(30) | R(0));
            }
        }
        if (CMPS(R(28) = R(28) + 1, 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30);
}
/* 0x80156820: (by use): calls fn_8005FC70, getPlayer */
static void bc_56820(GM_CTX) {
    I2_FN(0x80156820u);
    const gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(4));
    BL(0x80156840u, hle_fn_8005FC70);
    R(4) = 0x802F0000u;
    LWZU(7, 4, R(4) + 22808);
    R(0) = 4;
    R(3) = R(3) & 0xFFu;
    R(6) = gm_u32(R(4) + 4);
    R(8) = 1;
    R(5) = gm_u32(R(4) + 8);
    R(9) = 0;
    R(4) = gm_u32(R(4) + 12);
    gm_set_u32(sp + 8, R(7));
    gm_set_u32(sp + 12, R(6));
    gm_set_u32(sp + 16, R(5));
    gm_set_u32(sp + 20, R(4));
    ctx->ctr = R(0);
    for (;;) {
        if (CMPS(R(0) = R(3) & R(8), 0) != 0) {
            if (CMPS(R(30), R(9)) == 0) {
                R(3) = sp + 8;
                R(3) = gm_u8(R(3) + R(8));
                BL(0x80156894u, hle_getPlayer__9daPyMng_cFi);
                NV_R(31, R(3));
                break;
            }
            R(9) = R(9) + 1;
        }
        R(8) = (R(8) << 1) & 0xFEu;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = R(31);
}
/* 0x801568D0: (by use): calls fn_8005FC70 */
static void bc_568D0(GM_CTX) {
    I2_FN(0x801568D0u);
    BL(0x801568E0u, hle_fn_8005FC70);
    R(0) = R(3) & 0x1u;
    R(4) = R(3) & 0xFFu;
    R(3) = 0;
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
    }
    if (CMPS(R(0) = R(4) & 0x2u, 0) != 0) {
        R(3) = R(3) + 1;
    }
    if (CMPS(R(0) = R(4) & 0x4u, 0) != 0) {
        R(3) = R(3) + 1;
    }
    if (CMPS(R(0) = R(4) & 0x8u, 0) != 0) {
        R(3) = R(3) + 1;
    }
}
/* 0x80156930: (by use): calls bc_568D0, bc_56820, fn_8005FD20, getEntryNum */
static void bc_56930(GM_CTX) {
    I2_FN(0x80156930u); R11_AT(64);
    const gptr sp = gm_frame_sp;
    NV_R(24, R(3));
    NV_R(25, R(4));
    NV_R(30, R(5));
    NV_R(31, R(6));
    BL(0x80156968u, hle_fn_801568D0);
    LFS(31, F_NEG_999999_9);
    NV_R(29, R(3));
    LFS(30, F_999999_9);
    NV_R(27, 0);
    NV_R(28, 0);
    NV_R(26, 0);
    for (;;) {
        R(3) = R(24);
        R(4) = R(26);
        BL(0x8015698Cu, hle_fn_80156820);
        if (CMPS(R(3), 0) != 0) {
            LFS(3, R(3) + 5420);
            LFS(0, R(25));
            LFS(2, R(3) + 5424);
            LFS(1, R(3) + 5428);
            STFS(sp + 8, 3);
            STFS(sp + 12, 2);
            STFS(sp + 16, 1);
            if (F_GE(F(3), F(0)) && (LFS(0, R(25) + 4), F_LE(F(3), F(0)))) {
                NV_R(28, R(28) + 1);
                if (F_GT(F(2), F(31))) {
                    FMR(31, 2);
                }
                LFS(0, sp + 12);
                if (F_LT(F(0), F(30))) {
                    FMR(30, 0);
                }
            }
        }
        if (CMPS(R(26) = R(26) + 1, 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = gm_u16(R(25) + 64);
    if (CMPS(R(0) = R(3) & 0x1000u, 0) == 0) {
        if (CMPS(R(0) = R(3) & 0x2000u, 0) == 0) {
            if (CMPS(R(0) = R(3) & 0x4000u, 0) == 0 || CMPS(R(28), R(29)) != 0) {
                STFS(R(30), 31);
                R(3) = R(27);
                STFS(R(31), 30);
            } else {
                BL(0x80156A54u, hle_fn_8005FD20);
                R(0) = R(3) ^ 0x1u;
                SRAWI(4, 0, 1);
                R(0) = R(0) & R(3);
                R(0) = R(4) - R(0);
                if (CMPS(R(0) = R(0) >> 31, 0) == 0) {
                    STFS(R(30), 31);
                    R(3) = R(27);
                    STFS(R(31), 30);
                } else {
                    NV_R(27, 1);
                    STFS(R(30), 31);
                    R(3) = R(27);
                    STFS(R(31), 30);
                }
            }
        } else if (CMPS(R(28), R(29)) != 0
                   || (BL(0x80156A28u, hle_getEntryNum__9daPyMng_cFv),
                       R(0) = R(3) - 1,
                       R(0) = cntlzw(R(0)),
                       CMPS(R(0) = R(0) >> 5, 0) == 0)) {
            STFS(R(30), 31);
            R(3) = R(27);
            STFS(R(31), 30);
        } else {
            NV_R(27, 1);
            STFS(R(30), 31);
            R(3) = R(27);
            STFS(R(31), 30);
        }
    } else if (CMPS(R(28), 0) == 0) {
        STFS(R(30), 31);
        R(3) = R(27);
        STFS(R(31), 30);
    } else {
        NV_R(27, 1);
        STFS(R(30), 31);
        R(3) = R(27);
        STFS(R(31), 30);
    }
}
/* 0x80156AB0: (by use): calls bc_568D0, bc_56820, fn_8005FD20 */
static void bc_56AB0(GM_CTX) {
    I2_FN(0x80156AB0u); R11_AT(64);
    const gptr sp = gm_frame_sp;
    NV_R(24, R(3));
    NV_R(25, R(4));
    NV_R(30, R(5));
    NV_R(31, R(6));
    BL(0x80156AE8u, hle_fn_801568D0);
    LFS(31, F_999999_9);
    NV_R(29, R(3));
    LFS(30, F_NEG_999999_9);
    NV_R(27, 0);
    NV_R(28, 0);
    NV_R(26, 0);
    for (;;) {
        R(3) = R(24);
        R(4) = R(26);
        BL(0x80156B0Cu, hle_fn_80156820);
        if (CMPS(R(3), 0) != 0) {
            LFS(2, R(3) + 5424);
            LFS(0, R(25) + 24);
            LFS(3, R(3) + 5420);
            LFS(1, R(3) + 5428);
            STFS(sp + 8, 3);
            STFS(sp + 12, 2);
            STFS(sp + 16, 1);
            if (F_LE(F(2), F(0)) && (LFS(0, R(25) + 28), F_GE(F(2), F(0)))) {
                NV_R(28, R(28) + 1);
                if (F_LT(F(3), F(31))) {
                    FMR(31, 3);
                }
                LFS(0, sp + 8);
                if (F_GT(F(0), F(30))) {
                    FMR(30, 0);
                }
            }
        }
        if (CMPS(R(26) = R(26) + 1, 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = gm_u16(R(25) + 64);
    if (CMPS(R(0) = R(3) & 0x1000u, 0) == 0) {
        if (CMPS(R(0) = R(3) & 0x2000u, 0) == 0) {
            if (CMPS(R(0) = R(3) & 0x4000u, 0) == 0 || CMPS(R(28), R(29)) != 0) {
                STFS(R(30), 31);
                R(3) = R(27);
                STFS(R(31), 30);
            } else {
                BL(0x80156BD4u, hle_fn_8005FD20);
                R(0) = R(3) ^ 0x1u;
                SRAWI(4, 0, 1);
                R(0) = R(0) & R(3);
                R(0) = R(4) - R(0);
                if (CMPS(R(0) = R(0) >> 31, 0) == 0) {
                    STFS(R(30), 31);
                    R(3) = R(27);
                    STFS(R(31), 30);
                } else {
                    NV_R(27, 1);
                    STFS(R(30), 31);
                    R(3) = R(27);
                    STFS(R(31), 30);
                }
            }
        } else if (CMPS(R(28), R(29)) != 0
                   || (BL(0x80156BA8u, hle_fn_8005FD20),
                       R(0) = R(3) - 1,
                       R(0) = cntlzw(R(0)),
                       CMPS(R(0) = R(0) >> 5, 0) == 0)) {
            STFS(R(30), 31);
            R(3) = R(27);
            STFS(R(31), 30);
        } else {
            NV_R(27, 1);
            STFS(R(30), 31);
            R(3) = R(27);
            STFS(R(31), 30);
        }
    } else if (CMPS(R(28), 0) == 0) {
        STFS(R(30), 31);
        R(3) = R(27);
        STFS(R(31), 30);
    } else {
        NV_R(27, 1);
        STFS(R(30), 31);
        R(3) = R(27);
        STFS(R(31), 30);
    }
}
/* 0x80156C30: (by use): calls bc_568D0, bc_56820, fn_8005FD20 */
static void bc_56C30(GM_CTX) {
    I2_FN(0x80156C30u); R11_AT(48);
    const gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    NV_R(27, R(4));
    BL(0x80156C50u, hle_fn_801568D0);
    NV_R(31, R(3));
    NV_R(29, 0);
    NV_R(30, 0);
    NV_R(28, 0);
    for (;;) {
        R(3) = R(26);
        R(4) = R(28);
        BL(0x80156C6Cu, hle_fn_80156820);
        if (CMPS(R(3), 0) != 0) {
            LFS(3, R(3) + 5420);
            LFS(0, R(27));
            LFS(2, R(3) + 5424);
            LFS(1, R(3) + 5428);
            STFS(sp + 8, 3);
            STFS(sp + 12, 2);
            STFS(sp + 16, 1);
            if (F_GE(F(3), F(0))
                && (LFS(0, R(27) + 4), F_LE(F(3), F(0)))
                && (LFS(0, R(27) + 8), F_LE(F(2), F(0)))
                && (LFS(0, R(27) + 12), F_GE(F(2), F(0)))) {
                NV_R(30, R(30) + 1);
            }
        }
        if (CMPS(R(28) = R(28) + 1, 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(0) = gm_u8(R(27) + 16), 0) != 0) {
        if (CMPU(R(0), 1) != 0) {
            if (CMPS(R(30), 0) == 0) {
                R(3) = R(29);
            } else {
                BL(0x80156D30u, hle_fn_8005FD20);
                R(0) = R(3) ^ 0x1u;
                SRAWI(4, 0, 1);
                R(0) = R(0) & R(3);
                R(0) = R(4) - R(0);
                if (CMPS(R(0) = R(0) >> 31, 0) == 0) {
                    R(3) = R(29);
                } else {
                    NV_R(29, 1);
                    R(3) = R(29);
                }
            }
        } else if (CMPS(R(30), R(31)) != 0
                   || (BL(0x80156D0Cu, hle_fn_8005FD20),
                       R(0) = R(3) - 1,
                       R(0) = cntlzw(R(0)),
                       CMPS(R(0) = R(0) >> 5, 0) == 0)) {
            R(3) = R(29);
        } else {
            NV_R(29, 1);
            R(3) = R(29);
        }
    } else if (CMPS(R(30), 0) == 0) {
        R(3) = R(29);
    } else {
        NV_R(29, 1);
        R(3) = R(29);
    }
}
/* 0x80156D70: (by use): calls bc_568D0, bc_56820 */
static void bc_56D70(GM_CTX) {
    I2_FN(0x80156D70u); R11_AT(32);
    NV_R(27, R(3));
    BL(0x80156D8Cu, hle_fn_801568D0);
    NV_R(31, R(3));
    NV_R(29, 0);
    NV_R(30, 0);
    NV_R(28, 0);
    for (;;) {
        R(3) = R(27);
        R(4) = R(28);
        BL(0x80156DA8u, hle_fn_80156820);
        if (CMPS(R(3), 0) != 0 && CMPS(R(0) = gm_u8(R(3) + 5436), 4) == 0) {
            NV_R(30, R(30) + 1);
        }
        if (CMPS(R(28) = R(28) + 1, 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(30), R(31)) != 0) {
        R(3) = R(29);
    } else {
        NV_R(29, 1);
        R(3) = R(29);
    }
}
/* 0x80156E00: BG_GM::~BG_GM() */
static void bc_bggm_dt(GM_CTX) {
    I2_FN(0x80156E00u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
    } else {
        R(3) = R(3) + 0x90000u;
        R(4) = -1;
        R(3) = R(3) + 2980;
        BL(0x80156E34u, fn_800CD3E0);
        R(3) = R(30) + 0x90000u;
        R(4) = -1;
        R(3) = R(3) + 2912;
        BL(0x80156E44u, hle_fn_8007E1D0);
        R(3) = R(30) + 0x90000u;
        R(4) = -1;
        R(3) = R(3) + 2752;
        BL(0x80156E54u, hle_fn_80089210);
        R(3) = R(30) + 0x90000u;
        R(4) = -1;
        R(3) = R(3) + 2732;
        BL(0x80156E64u, fn_800D85F0);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80156E70u, hle_fn_800773E0);
        if (CMPS(R(31), 0) <= 0) {
            R(3) = R(30);
        } else {
            R(3) = R(30);
            BL(0x80156E80u, hle__Z17FreeFromGameHeap1Pv);
            R(3) = R(30);
        }
    }
}

/* ================================================================== the entry points (name, the memory it may change) */
GM_HLE_INT(fn_800437D0, A(0), 12, A(1), 4) { bc_cameraShakeRate(GM_PASS); }
GM_HLE_INT(fn_80043820, A(0), 980) { bc_43820(GM_PASS); }
GM_HLE_INT(fn_800439B0, NOTHING) { bc_shockPlayers(GM_PASS); }
GM_HLE_INT(fn_80043A30, NOTHING) { bc_43A30(GM_PASS); }
GM_HLE_INT(fn_80043CA0, A(0), 1101) { bc_riders_clear(GM_PASS); }
GM_HLE_INT(fn_80043CD0, NOTHING) { bc_43CD0(GM_PASS); }
GM_HLE_INT(fn_80043DA0, A(0), 1101) { bc_43DA0(GM_PASS); }
GM_HLE_INT(fn_80043E60, NOTHING) { bc_riders_shift(GM_PASS); }
GM_HLE_INT(fn_80043EB0, NOTHING) { bc_riders_remove(GM_PASS); }
GM_HLE_INT(fn_80043F10, A(0), 1094) { bc_43F10(GM_PASS); }
GM_HLE_INT(fn_800440C0, A(0), 1092) { bc_440C0(GM_PASS); }
GM_HLE_INT(fn_800441E0, A(1), 4) { bc_441E0(GM_PASS); }
GM_HLE_INT(fn_80044390, NOTHING) { bc_lift_dt(GM_PASS); }
GM_HLE_INT(__dt__18StandOnTopColliderFv, NOTHING) { bc_dt_44400(GM_PASS); }
GM_HLE_INT(fn_80044460, A(0), 1019) { bc_44460(GM_PASS); }
GM_HLE_INT(fn_80044550, A(0), 936) { bc_44550(GM_PASS); }
GM_HLE_INT(fn_80044760, A(0), 1106) { bc_lift_create(GM_PASS); }
GM_HLE_INT(fn_800447C0, NOTHING) { bc_lift_draw(GM_PASS); }
GM_HLE_INT(fn_80044850, NOTHING) { bc_lift_doDelete(GM_PASS); }
GM_HLE_INT(fn_800448A0, NOTHING) { bc_lift_dt2(GM_PASS); }
GM_HLE_INT(fn_80044920, D_80429C78, 4) { bc_lift_sinit(GM_PASS); }
GM_HLE_INT(__ct__5dBc_cFv, A(0), BC_SIZE) { bc_ct(GM_PASS); }
GM_HLE_INT(__dt__5dBc_cFv, A(0), BC_SIZE) { bc_dt_6CFA0(GM_PASS); }
GM_HLE_INT(init__5dBc_cFv, A(0), BC_SIZE) { bc_init(GM_PASS); }
GM_HLE_INT(clear2__14collisionMgr_cFv, A(0), BC_SIZE) { bc_clear2(GM_PASS); }
GM_HLE_INT(set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c, A(0), BC_SIZE) { bc_set(GM_PASS); }
GM_HLE_INT(fn_8006D120, A(0), 4) { bc_addClamp8(GM_PASS); }
GM_HLE_INT(fn_8006D160, NOTHING) { bc_unitIsSolidBit(GM_PASS); }
GM_HLE_INT(fn_8006D170, A(0), BC_SIZE) { bc_6D170(GM_PASS); }
GM_HLE_INT(fn_8006D3B0, A(0), BC_SIZE) { bc_checkCoinUnit(GM_PASS); }
GM_HLE_INT(Clear3__14collisionMgr_cFv, A(0), BC_SIZE) { bc_Clear3(GM_PASS); }
GM_HLE_INT(fn_8006D460, A(0), BC_SIZE) { bc_6D460(GM_PASS); }
GM_HLE_INT(fn_8006D6D0, A(0), BC_SIZE) { bc_hitUnit(GM_PASS); }
GM_HLE_INT(fn_8006D770, NOTHING) { bc_6D770(GM_PASS); }
GM_HLE_INT(fn_8006D8A0, A(0), BC_SIZE) { bc_6D8A0(GM_PASS); }
GM_HLE_INT(fn_8006D9B0, A(0), BC_SIZE) { bc_6D9B0(GM_PASS); }
GM_HLE_INT(checkFoot__5dBc_cFv, A(0), BC_SIZE) { bc_checkFoot(GM_PASS); }
GM_HLE_INT(fn_8006DD50, A(0), BC_SIZE, D_80429DA8, 6) { bc_6DD50(GM_PASS); }
GM_HLE_INT(fn_8006DE10, A(0), BC_SIZE, D_80429DA8, 6) { bc_6DE10(GM_PASS); }
GM_HLE_INT(fn_8006DFC0, A(0), BC_SIZE) { bc_6DFC0(GM_PASS); }
GM_HLE_INT(fn_8006E490, A(0), BC_SIZE) { bc_6E490(GM_PASS); }
GM_HLE_INT(fn_8006E620, A(0), BC_SIZE, A(1), 4, A(2), 4) { bc_6E620(GM_PASS); }
GM_HLE_INT(fn_8006E720, A(0), BC_SIZE) { bc_6E720(GM_PASS); }
GM_HLE_INT(fn_8006EDB0, A(0), BC_SIZE) { bc_slopeDownFlag(GM_PASS); }
GM_HLE_INT(fn_8006EE90, NOTHING) { bc_empty_6EE90(GM_PASS); }
GM_HLE_INT(fn_8006EEA0, A(0), BC_SIZE) { bc_slideDown(GM_PASS); }
GM_HLE_INT(fn_8006EEE0, A(0), BC_SIZE) { bc_beltRight(GM_PASS); }
GM_HLE_INT(fn_8006EF10, A(0), BC_SIZE) { bc_beltLeft(GM_PASS); }
GM_HLE_INT(checkHead__5dBc_cFUl, A(0), BC_SIZE, D_80429DA8, 6) { bc_checkHead(GM_PASS); }
GM_HLE_INT(fn_8006F0E0, A(0), BC_SIZE, D_80429DA8, 6) { bc_6F0E0(GM_PASS); }
GM_HLE_INT(fn_8006F1D0, A(0), BC_SIZE, D_80429DA8, 6) { bc_6F1D0(GM_PASS); }
GM_HLE_INT(fn_8006F3E0, A(0), BC_SIZE) { bc_6F3E0(GM_PASS); }
GM_HLE_INT(fn_8006F600, A(0), BC_SIZE) { bc_6F600(GM_PASS); }
GM_HLE_INT(fn_8006F750, A(0), BC_SIZE) { bc_6F750(GM_PASS); }
GM_HLE_INT(fn_8006F7E0, A(0), BC_SIZE) { bc_6F7E0(GM_PASS); }
GM_HLE_INT(checkWall__5dBc_cFPf, A(0), BC_SIZE) { bc_checkWall_6FA40(GM_PASS); }
GM_HLE_INT(fn_8006FAA0, A(0), BC_SIZE) { bc_6FAA0(GM_PASS); }
GM_HLE_INT(fn_8006FBF0, A(0), BC_SIZE) { bc_6FBF0(GM_PASS); }
GM_HLE_INT(fn_8006FCF0, A(0), BC_SIZE) { bc_6FCF0(GM_PASS); }
GM_HLE_INT(fn_8006FEA0, A(0), BC_SIZE) { bc_6FEA0(GM_PASS); }
GM_HLE_INT(fn_80070130, A(0), BC_SIZE) { bc_70130(GM_PASS); }
GM_HLE_INT(fn_800704D0, A(0), BC_SIZE, D_80429DA8, 6) { bc_isNewUnitPos(GM_PASS); }
GM_HLE_INT(fn_80070530, A(0), BC_SIZE) { bc_getActingPlrNo(GM_PASS); }
GM_HLE_INT(fn_800705B0, A(0), BC_SIZE) { bc_getActingActor(GM_PASS); }
GM_HLE_INT(fn_80070600, A(0), BC_SIZE) { bc_setFootAttr(GM_PASS); }
GM_HLE_INT(fn_80070630, A(0), BC_SIZE) { bc_updateFootAttr7(GM_PASS); }
GM_HLE_INT(fn_80070650, A(0), BC_SIZE) { bc_updateFootAttr(GM_PASS); }
GM_HLE_INT(fn_800706A0, A(0), BC_SIZE) { bc_updateHeadAttr(GM_PASS); }
GM_HLE_INT(fn_800706E0, A(0), BC_SIZE) { bc_updateWallAttr(GM_PASS); }
GM_HLE_INT(getFootAttr__5dBc_cFv, A(0), BC_SIZE) { bc_getFootAttr(GM_PASS); }
GM_HLE_INT(getHeadAttr__5dBc_cFv, A(0), BC_SIZE) { bc_getHeadAttr(GM_PASS); }
GM_HLE_INT(getWallAttr__5dBc_cFi, A(0), BC_SIZE) { bc_getWallAttr(GM_PASS); }
GM_HLE_INT(getSakaType__5dBc_cFv, A(0), BC_SIZE) { bc_getSakaType(GM_PASS); }
GM_HLE_INT(getSakaDir__5dBc_cFv, A(0), BC_SIZE) { bc_getSakaDir(GM_PASS); }
GM_HLE_INT(getSakaUpDown__5dBc_cFUc, A(0), BC_SIZE) { bc_getSakaUpDown(GM_PASS); }
GM_HLE_INT(fn_80070870, A(0), BC_SIZE) { bc_getSakaUpDownKind(GM_PASS); }
GM_HLE_INT(getSakaAngle__5dBc_cFUc, A(0), BC_SIZE) { bc_getSakaAngle(GM_PASS); }
GM_HLE_INT(getSakaAngleBySpeed__5dBc_cFf, A(0), BC_SIZE) { bc_getSakaAngleBySpeed(GM_PASS); }
GM_HLE_INT(getSakaMoveAngle__5dBc_cFUc, A(0), BC_SIZE) { bc_getSakaMoveAngle(GM_PASS); }
GM_HLE_INT(fn_80070960, A(0), BC_SIZE) { bc_getHeadSakaAngle(GM_PASS); }
GM_HLE_INT(getHeadSakaMoveAngle__5dBc_cFUc, A(0), BC_SIZE) { bc_getHeadSakaMoveAngle(GM_PASS); }
GM_HLE_INT(checkBg__5dBc_cFffUcUcUl, NOTHING) { bc_checkBg(GM_PASS); }
GM_HLE_INT(fn_80070A40, NOTHING) { bc_70A40(GM_PASS); }
GM_HLE_INT(fn_80070B10, NOTHING) { bc_isWaterUnit(GM_PASS); }
GM_HLE_INT(checkRide__5dBc_cFv, A(0), BC_SIZE) { bc_checkRide(GM_PASS); }
GM_HLE_INT(isFoot__5dBc_cFv, A(0), BC_SIZE) { bc_isFoot(GM_PASS); }
GM_HLE_INT(fn_80070CD0, A(0), BC_SIZE) { bc_70CD0(GM_PASS); }
GM_HLE_INT(fn_80070E70, A(0), BC_SIZE) { bc_checkFootHeadPlr(GM_PASS); }
GM_HLE_INT(fn_80070EF0, A(0), BC_SIZE, A(1), 176) { bc_70EF0(GM_PASS); }
GM_HLE_INT(fn_80071060, A(0), BC_SIZE) { bc_71060(GM_PASS); }
GM_HLE_INT(checkBgPlr__5dBc_cFP8dActor_c, A(0), BC_SIZE) { bc_selftest(GM_PASS); bc_checkBgPlr(GM_PASS); }
GM_HLE_INT(fn_800713B0, A(0), BC_SIZE) { bc_713B0(GM_PASS); }
GM_HLE_INT(checkDokanDown__5dBc_cFP7mVec3_cPi, A(0), BC_SIZE, A(1), 12) { bc_checkDokanDown(GM_PASS); }
GM_HLE_INT(checkDokanUp__5dBc_cFP7mVec3_cPi, A(0), BC_SIZE, A(1), 12) { bc_checkDokanUp(GM_PASS); }
GM_HLE_INT(checkDokanLR__5dBc_cFP7mVec3_cUcPiff, A(0), BC_SIZE, A(1), 12) { bc_checkDokanLR(GM_PASS); }
GM_HLE_INT(checkVineCollision__5dBc_cFP12sBcPointData, A(0), BC_SIZE) { bc_checkVineCollision(GM_PASS); }
GM_HLE_INT(checkPoleCollision__5dBc_cFP12sBcPointData, A(0), BC_SIZE) { bc_checkPoleCollision(GM_PASS); }
GM_HLE_INT(fn_800722C0, A(0), BC_SIZE, A(1), 24) { bc_722C0(GM_PASS); }
GM_HLE_INT(checkWallPlayer__5dBc_cFPC7mVec3_cPC7mVec3_cPf, A(0), BC_SIZE, A(3), 4) { bc_checkWallPlayer(GM_PASS); }
GM_HLE_INT(fn_80072790, A(0), BC_SIZE, A(1), 24) { bc_72790(GM_PASS); }
GM_HLE_INT(checkRoofPlayer__5dBc_cFPC7mVec3_cPf, A(0), BC_SIZE, A(2), 4) { bc_checkRoofPlayer(GM_PASS); }
GM_HLE_INT(checkFootEnm__5dBc_cFv, A(0), BC_SIZE) { bc_checkFootEnm(GM_PASS); }
GM_HLE_INT(checkWallEnm__5dBc_cFPf, A(0), BC_SIZE) { bc_checkWallEnm(GM_PASS); }
GM_HLE_INT(fn_80072D00, D_80355F08, 36) { bc_72D00(GM_PASS); }
GM_HLE_INT(fn_80072DB0, A(0), BC_SIZE, A(1), 12) { bc_72DB0(GM_PASS); }
GM_HLE_INT(fn_80072F10, A(0), BC_SIZE, A(1), 12) { bc_72F10(GM_PASS); }
GM_HLE_INT(fn_80073070, A(0), BC_SIZE, A(1), 12) { bc_73070(GM_PASS); }
GM_HLE_INT(setRideOnObjBg__5dBc_cFP9dBg_ctr_cRC7mVec3_c, A(0), BC_SIZE) { bc_setRideOnObjBg(GM_PASS); }
GM_HLE_INT(fn_80073210, A(0), BC_SIZE) { bc_checkFootObj(GM_PASS); }
GM_HLE_INT(fn_80073290, A(0), BC_SIZE, A(2), 12, A(3), 12) { bc_73290(GM_PASS); }
GM_HLE_INT(fn_80073670, A(0), BC_SIZE) { bc_73670(GM_PASS); }
GM_HLE_INT(fn_80073AC0, A(0), BC_SIZE) { bc_setCtrOffset(GM_PASS); }
GM_HLE_INT(fn_80073B40, A(0), BC_SIZE) { bc_checkHeadObj(GM_PASS); }
GM_HLE_INT(fn_80073BC0, A(0), BC_SIZE, A(3), 12) { bc_73BC0(GM_PASS); }
GM_HLE_INT(fn_80073FC0, A(0), BC_SIZE) { bc_73FC0(GM_PASS); }
GM_HLE_INT(fn_800743D0, A(0), BC_SIZE) { bc_checkWallObj(GM_PASS); }
GM_HLE_INT(fn_80074470, A(0), BC_SIZE, A(4), 12) { bc_74470(GM_PASS); }
GM_HLE_INT(fn_80074AF0, A(0), BC_SIZE) { bc_74AF0(GM_PASS); }
GM_HLE_INT(fn_80074FF0, A(0), BC_SIZE, A(1), 220) { bc_hitCtrUnit(GM_PASS); }
GM_HLE_INT(clearBgcSaveAll__5dBc_cFv, A(0), BC_SIZE) { bc_clearBgcSaveAll(GM_PASS); }
GM_HLE_INT(checkLink__5dBc_cFv, A(0), BC_SIZE) { bc_checkLink(GM_PASS); }
GM_HLE_INT(fn_800751C0, A(0), BC_SIZE) { bc_setLinkW(GM_PASS); }
GM_HLE_INT(fn_80075230, A(0), BC_SIZE) { bc_getLinkW(GM_PASS); }
GM_HLE_INT(checkWater__5dBc_cFffUcPf, A(1), 4, D_80429DAC, 16) { bc_checkWater(GM_PASS); }
GM_HLE_INT(fn_80075560, A(1), 4, D_80429DAC, 16) { bc_75560(GM_PASS); }
GM_HLE_INT(getAirWaterHitPos__5dBc_cFP7mVec2_c, A(0), 8) { bc_getAirWaterHitPos(GM_PASS); }
GM_HLE_INT(getAirWaterHitAngle__5dBc_cFPs, A(0), 4) { bc_getAirWaterHitAngle(GM_PASS); }
GM_HLE_INT(checkGround__5dBc_cFPC7mVec3_cPfUcUcSc, NOTHING) { bc_checkGround_757B0(GM_PASS); }
GM_HLE_INT(checkGround__5dBc_cFPC7mVec3_cPfPiUcUcSc, NOTHING) { bc_checkGround_757E0(GM_PASS); }
GM_HLE_INT(checkGroundHalf__5dBc_cFPC7mVec3_cPfUcUc, NOTHING) { bc_checkGroundHalf(GM_PASS); }
GM_HLE_INT(checkGroundAngle__5dBc_cFPC7mVec3_cPfPsUcUcScPii, A(1), 4, A(2), 4, A(6), 4) { bc_checkGroundAngle(GM_PASS); }
GM_HLE_INT(checkTenjou__5dBc_cFPC7mVec3_cPfUcUc, A(1), 4) { bc_checkTenjou(GM_PASS); }
GM_HLE_INT(checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c, A(2), 4, A(5), 4) { bc_checkWall_75FD0(GM_PASS); }
GM_HLE_INT(checkWaterDepth__5dBc_cFffUcUcPf, A(2), 4) { bc_checkWaterDepth(GM_PASS); }
GM_HLE_INT(fn_80076630, NOTHING) { bc_isInsideCtr(GM_PASS); }
GM_HLE_INT(fn_800766F0, A(0), 24) { bc_766F0(GM_PASS); }
GM_HLE_INT(checkWireNet__5dBc_cFffUc, NOTHING) { bc_checkWireNet(GM_PASS); }
GM_HLE_INT(fn_80084690, A(1), 3090) { bc_84690(GM_PASS); }
GM_HLE_INT(fn_80085780, A(1), 3090) { bc_85780(GM_PASS); }
GM_HLE_INT(fn_800859F0, NOTHING) { bc_859F0(GM_PASS); }
GM_HLE_INT(fn_80085E40, NOTHING) { bc_unitBaseNo(GM_PASS); }
GM_HLE_INT(randomiseNormalTerrain__FP12TilemapClassP8BGRenderi, NOTHING) { bc_randomiseNormalTerrain(GM_PASS); }
GM_HLE_INT(randomiseSubTerrain__FP12TilemapClassP8BGRenderi, NOTHING) { bc_randomiseSubTerrain(GM_PASS); }
GM_HLE_INT(randomiseNohara__FP12TilemapClassP8BGRenderi, NOTHING) { bc_randomiseNohara(GM_PASS); }
GM_HLE_INT(randomiseSabaku__FP12TilemapClassP8BGRenderi, NOTHING) { bc_randomiseSabaku(GM_PASS); }
GM_HLE_INT(randomiseGake__FP12TilemapClassP8BGRenderi, NOTHING) { bc_randomiseGake(GM_PASS); }
GM_HLE_INT(randomiseKaigan__FP12TilemapClassP8BGRenderi, A(1), 3092) { bc_randomiseKaigan(GM_PASS); }
GM_HLE_INT(randomiseDoukutu__FP12TilemapClassP8BGRenderi, NOTHING) { bc_randomiseDoukutu(GM_PASS); }
GM_HLE_INT(randomiseShiroBoss1__FP12TilemapClassP8BGRenderi, NOTHING) { bc_randomiseShiroBoss1(GM_PASS); }
GM_HLE_INT(randomiseObake__FP12TilemapClassP8BGRenderi, NOTHING) { bc_randomiseObake(GM_PASS); }
GM_HLE_INT(randomiseObakeSoto__FP12TilemapClassP8BGRenderi, NOTHING) { bc_randomiseObakeSoto(GM_PASS); }
GM_HLE_INT(randomiseKoriChika__FP12TilemapClassP8BGRenderi, NOTHING) { bc_randomiseKoriChika(GM_PASS); }
GM_HLE_INT(randomisePa2Kori__FP12TilemapClassP8BGRenderi, NOTHING) { bc_randomisePa2Kori(GM_PASS); }
GM_HLE_INT(fn_80086B20, A(1), 3092) { bc_86B20(GM_PASS); }
GM_HLE_INT(fn_80086D10, A(1), 3092) { bc_86D10(GM_PASS); }
GM_HLE_INT(fn_80086EC0, A(1), 3092) { bc_86EC0(GM_PASS); }
GM_HLE_INT(fn_80086FE0, A(1), 3092) { bc_86FE0(GM_PASS); }
GM_HLE_INT(fn_80087100, D_80310538, 84, D_803105D4, 408) { bc_87100(GM_PASS); }
GM_HLE_INT(fn_800872E0, NOTHING) { bc_farClipZ(GM_PASS); }
GM_HLE_INT(fn_80087340, NOTHING) { bc_waterNearZ(GM_PASS); }
GM_HLE_INT(fn_80087360, NOTHING) { bc_waterFarZ(GM_PASS); }
GM_HLE_INT(fn_80087380, A(0), 84, D_80429E10, 4) { bc_coinGlow_ct(GM_PASS); }
GM_HLE_INT(fn_80087410, A(0), 48, D_80429E10, 4) { bc_87410(GM_PASS); }
GM_HLE_INT(fn_80087510, A(0), 40) { bc_87510(GM_PASS); }
GM_HLE_INT(fn_80087890, NOTHING) { bc_coinGlow_execute(GM_PASS); }
GM_HLE_INT(fn_800878D0, NOTHING) { bc_coinGlow_drawOpa(GM_PASS); }
GM_HLE_INT(fn_800878E0, NOTHING) { bc_coinGlow_draw(GM_PASS); }
GM_HLE_INT(fn_80087940, A(0), 24) { bc_coinGlow_entry_ct(GM_PASS); }
GM_HLE_INT(fn_800879A0, A(0), 12) { bc_879A0(GM_PASS); }
GM_HLE_INT(fn_80087A40, NOTHING) { bc_87A40(GM_PASS); }
GM_HLE_INT(fn_80087AF0, A(0), 56) { bc_coinGlow_add(GM_PASS); }
GM_HLE_INT(fn_80087C30, A(0), 56) { bc_coinGlow_clear(GM_PASS); }
GM_HLE_INT(fn_80087CA0, NOTHING) { bc_tex48_size(GM_PASS); }
GM_HLE_INT(fn_80087CB0, NOTHING) { bc_tex_size(GM_PASS); }
GM_HLE_INT(fn_80087CF0, A(1), 25) { bc_tex48_init(GM_PASS); }
GM_HLE_INT(fn_80087D70, NOTHING) { bc_87D70(GM_PASS); }
GM_HLE_INT(fn_80087ED0, A(0), 88) { bc_coinGlow_checkUse(GM_PASS); }
GM_HLE_INT(fn_80087F30, NOTHING) { bc_empty_87F30(GM_PASS); }
GM_HLE_INT(fn_80087F40, NOTHING) { bc_87F40(GM_PASS); }
GM_HLE_INT(fn_80088030, NOTHING) { bc_88030(GM_PASS); }
GM_HLE_INT(fn_80088100, NOTHING) { bc_88100(GM_PASS); }
GM_HLE_INT(fn_80088210, NOTHING) { bc_itemKind(GM_PASS); }
GM_HLE_INT(fn_80088270, NOTHING) { bc_numPlayersLeft(GM_PASS); }
GM_HLE_INT(fn_800882E0, NOTHING) { bc_882E0(GM_PASS); }
GM_HLE_INT(fn_800883E0, NOTHING) { bc_883E0(GM_PASS); }
GM_HLE_INT(fn_80088970, NOTHING) { bc_88970(GM_PASS); }
GM_HLE_INT(fn_80088B30, NOTHING) { bc_88B30(GM_PASS); }
GM_HLE_INT(fn_80088CF0, NOTHING) { bc_88CF0(GM_PASS); }
GM_HLE_INT(fn_80088D90, A(0), 48) { bc_88D90(GM_PASS); }
GM_HLE_INT(fn_80088DD0, A(0), 63) { bc_88DD0(GM_PASS); }
GM_HLE_INT(fn_80088E80, A(0), 63) { bc_88E80(GM_PASS); }
GM_HLE_INT(__dt__Q23m3d9capture_cFv, A(0), 4) { bc_dt_88FD0(GM_PASS); }
GM_HLE_INT(fn_80089030, NOTHING) { bc_getBgmKind(GM_PASS); }
GM_HLE_INT(dataARAMDefaultGetInfo, NOTHING) { bc_setField_890E0(GM_PASS); }
GM_HLE_INT(hidh_conn_dereg, NOTHING) { bc_getField_890F0(GM_PASS); }
GM_HLE_INT(fn_80089120, NOTHING) { bc_gxUpdateOn(GM_PASS); }
GM_HLE_INT(fn_80089150, A(0), 152, D_80429E24, 4) { bc_89150(GM_PASS); }
GM_HLE_INT(fn_80089210, A(0), 128, D_80429E24, 4) { bc_89210(GM_PASS); }
GM_HLE_INT(fn_800892F0, A(0), 156) { bc_892F0(GM_PASS); }
GM_HLE_INT(fn_80089B00, NOTHING) { bc_89B00(GM_PASS); }
GM_HLE_INT(fn_80089B60, NOTHING) { bc_89B60(GM_PASS); }
GM_HLE_INT(fn_80089B80, NOTHING) { bc_89B80(GM_PASS); }
GM_HLE_INT(fn_80089DC0, NOTHING) { bc_getTexObj(GM_PASS); }
GM_HLE_INT(fn_80089DE0, NOTHING) { bc_getLight(GM_PASS); }
GM_HLE_INT(fn_80089E00, NOTHING) { bc_89E00(GM_PASS); }
GM_HLE_INT(fn_80089E10, NOTHING) { bc_89E10(GM_PASS); }
GM_HLE_INT(fn_80089E20, NOTHING) { bc_89E20(GM_PASS); }
GM_HLE_INT(fn_80089E30, NOTHING) { bc_89E30(GM_PASS); }
GM_HLE_INT(fn_80089E40, NOTHING) { bc_89E40(GM_PASS); }
GM_HLE_INT(fn_80089E50, NOTHING) { bc_cam_dt(GM_PASS); }
GM_HLE_INT(fn_80089EB0, NOTHING) { bc_89EB0(GM_PASS); }
GM_HLE_INT(fn_80089EC0, NOTHING) { bc_89EC0(GM_PASS); }
GM_HLE_INT(fn_80089ED0, D_80429E20, 12) { bc_89ED0(GM_PASS); }
GM_HLE_INT(fn_8008A010, NOTHING) { bc_cam_dt_m8(GM_PASS); }
GM_HLE_INT(fn_8008A020, NOTHING) { bc_cam_dt_m20(GM_PASS); }
GM_HLE_INT(fn_8008A030, NOTHING) { bc_cam_dt_m24(GM_PASS); }
GM_HLE_INT(fn_8008A040, NOTHING) { bc_8A040(GM_PASS); }
GM_HLE_INT(fn_8008A050, NOTHING) { bc_8A050(GM_PASS); }
GM_HLE_INT(fn_8008A060, NOTHING) { bc_8A060(GM_PASS); }
GM_HLE_INT(fn_8008A070, NOTHING) { bc_8A070(GM_PASS); }
GM_HLE_INT(fn_8008A080, NOTHING) { bc_8A080(GM_PASS); }
GM_HLE_INT(fn_8008A090, NOTHING) { bc_8A090(GM_PASS); }
GM_HLE_INT(fn_8008A230, NOTHING) { bc_gxState_save(GM_PASS); }
GM_HLE_INT(fn_8008A280, NOTHING) { bc_gxState_restore(GM_PASS); }
GM_HLE_INT(fn_8008A2E0, A(0), 20) { bc_8A2E0(GM_PASS); }
GM_HLE_INT(fn_8008A370, NOTHING) { bc_8A370(GM_PASS); }
GM_HLE_INT(fn_8008A380, A(0), 16) { bc_8A380(GM_PASS); }
GM_HLE_INT(fn_8008A5E0, A(0), 16) { bc_8A5E0(GM_PASS); }
GM_HLE_INT(fn_8008A690, NOTHING) { bc_8A690(GM_PASS); }
GM_HLE_INT(fn_8008A6B0, NOTHING) { bc_8A6B0(GM_PASS); }
GM_HLE_INT(fn_8008A6D0, A(0), 40) { bc_8A6D0(GM_PASS); }
GM_HLE_INT(fn_8008A770, NOTHING) { bc_8A770(GM_PASS); }
GM_HLE_INT(fn_8008A780, NOTHING) { bc_8A780(GM_PASS); }
GM_HLE_INT(fn_8008A8E0, NOTHING) { bc_8A8E0(GM_PASS); }
GM_HLE_INT(fn_8008A9C0, 0xCC008000u, 4) { bc_8A9C0(GM_PASS); }
GM_HLE_INT(fn_8008AC60, A(0), 36) { bc_8AC60(GM_PASS); }
GM_HLE_INT(fn_8008AF10, A(0), 24) { bc_8AF10(GM_PASS); }
GM_HLE_INT(fn_8008AF80, NOTHING) { bc_8AF80(GM_PASS); }
GM_HLE_INT(fn_8008B030, A(0), 24) { bc_8B030(GM_PASS); }
GM_HLE_INT(fn_8008B0F0, NOTHING) { bc_8B0F0(GM_PASS); }
GM_HLE_INT(fn_8008B100, NOTHING) { bc_8B100(GM_PASS); }
GM_HLE_INT(fn_8008B110, NOTHING) { bc_8B110(GM_PASS); }
GM_HLE_INT(fn_8008B2E0, NOTHING) { bc_8B2E0(GM_PASS); }
GM_HLE_INT(fn_8008B2F0, D_80429E30, 16) { bc_8B2F0(GM_PASS); }
GM_HLE_INT(fn_8008B4F0, NOTHING) { bc_8B4F0(GM_PASS); }
GM_HLE_INT(fn_8008B500, NOTHING) { bc_8B500(GM_PASS); }
GM_HLE_INT(fn_8008B510, NOTHING) { bc_8B510(GM_PASS); }
GM_HLE_INT(fn_8008B520, D_80429E40, 32) { bc_8B520(GM_PASS); }
GM_HLE_INT(fn_8008B830, NOTHING) { bc_8B830(GM_PASS); }
GM_HLE_INT(fn_8008BA00, NOTHING) { bc_8BA00(GM_PASS); }
GM_HLE_INT(fn_8008BBD0, A(1), 12) { bc_8BBD0(GM_PASS); }
GM_HLE_INT(fn_8008BE60, NOTHING) { bc_8BE60(GM_PASS); }
GM_HLE_INT(fn_8008BED0, A(0), 12) { bc_8BED0(GM_PASS); }
GM_HLE_INT(fn_8008BF40, NOTHING) { bc_8BF40(GM_PASS); }
GM_HLE_INT(fn_8008BF50, NOTHING) { bc_8BF50(GM_PASS); }
GM_HLE_INT(fn_8008BFB0, NOTHING) { bc_8BFB0(GM_PASS); }
GM_HLE_INT(fn_8008BFC0, NOTHING) { bc_8BFC0(GM_PASS); }
GM_HLE_INT(fn_8008C030, NOTHING) { bc_8C030(GM_PASS); }
GM_HLE_INT(fn_8008C0A0, NOTHING) { bc_8C0A0(GM_PASS); }
GM_HLE_INT(fn_8008C0B0, NOTHING) { bc_8C0B0(GM_PASS); }
GM_HLE_INT(fn_8008C130, NOTHING) { bc_8C130(GM_PASS); }
GM_HLE_INT(fn_8008C190, NOTHING) { bc_8C190(GM_PASS); }
GM_HLE_INT(fn_8008C1A0, NOTHING) { bc_8C1A0(GM_PASS); }
GM_HLE_INT(fn_8008C4B0, A(0), CC_SIZE) { bc_cc_isHit(GM_PASS); }
GM_HLE_INT(fn_8008C4C0, A(0), CC_SIZE) { bc_cc_isHitAtDmg(GM_PASS); }
GM_HLE_INT(fn_8008C590, A(0), CC_SIZE) { bc_cc_isInside(GM_PASS); }
GM_HLE_INT(fn_8008CDA0, A(0), CC_SIZE, A(1), CC_SIZE) { bc_cc_hitCheckCircle(GM_PASS); }
GM_HLE_INT(fn_8008CF80, A(0), CC_SIZE, A(1), CC_SIZE) { bc_cc_hitCheckBoxCircle(GM_PASS); }
GM_HLE_INT(fn_8008D3D0, NOTHING) { bc_cc_lineCheckUD(GM_PASS); }
GM_HLE_INT(fn_8008D450, A(0), CC_SIZE) { bc_cc_hitCheckDaikeiUD_R(GM_PASS); }
GM_HLE_INT(fn_8008D460, A(0), CC_SIZE, A(1), CC_SIZE) { bc_cc_hitCheckDaikeiUD(GM_PASS); }
GM_HLE_INT(fn_8008D820, NOTHING) { bc_cc_lineCheckLR(GM_PASS); }
GM_HLE_INT(fn_8008D8A0, A(0), CC_SIZE) { bc_cc_hitCheckDaikeiLR_R(GM_PASS); }
GM_HLE_INT(fn_8008D8B0, A(0), CC_SIZE, A(1), CC_SIZE) { bc_cc_hitCheckDaikeiLR(GM_PASS); }
GM_HLE_INT(fn_8008DC40, D_80310DA4, 8, D_80429E68, 4) { bc_8DC40(GM_PASS); }
GM_HLE_INT(fn_8008DC80, D_80429E70, 4) { bc_8DC80(GM_PASS); }
GM_HLE_INT(fn_8008DC90, D_80429E70, 4) { bc_8DC90(GM_PASS); }
GM_HLE_INT(fn_8008DCF0, NOTHING) { bc_8DCF0(GM_PASS); }
GM_HLE_INT(fn_8008DD50, A(3), 4) { bc_8DD50(GM_PASS); }
GM_HLE_INT(fn_8008DDB0, NOTHING) { bc_8DDB0(GM_PASS); }
GM_HLE_INT(fn_8008DEB0, D_80429E78, 8) { bc_8DEB0(GM_PASS); }
GM_HLE_INT(fn_800D9130, A(0), RAIL_SIZE, A(2), 4) { bc_rail_set(GM_PASS); }
GM_HLE_INT(fn_800D9290, A(0), RAIL_SIZE) { bc_rail_calcNextPoint(GM_PASS); }
GM_HLE_INT(fn_800D9370, A(0), RAIL_SIZE) { bc_rail_calcTargetPos(GM_PASS); }
GM_HLE_INT(fn_800D9420, A(0), RAIL_SIZE) { bc_rail_calcSpeed(GM_PASS); }
GM_HLE_INT(fn_800D9560, A(0), RAIL_SIZE) { bc_rail_execute(GM_PASS); }
GM_HLE_INT(fn_800D96D0, A(0), RAIL_SIZE) { bc_rail_checkArrive(GM_PASS); }
GM_HLE_INT(fn_800D9720, A(0), RAIL_SIZE) { bc_rail_dt(GM_PASS); }
GM_HLE_INT(fn_801546C0, NOTHING) { bc_546C0(GM_PASS); }
GM_HLE_INT(fn_80154740, A(0), 592868) { bc_bggm_create(GM_PASS); }
GM_HLE_INT(fn_801548A0, A(0), 590087) { bc_548A0(GM_PASS); }
GM_HLE_INT(fn_80154A70, A(0), 589950) { bc_54A70(GM_PASS); }
GM_HLE_INT(fn_80154D00, NOTHING) { bc_bggm_doDelete(GM_PASS); }
GM_HLE_INT(fn_80154D50, A(0), 592870) { bc_bggm_draw(GM_PASS); }
GM_HLE_INT(fn_80154E50, NOTHING) { bc_54E50(GM_PASS); }
GM_HLE_INT(fn_80156820, NOTHING) { bc_56820(GM_PASS); }
GM_HLE_INT(fn_801568D0, NOTHING) { bc_568D0(GM_PASS); }
GM_HLE_INT(fn_80156930, A(2), 4, A(3), 4) { bc_56930(GM_PASS); }
GM_HLE_INT(fn_80156AB0, A(2), 4, A(3), 4) { bc_56AB0(GM_PASS); }
GM_HLE_INT(fn_80156C30, NOTHING) { bc_56C30(GM_PASS); }
GM_HLE_INT(fn_80156D70, NOTHING) { bc_56D70(GM_PASS); }
GM_HLE_INT(fn_80156E00, NOTHING) { bc_bggm_dt(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=bgcollision)
   The leaves that work on their arguments alone (no calls, no loops, every address an argument's or
   a constant's plus an offset, nothing stored at a fixed address, no float arguments) over a scratch
   object whose words are small numbers, pointers into the scratch, floats or anything; run once,
   from dBc_c::checkBgPlr (the player's collision, every frame of a stage). */
#define BC_SCRATCH          0x80380000u
#define BC_SCRATCH_LEN      0x2000
static const gm_test_t bc_tests[] = {
    GM_TEST(fn_80043CA0, 0, "!P"), GM_TEST(fn_80043DA0, 0, "!Pi"), GM_TEST(fn_8006D160, 0, "!i"),
    GM_TEST(Clear3__14collisionMgr_cFv, 0, "!P"), GM_TEST(fn_8006EE90, 0, "!"), GM_TEST(fn_80070600, 0, "!Pii"),
    GM_TEST(getFootAttr__5dBc_cFv, 0, "!P"), GM_TEST(getHeadAttr__5dBc_cFv, 0, "!P"),
    GM_TEST(fn_80070960, 0, "!Pi"), GM_TEST(checkRide__5dBc_cFv, 0, "!P"), GM_TEST(isFoot__5dBc_cFv, 0, "!P"),
    GM_TEST(clearBgcSaveAll__5dBc_cFv, 0, "!P"), GM_TEST(getAirWaterHitAngle__5dBc_cFPs, 0, "!P"),
    GM_TEST(fn_80085E40, 0, "!iPi"), GM_TEST(randomiseObake__FP12TilemapClassP8BGRenderi, 0, "!"),
    GM_TEST(fn_80087F30, 0, "!"), GM_TEST(fn_80088210, 0, "!ii"), GM_TEST(dataARAMDefaultGetInfo, 0, "!"),
    GM_TEST(fn_80089E00, 0, "!"), GM_TEST(fn_80089E10, 0, "!"), GM_TEST(fn_80089E20, 0, "!"),
    GM_TEST(fn_80089E30, 0, "!"), GM_TEST(fn_80089E40, 0, "!"), GM_TEST(fn_80089EB0, 0, "!"),
    GM_TEST(fn_8008B4F0, 0, "!"), GM_TEST(fn_8008BF40, 0, "!"), GM_TEST(fn_8008BFB0, 0, "!"),
    GM_TEST(fn_8008C0A0, 0, "!"), GM_TEST(fn_8008C190, 0, "!"), GM_TEST(fn_8008C4B0, 0, "!Pi"),
    GM_TEST(fn_8008C4C0, 0, "!Pi"), GM_TEST(fn_800D9290, 0, "!P"),
};
static void bc_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < BC_SCRATCH_LEN; a += 4) {
        const uint32_t v = gm_rand(), k = gm_rand() % 5;
        gm_set_u32(BC_SCRATCH + a, k == 0 ? BC_SCRATCH + (v & 0xFFC) : k == 1 ? v & 7 : k == 2 ? v & 0xFFFF
                                    : k == 3 ? 0x3F000000u + (v & 0x80FFFFFFu) : v);
    }
}
static uint32_t bc_arg(char k) {
    if (k == 'P') return BC_SCRATCH + 0x400 * (gm_rand() % 4);
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void bc_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("bgcollision")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { BC_SCRATCH, BC_SCRATCH_LEN };
    const gm_selftest_t t = { "bgcollision", bc_tests, (int)(sizeof bc_tests / sizeof *bc_tests), 300, r, 1, bc_randomize, bc_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
