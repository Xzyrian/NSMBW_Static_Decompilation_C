/* gm_save_mng.c - dSaveMng_c, the save manager: the game's own class (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6 - redone on the game's code after the 8-player module, whose
 * own gm_save_mng.c went with it).
 *
 * dSaveMng_c (16,320 bytes) holds the save file as it is in memory: the header
 * (dMj2dHeader_c, gm_mj2d.c), the three slots and a "temp" copy of each (the quick save). The
 * file on the NAND is the same 16,288 bytes from the header on; dNandThread_c writes and reads
 * it. Names from NSMBW-Decomp / the module where they exist, otherwise "(by use)".
 *
 * The four save starts (startNandSave and the header-only / quick / temp saves) build the file
 * image in a 16 KB stack frame aligned to 32 bytes (stwux): gm_prologue.c's fixed frames can't
 * replay that, so those natives build it themselves (sm_aligned_*) and save / restore the
 * non-volatile registers through the game's own _savegpr / _restgpr, as the PowerPC code does.
 * Their copies are byte for byte; the registers are set as the PowerPC field-by-field copy
 * leaves them wherever it matters - at each copy loop's polls and before each call.
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- dSaveMng_c */
#define SM_P              0x8042A040u /* dSaveMng_c::m_instance (r13 - 22080) */
#define SM_SIZE           16320
#define SM_RESULT         0           /* u8: the last NAND operation's result (by use) */
#define SM_HEADER         32          /* dMj2dHeader_c */
#define SM_HEADER_SLOT    38          /*   s8 mLastSelectedFile (header + 6): the slot in play */
#define SM_HEADER_CRC     1724        /*   u32 its CRC (header + 1692) over header + 4 .. + 1692 */
#define SM_GAME           1728        /* dMj2dGame_c [3]: the slots */
#define SM_TEMP           9024        /* dMj2dGame_c [3]: the quick saves */
#define MH_SIZE           1696        /* dMj2dHeader_c */
#define MH_CRC_FROM       4
#define MH_CRC_LEN        1688
#define MJ_SIZE           2432        /* dMj2dGame_c */
#define MJ_CRC            2428        /*   u32 its CRC over the 2428 bytes before it */
#define MJ_SWITCH         7           /*   u8 (by use: dInfo_c's world map switch) */
#define MJ_FLAGS          2           /*   u8 (by use: bit 0 cleared by prepareSave) */
#define SLOTS             3
#define IMAGE_SIZE        16288       /* the file: header + 3 slots + 3 temps (= the manager from +32) */
#define IMG_TEMP          (MH_SIZE + SLOTS * MJ_SIZE)   /* (the temps in the file: 8992) */
#define MJ_CTOR           0x800CDEC0u /* dMj2dGame_c::dMj2dGame_c (the slots' array) */
#define MJ_DTOR           0x800E0290u /* dMj2dGame_c::~dMj2dGame_c (emitted here: fn_800E0290) */
/* ---- other classes */
#define NAND_P            0x80429FB8u /* dNandThread_c::m_instance (r13 - 22216) */
#define NAND_STATE        116         /*   s32 (by use: 0 = idle) */
#define INFO_P            0x80429F7Cu /* dInfo_c::m_instance (gm_info.c) */
#define INFO_SWITCH       896
#define INFO_KINOPIO      917         /*   u8 [10]: a Toad's stage per world */
#define WORLDS            10
#define MAP_ENEMIES       4
#define PY_TYPE           0x80354E60u /* daPyMng_c (gm_py_mng.c): mPlayerType[4] */
#define PY_MODE           0x80354E70u
#define PY_CREATE_ITEM    0x80354E80u
#define PY_REST           0x80354E90u
#define PY_COIN           0x80354EA0u
#define PY_SCORE          0x80429CC0u
#define PY_PLAYERS        4

/* dMj2dGame_c / dMj2dHeader_c (gm_mj2d.c) and dInfo_c (gm_info.c) */
void hle_fn_800CE570(ppc_context *ctx, uint8_t *base);   /* dMj2dHeader_c::dMj2dHeader_c */
void hle_fn_800CE580(ppc_context *ctx, uint8_t *base);   /* dMj2dHeader_c::initialize */
void hle_fn_800CE5F0(ppc_context *ctx, uint8_t *base);   /* dMj2dHeader_c::setSelectFileNo */
void hle_fn_800CE6C0(ppc_context *ctx, uint8_t *base);   /* dMj2dHeader_c::versionUpdate */
void hle_fn_800CDED0(ppc_context *ctx, uint8_t *base);   /* dMj2dGame_c::initialize */
void hle_fn_800CE020(ppc_context *ctx, uint8_t *base);   /* dMj2dGame_c::versionUpdate */
void hle_fn_800CE060(ppc_context *ctx, uint8_t *base);   /* setPlrID */
void hle_fn_800CE070(ppc_context *ctx, uint8_t *base);   /* getPlrID */
void hle_fn_800CE080(ppc_context *ctx, uint8_t *base);   /* setPlrMode */
void hle_fn_800CE090(ppc_context *ctx, uint8_t *base);   /* getPlrMode */
void hle_fn_800CE0A0(ppc_context *ctx, uint8_t *base);   /* setRest */
void hle_fn_800CE0B0(ppc_context *ctx, uint8_t *base);   /* getRest */
void hle_fn_800CE0C0(ppc_context *ctx, uint8_t *base);   /* setCreateItem */
void hle_fn_800CE0D0(ppc_context *ctx, uint8_t *base);   /* getCreateItem */
void hle_fn_800CE0E0(ppc_context *ctx, uint8_t *base);   /* setCoin */
void hle_fn_800CE0F0(ppc_context *ctx, uint8_t *base);   /* getCoin */
void hle_fn_800CE100(ppc_context *ctx, uint8_t *base);   /* setScore */
void hle_fn_800CE110(ppc_context *ctx, uint8_t *base);   /* getScore */
void hle_fn_800CE470(ppc_context *ctx, uint8_t *base);   /* the map enemies: scene, position, direction */
void hle_fn_800CE4B0(ppc_context *ctx, uint8_t *base);
void hle_fn_800CE4F0(ppc_context *ctx, uint8_t *base);
void hle_fn_800CE530(ppc_context *ctx, uint8_t *base);   /* setKinopioCourseNo */
void hle_fn_800CE550(ppc_context *ctx, uint8_t *base);   /* setIbaraNow */
void hle_fn_800BBBB0(ppc_context *ctx, uint8_t *base);   /* dInfo_c: a map enemy */
void hle_fn_800BBC70(ppc_context *ctx, uint8_t *base);   /* dInfo_c: a world's value (IF_WM_ARRAY_A) */

/* ================================================================== slots */
/* getSaveGame(slot) / getTempGame(slot): -1 = the slot in play */
static gptr sm_slot(GM_CTX, gptr self, uint32_t slot, uint32_t region) {
    R(0) = (uint32_t)(int8_t)slot; R(4) = slot;
    if (CMPS(R(0), -1) == 0) { R(0) = gm_u8(self + SM_HEADER_SLOT); R(4) = (uint32_t)(int8_t)R(0); }
    R(0) = (uint32_t)(int8_t)R(4); R(0) = (uint32_t)((int32_t)R(0) * MJ_SIZE);
    R(3) = self + R(0); R(3) += region;
    return R(3);
}
#define SAVE_GAME(ra, self, slot) (ctx->lr = (ra), sm_slot(GM_PASS, (self), (slot), SM_GAME))
#define TEMP_GAME(ra, self, slot) (ctx->lr = (ra), sm_slot(GM_PASS, (self), (slot), SM_TEMP))

/* copy n doublewords as the PowerPC loop does (lwz / lwzu, stw / stwu: registers s and d point a
   word before; the two words go through registers a and b), a poll on each back edge */
static void sm_copy8(GM_CTX, int s, int d, int a, int b, uint32_t n) {
    ctx->ctr = n;
    for (;;) {
        R(a) = gm_u32(R(s) + 4); R(s) += 8; R(b) = gm_u32(R(s));
        gm_set_u32(R(d) + 4, R(a)); R(d) += 8; gm_set_u32(R(d), R(b));
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
}
/* the bytes [from, to) of a copy without a loop (the PowerPC code: field by field) */
static void sm_bytes(GM_CTX, gptr dst, gptr src, uint32_t from, uint32_t to) {
    (void)ctx;
    for (uint32_t i = from; i < to; i++) gm_set_u8(dst + i, gm_u8(src + i));
}

/* saveGameCopy(dst, src) (by use: the file select's copy): a slot onto another, and a fresh
   quick save for it */
static void sm_saveGameCopy(GM_CTX, gptr self, uint32_t dst, uint32_t src) {
    R(0) = (uint32_t)(int8_t)dst; R(4) = (uint32_t)(int8_t)src;
    R(7) = (uint32_t)((int32_t)R(0) * MJ_SIZE); R(0) = MJ_SIZE / 8;
    R(5) = (uint32_t)((int32_t)R(4) * MJ_SIZE);
    R(4) = self + R(7); R(5) = self + R(5);
    R(6) = R(4) + SM_GAME - 4; R(5) += SM_GAME - 4;
    sm_copy8(GM_PASS, 5, 6, 4, 0, R(0));
    R(3) = self + R(7); R(3) += SM_TEMP;
    hle_fn_800CDED0(ctx, base);                 /* (a tail call: LR is the caller's) */
}

/* ================================================================== construction */
static void sm_ctor(GM_CTX, gptr self);
/* create(heap): the manager on that heap */
static void sm_create(GM_CTX, gptr heap) {
    I2_FN(0x800E0180u);
    R(3) = heap; BL(0x800E0194u, hle_fn_8016E4F0);   /* (mHeap: the current heap, the old one back) */
    NV_R(31, R(3));
    R(3) = SM_SIZE; R(4) = 32; BL(0x800E01A4u, fn_802B9230);   /* (operator new, aligned) */
    if (CMPS(R(3), 0) != 0) { ctx->lr = 0x800E01B0u; sm_ctor(GM_PASS, R(3)); }
    R(3) = R(31); BL(0x800E01B8u, hle_fn_8016E4F0);
}
static void sm_ctor(GM_CTX, gptr self) {
    I2_FN(0x800E01D0u);
    R(0) = 0; NV_R(29, self); gm_set_u8(self + SM_RESULT, 0);
    R(3) = self + SM_HEADER; BL(0x800E01FCu, hle_fn_800CE570);
    NV_R(30, 0x800D0000u); NV_R(31, 0x800E0000u);
    R(3) = R(29) + SM_GAME; R(6) = MJ_SIZE; R(4) = MJ_CTOR; R(5) = MJ_DTOR; R(7) = SLOTS;
    BL(0x800E021Cu, __construct_array_802DC9A0);
    R(3) = R(29) + SM_TEMP; R(4) = MJ_CTOR; R(5) = MJ_DTOR; R(6) = MJ_SIZE; R(7) = SLOTS;
    BL(0x800E0234u, __construct_array_802DC9A0);
    gm_set_u32(SM_P, R(29));
    R(3) = R(29) + SM_HEADER; BL(0x800E0240u, hle_fn_800CE580);
    for (NV_R(30, 0);;) {
        SAVE_GAME(0x800E0250u, R(29), (uint32_t)(int8_t)R(30)); BL(0x800E0254u, hle_fn_800CDED0);
        TEMP_GAME(0x800E0260u, R(29), (uint32_t)(int8_t)R(30)); BL(0x800E0264u, hle_fn_800CDED0);
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), SLOTS) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(29);
}
/* dMj2dGame_c's destructor (the slots' array) */
static void mj_dtor(GM_CTX, gptr self, int32_t del) {
    I2_FN(0x800E0290u);
    int none = CMPS(self, 0) == 0;
    NV_R(31, self);
    if (!none && CMPS(del, 0) > 0) BL(0x800E02B8u, __dl__FPv_802B9280);
    R(3) = R(31);
}

/* ================================================================== the file */
/* (by use: setNandData) the file the NAND thread loaded, into the manager - each part brought up
   to the current version */
static void sm_setNandData(GM_CTX, gptr self) {
    I2_FN(0x800E02D0u);
    gptr sp = gm_frame_sp;
    NV_R(27, self); BL(0x800E02ECu, fn_800CFBB0);   /* (dNandThread_c: its file buffer) */
    NV_R(28, R(3));
    R(3) = R(27) + SM_HEADER; R(4) = R(28); R(5) = MH_SIZE; BL(0x800E0300u, memcpy_80004364);
    R(3) = R(27) + SM_HEADER; BL(0x800E0308u, hle_fn_800CE6C0);
    NV_R(31, R(28) + MH_SIZE); NV_R(29, R(28) + IMG_TEMP); NV_R(30, R(27) + SM_GAME); NV_R(28, R(27) + SM_TEMP);
    for (NV_R(27, 0);;) {
        R(3) = R(30); R(4) = R(31); R(5) = MJ_SIZE; BL(0x800E032Cu, memcpy_80004364);
        R(3) = R(30); BL(0x800E0334u, hle_fn_800CE020);
        R(3) = R(28); R(4) = R(29); R(5) = MJ_SIZE; BL(0x800E0344u, memcpy_80004364);
        R(3) = R(28); BL(0x800E034Cu, hle_fn_800CE020);
        NV_R(27, R(27) + 1); NV_R(30, R(30) + MJ_SIZE);
        int more = CMPS(R(27), SLOTS) < 0;
        NV_R(29, R(29) + MJ_SIZE); NV_R(28, R(28) + MJ_SIZE); NV_R(31, R(31) + MJ_SIZE);
        if (!more) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}
/* (by use: getNandResult) the last NAND operation's result, cleared once the thread is idle */
static uint32_t sm_getNandResult(GM_CTX, gptr self) {
    R(4) = gm_u32(NAND_P); R(0) = gm_u32(R(4) + NAND_STATE);
    if (CMPS(R(0), 0) == 0) { R(0) = 0; gm_set_u8(self + SM_RESULT, 0); }
    R(3) = gm_u8(self + SM_RESULT); return R(3);
}
static uint32_t sm_isNandBusy(GM_CTX) {
    R(3) = gm_u32(NAND_P); R(3) = gm_u32(R(3) + NAND_STATE);
    R(0) = (uint32_t)-(int32_t)R(3); R(0) |= R(3); R(3) = R(0) >> 31; return R(3);
}
/* (by use: calcHeaderCRC) and calcCRC: the header's and every slot's CRC */
static void sm_calcHeaderCRC(GM_CTX, gptr self) {
    I2_FN(0x800E0470u);
    R(4) = MH_CRC_LEN; NV_R(31, self);
    R(3) = self + SM_HEADER + MH_CRC_FROM; BL(0x800E0490u, fn_8015F130);   /* (sCrc: the CRC-32) */
    gm_set_u32(R(31) + SM_HEADER_CRC, R(3));
}
static void sm_calcCRC(GM_CTX, gptr self) {
    I2_FN(0x800E04B0u);
    NV_R(29, self);
    ctx->lr = 0x800E04D0u; sm_calcHeaderCRC(GM_PASS, self);
    for (NV_R(31, 0);;) {
        NV_R(30, SAVE_GAME(0x800E04E0u, R(29), (uint32_t)(int8_t)R(31)));
        R(4) = MJ_CRC; BL(0x800E04ECu, fn_8015F130);
        gm_set_u32(R(30) + MJ_CRC, R(3));
        NV_R(30, TEMP_GAME(0x800E04FCu, R(29), (uint32_t)(int8_t)R(31)));
        R(4) = MJ_CRC; BL(0x800E0508u, fn_8015F130);
        NV_R(31, R(31) + 1); gm_set_u32(R(30) + MJ_CRC, R(3));
        if (CMPS(R(31), SLOTS) >= 0) break;
        GM_LOOP();
    }
}

/* ================================================================== the save starts
   The frame: sp & 31 more than 16,352 bytes (subfic, stwux), the caller's sp kept in r12 and at
   the new sp; LR at the caller's sp + 4; the saved registers below the caller's sp. */
static gptr sm_aligned_enter(GM_CTX) {
    R(11) = R(1) & 0x1Fu; R(12) = R(1);
    uint32_t a = R(11); R(11) = 0xFFFFC020u - a; ctx->xer_ca = 0xFFFFC020u >= a;
    uint32_t n = R(1) + R(11); gm_set_u32(n, R(1)); R(1) = n;
    R(0) = ctx->lr;
    return R(1);
}
/* (with _savegpr: r11 = the caller's sp) */
static gptr sm_aligned_enter_gpr(GM_CTX, uint32_t ra, void (*save)(ppc_context *, uint8_t *)) {
    gptr sp = sm_aligned_enter(GM_PASS);
    R(11) = R(12); gm_set_u32(R(12) + 4, R(0));
    ctx->lr = ra; save(ctx, base);
    return sp;
}
static void sm_aligned_leave_gpr(GM_CTX, uint32_t ra, void (*restore)(ppc_context *, uint8_t *)) {
    R(10) = gm_u32(R(1)); R(11) = R(10);
    ctx->lr = ra; restore(ctx, base);
    R(0) = gm_u32(R(10) + 4); ctx->lr = R(0); R(1) = R(10);
}
/* the header into the file image (sp + 32), as the PowerPC code copies it: a word, two bytes,
   105 + 105 doublewords, the last 8 bytes; registers t (a byte, then the loops' first word),
   s / d (the pointers) */
static void sm_image_header(GM_CTX, gptr self, gptr img, int t, int s, int d) {
    R(t) = gm_u32(self + SM_HEADER); R(0) = 105;
    gm_set_u32(img, R(t));
    R(d) = img + 4; R(s) = self + SM_HEADER + 4;
    sm_bytes(GM_PASS, img, self + SM_HEADER, 4, 8);
    R(t) = gm_u8(self + SM_HEADER + 7);
    sm_copy8(GM_PASS, s, d, t, 0, R(0));
    R(0) = 105; R(d) = img + 844; R(s) = self + SM_HEADER + 844;
    sm_copy8(GM_PASS, s, d, t, 0, R(0));
    sm_bytes(GM_PASS, img, self + SM_HEADER, 1688, MH_SIZE);
    R(0) = gm_u32(self + SM_HEADER + 1692);
}
/* startNandSave: the whole file (header, slots, temps) to the NAND */
static void sm_slot_into_image(GM_CTX, gptr img, gptr g, int temp) {
    /* as startNandSave copies a slot: the first 108 bytes field by field, 210 doublewords, 8, a
       few fields, 52, the rest */
    sm_bytes(GM_PASS, img, g, 0, 108);
    R(0) = gm_u32(g + 104); R(4) = gm_u32(g + 92); R(5) = g + 104; R(6) = img + 104;
    sm_copy8(GM_PASS, 5, 6, 4, 0, R(29));
    R(8) = R(6); R(7) = R(5);
    sm_copy8(GM_PASS, 7, 8, 4, 0, R(30));
    sm_bytes(GM_PASS, img, g, 1852, 1988);
    R(6) = img + 1984; R(5) = g + 1984; R(0) = gm_u32(g + 1984); R(4) = gm_u32(g + 1980);
    sm_copy8(GM_PASS, 5, 6, 4, 0, R(31));
    sm_bytes(GM_PASS, img, g, 2404, MJ_SIZE);
    if (!temp) { R(4) = (uint32_t)(int8_t)R(27); R(5) = gm_u32(g + 2417); }
    else { NV_R(27, R(27) + 1); CMPS(R(27), SLOTS); R(4) = gm_u32(g + 2417); }
    R(0) = gm_u32(g + MJ_CRC);
}
static void sm_startNandSave(GM_CTX, gptr self) {
    gptr sp = sm_aligned_enter_gpr(GM_PASS, 0x800E0560u, __save_gpr_entry_802DCD70);
    gptr img = sp + 32;
    NV_R(26, self);
    sm_image_header(GM_PASS, self, img, 4, 5, 6);
    NV_R(28, img); NV_R(27, 0); NV_R(29, 210); NV_R(30, 8); NV_R(31, 52);
    for (;;) {
        gptr g = SAVE_GAME(0x800E060Cu, R(26), (uint32_t)(int8_t)R(27));
        sm_slot_into_image(GM_PASS, R(28) + MH_SIZE, g, 0);
        R(3) = R(26);
        g = TEMP_GAME(0x800E08F8u, R(3), R(4));
        sm_slot_into_image(GM_PASS, R(28) + IMG_TEMP, g, 1);
        int more = CR_BIT(ctx, 0);
        NV_R(28, R(28) + MJ_SIZE);
        if (!more) break;
        GM_LOOP();
    }
    R(3) = gm_u32(NAND_P); R(4) = img;
    BL(0x800E0BF8u, fn_800CF080);               /* (dNandThread_c: write the file) */
    gm_set_u8(R(26) + SM_RESULT, (uint8_t)R(3)); R(3) &= 0xFF;
    sm_aligned_leave_gpr(GM_PASS, 0x800E0C0Cu, __restore_gpr_entry_802DCDBC);
}
/* (by use: startHeaderSave) only the header: the file as last loaded / saved, the slot in play
   as that file has it, the header's CRC */
static void sm_startHeaderSave(GM_CTX, gptr self) {
    gptr sp = sm_aligned_enter(GM_PASS);
    gm_set_u32(R(12) + 4, R(0)); gm_set_u32(R(12) - 4, R(31));
    gptr img = sp + 32;
    R(31) = self; BL(0x800E0C44u, fn_800CFBB0);
    R(4) = R(3); R(3) = img; R(5) = IMAGE_SIZE; BL(0x800E0C54u, memcpy_80004364);
    R(0) = gm_u8(img + 6); R(3) = R(31) + SM_HEADER; R(4) = (uint32_t)(int8_t)R(0);
    BL(0x800E0C64u, hle_fn_800CE5F0);
    R(3) = R(31); ctx->lr = 0x800E0C6Cu; sm_calcHeaderCRC(GM_PASS, R(3));
    sm_image_header(GM_PASS, R(31), img, 3, 4, 5);
    R(4) = img; R(3) = gm_u32(NAND_P);
    BL(0x800E0D00u, fn_800CF080);
    gm_set_u8(R(31) + SM_RESULT, (uint8_t)R(3)); R(3) &= 0xFF;
    R(10) = gm_u32(R(1)); R(31) = gm_u32(R(10) - 4); R(0) = gm_u32(R(10) + 4); ctx->lr = R(0); R(1) = R(10);
}
/* (by use: startQuickSave / startTempSave) the file as last loaded / saved with this header, and
   the slot in play (quick) or its temp (temp) as that slot's temp */
static void sm_startTempSave(GM_CTX, gptr self, int fromTemp) {
    const uint32_t o = fromTemp ? 0x4B0u : 0;   /* (the two functions are the same code) */
    gptr sp = sm_aligned_enter_gpr(GM_PASS, 0x800E0D40u + o, __save_gpr_entry_802DCD6C);
    gptr img = sp + 32;
    NV_R(31, self); BL(0x800E0D48u + o, fn_800CFBB0);
    R(4) = R(3); R(3) = img; R(5) = IMAGE_SIZE; BL(0x800E0D58u + o, memcpy_80004364);
    sm_image_header(GM_PASS, R(31), img, 3, 4, 5);
    R(3) = R(31);
    NV_R(25, (uint32_t)(int8_t)gm_u8(img + 6));
    R(4) = R(25);
    gptr g = fromTemp ? TEMP_GAME(0x800E12A0u, R(3), R(4)) : SAVE_GAME(0x800E0DF0u, R(3), R(4));
    R(0) = (uint32_t)((int32_t)R(25) * MJ_SIZE);
    const uint32_t O = R(0);
    gptr t = sp + 32 + IMG_TEMP + O;            /* (the slot's temp in the file) */
    /* the first 108 bytes, field by field; the registers as that leaves them */
    sm_bytes(GM_PASS, t, g, 0, 108);
    R(4) = 210; R(5) = sp + 9132; R(6) = g + 104; R(7) = sp + 9128 + O; R(8) = gm_u32(g + 104);
    R(9) = sp + 9066; R(10) = sp + 9062; R(11) = sp + 9058; R(12) = sp + 9054;
    NV_R(25, sp + 9030); NV_R(26, sp + 9031); NV_R(27, sp + 9032); NV_R(28, sp + 9040 + O);
    NV_R(29, gm_u32(g + 16)); NV_R(30, sp + 9050);
    sm_copy8(GM_PASS, 6, 7, 5, 4, R(4));
    R(5) = sp + 10812; R(4) = 8; R(10) = R(5) + O; R(9) = g + 1784; R(10) -= 4;
    sm_copy8(GM_PASS, 9, 10, 5, 4, R(4));
    sm_bytes(GM_PASS, t, g, 1852, 1988);
    R(4) = 52; R(5) = gm_u32(g + 1984); R(6) = g + 1984; R(7) = sp + 11012 + O - 4; R(8) = gm_u32(g + 1980);
    R(9) = sp + 10972 + O; R(10) = sp + 10932 + O; R(11) = sp + 10892 + O; R(12) = sp + 10882 + O;
    sm_copy8(GM_PASS, 6, 7, 5, 4, R(4));
    sm_bytes(GM_PASS, t, g, 2404, MJ_SIZE);
    R(4) = img; R(5) = sp + 11452; R(6) = gm_u8(g + 2427); R(7) = gm_u32(g + 2417); R(8) = sp + 11433 + O;
    R(3) = gm_u32(NAND_P);
    BL(0x800E11A0u + o, fn_800CF080);
    gm_set_u8(R(31) + SM_RESULT, (uint8_t)R(3)); R(3) &= 0xFF;
    sm_aligned_leave_gpr(GM_PASS, 0x800E11B4u + o, __restore_gpr_entry_802DCDB8);
}

/* ================================================================== the live state <-> the slot */
/* (by use: prepareSave) the players, the score, the world map's enemies and Toad stages, the
   thorns (ibara) and the switch into the slot in play, before a save */
static void sm_prepareSave(GM_CTX, gptr self) {
    I2_FN(0x800E1690u);
    gptr sp = gm_frame_sp;
    R(4) = (uint32_t)-1; SAVE_GAME(0x800E16ACu, self, R(4));
    NV_R(30, gm_u32(INFO_P)); NV_R(31, R(3));
    BL(0x800E16B8u, fn_800B5400);
    R(4) = gm_u32(PY_SCORE); R(3) = R(31); BL(0x800E16C4u, hle_fn_800CE100);
    NV_R(25, PY_TYPE); NV_R(26, PY_MODE); NV_R(27, PY_REST); NV_R(28, PY_CREATE_ITEM); NV_R(29, PY_COIN);
    for (NV_R(23, 0);;) {                       /* (player i plays character mPlayerType[i]) */
        NV_R(22, gm_u32(R(25)));
        R(3) = R(31); R(5) = R(23); R(4) = R(22); BL(0x800E1704u, hle_fn_800CE060);
        NV_R(24, R(22) << 2);
        R(3) = R(31); R(0) = gm_u32(R(26) + R(24)); R(4) = R(22); R(5) = R(0) & 0xFF; BL(0x800E171Cu, hle_fn_800CE080);
        R(0) = gm_u32(R(27) + R(24)); R(3) = R(31); R(4) = R(22); R(5) = R(0) & 0xFF; BL(0x800E1730u, hle_fn_800CE0A0);
        R(0) = gm_u32(R(28) + R(24)); R(3) = R(31); R(4) = R(22); R(5) = R(0) & 0xFF; BL(0x800E1744u, hle_fn_800CE0C0);
        R(0) = gm_u32(R(29) + R(24)); R(3) = R(31); R(4) = R(22); R(5) = (uint32_t)(int8_t)R(0); BL(0x800E1758u, hle_fn_800CE0E0);
        NV_R(23, R(23) + 1); NV_R(25, R(25) + 4);
        if (CMPS(R(23), PY_PLAYERS) >= 0) break;
        GM_LOOP();
    }
    for (NV_R(22, 0);;) {                       /* (each world: its map enemies, its Toad stage) */
        for (NV_R(23, 0);;) {
            R(3) = R(30); R(4) = R(22); R(5) = R(23); BL(0x800E1780u, hle_fn_800BBBB0);
            NV_R(29, R(3));
            R(3) = R(31); R(0) = gm_u32(R(29)); R(4) = R(22); R(5) = R(23); R(6) = R(0) & 0xFF; BL(0x800E179Cu, hle_fn_800CE470);
            R(0) = gm_u32(R(29) + 4); R(3) = R(31); R(4) = R(22); R(5) = R(23); R(6) = R(0) & 0xFF; BL(0x800E17B4u, hle_fn_800CE4B0);
            R(0) = gm_u32(R(29) + 8); R(3) = R(31); R(4) = R(22); R(5) = R(23); R(6) = R(0) & 0xFF; BL(0x800E17CCu, hle_fn_800CE4F0);
            NV_R(23, R(23) + 1);
            if (CMPS(R(23), MAP_ENEMIES) >= 0) break;
            GM_LOOP();
        }
        R(0) = R(22) & 0xFF; R(3) = R(31); R(5) = R(30) + R(0); R(4) = R(22);
        R(5) = gm_u8(R(5) + INFO_KINOPIO); BL(0x800E17F0u, hle_fn_800CE530);
        NV_R(22, R(22) + 1);
        if (CMPS(R(22), WORLDS) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(30); R(4) = 4; BL(0x800E1808u, hle_fn_800BBC70);
    R(4) = R(3); R(3) = R(31); BL(0x800E1814u, hle_fn_800CE550);
    R(0) = gm_u8(R(30) + INFO_SWITCH); R(11) = sp + 48;
    gm_set_u8(R(31) + MJ_SWITCH, (uint8_t)R(0));
    R(0) = gm_u8(R(31) + MJ_FLAGS) & 0xFE; gm_set_u8(R(31) + MJ_FLAGS, (uint8_t)R(0));
}
/* initLoadGame(slot): the slot becomes the one in play, its players and score into daPyMng_c */
static void sm_initLoadGame(GM_CTX, gptr self, uint32_t slot) {
    I2_FN(0x800E1840u);
    gptr sp = gm_frame_sp;
    NV_R(24, self); R(4) = (uint32_t)(int8_t)slot; R(3) = self + SM_HEADER; BL(0x800E1864u, hle_fn_800CE5F0);
    R(4) = (uint32_t)-1; NV_R(25, SAVE_GAME(0x800E1870u, R(24), R(4)));
    BL(0x800E1878u, hle_fn_800CE110);
    gm_set_u32(PY_SCORE, R(3));
    NV_R(26, PY_TYPE); NV_R(27, PY_MODE); NV_R(28, PY_REST); NV_R(29, PY_CREATE_ITEM); NV_R(30, PY_COIN);
    NV_R(24, 0);
    for (NV_R(31, 0);;) {                       /* (character c: the player playing it, its power-up, lives, item, coins) */
        R(3) = R(25); R(4) = R(24); BL(0x800E18B8u, hle_fn_800CE070);
        R(0) = R(3) << 2; R(3) = R(25); gm_set_u32(R(26) + R(0), R(24));
        R(4) = R(24); BL(0x800E18CCu, hle_fn_800CE090);
        R(0) = R(3) & 0xFF; gm_set_u32(R(27) + R(31), R(0));
        R(3) = R(25); R(4) = R(24); BL(0x800E18E0u, hle_fn_800CE0B0);
        R(0) = R(3) & 0xFF; gm_set_u32(R(28) + R(31), R(0));
        R(3) = R(25); R(4) = R(24); BL(0x800E18F4u, hle_fn_800CE0D0);
        R(0) = R(3) & 0xFF; gm_set_u32(R(29) + R(31), R(0));
        R(3) = R(25); R(4) = R(24); BL(0x800E1908u, hle_fn_800CE0F0);
        NV_R(24, R(24) + 1); R(0) = (uint32_t)(int8_t)R(3);
        int more = CMPS(R(24), PY_PLAYERS) < 0;
        gm_set_u32(R(30) + R(31), R(0)); NV_R(31, R(31) + 4);
        if (!more) break;
        GM_LOOP();
    }
    BL(0x800E1924u, hle_fn_80060EF0);           /* (daPyMng_c, gm_py_mng.c) */
    BL(0x800E1928u, fn_80102A80);
    R(11) = sp + 48;
}
/* loadQuickSaveData(slot): the slot becomes the one in play, its quick save copied over it */
static void sm_loadQuickSaveData(GM_CTX, gptr self, uint32_t slot) {
    I2_FN(0x800E1940u);
    R(4) = (uint32_t)(int8_t)slot; NV_R(30, self);
    R(3) = self + SM_HEADER; BL(0x800E1964u, hle_fn_800CE5F0);
    R(4) = (uint32_t)-1; NV_R(31, TEMP_GAME(0x800E1970u, R(30), R(4)));
    R(3) = R(30); R(4) = (uint32_t)-1; SAVE_GAME(0x800E1980u, R(3), R(4));
    R(4) = R(31); R(5) = MJ_SIZE; BL(0x800E198Cu, memcpy_80004364);
}

/* ================================================================== hle entry points
   Verified memory: the manager, daPyMng_c's arrays and score. The NAND starts (and create: it
   allocates) can't run twice - the strict A/B covers them. */
#define A(i) GM_ARG(i)
#define SM_MEM  A(0), SM_SIZE, PY_TYPE, 0x50, PY_SCORE, 4, SM_P, 4
static void sm_selftest(GM_CTX);
GM_HLE_VOID(create__10dSaveMng_cFPQ23EGG4Heap, 0, 0)               { sm_create(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800E01D0, SM_MEM)                                    { sm_ctor(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800E0290, A(0), MJ_SIZE)                             { mj_dtor(GM_PASS, A(0), (int32_t)A(1)); }
GM_HLE_VOID(fn_800E02D0, SM_MEM)                                    { sm_setNandData(GM_PASS, A(0)); }
GM_HLE_INT (getSaveGame__10dSaveMng_cFSc, SM_MEM)                   { sm_selftest(GM_PASS); sm_slot(GM_PASS, A(0), A(1), SM_GAME); }
GM_HLE_INT (getTempGame__10dSaveMng_cFSc, SM_MEM)                   { sm_slot(GM_PASS, A(0), A(1), SM_TEMP); }
GM_HLE_VOID(fn_800E03E0, SM_MEM)                                    { sm_saveGameCopy(GM_PASS, A(0), A(1), A(2)); }
GM_HLE_INT (fn_800E0430, SM_MEM)                                    { sm_getNandResult(GM_PASS, A(0)); }
GM_HLE_INT (isNandBusy__10dSaveMng_cFv, SM_MEM)                     { sm_isNandBusy(GM_PASS); }
GM_HLE_VOID(fn_800E0470, SM_MEM)                                    { sm_calcHeaderCRC(GM_PASS, A(0)); }
GM_HLE_VOID(calcCRC__10dSaveMng_cFv, SM_MEM)                        { sm_calcCRC(GM_PASS, A(0)); }
GM_HLE_VOID(startNandSave__10dSaveMng_cFv, 0, 0)                    { sm_startNandSave(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800E0C20, 0, 0)                                      { sm_startHeaderSave(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800E0D20, 0, 0)                                      { sm_startTempSave(GM_PASS, A(0), 0); }
GM_HLE_VOID(fn_800E11D0, 0, 0)                                      { sm_startTempSave(GM_PASS, A(0), 1); }
GM_HLE_VOID(startNandLoad__10dSaveMng_cFv, 0, 0)                    { R(3) = gm_u32(NAND_P); fn_800CF520(ctx, base); }   /* (dNandThread_c: load; a tail call) */
GM_HLE_VOID(fn_800E1690, SM_MEM)                                    { sm_prepareSave(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800E1840, SM_MEM)                                    { sm_initLoadGame(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_800E1940, SM_MEM)                                    { sm_loadQuickSaveData(GM_PASS, A(0), A(1)); }

/* ================================================================== self-test (RT_GM_SELFTEST=save)
   The functions that only touch the manager, on a scratch manager (the slot in play kept valid). */
#define SM_SCRATCH 0x80380000u      /* (any guest memory: saved and restored around the self-test) */
static const gm_test_t sm_tests[] = {
    GM_TEST(getSaveGame__10dSaveMng_cFSc, GMV_RET, "L"), GM_TEST(getTempGame__10dSaveMng_cFSc, GMV_RET, "L"),
    GM_TEST(fn_800E03E0, 0, "ll"), GM_TEST(fn_800E0470, 0, ""), GM_TEST(calcCRC__10dSaveMng_cFv, 0, ""),
    GM_TEST(fn_800E0430, GMV_RET, ""), GM_TEST(isNandBusy__10dSaveMng_cFv, GMV_RET, ""),
};
static void sm_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < SM_SIZE; a += 4) gm_set_u32(SM_SCRATCH + a, gm_rand());
    gm_set_u8(SM_SCRATCH + SM_HEADER_SLOT, (uint8_t)(gm_rand() % SLOTS));
}
static uint32_t sm_arg(char k) {
    if (k == 'l') return gm_rand() % SLOTS;                        /* a slot */
    if (k == 'L') return gm_rand() % 4 == 0 ? 0xFFFFFFFFu : gm_rand() % SLOTS;   /* a slot or -1 (the one in play) */
    return 0xDEADBEEFu;
}
static void sm_selftest(GM_CTX) {
    if (!gm_selftest_wanted("save")) return;
    const gptr r[] = { SM_SCRATCH, SM_SIZE };
    const gm_selftest_t t = { "save", sm_tests, (int)(sizeof sm_tests / sizeof *sm_tests), 300, r, 1, sm_randomize, sm_arg };
    gm_selftest(GM_PASS, &t);
}
