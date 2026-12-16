/* gm_d_enemy_carry.c - dEnemyCarry_c, the base of enemies a player can pick up and throw
 * (d_enemy_carry.cpp, 0x8009EAF0-0x8009F5F0). Track B (gm.h, docs/DECOMP.md), instance 1.
 *
 * Decompiled against NSMBW-Decomp (source/dol/bases/d_enemy_carry.cpp) and checked against the
 * recompiled USA rev 2 code. initializeState_Throw stays recompiled (the 8-player
 * module, removed 2026-12-01, replaced it). Not decompiled: the static initialiser and its
 * two getters; the state-ID template copies are in gm_state_ids.c.
 *
 * dEnemyCarry_c (after dEn_c): +0x524 mWasDropped  +0x525 mThrowSpeed. Used from dActor_c /
 * dEn_c: +0x12C mCarryingFlags (1: release, 2: throw)  +0x130 mThrowDirection
 * +0x175 mCc attack  +0x178 mCc vs-kind  +0x1E7 mCc ami line  +0x2D1 mBc ami line  +0x2DC mRc
 * vtable (+0x60): +0x0D4 changeState, +0x280 setThrowSpeed, +0x284 setThrowChangeState,
 * +0x288 setPutOnChangeState. dAcPy_c: +0x1035 mAmiLayer. */
#include "gm.h"
#include "gm_nv.h"

#define LF(a)    ldfs(base, (a))
#define SF(a, d) stfs(base, (a), (d))
#define R2F(off) LF(ctx->r[2] - (off))
#define FN(a) GM_FN(a); gptr f = gm_frame_sp; (void)f      /* (gm.h: the PowerPC function's frame and prologue) */
#define VT(o, off) gm_u32(gm_u32((o) + 0x60) + (off))

#define STATE_THROW   0x80357B74u        /* dEnemyCarry_c::StateID_Throw */
#define DEATH_BG_IN   0x802F04E8u        /* setDeathInfo_CarryBgIn's literal, constant part */
#define AMI_LINE      0x8042BB18u        /* l_Ami_Line */
#define BASE_ANGLE_Y  0x8042C1A4u        /* l_base_angleY */
#define EN_MUKI       0x8042C1A0u        /* l_EnMuki (s8) */
#define VTABLE        0x803130F0u
#define F_EN_CT       0x80094E80u        /* dEn_c::dEn_c */
#define F_EN_DT       0x80095130u        /* dEn_c::~dEn_c */
#define F_FREE        0x80162920u        /* (operator delete, game heap) */
#define F_GET_PLAYER  0x8005F900u
#define F_CANCEL_CARRY 0x8012E510u
#define F_SET_RIDE    0x800D98F0u        /* dRc_c::setRide */
#define F_WALL_AND_BG 0x800963B0u        /* dEn_c::checkWallAndBg */

static gptr player(GM_CTX, gptr self) { return GM_CALL(F_GET_PLAYER, 1, (uint32_t)(int32_t)gm_s8(self + 0x38D)); }

/* ================================================================== hle entry points
   (dEnemyCarry_c's functions are in gm_d_enemy_core.c - stage 6 dol-enemy-core.) */
#define A(i) GM_ARG(i)
