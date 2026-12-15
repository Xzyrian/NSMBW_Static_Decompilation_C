/* gm_wm_enemy.c - dWmEnemy_c, the base of the world map's enemies (d_wm_enemy.cpp,
 * 0x800F7400-0x800F926C, with the unit's static object): the game's own class (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6). Its functions were partly in gm_wmc_worldmap.c (the
 * transliteration) and moved here.
 *
 * A dWmDemoActor_c (1,768 bytes) walking a dWmEnPath_c (+ 388) over the map's dWmConnect_c points:
 * a mode (exec / continue demo / BGM dance / lose / wait-walk, a table of member function
 * pointers), the walk to the next point (turn, then move until it arrives; stop or through
 * points), the chase of a walking player, the hits on the players, the cutscene commands (anger,
 * lose, star lose, BGM dance), the walk sound and effect, a dWmBgmSync_c (+ 1744) for the dance.
 * Most behaviour goes through its own virtual functions (+ 96's slots), which the enemies
 * (Goomba, Bros, Cheep, Piranha, Lakitu) override. Names from NSMBW-Decomp (d_wm_enemy.cpp /
 * .hpp), otherwise "(by use)".
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_unit.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- dWmEnemy_c (offsets in the actor) */
#define EN_SIZE             1768
#define EN_VTABLE           0x8031BF68u
#define AC_VTABLE           96
#define AC_PARAM            4           /* the actor's parameters: enemyNo (bits 0-3), startPoint (4-7) */
#define PARAM_MASK          0xFu
#define AC_POS              172
#define AC_SCALE            220
#define AC_SPEED_Y          236
#define AC_ANG_Y            258
#define AC_ANG3D_Y          264
#define AC_SPEED_F          268
#define AC_ACCEL_Y          276
#define AC_MAX_FALL         280
#define AC_VISIBLE          292         /* bool mVisible */
#define DA_HEAP             316
#define DA_MODEL            344
#define DA_SHADOW           356
#define EN_PATH             388         /* dWmEnPath_c mPath */
#define EN_PT_CURRENT       1672        /* mPath.mpCurrentPoint */
#define EN_PT_DIR1          1676
#define EN_PT_DIR2          1680
#define EN_PT_ADVANCE       1684
#define EN_NEXT_POINT       1688        /* mVec3_c mNextPoint */
#define EN_PREV_POINT       1700        /* mVec3_c mPrevPoint */
#define EN_DEMO_ANG_Y       1714        /* s16 mDemoAngle.y */
#define EN_ARRIVED          1718        /* bool mArrivedAtTarget */
#define EN_WALK             1719        /* bool mEnWalk */
#define EN_POINT_TYPE       1720        /* 0 stop, 1 through */
#define EN_ROTATE_TIMER     1724
#define EN_UNK_DATA         1728        /* the enemy's parameter block */
#define EN_PROC             1732        /* PROC_TYPE_e mCurrProc */
#define EN_WAIT_TIMER       1736
#define EN_DEMO_CONTINUE    1740
#define EN_BGM_SYNC         1744        /* dWmBgmSync_c * */
#define EN_BGM_DANCE        1748
#define EN_NOT_ANGER        1752        /* bool */
#define EN_SE_ID            1756
#define EN_EF_ID            1760
#define EN_HIT_PLAYER       1764        /* bool */
#define PP_INDEX            4           /* dWmPathPoint_s */
#define PP_POINT            8
#define PT_POS              12          /* (dWmConnect_c's Point_s: the position) */
#define EN_INFO_DIR         40          /* (dInfo_c::enemy_s at sp + 32: + 8 the walk direction) */
#define UNK_SCALE           4           /* (the parameter block: the scale) */
#define UNK_BGM_SYNC        88          /* s16 [2] */
#define PROC_EXEC           0
#define PROC_DEMO_CONTINUE  1
#define PROC_BGM_DANCE      2
#define PROC_LOSE           3
#define PROC_WAIT_WALK      4
#define PROC_TBL            0x802F33CCu /* the modes' member function pointers (12 bytes each) */
#define PTMF_SIZE           12
/* the virtual functions (vtable slots) */
#define VT_PROCESS_CUT      96
#define VT_GET_INDEX        112
#define VT_INIT_WALK        124
#define VT_DO_WALK          128
#define VT_INIT_ANGER       132
#define VT_PROC_ANGER       136
#define VT_INIT_LOSE        140
#define VT_PROC_LOSE        144
#define VT_PROC_LOSE_END    148
#define VT_INIT_STAR_LOSE   152
#define VT_PROC_STAR_LOSE   156
#define VT_INIT_BGM_DANCE   160
#define VT_PROC_BGM_DANCE   164
#define VT_POINT_OFFSET     172
#define VT_WAIT_ANGLE       176
#define VT_WALK_ANM_RATE    180
#define VT_SET_WALK_ANM     184
#define VT_HIT_WAIT_PLAYER  188
#define VT_START_POINT      192
#define VT_VFC4             196
#define VT_CALC             200
#define VT_CALC_EFFECT      204
#define VT_WALK_SE_ID       208
#define VT_PLAYER_COMING    212
#define VT_RANDOM_WALK      216
#define VT_RANDOM_MOVE      220
#define VT_CHANGE_DIR_RATE  224
#define VT_MOVE_RATE        228
#define VT_WALK_WAIT_FRAME  232
#define VT_POST_WAIT_WALK   236
#define VT_UPDATE_BGM_ANM   240
#define VT_TERRITORY        120
#define VT_WAIT_WALK_END    244
#define AC_MTX              124
#define WALK_WAIT_FRAME     20
#define CHANGE_DIR_RATE     50
#define MOVE_RATE           100
#define ACTOR_MAP_ENEMY     3
/* the unit's static object */
#define EN_STATIC           0x8031BED8u
#define EN_STATIC_REC       0x80373CF0u
#define EN_STATIC_P         0x8042A158u /* (r13 - 21800) */
#define EN_STATIC_DTOR      0x800F9250u
#define OBJ_INIT_12         0x8042CF6Cu
#define OBJ_INIT_G          0x8042CF84u
static const uint32_t en_static_f[3] = { 0x8042CFE8u, 0x8042CFECu, 0x8042CFF0u };   /* (r2 - 24728 ..) */
#define VT_DELETE           8           /* (a plain object's deleting destructor) */
#define BS_VT_EXECUTE       12          /* dWmBgmSync_c's execute */
#define BS_SIZE             28
#define BS_VTABLE           0x803214B0u
#define BS_04               4
#define BS_08               8
#define BS_BEAT             12          /* u8 (m_0c: a beat) */
#define BS_DANCE            13          /* u8 (m_0d) */
#define BS_0E               14
#define BS_VALUES           24          /* s16 * (m_18) */
/* ---- other classes */
#define SDA                 0x8042F680u
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance (r13 - 22276) */
#define INFO_COURSE         84          /* (m_54: the course played) */
#define WORLD_NO            0x8042A24Du /* dScWMap_c::m_WorldNo (r13 - 21555) */
#define SCENE_NO            0x8042A24Eu /* dScWMap_c::m_SceneNo (r13 - 21554) */
#define PREV_WORLD_NO       0x80429045u /* dScWMap_c::m_PrevWorldNo (r13 - 26171) */
#define PREV_SCENE_NO       0x80429046u /* dScWMap_c::m_PrevSceneNo (r13 - 26170) */
#define WM_MAP_P            0x8042A18Cu /* daWmMap_c::m_instance (r13 - 21748) */
#define WM_MAP_CUR          13196       /* (currIdx) */
#define WM_MAP_CONNECT      (0x60000 - 14348)   /* dWmConnect_c mWmConnect[] */
#define CN_SIZE             16136
#define CS_SEQ_MNG_P        0x8042A1ACu /* dCsSeqMng_c::ms_instance */
#define CS_FIRST            356         /* (m_164: the command's first frame) */
#define CUT_87              87          /* (a command that runs the enemies even when they don't) */
#define VEC_ZERO            0x80377DC8u /* mVec3_c::Zero */
#define COURSE_KINOKO_START 4           /* (dWmLib's course types that keep the enemies still) */
#define COURSE_PEACH        6
#define COURSE_STILL_FIRST  9           /* (9-11: invalid, Toad house, cannon) */
#define COURSE_STILL_SPAN   2
#define RESULT_NONE         0
#define RESULT_9            9
#define I2F_HI              0x43300000u
#define CUT_NONE_ID         0xFFFFFFFFu /* dCsSeqMng_c::CUTSCENE_CMD_NONE */

#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))
#define STFS(a, n)  stfs(base, (a), F(n))
#define F(n)        ctx->f[n].d
#define FU(n)       ctx->f[n].u
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))
#define FMR(d, s)   (FU(d) = FU(s))

/* a call through the object's vtable at off (+ 96 the actor's, + 0 a plain object's); tail: as b */
static void en_vcall(GM_CTX, uint32_t ra, uint32_t off, uint32_t slot) {
    R(12) = gm_u32(R(3) + off); R(12) = gm_u32(R(12) + slot); ctx->ctr = R(12);
    ctx->lr = ra; ppc_call_indirect(ctx, base, ctx->ctr);
}
static void en_vtail(GM_CTX, uint32_t slot) {
    R(12) = gm_u32(R(3) + AC_VTABLE); R(12) = gm_u32(R(12) + slot); ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
#define VCALL(ra, slot)     en_vcall(GM_PASS, (ra), AC_VTABLE, (slot))

/* ================================================================== create / destroy */
/* 0x800F7400 dWmEnemy::isEnemyWalk(): back from a course of this map (not a Toad house, the
   start, the castle of Peach, a cannon), with a result */
static void en_isEnemyWalk(GM_CTX) {
    I2_FN(0x800F7400u);
    R(3) = gm_u32(INFO_P); R(3) = gm_u32(R(3) + INFO_COURSE);
    BL(0x800F741Cu, hle_GetCourseTypeFromCourseNo__6dWmLibFi);
    R(4) = gm_u8(WORLD_NO); NV_R(31, R(3)); R(0) = gm_u8(PREV_WORLD_NO);
    int ok = CMPU(R(4), R(0)) == 0;
    if (ok) { R(3) = gm_u8(SCENE_NO); R(0) = gm_u8(PREV_SCENE_NO); ok = CMPU(R(3), R(0)) == 0; }
    if (ok) { BL(0x800F7444u, hle_GetCurrentPlayResultStatus__6dWmLibFv); ok = CMPS(R(3), RESULT_NONE) != 0; }
    if (ok) { BL(0x800F7450u, hle_GetCurrentPlayResultStatus__6dWmLibFv); ok = CMPS(R(3), RESULT_9) != 0; }
    if (ok) { R(0) = R(31) - COURSE_STILL_FIRST; ok = CMPU(R(0), COURSE_STILL_SPAN) > 0; }
    if (ok) ok = CMPS(R(31), COURSE_KINOKO_START) != 0;
    if (ok) ok = CMPS(R(31), COURSE_PEACH) != 0;
    R(3) = ok ? 1 : 0;
}
/* 0x800F74A0 ~dWmEnemy_c() (deleting): the BGM sync deleted, the path, the demo actor's parts */
static void en_dtor(GM_CTX) {
    I2_FN(0x800F74A0u);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(4)); NV_R(30, R(3));
    if (!none) {
        R(0) = gm_u32(R(3) + EN_BGM_SYNC); R(4) = EN_VTABLE; gm_set_u32(R(3) + AC_VTABLE, R(4));
        if (CMPS(R(0), 0) != 0) { R(3) = R(0); R(4) = 1; en_vcall(GM_PASS, 0x800F74F8u, 0, VT_DELETE); }
        R(3) = R(30) + EN_PATH; R(4) = 0xFFFFFFFFu; BL(0x800F7504u, hle_fn_800F7020);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + DA_MODEL; R(4) = 0xFFFFFFFFu; BL(0x800F7518u, hle_fn_8016A340);
            R(3) = R(30) + DA_HEAP; R(4) = 0xFFFFFFFFu; BL(0x800F7524u, hle_fn_8016A780);
            R(3) = R(30); R(4) = 0; BL(0x800F7530u, hle_fn_800F2770);
        }
        if (CMPS(R(31), 0) > 0) { R(3) = R(30); BL(0x800F7540u, hle__Z17FreeFromGameHeap1Pv); }
    }
    R(3) = R(30);
}
/* 0x800F7560 initializeBase(names, count, cyclic): the path over the map's points (count < 0:
   the map's node count), the start point and position, walking or not, the BGM sync, the scale */
static void en_initializeBase(GM_CTX) {
    I2_FN(0x800F7560u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + AC_PARAM); NV_R(31, R(3)); NV_R(26, R(4)); NV_R(29, gm_u32(WM_MAP_P)); NV_R(27, R(5)); NV_R(28, R(6));
    R(3) = gm_u32(INFO_P); R(5) = R(0) & PARAM_MASK; R(4) = gm_u8(WORLD_NO); R(6) = sp + 32;
    BL(0x800F75A0u, hle_GetMapEnemyInfo__7dInfo_cFiiRQ27dInfo_c7enemy_s);
    R(0) = gm_u32(R(29) + WM_MAP_CUR);
    const int neg = CMPS(R(27), 0) < 0;
    R(3) = R(29) + 0x60000u; R(0) = (uint32_t)((int32_t)R(0) * CN_SIZE); R(3) += R(0); NV_R(30, R(3) - 14348);
    if (neg) {
        R(0) = gm_u32(R(31) + AC_PARAM); R(3) = R(29); R(4) = R(0) & PARAM_MASK;
        BL(0x800F75CCu, hle_GetNodeCount__9daWmMap_cFi); NV_R(27, R(3));
    }
    R(8) = gm_u32(sp + EN_INFO_DIR); R(4) = R(26); R(5) = R(27); R(6) = R(30); R(7) = R(28); R(3) = R(31) + EN_PATH;
    BL(0x800F75ECu, hle_fn_800F7060);
    R(3) = R(31); VCALL(0x800F7600u, VT_START_POINT);
    R(4) = R(3); R(3) = R(31) + EN_PATH; BL(0x800F760Cu, hle_fn_800F71A0);
    R(4) = gm_u32(R(31) + EN_PT_CURRENT); R(3) = R(30); R(4) = gm_u32(R(4) + PP_POINT);
    BL(0x800F761Cu, hle_GetPointFromIndex__12dWmConnect_cFi);
    R(12) = gm_u32(R(31) + AC_VTABLE); NV_R(29, R(3)); R(5) = gm_u32(R(31) + EN_PT_CURRENT); R(4) = R(31);
    R(12) = gm_u32(R(12) + VT_POINT_OFFSET); R(3) = sp + 8; R(5) = gm_u32(R(5) + PP_INDEX); ctx->ctr = R(12);
    ctx->lr = 0x800F7640u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(4) = sp + 8;                              /* (point + offset, as paired singles) */
    psq_l(ctx, base, 0, R(29) + PT_POS, 0, 0); psq_l(ctx, base, 1, R(4), 0, 0);
    R(3) = sp + 20; NV_R(30, 0);
    { double a_ = frsp(F(0) + F(1)), b_ = frsp(ctx->ps1[0] + ctx->ps1[1]); F(3) = a_; ctx->ps1[3] = b_; }
    psq_l(ctx, base, 0, R(29) + PT_POS + 8, 1, 0); psq_l(ctx, base, 1, R(4) + 8, 1, 0);
    psq_st(ctx, base, 3, R(3), 0, 0);
    { double a_ = frsp(F(0) + F(1)), b_ = frsp(ctx->ps1[0] + ctx->ps1[1]); F(3) = a_; ctx->ps1[3] = b_; }
    LFS(2, sp + 20); psq_st(ctx, base, 3, R(3) + 8, 1, 0); LFS(1, sp + 24); LFS(0, sp + 28);
    STFS(R(31) + AC_POS, 2); STFS(R(31) + AC_POS + 4, 1); STFS(R(31) + AC_POS + 8, 0);
    BL(0x800F7688u, hle_fn_800F7400);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + AC_PARAM); R(3) = gm_u8(WORLD_NO); R(4) = R(0) & PARAM_MASK;
        BL(0x800F76A0u, hle_getEnemyRevivalCount__6dWmLibFii);
        if (CMPS(R(3), 0) == 0) NV_R(30, 1);
    }
    gm_set_u8(R(31) + EN_WALK, (uint8_t)R(30));
    R(3) = R(31); BL(0x800F76B8u, hle_fn_800F81F0);
    R(3) = BS_SIZE; BL(0x800F76C0u, __nw__FUl_802B9210);
    if (CMPS(R(3), 0) != 0) {                   /* dWmBgmSync_c() */
        R(4) = BS_VTABLE; R(0) = 0;
        gm_set_u32(R(3), R(4)); gm_set_u32(R(3) + BS_04, R(0)); gm_set_u32(R(3) + BS_08, R(0));
        gm_set_u8(R(3) + BS_BEAT, 0); gm_set_u8(R(3) + BS_DANCE, 0); gm_set_u8(R(3) + BS_0E, 0); gm_set_u32(R(3) + BS_VALUES, R(0));
    }
    R(6) = gm_u32(R(31) + EN_UNK_DATA); R(5) = 0xFFFFFFFFu; gm_set_u32(R(31) + EN_BGM_SYNC, R(3)); R(4) = 1;
    R(7) = R(6) + UNK_BGM_SYNC; R(0) = 0; gm_set_u32(R(3) + BS_VALUES, R(7)); R(11) = sp + 80;
    R(6) = (uint32_t)(int32_t)gm_s16(R(6) + UNK_BGM_SYNC); R(6) -= 1; gm_set_u32(R(3) + BS_04, R(6));
    R(6) = (uint32_t)(int32_t)gm_s16(R(7) + 2); gm_set_u32(R(3) + BS_08, R(6));
    gm_set_u32(R(31) + EN_SE_ID, R(5)); R(3) = gm_u32(R(31) + EN_UNK_DATA); gm_set_u32(R(31) + EN_EF_ID, R(5));
    gm_set_u8(R(31) + EN_NOT_ANGER, (uint8_t)R(4));
    LFS(0, R(3) + UNK_SCALE); STFS(R(31) + AC_SCALE, 0); STFS(R(31) + AC_SCALE + 4, 0); STFS(R(31) + AC_SCALE + 8, 0);
    gm_set_u8(R(31) + EN_ARRIVED, (uint8_t)R(4)); gm_set_u8(R(31) + EN_HIT_PLAYER, (uint8_t)R(0));
}
/* 0x800F7770 getPointOffset(index): mVec3_c::Zero (the result at r3) */
static void en_getPointOffset(GM_CTX) {
    R(5) = 0x80370000u; R(4) = VEC_ZERO; LFS(2, VEC_ZERO); LFS(0, R(4) + 8); LFS(1, R(4) + 4);
    STFS(R(3) + 4, 1); STFS(R(3), 2); STFS(R(3) + 8, 0);
}

/* ================================================================== the modes */
/* 0x800F77A0 execute(): the BGM sync, the cutscene command, the mode (when it may run), the
   effect and the rest of the frame */
static void en_execute(GM_CTX) {
    I2_FN(0x800F77A0u);
    NV_R(30, R(3)); R(0) = gm_u32(R(3) + EN_BGM_SYNC);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(0); en_vcall(GM_PASS, 0x800F77D8u, 0, BS_VT_EXECUTE);
        R(3) = gm_u32(R(30) + EN_BGM_SYNC); R(0) = gm_u8(R(3) + BS_BEAT);
        if (CMPS(R(0), 0) != 0) { R(3) = R(30); VCALL(0x800F77FCu, VT_UPDATE_BGM_ANM); }
    }
    NV_R(31, gm_u32(CS_SEQ_MNG_P)); R(3) = R(31);
    BL(0x800F7808u, hle_GetCutName__11dCsSeqMng_cFv);
    R(4) = R(3); R(3) = R(30); R(5) = gm_u8(R(31) + CS_FIRST);
    VCALL(0x800F7824u, VT_PROCESS_CUT);
    R(3) = R(30); BL(0x800F782Cu, hle_fn_800F8B70);
    int run = CMPS(R(3), 0) != 0;
    if (!run) { R(3) = gm_u32(CS_SEQ_MNG_P); BL(0x800F783Cu, hle_GetCutName__11dCsSeqMng_cFv); run = CMPS(R(3), CUT_87) == 0; }
    if (run) {
        R(0) = gm_u32(R(30) + EN_PROC); R(4) = PROC_TBL; R(3) = R(30); R(0) = (uint32_t)((int32_t)R(0) * PTMF_SIZE);
        R(12) = R(4) + R(0); BL(0x800F7860u, __ptmf_scall_802DCBFC);
    }
    R(3) = R(30); VCALL(0x800F7878u, VT_CALC_EFFECT);
    R(3) = R(30); VCALL(0x800F788Cu, VT_CALC);
    R(3) = 1;
}
/* 0x800F78F0 mode_exec(): the BGM dance on its beat (when not angry), else the chase */
static void en_mode_exec(GM_CTX) {
    I2_FN(0x800F78F0u);
    NV_R(31, R(3)); BL(0x800F7908u, hle_fn_800F8B70);
    int dance = CMPS(R(3), 0) != 0;
    if (dance) { R(0) = gm_u8(R(31) + EN_NOT_ANGER); dance = CMPS(R(0), 0) != 0; }
    if (dance) { R(3) = gm_u32(R(31) + EN_BGM_SYNC); R(0) = gm_u8(R(3) + BS_DANCE); dance = CMPS(R(0), 0) != 0; }
    if (dance) { R(3) = R(31); BL(0x800F7934u, hle_fn_800F7A20); return; }
    R(3) = R(31); BL(0x800F7940u, hle_fn_800F8C80);
    if (CMPS(R(3), 0) != 0) { R(3) = R(31); BL(0x800F7950u, hle_fn_800F7AE0); }
}
/* 0x800F7970 init_lose() */
static void en_init_lose(GM_CTX) {
    I2_FN(0x800F7970u);
    NV_R(31, R(3)); VCALL(0x800F7994u, VT_INIT_STAR_LOSE);
    R(0) = PROC_LOSE; gm_set_u32(R(31) + EN_PROC, R(0));
}
/* 0x800F79C0 mode_lose(): hidden when the star lose ends */
static void en_mode_lose(GM_CTX) {
    I2_FN(0x800F79C0u);
    NV_R(31, R(3)); VCALL(0x800F79E4u, VT_PROC_STAR_LOSE);
    if (CMPS(R(3), 0) != 0) { R(0) = 0; gm_set_u8(R(31) + AC_VISIBLE, 0); }
}
/* 0x800F7A20 init_bgmDance() */
static void en_init_bgmDance(GM_CTX) {
    R(4) = PROC_BGM_DANCE; R(0) = 1; gm_set_u32(R(3) + EN_PROC, R(4)); gm_set_u32(R(3) + EN_BGM_DANCE, R(0));
    en_vtail(GM_PASS, VT_INIT_BGM_DANCE);
}
/* 0x800F7A50 mode_bgmDance() */
static void en_mode_bgmDance(GM_CTX) {
    I2_FN(0x800F7A50u);
    NV_R(31, R(3)); VCALL(0x800F7A74u, VT_PROC_BGM_DANCE);
    if (CMPS(R(3), 0) != 0) { R(3) = R(31); BL(0x800F7A84u, hle_fn_800F78E0); }
}
/* 0x800F7AB0 init_DemoContinue() */
static void en_init_DemoContinue(GM_CTX) {
    R(5) = PROC_DEMO_CONTINUE; R(4) = 2; R(0) = 10;
    gm_set_u32(R(3) + EN_PROC, R(5)); gm_set_u32(R(3) + EN_DEMO_CONTINUE, R(4)); gm_set_u32(R(3) + EN_WAIT_TIMER, R(0));
}
/* 0x800F7AE0 init_waitWalk() */
static void en_init_waitWalk(GM_CTX) {
    I2_FN(0x800F7AE0u);
    R(0) = PROC_WAIT_WALK; NV_R(31, R(3)); gm_set_u32(R(3) + EN_PROC, R(0));
    VCALL(0x800F7B0Cu, VT_WALK_WAIT_FRAME);
    R(3) = (uint32_t)(int32_t)(int16_t)R(3); R(0) = R(3) + 1; gm_set_u32(R(31) + EN_WAIT_TIMER, R(0));
}
/* 0x800F7B40 mode_waitWalk(): the wait (at its last frame the direction, random or not, and the
   walk's start), then the walk; at its end back to exec unless a player still walks */
static void en_mode_waitWalk(GM_CTX) {
    I2_FN(0x800F7B40u);
    NV_R(31, R(3)); R(0) = gm_u8(R(3) + EN_HIT_PLAYER);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(3) + EN_WAIT_TIMER);
    if (CMPS(R(0), 0) > 0) {
        if (CMPS(R(0), 1) == 0) {
            VCALL(0x800F7B84u, VT_RANDOM_MOVE);
            gm_set_u8(R(31) + EN_PT_ADVANCE, (uint8_t)R(3)); R(3) = R(31);
            VCALL(0x800F7B9Cu, VT_RANDOM_WALK);
            if (CMPS(R(3), 0) != 0) { R(0) = gm_u32(R(31) + EN_PT_DIR1); gm_set_u32(R(31) + EN_PT_DIR2, R(0)); }
            if (CMPS(R(3), 0) != 0) { R(0) = gm_u32(R(31) + EN_PT_DIR1); R(0) = cntlzw(R(0)); R(0) = i2_rotl(R(0), 27) & 0x7FFFFFFu; }
            else R(0) = gm_u32(R(31) + EN_PT_DIR1);
            gm_set_u32(R(31) + EN_PT_DIR1, R(0)); R(3) = R(31);
            VCALL(0x800F7BE0u, VT_INIT_WALK);
        }
        R(3) = gm_u32(R(31) + EN_WAIT_TIMER); R(0) = R(3) - 1; gm_set_u32(R(31) + EN_WAIT_TIMER, R(0));
        return;
    }
    VCALL(0x800F7C00u, VT_DO_WALK);
    if (CMPS(R(3), 0) == 0) return;
    R(0) = gm_u32(R(31) + EN_PROC);
    if (CMPS(R(0), PROC_WAIT_WALK) != 0) return;
    R(0) = gm_u8(R(31) + EN_HIT_PLAYER);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31); VCALL(0x800F7C34u, VT_POST_WAIT_WALK);
        R(0) = gm_u32(R(31) + EN_PT_DIR2); R(3) = 1; gm_set_u8(R(31) + EN_PT_ADVANCE, (uint8_t)R(3)); gm_set_u32(R(31) + EN_PT_DIR1, R(0));
    }
    BL(0x800F7C48u, hle_checkWalkPlayers__12daWmPlayer_cFv);
    if (CMPS(R(3), 0) == 0) { R(3) = R(31); BL(0x800F7C58u, hle_fn_800F78E0); }
}

/* ================================================================== the walk */
#define F_ACCEL_WALK        0x8042CFD0u /* -5.0f (r2 - 24752) */
#define F_FALL_WALK         0x8042CFD4u /* -10.0f */
#define F_ZERO              0x8042CFD8u /* 0.0f */
#define F_ONE               0x8042CFDCu /* 1.0f */
#define SE_P                0x8042A27Cu /* dWmSeManager_c::m_pInstance (r13 - 21508) */
#define ADD_ANGLE_SCALE     10          /* sLib::addCalcAngle(&a, target, 10, 0x2000, 0x400) */
#define ADD_ANGLE_MAX       8192
#define ADD_ANGLE_MIN       1024
#define AC_ANG              256         /* mAng3_c mAngle (x, y, z) */
#define AC_ANG3D            262         /* mAng3_c mAngle3D */
#define POINT_STOP          0
#define POINT_THROUGH       1
/* 0x800F7CA0 initWalk(float speed): to the next point (turned to it), stop or through */
static void en_initWalk(GM_CTX) {
    I2_FN(0x800F7CA0u);
    gptr sp = gm_frame_sp;
    FMR(31, 1); NV_R(30, R(3)); R(4) = R(30); R(3) = sp + 32;
    BL(0x800F7CD0u, hle_fn_800F8050);
    LFS(0, sp + 32); NV_R(31, 0); STFS(R(30) + EN_NEXT_POINT, 0); R(4) = R(30); LFS(4, R(30) + AC_POS); R(3) = sp + 20;
    LFS(0, sp + 36); STFS(R(30) + EN_NEXT_POINT + 4, 0); LFS(3, R(30) + AC_POS + 4); LFS(5, sp + 40); LFS(2, R(30) + AC_POS + 8);
    LFS(1, F_ACCEL_WALK); LFS(0, F_FALL_WALK);
    STFS(R(30) + EN_NEXT_POINT + 8, 5); STFS(R(30) + EN_PREV_POINT, 4); STFS(R(30) + EN_PREV_POINT + 4, 3); STFS(R(30) + EN_PREV_POINT + 8, 2);
    STFS(R(30) + AC_SPEED_F, 31); STFS(R(30) + AC_ACCEL_Y, 1); STFS(R(30) + AC_MAX_FALL, 0); gm_set_u8(R(30) + EN_ARRIVED, (uint8_t)R(31));
    BL(0x800F7D28u, hle_fn_800F8050);
    LFS(2, sp + 28); LFS(0, R(30) + AC_POS + 8); LFS(1, sp + 20); FS(2, F(2) - F(0)); LFS(0, R(30) + AC_POS); LFS(3, sp + 24);
    FS(1, F(1) - F(0)); LFS(0, R(30) + AC_POS + 4); STFS(sp + 16, 2); FS(0, F(3) - F(0)); STFS(sp + 8, 1); STFS(sp + 12, 0);
    BL(0x800F7D5Cu, hle_fn_801611C0);
    gm_set_u16(R(30) + EN_DEMO_ANG_Y, (uint16_t)R(3)); R(3) = R(30);
    BL(0x800F7D68u, hle_fn_800F8730);
    if (CMPS(R(3), 0) != 0) { R(0) = POINT_THROUGH; gm_set_u32(R(30) + EN_POINT_TYPE, R(0)); }
    else gm_set_u32(R(30) + EN_POINT_TYPE, R(31));
}
/* the actor's mAngle = mAngle3D (three halfwords) */
static void en_angle_copy(GM_CTX, int a, int b, int c) {
    R(a) = (uint32_t)(int32_t)gm_s16(R(31) + AC_ANG3D); R(b) = (uint32_t)(int32_t)gm_s16(R(31) + AC_ANG3D + 2);
    R(c) = (uint32_t)(int32_t)gm_s16(R(31) + AC_ANG3D + 4);
    gm_set_u16(R(31) + AC_ANG, (uint16_t)R(a)); gm_set_u16(R(31) + AC_ANG + 2, (uint16_t)R(b)); gm_set_u16(R(31) + AC_ANG + 4, (uint16_t)R(c));
}
/* 0x800F7DA0 doWalk(): turn to the next point, then walk to it (the walk sound, the animation,
   the hits on the players); at it: stop (turn to the wait angle) or go on (through) */
static void en_doWalk(GM_CTX) {
    I2_FN(0x800F7DA0u);
    NV_R(31, R(3)); R(0) = gm_u8(R(3) + EN_ARRIVED);
    if (CMPS(R(0), 0) == 0) {
        R(4) = (uint32_t)(int32_t)gm_s16(R(3) + EN_DEMO_ANG_Y); R(0) = (uint32_t)(int32_t)gm_s16(R(3) + AC_ANG3D_Y);
        if (CMPS(R(4), R(0)) != 0) {
            R(5) = ADD_ANGLE_SCALE; R(6) = ADD_ANGLE_MAX; R(7) = ADD_ANGLE_MIN; R(3) += AC_ANG3D_Y;
            BL(0x800F7DE8u, hle_fn_8015F200);
            en_angle_copy(GM_PASS, 4, 3, 0);    /* (turning: on to the arrival test) */
        } else {
            R(0) = gm_u32(R(3) + EN_SE_ID);
            if (CMPS(R(0), 0) < 0) {
                R(12) = gm_u32(R(3) + AC_VTABLE); NV_R(30, gm_u32(SE_P)); R(12) = gm_u32(R(12) + VT_WALK_SE_ID); ctx->ctr = R(12);
                ctx->lr = 0x800F7E24u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = gm_u32(R(31) + AC_PARAM); R(4) = R(3); R(3) = R(30); R(6) = R(31) + AC_POS; R(7) = R(0) & PARAM_MASK; R(5) = 0;
                R(7) += 1; R(8) = 1;
                BL(0x800F7E48u, hle_playSound__14dWmSeManager_cFiiRC7mVec3_cii);
                gm_set_u32(R(31) + EN_SE_ID, R(3));
            }
            R(3) = R(31); VCALL(0x800F7E60u, VT_WALK_ANM_RATE);
            R(3) = R(31); VCALL(0x800F7E74u, VT_SET_WALK_ANM);
            R(3) = R(31); BL(0x800F7E7Cu, hle_fn_8006CC00);
            R(3) = R(31); BL(0x800F7E84u, hle_UpdateObjectPosBasedOnSpeedValues_real);
            R(3) = R(31); R(4) = R(31) + EN_PREV_POINT; R(5) = R(31) + EN_NEXT_POINT; R(6) = 0xFFFFFFFFu;
            BL(0x800F7E98u, hle_fn_800F6CD0);
            R(3) = R(31); NV_R(30, 0); BL(0x800F7EA4u, hle_fn_800F8F70);
            if (CMPS(R(3), 0) != 0) NV_R(30, 1);
            R(0) = gm_u8(R(31) + EN_ARRIVED);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31); R(4) = R(31) + EN_PREV_POINT; R(5) = R(31) + EN_NEXT_POINT;
                BL(0x800F7ECCu, hle_fn_800F6500);
                if (CMPS(R(3), 0) != 0) {           /* (arrived: at the point, updatePathInfo(stop)) */
                    R(0) = gm_u32(R(31) + EN_POINT_TYPE); R(3) = 0;
                    if (CMPS(R(0), POINT_THROUGH) == 0) R(3) = 1;
                    LFS(3, R(31) + EN_NEXT_POINT); R(0) = cntlzw(R(3)); LFS(2, R(31) + EN_NEXT_POINT + 4); R(5) = 1;
                    LFS(1, R(31) + EN_NEXT_POINT + 8); R(3) = R(31); LFS(0, F_ZERO); R(4) = i2_rotl(R(0), 27) & 0x7FFFFFFu;
                    STFS(R(31) + AC_POS, 3); STFS(R(31) + AC_POS + 4, 2); STFS(R(31) + AC_POS + 8, 1); STFS(R(31) + AC_SPEED_F, 0);
                    gm_set_u8(R(31) + EN_ARRIVED, (uint8_t)R(5));
                    BL(0x800F7F20u, hle_fn_800F8980);
                }
            }
            if (CMPS(R(30), 0) != 0) { R(3) = 1; return; }
        }
    }
    /* (arrived) */
    R(0) = gm_u8(R(31) + EN_ARRIVED);
    if (CMPS(R(0), 0) == 0) { R(3) = 0; return; }
    R(12) = gm_u32(R(31) + AC_VTABLE); R(3) = R(31); LFS(1, F_ONE); R(12) = gm_u32(R(12) + VT_SET_WALK_ANM); ctx->ctr = R(12);
    ctx->lr = 0x800F7F54u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u32(R(31) + EN_POINT_TYPE);
    if (CMPS(R(0), POINT_STOP) == 0) {
        R(3) = R(31); BL(0x800F7F68u, hle_fn_800F8A80);
        R(3) = R(31); VCALL(0x800F7F7Cu, VT_WAIT_ANGLE);
        R(0) = R(3); gm_set_u16(R(31) + EN_DEMO_ANG_Y, (uint16_t)R(3)); R(3) = R(31) + AC_ANG3D_Y; R(5) = ADD_ANGLE_SCALE;
        R(4) = (uint32_t)(int32_t)(int16_t)R(0); R(6) = ADD_ANGLE_MAX; R(7) = ADD_ANGLE_MIN;
        BL(0x800F7F9Cu, hle_fn_8015F200);
    } else {
        R(0) = (uint32_t)(int32_t)gm_s16(R(31) + EN_DEMO_ANG_Y); gm_set_u16(R(31) + AC_ANG3D_Y, (uint16_t)R(0));
    }
    R(3) = (uint32_t)(int32_t)gm_s16(R(31) + EN_DEMO_ANG_Y); R(0) = (uint32_t)(int32_t)gm_s16(R(31) + AC_ANG3D_Y);
    R(5) = (uint32_t)(int32_t)gm_s16(R(31) + AC_ANG3D); R(4) = (uint32_t)(int32_t)gm_s16(R(31) + AC_ANG3D_Y);
    const int same = CMPS(R(3), R(0)) == 0;
    R(0) = (uint32_t)(int32_t)gm_s16(R(31) + AC_ANG3D + 4);
    gm_set_u16(R(31) + AC_ANG, (uint16_t)R(5)); gm_set_u16(R(31) + AC_ANG + 2, (uint16_t)R(4)); gm_set_u16(R(31) + AC_ANG + 4, (uint16_t)R(0));
    if (!same) { R(3) = 0; return; }
    R(0) = gm_u32(R(31) + EN_POINT_TYPE);
    if (CMPS(R(0), POINT_THROUGH) == 0) { R(3) = R(31); VCALL(0x800F7FF0u, VT_INIT_WALK); R(3) = 0; return; }
    R(3) = 1;
}
/* the map's current dWmConnect_c (r5 the map, into register d) */
static void en_connect(GM_CTX, int d, int t) {
    R(0) = gm_u32(R(5) + WM_MAP_CUR); R(t) = R(5) + 0x60000u; R(0) = (uint32_t)((int32_t)R(0) * CN_SIZE);
    R(t) += R(0); R(d) = R(t) - 14348;
}
/* the point's position + getPointOffset(index) into the vector at r (the offset at sp + 8) */
static void en_point_plus_offset(GM_CTX, gptr sp, int pt, int r) {
    R(4) = sp + 8;
    psq_l(ctx, base, 0, R(pt) + PT_POS, 0, 0); psq_l(ctx, base, 1, R(4), 0, 0);
    R(3) = sp + 20;
    { double a_ = frsp(F(0) + F(1)), b_ = frsp(ctx->ps1[0] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    psq_l(ctx, base, 0, R(pt) + PT_POS + 8, 1, 0); psq_l(ctx, base, 1, R(4) + 8, 1, 0);
    psq_st(ctx, base, 2, R(3), 0, 0);
    { double a_ = frsp(F(0) + F(1)), b_ = frsp(ctx->ps1[0] + ctx->ps1[1]); F(2) = a_; ctx->ps1[2] = b_; }
    LFS(1, sp + 24); psq_st(ctx, base, 2, R(3) + 8, 1, 0); LFS(2, sp + 20); LFS(0, sp + 28);
    STFS(R(r), 2); STFS(R(r) + 4, 1); STFS(R(r) + 8, 0);
}
/* 0x800F8050 getNextPointInfo(): the next point's position (+ its offset), into r3 */
static void en_getNextPointInfo(GM_CTX) {
    I2_FN(0x800F8050u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4)); NV_R(29, R(3)); R(3) = R(4) + EN_PATH; R(5) = gm_u32(WM_MAP_P);
    R(0) = gm_u32(R(5) + WM_MAP_CUR); R(4) = R(5) + 0x60000u; R(0) = (uint32_t)((int32_t)R(0) * CN_SIZE); R(4) += R(0); NV_R(31, R(4) - 14348);
    BL(0x800F8090u, hle_fn_800F71C0);
    R(4) = R(3); R(3) = R(31); BL(0x800F809Cu, hle_GetPointFromIndex__12dWmConnect_cFi);
    NV_R(31, R(3)); R(3) = R(30) + EN_PATH; R(4) = 0; BL(0x800F80ACu, hle_fn_800F7270);
    R(12) = gm_u32(R(30) + AC_VTABLE); R(4) = R(30); R(5) = gm_u32(R(3) + PP_INDEX); R(3) = sp + 8;
    R(12) = gm_u32(R(12) + VT_POINT_OFFSET); ctx->ctr = R(12);
    ctx->lr = 0x800F80C8u; ppc_call_indirect(ctx, base, ctx->ctr);
    en_point_plus_offset(GM_PASS, sp, 31, 29);
}
/* 0x800F8130 getCurrentPointInfo(): the current point's position (+ its offset), into r3 */
static void en_getCurrentPointInfo(GM_CTX) {
    I2_FN(0x800F8130u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4)); NV_R(30, R(3)); R(5) = gm_u32(WM_MAP_P); R(4) = gm_u32(R(4) + EN_PT_CURRENT);
    R(0) = gm_u32(R(5) + WM_MAP_CUR); R(3) = R(5) + 0x60000u; R(4) = gm_u32(R(4) + PP_POINT); R(0) = (uint32_t)((int32_t)R(0) * CN_SIZE);
    R(3) += R(0); R(3) -= 14348;
    BL(0x800F8170u, hle_GetPointFromIndex__12dWmConnect_cFi);
    R(12) = gm_u32(R(31) + AC_VTABLE); R(4) = R(31); R(5) = gm_u32(R(31) + EN_PT_CURRENT); NV_R(31, R(3));
    R(12) = gm_u32(R(12) + VT_POINT_OFFSET); R(3) = sp + 8; R(5) = gm_u32(R(5) + PP_INDEX); ctx->ctr = R(12);
    ctx->lr = 0x800F8194u; ppc_call_indirect(ctx, base, ctx->ctr);
    en_point_plus_offset(GM_PASS, sp, 31, 30);
}
/* 0x800F81F0 initShapeAngle(): the wait angle */
static void en_initShapeAngle(GM_CTX) {
    I2_FN(0x800F81F0u);
    NV_R(31, R(3)); VCALL(0x800F8214u, VT_WAIT_ANGLE);
    gm_set_u16(R(31) + AC_ANG_Y, (uint16_t)R(3)); gm_set_u16(R(31) + AC_ANG3D_Y, (uint16_t)R(3));
}

/* ================================================================== the cutscene commands */
#define CUT_WALK            4           /* (the enemies walk) */
#define CUT_ANGER           86          /* (the main cast gets angry) */
#define CUT_LOSE            89          /* (the main cast loses) */
#define CUT_CHASE           91          /* (a chase: five steps) */
#define CHASE_STEPS         5
#define WORLD_CHASE_NONE    3           /* (world 4: no chase) */
#define CS_MAIN_CAST        428
#define DA_CUT_END          313
/* 0x800F8230 csCommand(id, first): the command's first-frame setup, then its frame; whether the
   enemy is still busy with it */
static void en_csCommand(GM_CTX) {
    I2_FN(0x800F8230u);
    const int none = CMPS(R(4), CUT_NONE_ID) == 0;
    NV_R(31, 0); NV_R(30, R(3)); NV_R(28, R(4)); R(6) = gm_u32(CS_SEQ_MNG_P); NV_R(29, gm_u32(R(6) + CS_MAIN_CAST));
    if (none) { R(3) = 0; return; }
    if (CMPS(R(5), 0) != 0) {                   /* (the first frame) */
        static const int ids[] = { CUT_WALK, CUT_ANGER, CUT_LOSE, CUT_CHASE };
        int k = 0; while (k < 4 && CMPS(R(4), ids[k]) != 0) k++;
        if (k == 0) { R(0) = gm_u8(R(3) + EN_WALK); if (CMPS(R(0), 0) != 0) VCALL(0x800F82B8u, VT_INIT_WALK); }
        else if (k == 1) { if (CMPU(R(29), R(3)) == 0) VCALL(0x800F82D4u, VT_INIT_ANGER); }
        else if (k == 2) { BL(0x800F82DCu, hle_fn_800F87C0); if (CMPS(R(3), 0) != 0) { R(3) = R(30); VCALL(0x800F82F8u, VT_INIT_LOSE); } }
        else if (k == 3) { R(0) = CHASE_STEPS; gm_set_u32(R(3) + EN_ROTATE_TIMER, R(0)); }
    }
    static const int ids2[] = { CUT_WALK, CUT_ANGER, CUT_LOSE, CUT_CHASE };
    int k = 0; while (k < 4 && CMPS(R(28), ids2[k]) != 0) k++;
    if (k == 0) {
        R(0) = gm_u8(R(30) + EN_WALK);
        if (CMPS(R(0), 0) == 0) { R(0) = 1; gm_set_u8(R(30) + DA_CUT_END, 1); }
        else { R(3) = R(30); NV_R(31, 1); VCALL(0x800F834Cu, VT_DO_WALK); if (CMPS(R(3), 0) != 0) NV_R(31, 0); }
    } else if (k == 1) {
        if (CMPU(R(29), R(30)) == 0) { R(3) = R(30); VCALL(0x800F8384u, VT_PROC_ANGER); R(0) = cntlzw(R(3)); NV_R(31, i2_rotl(R(0), 27) & 0x7FFFFFFu); }
        else NV_R(31, 0);
    } else if (k == 2) {
        R(3) = R(30); BL(0x800F83A0u, hle_fn_800F87C0);
        if (CMPS(R(3), 0) != 0) { R(3) = R(30); VCALL(0x800F83BCu, VT_PROC_LOSE); R(0) = cntlzw(R(3)); NV_R(31, i2_rotl(R(0), 27) & 0x7FFFFFFu); }
        else NV_R(31, 0);
    } else if (k == 3) {
        R(0) = gm_u8(R(30) + EN_HIT_PLAYER);
        int go = CMPS(R(0), 0) != 0;
        if (go) { R(0) = gm_u8(WORLD_NO); go = CMPU(R(0), WORLD_CHASE_NONE) != 0; }
        if (go) {
            R(0) = gm_u32(R(30) + EN_ROTATE_TIMER); NV_R(31, 1);
            if (CMPS(R(0), 0) > 0) {
                R(3) = R(30); VCALL(0x800F840Cu, VT_DO_WALK);
                R(3) = gm_u32(R(30) + EN_ROTATE_TIMER); R(0) = R(3) - 1; gm_set_u32(R(30) + EN_ROTATE_TIMER, R(0));
            }
            R(3) = gm_u8(R(30) + EN_ARRIVED);
            if (CMPS(R(3), 0) != 0 || (R(0) = gm_u32(R(30) + EN_ROTATE_TIMER), CMPS(R(0), 0) == 0)) {
                if (CMPS(R(3), 0) == 0) { R(3) = R(30); R(4) = 1; BL(0x800F8444u, hle_fn_800F8980); }
                R(12) = gm_u32(R(30) + AC_VTABLE); R(3) = R(30); LFS(1, F_ONE); R(12) = gm_u32(R(12) + VT_SET_WALK_ANM); ctx->ctr = R(12);
                ctx->lr = 0x800F845Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                R(3) = R(30); BL(0x800F8464u, hle_fn_800F8A80);
                R(3) = R(30); VCALL(0x800F8478u, VT_POST_WAIT_WALK);
                R(3) = gm_u32(R(30) + EN_ROTATE_TIMER); R(5) = 1; R(4) = gm_u32(R(30) + EN_PT_DIR2); NV_R(31, 0); R(0) = R(3) - 1;
                gm_set_u8(R(30) + EN_PT_ADVANCE, (uint8_t)R(5)); gm_set_u32(R(30) + EN_PT_DIR1, R(4)); gm_set_u32(R(30) + EN_ROTATE_TIMER, R(0));
            }
        }
    }
    R(3) = R(31);
}

/* ================================================================== the demos */
#define WM_PLAYER_P         0x8042A1A0u /* daWmPlayer_c::ms_instance (r13 - 21728) */
#define PLY_POS             172
#define PLY_WAIT_POINT      556         /* (the point a waiting player is at) */
#define PLY_MOVE_POINT      560         /* (the point a walking player goes to) */
#define PLY_CUR_POINT       564         /* (the player's point, -1 between them) */
#define PLY_MOVING          396         /* u8 */
#define PLY_STAR_HIT        764         /* u8 */
#define EF_MGR_P            0x8042A26Cu /* dWmEffectManager_c::m_pInstance (r13 - 21524) */
#define EF_LOSE             14          /* (the lose effect) */
#define SE_LOSE             86          /* (the lose sound) */
#define F_LOSE_DROP         0x8042CFE0u /* (r2 - 24736: the y drop when lost) */
#define F_MOVE_TERRITORY    0x8042CFE4u /* (r2 - 24732: a walking player's hit range scale) */
#define DEMO_JUMP_DIR       0x80377DE0u /* (demoJump's direction vector) */
#define JD_SPEED            4           /* JumpData_s */
#define JD_FRAMES           8
#define JD_START_SCALE      12
#define JD_END_SCALE        16
#define ANGER_TIMER         10
#define ANGER_ADD_SCALE     100         /* (procDemoAnger's addCalcAngle(.., 100, 0x4000, 0x800)) */
#define ANGER_ADD_MAX       16384
#define ANGER_ADD_MIN       2048
#define INFO_MAIN_CAST      156         /* (dInfo_c: the enemy of the cutscene) */
#define INFO_ENEMY_DIR      12          /* (enemy_s at sp + 8: + 4 ... the -1 at sp + 12) */
#define CSV_SIZE            (0x10000 + 25880)
#define WM_MAP_CSV          13204       /* (daWmMap_c: its dCsvData_c [], by the current index) */
#define CH_K                75          /* 'K': a key point - a "through" point */
#define EXEC_CUTS           0x802F3408u /* (IsExecEnable: the 5 commands that let the enemies run) */
#define EXEC_CUTS_N         5
#define ENEMY_PROFS         0x802F33C0u /* sc_EnemyProfName[5] (u16) */
#define ENEMY_PROFS_N       5
#define CS_ENEMY_HIT        41          /* (the cutscene started by a hit) */
#define CS_ENEMY_HIT_FLAG   128
#define RND_MAX             100
#define SE_W1               87          /* (getEnemyWalkSeID by world: 1, 3, 5, 7, else) */
#define SE_W3               89
#define SE_W5               91
#define SE_W7               93
#define SE_OTHER            121
/* 0x800F84C0 initDemoAnger(): turned to the player, angry */
static void en_initDemoAnger(GM_CTX) {
    I2_FN(0x800F84C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3)); R(4) = gm_u32(WM_PLAYER_P); LFS(0, R(3) + AC_POS + 8); LFS(3, R(4) + PLY_POS + 8); LFS(5, R(4) + PLY_POS);
    FS(2, F(3) - F(0)); LFS(0, R(3) + AC_POS); LFS(4, R(4) + PLY_POS + 4); FS(1, F(5) - F(0)); LFS(0, R(3) + AC_POS + 4);
    STFS(sp + 20, 5); FS(0, F(4) - F(0)); STFS(sp + 24, 4); STFS(sp + 28, 3); STFS(sp + 8, 1); STFS(sp + 12, 0); STFS(sp + 16, 2);
    BL(0x800F8518u, hle_fn_801611C0);
    R(4) = 0; R(0) = ANGER_TIMER; gm_set_u16(R(31) + EN_DEMO_ANG_Y, (uint16_t)R(3)); gm_set_u8(R(31) + EN_NOT_ANGER, 0);
    gm_set_u32(R(31) + EN_ROTATE_TIMER, R(0));
}
/* 0x800F8540 procDemoAnger(): after the wait, the turn; done when turned */
static void en_procDemoAnger(GM_CTX) {
    I2_FN(0x800F8540u);
    NV_R(31, 0); NV_R(30, R(3)); R(0) = gm_u32(R(3) + EN_PROC);
    if (CMPS(R(0), PROC_BGM_DANCE) != 0) {
        R(4) = gm_u32(R(3) + EN_ROTATE_TIMER);
        if (CMPS(R(4), 0) > 0) { R(0) = R(4) - 1; gm_set_u32(R(3) + EN_ROTATE_TIMER, R(0)); }
        else {
            R(4) = (uint32_t)(int32_t)gm_s16(R(3) + EN_DEMO_ANG_Y); R(5) = ANGER_ADD_SCALE; R(6) = ANGER_ADD_MAX; R(7) = ANGER_ADD_MIN; R(3) += AC_ANG3D_Y;
            BL(0x800F8598u, hle_fn_8015F200);
            R(3) = (uint32_t)(int32_t)gm_s16(R(30) + EN_DEMO_ANG_Y); R(0) = (uint32_t)(int32_t)gm_s16(R(30) + AC_ANG3D_Y);
            R(5) = (uint32_t)(int32_t)gm_s16(R(30) + AC_ANG3D); R(4) = (uint32_t)(int32_t)gm_s16(R(30) + AC_ANG3D_Y);
            const int same = CMPS(R(3), R(0)) == 0;
            R(0) = (uint32_t)(int32_t)gm_s16(R(30) + AC_ANG3D + 4);
            gm_set_u16(R(30) + AC_ANG, (uint16_t)R(5)); gm_set_u16(R(30) + AC_ANG + 2, (uint16_t)R(4)); gm_set_u16(R(30) + AC_ANG + 4, (uint16_t)R(0));
            if (same) NV_R(31, 1);
        }
    }
    R(3) = R(31);
}
/* 0x800F85F0 demoJump(pos, jumpData, scale): _initDemoJumpBase with the data's scales x scale */
static void en_demoJump(GM_CTX) {
    LFS(2, R(5) + JD_START_SCALE); R(7) = 0x80370000u; LFS(0, R(5) + JD_END_SCALE); R(7) = DEMO_JUMP_DIR;
    FS(2, F(2) * F(1)); R(6) = (uint32_t)(int32_t)gm_s16(R(5) + JD_FRAMES); FS(3, F(0) * F(1)); LFS(1, R(5) + JD_SPEED); R(5) = 0;
    hle_fn_800F69F0(ctx, base);
}
/* 0x800F8630 procDemoLoseEnd(): hidden; the map's enemy info read (a word of it set to -1) */
static void en_procDemoLoseEnd(GM_CTX) {
    I2_FN(0x800F8630u);
    gptr sp = gm_frame_sp;
    R(0) = 0; R(6) = sp + 8; gm_set_u8(R(3) + AC_VISIBLE, 0); R(0) = gm_u32(R(3) + AC_PARAM); R(3) = gm_u32(INFO_P);
    R(4) = gm_u8(WORLD_NO); R(5) = R(0) & PARAM_MASK;
    BL(0x800F865Cu, hle_GetMapEnemyInfo__7dInfo_cFiiRQ27dInfo_c7enemy_s);
    R(0) = 0xFFFFFFFFu; gm_set_u32(sp + INFO_ENEMY_DIR, R(0));
}
/* 0x800F8680 procDemoLoseBase(angle): spinning and jumping away; at the end the effect, the
   sound, a drop and procDemoLoseEnd */
static void en_procDemoLoseBase(GM_CTX) {
    I2_FN(0x800F8680u);
    R(4) = (uint32_t)(int32_t)(int16_t)R(4); R(5) = 0; NV_R(31, 0); NV_R(30, R(3));
    BL(0x800F86A8u, hle_fn_800F64E0);
    R(3) = R(30); BL(0x800F86B0u, hle_fn_800F6AB0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(EF_MGR_P); R(5) = R(30) + AC_POS; R(4) = EF_LOSE; R(6) = 0; R(7) = 0;
        BL(0x800F86D0u, hle_playEffect__18dWmEffectManager_cFiPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = gm_u32(SE_P); R(5) = R(30) + AC_POS; R(4) = SE_LOSE; R(6) = 1;
        BL(0x800F86E4u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
        LFS(1, R(30) + AC_POS + 4); R(3) = R(30); LFS(0, F_LOSE_DROP); NV_R(31, 1); FS(0, F(1) - F(0));
        STFS(R(30) + AC_POS + 4, 0);
        VCALL(0x800F870Cu, VT_PROC_LOSE_END);
    }
    R(3) = R(31);
}
/* 0x800F8770 isThroughPoint(idx): the map point's name starts with 'K' */
static void en_isThroughPoint(GM_CTX) {
    I2_FN(0x800F8770u);
    R(3) = 0x10000u; R(0) = CSV_SIZE; R(5) = gm_u32(WM_MAP_P); R(3) = gm_u32(R(5) + WM_MAP_CUR);
    R(0) = (uint32_t)((int32_t)R(3) * (int32_t)R(0)); R(3) = R(5) + R(0); R(3) += WM_MAP_CSV;
    BL(0x800F879Cu, hle_fn_800F56B0);
    R(0) = gm_u8(R(3)); R(3) = (uint32_t)(int32_t)(int8_t)R(0); R(0) = R(3) - CH_K; R(0) = cntlzw(R(0)); R(3) = i2_rotl(R(0), 27) & 0x7FFFFFFu;
}
/* 0x800F8730 isNextThroughPoint() */
static void en_isNextThroughPoint(GM_CTX) {
    I2_FN(0x800F8730u);
    NV_R(31, R(3)); R(3) += EN_PATH; BL(0x800F874Cu, hle_fn_800F71C0);
    R(4) = R(3); R(3) = R(31); BL(0x800F8758u, hle_fn_800F8770);
}
/* 0x800F87C0 isMainCast(): the cutscene's enemy (dInfo_c) */
static void en_isMainCast(GM_CTX) {
    R(4) = gm_u32(INFO_P); R(0) = gm_u32(R(3) + AC_PARAM); R(3) = gm_u32(R(4) + INFO_MAIN_CAST); R(0) &= PARAM_MASK;
    R(0) -= R(3); R(0) = cntlzw(R(0)); R(3) = i2_rotl(R(0), 27) & 0x7FFFFFFu;
}
/* 0x800F87E0 isDead(): a revival count */
static void en_isDead(GM_CTX) {
    I2_FN(0x800F87E0u);
    R(4) = R(3); R(0) = gm_u32(R(4) + AC_PARAM); R(3) = gm_u8(WORLD_NO); R(4) = R(0) & PARAM_MASK;
    BL(0x800F8800u, hle_getEnemyRevivalCount__6dWmLibFii);
    R(0) = (uint32_t)-(int32_t)R(3); R(0) |= R(3); R(3) = i2_rotl(R(0), 1) & 1;
}
/* 0x800F8820 ModelCalc(mdl, yOffset, shadowYOffset, shadowScale): the model at the actor (+ y),
   turned, moved down again by y, scaled; then the shadow */
static void en_ModelCalc(GM_CTX) {
    I2_FN(0x800F8820u);
    gptr sp = gm_frame_sp;
    FMR(31, 3); FMR(30, 2); FMR(29, 1); NV_R(31, R(4)); NV_R(30, R(3)); R(3) = R(31);
    en_vcall(GM_PASS, 0x800F8874u, 0, 28);
    LFS(0, R(30) + AC_POS + 4); R(3) = R(30) + AC_MTX; LFS(3, R(30) + AC_POS + 8); FS(2, F(0) + F(29)); LFS(1, R(30) + AC_POS);
    R(5) = (uint32_t)(int32_t)gm_s16(R(30) + AC_ANG); R(4) = (uint32_t)(int32_t)gm_s16(R(30) + AC_ANG + 2); R(0) = (uint32_t)(int32_t)gm_s16(R(30) + AC_ANG + 4);
    STFS(sp + 40, 1); STFS(sp + 48, 3); gm_set_u16(sp + 20, (uint16_t)R(5)); gm_set_u16(sp + 22, (uint16_t)R(4)); gm_set_u16(sp + 24, (uint16_t)R(0));
    STFS(sp + 44, 2);
    BL(0x800F88B0u, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 24); R(3) = R(30) + AC_MTX; R(7) = gm_u16(sp + 22); R(4) = sp + 8; R(0) = gm_u16(sp + 20); R(5) = sp + 12;
    gm_set_u16(sp + 16, (uint16_t)R(6)); R(6) = sp + 16; gm_set_u16(sp + 12, (uint16_t)R(7)); gm_set_u16(sp + 8, (uint16_t)R(0));
    BL(0x800F88DCu, hle_applyRotationYXZ__4mMtxFPsPsPs);
    FU(0) = FU(29) ^ 0x8000000000000000ull; LFS(1, F_ZERO); STFS(sp + 28, 1); R(3) = sp + 56; FMR(3, 1); F(2) = frsp(F(0));
    STFS(sp + 32, 0); STFS(sp + 36, 1);
    BL(0x800F8900u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + AC_MTX; R(4) = sp + 56; R(5) = R(3); BL(0x800F8910u, PSMTXConcat_801C0540);
    R(3) = R(31); R(4) = R(30) + AC_MTX; BL(0x800F891Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31); R(4) = R(30) + AC_SCALE; BL(0x800F8928u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31); R(4) = 0; BL(0x800F8934u, hle_calcWorld__Q23m3d5mdl_cFb);
    FMR(1, 30); R(3) = R(30); FMR(2, 31); BL(0x800F8944u, hle_fn_800F6910);
}
/* 0x800F8980 updatePathInfo(save): the next point current, turned to the one after; save: the
   position into the map's enemy info */
static void en_updatePathInfo(GM_CTX) {
    I2_FN(0x800F8980u);
    gptr sp = gm_frame_sp;
    NV_R(31, gm_u32(INFO_P)); NV_R(27, R(3)); NV_R(28, R(4)); R(3) += EN_PATH;
    BL(0x800F89A8u, hle_fn_800F72F0);
    R(4) = R(27); R(3) = sp + 20; BL(0x800F89B4u, hle_fn_800F8050);
    LFS(2, sp + 28); LFS(0, R(27) + AC_POS + 8); LFS(1, sp + 20); FS(2, F(2) - F(0)); LFS(0, R(27) + AC_POS); LFS(3, sp + 24);
    FS(1, F(1) - F(0)); LFS(0, R(27) + AC_POS + 4); STFS(sp + 16, 2); FS(0, F(3) - F(0)); STFS(sp + 8, 1); STFS(sp + 12, 0);
    BL(0x800F89E8u, hle_fn_801611C0);
    const int save = CMPS(R(28), 0) != 0;
    gm_set_u16(R(27) + EN_DEMO_ANG_Y, (uint16_t)R(3));
    if (save) {
        R(4) = gm_u32(R(27) + EN_PT_CURRENT); R(3) = R(27) + EN_PATH; R(0) = gm_u32(R(27) + AC_PARAM); NV_R(30, gm_u8(WORLD_NO));
        NV_R(29, gm_u8(SCENE_NO)); NV_R(28, R(0) & PARAM_MASK); R(4) = gm_u32(R(4));
        BL(0x800F8A14u, hle_fn_800F71F0);
        R(4) = R(3); R(3) = R(27); VCALL(0x800F8A2Cu, VT_VFC4);
        R(7) = R(3); R(3) = R(31); R(4) = R(30); R(5) = R(28); R(6) = R(29);
        BL(0x800F8A44u, hle_SetMapEnemyInfo__7dInfo_cFiiii);
        R(6) = gm_u32(R(27) + EN_PT_DIR1); R(3) = R(31); R(4) = R(30); R(5) = R(28);
        BL(0x800F8A58u, hle_FUN_800bbc40__7dInfo_cFiii);
    }
    R(11) = sp + 64;
}
/* 0x800F8A80 deleteSound() / 0x800F8AD0 deleteEffect(): the walk sound / effect ended */
static void en_delete_id(GM_CTX, uint32_t off, gptr mgr, uint32_t ra, int effect) {
    NV_R(31, R(3)); R(4) = gm_u32(R(3) + off);
    if (CMPS(R(4), 0) < 0) return;
    R(3) = gm_u32(mgr);
    if (effect) BL(ra, hle_endEffect__18dWmEffectManager_cFi); else BL(ra, hle_endSound__14dWmSeManager_cFi);
    R(0) = 0xFFFFFFFFu; gm_set_u32(R(31) + off, R(0));
}
static void en_deleteSound(GM_CTX) { I2_FN(0x800F8A80u); en_delete_id(GM_PASS, EN_SE_ID, SE_P, 0x800F8AA8u, 0); }
static void en_deleteEffect(GM_CTX) { I2_FN(0x800F8AD0u); en_delete_id(GM_PASS, EN_EF_ID, EF_MGR_P, 0x800F8AF8u, 1); }
/* 0x800F8B20 getEnemyWalkSeID(): by world */
static void en_getEnemyWalkSeID(GM_CTX) {
    static const int w[] = { 0, 2, 4, 6 };
    static const uint32_t se[] = { SE_W1, SE_W3, SE_W5, SE_W7 };
    R(0) = gm_u8(WORLD_NO);
    for (int k = 0; k < 4; k++) if (CMPS(R(0), w[k]) == 0) { R(3) = se[k]; return; }
    R(3) = SE_OTHER;
}

/* ================================================================== the players */
/* 0x800F8B80 IsPlayerComingCore(): the player's point on the path (not a through one), not dead
   and not this enemy's point */
static void en_IsPlayerComingCore(GM_CTX) {
    I2_FN(0x800F8B80u);
    NV_R(30, R(3)); R(4) = gm_u32(WM_PLAYER_P); NV_R(31, gm_u32(R(4) + PLY_CUR_POINT));
    int ok = CMPS(R(31), 0) >= 0;
    if (ok) { R(4) = R(31); R(3) += EN_PATH; BL(0x800F8BB4u, hle_fn_800F7330); ok = CMPS(R(3), 0) != 0; }
    if (ok) { R(3) = R(30); R(4) = R(31); BL(0x800F8BC8u, hle_fn_800F8770); ok = CMPS(R(3), 0) == 0; }
    if (!ok) { R(3) = 0; return; }
    R(3) = R(30); BL(0x800F8BD8u, hle_fn_800F87E0);
    if (CMPS(R(3), 0) != 0) { R(3) = 1; return; }
    R(3) = R(30); VCALL(0x800F8BFCu, VT_GET_INDEX);
    R(3) = CMPS(R(31), R(3)) == 0 ? 0 : 1;
}
/* 0x800F8C30 GetIndex(): the current point's index, -1 when dead */
static void en_GetIndex(GM_CTX) {
    I2_FN(0x800F8C30u);
    NV_R(31, R(3)); BL(0x800F8C48u, hle_fn_800F87E0);
    if (CMPS(R(3), 0) != 0) { R(3) = 0xFFFFFFFFu; return; }
    R(3) = gm_u32(R(31) + EN_PT_CURRENT); R(3) = gm_u32(R(3) + PP_POINT);
}
/* 0x800F8C80 IsNeedChasePlayer(): not hit, not dead, the player coming */
static void en_IsNeedChasePlayer(GM_CTX) {
    I2_FN(0x800F8C80u);
    NV_R(31, 0); NV_R(30, R(3)); R(0) = gm_u8(R(3) + EN_HIT_PLAYER);
    if (CMPS(R(0), 0) == 0) {
        BL(0x800F8CACu, hle_fn_800F87E0);
        if (CMPS(R(3), 0) == 0) { R(3) = R(30); VCALL(0x800F8CC8u, VT_PLAYER_COMING); if (CMPS(R(3), 0) != 0) NV_R(31, 1); }
    }
    R(3) = R(31);
}
/* 0x800F8D00 IsRandomWalk(): a random draw (a random number of draws first) under the change
   rate, while wait-walking */
static void en_IsRandomWalk(GM_CTX) {
    I2_FN(0x800F8D00u);
    NV_R(29, R(3)); R(3) = RND_MAX; BL(0x800F8D24u, rndInt__8dGameComFUl_800B2EE0);
    NV_R(31, R(3)); NV_R(30, 0);
    while (CMPS(R(31), 0) >= 0) {
        GM_LOOP(); R(3) = RND_MAX; BL(0x800F8D38u, rndInt__8dGameComFUl_800B2EE0); NV_R(30, R(3)); NV_R(31, R(31) - 1);
    }
    R(0) = gm_u32(R(29) + EN_PROC); NV_R(31, 0);
    if (CMPS(R(0), PROC_WAIT_WALK) == 0) {
        R(3) = R(29); VCALL(0x800F8D6Cu, VT_CHANGE_DIR_RATE);
        R(0) = (uint32_t)(int32_t)(int16_t)R(3);
        if (CMPS(R(30), R(0)) <= 0) NV_R(31, 1);
    }
    R(3) = R(31);
}
/* IsHitToWaitPlayer / IsHitToMovePlayer: the player waiting at (moving to) this enemy's next point
   and within its territory (x a scale for a moving one) */
static void en_hit_player(GM_CTX, gptr sp, uint32_t pt, int moving, const uint32_t ra[4], uint32_t r11) {
    R(0) = gm_u8(R(3) + EN_HIT_PLAYER); NV_R(27, R(3)); NV_R(31, 0);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(WM_PLAYER_P); NV_R(30, 0); NV_R(29, 0); R(3) += EN_PATH; NV_R(28, gm_u32(R(4) + pt));
        BL(ra[0], hle_fn_800F71C0);
        if (CMPS(R(28), R(3)) == 0) {
            R(3) = gm_u32(WM_PLAYER_P); R(0) = gm_u8(R(3) + PLY_MOVING);
            if ((CMPS(R(0), 0) != 0) == moving) NV_R(29, 1);
        }
        if (CMPS(R(29), 0) != 0) {
            R(4) = gm_u32(WM_PLAYER_P); R(3) = R(27) + AC_POS; R(4) += PLY_POS;
            BL(ra[1], fn_801C1650); BL(ra[2], sqrt__Q23EGG7Math_f_Ff_802BE470);
            R(12) = gm_u32(R(27) + AC_VTABLE); FMR(31, 1); R(3) = R(27); R(12) = gm_u32(R(12) + VT_TERRITORY); ctx->ctr = R(12);
            ctx->lr = ra[3]; ppc_call_indirect(ctx, base, ctx->ctr);
            if (moving) { LFS(0, F_MOVE_TERRITORY); FS(0, F(0) * F(1)); cr_fcmp(ctx, 0, F(31), F(0)); }
            else cr_fcmp(ctx, 0, F(31), F(1));
            if (CR_BIT(ctx, 0)) NV_R(30, 1);
        }
        if (CMPS(R(30), 0) != 0) NV_R(31, 1);
    }
    if (moving) { R(3) = R(31); R(11) = sp + r11; } else { R(11) = sp + r11; R(3) = R(31); }
}
/* 0x800F8DB0 IsHitToWaitPlayer() */
static void en_IsHitToWaitPlayer(GM_CTX) {
    I2_FN(0x800F8DB0u);
    static const uint32_t ra[4] = { 0x800F8DF4u, 0x800F8E28u, 0x800F8E2Cu, 0x800F8E44u };
    en_hit_player(GM_PASS, gm_frame_sp, PLY_WAIT_POINT, 0, ra, 40);
}
/* 0x800F8E90 IsHitToMovePlayer() */
static void en_IsHitToMovePlayer(GM_CTX) {
    I2_FN(0x800F8E90u);
    static const uint32_t ra[4] = { 0x800F8ED8u, 0x800F8F0Cu, 0x800F8F10u, 0x800F8F28u };
    en_hit_player(GM_PASS, gm_frame_sp, PLY_MOVE_POINT, 1, ra, 32);
}
/* the hit cutscene started (r29 the enemy), the walk sound ended */
static void en_hit_cut(GM_CTX, uint32_t ra, uint32_t ra2) {
    R(3) = gm_u32(CS_SEQ_MNG_P); R(5) = R(29); R(4) = CS_ENEMY_HIT; R(6) = 0; R(7) = CS_ENEMY_HIT_FLAG;
    BL(ra, hle_FUN_801017c0__11dCsSeqMng_cFQ211dCsSeqMng_c10CUTSCENE_eP14dWmDemoActor_cPvi);
    R(3) = R(29); BL(ra2, hle_fn_800F8A80); R(3) = 1;
}
/* 0x800F8F70 CheckIsHitToPlayer(): a hit: with the player's star the enemy dies, else the hit
   cutscene (the waiting player's flag set) */
static void en_CheckIsHitToPlayer(GM_CTX) {
    I2_FN(0x800F8F70u);
    NV_R(29, R(3)); VCALL(0x800F8F9Cu, VT_HIT_WAIT_PLAYER);
    NV_R(30, R(3)); R(3) = R(29); BL(0x800F8FA8u, hle_fn_800F8E90);
    int hit = CMPS(R(30), 0) != 0;
    NV_R(31, R(3));
    if (!hit) hit = CMPS(R(3), 0) != 0;
    if (hit) {
        R(0) = 1; gm_set_u8(R(29) + EN_HIT_PLAYER, 1);
        BL(0x800F8FC8u, hle_isPlayerStarMode__12daWmPlayer_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(WM_PLAYER_P); R(4) = R(29); BL(0x800F8FDCu, hle_setEnemyDieByStar__12daWmPlayer_cFP10dWmEnemy_c);
            R(3) = R(29); BL(0x800F8FE4u, hle_fn_800F8A80); R(3) = 1; return;
        }
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = gm_u32(WM_PLAYER_P); R(0) = 1; gm_set_u8(R(3) + PLY_STAR_HIT, 1);
        en_hit_cut(GM_PASS, 0x800F9018u, 0x800F9020u); return;
    }
    if (CMPS(R(31), 0) != 0) { en_hit_cut(GM_PASS, 0x800F9048u, 0x800F9050u); return; }
    R(3) = 0;
}
/* 0x800F9080 isAllEnemyMoveEnd(): the first enemy profile with actors - all of them done walking */
static void en_isAllEnemyMoveEnd(GM_CTX) {
    I2_FN(0x800F9080u);
    gptr sp = gm_frame_sp;
    NV_R(30, ENEMY_PROFS); NV_R(28, 1); NV_R(27, 0);
    for (;;) {
        R(3) = gm_u16(R(30)); R(4) = 0; BL(0x800F90B0u, hle_search__7fBase_cF6ActorsP7fBase_c);
        const int none = CMPS(R(3), 0) == 0;
        NV_R(29, R(3));
        if (!none) {
            NV_R(31, ENEMY_PROFS); NV_R(30, i2_rotl(R(27), 1) & 0xFFFFFFFEu);
            while (CMPS(R(29), 0) != 0) {
                GM_LOOP();
                R(3) = R(29); VCALL(0x800F90E0u, VT_WAIT_WALK_END);
                R(5) = R(28) & R(3); R(3) = gm_u16(R(31) + R(30)); R(0) = (uint32_t)-(int32_t)R(5); R(4) = R(29);
                R(0) |= R(5); NV_R(28, i2_rotl(R(0), 1) & 1);
                BL(0x800F90FCu, hle_search__7fBase_cF6ActorsP7fBase_c);
                NV_R(29, R(3));
            }
            break;
        }
        NV_R(27, R(27) + 1); NV_R(30, R(30) + 2);
        if (CMPU(R(27), ENEMY_PROFS_N) < 0) { GM_LOOP(); continue; }
        break;
    }
    R(11) = sp + 32; R(3) = R(28);
}
/* 0x800F9140 isWaitWalkEnd(): not wait-walking (subfic / or / srwi) */
static void en_isWaitWalkEnd(GM_CTX) {
    R(4) = gm_u32(R(3) + EN_PROC);
    const uint32_t a = R(4); R(3) = PROC_WAIT_WALK - a; ctx->xer_ca = PROC_WAIT_WALK >= a;
    R(0) = R(4) - PROC_WAIT_WALK; R(0) = R(3) | R(0); R(3) = i2_rotl(R(0), 1) & 1;
}
/* 0x800F9170 calcBlowOffPos(offsetX): the position + x, into r3 */
static void en_calcBlowOffPos(GM_CTX) {
    LFS(0, R(4) + AC_POS); LFS(3, R(4) + AC_POS + 8); LFS(2, R(4) + AC_POS + 4); FS(0, F(0) + F(1));
    STFS(R(3) + 4, 2); STFS(R(3), 0); STFS(R(3) + 8, 3);
}
/* 0x800F91E0: the unit's static object */
static void en_sinit(GM_CTX) {
    I2_FN(0x800F91E0u);
    wmu_sinit(ctx, base, gm_frame_sp, EN_STATIC, gm_u32(OBJ_INIT_12), en_static_f, EN_STATIC_DTOR,
              EN_STATIC_REC, 0x800F9238u, gm_u32(OBJ_INIT_G), EN_STATIC_P);
}

/* ================================================================== hle entry points
   Verified memory: the enemy. Left out of RT_GM_VERIFY: the destructor, initializeBase (it
   allocates the BGM sync), the static init / destroy; the ones that run the enemy's frame or start
   sounds / effects / cutscenes / random draws (execute, the modes, doWalk, csCommand, the hit and
   lose functions, IsRandomWalk): a second run sees the world the first one changed - the strict
   A/B covers them. */
#define A(i) GM_ARG(i)
#define EN_MEM A(0), EN_SIZE
static void en_selftest(GM_CTX);
GM_HLE_INT (fn_800F7400, 0, 0)          { en_isEnemyWalk(GM_PASS); }
GM_HLE_INT (fn_800F74A0, 0, 0)          { en_dtor(GM_PASS); }
GM_HLE_VOID(fn_800F7560, 0, 0)          { en_initializeBase(GM_PASS); }
GM_HLE_INT (fn_800F7760, 0, 0)          { R(0) = gm_u32(R(3) + AC_PARAM); R(3) = i2_rotl(R(0), 28) & PARAM_MASK; }   /* getStartPoint */
GM_HLE_VOID(fn_800F7770, A(0), 12)      { en_getPointOffset(GM_PASS); }
GM_HLE_INT (fn_800F77A0, EN_MEM)        { en_execute(GM_PASS); }
GM_HLE_VOID(fn_800F78B0, 0, 0)          { }                                    /* updateBgmAnimRate */
GM_HLE_VOID(fn_800F78C0, 0, 0)          { }                                    /* calculateEffect */
GM_HLE_VOID(fn_800F78D0, 0, 0)          { }                                    /* calc */
GM_HLE_VOID(fn_800F78E0, EN_MEM)        { R(0) = PROC_EXEC; gm_set_u32(R(3) + EN_PROC, R(0)); }      /* init_exec */
GM_HLE_VOID(fn_800F78F0, EN_MEM)        { en_mode_exec(GM_PASS); }
GM_HLE_VOID(fn_800F7970, EN_MEM)        { en_init_lose(GM_PASS); }
GM_HLE_VOID(fn_800F79B0, EN_MEM)        { en_vtail(GM_PASS, VT_INIT_LOSE); }   /* initDemoStarLose */
GM_HLE_VOID(fn_800F79C0, EN_MEM)        { en_mode_lose(GM_PASS); }
GM_HLE_INT (fn_800F7A10, EN_MEM)        { en_vtail(GM_PASS, VT_PROC_LOSE); }   /* procDemoStarLose */
GM_HLE_VOID(fn_800F7A20, EN_MEM)        { en_init_bgmDance(GM_PASS); }
GM_HLE_VOID(fn_800F7A40, 0, 0)          { }                                    /* initDemoBgmDance */
GM_HLE_VOID(fn_800F7A50, EN_MEM)        { en_mode_bgmDance(GM_PASS); }
GM_HLE_INT (fn_800F7AA0, 0, 0)          { R(3) = 1; }                          /* procDemoBgmDance */
GM_HLE_VOID(fn_800F7AB0, EN_MEM)        { en_init_DemoContinue(GM_PASS); }
GM_HLE_VOID(fn_800F7AD0, EN_MEM)        { en_vtail(GM_PASS, VT_PROC_ANGER); }  /* mode_DemoContinue */
GM_HLE_VOID(fn_800F7AE0, EN_MEM)        { en_init_waitWalk(GM_PASS); }
GM_HLE_INT (fn_800F7B30, 0, 0)          { R(3) = WALK_WAIT_FRAME; }            /* GetWalkWaitFrame */
GM_HLE_VOID(fn_800F7B40, EN_MEM)        { en_mode_waitWalk(GM_PASS); }
GM_HLE_INT (fn_800F7C70, 0, 0)          { R(3) = 1; }                          /* IsRandomMove */
GM_HLE_VOID(fn_800F7C80, 0, 0)          { }                                    /* initWalk() */
GM_HLE_VOID(fn_800F7C90, 0, 0)          { }                                    /* PostWaitWalk */
GM_HLE_VOID(fn_800F7CA0, EN_MEM)        { en_initWalk(GM_PASS); }
GM_HLE_INT (fn_800F7DA0, EN_MEM)        { en_doWalk(GM_PASS); }
GM_HLE_VOID(fn_800F8020, 0, 0)          { }                                    /* setWalkAnm */
GM_HLE_VOID(fn_800F8030, 0, 0)          { LFS(1, F_ONE); }                     /* getWalkAnmRate */
GM_HLE_INT (fn_800F8040, 0, 0)          { R(3) = 0; }                          /* getWaitAngle */
GM_HLE_VOID(fn_800F8050, A(0), 12)      { en_getNextPointInfo(GM_PASS); }
GM_HLE_VOID(fn_800F8130, A(0), 12)      { en_getCurrentPointInfo(GM_PASS); }
GM_HLE_VOID(fn_800F81F0, EN_MEM)        { en_initShapeAngle(GM_PASS); }
GM_HLE_INT (fn_800F8230, EN_MEM)        { en_csCommand(GM_PASS); }
GM_HLE_VOID(fn_800F84C0, EN_MEM)        { en_initDemoAnger(GM_PASS); }
GM_HLE_INT (fn_800F8540, EN_MEM)        { en_procDemoAnger(GM_PASS); }
GM_HLE_VOID(fn_800F85E0, 0, 0)          { }                                    /* initDemoLose */
GM_HLE_VOID(fn_800F85F0, EN_MEM)        { en_demoJump(GM_PASS); }
GM_HLE_INT (fn_800F8620, 0, 0)          { R(3) = 1; }                          /* procDemoLose */
GM_HLE_VOID(fn_800F8630, EN_MEM)        { en_procDemoLoseEnd(GM_PASS); }
GM_HLE_INT (fn_800F8680, EN_MEM)        { en_procDemoLoseBase(GM_PASS); }
GM_HLE_INT (fn_800F8730, 0, 0)          { en_isNextThroughPoint(GM_PASS); }
GM_HLE_INT (fn_800F8770, 0, 0)          { en_isThroughPoint(GM_PASS); }
GM_HLE_INT (fn_800F87C0, 0, 0)          { en_isMainCast(GM_PASS); }
GM_HLE_INT (fn_800F87E0, 0, 0)          { en_isDead(GM_PASS); }
GM_HLE_VOID(fn_800F8820, EN_MEM)        { en_ModelCalc(GM_PASS); }
GM_HLE_VOID(fn_800F8980, EN_MEM)        { en_updatePathInfo(GM_PASS); }
GM_HLE_INT (fn_800F8A70, 0, 0)          { R(3) = R(4); }                       /* vfc4 */
GM_HLE_VOID(fn_800F8A80, EN_MEM)        { en_deleteSound(GM_PASS); }
GM_HLE_VOID(fn_800F8AD0, EN_MEM)        { en_deleteEffect(GM_PASS); }
GM_HLE_INT (fn_800F8B20, 0, 0)          { en_getEnemyWalkSeID(GM_PASS); }
GM_HLE_INT (fn_800F8B70, 0, 0)          { R(4) = EXEC_CUTS; R(5) = EXEC_CUTS_N; hle_fn_800F6D60(ctx, base); }   /* IsExecEnable */
GM_HLE_INT (fn_800F8B80, 0, 0)          { en_IsPlayerComingCore(GM_PASS); }
GM_HLE_INT (fn_800F8C30, 0, 0)          { en_GetIndex(GM_PASS); }
GM_HLE_INT (fn_800F8C80, 0, 0)          { en_IsNeedChasePlayer(GM_PASS); }
GM_HLE_INT (fn_800F8CF0, 0, 0)          { hle_fn_800F8B80(ctx, base); }        /* IsPlayerComing */
GM_HLE_INT (fn_800F8D00, 0, 0)          { en_IsRandomWalk(GM_PASS); }
GM_HLE_INT (fn_800F8DA0, 0, 0)          { R(3) = CHANGE_DIR_RATE; }            /* GetChangeDirRate */
GM_HLE_INT (fn_800F8DB0, 0, 0)          { en_IsHitToWaitPlayer(GM_PASS); }
GM_HLE_VOID(fn_800F8E80, 0, 0)          { LFS(1, F_ZERO); }                    /* GetTerritory */
GM_HLE_INT (fn_800F8E90, 0, 0)          { en_IsHitToMovePlayer(GM_PASS); }
GM_HLE_INT (fn_800F8F70, EN_MEM)        { en_CheckIsHitToPlayer(GM_PASS); }
GM_HLE_INT (fn_800F9080, 0, 0)          { en_isAllEnemyMoveEnd(GM_PASS); }
GM_HLE_INT (fn_800F9140, 0, 0)          { en_isWaitWalkEnd(GM_PASS); }
GM_HLE_INT (fn_800F9160, 0, 0)          { R(3) = MOVE_RATE; }                  /* GetMoveRate */
GM_HLE_VOID(fn_800F9170, A(0), 12)      { en_calcBlowOffPos(GM_PASS); }
GM_HLE_INT (fn_800F9190, 0, 0)          { R(3) += EN_PATH; hle_fn_800F71C0(ctx, base); }   /* GetNextIndex */
GM_HLE_INT (fn_800F91A0, 0, 0)          { R(3) = ACTOR_MAP_ENEMY; }            /* GetActorType */
GM_HLE_INT (fn_800F91B0, 0, 0)          { R(3) = 1; }                          /* doDelete */
GM_HLE_INT (fn_800F91C0, 0, 0)          { R(3) = 1; }                          /* draw */
GM_HLE_INT (fn_800F91D0, 0, 0)          { R(3) = 1; }                          /* create */
GM_HLE_VOID(fn_800F91E0, 0, 0)          { en_selftest(GM_PASS); en_sinit(GM_PASS); }   /* (RT_GM_SELFTEST=wmenemy) */
GM_HLE_VOID(fn_800F9250, 0, 0)          { wmu_destroy(ctx, base, EN_STATIC); }

/* ================================================================== self-test (RT_GM_SELFTEST=wmenemy)
   The pure ones over a scratch enemy (its fields at random, the mode and timers in range, the
   path's current point in a scratch path point): the small virtuals, the start point, the blow-off
   position, the wait-walk end, isMainCast, getEnemyWalkSeID, the empty virtuals, GetIndex (the
   current path point at a scratch word, isDead reading the save's revival count). */
#define EN_SCRATCH          0x80380000u
#define EN_SCRATCH_LEN      (EN_SIZE + 0x40)
static const gm_test_t en_tests[] = {
    GM_TEST(fn_800F7760, 0, ""), GM_TEST(fn_800F7770, 0, ""), GM_TEST(fn_800F78E0, 0, ""), GM_TEST(fn_800F7AB0, 0, ""),
    GM_TEST(fn_800F7B30, 0, ""), GM_TEST(fn_800F7C70, 0, ""), GM_TEST(fn_800F8030, 0, ""), GM_TEST(fn_800F8040, 0, ""),
    GM_TEST(fn_800F8A70, 0, "r"), GM_TEST(fn_800F8B20, 0, ""), GM_TEST(fn_800F87C0, 0, ""), GM_TEST(fn_800F9140, 0, ""),
    GM_TEST(fn_800F9160, 0, ""), GM_TEST(fn_800F8DA0, 0, ""), GM_TEST(fn_800F8E80, 0, ""), GM_TEST(fn_800F91A0, 0, ""),
    GM_TEST(fn_800F9170, 0, "E"), GM_TEST(fn_800F7AA0, 0, ""), GM_TEST(fn_800F8620, 0, ""),
    GM_TEST(fn_800F78B0, 0, ""), GM_TEST(fn_800F78C0, 0, ""), GM_TEST(fn_800F78D0, 0, ""), GM_TEST(fn_800F7A40, 0, ""),
    GM_TEST(fn_800F7C80, 0, ""), GM_TEST(fn_800F7C90, 0, ""), GM_TEST(fn_800F8020, 0, ""), GM_TEST(fn_800F85E0, 0, ""),
    GM_TEST(fn_800F91B0, 0, ""), GM_TEST(fn_800F91C0, 0, ""), GM_TEST(fn_800F91D0, 0, ""), GM_TEST(fn_800F8C30, 0, ""),
};
static void en_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < EN_SCRATCH_LEN; a += 4) gm_set_u32(EN_SCRATCH + a, gm_rand());
    for (uint32_t a = AC_POS; a < AC_POS + 12; a += 4) gm_set_f32(EN_SCRATCH + a, (float)((int32_t)(gm_rand() % 2001) - 1000) / 4.0f);
    gm_set_u32(EN_SCRATCH + EN_PROC, gm_rand() % 6);
    gm_set_u32(EN_SCRATCH + EN_PT_CURRENT, EN_SCRATCH + EN_SIZE);   /* (GetIndex: a path point in the scratch tail) */
    gm_set_u32(EN_SCRATCH + AC_PARAM, gm_rand() % 16);
    gm_set_u8(WORLD_NO, (uint8_t)(gm_rand() % 9));
    F(1) = ctx->ps1[1] = (float)((int32_t)(gm_rand() % 201) - 100) / 8.0f;
}
static uint32_t en_arg(char k) {
    if (k == 'r') return gm_rand();
    if (k == 'E') return EN_SCRATCH;
    return 0xDEADBEEFu;
}
static void en_selftest(GM_CTX) {
    if (!gm_selftest_wanted("wmenemy")) return;
    const gptr r[] = { EN_SCRATCH, EN_SCRATCH_LEN, WORLD_NO, 1 };
    const gm_selftest_t t = { "wmenemy", en_tests, (int)(sizeof en_tests / sizeof *en_tests), 300, r, 2, en_randomize, en_arg };
    gm_selftest(GM_PASS, &t);
}
