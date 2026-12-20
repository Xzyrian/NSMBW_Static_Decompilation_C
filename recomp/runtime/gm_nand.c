/* gm_nand.c - dNandThread_c, the save file's thread: the game's own class (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6 - redone on the game's code after the 8-player module, whose
 * own gm_d_nand.c went with it).
 *
 * dNandThread_c (128 bytes, an mOSThread) waits on a condition for a command from the game
 * thread (cmdExistCheck, cmdSpaceCheck, cmdSave, cmdLoad, cmdDelete) and runs it: the NAND
 * library calls on wiimj2d.sav (16,288 bytes: dSaveMng_c's header, slots and temps, gm_save_mng.c)
 * and banner.bin (the Wii menu's banner and icon). Each NAND result goes through setResult into
 * the thread's own result (0 ok ... 8, NR_*), which dSaveMng_c reports to the game.
 * Names from NSMBW-Decomp where they exist, otherwise "(by use)".
 *
 * Its constructor builds a file image in a 16 KB stack frame aligned to 32 bytes, as the save
 * manager's save starts do (gm_aligned.h). The thread's loop (run) is native too: it blocks in
 * OSWaitCond like the PowerPC code (the guest threads are fibers with stacks of their own).
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
#include "gm_aligned.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- dNandThread_c */
#define ND_P              0x80429FB8u /* dNandThread_c::m_instance (r13 - 22216) */
#define ND_SIZE           128
#define ND_THREAD         8           /* OSThread * (mOSThread) */
#define ND_VTABLE         0x80317A30u
#define ND_IF             80          /* (by use: an interface: its vtable set twice, base then own) */
#define ND_IF_VTABLE_BASE 0x80317A54u
#define ND_IF_VTABLE      0x80317A48u
#define ND_MUTEX          84          /* OSMutex */
#define ND_COND           108         /* OSCond */
#define ND_CMD            116         /* s32: the command (CMD_*), 0 = idle */
#define ND_RESULT         120         /* s32: the last result (NR_*) */
#define ND_EXISTS         124         /* u8: both files there (existCheck) */
#define ND_STACK          16384       /* the thread's stack */
#define CMD_EXIST_CHECK   1
#define CMD_SPACE_CHECK   2
#define CMD_DELETE        3
#define CMD_SAVE          4
#define CMD_LOAD          5
#define CMD_QUIT          6
#define NR_OK             0           /* (by use: the NAND library's results as the game tells them apart) */
#define NR_CORRUPT        1
#define NR_NO_BLOCKS      2
#define NR_NO_FILES       3
#define NR_BUSY           4
#define NR_ERROR          5
#define NR_BROKEN         6           /* (also: the file's size, its "SMNE" or a CRC wrong) */
#define NR_SPACE_BLOCKS   7           /* (spaceCheck: not enough room) */
#define NR_SPACE_FILES    8
#define RESULT_TABLE      0x803179F0u /* setResult's jump table: NAND result + 15 (-15 .. 0) */
#define RESULT_CASES      0x800CFB54u /* its cases, 12 bytes apart: the results in RESULT_CASE_VALUES */
/* ---- the files */
#define PATH_SAVE         0x802F118Cu /* "wiimj2d.sav" */
#define PATH_BANNER       0x802F1180u /* "banner.bin" */
#define PATH_TMP_BANNER   0x802F1170u /* "/tmp/banner.bin" */
#define NAND_PERM         60          /* (rw for owner and group, r for others) */
#define NAND_READ         1
#define NAND_WRITE        2
#define NAND_BUF          0x8035DCC0u /* the file as last loaded / to save (getBuffer) */
#define FILE_SIZE         16288
#define NAND_TMP          0x80359CC0u /* NANDSafeOpen's copy buffer */
#define NAND_TMP_SIZE     16384
#define FILE_MAGIC        0x80427C6Cu /* "SMNE": the file's first 4 bytes */
#define MH_SIZE           1696        /* dMj2dHeader_c: CRC over + 4 .. + 1692, at + 1692 */
#define MH_CRC            1692
#define MJ_SIZE           2432        /* dMj2dGame_c: CRC over the 2428 bytes before it */
#define MJ_CRC            2428
#define FILE_TEMP         (MH_SIZE + 3 * MJ_SIZE)
#define SLOTS             3
#define BANNER            0x80361C60u /* NANDBanner (by use: written to banner.bin) */
#define BANNER_FLAGS      8           /*   u16 */
#define BANNER_IMAGE      160         /*   the banner picture, 24,576 bytes */
#define BANNER_ICON       24736       /*   the icon, 4,608 bytes */
#define BANNER_SIZE       0x72A0      /*   (29,344: one icon) */
#define BANNER_MSG        0x15F91     /* the banner's title / subtitle message (90001) */
#define ARC_HOLDER_P      0x8042A038u /* (r13 - 22088; by use: its + 4 holds the save banner's archive) */
#define ARC_DIR           0x803179E4u /* "save_banner" */
#define ARC_BANNER        0x803179D0u /* "save_banner_US.bti" */
#define ARC_ICON_P        0x80427C68u /* -> the icon's file name */
#define BTI_DATA          28          /* a .bti: the image data's offset */
#define SM_P              0x8042A040u /* dSaveMng_c::m_instance (gm_save_mng.c) */
#define SM_HEADER         32
#define SM_SIZE_IMAGE     FILE_SIZE

void hle_getSaveGame__10dSaveMng_cFSc(ppc_context *ctx, uint8_t *base);
void hle_getTempGame__10dSaveMng_cFSc(ppc_context *ctx, uint8_t *base);

/* ================================================================== results */
/* setResult(nand result): the thread's result for it */
static void nd_setResult(GM_CTX, gptr self, uint32_t code) {
    static const uint8_t value[7] = { 0, 1, 2, 3, 4, 6, 5 };     /* (the cases in address order) */
    R(0) = code + 15;
    if (CMPU(R(0), 15) > 0) { R(0) = NR_ERROR; gm_set_u32(self + ND_RESULT, R(0)); return; }
    R(4) = RESULT_TABLE; R(0) <<= 2;
    R(4) = gm_u32(R(4) + R(0)); ctx->ctr = R(4);
    uint32_t k = (R(4) - RESULT_CASES) / 12;
    if (R(4) < RESULT_CASES || k > 6 || (R(4) - RESULT_CASES) % 12) rt_fatal("dNandThread_c::setResult: jump table entry %08X", R(4));
    R(0) = value[k]; gm_set_u32(self + ND_RESULT, R(0));
}
#define SET_RESULT(ra) (ctx->lr = (ra), nd_setResult(GM_PASS, R(3), R(4)))
/* r0 = (v == what), CR0 from it (cntlzw, srwi 5) */
static uint32_t nd_is(GM_CTX, uint32_t v, uint32_t what) { R(0) = cntlzw(v - what) >> 5; CR0(ctx, R(0)); return R(0); }

/* ================================================================== construction */
static void nd_ctor(GM_CTX, gptr self) {
    gptr sp = gm_aligned_enter_gpr(GM_PASS, 0x800CEC30u, __save_gpr_entry_802DCD74);
    R(6) = R(4); R(7) = R(5); NV_R(27, self);
    R(4) = ND_STACK; R(5) = 0; BL(0x800CEC48u, hle_fn_802BA3B0);       /* (mOSThread: stack, priority) */
    R(3) = ND_VTABLE; gm_set_u32(R(27), R(3));
    R(4) = ND_IF_VTABLE_BASE; gm_set_u32(R(27) + ND_IF, R(4));
    R(3) = R(27) + ND_MUTEX; BL(0x800CEC68u, OSInitMutex_801B2E20);
    R(4) = ND_IF_VTABLE; R(3) = R(27) + ND_COND; gm_set_u32(R(27) + ND_IF, R(4));
    BL(0x800CEC7Cu, fn_801B3140);              /* (OSInitCond) */
    R(0) = 0; gm_set_u32(R(27) + ND_CMD, 0);
    /* the file as the save manager has it now (its header, slots, temps), as the "last loaded" */
    R(3) = sp + 32; R(5) = MH_SIZE; NV_R(29, gm_u32(SM_P));
    gm_set_u32(ND_P, R(27));
    R(4) = R(29) + SM_HEADER; BL(0x800CEC9Cu, hle_memcpy);
    NV_R(31, sp + 32 + MH_SIZE); NV_R(30, sp + 32 + FILE_TEMP);
    for (NV_R(28, 0);;) {
        R(3) = R(29); R(4) = (uint32_t)(int8_t)R(28); BL(0x800CECB4u, hle_getSaveGame__10dSaveMng_cFSc);
        R(4) = R(3); R(3) = R(31); R(5) = MJ_SIZE; BL(0x800CECC4u, hle_memcpy);
        R(3) = R(29); R(4) = (uint32_t)(int8_t)R(28); BL(0x800CECD0u, hle_getTempGame__10dSaveMng_cFSc);
        R(4) = R(3); R(3) = R(30); R(5) = MJ_SIZE; BL(0x800CECE0u, hle_memcpy);
        NV_R(28, R(28) + 1); NV_R(30, R(30) + MJ_SIZE);
        int more = CMPS(R(28), SLOTS) < 0;
        NV_R(31, R(31) + MJ_SIZE);
        if (!more) break;
        GM_LOOP();
    }
    R(3) = NAND_BUF; R(4) = sp + 32; R(5) = FILE_SIZE; BL(0x800CED08u, hle_memcpy);
    R(3) = R(27);
    gm_aligned_leave_gpr(GM_PASS, 0x800CED18u, __restore_gpr_entry_802DCDC0);
}
/* the destructor; and two plain ones emitted here (by use: the interface at + 80's) */
static void nd_dtor(GM_CTX, gptr self, int32_t del) {
    I2_FN(0x800CEDB0u);
    int none = CMPS(self, 0) == 0;
    NV_R(31, (uint32_t)del); NV_R(30, self);
    if (!none) {
        R(0) = 0; gm_set_u32(ND_P, 0);
        R(4) = 0; BL(0x800CEDE8u, hle_fn_802BA500);   /* (mOSThread's destructor) */
        if (CMPS(R(31), 0) > 0) { R(3) = R(30); BL(0x800CEDF8u, hle___dl__FPv); }
    }
    R(3) = R(30);
}
static void nd_plain_dtor(GM_CTX, uint32_t fn, gptr self, int32_t del) {
    I2_FN(fn); /* FNADDR 0x800CED30 0x800CED70 */
    int none = CMPS(self, 0) == 0;
    NV_R(31, self);
    if (!none && CMPS(del, 0) > 0) BL(fn + 0x28, hle___dl__FPv);
    R(3) = R(31);
}
/* create(heap): the thread on that heap, one priority above the caller's, started */
static void nd_create(GM_CTX, gptr heap) {
    I2_FN(0x800CFAB0u);
    R(3) = heap; BL(0x800CFAC8u, hle_fn_8016E4F0);   /* (mHeap: the current heap, the old one back) */
    NV_R(30, R(3));
    R(3) = ND_SIZE; BL(0x800CFAD4u, hle___nw__FUl);
    int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (!none) {
        BL(0x800CFAE4u, hle_OSGetCurrentThread); BL(0x800CFAE8u, hle_OSGetThreadPriority);
        R(4) = R(3); R(3) = R(31); R(4) -= 1; R(5) = 0;
        ctx->lr = 0x800CFAFCu; nd_ctor(GM_PASS, R(3));
        NV_R(31, R(3));
    }
    R(3) = R(30); BL(0x800CFB08u, hle_fn_8016E4F0);
    R(3) = gm_u32(R(31) + ND_THREAD); BL(0x800CFB10u, OSResumeThread_801B5860);
}

/* ================================================================== the commands (the game thread)
   Taken only if the thread is idle (its mutex free): the command, a fresh result, the thread
   woken. 1: taken. */
static uint32_t nd_command(GM_CTX, uint32_t fn, gptr self, uint32_t cmd, gptr src) {
    I2_FN(fn); /* FNADDR 0x800CEE20 0x800CEF70 0x800CF080 0x800CF520 0x800CF8F0 */
    if (cmd == CMD_SAVE) { NV_R(31, src); NV_R(30, self); } else NV_R(31, self);
    R(3) = self + ND_MUTEX; BL(fn + 0x1C + (cmd == CMD_SAVE ? 8 : 0), OSTryLockMutex_801B3080);
    R(0) = (uint32_t)-(int32_t)R(3); R(0) |= R(3); R(0) >>= 31; CR0(ctx, R(0));
    if (!R(0)) { R(3) = 0; return R(3); }
    switch (cmd) {
    case CMD_EXIST_CHECK:
        R(4) = 0; R(0) = cmd; gm_set_u32(self + ND_RESULT, 0); R(3) = self + ND_MUTEX;
        gm_set_u8(self + ND_EXISTS, 0); gm_set_u32(self + ND_CMD, R(0));
        break;
    case CMD_SAVE:                              /* (the file to save into the buffer) */
        R(4) = 0; R(0) = cmd; R(3) = 0x80360000u; gm_set_u32(self + ND_RESULT, 0);
        R(4) = src; R(5) = FILE_SIZE; gm_set_u32(self + ND_CMD, R(0)); R(3) = NAND_BUF;
        BL(0x800CF0D8u, hle_memcpy);
        R(3) = R(30) + ND_MUTEX;
        break;
    default:
        R(3) = 0; R(0) = cmd; gm_set_u32(self + ND_RESULT, 0); R(3) = self + ND_MUTEX;
        gm_set_u32(self + ND_CMD, R(0));
        break;
    }
    const uint32_t ra = cmd == CMD_SAVE ? 0x800CF0E0u : cmd == CMD_EXIST_CHECK ? fn + 0x48 : fn + 0x44;
    BL(ra, OSUnlockMutex_801B2F40);
    R(3) = self + ND_COND; BL(ra + 8, fn_801B3230);   /* (OSSignalCond) */
    R(3) = 1; return R(3);
}

/* ================================================================== the commands (the thread) */
/* existCheck: wiimj2d.sav and banner.bin both there as files */
static void nd_existCheck(GM_CTX, gptr self) {
    I2_FN(0x800CEE90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x802F0000u; NV_R(30, 0); NV_R(29, self);
    R(3) = PATH_SAVE; R(4) = sp + 8; BL(0x800CEEC0u, hle_fn_801DAE70);   /* (NANDGetType) */
    NV_R(31, R(3)); R(3) = R(29); R(4) = R(31); SET_RESULT(0x800CEED0u);
    R(0) = gm_u32(R(29) + ND_RESULT);
    if (CMPS(R(0), 0) != 0) return;
    if (CMPS(R(31), 0) == 0) { R(0) = gm_u8(sp + 8); if (CMPU(R(0), 1) == 0) NV_R(30, 1); }   /* (1: a file) */
    R(3) = PATH_BANNER; R(4) = sp + 8; BL(0x800CEF04u, hle_fn_801DAE70);
    NV_R(31, R(3)); R(3) = R(29); R(4) = R(31); SET_RESULT(0x800CEF14u);
    R(0) = gm_u32(R(29) + ND_RESULT);
    if (CMPS(R(0), 0) != 0) return;
    if (CMPS(R(31), 0) == 0) { R(0) = gm_u8(sp + 8); if (CMPU(R(0), 1) == 0) { R(0) = R(30) + 1; NV_R(30, R(0) & 0xFF); } }
    if (CMPU(R(30), 2) == 0) { R(0) = 1; gm_set_u8(R(29) + ND_EXISTS, 1); }
}
/* spaceCheck: room for the two files (3 blocks, 2 inodes) */
static void nd_spaceCheck(GM_CTX, gptr self) {
    I2_FN(0x800CEFE0u);
    gptr sp = gm_frame_sp;
    R(4) = 2; R(0) = (uint32_t)-1; R(5) = sp + 8; NV_R(30, self); R(3) = 3;
    gm_set_u32(sp + 8, R(0));
    BL(0x800CF010u, NANDCheck_801DB140);
    NV_R(31, R(3)); R(3) = R(30); R(4) = R(31); SET_RESULT(0x800CF020u);
    R(0) = gm_u32(R(30) + ND_RESULT);
    if (CMPS(R(0), 0) != 0 || CMPS(R(31), 0) != 0) return;
    R(3) = gm_u32(sp + 8);
    R(0) = R(3) & 5; CR0(ctx, R(0));
    if (R(0)) { R(0) = NR_SPACE_BLOCKS; gm_set_u32(R(30) + ND_RESULT, R(0)); return; }
    R(0) = R(3) & 0xA; CR0(ctx, R(0));
    if (R(0)) { R(0) = NR_SPACE_FILES; gm_set_u32(R(30) + ND_RESULT, R(0)); }
}
/* a failed safe-file step: when the result says broken, the safe file cancelled (its own result
   if that fails; ret2: 2 - retry - if it worked); otherwise 1 */
static uint32_t nd_failed(GM_CTX, gptr self, gptr info, uint32_t ra_cancel, uint32_t ra_set, int ret2) {
    R(3) = gm_u32(self + ND_RESULT);            /* (loaded by the caller: kept as it is) */
    if (nd_is(GM_PASS, R(3), NR_BROKEN)) {
        R(3) = info; BL(ra_cancel, fn_801D9F60);   /* (NANDSafeCancel, by use) */
        int ok = CMPS(R(3), 0) == 0;
        R(4) = R(3);
        if (ok && ret2) { R(3) = 2; return R(3); }
        if (!ok) { R(3) = self; SET_RESULT(ra_set); }
    }
    R(3) = 1; return R(3);
}
/* save: wiimj2d.sav written from the buffer (safe file: created, opened, written, closed), then
   the banner. 0: done; 1: failed; 2: try again */
static uint32_t nd_writeBanner(GM_CTX, gptr self);
static uint32_t nd_save(GM_CTX, gptr self) {
    I2_FN(0x800CF110u);
    gptr sp = gm_frame_sp, info = sp + 8;
    R(4) = NAND_PERM; R(5) = 0; NV_R(31, self); NV_R(30, 0x802F0000u);
    R(3) = PATH_SAVE; BL(0x800CF13Cu, hle_fn_801D84E0);   /* (NANDCreate) */
    R(4) = R(3); R(3) = R(31); SET_RESULT(0x800CF148u);
    R(0) = gm_u32(R(31) + ND_RESULT);
    if (!nd_is(GM_PASS, R(0), NR_OK)) { R(3) = 1; return R(3); }
    R(3) = PATH_SAVE; R(4) = info; R(5) = NAND_WRITE; R(6) = NAND_TMP; R(7) = NAND_TMP_SIZE;
    BL(0x800CF17Cu, hle_fn_801D9950);               /* (NANDSafeOpen) */
    R(4) = R(3); R(3) = R(31); SET_RESULT(0x800CF188u);
    R(3) = gm_u32(R(31) + ND_RESULT);
    if (!nd_is(GM_PASS, R(3), NR_OK)) return nd_failed(GM_PASS, R(31), info, 0x800CF1B0u, 0x800CF1C4u, 0);
    R(3) = info; R(4) = NAND_BUF; R(5) = FILE_SIZE; BL(0x800CF1E0u, hle_fn_801D8AE0);   /* (NANDWrite) */
    int bad = CMPS(R(3), 0) < 0;
    R(4) = R(3);
    if (bad) {
        R(3) = R(31); SET_RESULT(0x800CF1F4u);
        R(3) = gm_u32(R(31) + ND_RESULT);
        if (!nd_is(GM_PASS, R(3), NR_OK)) return nd_failed(GM_PASS, R(31), info, 0x800CF21Cu, 0x800CF238u, 1);
    }
    R(3) = info; BL(0x800CF248u, hle_fn_801D9D10);  /* (NANDSafeClose) */
    R(4) = R(3); R(3) = R(31); SET_RESULT(0x800CF254u);
    R(0) = gm_u32(R(31) + ND_RESULT);
    if (!nd_is(GM_PASS, R(0), NR_OK)) { R(3) = 1; return R(3); }
    R(3) = R(31); ctx->lr = 0x800CF274u; return nd_writeBanner(GM_PASS, R(3));
}
/* (by use: writeBanner) banner.bin: created in /tmp, the banner written, moved into the title's
   folder. 0: done, 1: failed */
static uint32_t nd_makeBanner(GM_CTX, gptr info);
static uint32_t nd_writeBanner(GM_CTX, gptr self) {
    I2_FN(0x800CF290u);
    gptr sp = gm_frame_sp, info = sp + 72, dir = sp + 8;
    R(4) = NAND_PERM; R(5) = 0; NV_R(31, 0x802F0000u); NV_R(30, self);
    R(3) = PATH_TMP_BANNER; BL(0x800CF2BCu, hle_fn_801D84E0);   /* (NANDCreate) */
    R(4) = R(3); R(3) = R(30); SET_RESULT(0x800CF2C8u);
    R(0) = gm_u32(R(30) + ND_RESULT);
    if (CMPS(R(0), 0) != 0) { R(3) = 1; return R(3); }
    R(3) = PATH_TMP_BANNER; R(4) = info; R(5) = NAND_WRITE; BL(0x800CF2ECu, hle_fn_801D95B0);   /* (NANDOpen) */
    R(4) = R(3); R(3) = R(30); SET_RESULT(0x800CF2F8u);
    R(0) = gm_u32(R(30) + ND_RESULT);
    if (CMPS(R(0), 0) != 0) { R(3) = 1; return R(3); }
    R(3) = R(30); R(4) = info; ctx->lr = 0x800CF318u; nd_makeBanner(GM_PASS, R(4));
    int whole = CMPU(R(3), BANNER_SIZE) == 0;
    R(4) = R(3);
    if (!whole) { R(3) = R(30); SET_RESULT(0x800CF32Cu); R(3) = 1; return R(3); }
    R(3) = info; BL(0x800CF33Cu, hle_fn_801D9850);  /* (NANDClose) */
    R(4) = R(3); R(3) = R(30); SET_RESULT(0x800CF348u);
    R(0) = gm_u32(R(30) + ND_RESULT);
    if (CMPS(R(0), 0) != 0) { R(3) = 1; return R(3); }
    R(0) = 0; R(3) = dir;
    for (uint32_t k = 0; k < 64; k += 4) gm_set_u32(dir + k, 0);
    BL(0x800CF3A8u, hle_fn_801DAAF0);               /* (NANDGetHomeDir, by use: the title's folder) */
    R(4) = R(3); R(3) = R(30); SET_RESULT(0x800CF3B4u);
    R(0) = gm_u32(R(30) + ND_RESULT);
    if (CMPS(R(0), 0) != 0) { R(3) = 1; return R(3); }
    R(3) = PATH_TMP_BANNER; R(4) = dir; BL(0x800CF3D4u, hle_fn_801D8FD0);   /* (NANDMove) */
    R(4) = R(3); R(3) = R(30); SET_RESULT(0x800CF3E0u);
    R(3) = gm_u32(R(30) + ND_RESULT);
    R(0) = (uint32_t)-(int32_t)R(3); R(0) |= R(3); R(3) = R(0) >> 31;
    return R(3);
}
/* (by use: makeBanner) the banner (title and subtitle from the messages, the picture and the icon
   from the save_banner archive, one icon frame) written to the open file; NANDWrite's result */
static uint32_t i2_slw(uint32_t v, uint32_t n) { n &= 63; return n > 31 ? 0 : v << n; }
static uint32_t nd_makeBanner(GM_CTX, gptr info) {
    I2_FN(0x800CF410u);
    gptr sp = gm_frame_sp;
    NV_R(27, 0x10000u); NV_R(31, info);
    R(3) = BANNER_MSG; R(4) = 1; BL(0x800CF438u, hle_fn_800CDC40);   /* (a message's text) */
    NV_R(28, R(3));
    R(3) = BANNER_MSG; R(4) = 0; BL(0x800CF448u, hle_fn_800CDC40);
    NV_R(27, 0x80360000u); R(6) = R(3); R(5) = R(28); R(4) = 0;
    R(3) = BANNER; BL(0x800CF460u, hle_fn_801DAFA0);   /* (NANDInitBanner) */
    R(3) = gm_u32(ARC_HOLDER_P); R(5) = ARC_BANNER; NV_R(28, 0x80310000u);
    R(3) += 4; R(4) = ARC_DIR; BL(0x800CF47Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(3) + BTI_DATA); R(4) = R(3); NV_R(27, BANNER); R(5) = 24576;
    R(3) = R(27) + BANNER_IMAGE; R(4) += R(0); BL(0x800CF498u, hle_memcpy);
    R(6) = gm_u32(ARC_HOLDER_P); R(4) = ARC_DIR; R(5) = gm_u32(ARC_ICON_P);
    NV_R(30, 0); R(3) = R(6) + 4; NV_R(28, 3); NV_R(29, 2);
    BL(0x800CF4B8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = R(3); R(3) = R(27) + BANNER_ICON; R(0) = gm_u32(R(4) + BTI_DATA); R(5) = 4608;
    R(4) += R(0); BL(0x800CF4D0u, hle_memcpy);
    /* the flags: the icon's animation speed (bits 0-1) for frame 0 = 2, bits 2-3 cleared */
    R(4) = gm_u16(R(27) + BANNER_FLAGS);
    R(3) = i2_slw(R(28), R(30)); R(0) = i2_slw(R(29), R(30));
    R(5) = BANNER_SIZE; R(3) = R(4) & ~R(3); R(4) = R(27);
    R(0) = R(3) | R(0); R(0) &= 0xFFFF; R(3) = R(31); R(0) &= 0xFFFFFFF3u;
    gm_set_u16(R(27) + BANNER_FLAGS, (uint16_t)R(0));
    BL(0x800CF500u, hle_fn_801D8AE0);               /* (NANDWrite) */
    R(11) = sp + 32;
    return R(3);
}
/* load: wiimj2d.sav into the buffer - its size, its "SMNE" and every CRC checked. 0: done;
   1: failed (NR_BROKEN for a file that isn't right); 2: try again */
static uint32_t nd_checkCRC(GM_CTX);
static uint32_t nd_load(GM_CTX, gptr self) {
    I2_FN(0x800CF590u);
    gptr sp = gm_frame_sp, info = sp + 12, len = sp + 8;
    R(6) = 0x80360000u; R(5) = 0x802F0000u; R(4) = info; R(6) = NAND_TMP; R(7) = NAND_TMP_SIZE;
    NV_R(31, self); R(3) = PATH_SAVE; R(5) = NAND_READ;
    BL(0x800CF5C4u, hle_fn_801D9950);               /* (NANDSafeOpen) */
    R(4) = R(3); R(3) = R(31); SET_RESULT(0x800CF5D0u);
    R(3) = gm_u32(R(31) + ND_RESULT);
    if (!nd_is(GM_PASS, R(3), NR_OK)) return nd_failed(GM_PASS, R(31), info, 0x800CF5F8u, 0x800CF60Cu, 0);
    R(3) = info; R(4) = len; BL(0x800CF620u, hle_fn_801D9040);   /* (NANDGetLength) */
    R(4) = R(3); R(3) = R(31); SET_RESULT(0x800CF62Cu);
    R(3) = gm_u32(R(31) + ND_RESULT);
    if (!nd_is(GM_PASS, R(3), NR_OK)) return nd_failed(GM_PASS, R(31), info, 0x800CF654u, 0x800CF668u, 0);
    R(0) = gm_u32(len);
    if (CMPU(R(0), FILE_SIZE) != 0) {           /* (the wrong size: closed, broken) */
        R(3) = info; BL(0x800CF684u, hle_fn_801D9D10);
        R(4) = R(3); R(3) = R(31); SET_RESULT(0x800CF690u);
        R(0) = gm_u32(R(31) + ND_RESULT);
        if (nd_is(GM_PASS, R(0), NR_OK)) { R(0) = NR_BROKEN; gm_set_u32(R(31) + ND_RESULT, R(0)); }
        R(3) = 1; return R(3);
    }
    R(3) = info; R(4) = NAND_BUF; R(5) = FILE_SIZE;
    BL(0x800CF6CCu, hle_NANDWrite);       /* (NANDRead: the symbol map's name is wrong) */
    int bad = CMPS(R(3), 0) < 0;
    R(4) = R(3);
    if (bad) {
        R(3) = R(31); SET_RESULT(0x800CF6E0u);
        R(3) = gm_u32(R(31) + ND_RESULT);
        if (!nd_is(GM_PASS, R(3), NR_OK)) return nd_failed(GM_PASS, R(31), info, 0x800CF708u, 0x800CF724u, 1);
    }
    R(3) = info; BL(0x800CF734u, hle_fn_801D9D10);  /* (NANDSafeClose) */
    R(4) = R(3); R(3) = R(31); SET_RESULT(0x800CF740u);
    R(0) = gm_u32(R(31) + ND_RESULT);
    if (!nd_is(GM_PASS, R(0), NR_OK)) { R(3) = 1; return R(3); }
    /* "SMNE" */
    R(4) = 0x80360000u;
    R(0) = (uint32_t)(int8_t)gm_u8(FILE_MAGIC); R(3) = (uint32_t)(int8_t)gm_u8(NAND_BUF);
    int same = CMPS(R(3), R(0)) == 0;
    if (same) {
        R(5) = NAND_BUF; R(4) = FILE_MAGIC;
        for (uint32_t k = 1; same && k < 3; k++) {
            R(3) = (uint32_t)(int8_t)gm_u8(R(5) + k); R(0) = (uint32_t)(int8_t)gm_u8(R(4) + k);
            same = CMPS(R(3), R(0)) == 0;
        }
    }
    if (same) {
        R(3) = (uint32_t)(int8_t)gm_u8(R(5) + 3); R(0) = (uint32_t)(int8_t)gm_u8(R(4) + 3);
        same = CMPS(R(3), R(0)) == 0;
    }
    if (!same) { R(0) = NR_BROKEN; gm_set_u32(R(31) + ND_RESULT, R(0)); R(3) = 1; return R(3); }
    R(3) = R(31); ctx->lr = 0x800CF7ECu; nd_checkCRC(GM_PASS);
    if (CMPS(R(3), 0) == 0) { R(0) = NR_BROKEN; gm_set_u32(R(31) + ND_RESULT, R(0)); R(3) = 1; return R(3); }
    R(3) = 0; return R(3);
}
/* (by use: checkCRC) the buffer's header and every slot and temp against their CRCs. 1: right */
static uint32_t nd_checkCRC(GM_CTX) {
    I2_FN(0x800CF820u);
    R(4) = MH_SIZE - 8; NV_R(30, NAND_BUF);
    R(3) = R(30) + 4; BL(0x800CF850u, hle_fn_8015F130);   /* (sCrc: the CRC-32) */
    R(0) = gm_u32(R(30) + MH_CRC);
    if (CMPU(R(0), R(3)) != 0) { R(3) = 0; return R(3); }
    NV_R(31, R(30) + MH_SIZE); NV_R(29, R(30) + FILE_TEMP);
    for (NV_R(28, 0);;) {
        R(3) = R(31); R(4) = MJ_CRC; BL(0x800CF87Cu, hle_fn_8015F130);
        R(0) = gm_u32(R(30) + MH_SIZE + MJ_CRC);
        if (CMPU(R(3), R(0)) != 0) { R(3) = 0; return R(3); }
        R(3) = R(29); R(4) = MJ_CRC; BL(0x800CF89Cu, hle_fn_8015F130);
        R(0) = gm_u32(R(30) + FILE_TEMP + MJ_CRC);
        if (CMPU(R(3), R(0)) != 0) { R(3) = 0; return R(3); }
        NV_R(28, R(28) + 1); NV_R(30, R(30) + MJ_SIZE);
        int more = CMPS(R(28), SLOTS) < 0;
        NV_R(29, R(29) + MJ_SIZE); NV_R(31, R(31) + MJ_SIZE);
        if (!more) break;
        GM_LOOP();
    }
    R(3) = 1; return R(3);
}
/* (by use: deleteFile) banner.bin, then wiimj2d.sav */
static void nd_delete(GM_CTX, gptr self) {
    I2_FN(0x800CF960u);
    R(4) = 0x802F0000u; NV_R(31, self);
    R(3) = PATH_BANNER; BL(0x800CF980u, fn_801D87E0);   /* (NANDDelete) */
    R(4) = R(3); R(3) = R(31); SET_RESULT(0x800CF98Cu);
    R(0) = gm_u32(R(31) + ND_RESULT);
    if (CMPS(R(0), 0) != 0) return;
    R(3) = PATH_SAVE; BL(0x800CF9A4u, fn_801D87E0);
    R(4) = R(3); R(3) = R(31); SET_RESULT(0x800CF9B0u);
    R(0) = gm_u32(R(31) + ND_RESULT); CMPS(R(0), 0);
}
/* run: the thread - wait for a command, run it (save / load again while they say "try again"),
   until CMD_QUIT */
static void nd_run(GM_CTX, gptr self) {
    I2_FN(0x800CF9D0u);
    NV_R(30, self);
    R(3) = self + ND_MUTEX; BL(0x800CF9F0u, OSLockMutex_801B2E60);
    NV_R(31, 0);
    for (;;) {
        gm_set_u32(R(30) + ND_CMD, R(31));
        R(3) = R(30) + ND_COND; R(4) = R(30) + ND_MUTEX; BL(0x800CFA04u, OSWaitCond_801B3150);
        R(0) = gm_u32(R(30) + ND_CMD);
        if (CMPS(R(0), CMD_EXIST_CHECK) == 0) { R(3) = R(30); ctx->lr = 0x800CFA44u; nd_existCheck(GM_PASS, R(3)); }
        else if (CMPS(R(0), CMD_SPACE_CHECK) == 0) { R(3) = R(30); ctx->lr = 0x800CFA50u; nd_spaceCheck(GM_PASS, R(3)); }
        else if (CMPS(R(0), CMD_SAVE) == 0) {
            for (;;) { R(3) = R(30); ctx->lr = 0x800CFA5Cu; nd_save(GM_PASS, R(3)); if (CMPS(R(3), 2) != 0) break; GM_LOOP(); }
        }
        else if (CMPS(R(0), CMD_LOAD) == 0) {
            for (;;) { R(3) = R(30); ctx->lr = 0x800CFA70u; nd_load(GM_PASS, R(3)); if (CMPS(R(3), 2) != 0) break; GM_LOOP(); }
        }
        else if (CMPS(R(0), CMD_DELETE) == 0) { R(3) = R(30); ctx->lr = 0x800CFA84u; nd_delete(GM_PASS, R(3)); }
        else if (CMPS(R(0), CMD_QUIT) == 0) break;
        GM_LOOP();
    }
    R(3) = R(30) + ND_MUTEX; BL(0x800CFA90u, OSUnlockMutex_801B2F40);
    R(3) = 0;
}

/* ================================================================== hle entry points
   Verified memory: the thread object, its buffer. The commands start the thread and the thread's
   functions do NAND I/O: they can't run twice - the strict A/B covers them (s_stock_quicksave:
   boot's checks and load, a save). setResult and checkCRC are only called from this file (native
   to native): the self-test covers them. */
#define A(i) GM_ARG(i)
#define ND_MEM  A(0), ND_SIZE, NAND_BUF, FILE_SIZE
static void nd_selftest(GM_CTX);
GM_HLE_VOID(fn_800CEC10, 0, 0)                                      { nd_ctor(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800CED30, ND_MEM)                                    { nd_plain_dtor(GM_PASS, 0x800CED30u, A(0), (int32_t)A(1)); }
GM_HLE_VOID(fn_800CED70, ND_MEM)                                    { nd_plain_dtor(GM_PASS, 0x800CED70u, A(0), (int32_t)A(1)); }
GM_HLE_VOID(fn_800CEDB0, 0, 0)                                      { nd_dtor(GM_PASS, A(0), (int32_t)A(1)); }
GM_HLE_INT (cmdExistCheck__13dNandThread_cFv, 0, 0)                 { nd_command(GM_PASS, 0x800CEE20u, A(0), CMD_EXIST_CHECK, 0); }
GM_HLE_VOID(fn_800CEE90, 0, 0)                                      { nd_existCheck(GM_PASS, A(0)); }
GM_HLE_INT (cmdSpaceCheck__13dNandThread_cFv, 0, 0)                 { nd_command(GM_PASS, 0x800CEF70u, A(0), CMD_SPACE_CHECK, 0); }
GM_HLE_VOID(fn_800CEFE0, 0, 0)                                      { nd_spaceCheck(GM_PASS, A(0)); }
GM_HLE_INT (fn_800CF080, 0, 0)                                      { nd_command(GM_PASS, 0x800CF080u, A(0), CMD_SAVE, A(1)); }   /* (cmdSave) */
GM_HLE_INT (fn_800CF110, 0, 0)                                      { nd_save(GM_PASS, A(0)); }
GM_HLE_INT (fn_800CF290, 0, 0)                                      { nd_writeBanner(GM_PASS, A(0)); }
GM_HLE_INT (fn_800CF410, 0, 0)                                      { nd_makeBanner(GM_PASS, A(1)); }
GM_HLE_INT (fn_800CF520, 0, 0)                                      { nd_command(GM_PASS, 0x800CF520u, A(0), CMD_LOAD, 0); }      /* (cmdLoad) */
GM_HLE_INT (fn_800CF590, 0, 0)                                      { nd_load(GM_PASS, A(0)); }
GM_HLE_INT (fn_800CF820, ND_MEM)                                    { nd_checkCRC(GM_PASS); }
GM_HLE_INT (fn_800CF8F0, 0, 0)                                      { nd_command(GM_PASS, 0x800CF8F0u, A(0), CMD_DELETE, 0); }    /* (cmdDelete) */
GM_HLE_VOID(fn_800CF960, 0, 0)                                      { nd_delete(GM_PASS, A(0)); }
GM_HLE_INT (fn_800CF9D0, 0, 0)                                      { nd_run(GM_PASS, A(0)); }
GM_HLE_VOID(create__13dNandThread_cFPQ23EGG4Heap, 0, 0)            { nd_create(GM_PASS, A(0)); }
GM_HLE_VOID(fn_800CFB30, ND_MEM)                                    { nd_setResult(GM_PASS, A(0), A(1)); }
GM_HLE_INT (fn_800CFBB0, ND_MEM)                                    { nd_selftest(GM_PASS); R(3) = NAND_BUF; }   /* (getBuffer) */
GM_HLE_VOID(fn_800CFBC0, ND_MEM)                                    { }                                        /* (empty virtuals) */
GM_HLE_VOID(fn_800CFBD0, ND_MEM)                                    { }
GM_HLE_INT (fn_800CFBE0, ND_MEM)                                    { R(3) = 0; }

/* ================================================================== self-test (RT_GM_SELFTEST=nand)
   setResult over every NAND result and past both ends; checkCRC on the buffer, randomised, its
   CRCs made right (the game's own CRC function) in two rounds of three - one byte changed after
   that in one round of six. */
#define ND_SCRATCH 0x80380000u      /* (any guest memory: saved and restored around the self-test) */
static const gm_test_t nd_tests[] = {
    GM_TEST(fn_800CFB30, 0, "r"), GM_TEST(fn_800CF820, GMV_RET, ""),
    GM_TEST(fn_800CFBB0, GMV_RET, ""), GM_TEST(fn_800CFBE0, GMV_RET, ""),
};
static void nd_randomize(GM_CTX, int round) {
    for (uint32_t a = 0; a < ND_SIZE; a += 4) gm_set_u32(ND_SCRATCH + a, gm_rand());
    for (uint32_t a = 0; a < FILE_SIZE; a += 4) gm_set_u32(NAND_BUF + a, gm_rand());
    if (round % 3) {                            /* (two rounds in three: the CRCs right, but maybe one) */
        gm_set_u32(NAND_BUF + MH_CRC, GM_CALL(0x8015F130u, 2, NAND_BUF + 4, MH_SIZE - 8));
        for (uint32_t s = 0; s < 2 * SLOTS; s++) { gptr g = NAND_BUF + MH_SIZE + s * MJ_SIZE; gm_set_u32(g + MJ_CRC, GM_CALL(0x8015F130u, 2, g, MJ_CRC)); }
        if (round % 6 == 1) gm_set_u8(NAND_BUF + 100 + gm_rand() % (FILE_SIZE - 100), (uint8_t)gm_rand());
    }
}
static uint32_t nd_arg(char k) { return k == 'r' ? (uint32_t)((int32_t)(gm_rand() % 20) - 17) : 0xDEADBEEFu; }   /* (a NAND result, -17 .. 2) */
static void nd_selftest(GM_CTX) {
    if (!gm_selftest_wanted("nand")) return;
    const gptr r[] = { ND_SCRATCH, ND_SIZE, NAND_BUF, FILE_SIZE };
    const gm_selftest_t t = { "nand", nd_tests, (int)(sizeof nd_tests / sizeof *nd_tests), 300, r, 2, nd_randomize, nd_arg };
    gm_selftest(GM_PASS, &t);
}
