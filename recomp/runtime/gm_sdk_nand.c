/* gm_sdk_nand.c - the Wii SDK's NAND library (track B, stage 7; gm.h, docs/DECOMP.md): the file API
 * the save and the banner use, above the ISFS layer (gm_sdk_ios.c) and the port's IOS client
 * (rt_ios.c, track A - left as it is).
 *
 * A NANDFileInfo (139 bytes, by use): + 0 the file's descriptor, + 4 the original's descriptor
 * (a safe open), + 8 the absolute path (64), + 72 the temporary copy's path (64), + 136 the access
 * mode, + 137 the safe open's step, + 138 the state (1 open, 2 closed, 3 / 5 safe-opened, 4 / 6
 * safe-closed). A NANDCommandBlock (by use): + 4 the user's callback, + 8 the file info, + 20 the
 * status being read, + 32 .. + 44 the attributes ISFS returns, + 136 the type's destination.
 * Every call goes through nandIsInitialized first (FATAL_ERROR when NANDInit hasn't run), builds
 * the absolute path from the current directory (nandGenerateAbsPath, nandConvertPath: "." and
 * ".." and relative names), refuses the private directory where the public entry is used, makes
 * the ISFS call, and turns its result into a NAND result (nandConvertErrorCode: a table of 41
 * pairs, copied onto a stack frame aligned to 64 bytes, as the compiler does).
 *
 * Names: the RVL SDK's (NSMBW-Decomp uses them); the recompiler's symbol names in this range are
 * shifted by one function in places (its "NANDWrite" is NANDRead, ...), so the addresses below are
 * the authority. "(by use)" where no name is known.
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"

/* ---- the library's state */
#define NAND_LIB_STATE      0x8042AA40u /* s32 (r13 - 19520): 0 not initialised, 1 initialising, 2 ready */
#define NAND_TMP_COUNT      0x8042AA38u /* u32 (r13 - 19528): the safe open's next temporary directory */
#define NAND_VERSION_P      0x80429688u /* (r13 - 24568) the library's version string (OSRegisterVersion) */
#define NAND_DATA           0x803435E0u /* the library's data block: */
#define NAND_CUR_DIR        (NAND_DATA + 96)    /*   the current directory (64) */
#define NAND_SHUTDOWN_INFO  (NAND_DATA + 160)   /*   OSShutdownFunctionInfo */
#define NAND_MSG_LOGGED     (NAND_DATA + 200)   /*   the message logged for some ISFS results */
#define NAND_MSG_UNKNOWN    (NAND_DATA + 220)   /*   OSReport: an ISFS result the table lacks */
#define NAND_MSG_UNKNOWN_LOG (NAND_DATA + 272)
#define NAND_MSG_INIT       (NAND_DATA + 304)   /*   OSReport: NANDInit's ES calls failed */
#define NAND_HOME_DIR       0x80395DE0u /* the title's data directory (64) */
#define NAND_ERR_TABLE      0x802F6B38u /* s32 [41][2]: ISFS result, NAND result */
#define NAND_ERR_PAIRS      41
#define NAND_USAGE_DIRS     0x803437B0u /* const char *[]: the directories NANDCheck measures, 0-terminated */
#define NAND_PRIVATE_DIR    0x80343690u /* (by use) the private directory, 8 characters */
#define NAND_PRIVATE_DIR_S  0x8034369Cu /*   and with its slash, 9 */
#define NAND_PRIVATE_LEN    8
#define NAND_PRIVATE_S_LEN  9
#define STR_TMP_SYS         0x80343598u /* "/tmp/sys" */
#define STR_TMP_PATH_N      0x803435A4u /* "%s/%08x/%s" */
#define STR_ILLEGAL_INFO    0x803435B0u /* "Illegal NANDFileInfo.\n" */
#define STR_ROOT            0x80429670u /* "/" */
#define STR_SLASH_S         0x80429674u /* "/%s" */
#define STR_S_08X           0x80429678u /* "%s/%08x" */
#define STR_S_S             0x80429680u /* "%s/%s" */
#define STR_ROOT_2          0x8042968Cu /* "/" */
#define STR_EMPTY           0x80429690u /* "" */
#define STR_DOT             0x80429694u /* "." */
#define STR_DOTDOT          0x80429698u /* ".." */
#define STR_SLASH_S_2       0x8042969Cu /* "/%s" */
#define STR_S_S_2           0x804296A0u /* "%s/%s" */
#define WSTR_EMPTY          0x804296A8u /* L"" */
#define WSTR_SPACE          0x804296ACu /* L" " */
#define ND_STATE_READY      2
#define ND_STATE_BUSY       1
#define ND_DIR_CHAR         '/'
#define ND_PATH_WORDS       16          /* a 64-byte path buffer, zeroed word by word */

/* ---- NAND results (NAND_RESULT_*) and the ISFS results that pass through unconverted */
#define NAND_RESULT_OK      0
#define NAND_RESULT_ACCESS  (-1)
#define NAND_RESULT_INVALID (-8)
#define NAND_RESULT_UNKNOWN (-64)
#define NAND_RESULT_FATAL   (-128)
#define ISFS_EINVAL         (-101)
#define ISFS_EACCES         (-102)
#define ISFS_EEXIST         (-105)
#define ISFS_ENOENT         (-106)
#define NAND_PERM_OWNER_R   0x10        /* the owner's read bit: a file NANDCreate makes must have it */

/* ---- NANDFileInfo / NANDCommandBlock (by use) */
#define FI_FD               0
#define FI_ORIG_FD          4
#define FI_PATH             8
#define FI_TMP_PATH         72
#define FI_MODE             136
#define FI_STEP             137
#define FI_STATE            138
#define FI_STATE_OPEN       1
#define FI_STATE_CLOSED     2
#define FI_STATE_SAFE       3
#define FI_STATE_SAFE_CLOSED 4
#define FI_STATE_SAFE_RW    5
#define FI_STATE_SAFE_RW_CLOSED 6
#define CB_CALLBACK         4
#define CB_INFO             8
#define CB_STATUS           20
#define CB_ATTR             32
#define CB_OWNER            36
#define CB_GROUP            40
#define CB_OTHER            44
#define CB_TYPE             136
#define NAND_MODE_READ      1
#define NAND_MODE_WRITE     2
#define NAND_MODE_RW        3
#define ST_ATTR             6           /* NANDStatus: + 6 the attribute, + 7 the permission */
#define ST_PERM             7
/* the safe open's steps (+ 137) */
#define SAFE_STEP_TMPDIR    1
#define SAFE_STEP_OPENED    2
#define SAFE_STEP_TMPSUB    3
#define SAFE_STEP_CREATED   4
#define SAFE_STEP_COPIED    5
#define SAFE_STEP_CLOSED_TMP 6
#define SAFE_STEP_CLOSED    7
#define SAFE_STEP_RENAMED   8
#define SAFE_STEP_DELETED   9

/* ---- what this library calls */
#define NAND_IS_INITIALIZED 0x801DA550u /* nandIsInitialized */
#define NAND_CONVERT_ERROR  0x801DA570u /* nandConvertErrorCode */
#define NAND_ABS_PATH       0x801DA6E0u /* nandGenerateAbsPath */
#define NAND_CONVERT_PATH   0x801DA370u /* nandConvertPath */
#define NAND_IS_PRIVATE     0x801DA4B0u /* nandIsPrivatePath */
#define NAND_IS_UNDER_PRIV  0x801DA4F0u /* nandIsUnderPrivatePath */
#define NAND_GET_HEAD_TOKEN 0x801DA1F0u /* nandGetHeadToken */
#define NAND_REMOVE_TAIL    0x801DA110u /* nandRemoveTailToken */
#define NAND_RELATIVE_NAME  0x801DA2D0u /* nandGetRelativeName */
#define NAND_PARENT_DIR     0x801DA7B0u /* nandGetParentDirectory */
#define NAND_SPLIT_PERM     0x801D9130u /* (by use) a permission byte -> owner / group / other */
#define NAND_COMPOSE_PERM   0x801D90D0u /* nandComposePerm */
#define NAND_MOVE           0x801D8E20u /* (by use) nandMove */
#define NAND_GET_STATUS     0x801D91C0u /* (by use) nandGetStatus */
#define NAND_OPEN           0x801D94A0u /* nandOpen */
#define NAND_SAFE_OPEN      0x801D9960u /* (by use) nandSafeOpen */
#define NAND_SAFE_CLOSE     0x801D9D20u /* (by use) nandSafeClose */
#define NAND_GET_TYPE       0x801DAB90u /* (by use) nandGetType */
#define NAND_HOME_DIR_FN    0x801DAF90u /* (by use) nandGetHomeDir */
#define NAND_CALC_USAGE     0x801DB080u /* nandCalcUsage */
#define NAND_CALLBACK       0x801DAB50u /* (by use) nandCallback: the result converted, then the user's */
#define NAND_OPEN_CALLBACK  0x801D97D0u /* nandOpenCallback */
#define NAND_STATUS_CALLBACK 0x801D9320u /* (by use) nandGetStatusCallback */
#define NAND_CLOSE_CALLBACK 0x801D9F00u /* (by use) nandCloseCallback */
#define NAND_TYPE_CALLBACK  0x801DAF10u /* (by use) nandGetTypeCallback */
#define NAND_LOG_ADD        0x801DB2B0u /* NANDLoggingAddMessageAsync */
#define ISFS_OPEN_LIB       0x80226490u
#define ISFS_CREATE_DIR     0x80226740u
#define ISFS_CREATE_DIR_ASYNC 0x80226840u
#define ISFS_READ_DIR       0x80226940u /* (by use) */
#define ISFS_READ_DIR_ASYNC 0x80226AA0u
#define ISFS_GET_ATTR       0x80226BF0u
#define ISFS_GET_ATTR_ASYNC 0x80226D50u
#define ISFS_DELETE         0x80226E90u
#define ISFS_DELETE_ASYNC   0x80226F70u
#define ISFS_RENAME         0x80227040u
#define ISFS_RENAME_ASYNC   0x80227150u
#define ISFS_GET_USAGE      0x80227260u
#define ISFS_CREATE_FILE    0x802273A0u
#define ISFS_CREATE_FILE_ASYNC 0x802274A0u
#define ISFS_OPEN           0x802275A0u
#define ISFS_OPEN_ASYNC     0x80227670u
#define ISFS_GET_FILE_STATS 0x80227730u
#define ISFS_SEEK           0x80227800u
#define ISFS_SEEK_ASYNC     0x80227810u
#define ISFS_READ           0x802278A0u
#define ISFS_READ_ASYNC     0x802278C0u
#define ISFS_WRITE          0x80227970u
#define ISFS_WRITE_ASYNC    0x80227990u
#define ISFS_CLOSE          0x80227A40u
#define ISFS_CLOSE_ASYNC    0x80227A50u
#define ESP_INIT_LIB        0x801D6230u
#define ESP_CLOSE_LIB       0x801D6290u
#define ESP_GET_DATA_DIR    0x801D6640u
#define ESP_GET_TITLE_ID    0x801D66E0u
#define OS_DISABLE_INTR     0x801B1140u
#define OS_RESTORE_INTR     0x801B1180u
#define OS_REGISTER_SHUTDOWN 0x801B32D0u
#define OS_REGISTER_VERSION 0x801AB1C0u
#define OS_REPORT           0x8015F730u
#define F_MEMSET            0x800046B4u
#define F_STRLEN            0x802DC69Cu
#define F_STRCPY            0x802E1938u
#define F_STRNCPY           0x802E19F8u
#define F_STRCAT            0x802E1A3Cu
#define F_STRCMP            0x802E1AB4u /* (strcmp past its first instruction: the compiler's entry) */
#define F_STRNCMP           0x802E1BD0u
#define F_SPRINTF           0x802E17DCu
#define F_WCSCMP            0x802E4498u
#define F_WCSNCPY           0x802E4454u
/* the banner (NANDInitBanner) */
#define BANNER_SIZE         0xF0A0u
#define BANNER_MAGIC        0x5749424Eu /* 'WIBN' */
#define BANNER_FLAGS        4
#define BANNER_TITLE        32          /* wchar_t [32] */
#define BANNER_SUBTITLE     96
#define BANNER_TEXT_LEN     32

#define CALL(ra, fn) GM_CALLV((ra), (fn), 0)
#define LSL2(v)      (i2_rotl((v), 2) & 0xFFFFFFFCu)

/* ================================================================== helpers */
/* nandIsInitialized, as each entry starts: 1 (r3 = FATAL_ERROR) when the library isn't ready */
static int nd_uninit(GM_CTX, uint32_t ra) {
    CALL(ra, NAND_IS_INITIALIZED);
    if (CMPS(R(3), 0) != 0) return 0;
    R(3) = (uint32_t)NAND_RESULT_FATAL;
    return 1;
}
/* zero n words at p (the compiler's li rz, 0 and a store per word) */
static void nd_zero(GM_CTX, gptr p, int words, int rz) {
    R(rz) = 0;
    for (int i = 0; i < words; i++) gm_set_u32(p + 4 * (uint32_t)i, 0);
}
/* an indirect call of the command block's callback (r4 = the block) */
static void nd_user_callback(GM_CTX, uint32_t ra, gptr block) {
    R(12) = gm_u32(block + CB_CALLBACK); R(4) = block; ctx->ctr = R(12);
    GM_CALLV(ra, ctx->ctr, 0);
}
/* the access mode -> ISFS (0 for anything else): 3, 1, 2 compared in that order */
static uint32_t nd_access(GM_CTX, uint32_t mode) {
    if (CMPS(mode, NAND_MODE_RW) == 0) return NAND_MODE_RW;
    if (CMPS(mode, NAND_MODE_READ) == 0) return NAND_MODE_READ;
    if (CMPS(mode, NAND_MODE_WRITE) == 0) return NAND_MODE_WRITE;
    return 0;
}
/* the seek origin (0, 1, 2; -1 otherwise), compared 0, 1, 2 */
static uint32_t nd_whence(GM_CTX, uint32_t w) {
    if (CMPS(w, 0) == 0) return 0;
    if (CMPS(w, 1) == 0) return 1;
    if (CMPS(w, 2) == 0) return 2;
    return 0xFFFFFFFFu;
}
/* the last character "/" of a path (not the root) cut off: len = strlen(p) in r3, end = p + len */
static void nd_cut_slash(GM_CTX, gptr end) {
    if (CMPS(R(3), 0) == 0) return;
    R(0) = gm_u8(end - 1);
    if (CMPS(R(0), ND_DIR_CHAR) != 0) return;
    const uint32_t a = R(3); R(0) = a - 1; ctx->xer_ca = a != 0;
    if (CMPS(R(0), 0) == 0) return;
    R(0) = 0; gm_set_u8(end - 1, 0);
}
/* the compiler's "path[0] != '/'" as 0 / 1 in r0, then compared */
static int nd_relative(GM_CTX, gptr path) {
    R(0) = gm_u8(path);
    R(0) = CMPS(R(0), ND_DIR_CHAR) == 0 ? 0 : 1;
    return CMPS(R(0), 0) != 0;
}

/* ================================================================== create / delete */
/* 0x801D84E0 NANDCreate(path, perm, attr): f + 24 the absolute path, f + 8 .. + 16 the
   permissions split for ISFS */
static void nd_create(GM_CTX, gptr f) {
    nd_zero(GM_PASS, f + 24, ND_PATH_WORDS, 0);
    R(4) = R(29); R(3) = f + 24;
    gm_set_u32(f + 8, 0); gm_set_u32(f + 12, 0); gm_set_u32(f + 16, 0);
    CALL(0x801D8574u, NAND_ABS_PATH);
    R(3) = f + 24; CALL(0x801D857Cu, NAND_IS_PRIVATE);
    if (CMPS(R(3), 0) != 0) { R(3) = (uint32_t)ISFS_EACCES; return; }
    R(0) = R(30) & NAND_PERM_OWNER_R; CR0(ctx, R(0));
    if (!R(0)) { R(3) = (uint32_t)ISFS_EINVAL; return; }
    R(3) = R(30); R(4) = f + 8; R(5) = f + 12; R(6) = f + 16;
    CALL(0x801D85B0u, NAND_SPLIT_PERM);
    R(5) = gm_u32(f + 8); R(4) = R(31); R(6) = gm_u32(f + 12); R(3) = f + 24;
    R(7) = gm_u32(f + 16);
    CALL(0x801D85C8u, ISFS_CREATE_FILE);
}
static void nd_NANDCreate(GM_CTX) {
    I2_FN(0x801D84E0u);
    NV_R(31, R(5)); NV_R(30, R(4)); NV_R(29, R(3));
    if (nd_uninit(GM_PASS, 0x801D8508u)) return;
    nd_create(GM_PASS, gm_frame_sp);
    CALL(0x801D85CCu, NAND_CONVERT_ERROR);
}

/* ================================================================== read / write / seek */
/* NANDRead / NANDWrite (info, buffer, length) */
static void nd_rw(GM_CTX, uint32_t fn, uint32_t ra_init, uint32_t ra_isfs, uint32_t ra_conv, uint32_t isfs) {
    I2_FN(fn);
    NV_R(31, R(5)); NV_R(30, R(4)); NV_R(29, R(3));
    if (nd_uninit(GM_PASS, ra_init)) return;
    R(3) = gm_u32(R(29) + FI_FD); R(4) = R(30); R(5) = R(31);
    CALL(ra_isfs, isfs);
    CALL(ra_conv, NAND_CONVERT_ERROR);
}
/* NANDReadAsync / NANDWriteAsync (info, buffer, length, callback, block) */
static void nd_rw_async(GM_CTX, uint32_t fn, uint32_t ra_init, uint32_t ra_isfs, uint32_t ra_conv, uint32_t isfs) {
    I2_FN(fn);
    NV_R(27, R(3)); NV_R(28, R(4)); NV_R(29, R(5)); NV_R(30, R(6)); NV_R(31, R(7));
    if (!nd_uninit(GM_PASS, ra_init)) {
        gm_set_u32(R(31) + CB_CALLBACK, R(30));
        R(6) = NAND_CALLBACK; R(4) = R(28); R(5) = R(29); R(3) = gm_u32(R(27) + FI_FD); R(7) = R(31);
        CALL(ra_isfs, isfs);
        CALL(ra_conv, NAND_CONVERT_ERROR);
    }
    R(11) = gm_frame_sp + 32;
}
static void nd_NANDRead(GM_CTX)       { nd_rw(GM_PASS, 0x801D89F0u, 0x801D8A18u, 0x801D8A30u, 0x801D8A34u, ISFS_READ); }   /* FNADDR */
static void nd_NANDReadAsync(GM_CTX)  { nd_rw_async(GM_PASS, 0x801D8A60u, 0x801D8A8Cu, 0x801D8ABCu, 0x801D8AC0u, ISFS_READ_ASYNC); }   /* FNADDR */
static void nd_NANDWrite(GM_CTX)      { nd_rw(GM_PASS, 0x801D8AE0u, 0x801D8B08u, 0x801D8B20u, 0x801D8B24u, ISFS_WRITE); }   /* FNADDR */
static void nd_NANDWriteAsync(GM_CTX) { nd_rw_async(GM_PASS, 0x801D8B50u, 0x801D8B7Cu, 0x801D8BACu, 0x801D8BB0u, ISFS_WRITE_ASYNC); }   /* FNADDR */

/* ================================================================== move */
/* 0x801D8E20 (by use) nandMove(path, destination directory, block, async, no private check):
   the file keeps its name in the destination */
static void nd_nandMove(GM_CTX) {
    I2_FN(0x801D8E20u);
    const gptr f = gm_frame_sp;
    NV_R(31, R(7)); NV_R(30, R(6)); NV_R(29, R(5)); NV_R(28, R(4));
    R(4) = R(3); R(3) = f + 88;
    nd_zero(GM_PASS, f + 88, ND_PATH_WORDS, 0);           /* the old path */
    nd_zero(GM_PASS, f + 24, ND_PATH_WORDS, 0);           /* the new one */
    gm_set_u32(f + 8, 0); gm_set_u32(f + 12, 0); gm_set_u32(f + 16, 0); gm_set_u8(f + 20, 0);   /* the name (13) */
    CALL(0x801D8EECu, NAND_ABS_PATH);
    R(3) = f + 8; R(4) = f + 88; CALL(0x801D8EF8u, NAND_RELATIVE_NAME);
    R(4) = R(28); R(3) = f + 24; CALL(0x801D8F04u, NAND_ABS_PATH);
    R(3) = f + 24; R(4) = STR_ROOT; CALL(0x801D8F10u, F_STRCMP);
    if (CMPS(R(3), 0) == 0) {
        R(3) = f + 24; R(5) = f + 8; R(4) = STR_SLASH_S;
        CR_SETBIT(ctx, 6, 0); CALL(0x801D8F2Cu, F_SPRINTF);
    } else {
        R(3) = f + 24; R(4) = STR_ROOT; CALL(0x801D8F3Cu, F_STRCAT);
        R(3) = f + 24; R(4) = f + 8; CALL(0x801D8F48u, F_STRCAT);
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = f + 88; CALL(0x801D8F58u, NAND_IS_PRIVATE);
        int priv = CMPS(R(3), 0) != 0;
        if (!priv) { R(3) = f + 24; CALL(0x801D8F68u, NAND_IS_PRIVATE); priv = CMPS(R(3), 0) != 0; }
        if (priv) { R(3) = (uint32_t)ISFS_EACCES; return; }
    }
    if (CMPS(R(30), 0) != 0) {
        R(5) = NAND_CALLBACK; R(6) = R(29); R(3) = f + 88; R(4) = f + 24;
        CALL(0x801D8F98u, ISFS_RENAME_ASYNC);
    } else {
        R(3) = f + 88; R(4) = f + 24;
        CALL(0x801D8FA8u, ISFS_RENAME);
    }
}
/* 0x801D8FD0 NANDMove(path, destination directory) */
static void nd_NANDMove(GM_CTX) {
    I2_FN(0x801D8FD0u);
    NV_R(31, R(4)); NV_R(30, R(3));
    if (nd_uninit(GM_PASS, 0x801D8FF0u)) return;
    R(3) = R(30); R(4) = R(31); R(5) = 0; R(6) = 0; R(7) = 0;
    CALL(0x801D9010u, NAND_MOVE);
    CALL(0x801D9014u, NAND_CONVERT_ERROR);
}

/* ================================================================== frames of computed size */
/* r11 = sp & mask, r12 = sp, r11 = size - r11 (subfic), stwux sp, sp, r11; r0 = LR, saved at the
   caller's sp + 4: a frame aligned for a buffer the IOS client takes */
static gptr nd_aligned_enter(GM_CTX, uint32_t mask, uint32_t size) {
    R(11) = R(1) & mask; R(12) = R(1);
    const uint32_t a = R(11); R(11) = size - a; ctx->xer_ca = size >= a;
    const uint32_t sp = R(1) + R(11); gm_set_u32(sp, R(1)); R(1) = sp;
    R(0) = ctx->lr;
    return sp;
}
/* the epilogue: r10 = the caller's sp, LR from it, the saved registers below it */
static void nd_aligned_leave(GM_CTX, int nregs) {
    R(10) = gm_u32(R(1));
    R(0) = gm_u32(R(10) + 4);
    for (int i = 0; i < nregs; i++) R(31 - i) = gm_u32(R(10) - 4 - 4 * (uint32_t)i);
    ctx->lr = R(0); R(1) = R(10);
}
#define GL_FRAME_MASK       0x1Fu
#define GL_FRAME_SIZE       0xFFFFFFA0u /* (subfic: -96) */
#define GL_STATS            32          /* ISFS's file stats: + 0 the length */
/* 0x801D9040 NANDGetLength(info, length *) */
static void nd_NANDGetLength(GM_CTX) {
    nd_aligned_enter(GM_PASS, GL_FRAME_MASK, GL_FRAME_SIZE);
    gm_set_u32(R(12) + 4, R(0));
    gm_set_u32(R(12) - 4, R(31)); NV_R(31, R(4));
    gm_set_u32(R(12) - 8, R(30)); NV_R(30, R(3));
    if (!nd_uninit(GM_PASS, 0x801D906Cu)) {
        R(3) = gm_u32(R(30) + FI_FD); R(4) = R(1) + GL_STATS;
        CALL(0x801D9088u, ISFS_GET_FILE_STATS);
        if (CMPS(R(3), 0) == 0 && CMPS(R(31), 0) != 0) {
            R(0) = gm_u32(R(1) + GL_STATS); gm_set_u32(R(31), R(0));
        }
        CALL(0x801D90ACu, NAND_CONVERT_ERROR);
    }
    nd_aligned_leave(GM_PASS, 2);
}

/* ================================================================== permissions and status */
/* 0x801D90D0 nandComposePerm(u8 *perm, owner, group, other): bits 5-4 the owner's, 3-2 the
   group's, 1-0 the others' (read 1 -> the high bit) */
static void nd_nandComposePerm(GM_CTX) {
    static const struct { int reg; uint32_t bit, set; } b[6] = {
        { 4, 1, 0x10 }, { 4, 2, 0x20 }, { 5, 1, 0x04 }, { 5, 2, 0x08 }, { 6, 1, 0x01 }, { 6, 2, 0x02 } };
    R(7) = 0;
    for (int i = 0; i < 6; i++) {
        R(0) = R(b[i].reg) & b[i].bit; CR0(ctx, R(0));
        if (R(0)) R(7) |= b[i].set;
    }
    gm_set_u8(R(3), (uint8_t)R(7));
}
/* 0x801D9130 (by use) nandSplitPerm(perm, owner *, group *, other *): the other way */
static void nd_nandSplitPerm(GM_CTX) {
    static const struct { uint32_t bit; int reg; uint32_t set; } b[6] = {
        { 0x10, 4, 1 }, { 0x20, 4, 2 }, { 0x04, 5, 1 }, { 0x08, 5, 2 }, { 0x01, 6, 1 }, { 0x02, 6, 2 } };
    R(0) = R(3) & NAND_PERM_OWNER_R; CR0(ctx, R(0));
    const int first = R(0) != 0;
    R(0) = 0;
    gm_set_u32(R(4), 0); gm_set_u32(R(5), 0); gm_set_u32(R(6), 0);
    for (int i = 0; i < 6; i++) {
        int set;
        if (i == 0) set = first;
        else { R(0) = R(3) & b[i].bit; CR0(ctx, R(0)); set = R(0) != 0; }
        if (!set) continue;
        const gptr p = R(b[i].reg);
        R(0) = gm_u32(p) | b[i].set; gm_set_u32(p, R(0));
    }
}
/* 0x801D91C0 (by use) nandGetStatus(path, status *, block, async, no private check) */
static void nd_nandGetStatus(GM_CTX) {
    I2_FN(0x801D91C0u);
    const gptr f = gm_frame_sp;
    NV_R(31, R(7)); NV_R(30, R(6)); NV_R(29, R(5)); NV_R(28, R(4));
    R(4) = R(3); R(3) = f + 32;
    nd_zero(GM_PASS, f + 32, ND_PATH_WORDS, 0);
    CALL(0x801D923Cu, NAND_ABS_PATH);
    if (CMPS(R(31), 0) == 0) {
        R(3) = f + 32; CALL(0x801D924Cu, NAND_IS_UNDER_PRIV);
        if (CMPS(R(3), 0) != 0) { R(3) = (uint32_t)ISFS_EACCES; return; }
    }
    if (CMPS(R(30), 0) != 0) {
        gm_set_u32(f + 8, R(29));                          /* (the ninth argument: the block) */
        R(4) = R(28); R(3) = f + 32; R(5) = R(28) + 4;
        R(6) = R(29) + CB_ATTR; R(7) = R(29) + CB_OWNER; R(8) = R(29) + CB_GROUP; R(9) = R(29) + CB_OTHER;
        R(10) = NAND_STATUS_CALLBACK;
        CALL(0x801D9290u, ISFS_GET_ATTR_ASYNC);
        return;
    }
    R(0) = 0;
    gm_set_u32(f + 28, 0); R(4) = R(28); R(3) = f + 32; gm_set_u32(f + 24, 0);
    R(5) = R(28) + 4; R(6) = f + 28; R(7) = f + 24; gm_set_u32(f + 20, 0);
    R(8) = f + 20; R(9) = f + 16; gm_set_u32(f + 16, 0);
    CALL(0x801D92C8u, ISFS_GET_ATTR);
    const int ok = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (ok) {
        R(4) = gm_u32(f + 24); R(3) = R(28) + ST_PERM; R(5) = gm_u32(f + 20); R(6) = gm_u32(f + 16);
        CALL(0x801D92E8u, NAND_COMPOSE_PERM);
        R(0) = gm_u32(f + 28); gm_set_u8(R(28) + ST_ATTR, (uint8_t)R(0));
    }
    R(3) = R(31);
}
/* 0x801D9320 (by use) nandGetStatusCallback(result, block) */
static void nd_nandGetStatusCallback(GM_CTX) {
    I2_FN(0x801D9320u);
    const int ok = CMPS(R(3), 0) == 0;
    NV_R(31, R(4)); NV_R(30, R(3));
    if (ok) {
        R(3) = gm_u32(R(4) + CB_STATUS);
        R(0) = gm_u32(R(4) + CB_ATTR); gm_set_u8(R(3) + ST_ATTR, (uint8_t)R(0));
        R(3) += ST_PERM;
        R(4) = gm_u32(R(4) + CB_OWNER); R(5) = gm_u32(R(31) + CB_GROUP); R(6) = gm_u32(R(31) + CB_OTHER);
        CALL(0x801D9364u, NAND_COMPOSE_PERM);
    }
    R(3) = R(30); CALL(0x801D936Cu, NAND_CONVERT_ERROR);
    nd_user_callback(GM_PASS, 0x801D937Cu, R(31));
}
/* 0x801D9410 NANDPrivateGetStatusAsync(path, status *, callback, block) */
static void nd_NANDPrivateGetStatusAsync(GM_CTX) {
    I2_FN(0x801D9410u);
    NV_R(31, R(6)); NV_R(30, R(5)); NV_R(29, R(4)); NV_R(28, R(3));
    if (nd_uninit(GM_PASS, 0x801D9440u)) return;
    gm_set_u32(R(31) + CB_CALLBACK, R(30));
    R(3) = R(28); R(4) = R(29); R(5) = R(31);
    gm_set_u32(R(31) + CB_STATUS, R(29));
    R(6) = 1; R(7) = 1;
    CALL(0x801D9470u, NAND_GET_STATUS);
    CALL(0x801D9474u, NAND_CONVERT_ERROR);
}

/* ================================================================== open / close */
/* 0x801D94A0 nandOpen(path, mode, block, async, no private check) */
static void nd_nandOpen(GM_CTX) {
    I2_FN(0x801D94A0u);
    const gptr f = gm_frame_sp;
    R(0) = 0; gm_set_u32(f + 8, 0);
    NV_R(27, R(4)); R(4) = R(3);
    NV_R(28, R(5)); NV_R(29, R(6)); NV_R(30, R(7));
    R(3) = f + 8; NV_R(31, 0);
    nd_zero(GM_PASS, f + 8, ND_PATH_WORDS, 0);
    CALL(0x801D9518u, NAND_ABS_PATH);
    int refused = 0;
    if (CMPS(R(30), 0) == 0) {
        R(3) = f + 8; CALL(0x801D9528u, NAND_IS_PRIVATE);
        if (CMPS(R(3), 0) != 0) { R(3) = (uint32_t)ISFS_EACCES; refused = 1; }
    }
    if (!refused) {
        NV_R(31, nd_access(GM_PASS, R(27)));
        if (CMPS(R(29), 0) != 0) {
            R(5) = NAND_OPEN_CALLBACK; R(4) = R(31); R(6) = R(28); R(3) = f + 8;
            CALL(0x801D9588u, ISFS_OPEN_ASYNC);
        } else {
            R(4) = R(31); R(3) = f + 8;
            CALL(0x801D9598u, ISFS_OPEN);
        }
    }
    R(11) = f + 96;
}
/* NANDOpen / NANDPrivateOpen (path, info, mode): the descriptor into the info, state open */
static void nd_open_sync(GM_CTX, uint32_t fn, uint32_t ra_init, uint32_t ra_open, uint32_t ra_conv, uint32_t no_check) {
    I2_FN(fn);
    NV_R(31, R(5)); NV_R(30, R(4)); NV_R(29, R(3));
    if (nd_uninit(GM_PASS, ra_init)) return;
    R(3) = R(29); R(4) = R(31); R(5) = 0; R(6) = 0; R(7) = no_check;
    CALL(ra_open, NAND_OPEN);
    if (CMPS(R(3), 0) < 0) { CALL(ra_conv, NAND_CONVERT_ERROR); return; }
    gm_set_u32(R(30) + FI_FD, R(3));
    R(0) = 1; R(3) = NAND_RESULT_OK;
    gm_set_u8(R(30) + FI_STATE, FI_STATE_OPEN);
}
static void nd_NANDOpen(GM_CTX) { nd_open_sync(GM_PASS, 0x801D95B0u, 0x801D95D8u, 0x801D9600u, 0x801D9620u, 0); }   /* FNADDR */
/* NANDOpenAsync / NANDPrivateOpenAsync (path, info, mode, callback, block) */
static void nd_open_async(GM_CTX, uint32_t fn, uint32_t ra_init, uint32_t ra_open, uint32_t ra_conv, uint32_t no_check) {
    I2_FN(fn);
    NV_R(27, R(3)); NV_R(28, R(4)); NV_R(29, R(5)); NV_R(30, R(6)); NV_R(31, R(7));
    if (!nd_uninit(GM_PASS, ra_init)) {
        gm_set_u32(R(31) + CB_CALLBACK, R(30));
        R(3) = R(27); R(4) = R(29); R(5) = R(31);
        gm_set_u32(R(31) + CB_INFO, R(28));
        R(6) = 1; R(7) = no_check;
        CALL(ra_open, NAND_OPEN);
        CALL(ra_conv, NAND_CONVERT_ERROR);
    }
    R(11) = gm_frame_sp + 32;
}
static void nd_NANDOpenAsync(GM_CTX)        { nd_open_async(GM_PASS, 0x801D96D0u, 0x801D96FCu, 0x801D972Cu, 0x801D9730u, 0); }   /* FNADDR */
static void nd_NANDPrivateOpenAsync(GM_CTX) { nd_open_async(GM_PASS, 0x801D9750u, 0x801D977Cu, 0x801D97ACu, 0x801D97B0u, 1); }   /* FNADDR */
/* 0x801D97D0 nandOpenCallback(result, block): the descriptor into the block's info */
static void nd_nandOpenCallback(GM_CTX) {
    I2_FN(0x801D97D0u);
    const int failed = CMPS(R(3), 0) < 0;
    NV_R(31, R(4));
    if (failed) {
        CALL(0x801D9824u, NAND_CONVERT_ERROR);
        nd_user_callback(GM_PASS, 0x801D9834u, R(31));
        return;
    }
    R(5) = gm_u32(R(4) + CB_INFO); R(6) = SAFE_STEP_OPENED; R(0) = FI_STATE_OPEN;
    gm_set_u32(R(5) + FI_FD, R(3));
    R(3) = NAND_RESULT_OK;
    R(5) = gm_u32(R(4) + CB_INFO); gm_set_u8(R(5) + FI_STEP, (uint8_t)R(6));
    R(5) = gm_u32(R(4) + CB_INFO); gm_set_u8(R(5) + FI_STATE, (uint8_t)R(0));
    R(12) = gm_u32(R(4) + CB_CALLBACK); ctx->ctr = R(12);
    GM_CALLV(0x801D981Cu, ctx->ctr, 0);
}
/* 0x801D9850 NANDClose(info) */
static void nd_NANDClose(GM_CTX) {
    I2_FN(0x801D9850u);
    NV_R(31, R(3));
    if (nd_uninit(GM_PASS, 0x801D9868u)) return;
    R(0) = gm_u8(R(31) + FI_STATE);
    if (CMPU(R(0), FI_STATE_OPEN) != 0) { R(3) = (uint32_t)NAND_RESULT_INVALID; return; }
    R(3) = gm_u32(R(31) + FI_FD);
    CALL(0x801D9894u, ISFS_CLOSE);
    if (CMPS(R(3), 0) == 0) { R(0) = FI_STATE_CLOSED; gm_set_u8(R(31) + FI_STATE, FI_STATE_CLOSED); }
    CALL(0x801D98A8u, NAND_CONVERT_ERROR);
}
/* 0x801D98C0 NANDCloseAsync(info, callback, block) */
static void nd_NANDCloseAsync(GM_CTX) {
    I2_FN(0x801D98C0u);
    NV_R(31, R(5)); NV_R(30, R(4)); NV_R(29, R(3));
    if (nd_uninit(GM_PASS, 0x801D98E8u)) return;
    R(0) = gm_u8(R(29) + FI_STATE);
    if (CMPU(R(0), FI_STATE_OPEN) != 0) { R(3) = (uint32_t)NAND_RESULT_INVALID; return; }
    gm_set_u32(R(31) + CB_CALLBACK, R(30));
    R(4) = NAND_CLOSE_CALLBACK; R(5) = R(31);
    gm_set_u32(R(31) + CB_INFO, R(29));
    R(3) = gm_u32(R(29) + FI_FD);
    CALL(0x801D9928u, ISFS_CLOSE_ASYNC);
    CALL(0x801D992Cu, NAND_CONVERT_ERROR);
}
/* 0x801D9F00 (by use) nandCloseCallback(result, block) */
static void nd_nandCloseCallback(GM_CTX) {
    I2_FN(0x801D9F00u);
    const int ok = CMPS(R(3), 0) == 0;
    NV_R(31, R(4));
    if (ok) {
        R(5) = gm_u32(R(4) + CB_INFO); R(6) = SAFE_STEP_CLOSED; R(0) = FI_STATE_CLOSED;
        gm_set_u8(R(5) + FI_STEP, (uint8_t)R(6));
        R(4) = gm_u32(R(4) + CB_INFO); gm_set_u8(R(4) + FI_STATE, (uint8_t)R(0));
    }
    CALL(0x801D9F38u, NAND_CONVERT_ERROR);
    nd_user_callback(GM_PASS, 0x801D9F48u, R(31));
}

/* ================================================================== the safe open / close */
/* 0x801D9950 NANDSafeOpen(path, info, mode, buffer, length): nandSafeOpen(..., 0, 1) */
static void nd_NANDSafeOpen(GM_CTX) {
    R(8) = 0; R(9) = 1;
    GM_TAIL(NAND_SAFE_OPEN, 0);
}
/* the safe open's copy of the original into the temporary file (r26 the original, r27 the copy,
   r29 the buffer, r30 its size): 0 or the failing ISFS result, in r5 */
static void nd_safe_copy(GM_CTX) {
    for (;;) {
        R(3) = R(26); R(4) = R(29); R(5) = R(30);
        CALL(0x801D9C5Cu, ISFS_READ);
        const int c = CMPS(R(3), 0);
        R(5) = R(3);
        if (c == 0) { R(5) = 0; return; }
        if (c < 0) return;
        R(3) = R(27); R(4) = R(29);
        CALL(0x801D9C84u, ISFS_WRITE);
        if (CMPS(R(3), 0) < 0) { R(5) = R(3); return; }
        GM_LOOP();
    }
}
/* the write modes: a temporary directory (one per call, numbered, unless r31), the temporary copy
   with the original's attributes, the original copied in, and the copy rewound */
static void nd_safe_open_write(GM_CTX, gptr f) {
    R(0) = 0; R(3) = STR_TMP_SYS;
    gm_set_u32(f + 32, 0); NV_R(26, 0xFFFFFFFFu); R(4) = 0;
    gm_set_u32(f + 36, 0); R(5) = 3; R(6) = 3; R(7) = 3;
    gm_set_u32(f + 40, 0); gm_set_u8(f + 44, 0);
    CALL(0x801D9A8Cu, ISFS_CREATE_DIR);
    if (CMPS(R(3), 0) != 0 && CMPS(R(3), ISFS_EEXIST) != 0) { CALL(0x801D9AA0u, NAND_CONVERT_ERROR); return; }
    R(0) = SAFE_STEP_TMPDIR; gm_set_u8(R(28) + FI_STEP, SAFE_STEP_TMPDIR);
    R(3) = R(28) + FI_PATH; R(4) = f + 28; R(5) = f + 8; R(6) = f + 24; R(7) = f + 20; R(8) = f + 16; R(9) = f + 12;
    CALL(0x801D9ACCu, ISFS_GET_ATTR);
    if (CMPS(R(3), 0) != 0) { CALL(0x801D9AD8u, NAND_CONVERT_ERROR); return; }
    R(3) = R(28) + FI_PATH; R(4) = NAND_MODE_READ;
    CALL(0x801D9AE8u, ISFS_OPEN);
    const int bad = CMPS(R(3), 0) < 0;
    gm_set_u32(R(28) + FI_ORIG_FD, R(3));
    if (bad) { CALL(0x801D9AF8u, NAND_CONVERT_ERROR); return; }
    const int shared = CMPS(R(31), 0) != 0;
    R(0) = SAFE_STEP_OPENED; gm_set_u8(R(28) + FI_STEP, SAFE_STEP_OPENED);
    if (!shared) {                                          /* a numbered directory of its own */
        CALL(0x801D9B10u, OS_DISABLE_INTR);
        NV_R(26, gm_u32(NAND_TMP_COUNT));
        R(0) = R(26) + 1; gm_set_u32(NAND_TMP_COUNT, R(0));
        CALL(0x801D9B20u, OS_RESTORE_INTR);
        R(6) = R(26); R(3) = f + 48; R(4) = STR_S_08X; R(5) = STR_TMP_SYS;
        CR_SETBIT(ctx, 6, 0); CALL(0x801D9B3Cu, F_SPRINTF);
        R(3) = f + 48; R(4) = 0; R(5) = 3; R(6) = 0; R(7) = 0;
        CALL(0x801D9B54u, ISFS_CREATE_DIR);
        if (CMPS(R(3), 0) != 0) { CALL(0x801D9B60u, NAND_CONVERT_ERROR); return; }
        R(0) = SAFE_STEP_TMPSUB; gm_set_u8(R(28) + FI_STEP, SAFE_STEP_TMPSUB);
    }
    R(3) = f + 32; R(4) = R(28) + FI_PATH;
    CALL(0x801D9B78u, NAND_RELATIVE_NAME);
    if (CMPS(R(31), 0) == 0) {
        R(4) = STR_TMP_PATH_N; R(5) = STR_TMP_SYS; R(6) = R(26); R(3) = R(28) + FI_TMP_PATH; R(7) = f + 32;
        CR_SETBIT(ctx, 6, 0); CALL(0x801D9BA4u, F_SPRINTF);
    } else {
        R(5) = STR_TMP_SYS; R(3) = R(28) + FI_TMP_PATH; R(6) = f + 32; R(4) = STR_S_S;
        CR_SETBIT(ctx, 6, 0); CALL(0x801D9BC4u, F_SPRINTF);
    }
    R(4) = gm_u32(f + 24); R(3) = R(28) + FI_TMP_PATH; R(5) = gm_u32(f + 20); R(6) = gm_u32(f + 16); R(7) = gm_u32(f + 12);
    CALL(0x801D9BDCu, ISFS_CREATE_FILE);
    if (CMPS(R(3), 0) != 0) { CALL(0x801D9BE8u, NAND_CONVERT_ERROR); return; }
    const int write = CMPU(R(27), NAND_MODE_WRITE) == 0;
    R(0) = SAFE_STEP_CREATED; gm_set_u8(R(28) + FI_STEP, SAFE_STEP_CREATED);
    if (write) {
        R(3) = R(28) + FI_TMP_PATH; R(4) = NAND_MODE_WRITE;
        CALL(0x801D9C08u, ISFS_OPEN); gm_set_u32(R(28) + FI_FD, R(3));
    } else if (CMPU(R(27), NAND_MODE_RW) == 0) {
        R(3) = R(28) + FI_TMP_PATH; R(4) = NAND_MODE_RW;
        CALL(0x801D9C24u, ISFS_OPEN); gm_set_u32(R(28) + FI_FD, R(3));
    }
    R(3) = gm_u32(R(28) + FI_FD);
    if (CMPS(R(3), 0) < 0) { CALL(0x801D9C38u, NAND_CONVERT_ERROR); return; }
    R(0) = SAFE_STEP_COPIED; gm_set_u8(R(28) + FI_STEP, SAFE_STEP_COPIED);
    NV_R(26, gm_u32(R(28) + FI_ORIG_FD)); NV_R(27, R(3));
    nd_safe_copy(GM_PASS);
    if (CMPS(R(5), 0) != 0) { R(3) = R(5); CALL(0x801D9CA0u, NAND_CONVERT_ERROR); return; }
    R(3) = gm_u32(R(28) + FI_FD); R(4) = 0; R(5) = 0;
    CALL(0x801D9CB4u, ISFS_SEEK);
    if (CMPS(R(3), 0) != 0) { CALL(0x801D9CC0u, NAND_CONVERT_ERROR); return; }
    R(0) = CMPS(R(31), 0) != 0 ? FI_STATE_SAFE_RW : FI_STATE_SAFE;
    gm_set_u8(R(28) + FI_STATE, (uint8_t)R(0));
    R(3) = NAND_RESULT_OK;
    CALL(0x801D9CE8u, NAND_CONVERT_ERROR);
}
/* 0x801D9960 (by use) nandSafeOpen(path, info, mode, buffer, length, no private check, shared
   temporary directory): read opens the file itself; write and read-write work on a copy */
static void nd_nandSafeOpen_body(GM_CTX, gptr f) {
    if (nd_uninit(GM_PASS, 0x801D9994u)) return;
    if (CMPS(R(31), 0) != 0) {
        R(0) = R(30) & 0x3FFFu; CR0(ctx, R(0));
        if (R(0)) { R(3) = (uint32_t)NAND_RESULT_INVALID; return; }
    }
    R(0) = 0; gm_set_u8(R(28) + FI_MODE, (uint8_t)R(27));
    R(4) = R(25); R(3) = R(28) + FI_PATH;
    gm_set_u8(R(28) + FI_STEP, 0);
    CALL(0x801D99D4u, NAND_ABS_PATH);
    if (CMPS(R(26), 0) == 0) {
        R(3) = R(28) + FI_PATH; CALL(0x801D99E4u, NAND_IS_PRIVATE);
        if (CMPS(R(3), 0) != 0) { R(3) = (uint32_t)NAND_RESULT_ACCESS; return; }
    }
    if (CMPU(R(27), NAND_MODE_READ) == 0) {
        R(3) = R(28) + FI_PATH; R(4) = NAND_MODE_READ;
        CALL(0x801D9A08u, ISFS_OPEN);
        if (CMPS(R(3), 0) < 0) { CALL(0x801D9A44u, NAND_CONVERT_ERROR); return; }
        const int shared = CMPS(R(31), 0) != 0;
        R(0) = SAFE_STEP_OPENED;
        gm_set_u32(R(28) + FI_FD, R(3)); gm_set_u8(R(28) + FI_STEP, SAFE_STEP_OPENED);
        R(0) = shared ? FI_STATE_SAFE_RW : FI_STATE_SAFE;
        gm_set_u8(R(28) + FI_STATE, (uint8_t)R(0));
        R(3) = NAND_RESULT_OK;
        return;
    }
    R(0) = (R(27) + 254) & 0xFFu;                           /* (mode - 2) as a byte: write or read-write */
    if (CMPU(R(0), 1) > 0) { R(3) = (uint32_t)NAND_RESULT_INVALID; return; }
    nd_safe_open_write(GM_PASS, f);
}
static void nd_nandSafeOpen(GM_CTX) {
    I2_FN(0x801D9960u);
    NV_R(25, R(3)); NV_R(28, R(4)); NV_R(27, R(5)); NV_R(29, R(6)); NV_R(30, R(7)); NV_R(26, R(8)); NV_R(31, R(9));
    nd_nandSafeOpen_body(GM_PASS, gm_frame_sp);
    R(11) = gm_frame_sp + 144;
}
/* 0x801D9D10 NANDSafeClose(info): nandSafeClose(info, 1) */
static void nd_NANDSafeClose(GM_CTX) {
    R(4) = 1;
    GM_TAIL(NAND_SAFE_CLOSE, 0);
}
/* 0x801D9D20 (by use) nandSafeClose(info, shared): the copy renamed over the original, its
   numbered directory deleted */
static void nd_nandSafeClose(GM_CTX) {
    I2_FN(0x801D9D20u);
    const gptr f = gm_frame_sp;
    NV_R(30, R(4)); NV_R(29, R(3));
    nd_zero(GM_PASS, f + 8, ND_PATH_WORDS, 0);
    if (nd_uninit(GM_PASS, 0x801D9D88u)) return;
    R(0) = gm_u8(R(29) + FI_STATE);
    int ok = 0;
    if (CMPU(R(0), FI_STATE_SAFE) == 0 && CMPS(R(30), 0) == 0) ok = 1;
    else if (CMPU(R(0), FI_STATE_SAFE_RW) == 0 && CMPS(R(30), 0) != 0) ok = 1;
    if (!ok) { R(3) = (uint32_t)NAND_RESULT_INVALID; return; }
    R(3) = gm_u8(R(29) + FI_MODE);
    if (CMPU(R(3), NAND_MODE_READ) == 0) {
        R(3) = gm_u32(R(29) + FI_FD);
        CALL(0x801D9DD8u, ISFS_CLOSE);
        if (CMPS(R(3), 0) == 0) {
            const int shared = CMPS(R(30), 0) != 0;
            R(0) = SAFE_STEP_CLOSED; gm_set_u8(R(29) + FI_STEP, SAFE_STEP_CLOSED);
            R(0) = shared ? FI_STATE_SAFE_RW_CLOSED : FI_STATE_SAFE_CLOSED;
            gm_set_u8(R(29) + FI_STATE, (uint8_t)R(0));
        }
        CALL(0x801D9E08u, NAND_CONVERT_ERROR);
        return;
    }
    R(0) = (R(3) + 254) & 0xFFu;
    if (CMPU(R(0), 1) > 0) {
        R(3) = STR_ILLEGAL_INFO;
        CR_SETBIT(ctx, 6, 0); CALL(0x801D9ED4u, OS_REPORT);
        R(3) = (uint32_t)NAND_RESULT_INVALID;
        return;
    }
    R(3) = gm_u32(R(29) + FI_FD);
    CALL(0x801D9E24u, ISFS_CLOSE);
    if (CMPS(R(3), 0) != 0) { CALL(0x801D9E30u, NAND_CONVERT_ERROR); return; }
    NV_R(31, SAFE_STEP_CLOSED_TMP); gm_set_u8(R(29) + FI_STEP, SAFE_STEP_CLOSED_TMP);
    R(3) = gm_u32(R(29) + FI_ORIG_FD);
    CALL(0x801D9E44u, ISFS_CLOSE);
    if (CMPS(R(3), 0) != 0) { CALL(0x801D9E50u, NAND_CONVERT_ERROR); return; }
    R(0) = SAFE_STEP_CLOSED; gm_set_u8(R(29) + FI_STEP, SAFE_STEP_CLOSED);
    R(3) = R(29) + FI_TMP_PATH; R(4) = R(29) + FI_PATH;
    CALL(0x801D9E68u, ISFS_RENAME);
    if (CMPS(R(3), 0) != 0) { CALL(0x801D9E74u, NAND_CONVERT_ERROR); return; }
    const int shared = CMPS(R(30), 0) != 0;
    R(0) = SAFE_STEP_RENAMED; gm_set_u8(R(29) + FI_STEP, SAFE_STEP_RENAMED);
    if (!shared) {
        R(3) = f + 8; R(4) = R(29) + FI_TMP_PATH;
        CALL(0x801D9E94u, NAND_PARENT_DIR);
        R(3) = f + 8;
        CALL(0x801D9E9Cu, ISFS_DELETE);
        if (CMPS(R(3), 0) == 0) {
            R(4) = SAFE_STEP_DELETED; R(0) = FI_STATE_SAFE_CLOSED;
            gm_set_u8(R(29) + FI_STEP, SAFE_STEP_DELETED); gm_set_u8(R(29) + FI_STATE, FI_STATE_SAFE_CLOSED);
        }
    } else
        gm_set_u8(R(29) + FI_STATE, (uint8_t)R(31));
    CALL(0x801D9EC0u, NAND_CONVERT_ERROR);
}

/* ================================================================== paths */
/* 0x801DA1F0 nandGetHeadToken(head, rest, path): the path's first element and the rest */
static void nd_nandGetHeadToken(GM_CTX) {
    I2_FN(0x801DA1F0u);
    NV_R(27, R(3)); NV_R(28, R(4)); NV_R(29, R(5)); NV_R(31, R(5)); NV_R(30, 0);
    for (;;) {                                              /* (to and including the terminating 0) */
        R(3) = R(29); CALL(0x801DA2A4u, F_STRLEN);
        if (CMPU(R(30), R(3)) > 0) break;
        GM_LOOP();                                          /* (the test sits at the bottom: every pass is a back-edge) */
        R(0) = (uint32_t)(int32_t)(int8_t)gm_u8(R(31));
        if (CMPS(R(0), ND_DIR_CHAR) == 0) {
            R(3) = R(27); R(4) = R(29); R(5) = R(30);
            CALL(0x801DA23Cu, F_STRNCPY);
            R(4) = R(30) + R(29); R(3) = 0;
            R(0) = gm_u8(R(4) + 1);
            gm_set_u8(R(27) + R(30), 0);
            R(0) = (uint32_t)(int32_t)(int8_t)R(0); CR0(ctx, R(0));
            if (R(0) == 0) gm_set_u8(R(28), 0);
            else { R(3) = R(28); R(4) += 1; CALL(0x801DA268u, F_STRCPY); }
            break;
        }
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(27); R(4) = R(29); R(5) = R(30);
            CALL(0x801DA284u, F_STRNCPY);
            R(0) = 0; gm_set_u8(R(27) + R(30), 0); gm_set_u8(R(28), 0);
            break;
        }
        NV_R(30, R(30) + 1); NV_R(31, R(31) + 1);
    }
    R(11) = gm_frame_sp + 32;
}
/* 0x801DA2D0 nandGetRelativeName(name, path): the path's last element ("" for the root) */
static void nd_nandGetRelativeName(GM_CTX) {
    I2_FN(0x801DA2D0u);
    NV_R(31, R(4)); NV_R(30, R(3));
    R(3) = STR_ROOT_2;
    CALL(0x801DA2F4u, F_STRCMP);
    if (CMPS(R(3), 0) == 0) { R(3) = R(30); R(4) = STR_EMPTY; CALL(0x801DA308u, F_STRCPY); return; }
    R(3) = R(31); CALL(0x801DA314u, F_STRLEN);
    { const uint32_t a = R(3); R(4) = a - 1; ctx->xer_ca = a != 0; }
    const int neg = CMPS(R(4), 0) < 0;
    R(0) = R(4) + 1; R(3) = R(31) + R(4); ctx->ctr = R(0);
    if (!neg)
        for (;;) {
            R(0) = gm_u8(R(3));
            if (CMPS(R(0), ND_DIR_CHAR) == 0) break;
            R(4) -= 1; R(3) -= 1;
            if (--ctx->ctr == 0) break;
            GM_LOOP();
        }
    R(4) = R(31) + R(4); R(3) = R(30); R(4) += 1;
    CALL(0x801DA350u, F_STRCPY);
}
/* 0x801DA370 nandConvertPath(out, directory, relative path): "." and ".." resolved element by
   element (recursively, as the SDK does) */
static void nd_nandConvertPath(GM_CTX) {
    I2_FN(0x801DA370u);
    const gptr f = gm_frame_sp;
    NV_R(31, R(5)); NV_R(30, R(4)); NV_R(29, R(3));
    R(3) = R(31); CALL(0x801DA39Cu, F_STRLEN);
    if (CMPS(R(3), 0) == 0) { R(3) = R(29); R(4) = R(30); CALL(0x801DA3B0u, F_STRCPY); return; }
    R(5) = R(31); R(3) = f + 392; R(4) = f + 264;
    CALL(0x801DA3C4u, NAND_GET_HEAD_TOKEN);
    R(3) = f + 392; R(4) = STR_DOT; CALL(0x801DA3D0u, F_STRCMP);
    if (CMPS(R(3), 0) == 0) {                               /* "." */
        R(3) = R(29); R(4) = R(30); R(5) = f + 264;
        CALL(0x801DA3E8u, NAND_CONVERT_PATH);
        return;
    }
    R(3) = f + 392; R(4) = STR_DOTDOT; CALL(0x801DA3F8u, F_STRCMP);
    if (CMPS(R(3), 0) == 0) {                               /* "..": the directory's parent */
        R(4) = R(30); R(3) = f + 136; CALL(0x801DA40Cu, NAND_REMOVE_TAIL);
        R(3) = R(29); R(4) = f + 136; R(5) = f + 264;
        CALL(0x801DA41Cu, NAND_CONVERT_PATH);
        return;
    }
    R(0) = (uint32_t)(int32_t)(int8_t)gm_u8(f + 392); CR0(ctx, R(0));
    if (R(0) == 0) { R(3) = R(29); R(4) = R(30); CALL(0x801DA490u, F_STRCPY); return; }
    R(3) = R(30); R(4) = STR_ROOT_2; CALL(0x801DA438u, F_STRCMP);
    if (CMPS(R(3), 0) == 0) {
        R(3) = f + 8; R(5) = f + 392; R(4) = STR_SLASH_S_2;
        CR_SETBIT(ctx, 6, 0); CALL(0x801DA454u, F_SPRINTF);
    } else {
        R(5) = R(30); R(3) = f + 8; R(6) = f + 392; R(4) = STR_S_S_2;
        CR_SETBIT(ctx, 6, 0); CALL(0x801DA470u, F_SPRINTF);
    }
    R(3) = R(29); R(4) = f + 8; R(5) = f + 264;
    CALL(0x801DA480u, NAND_CONVERT_PATH);
}
/* 0x801DA4B0 nandIsPrivatePath(path): 1 under the private directory */
static void nd_nandIsPrivatePath(GM_CTX) {
    I2_FN(0x801DA4B0u);
    R(4) = NAND_PRIVATE_DIR; R(5) = NAND_PRIVATE_LEN;
    CALL(0x801DA4CCu, F_STRNCMP);
    R(0) = cntlzw(R(3)); R(3) = R(0) >> 5;
}
/* 0x801DA550 nandIsInitialized */
static void nd_nandIsInitialized(GM_CTX) {
    R(3) = gm_u32(NAND_LIB_STATE);
    R(0) = R(3) - ND_STATE_READY;
    R(0) = cntlzw(R(0)); R(3) = R(0) >> 5;
}

/* 0x801DA570 nandConvertErrorCode(ISFS result): the NAND result. The table is copied onto a frame
   aligned to 64 bytes first (+ 320), as the compiler builds a local array */
#define CE_FRAME_MASK       0x3Fu
#define CE_FRAME_SIZE       0xFFFFFD00u /* (subfic: -768) */
#define CE_TABLE            320
#define CE_MSG_A            192         /* the logged messages */
#define CE_MSG_B            64
static void nd_ce_log_tail(GM_CTX) {                       /* (an empty "if" the compiler kept) */
    if (CMPS(R(29), -23) < 0) CMPS(R(29), -100);
}
static void nd_nandConvertErrorCode(GM_CTX) {
    nd_aligned_enter(GM_PASS, CE_FRAME_MASK, CE_FRAME_SIZE);
    R(4) = NAND_ERR_TABLE; gm_set_u32(R(12) + 4, R(0));
    R(0) = NAND_ERR_PAIRS; R(6) = R(1) + CE_TABLE - 4;
    gm_set_u32(R(12) - 4, R(31)); NV_R(31, NAND_DATA);
    R(5) = R(4) - 4;
    gm_set_u32(R(12) - 8, R(30)); gm_set_u32(R(12) - 12, R(29)); NV_R(29, R(3));
    ctx->ctr = R(0);
    for (;;) {                                              /* the table onto the frame */
        R(4) = gm_u32(R(5) + 4); R(5) += 8; R(0) = gm_u32(R(5));
        gm_set_u32(R(6) + 4, R(4)); R(6) += 8; gm_set_u32(R(6), R(0));
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    const int neg = CMPS(R(3), 0) < 0;
    NV_R(30, 0); R(4) = 0;
    if (!neg) { R(3) = R(29); nd_aligned_leave(GM_PASS, 3); return; }
    R(0) = NAND_ERR_PAIRS; R(5) = R(1) + CE_TABLE; ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(5) + R(4));
        if (CMPS(R(3), R(0)) == 0) {
            static const int32_t logged[5] = { -114, -116, -117, -9, -12 };
            int log = 0;
            for (int i = 0; i < 5 && !log; i++) log = CMPS(R(3), logged[i]) == 0;
            if (log) {
                R(5) = R(29); R(3) = R(1) + CE_MSG_A; R(4) = R(31) + 200;
                CR_SETBIT(ctx, 6, 0); CALL(0x801DA638u, F_SPRINTF);
                R(4) = R(1) + CE_MSG_A; R(3) = 0;
                CR_SETBIT(ctx, 6, 0); CALL(0x801DA648u, NAND_LOG_ADD);
            }
            nd_ce_log_tail(GM_PASS);
            R(0) = LSL2(R(30) + 1); R(3) = R(1) + CE_TABLE;
            R(3) = gm_u32(R(3) + R(0));
            nd_aligned_leave(GM_PASS, 3);
            return;
        }
        NV_R(30, R(30) + 2); R(4) += 8;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(4) = R(29); R(3) = R(31) + 220;
    CR_SETBIT(ctx, 6, 0); CALL(0x801DA684u, OS_REPORT);
    R(5) = R(29); R(3) = R(1) + CE_MSG_B; R(4) = R(31) + 272;
    CR_SETBIT(ctx, 6, 0); CALL(0x801DA698u, F_SPRINTF);
    R(4) = R(1) + CE_MSG_B; R(3) = 0;
    CR_SETBIT(ctx, 6, 0); CALL(0x801DA6A8u, NAND_LOG_ADD);
    nd_ce_log_tail(GM_PASS);
    R(3) = (uint32_t)NAND_RESULT_UNKNOWN;
    nd_aligned_leave(GM_PASS, 3);
}
/* 0x801DA6E0 nandGenerateAbsPath(out, path): an absolute path as it is (without a final "/"),
   a relative one from the current directory */
static void nd_nandGenerateAbsPath(GM_CTX) {
    I2_FN(0x801DA6E0u);
    NV_R(31, R(4)); NV_R(30, R(3));
    R(3) = R(31); CALL(0x801DA704u, F_STRLEN);
    if (CMPS(R(3), 0) == 0) { R(3) = R(30); R(4) = STR_EMPTY; CALL(0x801DA718u, F_STRCPY); return; }
    if (nd_relative(GM_PASS, R(31))) {
        R(4) = NAND_CUR_DIR; R(3) = R(30); R(5) = R(31);
        CALL(0x801DA750u, NAND_CONVERT_PATH);
        return;
    }
    R(3) = R(30); R(4) = R(31); CALL(0x801DA760u, F_STRCPY);
    R(3) = R(30); CALL(0x801DA768u, F_STRLEN);
    if (CMPS(R(3), 0) == 0) return;
    R(4) = R(3) + R(30);
    nd_cut_slash(GM_PASS, R(4));
}

/* ================================================================== init */
/* 0x801DA860 NANDInit: ISFS's library, the title's data directory (ES) as the home and current
   directory, the shutdown function, the version */
static void nd_NANDInit(GM_CTX) {
    I2_FN(0x801DA860u);
    const gptr f = gm_frame_sp;
    NV_R(31, NAND_DATA);
    CALL(0x801DA880u, OS_DISABLE_INTR);
    R(0) = gm_u32(NAND_LIB_STATE);
    if (CMPS(R(0), ND_STATE_BUSY) == 0) { CALL(0x801DA890u, OS_RESTORE_INTR); R(3) = (uint32_t)-3; return; }
    if (CMPS(R(0), ND_STATE_READY) == 0) { CALL(0x801DA8A4u, OS_RESTORE_INTR); R(3) = NAND_RESULT_OK; return; }
    R(0) = ND_STATE_BUSY; gm_set_u32(NAND_LIB_STATE, ND_STATE_BUSY);
    CALL(0x801DA8B8u, OS_RESTORE_INTR);
    CALL(0x801DA8BCu, ISFS_OPEN_LIB);
    const int failed = CMPS(R(3), 0) != 0;
    NV_R(30, R(3));
    if (failed) {
        CALL(0x801DA960u, OS_DISABLE_INTR);
        R(0) = 0; gm_set_u32(NAND_LIB_STATE, 0);
        CALL(0x801DA96Cu, OS_RESTORE_INTR);
        R(3) = R(30); CALL(0x801DA974u, NAND_CONVERT_ERROR);
        return;
    }
    CALL(0x801DA8CCu, ESP_INIT_LIB);
    int ok = CMPS(R(3), 0) == 0; NV_R(30, R(3));
    if (ok) { R(3) = f + 8; CALL(0x801DA8E0u, ESP_GET_TITLE_ID); NV_R(30, R(3)); }
    if (CMPS(R(30), 0) == 0) {
        R(3) = gm_u32(f + 8); R(4) = gm_u32(f + 12); R(5) = NAND_HOME_DIR;
        CALL(0x801DA900u, ESP_GET_DATA_DIR); NV_R(30, R(3));
    }
    if (CMPS(R(30), 0) == 0) {
        R(3) = NAND_CUR_DIR; R(4) = NAND_HOME_DIR;
        CALL(0x801DA91Cu, F_STRCPY);
    }
    CALL(0x801DA920u, ESP_CLOSE_LIB);
    if (CMPS(R(30), 0) != 0) { R(3) = NAND_MSG_INIT; CR_SETBIT(ctx, 6, 0); CALL(0x801DA934u, OS_REPORT); }
    R(3) = NAND_SHUTDOWN_INFO; CALL(0x801DA93Cu, OS_REGISTER_SHUTDOWN);
    CALL(0x801DA940u, OS_DISABLE_INTR);
    R(0) = ND_STATE_READY; gm_set_u32(NAND_LIB_STATE, ND_STATE_READY);
    CALL(0x801DA94Cu, OS_RESTORE_INTR);
    R(3) = gm_u32(NAND_VERSION_P); CALL(0x801DA954u, OS_REGISTER_VERSION);
    R(3) = NAND_RESULT_OK;
}
/* 0x801DAAF0 NANDGetHomeDir(out) */
static void nd_NANDGetHomeDir(GM_CTX) {
    I2_FN(0x801DAAF0u);
    R(0) = gm_u32(NAND_LIB_STATE);
    R(0) = CMPS(R(0), ND_STATE_READY) == 0 ? 1 : 0;
    if (CMPS(R(0), 0) == 0) { R(3) = (uint32_t)NAND_RESULT_FATAL; return; }
    R(4) = NAND_HOME_DIR; CALL(0x801DAB30u, F_STRCPY);
    R(3) = NAND_RESULT_OK;
}
/* 0x801DAB50 (by use) nandCallback(result, block): the result converted, then the user's callback */
static void nd_nandCallback(GM_CTX) {
    I2_FN(0x801DAB50u);
    NV_R(31, R(4));
    CALL(0x801DAB68u, NAND_CONVERT_ERROR);
    nd_user_callback(GM_PASS, 0x801DAB78u, R(31));
}

/* ================================================================== the type of an entry */
/* the absolute path of r27 into buf (the steps of nandGenerateAbsPath, inlined; in the block
   (async) the end is addressed from the block, r28) */
static void nd_type_path(GM_CTX, gptr buf, int async, uint32_t ra_len, uint32_t ra_empty, uint32_t ra_conv,
                         uint32_t ra_cpy, uint32_t ra_len2) {
    R(3) = R(27); CALL(ra_len, F_STRLEN);
    if (CMPS(R(3), 0) == 0) { R(3) = buf; R(4) = STR_EMPTY; CALL(ra_empty, F_STRCPY); return; }
    if (nd_relative(GM_PASS, R(27))) {
        R(4) = NAND_CUR_DIR; R(5) = R(27); R(3) = buf;
        CALL(ra_conv, NAND_CONVERT_PATH);
        return;
    }
    R(4) = R(27); R(3) = buf; CALL(ra_cpy, F_STRCPY);
    R(3) = buf; CALL(ra_len2, F_STRLEN);
    if (CMPS(R(3), 0) == 0) return;
    if (async) { R(4) = R(3) + R(28); nd_cut_slash(GM_PASS, R(4) + (buf - R(28))); }
    else { R(0) = buf; R(4) = R(3) + R(0); nd_cut_slash(GM_PASS, R(4)); }
}
/* nandIsUnderPrivatePath of buf, inlined (r0 = 1 / 0, then compared) */
static int nd_type_private(GM_CTX, gptr buf, uint32_t ra) {
    R(4) = NAND_PRIVATE_DIR_S; R(3) = buf; R(5) = NAND_PRIVATE_S_LEN;
    CALL(ra, F_STRNCMP);
    R(0) = 0;
    if (CMPS(R(3), 0) == 0) {
        R(0) = (uint32_t)(int32_t)(int8_t)gm_u8(buf + NAND_PRIVATE_S_LEN); CR0(ctx, R(0));
        R(0) = R(0) != 0 ? 1 : 0;
    }
    return CMPS(R(0), 0) != 0;
}
/* 0x801DAB90 (by use) nandGetType(path, u8 *type, block, async, no private check): 1 a file,
   2 a directory (ISFS_ReadDir refuses a file) */
static void nd_nandGetType_body(GM_CTX, gptr f) {
    R(3) = R(27); CALL(0x801DABBCu, F_STRLEN);
    if (CMPS(R(3), 0) == 0) { R(3) = (uint32_t)ISFS_EINVAL; return; }
    if (CMPS(R(29), 0) != 0) {                              /* async: the path in the block */
        nd_type_path(GM_PASS, R(28) + 52, 1, 0x801DABDCu, 0x801DABF0u, 0x801DAC28u, 0x801DAC38u, 0x801DAC40u);
        if (CMPS(R(31), 0) == 0 && nd_type_private(GM_PASS, R(28) + 52, 0x801DAC84u)) { R(3) = (uint32_t)ISFS_EACCES; return; }
        R(6) = NAND_TYPE_CALLBACK; gm_set_u32(R(28) + CB_TYPE, R(30));
        R(7) = R(28); R(3) = R(28) + 52; R(5) = R(28) + 48; R(4) = 0;
        CALL(0x801DACD4u, ISFS_READ_DIR_ASYNC);
        return;
    }
    nd_zero(GM_PASS, f + 16, ND_PATH_WORDS, 0);
    R(3) = R(27);
    nd_type_path(GM_PASS, f + 16, 0, 0x801DAD24u, 0x801DAD38u, 0x801DAD70u, 0x801DAD80u, 0x801DAD88u);
    if (CMPS(R(31), 0) == 0 && nd_type_private(GM_PASS, f + 16, 0x801DADD0u)) { R(3) = (uint32_t)ISFS_EACCES; return; }
    R(0) = 0; gm_set_u32(f + 8, 0);
    R(3) = f + 16; R(5) = f + 8; R(4) = 0;
    CALL(0x801DAE18u, ISFS_READ_DIR);
    if (CMPS(R(3), 0) == 0 || CMPS(R(3), ISFS_EACCES) == 0) {
        R(0) = 2; gm_set_u8(R(30), 2); R(3) = 0;
    } else if (CMPS(R(3), ISFS_EINVAL) == 0) {
        R(0) = 1; gm_set_u8(R(30), 1); R(3) = 0;
    }
}
static void nd_nandGetType(GM_CTX) {
    I2_FN(0x801DAB90u);
    NV_R(27, R(3)); NV_R(30, R(4)); NV_R(28, R(5)); NV_R(29, R(6)); NV_R(31, R(7));
    nd_nandGetType_body(GM_PASS, gm_frame_sp);
    R(11) = gm_frame_sp + 112;
}
/* 0x801DAE70 NANDGetType(path, type *) */
static void nd_NANDGetType(GM_CTX) {
    I2_FN(0x801DAE70u);
    R(0) = gm_u32(NAND_LIB_STATE);
    if (CMPS(R(0), ND_STATE_READY) != 0) { R(3) = (uint32_t)NAND_RESULT_FATAL; return; }
    R(5) = 0; R(6) = 0; R(7) = 0;
    CALL(0x801DAEA0u, NAND_GET_TYPE);
    CALL(0x801DAEA4u, NAND_CONVERT_ERROR);
}
/* 0x801DAEC0 NANDPrivateGetTypeAsync(path, type *, callback, block) */
static void nd_NANDPrivateGetTypeAsync(GM_CTX) {
    I2_FN(0x801DAEC0u);
    R(0) = gm_u32(NAND_LIB_STATE);
    if (CMPS(R(0), ND_STATE_READY) != 0) { R(3) = (uint32_t)NAND_RESULT_FATAL; return; }
    gm_set_u32(R(6) + CB_CALLBACK, R(5));
    R(5) = R(6); R(6) = 1; R(7) = 1;
    CALL(0x801DAEF4u, NAND_GET_TYPE);
    CALL(0x801DAEF8u, NAND_CONVERT_ERROR);
}
/* 0x801DAF10 (by use) nandGetTypeCallback(result, block) */
static void nd_nandGetTypeCallback(GM_CTX) {
    I2_FN(0x801DAF10u);
    NV_R(31, R(4));
    if (CMPS(R(3), 0) == 0 || CMPS(R(3), ISFS_EACCES) == 0) {
        R(4) = gm_u32(R(4) + CB_TYPE); R(0) = 2; R(3) = 0; gm_set_u8(R(4), 2);
    } else if (CMPS(R(3), ISFS_EINVAL) == 0) {
        R(4) = gm_u32(R(4) + CB_TYPE); R(0) = 1; R(3) = 0; gm_set_u8(R(4), 1);
    }
    CALL(0x801DAF64u, NAND_CONVERT_ERROR);
    nd_user_callback(GM_PASS, 0x801DAF74u, R(31));
}
/* 0x801DAFA0 NANDInitBanner(banner, flags, title, subtitle): titles as UTF-16, " " for an empty one */
static void nd_banner_text(GM_CTX, gptr dst, uint32_t ra_cmp, uint32_t ra_space, uint32_t ra_copy, uint32_t text) {
    R(3) = text; R(4) = WSTR_EMPTY;
    CALL(ra_cmp, F_WCSCMP);
    if (CMPS(R(3), 0) == 0) { R(3) = dst; R(4) = WSTR_SPACE; R(5) = BANNER_TEXT_LEN; CALL(ra_space, F_WCSNCPY); }
    else { R(4) = text; R(3) = dst; R(5) = BANNER_TEXT_LEN; CALL(ra_copy, F_WCSNCPY); }
}
static void nd_NANDInitBanner(GM_CTX) {
    I2_FN(0x801DAFA0u);
    R(7) = 0x10000u;
    NV_R(31, R(6)); NV_R(30, R(5));
    R(5) = R(7) - 3936;                                     /* (BANNER_SIZE) */
    NV_R(29, R(4)); R(4) = 0; NV_R(28, R(3));
    CALL(0x801DAFDCu, F_MEMSET);
    R(3) = 0x57490000u;
    gm_set_u32(R(28) + BANNER_FLAGS, R(29));
    R(0) = BANNER_MAGIC; R(4) = WSTR_EMPTY;
    gm_set_u32(R(28), R(0));
    nd_banner_text(GM_PASS, R(28) + BANNER_TITLE, 0x801DAFF8u, 0x801DB010u, 0x801DB024u, R(30));
    nd_banner_text(GM_PASS, R(28) + BANNER_SUBTITLE, 0x801DB030u, 0x801DB048u, 0x801DB05Cu, R(31));
}

/* ================================================================== entry points */
#define NONE 0, 0
static void nd_selftest(GM_CTX);
GM_HLE_INT (fn_801D84E0, NONE)                         { nd_NANDCreate(GM_PASS); }
GM_HLE_INT (NANDWrite, NONE)                           { nd_NANDRead(GM_PASS); }            /* (NANDRead) */
GM_HLE_INT (NANDWriteAsync, NONE)                      { nd_NANDReadAsync(GM_PASS); }       /* (NANDReadAsync) */
GM_HLE_INT (fn_801D8AE0, NONE)                         { nd_NANDWrite(GM_PASS); }
GM_HLE_INT (fn_801D8B50, NONE)                         { nd_NANDWriteAsync(GM_PASS); }
GM_HLE_INT (fn_801D8E20, NONE)                         { nd_nandMove(GM_PASS); }
GM_HLE_INT (fn_801D8FD0, NONE)                         { nd_NANDMove(GM_PASS); }
GM_HLE_INT (fn_801D9040, NONE)                         { nd_NANDGetLength(GM_PASS); }
GM_HLE_VOID(nandComposePerm, GM_ARG(0), 1)             { nd_nandComposePerm(GM_PASS); }
GM_HLE_VOID(fn_801D9130, GM_ARG(1), 4, GM_ARG(2), 4, GM_ARG(3), 4) { nd_nandSplitPerm(GM_PASS); }
GM_HLE_INT (fn_801D91C0, NONE)                         { nd_nandGetStatus(GM_PASS); }
GM_HLE_VOID(fn_801D9320, NONE)                         { nd_nandGetStatusCallback(GM_PASS); }
GM_HLE_INT (NANDPrivateGetStatusAsync, NONE)           { nd_NANDPrivateGetStatusAsync(GM_PASS); }
GM_HLE_INT (nandOpen, NONE)                            { nd_nandOpen(GM_PASS); }
GM_HLE_INT (fn_801D95B0, NONE)                         { nd_NANDOpen(GM_PASS); }
GM_HLE_INT (fn_801D96D0, NONE)                         { nd_NANDOpenAsync(GM_PASS); }
GM_HLE_INT (NANDPrivateOpenAsync, NONE)                { nd_NANDPrivateOpenAsync(GM_PASS); }
GM_HLE_VOID(nandOpenCallback, NONE)                    { nd_nandOpenCallback(GM_PASS); }
GM_HLE_INT (fn_801D9850, NONE)                         { nd_NANDClose(GM_PASS); }
GM_HLE_INT (fn_801D98C0, NONE)                         { nd_NANDCloseAsync(GM_PASS); }
GM_HLE_INT (fn_801D9950, NONE)                         { nd_NANDSafeOpen(GM_PASS); }
GM_HLE_INT (fn_801D9960, NONE)                         { nd_nandSafeOpen(GM_PASS); }
GM_HLE_INT (fn_801D9D10, NONE)                         { nd_NANDSafeClose(GM_PASS); }
GM_HLE_INT (fn_801D9D20, NONE)                         { nd_nandSafeClose(GM_PASS); }
GM_HLE_VOID(fn_801D9F00, NONE)                         { nd_nandCloseCallback(GM_PASS); }
GM_HLE_VOID(nandGetHeadToken, GM_ARG(0), 64, GM_ARG(1), 64) { nd_nandGetHeadToken(GM_PASS); }
GM_HLE_VOID(nandGetRelativeName, GM_ARG(0), 64)        { nd_nandGetRelativeName(GM_PASS); }
GM_HLE_VOID(nandConvertPath, GM_ARG(0), 64)            { nd_nandConvertPath(GM_PASS); }
GM_HLE_INT (nandIsPrivatePath, NONE)                   { nd_nandIsPrivatePath(GM_PASS); }
GM_HLE_INT (nandIsInitialized, NONE)                   { nd_nandIsInitialized(GM_PASS); }
GM_HLE_INT (nandConvertErrorCode, NONE)                { nd_nandConvertErrorCode(GM_PASS); }
GM_HLE_VOID(nandGenerateAbsPath, GM_ARG(0), 64)        { nd_nandGenerateAbsPath(GM_PASS); }
GM_HLE_INT (NANDInit, NONE)                            { nd_selftest(GM_PASS); nd_NANDInit(GM_PASS); }
GM_HLE_INT (fn_801DAAF0, GM_ARG(0), 64)                { nd_NANDGetHomeDir(GM_PASS); }
GM_HLE_VOID(fn_801DAB50, NONE)                         { nd_nandCallback(GM_PASS); }
GM_HLE_INT (fn_801DAB90, NONE)                         { nd_nandGetType(GM_PASS); }
GM_HLE_INT (fn_801DAE70, NONE)                         { nd_NANDGetType(GM_PASS); }
GM_HLE_INT (fn_801DAEC0, NONE)                         { nd_NANDPrivateGetTypeAsync(GM_PASS); }
GM_HLE_VOID(fn_801DAF10, NONE)                         { nd_nandGetTypeCallback(GM_PASS); }
GM_HLE_VOID(fn_801DAFA0, GM_ARG(0), BANNER_SIZE)       { nd_NANDInitBanner(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=sdknand)
   The path and permission helpers that only read and write their arguments, over paths built in a
   scratch block (saved and put back); run once, from NANDInit. */
#define ND_SCRATCH          0x80380000u
#define ND_SCRATCH_LEN      0x400
static void nd_put_str(uint8_t *base, gptr at, const char *s) {
    do gm_set_u8(at++, (uint8_t)*s); while (*s++);
}
static void nd_selftest(GM_CTX) {
    static int done;
    if (done || !gm_selftest_wanted("sdknand")) return;
    done = 1;
    static const char *const paths[] = { "/", "/title/00010000/534d4e50/data", "/shared2/sys/SYSCONF",
        "/tmp/sys", "/tmp/sys/abc", "/tmp", "/shared2", "rel/name", "/a/b/c/", "nofolder" };
    uint8_t save[ND_SCRATCH_LEN];
    memcpy(save, base + (ND_SCRATCH - 0x80000000u), sizeof save);
    for (int i = 0; i < 64; i++) {
        const uint32_t r = gm_rand();
        const uint32_t a[4] = { ND_SCRATCH, r & 3, (r >> 2) & 3, (r >> 4) & 3 };
        const gptr g[] = { ND_SCRATCH, 1 };
        gm_selftest_call("nandComposePerm", ctx, base, nandComposePerm_native, orig_nandComposePerm, g, 1, 0, 4, a);
        const uint32_t b[4] = { (r >> 8) & 0xFF, ND_SCRATCH, ND_SCRATCH + 4, ND_SCRATCH + 8 };
        const gptr h[] = { ND_SCRATCH, 12 };
        gm_selftest_call("nandSplitPerm", ctx, base, fn_801D9130_native, orig_fn_801D9130, h, 1, 0, 4, b);
    }
    for (int i = 0; i < (int)(sizeof paths / sizeof *paths); i++) {
        nd_put_str(base, ND_SCRATCH + 0x100, paths[i]);
        const uint32_t a[1] = { ND_SCRATCH + 0x100 };
        gm_selftest_call("nandIsPrivatePath", ctx, base, nandIsPrivatePath_native, orig_nandIsPrivatePath, NULL, 0, GMV_RET, 1, a);
        const uint32_t b[2] = { ND_SCRATCH + 0x200, ND_SCRATCH + 0x100 };
        const gptr g[] = { ND_SCRATCH + 0x200, 64 };
        gm_selftest_call("nandGetRelativeName", ctx, base, nandGetRelativeName_native, orig_nandGetRelativeName, g, 1, 0, 2, b);
    }
    memcpy(base + (ND_SCRATCH - 0x80000000u), save, sizeof save);
    rt_log("gm", "self-test sdknand: 64 permission rounds, 10 paths (a difference shows as DIFFERENT)");
}
