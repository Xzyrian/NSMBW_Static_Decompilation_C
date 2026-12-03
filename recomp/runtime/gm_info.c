/* gm_info.c - dInfo_c, the session info: the game's own class (track B, gm.h, docs/DECOMP.md;
 * STOCK.md stage 6 - redone on the game's code after the 8-player module was removed).
 *
 * dInfo_c holds what lasts between scenes: the checkpoint (dCyuukan_c at +8), the world map's state
 * (its enemies, the opened paths, the switch), the Free Mode / Coin Battle records, the
 * checkpoint the stage started from, the stocked items' accessors (the save slot's). startGame fills
 * dInfo_c::m_startGameInfo and changes the scene; its stage start (fn_800BB8F0) copies the
 * checkpoint and each character's player / power-up / lives / coins / item into m_startInfo.
 * Names from NSMBW-Decomp / the module's d_info.hpp where they exist, otherwise "(by use)".
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- dInfo_c (dInfo_c::m_instance) */
#define INFO_P              0x80429F7Cu /* dInfo_c::m_instance (r13 - 22276) */
#define INFO_VTABLE         0x80315BA0u
#define IF_CYUUKAN          8           /* dCyuukan_c: the checkpoint */
#define IF_CYUUKAN_INDEX    12          /*   s32 mIndex (+4: the checkpoint taken, -1 none) */
#define IF_CYUUKAN_COIN     40          /*   s32 mCollectionCoin[3] (+32): who took each Star Coin */
#define IF_WM_A             64          /* the world map's state (fn_800BB170 clears it; by use): */
#define IF_WM_B             68
#define IF_WM_NODE          72          /*   s32: -1 */
#define IF_WM_C             76
#define IF_WM_D             80          /*   s32 [3]: 255 */
#define IF_WM_E             92
#define IF_LAST_CLEAR_TYPE  96          /* u32 mLastClearStageType */
#define IF_ZOROME_TIME      100         /* u32 m_zoromeTime */
#define IF_FIREWORKS        104         /* u32 m_fireworksKind */
#define IF_KINOPIO_IN_CHUKAN 108        /* bool m_isKinopioInChukan */
#define IF_WM_PATH          112         /* s32 [10]: -1 (by use: a world's last path node) */
#define IF_WM_F             152         /* u8 */
#define IF_WM_G             156
#define IF_MAP_ENEMY        160         /* enemy_s [10 worlds][4]: { s32 scene, s32 pos (-1), s32 dir (2), u8 }, 16 bytes */
#define IF_MAP_ENEMY_WORLD  64
#define IF_WM_ARRAY_A       800         /* s32 [10] (by use: world 5's 2, else 0) */
#define IF_WM_ARRAY_B       840         /* s32 [10] (by use: world 5's 1, else 0) */
#define IF_WM_H             880
#define IF_WM_I             884         /* s32 [3] */
#define IF_SWITCH_ON        896         /* bool mSwitchOn (the world map's switch) */
#define IF_CONNECT          900         /* s32 [4] (by use: 3, 0, 0, 0 - mPlyConnectStage) */
#define IF_WM_J             916         /* u8 */
#define IF_WM_KINOPIO       917         /* u8 [10]: 42 = none (by use: a Toad's stage per world) */
#define IF_WM_K             937         /* u8 [10] */
#define IF_WM_L             947         /* u8 */
#define IF_COIN_BATTLE_WIN  1004        /* u32 [4] mCoinBattleWin */
#define IF_COIN_COURSE      1024        /* [10 worlds][10] { u32 mClearState; u32 } (the second words cleared) */
#define IF_FREE_COURSE      1904        /* [10][10] the same for Free Mode */
#define IF_COIN_FAVORITE    1824        /* [10] { u8 world, u8 level, u16, u32 } */
#define IF_FREE_FAVORITE    2704        /* [10] the same */
#define IF_FREE_A           2796
#define IF_FREE_B           2800
#define IF_START_CYUUKAN    2804        /* s32: the checkpoint the stage started from (dCyuukan_c::mIndex; -1 none) */
#define IF_FREE_C           2808
#define IF_FREE_D           2812        /* u8 */
#define IF_FREE_FLAGS       2814        /* u8 [88] */
#define IF_FREE_E           2902        /* u8 [4] */
#define IF_FREE_F           2907        /* u8 */
#define INFO_FLAGS          0x80429F80u /* (r13 - 22272) u32 (by use: 0x10 - startGame sets the switch) */
/* ---- dInfo_c::m_startGameInfo (StartGameInfo_s) and m_startInfo */
#define SGI                 0x80315B90u /* +0 u32, +4 u8, +5 entrance, +6 area, +7 demo, +8 u32, +12 world, +13 level, +14 / +15 world / level again */
#define SGI_WORLD           12
#define SGI_LEVEL           13
#define START_INFO          0x80358D54u /* dStartInfo_c m_startInfo: +4..+51 the checkpoint, +52 the switch, +68 the score, */
#define SI_PLAYER_INDEX     72          /*   s32 [4 characters]: the player playing it */
#define SI_PLAYER_MODE      88          /*   s32 [4] */
#define SI_IS_ENTRY         104         /*   bool [4] */
#define SI_COIN             108         /*   s32 [4] */
#define SI_REST             124         /*   s32 [4] */
#define SI_CREATE_ITEM      140         /*   s32 [4] */
#define LEVEL_TOAD_HOUSE    38          /* the world map's Toad house: which one from the world's kind (startGame) */
#define LEVEL_STAFF         41          /* the staff roll */
#define TOAD_HOUSE_STAGES   0x802F0D28u /* s32 [6]: the house's stage per START_KINOKO_KIND_e 1-6 (27, 26, 25, ...) */
/* ---- other classes */
#define PY_TYPE             0x80354E60u /* daPyMng_c::mPlayerType[4] (gm_py_mng.c) */
#define PY_ENTRY            0x80354E50u
#define PY_MODE             0x80354E70u
#define PY_CREATE_ITEM      0x80354E80u
#define PY_REST             0x80354E90u
#define PY_COIN             0x80354EA0u
#define PY_SCORE            0x80429CC0u
#define SAVE_MNG_P          0x8042A040u /* dSaveMng_c::m_instance */
#define GOAL_TYPE           0x8042A1FCu /* dScStage_c::m_goalType */
#define FADE_ON             0x8042A1B0u /* u8 (by use: startStaffCredit sets it) */
#define STAGE_SAVE_A        0x8042A178u /* two pairs of bytes the stage start copies: [0] -> [1] (unnamed) */
#define STAGE_SAVE_B        0x8042A180u
#define MJ_STOCK_ITEM       9           /* dMj2dGame_c: u8 mStockItemCount[7] */
#define SM_CURRENT_SLOT     38          /* dSaveMng_c: s8 (by use: the slot getSaveGame(-1) gives) */
#define SM_GAME             1728        /* dSaveMng_c: dMj2dGame_c [3] */
#define MJ_SIZE             2432

void hle_fn_800CE330(ppc_context *ctx, uint8_t *base);   /* dMj2dGame_c::setStockItemNum (gm_mj2d.c) */
void hle_fn_800CE250(ppc_context *ctx, uint8_t *base);   /* dMj2dGame_c::getStartKinokoKind */

/* ================================================================== construction */
/* (by use: initPlayerTypes: players 1-4 as Mario, Luigi, the Toads; the connect state) */
static void if_initPlayerTypes(GM_CTX, gptr self) {
    R(6) = 0x80350000u; R(7) = 0; R(5) = PY_TYPE; R(0) = 1;
    gm_set_u32(PY_TYPE + 4, 1); R(4) = 3; R(0) = 2;
    gm_set_u32(PY_TYPE, 0); gm_set_u32(self + IF_CONNECT + 4, 0);
    gm_set_u32(PY_TYPE + 8, 3); gm_set_u32(self + IF_CONNECT + 8, 0);
    gm_set_u32(PY_TYPE + 12, 2); gm_set_u32(self + IF_CONNECT + 12, 0);
    gm_set_u32(self + IF_CONNECT, 3);
}
static void if_ctor(GM_CTX, gptr self) {
    I2_FN(0x800BB090u);
    R(4) = INFO_VTABLE; NV_R(31, self);
    gm_set_u32(self, INFO_VTABLE);
    R(3) = self + IF_CYUUKAN; BL(0x800BB0B8u, fn_8008ED70);          /* (dCyuukan_c's) */
    gm_set_u32(INFO_P, R(31));
    R(3) = R(31); ctx->lr = 0x800BB0C4u; if_initPlayerTypes(GM_PASS, R(3));
    R(3) = R(31);
}
static void if_dtor(GM_CTX, gptr self, int32_t del) {
    I2_FN(0x800BB0E0u);
    int none = CMPS(self, 0) == 0;
    NV_R(31, self);
    if (!none) {
        int free = CMPS(del, 0) > 0;
        R(0) = 0; gm_set_u32(INFO_P, 0);
        if (free) BL(0x800BB110u, __dl__FPv_802B9280);
    }
    R(3) = R(31);
}

/* ================================================================== the world map's state */
/* (by use: initWorldMap: nobody on a path, the map enemies unset, world 5's two arrays' values,
   no Toad stage, no last path node; two worlds a pass) */
static void if_initWorldMap(GM_CTX, gptr self) {
    R(0) = 5; R(9) = 0; R(7) = 255; R(8) = (uint32_t)-1; R(10) = self; R(11) = self;
    gm_set_u32(self + IF_WM_A, 0); R(12) = 0; R(6) = 2; R(5) = 1;
    gm_set_u32(self + IF_WM_B, 0); R(4) = 42;
    gm_set_u32(self + IF_WM_G, 0); gm_set_u32(self + IF_WM_NODE, (uint32_t)-1);
    for (uint32_t k = 0; k < 3; k++) gm_set_u32(self + IF_WM_I + 4 * k, 0);
    gm_set_u32(self + IF_WM_C, 0); gm_set_u32(self + IF_WM_H, 0);
    gm_set_u8(self + IF_WM_J, 0); gm_set_u8(self + IF_SWITCH_ON, 0);
    for (uint32_t k = 0; k < 3; k++) gm_set_u32(self + IF_WM_D + 4 * k, 255);
    gm_set_u32(self + IF_LAST_CLEAR_TYPE, 0); gm_set_u32(self + IF_ZOROME_TIME, 0); gm_set_u32(self + IF_FIREWORKS, 0);
    gm_set_u8(self + IF_WM_L, 0); gm_set_u8(self + IF_WM_F, 0); gm_set_u32(self + IF_WM_E, 0);
    ctx->ctr = 5;
    for (;;) {
        for (int half = 0; half < 2; half++) {  /* (worlds 2i and 2i + 1) */
            gptr e = R(10) + IF_MAP_ENEMY + (half ? IF_MAP_ENEMY_WORLD : 0);
            int w5 = 0;
            for (uint32_t n = 0; n < 4; n++) {
                gm_set_u32(e + 16 * n, 0);
                if (half == 0 && n == 0) w5 = CMPS(R(12), 4) == 0;
                gm_set_u32(e + 16 * n + 4, (uint32_t)-1); gm_set_u32(e + 16 * n + 8, 2); gm_set_u8(e + 16 * n + 12, 0);
            }
            if (half == 1) w5 = CMPS(R(12), 4) == 0;   /* (cmpwi after the increment below) */
            gptr a = R(11) + 4 * half;
            if (w5) { gm_set_u32(a + IF_WM_ARRAY_B, R(5)); gm_set_u32(a + IF_WM_ARRAY_A, R(6)); }
            else    { gm_set_u32(a + IF_WM_ARRAY_B, 0); gm_set_u32(a + IF_WM_ARRAY_A, 0); }
            R(7) = self + R(12);
            if (half == 0) { R(12)++; gm_set_u8(R(7) + IF_WM_KINOPIO, 42); CMPS(R(12), 4); }   /* (the next half's test, early) */
            else { R(10) += 128; gm_set_u8(R(7) + IF_WM_KINOPIO, 42); R(12)++; }
            gm_set_u8(R(7) + IF_WM_K, 0);
            gm_set_u32(a + IF_WM_PATH, (uint32_t)-1);
        }
        R(11) += 8;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
}
/* the map enemies: enemy_s [world][4] */
static gptr enemy(GM_CTX, gptr self, uint32_t w, uint32_t n, int r0first) {
    if (r0first) { R(0) = w << 6; R(4) = n << 4; R(0) = self + R(0); R(3) = R(0) + R(4); return R(3); }
    R(4) = w << 6; R(0) = n << 4; R(3) = self + R(4); R(3) = R(3) + R(0); return R(3);
}
static void if_setMapEnemy(GM_CTX, gptr self, uint32_t w, uint32_t n, gptr src) {
    R(0) = w << 6; R(4) = n << 4; R(0) = self + R(0);
    R(3) = gm_u32(src); R(4) = R(0) + R(4); R(0) = gm_u32(src + 4);
    gm_set_u32(R(4) + IF_MAP_ENEMY, R(3)); R(3) = gm_u32(src + 8);
    gm_set_u32(R(4) + IF_MAP_ENEMY + 4, R(0)); R(0) = gm_u8(src + 12);
    gm_set_u32(R(4) + IF_MAP_ENEMY + 8, R(3)); gm_set_u8(R(4) + IF_MAP_ENEMY + 12, (uint8_t)R(0));
}
static uint32_t if_getMapEnemyP(GM_CTX, gptr self, uint32_t w, uint32_t n) { enemy(GM_PASS, self, w, n, 0); R(3) += IF_MAP_ENEMY; return R(3); }
static void if_SetMapEnemyInfo(GM_CTX, gptr self, uint32_t w, uint32_t n, uint32_t scene, uint32_t pos) {
    gptr e = enemy(GM_PASS, self, w, n, 1); gm_set_u32(e + IF_MAP_ENEMY, scene); gm_set_u32(e + IF_MAP_ENEMY + 4, pos);
}
static void if_setMapEnemyDir(GM_CTX, gptr self, uint32_t w, uint32_t n, uint32_t dir) { gm_set_u32(enemy(GM_PASS, self, w, n, 0) + IF_MAP_ENEMY + 8, dir); }
static void if_GetMapEnemyInfo(GM_CTX, gptr self, uint32_t w, uint32_t n, gptr out) {
    gptr e = enemy(GM_PASS, self, w, n, 1);
    R(0) = gm_u32(e + IF_MAP_ENEMY); gm_set_u32(out, R(0));
    R(0) = gm_u32(e + IF_MAP_ENEMY + 4); gm_set_u32(out + 4, R(0));
    R(0) = gm_u32(e + IF_MAP_ENEMY + 8); gm_set_u32(out + 8, R(0));
    R(0) = gm_u8(e + IF_MAP_ENEMY + 12); gm_set_u8(out + 12, (uint8_t)R(0));
}
/* the two s32 [10] arrays by world */
static void if_setW(GM_CTX, gptr self, uint32_t w, uint32_t field, uint32_t v) { R(0) = w << 2; R(3) = self + R(0); gm_set_u32(R(3) + field, v); }
static uint32_t if_getW(GM_CTX, gptr self, uint32_t w, uint32_t field) { R(0) = w << 2; R(3) = self + R(0); R(3) = gm_u32(R(3) + field); return R(3); }

/* ================================================================== stocked items (the save slot's) */
static gptr save_game(GM_CTX, uint32_t ra) { R(4) = (uint32_t)-1; R(3) = gm_u32(SAVE_MNG_P); BL(ra, getSaveGame__10dSaveMng_cFSc_800E0380); return R(3); }
/* AddStockPowerup(item) / (by use) subStockItem(item): one more / less (setStockItemNum caps 99) */
static void if_addStockItem(GM_CTX, uint32_t fn, uint32_t item, int32_t d) {
    I2_FN(fn); /* FNADDR 0x800BB2E0 0x800BB330 */
    const uint32_t o = fn - 0x800BB2E0u;
    NV_R(31, item);
    save_game(GM_PASS, 0x800BB300u + o);
    R(5) = R(3) + R(31); R(4) = R(31); R(5) = gm_u8(R(5) + MJ_STOCK_ITEM);
    R(0) = R(5) + (uint32_t)d; R(5) = (uint32_t)(int8_t)R(0);
    BL(0x800BB318u + o, hle_fn_800CE330);
}
static uint32_t if_getStockItem(GM_CTX, uint32_t item) {
    I2_FN(0x800BB380u);
    NV_R(31, item);
    save_game(GM_PASS, 0x800BB3A0u);
    R(3) = R(3) + R(31); R(0) = gm_u8(R(3) + MJ_STOCK_ITEM); R(3) = (uint32_t)(int8_t)R(0);
    return R(3);
}
static void if_clearStockItem(GM_CTX, uint32_t item) {
    I2_FN(0x800BB3C0u);
    NV_R(31, item);
    save_game(GM_PASS, 0x800BB3E0u);
    R(4) = R(31); R(5) = 0;
    BL(0x800BB3ECu, hle_fn_800CE330);
}

/* ================================================================== Free Mode / Coin Battle */
/* (by use: clearCoinBattleData: the records cleared, the favourites back to "none" (10, 42)) */
static void if_clearCoinBattleData(GM_CTX, gptr self) {
    R(0) = 4; R(4) = 0; R(5) = self;
    for (uint32_t k = 0; k < 4; k++) gm_set_u32(self + IF_COIN_BATTLE_WIN + 4 * k, 0);
    R(6) = 0; ctx->ctr = 4;
    for (;;) {                                  /* (24 courses a pass, both modes) */
        for (uint32_t k = 0; k < 24; k++) {
            gm_set_u32(R(5) + IF_COIN_COURSE + 4 + 8 * k, 0);
            if (k == 0) R(6) += 24;
            gm_set_u32(R(5) + IF_FREE_COURSE + 4 + 8 * k, 0);
        }
        R(5) += 192;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(0) = R(6) << 3; R(5) = 0; R(6) = self + R(0); R(4) = 10;   /* (the last 4 of the 100) */
    R(0) = 42;
    for (uint32_t k = 0; k < 4; k++) { gm_set_u32(R(6) + IF_COIN_COURSE + 4 + 8 * k, 0); gm_set_u32(R(6) + IF_FREE_COURSE + 4 + 8 * k, 0); }
    for (uint32_t w = 0; w < 10; w++) {
        gm_set_u8(self + IF_COIN_FAVORITE + 8 * w, 10); gm_set_u8(self + IF_COIN_FAVORITE + 8 * w + 1, 42);
        gm_set_u32(self + IF_COIN_FAVORITE + 8 * w + 4, 0);
        gm_set_u8(self + IF_FREE_FAVORITE + 8 * w, 10); gm_set_u8(self + IF_FREE_FAVORITE + 8 * w + 1, 42);
        gm_set_u32(self + IF_FREE_FAVORITE + 8 * w + 4, 0);
    }
}
/* (by use: initGame: a new session - the flags, the world map, the checkpoint, Free Mode's
   records, the checkpoint started from) */
static void if_initGame(GM_CTX, gptr self) {
    I2_FN(0x800BB400u);
    R(4) = SGI; R(0) = (uint32_t)-1; NV_R(31, 0); NV_R(30, 2); NV_R(29, self);
    gm_set_u32(INFO_FLAGS, 2); gm_set_u32(SGI + 8, 0); gm_set_u32(self + IF_START_CYUUKAN, (uint32_t)-1);
    ctx->lr = 0x800BB440u; if_initWorldMap(GM_PASS, self);
    R(3) = R(29) + IF_CYUUKAN; BL(0x800BB448u, fn_8008EDB0);       /* (dCyuukan_c::clear) */
    R(4) = R(29); gm_set_u32(R(29) + IF_FREE_C, 0); R(5) = 0; gm_set_u8(R(29) + IF_FREE_D, 0);
    ctx->ctr = R(30);
    for (;;) {                                  /* (44 flags a pass, and two of the four bytes) */
        for (int half = 0; half < 2; half++) {
            R(3) = R(29) + R(5); R(5)++;
            for (uint32_t k = 0; k < 22; k++) gm_set_u8(R(4) + IF_FREE_FLAGS + 22 * half + k, 0);
            if (half) R(4) += 44;
            gm_set_u8(R(3) + IF_FREE_E, 0);
        }
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    NV_R(31, 0); gm_set_u32(R(29) + IF_FREE_A, 0); R(3) = R(29); gm_set_u32(R(29) + IF_FREE_B, 0);
    ctx->lr = 0x800BB540u; if_clearCoinBattleData(GM_PASS, R(3));
    gm_set_u8(R(29) + IF_FREE_F, 0);
}

/* ================================================================== starting a stage */
/* (by use: startStage: the checkpoint and each character's player / power-up / lives / coins /
   item into m_startInfo; the checkpoint started from, and its Star Coins given back to who took them) */
static void if_startStage(GM_CTX, gptr self) {
    I2_FN(0x800BB8F0u);
    gptr sp = gm_frame_sp;
    R(4) = START_INFO; R(5) = 0x80350000u;
    R(0) = gm_u32(self + 12); gm_set_u32(START_INFO + 4, R(0));
    R(6) = 0x80350000u; NV_R(28, 0x80350000u); R(12) = 0x80350000u;
    R(7) = gm_u32(self + 16); R(10) = 0x80350000u;
    R(0) = gm_u32(self + 20); R(8) = 0x80350000u;
    gm_set_u32(START_INFO + 12, R(0)); R(0) = 2;
    NV_R(30, self); NV_R(31, self + IF_CYUUKAN);
    gm_set_u32(START_INFO + 8, R(7));
    R(5) = PY_TYPE; R(6) = PY_ENTRY; NV_R(28, PY_MODE);
    R(7) = gm_u32(self + 24); R(12) = PY_REST;
    gm_set_u32(START_INFO + 16, R(7));
    R(10) = PY_CREATE_ITEM; R(8) = PY_COIN; R(7) = 0;
    R(9) = gm_u32(self + 28); gm_set_u32(START_INFO + 20, R(9));
    for (uint32_t k = 0; k < 5; k++) { R(9) = gm_u8(self + 32 + k); gm_set_u8(START_INFO + 24 + k, (uint8_t)R(9)); }
    R(11) = gm_u32(self + 40); R(9) = gm_u32(self + 44);
    gm_set_u32(START_INFO + 36, R(9)); gm_set_u32(START_INFO + 32, R(11));
    R(9) = gm_u32(self + 48); gm_set_u32(START_INFO + 40, R(9));
    R(11) = gm_u32(self + 52); R(9) = gm_u32(self + 56);
    gm_set_u32(START_INFO + 48, R(9)); gm_set_u32(START_INFO + 44, R(11));
    R(9) = gm_u8(self + IF_SWITCH_ON); gm_set_u8(START_INFO + 52, (uint8_t)R(9));
    ctx->ctr = R(0);
    for (;;) {                                  /* (two players a pass; by character) */
        R(11) = gm_u32(R(5)); R(9) = gm_u32(R(6));
        NV_R(25, R(11) << 2); NV_R(27, R(4) + R(11)); NV_R(24, R(4) + R(25));
        R(0) = (uint32_t)-(int32_t)R(9); gm_set_u32(R(24) + SI_PLAYER_INDEX, R(7));
        R(0) |= R(9); NV_R(26, (R(0) >> 31) & 1);
        R(9) = gm_u32(R(6) + 4); gm_set_u8(R(27) + SI_IS_ENTRY, (uint8_t)R(26)); R(7)++;
        NV_R(29, gm_u32(R(28) + R(25)));
        R(0) = (uint32_t)-(int32_t)R(9); gm_set_u32(R(24) + SI_PLAYER_MODE, R(29));
        R(0) |= R(9); R(11) = gm_u32(R(12) + R(25));
        NV_R(26, (R(0) >> 31) & 1); gm_set_u32(R(24) + SI_REST, R(11));
        R(6) += 8; R(9) = gm_u32(R(10) + R(25)); R(11) = gm_u32(R(5) + 4); R(5) += 8;
        R(0) = gm_u32(R(8) + R(25)); gm_set_u32(R(24) + SI_CREATE_ITEM, R(9));
        NV_R(25, R(11) << 2); NV_R(27, R(4) + R(11));
        NV_R(29, gm_u32(R(28) + R(25)));
        gm_set_u32(R(24) + SI_COIN, R(0));
        NV_R(24, R(4) + R(25)); R(11) = gm_u32(R(12) + R(25));
        gm_set_u32(R(24) + SI_PLAYER_INDEX, R(7)); R(7)++;
        R(9) = gm_u32(R(10) + R(25)); gm_set_u8(R(27) + SI_IS_ENTRY, (uint8_t)R(26));
        R(0) = gm_u32(R(8) + R(25)); gm_set_u32(R(24) + SI_PLAYER_MODE, R(29));
        gm_set_u32(R(24) + SI_REST, R(11)); gm_set_u32(R(24) + SI_CREATE_ITEM, R(9)); gm_set_u32(R(24) + SI_COIN, R(0));
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(4) = SGI; R(5) = START_INFO; R(6) = gm_u32(PY_SCORE);
    R(0) = gm_u8(SGI + SGI_LEVEL); gm_set_u32(START_INFO + 68, R(6));
    if (CMPU(R(0), LEVEL_STAFF) != 0) { R(0) = 0; gm_set_u32(self + IF_LAST_CLEAR_TYPE, 0); }
    R(0) = 0; gm_set_u32(self + IF_ZOROME_TIME, 0); gm_set_u32(self + IF_FIREWORKS, 0);
    gm_set_u8(self + IF_KINOPIO_IN_CHUKAN, 0);
    R(3) = R(31); gm_set_u32(GOAL_TYPE, 0);
    BL(0x800BBABCu, fn_8008EE00);              /* (dCyuukan_c::courseIN) */
    R(3) = SGI; R(0) = gm_u8(SGI + SGI_LEVEL);
    /* the checkpoint started from: none on stages 25-31 and 40 (by use: the Toad houses and the like), else dCyuukan_c's */
    int none;
    if (CMPU(R(0), 25) >= 0 && CMPU(R(0), 31) <= 0) none = 1;
    else none = CMPU(R(0), 40) == 0;
    if (none) { R(0) = (uint32_t)-1; gm_set_u32(R(30) + IF_START_CYUUKAN, R(0)); }
    else { R(0) = gm_u32(R(31) + 4); gm_set_u32(R(30) + IF_START_CYUUKAN, R(0)); }
    R(0) = gm_u32(R(30) + IF_START_CYUUKAN);
    if (CMPS(R(0), 0) >= 0) {                   /* (a checkpoint: its Star Coins back to who took them) */
        for (NV_R(24, 0);;) {
            R(4) = gm_u32(R(31) + 32); R(3) = R(24);
            BL(0x800BBB10u, bta_sys_register_80101FD0);   /* (dScStage_c::setCollectionCoin; the symbol map's name is wrong) */
            NV_R(24, R(24) + 1); NV_R(31, R(31) + 4);
            if (CMPU(R(24), 3) >= 0) break;
            GM_LOOP();
        }
    } else {
        for (NV_R(24, 0);;) {
            R(3) = R(24); R(4) = 4;
            BL(0x800BBB34u, bta_sys_register_80101FD0);
            NV_R(24, R(24) + 1);
            if (CMPU(R(24), 3) >= 0) break;
            GM_LOOP();
        }
    }
    R(3) = gm_u8(STAGE_SAVE_A); R(11) = sp + 48; R(0) = gm_u8(STAGE_SAVE_B);
    gm_set_u8(STAGE_SAVE_A + 1, (uint8_t)R(3)); gm_set_u8(STAGE_SAVE_B + 1, (uint8_t)R(0));
}
/* startGame(info): m_startGameInfo from info (a Toad house course: which house, from the world's
   kind in the save), the stage start, then the scene change (rt_lyt.c's hook - RT_WARP, the log -
   calls this: gm_info_startGame) */
static void if_startGame(GM_CTX, gptr self, gptr info) {
    I2_FN(0x800BB780u);
    NV_R(31, self);
    R(0) = gm_u32(INFO_FLAGS) & 0x10; CR0(ctx, R(0));
    if (R(0)) { R(3) = gm_u32(INFO_P); R(0) = 1; gm_set_u8(R(3) + IF_SWITCH_ON, 1); }
    R(8) = 0x80310000u; R(9) = gm_u32(info); NV_R(30, SGI);
    R(0) = gm_u32(info + 12); gm_set_u32(SGI + 12, R(0));
    R(7) = gm_u8(info + 4); R(0) = gm_u8(SGI + SGI_LEVEL); R(6) = gm_u8(info + 5); R(5) = gm_u8(info + 6);
    int house = CMPU(R(0), LEVEL_TOAD_HOUSE) == 0;
    R(3) = gm_u8(info + 7); R(0) = gm_u32(info + 8);
    gm_set_u32(SGI, R(9)); gm_set_u8(SGI + 4, (uint8_t)R(7)); gm_set_u8(SGI + 5, (uint8_t)R(6));
    gm_set_u8(SGI + 6, (uint8_t)R(5)); gm_set_u8(SGI + 7, (uint8_t)R(3)); gm_set_u32(SGI + 8, R(0));
    if (house) {
        save_game(GM_PASS, 0x800BB80Cu);
        NV_R(29, gm_u8(R(30) + SGI_WORLD)); R(4) = R(29);
        BL(0x800BB818u, hle_fn_800CE250);
        R(4) = R(3) & 0xFF; R(3) = TOAD_HOUSE_STAGES; R(0) = R(4) - 1;
        gm_set_u8(R(30) + 14, (uint8_t)R(29));
        R(0) <<= 2; R(0) = gm_u32(TOAD_HOUSE_STAGES + R(0)); gm_set_u8(R(30) + 15, (uint8_t)R(0));
    }
    R(3) = R(31); ctx->lr = 0x800BB840u; if_startStage(GM_PASS, R(3));
    R(4) = SGI; R(3) = 7; R(5) = 0;
    R(0) = gm_u8(SGI + 6); R(4) = gm_u8(SGI + 5);
    R(4) = ((R(0) << 8) & 0xF00u) | (R(4) & ~0xF00u);
    BL(0x800BB860u, hle_DoSceneChange__FUsUiUi);
}
/* (by use: startStaffCredit: the staff roll (world 1, level 41) after a fade) */
static void if_startStaffCredit(GM_CTX, gptr self) {
    I2_FN(0x800BB880u);
    gptr sp = gm_frame_sp;
    R(5) = 0; R(4) = LEVEL_STAFF; R(0) = 255; NV_R(31, self); R(3) = 1;
    gm_set_u8(sp + 20, 0); gm_set_u8(sp + 21, LEVEL_STAFF); gm_set_u32(sp + 16, 0);
    gm_set_u8(sp + 22, 0); gm_set_u8(sp + 23, LEVEL_STAFF);
    gm_set_u8(sp + 15, 0); gm_set_u8(sp + 14, 0); gm_set_u8(sp + 13, 255);
    BL(0x800BB8C8u, setFader__8dFader_cFQ28dFader_c12fader_type_e_800B0DB0);
    R(0) = 1; gm_set_u8(FADE_ON, 1);
    R(3) = R(31); R(4) = sp + 8;
    BL(0x800BB8DCu, hle_startGame__7dInfo_cFRCQ27dInfo_c15StartGameInfo_s);
}

/* ================================================================== hle entry points
   Verified memory: the instance (the whole object: 0xB60 bytes), the start infos, daPyMng_c's
   types (initPlayerTypes), the flags. */
#define A(i) GM_ARG(i)
#define IF_SIZE 0xB60
#define IF_MEM  A(0), IF_SIZE, SGI, 0x10, START_INFO, 0x9C, PY_TYPE, 0x10, INFO_FLAGS, 4, INFO_P, 4, \
                GOAL_TYPE, 4, STAGE_SAVE_A, 2, STAGE_SAVE_B, 2, FADE_ON, 1
/* (the stocked items: the save slot getSaveGame(-1) gives, read without calling it) */
static gptr if_stock_p(GM_CTX) { (void)ctx; gptr m = gm_u32(SAVE_MNG_P); return m + (uint32_t)((int8_t)gm_u8(m + SM_CURRENT_SLOT) * MJ_SIZE) + SM_GAME + MJ_STOCK_ITEM; }
#define STOCK_ITEMS 7
#define STOCK_MEM if_stock_p(GM_PASS), STOCK_ITEMS
static void if_selftest(GM_CTX);
GM_HLE_VOID(__ct__7dInfo_cFv, IF_MEM)                             { if_ctor(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800BB0E0, IF_MEM)                                  { if_dtor(GM_PASS, A(0), (int32_t)A(1)); }
GM_HLE_VOID(fn_800BB130, IF_MEM)                                  { if_initPlayerTypes(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800BB170, IF_MEM)                                  { if_initWorldMap(GM_PASS, A(0)); }
GM_HLE_VOID(AddStockPowerup, IF_MEM, STOCK_MEM)                              { if_addStockItem(GM_PASS, 0x800BB2E0u, A(1), 1); }
GM_HLE_VOID(fn_800BB330, IF_MEM, STOCK_MEM)                                  { if_addStockItem(GM_PASS, 0x800BB330u, A(1), -1); }
GM_HLE_INT (fn_800BB380, IF_MEM)                                  { if_selftest(GM_PASS); if_getStockItem(GM_PASS, A(1)); }   /* (the save is loaded by then) */
GM_HLE_VOID(fn_800BB3C0, IF_MEM, STOCK_MEM)                                  { if_clearStockItem(GM_PASS, A(1)); }
GM_HLE_VOID(fn_800BB400, IF_MEM)                                  { if_initGame(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800BB560, IF_MEM)                                  { if_clearCoinBattleData(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800BB880, IF_MEM)                                  { if_startStaffCredit(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800BB8F0, IF_MEM)                                  { if_startStage(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800BBB70, IF_MEM)                                  { if_setMapEnemy(GM_PASS, A(0), A(1), A(2), A(3)); }
GM_HLE_INT (fn_800BBBB0, IF_MEM)                                  { if_getMapEnemyP(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_VOID(SetMapEnemyInfo__7dInfo_cFiiii, IF_MEM)               { if_SetMapEnemyInfo(GM_PASS, A(0), A(1), A(2), A(3), A(4)); }
GM_HLE_VOID(FUN_800bbc40__7dInfo_cFiii, IF_MEM)                   { if_setMapEnemyDir(GM_PASS, A(0), A(1), A(2), A(3)); }
GM_HLE_VOID(GetMapEnemyInfo__7dInfo_cFiiRQ27dInfo_c7enemy_s, IF_MEM, A(3), 16) { if_GetMapEnemyInfo(GM_PASS, A(0), A(1), A(2), A(3)); }
GM_HLE_VOID(fn_800BBC50, IF_MEM)                                  { if_setW(GM_PASS, A(0), A(1), IF_WM_ARRAY_A, A(2)); }
GM_HLE_VOID(fn_800BBC60, IF_MEM)                                  { if_setW(GM_PASS, A(0), A(1), IF_WM_ARRAY_B, A(2)); }
GM_HLE_INT (fn_800BBC70, IF_MEM)                                  { if_getW(GM_PASS, A(0), A(1), IF_WM_ARRAY_A); }
GM_HLE_INT (fn_800BBC80, IF_MEM)                                  { if_getW(GM_PASS, A(0), A(1), IF_WM_ARRAY_B); }
/* startGame: under rt_lyt.c's hook */
void gm_info_startGame(ppc_context *ctx, uint8_t *base) { if_startGame(GM_PASS, A(0), A(1)); }

/* ================================================================== self-test (RT_GM_SELFTEST=info)
   The functions that only touch the object (and daPyMng_c's types) on a scratch object, and the
   stocked items' accessors on the save slot's counts (randomised, put back). */
#define IF_SCRATCH 0x80380000u      /* (any guest memory: saved and restored around the self-test) */
static const gm_test_t if_tests[] = {
    GM_TEST(fn_800BB130, 0, ""), GM_TEST(fn_800BB170, 0, ""), GM_TEST(fn_800BB560, 0, ""),
    GM_TEST(fn_800BBB70, 0, "weE"), GM_TEST(fn_800BBBB0, GMV_RET, "we"),
    GM_TEST(SetMapEnemyInfo__7dInfo_cFiiii, 0, "wevv"), GM_TEST(FUN_800bbc40__7dInfo_cFiii, 0, "wev"),
    GM_TEST(GetMapEnemyInfo__7dInfo_cFiiRQ27dInfo_c7enemy_s, 0, "weE"),
    GM_TEST(fn_800BBC50, 0, "wv"), GM_TEST(fn_800BBC60, 0, "wv"), GM_TEST(fn_800BBC70, GMV_RET, "w"), GM_TEST(fn_800BBC80, GMV_RET, "w"),
    GM_TEST(AddStockPowerup, 0, "I"), GM_TEST(fn_800BB330, 0, "I"), GM_TEST(fn_800BB380, GMV_RET, "I"), GM_TEST(fn_800BB3C0, 0, "I"),
};
static void if_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < IF_SIZE + 0x20; a += 4) gm_set_u32(IF_SCRATCH + a, gm_rand());
    for (uint32_t i = 0; i < STOCK_ITEMS; i++) gm_set_u8(if_stock_p(GM_PASS) + i, (uint8_t)(gm_rand() % 101));   /* (0-100: past the cap too) */
}
static uint32_t if_arg(char k) {
    if (k == 'E') return IF_SCRATCH + IF_SIZE;  /* (an enemy_s just past the object) */
    if (k == 'I') return gm_rand() % STOCK_ITEMS;
    return 0xDEADBEEFu;
}
static void if_selftest(GM_CTX) {
    if (!gm_selftest_wanted("info")) return;
    const gptr r[] = { IF_SCRATCH, IF_SIZE + 0x20, PY_TYPE, 0x10, if_stock_p(GM_PASS), STOCK_ITEMS };
    const gm_selftest_t t = { "info", if_tests, (int)(sizeof if_tests / sizeof *if_tests), 300, r, 3, if_randomize, if_arg };
    gm_selftest(GM_PASS, &t);
}
