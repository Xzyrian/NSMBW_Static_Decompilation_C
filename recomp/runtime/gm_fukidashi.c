/* gm_fukidashi.c - dfukidashiManager_c and dfukidashiInfo_c, the speech bubbles: the game's own
 * classes (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6 - redone on the game's code after the
 * 8-player module, whose own gm_d_fukidashi.c / gm_d_fukidashi_info.c went with it).
 *
 * The bubbles over the players' heads that show a button hint (fukidashiInfo_16.brlyt): the
 * manager (a dBase_c) holds four, one per player; a bubble follows its player (its offset by the
 * character and power-up), takes the player's colours, writes the hint's message, and runs its
 * states StartWait -> OnStageStart -> Move -> Exit; dInfo_c keeps which bubbles each player has
 * seen. Names from NSMBW-Decomp where they exist, otherwise "(by use)". Also here: the info's
 * state-machine template functions and its static init (the four state IDs).
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- dfukidashiManager_c (2,616 bytes; a dBase_c) */
#define FM_P                0x8042A320u /* the instance (r13 - 21344) */
#define FM_SIZE             2616
#define FM_VTABLE           0x803272D0u
#define FM_RES              116         /* the layout resources (fn_80006AA0's object) */
#define FM_INFO             328         /* dfukidashiInfo_c [4] */
#define FM_ARC              0x803272A4u /* (the resource's name) */
/* ---- dfukidashiInfo_c (572 bytes) */
#define FI_SIZE             572
#define FI_VTABLE           0x80315358u
#define FI_LAYOUT           4           /* m2d::EmbedLayout_c */
#define FI_LAYOUT_VT        12
#define FI_RES              136         /*   its resources (create's argument) */
#define FI_LAYOUT_CLIP      148         /*   f32 [4], u8 (setClip) */
#define FI_STATE_MGR        412         /* dStateMgr_c (four words, then the manager at + 24) */
#define FI_FOLLOW           472         /* mVec3_c *: the position followed (the player's), 0 */
#define FI_OFFSET           476         /* mVec3_c: over the player */
#define FI_SCREEN_W         488         /* f32 640 */
#define FI_SCREEN_H         492         /* f32 352 */
#define FI_MSG              496         /* s32: the message shown */
#define FI_ROOT             500         /* nw4r::lyt::Pane * */
#define FI_PIC              508         /* nw4r::lyt::Picture * [6] */
#define FI_PIC_HAND         520
#define FI_PIC_ARROW        524
#define FI_PIC_UPDOWN       528
#define FI_TEXT             532         /* nw4r::lyt::TextBox * [2] */
#define FI_PLAYER           540         /* s32 */
#define FI_KIND             544         /* s32: the hint (0-21; 8 the one for all) */
#define FI_TIMER            548         /* s32 */
#define FI_TIME             552         /* s32 (480) */
#define FI_ANIM             556         /* s32: the loop animation */
#define FI_TIMER_SET        560         /* s32: a time to set, -1 */
#define FI_STEP             564         /* s32: the timer's step */
#define FI_CREATED          568         /* u8 */
#define FI_ACTIVE           569         /* u8 */
#define FI_EXIT             570         /* u8 (by use: leave now) */
#define FI_GLOBAL_F38       0x80429F38u /* (r13 - 22344; cleared by each one's destructor) */
#define FI_STATE_VT_INIT    0x80315398u
#define FI_STATE_VT         0x80315368u
#define FI_FCT_VT           0x803153C8u
#define FI_EXEC_VT          0x803153E0u
#define SMGR_CHK_VT         0x802FEAF8u
#define FI_STRINGS          0x803150E0u /* + 276 animation names, + 336 group names, + 472 picture names,
                                           + 520 the layout, + 920 .. the states' member pointers,
                                           + 1064 .. their names */
#define FI_TEXT_NAMES       0x80427AA0u /* "T_guide_02", "T_guide_01" */
#define FI_GROUP_ANIMS      0x802F09A0u
#define FI_OFFSET_X         0x802F09C0u /* f32 [character][7 power-ups] */
#define FI_OFFSET_Y         0x802F0A30u
#define FI_STEPS            0x802F0AA0u /* s32 [22] by kind */
#define FI_KIND_JUMP        0x80315300u /* the switch's table: the loop animation by kind */
#define FI_COLORS           0x80358918u /* u8 [4][4] x 3: the bubble, the text, the outline by
                                           character (made on first use) */
#define FI_COLORS_INIT      0x80429F3Cu /* s8 [3] (r13 - 22340 ..) */
#define ST_IDS              0x80358918u /* (the state IDs from + 64: the same base) */
#define ST_START_WAIT       0x80358958u
#define ST_ON_STAGE_START   0x80358998u
#define ST_MOVE             0x803589D8u
#define ST_EXIT             0x80358A18u
#define ST_ID_VT            0x80315594u
#define VT_CHANGE_STATE     24
/* ---- other classes */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance: + 985 u8, + 2814 [4][22] bubble seen,
                                           + 2902 [4] */
#define INFO_SEEN           2814
#define INFO_2902           2902
#define INFO_985            985
#define MSG_P               0x80429F50u /* (by use: + 4 -> + 8 the message to show) */
#define RENDER_P            0x8042A480u /* (by use: -> + 6 u16 the frame buffer width) */
#define PY_TYPE             0x80354E60u
#define ALT_MODE            0x80429FE2u /* (gm_game_display.c's) */
#define SGI                 0x80315B90u
#define F_ZERO              0x8042C544u
#define F_HALF              0x8042C548u
#define D_U2F               0x8042C550u /* 0x4330000000000000 */
#define F_47                0x8042C558u
#define F_640               0x8042D330u
#define F_352               0x8042D334u

#define LF(n, a)  (ctx->f[n].d = ctx->ps1[n] = ldfs(base, (a)))
#define FS(n, v)  (ctx->f[n].d = ctx->ps1[n] = frsp(v))
#define F(n)      ctx->f[n].d
static uint32_t fk_addic(GM_CTX, uint32_t a, uint32_t imm) { uint32_t r = a + imm; ctx->xer_ca = r < a; return r; }
static void fk_show(GM_CTX, int t) { R(0) = gm_u8(R(t) + 187); R(0) &= 0xFE; R(0) |= 1; gm_set_u8(R(t) + 187, (uint8_t)R(0)); }
static void fk_hide(GM_CTX, int t) { R(0) = gm_u8(R(t) + 187); R(0) &= 0xFE; gm_set_u8(R(t) + 187, (uint8_t)R(0)); }
/* a call through the object's vtable (at + 0) */
static void fk_vcall(GM_CTX, uint32_t ra, gptr obj, uint32_t slot) {
    R(12) = gm_u32(obj); R(3) = obj; R(12) = gm_u32(R(12) + slot); ctx->ctr = R(12);
    ctx->lr = ra; ppc_call_indirect(ctx, base, ctx->ctr);
}
/* the state manager's changeState(id) (r3 = the manager) */
static void fk_change(GM_CTX, uint32_t ra, gptr self, uint32_t id) {
    R(12) = gm_u32(self + FI_STATE_MGR); R(4) = 0x80360000u; R(3) = self + FI_STATE_MGR;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE); R(4) = id; ctx->ctr = R(12);
    ctx->lr = ra; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* ================================================================== dfukidashiInfo_c */
static void fi_ctor(GM_CTX, gptr self) {
    I2_FN(0x800B14E0u);
    R(4) = FI_VTABLE; NV_R(30, self); gm_set_u32(self, R(4)); R(3) = self + FI_LAYOUT;
    BL(0x800B150Cu, hle___ct__Q23m2d13EmbedLayout_cFv);
    R(3) = FI_STATE_VT_INIT; R(9) = SMGR_CHK_VT; R(8) = FI_FCT_VT; R(7) = FI_EXEC_VT; NV_R(31, 0); R(6) = 0x80360000u;
    gm_set_u32(R(30) + FI_STATE_MGR, R(3)); R(5) = R(30) + FI_STATE_MGR + 8; R(4) = R(30) + FI_STATE_MGR + 4; R(3) = R(30) + FI_STATE_MGR + 24;
    gm_set_u32(R(30) + FI_STATE_MGR + 4, R(9)); R(6) = ST_START_WAIT;
    gm_set_u32(R(30) + FI_STATE_MGR + 8, R(8)); gm_set_u32(R(30) + FI_STATE_MGR + 12, R(7));
    gm_set_u32(R(30) + FI_STATE_MGR + 16, R(30)); gm_set_u32(R(30) + FI_STATE_MGR + 20, 0);
    BL(0x800B1560u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = 0x80310000u; gm_set_u8(R(30) + FI_CREATED, 0); R(3) = FI_STATE_VT; gm_set_u32(R(30) + FI_STATE_MGR, R(3));
    R(3) = R(30);
}
/* the deleting destructors: the state-ID checker's / the factory's (nothing to free), the state
   managers' (sFStateMgr_c: the dStateMgrBase_c at + 24) */
static void fi_dtor_plain(GM_CTX, uint32_t fn) {
    I2_FN(fn); /* FNADDR 0x800B1590 0x800B15D0 */
    int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (!none && CMPS(R(4), 0) > 0) BL(fn + 0x28, __dl__FPv_802B9280);
    R(3) = R(31);
}
static void fi_dtor_smgr(GM_CTX, uint32_t fn) {
    I2_FN(fn); /* FNADDR 0x800B1610 0x800B1670 */
    const uint32_t o = fn == 0x800B1610u ? 0 : 0x64;
    int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(4)); NV_R(30, R(3));
    if (!none) {
        R(3) = fk_addic(GM_PASS, R(3), 0x18); CR0(ctx, R(3));
        if (R(3) != 0) { R(4) = 0; BL(0x800B1644u + o, hle___dt__15dStateMgrBase_cFv); }
        if (CMPS(R(31), 0) > 0) { R(3) = R(30); BL(0x800B1654u + o, __dl__FPv_802B9280); }
    }
    R(3) = R(30);
}
static void fi_dtor(GM_CTX, gptr self, int32_t del) {
    I2_FN(0x800B16E0u);
    int none = CMPS(self, 0) == 0;
    NV_R(31, (uint32_t)del); NV_R(30, self);
    if (!none) {
        R(3) = fk_addic(GM_PASS, R(3), FI_STATE_MGR); CR0(ctx, R(3));
        R(0) = 0; gm_set_u32(FI_GLOBAL_F38, 0);
        if (R(3) != 0) {
            R(3) = fk_addic(GM_PASS, R(3), 0x18); CR0(ctx, R(3));
            if (R(3) != 0) { R(4) = 0; BL(0x800B1728u, hle___dt__15dStateMgrBase_cFv); }
        }
        R(3) = R(30) + FI_LAYOUT; R(4) = (uint32_t)-1; BL(0x800B1734u, hle___dt__Q23m2d13EmbedLayout_cFv);
        if (CMPS(R(31), 0) > 0) { R(3) = R(30); BL(0x800B1744u, __dl__FPv_802B9280); }
    }
    R(3) = R(30);
}
/* (by use: create(res)) the layout, its animations, groups, pictures, text boxes; centred */
static uint32_t fi_create(GM_CTX, gptr self, gptr res) {
    I2_FN(0x800B1760u);
    gptr sp = gm_frame_sp;
    NV_R(31, FI_STRINGS); NV_R(30, self);
    R(0) = gm_u8(self + FI_CREATED);
    if (CMPS(R(0), 0) != 0) { R(3) = 1; return R(3); }
    gm_set_u32(self + FI_RES, res); R(4) = R(31) + 520; R(5) = 0;
    R(12) = gm_u32(self + FI_LAYOUT_VT); R(12) = gm_u32(R(12) + 20); ctx->ctr = R(12); R(3) = self + FI_LAYOUT;
    ctx->lr = 0x800B17B4u; ppc_call_indirect(ctx, base, ctx->ctr);   /* (build) */
    R(3) = R(30) + FI_LAYOUT; R(4) = R(31) + 276; R(5) = 7; BL(0x800B17C4u, hle_loadAnimations__Q23m2d13EmbedLayout_cFPPCci);
    R(5) = 0x802F0000u; R(3) = R(30) + FI_LAYOUT; R(4) = R(31) + 336; R(6) = 7; R(5) = FI_GROUP_ANIMS;
    BL(0x800B17DCu, hle_loadGroups__Q23m2d13EmbedLayout_cFPPCcPCii);
    R(3) = R(30) + FI_LAYOUT; BL(0x800B17E4u, hle_CBGetBytesAvailableForRead);   /* (the root pane) */
    gm_set_u32(R(30) + FI_ROOT, R(3));
    R(3) = R(30) + FI_LAYOUT; R(4) = R(31) + 472; R(5) = R(30) + FI_PIC; R(6) = 6;
    BL(0x800B17FCu, hle_getPictures__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7Picturei);
    R(3) = R(30) + FI_LAYOUT; R(5) = R(30) + FI_TEXT; R(4) = FI_TEXT_NAMES; R(6) = 2;
    BL(0x800B1810u, hle_getTextBoxes__Q23m2d13EmbedLayout_cCFPPCcPPQ34nw4r3lyt7TextBoxi);
    R(6) = gm_u32(R(30) + FI_ROOT); R(3) = R(30) + FI_LAYOUT; R(4) = 0; R(5) = 0; fk_show(GM_PASS, 6);
    BL(0x800B1834u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(30) + FI_LAYOUT; R(4) = 1; R(5) = 0; BL(0x800B1844u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
    R(3) = R(30) + FI_LAYOUT; BL(0x800B184Cu, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(4) = gm_u32(R(30) + FI_PIC_HAND); R(3) = R(30) + FI_LAYOUT;
    LF(0, F_ZERO); LF(1, R(4) + 52); LF(2, R(4) + 48);
    stfs(base, sp + 12, F(2)); stfs(base, R(4) + 44, F(0)); stfs(base, R(4) + 48, F(2)); stfs(base, R(4) + 52, F(1));
    R(12) = gm_u32(R(30) + FI_LAYOUT_VT); stfs(base, sp + 16, F(1)); R(12) = gm_u32(R(12) + 16); stfs(base, sp + 8, F(0));
    ctx->ctr = R(12); ctx->lr = 0x800B1888u; ppc_call_indirect(ctx, base, ctx->ctr);   /* (calc) */
    R(3) = gm_u32(R(30) + FI_ROOT); R(7) = 0; LF(2, F_ZERO); R(6) = 480; R(0) = gm_u8(R(3) + 187); R(5) = 1;
    LF(1, F_640); R(4) = 3; R(0) &= 0xFE; gm_set_u8(R(3) + 187, (uint8_t)R(0)); LF(0, F_352); R(0) = (uint32_t)-1;
    gm_set_u32(R(30) + FI_FOLLOW, 0); R(3) = 1;
    stfs(base, R(30) + FI_OFFSET, F(2)); stfs(base, R(30) + FI_OFFSET + 4, F(2)); stfs(base, R(30) + FI_OFFSET + 8, F(2));
    gm_set_u32(R(30) + FI_TIMER, 0); gm_set_u32(R(30) + FI_TIME, 480); gm_set_u32(R(30) + FI_ANIM, 0);
    gm_set_u8(R(30) + FI_CREATED, 1); gm_set_u8(R(30) + FI_ACTIVE, 0); gm_set_u8(R(30) + FI_EXIT, 0);
    gm_set_u32(R(30) + FI_MSG, 3); gm_set_u32(R(30) + FI_TIMER_SET, R(0));
    stfs(base, R(30) + FI_SCREEN_W, F(1)); stfs(base, R(30) + FI_SCREEN_H, F(0));
    return R(3);
}
static void fi_calcPos(GM_CTX, gptr self);
static void fi_setMessage(GM_CTX, gptr self);
static void fi_execute(GM_CTX, gptr self) {
    I2_FN(0x800B1910u);
    NV_R(31, self);
    R(0) = gm_u8(self + FI_ACTIVE);
    if (CMPS(R(0), 0) == 0) return;
    fk_vcall(GM_PASS, 0x800B1940u, self + FI_STATE_MGR, 16);       /* (executeState) */
    R(3) = R(31); ctx->lr = 0x800B1948u; fi_calcPos(GM_PASS, R(3));
    R(3) = R(31); ctx->lr = 0x800B1950u; fi_setMessage(GM_PASS, R(3));
    R(3) = R(31) + FI_LAYOUT; BL(0x800B1958u, hle_execAnimations__Q23m2d13EmbedLayout_cFv);
    R(12) = gm_u32(R(31) + FI_LAYOUT_VT); R(3) = R(31) + FI_LAYOUT; R(12) = gm_u32(R(12) + 16); ctx->ctr = R(12);
    ctx->lr = 0x800B196Cu; ppc_call_indirect(ctx, base, ctx->ctr);
}
static void fi_draw(GM_CTX, gptr self) {
    R(0) = gm_u8(self + FI_ACTIVE);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = self + FI_LAYOUT; hle_fn_80006EA0(ctx, base);
}
static void fi_doDelete(GM_CTX, gptr self) { R(3) = self + FI_LAYOUT; hle_free__Q23m2d13EmbedLayout_cFv(ctx, base); }
/* (by use: setMessage) the message wanted, when it changes: written to the text box */
static void fi_setMessage(GM_CTX, gptr self) {
    I2_FN(0x800B19C0u);
    NV_R(30, self);
    R(4) = gm_u32(MSG_P); R(0) = gm_u32(self + FI_MSG); R(4) = gm_u32(R(4) + 4); NV_R(31, gm_u32(R(4) + 8));
    if (CMPS(R(31), R(0)) == 0) return;
    gm_set_u32(self + FI_MSG, R(31));
    BL(0x800B19F8u, hle_getMesRes__10dMessage_cFv);
    int z = CMPS(R(31), 0) == 0;
    R(0) = z ? 0 : 1;
    R(7) = gm_u32(INFO_P); R(4) = R(3); R(5) = 0; R(6) = 90; gm_set_u8(R(7) + INFO_985, (uint8_t)R(0)); R(7) = 0;
    R(3) = gm_u32(R(30) + FI_TEXT + 4);
    CR_SETBIT(ctx, 6, 0);                       /* (crclr: no float arguments) */
    BL(0x800B1A2Cu, hle_WriteBMGToTextBox__FPQ34nw4r3lyt7TextBoxPQ27dScript5Res_ciiie);
}
/* (by use: setOffset(character, power-up)) */
static void fi_setOffset(GM_CTX, gptr self, uint32_t chr, uint32_t pw) {
    R(6) = (uint32_t)((int32_t)chr * 28); R(0) = pw << 2; R(5) = 0x802F0000u; LF(0, F_ZERO); R(4) = 0x802F0000u;
    stfs(base, self + FI_OFFSET + 8, F(0)); R(5) = FI_OFFSET_Y; R(0) = R(0) + R(6); R(4) = FI_OFFSET_X;
    LF(1, R(5) + R(0)); LF(0, R(4) + R(0));
    stfs(base, self + FI_OFFSET, F(0)); stfs(base, self + FI_OFFSET + 4, F(1));
}
/* (by use: calcPos) over the player (its Yoshi's when riding), in layout coordinates */
static void fi_calcPos(GM_CTX, gptr self) {
    I2_FN(0x800B1A90u);
    gptr sp = gm_frame_sp;
    NV_R(29, self); R(3) = gm_u32(self + FI_PLAYER);
    BL(0x800B1AB4u, hle_getPlayer__9daPyMng_cFi);
    int none = CMPS(R(3), 0) == 0;
    NV_R(30, R(3));
    if (none) return;
    BL(0x800B1AC4u, hle_fn_8012DBE0);          /* (its Yoshi) */
    int yoshi = CMPS(R(3), 0) != 0;
    NV_R(31, R(3));
    gptr src;
    if (yoshi) {
        R(4) = gm_u32(R(31) + 5332); R(3) = R(29); R(5) = gm_u32(R(31) + 4240);
        ctx->lr = 0x800B1AE0u; fi_setOffset(GM_PASS, R(3), R(4), R(5));
        src = R(31) + 172;
    } else {
        R(4) = gm_u32(R(30) + 5332); R(3) = R(29); R(5) = gm_u32(R(30) + 4240);
        ctx->lr = 0x800B1B0Cu; fi_setOffset(GM_PASS, R(3), R(4), R(5));
        R(3) = gm_u32(R(29) + FI_FOLLOW);
        src = CMPS(R(3), 0) != 0 ? R(3) : R(30) + 172;
    }
    LF(2, src + 8); LF(1, src + 4); LF(0, src);
    stfs(base, sp + 28, F(0)); stfs(base, sp + 32, F(1)); stfs(base, sp + 36, F(2));
    LF(1, sp + 28); R(3) = sp + 28; LF(0, R(29) + FI_OFFSET); LF(2, sp + 32); FS(0, F(1) + F(0)); LF(1, sp + 36);
    stfs(base, sp + 28, F(0)); LF(0, R(29) + FI_OFFSET + 4); FS(0, F(2) + F(0)); stfs(base, sp + 32, F(0));
    LF(0, R(29) + FI_OFFSET + 8); FS(0, F(1) + F(0)); stfs(base, sp + 36, F(0));
    BL(0x800B1B84u, getGlbPosToLyt__8dGameComFR7mVec3_c_800B33D0);
    LF(1, sp + 32); LF(2, sp + 28); R(3) = gm_u32(R(29) + FI_ROOT); LF(0, F_ZERO);
    stfs(base, R(3) + 44, F(2)); stfs(base, R(3) + 48, F(1));
    stfs(base, sp + 8, F(2)); stfs(base, sp + 12, F(1)); stfs(base, sp + 16, F(2)); stfs(base, sp + 20, F(1)); stfs(base, sp + 24, F(0));
    stfs(base, R(3) + 52, F(0));
}
/* (by use: setColor) the player's colours: the bubble (the three pictures 0-2, two each), the
   text box's; the three tables made on first use */
static void fi_setColor(GM_CTX, gptr self) {
    I2_FN(0x800B1BD0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(FI_COLORS_INIT); NV_R(31, 0x80360000u); NV_R(29, self); R(0) = (uint32_t)(int8_t)R(0); CR0(ctx, R(0));
    NV_R(31, FI_COLORS);
    if (R(0) == 0) {
        R(6) = R(31); R(8) = 250; R(5) = 255; R(7) = 230; R(4) = 240; R(0) = 1;
        static const uint8_t c[16] = { 250, 230, 230, 255, 240, 255, 240, 255, 240, 250, 250, 255, 250, 250, 230, 255 };
        for (int i = 0; i < 16; i++) gm_set_u8(R(31) + i, c[i]);
        gm_set_u8(FI_COLORS_INIT, 1);
    }
    R(0) = gm_u8(FI_COLORS_INIT + 1); R(0) = (uint32_t)(int8_t)R(0); CR0(ctx, R(0));
    if (R(0) == 0) {
        R(10) = R(31) + 16; R(9) = 255; R(8) = 100; R(11) = 110; R(5) = 220; R(12) = 240; R(7) = 200; R(6) = 140; R(4) = 80; R(0) = 1;
        static const uint8_t c[16] = { 240, 110, 110, 255, 100, 200, 100, 255, 100, 140, 220, 255, 255, 220, 80, 255 };
        for (int i = 0; i < 16; i++) gm_set_u8(R(31) + 16 + i, c[i]);
        gm_set_u8(FI_COLORS_INIT + 1, 1);
    }
    R(0) = gm_u32(R(3) + FI_KIND); R(4) = 0x80350000u; R(5) = gm_u32(R(3) + FI_PLAYER); R(4) = PY_TYPE;
    int all = CMPS(R(0), 8) == 0;
    R(3) = R(5) << 2; R(3) = gm_u32(R(4) + R(3));
    if (all) { R(0) = gm_u8(ALT_MODE); if (CMPS(R(0), 0) == 0) R(3) = 0; }
    NV_R(30, R(3) << 2); R(4) = R(31); R(3) = R(31) + 16;
    NV_R(28, gm_u32(R(4) + R(30))); NV_R(27, gm_u32(R(3) + R(30))); NV_R(26, R(29)); NV_R(25, 0);
    for (;;) {
        static const struct { uint16_t o; uint8_t i, c; } s[4] = { { 20, 0, 28 }, { 16, 1, 28 }, { 12, 2, 27 }, { 8, 3, 27 } };
        static const uint32_t ra[4] = { 0x800B1D3Cu, 0x800B1D5Cu, 0x800B1D7Cu, 0x800B1D9Cu };
        for (int k = 0; k < 4; k++) {
            gm_set_u32(sp + s[k].o, R(s[k].c)); R(5) = sp + s[k].o; R(4) = s[k].i;
            R(3) = gm_u32(R(26) + FI_PIC);
            fk_vcall(GM_PASS, ra[k], R(3), 40);   /* (setVtxColor(i, colour)) */
        }
        NV_R(25, R(25) + 1); NV_R(26, R(26) + 4);
        if (CMPS(R(25), 3) > 0) break;
        GM_LOOP();
    }
    R(0) = gm_u8(FI_COLORS_INIT + 2); R(0) = (uint32_t)(int8_t)R(0); CR0(ctx, R(0));
    if (R(0) == 0) {
        R(8) = R(31) + 32; R(10) = 255; R(9) = 180; R(7) = 100; R(6) = 140; R(5) = 250; R(4) = 240; R(3) = 110; R(0) = 1;
        static const uint8_t c[16] = { 255, 180, 180, 255, 100, 255, 100, 255, 140, 250, 255, 255, 255, 240, 110, 255 };
        for (int i = 0; i < 16; i++) gm_set_u8(R(31) + 32 + i, c[i]);
        gm_set_u8(FI_COLORS_INIT + 2, 1);
    }
    R(3) = gm_u32(R(29) + FI_PIC_ARROW);
    fk_vcall(GM_PASS, 0x800B1E34u, R(3), 104);  /* (its material) */
    R(5) = R(31) + 32; R(11) = sp + 80; R(4) = R(5) + R(30); R(5) = gm_u8(R(5) + R(30)); R(0) = gm_u8(R(4) + 1);
    gm_set_u16(sp + 24, (uint16_t)R(5)); R(6) = gm_u8(R(4) + 2); gm_set_u16(sp + 26, (uint16_t)R(0)); R(5) = gm_u8(R(4) + 3);
    R(0) = gm_u32(sp + 24); gm_set_u32(sp + 32, R(0)); R(4) = (uint32_t)(int16_t)gm_u16(sp + 32);
    gm_set_u16(sp + 28, (uint16_t)R(6)); R(0) = (uint32_t)(int16_t)gm_u16(sp + 34); gm_set_u16(R(3) + 24, (uint16_t)R(4));
    gm_set_u16(sp + 30, (uint16_t)R(5)); R(4) = gm_u32(sp + 28); gm_set_u32(sp + 36, R(4)); gm_set_u16(R(3) + 26, (uint16_t)R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 36); gm_set_u16(R(3) + 28, (uint16_t)R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 38); gm_set_u16(R(3) + 30, (uint16_t)R(0));
}
/* (by use: setClip) the layout's clip box: the 4:3 picture's width (setClip's floats + flag) */
static void fi_setClip(GM_CTX, gptr self) {
    I2_FN(0x800B1EB0u);
    gptr sp = gm_frame_sp;
    LF(0, F_ZERO); R(0) = 0; NV_R(31, self);
    stfs(base, sp + 8, F(0)); stfs(base, sp + 12, F(0)); stfs(base, sp + 16, F(0)); stfs(base, sp + 20, F(0));
    gm_set_u8(sp + 24, 0);
    BL(0x800B1EE4u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFF; CR0(ctx, R(0));
    if (R(0) == 0) {
        R(4) = gm_u32(RENDER_P); R(3) = 0x43300000u; LF(0, R(31) + FI_SCREEN_H); R(0) = 1; R(4) = gm_u32(R(4));
        LF(1, R(31) + FI_SCREEN_W); R(4) = gm_u16(R(4) + 6); gm_set_u32(sp + 36, R(4)); ctx->f[5].u = ld64(base, D_U2F);
        gm_set_u32(sp + 32, R(3)); LF(3, R(31) + FI_SCREEN_H); ctx->f[4].u = ld64(base, sp + 32); stfs(base, sp + 20, F(0));
        FS(4, F(4) - ctx->f[5].d); LF(2, F_HALF); stfs(base, sp + 16, F(1)); FS(0, F(4) - F(3)); gm_set_u8(sp + 24, 1);
        FS(0, F(2) * F(0)); stfs(base, sp + 12, F(0));
    }
    LF(3, sp + 8); LF(2, sp + 12); LF(1, sp + 16); LF(0, sp + 20); R(0) = gm_u8(sp + 24);
    stfs(base, R(31) + FI_LAYOUT_CLIP, F(3)); stfs(base, R(31) + FI_LAYOUT_CLIP + 4, F(2));
    stfs(base, R(31) + FI_LAYOUT_CLIP + 8, F(1)); stfs(base, R(31) + FI_LAYOUT_CLIP + 12, F(0));
    gm_set_u8(R(31) + FI_LAYOUT_CLIP + 16, (uint8_t)R(0));
}
/* ---- the states */
static void fi_initStartWait(GM_CTX, gptr self) {
    GM_FN(0x800B2030u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    LF(0, F_ZERO); R(3) = gm_u32(self + FI_PIC_HAND); stfs(base, sp + 8, F(0));
    LF(1, R(3) + 52); LF(2, R(3) + 48); stfs(base, sp + 12, F(2)); stfs(base, R(3) + 44, F(0)); stfs(base, R(3) + 48, F(2));
    stfs(base, sp + 16, F(1)); stfs(base, R(3) + 52, F(1));
}
static void fi_execStartWait(GM_CTX, gptr self) {
    I2_FN(0x800B1FD0u);
    NV_R(31, self);
    ctx->lr = 0x800B1FE8u; fi_setColor(GM_PASS, self);
    fk_change(GM_PASS, 0x800B2004u, R(31), ST_ON_STAGE_START);
}
static void fi_finalStartWait(GM_CTX, gptr self) {
    I2_FN(0x800B1F80u);
    NV_R(31, self); R(3) = self + FI_LAYOUT; BL(0x800B1F9Cu, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(0) = 0; gm_set_u32(R(31) + FI_TIMER, 0); R(3) = R(31) + FI_LAYOUT; R(4) = 0; R(5) = 0;
    BL(0x800B1FB4u, hle_resetAnim__Q23m2d13EmbedLayout_cFib);
}
static void fi_initOnStageStart(GM_CTX, gptr self) { R(4) = gm_u32(self + FI_ANIM); R(3) = self + FI_LAYOUT; hle_enableLoopAnim__Q23m2d13EmbedLayout_cFi(ctx, base); }
static void fi_execOnStageStart(GM_CTX, gptr self) {
    I2_FN(0x800B2180u);
    R(4) = (uint32_t)-1; NV_R(31, self); R(3) = self + FI_LAYOUT;
    BL(0x800B21A0u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    fk_change(GM_PASS, 0x800B21C4u, R(31), ST_MOVE);
}
/* (finalize OnStageStart) shown; the hand picture moved by the hint's kind; the clip */
static void fi_finalOnStageStart(GM_CTX, gptr self) {
    I2_FN(0x800B2070u);
    gptr sp = gm_frame_sp;
    NV_R(31, self); R(5) = gm_u32(self + FI_ROOT); R(4) = gm_u32(self + FI_PIC_UPDOWN); R(0) = gm_u8(R(5) + 187);
    LF(0, R(4) + 52); LF(1, R(4) + 48); R(0) &= 0xFE; LF(2, R(4) + 44); R(0) |= 1;
    stfs(base, sp + 8, F(2)); gm_set_u8(R(5) + 187, (uint8_t)R(0)); R(0) = gm_u32(self + FI_KIND);
    stfs(base, sp + 12, F(1));
    int c17 = CMPS(R(0), 17);
    stfs(base, sp + 16, F(0));
    int which = 0;                              /* 0: neither, 1: the up-down one, 2: the tilt one */
    if (c17 < 0) {
        if (CMPS(R(0), 3) < 0) { if (CMPS(R(0), 0) >= 0) which = 1; }
        else if (CMPS(R(0), 9) >= 0) which = 1; else which = 2;
    } else {
        if (CMPS(R(0), 22) < 0) { if (CMPS(R(0), 19) >= 0) which = 1; else which = 2; }
    }
    if (which == 1) {
        R(6) = gm_u32(R(3) + FI_TEXT); R(4) = 0; R(5) = 0; R(3) = R(3) + FI_LAYOUT; fk_hide(GM_PASS, 6);
        BL(0x800B2114u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        LF(2, F_ZERO);
    } else if (which == 2) {
        R(6) = gm_u32(R(3) + FI_TEXT); R(4) = 1; R(5) = 0; R(3) = R(3) + FI_LAYOUT; fk_show(GM_PASS, 6);
        BL(0x800B2140u, hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib);
        LF(2, F_47);
    }
    ctx->f[0].d = frsp(F(2));
    R(4) = gm_u32(R(31) + FI_PIC_UPDOWN); LF(1, sp + 12); R(3) = R(31); stfs(base, R(4) + 44, F(0));
    LF(0, sp + 16); stfs(base, R(4) + 48, F(1)); stfs(base, sp + 8, F(2)); stfs(base, R(4) + 52, F(0));
    ctx->lr = 0x800B216Cu; fi_setClip(GM_PASS, R(3));
}
static void fi_initMove(GM_CTX, gptr self) {
    I2_FN(0x800B2370u);
    NV_R(31, self); R(4) = gm_u32(self + FI_ANIM); R(3) = self + FI_LAYOUT;
    BL(0x800B2390u, hle_fn_800C9490);           /* (the loop animation on) */
    R(0) = gm_u8(R(31) + FI_EXIT);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = 0x80310000u; R(5) = gm_u32(INFO_P); R(3) = SGI; R(0) = gm_u8(R(3) + 12);
    int mark = CMPS(R(0), 0) != 0;
    if (!mark) { R(0) = gm_u8(R(3) + 13); mark = CMPS(R(0), 0) != 0; }
    if (mark) {                                 /* (not 1-1: the hint seen) */
        R(3) = gm_u32(R(31) + FI_PLAYER); R(4) = 1; R(0) = gm_u32(R(31) + FI_KIND); R(3) = (uint32_t)((int32_t)R(3) * 22);
        R(3) = R(5) + R(3); R(3) = R(3) + R(0); gm_set_u8(R(3) + INFO_SEEN, 1);
    }
    R(0) = gm_u32(R(31) + FI_KIND);
    if (CMPS(R(0), 8) == 0) {                   /* (the one for all: seen by all four) */
        R(5) = R(5) + INFO_SEEN; R(4) = 1; gm_set_u8(R(5) + R(0), 1);
        for (uint32_t p = 1; p < 4; p++) { R(0) = gm_u32(R(31) + FI_KIND); R(3) = R(5) + R(0); gm_set_u8(R(3) + 22 * p, 1); }
    }
    R(0) = 0; gm_set_u8(R(31) + FI_EXIT, 0);
}
static uint32_t fi_world(GM_CTX) { (void)ctx; R(3) = 0x80310000u; R(3) = SGI; R(3) = gm_u8(R(3) + 12); return R(3); }
static uint32_t fi_level(GM_CTX) { (void)ctx; R(3) = 0x80310000u; R(3) = SGI; R(3) = gm_u8(R(3) + 13); return R(3); }
static void fi_execMove(GM_CTX, gptr self) {
    I2_FN(0x800B2230u);
    NV_R(30, self); R(4) = gm_u32(self + FI_TIMER); NV_R(31, gm_u32(INFO_P));
    if (CMPS(R(4), 0) != 0) { R(0) = gm_u32(self + FI_STEP); R(0) = R(4) + R(0); gm_set_u32(self + FI_TIMER, R(0)); }
    R(4) = gm_u32(self + FI_TIMER_SET);
    if (CMPS(R(4), 0) >= 0) { R(0) = (uint32_t)-1; gm_set_u32(self + FI_TIMER, R(4)); gm_set_u32(self + FI_STEP, R(0)); }
    R(0) = gm_u8(self + FI_EXIT);
    if (CMPS(R(0), 0) != 0) { R(0) = 0; gm_set_u32(self + FI_TIMER, 0); }
    R(0) = gm_u32(self + FI_KIND);
    if (CMPS(R(0), 1) == 0) {                   /* (in 1-1 the first hint stays until a time is set) */
        ctx->lr = 0x800B22A0u; fi_world(GM_PASS);
        R(0) = R(3) & 0xFF; CR0(ctx, R(0));
        if (R(0) == 0) {
            ctx->lr = 0x800B22ACu; fi_level(GM_PASS);
            R(0) = R(3) & 0xFF; CR0(ctx, R(0));
            if (R(0) == 0) {
                R(0) = gm_u32(R(30) + FI_TIMER_SET);
                if (CMPS(R(0), 0) < 0) return;
                R(0) = 0; gm_set_u32(R(30) + FI_TIMER, 0);
            }
        }
    }
    R(0) = gm_u32(R(30) + FI_TIMER_SET);
    if (CMPS(R(0), 0) >= 0) { R(0) = (uint32_t)-1; gm_set_u32(R(30) + FI_TIMER_SET, R(0)); }
    R(0) = gm_u32(R(30) + FI_TIMER); cr_cmp_s(ctx, 1, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 6)) return;
    R(0) = gm_u32(R(30) + FI_KIND);
    if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u8(R(30) + FI_EXIT);
        if (CMPS(R(0), 0) == 0 && CR_BIT(ctx, 6)) {
            R(0) = gm_u32(R(30) + FI_PLAYER); R(4) = 1; R(3) = R(31) + R(0); gm_set_u8(R(3) + INFO_2902, 1);
        }
    }
    fk_change(GM_PASS, 0x800B2330u, R(30), ST_EXIT);
}
static void fi_finalMove(GM_CTX, gptr self) {
    R(0) = gm_u32(self + FI_KIND); R(4) = 0x802F0000u; R(6) = gm_u32(self + FI_TIMER_SET); R(4) = FI_STEPS;
    R(0) <<= 2; R(5) = gm_u32(self + FI_TIME); R(0) = gm_u32(R(4) + R(0));
    int neg = CMPS(R(6), 0) < 0;
    gm_set_u32(self + FI_TIMER, R(5)); gm_set_u32(self + FI_STEP, R(0));
    if (neg) return;
    R(0) = (uint32_t)-1; gm_set_u32(self + FI_TIMER, R(6)); gm_set_u32(self + FI_STEP, R(0)); gm_set_u32(self + FI_TIMER_SET, R(0));
}
static void fi_initExit(GM_CTX, gptr self) {
    I2_FN(0x800B24B0u);
    NV_R(31, self);
    ctx->lr = 0x800B24C8u; fi_world(GM_PASS);
    R(0) = R(3) & 0xFF; CR0(ctx, R(0));
    int clr;
    if (R(0) == 0 && (ctx->lr = 0x800B24D4u, fi_level(GM_PASS), R(0) = R(3) & 0xFF, CR0(ctx, R(0)), R(0) == 0)) clr = 1;
    else { R(0) = gm_u32(R(31) + FI_TIMER_SET); clr = CMPS(R(0), 0) >= 0; }
    if (clr) { R(3) = gm_u32(INFO_P); R(4) = 0; R(0) = gm_u32(R(31) + FI_PLAYER); R(3) = R(3) + R(0); gm_set_u8(R(3) + INFO_2902, 0); }
    R(0) = 0; gm_set_u32(R(31) + FI_STEP, 0); R(3) = R(31) + FI_LAYOUT; gm_set_u8(R(31) + FI_ACTIVE, 0);
    BL(0x800B2528u, hle_disableAllAnimations__Q23m2d13EmbedLayout_cFv);
    R(3) = gm_u32(R(31) + FI_ROOT); fk_hide(GM_PASS, 3);
}
static void fi_execExit(GM_CTX, gptr self) {
    I2_FN(0x800B2450u);
    R(4) = (uint32_t)-1; NV_R(31, self); R(3) = self + FI_LAYOUT;
    BL(0x800B2470u, hle_isAnimOn__Q23m2d13EmbedLayout_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(0) = 0; gm_set_u32(R(31) + FI_FOLLOW, 0);
    R(4) = 0x80360000u; R(3) = R(31) + FI_STATE_MGR; R(12) = gm_u32(R(31) + FI_STATE_MGR); R(4) = ST_START_WAIT;
    R(12) = gm_u32(R(12) + VT_CHANGE_STATE); ctx->ctr = R(12); ctx->lr = 0x800B249Cu; ppc_call_indirect(ctx, base, ctx->ctr);
}
static void fi_finalExit(GM_CTX, gptr self) { R(4) = 6; R(5) = 0; R(3) = self + FI_LAYOUT; hle_enableNonLoopAnim__Q23m2d13EmbedLayout_cFib(ctx, base); }
/* (by use: set(player, kind)) a hint for the player (kind 8: player 1's), over it, its loop
   animation */
static void fi_set(GM_CTX, gptr self, uint32_t plr, uint32_t kind) {
    I2_FN(0x800B2550u);
    int all = CMPS(kind, 8) == 0;
    NV_R(31, self); NV_R(30, kind); NV_R(29, plr);
    if (all) NV_R(29, 1);
    R(3) = R(29); BL(0x800B2588u, hle_getPlayer__9daPyMng_cFi);
    int none = CMPS(R(3), 0) == 0;
    R(5) = R(3);
    if (none) return;
    R(0) = R(3) + 172; gm_set_u32(R(31) + FI_FOLLOW, R(0));
    R(3) = gm_u32(R(31) + FI_ROOT);
    int over = CMPU(R(30), 21) > 0;
    fk_hide(GM_PASS, 3);
    gm_set_u32(R(31) + FI_PLAYER, R(29)); gm_set_u32(R(31) + FI_KIND, R(30));
    if (!over) {
        static const uint8_t anim[22] = { 5, 4, 4, 2, 2, 2, 2, 2, 2, 4, 4, 5, 5, 5, 5, 5, 4, 2, 2, 4, 4, 5 };
        R(3) = 0x80310000u; R(0) = R(30) << 2; R(3) = FI_KIND_JUMP; R(3) = gm_u32(R(3) + R(0)); ctx->ctr = R(3);
        R(0) = anim[R(30)]; gm_set_u32(R(31) + FI_ANIM, R(0));
    }
    R(0) = 1; gm_set_u8(R(31) + FI_ACTIVE, 1); R(3) = R(31);
    R(4) = gm_u32(R(5) + 5332); R(5) = gm_u32(R(5) + 4240);
    ctx->lr = 0x800B26F0u; fi_setOffset(GM_PASS, R(3), R(4), R(5));
    R(0) = (uint32_t)-1; gm_set_u32(R(31) + FI_TIMER_SET, R(0));
}

/* ================================================================== dfukidashiManager_c */
static void fm_ctor(GM_CTX, gptr self);
static void fm_classInit(GM_CTX) {
    I2_FN(0x80156EA0u);
    R(3) = FM_SIZE; BL(0x80156EB4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) { ctx->lr = 0x80156EC0u; fm_ctor(GM_PASS, R(3)); }
}
static void fm_ctor(GM_CTX, gptr self) {
    I2_FN(0x80156ED0u);
    NV_R(31, self);
    BL(0x80156EE8u, __ct__7dBase_cFv_8006C420);
    R(4) = FM_VTABLE; R(3) = R(31) + FM_RES; gm_set_u32(R(31) + 96, R(4));
    BL(0x80156EFCu, hle_fn_80006AA0);
    R(4) = 0x800B0000u; R(5) = 0x800B0000u; R(3) = R(31) + FM_INFO; R(6) = FI_SIZE; R(4) = 0x800B14E0u; R(5) = 0x800B16E0u; R(7) = 4;
    BL(0x80156F1Cu, __construct_array_802DC9A0);
    gm_set_u32(FM_P, R(31)); R(3) = R(31);
}
static void fm_dtor(GM_CTX, gptr self, int32_t del) {
    I2_FN(0x80156F40u);
    int none = CMPS(self, 0) == 0;
    NV_R(31, (uint32_t)del); NV_R(30, self);
    if (!none) {
        R(0) = 0; R(4) = 0x800B0000u; gm_set_u32(FM_P, 0); R(4) = 0x800B16E0u; R(5) = FI_SIZE; R(6) = 4; R(3) = self + FM_INFO;
        BL(0x80156F84u, __destroy_arr_802DCA98);
        R(3) = R(30) + FM_RES; R(4) = (uint32_t)-1; BL(0x80156F90u, hle_fn_80006AF0);
        R(3) = R(30); R(4) = 0; BL(0x80156F9Cu, __dt__7dBase_cFv_8006C490);
        if (CMPS(R(31), 0) > 0) { R(3) = R(30); BL(0x80156FACu, hle__Z17FreeFromGameHeap1Pv); }
    }
    R(3) = R(30);
}
static uint32_t fm_create(GM_CTX, gptr self) {
    I2_FN(0x80156FD0u);
    R(4) = FM_ARC; NV_R(29, self); R(3) = self + FM_RES;
    BL(0x80156FFCu, hle_fn_80006BE0);
    if (CMPS(R(3), 0) == 0) { R(3) = 0; return R(3); }
    NV_R(31, R(29) + FM_INFO);
    for (NV_R(30, 0);;) {
        R(3) = R(31); R(4) = R(29) + FM_RES; ctx->lr = 0x80157020u; fi_create(GM_PASS, R(3), R(4));
        if (CMPS(R(3), 0) == 0) { R(3) = 0; return R(3); }
        NV_R(30, R(30) + 1); NV_R(31, R(31) + FI_SIZE);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 1; return R(3);
}
static uint32_t fm_execute(GM_CTX, gptr self) {
    I2_FN(0x80157060u);
    NV_R(30, self); R(3) = (uint32_t)-1;
    BL(0x80157080u, isGameStop__8dGameComFUl_800B3B50);
    if (CMPS(R(3), 0) != 0) { R(3) = 1; return R(3); }
    NV_R(31, R(30) + FM_INFO);
    for (NV_R(30, 0);;) {
        R(3) = R(31); ctx->lr = 0x801570A0u; fi_execute(GM_PASS, R(3));
        NV_R(30, R(30) + 1); NV_R(31, R(31) + FI_SIZE);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 1; return R(3);
}
static uint32_t fm_draw(GM_CTX, gptr self) {
    I2_FN(0x801570D0u);
    NV_R(31, self + FM_INFO);
    for (NV_R(30, 0);;) {
        R(3) = R(31); ctx->lr = 0x801570F4u; fi_draw(GM_PASS, R(3));
        NV_R(30, R(30) + 1); NV_R(31, R(31) + FI_SIZE);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 1; return R(3);
}
static uint32_t fm_doDelete(GM_CTX, gptr self) {
    I2_FN(0x80157120u);
    NV_R(30, self); R(3) = self + FM_RES;
    BL(0x80157140u, hle_fn_80006BF0);
    if (CMPS(R(3), 0) == 0) { R(3) = 0; return R(3); }
    NV_R(31, R(30) + FM_INFO);
    for (NV_R(30, 0);;) {
        R(3) = R(31); ctx->lr = 0x80157160u; fi_doDelete(GM_PASS, R(3));
        if (CMPS(R(3), 0) == 0) { R(3) = 0; return R(3); }
        NV_R(30, R(30) + 1); NV_R(31, R(31) + FI_SIZE);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = 1; return R(3);
}
/* (by use: set(i, player, kind)) */
static void fm_set(GM_CTX, gptr self, uint32_t i) {
    R(0) = (uint32_t)((int32_t)i * FI_SIZE); R(3) = self + R(0); R(3) += FM_INFO;
    fi_set(GM_PASS, R(3), R(4), R(5));          /* (a tail call) */
}
/* (by use: setTimer(player, kind, time)) the shown bubble of that player and hint: its time; and
   (by use: setExitTimer) the first such one's exit flag too */
static void fm_setExit(GM_CTX, gptr self, uint32_t plr, uint32_t kind, uint32_t t) {
    if (CMPS(kind, 8) == 0) R(4) = plr = 1;
    R(0) = 4; R(7) = self; R(8) = 0; ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u8(R(7) + FM_INFO + FI_ACTIVE);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(7) + FM_INFO + FI_KIND);
            if (CMPS(R(5), R(0)) == 0) {
                R(0) = gm_u32(R(7) + FM_INFO + FI_PLAYER);
                if (CMPS(R(4), R(0)) == 0) {
                    R(4) = (uint32_t)((int32_t)R(8) * FI_SIZE); R(0) = 1; R(3) = self + R(4);
                    gm_set_u32(R(3) + FM_INFO + FI_TIMER_SET, t); gm_set_u8(R(3) + FM_INFO + FI_EXIT, 1);
                    return;
                }
            }
        }
        R(7) += FI_SIZE; R(8) += 1;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
}
static void fm_setTimer(GM_CTX, gptr self, uint32_t plr, uint32_t kind, uint32_t t) {
    (void)plr;
    if (CMPS(kind, 8) == 0) R(4) = 1;
    for (uint32_t i = 0; i < 4; i++) {         /* (unrolled: no polls) */
        R(0) = gm_u8(R(3) + FM_INFO + FI_SIZE * i + FI_ACTIVE); R(7) = i;
        if (CMPS(R(0), 0) == 0) continue;
        R(0) = gm_u32(R(3) + FM_INFO + FI_SIZE * i + FI_KIND);
        if (CMPS(R(5), R(0)) != 0) continue;
        R(0) = gm_u32(R(3) + FM_INFO + FI_SIZE * i + FI_PLAYER);
        if (CMPS(R(4), R(0)) != 0) continue;
        R(0) = (uint32_t)((int32_t)R(7) * FI_SIZE); R(3) = R(3) + R(0);
        gm_set_u32(R(3) + FM_INFO + FI_TIMER_SET, t);
        return;
    }
}
/* (by use: setSeen(player, kind, on)) dInfo_c's flag */
static void fm_seen(GM_CTX, uint32_t kind, uint32_t on) {
    if (CMPS(kind, 8) == 0) R(4) = 1;
    if (CMPS(kind, 0) < 0) return;
    if (CMPS(kind, 22) >= 0) return;
    if (CMPS(R(4), 0) < 0) return;
    if (CMPS(R(4), 4) >= 0) return;
    R(0) = (uint32_t)((int32_t)R(4) * 22); R(3) = gm_u32(INFO_P); R(4) = on; R(0) = R(3) + R(0); R(3) = R(0) + kind;
    gm_set_u8(R(3) + INFO_SEEN, (uint8_t)on);
}

/* ================================================================== the info's state templates and static init */
static void fk_fwd(GM_CTX, uint32_t slot) {
    gptr m = R(3) + 24; R(12) = gm_u32(m); R(3) = m; R(12) = gm_u32(R(12) + slot); ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
static void fk_fct_build(GM_CTX) {
    I2_FN(0x800B2720u);
    NV_R(31, R(4)); NV_R(30, R(3)); R(3) = R(31);
    fk_vcall(GM_PASS, 0x800B2750u, R(31), 12);
    if (CMPS(R(3), 0) == 0) { gm_set_u32(R(30) + 12, R(31)); R(3) = R(30) + 4; }
    else R(3) = 0;
}
static void fk_exec_call(GM_CTX, uint32_t slot) {
    R(4) = R(3); R(3) = gm_u32(R(3) + 8); R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3)); R(12) = gm_u32(R(12) + slot); ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}
/* the four state IDs: each built (its name, its three member functions), registered for its
   destructor (the first one's loads interleave differently: a flag) */
static void fk_sinit_one(GM_CTX, gptr sp, uint32_t mp, uint32_t name, uint32_t id, uint32_t o, uint32_t ra_ct, uint32_t ra_reg, int first, int last) {
    R(3) = R(29) + mp; NV_R(27, gm_u32(R(29) + mp)); R(6) = R(29) + mp + 12; R(5) = R(29) + mp + 24;
    R(12) = gm_u32(R(3) + 4);
    if (first) { R(11) = gm_u32(R(3) + 8); R(4) = R(29) + name; R(10) = gm_u32(R(29) + mp + 12); R(3) = R(28) + id; }
    else { R(4) = R(29) + name; R(11) = gm_u32(R(3) + 8); R(3) = R(28) + id; R(10) = gm_u32(R(29) + mp + 12); }
    R(9) = gm_u32(R(6) + 4); R(8) = gm_u32(R(6) + 8); R(7) = gm_u32(R(29) + mp + 24); R(6) = gm_u32(R(5) + 4); R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + o, R(27)); gm_set_u32(sp + o + 4, R(12)); gm_set_u32(sp + o + 8, R(11));
    gm_set_u32(sp + o + 12, R(10)); gm_set_u32(sp + o + 16, R(9)); gm_set_u32(sp + o + 20, R(8));
    gm_set_u32(sp + o + 24, R(7)); gm_set_u32(sp + o + 28, R(6)); gm_set_u32(sp + o + 32, R(0));
    BL(ra_ct, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + id;
    if (first) { NV_R(30, 0x80310000u); NV_R(27, gm_u32(sp + o + 24)); NV_R(30, ST_ID_VT); R(12) = gm_u32(sp + o + 28); NV_R(31, 0x800B0000u); }
    if (!last) {
        if (!first) { NV_R(27, gm_u32(sp + o + 24)); R(12) = gm_u32(sp + o + 28); }
        R(4) = R(31) + 11312; R(11) = gm_u32(sp + o + 32); R(5) = R(28) + id - 16;
        R(10) = gm_u32(sp + o + 12); R(9) = gm_u32(sp + o + 16); R(8) = gm_u32(sp + o + 20);
        R(7) = gm_u32(sp + o); R(6) = gm_u32(sp + o + 4); R(0) = gm_u32(sp + o + 8);
        gm_set_u32(R(28) + id, R(30));
        gm_set_u32(R(3) + 12, R(27)); gm_set_u32(R(3) + 16, R(12)); gm_set_u32(R(3) + 20, R(11));
    } else {
        NV_R(29, gm_u32(sp + o + 24)); R(12) = gm_u32(sp + o + 28); R(7) = R(27);
        R(11) = gm_u32(sp + o + 32); R(4) = R(31) + 11312; R(10) = gm_u32(sp + o + 12);
        R(5) = R(28) + id - 16; R(9) = gm_u32(sp + o + 16); R(8) = gm_u32(sp + o + 20);
        R(6) = gm_u32(sp + o + 4); R(0) = gm_u32(sp + o + 8);
        gm_set_u32(R(28) + id, R(30));
        gm_set_u32(R(3) + 12, R(29)); gm_set_u32(R(3) + 16, R(12)); gm_set_u32(R(3) + 20, R(11));
    }
    gm_set_u32(R(3) + 24, R(10)); gm_set_u32(R(3) + 28, R(9)); gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7)); gm_set_u32(R(3) + 40, R(6)); gm_set_u32(R(3) + 44, R(0));
    BL(ra_reg, __register_global_object_802DC780);
}
static void fk_sinit(GM_CTX) {
    I2_FN(0x800B28F0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80310000u); NV_R(28, 0x80360000u); NV_R(29, FI_STRINGS); NV_R(28, ST_IDS);
    fk_sinit_one(GM_PASS, sp, 920, 1064, 64, 116, 0x800B2974u, 0x800B29DCu, 1, 0);
    fk_sinit_one(GM_PASS, sp, 956, 1100, 128, 80, 0x800B2A3Cu, 0x800B2A98u, 0, 0);
    fk_sinit_one(GM_PASS, sp, 992, 1140, 192, 44, 0x800B2AF8u, 0x800B2B54u, 0, 0);
    fk_sinit_one(GM_PASS, sp, 1028, 1172, 256, 8, 0x800B2BB4u, 0x800B2C10u, 0, 1);
    R(11) = sp + 176;
}

/* ================================================================== hle entry points
   Verified memory: the object. Left out of RT_GM_VERIFY: the constructors, create, draw and the
   destructors (run twice they double-list: the game stops), and the ones that start states,
   animations or write messages (they can't run twice the same way) - the strict A/B covers them. */
#define A(i) GM_ARG(i)
#define FM_MEM A(0), FM_SIZE
#define FI_MEM A(0), FI_SIZE
static void fk_selftest(GM_CTX);
GM_HLE_INT (fn_80156EA0, 0, 0)          { fm_classInit(GM_PASS); }
GM_HLE_INT (fn_80156ED0, 0, 0)          { fm_ctor(GM_PASS, A(0)); }
GM_HLE_INT (fn_80156F40, 0, 0)          { fm_dtor(GM_PASS, A(0), (int32_t)A(1)); }
GM_HLE_INT (fn_80156FD0, 0, 0)          { fk_selftest(GM_PASS); fm_create(GM_PASS, A(0)); }
/* RT_TEST_BUBBLE="frame,player,kind[;...]": a directed test - dGameCom::showFukidashi(player, kind)
   called at those frames from the manager's execute (before it, in the native and the PowerPC
   runs alike), the registers put back: no input reaches a bubble. Inert without the variable. */
static void fm_test(GM_CTX) {
    static const char *e RT_LOCAL; static int init RT_LOCAL, next RT_LOCAL;
    if (!init) { init = 1; e = getenv("RT_TEST_BUBBLE"); }
    if (!e) return;
    const char *q = e; int k = 0;
    for (; *q; k++) {
        unsigned long long f; int plr, kind, n = 0;
        if (sscanf(q, "%llu,%d,%d%n", &f, &plr, &kind, &n) != 3) return;
        if (k == next && g_frames_presented >= f) {
            const ppc_context keep = *ctx;
            GM_CALL(0x800B3600u, 2, (uint32_t)plr, (uint32_t)kind);
            *ctx = keep; next++;
            rt_log("test", "showFukidashi(%d, %d) at frame %llu", plr, kind, (unsigned long long)g_frames_presented);
            return;
        }
        q += n; if (*q == ';') q++;
    }
}
static void fn_80157060_native(ppc_context *ctx, uint8_t *base);
GM_HLE(fn_80157060) {                           /* (GM_HLE_INT's, with the test first) */
    fm_test(GM_PASS);
    if (gm_verifying()) { const gptr r_[] = { 0, 0 }; gm_verify("fn_80157060", ctx, base, fn_80157060_native, orig_fn_80157060, r_, 1, GMV_RET); }
    else fn_80157060_native(ctx, base);
}
static void fn_80157060_native(ppc_context *ctx, uint8_t *base) { fm_execute(GM_PASS, A(0)); }
GM_HLE_INT (fn_801570D0, 0, 0)          { fm_draw(GM_PASS, A(0)); }
GM_HLE_INT (fn_80157120, 0, 0)          { fm_doDelete(GM_PASS, A(0)); }
GM_HLE_VOID(fn_801571A0, 0, 0)          { fm_set(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_801571B0, FM_MEM)        { fm_setExit(GM_PASS, A(0), A(1), A(2), A(3)); }
GM_HLE_VOID(fn_80157220, FM_MEM)        { fm_setTimer(GM_PASS, A(0), A(1), A(2), A(3)); }
GM_HLE_VOID(fn_80157310, 0, 0)          { fm_seen(GM_PASS, A(2), 1); }
GM_HLE_VOID(fn_80157360, 0, 0)          { fm_seen(GM_PASS, A(2), 0); }
GM_HLE_INT (fn_800B14E0, 0, 0)          { fi_ctor(GM_PASS, A(0)); }
GM_HLE_INT (fn_800B1590, 0, 0)          { fi_dtor_plain(GM_PASS, 0x800B1590u); }
GM_HLE_INT (fn_800B15D0, 0, 0)          { fi_dtor_plain(GM_PASS, 0x800B15D0u); }
GM_HLE_INT (fn_800B1610, 0, 0)          { fi_dtor_smgr(GM_PASS, 0x800B1610u); }
GM_HLE_INT (fn_800B1670, 0, 0)          { fi_dtor_smgr(GM_PASS, 0x800B1670u); }
GM_HLE_INT (fn_800B16E0, 0, 0)          { fi_dtor(GM_PASS, A(0), (int32_t)A(1)); }
GM_HLE_INT (fn_800B1760, 0, 0)          { fi_create(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_800B1910, 0, 0)          { fi_execute(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B1980, 0, 0)          { fk_fwd(GM_PASS, 16); }
GM_HLE_VOID(fn_800B1990, 0, 0)          { fi_draw(GM_PASS, A(0)); }
GM_HLE_INT (fn_800B19B0, 0, 0)          { fi_doDelete(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B19C0, 0, 0)          { fi_setMessage(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B1A50, FI_MEM)        { fi_setOffset(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_VOID(fn_800B1A90, 0, 0)          { fi_calcPos(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B1BD0, 0, 0)          { fi_setColor(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B1EB0, FI_MEM)        { fi_setClip(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B1F80, 0, 0)          { fi_finalStartWait(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B1FD0, 0, 0)          { fi_execStartWait(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B2020, 0, 0)          { fk_fwd(GM_PASS, 24); }
GM_HLE_VOID(fn_800B2030, 0, 0)          { fi_initStartWait(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B2070, 0, 0)          { fi_finalOnStageStart(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B2180, 0, 0)          { fi_execOnStageStart(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B21E0, 0, 0)          { fi_initOnStageStart(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B21F0, FI_MEM)        { fi_finalMove(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B2230, 0, 0)          { fi_execMove(GM_PASS, A(0)); }
GM_HLE_INT (fn_800B2350, 0, 0)          { fi_world(GM_PASS); }
GM_HLE_INT (fn_800B2360, 0, 0)          { fi_level(GM_PASS); }
GM_HLE_VOID(fn_800B2370, 0, 0)          { fi_initMove(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B2440, 0, 0)          { fi_finalExit(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B2450, 0, 0)          { fi_execExit(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B24B0, 0, 0)          { fi_initExit(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800B2550, 0, 0)          { fi_set(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_INT (fn_800B2720, 0, 0)          { fk_fct_build(GM_PASS); }
GM_HLE_VOID(fn_800B2780, 0, 0)          { R(0) = 0; gm_set_u32(A(1), 0); }
GM_HLE_VOID(fn_800B2790, 0, 0)          { fk_exec_call(GM_PASS, 40); }
GM_HLE_VOID(fn_800B27B0, 0, 0)          { fk_exec_call(GM_PASS, 44); }
GM_HLE_VOID(fn_800B27D0, 0, 0)          { fk_exec_call(GM_PASS, 48); }
GM_HLE_VOID(fn_800B27F0, 0, 0)          { fk_fwd(GM_PASS, 12); }
GM_HLE_VOID(fn_800B2800, 0, 0)          { fk_fwd(GM_PASS, 20); }
GM_HLE_VOID(fn_800B2810, 0, 0)          { fk_fwd(GM_PASS, 28); }
GM_HLE_VOID(fn_800B2820, 0, 0)          { fk_fwd(GM_PASS, 32); }
GM_HLE_VOID(fn_800B2830, 0, 0)          { fk_fwd(GM_PASS, 36); }
GM_HLE_VOID(fn_800B2840, 0, 0)          { fk_fwd(GM_PASS, 40); }
GM_HLE_VOID(fn_800B2850, 0, 0)          { fk_fwd(GM_PASS, 44); }
GM_HLE_VOID(fn_800B28F0, 0, 0)          { fk_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=bubble)
   The manager's timers on a scratch manager (players / kinds / flags in range), the offsets and
   the timer's reset on a scratch bubble. */
#define FK_SCRATCH 0x80380000u
static const gm_test_t fk_tests[] = {
    GM_TEST(fn_801571B0, 0, "pkv"), GM_TEST(fn_80157220, 0, "pkv"),
    GM_TEST(fn_800B1A50, 0, "cw"), GM_TEST(fn_800B21F0, 0, ""),
};
static void fk_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < FM_SIZE; a += 4) gm_set_u32(FK_SCRATCH + a, gm_rand());
    for (uint32_t i = 0; i < 4; i++) {
        const gptr b = FK_SCRATCH + FM_INFO + FI_SIZE * i;
        gm_set_u8(b + FI_ACTIVE, (uint8_t)(gm_rand() & 1)); gm_set_u32(b + FI_KIND, gm_rand() % 22);
        gm_set_u32(b + FI_PLAYER, gm_rand() % 4); gm_set_u32(b + FI_TIMER_SET, gm_rand() % 3 - 1);
    }
    gm_set_u32(FK_SCRATCH + FI_KIND, gm_rand() % 22); gm_set_u32(FK_SCRATCH + FI_TIMER_SET, gm_rand() % 3 - 1);
}
static uint32_t fk_arg(char k) {
    if (k == 'p') return gm_rand() % 4;
    if (k == 'k') return gm_rand() % 22;
    if (k == 'v') return gm_rand() % 600;
    if (k == 'c') return gm_rand() % 4;
    if (k == 'w') return gm_rand() % 7;
    return 0xDEADBEEFu;
}
static void fk_selftest(GM_CTX) {
    if (!gm_selftest_wanted("bubble")) return;
    const gptr r[] = { FK_SCRATCH, FM_SIZE };
    const gm_selftest_t t = { "bubble", fk_tests, (int)(sizeof fk_tests / sizeof *fk_tests), 300, r, 1, fk_randomize, fk_arg };
    gm_selftest(GM_PASS, &t);
}
