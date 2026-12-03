/* gm_mj2d.c - dMj2dGame_c (one save slot's game data) and dMj2dHeader_c (the save file's header):
 * the game's own classes (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6 - redone on the game's
 * code after the 8-player module, whose versions had another layout, was removed).
 *
 * Both are plain data with accessors. dMj2dGame_c is 0x980 bytes, the save revision 14.0; the field
 * names are NSMBW-Decomp's / the module's (d_mj2d_game.hpp), the offsets checked against the
 * recompiled code. Arrays by player are 4 long, by world 10 (the world map's nine and World 9's
 * "world 10" slot), by stage 42.
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1): the accessors are leaves that leave r0 / r3-r7 as
 * the PowerPC code does (the address arithmetic in r3, the masked value in r0); the framed ones
 * push the PowerPC frame with its prologue replayed and hold r27-r31 as it does at each call. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (no variables; the convention for game code) */

/* ---- dMj2dGame_c */
#define MJ_REVISION         0       /* u8 major (14), u8 minor (0) */
#define MJ_GAME_COMPLETION  2       /* u8 GAME_COMPLETION_e: 1 the slot is empty, 0x40 the Super Guide offered */
#define MJ_IBARA_NOW        6       /* u8: the world map's vine (ibara) shuffle counter */
#define MJ_STOCK_ITEM       9       /* u8 [7]: the stocked items, 99 each at most */
#define MJ_START_KINOKO     16      /* u8 [10]: START_KINOKO_KIND_e per world (the Toad house kind) */
#define MJ_CONTINUE         26      /* s8 [4]: mPlayerContinue */
#define MJ_COIN             30      /* s8 [4]: mPlayerCoin */
#define MJ_LIFE             34      /* u8 [4]: mPlayerLife */
#define MJ_CREATE_ITEM      38      /* u8 [4]: PLAYER_CREATE_ITEM_e (bit 0 only kept) */
#define MJ_CHARACTER        42      /* u8 [4]: PLAYER_TYPE_e */
#define MJ_POWERUP          46      /* u8 [4]: PLAYER_MODE_e */
#define MJ_WORLD_COMPLETION 50      /* u8 [10]: WORLD_COMPLETION_e flags */
#define MJ_ENEMY_REVIVAL    60      /* u8 [10][4] */
#define MJ_STAFFROLL_HI     102     /* u16: the staff roll's high score */
#define MJ_SCORE            104     /* u32 */
#define MJ_COURSE           108     /* u32 [10][42]: COURSE_COMPLETION_e (bits 0-2 the star coins, 0x10 / 0x20 the goals ...) */
#define MJ_COURSE_WORLD     168     /*   (42 * 4 bytes a world) */
#define MJ_OTEHON           1788    /* u8 [...]: a hint movie bought, a byte each */
#define MJ_KINOPIO_COURSE   1858    /* u8 [10]: STAGE_e of the world's rescue-Toad course (42: none) */
#define MJ_ENEMY_SCENE      1868    /* u8 [10][4]: the world map enemies' scene */
#define MJ_ENEMY_POS_INDEX  1908    /* u8 [10][4]: their path position (255: unset) */
#define MJ_ENEMY_WALK_DIR   1948    /* u8 [10][4]: PATH_DIRECTION_e (2) */
#define MJ_DEATH_COUNT      1988    /* u8 [10][42]: deaths per course (for the Super Guide) */
#define MJ_DEATH_SWITCH     2408    /* u8: World 3-4's deaths with the world map's switch on */
#define MJ_SIZE             2432
#define MJ_REV_MAJOR        14
#define STAGE_COUNT         42
#define STAGE_RESCUE        38      /* (initialize: the rescue-Toad course's two goals set in worlds 1-9) */
#define COURSE_GOALS        0x30
#define COMPLETION_EMPTY    0x01
#define COMPLETION_GUIDE    0x40
#define GUIDE_DEATHS        8       /* deaths in a course of worlds 1-8 that offer the Super Guide */
#define GUIDE_STAGE_MAX     23      /*   in a regular course (or stage 37) */
#define GUIDE_STAGE_ALSO    37
#define SWITCH_WORLD        2       /* World 3 ... */
#define SWITCH_STAGE        3       /*   ... 3-4: its own count with the switch on */
#define DEFAULT_TYPES       0x802F1150u /* s32[4] dMj2dGame_c::scDefaultPlayerTypes: 0, 1, 3, 2 */
/* ---- dMj2dHeader_c */
#define MH_GAME_ID          0       /* char [4]: "SMNE" (the disc's ID, from GAME_ID_P) */
#define MH_REVISION         4       /* u8 major (14), u8 minor (0) */
#define MH_LAST_SELECTED    6       /* u8: the file last played */
#define MH_PLAY_COUNT       8       /* u16 [10][42]: plays per course, normal mode */
#define MH_PLAY_COUNT_FREE  848     /* u16 [10][42]: ... in Free Mode */
#define MH_WORLD_STRIDE     84      /*   (42 * 2 bytes a world) */
#define MH_UNLOCKED         1688    /* u16: a bit per world (by use: Free Mode / Coin Battle worlds opened) */
#define MH_SIZE             1696
#define GAME_ID_P           0x80427C60u /* (r13 - 31264) the 4-letter game ID */
#define A_MEMSET            0x800046B4u

static gptr course_word(GM_CTX, gptr self, int32_t world, uint32_t stage) {   /* &mCourseCompletion[world][stage], as the code computes it */
    R(4) = (uint32_t)(world * MJ_COURSE_WORLD); R(0) = stage << 2; R(3) = self + R(4); R(3) = R(3) + R(0);
    return R(3);
}

/* ================================================================== dMj2dGame_c: by player, by world */
/* the u8 / s8 arrays by index: r3 = self + index, then the byte (setX(index, v) / getX(index)) */
static void mj_set8(GM_CTX, gptr self, uint32_t i, uint32_t field, uint32_t v) { R(3) = self + i; gm_set_u8(R(3) + field, (uint8_t)v); }
static uint32_t mj_get8(GM_CTX, gptr self, uint32_t i, uint32_t field) { R(3) = self + i; R(3) = gm_u8(R(3) + field); return R(3); }
static int32_t mj_get8s(GM_CTX, gptr self, uint32_t i, uint32_t field) { R(3) = self + i; R(0) = gm_u8(R(3) + field); R(3) = (uint32_t)(int8_t)R(0); return (int32_t)R(3); }
/* setCreateItem / getCreateItem: only bit 0 */
static void mj_setCreateItem(GM_CTX, gptr self, uint32_t p, uint32_t v) { R(3) = self + p; R(0) = v & 1; gm_set_u8(R(3) + MJ_CREATE_ITEM, (uint8_t)R(0)); }
static uint32_t mj_getCreateItem(GM_CTX, gptr self, uint32_t p) { R(3) = self + p; R(0) = gm_u8(R(3) + MJ_CREATE_ITEM); R(3) = R(0) & 1; return R(3); }
/* setStockItemNum(item, n): at most 99 */
static void mj_setStockItemNum(GM_CTX, gptr self, uint32_t item, uint32_t n) {
    R(0) = (uint32_t)(int8_t)n;
    if (CMPS(R(0), 99) > 0) n = 99;
    R(5) = n; R(3) = self + item; gm_set_u8(R(3) + MJ_STOCK_ITEM, (uint8_t)n);
}
/* the world's completion flags: test (r5 & flags), set, clear */
static uint32_t mj_isWorldDataFlag(GM_CTX, gptr self, uint32_t w, uint32_t f) { R(3) = self + w; R(0) = gm_u8(R(3) + MJ_WORLD_COMPLETION); R(3) = f & R(0); return R(3); }
static void mj_onWorldDataFlag(GM_CTX, gptr self, uint32_t w, uint32_t f) { R(3) = self + w; R(0) = gm_u8(R(3) + MJ_WORLD_COMPLETION) | f; gm_set_u8(R(3) + MJ_WORLD_COMPLETION, (uint8_t)R(0)); }
static void mj_offWorldDataFlag(GM_CTX, gptr self, uint32_t w, uint32_t f) {
    R(4) = self + w; R(0) = ~f; R(3) = gm_u8(R(4) + MJ_WORLD_COMPLETION);
    R(0) &= 0xFF; R(0) = R(3) & R(0); gm_set_u8(R(4) + MJ_WORLD_COMPLETION, (uint8_t)R(0));
}
/* the u8 arrays [world][4]: r3 = self + world * 4 + n */
static gptr wn(GM_CTX, gptr self, uint32_t w, uint32_t n) { R(0) = w << 2; R(0) = self + R(0); R(3) = R(0) + n; return R(3); }
static void mj_setWN(GM_CTX, gptr self, uint32_t w, uint32_t n, uint32_t field, uint32_t v) { gm_set_u8(wn(GM_PASS, self, w, n) + field, (uint8_t)v); }
static uint32_t mj_getWN(GM_CTX, gptr self, uint32_t w, uint32_t n, uint32_t field) { R(3) = gm_u8(wn(GM_PASS, self, w, n) + field); return R(3); }

/* ================================================================== score, hint movies */
static void mj_setScore(GM_CTX, gptr self, uint32_t s) { gm_set_u32(self + MJ_SCORE, s); }
static uint32_t mj_getScore(GM_CTX, gptr self) { R(3) = gm_u32(self + MJ_SCORE); return R(3); }
/* setStaffCreditHighScore(score): only a better one */
static void mj_setStaffCreditHighScore(GM_CTX, gptr self, uint32_t s) {
    R(0) = gm_u16(self + MJ_STAFFROLL_HI);
    if (CMPU(R(0), s) < 0) gm_set_u16(self + MJ_STAFFROLL_HI, (uint16_t)s);
}
static uint32_t mj_getStaffCreditHighScore(GM_CTX, gptr self) { R(3) = gm_u16(self + MJ_STAFFROLL_HI); return R(3); }
static void mj_setOtehonMenuOpenFlag(GM_CTX, gptr self, uint32_t i) { R(3) = self + i; R(0) = 1; gm_set_u8(R(3) + MJ_OTEHON, 1); }
static uint32_t mj_isOtehonMenuOpenFlag(GM_CTX, gptr self, uint32_t i) {
    R(3) = self + i; R(3) = gm_u8(R(3) + MJ_OTEHON);
    R(0) = (uint32_t)-(int32_t)R(3); R(0) |= R(3); R(3) = (R(0) >> 31) & 1;
    return R(3);
}

/* ================================================================== courses */
/* SaveBlock::GetLevelCondition / Check / Set / Unset (world, stage[, flags]) - the module's names */
static uint32_t mj_getCourseDataFlag(GM_CTX, gptr self, int32_t w, uint32_t s) { R(3) = gm_u32(course_word(GM_PASS, self, w, s) + MJ_COURSE); return R(3); }
static uint32_t mj_isCourseDataFlag(GM_CTX, gptr self, int32_t w, uint32_t s, uint32_t f) {
    R(0) = gm_u32(course_word(GM_PASS, self, w, s) + MJ_COURSE);
    R(3) = f & R(0); R(0) = (uint32_t)-(int32_t)R(3); R(0) |= R(3); R(3) = (R(0) >> 31) & 1;
    return R(3);
}
static void mj_onCourseDataFlag(GM_CTX, gptr self, int32_t w, uint32_t s, uint32_t f) {
    gptr a = course_word(GM_PASS, self, w, s);
    R(0) = gm_u32(a + MJ_COURSE) | f; gm_set_u32(a + MJ_COURSE, R(0));
}
static void mj_offCourseDataFlag(GM_CTX, gptr self, int32_t w, uint32_t s, uint32_t f) {
    gptr a = course_word(GM_PASS, self, w, s);
    R(0) = gm_u32(a + MJ_COURSE) & ~f; gm_set_u32(a + MJ_COURSE, R(0));
}
/* (by use: onCourseFlagLow(world, stage, x, flags): only the three star-coin bits; a tail call) */
static void mj_onCollectCoin(GM_CTX, gptr self, int32_t w, uint32_t s, uint32_t f) { R(6) = f & 7; mj_onCourseDataFlag(GM_PASS, self, w, s, R(6)); }
/* isCollectCoin(world, stage, n): star coin n (bit n) */
static uint32_t mj_isCollectCoin(GM_CTX, gptr self, int32_t w, uint32_t s, uint32_t n) {
    R(4) = (uint32_t)(w * MJ_COURSE_WORLD); R(0) = s << 2; R(7) = 1;
    R(3) = self + R(4); R(5) = i2_bit(n); R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + MJ_COURSE); R(0) = R(5) & R(0); R(3) = R(0) & 0xFF;
    return R(3);
}
/* getCollectCoinNum(world): the star coins of the world's 42 courses */
static uint32_t mj_getCollectCoinNum(GM_CTX, gptr self, uint32_t w) {
    I2_FN(0x800CE190u);
    gptr sp = gm_frame_sp;
    NV_R(27, self); NV_R(28, w); NV_R(31, 0); NV_R(30, 0);
    for (;;) {
        for (NV_R(29, 0);;) {
            R(3) = R(27); R(4) = R(28); R(5) = R(30); R(6) = R(29);
            ctx->lr = 0x800CE1CCu; mj_isCollectCoin(GM_PASS, R(3), (int32_t)R(4), R(5), R(6));
            R(0) = R(3) & 0xFF; CR0(ctx, R(0));
            if (R(0)) NV_R(31, R(31) + 1);
            NV_R(29, R(29) + 1);
            if (CMPU(R(29), 3) >= 0) break;
            GM_LOOP();
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), STAGE_COUNT) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32; R(3) = R(31);
    return R(3);
}
/* setDeathCount(world, stage, switchOn, n): eight deaths or more in a course of worlds 1-8 (a
   regular one, or stage 37) offer the Super Guide; World 3-4 with the switch on counts apart */
static void mj_setDeathCount(GM_CTX, gptr self, int32_t w, int32_t s, uint32_t sw, uint32_t n) {
    if (CMPU(n, GUIDE_DEATHS) >= 0 && CMPS(w, 8) < 0 && (CMPS(s, GUIDE_STAGE_MAX) <= 0 || CMPS(s, GUIDE_STAGE_ALSO) == 0)) {
        R(0) = gm_u8(self + MJ_GAME_COMPLETION) | COMPLETION_GUIDE; gm_set_u8(self + MJ_GAME_COMPLETION, (uint8_t)R(0));
    }
    if (CMPS(sw, 0) != 0 && CMPS(w, SWITCH_WORLD) == 0 && CMPS(s, SWITCH_STAGE) == 0) {
        R(4) = n; gm_set_u8(self + MJ_DEATH_SWITCH, (uint8_t)n);
        return;
    }
    R(0) = (uint32_t)(w * STAGE_COUNT); R(0) = self + R(0); R(3) = R(0) + (uint32_t)s;
    gm_set_u8(R(3) + MJ_DEATH_COUNT, (uint8_t)n);
}
static uint32_t mj_getDeathCountSwitch(GM_CTX, gptr self) { R(3) = gm_u8(self + MJ_DEATH_SWITCH); return R(3); }

/* ================================================================== a new slot */
/* initialize: all zero, revision 14.0, empty; the rescue courses' goals open in worlds 1-9; the
   four players as Mario, Luigi, the Toads, small, 5 lives; no rescue Toad, the map enemies unset;
   the vine counter at 2 */
static void mj_initialize(GM_CTX, gptr self) {
    I2_FN(0x800CDED0u);
    R(4) = 0; R(5) = MJ_SIZE; NV_R(29, self);
    BL(0x800CDEF8u, memset_800046B4);
    R(0) = gm_u8(R(29) + MJ_GAME_COMPLETION); R(4) = MJ_REV_MAJOR; R(3) = 0;
    gm_set_u8(R(29) + MJ_REVISION, MJ_REV_MAJOR);
    R(0) |= COMPLETION_EMPTY; NV_R(31, 0);
    gm_set_u8(R(29) + MJ_REVISION + 1, 0); gm_set_u8(R(29) + MJ_GAME_COMPLETION, (uint8_t)R(0));
    for (;;) {                                  /* (worlds 0-8: while w <= 8) */
        R(3) = R(29); R(4) = R(31); R(5) = STAGE_RESCUE; R(6) = COURSE_GOALS;
        ctx->lr = 0x800CDF2Cu; mj_onCourseDataFlag(GM_PASS, R(3), (int32_t)R(4), R(5), R(6));
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 8) > 0) break;
        GM_LOOP();
    }
    NV_R(31, DEFAULT_TYPES);
    for (NV_R(30, 0);;) {
        R(5) = gm_u32(R(31)); R(3) = R(29); R(4) = R(30);
        ctx->lr = 0x800CDF54u; mj_set8(GM_PASS, R(3), R(4), MJ_CHARACTER, R(5));
        R(3) = R(29); R(4) = R(30); R(5) = 0;
        ctx->lr = 0x800CDF64u; mj_set8(GM_PASS, R(3), R(4), MJ_POWERUP, R(5));
        R(3) = R(29); R(4) = R(30); R(5) = 5;
        ctx->lr = 0x800CDF74u; mj_set8(GM_PASS, R(3), R(4), MJ_LIFE, R(5));
        R(3) = R(29); R(4) = R(30); R(5) = 0;
        ctx->lr = 0x800CDF84u; mj_setCreateItem(GM_PASS, R(3), R(4), R(5));
        NV_R(30, R(30) + 1); NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
    for (NV_R(30, 0);;) {
        R(3) = R(29); R(4) = R(30); R(5) = STAGE_COUNT;
        ctx->lr = 0x800CDFA8u; mj_set8(GM_PASS, R(3), R(4), MJ_KINOPIO_COURSE, R(5));
        for (NV_R(31, 0);;) {
            R(3) = R(29); R(4) = R(30); R(5) = R(31); R(6) = 255;
            ctx->lr = 0x800CDFC0u; mj_setWN(GM_PASS, R(3), R(4), R(5), MJ_ENEMY_POS_INDEX, R(6));
            R(3) = R(29); R(4) = R(30); R(5) = R(31); R(6) = 2;
            ctx->lr = 0x800CDFD4u; mj_setWN(GM_PASS, R(3), R(4), R(5), MJ_ENEMY_WALK_DIR, R(6));
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 4) >= 0) break;
            GM_LOOP();
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 10) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(29); R(4) = 2;
    ctx->lr = 0x800CDFF8u; gm_set_u8(R(3) + MJ_IBARA_NOW, (uint8_t)R(4));
}
/* versionUpdate: a slot of another revision starts over */
static void mj_versionUpdate(GM_CTX, gptr self) {
    I2_FN(0x800CE020u);
    NV_R(31, self);
    R(0) = gm_u8(self + MJ_REVISION);
    if (CMPU(R(0), MJ_REV_MAJOR) != 0) { ctx->lr = 0x800CE044u; mj_initialize(GM_PASS, self); }
    R(0) = MJ_REV_MAJOR; gm_set_u8(R(31) + MJ_REVISION, MJ_REV_MAJOR);
}

/* ================================================================== dMj2dHeader_c */
/* initialize: all zero, the game ID, revision 14.0 */
static void mh_initialize(GM_CTX, gptr self) {
    I2_FN(0x800CE580u);
    R(4) = 0; R(5) = MH_SIZE; NV_R(31, self);
    BL(0x800CE5A0u, memset_800046B4);
    R(0) = gm_u8(GAME_ID_P); R(5) = GAME_ID_P;
    gm_set_u8(R(31) + MH_GAME_ID, (uint8_t)R(0));
    R(3) = MJ_REV_MAJOR; R(0) = 0;
    for (uint32_t i = 1; i < 4; i++) { R(4) = gm_u8(GAME_ID_P + i); gm_set_u8(R(31) + MH_GAME_ID + i, (uint8_t)R(4)); }
    gm_set_u8(R(31) + MH_REVISION, MJ_REV_MAJOR); gm_set_u8(R(31) + MH_REVISION + 1, 0);
}
static void mh_versionUpdate(GM_CTX, gptr self) {
    I2_FN(0x800CE6C0u);
    NV_R(31, self);
    R(0) = gm_u8(self + MH_REVISION);
    if (CMPU(R(0), MJ_REV_MAJOR) != 0) { ctx->lr = 0x800CE6E4u; mh_initialize(GM_PASS, self); }
    R(0) = MJ_REV_MAJOR; gm_set_u8(R(31) + MH_REVISION, MJ_REV_MAJOR);
}
/* the play counts: u16 [world][stage] */
static gptr mh_count(GM_CTX, gptr self, int32_t w, uint32_t s) {
    R(4) = (uint32_t)(w * MH_WORLD_STRIDE); R(0) = s << 1; R(3) = self + R(4); R(3) = R(3) + R(0);
    return R(3);
}
static uint32_t mh_getPlayCount(GM_CTX, gptr self, int32_t w, uint32_t s, uint32_t field) { R(3) = gm_u16(mh_count(GM_PASS, self, w, s) + field); return R(3); }
static void mh_setPlayCount(GM_CTX, gptr self, int32_t w, uint32_t s, uint32_t field, uint32_t n) { gm_set_u16(mh_count(GM_PASS, self, w, s) + field, (uint16_t)n); }
/* the worlds opened: a bit each */
static void mh_onUnlocked(GM_CTX, gptr self, uint32_t w) {
    R(0) = 1; R(5) = gm_u16(self + MH_UNLOCKED);
    R(0) = i2_bit(w) & 0xFFFF; R(0) = R(5) | R(0);
    gm_set_u16(self + MH_UNLOCKED, (uint16_t)R(0));
}
static uint32_t mh_isUnlocked(GM_CTX, gptr self, uint32_t w) {
    R(0) = 1; R(3) = gm_u16(self + MH_UNLOCKED);
    R(0) = i2_bit(w); R(3) = R(3) & R(0);
    R(0) = (uint32_t)-(int32_t)R(3); R(0) |= R(3); R(3) = (R(0) >> 31) & 1;
    return R(3);
}

/* ================================================================== hle entry points
   Verified memory: the object (r3). The slot is 0x980 bytes, the header 0x6A0. */
#define A(i) GM_ARG(i)
#define SLOT A(0), MJ_SIZE
#define HEAD A(0), MH_SIZE
static void mj_selftest(GM_CTX);
GM_HLE_VOID(fn_800CDED0, SLOT)          { mj_selftest(GM_PASS); mj_initialize(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800CE020, SLOT)          { mj_versionUpdate(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800CE060, SLOT)          { mj_set8(GM_PASS, A(0), A(1), MJ_CHARACTER, A(2)); }        /* setPlrID */
GM_HLE_INT (fn_800CE070, SLOT)          { mj_get8(GM_PASS, A(0), A(1), MJ_CHARACTER); }              /* getPlrID */
GM_HLE_VOID(fn_800CE080, SLOT)          { mj_set8(GM_PASS, A(0), A(1), MJ_POWERUP, A(2)); }          /* setPlrMode */
GM_HLE_INT (fn_800CE090, SLOT)          { mj_get8(GM_PASS, A(0), A(1), MJ_POWERUP); }                /* getPlrMode */
GM_HLE_VOID(fn_800CE0A0, SLOT)          { mj_set8(GM_PASS, A(0), A(1), MJ_LIFE, A(2)); }             /* setRest */
GM_HLE_INT (fn_800CE0B0, SLOT)          { mj_get8(GM_PASS, A(0), A(1), MJ_LIFE); }                   /* getRest */
GM_HLE_VOID(fn_800CE0C0, SLOT)          { mj_setCreateItem(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_INT (fn_800CE0D0, SLOT)          { mj_getCreateItem(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_800CE0E0, SLOT)          { mj_set8(GM_PASS, A(0), A(1), MJ_COIN, A(2)); }             /* setCoin */
GM_HLE_INT (fn_800CE0F0, SLOT)          { mj_get8s(GM_PASS, A(0), A(1), MJ_COIN); }                  /* getCoin */
GM_HLE_VOID(fn_800CE100, SLOT)          { mj_setScore(GM_PASS, A(0), A(1)); }
GM_HLE_INT (fn_800CE110, SLOT)          { mj_getScore(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800CE120, SLOT)          { mj_setStaffCreditHighScore(GM_PASS, A(0), A(1)); }
GM_HLE_INT (fn_800CE140, SLOT)          { mj_getStaffCreditHighScore(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800CE150, SLOT)          { mj_setOtehonMenuOpenFlag(GM_PASS, A(0), A(1)); }
GM_HLE_INT (fn_800CE160, SLOT)          { mj_isOtehonMenuOpenFlag(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_800CE180, SLOT)          { mj_onCollectCoin(GM_PASS, A(0), (int32_t)A(1), A(2), A(3)); }
GM_HLE_INT (fn_800CE190, SLOT)          { mj_getCollectCoinNum(GM_PASS, A(0), A(1)); }
GM_HLE_INT (fn_800CE210, SLOT)          { mj_isCollectCoin(GM_PASS, A(0), (int32_t)A(1), A(2), A(3)); }
GM_HLE_VOID(fn_800CE240, SLOT)          { mj_set8(GM_PASS, A(0), A(1), MJ_START_KINOKO, A(2)); }     /* setStartKinokoKind */
GM_HLE_INT (fn_800CE250, SLOT)          { mj_get8(GM_PASS, A(0), A(1), MJ_START_KINOKO); }
GM_HLE_VOID(fn_800CE260, SLOT)          { mj_setDeathCount(GM_PASS, A(0), (int32_t)A(1), (int32_t)A(2), A(3), A(4)); }
GM_HLE_INT (fn_800CE300, SLOT)          { mj_getDeathCountSwitch(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800CE310, SLOT)          { mj_set8(GM_PASS, A(0), A(1), MJ_CONTINUE, A(2)); }         /* setContinue */
GM_HLE_INT (fn_800CE320, SLOT)          { mj_get8s(GM_PASS, A(0), A(1), MJ_CONTINUE); }              /* getContinue */
GM_HLE_VOID(fn_800CE330, SLOT)          { mj_setStockItemNum(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_INT (fn_800CE350, SLOT)          { mj_isWorldDataFlag(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_VOID(fn_800CE360, SLOT)          { mj_onWorldDataFlag(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_VOID(fn_800CE380, SLOT)          { mj_offWorldDataFlag(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_INT (_ZN9SaveBlock17GetLevelConditionEii, SLOT)   { mj_getCourseDataFlag(GM_PASS, A(0), (int32_t)A(1), A(2)); }
GM_HLE_INT (CheckLevelCondition__9SaveBlockFiii, SLOT)   { mj_isCourseDataFlag(GM_PASS, A(0), (int32_t)A(1), A(2), A(3)); }
GM_HLE_VOID(SetLevelCondition__9SaveBlockFiii, SLOT)     { mj_onCourseDataFlag(GM_PASS, A(0), (int32_t)A(1), A(2), A(3)); }
GM_HLE_VOID(UnsetLevelCondition__9SaveBlockFiii, SLOT)   { mj_offCourseDataFlag(GM_PASS, A(0), (int32_t)A(1), A(2), A(3)); }
GM_HLE_VOID(fn_800CE430, SLOT)          { mj_setWN(GM_PASS, A(0), A(1), A(2), MJ_ENEMY_REVIVAL, A(3)); }
GM_HLE_INT (fn_800CE450, SLOT)          { mj_getWN(GM_PASS, A(0), A(1), A(2), MJ_ENEMY_REVIVAL); }
GM_HLE_VOID(fn_800CE470, SLOT)          { mj_setWN(GM_PASS, A(0), A(1), A(2), MJ_ENEMY_SCENE, A(3)); }
GM_HLE_INT (fn_800CE490, SLOT)          { mj_getWN(GM_PASS, A(0), A(1), A(2), MJ_ENEMY_SCENE); }
GM_HLE_VOID(fn_800CE4B0, SLOT)          { mj_setWN(GM_PASS, A(0), A(1), A(2), MJ_ENEMY_POS_INDEX, A(3)); }
GM_HLE_INT (fn_800CE4D0, SLOT)          { mj_getWN(GM_PASS, A(0), A(1), A(2), MJ_ENEMY_POS_INDEX); }
GM_HLE_VOID(fn_800CE4F0, SLOT)          { mj_setWN(GM_PASS, A(0), A(1), A(2), MJ_ENEMY_WALK_DIR, A(3)); }
GM_HLE_INT (fn_800CE510, SLOT)          { mj_getWN(GM_PASS, A(0), A(1), A(2), MJ_ENEMY_WALK_DIR); }
GM_HLE_VOID(fn_800CE530, SLOT)          { mj_set8(GM_PASS, A(0), A(1), MJ_KINOPIO_COURSE, A(2)); }   /* setKinopioCourseNo */
GM_HLE_INT (fn_800CE540, SLOT)          { mj_get8(GM_PASS, A(0), A(1), MJ_KINOPIO_COURSE); }
GM_HLE_VOID(fn_800CE550, SLOT)          { gm_set_u8(A(0) + MJ_IBARA_NOW, (uint8_t)A(1)); }          /* setIbaraNow */
GM_HLE_INT (fn_800CE560, SLOT)          { R(3) = gm_u8(A(0) + MJ_IBARA_NOW); }                       /* getIbaraNow */
GM_HLE_VOID(fn_800CE570, SLOT)          { }                                                           /* (empty) */
GM_HLE_VOID(fn_800CE580, HEAD)          { mh_initialize(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800CE5F0, HEAD)          { gm_set_u8(A(0) + MH_LAST_SELECTED, (uint8_t)A(1)); }       /* setSelectFileNo */
GM_HLE_INT (fn_800CE600, HEAD)          { mh_getPlayCount(GM_PASS, A(0), (int32_t)A(1), A(2), MH_PLAY_COUNT); }
GM_HLE_VOID(fn_800CE620, HEAD)          { mh_setPlayCount(GM_PASS, A(0), (int32_t)A(1), A(2), MH_PLAY_COUNT, A(3)); }
GM_HLE_INT (fn_800CE640, HEAD)          { mh_getPlayCount(GM_PASS, A(0), (int32_t)A(1), A(2), MH_PLAY_COUNT_FREE); }
GM_HLE_VOID(fn_800CE660, HEAD)          { mh_setPlayCount(GM_PASS, A(0), (int32_t)A(1), A(2), MH_PLAY_COUNT_FREE, A(3)); }
GM_HLE_VOID(fn_800CE680, HEAD)          { mh_onUnlocked(GM_PASS, A(0), A(1)); }
GM_HLE_INT (fn_800CE6A0, HEAD)          { mh_isUnlocked(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_800CE6C0, HEAD)          { mh_versionUpdate(GM_PASS, A(0)); }

/* ================================================================== self-test (RT_GM_SELFTEST=mj2d,mj2dh)
   Every accessor on a random slot / header with random indices in range (worlds 0-9, stages
   0-41, players 0-7, enemies 0-3, items 0-6, movies 0-69, bits 0-15). The object is a scratch
   stretch of guest memory; gm_selftest puts its contents back afterwards. */
#define MJ_SCRATCH  0x80380000u     /* (any guest memory: saved and restored around the self-test) */
static const gm_test_t mj_tests[] = {
    GM_TEST(fn_800CE060, 0, "pv"), GM_TEST(fn_800CE070, GMV_RET, "p"), GM_TEST(fn_800CE080, 0, "pv"), GM_TEST(fn_800CE090, GMV_RET, "p"),
    GM_TEST(fn_800CE0A0, 0, "pv"), GM_TEST(fn_800CE0B0, GMV_RET, "p"), GM_TEST(fn_800CE0C0, 0, "pv"), GM_TEST(fn_800CE0D0, GMV_RET, "p"),
    GM_TEST(fn_800CE0E0, 0, "pv"), GM_TEST(fn_800CE0F0, GMV_RET, "p"), GM_TEST(fn_800CE100, 0, "v"), GM_TEST(fn_800CE110, GMV_RET, ""),
    GM_TEST(fn_800CE120, 0, "v"), GM_TEST(fn_800CE140, GMV_RET, ""), GM_TEST(fn_800CE150, 0, "M"), GM_TEST(fn_800CE160, GMV_RET, "M"),
    GM_TEST(fn_800CE180, 0, "WSv"), GM_TEST(fn_800CE190, GMV_RET, "W"), GM_TEST(fn_800CE210, GMV_RET, "WSn"),
    GM_TEST(fn_800CE240, 0, "Wv"), GM_TEST(fn_800CE250, GMV_RET, "W"), GM_TEST(fn_800CE260, 0, "WSbD"), GM_TEST(fn_800CE300, GMV_RET, ""),
    GM_TEST(fn_800CE310, 0, "pv"), GM_TEST(fn_800CE320, GMV_RET, "p"), GM_TEST(fn_800CE330, 0, "Iv"),
    GM_TEST(fn_800CE350, GMV_RET, "Wv"), GM_TEST(fn_800CE360, 0, "Wv"), GM_TEST(fn_800CE380, 0, "Wv"),
    GM_TEST(_ZN9SaveBlock17GetLevelConditionEii, GMV_RET, "WS"), GM_TEST(CheckLevelCondition__9SaveBlockFiii, GMV_RET, "WSv"),
    GM_TEST(SetLevelCondition__9SaveBlockFiii, 0, "WSv"), GM_TEST(UnsetLevelCondition__9SaveBlockFiii, 0, "WSv"),
    GM_TEST(fn_800CE430, 0, "Wnv"), GM_TEST(fn_800CE450, GMV_RET, "Wn"), GM_TEST(fn_800CE470, 0, "Wnv"), GM_TEST(fn_800CE490, GMV_RET, "Wn"),
    GM_TEST(fn_800CE4B0, 0, "Wnv"), GM_TEST(fn_800CE4D0, GMV_RET, "Wn"), GM_TEST(fn_800CE4F0, 0, "Wnv"), GM_TEST(fn_800CE510, GMV_RET, "Wn"),
    GM_TEST(fn_800CE530, 0, "Wv"), GM_TEST(fn_800CE540, GMV_RET, "W"), GM_TEST(fn_800CE550, 0, "v"), GM_TEST(fn_800CE560, GMV_RET, ""),
    GM_TEST(fn_800CE020, 0, ""), GM_TEST(fn_800CDED0, 0, ""),
};
static const gm_test_t mh_tests[] = {
    GM_TEST(fn_800CE5F0, 0, "v"), GM_TEST(fn_800CE600, GMV_RET, "WS"), GM_TEST(fn_800CE620, 0, "WSv"),
    GM_TEST(fn_800CE640, GMV_RET, "WS"), GM_TEST(fn_800CE660, 0, "WSv"), GM_TEST(fn_800CE680, 0, "B"), GM_TEST(fn_800CE6A0, GMV_RET, "B"),
    GM_TEST(fn_800CE6C0, 0, ""), GM_TEST(fn_800CE580, 0, ""),
};
static void mj_randomize(GM_CTX, int round) {
    (void)ctx; (void)base;
    for (uint32_t a = 0; a < MJ_SIZE; a += 4) gm_set_u32(MJ_SCRATCH + a, gm_rand());
    gm_set_u8(MJ_SCRATCH + MJ_REVISION, round % 3 ? MJ_REV_MAJOR : (uint8_t)gm_rand());
}
static void mh_randomize(GM_CTX, int round) {
    (void)ctx; (void)base;
    for (uint32_t a = 0; a < MH_SIZE; a += 4) gm_set_u32(MJ_SCRATCH + a, gm_rand());
    gm_set_u8(MJ_SCRATCH + MH_REVISION, round % 3 ? MJ_REV_MAJOR : (uint8_t)gm_rand());
}
static uint32_t mj_arg(char k) {
    switch (k) {
    case 'W': return gm_rand() % 10;            /* a world */
    case 'S': return gm_rand() % 42;            /* a stage */
    case 'n': return gm_rand() % 4;             /* an enemy / a star coin (0-3: 3 is past the three bits) */
    case 'I': return gm_rand() % 7;             /* an item */
    case 'M': return gm_rand() % 70;            /* a hint movie */
    case 'B': return gm_rand() % 16;            /* a bit */
    case 'b': return gm_rand() % 2;
    case 'D': return gm_rand() % 3 ? gm_rand() % 12 : gm_rand() & 0xFF;   /* deaths */
    default:  return 0xDEADBEEFu;
    }
}
static void mj_selftest(GM_CTX) {
    if (!gm_selftest_wanted("mj2d") && !gm_selftest_wanted("mj2dh")) return;
    const gptr r1[] = { MJ_SCRATCH, MJ_SIZE };
    const gm_selftest_t t1 = { "mj2d", mj_tests, (int)(sizeof mj_tests / sizeof *mj_tests), 300, r1, 1, mj_randomize, mj_arg };
    gm_selftest(GM_PASS, &t1);
    const gptr r2[] = { MJ_SCRATCH, MH_SIZE };
    const gm_selftest_t t2 = { "mj2dh", mh_tests, (int)(sizeof mh_tests / sizeof *mh_tests), 300, r2, 1, mh_randomize, mj_arg };
    gm_selftest(GM_PASS, &t2);
}
