/* gm_d_enemy_death.c - dEn_c's death and its sub-states: how an enemy dies (the hitCallback_*
 * reactions that fill mDeathInfo, the setDeathInfo_* helpers, setDeadMode), the Die* states
 * and their sounds (d_enemy_death.cpp), and the Ice / HitSpin / Eat* states and changeState
 * (d_enemy_state.cpp). Also dEnCombo_c, the combo scores (0x8009F5F0-0x8009F7C0).
 * Track B (gm.h, docs/DECOMP.md), instance 1.
 *
 * Decompiled against NSMBW-Decomp (source/dol/bases/d_enemy_death.cpp, d_enemy_state.cpp) and
 * checked against the recompiled USA rev 2 code - where they differ the recompiled code wins.
 * Not decompiled: the two static initialisers (fn_800A1E20, fn_800A82C0: they build the
 * StateIDs at boot) and the thirteen 3-instruction getters they call.
 *
 * dEn_c fields used here (see gm_d_enemy.c for more):
 *   +0x0E8 mSpeed  +0x0F4 mSpeedMax (+0x0F8 y)  +0x100 mAngle (x +0x100, y +0x102)
 *   +0x114 mAccelY  +0x11C mAccelF  +0x274 mBc.mFlags  +0x348 mDirection  +0x368 mEatenByID
 *   +0x36C mEatState  +0x38D mPlayerNo  +0x390 mNoRespawn  +0x391 mAmiLayer
 *   +0x394 mStateMgr  +0x414 mDeathInfo (32 bytes: xspeed, yspeed, max yspeed, yaccel, state,
 *   score, -1, dir, killedBy, isDead)  +0x45C mFootAttr3  +0x45D mInLiquid
 *   +0x459 mIceDeathDirection  +0x484 mIceMng (+0x490 mActive, +0x49C mDestroyMode,
 *   +0x4B4 mPlrNo)  +0x480 mBoyoMng.mDirection  +0x4FC mFlags  +0x510 mCombo (+0 mType)
 * vtable (+0x60): +0x098 removeCc, +0x09C reviveCc, +0x0AC calcEatInScale, +0x0D4 changeState,
 *   +0x104 hitCallback_Slip, +0x148 setDeathInfo_IceBreak, +0x14C _IceVanish,
 *   +0x158 setDeathSound_HipAttk, +0x15C _Fire, +0x160 _Slip, +0x164 _Spin,
 *   +0x178 initializeState_DieFall, +0x180 finalizeState_DieFall, +0x20C hipatkEffect,
 *   +0x22C createIceActor, +0x230 setIceAnm, +0x234 returnAnm_Ice, +0x238 returnState_Ice,
 *   +0x248 checkComboClap. daPlBase_c: +0x6C getPlrNo, +0x3E8 getStarCount,
 *   +0x134 mComboMultiplier, +0x1082 mPlComboCount, +0x2A78 mCarryActorID. */
#include "gm.h"
#include "gm_nv.h"
#include <math.h>


#define SDA 0x8042F680u
#define SND_OBJ_EMY   (SDA - 22820)      /* dAudio::g_pSndObjEmy */
#define SND_OBJ_MAP   (SDA - 22816)      /* dAudio::g_pSndObjMap */
#define ACTOR_MNG     (SDA - 22848)      /* dActorMng_c::m_instance */
#define SCORE_MNG     (SDA - 22064)      /* dScoreMng_c::m_instance */
#define MULTI_MNG     (SDA - 22224)      /* dMultiMng_c::mspInstance */
#define ENEMY_MNG     (SDA - 22384)      /* dEnemyMng_c::m_instance */
#define SLIP_SE_INIT  (SDA - 22392)      /* (setDeathSound_Slip's table guard) */
#define SLIP_SE_TABLE 0x80357DA8u        /* cs_combo_se */
#define FALL_SPEED_X  0x8042C1B0u        /* l_base_fall_speed_x[2] */
#define EN_MUKI       0x8042C1A0u        /* l_EnMuki[2] (s8) */
#define BASE_ANGLE_Y  0x8042C1A4u        /* l_base_angleY[2] (s16) */
#define DEATH_TABLE   0x802F0560u        /* the constant parts of each sDeathInfoData literal */
#define STATE_ICE     0x80358004u        /* dEn_c::StateID_Ice */
#define STATE_EATNOW  0x803580C4u        /* dEn_c::StateID_EatNow */

#define F_TRG_DIR     0x80064A30u        /* dActor_c::getTrgToSrcDir_Main(f1, f2) */
#define F_SLIDE_SE    0x80065B80u        /* dActor_c::slideComboSE */
#define F_DELETE_ACTOR 0x80064D10u       /* dActor_c::deleteActor */
#define F_CENTER_POS  0x8006CED0u        /* dBaseActor_c::getCenterPos(out, this) */
#define F_CALC_SPEED_Y 0x8006CDE0u       /* dBaseActor_c::calcSpeedY */
#define F_CVT_SND_POS 0x8006A4B0u
#define F_SND_EMY     0x80197F00u        /* SndObjctCmnEmy::startSound */
#define F_SND_MAP     0x80198C30u        /* SndObjctCmnMap::startSound */
#define F_UP_COIN     0x80066630u        /* dActorMng_c::createUpCoin */
#define F_HITDAMAGE   0x800954D0u        /* dEn_c::hitdamageEffect */
#define F_POS_MOVE    0x800955F0u        /* dEn_c::posMove */
#define F_WATER_CHECK 0x80097170u        /* dEn_c::WaterCheck(pos, f1) */
#define F_FUMI_CNT    0x8009F5F0u        /* dEnCombo_c::calcPlFumiCnt */
#define F_STAR_CNT    0x8009F630u        /* dEnCombo_c::calcPlStarCnt */
#define F_COMBO_CNT   0x8009F690u        /* dEnCombo_c::calcPlComboCnt */
#define F_DAMAGE_SCORE 0x8009F6D0u       /* dEnCombo_c::getDamageScore */
#define F_QUAKE_SCORE 0x8009F6F0u        /* dEnCombo_c::getQuakeScore */
#define F_COMBO_SCORE 0x8009F710u        /* dEnCombo_c::getComboScore */
#define F_SCORE_SET   0x800E20A0u        /* dScoreMng_c::ScoreSet(actor, score, player, f1, f2) */
#define F_UNKNOWN_SCORE 0x800E23C0u      /* dScoreMng_c::UnKnownScoreSet(actor, score, f1, f2) */
#define F_GET_PLAYER  0x8005F900u        /* daPyMng_c::getPlayer */
#define F_SEARCH      0x80162D00u        /* fManager_c::searchBaseByID */
#define F_CANCEL_CARRY 0x8012E510u       /* dAcPy_c::cancelCarry */
#define F_VS_HIT_EFF  0x800943D0u        /* EffectManager_c::SetVsHitEffect */
#define F_BREAKDOWN_SE 0x800A7C60u       /* dEnemyMng_c::breakdownSE */
#define F_QUAKE_COMBO 0x800A7C00u        /* dEnemyMng_c::incQuakeComboCount */
#define F_RND_INT     0x800B2EE0u        /* dGameCom::rndInt */
#define F_CREATE_EFFECT 0x8016C890u      /* mEf::createEffect */
#define F_CLAP_SE     0x800CE8C0u        /* dMultiMng_c::setClapSE */
#define F_ICE_INIT    0x800B8550u        /* dIceMng_c::initialize */
#define F_ICE_CREATE  0x800B8700u        /* dIceMng_c::createIce */
#define F_ICE_REMOVE  0x800B8850u        /* dIceMng_c::removeIce */
#define F_ICE_INSTANT 0x800B8A20u        /* dIceMng_c::checkInstantBreak */
#define F_ICE_BREAK_EFF 0x800B8BB0u      /* dIceMng_c::breakEffect */
#define F_ICE_PROC    0x800B8EE0u        /* dIceMng_c::manageProc */
#define F_ICE_INFO_DT 0x80024C20u        /* dIceInfo::~dIceInfo */
#define F_DESTROY_ARR 0x802DCA98u        /* __destroy_arr */
#define F_KILL_ICE    0x800A8170u        /* dEn_c::killIce */
#define F_SMOKE       0x800A0DC0u        /* dEn_c::setDeathInfo_Smoke */
#define F_YOSHI_FUMI  0x800A0FB0u        /* dEn_c::setDeathInfo_YoshiFumi */
#define F_SPIN_FUMI   0x800A1190u        /* dEn_c::setDeathInfo_SpinFumi */

#define LF(a)    ldfs(base, (a))
#define SF(a, d) stfs(base, (a), (d))
#define R2F(off) LF(ctx->r[2] - (off))
#define FN(a) GM_FN(a); gptr f = gm_frame_sp; (void)f      /* (gm.h: the PowerPC function's frame and prologue;
                                                               "FNADDR" marks a line passing the address on, for tools/gm_prologues.py) */
#define VT(o, off) gm_u32(gm_u32((o) + 0x60) + (off))
static uint32_t vcall1(GM_CTX, gptr o, uint32_t off) { return GM_CALL(VT(o, off), 1, o); }
static uint32_t vcall2(GM_CTX, gptr o, uint32_t off, uint32_t a) { return GM_CALL(VT(o, off), 2, o, a); }
/* a virtual call on an object whose vtable is its first word (the state manager, state IDs) */
static uint32_t vcall0(GM_CTX, gptr o, uint32_t off, int n, uint32_t a) { return GM_CALL(gm_u32(gm_u32(o) + off), n, o, a); }

static double cen_x(GM_CTX, gptr a) { return frsp(LF(a + 0xAC) + LF(a + 0xD0)); }
static double fall_x(GM_CTX, uint32_t dir) { return LF(FALL_SPEED_X + 4 * dir); }
static uint32_t plr_no(GM_CTX, gptr a) { return gm_u8(vcall1(GM_PASS, a, 0x6C)); }
/* getTrgToSrcDir_Main(this centre x, other centre x): a static in effect - r3 is left as is */
static uint32_t trg_dir(GM_CTX, gptr self, gptr other) {
    ctx->f[1].d = ctx->ps1[1] = cen_x(GM_PASS, self);
    ctx->f[2].d = ctx->ps1[2] = cen_x(GM_PASS, other);
    return GM_CALL(F_TRG_DIR, 1, self);
}
static void snd_emy(GM_CTX, gptr self, uint32_t se, gptr tmp) {
    gptr obj = gm_u32(SND_OBJ_EMY);
    GM_CALL(F_CVT_SND_POS, 2, tmp, self + 0xAC);
    GM_CALL(F_SND_EMY, 4, obj, se, tmp, 0);
}
static uint32_t short_combo(GM_CTX, gptr self) { return gm_u32(self + 0x510) == 2; }

/* mDeathInfo = (sDeathInfoData) { ... }: the literal is built in a stack temporary t from its
   constant part in DEATH_TABLE (32 bytes each), then copied to the object, which also gets
   isDead = 1. m says which parts are not the table's. */
enum { DI_XS = 1, DI_YS = 2, DI_STATE = 4, DI_SCORE = 8, DI_DIR = 16, DI_PLR = 32 };
static void death_info(GM_CTX, gptr self, gptr t, int k, unsigned m, double xs, double ys, uint32_t state,
                       uint32_t score, uint32_t dir, uint32_t plr) {
    gptr tbl = DEATH_TABLE + 32 * k;
    for (int i = 0; i < 8; i++) gm_set_u32(t + 4 * i, gm_u32(tbl + 4 * i));
    if (m & DI_XS) SF(t, xs);
    if (m & DI_YS) SF(t + 4, ys);
    if (m & DI_STATE) gm_set_u32(t + 16, state);
    if (m & DI_SCORE) gm_set_u32(t + 20, score);
    if (m & DI_DIR) gm_set_u8(t + 28, dir);
    if (m & DI_PLR) gm_set_u8(t + 29, plr);
    for (int i = 0; i < 4; i++) SF(self + 0x414 + 4 * i, LF(t + 4 * i));
    for (int i = 4; i < 7; i++) gm_set_u32(self + 0x414 + 4 * i, gm_u32(t + 4 * i));
    gm_set_u8(self + 0x430, gm_u8(t + 28)); gm_set_u8(self + 0x431, gm_u8(t + 29));
    gm_set_u8(self + 0x432, 1);
}
enum { K_STAR, K_CANNON, K_SLIP, K_WIRENET, K_LARGE, K_SPIN, K_HIPATTK, K_YOSHI_BULLET, K_YOSHI_FIRE,
       K_SHELL, K_FIRE, K_QUAKE, K_SMOKE, K_FUMI, K_YOSHI_FUMI, K_OTHER, K_SPIN_FUMI, K_ICE_BREAK,
       K_ICE_VANISH };

/* the players carrying this enemy let go (the first one found) */
static void cancel_carry(GM_CTX, gptr self) {
    int n = 4;
    for (int i = 0;;) {
        gptr p = GM_CALL(F_GET_PLAYER, 1, (uint32_t)i);
        if (p && GM_CALL(F_SEARCH, 1, gm_u32(p + 0x2A78)) == self) { GM_CALL(F_CANCEL_CARRY, 2, p, self); return; }
        if (++i >= n) return;
        GM_LOOP();
    }
}
/* Ice: frozen (unless already) - the state machine's Ice sub-state */
static uint32_t hit_ice(GM_CTX, gptr self, gptr cc2) {
    FN(0x800A0A30);
    if (gm_u32(self + 0x490) == 0) {
        gptr pl = gm_u32(cc2 + 4);
        gm_set_u8(self + 0x480, (LF(pl + 0xE8) >= R2F(28040)) ? 0 : 1);
        cancel_carry(GM_PASS, self);
        gm_set_u32(self + 0x4B4, (uint32_t)(int32_t)(int8_t)plr_no(GM_PASS, pl));
        vcall0(GM_PASS, self + 0x394, 0x30, 2, STATE_ICE);              /* mStateMgr.changeToSubState */
    }
    return 1;
}

/* setDeathInfo_Smoke(actor) / _Other(actor): vanish (the player from the actor, if any) */
static void death_smoke_other(GM_CTX, gptr self, gptr actor, int other) {
    FN(other ? 0x800A10B0u : 0x800A0DC0u);
    uint32_t plr = other ? 0xFF : gm_u8(self + 0x38D);
    if (actor) plr = plr_no(GM_PASS, actor);
    death_info(GM_PASS, self, f + 8, other ? K_OTHER : K_SMOKE, DI_PLR, 0, 0, 0, 0, 0, plr);
}
/* setDeathInfo_Fumi(actor, speed, state, _) */
static void death_fumi(GM_CTX, gptr self, gptr actor, gptr speed, uint32_t state) {
    FN(0x800A0EA0);
    uint32_t dir = trg_dir(GM_PASS, self, actor);
    uint32_t plr = plr_no(GM_PASS, actor);
    death_info(GM_PASS, self, f + 8, K_FUMI, DI_XS | DI_YS | DI_STATE | DI_DIR | DI_PLR, LF(speed), LF(speed + 4), state, 0, dir, plr);
}
/* setDeathInfo_IceBreak / _IceVanish: the ice is gone; break: fall, vanish: a coin */
static void death_ice(GM_CTX, gptr self, int vanish) {
    FN(vanish ? 0x800A1370u : 0x800A12A0u);
    GM_CALL(F_KILL_ICE, 1, self);
    if (!vanish) {
        uint32_t dir = gm_u8(self + 0x459);
        death_info(GM_PASS, self, f + 8, K_ICE_BREAK, DI_XS | DI_DIR | DI_PLR, fall_x(GM_PASS, dir), 0, 0, 0, dir, gm_u8(self + 0x38D));
        return;
    }
    uint32_t r = GM_CALL(F_RND_INT, 1, 2);
    GM_CALL(F_CENTER_POS, 2, f + 8, self);
    GM_CALL(F_UP_COIN, 5, gm_u32(ACTOR_MNG), f + 8, r & 0xFF, 1, 0);
    death_info(GM_PASS, self, f + 24, K_ICE_VANISH, DI_DIR | DI_PLR, 0, 0, 0, 0, gm_u8(self + 0x459), gm_u8(self + 0x38D));
}

/* ================================================================== the Die* states */
/* the score a death gives, now (to the player, or "unknown" for a quake) */
static void death_score(GM_CTX, gptr self) {
    int32_t score = (int32_t)gm_u32(self + 0x428);
    uint32_t plr = (uint32_t)(int32_t)gm_s8(self + 0x431);
    if (score < 0) return;
    if (plr <= 3u) {
        ctx->f[1].d = ctx->ps1[1] = R2F(25592); ctx->f[2].d = ctx->ps1[2] = R2F(25588);
        GM_CALL(F_SCORE_SET, 4, gm_u32(SCORE_MNG), self, (uint32_t)score, plr);
    } else if (plr == 50) {                                               /* dDeathInfo_c::smc_UNKNOWN_HIT */
        ctx->f[1].d = ctx->ps1[1] = R2F(28040); ctx->f[2].d = ctx->ps1[2] = R2F(28016);
        GM_CALL(F_UNKNOWN_SCORE, 3, gm_u32(SCORE_MNG), self, (uint32_t)score);
    }
}
/* initializeState_DieFumi / _DieFall: the speeds from mDeathInfo, face the way it looks */
static void die_fall_begin(GM_CTX, gptr self, int fall) {
    FN(fall ? 0x800A16A0u : 0x800A1470u);
    cancel_carry(GM_PASS, self);
    vcall1(GM_PASS, self, 0x98);                                          /* removeCc */
    int16_t ay = gm_s16(self + 0x102);
    double z = R2F(28040);
    gm_set_u32(self + 0x274, 0);
    SF(self + 0xE8, LF(self + 0x414)); SF(self + 0xEC, LF(self + 0x418)); SF(self + 0xF0, z);
    SF(self + 0xF4, z); SF(self + 0xF8, LF(self + 0x41C)); SF(self + 0xFC, z);
    gm_set_u8(self + 0x45C, 0);
    gm_set_u8(self + 0x459, gm_u8(self + 0x430));
    SF(self + 0x11C, z); SF(self + 0x114, LF(self + 0x420));
    gm_set_u8(self + 0x348, ay < 0 ? 1 : 0);
    gm_set_u16(self + 0x102, gm_u16(BASE_ANGLE_Y + 2 * gm_u8(self + 0x348)));
    death_score(GM_PASS, self);
    SF(self + 0xB4, gm_u8(self + 0x391) == 1 ? R2F(28012) : R2F(28008));
}
/* initializeState_DieSmoke / _DieYoshiFumi: an effect at the centre, no more collisions */
static void die_effect_begin(GM_CTX, gptr self, int yoshi) {
    FN(yoshi ? 0x800A1AC0u : 0x800A1980u);
    GM_CALL(F_CENTER_POS, 2, f + 8, self);
    GM_CALL(F_CREATE_EFFECT, 5, yoshi ? 0x80313498u : 0x80313488u, 0, f + 8, 0, 0);   /* "Wm_mr_yoshistep" / "Wm_en_burst_m" */
    vcall1(GM_PASS, self, 0x98);
}
static void die_ice_vanish_begin(GM_CTX, gptr self) {
    FN(0x800A1A10);
    vcall1(GM_PASS, self, 0x98);
    death_score(GM_PASS, self);
}

/* ================================================================== death sounds */
static void sound_fire(GM_CTX, gptr self) { FN(0x800A1BB0); snd_emy(GM_PASS, self, 379, f + 8); }

/* ================================================================== d_enemy_state.cpp */
/* changeState(id): out of the Ice sub-state first */
static void change_state(GM_CTX, gptr self, gptr id) {
    FN(0x800A7DF0);
    gptr mgr = self + 0x394;
    gptr cur = vcall0(GM_PASS, mgr, 0x28, 1, 0);
    if (vcall0(GM_PASS, cur, 0x14, 2, STATE_ICE)) vcall0(GM_PASS, mgr, 0x34, 1, 0);   /* returnState */
    vcall0(GM_PASS, mgr, 0x18, 2, id);
}
static void ice_begin(GM_CTX, gptr self) {
    FN(0x800A7E90);
    GM_CALLR(0x800A7EACu, F_ICE_INIT, 1, self + 0x484);
    vcall1(GM_PASS, self, 0x22C);                                         /* createIceActor */
    gm_set_u32(self + 0x274, 0);
    vcall1(GM_PASS, self, 0x230);                                         /* setIceAnm */
    vcall1(GM_PASS, self, 0x98);                                          /* removeCc */
    if (GM_CALLR(0x800A7F00u, F_ICE_INSTANT, 2, self + 0x484, gm_u32(self + 0x4FC) & 0x10000)) gm_set_u32(self + 0x49C, 1);
    gm_set_u32(self + 0x490, 1);
}
static void ice_execute(GM_CTX, gptr self) {
    FN(0x800A7F40);
    int32_t r = (int32_t)GM_CALLR(0x800A7F64u, F_ICE_PROC, 1, self + 0x484);
    if (r == 3) { vcall1(GM_PASS, self, 0x234); vcall1(GM_PASS, self, 0x238); }      /* returnAnm_Ice, returnState_Ice */
    else if (r == 1) vcall1(GM_PASS, self, 0x9C);                                      /* reviveCc */
    else if (r == 0) {
        int32_t mode = (int32_t)gm_u32(self + 0x49C);
        if (mode == 0) return;
        GM_CALLR(0x800A7FD8u, F_ICE_BREAK_EFF, 1, self + 0x484);
        gptr obj = gm_u32(SND_OBJ_MAP);
        GM_CALLR(0x800A7FE8u, F_CVT_SND_POS, 2, f + 8, self + 0xAC);
        GM_CALLR(0x800A7FFCu, F_SND_MAP, 4, obj, 620, f + 8, 0);                        /* SE_OBJ_PNGN_ICE_BREAK */
        if (mode == 1) vcall1(GM_PASS, self, 0x148);
        else if (mode == 3) vcall1(GM_PASS, self, 0x14C);
    }
}

/* ================================================================== dEnCombo_c (the score of a combo) */
#define COMBO_DAMAGE  0x802F0508u        /* the plain score, by combo type */
#define COMBO_REGULAR 0x802F0514u        /* by count: 100, 200, ... 1-up */
#define COMBO_SHORT   0x802F0538u

/* ================================================================== hle entry points
   On in hle_funcs.txt: the 19 (+ getDamageScore) the test runs reach (frozen enemies breaking / vanishing, smoke,
   changeState, the state calls) and the 26 with empty bodies. (The sFStateVirtualID_c<dEn_c> copies are in gm_state_ids.c.) The rest of
   the death unit and dEnCombo_c (the hit callbacks, the death setters and states, the sounds) are
   in gm_d_enemy_core.c (stage 6 dol-enemy-core). */
#define A(i) GM_ARG(i)
GM_HLE(_vf120__5dEn_cFP13ActivePhysicsP13ActivePhysics) { GM_RET(0); }                                     /* ::hitCallback_Screw */
GM_HLE(_vf110__5dEn_cFP13ActivePhysicsP13ActivePhysics) { GM_RET(0); }                                     /* ::hitCallback_Rolling */
GM_HLE(collisionCat2_IceBall_15_YoshiIce__5dEn_cFP13ActivePhysicsP13ActivePhysics) { GM_RET(hit_ice(GM_PASS, A(0), A(2))); }     /* ::hitCallback_Ice */
GM_HLE(fn_800A0DC0) { death_smoke_other(GM_PASS, A(0), A(1), 0); }                                         /* ::setDeathInfo_Smoke */
GM_HLE(killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi) { death_fumi(GM_PASS, A(0), A(1), A(2), A(3)); }   /* ::setDeathInfo_Fumi */
GM_HLE(_vf148__5dEn_cFv) { death_ice(GM_PASS, A(0), 0); }                                                  /* ::setDeathInfo_IceBreak */
GM_HLE(_vf14C__5dEn_cFv) { death_ice(GM_PASS, A(0), 1); }                                                  /* ::setDeathInfo_IceVanish */
GM_HLE(fn_800A15F0) { }                                                                                    /* ::finalizeState_DieFumi */
GM_HLE(dieFall_Begin__5dEn_cFv) { die_fall_begin(GM_PASS, A(0), 1); }                                      /* ::initializeState_DieFall */
GM_HLE(dieFumi_End__5dEn_cFv) { }                                                                          /* ::finalizeState_DieFall (misnamed) */
GM_HLE(dieSmoke_Begin__5dEn_cFv) { die_effect_begin(GM_PASS, A(0), 0); }                                   /* ::initializeState_DieSmoke */
GM_HLE(dieSmoke_End__5dEn_cFv) { }
GM_HLE(dieSmoke_Execute__5dEn_cFv) { GM_CALL(F_DELETE_ACTOR, 2, A(0), 1); }
GM_HLE(dieIceVanish_Begin__5dEn_cFv) { die_ice_vanish_begin(GM_PASS, A(0)); }                              /* ::initializeState_DieIceVanish */
GM_HLE(dieIceVanish_End__5dEn_cFv) { }
GM_HLE(dieIceVanish_Execute__5dEn_cFv) { GM_CALL(F_DELETE_ACTOR, 2, A(0), 1); }
GM_HLE(dieYoshiFumi_End__5dEn_cFv) { }
GM_HLE(dieGoal_Begin__5dEn_cFv) { }                                                                        /* ::*State_DieGoal: nothing */
GM_HLE(dieGoal_End__5dEn_cFv) { }
GM_HLE(dieGoal_Execute__5dEn_cFv) { }
GM_HLE(dieOther_End__5dEn_cFv) { }
GM_HLE(dieOther_Execute__5dEn_cFv) { }
GM_HLE(_vf168__5dEn_cFv) { }                                                                               /* ::setDeathSound_Rolling */
/* d_enemy_state.cpp */
GM_HLE(doStateChange__5dEn_cFP12dStateBase_c) { change_state(GM_PASS, A(0), A(1)); }                       /* ::changeState */
GM_HLE(ice_Begin__5dEn_cFv) { ice_begin(GM_PASS, A(0)); }                                                  /* ::initializeState_Ice */
GM_HLE(ice_End__5dEn_cFv) { gm_set_u32(A(0) + 0x490, 0); }                                                 /* ::finalizeState_Ice */
GM_HLE(ice_Execute__5dEn_cFv) { ice_execute(GM_PASS, A(0)); }                                              /* ::executeState_Ice */
GM_HLE(_vf230__5dEn_cFv) { }                                                                               /* ::setIceAnm */
GM_HLE(_vf234__5dEn_cFv) { }                                                                               /* ::returnAnm_Ice */
GM_HLE(fn_800A8170) { GM_RET(GM_CALL(F_ICE_REMOVE, 1, A(0) + 0x484)); }                                    /* ::killIce */
GM_HLE(hitSpin_Begin__5dEn_cFv) { }                                                                        /* ::*State_HitSpin, _EatIn, _EatNow, _EatOut */
GM_HLE(hitSpin_End__5dEn_cFv) { }
GM_HLE(hitSpin_Execute__5dEn_cFv) { }
GM_HLE(eatIn_Begin__5dEn_cFv) { }
GM_HLE(eatIn_End__5dEn_cFv) { }
GM_HLE(eatNow_Begin__5dEn_cFv) { }
GM_HLE(eatNow_End__5dEn_cFv) { }
GM_HLE(eatNow_Execute__5dEn_cFv) { }
GM_HLE(eatOut_Begin__5dEn_cFv) { }
GM_HLE(eatOut_End__5dEn_cFv) { }
GM_HLE(eatOut_Execute__5dEn_cFv) { }
/* dEnCombo_c */
GM_HLE(getDamageScore__10dEnCombo_cCFv) { GM_RET(gm_u32(COMBO_DAMAGE + 4 * gm_u32(A(0)))); }
