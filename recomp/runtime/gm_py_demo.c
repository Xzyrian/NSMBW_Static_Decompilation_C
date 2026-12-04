/* gm_py_demo.c - daPyDemoMng_c, the players' demo manager: the game's own class (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6 - redone on the game's code after the 8-player module, whose
 * own gm_py_demo.c went with it).
 *
 * daPyDemoMng_c runs the demos that take all players at once: the goal (mode 1: the order they
 * reached the pole in by height, the jump off, the walk away one by one, the fireworks), the course
 * clear after it (mode 2: the fireworks by the timer's digits, then the next scene), the castle /
 * fortress control demos (modes 4 and 5), and keeps the order the players leave a course in
 * (course-out list) and enter the next one in (the demo numbers). Names from NSMBW-Decomp where
 * they exist, otherwise "(by use)". Also here: the file's static object (its init, its array
 * destructor).
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- daPyDemoMng_c */
#define DM_P              0x80429C94u /* daPyDemoMng_c::mspInstance (r13 - 23020) */
#define DM_VTABLE         0x80309718u
#define DM_MODE           4           /* Mode_e: 1 goal, 2 course clear, 4 / 5 control demos */
#define DM_STATE          8           /* s32: the step within the mode */
#define DM_TIMER          12          /* s32: counts down (execute) */
#define DM_FLAGS          16          /* u32 (by use): 2 the jump off, 4 the pole's flag needed, 8 done, 0x10 someone waits */
#define DM_SECRET         20          /* s32 (by use: the goal's secret exit) */
#define DM_WALK_IDX       24          /* s32: the next goal player to walk away (counts down) */
#define DM_GOAL_NUM       28          /* s32 */
#define DM_GOAL_LIST      32          /* s32 [4]: the players in pole order, -1 */
#define DM_CENTER         48          /* mVec3_c: the players' centre */
#define DM_NOT_GOAL_TIMER 60          /* s32: frames before the players who missed the pole stop */
#define DM_FW_ON          64          /* u8: fireworks */
#define DM_FW_NUM         65          /* u8: how many */
#define DM_FW_SINGLE      66          /* u8 (by use: one player's timer digit fireworks allowed) */
#define DM_BGM_STOPPED    67          /* u8 */
#define DM_FW_LEFT        68          /* u8 */
#define DM_FW_COLOR       69          /* u8: the last colour (0-3) */
#define DM_FW_POS         72          /* mVec3_c: where they go off */
#define DM_FRAMES         84          /* s32: counts up once started */
#define DM_88             88
#define DM_92             92
#define DM_DEMO_NO        96          /* s32 [4]: the players' order into the next course (checkDemoNo) */
#define DM_COURSE_OUT     112         /* s32 [4]: the order they left the course in, -1 */
#define DM_128            128         /* s32 (by use: the boss's last hitter, -1) */
#define DM_132            132
#define DM_136            136
#define DM_TORIDE_PLAYER  140         /* s32: the player the fortress demo follows, -1 */
#define DM_BOSS_DOWN      144         /* s32 */
#define DM_148            148
#define MODE_GOAL         1
#define MODE_COURSE_CLEAR 2
#define MODE_CONTROL      4
#define MODE_CONTROL_EX   5
/* ---- the players (daPyMng_c, gm_py_mng.c; daPlBase_c) */
#define PY_NUM            0x80429CA0u /* s32 mNum */
#define PY_ACT_INFO       0x80429CA8u /* u8 mActPlayerInfo: a bit per player in play */
#define PY_COURSE_IN_LIST 0x80354E30u /* s32 [4] */
#define PY_ENTRY          0x80354E50u /* s32 [4] */
#define PY_TYPE           0x80354E60u /* s32 [4] */
#define PY_CREATE_ITEM    0x80354E80u /* s32 [4] by character: 4 in a bubble */
#define CREATE_BUBBLE     4
#define EXEC_STOP_REQ     0x80429CF8u /* u8 dActor_c::mExecStopReq */
#define PL_POS            172         /* daPlBase_c: mVec3_c position */
#define PL_POS_Y          176
#define PL_GOAL_PLACE     1072        /* s32 (by use: the pole's place) */
#define PL_GOAL_WAIT      1076        /* s32 (by use: frames to wait before walking away) */
#define PL_GOAL_Y         1080        /* f32 (by use: the height to stand at) */
#define PL_LAYER          908         /* u8 */
#define PL_LINE           911         /* u8 */
#define PL_RIDE           4240        /* s32 (by use) */
#define PL_SIZE_Y         4144        /* f32 (by use: its height) */
#define VT_NOT_GOAL_STOP  300         /* (virtual: a player that missed the pole stops) */
#define VT_YOSHI_PLR      108         /* (virtual: the Yoshi's rider info) */
#define FL_GOAL_POLE      101         /* daPlBase_c flags (by use) */
#define FL_GOAL_ON_POLE   102
#define FL_GOAL_JUMP      103
#define FL_GOAL_LANDED    104
#define FL_GOAL_WALK      105
#define FL_GOAL_WALKED    106
#define FL_GOAL_DANCE     107
#define FL_GOAL_WAIT      108
#define FL_GOAL_CLEAR     109
#define FL_GOAL_READY     110
#define FL_CONTROL_DONE   114
#define FL_DEMO_LAND_STOP 95
#define FL_96             96
#define STATUS_DEMO       4           /* (fn_8004DB40: a status) */
/* ---- other classes */
#define INFO_P            0x80429F7Cu /* dInfo_c::m_instance (gm_info.c) */
#define INFO_ZOROME       100         /*   u32 m_zoromeTime (the fireworks) */
#define INFO_FIREWORKS    104         /*   u32 m_fireworksKind */
#define INFO_FLAGS        0x80429F80u
#define SGI               0x80315B90u /* dInfo_c::m_startGameInfo: + 8 u32 mode, + 12 world, + 13 level */
#define SAVE_MNG_P        0x8042A040u
#define GOAL_TYPE         0x8042A1FCu /* dScStage_c::m_goalType */
#define STAGE_P           0x8042A1F0u /* (r13 - 21648; by use: the stage scene: + 181 .. 185 bytes) */
#define STAGE_TIMER_P     0x8042A070u /* dStageTimer_c::m_instance: + 4 the time (<< 12) */
#define SND_SCENE_MGR_P   0x8042A4A8u /* SndSceneMgr::sInstance */
#define SND_MAP_P         0x80429D60u /* dAudio::g_pSndObjMap */
#define SE_FIREWORK       592
#define SE_FIREWORK_BIG   593
#define LEVEL_COND_GOAL   144         /* (SaveBlock::CheckLevelCondition: the normal / the secret goal) */
#define LEVEL_COND_SECRET 288
/* ---- this file's static data */
#define FW_OBJ            0x80309608u /* a static 36-byte object (the sinit / its destructor below) */
#define FW_POS_TABLE      (FW_OBJ + 36)  /* mVec3_c * [9]: the fireworks' offsets for 1-9 of them */
#define FW_COLORS         (FW_OBJ + 152) /* "Wm_ob_fireworks_y" / b / g / p */
#define FW_LAST           (FW_OBJ + 232) /* the last one by how many: 1up (1-3), k (4-9), star */
#define EMPTY4_A          0x802EEBA0u /* s32 [4] { -1 x 4 } (the copies the sorts start from) */
#define EMPTY4_B          0x802EEBB0u
#define EMPTY4_C          0x802EEDF0u
#define F_ZERO            0x8042BA18u /* 0.0 */
#define F_GOAL_DROP_L     0x8042BA1Cu /* 6.0 */
#define F_GOAL_DROP       0x8042BA20u /* 2.0 */
#define F_GOAL_GAP        0x8042BA24u /* 4.0 */
#define F_GOAL_SIZE       0x8042BA28u /* 0.7 */
#define F_ONE             0x8042BA2Cu /* 1.0 */
#define D_S2F             0x8042BA30u /* 0x4330000080000000 (int -> float) */
#define F_OBJ_POS         0x8042BA38u /* 2160, -30, -478 */
#define OBJ_INIT_12       0x8042CF6Cu /* (r2 - 24852) */
#define OBJ_INIT_G        0x8042CF84u /* (r2 - 24828) */
#define OBJ_G             0x80429C90u /* (r13 - 23024) */
#define OBJ_DTOR_ELEM     0x80014200u
#define OBJ_REG           0x80354C20u

void hle_getSaveGame__10dSaveMng_cFSc(ppc_context *ctx, uint8_t *base);

static uint32_t i2_slw(uint32_t v, uint32_t n) { n &= 63; return n > 31 ? 0 : v << n; }
/* player i in play: r0 = mActPlayerInfo & (one << i) (one: the register holding 1), CR0 */
static int dm_in_play(GM_CTX, uint32_t i, uint32_t one) {
    R(0) = i & 0xFF; R(3) = gm_u8(PY_ACT_INFO); R(0) = i2_slw(one, R(0)); R(0) &= R(3); CR0(ctx, R(0));
    return R(0) != 0;
}
/* getCtrlPlayer(i): the player, CR0 against 0 */
static gptr dm_player(GM_CTX, uint32_t ra, uint32_t i) {
    R(3) = i; BL(ra, hle_getCtrlPlayer__9daPyMng_cFi); CMPS(R(3), 0); return R(3);
}
static uint32_t dm_testFlag(GM_CTX, uint32_t ra, gptr p, uint32_t f) { R(3) = p; R(4) = f; BL(ra, hle_testFlag__10daPlBase_cFi); CMPS(R(3), 0); return R(3); }
static void dm_setFlag(GM_CTX, uint32_t ra, gptr p, uint32_t f) { R(3) = p; R(4) = f; BL(ra, hle_setFlag__10daPlBase_cFi); }
/* srawi with its CA; mulhw */
static uint32_t dm_srawi(GM_CTX, uint32_t v, int n) { ctx->xer_ca = (int32_t)v < 0 && (v & ((1u << n) - 1)) != 0; return (uint32_t)((int32_t)v >> n); }
static uint32_t dm_mulhw(uint32_t a, uint32_t b) { return (uint32_t)(((int64_t)(int32_t)a * (int32_t)b) >> 32); }
/* insert into a 4-slot list at k (the later ones moved up, the last one dropped), as the
   compiler's std::copy_backward: registers k (the place), t (3, then counting down), c (3 - k, its
   CA), u (k + 8: the 8-at-a-time part's count, overwritten by s), s (t << 2), p (the slot moved
   into); cr1 from k < 3. Its 8-at-a-time part can't run in a 4-slot list. */
static void dm_insert_move(GM_CTX, const char *who, gptr list, int k, int t, int c, int u, int sh, int p) {
    cr_cmp_s(ctx, 1, (int32_t)R(k), 3); R(t) = 3;
    if (!CR_BIT(ctx, 4)) return;                /* (cr1.lt) */
    uint32_t a = R(k); R(c) = 3 - a; ctx->xer_ca = 3u >= a; R(u) = R(k) + 8;
    if (CMPS(R(c), 8) > 0) rt_fatal("%s: an 8-slot move in a 4-slot list", who);
    R(sh) = R(t) << 2; R(0) = R(t) - R(k); R(p) = list + R(sh); ctx->ctr = R(0);
    if (CMPS(R(t), R(k)) <= 0) return;
    for (;;) {
        R(0) = gm_u32(R(p) - 4); R(t) -= 1; gm_set_u32(R(p), R(0)); R(p) -= 4;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
}

/* ================================================================== construction */
static void dm_init(GM_CTX, gptr self);
static void dm_ctor(GM_CTX, gptr self) {
    I2_FN(0x8005B3A0u);
    R(4) = DM_VTABLE; NV_R(31, self);
    gm_set_u32(self, R(4)); gm_set_u32(DM_P, self);
    ctx->lr = 0x8005B3C8u; dm_init(GM_PASS, self);
    R(3) = R(31);
}
static void dm_dtor(GM_CTX, gptr self, int32_t del) {
    I2_FN(0x8005B3E0u);
    int none = CMPS(self, 0) == 0;
    NV_R(31, self);
    if (!none) {
        int free = CMPS(del, 0) > 0;
        R(0) = 0; gm_set_u32(DM_P, 0);
        if (free) BL(0x8005B410u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}
/* (by use: initStage) init, no boss hitter */
static void dm_initStage(GM_CTX, gptr self) {
    I2_FN(0x8005B430u);
    NV_R(31, self);
    ctx->lr = 0x8005B448u; dm_init(GM_PASS, self);
    R(0) = (uint32_t)-1; gm_set_u32(R(31) + DM_128, R(0));
}
/* (by use: clearGoalList) */
static void dm_clearGoalList(GM_CTX, gptr self) {
    R(0) = (uint32_t)-1; R(4) = 0;
    gm_set_u8(self + DM_FW_SINGLE, 0); gm_set_u32(self + DM_136, 0);
    for (uint32_t k = 0; k < 4; k++) gm_set_u32(self + DM_GOAL_LIST + 4 * k, R(0));
}
static void dm_init(GM_CTX, gptr self) {
    ctx->f[0].d = ctx->ps1[0] = ldfs(base, F_ZERO);
    R(4) = 0; R(0) = (uint32_t)-1;
    for (uint32_t o = DM_MODE; o <= DM_GOAL_NUM; o += 4) gm_set_u32(self + o, 0);
    for (uint32_t k = 0; k < 4; k++) gm_set_u32(self + DM_GOAL_LIST + 4 * k, R(0));
    for (uint32_t k = 0; k < 3; k++) stfs(base, self + DM_CENTER + 4 * k, ctx->f[0].d);
    gm_set_u32(self + DM_NOT_GOAL_TIMER, 0);
    for (uint32_t o = DM_FW_ON; o <= DM_FW_COLOR; o++) gm_set_u8(self + o, 0);
    for (uint32_t k = 0; k < 3; k++) stfs(base, self + DM_FW_POS + 4 * k, ctx->f[0].d);
    gm_set_u32(self + DM_FRAMES, 0); gm_set_u32(self + DM_132, R(0)); gm_set_u32(self + DM_136, 0);
    gm_set_u32(self + DM_88, 0); gm_set_u32(self + DM_92, 0);
    for (uint32_t k = 0; k < 4; k++) { gm_set_u32(self + DM_DEMO_NO + 4 * k, R(0)); gm_set_u32(self + DM_COURSE_OUT + 4 * k, R(0)); }
    gm_set_u32(self + DM_TORIDE_PLAYER, R(0)); gm_set_u32(self + DM_BOSS_DOWN, R(0)); gm_set_u32(self + DM_148, 0);
}

/* ================================================================== modes */
static void dm_goal(GM_CTX, gptr self);
static void dm_courseClear(GM_CTX, gptr self);
static void dm_control(GM_CTX, gptr self);
static void dm_controlEx(GM_CTX, gptr self);
/* (by use: execute) the counters, then the mode's step (tail calls) */
static void dm_execute(GM_CTX, gptr self) {
    R(4) = gm_u32(self + DM_FRAMES);
    if (CMPS(R(4), 0) != 0) { R(0) = R(4) + 1; gm_set_u32(self + DM_FRAMES, R(0)); }
    R(4) = gm_u32(self + DM_TIMER);
    if (CMPS(R(4), 0) != 0) { R(0) = R(4) - 1; gm_set_u32(self + DM_TIMER, R(0)); }
    R(0) = gm_u32(self + DM_MODE);
    if (CMPS(R(0), MODE_GOAL) == 0) dm_goal(GM_PASS, self);
    else if (CMPS(R(0), MODE_COURSE_CLEAR) == 0) dm_courseClear(GM_PASS, self);
    else if (CMPS(R(0), MODE_CONTROL) == 0) dm_control(GM_PASS, self);
    else if (CMPS(R(0), MODE_CONTROL_EX) == 0) dm_controlEx(GM_PASS, self);
}
static void dm_setDemoMode(GM_CTX, gptr self, uint32_t mode, uint32_t state) { (void)ctx; gm_set_u32(self + DM_MODE, mode); gm_set_u32(self + DM_STATE, state); }
static void dm_disableDemoControl(GM_CTX, uint32_t on);
static void dm_releaseDemoMode(GM_CTX, gptr self, uint32_t on) {
    I2_FN(0x8005B5D0u);
    NV_R(31, self);
    R(4) = on; ctx->lr = 0x8005B5E8u; dm_disableDemoControl(GM_PASS, R(4));
    R(0) = 0; gm_set_u32(R(31) + DM_MODE, 0);
}
/* (by use: isDemoMode(mode), isDemoState(mode, state)) */
static uint32_t dm_isDemoMode(GM_CTX, gptr self, uint32_t mode) {
    R(0) = gm_u32(self + DM_MODE); R(0) = mode - R(0); R(0) = cntlzw(R(0)); R(3) = R(0) >> 5; return R(3);
}
static uint32_t dm_isDemoState(GM_CTX, gptr self, uint32_t mode, uint32_t state) {
    I2_FN(0x8005B630u);
    NV_R(31, state); NV_R(30, self);
    ctx->lr = 0x8005B650u; dm_isDemoMode(GM_PASS, self, mode);
    if (CMPS(R(3), 0) == 0) { R(3) = 0; return R(3); }
    R(0) = gm_u32(R(30) + DM_STATE);
    R(3) = CMPS(R(31), R(0)) == 0 ? 1 : 0; return R(3);
}
/* (by use: startNotGoalTimer) and the timer: when it runs out, the players who missed the pole
   (and the Yoshis without a rider) stop */
static void dm_startNotGoalTimer(GM_CTX, gptr self) { R(0) = 80; gm_set_u32(self + DM_NOT_GOAL_TIMER, R(0)); }
static void dm_notGoalTimer(GM_CTX, gptr self) {
    I2_FN(0x8005B6A0u);
    R(0) = gm_u32(self + DM_NOT_GOAL_TIMER);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t a = R(0); R(0) = a - 1; ctx->xer_ca = R(0) < a; }   /* (addic.) */
    CR0(ctx, R(0)); gm_set_u32(self + DM_NOT_GOAL_TIMER, R(0));
    if (R(0)) return;
    R(0) = gm_u8(EXEC_STOP_REQ); NV_R(31, 0); R(0) &= 0xF0; gm_set_u8(EXEC_STOP_REQ, (uint8_t)R(0));
    for (;;) {
        gptr p = dm_player(GM_PASS, 0x8005B6E4u, R(31));
        if (p) i2_vcall(ctx, base, 0x8005B6FCu, p, VT_NOT_GOAL_STOP, 12);
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
    for (NV_R(30, 0);;) {
        R(3) = R(30); BL(0x8005B714u, hle_fn_8005FB70);   /* (daPyMng_c::getYoshi) */
        int none = CMPS(R(3), 0) == 0;
        NV_R(31, R(3));
        if (!none) {
            i2_vcall(ctx, base, 0x8005B730u, R(3), VT_YOSHI_PLR, 12);
            R(0) = (uint32_t)(int8_t)gm_u8(R(3));
            if (CMPS(R(0), -1) == 0) i2_vcall(ctx, base, 0x8005B754u, R(31), VT_NOT_GOAL_STOP, 12);
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* ================================================================== the goal */
/* setGoalDemoList(player): the next free place, -1 when full */
static uint32_t dm_setGoalDemoList(GM_CTX, gptr self, uint32_t plr) {
    R(0) = 4; R(5) = self; R(6) = 0; ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(5) + DM_GOAL_LIST);
        if (CMPS(R(0), -1) == 0) {
            R(0) = R(6) << 2; R(5) = self + R(0); R(3) = R(6); gm_set_u32(R(5) + DM_GOAL_LIST, plr); return R(3);
        }
        R(5) += 4; R(6) += 1;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = (uint32_t)-1; return R(3);
}
/* (by use: isAllGoal) everyone who takes part is on the list */
static uint32_t dm_isAllGoal(GM_CTX, gptr self) {
    I2_FN(0x8005B7D0u);
    NV_R(31, self);
    BL(0x8005B7E8u, hle_getEntryNum__9daPyMng_cFv);
    R(0) = gm_u32(R(31) + DM_GOAL_NUM); R(0) = R(3) - R(0); R(0) = cntlzw(R(0)); R(3) = R(0) >> 5;
    return R(3);
}
static void dm_stopBgmGoalDemo(GM_CTX, gptr self) {
    R(0) = gm_u8(self + DM_BGM_STOPPED);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 1; gm_set_u8(self + DM_BGM_STOPPED, 1);
    R(4) = 1; R(3) = gm_u32(SND_SCENE_MGR_P);
    fn_8019be60__11SndSceneMgrFi_8019BD20(ctx, base);   /* (a tail call) */
}
/* getPoleBelowPlayer(player): the one before it on the list, -1 */
static uint32_t dm_getPoleBelowPlayer(GM_CTX, gptr self, uint32_t plr) {
    R(0) = gm_u32(self + DM_GOAL_NUM); R(5) = self; R(6) = 0; ctx->ctr = R(0);
    if (CMPS(R(0), 0) > 0) {
        for (;;) {
            R(0) = gm_u32(R(5) + DM_GOAL_LIST);
            if (CMPS(plr, R(0)) == 0 && CMPS(R(6), 0) != 0) {
                R(0) = (R(6) - 1) << 2; R(3) = self + R(0); R(3) = gm_u32(R(3) + DM_GOAL_LIST); return R(3);
            }
            R(5) += 4; R(6) += 1;
            if (--ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    R(3) = (uint32_t)-1; return R(3);
}
static void dm_fireworksSetup(GM_CTX, gptr self);
/* (by use: goal step 0) once everyone on the pole is there: the list sorted by height (the lowest
   first), each player's place and the height to stand at on the ground below, the music, the
   not-goal timer, the fireworks */
static void dm_goalStart(GM_CTX, gptr self) {
    I2_FN(0x8005B8A0u);
    gptr sp = gm_frame_sp;
    const gptr byPlace = sp + 32, order = sp + 16, ground = sp + 8;
    R(6) = EMPTY4_A; R(5) = gm_u32(R(6)); NV_R(26, self);
    gm_set_u32(byPlace, R(5)); R(4) = gm_u32(R(6) + 4); NV_R(24, byPlace); R(3) = gm_u32(R(6) + 8);
    NV_R(30, 0); R(0) = gm_u32(R(6) + 12); NV_R(25, 1);
    gm_set_u32(byPlace + 4, R(4)); gm_set_u32(byPlace + 8, R(3)); gm_set_u32(byPlace + 12, R(0));
    for (;;) {                                  /* (each player on the pole, by its place) */
        if (dm_in_play(GM_PASS, R(30), R(25))) {
            gptr p = dm_player(GM_PASS, 0x8005B914u, R(30));
            NV_R(23, p);
            if (p) {
                R(0) = gm_u32(R(26) + DM_FLAGS) & 4; CR0(ctx, R(0));
                if (R(0)) {
                    if (dm_testFlag(GM_PASS, 0x8005B934u, p, FL_GOAL_POLE) != 0
                        && dm_testFlag(GM_PASS, 0x8005B948u, R(23), FL_GOAL_ON_POLE) == 0) { R(11) = sp + 96; return; }   /* (not there yet) */
                } else if (dm_testFlag(GM_PASS, 0x8005B95Cu, p, FL_GOAL_ON_POLE) == 0) { R(11) = sp + 96; return; }
                if (dm_testFlag(GM_PASS, 0x8005B970u, R(23), FL_GOAL_ON_POLE) != 0) {
                    R(0) = gm_u32(R(23) + PL_GOAL_PLACE) << 2; gm_set_u32(R(24) + R(0), R(30));
                }
            }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    /* by height: each one inserted before the first one it isn't above */
    R(6) = EMPTY4_B; R(5) = gm_u32(R(6)); gm_set_u32(order, R(5)); NV_R(30, byPlace);
    R(4) = gm_u32(R(6) + 4); NV_R(25, order); R(3) = gm_u32(R(6) + 8); NV_R(28, 0);
    R(0) = gm_u32(R(6) + 12); NV_R(31, 0x80000000u);
    gm_set_u32(order + 4, R(4)); gm_set_u32(order + 8, R(3)); gm_set_u32(order + 12, R(0));
    for (;;) {
        NV_R(29, gm_u32(R(30)));
        if (CMPS(R(29), -1) != 0) {
            gptr p = dm_player(GM_PASS, 0x8005B9D8u, R(29));
            NV_R(24, p);
            if (p) {
                R(0) = gm_u32(order);
                if (CMPS(R(0), -1) == 0) gm_set_u32(order, R(29));
                else {
                    NV_R(23, order);
                    for (NV_R(27, 0);;) {
                        R(3) = gm_u32(R(23));
                        if (CMPS(R(3), -1) == 0) { R(0) = R(27) << 2; gm_set_u32(R(25) + R(0), R(29)); break; }
                        BL(0x8005BA1Cu, hle_getCtrlPlayer__9daPyMng_cFi);
                        ctx->f[1].d = ctx->ps1[1] = ldfs(base, R(24) + PL_POS_Y);
                        ctx->f[0].d = ctx->ps1[0] = ldfs(base, R(3) + PL_POS_Y);
                        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));   /* (cror: <=) */
                        if (CR_BIT(ctx, 2)) {
                            dm_insert_move(GM_PASS, "daPyDemoMng_c (goal order)", order, 27, 3, 8, 4, 4, 5);
                            R(0) = R(27) << 2; gm_set_u32(R(25) + R(0), R(29));
                            break;
                        }
                        NV_R(27, R(27) + 1); NV_R(23, R(23) + 4);
                        if (CMPS(R(27), 4) >= 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
        NV_R(28, R(28) + 1); NV_R(30, R(30) + 4);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    /* the ground below the lowest one, and the heights to stand at, one above the other */
    R(3) = gm_u32(order); R(0) = 0; gm_set_u32(R(26) + DM_GOAL_NUM, 0);
    ctx->f[0].d = ctx->ps1[0] = ldfs(base, F_ZERO);
    int none = CMPS(R(3), -1) == 0;
    stfs(base, ground, ctx->f[0].d);
    if (!none) {
        gptr p = dm_player(GM_PASS, 0x8005BB9Cu, R(3));
        NV_R(23, p);
        if (p) {
            BL(0x8005BBACu, fn_800510F0);
            R(5) = gm_u8(R(23) + PL_LINE); R(3) = R(23) + PL_POS; R(4) = ground; R(6) = 1; R(7) = (uint32_t)-1;
            BL(0x8005BBC4u, checkGround__5dBc_cFPC7mVec3_cPfUcUcSc_800757B0);
            R(0) = gm_u8(R(23) + PL_LAYER);
            if (CMPU(R(0), 2) == 0) {
                ctx->f[1].d = ctx->ps1[1] = ldfs(base, ground); ctx->f[0].d = ctx->ps1[0] = ldfs(base, F_GOAL_DROP_L);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d); stfs(base, ground, ctx->f[0].d);
            } else {
                R(0) = gm_u32(R(23) + PL_RIDE);
                if (CMPS(R(0), 3) != 0 && CMPS(R(0), 0) != 0) {
                    ctx->f[1].d = ctx->ps1[1] = ldfs(base, ground); ctx->f[0].d = ctx->ps1[0] = ldfs(base, F_GOAL_DROP);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d); stfs(base, ground, ctx->f[0].d);
                }
            }
        }
        NV_FL(30, ldfs(base, F_GOAL_GAP)); NV_R(25, R(26)); NV_FL(31, ldfs(base, F_GOAL_SIZE));
        NV_R(24, order);
        for (NV_R(23, 0);;) {
            R(3) = gm_u32(R(24)); gm_set_u32(R(25) + DM_GOAL_LIST, R(3));
            if (CMPS(R(3), -1) != 0) {
                R(4) = gm_u32(R(26) + DM_GOAL_NUM); R(0) = R(4) + 1; gm_set_u32(R(26) + DM_GOAL_NUM, R(0));
                gptr q = dm_player(GM_PASS, 0x8005BC3Cu, R(3));
                if (q) {
                    ctx->f[0].d = ctx->ps1[0] = ldfs(base, q + PL_POS_Y);
                    ctx->f[1].d = ctx->ps1[1] = ldfs(base, ground);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[30].d + ctx->f[0].d);
                    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
                    if (CR_BIT(ctx, 1)) { ctx->f[1].u = ctx->f[0].u; stfs(base, ground, ctx->f[0].d); }   /* (fmr) */
                    ctx->f[0].d = frsp(ctx->f[1].d);
                    stfs(base, q + PL_GOAL_Y, ctx->f[0].d);
                    ctx->f[1].d = ctx->ps1[1] = ldfs(base, q + PL_SIZE_Y);
                    ctx->f[0].d = ctx->ps1[0] = ldfs(base, ground);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d * ctx->f[1].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                    stfs(base, ground, ctx->f[0].d);
                }
            }
            NV_R(23, R(23) + 1); NV_R(25, R(25) + 4);
            int more = CMPS(R(23), 4) < 0;
            NV_R(24, R(24) + 4);
            if (!more) break;
            GM_LOOP();
        }
    }
    BL(0x8005BC94u, hle_fn_80102220);
    R(3) = gm_u32(DM_P); ctx->lr = 0x8005BC9Cu; dm_stopBgmGoalDemo(GM_PASS, R(3));
    R(3) = 1; R(4) = 10; R(0) = 0;
    gm_set_u32(R(26) + DM_STATE, 1); R(3) = R(26); gm_set_u32(R(26) + DM_TIMER, 10); gm_set_u32(R(26) + DM_WALK_IDX, 0);
    ctx->lr = 0x8005BCBCu; dm_startNotGoalTimer(GM_PASS, R(3));
    R(3) = R(26); ctx->lr = 0x8005BCC4u; dm_fireworksSetup(GM_PASS, R(3));
    R(11) = sp + 96;
}
/* (by use: goal step 1) everyone on the list jumps off the pole */
static void dm_goalJump(GM_CTX, gptr self, uint32_t fn, uint32_t flag, int set_state) {
    I2_FN(fn); /* FNADDR 0x8005BCF0 0x8005C130 */
    const uint32_t o = fn == 0x8005BCF0u ? 0 : 0x8005C14Cu - 0x8005BD14u;   /* (the loop's offset in the second copy) */
    if (set_state) { R(0) = 2; NV_R(31, self); NV_R(30, 0); gm_set_u32(self + DM_STATE, 2); }
    else { NV_R(31, self); NV_R(30, 0); }
    for (;;) {
        R(3) = gm_u32(R(31) + DM_GOAL_LIST);
        if (CMPS(R(3), -1) != 0) {
            gptr p = dm_player(GM_PASS, 0x8005BD24u + o, R(3));
            if (p) dm_setFlag(GM_PASS, 0x8005BD34u + o, p, flag);
        }
        NV_R(30, R(30) + 1); NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}
/* (by use: goal step 2) once all on the pole have landed: the walk away, from the last one */
static void dm_goalLanded(GM_CTX, gptr self) {
    I2_FN(0x8005BD60u);
    NV_R(28, self);
    R(0) = gm_u32(self + DM_FLAGS) & 2; CR0(ctx, R(0));
    if (!R(0)) return;
    NV_R(29, 0); NV_R(31, 1);
    for (;;) {
        if (dm_in_play(GM_PASS, R(29), R(31))) {
            gptr p = dm_player(GM_PASS, 0x8005BDB0u, R(29));
            NV_R(30, p);
            if (p && dm_testFlag(GM_PASS, 0x8005BDC4u, p, FL_GOAL_POLE) != 0
                  && dm_testFlag(GM_PASS, 0x8005BDD8u, R(30), FL_GOAL_LANDED) == 0) return;
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(28) + DM_GOAL_NUM); R(5) = 0; R(4) = 3; R(0) = 10; R(3) -= 1;
    gm_set_u32(R(28) + DM_FRAMES, 0); gm_set_u32(R(28) + DM_STATE, 3);
    gm_set_u32(R(28) + DM_WALK_IDX, R(3)); gm_set_u32(R(28) + DM_TIMER, 10);
}
/* (by use: goal step 3) one walks away every 10 frames; the music's ending once they start */
static void dm_goalWalk(GM_CTX, gptr self) {
    I2_FN(0x8005BE30u);
    NV_R(31, self);
    R(0) = gm_u32(self + DM_WALK_IDX);
    int c = CMPS(R(0), 0);
    if (c < 0) { R(0) = 4; gm_set_u32(self + DM_STATE, 4); return; }
    if (c == 0) {
        R(0) = gm_u32(self + DM_FRAMES);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(self + DM_FW_ON);
            int fw = CMPS(R(0), 0) != 0;
            R(3) = gm_u32(SND_SCENE_MGR_P); R(4) = fw ? 1 : 0;
            BL(fw ? 0x8005BE84u : 0x8005BE94u, fn_8019C1E0);   /* (the goal's music ending, with fireworks or not) */
            R(3) = gm_u32(R(31) + DM_FRAMES); R(0) = R(3) + 1; gm_set_u32(R(31) + DM_FRAMES, R(0));
        }
    }
    R(0) = gm_u32(R(31) + DM_TIMER);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(31) + DM_WALK_IDX) << 2; R(3) = R(31) + R(0); R(3) = gm_u32(R(3) + DM_GOAL_LIST);
    BL(0x8005BEC0u, hle_getCtrlPlayer__9daPyMng_cFi);
    R(6) = gm_u32(R(31) + DM_WALK_IDX);
    int none = CMPS(R(3), 0) == 0;
    R(4) = gm_u32(R(31) + DM_GOAL_NUM); R(0) = R(6) - 1; R(5) = R(6) + 1;
    gm_set_u32(R(31) + DM_WALK_IDX, R(0)); R(0) = R(4) - R(5);
    if (none) return;
    gm_set_u32(R(3) + PL_GOAL_WAIT, R(0));
    dm_setFlag(GM_PASS, 0x8005BEECu, R(3), FL_GOAL_WALK);
    R(0) = 10; gm_set_u32(R(31) + DM_TIMER, 10);
}
/* (by use: goal step 4) once all have walked away: done */
static void dm_goalWalked(GM_CTX, gptr self) {
    I2_FN(0x8005BF10u);
    NV_R(31, 1); NV_R(29, 0); NV_R(28, self);
    for (;;) {
        if (dm_in_play(GM_PASS, R(29), R(31))) {
            gptr p = dm_player(GM_PASS, 0x8005BF54u, R(29));
            NV_R(30, p);
            if (p && dm_testFlag(GM_PASS, 0x8005BF68u, p, FL_GOAL_POLE) != 0
                  && dm_testFlag(GM_PASS, 0x8005BF7Cu, R(30), FL_GOAL_WALKED) == 0) return;
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(28) + DM_FLAGS); R(0) = 5; gm_set_u32(R(28) + DM_STATE, 5);
    R(0) = R(3) | 8; gm_set_u32(R(28) + DM_FLAGS, R(0));
}
/* (by use: goal step 5) someone on the pole still waits: flag 0x10 */
static void dm_goalWait(GM_CTX, gptr self) {
    I2_FN(0x8005BFD0u);
    gptr sp = gm_frame_sp;
    NV_R(27, self); NV_R(30, 0); NV_R(28, 0); NV_R(31, 1);
    for (;;) {
        if (dm_in_play(GM_PASS, R(28), R(31))) {
            gptr p = dm_player(GM_PASS, 0x8005C010u, R(28));
            NV_R(29, p);
            if (p && dm_testFlag(GM_PASS, 0x8005C024u, p, FL_GOAL_POLE) != 0
                  && dm_testFlag(GM_PASS, 0x8005C038u, R(29), FL_GOAL_WAIT) != 0) { NV_R(30, 1); break; }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(30), 0) != 0) { R(0) = gm_u32(R(27) + DM_FLAGS) | 0x10; gm_set_u32(R(27) + DM_FLAGS, R(0)); }
    else { R(0) = gm_u32(R(27) + DM_FLAGS) & ~0x10u; gm_set_u32(R(27) + DM_FLAGS, R(0)); }
    R(11) = sp + 32;
}
static void dm_center(GM_CTX, gptr self);
/* (mode 1) the goal: its step, the not-goal timer, the centre */
static void dm_goal(GM_CTX, gptr self) {
    I2_FN(0x8005C090u);
    NV_R(31, self);
    R(0) = gm_u32(self + DM_STATE);
    if (CMPS(R(0), 0) == 0) { ctx->lr = 0x8005C0E0u; dm_goalStart(GM_PASS, self); }
    else if (CMPS(R(0), 1) == 0) { ctx->lr = 0x8005C0E8u; dm_goalJump(GM_PASS, self, 0x8005BCF0u, FL_GOAL_JUMP, 1); }
    else if (CMPS(R(0), 2) == 0) { ctx->lr = 0x8005C0F0u; dm_goalLanded(GM_PASS, self); }
    else if (CMPS(R(0), 3) == 0) { ctx->lr = 0x8005C0F8u; dm_goalWalk(GM_PASS, self); }
    else if (CMPS(R(0), 4) == 0) { ctx->lr = 0x8005C100u; dm_goalWalked(GM_PASS, self); }
    else if (CMPS(R(0), 5) == 0) { ctx->lr = 0x8005C108u; dm_goalWait(GM_PASS, self); }
    R(3) = R(31); ctx->lr = 0x8005C110u; dm_notGoalTimer(GM_PASS, R(3));
    R(3) = R(31); ctx->lr = 0x8005C118u; dm_center(GM_PASS, R(3));
}
/* (by use: goalClear) the demo off, everyone on the list cleared */
static void dm_goalClear(GM_CTX, gptr self) {
    I2_FN(0x8005C1A0u);
    R(4) = 0; R(5) = 0; NV_R(30, self);
    ctx->lr = 0x8005C1C4u; dm_setDemoMode(GM_PASS, self, 0, 0);
    for (NV_R(31, 0);;) {
        R(3) = gm_u32(R(30) + DM_GOAL_LIST);
        if (CMPS(R(3), -1) != 0) {
            gptr p = dm_player(GM_PASS, 0x8005C1D8u, R(3));
            if (p) dm_setFlag(GM_PASS, 0x8005C1E8u, p, FL_GOAL_CLEAR);
        }
        NV_R(31, R(31) + 1); NV_R(30, R(30) + 4);
        if (CMPS(R(31), 4) >= 0) break;
        GM_LOOP();
    }
}
/* (by use: isGoalReady) everyone on the pole has flag 110 */
static uint32_t dm_isGoalReady(GM_CTX) {
    I2_FN(0x8005C210u);
    NV_R(31, 1); NV_R(29, 0);
    for (;;) {
        if (dm_in_play(GM_PASS, R(29), R(31))) {
            gptr p = dm_player(GM_PASS, 0x8005C24Cu, R(29));
            NV_R(30, p);
            if (p && dm_testFlag(GM_PASS, 0x8005C260u, p, FL_GOAL_POLE) != 0
                  && dm_testFlag(GM_PASS, 0x8005C274u, R(30), FL_GOAL_READY) == 0) { R(3) = 0; return R(3); }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 1; return R(3);
}

/* ================================================================== the course clear */
/* (by use: shootFirework) the next one: a random colour (never the last one's), the big one last */
static void dm_shootFirework(GM_CTX, gptr self) {
    I2_FN(0x8005C2B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, FW_OBJ); NV_R(30, self);
    R(0) = gm_u8(self + DM_FW_ON); cr_cmp_s(ctx, 1, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 6)) return;                 /* (cr1.eq: none) */
    R(7) = gm_u8(self + DM_FW_NUM); R(6) = gm_u8(self + DM_FW_LEFT);
    if (CMPU(R(6), R(7)) >= 0) return;
    R(0) = R(7) - 1;
    ctx->f[0].d = ctx->ps1[0] = ldfs(base, self + DM_FW_POS + 8);
    R(5) = R(0) << 2; R(4) = FW_POS_TABLE;
    ctx->f[1].d = ctx->ps1[1] = ldfs(base, self + DM_FW_POS + 4);
    R(0) = (uint32_t)((int32_t)R(6) * 12);
    ctx->f[2].d = ctx->ps1[2] = ldfs(base, self + DM_FW_POS);
    int last = CMPS(R(6), 0) == 0;
    R(4) = gm_u32(R(4) + R(5));
    stfs(base, sp + 24, ctx->f[2].d); R(3) = R(4) + R(0);
    stfs(base, sp + 28, ctx->f[1].d); stfs(base, sp + 32, ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = ldfs(base, R(4) + R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d); stfs(base, sp + 24, ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = ldfs(base, R(3) + 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d); stfs(base, sp + 28, ctx->f[0].d);
    if (last) {
        if (CR_BIT(ctx, 6)) return;
        if (CMPU(R(7), 10) >= 0) return;
        R(0) = (R(7) << 2) & 0x3FC; R(3) = FW_LAST; R(3) = gm_u32(R(3) + R(0));
        R(5) = sp + 24; R(4) = 0; R(6) = 0; R(7) = 0;
        BL(0x8005C36Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        NV_R(31, gm_u32(SND_MAP_P)); R(3) = sp + 16; R(4) = sp + 24;
        BL(0x8005C37Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31); R(5) = sp + 16; R(4) = SE_FIREWORK_BIG; R(6) = 0;
        BL(0x8005C390u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        return;
    }
    R(3) = 6; BL(0x8005C39Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = gm_u8(R(30) + DM_FW_COLOR); R(8) = FW_COLORS; R(5) = sp + 24; R(4) = 0;
    R(3) = R(0) + R(3); R(6) = 0; R(3) += 1; R(7) = 0;
    R(0) = (R(3) << 2) & 0xC; R(3) &= 3; gm_set_u8(R(30) + DM_FW_COLOR, (uint8_t)R(3));
    R(3) = gm_u32(R(8) + R(0));
    BL(0x8005C3D0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    NV_R(31, gm_u32(SND_MAP_P)); R(3) = sp + 8; R(4) = sp + 24;
    BL(0x8005C3E0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31); R(5) = sp + 8; R(4) = SE_FIREWORK; R(6) = 0;
    BL(0x8005C3F4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}
/* the course clear's scenes: the world map, (a castle / the 3-4 ghost house... first time: the
   cutscene) */
static void dm_toCutscene(GM_CTX, gptr self) {
    R(5) = gm_u32(STAGE_P); R(4) = 0; R(3) = 1; R(0) = 3;
    gm_set_u8(R(5) + 185, 0); gm_set_u8(R(5) + 184, 1); gm_set_u8(R(5) + 181, 1);
    gm_set_u32(self + DM_STATE, R(0));
}
/* (mode 2) the course clear: the fireworks (after 6 seconds), then the next scene */
static void dm_courseClear(GM_CTX, gptr self) {
    I2_FN(0x8005C410u);
    NV_R(31, self);
    R(0) = gm_u32(self + DM_STATE);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(self + DM_FW_ON);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(self + DM_FRAMES);
            if (CMPS(R(0), 360) >= 0) {
                R(5) = gm_u8(self + DM_FW_NUM); R(4) = 10; R(0) = 1;
                gm_set_u8(self + DM_FW_LEFT, (uint8_t)R(5)); gm_set_u32(self + DM_TIMER, 10); gm_set_u32(self + DM_STATE, 1);
            }
        } else {
            ctx->lr = 0x8005C490u; dm_isGoalReady(GM_PASS);
            if (CMPS(R(3), 0) != 0) { R(3) = 2; R(0) = 28; gm_set_u32(R(31) + DM_STATE, 2); gm_set_u32(R(31) + DM_TIMER, 28); }
        }
    } else if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u32(self + DM_TIMER);
        if (CMPS(R(0), 0) == 0) {
            R(4) = gm_u8(self + DM_FW_LEFT); R(0) = R(4) - 1; gm_set_u8(self + DM_FW_LEFT, (uint8_t)R(0));
            ctx->lr = 0x8005C4C8u; dm_shootFirework(GM_PASS, self);
            R(0) = gm_u8(R(31) + DM_FW_LEFT); R(3) = 28; gm_set_u32(R(31) + DM_TIMER, 28);
            if (CMPS(R(0), 0) == 0) { R(3) = 2; R(0) = 60; gm_set_u32(R(31) + DM_STATE, 2); gm_set_u32(R(31) + DM_TIMER, 60); }
        }
    } else if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u32(self + DM_TIMER);
        if (CMPS(R(0), 0) == 0) {
            R(4) = gm_u32(INFO_P); R(0) = 0; gm_set_u32(R(4) + INFO_FIREWORKS, 0);
            R(0) = gm_u8(self + DM_FW_SINGLE);
            if (CMPS(R(0), 0) != 0) { R(4) = gm_u32(INFO_P); R(0) = 1; gm_set_u32(R(4) + INFO_FIREWORKS, 1); }
            R(5) = gm_u32(INFO_P); R(4) = SGI; R(0) = gm_u8(self + DM_FW_NUM);
            gm_set_u32(R(5) + INFO_ZOROME, R(0));
            R(5) = gm_u32(self + DM_SECRET); R(0) = gm_u32(SGI + 8);
            R(3) = (uint32_t)-(int32_t)R(5); R(3) |= R(5);
            int normal = CMPS(R(0), 1) == 0;
            R(0) = R(3) >> 31; gm_set_u32(GOAL_TYPE, R(0));
            int cut = 0;
            if (normal) {
                NV_R(30, gm_u8(R(4) + 12)); NV_R(29, gm_u8(R(4) + 13));
                if (CMPU(R(30), 9) <= 0 && CMPU(R(29), 41) <= 0) {
                    if (CMPS(R(29), 3) == 0 && CMPS(R(30), 2) == 0) {   /* (3-4: its two goals) */
                        R(3) = gm_u32(SAVE_MNG_P); R(4) = (uint32_t)-1;
                        BL(0x8005C588u, hle_getSaveGame__10dSaveMng_cFSc);
                        R(0) = gm_u32(R(31) + DM_SECRET); NV_R(28, R(3));
                        int checked = 0;
                        if (CMPS(R(0), 0) == 0) {
                            R(4) = R(30); R(5) = R(29); R(6) = LEVEL_COND_GOAL;
                            BL(0x8005C5A8u, hle_CheckLevelCondition__9SaveBlockFiii);
                            if (CMPS(R(3), 0) == 0) { cut = 1; checked = 1; }
                        }
                        if (!checked) {
                            R(0) = gm_u32(R(31) + DM_SECRET);
                            if (CMPS(R(0), 0) != 0) {
                                R(3) = R(28); R(4) = R(30); R(5) = R(29); R(6) = LEVEL_COND_SECRET;
                                BL(0x8005C5D0u, hle_CheckLevelCondition__9SaveBlockFiii);
                                if (CMPS(R(3), 0) == 0) cut = 1;
                            }
                        }
                    } else {
                        R(3) = R(30); R(4) = R(29); BL(0x8005C608u, hle_IsCourseClear__6dWmLibFii);
                        if (CMPS(R(3), 0) == 0) cut = 1;
                    }
                }
            }
            if (cut) dm_toCutscene(GM_PASS, R(31));
            else {
                R(3) = 3; R(4) = 0; R(5) = 0; R(6) = 5;
                BL(0x8005C648u, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
                R(0) = 0; gm_set_u32(R(31) + DM_MODE, 0);
            }
        }
    } else if (CMPS(R(0), 3) == 0) {
        R(3) = gm_u32(STAGE_P); R(0) = gm_u8(R(3) + 182);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(3) + 183);
            int a = CMPS(R(0), 0) != 0;
            R(3) = 3; R(4) = 0; R(5) = a ? 0 : 2; R(6) = 1;
            BL(a ? 0x8005C684u : 0x8005C69Cu, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
        }
    }
    R(3) = R(31); ctx->lr = 0x8005C6A4u; dm_center(GM_PASS, R(3));
}
/* (by use: calcCenter) the centre of the players on the pole (mode 1: all three coordinates) */
static void dm_center(GM_CTX, gptr self) {
    I2_FN(0x8005C6D0u);
    gptr sp = gm_frame_sp;
    ctx->f[0].d = ctx->ps1[0] = ldfs(base, F_ZERO);
    NV_R(27, self); stfs(base, sp + 20, ctx->f[0].d);
    NV_R(30, 0); NV_R(28, 0); NV_R(31, 1);
    stfs(base, sp + 24, ctx->f[0].d); stfs(base, sp + 28, ctx->f[0].d);
    for (;;) {
        if (dm_in_play(GM_PASS, R(28), R(31))) {
            gptr p = dm_player(GM_PASS, 0x8005C720u, R(28));
            NV_R(29, p);
            if (p && dm_testFlag(GM_PASS, 0x8005C734u, p, FL_GOAL_POLE) != 0) {
                ctx->f[1].d = ctx->ps1[1] = ldfs(base, sp + 20); NV_R(30, R(30) + 1);
                ctx->f[0].d = ctx->ps1[0] = ldfs(base, R(29) + PL_POS);
                ctx->f[3].d = ctx->ps1[3] = ldfs(base, sp + 24);
                ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d + ctx->f[0].d);
                ctx->f[2].d = ctx->ps1[2] = ldfs(base, R(29) + PL_POS + 4);
                ctx->f[1].d = ctx->ps1[1] = ldfs(base, sp + 28);
                ctx->f[0].d = ctx->ps1[0] = ldfs(base, R(29) + PL_POS + 8);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
                stfs(base, sp + 20, ctx->f[4].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                stfs(base, sp + 24, ctx->f[2].d); stfs(base, sp + 28, ctx->f[0].d);
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    if (CMPS(R(30), 0) != 0) {
        R(0) = gm_u32(R(27) + DM_MODE);
        if (CMPS(R(0), MODE_GOAL) == 0) {
            R(3) = R(30) ^ 0x80000000u; R(0) = 0x43300000u; gm_set_u32(sp + 36, R(3));
            ctx->f[1].u = ld64(base, D_S2F); gm_set_u32(sp + 32, R(0));
            ctx->f[3].d = ctx->ps1[3] = ldfs(base, F_ONE);
            ctx->f[0].u = ld64(base, sp + 32);
            ctx->f[2].d = ctx->ps1[2] = ldfs(base, sp + 28);
            ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d - ctx->f[1].d);
            ctx->f[1].d = ctx->ps1[1] = ldfs(base, sp + 24);
            ctx->f[0].d = ctx->ps1[0] = ldfs(base, sp + 20);
            ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d / ctx->f[4].d);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[3].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[3].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[3].d);
            stfs(base, sp + 16, ctx->f[2].d); stfs(base, sp + 8, ctx->f[0].d); stfs(base, sp + 12, ctx->f[1].d);
            stfs(base, R(27) + DM_CENTER, ctx->f[0].d); stfs(base, R(27) + DM_CENTER + 4, ctx->f[1].d);
            stfs(base, R(27) + DM_CENTER + 8, ctx->f[2].d);
        } else {
            R(3) = R(30) ^ 0x80000000u; R(0) = 0x43300000u; gm_set_u32(sp + 36, R(3));
            ctx->f[2].u = ld64(base, D_S2F); gm_set_u32(sp + 32, R(0));
            ctx->f[0].d = ctx->ps1[0] = ldfs(base, sp + 20);
            ctx->f[1].u = ld64(base, sp + 32);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d / ctx->f[1].d);
            stfs(base, R(27) + DM_CENTER, ctx->f[0].d);
        }
    }
    R(11) = sp + 64;
}
/* (by use: setFireworks) the timer's seconds: alone, as many as its last digit (when allowed,
   none for 0: one); with others, its last two digits the same (11, 22, ...) */
static void dm_fireworksSetup(GM_CTX, gptr self) {
    I2_FN(0x8005C830u);
    R(0) = 0; NV_R(31, self);
    gm_set_u8(self + DM_FW_ON, 0); gm_set_u8(self + DM_FW_NUM, 0);
    R(0) = gm_u32(INFO_FLAGS) & 0x10; CR0(ctx, R(0));
    if (R(0)) return;
    R(4) = gm_u32(STAGE_TIMER_P); R(3) = 0x66660000u; R(7) = 0x66666667u;
    R(3) = gm_u32(R(4) + 4); R(0) = R(3) + 4095;
    R(0) = dm_srawi(GM_PASS, R(0), 12);
    R(8) = (uint32_t)(int16_t)R(0);             /* (the seconds, rounded up) */
    R(0) = dm_mulhw(R(7), R(8));                /* (/ 10) */
    R(5) = dm_srawi(GM_PASS, R(0), 2); R(0) = dm_srawi(GM_PASS, R(0), 2);
    R(3) = R(0) >> 31; R(6) = R(5) >> 31;
    R(4) = R(0) + R(3);
    R(0) = dm_mulhw(R(7), R(4));
    R(5) += R(6);
    R(0) = dm_srawi(GM_PASS, R(0), 2);
    R(3) = R(0) >> 31; R(0) += R(3);
    R(3) = (uint32_t)((int32_t)R(5) * 10); R(0) = (uint32_t)((int32_t)R(0) * 10);
    NV_R(30, R(8) - R(3));                      /* (the ones) */
    NV_R(29, R(4) - R(0));                      /* (the tens) */
    BL(0x8005C8C0u, hle_getEntryNum__9daPyMng_cFv);
    R(0) = cntlzw(R(3) - 1) >> 5; CR0(ctx, R(0));
    if (R(0)) {                                 /* (one player) */
        R(0) = gm_u8(R(31) + DM_FW_SINGLE);
        if (CMPS(R(0), 0) == 0) return;
        R(0) = R(30) & 0xFF; CR0(ctx, R(0));
        gm_set_u8(R(31) + DM_FW_NUM, (uint8_t)R(30));
        R(0) = 1; gm_set_u8(R(31) + DM_FW_ON, 1);
        if (CR_BIT(ctx, 2)) gm_set_u8(R(31) + DM_FW_NUM, (uint8_t)R(0));
        return;
    }
    if (CMPS(R(30), 0) == 0) return;
    if (CMPS(R(30), R(29)) != 0) return;
    R(0) = 1; gm_set_u8(R(31) + DM_FW_ON, 1); gm_set_u8(R(31) + DM_FW_NUM, (uint8_t)R(30));
}

/* ================================================================== the control demos */
/* demoControlAllPlayers: every player under demo control (fn_80051E70); 1 if all took it */
static uint32_t dm_demoControlAllPlayers(GM_CTX) {
    I2_FN(0x8005C930u);
    R(0) = gm_u32(PY_NUM);
    if (CMPS(R(0), 0) == 0) { R(3) = 0; return R(3); }
    NV_R(30, 1); NV_R(29, 0); NV_R(31, 1);
    for (;;) {
        if (dm_in_play(GM_PASS, R(29), R(31))) {
            gptr p = dm_player(GM_PASS, 0x8005C984u, R(29));
            if (p) { BL(0x8005C990u, hle_fn_80051E70); if (CMPS(R(3), 0) == 0) NV_R(30, 0); }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = (uint32_t)-(int32_t)R(30); R(0) |= R(30); R(3) = R(0) >> 31; return R(3);
}
/* (by use: isControlDone) every player has flag 114 */
static uint32_t dm_isControlDone(GM_CTX) {
    I2_FN(0x8005C9D0u);
    NV_R(31, 1); NV_R(30, 0);
    for (;;) {
        if (dm_in_play(GM_PASS, R(30), R(31))) {
            gptr p = dm_player(GM_PASS, 0x8005CA08u, R(30));
            if (p && dm_testFlag(GM_PASS, 0x8005CA18u, p, FL_CONTROL_DONE) == 0) { R(3) = 0; return R(3); }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 1; return R(3);
}
static void dm_disableDemoControl(GM_CTX, uint32_t on) {
    I2_FN(0x8005CA50u);
    NV_R(31, 1); NV_R(30, 0); NV_R(29, on);
    for (;;) {
        if (dm_in_play(GM_PASS, R(30), R(31))) {
            gptr p = dm_player(GM_PASS, 0x8005CA90u, R(30));
            if (p) { R(4) = R(29); BL(0x8005CAA0u, hle_fn_80051EF0); }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}
/* getControlDemoPlayerNum / (by use: stopNonDemoPlayers): the players in a control demo (status
   4); those that aren't get flag 95 */
static uint32_t dm_getControlDemoPlayerNum(GM_CTX) {
    I2_FN(0x8005CAD0u);
    NV_R(31, 1); NV_R(30, 0); NV_R(29, 0);
    for (;;) {
        if (dm_in_play(GM_PASS, R(29), R(31))) {
            gptr p = dm_player(GM_PASS, 0x8005CB10u, R(29));
            if (p) { R(4) = STATUS_DEMO; BL(0x8005CB20u, hle_fn_8004DB40); if (CMPS(R(3), 0) != 0) NV_R(30, R(30) + 1); }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30); return R(3);
}
static void dm_stopNonDemoPlayers(GM_CTX) {
    I2_FN(0x8005CB70u);
    NV_R(31, 1); NV_R(29, 0);
    for (;;) {
        if (dm_in_play(GM_PASS, R(29), R(31))) {
            gptr p = dm_player(GM_PASS, 0x8005CBACu, R(29));
            NV_R(30, p);
            if (p) {
                R(4) = STATUS_DEMO; BL(0x8005CBC0u, hle_fn_8004DB40);
                if (CMPS(R(3), 0) == 0) dm_setFlag(GM_PASS, 0x8005CBD4u, R(30), FL_DEMO_LAND_STOP);
            }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
}
/* (by use: controlAllLanded) every landed player (fn_80052470) not in a control demo is put in
   one; 1 if every player had landed */
static uint32_t dm_controlAllLanded(GM_CTX) {
    I2_FN(0x8005CC00u);
    R(0) = gm_u32(PY_NUM);
    if (CMPS(R(0), 0) == 0) { R(3) = 0; return R(3); }
    NV_R(30, 1); NV_R(28, 0); NV_R(31, 1);
    for (;;) {
        if (dm_in_play(GM_PASS, R(28), R(31))) {
            gptr p = dm_player(GM_PASS, 0x8005CC58u, R(28));
            NV_R(29, p);
            if (p) {
                BL(0x8005CC68u, hle_fn_80052470);
                if (CMPS(R(3), 0) == 0) NV_R(30, 0);
                else {
                    R(3) = R(29); R(4) = STATUS_DEMO; BL(0x8005CC7Cu, hle_fn_8004DB40);
                    if (CMPS(R(3), 0) == 0) { R(3) = R(29); BL(0x8005CC8Cu, hle_fn_80051E70); NV_R(30, 0); }
                }
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = (uint32_t)-(int32_t)R(30); R(0) |= R(30); R(3) = R(0) >> 31; return R(3);
}
static uint32_t dm_isAllLanded(GM_CTX, gptr self);
/* (by use: setControlDemo(kind)) 0, 2: modes 4 / 5 on; 1, 3, 4: their next step, if at the one
   before; 1 if done */
static uint32_t dm_setControlDemo(GM_CTX, gptr self, uint32_t kind) {
    I2_FN(0x8005CCD0u);
    int c0 = CMPS(kind, 0) == 0;
    NV_R(31, self);
    if (c0) { R(4) = MODE_CONTROL; R(5) = 0; ctx->lr = 0x8005CD1Cu; dm_setDemoMode(GM_PASS, self, R(4), R(5)); R(3) = 1; return R(3); }
    if (CMPS(kind, 1) == 0) {
        R(4) = MODE_CONTROL; R(5) = 0; ctx->lr = 0x8005CD30u; dm_isDemoState(GM_PASS, self, R(4), R(5));
        if (CMPS(R(3), 0) == 0) { R(3) = 0; return R(3); }
        R(0) = 1; gm_set_u32(R(31) + DM_STATE, 1); R(3) = 1; return R(3);
    }
    if (CMPS(kind, 2) == 0) { R(4) = MODE_CONTROL_EX; R(5) = 0; ctx->lr = 0x8005CD54u; dm_setDemoMode(GM_PASS, self, R(4), R(5)); R(3) = 1; return R(3); }
    if (CMPS(kind, 3) == 0) {
        ctx->lr = 0x8005CD60u; dm_isAllLanded(GM_PASS, self);
        if (CMPS(R(3), 0) == 0) { R(3) = 0; return R(3); }
        R(3) = R(31); R(4) = MODE_CONTROL_EX; R(5) = 2; ctx->lr = 0x8005CD78u; dm_isDemoState(GM_PASS, R(3), R(4), R(5));
        if (CMPS(R(3), 0) == 0) { R(3) = 0; return R(3); }
        R(0) = 3; gm_set_u32(R(31) + DM_STATE, 3); R(3) = 1; return R(3);
    }
    if (CMPS(kind, 4) == 0) {
        R(4) = MODE_CONTROL_EX; R(5) = 4; ctx->lr = 0x8005CD9Cu; dm_isDemoState(GM_PASS, self, R(4), R(5));
        if (CMPS(R(3), 0) == 0) { R(3) = 0; return R(3); }
        R(0) = 5; gm_set_u32(R(31) + DM_STATE, 5); R(3) = 1; return R(3);
    }
    R(3) = 0; return R(3);
}
/* (by use: isAllLanded) */
static uint32_t dm_isAllLanded(GM_CTX, gptr self) {
    I2_FN(0x8005CDD0u);
    (void)self;
    NV_R(31, 1); NV_R(30, 0);
    for (;;) {
        if (dm_in_play(GM_PASS, R(30), R(31))) {
            gptr p = dm_player(GM_PASS, 0x8005CE08u, R(30));
            if (p) { BL(0x8005CE14u, hle_fn_80052470); if (CMPS(R(3), 0) == 0) { R(3) = 0; return R(3); } }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 1; return R(3);
}
/* (by use: setAnimePlayStandardType(type) for every player) */
static void dm_setAnimeAll(GM_CTX, uint32_t type) {
    I2_FN(0x8005CE50u);
    NV_R(31, 1); NV_R(30, 0); NV_R(29, type);
    for (;;) {
        if (dm_in_play(GM_PASS, R(30), R(31))) {
            gptr p = dm_player(GM_PASS, 0x8005CE90u, R(30));
            if (p) { R(4) = R(29); BL(0x8005CEA0u, setAnimePlayStandardType__10daPlBase_cFi_80052290); }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}
/* (mode 4) the fortress ("toride") demo: the first one landed is followed; once all have, their
   standing animation */
static void dm_control(GM_CTX, gptr self) {
    I2_FN(0x8005CED0u);
    NV_R(29, self);
    R(0) = gm_u32(self + DM_STATE);
    if (CMPS(R(0), 0) == 0) { R(0) = (uint32_t)-1; gm_set_u32(self + DM_TORIDE_PLAYER, R(0)); return; }
    if (CMPS(R(0), 1) != 0) return;
    R(0) = gm_u32(self + DM_TORIDE_PLAYER);
    if (CMPS(R(0), -1) == 0) {
        NV_R(30, 0); NV_R(31, 1);
        for (;;) {
            if (dm_in_play(GM_PASS, R(30), R(31))) {
                gptr p = dm_player(GM_PASS, 0x8005CF40u, R(30));
                if (p) { BL(0x8005CF4Cu, hle_fn_80052470); if (CMPS(R(3), 0) != 0) { gm_set_u32(R(29) + DM_TORIDE_PLAYER, R(30)); break; } }
            }
            NV_R(30, R(30) + 1);
            if (CMPS(R(30), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = R(29); ctx->lr = 0x8005CF70u; dm_isAllLanded(GM_PASS, R(3));
    if (CMPS(R(3), 0) == 0) return;
    R(3) = R(29); R(4) = 1; ctx->lr = 0x8005CF84u; dm_setAnimeAll(GM_PASS, R(4));
    R(0) = 2; gm_set_u32(R(29) + DM_STATE, 2);
}
/* (mode 5) the castle's control demo: the players stop, are taken under control once landed, the
   animations */
static void dm_controlEx(GM_CTX, gptr self) {
    I2_FN(0x8005CFB0u);
    NV_R(31, self);
    R(0) = gm_u32(self + DM_STATE);
    if (CMPS(R(0), 0) == 0) { ctx->lr = 0x8005CFF0u; dm_stopNonDemoPlayers(GM_PASS); R(0) = 1; gm_set_u32(R(31) + DM_STATE, 1); }
    else if (CMPS(R(0), 1) == 0) {
        ctx->lr = 0x8005D000u; dm_controlAllLanded(GM_PASS);
        if (CMPS(R(3), 0) != 0) { BL(0x8005D00Cu, hle_fn_80102220); R(0) = 2; gm_set_u32(R(31) + DM_STATE, 2); }
    }
    else if (CMPS(R(0), 3) == 0) { R(4) = 2; ctx->lr = 0x8005D020u; dm_setAnimeAll(GM_PASS, R(4)); R(0) = 4; gm_set_u32(R(31) + DM_STATE, 4); }
    else if (CMPS(R(0), 5) == 0) { R(4) = 3; ctx->lr = 0x8005D034u; dm_setAnimeAll(GM_PASS, R(4)); R(0) = 6; gm_set_u32(R(31) + DM_STATE, 6); }
}

/* ================================================================== the course-out list and the demo numbers */
static void dm_setCourseOutList(GM_CTX, gptr self, uint32_t plr) {
    R(0) = 4; R(5) = self; R(6) = 0; ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(5) + DM_COURSE_OUT);
        if (CMPS(R(0), -1) == 0) {
            R(0) = R(6) << 2; R(4) = (uint32_t)(int8_t)plr; R(3) = self + R(0); gm_set_u32(R(3) + DM_COURSE_OUT, R(4)); return;
        }
        R(5) += 4; R(6) += 1;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
}
/* checkDemoNo(player): it is the player's turn (or nobody's) */
static uint32_t dm_checkDemoNo(GM_CTX, gptr self, uint32_t plr) {
    R(3) = gm_u32(self + DM_DEMO_NO);
    if (CMPS(R(3), -1) != 0) { R(0) = (uint32_t)(int8_t)plr; if (CMPS(R(3), R(0)) != 0) { R(3) = 0; return R(3); } }
    R(3) = 1; return R(3);
}
static void dm_turnNextDemoNo(GM_CTX, gptr self) {
    R(6) = gm_u32(self + DM_DEMO_NO + 4); R(0) = (uint32_t)-1;
    R(5) = gm_u32(self + DM_DEMO_NO + 8); R(4) = gm_u32(self + DM_DEMO_NO + 12);
    gm_set_u32(self + DM_DEMO_NO, R(6)); gm_set_u32(self + DM_DEMO_NO + 4, R(5));
    gm_set_u32(self + DM_DEMO_NO + 8, R(4)); gm_set_u32(self + DM_DEMO_NO + 12, R(0));
}
/* clearDemoNo(player): the player out of the order, the rest moved up, -1 after them */
static void dm_clearDemoNo(GM_CTX, gptr self, uint32_t plr) {
    R(6) = gm_u32(self + DM_DEMO_NO); R(5) = self; R(0) = (uint32_t)(int8_t)plr; R(7) = 0;
    for (uint32_t k = 0; k < 4; k++) {          /* (unrolled: no polls) */
        if (k) R(6) = gm_u32(self + DM_DEMO_NO + 4 * k);
        if (CMPS(R(6), -1) != 0 && CMPS(R(0), R(6)) != 0) {
            gm_set_u32(R(5) + DM_DEMO_NO, R(6));
            if (k == 0) { R(5) = self + 4; R(7) = 1; }
            else { if (k < 3) R(5) += 4; R(7) += 1; }
        }
    }
    if (CMPS(R(7), 4) >= 0) return;
    { uint32_t a = R(7); R(6) = 4 - a; ctx->xer_ca = 4u >= a; }
    if (CMPS(R(6), 8) > 0) rt_fatal("daPyDemoMng_c::clearDemoNo: an 8-slot fill in a 4-slot list");
    R(4) = R(7) << 2;
    { uint32_t a = R(7); R(0) = 4 - a; ctx->xer_ca = 4u >= a; }
    R(4) = self + R(4); R(3) = (uint32_t)-1; ctx->ctr = R(0);
    if (CMPS(R(7), 4) >= 0) return;
    for (;;) {
        gm_set_u32(R(4) + DM_DEMO_NO, R(3)); R(4) += 4;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
}
/* (by use: setCourseInList) the order into the next course: the ones that left in the course-out
   order first, then the others who take part (not in a bubble) at random places after them;
   daPyMng_c's course-in list from it, the course-out list emptied */
static void dm_setCourseInList(GM_CTX, gptr self) {
    I2_FN(0x8005D280u);
    gptr sp = gm_frame_sp;
    const gptr rest = sp + 8;
    R(5) = gm_u32(self + DM_COURSE_OUT); NV_R(22, self); NV_R(26, 0); NV_R(25, 0);
    int c = CMPS(R(5), -1) != 0;
    R(4) = 1;
    for (uint32_t k = 0; c && k < 4; k++) {     /* (unrolled: no polls) */
        if (k) { R(5) = gm_u32(self + DM_COURSE_OUT + 4 * k); if (CMPS(R(5), -1) == 0) break; }
        gm_set_u32(self + DM_DEMO_NO + 4 * k, R(5));
        if (k == 0) NV_R(26, i2_slw(R(4), R(5)));
        else { R(0) = i2_slw(R(4), R(5)); NV_R(26, R(26) | R(0)); }
        NV_R(25, k + 1);
    }
    R(6) = EMPTY4_C; R(5) = gm_u32(R(6)); NV_R(28, PY_ENTRY); NV_R(27, PY_TYPE);
    R(4) = gm_u32(R(6) + 4); NV_R(30, PY_CREATE_ITEM); R(3) = gm_u32(R(6) + 8); R(0) = gm_u32(R(6) + 12);
    gm_set_u32(rest, R(5)); NV_R(21, rest); NV_R(24, 0);
    gm_set_u32(rest + 4, R(4)); NV_R(23, 0); NV_R(31, 0x80000000u); NV_R(29, 1);
    gm_set_u32(rest + 8, R(3)); gm_set_u32(rest + 12, R(0));
    for (;;) {
        R(0) = i2_slw(R(29), R(23)); R(0) &= R(26); CR0(ctx, R(0));
        int take = 0;
        if (!R(0)) {
            R(0) = gm_u32(R(28));
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u32(R(27)) << 2; R(0) = gm_u32(R(30) + R(0)) & CREATE_BUBBLE; CR0(ctx, R(0));
                take = R(0) == 0;
            }
        }
        if (take) {
            NV_R(24, R(24) + 1); R(3) = R(24); BL(0x8005D398u, rndInt__8dGameComFUl_800B2EE0);   /* (0 .. how many so far - 1) */
            dm_insert_move(GM_PASS, "daPyDemoMng_c::setCourseInList", rest, 3, 4, 9, 5, 5, 6);
            R(0) = R(3) << 2; gm_set_u32(R(21) + R(0), R(23));
        }
        NV_R(23, R(23) + 1); NV_R(27, R(27) + 4);
        int more = CMPS(R(23), 4) < 0;
        NV_R(28, R(28) + 4);
        if (!more) break;
        GM_LOOP();
    }
    /* the others after the ones that left */
    int fill = CMPS(R(25), 4) < 0;
    R(5) = R(25);
    if (fill) {
        { uint32_t a = R(25); R(6) = 4 - a; ctx->xer_ca = 4u >= a; }
        if (CMPS(R(6), 8) > 0) rt_fatal("daPyDemoMng_c::setCourseInList: an 8-slot copy in a 4-slot list");
        R(3) = R(5) << 2;
        { uint32_t a = R(5); R(0) = 4 - a; ctx->xer_ca = 4u >= a; }
        R(4) = R(22) + R(3); R(3) = rest; ctx->ctr = R(0);
        if (CMPS(R(5), 4) < 0) {
            for (;;) {
                R(0) = R(5) - R(25); R(5) += 1; R(0) <<= 2; R(0) = gm_u32(R(3) + R(0));
                gm_set_u32(R(4) + DM_DEMO_NO, R(0)); R(4) += 4;
                if (--ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    R(3) = 0x80350000u; R(0) = gm_u32(R(22) + DM_DEMO_NO); gm_set_u32(PY_COURSE_IN_LIST, R(0));
    R(4) = PY_COURSE_IN_LIST; R(0) = (uint32_t)-1; R(11) = sp + 80;
    for (uint32_t k = 1; k < 4; k++) { R(3) = gm_u32(R(22) + DM_DEMO_NO + 4 * k); gm_set_u32(R(4) + 4 * k, R(3)); }
    for (uint32_t k = 0; k < 4; k++) gm_set_u32(R(22) + DM_COURSE_OUT + 4 * k, R(0));
}
/* (by use: setFlag96All(player)) flag 96 for everyone, and fn_800533E0 for that player */
static void dm_flag96(GM_CTX, uint32_t plr) {
    I2_FN(0x8005D6B0u);
    NV_R(31, 1); NV_R(29, 0); NV_R(28, plr);
    for (;;) {
        if (dm_in_play(GM_PASS, R(29), R(31))) {
            gptr p = dm_player(GM_PASS, 0x8005D6F4u, R(29));
            NV_R(30, p);
            if (p) {
                dm_setFlag(GM_PASS, 0x8005D708u, p, FL_96);
                if (CMPS(R(28), R(29)) == 0) { R(3) = R(30); BL(0x8005D718u, hle_fn_800533E0); }
            }
        }
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
}

/* ================================================================== this file's static object */
static void dm_sinit(GM_CTX) {
    I2_FN(0x8005D750u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80310000u;
    ctx->f[2].d = ctx->ps1[2] = ldfs(base, F_OBJ_POS);
    R(6) = FW_OBJ;
    ctx->f[1].d = ctx->ps1[1] = ldfs(base, F_OBJ_POS + 4);
    R(4) = 0x80060000u;
    ctx->f[0].d = ctx->ps1[0] = ldfs(base, F_OBJ_POS + 8);
    R(5) = 0x80350000u; R(0) = gm_u32(OBJ_INIT_12); R(4) = 0x8005D7C0u;
    gm_set_u32(R(6) + 12, R(0)); R(5) = OBJ_REG; R(3) = 0;
    stfs(base, sp + 8, ctx->f[2].d); stfs(base, sp + 12, ctx->f[1].d); stfs(base, sp + 16, ctx->f[0].d);
    stfs(base, R(6) + 24, ctx->f[2].d); stfs(base, R(6) + 28, ctx->f[1].d); stfs(base, R(6) + 32, ctx->f[0].d);
    BL(0x8005D7A8u, __register_global_object_802DC780);
    R(0) = gm_u32(OBJ_INIT_G); gm_set_u32(OBJ_G, R(0));
}
static void dm_sdtor(GM_CTX) {
    R(3) = FW_OBJ; R(4) = OBJ_DTOR_ELEM; R(5) = 36; R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);          /* (a tail call) */
}

/* ================================================================== hle entry points
   Verified memory: the manager. The ones that act on the players, the music, the effects, the
   scenes can't run twice (nothing to compare or put back: their second run sees the first one's
   changes, and the sound calls' poll counts differ) - the strict A/B covers them. */
#define A(i) GM_ARG(i)
#define DM_SIZE 152
#define DM_MEM  A(0), DM_SIZE, PY_COURSE_IN_LIST, 16
static void dm_selftest(GM_CTX);
GM_HLE_VOID(fn_8005B3A0, DM_MEM, DM_P, 4)                       { dm_ctor(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005B3E0, 0, 0)                                  { dm_dtor(GM_PASS, A(0), (int32_t)A(1)); }
GM_HLE_VOID(fn_8005B430, DM_MEM)                                { dm_selftest(GM_PASS); dm_initStage(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005B470, DM_MEM)                                { dm_clearGoalList(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005B4A0, DM_MEM)                                { dm_init(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005B550, 0, 0)                                  { dm_execute(GM_PASS, A(0)); }
GM_HLE_VOID(setDemoMode__13daPyDemoMng_cFQ213daPyDemoMng_c6Mode_ei, DM_MEM) { dm_setDemoMode(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_VOID(releaseDemoMode__13daPyDemoMng_cFi, 0, 0)           { dm_releaseDemoMode(GM_PASS, A(0), A(1)); }
GM_HLE_INT (fn_8005B610, DM_MEM)                                { dm_isDemoMode(GM_PASS, A(0), A(1)); }
GM_HLE_INT (fn_8005B630, DM_MEM)                                { dm_isDemoState(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_VOID(fn_8005B690, DM_MEM)                                { dm_startNotGoalTimer(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005B6A0, 0, 0)                                  { dm_notGoalTimer(GM_PASS, A(0)); }
GM_HLE_INT (setGoalDemoList__13daPyDemoMng_cFi, DM_MEM)         { dm_setGoalDemoList(GM_PASS, A(0), A(1)); }
GM_HLE_INT (fn_8005B7D0, DM_MEM)                                { dm_isAllGoal(GM_PASS, A(0)); }
GM_HLE_VOID(stopBgmGoalDemo__13daPyDemoMng_cFv, 0, 0)           { dm_stopBgmGoalDemo(GM_PASS, A(0)); }
GM_HLE_INT (getPoleBelowPlayer__13daPyDemoMng_cFi, DM_MEM)      { dm_getPoleBelowPlayer(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_8005B8A0, 0, 0)                                  { dm_goalStart(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005BCF0, 0, 0)                                  { dm_goalJump(GM_PASS, A(0), 0x8005BCF0u, FL_GOAL_JUMP, 1); }
GM_HLE_VOID(fn_8005BD60, DM_MEM)                                  { dm_goalLanded(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005BE30, 0, 0)                                  { dm_goalWalk(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005BF10, DM_MEM)                                  { dm_goalWalked(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005BFD0, DM_MEM)                                  { dm_goalWait(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005C090, 0, 0)                                  { dm_goal(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005C130, 0, 0)                                  { dm_goalJump(GM_PASS, A(0), 0x8005C130u, FL_GOAL_DANCE, 0); }
GM_HLE_VOID(fn_8005C1A0, 0, 0)                                  { dm_goalClear(GM_PASS, A(0)); }
GM_HLE_INT (fn_8005C210, DM_MEM)                                  { dm_isGoalReady(GM_PASS); }
GM_HLE_VOID(fn_8005C2B0, 0, 0)                                  { dm_shootFirework(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005C410, 0, 0)                                  { dm_courseClear(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005C6D0, DM_MEM)                                  { dm_center(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005C830, DM_MEM)                                  { dm_fireworksSetup(GM_PASS, A(0)); }
GM_HLE_INT (demoControlAllPlayers__7WLClassFv, 0, 0)            { dm_demoControlAllPlayers(GM_PASS); }
GM_HLE_INT (fn_8005C9D0, DM_MEM)                                  { dm_isControlDone(GM_PASS); }
GM_HLE_VOID(disableDemoControl__7WLClassFb, 0, 0)               { dm_disableDemoControl(GM_PASS, A(1)); }
GM_HLE_INT (getControlDemoPlayerNum__13daPyDemoMng_cCFv, DM_MEM)  { dm_getControlDemoPlayerNum(GM_PASS); }
GM_HLE_VOID(setBossDownPlayerNo__13daPyDemoMng_cFi, DM_MEM)     { gm_set_u32(A(0) + DM_BOSS_DOWN, A(1)); gm_set_u32(A(0) + DM_128, A(1)); }
GM_HLE_VOID(fn_8005CB70, 0, 0)                                  { dm_stopNonDemoPlayers(GM_PASS); }
GM_HLE_INT (fn_8005CC00, 0, 0)                                  { dm_controlAllLanded(GM_PASS); }
GM_HLE_INT (fn_8005CCD0, 0, 0)                                  { dm_setControlDemo(GM_PASS, A(0), A(1)); }
GM_HLE_INT (fn_8005CDD0, DM_MEM)                                  { dm_isAllLanded(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005CE50, 0, 0)                                  { dm_setAnimeAll(GM_PASS, A(1)); }
GM_HLE_VOID(fn_8005CED0, 0, 0)                                  { dm_control(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005CFB0, 0, 0)                                  { dm_controlEx(GM_PASS, A(0)); }
GM_HLE_VOID(setCourseOutList__13daPyDemoMng_cFSc, DM_MEM)       { dm_setCourseOutList(GM_PASS, A(0), A(1)); }
GM_HLE_INT (checkDemoNo__13daPyDemoMng_cFSc, DM_MEM)            { dm_checkDemoNo(GM_PASS, A(0), A(1)); }
GM_HLE_INT (getNextDemoNo__13daPyDemoMng_cFv, DM_MEM)           { R(3) = gm_u32(A(0) + DM_DEMO_NO + 4); }
GM_HLE_VOID(turnNextDemoNo__13daPyDemoMng_cFv, DM_MEM)          { dm_turnNextDemoNo(GM_PASS, A(0)); }
GM_HLE_VOID(clearDemoNo__13daPyDemoMng_cFSc, DM_MEM)            { dm_clearDemoNo(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_8005D280, 0, 0)                                  { dm_setCourseInList(GM_PASS, A(0)); }
GM_HLE_VOID(fn_8005D6B0, 0, 0)                                  { dm_flag96(GM_PASS, A(1)); }
GM_HLE_VOID(fn_8005D750, 0, 0)                                  { dm_sinit(GM_PASS); }
GM_HLE_VOID(fn_8005D7C0, 0, 0)                                  { dm_sdtor(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=demo)
   The functions that only touch the manager, on a scratch manager with lists of players -1..3. */
#define DM_SCRATCH 0x80380000u      /* (any guest memory: saved and restored around the self-test) */
static const gm_test_t dm_tests[] = {
    GM_TEST(fn_8005B470, 0, ""), GM_TEST(fn_8005B4A0, 0, ""),
    GM_TEST(setDemoMode__13daPyDemoMng_cFQ213daPyDemoMng_c6Mode_ei, 0, "dd"),
    GM_TEST(fn_8005B610, GMV_RET, "d"), GM_TEST(fn_8005B630, GMV_RET, "dd"), GM_TEST(fn_8005B690, 0, ""),
    GM_TEST(setGoalDemoList__13daPyDemoMng_cFi, GMV_RET, "l"), GM_TEST(getPoleBelowPlayer__13daPyDemoMng_cFi, GMV_RET, "l"),
    GM_TEST(setBossDownPlayerNo__13daPyDemoMng_cFi, 0, "l"), GM_TEST(setCourseOutList__13daPyDemoMng_cFSc, 0, "l"),
    GM_TEST(checkDemoNo__13daPyDemoMng_cFSc, GMV_RET, "l"), GM_TEST(getNextDemoNo__13daPyDemoMng_cFv, GMV_RET, ""),
    GM_TEST(turnNextDemoNo__13daPyDemoMng_cFv, 0, ""), GM_TEST(clearDemoNo__13daPyDemoMng_cFSc, 0, "l"),
};
static void dm_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < DM_SIZE; a += 4) gm_set_u32(DM_SCRATCH + a, gm_rand());
    for (uint32_t k = 0; k < 4; k++) {          /* (the lists: players or -1) */
        gm_set_u32(DM_SCRATCH + DM_GOAL_LIST + 4 * k, gm_rand() % 5 - 1);
        gm_set_u32(DM_SCRATCH + DM_DEMO_NO + 4 * k, gm_rand() % 5 - 1);
        gm_set_u32(DM_SCRATCH + DM_COURSE_OUT + 4 * k, gm_rand() % 5 - 1);
    }
    gm_set_u32(DM_SCRATCH + DM_GOAL_NUM, gm_rand() % 6 - 1);
    gm_set_u32(DM_SCRATCH + DM_MODE, gm_rand() % 6); gm_set_u32(DM_SCRATCH + DM_STATE, gm_rand() % 7);
}
static uint32_t dm_arg(char k) {
    if (k == 'l') return (uint32_t)((int32_t)(gm_rand() % 6) - 1);   /* (a player, -1 .. 4) */
    if (k == 'd') return gm_rand() % 7;                              /* (a mode / a state) */
    return 0xDEADBEEFu;
}
static void dm_selftest(GM_CTX) {
    if (!gm_selftest_wanted("demo")) return;
    const gptr r[] = { DM_SCRATCH, DM_SIZE };
    const gm_selftest_t t = { "demo", dm_tests, (int)(sizeof dm_tests / sizeof *dm_tests), 300, r, 1, dm_randomize, dm_arg };
    gm_selftest(GM_PASS, &t);
}
