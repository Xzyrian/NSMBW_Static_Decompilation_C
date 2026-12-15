/* gm_game_display.c - dGameDisplay_c, the in-game HUD: the game's own class (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6 - redone on the game's code after the 8-player module, whose
 * own gm_d_gamedisplay.c went with it).
 *
 * The HUD layout (gameScene/gameScene.arc): the lives of the players in play, the coins, the time,
 * the score, the three Star Coins; the boxes turn see-through while a player is behind them; a
 * player out of lives greyed out; the 1-up / 100-coin / Star Coin effects; and its states - the
 * game, the pause, and at the goal the time counted into the score (ProcGoalSettleUp) and the wait
 * after (ProcGoalEnd). Names from NSMBW-Decomp where they exist, otherwise "(by use)". Also here:
 * the file's state-machine template functions and its static init (the four state IDs).
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- dGameDisplay_c (1,444 bytes; a dBase_c) */
#define GD_P                0x8042A328u /* the instance (r13 - 21336) */
#define GD_SIZE             1444
#define GD_VTABLE           0x803276F0u
#define GD_LAYOUT           112         /* m2d::EmbedLayout_c */
#define GD_LAYOUT_VT        120         /*   (its vtable) */
#define GD_LAYOUT_PRIO      124         /*   u8: the draw priority (17) */
#define GD_EFFECT           520         /* mEf::levelEffect_c (an EGG::Effect) */
#define GD_STATE_MGR        912         /* dStateMgr_c (sFStateMgr: four words, then the manager at + 24) */
#define GD_COLORS           816         /* u16 [4] x 3 per player (+ 8 p, + 32 + 8 p, + 64 + 8 p): the
                                           pictures' colours kept while greyed out */
#define GD_LIVES            972         /* s32 [4]: the lives shown */
#define GD_COINS            988         /* s32 */
#define GD_TIME             992         /* s32 */
#define GD_996              996
#define GD_SCORE            1000        /* s32 */
#define GD_STAR_COIN        1004        /* s32 [3]: 3 not collected, 2 collected (this time or before), 0 */
#define GD_1016             1016
#define GD_1020             1020
#define GD_GOAL_TIMER       1024        /* s32: frames counted in the goal states */
#define GD_SETTLE_WAIT      1028        /* s32: frames before the time is counted (30) */
#define GD_END_WAIT         1032        /* s32: frames after (30) */
#define GD_TIME_STEP        1036        /* s32: seconds counted per frame (10) */
#define GD_SCORE_PER_SEC    1040        /* s32: points per second (50) */
#define GD_LAST_PLAYER      1044        /* s32: the last player picture shown (6: none) */
#define GD_BOX_ALPHA        1048        /* s32 [3]: the boxes' alpha (70 .. 255) */
#define GD_1UP_WAIT         1060        /* s32 [4]: frames before a player's next 1-up effect */
#define GD_SCORE_WAIT       1076        /* s32: frames the score waits */
#define GD_PAUSE_REQ        1080        /* s32: 1 - to ProcMainPause */
#define GD_IN_PAUSE         1084        /* s32 */
#define GD_PAUSE_END_REQ    1088        /* s32: 1 - back to ProcMainGame */
#define GD_SETTLING         1092        /* s32: the goal's counting runs */
#define GD_ALT              1096        /* u8: ALT_MODE's boxes shown */
#define GD_REST_COIN_REQ    1097        /* u8: the coin box's animation wanted */
#define GD_REST_COIN_ON     1098        /* u8: started */
#define GD_CREATED          1099        /* u8 */
#define GD_GOAL_REQ         1100        /* u8: to ProcGoalSettleUp */
#define GD_BEHIND           1101        /* u8 [3]: a player behind the box */
#define GD_ANY_BEHIND       1104        /* u8 */
#define GD_GAME_DONE        1105        /* u8: ProcMainGame left */
#define GD_DRAW_OK          1106        /* u8 */
#define GD_GOAL_DISP        1107        /* u8: the goal's numbers shown (the setters wait) */
#define GD_GREY             1108        /* u8 [4] */
#define GD_BOX_RECT         1112        /* f32 [3][4]: top, bottom, left, right (layout coordinates) */
#define GD_ROOT             1168        /* nw4r::lyt::Pane * */
#define GD_PIC              1172        /* nw4r::lyt::Picture * [10] */
#define GD_TEXT             1212        /* nw4r::lyt::TextBox * [11] */
#define GD_TEXT_COINS       1244
#define GD_TEXT_TIME        1248
#define GD_TEXT_SCORE       1252
#define GD_PANE             1256        /* nw4r::lyt::Pane * [20] */
#define GD_POS_SAVED        1336        /* f32 [3] (cleared) */
#define GD_POS_KEPT         1348        /* f32 [8][3]: the boxes' translations as laid out */
/* ---- nw4r::lyt::Pane */
#define PANE_TRANS          44          /* f32 [3] */
#define PANE_SIZE           76          /* f32 w, h */
#define PANE_SCALE          68          /* f32 [2] */
#define PANE_MTX            132         /* the 12 words copied to the stack (+ 132 .. + 176) */
#define PANE_ALPHA          184         /* u8 */
#define PANE_BASE_POS       186         /* u8: the origin (3 x 3) */
#define PANE_FLAGS          187         /* u8: bit 0 visible */
#define PIC_MATERIAL        104         /* (virtual: the material) */
#define MAT_TEV_COLOR       24          /* GXColorS10 (u16 x 4) */
/* ---- states (sFStateID_c<dGameDisplay_c>, made by the static init below) */
#define STATE_IDS           0x80377068u
#define ST_MAIN_GAME        0x80377078u
#define ST_MAIN_PAUSE       0x803770B8u
#define ST_GOAL_SETTLE_UP   0x803770F8u
#define ST_GOAL_END         0x80377138u
#define SMGR_VT_INIT        0x80327770u /* the state manager's vtables */
#define SMGR_VT             0x80327740u
#define SMGR_CHK_VT         0x802FEAF8u
#define SMGR_FACT_VT        0x803277A0u
#define SMGR_EXEC_VT        0x803277B8u
#define LEVEL_EFFECT_VT     0x80329958u
#define VT_CHANGE_STATE     24
/* ---- other classes */
#define PLAY_MODE           0x8042A204u /* s32 (by use: 1 coin battle's score box, 2 / 3 / 4: the
                                           free modes - no root pane / moved boxes) */
#define PLAY_A220           0x8042A220u /* s32 (by use) */
#define PLAY_A21F           0x8042A21Fu /* u8 (by use) */
#define ALT_MODE            0x80429FE2u /* u8 (by use: the staff roll - the coin box, no time) */
#define INFO_FLAGS          0x80429F80u /* dInfo_c::mGameFlag */
#define SAVE_MNG_P          0x8042A040u
#define STAGE_TIMER_P       0x8042A070u /* dStageTimer_c::m_instance: + 4 the time (<< 12) */
#define GOAL_TIME_P         0x80429FB0u /* (by use: + 4 the seconds left at the goal) */
#define CREDIT_COINS        0x80429CC0u /* s32 (by use: counted down with the time in ALT_MODE) */
#define STAGE_D48           0x80429D48u /* (by use: + 3019 u8) */
#define STAGE_C4            0x80429FD8u /* (by use: + 29 set when the coin box's animation starts) */
#define WM_P                0x8042A1C8u /* (by use: + 4620 world, + 4621 level) */
#define KIND_P              0x8042A440u /* (by use: an object whose virtual at 16 returns 1 in a course) */
#define SND_AUDIO_MGR_P     0x8042A488u
#define SE_COUNT            145
#define SE_COUNT_END        146
#define PY_ACT_INFO         0x80429CA8u
#define PY_ENTRY            0x80354E50u /* s32 [4] by player index */
#define SGI                 0x80315B90u /* dInfo_c::m_startGameInfo: + 8 mode, + 12 world, + 13 level */
#define STAR_COIN_STATE     0x803741B0u /* s32 [3] (by use: 4 - collected before, ask the save) */
#define GREY_INIT           0x8042A32Cu /* s8: GREY_COLOR set */
#define GREY_COLOR          0x8042A330u /* u8 [4]: 160, 160, 160, 255 */
#define SCORE_MAX           99999950
/* ---- this file's data */
#define STRINGS             0x80327320u /* + 376 pane, + 608 picture, + 732 text box, + 832 message
                                           names, + 848 the arc, + 872 the layout; + 1328 .. the
                                           state member pointers, + 1472 .. their names */
#define ANIM_NAMES          0x804293B0u /* (r13 - 25296) */
#define GROUP_NAMES         0x804293B4u /* (r13 - 25292) */
#define GROUP_ANIMS         0x8042FC08u /* (r2 - 13432) */
#define MSG_IDS             0x802F5948u
#define PLAYER_TYPES        0x802F5928u /* s32 [4] */
#define PLAYER_PIC          0x802F5938u /* s32 [4] */
#define GREY_PIC            0x802F5978u /* s32 [4] */
#define GREY_TEXT           0x802F5958u /* s32 [4][2] */
#define UNGREY_TEXT         0x802F5988u /* s32 [4][2] */
#define UNGREY_PIC          0x802F59A8u /* s32 [4] */
#define VANISH_ON           0x802F59B8u /* s32 [3] */
#define VANISH_OFF          0x802F59C4u /* s32 [3] */
#define LIVES_TEXT          0x802F59D0u /* s32 [4] */
#define FX_1UP_A            0x8032769Cu /* "Wm_2d_1up01" */
#define FX_1UP_B            0x803276A8u /* "Wm_2d_1up02" */
#define FX_STARCOIN_VANISH  0x803276B4u /* "Wm_2d_starcoinvanish" */
#define FX_STARCOIN_GET     0x803276CCu /* "Wm_2d_starcoinget" */
#define FX_COIN100          0x803276E0u /* "Wm_2d_coin100" */
#define F_ZERO              0x8042DBC0u /* 0.0 */
#define F_16                0x8042DBC4u
#define F_23                0x8042DBC8u
#define F_HALF              0x8042DBCCu
#define F_60                0x8042DBD0u
#define DIGITS_LIVES        0x8042DBB0u /* c_PLAYNUM_DIGIT: 2 */
#define DIGITS_COINS        0x8042DBB4u /* 2 */
#define DIGITS_TIME         0x8042DBB8u /* 3 */
#define DIGITS_SCORE        0x8042DBBCu /* 8 */
#define STATE_ID_VT         0x80327980u /* sFStateID_c<dGameDisplay_c>'s vtable */
/* (the state IDs' destructor for __register_global_object: r31 - 23984 = 0x8015A250, with
   r31 = 0x80160000) */

void hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c(ppc_context *, uint8_t *);

#define LF(n, a)  (ctx->f[n].d = ctx->ps1[n] = ldfs(base, (a)))        /* lfs */
#define FS(n, v)  (ctx->f[n].d = ctx->ps1[n] = frsp(v))                /* fadds / fsubs / fmuls */
#define F(n)      ctx->f[n].d
static uint32_t gd_slw(uint32_t v, uint32_t n) { n &= 63; return n > 31 ? 0 : v << n; }
static uint32_t gd_srawi12(GM_CTX, uint32_t v) { ctx->xer_ca = (int32_t)v < 0 && (v & 0xFFFu) != 0; return (uint32_t)((int32_t)v >> 12); }
static uint32_t gd_mulhw(uint32_t a, uint32_t b) { return (uint32_t)(((int64_t)(int32_t)a * (int32_t)b) >> 32); }
static uint32_t gd_addic(GM_CTX, uint32_t a, uint32_t imm) { uint32_t r = a + imm; ctx->xer_ca = r < a; return r; }
/* a pane's visibility (through r0), the pane in register t */
static void gd_show(GM_CTX, int t) { R(0) = gm_u8(R(t) + PANE_FLAGS); R(0) &= 0xFE; R(0) |= 1; gm_set_u8(R(t) + PANE_FLAGS, (uint8_t)R(0)); }
static void gd_hide(GM_CTX, int t) { R(0) = gm_u8(R(t) + PANE_FLAGS); R(0) &= 0xFE; gm_set_u8(R(t) + PANE_FLAGS, (uint8_t)R(0)); }
/* a call through the object's vtable (at + 0), r12 / CTR; and the same as a tail call */
static void gd_vcall(GM_CTX, uint32_t ra, gptr obj, uint32_t slot) {
    R(12) = gm_u32(obj); R(3) = obj; R(12) = gm_u32(R(12) + slot); ctx->ctr = R(12);
    ctx->lr = ra; ppc_call_indirect(ctx, base, ctx->ctr);
}
static void gd_vjump(GM_CTX, gptr obj, uint32_t slot) {
    R(12) = gm_u32(obj); R(3) = obj; R(12) = gm_u32(R(12) + slot); ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* the pane's matrix words to the stack (+ 24 .. + 68: Point3d's argument area), the pane in R(p),
   + 132 through R(r) */
static void gd_pane_copy(GM_CTX, gptr sp, int p, int r) {
    R(5) = gm_u32(R(p) + 144); gm_set_u32(sp + 36, R(5));
    R(0) = gm_u32(R(p) + 160); gm_set_u32(sp + 52, R(0));
    R(r) = gm_u32(R(p) + 132); R(12) = gm_u32(R(p) + 136); R(11) = gm_u32(R(p) + 140);
    R(10) = gm_u32(R(p) + 148); R(9) = gm_u32(R(p) + 152); R(8) = gm_u32(R(p) + 156);
    R(7) = gm_u32(R(p) + 164); R(6) = gm_u32(R(p) + 168); R(5) = gm_u32(R(p) + 172); R(0) = gm_u32(R(p) + 176);
}
static void gd_pane_store(GM_CTX, gptr sp, int r) {
    gm_set_u32(sp + 24, R(r)); gm_set_u32(sp + 28, R(12)); gm_set_u32(sp + 32, R(11));
    gm_set_u32(sp + 40, R(10)); gm_set_u32(sp + 44, R(9)); gm_set_u32(sp + 48, R(8));
    gm_set_u32(sp + 56, R(7)); gm_set_u32(sp + 60, R(6)); gm_set_u32(sp + 64, R(5)); gm_set_u32(sp + 68, R(0));
}
/* player i in play: r0 = mActPlayerInfo & (one << i), CR0 */
static int gd_in_play(GM_CTX, uint32_t i, uint32_t one) {
    R(0) = i & 0xFF; R(3) = gm_u8(PY_ACT_INFO); R(0) = gd_slw(one, R(0)); R(0) &= R(3); CR0(ctx, R(0));
    return R(0) != 0;
}

/* ================================================================== construction */
static void gd_ctor(GM_CTX, gptr self);
static void gd_classInit(GM_CTX) {
    I2_FN(0x801576E0u);
    R(3) = GD_SIZE; BL(0x801576F4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) { ctx->lr = 0x80157700u; gd_ctor(GM_PASS, R(3)); }
}
static void gd_ctor(GM_CTX, gptr self) {
    I2_FN(0x80157710u);
    NV_R(29, self);
    BL(0x80157730u, __ct__7dBase_cFv_8006C420);
    R(4) = GD_VTABLE; R(3) = R(29) + GD_LAYOUT; gm_set_u32(R(29) + 96, R(4));
    BL(0x80157744u, hle___ct__Q23m2d13EmbedLayout_cFv);
    NV_R(30, R(29) + GD_EFFECT); R(3) = R(30);
    BL(0x80157750u, hle___ct__Q23EGG6EffectFv);
    R(3) = LEVEL_EFFECT_VT; R(10) = SMGR_VT_INIT; NV_R(31, 0); R(9) = SMGR_CHK_VT; R(8) = SMGR_FACT_VT; R(7) = SMGR_EXEC_VT;
    R(6) = 0x80370000u;
    gm_set_u32(R(30), R(3));
    R(5) = R(29) + GD_STATE_MGR + 8; R(4) = R(29) + GD_STATE_MGR + 4; R(3) = R(29) + GD_STATE_MGR + 24;
    gm_set_u32(R(30) + 276, 0); R(6) = ST_MAIN_GAME;
    gm_set_u32(R(30) + 280, 0); gm_set_u8(R(30) + 284, 0); gm_set_u8(R(30) + 285, 0);
    gm_set_u32(R(30) + 288, 0); gm_set_u32(R(30) + 292, 0);
    gm_set_u32(R(29) + GD_STATE_MGR, R(10)); gm_set_u32(R(29) + GD_STATE_MGR + 4, R(9));
    gm_set_u32(R(29) + GD_STATE_MGR + 8, R(8)); gm_set_u32(R(29) + GD_STATE_MGR + 12, R(7));
    gm_set_u32(R(29) + GD_STATE_MGR + 16, R(29)); gm_set_u32(R(29) + GD_STATE_MGR + 20, 0);
    BL(0x801577C8u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = SMGR_VT; R(0) = 1;
    gm_set_u32(R(29) + GD_STATE_MGR, R(3)); R(3) = R(29);
    gm_set_u8(R(29) + GD_CREATED, 0); gm_set_u8(R(29) + GD_DRAW_OK, 1);
    gm_set_u32(GD_P, R(29));
}
/* the deleting destructors: (by use) the state-ID checker's and the factory's (nothing to free) */
static void gd_dtor_plain(GM_CTX, uint32_t fn) {
    I2_FN(fn); /* FNADDR 0x80157810 0x80157850 */
    const uint32_t ra = fn + 0x28;
    int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (!none && CMPS(R(4), 0) > 0) BL(ra, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* the state managers' (sFStateMgr_c): the dStateMgrBase_c at + 24 */
static void gd_dtor_smgr(GM_CTX, uint32_t fn) {
    I2_FN(fn); /* FNADDR 0x80157890 0x801578F0 */
    const uint32_t o = fn == 0x80157890u ? 0 : 0x64;
    int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(4)); NV_R(30, R(3));
    if (!none) {
        R(3) = gd_addic(GM_PASS, R(3), 0x18); CR0(ctx, R(3));
        if (R(3) != 0) { R(4) = 0; BL(0x801578C4u + o, hle___dt__15dStateMgrBase_cFv); }
        if (CMPS(R(31), 0) > 0) { R(3) = R(30); BL(0x801578D4u + o, __dl__FPv_802B9280); }
    }
    R(3) = R(30);
}
static void gd_dtor(GM_CTX, gptr self, int32_t del) {
    I2_FN(0x80157960u);
    int none = CMPS(self, 0) == 0;
    NV_R(30, (uint32_t)del); NV_R(29, self);
    if (!none) {
        R(3) = gd_addic(GM_PASS, R(3), GD_STATE_MGR); CR0(ctx, R(3));
        R(0) = 0; gm_set_u32(GD_P, 0);
        if (R(3) != 0) {
            R(3) = gd_addic(GM_PASS, R(3), 0x18); CR0(ctx, R(3));
            if (R(3) != 0) { R(4) = 0; BL(0x801579ACu, hle___dt__15dStateMgrBase_cFv); }
        }
        NV_R(31, gd_addic(GM_PASS, R(29), GD_EFFECT)); CR0(ctx, R(31));
        if (R(31) != 0) {
            R(4) = LEVEL_EFFECT_VT; R(3) = R(31); gm_set_u32(R(31), R(4));
            BL(0x801579C8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) { R(3) = R(31); R(4) = 0; BL(0x801579DCu, hle___dt__Q23EGG6EffectFv); }
        }
        R(3) = R(29) + GD_LAYOUT; R(4) = (uint32_t)-1; BL(0x801579E8u, hle___dt__Q23m2d13EmbedLayout_cFv);
        R(3) = R(29); R(4) = 0; BL(0x801579F4u, __dt__7dBase_cFv_8006C490);
        if (CMPS(R(30), 0) > 0) { R(3) = R(29); BL(0x80157A04u, hle__Z17FreeFromGameHeap1Pv); }
    }
    R(3) = R(29);
}

/* ================================================================== the layout */
/* (by use: createLayout) the arc, the layout, its animations and groups, the panes / pictures /
   text boxes, which pictures start shown, the message texts */
static uint32_t gd_createLayout(GM_CTX, gptr self) {
    I2_FN(0x801586F0u);
    R(5) = 0; NV_R(31, STRINGS); NV_R(30, self);
    R(4) = R(31) + 848; R(3) = self + GD_LAYOUT;
    BL(0x80158720u, hle_loadArc__Q23m2d13EmbedLayout_cFPCcb);
    if (CMPS(R(3), 0) == 0) { R(3) = 0; return R(3); }
    R(12) = gm_u32(R(30) + GD_LAYOUT_VT); R(3) = R(30) + GD_LAYOUT; R(4) = R(31) + 872; R(5) = 0;
    R(12) = gm_u32(R(12) + 20); ctx->ctr = R(12); ctx->lr = 0x8015874Cu; ppc_call_indirect(ctx, base, ctx->ctr);   /* (build) */
    R(3) = R(30) + GD_LAYOUT; R(4) = ANIM_NAMES; R(5) = 1; BL(0x8015875Cu, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
    R(3) = R(30) + GD_LAYOUT; R(4) = GROUP_NAMES; R(5) = GROUP_ANIMS; R(6) = 1; BL(0x80158770u, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
    R(3) = R(30) + GD_LAYOUT; BL(0x80158778u, CBGetBytesAvailableForRead_80007220);   /* (the root pane) */
    gm_set_u32(R(30) + GD_ROOT, R(3));
    R(3) = R(30) + GD_LAYOUT; R(4) = R(31) + 376; R(5) = R(30) + GD_PANE; R(6) = 20;
    BL(0x80158790u, hle_getPanes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt4Panei);
    R(3) = R(30) + GD_LAYOUT; R(4) = R(31) + 608; R(5) = R(30) + GD_PIC; R(6) = 10;
    BL(0x801587A4u, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
    R(7) = gm_u32(R(30) + GD_PIC); R(3) = R(30) + GD_LAYOUT; R(4) = R(31) + 732; R(5) = R(30) + GD_TEXT;
    R(0) = gm_u8(R(7) + PANE_FLAGS); R(6) = 11; R(0) &= 0xFE; R(0) |= 1; gm_set_u8(R(7) + PANE_FLAGS, (uint8_t)R(0));
    R(7) = gm_u32(R(30) + GD_PIC + 4); gd_hide(GM_PASS, 7);
    R(7) = gm_u32(R(30) + GD_PIC + 8); gd_hide(GM_PASS, 7);
    R(7) = gm_u32(R(30) + GD_PIC + 8); gd_show(GM_PASS, 7);
    R(7) = gm_u32(R(30) + GD_PIC + 12); gd_hide(GM_PASS, 7);
    R(7) = gm_u32(R(30) + GD_PIC + 16); gd_hide(GM_PASS, 7);
    R(7) = gm_u32(R(30) + GD_PIC + 16); gd_show(GM_PASS, 7);
    R(7) = gm_u32(R(30) + GD_PIC + 20); gd_hide(GM_PASS, 7);
    R(7) = gm_u32(R(30) + GD_PIC + 24); gd_hide(GM_PASS, 7);
    BL(0x80158854u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
    R(5) = 0x802F0000u; R(3) = R(30) + GD_LAYOUT; R(4) = R(31) + 832; R(6) = 1; R(5) = MSG_IDS; R(7) = 4;
    BL(0x80158870u, hle_setLangStrings__Q23m2d13EmbedLayout_cFPPCcPCiii);
    R(3) = 1; return R(3);
}
/* (by use: setPlayerPictures) the four character pictures hidden (their places kept), then the ones
   of the characters in play shown in the order of the places */
static void gd_setPlayerPictures(GM_CTX, gptr self) {
    I2_FN(0x80158580u);
    gptr sp = gm_frame_sp;
    R(4) = gm_u32(self + GD_PIC + 24);
    NV_R(31, 0x802F0000u); NV_R(30, 0x802F0000u); NV_R(26, 0x80350000u);
    LF(1, R(4) + PANE_TRANS); NV_R(27, self); LF(0, R(4) + PANE_TRANS + 4);
    NV_R(31, PLAYER_TYPES); LF(3, R(4) + PANE_TRANS + 8); NV_R(30, PLAYER_PIC);
    R(0) = gm_u8(R(4) + PANE_FLAGS); NV_R(29, sp + 8); stfs(base, sp + 8, F(1));
    NV_R(26, PY_ENTRY); R(0) &= 0xFE; NV_R(28, 0); gm_set_u8(R(4) + PANE_FLAGS, (uint8_t)R(0));
    R(4) = gm_u32(self + GD_PIC + 28); stfs(base, sp + 12, F(0));
    LF(2, R(4) + 44); LF(1, R(4) + 48); LF(0, R(4) + 52);
    R(0) = gm_u8(R(4) + PANE_FLAGS); stfs(base, sp + 16, F(3)); R(0) &= 0xFE; gm_set_u8(R(4) + PANE_FLAGS, (uint8_t)R(0));
    R(4) = gm_u32(self + GD_PIC + 32); stfs(base, sp + 20, F(2));
    LF(5, R(4) + 44); LF(4, R(4) + 48); LF(3, R(4) + 52);
    R(0) = gm_u8(R(4) + PANE_FLAGS); stfs(base, sp + 24, F(1)); R(0) &= 0xFE; gm_set_u8(R(4) + PANE_FLAGS, (uint8_t)R(0));
    R(3) = gm_u32(self + GD_PIC + 36); stfs(base, sp + 28, F(0));
    LF(2, R(3) + 44); LF(1, R(3) + 48); LF(0, R(3) + 52);
    R(0) = gm_u8(R(3) + PANE_FLAGS); stfs(base, sp + 32, F(5)); R(0) &= 0xFE;
    stfs(base, sp + 36, F(4)); stfs(base, sp + 40, F(3)); stfs(base, sp + 44, F(2));
    stfs(base, sp + 48, F(1)); stfs(base, sp + 52, F(0));
    gm_set_u8(R(3) + PANE_FLAGS, (uint8_t)R(0));
    for (;;) {
        R(3) = gm_u32(R(31)); BL(0x80158660u, hle_getPlayerIndex__9daPyMng_cF13PLAYER_TYPE_e);
        R(0) = R(3) << 2; R(0) = gm_u32(R(26) + R(0));
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(30)); R(0) = R(28) + 6; LF(2, R(29)); R(3) <<= 2; LF(1, R(29) + 4);
            R(4) = R(27) + R(3); LF(0, R(29) + 8); R(5) = gm_u32(R(4) + GD_PIC); NV_R(29, R(29) + 12);
            R(3) = gm_u8(R(5) + PANE_FLAGS); R(3) &= 0xFE; R(3) |= 1; gm_set_u8(R(5) + PANE_FLAGS, (uint8_t)R(3));
            R(3) = gm_u32(R(4) + GD_PIC);
            stfs(base, R(3) + 44, F(2)); stfs(base, R(3) + 48, F(1)); stfs(base, R(3) + 52, F(0));
            gm_set_u32(R(27) + GD_LAST_PLAYER, R(0));
        }
        NV_R(28, R(28) + 1); NV_R(30, R(30) + 4);
        int more = CMPS(R(28), 4) < 0;
        NV_R(31, R(31) + 4);
        if (!more) break;
        GM_LOOP();
    }
    R(11) = sp + 80;
}
/* (by use: calcBoxRect(box, pane)) a box's rectangle from its pane's place, size and origin */
static void gd_calcBoxRect(GM_CTX, gptr self, uint32_t box, uint32_t pane) {
    GM_FN(0x801582B0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = pane << 2; R(5) = box << 4; R(4) = 0x55550000u;
    R(5) = self + R(5); NV_R(29, self + R(0)); R(0) = R(4) + 21846;
    R(6) = gm_u32(R(29) + GD_PANE); R(3) = gm_u32(R(6) + 144); gm_set_u32(sp + 28, R(3));
    R(4) = gm_u32(R(6) + 132); NV_R(30, gm_u32(R(6) + 136)); NV_R(31, gm_u32(R(6) + 140));
    R(12) = gm_u32(R(6) + 148); R(11) = gm_u32(R(6) + 152); R(10) = gm_u32(R(6) + 156); R(3) = gm_u32(R(6) + 160);
    R(9) = gm_u32(R(6) + 164); R(8) = gm_u32(R(6) + 168); R(7) = gm_u32(R(6) + 172); R(6) = gm_u32(R(6) + 176);
    LF(1, sp + 28); gm_set_u32(sp + 44, R(3)); stfs(base, R(5) + GD_BOX_RECT + 8, F(1));
    LF(0, sp + 44); stfs(base, R(5) + GD_BOX_RECT + 12, F(1));
    stfs(base, R(5) + GD_BOX_RECT, F(0)); stfs(base, R(5) + GD_BOX_RECT + 4, F(0));
    NV_R(28, gm_u32(R(29) + GD_PANE)); gm_set_u32(sp + 16, R(4)); R(4) = gm_u8(R(28) + PANE_BASE_POS);
    LF(2, R(28) + PANE_SIZE); R(3) = gd_mulhw(R(0), R(4)); LF(0, R(28) + PANE_SIZE + 4);
    gm_set_u32(sp + 20, R(30)); gm_set_u32(sp + 24, R(31)); R(0) = R(3) >> 31; gm_set_u32(sp + 32, R(12));
    R(0) = R(3) + R(0); R(0) = (uint32_t)((int32_t)R(0) * 3); gm_set_u32(sp + 36, R(11)); gm_set_u32(sp + 40, R(10));
    R(0) = R(4) - R(0); R(0) &= 0xFF; CR0(ctx, R(0));
    gm_set_u32(sp + 48, R(9)); gm_set_u32(sp + 52, R(8)); gm_set_u32(sp + 56, R(7)); gm_set_u32(sp + 60, R(6));
    stfs(base, sp + 8, F(2)); stfs(base, sp + 12, F(0));
    /* the origin's column: left, centre, right */
    if (R(0) == 0) { LF(0, R(5) + GD_BOX_RECT + 12); FS(0, F(0) + F(2)); stfs(base, R(5) + GD_BOX_RECT + 12, F(0)); }
    else if (CMPS(R(0), 1) == 0) {
        LF(1, F_HALF); LF(0, R(5) + GD_BOX_RECT + 8); FS(1, F(2) * F(1)); FS(0, F(0) - F(1)); stfs(base, R(5) + GD_BOX_RECT + 8, F(0));
        LF(0, R(5) + GD_BOX_RECT + 12); FS(0, F(0) + F(1)); stfs(base, R(5) + GD_BOX_RECT + 12, F(0));
    } else if (CMPS(R(0), 2) == 0) { LF(0, R(5) + GD_BOX_RECT + 8); FS(0, F(0) - F(2)); stfs(base, R(5) + GD_BOX_RECT + 8, F(0)); }
    /* its row: top, middle, bottom */
    R(4) = gm_u32(R(29) + GD_PANE); R(3) = 0x55550000u; R(3) += 21846; LF(2, sp + 12);
    R(0) = gm_u8(R(4) + PANE_BASE_POS); R(3) = gd_mulhw(R(3), R(0)); R(0) = R(3) >> 31; R(0) = R(3) + R(0);
    R(0) &= 0xFF; CR0(ctx, R(0));
    if (R(0) == 0) { LF(0, R(5) + GD_BOX_RECT + 4); FS(0, F(0) - F(2)); stfs(base, R(5) + GD_BOX_RECT + 4, F(0)); }
    else if (CMPS(R(0), 1) == 0) {
        LF(1, F_HALF); LF(0, R(5) + GD_BOX_RECT); FS(2, F(2) * F(1)); FS(0, F(0) + F(2)); stfs(base, R(5) + GD_BOX_RECT, F(0));
        LF(0, R(5) + GD_BOX_RECT + 4); FS(0, F(0) - F(2)); stfs(base, R(5) + GD_BOX_RECT + 4, F(0));
    } else if (CMPS(R(0), 2) == 0) { LF(0, R(5) + GD_BOX_RECT); FS(0, F(0) + F(2)); stfs(base, R(5) + GD_BOX_RECT, F(0)); }
}
/* (by use: calcBoxRects) the three boxes (panes 6-8); the lives box reaches to the last player's
   picture */
static void gd_calcBoxRects(GM_CTX, gptr self) {
    I2_FN(0x80158480u);
    gptr sp = gm_frame_sp;
    NV_R(31, self);
    for (NV_R(30, 0);;) {
        R(3) = R(31); R(4) = R(30); R(5) = R(30) + 6;
        ctx->lr = 0x801584ACu; gd_calcBoxRect(GM_PASS, R(3), R(4), R(5));
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 3) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(31) + GD_LAST_PLAYER);
    if (CMPS(R(0), 6) == 0) return;
    R(0) <<= 2; LF(1, F_HALF); R(3) = R(31) + R(0); LF(0, F_60);
    NV_R(30, gm_u32(R(3) + GD_PIC)); LF(3, R(30) + PANE_SIZE); R(0) = gm_u32(R(30) + 144); gm_set_u32(sp + 28, R(0));
    FS(2, F(1) * F(3)); R(12) = gm_u32(R(30) + 132); LF(1, sp + 28); R(11) = gm_u32(R(30) + 136);
    FS(1, F(1) + F(2)); R(10) = gm_u32(R(30) + 140); R(9) = gm_u32(R(30) + 148); R(8) = gm_u32(R(30) + 152);
    R(7) = gm_u32(R(30) + 156); FS(1, F(1) + F(0)); R(6) = gm_u32(R(30) + 160); R(5) = gm_u32(R(30) + 164);
    R(4) = gm_u32(R(30) + 168); R(3) = gm_u32(R(30) + 172); R(0) = gm_u32(R(30) + 176); LF(0, R(30) + PANE_SIZE + 4);
    gm_set_u32(sp + 16, R(12)); gm_set_u32(sp + 20, R(11)); gm_set_u32(sp + 24, R(10)); gm_set_u32(sp + 32, R(9));
    gm_set_u32(sp + 36, R(8)); gm_set_u32(sp + 40, R(7)); gm_set_u32(sp + 44, R(6)); gm_set_u32(sp + 48, R(5));
    gm_set_u32(sp + 52, R(4)); gm_set_u32(sp + 56, R(3)); gm_set_u32(sp + 60, R(0));
    stfs(base, sp + 8, F(3)); stfs(base, sp + 12, F(0)); stfs(base, R(31) + GD_BOX_RECT + 12, F(1));
}
/* (by use: setBoxPositions) the free modes (PLAY_MODE 4): the boxes moved from their places */
static void gd_setBoxPositions(GM_CTX, gptr self) {
    I2_FN(0x80158100u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(PLAY_MODE);
    if (CMPS(R(0), 4) != 0) return;
    LF(1, F_ZERO); LF(6, F_16); LF(4, self + 1352); FS(7, F(1) + F(6)); LF(5, self + 1348); LF(3, self + 1356);
    FS(4, F(1) + F(4)); R(4) = gm_u32(self + GD_PANE + 60); FS(6, F(1) - F(6)); FS(5, F(7) + F(5)); LF(2, F_23);
    FS(3, F(1) + F(3)); stfs(base, R(4) + 44, F(5)); FS(0, F(1) - F(2)); FS(5, F(1) + F(2));
    stfs(base, R(4) + 48, F(4)); stfs(base, R(4) + 52, F(3));
    LF(4, self + 1360); LF(3, self + 1364); LF(2, self + 1368); FS(4, F(6) + F(4)); R(4) = gm_u32(self + GD_PANE + 64);
    FS(3, F(1) + F(3)); FS(2, F(1) + F(2));
    stfs(base, R(4) + 44, F(4)); stfs(base, R(4) + 48, F(3)); stfs(base, R(4) + 52, F(2));
    /* the others: x kept, y moved by f0 (- 23) or f5 (+ 23) */
    static const struct { uint16_t kept, pane; uint8_t up; } mv[] = {
        { 1372, GD_PANE + 4, 0 }, { 1384, GD_PANE + 24, 0 }, { 1396, GD_PANE, 1 }, { 1408, GD_PANE + 28, 0 }, { 1420, GD_PANE + 32, 0 },
    };
    for (int k = 0; k < 5; k++) {
        LF(4, self + mv[k].kept); LF(3, self + mv[k].kept + 4); LF(2, self + mv[k].kept + 8);
        FS(4, F(1) + F(4)); R(4) = gm_u32(self + mv[k].pane); FS(3, (mv[k].up ? F(5) : F(0)) + F(3)); FS(2, F(1) + F(2));
        stfs(base, R(4) + 44, F(4)); stfs(base, R(4) + 48, F(3)); stfs(base, R(4) + 52, F(2));
    }
    LF(2, self + 1432); LF(3, self + 1436); FS(4, F(1) + F(2)); LF(2, self + 1440); FS(3, F(0) + F(3));
    R(4) = gm_u32(self + GD_PANE + 56); FS(0, F(1) + F(2)); stfs(base, sp + 8, F(4));
    stfs(base, R(4) + 44, F(4)); stfs(base, R(4) + 48, F(3)); stfs(base, R(4) + 52, F(0));
    R(12) = gm_u32(self + GD_LAYOUT_VT); stfs(base, sp + 12, F(3)); R(12) = gm_u32(R(12) + 16); stfs(base, sp + 16, F(0));
    ctx->ctr = R(12); R(3) = self + GD_LAYOUT; ctx->lr = 0x80158294u; ppc_call_indirect(ctx, base, ctx->ctr);   /* (calc) */
}

/* ================================================================== the setters */
static void gd_1upEffect(GM_CTX, gptr self, uint32_t plr);
static void gd_grey(GM_CTX, gptr self, uint32_t plr);
static void gd_ungrey(GM_CTX, gptr self, uint32_t plr);
/* (by use: setLives(lives[4])) each changed one shown; up: the 1-up effect; 0: greyed out, back
   from 0: in colour */
static void gd_setLives(GM_CTX, gptr self, gptr lives) {
    I2_FN(0x80159880u);
    gptr sp = gm_frame_sp;
    NV_R(26, self); NV_R(29, 0x802F0000u); NV_R(31, lives); NV_R(28, self + GD_LIVES); NV_R(30, self);
    NV_R(29, LIVES_TEXT); NV_R(27, 0);
    for (;;) {
        R(0) = gm_u32(R(31)); R(3) = gm_u32(R(30) + GD_LIVES);
        int c = CMPS(R(3), R(0));
        if (c != 0) {
            if (c < 0) { R(3) = R(26); R(4) = R(27); ctx->lr = 0x801598D0u; gd_1upEffect(GM_PASS, R(3), R(4)); }
            R(0) = gm_u32(R(31));
            if (CMPS(R(0), 0) == 0) { R(3) = R(26); R(4) = R(27); ctx->lr = 0x801598E8u; gd_grey(GM_PASS, R(3), R(4)); }
            else {
                R(0) = gm_u32(R(30) + GD_LIVES);
                if (CMPS(R(0), 0) == 0) { R(3) = R(26); R(4) = R(27); ctx->lr = 0x80159904u; gd_ungrey(GM_PASS, R(3), R(4)); }
            }
            R(0) = gm_u32(R(29)); R(3) = R(28); R(5) = gm_u32(R(31)); R(4) = DIGITS_LIVES; R(0) <<= 2;
            gm_set_u32(R(30) + GD_LIVES, R(5)); R(5) = R(26) + R(0); R(6) = 0; R(5) = gm_u32(R(5) + GD_TEXT);
            BL(0x8015992Cu, LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60);
        }
        NV_R(27, R(27) + 1); NV_R(30, R(30) + 4);
        int more = CMPS(R(27), 4) < 0;
        NV_R(29, R(29) + 4); NV_R(28, R(28) + 4); NV_R(31, R(31) + 4);
        if (!more) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}
/* (by use: setCoin(coins, effect)) shown; back to 0 with effect: the 100-coin effect (in a course) */
static void gd_setCoin(GM_CTX, gptr self, uint32_t coins) {
    I2_FN(0x80159960u);
    gptr sp = gm_frame_sp;
    NV_R(31, self); NV_R(30, coins);
    R(0) = gm_u8(self + GD_GOAL_DISP);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(self + GD_COINS);
    if (CMPS(R(0), coins) == 0) return;
    gm_set_u32(self + GD_COINS, coins);
    R(4) = DIGITS_COINS; R(5) = gm_u32(self + GD_TEXT_COINS); R(6) = 0; R(3) = self + GD_COINS;
    BL(0x801599ACu, LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60);
    if (CMPS(R(30), 0) != 0) return;
    R(0) = gm_u32(R(31) + GD_SETTLING);
    if (CMPS(R(0), 0) != 0) return;
    R(3) = gm_u32(KIND_P); gd_vcall(GM_PASS, 0x801599D4u, R(3), 16);
    R(0) = R(3) - 1; R(0) = cntlzw(R(0)); R(0) >>= 5; CR0(ctx, R(0));
    if (R(0) == 0) return;
    R(3) = SGI; R(3) = gm_u32(SGI + 8); R(0) = R(3) - 2;
    if (CMPU(R(0), 1) <= 0) return;
    NV_R(30, gm_u32(R(31) + GD_PANE + 52)); R(3) = sp + 8; LF(0, F_ZERO); R(4) = 0;
    gd_pane_copy(GM_PASS, sp, 30, 31);
    LF(2, sp + 36); LF(1, sp + 52);
    gd_pane_store(GM_PASS, sp, 31);
    stfs(base, sp + 8, F(2)); stfs(base, sp + 12, F(1)); stfs(base, sp + 16, F(0));
    BL(0x80159A88u, GetPosForLayoutEffect__FP7Point3db_800B37E0);
    R(3) = 0x80320000u; R(5) = sp + 8; R(3) = FX_COIN100; R(4) = 0; R(6) = 0; R(7) = 0;
    BL(0x80159AA4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}
/* (by use: setTime / setScore) */
static void gd_setTime(GM_CTX, gptr self, uint32_t t) {
    R(0) = gm_u32(self + GD_TIME);
    if (CMPS(R(0), t) == 0) return;
    gm_set_u32(self + GD_TIME, t);
    R(4) = DIGITS_TIME; R(5) = gm_u32(self + GD_TEXT_TIME); R(6) = 1; R(3) = self + GD_TIME;
    LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60(ctx, base);
}
static void gd_setScore(GM_CTX, gptr self, uint32_t s) {
    R(0) = gm_u32(self + GD_SCORE);
    if (CMPS(R(0), s) == 0) return;
    R(5) = 0x05F60000u; R(6) = R(5) - 7986;
    if (CMPS(R(0), R(6)) >= 0) return;
    R(5) = gm_u32(self + GD_SCORE_WAIT); R(0) = R(5) + 1; gm_set_u32(self + GD_SCORE_WAIT, R(0));
    if (CMPS(R(0), 2) < 0) return;
    int under = CMPS(s, R(6)) < 0;
    R(0) = 0; gm_set_u32(self + GD_SCORE_WAIT, 0); gm_set_u32(self + GD_SCORE, s);
    if (!under) gm_set_u32(self + GD_SCORE, R(6));
    R(5) = gm_u32(self + GD_TEXT_SCORE); R(4) = DIGITS_SCORE; R(6) = 1; R(3) = self + GD_SCORE;
    LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60(ctx, base);
}
static void gd_starCoinGet(GM_CTX, gptr self, uint32_t i);
/* (by use: setStarCoins) the three Star Coins: collected this time (their effect when it changes),
   collected before (the save), or not */
static void gd_setStarCoins(GM_CTX, gptr self) {
    I2_FN(0x80159AF0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(self + GD_GOAL_DISP); NV_R(23, self);
    if (CMPS(R(0), 0) != 0) { R(11) = sp + 64; return; }
    R(3) = gm_u32(SAVE_MNG_P); R(4) = (uint32_t)-1; BL(0x80159B20u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = gm_u32(WM_P); NV_R(25, R(3)); NV_R(28, gm_u8(R(4) + 4620)); NV_R(29, gm_u8(R(4) + 4621));
    if (CMPU(R(28), 10) >= 0 || CMPU(R(29), 42) >= 0) { R(11) = sp + 64; return; }
    R(3) = 0x80310000u; NV_R(30, SGI); R(3) = gm_u32(R(30) + 8); R(0) = R(3) - 2;
    if (CMPU(R(0), 1) <= 0) { R(11) = sp + 64; return; }
    NV_R(24, 0); NV_R(26, 0x80370000u); NV_R(27, R(23)); NV_R(22, 0); NV_R(21, R(24)); NV_R(26, STAR_COIN_STATE); NV_R(31, 2);
    for (;;) {
        R(3) = R(25); R(4) = R(28); R(5) = R(29); R(6) = R(24);
        BL(0x80159B8Cu, hle_fn_800CE210);   /* (collected before: the save's level's coin) */
        R(0) = R(3) & 0xFF; CR0(ctx, R(0));
        if (R(0) != 0 && (R(0) = gm_u32(R(30) + 8), CMPS(R(0), 0) == 0)) {
            R(4) = R(23) + R(22); R(3) = gm_u32(R(4) + GD_PIC); gd_hide(GM_PASS, 3);
            R(3) = gm_u32(R(4) + GD_PIC + 4); gd_show(GM_PASS, 3);
            R(0) = gm_u32(R(27) + GD_STAR_COIN);
            if (CMPS(R(0), 2) != 0) gm_set_u32(R(27) + GD_STAR_COIN, R(31));
        } else {
            R(0) = gm_u32(R(26));
            if (CMPS(R(0), 4) != 0) {               /* (collected now) */
                R(4) = R(23) + R(22); R(3) = gm_u32(R(4) + GD_PIC); gd_hide(GM_PASS, 3);
                R(3) = gm_u32(R(4) + GD_PIC + 4); gd_show(GM_PASS, 3);
                R(0) = gm_u32(R(27) + GD_STAR_COIN);
                if (CMPS(R(0), 2) != 0) {
                    gm_set_u32(R(27) + GD_STAR_COIN, R(31));
                    R(3) = R(23); R(4) = R(24); ctx->lr = 0x80159C2Cu; gd_starCoinGet(GM_PASS, R(3), R(4));
                }
            } else {
                R(4) = R(23) + R(22); R(3) = gm_u32(R(4) + GD_PIC); gd_show(GM_PASS, 3);
                R(3) = gm_u32(R(4) + GD_PIC + 4); gd_hide(GM_PASS, 3);
                R(0) = gm_u32(R(27) + GD_STAR_COIN);
                if (CMPS(R(0), 0) != 0) gm_set_u32(R(27) + GD_STAR_COIN, R(21));
            }
        }
        NV_R(24, R(24) + 1); NV_R(27, R(27) + 4);
        int more = CMPU(R(24), 3) < 0;
        NV_R(26, R(26) + 4); NV_R(22, R(22) + 8);
        if (!more) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(23) + GD_LAYOUT_VT); R(3) = R(23) + GD_LAYOUT; R(12) = gm_u32(R(12) + 16); ctx->ctr = R(12);
    ctx->lr = 0x80159C94u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(11) = sp + 64;
}
/* (by use) the Star Coin's effect at its picture */
static void gd_starCoinGet(GM_CTX, gptr self, uint32_t i) {
    I2_FN(0x801597A0u);
    gptr sp = gm_frame_sp;
    LF(0, F_ZERO); R(0) = i + 17; R(0) <<= 2; R(4) = 0; R(5) = self + R(0); R(3) = sp + 8;
    NV_R(30, gm_u32(R(5) + GD_PANE));
    gd_pane_copy(GM_PASS, sp, 30, 31);
    LF(2, sp + 36); LF(1, sp + 52);
    gd_pane_store(GM_PASS, sp, 31);
    stfs(base, sp + 8, F(2)); stfs(base, sp + 12, F(1)); stfs(base, sp + 16, F(0));
    BL(0x80159848u, GetPosForLayoutEffect__FP7Point3db_800B37E0);
    R(3) = 0x80320000u; R(5) = sp + 8; R(3) = FX_STARCOIN_GET; R(4) = 0; R(6) = 0; R(7) = 0;
    BL(0x80159864u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}
/* (by use: starCoinVanish - ALT_MODE's goal) the Star Coins' pictures out, with their effect */
static void gd_starCoinVanish(GM_CTX, gptr self) {
    I2_FN(0x80159630u);
    gptr sp = gm_frame_sp;
    NV_R(27, self); NV_R(31, 0x802F0000u); NV_R(30, 0x802F0000u);
    NV_FL(31, ldfs(base, F_ZERO)); NV_R(29, R(27)); NV_R(31, VANISH_ON); NV_R(30, VANISH_OFF); NV_R(28, 0); NV_R(26, 0x80320000u);
    for (;;) {
        R(3) = gm_u32(R(31)); R(0) = gm_u32(R(30)); R(3) <<= 2; R(3) = R(27) + R(3); R(0) <<= 2;
        R(4) = gm_u32(R(3) + GD_PIC); R(3) = R(27) + R(0);
        R(0) = gm_u8(R(4) + PANE_FLAGS); R(0) &= 0xFE; R(0) |= 1; gm_set_u8(R(4) + PANE_FLAGS, (uint8_t)R(0));
        R(3) = gm_u32(R(3) + GD_PIC); R(0) = gm_u8(R(3) + PANE_FLAGS); R(0) &= 1; CR0(ctx, R(0));
        if (R(0) != 0) {
            NV_R(24, gm_u32(R(29) + GD_PANE + 68)); R(3) = sp + 8; R(4) = 0;
            gd_pane_copy(GM_PASS, sp, 24, 25);
            LF(1, sp + 36); LF(0, sp + 52);
            gd_pane_store(GM_PASS, sp, 25);
            stfs(base, sp + 8, F(1)); stfs(base, sp + 12, F(0)); stfs(base, sp + 16, F(31));
            BL(0x80159730u, GetPosForLayoutEffect__FP7Point3db_800B37E0);
            R(3) = R(26) + (FX_STARCOIN_VANISH - 0x80320000u); R(5) = sp + 8; R(4) = 0; R(6) = 0; R(7) = 0;
            BL(0x80159748u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        }
        R(0) = gm_u32(R(30)); NV_R(28, R(28) + 1);
        int more = CMPS(R(28), 3) < 0;
        NV_R(31, R(31) + 4); R(0) <<= 2; NV_R(30, R(30) + 4); R(3) = R(27) + R(0); NV_R(29, R(29) + 4);
        R(3) = gm_u32(R(3) + GD_PIC); gd_hide(GM_PASS, 3);
        if (!more) break;
        GM_LOOP();
    }
    R(11) = sp + 112;
}
/* (by use) a player's 1-up effect at the lives (not in ALT_MODE / the free modes / every 15 frames) */
static void gd_1upEffect(GM_CTX, gptr self, uint32_t plr) {
    I2_FN(0x801590B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, self); NV_R(30, plr);
    R(3) = gm_u32(KIND_P); gd_vcall(GM_PASS, 0x801590E0u, R(3), 16);
    R(0) = R(3) - 1; R(0) = cntlzw(R(0)); R(0) >>= 5; CR0(ctx, R(0));
    if (R(0) == 0) return;
    R(0) = gm_u8(ALT_MODE);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(PLAY_A220);
    if (CMPS(R(0), 0) != 0) return;
    R(3) = 0x80310000u; R(3) = SGI; R(0) = gm_u32(SGI + 8);
    if (CMPS(R(0), 3) == 0) return;
    R(0) = R(30) << 2; R(4) = R(31) + R(0); R(0) = gm_u32(R(4) + GD_1UP_WAIT);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = R(30) + 9; R(3) = 15; gm_set_u32(R(4) + GD_1UP_WAIT, 15);
    R(0) <<= 2; R(3) = R(31) + R(0); LF(0, F_ZERO); NV_R(30, gm_u32(R(3) + GD_PANE)); R(3) = sp + 8; R(4) = 0;
    gd_pane_copy(GM_PASS, sp, 30, 31);
    LF(2, sp + 36); LF(1, sp + 52);
    gd_pane_store(GM_PASS, sp, 31);
    stfs(base, sp + 8, F(2)); stfs(base, sp + 12, F(1)); stfs(base, sp + 16, F(0));
    BL(0x801591D0u, GetPosForLayoutEffect__FP7Point3db_800B37E0);
    R(3) = 0x80320000u; R(5) = sp + 8; R(3) = FX_1UP_A; R(4) = 0; R(6) = 0; R(7) = 0;
    BL(0x801591ECu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    LF(2, sp + 36); R(3) = sp + 8; LF(1, sp + 52); R(4) = 1; LF(0, F_ZERO);
    stfs(base, sp + 8, F(2)); stfs(base, sp + 12, F(1)); stfs(base, sp + 16, F(0));
    BL(0x80159210u, GetPosForLayoutEffect__FP7Point3db_800B37E0);
    R(3) = 0x80320000u; R(5) = sp + 8; R(3) = FX_1UP_B; R(4) = 0; R(6) = 0; R(7) = 0;
    BL(0x8015922Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}
/* (by use: grey / ungrey(player)) a player out of lives: its picture and two text boxes' colours
   kept and set to GREY_COLOR; back */
static void gd_grey(GM_CTX, gptr self, uint32_t plr) {
    I2_FN(0x80159250u);
    gptr sp = gm_frame_sp;
    R(8) = self + plr; NV_R(27, self); R(0) = gm_u8(R(8) + GD_GREY); NV_R(28, plr);
    if (CMPS(R(0), 0) != 0) { R(11) = sp + 112; return; }
    R(0) = (uint32_t)(int8_t)gm_u8(GREY_INIT); CR0(ctx, R(0));
    if (R(0) == 0) {
        R(6) = GREY_COLOR; R(7) = 160; R(5) = 255; R(0) = 1;
        gm_set_u8(GREY_COLOR, 160); gm_set_u8(R(6) + 1, 160); gm_set_u8(R(6) + 2, 160); gm_set_u8(R(6) + 3, 255);
        gm_set_u8(GREY_INIT, 1);
    }
    R(5) = 0x802F0000u; R(6) = 1; R(0) = R(4) << 2; gm_set_u8(R(8) + GD_GREY, 1);
    R(5) = GREY_PIC; R(0) = gm_u32(R(5) + R(0)); R(0) <<= 2; R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + GD_PIC);
    gd_vcall(GM_PASS, 0x801592E0u, R(3), PIC_MATERIAL);
    /* the picture */
    R(0) = gm_u32(R(3) + 24); NV_R(29, R(28) << 3); gm_set_u32(sp + 72, R(0)); NV_R(30, GREY_COLOR);
    R(4) = gm_u32(R(3) + 28); NV_R(31, 0x802F0000u); R(9) = R(27) + R(29);
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 72); gm_set_u32(sp + 76, R(4)); NV_R(31, GREY_TEXT);
    R(4) = gm_u8(GREY_COLOR); NV_R(28, R(28) << 1);
    gm_set_u16(R(9) + GD_COLORS, (uint16_t)R(0));
    R(0) = gm_u8(R(30) + 1); R(5) = (uint32_t)(int16_t)gm_u16(sp + 74); gm_set_u16(sp + 26, (uint16_t)R(0));
    R(7) = gm_u8(R(30) + 2); gm_set_u16(sp + 24, (uint16_t)R(4)); R(6) = gm_u8(R(30) + 3);
    gm_set_u16(R(9) + GD_COLORS + 2, (uint16_t)R(5));
    R(8) = (uint32_t)(int16_t)gm_u16(sp + 76); R(4) = gm_u32(sp + 24); R(0) = gm_u32(R(31) + R(29));
    gm_set_u16(R(9) + GD_COLORS + 4, (uint16_t)R(8));
    R(5) = (uint32_t)(int16_t)gm_u16(sp + 78); R(0) <<= 2; gm_set_u32(sp + 64, R(4)); R(4) = R(27) + R(0);
    gm_set_u16(R(9) + GD_COLORS + 6, (uint16_t)R(5));
    R(5) = (uint32_t)(int16_t)gm_u16(sp + 64); gm_set_u16(sp + 28, (uint16_t)R(7));
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 66); gm_set_u16(R(3) + 24, (uint16_t)R(5)); gm_set_u16(sp + 30, (uint16_t)R(6));
    R(5) = gm_u32(sp + 28); gm_set_u32(sp + 68, R(5)); gm_set_u16(R(3) + 26, (uint16_t)R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 68); gm_set_u16(R(3) + 28, (uint16_t)R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 70); gm_set_u16(R(3) + 30, (uint16_t)R(0));
    /* the first text box */
    R(3) = gm_u32(R(4) + GD_TEXT);
    gd_vcall(GM_PASS, 0x80159398u, R(3), PIC_MATERIAL);
    R(4) = gm_u32(R(3) + 24); R(0) = R(28) + 1; gm_set_u32(sp + 56, R(4)); R(0) <<= 2;
    R(5) = gm_u32(R(3) + 28); R(9) = R(27) + R(29);
    R(4) = (uint32_t)(int16_t)gm_u16(sp + 56); gm_set_u16(R(9) + GD_COLORS + 32, (uint16_t)R(4));
    R(4) = gm_u8(R(30) + 1); gm_set_u32(sp + 60, R(5)); R(5) = gm_u8(GREY_COLOR); gm_set_u16(sp + 16, (uint16_t)R(5));
    R(8) = (uint32_t)(int16_t)gm_u16(sp + 58); gm_set_u16(sp + 18, (uint16_t)R(4)); R(7) = gm_u8(R(30) + 2);
    gm_set_u16(R(9) + GD_COLORS + 34, (uint16_t)R(8));
    R(8) = (uint32_t)(int16_t)gm_u16(sp + 60); R(4) = gm_u32(sp + 16); R(6) = gm_u8(R(30) + 3);
    R(0) = gm_u32(R(31) + R(0)); gm_set_u16(R(9) + GD_COLORS + 36, (uint16_t)R(8));
    R(5) = (uint32_t)(int16_t)gm_u16(sp + 62); R(0) <<= 2; gm_set_u32(sp + 48, R(4)); R(4) = R(27) + R(0);
    gm_set_u16(R(9) + GD_COLORS + 38, (uint16_t)R(5));
    R(5) = (uint32_t)(int16_t)gm_u16(sp + 48); gm_set_u16(sp + 20, (uint16_t)R(7));
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 50); gm_set_u16(R(3) + 24, (uint16_t)R(5)); gm_set_u16(sp + 22, (uint16_t)R(6));
    R(5) = gm_u32(sp + 20); gm_set_u32(sp + 52, R(5)); gm_set_u16(R(3) + 26, (uint16_t)R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 52); gm_set_u16(R(3) + 28, (uint16_t)R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 54); gm_set_u16(R(3) + 30, (uint16_t)R(0));
    /* the second */
    R(3) = gm_u32(R(4) + GD_TEXT);
    gd_vcall(GM_PASS, 0x80159444u, R(3), PIC_MATERIAL);
    R(0) = gm_u32(R(3) + 24); R(8) = R(27) + R(29); gm_set_u32(sp + 40, R(0)); R(4) = gm_u32(R(3) + 28);
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 40); gm_set_u16(R(8) + GD_COLORS + 64, (uint16_t)R(0));
    R(0) = gm_u8(R(30) + 1); gm_set_u32(sp + 44, R(4)); R(4) = gm_u8(GREY_COLOR); gm_set_u16(sp + 8, (uint16_t)R(4));
    R(7) = (uint32_t)(int16_t)gm_u16(sp + 42); gm_set_u16(sp + 10, (uint16_t)R(0)); R(6) = gm_u8(R(30) + 2);
    gm_set_u16(R(8) + GD_COLORS + 66, (uint16_t)R(7));
    R(7) = (uint32_t)(int16_t)gm_u16(sp + 44); R(0) = gm_u32(sp + 8); R(5) = gm_u8(R(30) + 3);
    gm_set_u32(sp + 32, R(0)); R(4) = (uint32_t)(int16_t)gm_u16(sp + 46); gm_set_u16(R(8) + GD_COLORS + 68, (uint16_t)R(7));
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 34); gm_set_u16(R(8) + GD_COLORS + 70, (uint16_t)R(4));
    R(4) = (uint32_t)(int16_t)gm_u16(sp + 32); gm_set_u16(R(3) + 24, (uint16_t)R(4));
    gm_set_u16(sp + 12, (uint16_t)R(6)); gm_set_u16(sp + 14, (uint16_t)R(5));
    R(4) = gm_u32(sp + 12); gm_set_u32(sp + 36, R(4)); gm_set_u16(R(3) + 26, (uint16_t)R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 36); gm_set_u16(R(3) + 28, (uint16_t)R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 38); gm_set_u16(R(3) + 30, (uint16_t)R(0));
    R(11) = sp + 112;
}
static void gd_ungrey(GM_CTX, gptr self, uint32_t plr) {
    I2_FN(0x801594E0u);
    R(7) = self + plr; NV_R(30, self); NV_R(28, plr);
    R(0) = gm_u8(R(7) + GD_GREY);
    if (CMPS(R(0), 0) == 0) return;
    R(5) = 0x802F0000u; R(6) = 0; R(0) = R(4) << 2; gm_set_u8(R(7) + GD_GREY, 0);
    R(5) = UNGREY_PIC; R(0) = gm_u32(R(5) + R(0)); R(0) <<= 2; R(3) = R(3) + R(0); R(3) = gm_u32(R(3) + GD_PIC);
    gd_vcall(GM_PASS, 0x80159548u, R(3), PIC_MATERIAL);
    NV_R(31, R(28) << 3); NV_R(29, 0x802F0000u); R(5) = R(30) + R(31); NV_R(28, R(28) << 1);
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + GD_COLORS); NV_R(29, UNGREY_TEXT); gm_set_u16(R(3) + 24, (uint16_t)R(0));
    R(0) = gm_u32(R(29) + R(31)); R(4) = (uint32_t)(int16_t)gm_u16(R(5) + GD_COLORS + 2); gm_set_u16(R(3) + 26, (uint16_t)R(4));
    R(0) <<= 2; R(4) = R(30) + R(0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + GD_COLORS + 4); gm_set_u16(R(3) + 28, (uint16_t)R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + GD_COLORS + 6); gm_set_u16(R(3) + 30, (uint16_t)R(0));
    R(3) = gm_u32(R(4) + GD_TEXT);
    gd_vcall(GM_PASS, 0x8015959Cu, R(3), PIC_MATERIAL);
    R(5) = R(30) + R(31); R(0) = R(28) + 1; R(4) = (uint32_t)(int16_t)gm_u16(R(5) + GD_COLORS + 32); R(0) <<= 2;
    gm_set_u16(R(3) + 24, (uint16_t)R(4)); R(0) = gm_u32(R(29) + R(0));
    R(4) = (uint32_t)(int16_t)gm_u16(R(5) + GD_COLORS + 34); gm_set_u16(R(3) + 26, (uint16_t)R(4));
    R(0) <<= 2; R(4) = R(30) + R(0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + GD_COLORS + 36); gm_set_u16(R(3) + 28, (uint16_t)R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + GD_COLORS + 38); gm_set_u16(R(3) + 30, (uint16_t)R(0));
    R(3) = gm_u32(R(4) + GD_TEXT);
    gd_vcall(GM_PASS, 0x801595E8u, R(3), PIC_MATERIAL);
    R(4) = R(30) + R(31);
    for (uint32_t k = 0; k < 4; k++) { R(0) = (uint32_t)(int16_t)gm_u16(R(4) + GD_COLORS + 64 + 2 * k); gm_set_u16(R(3) + 24 + 2 * k, (uint16_t)R(0)); }
}

/* ================================================================== execute / draw */
/* (by use: restCoinAnime) the coin box's animation, once asked */
static void gd_restCoinAnime(GM_CTX, gptr self) {
    I2_FN(0x80158890u);
    R(0) = gm_u8(self + GD_REST_COIN_ON);
    if (CMPS(R(0), 0) != 0) { R(0) = 0; gm_set_u8(self + GD_REST_COIN_REQ, 0); }
    R(0) = gm_u8(self + GD_REST_COIN_REQ);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0; NV_R(31, 1); gm_set_u8(self + GD_REST_COIN_REQ, 0); R(4) = 0; R(5) = 0;
    gm_set_u8(self + GD_REST_COIN_ON, 1); R(3) = self + GD_LAYOUT;
    BL(0x801588E0u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = gm_u32(STAGE_D48); R(0) = gm_u8(R(3) + 3019);
    if (CMPS(R(0), 0) != 0) { R(3) = gm_u32(STAGE_C4); gm_set_u8(R(3) + 29, (uint8_t)R(31)); }
}
/* (by use: checkBehind) a player behind a box (in layout coordinates): the box marked */
static void gd_checkBehind(GM_CTX, gptr self) {
    I2_FN(0x80158910u);
    gptr sp = gm_frame_sp;
    NV_R(29, self);
    R(4) = gm_u32(self + GD_ROOT); R(0) = gm_u8(R(4) + PANE_FLAGS) & 1; CR0(ctx, R(0));
    if (R(0) == 0) return;
    NV_R(30, 0); NV_R(31, 1);
    for (;;) {
        if (gd_in_play(GM_PASS, R(30), R(31))) {
            R(3) = R(30); BL(0x80158960u, hle_getPlayer__9daPyMng_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(4) = R(3); R(3) = sp + 8; BL(0x80158974u, hle_Actor_GetVec3WithValuesAdded);
                R(3) = sp + 8; BL(0x8015897Cu, getGlbPosToLyt__8dGameComFR7mVec3_c_800B33D0);
                for (uint32_t k = 0; k < 3; k++) {
                    const gptr r = R(29) + GD_BOX_RECT + 16 * k;
                    R(0) = gm_u8(R(29) + GD_BEHIND + k);
                    if (CMPS(R(0), 0) != 0) continue;
                    LF(0, r + 8); LF(1, sp + 8); cr_fcmp(ctx, 0, F(0), F(1));
                    if (!CR_BIT(ctx, 0)) continue;
                    LF(0, r + 12); cr_fcmp(ctx, 0, F(0), F(1));
                    if (!CR_BIT(ctx, 1)) continue;
                    LF(0, r); LF(1, sp + 12); cr_fcmp(ctx, 0, F(0), F(1));
                    if (!CR_BIT(ctx, 1)) continue;
                    LF(0, r + 4); cr_fcmp(ctx, 0, F(0), F(1));
                    if (!CR_BIT(ctx, 0)) continue;
                    gm_set_u8(R(29) + GD_BEHIND + k, (uint8_t)R(31)); gm_set_u8(R(29) + GD_ANY_BEHIND, (uint8_t)R(31));
                }
            }
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}
/* (by use: calcAlpha) the boxes fade to 70 while marked, back to 255; the marks cleared */
static void gd_calcAlpha(GM_CTX, gptr self) {
    R(4) = gm_u32(self + GD_ROOT); R(0) = gm_u8(R(4) + PANE_FLAGS) & 1; CR0(ctx, R(0));
    if (R(0) == 0) return;
    for (uint32_t k = 0; k < 3; k++) {
        R(0) = gm_u8(self + GD_BEHIND + k);
        if (k == 0) R(5) = 0;
        R(4) = gm_u32(self + GD_PANE + 24 + 4 * k);
        int behind = CMPS(R(0), 0) != 0;
        R(0) = gm_u8(R(4) + PANE_ALPHA);
        int count = behind ? !(CMPS(R(0), 70) > 0) : !(CMPS(R(0), 255) < 0);
        if (count) R(5) = k == 0 ? 1 : R(5) + 1;
    }
    if (CMPS(R(5), 3) < 0) { R(0) = 1; gm_set_u8(self + GD_ANY_BEHIND, 1); }
    else { R(0) = 0; gm_set_u8(self + GD_ANY_BEHIND, 0); }
    R(4) = gm_u8(self + GD_BEHIND); R(7) = 70; R(6) = 255; R(0) = 0;
    int b = CMPS(R(4), 0) != 0;
    R(8) = 12;
    if (b) R(8) = (uint32_t)-(int32_t)R(8);
    for (uint32_t k = 0; k < 3; k++) {
        const gptr a = self + GD_BOX_ALPHA + 4 * k;
        R(4) = gm_u32(a); R(4) += R(8); gm_set_u32(a, R(4));
        if (!(CMPS(R(4), 70) > 0)) gm_set_u32(a, R(7));
        R(4) = gm_u32(a);
        if (!(CMPS(R(4), 255) < 0)) gm_set_u32(a, R(6));
        R(4) = gm_u32(self + GD_PANE + 24 + 4 * k);
        if (k < 2) R(8) = 12;
        R(5) = gm_u32(a); gm_set_u8(R(4) + PANE_ALPHA, (uint8_t)R(5)); gm_set_u8(self + GD_BEHIND + k, (uint8_t)R(0));
        if (k < 2) {
            R(4) = gm_u8(self + GD_BEHIND + k + 1);
            if (CMPS(R(4), 0) != 0) R(8) = (uint32_t)-(int32_t)R(8);
        }
    }
}
/* (by use: create) the layout, the numbers, which boxes are shown (the modes, the course), the
   Star Coins collected before, the boxes' places kept */
static uint32_t gd_create(GM_CTX, gptr self) {
    I2_FN(0x80157A30u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(self + GD_CREATED); NV_R(24, self);
    if (CMPS(R(0), 0) != 0) { R(3) = 1; R(11) = sp + 64; return R(3); }
    ctx->lr = 0x80157A60u; gd_createLayout(GM_PASS, self);
    if (CMPS(R(3), 0) == 0) { R(3) = 0; R(11) = sp + 64; return R(3); }
    NV_R(22, 0); NV_R(23, (uint32_t)-1); R(5) = 1; R(3) = 17; R(0) = 2;
    gm_set_u8(R(24) + GD_LAYOUT_PRIO, 17); R(4) = R(24) + GD_LIVES; R(3) = R(24);
    for (uint32_t p = 0; p < 4; p++) {
        gm_set_u32(R(24) + GD_LIVES + 4 * p, R(23)); gm_set_u32(R(24) + GD_1UP_WAIT + 4 * p, R(22)); gm_set_u8(R(24) + GD_GREY + p, (uint8_t)R(22));
    }
    gm_set_u32(R(24) + GD_SCORE, R(5)); gm_set_u32(R(24) + GD_996, R(5)); gm_set_u32(R(24) + GD_COINS, R(5));
    gm_set_u32(R(24) + GD_TIME, R(23)); gm_set_u32(R(24) + GD_SCORE_WAIT, R(0));
    ctx->lr = 0x80157AD8u; gd_setLives(GM_PASS, R(3), R(4));
    R(3) = R(24); R(4) = 0; ctx->lr = 0x80157AE4u; gd_setCoin(GM_PASS, R(3), R(4));
    R(3) = R(24); R(4) = 0; ctx->lr = 0x80157AF0u; gd_setTime(GM_PASS, R(3), R(4));
    R(3) = R(24); R(4) = 0; ctx->lr = 0x80157AFCu; gd_setScore(GM_PASS, R(3), R(4));
    LF(0, F_ZERO); R(0) = 30;
    gm_set_u32(R(24) + GD_PAUSE_REQ, R(22)); R(3) = R(24); gm_set_u32(R(24) + GD_PAUSE_END_REQ, R(22));
    gm_set_u32(R(24) + GD_1020, R(23)); gm_set_u32(R(24) + GD_1016, R(23)); gm_set_u32(R(24) + GD_SETTLING, R(22));
    gm_set_u8(R(24) + GD_GOAL_DISP, (uint8_t)R(22)); gm_set_u32(R(24) + GD_GOAL_TIMER, R(22));
    gm_set_u32(R(24) + GD_SETTLE_WAIT, 30); gm_set_u32(R(24) + GD_END_WAIT, 30); gm_set_u32(R(24) + GD_TIME_STEP, R(22));
    gm_set_u32(R(24) + GD_IN_PAUSE, R(22));
    stfs(base, R(24) + GD_POS_SAVED + 8, F(0)); stfs(base, R(24) + GD_POS_SAVED + 4, F(0)); stfs(base, R(24) + GD_POS_SAVED, F(0));
    ctx->lr = 0x80157B44u; gd_setPlayerPictures(GM_PASS, R(3));
    R(3) = R(24); ctx->lr = 0x80157B4Cu; gd_calcBoxRects(GM_PASS, R(3));
    R(3) = R(24) + GD_LAYOUT; BL(0x80157B54u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    /* the root pane: off in the free modes, the course with level index 40, or when A21F is set */
    int off = 1;
    R(0) = gm_u32(PLAY_MODE);
    if (CMPS(R(0), 2) != 0 && CMPS(R(0), 3) != 0) {
        R(0) = gm_u32(PLAY_A220);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0x80310000u; R(3) = SGI; R(0) = gm_u8(R(3) + 13);
            if (CMPU(R(0), 40) != 0) { R(0) = gm_u8(PLAY_A21F); if (CMPS(R(0), 0) == 0) off = 0; }
        }
    }
    R(3) = gm_u32(R(24) + GD_ROOT);
    if (off) gd_hide(GM_PASS, 3); else gd_show(GM_PASS, 3);
    R(0) = gm_u32(PLAY_MODE);
    int one = CMPS(R(0), 1) == 0;
    R(3) = gm_u32(R(24) + GD_PANE);
    if (one) gd_show(GM_PASS, 3); else gd_hide(GM_PASS, 3);
    R(0) = gm_u8(ALT_MODE);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1; gm_set_u8(R(24) + GD_ALT, 1);
        R(6) = gm_u32(R(24) + GD_PANE + 4); R(3) = R(24) + GD_LAYOUT; R(4) = 0; R(5) = 0;
        gd_show(GM_PASS, 6);
        R(6) = gm_u32(R(24) + GD_PANE + 8); gd_hide(GM_PASS, 6);
        BL(0x80157C38u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    } else {
        R(0) = 0; gm_set_u8(R(24) + GD_ALT, 0);
        R(3) = gm_u32(R(24) + GD_PANE + 4); gd_hide(GM_PASS, 3);
        R(3) = gm_u32(R(24) + GD_PANE + 8); gd_show(GM_PASS, 3);
    }
    R(3) = 0x80310000u; R(3) = SGI; R(0) = gm_u8(R(3) + 13);
    int l35 = CMPU(R(0), 35) == 0;
    static const uint16_t p35[] = { GD_PANE + 16, GD_PANE + 20, GD_PANE + 56 };
    for (int k = 0; k < 3; k++) { R(3) = gm_u32(R(24) + p35[k]); if (l35) gd_hide(GM_PASS, 3); else gd_show(GM_PASS, 3); }
    R(0) = gm_u32(INFO_FLAGS) & 0x40; CR0(ctx, R(0));
    if (R(0) != 0) { R(3) = gm_u32(R(24) + GD_PANE + 20); gd_hide(GM_PASS, 3); }
    R(3) = gm_u32(SAVE_MNG_P); R(4) = (uint32_t)-1; BL(0x80157D14u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = 0x80310000u; NV_R(28, R(3)); R(4) = SGI; NV_R(27, gm_u8(R(4) + 12)); NV_R(26, gm_u8(R(4) + 13));
    if (CMPU(R(27), 9) > 0) NV_R(27, 0);
    if (CMPU(R(26), 41) > 0) NV_R(26, 0);
    R(3) = gm_u32(INFO_FLAGS); R(0) = R(3) & 0x10; CR0(ctx, R(0));
    if (R(0) == 0) {
        R(0) = R(3) & 0x80000000u; CR0(ctx, R(0));
        if (R(0) == 0) {
            R(3) = R(27); R(4) = R(26); R(5) = 2; BL(0x80157D64u, hle_IsCourseType__9dScWMap_cFiiQ29dScWMap_c12CourseType_e);
            if (CMPS(R(3), 0) == 0) { R(3) = gm_u32(R(24) + GD_PANE + 16); gd_hide(GM_PASS, 3); }
        }
    }
    /* the Star Coins collected before */
    NV_R(29, 0x80370000u); NV_R(30, R(24)); NV_R(29, STAR_COIN_STATE); NV_R(25, 0); NV_R(23, 0); NV_R(31, 3); NV_R(22, 2);
    for (;;) {
        gm_set_u32(R(30) + GD_STAR_COIN, R(31));
        R(0) = gm_u32(R(29));
        int got = 1;
        if (CMPS(R(0), 4) == 0) {
            R(3) = R(28); R(4) = R(27); R(5) = R(26); R(6) = R(25); BL(0x80157DBCu, hle_fn_800CE210);
            R(0) = R(3) & 0xFF; CR0(ctx, R(0));
            got = R(0) != 0;
        }
        if (got) {
            R(4) = R(24) + R(23); R(3) = gm_u32(R(4) + GD_PIC); gd_hide(GM_PASS, 3);
            R(3) = gm_u32(R(4) + GD_PIC + 4); gd_show(GM_PASS, 3);
            gm_set_u32(R(30) + GD_STAR_COIN, R(22));
        }
        NV_R(25, R(25) + 1); NV_R(29, R(29) + 4);
        int more = CMPU(R(25), 3) < 0;
        NV_R(23, R(23) + 8); NV_R(30, R(30) + 4);
        if (!more) break;
        GM_LOOP();
    }
    R(3) = sp + 8; BL(0x80157E10u, DispSizeScale__8dGameComFRQ34nw4r4math4VEC2_800B50F0);
    R(4) = gm_u32(R(24) + GD_PANE + 60); R(3) = R(24);
    LF(0, sp + 8); stfs(base, R(4) + PANE_SCALE, F(0)); LF(0, sp + 12); stfs(base, R(4) + PANE_SCALE + 4, F(0));
    R(4) = gm_u32(R(24) + GD_PANE + 64);
    LF(0, sp + 8); stfs(base, R(4) + PANE_SCALE, F(0)); LF(0, sp + 12); stfs(base, R(4) + PANE_SCALE + 4, F(0));
    /* the boxes' places kept */
    R(5) = gm_u32(R(24) + GD_PANE + 60); R(4) = gm_u32(R(24) + GD_PANE + 64);
    LF(0, R(5) + 44); stfs(base, R(24) + 1348, F(0)); R(9) = gm_u32(R(24) + GD_PANE + 4);
    LF(0, R(5) + 48); stfs(base, R(24) + 1352, F(0)); R(8) = gm_u32(R(24) + GD_PANE + 24);
    LF(0, R(5) + 52); stfs(base, R(24) + 1356, F(0)); R(7) = gm_u32(R(24) + GD_PANE);
    LF(0, R(4) + 44); stfs(base, R(24) + 1360, F(0)); R(6) = gm_u32(R(24) + GD_PANE + 28);
    LF(0, R(4) + 48); stfs(base, R(24) + 1364, F(0)); R(5) = gm_u32(R(24) + GD_PANE + 32);
    LF(0, R(4) + 52); stfs(base, R(24) + 1368, F(0)); R(4) = gm_u32(R(24) + GD_PANE + 56);
    static const uint8_t pr[] = { 9, 8, 7, 6, 5, 4 };
    for (int k = 0; k < 6; k++)
        for (int c = 0; c < 3; c++) { LF(0, R(pr[k]) + 44 + 4 * c); stfs(base, R(24) + 1372 + 12 * k + 4 * c, F(0)); }
    ctx->lr = 0x80157F20u; gd_setBoxPositions(GM_PASS, R(3));
    R(5) = 0; R(0) = 255; R(4) = 1;
    gm_set_u8(R(24) + GD_REST_COIN_REQ, 0); R(3) = R(24) + GD_LAYOUT; gm_set_u8(R(24) + GD_REST_COIN_ON, 0);
    gm_set_u8(R(24) + GD_CREATED, 1); gm_set_u8(R(24) + GD_GOAL_REQ, 0);
    for (uint32_t k = 0; k < 3; k++) { gm_set_u32(R(24) + GD_BOX_ALPHA + 4 * k, 255); gm_set_u8(R(24) + GD_BEHIND + k, 0); }
    gm_set_u8(R(24) + GD_ANY_BEHIND, 0); gm_set_u8(R(24) + GD_GAME_DONE, 0);
    R(12) = gm_u32(R(24) + GD_LAYOUT_VT); R(12) = gm_u32(R(12) + 16); ctx->ctr = R(12);
    ctx->lr = 0x80157F70u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1; R(11) = sp + 64; return R(3);
}
/* (by use: execute) the coin box, the state, the animations, the boxes, the 1-up waits */
static uint32_t gd_execute(GM_CTX, gptr self) {
    I2_FN(0x80157F90u);
    NV_R(31, self);
    R(0) = gm_u8(self + GD_CREATED);
    if (CMPS(R(0), 0) != 0) {
        ctx->lr = 0x80157FB4u; gd_restCoinAnime(GM_PASS, self);
        R(12) = gm_u32(R(31) + GD_STATE_MGR); R(3) = R(31) + GD_STATE_MGR; R(12) = gm_u32(R(12) + 16); ctx->ctr = R(12);
        ctx->lr = 0x80157FC8u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = R(31) + GD_LAYOUT; BL(0x80157FD0u, hle_isAnyAnimOn__Q23m2d13EmbedLayout_cFv);
        int calc = CMPS(R(3), 0) != 0;
        if (!calc) { R(0) = gm_u8(R(31) + GD_ANY_BEHIND); calc = CMPS(R(0), 0) != 0; }
        if (!calc) { R(0) = gm_u8(R(31) + GD_GAME_DONE); calc = CMPS(R(0), 0) != 0; }
        if (calc) {
            R(3) = R(31) + GD_LAYOUT; BL(0x80157FF8u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
            R(12) = gm_u32(R(31) + GD_LAYOUT_VT); R(3) = R(31) + GD_LAYOUT; R(12) = gm_u32(R(12) + 16); ctx->ctr = R(12);
            ctx->lr = 0x8015800Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        R(3) = R(31); ctx->lr = 0x80158014u; gd_checkBehind(GM_PASS, R(3));
        R(3) = R(31); ctx->lr = 0x8015801Cu; gd_calcAlpha(GM_PASS, R(3));
        R(3) = gm_u32(R(31) + GD_1UP_WAIT);
        if (CMPS(R(3), 0) != 0) { R(0) = R(3) - 1; gm_set_u32(R(31) + GD_1UP_WAIT, R(0)); }
        R(3) = gm_u32(R(31) + GD_1UP_WAIT + 4);
        if (CMPS(R(3), 0) != 0) { R(0) = R(3) - 1; gm_set_u32(R(31) + GD_1UP_WAIT + 4, R(0)); }
        R(3) = gm_u32(R(31) + GD_1UP_WAIT + 8); R(4) = R(31) + 8;
        if (CMPS(R(3), 0) != 0) { R(0) = R(3) - 1; gm_set_u32(R(4) + GD_1UP_WAIT, R(0)); }
        R(3) = gm_u32(R(4) + GD_1UP_WAIT + 4);
        if (CMPS(R(3), 0) != 0) { R(0) = R(3) - 1; gm_set_u32(R(4) + GD_1UP_WAIT + 4, R(0)); }
    }
    R(3) = 1; return R(3);
}
/* (by use: draw) */
static uint32_t gd_draw(GM_CTX, gptr self) {
    I2_FN(0x801580A0u);
    R(0) = gm_u8(self + GD_DRAW_OK);
    if (CMPS(R(0), 0) == 0) { R(3) = 1; return R(3); }
    R(0) = gm_u8(self + GD_CREATED);
    if (CMPS(R(0), 0) != 0) { R(3) = self + GD_LAYOUT; BL(0x801580D4u, hle_fn_80006EA0); }
    R(3) = 1; return R(3);
}
/* (by use: doDelete) */
static void gd_doDelete(GM_CTX, gptr self) { R(3) = self + GD_LAYOUT; hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); }

/* ================================================================== the states */
static void gd_change(GM_CTX, gptr self, uint32_t id) {   /* (a tail call: the state manager's changeState) */
    gptr m = self + GD_STATE_MGR; R(12) = gm_u32(m); R(3) = m; R(12) = gm_u32(R(12) + VT_CHANGE_STATE);
    ctx->ctr = R(12); R(4) = id; ppc_call_indirect(ctx, base, ctx->ctr);
}
static void gd_initMainGame(GM_CTX, gptr self) { (void)ctx; R(0) = 0; gm_set_u32(self + GD_IN_PAUSE, 0); gm_set_u8(self + GD_GAME_DONE, 0); gm_set_u8(self + GD_GOAL_DISP, 0); }
static void gd_execMainGame(GM_CTX, gptr self) {
    R(0) = gm_u32(self + GD_PAUSE_REQ);
    if (CMPS(R(0), 1) == 0) {
        R(0) = 0; gm_set_u32(self + GD_PAUSE_END_REQ, 0); R(4) = 0x80370000u;
        gd_change(GM_PASS, self, ST_MAIN_PAUSE); return;
    }
    R(0) = gm_u8(self + GD_GOAL_REQ);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = 0x80370000u; gd_change(GM_PASS, self, ST_GOAL_SETTLE_UP);
}
static void gd_finalMainGame(GM_CTX, gptr self) { R(0) = 1; gm_set_u8(self + GD_GAME_DONE, 1); }
static void gd_initMainPause(GM_CTX, gptr self) { R(4) = 1; R(0) = 0; gm_set_u32(self + GD_IN_PAUSE, 1); gm_set_u32(self + GD_PAUSE_REQ, 0); }
static void gd_execMainPause(GM_CTX, gptr self) {
    R(0) = gm_u32(self + GD_PAUSE_END_REQ);
    if (CMPS(R(0), 1) != 0) return;
    R(4) = 0x80370000u; gd_change(GM_PASS, self, ST_MAIN_GAME);
}
static void gd_finalMainPause(GM_CTX, gptr self) { R(0) = 0; gm_set_u32(self + GD_PAUSE_END_REQ, 0); }
static void gd_initGoalSettleUp(GM_CTX, gptr self) {
    R(4) = 1; R(6) = 10; R(5) = 50; R(0) = 0;
    gm_set_u32(self + GD_TIME_STEP, 10); gm_set_u32(self + GD_SCORE_PER_SEC, 50); gm_set_u32(self + GD_SETTLING, 1);
    gm_set_u8(self + GD_GOAL_DISP, 1); gm_set_u32(self + GD_GOAL_TIMER, 0);
    R(5) = gm_u32(STAGE_TIMER_P); R(4) = gm_u32(GOAL_TIME_P); R(5) = gm_u32(R(5) + 4); R(0) = R(5) + 4095;
    R(0) = gd_srawi12(GM_PASS, R(0)); R(0) = (uint32_t)(int16_t)R(0); gm_set_u32(R(4) + 4, R(0));
    R(0) = gm_u8(ALT_MODE);
    if (CMPS(R(0), 0) == 0) return;
    gd_starCoinVanish(GM_PASS, self);           /* (a tail call) */
}
/* the time counted into the score, ten seconds a frame (in ALT_MODE: with the coins) */
static uint32_t gd_settleTime(GM_CTX, gptr self) {
    I2_FN(0x80158C50u);
    R(5) = gm_u32(STAGE_TIMER_P); R(4) = gm_u32(R(5) + 4); R(0) = R(4) + 4095;
    R(0) = gd_srawi12(GM_PASS, R(0)); R(6) = (uint32_t)(int16_t)R(0); CR0(ctx, R(6));
    if (!CR_BIT(ctx, 1)) { R(3) = 1; return R(3); }
    R(0) = gm_u32(self + GD_TIME_STEP); NV_R(31, 0); ctx->ctr = R(0);
    if (CMPS(R(0), 0) > 0) {
        for (;;) {
            R(6) -= 1; R(4) = gm_u32(self + GD_SCORE_PER_SEC); R(0) = (uint32_t)(int16_t)R(6); CR0(ctx, R(0));
            NV_R(31, R(31) + R(4));
            if (!CR_BIT(ctx, 1)) break;
            if (--ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    R(3) = R(5); R(4) = (uint32_t)(int16_t)R(6); BL(0x80158CB4u, fn_800E3910);   /* (the timer set) */
    R(0) = gm_u32(INFO_FLAGS) & 0x40; CR0(ctx, R(0));
    if (R(0) == 0) { R(3) = gm_u32(SND_AUDIO_MGR_P); R(4) = SE_COUNT; R(5) = 1; BL(0x80158CD0u, hle_fn_801953A0); }
    R(3) = R(31); R(4) = (uint32_t)-1; BL(0x80158CDCu, hle_addScore__9daPyMng_cFii);
    R(3) = 0; return R(3);
}
static uint32_t gd_settleAlt(GM_CTX, gptr self) {
    I2_FN(0x80158D00u);
    NV_R(28, self); NV_R(31, gm_u32(STAGE_TIMER_P)); NV_R(29, gm_u32(CREDIT_COINS));
    R(4) = gm_u32(R(31) + 4); R(0) = R(4) + 4095; R(0) = gd_srawi12(GM_PASS, R(0));
    NV_R(30, (uint32_t)(int16_t)R(0)); CR0(ctx, R(30));
    if (R(30) == 0 && CMPS(R(29), 0) == 0) {
        R(0) = gm_u32(self + GD_COINS);
        if (CMPS(R(0), 0) == 0) { R(3) = 1; return R(3); }
    }
    R(4) = gm_u32(self + GD_COINS);
    if (CMPS(R(4), 0) != 0) {
        R(0) = gd_addic(GM_PASS, R(4), 0xFFFFFFFDu); CR0(ctx, R(0)); gm_set_u32(self + GD_COINS, R(0));
        if ((int32_t)R(0) < 0) { R(0) = 0; gm_set_u32(self + GD_COINS, 0); }
    }
    R(5) = gm_u32(self + GD_TEXT_COINS); R(4) = DIGITS_COINS; R(6) = 0; R(3) = self + GD_COINS;
    BL(0x80158D8Cu, LayoutDispNumber__8dGameComFRCiRCiP12LytTextBox_cb_800B3B60);
    if (CMPS(R(30), 0) != 0) {
        R(0) = gm_u32(R(28) + GD_TIME_STEP); R(0) = (uint32_t)(int16_t)R(0); NV_R(30, R(30) - R(0));
        R(0) = (uint32_t)(int16_t)R(30); CR0(ctx, R(0));
        if ((int32_t)R(0) < 0) NV_R(30, 0);
    }
    R(3) = R(31); R(4) = (uint32_t)(int16_t)R(30); BL(0x80158DB8u, fn_800E3910);
    if (CMPS(R(29), 0) != 0) {
        R(3) = gm_u32(R(28) + GD_SCORE_PER_SEC); R(0) = gm_u32(R(28) + GD_TIME_STEP);
        R(0) = (uint32_t)((int32_t)R(3) * (int32_t)R(0)); NV_R(29, R(29) - R(0)); CR0(ctx, R(29));
        if ((int32_t)R(29) < 0) NV_R(29, 0);
    }
    gm_set_u32(CREDIT_COINS, R(29)); R(4) = SE_COUNT; R(3) = gm_u32(SND_AUDIO_MGR_P); R(5) = 1;
    BL(0x80158DECu, hle_fn_801953A0);
    R(3) = 0; return R(3);
}
static void gd_execGoalSettleUp(GM_CTX, gptr self) {
    I2_FN(0x80158F70u);
    NV_R(31, self);
    R(4) = gm_u32(self + GD_GOAL_TIMER); R(0) = gm_u32(self + GD_SETTLE_WAIT);
    if (CMPS(R(4), R(0)) < 0) { R(0) = R(4) + 1; gm_set_u32(self + GD_GOAL_TIMER, R(0)); return; }
    R(0) = gm_u8(ALT_MODE);
    if (CMPS(R(0), 0) != 0) {
        ctx->lr = 0x80158FB0u; gd_settleAlt(GM_PASS, self);
        if (CMPS(R(3), 0) == 0) return;
        R(0) = 0; gm_set_u32(R(31) + GD_GOAL_TIMER, 0); R(4) = SE_COUNT_END; R(5) = 1;
        R(3) = gm_u32(SND_AUDIO_MGR_P); BL(0x80158FD0u, hle_startSystemSe__11SndAudioMgrFUiUl);
        R(12) = gm_u32(R(31) + GD_STATE_MGR); R(4) = 0x80370000u; R(3) = R(31) + GD_STATE_MGR;
        R(12) = gm_u32(R(12) + VT_CHANGE_STATE); R(4) = ST_GOAL_END; ctx->ctr = R(12);
        ctx->lr = 0x80158FECu; ppc_call_indirect(ctx, base, ctx->ctr);
        return;
    }
    ctx->lr = 0x80158FF4u; gd_settleTime(GM_PASS, self);
    if (CMPS(R(3), 0) == 0) return;
    R(0) = 0; gm_set_u32(R(31) + GD_GOAL_TIMER, 0);
    R(0) = gm_u32(INFO_FLAGS) & 0x40; CR0(ctx, R(0));
    if (R(0) == 0) { R(3) = gm_u32(SND_AUDIO_MGR_P); R(4) = SE_COUNT_END; R(5) = 1; BL(0x80159020u, hle_startSystemSe__11SndAudioMgrFUiUl); }
    R(12) = gm_u32(R(31) + GD_STATE_MGR); R(4) = 0x80370000u; R(3) = R(31) + GD_STATE_MGR;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE); R(4) = ST_GOAL_END; ctx->ctr = R(12);
    ctx->lr = 0x8015903Cu; ppc_call_indirect(ctx, base, ctx->ctr);
}
static void gd_execGoalEnd(GM_CTX, gptr self) {
    R(4) = gm_u32(self + GD_GOAL_TIMER); R(0) = gm_u32(self + GD_END_WAIT);
    if (CMPS(R(4), R(0)) < 0) { R(0) = R(4) + 1; gm_set_u32(self + GD_GOAL_TIMER, R(0)); return; }
    R(0) = 0; gm_set_u32(self + GD_SETTLING, 0);
}
/* (by use: restCoinAnimeSetup) asked for, but not in ALT_MODE's absence */
static void gd_restCoinAnimeSetup(GM_CTX, gptr self) {
    R(0) = gm_u8(ALT_MODE);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 1; gm_set_u8(self + GD_REST_COIN_REQ, 1);
}

/* ================================================================== the state templates (sFStateMgr_c / sFStateFct_c / sFStateID_c for dGameDisplay_c) */
/* the manager's forwarders: the dStateMgrBase_c at + 24, its virtual (a tail call) */
static void gd_fwd(GM_CTX, uint32_t slot) {
    gptr m = R(3) + 24; R(12) = gm_u32(m); R(3) = m; R(12) = gm_u32(R(12) + slot); ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* the factory's build(id): the executor when the ID is this class's */
static void gd_fct_build(GM_CTX) {
    I2_FN(0x80159D50u);
    NV_R(31, R(4)); NV_R(30, R(3)); R(3) = R(31);
    gd_vcall(GM_PASS, 0x80159D80u, R(31), 12);
    if (CMPS(R(3), 0) == 0) { gm_set_u32(R(30) + 12, R(31)); R(3) = R(30) + 4; }
    else R(3) = 0;
}
static void gd_fct_dispose(GM_CTX) { R(0) = 0; gm_set_u32(R(4), 0); }
/* the executor's init / execute / finalize: the state ID's, on the object (a tail call) */
static void gd_exec_call(GM_CTX, uint32_t slot) {
    R(4) = R(3); R(3) = gm_u32(R(3) + 8); R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3)); R(12) = gm_u32(R(12) + slot); ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* ================================================================== the static init: the four state IDs */
static void gd_sinit_one(GM_CTX, gptr sp, uint32_t mp, uint32_t name, uint32_t id, uint32_t o, uint32_t ra_ct, uint32_t ra_reg, int last) {
    R(3) = R(29) + mp; R(6) = R(29) + mp + 12; R(5) = R(29) + mp + 24;
    NV_R(27, gm_u32(R(29) + mp)); R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + name; R(11) = gm_u32(R(3) + 8); R(3) = R(28) + id;
    R(10) = gm_u32(R(29) + mp + 12); R(9) = gm_u32(R(6) + 4); R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + mp + 24); R(6) = gm_u32(R(5) + 4); R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + o, R(27)); gm_set_u32(sp + o + 4, R(12)); gm_set_u32(sp + o + 8, R(11));
    gm_set_u32(sp + o + 12, R(10)); gm_set_u32(sp + o + 16, R(9)); gm_set_u32(sp + o + 20, R(8));
    gm_set_u32(sp + o + 24, R(7)); gm_set_u32(sp + o + 28, R(6)); gm_set_u32(sp + o + 32, R(0));
    BL(ra_ct, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + id;
    if (!last) {
        NV_R(27, gm_u32(sp + o + 24)); R(12) = gm_u32(sp + o + 28);
        R(4) = R(31) - 23984; R(11) = gm_u32(sp + o + 32); R(5) = R(28) + id - 16;
        R(10) = gm_u32(sp + o + 12); R(9) = gm_u32(sp + o + 16); R(8) = gm_u32(sp + o + 20);
        R(7) = gm_u32(sp + o); R(6) = gm_u32(sp + o + 4); R(0) = gm_u32(sp + o + 8);
        gm_set_u32(R(28) + id, R(30));
        gm_set_u32(R(3) + 12, R(27)); gm_set_u32(R(3) + 16, R(12)); gm_set_u32(R(3) + 20, R(11));
    } else {
        NV_R(29, gm_u32(sp + o + 24)); R(12) = gm_u32(sp + o + 28); R(7) = R(27);
        R(11) = gm_u32(sp + o + 32); R(4) = R(31) - 23984; R(10) = gm_u32(sp + o + 12);
        R(5) = R(28) + id - 16; R(9) = gm_u32(sp + o + 16); R(8) = gm_u32(sp + o + 20);
        R(6) = gm_u32(sp + o + 4); R(0) = gm_u32(sp + o + 8);
        gm_set_u32(R(28) + id, R(30));
        gm_set_u32(R(3) + 12, R(29)); gm_set_u32(R(3) + 16, R(12)); gm_set_u32(R(3) + 20, R(11));
    }
    gm_set_u32(R(3) + 24, R(10)); gm_set_u32(R(3) + 28, R(9)); gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7)); gm_set_u32(R(3) + 40, R(6)); gm_set_u32(R(3) + 44, R(0));
    BL(ra_reg, __register_global_object_802DC780);
}
static void gd_sinit(GM_CTX) {
    I2_FN(0x80159F10u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80320000u); NV_R(28, 0x80370000u); NV_R(29, STRINGS); NV_R(28, STATE_IDS);
    /* (the first one's loads are interleaved differently: done in full here) */
    R(3) = R(29) + 1328; NV_R(27, gm_u32(R(29) + 1328)); R(6) = R(29) + 1340; R(5) = R(29) + 1352;
    R(12) = gm_u32(R(3) + 4); R(11) = gm_u32(R(3) + 8); R(4) = R(29) + 1472;
    R(10) = gm_u32(R(29) + 1340); R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4); R(8) = gm_u32(R(6) + 8); R(7) = gm_u32(R(29) + 1352); R(6) = gm_u32(R(5) + 4); R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(27)); gm_set_u32(sp + 120, R(12)); gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10)); gm_set_u32(sp + 132, R(9)); gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7)); gm_set_u32(sp + 144, R(6)); gm_set_u32(sp + 148, R(0));
    BL(0x80159F94u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80320000u); R(3) = R(28) + 16; NV_R(27, gm_u32(sp + 140)); NV_R(30, STATE_ID_VT);
    R(12) = gm_u32(sp + 144); NV_R(31, 0x80160000u); R(11) = gm_u32(sp + 148); R(4) = R(31) - 23984;
    R(10) = gm_u32(sp + 128); R(5) = R(28); R(9) = gm_u32(sp + 132); R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116); R(6) = gm_u32(sp + 120); R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 16, R(30));
    gm_set_u32(R(3) + 12, R(27)); gm_set_u32(R(3) + 16, R(12)); gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10)); gm_set_u32(R(3) + 28, R(9)); gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7)); gm_set_u32(R(3) + 40, R(6)); gm_set_u32(R(3) + 44, R(0));
    BL(0x80159FFCu, __register_global_object_802DC780);
    gd_sinit_one(GM_PASS, sp, 1364, 1512, 80, 80, 0x8015A05Cu, 0x8015A0B8u, 0);
    gd_sinit_one(GM_PASS, sp, 1400, 1552, 144, 44, 0x8015A118u, 0x8015A174u, 0);
    gd_sinit_one(GM_PASS, sp, 1436, 1596, 208, 8, 0x8015A1D4u, 0x8015A230u, 1);
    R(11) = sp + 176;
}

/* ================================================================== hle entry points
   Verified memory: the HUD object. The ones that start effects, sounds or states, count the goal
   (the timer, the score) or go through the layout can't run twice the same way - the strict A/B
   covers them; the constructors, create, draw (it puts the layout in the draw list) and the
   destructors can't run twice at all: leave them out of RT_GM_VERIFY. */
#define A(i) GM_ARG(i)
#define GD_MEM A(0), GD_SIZE
static void gd_selftest(GM_CTX);
GM_HLE_INT (fn_801576E0, 0, 0)          { gd_classInit(GM_PASS); }
GM_HLE_INT (fn_80157710, 0, 0)          { gd_ctor(GM_PASS, A(0)); }
GM_HLE_INT (fn_80157810, 0, 0)          { gd_dtor_plain(GM_PASS, 0x80157810u); }
GM_HLE_INT (fn_80157850, 0, 0)          { gd_dtor_plain(GM_PASS, 0x80157850u); }
GM_HLE_INT (fn_80157890, 0, 0)          { gd_dtor_smgr(GM_PASS, 0x80157890u); }
GM_HLE_INT (fn_801578F0, 0, 0)          { gd_dtor_smgr(GM_PASS, 0x801578F0u); }
GM_HLE_INT (fn_80157960, 0, 0)          { gd_dtor(GM_PASS, A(0), (int32_t)A(1)); }
GM_HLE_INT (fn_80157A30, 0, 0)          { gd_selftest(GM_PASS); gd_create(GM_PASS, A(0)); }
GM_HLE_INT (fn_80157F90, 0, 0)          { gd_execute(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80158090, 0, 0)          { gd_fwd(GM_PASS, 16); }
GM_HLE_INT (fn_801580A0, 0, 0)          { gd_draw(GM_PASS, A(0)); }
GM_HLE_INT (fn_801580F0, 0, 0)          { gd_doDelete(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80158100, 0, 0)          { gd_setBoxPositions(GM_PASS, A(0)); }
GM_HLE_VOID(fn_801582B0, GD_MEM)        { gd_calcBoxRect(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_VOID(fn_80158480, GD_MEM)        { gd_calcBoxRects(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80158580, 0, 0)          { gd_setPlayerPictures(GM_PASS, A(0)); }
GM_HLE_INT (fn_801586F0, 0, 0)          { gd_createLayout(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80158890, GD_MEM)          { gd_restCoinAnime(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80158910, GD_MEM)        { gd_checkBehind(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80158A90, 0, 0)          { gd_calcAlpha(GM_PASS, A(0)); }
GM_HLE_INT (fn_80158C50, 0, 0)          { gd_settleTime(GM_PASS, A(0)); }
GM_HLE_INT (fn_80158D00, 0, 0)          { gd_settleAlt(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80158E10, GD_MEM)        { gd_initMainGame(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80158E30, 0, 0)          { gd_execMainGame(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80158E90, 0, 0)          { gd_fwd(GM_PASS, 24); }
GM_HLE_VOID(fn_80158EA0, GD_MEM)        { gd_finalMainGame(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80158EB0, GD_MEM)        { gd_initMainPause(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80158ED0, 0, 0)          { gd_execMainPause(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80158F00, GD_MEM)        { gd_finalMainPause(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80158F10, 0, 0)          { gd_initGoalSettleUp(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80158F70, 0, 0)          { gd_execGoalSettleUp(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80159050, 0, 0)          { (void)ctx; }
GM_HLE_VOID(fn_80159060, 0, 0)          { (void)ctx; }
GM_HLE_VOID(fn_80159070, GD_MEM)        { gd_execGoalEnd(GM_PASS, A(0)); }
GM_HLE_VOID(fn_801590A0, 0, 0)          { (void)ctx; }
GM_HLE_VOID(fn_801590B0, 0, 0)          { gd_1upEffect(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_80159250, 0, 0)          { gd_grey(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_801594E0, 0, 0)          { gd_ungrey(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_80159630, 0, 0)          { gd_starCoinVanish(GM_PASS, A(0)); }
GM_HLE_VOID(fn_801597A0, 0, 0)          { gd_starCoinGet(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_80159880, GD_MEM)          { gd_setLives(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_80159960, GD_MEM)          { gd_setCoin(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_80159AC0, GD_MEM)          { gd_setTime(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_80159AF0, GD_MEM)          { gd_setStarCoins(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80159CB0, GD_MEM)          { gd_setScore(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_80159D20, GD_MEM)        { gd_restCoinAnimeSetup(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80159D40, 0, 0)          { gd_fwd(GM_PASS, 40); }
GM_HLE_INT (fn_80159D50, 0, 0)          { gd_fct_build(GM_PASS); }
GM_HLE_VOID(fn_80159DB0, 0, 0)          { gd_fct_dispose(GM_PASS); }
GM_HLE_VOID(fn_80159DC0, 0, 0)          { gd_exec_call(GM_PASS, 40); }
GM_HLE_VOID(fn_80159DE0, 0, 0)          { gd_exec_call(GM_PASS, 44); }
GM_HLE_VOID(fn_80159E00, 0, 0)          { gd_exec_call(GM_PASS, 48); }
GM_HLE_VOID(fn_80159E20, 0, 0)          { gd_fwd(GM_PASS, 12); }
GM_HLE_VOID(fn_80159E30, 0, 0)          { gd_fwd(GM_PASS, 20); }
GM_HLE_VOID(fn_80159E40, 0, 0)          { gd_fwd(GM_PASS, 28); }
GM_HLE_VOID(fn_80159E50, 0, 0)          { gd_fwd(GM_PASS, 32); }
GM_HLE_VOID(fn_80159E60, 0, 0)          { gd_fwd(GM_PASS, 36); }
GM_HLE_VOID(fn_80159E70, 0, 0)          { gd_fwd(GM_PASS, 44); }
GM_HLE_VOID(fn_80159F10, 0, 0)          { gd_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=hud)
   The states' leaves on a scratch object. */
#define GD_SCRATCH 0x80380000u
static const gm_test_t gd_tests[] = {
    GM_TEST(fn_80158E10, 0, ""), GM_TEST(fn_80158EA0, 0, ""), GM_TEST(fn_80158EB0, 0, ""),
    GM_TEST(fn_80158F00, 0, ""), GM_TEST(fn_80159070, 0, ""), GM_TEST(fn_80159D20, 0, ""),
};
static void gd_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < GD_SIZE; a += 4) gm_set_u32(GD_SCRATCH + a, gm_rand());
    gm_set_u32(GD_SCRATCH + GD_GOAL_TIMER, gm_rand() % 40); gm_set_u32(GD_SCRATCH + GD_END_WAIT, gm_rand() % 40);
}
static void gd_selftest(GM_CTX) {
    if (!gm_selftest_wanted("hud")) return;
    const gptr r[] = { GD_SCRATCH, GD_SIZE };
    const gm_selftest_t t = { "hud", gd_tests, (int)(sizeof gd_tests / sizeof *gd_tests), 300, r, 1, gd_randomize, NULL };
    gm_selftest(GM_PASS, &t);
}
