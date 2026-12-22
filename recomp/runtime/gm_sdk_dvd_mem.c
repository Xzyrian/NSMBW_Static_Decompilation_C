/* gm_sdk_dvd_mem.c - the RVL SDK's DVD, MEM, DSP and ES libraries, 0x801CA680-0x801D6850: the functions the
 * game runs that were still recompiled (track B, gm.h, docs/DECOMP.md; STOCK.md stage 7).
 *
 * What is here, by library:
 *  - DVD's file system (dvdfs): DVDConvertPathToEntrynum, DVDFastOpen, DVDClose, DVDReadAsyncPrio and its
 *    callback. The reads themselves are the port's (rt_dvd.c: DVDReadAbsAsyncPrio, DVDReadPrio, DVDCancel,
 *    track A3) and stay there.
 *  - DVD itself: DVDInit, the command block / drive status, DVDCancelAsync, the waiting queue's reset, auto
 *    fatal messaging, the device check and the disk BCA check made at boot (__DVDCheckDevice, the BCA read).
 *    The command queue's state machine (StampCommand .. fn_801CE2E0, the waiting queue, the error and cover
 *    callbacks) is never entered under the port: every read goes to rt_dvd.c before it.
 *  - DVD's low layer over /dev/di: DVDLowInit, the reads, error requests and key reports boot makes, the
 *    transaction callback, the immediate buffer.
 *  - MEM: the heap heads and the root list, the expanded heap (allocation from the head / tail, free,
 *    resize, the sizes, the visitor), the frame heap, the unit heap, the allocators and the lists. EGG's
 *    heaps and every game heap sit on these: the natives keep the PowerPC code's block layout to the byte.
 *  - DSP: DSPCheckInit, DSPAddTask, the task list and __DSP_boot_task. Their mail goes to the port's DSP model
 *    (rt_audio.c: DSPInit, the mailbox, track A5), which stays as it is.
 *  - ES: ESP_InitLib / ESP_CloseLib and the four ioctls boot makes (the ticket view, the data directory, the
 *    title id, the consumption).
 * The CX streaming decompression that follows (0x801D6850-0x801D6F20) is the next library's.
 *
 * Names: the symbol map's where it has them, else the SDK's by what a function does, marked "(by use)".
 * Data addresses are #defines named from the symbol map or by use, strings by their text.
 *
 * Converted from the recompiled bodies by a script, the branches restructured (if / else, for (;;) loops
 * with GM_LOOP() on every edge the PowerPC code branches back on, a skip flag where a jump leaves two
 * constructs at once); DVDCancelAsync (two jump tables) and the BCA check (its byte compare) written by hand.
 * The polls and the interrupt-disabled sections are where the PowerPC code has them. Register-exact
 * (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define GM_HA(a)    (((a) + 0x8000u) & 0xFFFF0000u)               /* lis: an address's high half (addi's low half signed) */
#define LSL2(v)     (i2_rotl((v), 2) & 0xFFFFFFFCu)                /* slwi 2 */

/* ---- addresses (config/symbols.txt names; the rest by use) */
#define OS_DISK_NUMBER                     0x80000006u /* the low-memory disk id's disk number (byte) */
#define OS_DISK_VERSION                    0x80000007u /* the low-memory disk id's game version (byte) */
#define OS_BUS_CLOCK                       0x800000F8u /* the bus clock (Hz) */
#define OS_APP_TYPE_LOW                    0x80003187u /* (by use) the low byte of the word at 0x80003184: 0x80 when started from a disc */
#define OS_CONSOLE_TYPE_BYTE               0x8000319Cu /* (by use) 0x81 picks the larger memory test address */
#define FN_CBFORREADASYNC                  0x801CAB00u /* cbForReadAsync (a function pointer) */
#define FN___DVDSHOWFATALMESSAGE           0x801D0800u /* __DVDShowFatalMessage (a function pointer) */
#define FN_LOWCALLBACK                     0x801D0970u /* lowCallback (a function pointer) */
#define FN_801D0C00                        0x801D0C00u /* fn_801D0C00 (a function pointer) */
#define FN_801D0C20                        0x801D0C20u /* fn_801D0C20 (a function pointer) */
#define FN_801D1060                        0x801D1060u /* fn_801D1060 (a function pointer) */
#define __DVDDEVICEERRORMESSAGE            0x802F6B18u /* __DVDDeviceErrorMessage */
#define __DVDDEVICEERRORMESSAGE_4          0x802F6B1Cu /* __DVDDEVICEERRORMESSAGE + 0x4 */
#define STR_DVDFS_PATH_PANIC               0x80341580u /* "DVDConvertEntrynumToPath(possibly DVDOpen or DVDChangeDir or DVDOpenDir): ..." */
#define STR_DVDREAD_OUT_OF_FILE            0x80341648u /* "DVDReadAsync(): specified area is out of the file  " */
#define BCA_EXPECTED                       0x80342498u /* (by use) what a retail disc's BCA reads (52 zero bytes compared) */
#define STR_CONTEXT_MANGLED                0x803424D0u /* "(doTransactionCallback) Error - context mangled!\n" */
#define D_80342530                         0x80342530u /* (data, by use) */
#define STR_IPCCLTINIT_ERROR               0x80342558u /* "IPCCltInit returned error: %d\n" */
#define STR_DDR_ALLOC_FAILED               0x80342578u /* "(ddrAllocAligned32) Not enough space to allocate %d bytes\n" */
#define STR_DICOMMAND_ALLOC_FAILED         0x803425B4u /* "Allocation of diCommand blocks failed\n" */
#define STR_PATHBUF_ALLOC_FAILED           0x803425DCu /* "Allocation of pathBuf failed\n" */
#define STR_DI_NOT_FOUND                   0x803425FCu /* "(DVDLowInit) Error: IOS_Open failed - pathname '/dev/di' does not exist\n" */
#define STR_DI_OPEN_NO_PERMISSION          0x80342648u /* "(DVDLowInit) Error: IOS_Open failed - calling thread lacks permission\n" */
#define STR_DI_OPEN_LIMIT                  0x80342690u /* "(DVDLowInit) Error: IOS_Open failed - connection limit has been reached\n" */
#define STR_DI_OPEN_FAILED                 0x803426DCu /* "(DVDLowInit) IOS_Open failed, errorcode = %d\n" */
#define STR_CONTEXT_IN_USE                 0x80342710u /* "(newContext) ERROR: freeDvdContext.inUse (#%d) is true\n" */
#define STR_CONTEXT_SPINNING               0x80342748u /* "(newContext) Now spinning in infinite loop\n" */
#define STR_CONTEXT_MAGIC                  0x80342778u /* "(newContext) Something overwrote the context magic - spinning \n" */
#define STR_UNENCRYPTED_READ_ERROR         0x80342B78u /* "@@@ (DVDLowUnencryptedRead) IOS_IoctlAsync returned error: %d\n" */
#define STR_REQUEST_ERROR_ERROR            0x80342C70u /* "@@@ (DVDLowRequestError) IOS_IoctlAsync returned error: %d\n" */
#define STR_REPORT_KEY_ERROR               0x80342F68u /* "@@@ (DVDLowReportKey) IOS_IoctlAsync returned error: %d\n" */
#define STR_READ_DISK_BCA_ERROR            0x80343018u /* "@@@ (DVDLowReadDiskBca) IOS_IoctlAsync returned error: %d\n" */
#define STR_DSP_BOOTING_TASK               0x80343458u /* "DSP is booting task: 0x%08X\n" */
#define STR_DSP_IRAM_MMEM                  0x80343478u /* "__DSP_boot_task()  : IRAM MMEM ADDR: 0x%08X\n" */
#define STR_DSP_IRAM_DSP                   0x803434A8u /* "__DSP_boot_task()  : IRAM DSP ADDR : 0x%08X\n" */
#define STR_DSP_IRAM_LENGTH                0x803434D8u /* "__DSP_boot_task()  : IRAM LENGTH   : 0x%08X\n" */
#define STR_DSP_DRAM_MMEM                  0x80343508u /* "__DSP_boot_task()  : DRAM MMEM ADDR: 0x%08X\n" */
#define STR_DSP_START_VECTOR               0x80343538u /* "__DSP_boot_task()  : Start Vector  : 0x%08X\n" */
#define MSL_CURRENT_LOCALE                 0x80350E30u /* (by use) MSL's current locale: + 0x38 its ctype part, whose + 16 is the lower-case table */
#define MSL_CURRENT_LOCALE_CTYPE           0x80350E68u /* MSL_CURRENT_LOCALE + 0x38 */
#define __DVDTICKETVIEWBUFFER              0x80390C00u /* __DVDTicketViewBuffer */
#define __DVDTMDBUFFER                     0x80390D00u /* __DVDTmdBuffer */
#define DUMMYCOMMANDBLOCK                  0x80395720u /* DummyCommandBlock */
#define DVD_INTERNAL_BLOCK                 0x80395850u /* (by use) a command block of the library's own (its status is reported as busy) */
#define WAITINGQUEUE                       0x803958B0u /* WaitingQueue */
#define WAITINGQUEUE_4                     0x803958B4u /* WAITINGQUEUE + 0x4 */
#define WAITINGQUEUE_8                     0x803958B8u /* WAITINGQUEUE + 0x8 */
#define WAITINGQUEUE_10                    0x803958C0u /* WAITINGQUEUE + 0x10 */
#define WAITINGQUEUE_18                    0x803958C8u /* WAITINGQUEUE + 0x18 */
#define __ERRORINFO                        0x80395A40u /* __ErrorInfo */
#define CHECKBUFFER                        0x80395B40u /* CheckBuffer */
#define BCA_BUFFER                         0x80395B60u /* (by use) the disk BCA read into it (64 bytes) */
#define BCA_ALARM                          0x80395BA0u /* (by use) the alarm set when the BCA does not match */
#define DI_CONTEXTS                        0x80395BE0u /* (by use) the four /dev/di contexts, 32 bytes each: + 0 the callback, + 4 (1 once used), + 8 in use (byte), + 12 the magic 0xFEEBDAED, + 16 its number */
#define DI_CONTEXTS_4                      0x80395BE4u /* DI_CONTEXTS + 0x4 */
#define DI_CONTEXTS_8                      0x80395BE8u /* DI_CONTEXTS + 0x8 */
#define DI_CONTEXTS_C                      0x80395BECu /* DI_CONTEXTS + 0xC */
#define DI_CONTEXTS_10                     0x80395BF0u /* DI_CONTEXTS + 0x10 */
#define DI_CONTEXTS_20                     0x80395C00u /* DI_CONTEXTS + 0x20 (the second) */
#define DI_CONTEXTS_24                     0x80395C04u /* DI_CONTEXTS + 0x24 */
#define DI_CONTEXTS_28                     0x80395C08u /* DI_CONTEXTS + 0x28 */
#define DI_CONTEXTS_2C                     0x80395C0Cu /* DI_CONTEXTS + 0x2C */
#define DI_CONTEXTS_30                     0x80395C10u /* DI_CONTEXTS + 0x30 */
#define DI_CONTEXTS_40                     0x80395C20u /* DI_CONTEXTS + 0x40 (the third) */
#define DI_CONTEXTS_44                     0x80395C24u /* DI_CONTEXTS + 0x44 */
#define DI_CONTEXTS_48                     0x80395C28u /* DI_CONTEXTS + 0x48 */
#define DI_CONTEXTS_4C                     0x80395C2Cu /* DI_CONTEXTS + 0x4C */
#define DI_CONTEXTS_50                     0x80395C30u /* DI_CONTEXTS + 0x50 */
#define DI_CONTEXTS_60                     0x80395C40u /* DI_CONTEXTS + 0x60 (the fourth) */
#define DI_CONTEXTS_64                     0x80395C44u /* DI_CONTEXTS + 0x64 */
#define DI_CONTEXTS_68                     0x80395C48u /* DI_CONTEXTS + 0x68 */
#define DI_CONTEXTS_6C                     0x80395C4Cu /* DI_CONTEXTS + 0x6C */
#define DI_CONTEXTS_70                     0x80395C50u /* DI_CONTEXTS + 0x70 */
#define DI_IMM_BUFFER                      0x80395C60u /* (by use) the immediate buffer /dev/di answers into */
#define MEM_ROOT_LIST                      0x80395DA0u /* (by use) the root heaps' list */
#define MEM_ROOT_MUTEX                     0x80395DB0u /* (by use) its mutex */
#define __DVDLONGFILENAMEFLAG              0x80429608u /* __DVDLongFileNameFlag */
#define STR_DVDFS_C                        0x80429610u /* "dvdfs.c" */
#define __DVDVERSION                       0x80429618u /* __DVDVersion */
#define LOWDONE                            0x80429638u /* lowDone */
#define BCA_DONE                           0x80429640u /* (by use) 0 while the BCA read runs */
#define BCA_NAND_DONE                      0x80429644u /* (by use) 0 while the BCA error's NAND record is written */
#define DI_FD                              0x80429648u /* (by use) the /dev/di descriptor (-1: not open) */
#define STR_DEV_DI                         0x80429650u /* "/dev/di" */
#define __ESFD                             0x80429660u /* __esFd */
#define STR_DEV_ES                         0x80429668u /* "/dev/es" */
#define __OSINIPL                          0x8042A638u /* __OSInIPL */
#define DVD_CURRENT_DIR                    0x8042A8F0u /* (by use) the current directory's entry */
#define __DVDTHREADQUEUE                   0x8042A8F8u /* __DVDThreadQueue */
#define MAXENTRYNUM                        0x8042A900u /* MaxEntryNum */
#define FSTSTRINGSTART                     0x8042A904u /* FstStringStart */
#define FSTSTART                           0x8042A908u /* FstStart */
#define PAUSINGFLAG                        0x8042A928u /* PausingFlag */
#define FATALERRORFLAG                     0x8042A92Cu /* FatalErrorFlag */
#define FIRSTTIMEINBOOTROM                 0x8042A93Cu /* FirstTimeInBootrom */
#define __DVDLAYOUTFORMAT                  0x8042A958u /* __DVDLayoutFormat */
#define DVDINITIALIZED                     0x8042A95Cu /* DVDInitialized */
#define __DVDNUMTMDBYTES                   0x8042A980u /* __DVDNumTmdBytes */
#define MOTORSTATE                         0x8042A990u /* MotorState */
#define BOOTINFO                           0x8042A9A8u /* bootInfo */
#define IDSHOULDBE                         0x8042A9ACu /* IDShouldBe */
#define EXECUTING                          0x8042A9B0u /* executing */
#define FATALFUNC                          0x8042A9C8u /* FatalFunc */
#define LOWINTTYPE                         0x8042A9D0u /* lowIntType */
#define BCA_RESULT                         0x8042A9D8u /* (by use) the BCA read's result */
#define BCA_RETRIES                        0x8042A9DCu /* (by use) cleared before the BCA is read */
#define DI_BUSY                            0x8042A9E8u /* (by use) a command is out (byte) */
#define DI_IN_CALLBACK                     0x8042A9E9u /* (by use) a context's callback is running (byte) */
#define DI_NEXT_COMMAND                    0x8042A9ECu /* (by use) the next command block (0-3) */
#define DI_NEXT_CONTEXT                    0x8042A9F0u /* (by use) the next context (0-3) */
#define DI_CONTEXTS_READY                  0x8042A9F4u /* (by use) the contexts initialised (byte) */
#define DI_INITIALIZED                     0x8042A9F5u /* (by use) DVDLowInit ran (byte) */
#define DI_LAST_READ_LENGTH                0x8042A9FCu /* (by use) the last read's length (0 after its callback) */
#define DI_PATH_BUFFER                     0x8042AA00u /* (by use) the path buffer (32 bytes, the IPC heap) */
#define DI_COMMANDS                        0x8042AA04u /* (by use) the command blocks (4 x 32 bytes, the IPC heap) */
#define DI_RESET_PENDING                   0x8042AA08u /* (by use) a reset happened: the next callback's result gets bit 3 (byte) */
#define MEM_ROOT_LIST_READY                0x8042AA10u /* (by use) the root list and its mutex initialised */
#define DSP_INITIALIZED                    0x8042AA18u /* (by use) DSPInit ran */
#define DSP_LAST_TASK                      0x8042AA2Cu /* (by use) the task list's last task */
#define DSP_FIRST_TASK                     0x8042AA30u /* (by use) the task list's first task */
#define DSP_CURR_TASK                      0x8042AA34u /* (by use) the task running */
#define FATAL_FG_COLOR                     0x8042E2C0u /* (by use) the fatal message's text colour (0xFFFFFF00: white) */
#define MEM_ALLOCATOR_FUNCS_EXP            0x8042E2C8u /* sAllocatorFunc__ExpHeap (by use): the expanded heap's {alloc, free} */
#define SALLOCATORFUNC__FRMHEAP            0x8042E2D0u /* sAllocatorFunc__FrmHeap */
#define DSP_MAIL_IRAM_MMEM                 0x80F3A001u /* the boot mail: the IRAM's main-memory address follows (a value, not an address) */
#define DSP_MAIL_IRAM_LENGTH               0x80F3A002u /* the boot mail: the IRAM's length follows */
#define DSP_MAIL_DRAM_LENGTH               0x80F3B002u /* the boot mail: the DRAM's length follows */
#define DSP_MAIL_IRAM_DSP                  0x80F3C002u /* the boot mail: the IRAM's DSP address follows */
#define DSP_MAIL_START                     0x80F3D001u /* the boot mail: the start vector follows */
/* ---- more DVD addresses (by use, for DVDCancelAsync and the BCA check) */
#define FN_801D0C10                        0x801D0C10u /* the BCA read's callback (a function pointer) */
#define DVD_CANCELING                      0x8042A930u /* (by use) a cancel is in progress */
#define DVD_CANCEL_CALLBACK                0x8042A9A0u /* (by use) its callback */
#define DVD_CANCEL_BREAK                   0x8042A940u /* (by use) the executing read is to be broken off */
#define DVD_CANCEL_RESUME                  0x8042A934u /* (by use) where a canceled cover / disk wait resumes */
#define DVD_WAIT_COVER_A                   0x8042A948u /* (by use) waiting for the cover / disk */
#define DVD_WAIT_COVER_B                   0x8042A944u /* (by use) the same, with the cover alarm set */
#define DVD_COVER_ALARM                    0x80395780u /* (by use) the alarm canceled with it */
/* ---- a DVD command block (DVDCommandBlock) */
#define CB_COMMAND                         8
#define CB_STATE                           12
#define CB_CALLBACK                        40


/* 0x801CA680: DVDConvertPathToEntrynum(path): the file system table's entry of a path, relative to the
   current directory (".", "..", "/"; the names compared case-blind, 8.3 checked when long names are off); -1
   when there is none */
static void dvd_convert_path_to_entrynum(GM_CTX) {
    I2_FN(0x801CA680u);
    NV_R(26, R(3));
    NV_R(29, gm_u32(DVD_CURRENT_DIR));
    NV_R(28, R(26));
    NV_R(31, MSL_CURRENT_LOCALE);
    NV_R(30, GM_HA(STR_DVDFS_PATH_PANIC));
    for (;;) {
        R(0) = gm_u8(R(26) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(29);
            R(11) = R(1) + 48;
            return;
        }
        if (CMPS(R(0), 47) != 0) {
            if (CMPS(R(0), 46) == 0) {
                R(0) = gm_u8(R(26) + 1);
                R(0) = (uint32_t)(int8_t)R(0);
                if (CMPS(R(0), 46) != 0) {
                    if (CMPS(R(0), 47) == 0) {
                        NV_R(26, R(26) + 2);
                        GM_LOOP();
                        continue;
                    }
                    if (CMPS(R(0), 0) == 0) {
                        R(3) = R(29);
                        R(11) = R(1) + 48;
                        return;
                    }
                } else {
                    R(0) = gm_u8(R(26) + 2);
                    R(0) = (uint32_t)(int8_t)R(0);
                    if (CMPS(R(0), 47) == 0) {
                        R(0) = (int32_t)R(29) * 12;
                        R(3) = gm_u32(FSTSTART);
                        NV_R(26, R(26) + 3);
                        R(3) = R(3) + R(0);
                        NV_R(29, gm_u32(R(3) + 4));
                        GM_LOOP();
                        continue;
                    }
                    if (CMPS(R(0), 0) == 0) break;
                }
            }
            R(0) = gm_u32(__DVDLONGFILENAMEFLAG);
            if (CMPS(R(0), 0) != 0) {
                NV_R(23, R(26));
                for (;;) {
                    R(0) = gm_u8(R(23) + 0);
                    R(0) = (uint32_t)(int8_t)R(0);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) break;
                    if (CMPS(R(0), 47) == 0) break;
                    GM_LOOP();
                    NV_R(23, R(23) + 1);
                }
            } else {
                NV_R(23, R(26));
                R(5) = 0;
                R(4) = 0;
                for (;;) {
                    R(3) = gm_u8(R(23) + 0);
                    R(0) = (uint32_t)(int8_t)R(3);
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) break;
                    if (CMPS(R(0), 47) == 0) break;
                    GM_LOOP();
                    R(0) = (uint32_t)(int8_t)R(3);
                    if (CMPS(R(0), 46) != 0) {
                        if (CMPS(R(0), 32) == 0) R(4) = 1;
                    } else {
                        R(0) = R(23) - R(26);
                        if (CMPS(R(0), 8) > 0) {
                            R(4) = 1;
                            break;
                        }
                        if (CMPS(R(5), 1) == 0) {
                            R(4) = 1;
                            break;
                        }
                        NV_R(27, R(23) + 1);
                        R(5) = 1;
                    }
                    NV_R(23, R(23) + 1);
                }
                if (CMPS(R(5), 1) == 0) {
                    R(0) = R(23) - R(27);
                    if (CMPS(R(0), 3) > 0) R(4) = 1;
                }
                if (CMPS(R(4), 0) != 0) {
                    R(6) = R(28);
                    R(5) = STR_DVDFS_PATH_PANIC;
                    R(3) = STR_DVDFS_C;
                    R(4) = 443;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x801CA800u, hle_OSPanic);
                }
            }
            R(0) = gm_u8(R(23) + 0);
            R(3) = (int32_t)R(29) * 12;
            R(7) = gm_u32(FSTSTART);
            R(8) = R(23) - R(26);
            R(5) = (uint32_t)(int8_t)R(0);
            R(0) = gm_u32(FSTSTRINGSTART);
            R(4) = (uint32_t)-(int32_t)R(5);
            R(5) = R(4) |R(5);
            R(3) = R(7) + R(3);
            R(4) = gm_u32(R(3) + 8);
            NV_R(25, rotl32(R(5), 1) & 0x1u);
            R(10) = gm_u32(MSL_CURRENT_LOCALE_CTYPE);
            R(3) = R(29) + 1;
            for (;;) {
                if (CMPU(R(3), R(4)) >= 0) {
                    R(3) = 0 - 1;
                    R(11) = R(1) + 48;
                    return;
                }
                GM_LOOP();
                R(5) = (int32_t)R(3) * 12;
                { uint32_t ea_ = R(5) + R(7); R(9) = ld32(base, ea_); R(5) = ea_; }
                R(6) = R(9) & 0xFF000000u;
                CR0(ctx, R(6));
                int go1 = 0;
                if (!CR_BIT(ctx, 2)) {
                    go1 = 1;
                } else {
                    if (CMPS(R(25), 1) != 0) go1 = 1;
                }
                if (go1) {
                    R(9) = R(9) & 0xFFFFFFu;
                    R(11) = R(26);
                    R(12) = R(0) + R(9);
                    for (;;) {
                        R(9) = gm_u8(R(12) + 0);
                        R(9) = (uint32_t)(int8_t)R(9);
                        CR0(ctx, R(9));
                        if (CR_BIT(ctx, 2)) {
                            R(9) = gm_u8(R(11) + 0);
                            R(9) = (uint32_t)(int8_t)R(9);
                            if (CMPS(R(9), 47) == 0) {
                                R(9) = 1;
                            } else {
                                if (CMPS(R(9), 0) != 0) {
                                    R(9) = 0;
                                } else {
                                    R(9) = 1;
                                }
                            }
                            break;
                        }
                        GM_LOOP();
                        R(9) = gm_u8(R(12) + 0);
                        NV_R(29, 1);
                        R(12) = R(12) + 1;
                        NV_R(24, (uint32_t)(int8_t)R(9));
                        if (CMPU(R(24), 0xFFu) <= 0) NV_R(29, 0);
                        if (CMPS(R(29), 0) == 0) {
                            R(9) = gm_u32(R(10) + 16);
                            NV_R(24, gm_u8(R(9) + R(24)));
                        }
                        R(9) = gm_u8(R(11) + 0);
                        NV_R(23, 1);
                        R(11) = R(11) + 1;
                        NV_R(29, (uint32_t)(int8_t)R(9));
                        if (CMPU(R(29), 0xFFu) <= 0) NV_R(23, 0);
                        if (CMPS(R(23), 0) == 0) {
                            R(9) = gm_u32(R(10) + 16);
                            NV_R(29, gm_u8(R(9) + R(29)));
                        }
                        if (CMPS(R(29), (int32_t)R(24)) != 0) {
                            R(9) = 0;
                            break;
                        }
                    }
                    if (CMPS(R(9), 1) == 0) break;
                }
                if (CMPS(R(6), 0) == 0) {
                    R(3) = R(3) + 1;
                } else {
                    R(3) = gm_u32(R(5) + 8);
                }
            }
            if (CMPS(R(25), 0) == 0) {
                R(11) = R(1) + 48;
                return;
            }
            R(4) = R(8) + R(26);
            NV_R(29, R(3));
            NV_R(26, R(4) + 1);
            GM_LOOP();
        } else {
            NV_R(29, 0);
            NV_R(26, R(26) + 1);
            GM_LOOP();
        }
    }
    R(0) = (int32_t)R(29) * 12;
    R(3) = gm_u32(FSTSTART);
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 4);
    R(11) = R(1) + 48;
}

/* 0x801CA990: DVDFastOpen(entry, fileInfo): the file info's start (in words) and length from the entry; 0 for
   a bad entry or a directory, else 1 */
static void dvd_fast_open(GM_CTX) {
    if (CMPS(R(3), 0) >= 0) {
        R(0) = gm_u32(MAXENTRYNUM);
        if (CMPU(R(3), R(0)) < 0) {
            R(7) = (int32_t)R(3) * 12;
            R(3) = gm_u32(FSTSTART);
            R(0) = gm_u32(R(3) + R(7));
            R(0) = R(0) & 0xFF000000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(3) + R(7);
                R(5) = gm_u32(__DVDLAYOUTFORMAT);
                R(6) = gm_u32(R(3) + 4);
                R(0) = 0;
                R(3) = 1;
                { uint32_t s_ = R(5) & 63; R(5) = s_ > 31 ? 0 : R(6) >> s_; }
                gm_set_u32(R(4) + 48, R(5));
                R(5) = gm_u32(FSTSTART);
                R(5) = R(5) + R(7);
                R(5) = gm_u32(R(5) + 8);
                gm_set_u32(R(4) + 52, R(5));
                gm_set_u32(R(4) + 56, R(0));
                gm_set_u32(R(4) + 12, R(0));
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x801CAA00: DVDClose(fileInfo): DVDCancel on its command block, then 1 */
static void dvd_close(GM_CTX) {
    I2_FN(0x801CAA00u);
    BL(0x801CAA10u, hle_DVDCancel);
    R(3) = 1;
}

/* 0x801CAA30: DVDReadAsyncPrio(fileInfo, addr, length, offset, callback, prio): panics outside the file, then
   DVDReadAbsAsyncPrio (the port's read) with cbForReadAsync; 1 */
static void dvd_read_async_prio(GM_CTX) {
    I2_FN(0x801CAA30u);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, R(8));
    int go1 = 0;
    if (CR_BIT(ctx, 0)) {
        go1 = 1;
    } else {
        R(0) = gm_u32(R(3) + 52);
        if (CMPU(R(6), R(0)) > 0) go1 = 1;
    }
    if (go1) {
        R(3) = STR_DVDFS_C;
        R(5) = STR_DVDREAD_OUT_OF_FILE;
        R(4) = 823;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801CAA88u, hle_OSPanic);
    }
    R(4) = R(29) + R(28);
    CR0(ctx, R(4));
    int go2 = 0;
    if (CR_BIT(ctx, 0)) {
        go2 = 1;
    } else {
        R(3) = gm_u32(R(26) + 52);
        R(0) = R(3) + 32;
        if (CMPU(R(4), R(0)) >= 0) go2 = 1;
    }
    if (go2) {
        R(3) = STR_DVDFS_C;
        R(5) = STR_DVDREAD_OUT_OF_FILE;
        R(4) = 829;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801CAAB8u, hle_OSPanic);
    }
    R(6) = gm_u32(R(26) + 48);
    { int32_t v_ = (int32_t)R(29); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (uint32_t)(v_ >> 2); }
    gm_set_u32(R(26) + 56, R(30));
    R(3) = R(26);
    R(4) = R(27);
    R(5) = R(28);
    R(8) = R(31);
    R(6) = R(6) + R(0);
    R(7) = FN_CBFORREADASYNC;
    BL(0x801CAAE4u, hle_fn_801CECC0);
    R(11) = R(1) + 32;
    R(3) = 1;
}

/* 0x801CAB00: cbForReadAsync(result, block): the file info's own callback (+0x38), a tail call */
static void dvd_cb_for_read_async(GM_CTX) {
    R(12) = gm_u32(R(4) + 56);
    if (CMPS(R(12), 0) != 0) {
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x801CAD30: DVDInit: once - the version, DVDLowInit, the ticket view and the TMD through ES, the file
   system, the waiting queue, the thread queue, the status interrupts, the disk id from low memory, auto fatal
   messaging */
static void dvd_init(GM_CTX) {
    I2_FN(0x801CAD30u);
    R(0) = gm_u32(DVDINITIALIZED);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(__DVDVERSION);
        BL(0x801CAD58u, OSRegisterVersion_801AB1C0);
        R(0) = 1;
        gm_set_u32(DVDINITIALIZED, R(0));
        BL(0x801CAD64u, hle_DVDLowInit);
        R(0) = gm_u32(__OSINIPL);
        if (CMPS(R(0), 0) == 0) {
            R(3) = GM_HA(OS_APP_TYPE_LOW);
            R(0) = gm_u8(OS_APP_TYPE_LOW);
            if (CMPU(R(0), 0x80u) == 0) {
                BL(0x801CAD84u, hle_ESP_InitLib);
                if (CMPS(R(3), 0) == 0) {
                    R(4) = 0x80390000u;
                    R(3) = 0;
                    R(4) = __DVDTICKETVIEWBUFFER;
                    BL(0x801CAD9Cu, hle_ESP_DiGetTicketView);
                }
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 0;
                    R(4) = __DVDNUMTMDBYTES;
                    BL(0x801CADB0u, ESP_DiGetTmd_801D6550);
                }
                if (CMPS(R(3), 0) == 0) {
                    R(3) = 0x80390000u;
                    R(4) = __DVDNUMTMDBYTES;
                    R(3) = __DVDTMDBUFFER;
                    BL(0x801CADC8u, ESP_DiGetTmd_801D6550);
                }
                BL(0x801CADCCu, hle_ESP_CloseLib);
            }
        }
        BL(0x801CADD0u, __DVDFSInit_801CA650);
        BL(0x801CADD4u, hle___DVDClearWaitingQueue);
        R(0) = GM_HA(OS_APP_TYPE_LOW);
        R(3) = 0;
        gm_set_u32(MOTORSTATE, R(3));
        R(3) = __DVDTHREADQUEUE;
        gm_set_u32(BOOTINFO, R(0));
        gm_set_u32(IDSHOULDBE, R(0));
        BL(0x801CADF0u, hle_OSInitThreadQueue);
        BL(0x801CADF4u, hle_DVDLowUnmaskStatusInterrupts);
        BL(0x801CADF8u, hle_DVDLowMaskCoverInterrupt);
        R(3) = gm_u32(BOOTINFO);
        R(3) = gm_u32(R(3) + 32);
        R(0) = R(3) + 0x1AE00000u;
        if (CMPU(R(0), 0x7C22u) != 0) {
            R(0) = R(3) + 0xF2EB0000u;
            if (CMPU(R(0), 0xEA5Eu) != 0) {
                R(0) = 1;
                gm_set_u32(FIRSTTIMEINBOOTROM, R(0));
            }
        }
        NV_R(31, 0x80390000u);
        R(4) = 0;
        R(3) = __ERRORINFO;
        R(5) = 128;
        BL(0x801CAE34u, memset_800046B4);
        NV_R(30, GM_HA(OS_APP_TYPE_LOW));
        R(3) = __ERRORINFO;
        R(4) = R(30);
        R(5) = 4;
        BL(0x801CAE48u, hle_memcpy);
        R(5) = __ERRORINFO;
        R(0) = gm_u8(OS_DISK_NUMBER);
        gm_set_u8(R(5) + 4, R(0));
        R(0) = 0;
        R(3) = 1;
        R(4) = gm_u8(OS_DISK_VERSION);
        gm_set_u8(R(5) + 5, R(4));
        gm_set_u32(__DVDLAYOUTFORMAT, R(0));
        BL(0x801CAE6Cu, hle_DVDSetAutoFatalMessaging);
    }
}

/* 0x801CEE90: DVDGetCommandBlockStatus(block): its state, with the states the drive's own blocks hide (the
   internal block, cover / retry) folded in; interrupts off around it */
static void dvd_get_command_block_status(GM_CTX) {
    I2_FN(0x801CEE90u);
    NV_R(29, R(3));
    BL(0x801CEEB0u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(29) + 12);
    NV_R(30, R(3));
    if (CMPS(R(0), 3) != 0) {
        R(0) = gm_u32(R(29) + 12);
        if (CMPS(R(0), 5) != 0) {
            R(0) = gm_u32(EXECUTING);
            NV_R(31, DVD_INTERNAL_BLOCK);
            if (CMPU(R(0), R(31)) != 0) {
                NV_R(31, gm_u32(R(29) + 12));
            } else {
                BL(0x801CEEF4u, fn_801CFC20);
                if (CMPS(R(3), 0) == 0) {
                    if (CMPU(R(29), R(31)) != 0) {
                        NV_R(31, gm_u32(R(29) + 12));
                    } else {
                        NV_R(31, 0);
                    }
                } else {
                    if (CMPU(R(29), R(3)) != 0) {
                        NV_R(31, gm_u32(R(29) + 12));
                    } else {
                        NV_R(31, 1);
                    }
                }
            }
        } else {
            NV_R(31, 4);
        }
    } else {
        NV_R(31, 1);
    }
    R(3) = R(30);
    BL(0x801CEF38u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801CEF60: DVDGetDriveStatus: -1 after a fatal error, 8 while paused, else the executing block's status (0
   for the dummy block); interrupts off around it */
static void dvd_get_drive_status(GM_CTX) {
    I2_FN(0x801CEF60u);
    BL(0x801CEF78u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(FATALERRORFLAG);
    NV_R(31, R(3));
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(PAUSINGFLAG);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(EXECUTING);
            if (CMPS(R(3), 0) != 0) {
                R(4) = DUMMYCOMMANDBLOCK;
                if (CMPU(R(3), R(4)) != 0) {
                    BL(0x801CEFD4u, hle_DVDGetCommandBlockStatus);
                } else {
                    R(3) = 0;
                }
                NV_R(30, R(3));
            } else {
                NV_R(30, 0);
            }
        } else {
            NV_R(30, 8);
        }
    } else {
        NV_R(30, 0 - 1);
    }
    R(3) = R(31);
    BL(0x801CEFE0u, hle_OSRestoreInterrupts);
    R(3) = R(30);
}

/* 0x801CF060: DVDCancelAsync(block, callback): cancels a command by its state (the state's jump table, and
   for a command being executed by its command's); calls back (0, block) - at once, or once the drive
   stops - and returns 1, or 0 when a cancel is already in progress */
#define CANCEL_AT_ONCE      0x801CF0B0u /* (the cases: the PowerPC addresses the jump tables hold) finished, fatal, canceled */
#define CANCEL_EXECUTING    0x801CF0D0u /* being executed: the next step cancels it */
#define CANCEL_WAITING      0x801CF134u /* in the waiting queue: taken out */
#define CANCEL_BY_COMMAND   0x801CF180u /* (the command's own table) */
#define CANCEL_CB_ONLY      0x801CF1A4u
#define CANCEL_IN_IPL       0x801CF1C4u /* the disk-id commands: at once while in the IPL, else as CANCEL_LATER */
#define CANCEL_LATER        0x801CF224u
#define CANCEL_COVER        0x801CF250u /* waiting for the cover / the disk: the state remembered, canceled */
#define CANCEL_NOTHING      0x801CF39Cu
#define CANCEL_RETRY        0x801CF34Cu
#define CANCEL_STATE_JT     0x803419E8u /* the states' table (state + 1, 0..13) */
#define CANCEL_CMD_JT       0x8034193Cu /* the commands' table (0..42) */
#define CANCEL_STATES_MAX   0xD
#define CANCEL_CMD_MAX      0x2A
#define CB_STATE_CANCELED   10
#define DVD_RESULT_CANCELED (-3)
/* the block's own callback (-3, block), as the PowerPC code loads it (r12) */
static void cancel_block_cb(GM_CTX, uint32_t ra) {
    if (CMPS(R(12), 0) == 0) return;
    R(4) = R(29);
    R(3) = (uint32_t)DVD_RESULT_CANCELED;
    ctx->ctr = R(12);
    ctx->lr = ra; ppc_call_indirect(ctx, base, ctx->ctr);
}
/* the cancel's callback (0, block) (r30) */
static void cancel_user_cb(GM_CTX, uint32_t ra) {
    if (CMPS(R(30), 0) == 0) return;
    R(12) = R(30);
    R(4) = R(29);
    R(3) = 0;
    ctx->ctr = R(12);
    ctx->lr = ra; ppc_call_indirect(ctx, base, ctx->ctr);
}
/* executing = the dummy block, the block canceled (both callbacks), then the next command */
static void cancel_to_dummy(GM_CTX, uint32_t ra_block, uint32_t ra_user, uint32_t ra_next) {
    R(3) = DUMMYCOMMANDBLOCK;
    R(0) = CB_STATE_CANCELED;
    gm_set_u32(EXECUTING, R(3));
    R(12) = gm_u32(R(29) + CB_CALLBACK);
    gm_set_u32(R(29) + CB_STATE, R(0));
    cancel_block_cb(GM_PASS, ra_block);
    cancel_user_cb(GM_PASS, ra_user);
    BL(ra_next, fn_801CDA10);
}
/* Canceling = 1, CancelCallback = the callback */
static void cancel_mark(GM_CTX) {
    R(0) = 1;
    gm_set_u32(DVD_CANCELING, R(0));
    gm_set_u32(DVD_CANCEL_CALLBACK, R(30));
}
/* one case; 0: the function returns 0 (interrupts already restored), 1: it goes on to the common end */
static int cancel_case(GM_CTX, uint32_t c) {
    switch (c) {
    case CANCEL_AT_ONCE:
    case CANCEL_CB_ONLY:
        cancel_user_cb(GM_PASS, c == CANCEL_AT_ONCE ? 0x801CF0CCu : 0x801CF1C0u);
        return 1;
    case CANCEL_EXECUTING:
        R(0) = gm_u32(DVD_CANCELING);
        if (CMPS(R(0), 0) != 0) {
            BL(0x801CF0E0u, hle_OSRestoreInterrupts);
            R(3) = 0;
            return 0;
        }
        cancel_mark(GM_PASS);
        R(0) = gm_u32(R(29) + CB_COMMAND);
        if (CMPU(R(0), 0x4u) == 0 || CMPU(R(0), 0x21u) == 0 || CMPU(R(0), 0x22u) == 0 || CMPU(R(0), 0x29u) == 0 ||
            CMPU(R(0), 0x2Au) == 0 || CMPU(R(0), 0x1u) == 0) {
            R(0) = 1;
            gm_set_u32(DVD_CANCEL_BREAK, R(0));
        }
        return 1;
    case CANCEL_WAITING:
        R(3) = R(29);
        BL(0x801CF13Cu, __DVDDequeueWaitingQueue_801CFC90);
        R(12) = gm_u32(R(29) + CB_CALLBACK);
        R(0) = CB_STATE_CANCELED;
        gm_set_u32(R(29) + CB_STATE, R(0));
        cancel_block_cb(GM_PASS, 0x801CF160u);
        cancel_user_cb(GM_PASS, 0x801CF17Cu);
        return 1;
    case CANCEL_BY_COMMAND:
        R(0) = gm_u32(R(29) + CB_COMMAND);
        if (CMPU(R(0), CANCEL_CMD_MAX) > 0) return cancel_case(GM_PASS, CANCEL_LATER);
        R(3) = 0x80340000u;
        R(0) = LSL2(R(0));
        R(3) = R(3) + (CANCEL_CMD_JT - 0x80340000u);
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        return cancel_case(GM_PASS, R(3));
    case CANCEL_IN_IPL:
        R(0) = gm_u32(__OSINIPL);
        if (CMPS(R(0), 0) == 0) return cancel_case(GM_PASS, CANCEL_LATER);
        cancel_to_dummy(GM_PASS, 0x801CF200u, 0x801CF21Cu, 0x801CF220u);
        return 1;
    case CANCEL_LATER:
        R(0) = gm_u32(DVD_CANCELING);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x801CF238u, hle_OSRestoreInterrupts);
            R(3) = 0;
            return 0;
        }
        cancel_mark(GM_PASS);
        return 1;
    case CANCEL_COVER: {
        static const struct { int32_t state; uint32_t resume; } resume_at[] = {
            { 4, 3 }, { 5, 4 }, { 6, 1 }, { 11, 2 }, { 7, 7 },
        };
        R(0) = gm_u32(DVD_WAIT_COVER_A);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(DVD_WAIT_COVER_B);
            if (CMPS(R(0), 0) == 0) {
                BL(0x801CF26Cu, hle_OSRestoreInterrupts);
                R(3) = 0;
                return 0;
            }
        }
        R(0) = gm_u32(DVD_WAIT_COVER_B);
        if (CMPS(R(0), 0) != 0) {
            R(3) = DVD_COVER_ALARM;
            BL(0x801CF28Cu, hle_fn_801AB640);
            R(0) = 0;
            gm_set_u32(DVD_WAIT_COVER_B, R(0));
        }
        for (int i = 0; i < 5; i++) {
            R(0) = gm_u32(R(29) + CB_STATE);
            if (CMPS(R(0), resume_at[i].state) == 0) {
                R(0) = resume_at[i].resume;
                gm_set_u32(DVD_CANCEL_RESUME, R(0));
            }
        }
        cancel_to_dummy(GM_PASS, 0x801CF328u, 0x801CF344u, 0x801CF348u);
        return 1;
    }
    case CANCEL_RETRY:
        cancel_to_dummy(GM_PASS, 0x801CF37Cu, 0x801CF398u, 0x801CF39Cu);
        return 1;
    default:                                    /* CANCEL_NOTHING */
        return 1;
    }
}
static void dvd_cancel_async(GM_CTX) {
    I2_FN(0x801CF060u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x801CF084u, OSDisableInterrupts_801B1140);
    R(4) = gm_u32(R(29) + CB_STATE);
    NV_R(31, R(3));
    R(0) = R(4) + 1;
    uint32_t c = CANCEL_NOTHING;
    if (CMPU(R(0), CANCEL_STATES_MAX) <= 0) {
        R(4) = 0x80340000u;
        R(0) = LSL2(R(0));
        R(4) = R(4) + (CANCEL_STATE_JT - 0x80340000u);
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        c = R(4);
    }
    if (!cancel_case(GM_PASS, c)) return;
    R(3) = R(31);
    BL(0x801CF3A4u, hle_OSRestoreInterrupts);
    R(3) = 1;
}

/* 0x801CF490: (by use) OSWakeupThread(&__DVDThreadQueue), a tail call */
static void dvd_wakeup_thread_queue(GM_CTX) {
    R(3) = __DVDTHREADQUEUE;
    fn_801B5D80(ctx, base);
}

/* 0x801CFA70: __DVDClearWaitingQueue: the four priority queues' heads point at themselves */
static void dvd_clear_waiting_queue(GM_CTX) {
    R(6) = WAITINGQUEUE;
    gm_set_u32(WAITINGQUEUE, R(6));
    R(5) = WAITINGQUEUE_8;
    R(4) = WAITINGQUEUE_10;
    R(3) = WAITINGQUEUE_18;
    gm_set_u32(WAITINGQUEUE_4, R(6));
    gm_set_u32(R(5) + 0, R(5));
    gm_set_u32(R(5) + 4, R(5));
    gm_set_u32(R(4) + 0, R(4));
    gm_set_u32(R(4) + 4, R(4));
    gm_set_u32(R(3) + 0, R(3));
    gm_set_u32(R(3) + 4, R(3));
}

/* 0x801D08D0: DVDSetAutoFatalMessaging(on): FatalFunc = __DVDShowFatalMessage or 0; returns whether it was
   set */
static void dvd_set_auto_fatal_messaging(GM_CTX) {
    I2_FN(0x801D08D0u);
    NV_R(31, R(3));
    BL(0x801D08E8u, OSDisableInterrupts_801B1140);
    R(5) = gm_u32(FATALFUNC);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(4) = 0;
    R(0) = (uint32_t)-(int32_t)R(5);
    R(0) = R(0) |R(5);
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    if (!CR_BIT(ctx, 2)) R(4) = FN___DVDSHOWFATALMESSAGE;
    gm_set_u32(FATALFUNC, R(4));
    BL(0x801D0914u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801D0970: lowCallback(intType): lowIntType = it, lowDone = 1 */
static void dvd_low_callback(GM_CTX) {
    gm_set_u32(LOWINTTYPE, R(3));
    R(0) = 1;
    gm_set_u32(LOWDONE, R(0));
}

/* 0x801D0980: __DVDCheckDevice: a few reads and a key report through /dev/di to tell a drive that answers
   wrongly; a fatal message in the console's language if so */
static void dvd_check_device(GM_CTX) {
    I2_FN(0x801D0980u);
    NV_R(29, 0x460A0000u);
    BL(0x801D09A0u, hle_OSGetPhysicalMem2Size);
    R(0) = R(3) + 0xF8000000u;
    if (CMPU(R(0), 0x0u) != 0) {
        R(3) = R(1) + 16;
        BL(0x801D09BCu, __OSGetIOSRev_801A9E70);
        R(0) = gm_u8(R(1) + 17);
        if (CMPU(R(0), 0x1Eu) >= 0) {
            if (CMPU(R(0), 0xFEu) < 0) {
                R(3) = GM_HA(OS_CONSOLE_TYPE_BYTE);
                R(0) = gm_u8(OS_CONSOLE_TYPE_BYTE);
                if (CMPU(R(0), 0x81u) == 0) NV_R(29, 0x7ED40000u);
                R(0) = 0;
                gm_set_u32(LOWDONE, R(0));
                R(5) = R(29);
                R(3) = CHECKBUFFER;
                R(6) = FN_LOWCALLBACK;
                R(4) = 32;
                BL(0x801D0A10u, hle_DVDLowUnencryptedRead);
                for (;;) {
                    R(0) = gm_u32(LOWDONE);
                    if (CMPS(R(0), 0) != 0) break;
                    GM_LOOP();
                }
                R(0) = gm_u32(LOWINTTYPE);
                if (CMPS(R(0), 2) == 0) {
                    R(0) = 0;
                    gm_set_u32(LOWDONE, R(0));
                    R(3) = FN_LOWCALLBACK;
                    BL(0x801D0A4Cu, hle_DVDLowRequestError);
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = gm_u32(LOWDONE);
                        if (CMPS(R(0), 0) != 0) break;
                        GM_LOOP();
                    }
                    BL(0x801D0A60u, hle_DVDLowGetImmBufferReg);
                    R(0) = gm_u32(LOWINTTYPE);
                    if (CMPS(R(0), 1) != 0) {
                        BL(0x801D0BDCu, __DVDShowFatalMessage_801D0800);
                        R(3) = 0;
                        return;
                    }
                    BL(0x801D0A74u, hle_DVDLowGetImmBufferReg);
                    R(0) = R(3) & 0xFF000000u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 0;
                        return;
                    }
                    BL(0x801D0A80u, hle_DVDLowGetImmBufferReg);
                    R(4) = 0x50000u;
                    R(3) = R(3) & 0xFFFFFFu;
                    R(0) = R(4) + 8448;
                    if (CMPS(R(3), (int32_t)R(0)) == 0) {
                        R(0) = 0;
                        gm_set_u32(LOWDONE, R(0));
                        R(3) = CHECKBUFFER;
                        R(4) = 0x40000u;
                        R(6) = FN_LOWCALLBACK;
                        R(5) = 0;
                        BL(0x801D0ABCu, hle_DVDLowReportKey);
                        R(0) = R(0) | 0x0u;
                        for (;;) {
                            R(0) = gm_u32(LOWDONE);
                            if (CMPS(R(0), 0) != 0) break;
                            GM_LOOP();
                        }
                        R(0) = gm_u32(LOWINTTYPE);
                        if (CMPS(R(0), 2) == 0) {
                            R(0) = 0;
                            gm_set_u32(LOWDONE, R(0));
                            R(3) = FN_LOWCALLBACK;
                            BL(0x801D0AFCu, hle_DVDLowRequestError);
                            R(0) = R(0) | 0x0u;
                            for (;;) {
                                R(0) = gm_u32(LOWDONE);
                                if (CMPS(R(0), 0) != 0) break;
                                GM_LOOP();
                            }
                            BL(0x801D0B10u, hle_DVDLowGetImmBufferReg);
                            R(0) = gm_u32(LOWINTTYPE);
                            if (CMPS(R(0), 1) != 0) {
                                BL(0x801D0BDCu, __DVDShowFatalMessage_801D0800);
                                R(3) = 0;
                                return;
                            }
                            BL(0x801D0B24u, hle_DVDLowGetImmBufferReg);
                            R(0) = R(3) & 0xFF000000u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 0;
                                return;
                            }
                            BL(0x801D0B30u, hle_DVDLowGetImmBufferReg);
                            R(4) = 0x50000u;
                            R(3) = R(3) & 0xFFFFFFu;
                            R(0) = R(4) + 12544;
                            if (CMPS(R(3), (int32_t)R(0)) == 0) {
                                R(3) = 1;
                                return;
                            }
                            if (CR_BIT(ctx, 0)) {
                                R(0) = R(4) + 8192;
                                if (CMPS(R(3), (int32_t)R(0)) == 0) {
                                    R(3) = 1;
                                    return;
                                }
                            }
                        } else {
                            if (!CR_BIT(ctx, 0)) {
                                BL(0x801D0BDCu, __DVDShowFatalMessage_801D0800);
                                R(3) = 0;
                                return;
                            }
                            if (CMPS(R(0), 1) < 0) {
                                BL(0x801D0BDCu, __DVDShowFatalMessage_801D0800);
                                R(3) = 0;
                                return;
                            }
                        }
                    }
                } else {
                    if (!CR_BIT(ctx, 0)) {
                        BL(0x801D0BDCu, __DVDShowFatalMessage_801D0800);
                        R(3) = 0;
                        return;
                    }
                    if (CMPS(R(0), 1) < 0) {
                        BL(0x801D0BDCu, __DVDShowFatalMessage_801D0800);
                        R(3) = 0;
                        return;
                    }
                }
                NV_R(30, gm_u32(FATAL_FG_COLOR));
                NV_R(31, 0);
                BL(0x801D0B6Cu, SCGetLanguage_801DD320);
                R(0) = R(3) & 0xFFu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    BL(0x801D0B88u, OSSetFontEncode_801B00F0);
                } else {
                    R(3) = 1;
                    BL(0x801D0B7Cu, OSSetFontEncode_801B00F0);
                }
                NV_R(29, 0x802F0000u);
                NV_R(29, __DVDDEVICEERRORMESSAGE);
                BL(0x801D0B94u, SCGetLanguage_801DD320);
                R(0) = R(3) & 0xFFu;
                if (CMPU(R(0), 0x6u) <= 0) {
                    BL(0x801D0BACu, SCGetLanguage_801DD320);
                    R(0) = rotl32(R(3), 2) & 0x3FCu;
                    R(5) = gm_u32(R(29) + R(0));
                } else {
                    R(5) = gm_u32(__DVDDEVICEERRORMESSAGE_4);
                }
                gm_set_u32(R(1) + 12, R(31));
                R(4) = R(1) + 12;
                R(3) = R(1) + 8;
                gm_set_u32(R(1) + 8, R(30));
                BL(0x801D0BC8u, hle_OSFatal);
                R(3) = 0;
                return;
            }
        }
        R(3) = 1;
    } else {
        R(3) = 1;
    }
}

/* 0x801D0C10: (by use) the disk BCA read's callback: its result, done = 1 */
static void dvd_bca_callback(GM_CTX) {
    gm_set_u32(BCA_RESULT, R(3));
    R(0) = 1;
    gm_set_u32(BCA_DONE, R(0));
}

/* 0x801D0CF0: the disk BCA check (by use) - DVDLowReadDiskBca, waited for; on a read error the drive's
   error is requested and the read retried while the error says so, any other error is fatal; a disc whose
   BCA is not all zero (on a console whose product code is not "RVT") gets an error record written and an
   alarm set; the buffer is wiped (0xFF) at the end */
#define BCA_SIZE            64
#define BCA_WORDS           13          /* (the 52 bytes compared, four at a time) */
#define BCA_FILL            0xFF
#define BCA_READ_OK         1           /* (BCA_RESULT) */
#define BCA_READ_ERROR      2
#define BCA_ERR_RETRY_MAX   4           /* (the requested error's class: under 4 and not 0 / 2: read again) */
#define BCA_NAND_CODE       0x0123456Au /* (by use) the error record's code */
#define BCA_ALARM_SECONDS   180         /* the alarm: 180 + 60 x (tick % 8) seconds */
#define BCA_ALARM_STEP      60
#define BCA_ALARM_SPREAD    0x7u
#define PRODUCT_RVT_R       0x52        /* 'R', 'V', 'T': a development console's product code */
#define PRODUCT_RVT_V       0x56
#define PRODUCT_RVT_T       0x54
/* wait for a flag the callback sets (a spin, polling on each pass) */
static void bca_wait(GM_CTX, gptr flag) {
    for (;;) {
        R(0) = gm_u32(flag);
        if (CMPS(R(0), 0) != 0) break;
        GM_LOOP();
    }
}
/* one word of the BCA against the expected one: 1 at the first byte that differs */
static int bca_word_differs(GM_CTX) {
    for (int k = 0; k < 4; k++) {
        R(5) = gm_u8(R(4) + k);
        R(0) = gm_u8(R(3) + k);
        if (CMPU(R(5), R(0)) != 0) return 1;
    }
    return 0;
}
/* 1 for a development console (its product code "RVT") */
static int bca_dev_console(GM_CTX) {
    BL(0x801D0D64u, fn_801DD8F0);
    if (CMPS(R(3), 0) == 0) return 0;
    R(0) = gm_u8(R(3) + 0);
    if (CMPS(R(0), PRODUCT_RVT_R) != 0) return 0;
    R(0) = gm_u8(R(3) + 1);
    if (CMPS(R(0), PRODUCT_RVT_V) != 0) return 0;
    R(0) = gm_u8(R(3) + 2);
    return CMPS(R(0), PRODUCT_RVT_T) == 0;
}
/* the BCA against BCA_EXPECTED: 1 if it differs */
static int bca_differs(GM_CTX) {
    R(4) = GM_HA(BCA_BUFFER);
    R(3) = GM_HA(BCA_EXPECTED);
    R(0) = BCA_WORDS;
    R(6) = 0;
    R(4) = BCA_BUFFER;
    R(3) = BCA_EXPECTED;
    ctx->ctr = R(0);
    for (;;) {
        if (bca_word_differs(GM_PASS)) return 1;
        R(6) = R(6) + 3;
        R(3) = R(3) + 4;
        R(4) = R(4) + 4;
        if (--ctx->ctr == 0) return 0;
        GM_LOOP();
    }
}
/* the error record written (waited for), then the alarm */
static void bca_mismatch(GM_CTX) {
    R(0) = 0;
    R(3) = GM_HA(BCA_NAND_CODE);
    R(4) = GM_HA(FN_801D0C20);
    gm_set_u32(BCA_NAND_DONE, R(0));
    R(3) = BCA_NAND_CODE;
    R(4) = FN_801D0C20;
    BL(0x801D0E70u, fn_801D06A0);
    bca_wait(GM_PASS, BCA_NAND_DONE);
    NV_R(31, GM_HA(BCA_ALARM));
    R(3) = BCA_ALARM;
    BL(0x801D0E88u, hle_OSCreateAlarm);
    BL(0x801D0E8Cu, hle_OSGetTick);
    R(0) = R(3) & BCA_ALARM_SPREAD;
    R(7) = GM_HA(FN_801D0C00);
    R(4) = (int32_t)R(0) * BCA_ALARM_STEP;
    R(3) = 0x80000000u;
    R(0) = gm_u32(OS_BUS_CLOCK);
    R(7) = FN_801D0C00;
    R(3) = BCA_ALARM;
    R(6) = rotl32(R(0), 30) & 0x3FFFFFFFu;     /* (the timer clock: bus / 4) */
    R(8) = R(4) + BCA_ALARM_SECONDS;
    R(0) = 0;
    R(5) = (int32_t)R(0) * (int32_t)R(8);      /* (seconds x ticks a second, 64 bits) */
    R(4) = ((uint64_t)R(6) * R(8)) >> 32;
    R(0) = (int32_t)R(6) * (int32_t)R(0);
    R(4) = R(4) + R(5);
    R(6) = (int32_t)R(6) * (int32_t)R(8);
    R(5) = R(4) + R(0);
    BL(0x801D0ED0u, OSSetAlarm_801AB540);
}
enum { BCA_READ, BCA_FATAL, BCA_FATAL_RESET };
/* the read, the error requested and the read again as long as the error says so */
static int bca_read(GM_CTX) {
    for (;;) {
        R(3) = BCA_BUFFER;
        R(4) = BCA_SIZE;
        BL(0x801D0D24u, hle_DCInvalidateRange);
        gm_set_u32(BCA_DONE, R(29));
        R(3) = BCA_BUFFER;
        R(4) = FN_801D0C10;
        BL(0x801D0D34u, hle_fn_801D2C20);
        bca_wait(GM_PASS, BCA_DONE);
        R(0) = gm_u32(BCA_RESULT);
        int c = CMPS(R(0), BCA_READ_ERROR);
        if (c > 0) return BCA_FATAL;
        if (c < 0) return CMPS(R(0), BCA_READ_OK) < 0 ? BCA_FATAL : BCA_READ;
        gm_set_u32(BCA_DONE, R(29));            /* (a read error: the drive's error asked for) */
        R(3) = FN_801D0C10;
        BL(0x801D0E10u, hle_DVDLowRequestError);
        bca_wait(GM_PASS, BCA_DONE);
        R(0) = gm_u32(BCA_RESULT);
        if (CMPU(R(0), BCA_READ_OK) != 0) return BCA_FATAL;
        BL(0x801D0E2Cu, hle_DVDLowGetImmBufferReg);
        BL(0x801D0E30u, fn_801D0C30);
        c = CMPS(R(3), 2);
        if (c == 0) return BCA_FATAL_RESET;
        if (c < 0) return CMPS(R(3), 0) == 0 ? BCA_FATAL_RESET : BCA_FATAL;
        if (CMPS(R(3), BCA_ERR_RETRY_MAX) >= 0) return BCA_FATAL;
        GM_LOOP();
    }
}
static void dvd_check_bca(GM_CTX) {
    I2_FN(0x801D0CF0u);
    NV_R(29, 0);
    gm_set_u32(BCA_RETRIES, R(29));
    NV_R(31, GM_HA(FN_801D0C10));
    NV_R(30, GM_HA(BCA_BUFFER));
    int r = bca_read(GM_PASS);
    if (r == BCA_READ) {
        if (!bca_dev_console(GM_PASS) && bca_differs(GM_PASS)) bca_mismatch(GM_PASS);
        NV_R(31, GM_HA(BCA_BUFFER));
        R(4) = BCA_FILL;
        R(3) = BCA_BUFFER;
        R(5) = BCA_SIZE;
        BL(0x801D0EE4u, memset_800046B4);
        R(3) = BCA_BUFFER;
        R(4) = BCA_SIZE;
        BL(0x801D0EF0u, hle_DCStoreRange);
        return;
    }
    if (r == BCA_FATAL_RESET) BL(0x801D0EF8u, fn_801B3B80);
    BL(0x801D0EFCu, __DVDShowFatalMessage_801D0800);
}

/* 0x801D1060: doTransactionCallback(result, context) (by its message): the /dev/di context's callback with
   the result (bit 3 added after a reset), the context freed */
static void dvd_do_transaction_callback(GM_CTX) {
    I2_FN(0x801D1060u);
    NV_R(31, R(4));
    R(5) = gm_u32(R(4) + 12);
    R(0) = R(5) + 0x1150000u;
    if (CMPU(R(0), 0xDAEDu) == 0) {
        R(6) = 0;
        gm_set_u8(DI_BUSY, R(6));
        R(0) = gm_u32(R(4) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(DI_RESET_PENDING);
            R(5) = 1;
            gm_set_u8(DI_IN_CALLBACK, R(5));
            if (CMPU(R(0), 0x1u) == 0) {
                gm_set_u8(DI_RESET_PENDING, R(6));
                R(3) = R(3) | 0x8u;
            }
            R(0) = R(3) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u32(DI_LAST_READ_LENGTH, R(0));
            }
            R(12) = gm_u32(R(4) + 0);
            ctx->ctr = R(12);
            { ctx->lr = 0x801D10F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            gm_set_u8(DI_IN_CALLBACK, R(0));
        }
    } else {
        R(3) = STR_CONTEXT_MANGLED;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801D1094u, hle_OSReport);
        R(3) = 0xFEEC0000u;
        R(0) = R(3) - 9491;
        gm_set_u32(R(31) + 12, R(0));
    }
    R(0) = 0;
    gm_set_u8(R(31) + 8, R(0));
    R(3) = 0;
}

/* 0x801D1230: DVDLowInit: once - IPCCltInit, the command blocks and the path buffer from the IPC heap, the
   four contexts; then IOS_Open("/dev/di"); 1, or 0 with a report */
static void dvd_low_init(GM_CTX) {
    I2_FN(0x801D1230u);
    NV_R(31, STR_CONTEXT_MANGLED);
    R(0) = gm_u8(DI_INITIALIZED);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u8(DI_INITIALIZED, R(0));
        BL(0x801D1264u, IPCCltInit_802247D0);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(3);
            R(3) = STR_IPCCLTINIT_ERROR;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801D127Cu, hle_OSReport);
            R(3) = 0;
            return;
        }
        BL(0x801D1288u, IPCGetBufferLo_80224370);
        NV_R(30, R(3));
        BL(0x801D1290u, IPCGetBufferHi_80224360);
        R(0) = R(30) & 0x1Fu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(30) + 31;
            NV_R(30, R(0) & 0x1Fu);
        }
        R(0) = R(30) + 128;
        if (CMPU(R(0), R(3)) > 0) {
            R(3) = STR_DDR_ALLOC_FAILED;
            R(4) = 128;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801D12BCu, hle_OSReport);
        }
        R(3) = R(30) + 128;
        BL(0x801D12C4u, IPCSetBufferLo_80224380);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        gm_set_u32(DI_COMMANDS, R(30));
        if (!CR_BIT(ctx, 2)) {
            BL(0x801D12E8u, IPCGetBufferLo_80224370);
            NV_R(30, R(3));
            BL(0x801D12F0u, IPCGetBufferHi_80224360);
            R(0) = R(30) & 0x1Fu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(30) + 31;
                NV_R(30, R(0) & 0x1Fu);
            }
            R(0) = R(30) + 32;
            if (CMPU(R(0), R(3)) > 0) {
                R(3) = STR_DDR_ALLOC_FAILED;
                R(4) = 32;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801D131Cu, hle_OSReport);
            }
            R(3) = R(30) + 32;
            BL(0x801D1324u, IPCSetBufferLo_80224380);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            gm_set_u32(DI_PATH_BUFFER, R(30));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
            } else {
                R(3) = STR_PATHBUF_ALLOC_FAILED;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801D133Cu, hle_OSReport);
                R(0) = 0;
            }
        } else {
            R(3) = STR_DICOMMAND_ALLOC_FAILED;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801D12DCu, hle_OSReport);
            R(0) = 0;
        }
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
            return;
        }
        R(0) = gm_u8(DI_CONTEXTS_READY);
        if (CMPS(R(0), 0) == 0) {
            R(5) = 0;
            R(4) = GM_HA(DI_CONTEXTS);
            { uint32_t ea_ = DI_CONTEXTS; st32(base, ea_, R(5)); R(4) = ea_; }
            R(3) = 0xFEEC0000u;
            R(0) = 1;
            R(6) = 2;
            gm_set_u32(DI_CONTEXTS_4, R(5));
            R(3) = R(3) - 9491;
            gm_set_u8(DI_CONTEXTS_8, R(5));
            gm_set_u32(DI_CONTEXTS_C, R(3));
            gm_set_u32(DI_CONTEXTS_10, R(5));
            gm_set_u32(DI_CONTEXTS_20, R(5));
            gm_set_u32(DI_CONTEXTS_24, R(5));
            gm_set_u8(DI_CONTEXTS_28, R(5));
            gm_set_u32(DI_CONTEXTS_2C, R(3));
            gm_set_u32(DI_CONTEXTS_30, R(0));
            gm_set_u32(DI_CONTEXTS_40, R(5));
            gm_set_u32(DI_CONTEXTS_44, R(5));
            gm_set_u8(DI_CONTEXTS_48, R(5));
            gm_set_u32(DI_CONTEXTS_4C, R(3));
            gm_set_u32(DI_CONTEXTS_50, R(6));
            R(6) = 3;
            gm_set_u32(DI_CONTEXTS_60, R(5));
            gm_set_u32(DI_CONTEXTS_64, R(5));
            gm_set_u8(DI_CONTEXTS_68, R(5));
            gm_set_u32(DI_CONTEXTS_6C, R(3));
            gm_set_u32(DI_CONTEXTS_70, R(6));
            gm_set_u32(DI_NEXT_CONTEXT, R(5));
            gm_set_u8(DI_CONTEXTS_READY, R(0));
        }
    }
    R(3) = gm_u32(DI_PATH_BUFFER);
    R(4) = STR_DEV_DI;
    R(5) = 32;
    BL(0x801D13E8u, strncpy_802E19F8);
    R(3) = gm_u32(DI_PATH_BUFFER);
    R(4) = 0;
    BL(0x801D13F4u, hle_IOS_Open);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(DI_FD, R(3));
    if (CR_BIT(ctx, 0)) {
        if (CMPS(R(3), -5) == 0) {
            R(3) = STR_DI_OPEN_LIMIT;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801D1460u, hle_OSReport);
            R(3) = 0;
        } else {
            if (!CR_BIT(ctx, 0)) {
                if (CMPS(R(3), -1) == 0) {
                    R(3) = STR_DI_OPEN_NO_PERMISSION;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x801D144Cu, hle_OSReport);
                    R(3) = 0;
                    return;
                }
            } else {
                if (CMPS(R(3), -6) >= 0) {
                    R(3) = STR_DI_NOT_FOUND;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x801D1438u, hle_OSReport);
                    R(3) = 0;
                    return;
                }
            }
            R(4) = R(3);
            R(3) = STR_DI_OPEN_FAILED;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801D1478u, hle_OSReport);
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x801D2130: DVDLowUnencryptedRead(addr, length, offset, callback): ioctl 0x8D through the next context; 1,
   0 if IOS refused */
static void dvd_low_unencrypted_read(GM_CTX) {
    I2_FN(0x801D2130u);
    R(12) = 1;
    R(9) = DI_CONTEXTS;
    NV_R(31, STR_CONTEXT_MANGLED);
    R(11) = gm_u32(DI_NEXT_CONTEXT);
    gm_set_u8(DI_BUSY, R(12));
    R(10) = rotl32(R(11), 5) & 0xFFFFFFE0u;
    R(8) = R(9) + R(10);
    R(7) = gm_u8(R(8) + 8);
    R(0) = (uint32_t)-(int32_t)R(7);
    R(0) = R(0) |R(7);
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPU(R(0), 0x1u) != 0) {
        R(7) = gm_u32(R(8) + 12);
        R(0) = R(7) + 0x1150000u;
        if (CMPU(R(0), 0xDAEDu) == 0) {
            gm_set_u32(R(9) + R(10), R(6));
            R(0) = R(11) + 1;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
            gm_set_u32(R(8) + 4, R(12));
            gm_set_u8(R(8) + 8, R(12));
            gm_set_u32(DI_NEXT_CONTEXT, R(0));
            if (!CR_BIT(ctx, 0)) {
                R(0) = 0;
                gm_set_u32(DI_NEXT_CONTEXT, R(0));
            }
            R(6) = gm_u32(DI_NEXT_COMMAND);
            gm_set_u32(DI_LAST_READ_LENGTH, R(4));
            R(8) = rotl32(R(11), 5) & 0xFFFFFFE0u;
            R(0) = R(6) + 1;
            R(7) = DI_CONTEXTS;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
            gm_set_u32(DI_NEXT_COMMAND, R(0));
            NV_R(30, R(7) + R(8));
            if (!CR_BIT(ctx, 0)) {
                R(0) = 0;
                gm_set_u32(DI_NEXT_COMMAND, R(0));
            }
            R(6) = gm_u32(DI_COMMANDS);
            R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
            R(7) = 141;
            gm_set_u8(R(6) + R(0), R(7));
            R(7) = R(3);
            R(8) = R(4);
            R(10) = R(30);
            R(0) = gm_u32(DI_NEXT_COMMAND);
            R(9) = FN_801D1060;
            R(3) = gm_u32(DI_COMMANDS);
            R(6) = 32;
            R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
            R(3) = R(3) + R(0);
            gm_set_u32(R(3) + 4, R(4));
            R(4) = 141;
            R(0) = gm_u32(DI_NEXT_COMMAND);
            R(3) = gm_u32(DI_COMMANDS);
            R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
            R(3) = R(3) + R(0);
            gm_set_u32(R(3) + 8, R(5));
            R(0) = gm_u32(DI_NEXT_COMMAND);
            R(5) = gm_u32(DI_COMMANDS);
            R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
            R(3) = gm_u32(DI_FD);
            R(5) = R(5) + R(0);
            BL(0x801D2284u, hle_IOS_IoctlAsync);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 1;
            } else {
                R(4) = R(3);
                R(3) = STR_UNENCRYPTED_READ_ERROR;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801D229Cu, hle_OSReport);
                R(0) = 0;
                gm_set_u8(R(30) + 8, R(0));
                R(3) = 0;
            }
        } else {
            R(3) = STR_CONTEXT_MAGIC;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801D21C0u, hle_OSReport);
            for (;;) {
                GM_LOOP();
            }
        }
    } else {
        R(4) = R(11);
        R(3) = STR_CONTEXT_IN_USE;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801D2190u, hle_OSReport);
        R(3) = STR_CONTEXT_SPINNING;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801D219Cu, hle_OSReport);
        R(0) = R(0) | 0x0u;
        for (;;) {
            GM_LOOP();
        }
    }
}

/* 0x801D25E0: DVDLowRequestError(callback): ioctl 0xE0 into the immediate buffer */
static void dvd_low_request_error(GM_CTX) {
    I2_FN(0x801D25E0u);
    R(9) = 1;
    R(7) = DI_CONTEXTS;
    NV_R(31, STR_CONTEXT_MANGLED);
    R(4) = gm_u32(DI_NEXT_CONTEXT);
    gm_set_u8(DI_BUSY, R(9));
    R(8) = rotl32(R(4), 5) & 0xFFFFFFE0u;
    R(6) = R(7) + R(8);
    R(5) = gm_u8(R(6) + 8);
    R(0) = (uint32_t)-(int32_t)R(5);
    R(0) = R(0) |R(5);
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPU(R(0), 0x1u) != 0) {
        R(5) = gm_u32(R(6) + 12);
        R(0) = R(5) + 0x1150000u;
        if (CMPU(R(0), 0xDAEDu) == 0) {
            gm_set_u32(R(7) + R(8), R(3));
            R(0) = R(4) + 1;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
            gm_set_u32(R(6) + 4, R(9));
            gm_set_u8(R(6) + 8, R(9));
            gm_set_u32(DI_NEXT_CONTEXT, R(0));
            if (!CR_BIT(ctx, 0)) {
                R(0) = 0;
                gm_set_u32(DI_NEXT_CONTEXT, R(0));
            }
            R(3) = gm_u32(DI_NEXT_COMMAND);
            R(4) = rotl32(R(4), 5) & 0xFFFFFFE0u;
            R(0) = R(3) + 1;
            R(5) = DI_CONTEXTS;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
            gm_set_u32(DI_NEXT_COMMAND, R(0));
            NV_R(30, R(5) + R(4));
            if (!CR_BIT(ctx, 0)) {
                R(0) = 0;
                gm_set_u32(DI_NEXT_COMMAND, R(0));
            }
            R(3) = gm_u32(DI_COMMANDS);
            R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
            R(4) = 224;
            gm_set_u8(R(3) + R(0), R(4));
            R(10) = R(30);
            R(7) = DI_IMM_BUFFER;
            R(0) = gm_u32(DI_NEXT_COMMAND);
            R(9) = FN_801D1060;
            R(5) = gm_u32(DI_COMMANDS);
            R(4) = 224;
            R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
            R(3) = gm_u32(DI_FD);
            R(5) = R(5) + R(0);
            R(6) = 32;
            R(8) = 32;
            BL(0x801D2704u, hle_IOS_IoctlAsync);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 1;
            } else {
                R(4) = R(3);
                R(3) = STR_REQUEST_ERROR_ERROR;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801D271Cu, hle_OSReport);
                R(0) = 0;
                gm_set_u8(R(30) + 8, R(0));
                R(3) = 0;
            }
        } else {
            R(3) = STR_CONTEXT_MAGIC;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801D2668u, hle_OSReport);
            for (;;) {
                GM_LOOP();
            }
        }
    } else {
        R(3) = STR_CONTEXT_IN_USE;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801D263Cu, hle_OSReport);
        R(3) = STR_CONTEXT_SPINNING;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801D2648u, hle_OSReport);
        for (;;) {
            GM_LOOP();
        }
    }
}

/* 0x801D2A80: DVDLowReportKey(key, format, lsn, callback): ioctl 0xA4 */
static void dvd_low_report_key(GM_CTX) {
    I2_FN(0x801D2A80u);
    R(12) = 1;
    R(9) = DI_CONTEXTS;
    NV_R(31, STR_CONTEXT_MANGLED);
    R(11) = gm_u32(DI_NEXT_CONTEXT);
    gm_set_u8(DI_BUSY, R(12));
    R(10) = rotl32(R(11), 5) & 0xFFFFFFE0u;
    R(8) = R(9) + R(10);
    R(7) = gm_u8(R(8) + 8);
    R(0) = (uint32_t)-(int32_t)R(7);
    R(0) = R(0) |R(7);
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPU(R(0), 0x1u) != 0) {
        R(7) = gm_u32(R(8) + 12);
        R(0) = R(7) + 0x1150000u;
        if (CMPU(R(0), 0xDAEDu) == 0) {
            gm_set_u32(R(9) + R(10), R(6));
            R(0) = R(11) + 1;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
            gm_set_u32(R(8) + 4, R(12));
            gm_set_u8(R(8) + 8, R(12));
            gm_set_u32(DI_NEXT_CONTEXT, R(0));
            if (!CR_BIT(ctx, 0)) {
                R(0) = 0;
                gm_set_u32(DI_NEXT_CONTEXT, R(0));
            }
            R(6) = gm_u32(DI_NEXT_COMMAND);
            R(8) = rotl32(R(11), 5) & 0xFFFFFFE0u;
            R(0) = R(6) + 1;
            R(7) = DI_CONTEXTS;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
            gm_set_u32(DI_NEXT_COMMAND, R(0));
            NV_R(30, R(7) + R(8));
            if (!CR_BIT(ctx, 0)) {
                R(0) = 0;
                gm_set_u32(DI_NEXT_COMMAND, R(0));
            }
            R(6) = gm_u32(DI_COMMANDS);
            R(11) = rotl32(R(4), 16) & 0xFFFFu;
            R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
            R(4) = 164;
            gm_set_u8(R(6) + R(0), R(4));
            R(7) = R(3);
            R(10) = R(30);
            R(0) = gm_u32(DI_NEXT_COMMAND);
            R(9) = FN_801D1060;
            R(3) = gm_u32(DI_COMMANDS);
            R(4) = 164;
            R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
            R(6) = 32;
            R(3) = R(3) + R(0);
            R(8) = 32;
            gm_set_u32(R(3) + 4, R(11));
            R(0) = gm_u32(DI_NEXT_COMMAND);
            R(3) = gm_u32(DI_COMMANDS);
            R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
            R(3) = R(3) + R(0);
            gm_set_u32(R(3) + 8, R(5));
            R(0) = gm_u32(DI_NEXT_COMMAND);
            R(5) = gm_u32(DI_COMMANDS);
            R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
            R(3) = gm_u32(DI_FD);
            R(5) = R(5) + R(0);
            BL(0x801D2BD4u, hle_IOS_IoctlAsync);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 1;
            } else {
                R(4) = R(3);
                R(3) = STR_REPORT_KEY_ERROR;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801D2BECu, hle_OSReport);
                R(0) = 0;
                gm_set_u8(R(30) + 8, R(0));
                R(3) = 0;
            }
        } else {
            R(3) = STR_CONTEXT_MAGIC;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801D2B10u, hle_OSReport);
            for (;;) {
                GM_LOOP();
            }
        }
    } else {
        R(4) = R(11);
        R(3) = STR_CONTEXT_IN_USE;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801D2AE0u, hle_OSReport);
        R(3) = STR_CONTEXT_SPINNING;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801D2AECu, hle_OSReport);
        R(0) = R(0) | 0x0u;
        for (;;) {
            GM_LOOP();
        }
    }
}

/* 0x801D2C20: DVDLowReadDiskBca(buffer, callback) (by its message): ioctl 0xDA, 64 bytes */
static void dvd_low_read_disk_bca(GM_CTX) {
    I2_FN(0x801D2C20u);
    R(10) = 1;
    R(7) = DI_CONTEXTS;
    NV_R(31, STR_CONTEXT_MANGLED);
    R(9) = gm_u32(DI_NEXT_CONTEXT);
    gm_set_u8(DI_BUSY, R(10));
    R(8) = rotl32(R(9), 5) & 0xFFFFFFE0u;
    R(6) = R(7) + R(8);
    R(5) = gm_u8(R(6) + 8);
    R(0) = (uint32_t)-(int32_t)R(5);
    R(0) = R(0) |R(5);
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPU(R(0), 0x1u) != 0) {
        R(5) = gm_u32(R(6) + 12);
        R(0) = R(5) + 0x1150000u;
        if (CMPU(R(0), 0xDAEDu) == 0) {
            gm_set_u32(R(7) + R(8), R(4));
            R(0) = R(9) + 1;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
            gm_set_u32(R(6) + 4, R(10));
            gm_set_u8(R(6) + 8, R(10));
            gm_set_u32(DI_NEXT_CONTEXT, R(0));
            if (!CR_BIT(ctx, 0)) {
                R(0) = 0;
                gm_set_u32(DI_NEXT_CONTEXT, R(0));
            }
            R(4) = gm_u32(DI_NEXT_COMMAND);
            R(6) = rotl32(R(9), 5) & 0xFFFFFFE0u;
            R(0) = R(4) + 1;
            R(5) = DI_CONTEXTS;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
            gm_set_u32(DI_NEXT_COMMAND, R(0));
            NV_R(30, R(5) + R(6));
            if (!CR_BIT(ctx, 0)) {
                R(0) = 0;
                gm_set_u32(DI_NEXT_COMMAND, R(0));
            }
            R(4) = gm_u32(DI_COMMANDS);
            R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
            R(5) = 218;
            gm_set_u8(R(4) + R(0), R(5));
            R(7) = R(3);
            R(10) = R(30);
            R(9) = FN_801D1060;
            R(0) = gm_u32(DI_NEXT_COMMAND);
            R(4) = 218;
            R(5) = gm_u32(DI_COMMANDS);
            R(6) = 32;
            R(0) = rotl32(R(0), 5) & 0xFFFFFFE0u;
            R(3) = gm_u32(DI_FD);
            R(5) = R(5) + R(0);
            R(8) = 64;
            BL(0x801D2D48u, hle_IOS_IoctlAsync);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 1;
            } else {
                R(4) = R(3);
                R(3) = STR_READ_DISK_BCA_ERROR;
                CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                BL(0x801D2D60u, hle_OSReport);
                R(0) = 0;
                gm_set_u8(R(30) + 8, R(0));
                R(3) = 0;
            }
        } else {
            R(3) = STR_CONTEXT_MAGIC;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801D2CB0u, hle_OSReport);
            for (;;) {
                GM_LOOP();
            }
        }
    } else {
        R(4) = R(9);
        R(3) = STR_CONTEXT_IN_USE;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801D2C80u, hle_OSReport);
        R(3) = STR_CONTEXT_SPINNING;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801D2C8Cu, hle_OSReport);
        R(0) = R(0) | 0x0u;
        for (;;) {
            GM_LOOP();
        }
    }
}

/* 0x801D36D0: DVDLowGetImmBufferReg: the immediate buffer's word */
static void dvd_low_get_imm_buffer_reg(GM_CTX) {
    R(3) = GM_HA(DI_IMM_BUFFER);
    R(3) = gm_u32(DI_IMM_BUFFER);
}

/* 0x801D36E0: DVDLowUnmaskStatusInterrupts: 1 (nothing to do under IOS) */
static void dvd_low_unmask_status_interrupts(GM_CTX) {
    R(3) = 1;
}

/* 0x801D36F0: DVDLowMaskCoverInterrupt: 1 (nothing to do under IOS) */
static void dvd_low_mask_cover_interrupt(GM_CTX) {
    R(3) = 1;
}

/* 0x801D3880: FindContainHeap_(list, block): the innermost heap of a list (and of their child lists) whose
   range holds the block, 0 if none */
static void mem_find_contain_heap_(GM_CTX) {
    I2_FN(0x801D3880u);
    NV_R(30, R(3));
    NV_R(29, 0);
    NV_R(28, R(4));
    for (;;) {
        R(3) = R(30);
        R(4) = R(29);
        BL(0x801D3990u, hle_fn_801D56C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(29, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
        R(0) = gm_u32(R(3) + 24);
        if (CMPU(R(0), R(28)) > 0) continue;
        R(0) = gm_u32(R(3) + 28);
        if (CMPU(R(28), R(0)) < 0) break;
    }
    NV_R(31, 0);
    for (;;) {
        R(4) = R(31);
        R(3) = R(29) + 12;
        BL(0x801D3960u, hle_fn_801D56C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
        R(0) = gm_u32(R(3) + 24);
        if (CMPU(R(0), R(28)) > 0) continue;
        R(0) = gm_u32(R(3) + 28);
        if (CMPU(R(28), R(0)) < 0) {
            NV_R(30, 0);
            for (;;) {
                R(4) = R(30);
                R(3) = R(31) + 12;
                BL(0x801D3930u, hle_fn_801D56C0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(30, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    break;
                }
                GM_LOOP();
                R(0) = gm_u32(R(3) + 24);
                if (CMPU(R(0), R(28)) > 0) continue;
                R(0) = gm_u32(R(3) + 28);
                if (CMPU(R(28), R(0)) < 0) {
                    R(4) = R(28);
                    R(3) = R(3) + 12;
                    BL(0x801D3910u, hle_FindContainHeap_);
                    if (CMPS(R(3), 0) == 0) R(3) = R(30);
                    break;
                }
            }
            if (CMPS(R(3), 0) == 0) R(3) = R(31);
            break;
        }
    }
    if (CMPS(R(3), 0) == 0) R(3) = R(29);
}

/* 0x801D39C0: MEMiInitHeapHead(heap, signature, start, end, opt) (by use): the heap's head, the root list's
   mutex once, the heap appended to its parent's list (or the root list) */
static void mem_init_heap_head(GM_CTX) {
    I2_FN(0x801D39C0u);
    gm_set_u32(R(3) + 0, R(4));
    R(0) = 0;
    R(0) = (rotl32(R(7), 0) & 0xFFu) | (R(0) & ~0xFFu);
    NV_R(27, R(3));
    gm_set_u32(R(3) + 24, R(5));
    R(4) = 4;
    gm_set_u32(R(3) + 28, R(6));
    gm_set_u32(R(3) + 56, R(0));
    R(3) = R(3) + 12;
    BL(0x801D39FCu, hle_fn_801D55C0);
    R(0) = gm_u32(MEM_ROOT_LIST_READY);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 4;
        R(3) = MEM_ROOT_LIST;
        BL(0x801D3A18u, hle_fn_801D55C0);
        R(3) = MEM_ROOT_MUTEX;
        BL(0x801D3A24u, OSInitMutex_801B2E20);
        R(0) = 1;
        gm_set_u32(MEM_ROOT_LIST_READY, R(0));
    }
    R(3) = R(27) + 32;
    BL(0x801D3A34u, OSInitMutex_801B2E20);
    R(3) = MEM_ROOT_MUTEX;
    BL(0x801D3A40u, OSLockMutex_801B2E60);
    NV_R(31, GM_HA(MEM_ROOT_LIST));
    NV_R(30, 0);
    NV_R(28, MEM_ROOT_LIST);
    for (;;) {
        R(4) = R(30);
        R(3) = R(31) + 23968;
        BL(0x801D3B34u, hle_fn_801D56C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
        R(0) = gm_u32(R(3) + 24);
        if (CMPU(R(0), R(27)) > 0) continue;
        R(0) = gm_u32(R(3) + 28);
        if (CMPU(R(27), R(0)) < 0) {
            NV_R(31, 0);
            for (;;) {
                R(4) = R(31);
                R(3) = R(30) + 12;
                BL(0x801D3B04u, hle_fn_801D56C0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(31, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    break;
                }
                GM_LOOP();
                R(0) = gm_u32(R(3) + 24);
                if (CMPU(R(0), R(27)) > 0) continue;
                R(0) = gm_u32(R(3) + 28);
                if (CMPU(R(27), R(0)) < 0) {
                    NV_R(29, 0);
                    for (;;) {
                        R(4) = R(29);
                        R(3) = R(31) + 12;
                        BL(0x801D3AD4u, hle_fn_801D56C0);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        NV_R(29, R(3));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0;
                            break;
                        }
                        GM_LOOP();
                        R(0) = gm_u32(R(3) + 24);
                        if (CMPU(R(0), R(27)) > 0) continue;
                        R(0) = gm_u32(R(3) + 28);
                        if (CMPU(R(27), R(0)) < 0) {
                            R(4) = R(27);
                            R(3) = R(3) + 12;
                            BL(0x801D3AB4u, hle_FindContainHeap_);
                            if (CMPS(R(3), 0) == 0) R(3) = R(29);
                            break;
                        }
                    }
                    if (CMPS(R(3), 0) == 0) R(3) = R(31);
                    break;
                }
            }
            if (CMPS(R(3), 0) == 0) R(3) = R(30);
            break;
        }
    }
    if (CMPS(R(3), 0) != 0) NV_R(28, R(3) + 12);
    R(3) = R(28);
    R(4) = R(27);
    BL(0x801D3B5Cu, hle_fn_801D55E0);
    R(3) = MEM_ROOT_MUTEX;
    BL(0x801D3B68u, OSUnlockMutex_801B2F40);
    R(11) = R(1) + 32;
}

/* 0x801D3B80: MEMiFinalizeHeap(heap) (by use): the heap taken out of its parent's list (or the root list),
   its signature cleared */
static void mem_finalize_heap(GM_CTX) {
    I2_FN(0x801D3B80u);
    R(4) = GM_HA(MEM_ROOT_MUTEX);
    NV_R(27, R(3));
    R(3) = MEM_ROOT_MUTEX;
    BL(0x801D3BA4u, OSLockMutex_801B2E60);
    NV_R(31, GM_HA(MEM_ROOT_MUTEX));
    NV_R(30, 0);
    NV_R(28, MEM_ROOT_LIST);
    for (;;) {
        R(4) = R(30);
        R(3) = R(31) + 23968;
        BL(0x801D3C98u, hle_fn_801D56C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
        R(0) = gm_u32(R(3) + 24);
        if (CMPU(R(0), R(27)) > 0) continue;
        R(0) = gm_u32(R(3) + 28);
        if (CMPU(R(27), R(0)) < 0) {
            NV_R(31, 0);
            for (;;) {
                R(4) = R(31);
                R(3) = R(30) + 12;
                BL(0x801D3C68u, hle_fn_801D56C0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(31, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    break;
                }
                GM_LOOP();
                R(0) = gm_u32(R(3) + 24);
                if (CMPU(R(0), R(27)) > 0) continue;
                R(0) = gm_u32(R(3) + 28);
                if (CMPU(R(27), R(0)) < 0) {
                    NV_R(29, 0);
                    for (;;) {
                        R(4) = R(29);
                        R(3) = R(31) + 12;
                        BL(0x801D3C38u, hle_fn_801D56C0);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        NV_R(29, R(3));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0;
                            break;
                        }
                        GM_LOOP();
                        R(0) = gm_u32(R(3) + 24);
                        if (CMPU(R(0), R(27)) > 0) continue;
                        R(0) = gm_u32(R(3) + 28);
                        if (CMPU(R(27), R(0)) < 0) {
                            R(4) = R(27);
                            R(3) = R(3) + 12;
                            BL(0x801D3C18u, hle_FindContainHeap_);
                            if (CMPS(R(3), 0) == 0) R(3) = R(29);
                            break;
                        }
                    }
                    if (CMPS(R(3), 0) == 0) R(3) = R(31);
                    break;
                }
            }
            if (CMPS(R(3), 0) == 0) R(3) = R(30);
            break;
        }
    }
    if (CMPS(R(3), 0) != 0) NV_R(28, R(3) + 12);
    R(3) = R(28);
    R(4) = R(27);
    BL(0x801D3CC0u, hle_fn_801D5650);
    R(3) = MEM_ROOT_MUTEX;
    BL(0x801D3CCCu, OSUnlockMutex_801B2F40);
    R(0) = 0;
    gm_set_u32(R(27) + 0, R(0));
    R(11) = R(1) + 32;
}

/* 0x801D3CF0: MEMFindContainHeap(block) (by use): FindContainHeap_ over the root list */
static void mem_find_contain_heap(GM_CTX) {
    I2_FN(0x801D3CF0u);
    NV_R(31, GM_HA(MEM_ROOT_LIST));
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {
        R(4) = R(29);
        R(3) = MEM_ROOT_LIST;
        BL(0x801D3E00u, hle_fn_801D56C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(29, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
        R(0) = gm_u32(R(3) + 24);
        if (CMPU(R(0), R(28)) > 0) continue;
        R(0) = gm_u32(R(3) + 28);
        if (CMPU(R(28), R(0)) < 0) break;
    }
    NV_R(30, 0);
    for (;;) {
        R(4) = R(30);
        R(3) = R(29) + 12;
        BL(0x801D3DD0u, hle_fn_801D56C0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
        R(0) = gm_u32(R(3) + 24);
        if (CMPU(R(0), R(28)) > 0) continue;
        R(0) = gm_u32(R(3) + 28);
        if (CMPU(R(28), R(0)) < 0) {
            NV_R(31, 0);
            for (;;) {
                R(4) = R(31);
                R(3) = R(30) + 12;
                BL(0x801D3DA0u, hle_fn_801D56C0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(31, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    break;
                }
                GM_LOOP();
                R(0) = gm_u32(R(3) + 24);
                if (CMPU(R(0), R(28)) > 0) continue;
                R(0) = gm_u32(R(3) + 28);
                if (CMPU(R(28), R(0)) < 0) {
                    R(4) = R(28);
                    R(3) = R(3) + 12;
                    BL(0x801D3D80u, hle_FindContainHeap_);
                    if (CMPS(R(3), 0) == 0) R(3) = R(31);
                    break;
                }
            }
            if (CMPS(R(3), 0) == 0) R(3) = R(30);
            break;
        }
    }
    if (CMPS(R(3), 0) == 0) R(3) = R(29);
}

/* 0x801D3E30: AllocUsedBlockFromFreeBlock_ (by use): a used block cut out of a free block (front and back
   remainders kept free when 20 bytes or more), optionally zero-filled, linked into the used list */
static void mem_alloc_used_block_from_free_block(GM_CTX) {
    I2_FN(0x801D3E30u);
    R(8) = gm_u32(R(4) + 8);
    NV_R(30, R(6) + R(5));
    R(6) = gm_u16(R(4) + 2);
    NV_R(29, R(5) - 16);
    R(0) = gm_u32(R(4) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
    R(9) = rotl32(R(6), 24) & 0x7Fu;
    R(10) = gm_u32(R(4) + 12);
    R(6) = R(4) + R(0);
    NV_R(27, R(5));
    NV_R(26, R(3));
    NV_R(28, R(7));
    NV_R(31, R(29));
    R(5) = R(4) - R(9);
    R(6) = R(6) + 16;
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(3) + 0, R(10));
    } else {
        gm_set_u32(R(8) + 12, R(10));
    }
    if (CMPS(R(10), 0) == 0) {
        gm_set_u32(R(3) + 4, R(8));
    } else {
        gm_set_u32(R(10) + 8, R(8));
    }
    R(0) = R(29) - R(5);
    if (CMPU(R(0), 0x14u) < 0) {
        NV_R(31, R(5));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
        int go1 = 0;
        if (!CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            R(0) = gm_u16(R(3) + 18);
            R(0) = rotl32(R(0), 31) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                go1 = 1;
            } else {
                NV_R(31, R(5));
            }
        }
        if (go1) {
            R(0) = 18002;
            gm_set_u16(R(5) + 0, R(0));
            R(4) = 0;
            cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
            gm_set_u16(R(5) + 2, R(4));
            R(0) = R(5) + 16;
            R(0) = R(29) - R(0);
            gm_set_u32(R(5) + 4, R(0));
            gm_set_u32(R(5) + 12, R(4));
            gm_set_u32(R(5) + 8, R(8));
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(3) + 0);
                gm_set_u32(R(3) + 0, R(5));
            } else {
                R(4) = gm_u32(R(8) + 12);
                gm_set_u32(R(8) + 12, R(5));
            }
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            gm_set_u32(R(5) + 12, R(4));
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(3) + 4, R(5));
            } else {
                gm_set_u32(R(4) + 8, R(5));
            }
            R(8) = R(5);
        }
    }
    R(0) = R(6) - R(30);
    if (CMPU(R(0), 0x14u) < 0) {
        NV_R(30, R(6));
    } else {
        cr_cmp_u(ctx, 0, R(7), 0x1u);
        int go2 = 0;
        if (!CR_BIT(ctx, 2)) {
            go2 = 1;
        } else {
            R(0) = gm_u16(R(3) + 18);
            R(0) = rotl32(R(0), 31) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                go2 = 1;
            } else {
                NV_R(30, R(6));
            }
        }
        if (go2) {
            R(0) = 18002;
            gm_set_u16(R(30) + 0, R(0));
            R(4) = 0;
            cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
            gm_set_u16(R(30) + 2, R(4));
            R(0) = R(30) + 16;
            R(0) = R(6) - R(0);
            gm_set_u32(R(30) + 4, R(0));
            gm_set_u32(R(30) + 12, R(4));
            gm_set_u32(R(30) + 8, R(8));
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(3) + 0);
                gm_set_u32(R(3) + 0, R(30));
            } else {
                R(4) = gm_u32(R(8) + 12);
                gm_set_u32(R(8) + 12, R(30));
            }
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            gm_set_u32(R(30) + 12, R(4));
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(3) + 4, R(30));
            } else {
                gm_set_u32(R(4) + 8, R(30));
            }
        }
    }
    R(0) = gm_u32(R(3) - 4);
    R(5) = R(30) - R(31);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x801D3FC4u, memset_800046B4);
    }
    R(5) = 0;
    R(4) = R(29) + 16;
    R(3) = R(5);
    R(6) = 21828;
    R(4) = R(30) - R(4);
    R(0) = R(29) - R(31);
    R(3) = (rotl32(R(28), 15) & 0x8000u) | (R(3) & ~0x8000u);
    gm_set_u16(R(29) + 0, R(6));
    R(3) = (rotl32(R(0), 8) & 0x7F00u) | (R(3) & ~0x7F00u);
    gm_set_u32(R(29) + 4, R(4));
    gm_set_u32(R(29) + 8, R(5));
    gm_set_u32(R(29) + 12, R(5));
    gm_set_u16(R(29) + 2, R(3));
    R(0) = gm_u16(R(26) + 16);
    R(3) = (rotl32(R(0), 0) & 0xFFu) | (R(3) & ~0xFFu);
    gm_set_u16(R(29) + 2, R(3));
    R(4) = gm_u32(R(26) + 12);
    gm_set_u32(R(29) + 8, R(4));
    if (CMPS(R(4), 0) == 0) {
        R(3) = gm_u32(R(26) + 8);
        gm_set_u32(R(26) + 8, R(29));
    } else {
        R(3) = gm_u32(R(4) + 12);
        gm_set_u32(R(4) + 12, R(29));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(R(29) + 12, R(3));
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(26) + 12, R(29));
    } else {
        gm_set_u32(R(3) + 8, R(29));
    }
    R(11) = R(1) + 32;
    R(3) = R(27);
}

/* 0x801D4060: AllocFromHead_ (by use): the first (or best, by the heap's mode) free block that fits, from the
   front */
static void mem_alloc_from_head(GM_CTX) {
    I2_FN(0x801D4060u);
    R(3) = R(3) + 60;
    R(6) = R(4);
    R(0) = R(5) - 1;
    R(9) = ~(R(0) | R(0));
    NV_R(31, 0);
    NV_R(30, 0 - 1);
    NV_R(29, 0);
    R(7) = gm_u16(R(3) + 18);
    R(12) = gm_u32(R(3) + 0);
    R(0) = R(7) & 0x1u;
    R(0) = cntlzw(R(0));
    R(11) = rotl32(R(0), 27) & 0x7FFFFFFu;
    for (;;) {
        if (CMPS(R(12), 0) == 0) break;
        GM_LOOP();
        R(8) = R(12) + 16;
        R(10) = gm_u32(R(12) + 4);
        R(7) = R(5) + R(8);
        R(0) = R(7) - 1;
        R(7) = R(9) &R(0);
        R(0) = R(7) - R(8);
        R(0) = R(4) + R(0);
        if (CMPU(R(10), R(0)) >= 0) {
            if (CMPU(R(30), R(10)) > 0) {
                cr_cmp_s(ctx, 0, (int32_t)R(11), 0);
                NV_R(31, R(12));
                NV_R(30, R(10));
                NV_R(29, R(7));
                if (!CR_BIT(ctx, 2)) break;
                if (CMPU(R(10), R(4)) == 0) break;
            }
        }
        R(12) = gm_u32(R(12) + 12);
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = 0;
    } else {
        R(4) = R(31);
        R(5) = R(29);
        R(7) = 0;
        BL(0x801D4118u, hle_fn_801D3E30);
    }
}

/* 0x801D4140: AllocFromTail_ (by use): the same from the back */
static void mem_alloc_from_tail(GM_CTX) {
    I2_FN(0x801D4140u);
    R(3) = R(3) + 60;
    R(6) = R(4);
    R(0) = R(5) - 1;
    R(8) = ~(R(0) | R(0));
    R(12) = 0;
    NV_R(31, 0 - 1);
    R(5) = gm_u16(R(3) + 18);
    R(11) = gm_u32(R(3) + 4);
    R(0) = R(5) & 0x1u;
    R(5) = 0;
    R(0) = cntlzw(R(0));
    R(10) = rotl32(R(0), 27) & 0x7FFFFFFu;
    for (;;) {
        if (CMPS(R(11), 0) == 0) break;
        GM_LOOP();
        R(9) = gm_u32(R(11) + 4);
        R(7) = R(11) + 16;
        R(0) = R(9) + R(7);
        R(0) = R(0) - R(4);
        NV_R(30, R(8) &R(0));
        R(0) = R(30) - R(7);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 0)) {
            if (CMPU(R(31), R(9)) > 0) {
                cr_cmp_s(ctx, 0, (int32_t)R(10), 0);
                R(12) = R(11);
                NV_R(31, R(9));
                R(5) = R(30);
                if (!CR_BIT(ctx, 2)) break;
                if (CMPU(R(9), R(4)) == 0) break;
            }
        }
        R(11) = gm_u32(R(11) + 8);
    }
    if (CMPS(R(12), 0) == 0) {
        R(3) = 0;
    } else {
        R(4) = R(12);
        R(7) = 1;
        BL(0x801D41E8u, hle_fn_801D3E30);
    }
}

/* 0x801D4210: RecycleRegion_ (by use): a region given back to the free list, sorted by address, merged with
   its neighbours */
static void mem_recycle_region(GM_CTX) {
    GM_FN(0x801D4210u);   /* (no LR saved: r0 stays as the body leaves it) */
    R(8) = 0;
    R(5) = gm_u32(R(4) + 0);
    R(0) = gm_u32(R(4) + 4);
    gm_set_u32(R(1) + 8, R(5));
    R(6) = gm_u32(R(3) + 0);
    gm_set_u32(R(1) + 12, R(0));
    for (;;) {
        if (CMPS(R(6), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(4) + 0);
        if (CMPU(R(6), R(0)) >= 0) {
            R(0) = gm_u32(R(4) + 4);
            if (CMPU(R(6), R(0)) == 0) {
                R(0) = gm_u32(R(6) + 4);
                R(7) = gm_u32(R(6) + 8);
                R(5) = R(6) + R(0);
                R(6) = gm_u32(R(6) + 12);
                R(0) = R(5) + 16;
                cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
                gm_set_u32(R(1) + 12, R(0));
                if (CR_BIT(ctx, 2)) {
                    gm_set_u32(R(3) + 0, R(6));
                } else {
                    gm_set_u32(R(7) + 12, R(6));
                }
                if (CMPS(R(6), 0) == 0) {
                    gm_set_u32(R(3) + 4, R(7));
                } else {
                    gm_set_u32(R(6) + 8, R(7));
                }
            }
            break;
        }
        R(8) = R(6);
        R(6) = gm_u32(R(6) + 12);
    }
    if (CMPS(R(8), 0) != 0) {
        R(5) = gm_u32(R(8) + 4);
        R(0) = gm_u32(R(4) + 0);
        R(4) = R(8) + R(5);
        R(4) = R(4) + 16;
        if (CMPU(R(4), R(0)) == 0) {
            R(5) = gm_u32(R(8) + 8);
            gm_set_u32(R(1) + 8, R(8));
            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
            R(4) = gm_u32(R(8) + 12);
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(3) + 0, R(4));
            } else {
                gm_set_u32(R(5) + 12, R(4));
            }
            if (CMPS(R(4), 0) == 0) {
                gm_set_u32(R(3) + 4, R(5));
            } else {
                gm_set_u32(R(4) + 8, R(5));
            }
            R(8) = R(5);
        }
    }
    R(6) = gm_u32(R(1) + 12);
    R(5) = gm_u32(R(1) + 8);
    R(0) = R(6) - R(5);
    if (CMPU(R(0), 0x10u) >= 0) {
        R(0) = 18002;
        gm_set_u16(R(5) + 0, R(0));
        R(4) = 0;
        cr_cmp_s(ctx, 0, (int32_t)R(8), 0);
        gm_set_u16(R(5) + 2, R(4));
        R(0) = R(5) + 16;
        R(0) = R(6) - R(0);
        gm_set_u32(R(5) + 4, R(0));
        gm_set_u32(R(5) + 12, R(4));
        gm_set_u32(R(5) + 8, R(8));
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(3) + 0);
            gm_set_u32(R(3) + 0, R(5));
        } else {
            R(4) = gm_u32(R(8) + 12);
            gm_set_u32(R(8) + 12, R(5));
        }
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        gm_set_u32(R(5) + 12, R(4));
        if (CR_BIT(ctx, 2)) {
            gm_set_u32(R(3) + 4, R(5));
        } else {
            gm_set_u32(R(4) + 8, R(5));
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x801D4380: MEMCreateExpHeapEx(start, size, opt) (by use): 'EXPH', one free block over the whole heap; 0 if
   under 100 bytes */
static void mem_create_exp_heap_ex(GM_CTX) {
    I2_FN(0x801D4380u);
    R(4) = R(4) + R(3);
    R(0) = R(3) + 3;
    R(6) = R(4) & 0xFFFFFFFCu;
    NV_R(31, R(0) & 0xFFFFFFFCu);
    if (CMPU(R(31), R(6)) <= 0) {
        R(0) = R(6) - R(31);
        if (CMPU(R(0), 0x64u) >= 0) {
            R(4) = 0x45580000u;
            R(7) = R(5);
            R(3) = R(31);
            R(5) = R(31) + 80;
            R(4) = R(4) + 20552;
            BL(0x801D43D4u, hle_fn_801D39C0);
            R(5) = 0;
            gm_set_u16(R(31) + 76, R(5));
            R(4) = 18002;
            R(3) = R(31);
            gm_set_u16(R(31) + 78, R(5));
            R(6) = gm_u32(R(31) + 24);
            R(7) = gm_u32(R(31) + 28);
            R(0) = R(6) + 16;
            gm_set_u16(R(6) + 0, R(4));
            R(0) = R(7) - R(0);
            gm_set_u16(R(6) + 2, R(5));
            gm_set_u32(R(6) + 4, R(0));
            gm_set_u32(R(6) + 8, R(5));
            gm_set_u32(R(6) + 12, R(5));
            gm_set_u32(R(31) + 60, R(6));
            gm_set_u32(R(31) + 64, R(6));
            gm_set_u32(R(31) + 68, R(5));
            gm_set_u32(R(31) + 72, R(5));
            return;
        }
    }
    R(3) = 0;
}

/* 0x801D4460: MEMAllocFromExpHeapEx(heap, size, align): from the head (align >= 0) or the tail (align < 0);
   under the heap's lock */
static void mem_alloc_from_exp_heap_ex(GM_CTX) {
    I2_FN(0x801D4460u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) NV_R(30, 1);
    R(0) = gm_u32(R(3) + 56);
    R(4) = R(30) + 3;
    NV_R(30, R(4) & 0xFFFFFFFCu);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 32;
        BL(0x801D44ACu, OSLockMutex_801B2E60);
    }
    if (CMPS(R(31), 0) < 0) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = (uint32_t)-(int32_t)R(31);
        BL(0x801D44D8u, hle_fn_801D4140);
    } else {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x801D44C4u, hle_fn_801D4060);
    }
    R(0) = gm_u32(R(29) + 56);
    NV_R(31, R(3));
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29) + 32;
        BL(0x801D44F0u, OSUnlockMutex_801B2F40);
    }
    R(3) = R(31);
}

/* 0x801D4510: MEMResizeForMBlockExpHeap(heap, block, size) (by use): grows into the next free block or
   shrinks; the new size, 0 if it cannot */
static void mem_resize_for_mblock_exp_heap(GM_CTX) {
    I2_FN(0x801D4510u);
    R(5) = R(5) + 3;
    R(0) = gm_u32(R(4) - 12);
    NV_R(29, R(5) & 0xFFFFFFFCu);
    NV_R(30, R(4) - 16);
    cr_cmp_u(ctx, 0, R(29), R(0));
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(31, R(3) + 60);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 56);
        R(0) = R(0) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 32;
            BL(0x801D4564u, OSLockMutex_801B2E60);
        }
        NV_R(26, gm_u32(R(30) + 4));
        if (CMPU(R(29), R(26)) <= 0) {
            R(3) = R(30) + R(26);
            R(4) = R(29) + R(28);
            R(0) = R(3) + 16;
            gm_set_u32(R(1) + 8, R(4));
            R(3) = R(31);
            R(4) = R(1) + 8;
            gm_set_u32(R(1) + 12, R(0));
            gm_set_u32(R(30) + 4, R(29));
            BL(0x801D46D0u, hle_fn_801D4210);
            if (CMPS(R(3), 0) == 0) gm_set_u32(R(30) + 4, R(26));
        } else {
            R(3) = R(30) + R(26);
            R(7) = gm_u32(R(31) + 0);
            R(0) = R(3) + 16;
            for (;;) {
                if (CMPS(R(7), 0) == 0) break;
                GM_LOOP();
                if (CMPU(R(7), R(0)) == 0) break;
                R(7) = gm_u32(R(7) + 12);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
            int go1 = 0;
            if (CR_BIT(ctx, 2)) {
                go1 = 1;
            } else {
                R(4) = gm_u32(R(7) + 4);
                R(3) = R(26) + R(4);
                R(0) = R(3) + 16;
                if (CMPU(R(29), R(0)) <= 0) {
                    R(5) = gm_u32(R(7) + 8);
                    R(3) = R(7) + R(4);
                    R(0) = gm_u16(R(7) + 2);
                    R(6) = R(3) + 16;
                    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                    R(4) = gm_u32(R(7) + 12);
                    R(0) = rotl32(R(0), 24) & 0x7Fu;
                    R(3) = R(7) - R(0);
                    if (CR_BIT(ctx, 2)) {
                        gm_set_u32(R(31) + 0, R(4));
                    } else {
                        gm_set_u32(R(5) + 12, R(4));
                    }
                    if (CMPS(R(4), 0) == 0) {
                        gm_set_u32(R(31) + 4, R(5));
                    } else {
                        gm_set_u32(R(4) + 8, R(5));
                    }
                    R(7) = R(29) + R(28);
                    R(0) = R(6) - R(7);
                    if (CMPU(R(0), 0x10u) < 0) R(7) = R(6);
                    R(0) = R(6) - R(7);
                    R(4) = R(7) - R(28);
                    cr_cmp_u(ctx, 0, R(0), 0x10u);
                    gm_set_u32(R(30) + 4, R(4));
                    if (!CR_BIT(ctx, 0)) {
                        R(0) = 18002;
                        gm_set_u16(R(7) + 0, R(0));
                        R(4) = 0;
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                        gm_set_u16(R(7) + 2, R(4));
                        R(0) = R(7) + 16;
                        R(0) = R(6) - R(0);
                        gm_set_u32(R(7) + 4, R(0));
                        gm_set_u32(R(7) + 12, R(4));
                        gm_set_u32(R(7) + 8, R(5));
                        if (CR_BIT(ctx, 2)) {
                            R(4) = gm_u32(R(31) + 0);
                            gm_set_u32(R(31) + 0, R(7));
                        } else {
                            R(4) = gm_u32(R(5) + 12);
                            gm_set_u32(R(5) + 12, R(7));
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                        gm_set_u32(R(7) + 12, R(4));
                        if (CR_BIT(ctx, 2)) {
                            gm_set_u32(R(31) + 4, R(7));
                        } else {
                            gm_set_u32(R(4) + 8, R(7));
                        }
                    }
                    R(0) = gm_u32(R(27) + 56);
                    R(5) = R(7) - R(3);
                    R(0) = R(0) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 0;
                        BL(0x801D46A8u, memset_800046B4);
                    }
                } else {
                    go1 = 1;
                }
            }
            if (go1) {
                R(0) = gm_u32(R(27) + 56);
                R(0) = R(0) & 0x4u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(27) + 32;
                    BL(0x801D45C4u, OSUnlockMutex_801B2F40);
                }
                R(3) = 0;
                R(11) = R(1) + 48;
                return;
            }
        }
        R(0) = gm_u32(R(27) + 56);
        R(0) = R(0) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(27) + 32;
            BL(0x801D46F0u, OSUnlockMutex_801B2F40);
        }
        R(3) = gm_u32(R(30) + 4);
    } else {
        R(3) = R(29);
    }
    R(11) = R(1) + 48;
}

/* 0x801D4710: MEMFreeToExpHeap(heap, block) (by use): the block out of the used list, its region recycled */
static void mem_free_to_exp_heap(GM_CTX) {
    I2_FN(0x801D4710u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 56);
        R(0) = R(0) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 32;
            BL(0x801D4748u, OSLockMutex_801B2E60);
        }
        R(0) = gm_u16(R(31) - 14);
        R(6) = R(31) - 16;
        R(3) = R(30) + 60;
        R(0) = rotl32(R(0), 24) & 0x7Fu;
        R(0) = R(6) - R(0);
        gm_set_u32(R(1) + 8, R(0));
        R(0) = gm_u32(R(31) - 12);
        R(4) = R(6) + R(0);
        R(0) = R(4) + 16;
        gm_set_u32(R(1) + 12, R(0));
        R(5) = gm_u32(R(31) - 8);
        R(4) = gm_u32(R(31) - 4);
        if (CMPS(R(5), 0) == 0) {
            gm_set_u32(R(3) + 8, R(4));
        } else {
            gm_set_u32(R(5) + 12, R(4));
        }
        if (CMPS(R(4), 0) == 0) {
            gm_set_u32(R(3) + 12, R(5));
        } else {
            gm_set_u32(R(4) + 8, R(5));
        }
        R(4) = R(1) + 8;
        BL(0x801D47A8u, hle_fn_801D4210);
        R(0) = gm_u32(R(30) + 56);
        R(0) = R(0) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 32;
            BL(0x801D47BCu, OSUnlockMutex_801B2F40);
        }
    }
}

/* 0x801D47E0: MEMGetTotalFreeSizeForExpHeap(heap): the free blocks' sizes added up */
static void mem_get_total_free_size_for_exp_heap(GM_CTX) {
    I2_FN(0x801D47E0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 56);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 32;
        BL(0x801D4810u, OSLockMutex_801B2E60);
    }
    R(3) = gm_u32(R(30) + 60);
    for (;;) {
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(3) + 4);
        R(3) = gm_u32(R(3) + 12);
        NV_R(31, R(31) + R(0));
    }
    R(0) = gm_u32(R(30) + 56);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 32;
        BL(0x801D4840u, OSUnlockMutex_801B2F40);
    }
    R(3) = R(31);
}

/* 0x801D4860: MEMGetAllocatableSizeForExpHeapEx(heap, align) (by use): the biggest block that could be had at
   that alignment */
static void mem_get_allocatable_size_for_exp_heap_ex(GM_CTX) {
    I2_FN(0x801D4860u);
    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (uint32_t)(v_ >> 31); }
    NV_R(31, R(5) ^R(4));
    NV_R(31, R(31) - R(5));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 56);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 32;
        BL(0x801D489Cu, OSLockMutex_801B2E60);
    }
    R(0) = R(31) - 1;
    R(6) = gm_u32(R(30) + 60);
    R(4) = ~(R(0) | R(0));
    NV_R(29, 0);
    R(7) = 0 - 1;
    for (;;) {
        if (CMPS(R(6), 0) == 0) break;
        GM_LOOP();
        R(5) = R(6) + 16;
        R(0) = gm_u32(R(6) + 4);
        R(3) = R(31) + R(5);
        R(3) = R(3) - 1;
        R(0) = R(0) + R(5);
        R(3) = R(4) &R(3);
        if (CMPU(R(3), R(0)) < 0) {
            R(0) = R(0) - R(3);
            R(3) = R(3) - R(5);
            if (CMPU(R(29), R(0)) < 0) {
                NV_R(29, R(0));
                R(7) = R(3);
            } else if (CR_BIT(ctx, 2)) {
                if (CMPU(R(7), R(3)) > 0) {
                    NV_R(29, R(0));
                    R(7) = R(3);
                }
            }
        }
        R(6) = gm_u32(R(6) + 12);
    }
    R(0) = gm_u32(R(30) + 56);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 32;
        BL(0x801D4918u, OSUnlockMutex_801B2F40);
    }
    R(3) = R(29);
}

/* 0x801D4940: MEMUseMarginOfAlignmentForExpHeap(heap, on) (by use): attribute bit 0 of +78 set; the old one
   returned; interrupts off around it */
static void mem_use_margin_of_alignment_for_exp_heap(GM_CTX) {
    I2_FN(0x801D4940u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x801D4964u, OSDisableInterrupts_801B1140);
    R(0) = gm_u16(R(29) + 78);
    NV_R(31, R(0) & 0x1u);
    R(0) = (rotl32(R(30), 0) & 0x1u) | (R(0) & ~0x1u);
    gm_set_u16(R(29) + 78, R(0));
    BL(0x801D4978u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801D49A0: MEMSetGroupIDForExpHeap(heap, id) (by use): +76; the old one returned; interrupts off around it
   */
static void mem_set_group_id_for_exp_heap(GM_CTX) {
    I2_FN(0x801D49A0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x801D49C4u, OSDisableInterrupts_801B1140);
    NV_R(31, gm_u16(R(29) + 76));
    gm_set_u16(R(29) + 76, R(30));
    BL(0x801D49D0u, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801D49F0: MEMVisitAllocatedForExpHeap(heap, visitor, param) (by use): the visitor on every used block */
static void mem_visit_allocated_for_exp_heap(GM_CTX) {
    I2_FN(0x801D49F0u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 56);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 32;
        BL(0x801D4A2Cu, OSLockMutex_801B2E60);
    }
    NV_R(31, gm_u32(R(28) + 68));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(12) = R(29);
        R(3) = R(31) + 16;
        R(4) = R(28);
        R(5) = R(30);
        NV_R(31, gm_u32(R(31) + 12));
        ctx->ctr = R(12);
        { ctx->lr = 0x801D4A50u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(28) + 56);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28) + 32;
        BL(0x801D4A6Cu, OSUnlockMutex_801B2F40);
    }
}

/* 0x801D4A90: MEMGetSizeForMBlockExpHeap(block) (by use): its head's size */
static void mem_get_size_for_mblock_exp_heap(GM_CTX) {
    R(3) = gm_u32(R(3) - 12);
}

/* 0x801D4B80: MEMCreateFrmHeapEx(start, size, opt) (by use): 'FRMH', head = start, tail = end; 0 if under 72
   bytes */
static void mem_create_frm_heap_ex(GM_CTX) {
    I2_FN(0x801D4B80u);
    R(4) = R(4) + R(3);
    R(0) = R(3) + 3;
    R(6) = R(4) & 0xFFFFFFFCu;
    NV_R(31, R(0) & 0xFFFFFFFCu);
    if (CMPU(R(31), R(6)) <= 0) {
        R(0) = R(6) - R(31);
        if (CMPU(R(0), 0x48u) >= 0) {
            R(4) = 0x46520000u;
            R(7) = R(5);
            R(3) = R(31);
            R(5) = R(31) + 72;
            R(4) = R(4) + 19784;
            BL(0x801D4BD4u, hle_fn_801D39C0);
            R(3) = gm_u32(R(31) + 24);
            R(0) = 0;
            gm_set_u32(R(31) + 60, R(3));
            R(3) = R(31);
            R(4) = gm_u32(R(31) + 28);
            gm_set_u32(R(31) + 64, R(4));
            gm_set_u32(R(31) + 68, R(0));
            return;
        }
    }
    R(3) = 0;
}

/* 0x801D4C10: MEMDestroyFrmHeap(heap) (by use): MEMiFinalizeHeap, the heap returned */
static void mem_destroy_frm_heap(GM_CTX) {
    I2_FN(0x801D4C10u);
    NV_R(31, R(3));
    BL(0x801D4C28u, hle_fn_801D3B80);
    R(3) = R(31);
}

/* 0x801D4C40: MEMAllocFromFrmHeapEx(heap, size, align) (by use): from the head (align >= 0) or the tail
   (align < 0), zero-filled when the heap says so; 0 if it does not fit */
static void mem_alloc_from_frm_heap_ex(GM_CTX) {
    I2_FN(0x801D4C40u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(3));
    NV_R(30, R(4));
    NV_R(29, R(5));
    if (CR_BIT(ctx, 2)) NV_R(30, 1);
    R(0) = gm_u32(R(3) + 56);
    R(4) = R(30) + 3;
    NV_R(30, R(4) & 0xFFFFFFFCu);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 32;
        BL(0x801D4C8Cu, OSLockMutex_801B2E60);
    }
    if (CMPS(R(29), 0) < 0) {
        R(5) = gm_u32(R(31) + 64);
        { uint32_t a_ = R(29); R(0) = 0xFFFFFFFFu - a_; ctx->xer_ca = 0xFFFFFFFFu >= a_; }
        R(4) = ~(R(0) | R(0));
        R(0) = gm_u32(R(31) + 60);
        R(3) = R(5) - R(30);
        NV_R(29, R(4) &R(3));
        if (CMPU(R(29), R(0)) >= 0) {
            R(0) = gm_u32(R(31) + 56);
            R(5) = R(5) - R(29);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(29);
                R(4) = 0;
                BL(0x801D4D28u, memset_800046B4);
            }
            gm_set_u32(R(31) + 64, R(29));
        } else {
            NV_R(29, 0);
        }
    } else {
        R(3) = gm_u32(R(31) + 60);
        R(0) = R(29) - 1;
        R(5) = ~(R(0) | R(0));
        R(0) = gm_u32(R(31) + 64);
        R(4) = R(29) + R(3);
        R(4) = R(4) - 1;
        NV_R(29, R(5) &R(4));
        NV_R(30, R(30) + R(29));
        if (CMPU(R(30), R(0)) <= 0) {
            R(0) = gm_u32(R(31) + 56);
            R(5) = R(30) - R(3);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x801D4CDCu, memset_800046B4);
            }
            gm_set_u32(R(31) + 60, R(30));
        } else {
            NV_R(29, 0);
        }
    }
    R(0) = gm_u32(R(31) + 56);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 32;
        BL(0x801D4D40u, OSUnlockMutex_801B2F40);
    }
    R(3) = R(29);
}

/* 0x801D4D60: MEMFreeToFrmHeap(heap, mode) (by use): head (1), tail (2) or both back to where they started,
   the recorded states dropped with the head */
static void mem_free_to_frm_heap(GM_CTX) {
    I2_FN(0x801D4D60u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 56);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 32;
        BL(0x801D4D90u, OSLockMutex_801B2E60);
    }
    R(0) = R(31) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 24);
        R(0) = 0;
        gm_set_u32(R(30) + 60, R(3));
        gm_set_u32(R(30) + 68, R(0));
    }
    R(0) = R(31) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 68);
        for (;;) {
            if (CMPS(R(3), 0) == 0) break;
            GM_LOOP();
            R(0) = gm_u32(R(30) + 28);
            gm_set_u32(R(3) + 8, R(0));
            R(3) = gm_u32(R(3) + 12);
        }
        R(0) = gm_u32(R(30) + 28);
        gm_set_u32(R(30) + 64, R(0));
    }
    R(0) = gm_u32(R(30) + 56);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 32;
        BL(0x801D4DE8u, OSUnlockMutex_801B2F40);
    }
}

/* 0x801D4E00: MEMGetAllocatableSizeForFrmHeapEx(heap, align) (by use): tail - the aligned head, 0 if none;
   interrupts off around it */
static void mem_get_allocatable_size_for_frm_heap_ex(GM_CTX) {
    I2_FN(0x801D4E00u);
    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (uint32_t)(v_ >> 31); }
    NV_R(31, R(0) ^R(4));
    NV_R(31, R(31) - R(0));
    NV_R(30, R(3));
    BL(0x801D4E28u, OSDisableInterrupts_801B1140);
    R(0) = gm_u32(R(30) + 60);
    R(4) = R(31) - 1;
    R(5) = ~(R(4) | R(4));
    R(6) = gm_u32(R(30) + 64);
    R(4) = R(31) + R(0);
    R(0) = R(4) - 1;
    R(0) = R(5) &R(0);
    if (CMPU(R(0), R(6)) <= 0) {
        NV_R(31, R(6) - R(0));
    } else {
        NV_R(31, 0);
    }
    BL(0x801D4E5Cu, hle_OSRestoreInterrupts);
    R(3) = R(31);
}

/* 0x801D4E80: MEMRecordStateForFrmHeap(heap, id) (by use): a state record (id, head, tail, the previous one)
   allocated from the head */
static void mem_record_state_for_frm_heap(GM_CTX) {
    I2_FN(0x801D4E80u);
    R(0) = gm_u32(R(3) + 56);
    NV_R(27, R(3));
    NV_R(28, R(4));
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 32;
        BL(0x801D4EB0u, OSLockMutex_801B2E60);
    }
    NV_R(29, gm_u32(R(27) + 60));
    R(0) = gm_u32(R(27) + 64);
    R(3) = R(29) + 3;
    NV_R(31, R(3) & 0xFFFFFFFCu);
    NV_R(30, R(31) + 16);
    if (CMPU(R(30), R(0)) <= 0) {
        R(0) = gm_u32(R(27) + 56);
        R(5) = R(30) - R(29);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x801D4EF0u, memset_800046B4);
        }
        gm_set_u32(R(27) + 60, R(30));
    } else {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) != 0) {
        gm_set_u32(R(31) + 0, R(28));
        NV_R(30, 1);
        gm_set_u32(R(31) + 4, R(29));
        R(0) = gm_u32(R(27) + 64);
        gm_set_u32(R(31) + 8, R(0));
        R(0) = gm_u32(R(27) + 68);
        gm_set_u32(R(31) + 12, R(0));
        gm_set_u32(R(27) + 68, R(31));
    } else {
        NV_R(30, 0);
    }
    R(0) = gm_u32(R(27) + 56);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(27) + 32;
        BL(0x801D4F38u, OSUnlockMutex_801B2F40);
    }
    R(11) = R(1) + 32;
    R(3) = R(30);
}

/* 0x801D5020: MEMAdjustFrmHeap(heap) (by use): the heap's end cut back to its head when nothing is allocated
   from the tail; the size left */
static void mem_adjust_frm_heap(GM_CTX) {
    I2_FN(0x801D5020u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 56);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 32;
        BL(0x801D504Cu, OSLockMutex_801B2E60);
    }
    R(3) = gm_u32(R(30) + 64);
    R(0) = gm_u32(R(30) + 28);
    R(0) = R(0) - R(3);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 60);
        gm_set_u32(R(30) + 28, R(0));
        NV_R(31, R(0) - R(30));
        gm_set_u32(R(30) + 64, R(0));
    } else {
        NV_R(31, 0);
    }
    R(0) = gm_u32(R(30) + 56);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 32;
        BL(0x801D5088u, OSUnlockMutex_801B2F40);
    }
    R(3) = R(31);
}

/* 0x801D5180: MEMCreateUnitHeapEx(start, size, unitSize, align, opt) (by use): 'UNTH', the units linked into
   the free list; 0 if not one unit fits */
static void mem_create_unit_heap_ex(GM_CTX) {
    I2_FN(0x801D5180u);
    R(8) = R(3) + 3;
    R(0) = R(4) + R(3);
    NV_R(31, R(8) & 0xFFFFFFFCu);
    R(8) = R(0) & 0xFFFFFFFCu;
    R(0) = R(31) - R(8);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 1)) {
        NV_R(30, R(31) + 60);
        R(0) = R(6) - 1;
        R(3) = R(30) + R(6);
        R(4) = R(6) + R(5);
        R(5) = ~(R(0) | R(0));
        R(0) = R(3) + 7;
        R(3) = R(4) - 1;
        NV_R(28, R(5) &R(0));
        R(0) = R(28) - R(8);
        CR0(ctx, R(0));
        NV_R(27, R(5) &R(3));
        if (!CR_BIT(ctx, 1)) {
            R(0) = R(8) - R(28);
            NV_R(29, divwu(R(0), R(27)));
            CR0(ctx, R(29));
            if (!CR_BIT(ctx, 2)) {
                R(0) = (int32_t)R(29) * (int32_t)R(27);
                R(4) = 0x554E0000u;
                R(3) = R(31);
                R(5) = R(28);
                R(4) = R(4) + 21576;
                R(6) = R(0) + R(28);
                BL(0x801D5218u, hle_fn_801D39C0);
                R(3) = R(29) - 1;
                gm_set_u32(R(30) + 0, R(28));
                cr_cmp_u(ctx, 0, R(3), 0x0u);
                gm_set_u32(R(30) + 4, R(27));
                if (CR_BIT(ctx, 1)) {
                    R(0) = rotl32(R(3), 29) & 0x1FFFFFFFu;
                    CR0(ctx, R(0));
                    ctx->ctr = R(0);
                    if (!CR_BIT(ctx, 2)) {
                        for (;;) {
                            R(0) = R(27) + R(28);
                            gm_set_u32(R(28) + 0, R(0));
                            NV_R(28, R(0));
                            R(0) = R(27) + R(0);
                            gm_set_u32(R(28) + 0, R(0));
                            NV_R(28, R(0));
                            R(0) = R(27) + R(0);
                            gm_set_u32(R(28) + 0, R(0));
                            NV_R(28, R(0));
                            R(0) = R(27) + R(0);
                            gm_set_u32(R(28) + 0, R(0));
                            NV_R(28, R(0));
                            R(0) = R(27) + R(0);
                            gm_set_u32(R(28) + 0, R(0));
                            NV_R(28, R(0));
                            R(0) = R(27) + R(0);
                            gm_set_u32(R(28) + 0, R(0));
                            NV_R(28, R(0));
                            R(0) = R(27) + R(0);
                            gm_set_u32(R(28) + 0, R(0));
                            NV_R(28, R(0));
                            R(0) = R(27) + R(0);
                            gm_set_u32(R(28) + 0, R(0));
                            NV_R(28, R(0));
                            ctx->ctr--;
                            if (ctx->ctr == 0) break;
                            GM_LOOP();
                        }
                        R(3) = R(3) & 0x7u;
                        CR0(ctx, R(3));
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 0;
                            gm_set_u32(R(28) + 0, R(0));
                            R(3) = R(31);
                            R(11) = R(1) + 32;
                            return;
                        }
                    }
                    ctx->ctr = R(3);
                    for (;;) {
                        R(0) = R(27) + R(28);
                        gm_set_u32(R(28) + 0, R(0));
                        NV_R(28, R(0));
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(0) = 0;
                            gm_set_u32(R(28) + 0, R(0));
                            R(3) = R(31);
                            R(11) = R(1) + 32;
                            return;
                        }
                        GM_LOOP();
                    }
                }
                R(0) = 0;
                gm_set_u32(R(28) + 0, R(0));
                R(3) = R(31);
            } else {
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 32;
}

/* 0x801D5310: MEMAllocFromUnitHeap(heap) (by use): the free list's first unit, zero-filled when the heap says
   so */
static void mem_alloc_from_unit_heap(GM_CTX) {
    I2_FN(0x801D5310u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 56);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 32;
        BL(0x801D533Cu, OSLockMutex_801B2E60);
    }
    NV_R(31, gm_u32(R(30) + 60));
    if (CMPS(R(31), 0) != 0) {
        R(0) = gm_u32(R(31) + 0);
        gm_set_u32(R(30) + 60, R(0));
    }
    R(0) = gm_u32(R(30) + 56);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 32;
        BL(0x801D5364u, OSUnlockMutex_801B2F40);
    }
    if (CMPS(R(31), 0) != 0) {
        R(0) = gm_u32(R(30) + 56);
        R(5) = gm_u32(R(30) + 64);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x801D5388u, memset_800046B4);
        }
    }
    R(3) = R(31);
}

/* 0x801D53B0: MEMFreeToUnitHeap(heap, block) (by use): the unit back at the free list's front */
static void mem_free_to_unit_heap(GM_CTX) {
    I2_FN(0x801D53B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 56);
        R(0) = R(0) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 32;
            BL(0x801D53E8u, OSLockMutex_801B2E60);
        }
        R(0) = gm_u32(R(30) + 60);
        gm_set_u32(R(31) + 0, R(0));
        R(0) = gm_u32(R(30) + 56);
        gm_set_u32(R(30) + 60, R(31));
        R(0) = R(0) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 32;
            BL(0x801D5408u, OSUnlockMutex_801B2F40);
        }
    }
}

/* 0x801D54A0: MEMCalcHeapSizeForUnitHeap(unitSize, units, align) (by use): the units rounded to the
   alignment, the head and its alignment added */
static void mem_calc_heap_size_for_unit_heap(GM_CTX) {
    R(0) = R(5) - 1;
    R(3) = R(5) + R(3);
    R(6) = ~(R(0) | R(0));
    R(0) = R(3) - 1;
    R(0) = R(6) &R(0);
    R(0) = (int32_t)R(4) * (int32_t)R(0);
    R(3) = R(5) + R(0);
    R(3) = R(3) + 64;
}

/* 0x801D54D0: (by use) the expanded heap's allocator: MEMAllocFromExpHeapEx(heap, size, its alignment), a
   tail call */
static void mem_allocator_alloc_for_exp_heap(GM_CTX) {
    R(5) = R(3);
    R(3) = gm_u32(R(3) + 4);
    R(5) = gm_u32(R(5) + 8);
    hle_MEMAllocFromExpHeapEx(ctx, base);
}

/* 0x801D54E0: (by use) MEMFreeToExpHeap(heap, block), a tail call */
static void mem_allocator_free_for_exp_heap(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    hle_fn_801D4710(ctx, base);
}

/* 0x801D54F0: (by use) the frame heap's allocator: MEMAllocFromFrmHeapEx, a tail call */
static void mem_allocator_alloc_for_frm_heap(GM_CTX) {
    R(5) = R(3);
    R(3) = gm_u32(R(3) + 4);
    R(5) = gm_u32(R(5) + 8);
    hle_fn_801D4C40(ctx, base);
}

/* 0x801D5500: (by use) the frame heap's free: nothing */
static void mem_allocator_free_for_frm_heap(GM_CTX) {
}

/* 0x801D5540: MEMAllocFromAllocator(allocator, size): its function table's alloc, a tail call */
static void mem_alloc_from_allocator(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(5) + 0);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x801D5550: MEMFreeToAllocator(allocator, block) (by use): its function table's free, a tail call */
static void mem_free_to_allocator(GM_CTX) {
    R(5) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(5) + 4);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x801D5560: MEMInitAllocatorForExpHeap(allocator, heap, align): the expanded heap's function table, the
   heap, the alignment */
static void mem_init_allocator_for_exp_heap(GM_CTX) {
    R(6) = MEM_ALLOCATOR_FUNCS_EXP;
    R(0) = 0;
    gm_set_u32(R(3) + 0, R(6));
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(5));
    gm_set_u32(R(3) + 12, R(0));
}

/* 0x801D5580: MEMInitAllocatorForFrmHeap(allocator, heap, align) (by use): the same with the frame heap's
   table */
static void mem_init_allocator_for_frm_heap(GM_CTX) {
    R(6) = SALLOCATORFUNC__FRMHEAP;
    R(0) = 0;
    gm_set_u32(R(3) + 0, R(6));
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(5));
    gm_set_u32(R(3) + 12, R(0));
}

/* 0x801D55C0: MEMInitList(list, offset) (by use): empty, the link's offset in its objects */
static void mem_init_list(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 0, R(0));
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u16(R(3) + 8, R(0));
    gm_set_u16(R(3) + 10, R(4));
}

/* 0x801D55E0: MEMAppendListObject(list, object) (by use): at the end */
static void mem_append_list_object(GM_CTX) {
    R(0) = gm_u32(R(3) + 0);
    if (CMPS(R(0), 0) != 0) {
        R(6) = gm_u16(R(3) + 10);
        R(0) = 0;
        R(5) = gm_u32(R(3) + 4);
        { uint32_t ea_ = R(6) + R(4); st32(base, ea_, R(5)); R(6) = ea_; }
        gm_set_u32(R(6) + 4, R(0));
        R(5) = gm_u32(R(3) + 4);
        R(0) = gm_u16(R(3) + 10);
        R(5) = R(5) + R(0);
        gm_set_u32(R(5) + 4, R(4));
        R(5) = gm_u16(R(3) + 8);
        gm_set_u32(R(3) + 4, R(4));
        R(0) = R(5) + 1;
        gm_set_u16(R(3) + 8, R(0));
    } else {
        R(5) = gm_u16(R(3) + 10);
        R(0) = 0;
        R(5) = R(4) + R(5);
        gm_set_u32(R(5) + 4, R(0));
        gm_set_u32(R(5) + 0, R(0));
        R(5) = gm_u16(R(3) + 8);
        gm_set_u32(R(3) + 0, R(4));
        R(0) = R(5) + 1;
        gm_set_u32(R(3) + 4, R(4));
        gm_set_u16(R(3) + 8, R(0));
    }
}

/* 0x801D5650: MEMRemoveListObject(list, object) (by use) */
static void mem_remove_list_object(GM_CTX) {
    R(0) = gm_u16(R(3) + 10);
    R(6) = R(4) + R(0);
    R(4) = gm_u32(R(4) + R(0));
    if (CMPS(R(4), 0) != 0) {
        R(4) = R(4) + R(0);
        R(0) = gm_u32(R(6) + 4);
        gm_set_u32(R(4) + 4, R(0));
    } else {
        R(0) = gm_u32(R(6) + 4);
        gm_set_u32(R(3) + 0, R(0));
    }
    R(5) = gm_u32(R(6) + 4);
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u16(R(3) + 10);
        R(4) = gm_u32(R(6) + 0);
        gm_set_u32(R(5) + R(0), R(4));
    } else {
        R(0) = gm_u32(R(6) + 0);
        gm_set_u32(R(3) + 4, R(0));
    }
    R(0) = 0;
    gm_set_u32(R(6) + 0, R(0));
    gm_set_u32(R(6) + 4, R(0));
    R(4) = gm_u16(R(3) + 8);
    R(0) = R(4) - 1;
    gm_set_u16(R(3) + 8, R(0));
}

/* 0x801D56C0: MEMGetNextListObject(list, object) (by use): the first one for 0 */
static void mem_get_next_list_object(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u16(R(3) + 10);
        R(3) = R(4) + R(0);
        R(3) = gm_u32(R(3) + 4);
    } else {
        R(3) = gm_u32(R(3) + 0);
    }
}

/* 0x801D5800: DSPCheckInit (by use): whether DSPInit ran */
static void dsp_check_init(GM_CTX) {
    R(3) = gm_u32(DSP_INITIALIZED);
}

/* 0x801D5810: DSPAddTask(task) (by use): inserted by priority (interrupts off), state 0, flags 1; booted at
   once when it is the first */
static void dsp_add_task(GM_CTX) {
    I2_FN(0x801D5810u);
    NV_R(30, R(3));
    BL(0x801D582Cu, OSDisableInterrupts_801B1140);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x801D5838u, hle_fn_801D6100);
    R(0) = 0;
    gm_set_u32(R(30) + 0, R(0));
    R(0) = 1;
    R(3) = R(31);
    gm_set_u32(R(30) + 8, R(0));
    BL(0x801D5850u, hle_OSRestoreInterrupts);
    R(0) = gm_u32(DSP_FIRST_TASK);
    if (CMPU(R(30), R(0)) == 0) {
        R(3) = R(30);
        BL(0x801D5864u, hle___DSP_boot_task);
    }
    R(3) = R(30);
}

/* 0x801D5940: __DSP_debug_printf (by use): a variadic function that only spills its arguments (the floating
   ones when CR bit 6 says so) */
static void dsp_debug_printf(GM_CTX) {
    GM_FN(0x801D5940u);   /* (no LR saved: r0 stays as the body leaves it) */
    if (CR_BIT(ctx, 6)) {
        { uint32_t ea_ = (uint32_t)(R(1) + 40); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (uint32_t)(R(1) + 48); st64(base, ea_, ctx->f[2].u); }
        { uint32_t ea_ = (uint32_t)(R(1) + 56); st64(base, ea_, ctx->f[3].u); }
        { uint32_t ea_ = (uint32_t)(R(1) + 64); st64(base, ea_, ctx->f[4].u); }
        { uint32_t ea_ = (uint32_t)(R(1) + 72); st64(base, ea_, ctx->f[5].u); }
        { uint32_t ea_ = (uint32_t)(R(1) + 80); st64(base, ea_, ctx->f[6].u); }
        { uint32_t ea_ = (uint32_t)(R(1) + 88); st64(base, ea_, ctx->f[7].u); }
        { uint32_t ea_ = (uint32_t)(R(1) + 96); st64(base, ea_, ctx->f[8].u); }
    }
    gm_set_u32(R(1) + 8, R(3));
    gm_set_u32(R(1) + 12, R(4));
    gm_set_u32(R(1) + 16, R(5));
    gm_set_u32(R(1) + 20, R(6));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(8));
    gm_set_u32(R(1) + 32, R(9));
    gm_set_u32(R(1) + 36, R(10));
}

/* 0x801D5F70: __DSP_boot_task(task): waits for the ROM's mail, sends the task's IRAM / DRAM addresses,
   lengths and start vector (the mail goes to the port's DSP model, rt_audio.c), debug prints */
static void dsp_boot_task(GM_CTX) {
    I2_FN(0x801D5F70u);
    NV_R(31, STR_DSP_BOOTING_TASK);
    NV_R(30, R(3));
    for (;;) {
        BL(0x801D5F94u, hle_fn_801D56F0);
        if (CMPS(R(3), 0) != 0) break;
        GM_LOOP();
    }
    BL(0x801D5FA0u, hle_DSPReadMailFromDSP);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = DSP_MAIL_IRAM_MMEM;
    BL(0x801D5FB0u, hle_DSPSendMailToDSP);
    for (;;) {
        BL(0x801D5FB4u, hle_fn_801D56E0);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(30) + 12);
    BL(0x801D5FC4u, hle_DSPSendMailToDSP);
    for (;;) {
        BL(0x801D5FC8u, hle_fn_801D56E0);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
    }
    R(3) = DSP_MAIL_IRAM_DSP;
    BL(0x801D5FDCu, hle_DSPSendMailToDSP);
    for (;;) {
        BL(0x801D5FE0u, hle_fn_801D56E0);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(30) + 20);
    R(3) = R(0) & 0xFFFFu;
    BL(0x801D5FF4u, hle_DSPSendMailToDSP);
    for (;;) {
        BL(0x801D5FF8u, hle_fn_801D56E0);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
    }
    R(3) = DSP_MAIL_IRAM_LENGTH;
    BL(0x801D600Cu, hle_DSPSendMailToDSP);
    for (;;) {
        BL(0x801D6010u, hle_fn_801D56E0);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(30) + 16);
    BL(0x801D6020u, hle_DSPSendMailToDSP);
    for (;;) {
        BL(0x801D6024u, hle_fn_801D56E0);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
    }
    R(3) = DSP_MAIL_DRAM_LENGTH;
    BL(0x801D6038u, hle_DSPSendMailToDSP);
    for (;;) {
        BL(0x801D603Cu, hle_fn_801D56E0);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
    }
    R(3) = 0;
    BL(0x801D604Cu, hle_DSPSendMailToDSP);
    for (;;) {
        BL(0x801D6050u, hle_fn_801D56E0);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
    }
    R(3) = DSP_MAIL_START;
    BL(0x801D6064u, hle_DSPSendMailToDSP);
    for (;;) {
        BL(0x801D6068u, hle_fn_801D56E0);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
    }
    R(3) = gm_u16(R(30) + 36);
    BL(0x801D6078u, hle_DSPSendMailToDSP);
    for (;;) {
        BL(0x801D607Cu, hle_fn_801D56E0);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
    }
    R(4) = R(30);
    R(3) = STR_DSP_BOOTING_TASK;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801D6094u, hle_fn_801D5940);
    R(4) = gm_u32(R(30) + 12);
    R(3) = STR_DSP_IRAM_MMEM;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801D60A4u, hle_fn_801D5940);
    R(4) = gm_u32(R(30) + 20);
    R(3) = STR_DSP_IRAM_DSP;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801D60B4u, hle_fn_801D5940);
    R(4) = gm_u32(R(30) + 16);
    R(3) = STR_DSP_IRAM_LENGTH;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801D60C4u, hle_fn_801D5940);
    R(4) = gm_u32(R(30) + 28);
    R(3) = STR_DSP_DRAM_MMEM;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801D60D4u, hle_fn_801D5940);
    R(4) = gm_u16(R(30) + 36);
    R(3) = STR_DSP_START_VECTOR;
    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
    BL(0x801D60E4u, hle_fn_801D5940);
}

/* 0x801D6100: __DSP_insert_task(task) (by use): into the task list by priority (+4); the first, last and
   current task pointers kept */
static void dsp_insert_task(GM_CTX) {
    R(5) = gm_u32(DSP_FIRST_TASK);
    if (CMPS(R(5), 0) != 0) {
        for (;;) {
            if (CMPS(R(5), 0) == 0) break;
            GM_LOOP();
            R(4) = gm_u32(R(3) + 4);
            R(0) = gm_u32(R(5) + 4);
            if (CMPU(R(4), R(0)) < 0) {
                R(0) = gm_u32(R(5) + 60);
                gm_set_u32(R(3) + 60, R(0));
                gm_set_u32(R(5) + 60, R(3));
                R(4) = gm_u32(R(3) + 60);
                gm_set_u32(R(3) + 56, R(5));
                if (CMPS(R(4), 0) != 0) {
                    gm_set_u32(R(4) + 56, R(3));
                } else {
                    gm_set_u32(DSP_FIRST_TASK, R(3));
                }
                break;
            }
            R(5) = gm_u32(R(5) + 56);
        }
        if (CMPS(R(5), 0) == 0) {
            R(4) = gm_u32(DSP_LAST_TASK);
            R(0) = 0;
            gm_set_u32(R(4) + 56, R(3));
            gm_set_u32(R(3) + 56, R(0));
            R(0) = gm_u32(DSP_LAST_TASK);
            gm_set_u32(R(3) + 60, R(0));
            gm_set_u32(DSP_LAST_TASK, R(3));
        }
    } else {
        gm_set_u32(DSP_CURR_TASK, R(3));
        R(0) = 0;
        gm_set_u32(DSP_LAST_TASK, R(3));
        gm_set_u32(DSP_FIRST_TASK, R(3));
        gm_set_u32(R(3) + 60, R(0));
        gm_set_u32(R(3) + 56, R(0));
    }
}

/* 0x801D6230: ESP_InitLib: IOS_Open("/dev/es") once */
static void esp_init_lib(GM_CTX) {
    I2_FN(0x801D6230u);
    NV_R(31, 0);
    R(0) = gm_u32(__ESFD);
    if (CMPS(R(0), 0) < 0) {
        R(3) = STR_DEV_ES;
        R(4) = 0;
        BL(0x801D625Cu, hle_IOS_Open);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(__ESFD, R(3));
        if (CR_BIT(ctx, 0)) NV_R(31, R(3));
    }
    R(3) = R(31);
}

/* 0x801D6290: ESP_CloseLib: IOS_Close, the descriptor back to -1 */
static void esp_close_lib(GM_CTX) {
    I2_FN(0x801D6290u);
    R(4) = 0;
    R(3) = gm_u32(__ESFD);
    if (CMPS(R(3), 0) >= 0) {
        BL(0x801D62B0u, hle_IOS_Close);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0 - 1;
            gm_set_u32(__ESFD, R(0));
        }
    }
    R(3) = R(4);
}

/* 0x801D64A0: ESP_DiGetTicketView(view): ioctlv 0x14 into a 32-byte aligned stack frame */
static void esp_di_get_ticket_view(GM_CTX) {
    GM_LR_KEEP;   /* (the frame is aligned by the code itself: LR back as its epilogue leaves it) */
    R(11) = R(1) & 0x1Fu;
    R(12) = R(1);
    { uint32_t a_ = R(11); R(11) = 0xFFFFFEE0u - a_; ctx->xer_ca = 0xFFFFFEE0u >= a_; }
    { uint32_t ea_ = R(1) + R(11); st32(base, ea_, R(1)); R(1) = ea_; }
    R(0) = ctx->lr;
    gm_set_u32(R(12) + 4, R(0));
    R(7) = R(1) + 240;
    R(0) = gm_u32(__ESFD);
    if (CMPS(R(0), 0) < 0) {
        R(3) = 0 - 1017;
    } else {
        R(5) = 0;
        if (CMPU(R(4), R(5)) != 0) {
            R(0) = R(3) & 0x1Fu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(4) & 0x1Fu;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(3), R(5));
                    gm_set_u32(R(1) + 240, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = 676;
                        gm_set_u32(R(1) + 244, R(0));
                    } else {
                        gm_set_u32(R(1) + 244, R(5));
                    }
                    gm_set_u32(R(1) + 248, R(4));
                    R(0) = 216;
                    R(3) = gm_u32(__ESFD);
                    R(4) = 27;
                    gm_set_u32(R(1) + 252, R(0));
                    R(5) = 1;
                    R(6) = 1;
                    BL(0x801D6530u, hle_IOS_Ioctlv);
                    R(10) = gm_u32(R(1) + 0);
                    R(0) = gm_u32(R(10) + 4);
                    R(1) = R(10);
                    return;
                }
            }
            R(3) = 0 - 1017;
        } else {
            R(3) = 0 - 1017;
        }
    }
    R(10) = gm_u32(R(1) + 0);
    R(0) = gm_u32(R(10) + 4);
    R(1) = R(10);
}

/* 0x801D6640: ESP_GetDataDir(titleId, path): ioctlv 0x1D */
static void esp_get_data_dir(GM_CTX) {
    GM_LR_KEEP;   /* (the frame is aligned by the code itself: LR back as its epilogue leaves it) */
    R(11) = R(1) & 0x1Fu;
    R(12) = R(1);
    { uint32_t a_ = R(11); R(11) = 0xFFFFFEE0u - a_; ctx->xer_ca = 0xFFFFFEE0u >= a_; }
    { uint32_t ea_ = R(1) + R(11); st32(base, ea_, R(1)); R(1) = ea_; }
    R(0) = ctx->lr;
    gm_set_u32(R(12) + 4, R(0));
    R(7) = R(1) + 240;
    R(9) = R(1) + 32;
    R(6) = gm_u32(__ESFD);
    if (CMPS(R(6), 0) < 0) {
        R(3) = 0 - 1017;
    } else {
        R(0) = 0;
        if (CMPU(R(5), R(0)) != 0) {
            R(0) = R(5) & 0x1Fu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(1) + 36, R(4));
                R(8) = 8;
                R(0) = 30;
                R(4) = 29;
                gm_set_u32(R(1) + 32, R(3));
                R(3) = R(6);
                R(6) = 1;
                gm_set_u32(R(1) + 248, R(5));
                R(5) = 1;
                gm_set_u32(R(1) + 240, R(9));
                gm_set_u32(R(1) + 244, R(8));
                gm_set_u32(R(1) + 252, R(0));
                BL(0x801D66C4u, hle_IOS_Ioctlv);
            } else {
                R(3) = 0 - 1017;
            }
        } else {
            R(3) = 0 - 1017;
        }
    }
    R(10) = gm_u32(R(1) + 0);
    R(0) = gm_u32(R(10) + 4);
    R(1) = R(10);
}

/* 0x801D66E0: ESP_GetTitleId(titleId): ioctlv 0x20 */
static void esp_get_title_id(GM_CTX) {
    GM_LR_KEEP;   /* (the frame is aligned by the code itself: LR back as its epilogue leaves it) */
    R(11) = R(1) & 0x1Fu;
    R(12) = R(1);
    { uint32_t a_ = R(11); R(11) = 0xFFFFFEC0u - a_; ctx->xer_ca = 0xFFFFFEC0u >= a_; }
    { uint32_t ea_ = R(1) + R(11); st32(base, ea_, R(1)); R(1) = ea_; }
    R(0) = ctx->lr;
    gm_set_u32(R(12) + 4, R(0));
    R(7) = R(1) + 240;
    gm_set_u32(R(12) - 4, R(31));
    NV_R(31, R(3));
    R(4) = gm_u32(__ESFD);
    if (CMPS(R(4), 0) < 0) {
        R(3) = 0 - 1017;
    } else {
        R(0) = 0;
        if (CMPU(R(3), R(0)) != 0) {
            R(3) = R(1) + 32;
            R(0) = 8;
            gm_set_u32(R(1) + 240, R(3));
            R(3) = R(4);
            R(4) = 32;
            R(5) = 0;
            gm_set_u32(R(1) + 244, R(0));
            R(6) = 1;
            BL(0x801D6748u, hle_IOS_Ioctlv);
            if (CMPS(R(3), 0) == 0) {
                R(0) = gm_u32(R(1) + 32);
                R(4) = gm_u32(R(1) + 36);
                gm_set_u32(R(31) + 4, R(4));
                gm_set_u32(R(31) + 0, R(0));
            }
        } else {
            R(3) = 0 - 1017;
        }
    }
    R(10) = gm_u32(R(1) + 0);
    R(0) = gm_u32(R(10) + 4);
    NV_R(31, gm_u32(R(10) - 4));
    R(1) = R(10);
}

/* 0x801D6780: ESP_GetConsumption(titleId, ...) (by use): ioctlv 0x16 with an optional output list and count
   */
static void esp_get_consumption(GM_CTX) {
    GM_LR_KEEP;   /* (the frame is aligned by the code itself: LR back as its epilogue leaves it) */
    R(11) = R(1) & 0x1Fu;
    R(12) = R(1);
    { uint32_t a_ = R(11); R(11) = 0xFFFFFEC0u - a_; ctx->xer_ca = 0xFFFFFEC0u >= a_; }
    { uint32_t ea_ = R(1) + R(11); st32(base, ea_, R(1)); R(1) = ea_; }
    R(0) = ctx->lr;
    gm_set_u32(R(12) + 4, R(0));
    R(7) = R(1) + 240;
    R(9) = R(1) + 32;
    R(10) = R(1) + 64;
    gm_set_u32(R(12) - 4, R(31));
    NV_R(31, R(6));
    R(0) = gm_u32(__ESFD);
    if (CMPS(R(0), 0) >= 0) {
        R(0) = R(5) & 0x1Fu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            R(8) = 8;
            cr_cmp_u(ctx, 0, R(5), R(0));
            gm_set_u32(R(1) + 36, R(4));
            gm_set_u32(R(1) + 32, R(3));
            gm_set_u32(R(1) + 240, R(9));
            gm_set_u32(R(1) + 244, R(8));
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(1) + 248, R(5));
                R(0) = gm_u32(R(6) + 0);
                gm_set_u32(R(1) + 64, R(0));
                R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
                gm_set_u32(R(1) + 252, R(0));
            } else {
                gm_set_u32(R(1) + 248, R(0));
                gm_set_u32(R(1) + 252, R(0));
            }
            R(0) = 4;
            gm_set_u32(R(1) + 256, R(10));
            R(3) = gm_u32(__ESFD);
            R(4) = 22;
            gm_set_u32(R(1) + 260, R(0));
            R(5) = 1;
            R(6) = 2;
            BL(0x801D6830u, hle_IOS_Ioctlv);
            R(0) = gm_u32(R(1) + 64);
            gm_set_u32(R(31) + 0, R(0));
        } else {
            R(3) = 0 - 1017;
        }
    } else {
        R(3) = 0 - 1017;
    }
    R(10) = gm_u32(R(1) + 0);
    R(0) = gm_u32(R(10) + 4);
    NV_R(31, gm_u32(R(10) - 4));
    R(1) = R(10);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void dvdmem_selftest(GM_CTX);   /* (below: RT_GM_SELFTEST=dvdmem) */
GM_HLE_INT (_Z24DVDConvertPathToEntrynumPKc, A(0), 4) { dvd_convert_path_to_entrynum(GM_PASS); }
GM_HLE_INT (_Z11DVDFastOpeniP9DVDHandle, A(1), 60) { dvd_fast_open(GM_PASS); }
GM_HLE_INT (_Z8DVDCloseP9DVDHandle, A(0), 4) { dvd_close(GM_PASS); }
GM_HLE_INT (DVDReadAsyncPrio, A(0), 4) { dvd_read_async_prio(GM_PASS); }
GM_HLE_INT (cbForReadAsync, A(0), 4) { dvd_cb_for_read_async(GM_PASS); }
GM_HLE_INT (DVDInit, 0x80000000u, 0x3200, 0x8042A8F0u, 0x150, 0x80390C00u, 0x5200) { dvd_init(GM_PASS); }
GM_HLE_INT (DVDGetCommandBlockStatus, A(0), 4) { dvd_get_command_block_status(GM_PASS); }
/* RT_TEST_DISCERR="from,to[,status]": a directed test - DVDGetDriveStatus answers status (default
   4, no disc; 6 wrong disc, 11 retry, -1 fatal) from frame "from" up to frame "to", after the
   call, in the native and the PowerPC runs alike: dDvdErr_c (0x801076B0) then shows its disc error
   screen (by isErrorOccured, over the game); from "to" on the drive reads idle again and the screen goes
   after 20 frames. Inert without the variable. */
static void dvd_discerr_test(GM_CTX) {
    static const char *e RT_LOCAL; static int init RT_LOCAL, logged RT_LOCAL;
    static unsigned long long from RT_LOCAL, to RT_LOCAL; static int status RT_LOCAL;
    if (!init) {
        init = 1; e = getenv("RT_TEST_DISCERR"); status = 4;
        if (e && sscanf(e, "%llu,%llu,%d", &from, &to, &status) < 2) e = 0;
    }
    if (!e || g_frames_presented < from || g_frames_presented >= to) return;
    if (!logged) {
        logged = 1;
        rt_log("test", "DVDGetDriveStatus answers %d from frame %llu to %llu", status, from, to);
    }
    R(3) = (uint32_t)status;
}
static void DVDGetDriveStatus_native(ppc_context *ctx, uint8_t *base);
GM_HLE(DVDGetDriveStatus) {                     /* (GM_HLE_INT's, with the test after) */
    if (gm_verifying()) {
        const gptr r_[] = { A(0), 4 };
        gm_verify("DVDGetDriveStatus", ctx, base, DVDGetDriveStatus_native, orig_DVDGetDriveStatus, r_, 1, GMV_RET);
    } else {
        DVDGetDriveStatus_native(ctx, base);
    }
    dvd_discerr_test(GM_PASS);
}
static void DVDGetDriveStatus_native(ppc_context *ctx, uint8_t *base) { dvd_get_drive_status(GM_PASS); }
GM_HLE_INT (fn_801CF060, A(0), 4) { dvd_cancel_async(GM_PASS); }
GM_HLE_INT (fn_801CF490, A(0), 4) { dvd_wakeup_thread_queue(GM_PASS); }
GM_HLE_INT (__DVDClearWaitingQueue, 0x803958B0u, 32) { dvd_clear_waiting_queue(GM_PASS); }
GM_HLE_INT (DVDSetAutoFatalMessaging, 0x8042A9C8u, 4) { dvd_set_auto_fatal_messaging(GM_PASS); }
GM_HLE_INT (lowCallback, 0x80429638u, 4, 0x8042A9D0u, 4) { dvd_low_callback(GM_PASS); }
GM_HLE_INT (__DVDCheckDevice, A(0), 4) { dvd_check_device(GM_PASS); }
GM_HLE_INT (fn_801D0C10, 0x8042A9D8u, 4, 0x80429640u, 4) { dvd_bca_callback(GM_PASS); }
GM_HLE_INT (fn_801D0CF0, A(0), 4) { dvd_check_bca(GM_PASS); }
GM_HLE_INT (fn_801D1060, A(0), 4) { dvd_do_transaction_callback(GM_PASS); }
GM_HLE_INT (DVDLowInit, A(0), 4) { dvd_low_init(GM_PASS); }
GM_HLE_INT (DVDLowUnencryptedRead, A(0), 4) { dvd_low_unencrypted_read(GM_PASS); }
GM_HLE_INT (DVDLowRequestError, A(0), 4) { dvd_low_request_error(GM_PASS); }
GM_HLE_INT (DVDLowReportKey, A(0), 4) { dvd_low_report_key(GM_PASS); }
GM_HLE_INT (fn_801D2C20, A(0), 4) { dvd_low_read_disk_bca(GM_PASS); }
GM_HLE_INT (DVDLowGetImmBufferReg, A(0), 4) { dvd_low_get_imm_buffer_reg(GM_PASS); }
GM_HLE_INT (DVDLowUnmaskStatusInterrupts, A(0), 4) { dvd_low_unmask_status_interrupts(GM_PASS); }
GM_HLE_INT (DVDLowMaskCoverInterrupt, A(0), 4) { dvd_low_mask_cover_interrupt(GM_PASS); }
GM_HLE_INT (FindContainHeap_, A(0), 4) { mem_find_contain_heap_(GM_PASS); }
GM_HLE_INT (fn_801D39C0, A(0), 4) { mem_init_heap_head(GM_PASS); }
GM_HLE_INT (fn_801D3B80, A(0), 4) { mem_finalize_heap(GM_PASS); }
GM_HLE_INT (fn_801D3CF0, A(0), 4) { mem_find_contain_heap(GM_PASS); }
GM_HLE_INT (fn_801D3E30, A(0), 80, A(1), 16) { mem_alloc_used_block_from_free_block(GM_PASS); }
GM_HLE_INT (fn_801D4060, A(0), 4) { mem_alloc_from_head(GM_PASS); }
GM_HLE_INT (fn_801D4140, A(0), 4) { mem_alloc_from_tail(GM_PASS); }
GM_HLE_INT (fn_801D4210, A(0), 4) { mem_recycle_region(GM_PASS); }
GM_HLE_INT (fn_801D4380, A(0), A(1)) { mem_create_exp_heap_ex(GM_PASS); }
GM_HLE_INT (MEMAllocFromExpHeapEx, A(0), 4) { mem_alloc_from_exp_heap_ex(GM_PASS); }
GM_HLE_INT (fn_801D4510, A(0), 4) { mem_resize_for_mblock_exp_heap(GM_PASS); }
GM_HLE_INT (fn_801D4710, A(0), 4) { mem_free_to_exp_heap(GM_PASS); }
GM_HLE_INT (MEMGetTotalFreeSizeForExpHeap, A(0), 4) { mem_get_total_free_size_for_exp_heap(GM_PASS); }
GM_HLE_INT (fn_801D4860, A(0), 4) { mem_get_allocatable_size_for_exp_heap_ex(GM_PASS); }
GM_HLE_INT (fn_801D4940, A(0), 4) { mem_use_margin_of_alignment_for_exp_heap(GM_PASS); }
GM_HLE_INT (fn_801D49A0, A(0), 4) { mem_set_group_id_for_exp_heap(GM_PASS); }
GM_HLE_INT (fn_801D49F0, A(0), 4) { mem_visit_allocated_for_exp_heap(GM_PASS); }
GM_HLE_INT (fn_801D4A90, A(0), 4) { mem_get_size_for_mblock_exp_heap(GM_PASS); }
GM_HLE_INT (fn_801D4B80, A(0), A(1)) { mem_create_frm_heap_ex(GM_PASS); }
GM_HLE_INT (fn_801D4C10, A(0), 4) { mem_destroy_frm_heap(GM_PASS); }
GM_HLE_INT (fn_801D4C40, A(0), 4) { mem_alloc_from_frm_heap_ex(GM_PASS); }
GM_HLE_INT (fn_801D4D60, A(0), 4) { mem_free_to_frm_heap(GM_PASS); }
GM_HLE_INT (fn_801D4E00, A(0), 4) { mem_get_allocatable_size_for_frm_heap_ex(GM_PASS); }
GM_HLE_INT (fn_801D4E80, A(0), 4) { mem_record_state_for_frm_heap(GM_PASS); }
GM_HLE_INT (fn_801D5020, A(0), 4) { mem_adjust_frm_heap(GM_PASS); }
GM_HLE_INT (fn_801D5180, A(0), A(1)) { mem_create_unit_heap_ex(GM_PASS); }
GM_HLE_INT (fn_801D5310, A(0), 4) { mem_alloc_from_unit_heap(GM_PASS); }
GM_HLE_INT (fn_801D53B0, A(0), 4) { mem_free_to_unit_heap(GM_PASS); }
GM_HLE_INT (fn_801D54A0, A(0), 4) { mem_calc_heap_size_for_unit_heap(GM_PASS); }
GM_HLE_INT (fn_801D54D0, A(0), 4) { mem_allocator_alloc_for_exp_heap(GM_PASS); }
GM_HLE_INT (fn_801D54E0, A(0), 4) { mem_allocator_free_for_exp_heap(GM_PASS); }
GM_HLE_INT (fn_801D54F0, A(0), 4) { mem_allocator_alloc_for_frm_heap(GM_PASS); }
GM_HLE_INT (fn_801D5500, A(0), 4) { mem_allocator_free_for_frm_heap(GM_PASS); }
GM_HLE_INT (MEMAllocFromAllocator, A(0), 4) { mem_alloc_from_allocator(GM_PASS); }
GM_HLE_INT (fn_801D5550, A(0), 4) { mem_free_to_allocator(GM_PASS); }
GM_HLE_INT (MEMInitAllocatorForExpHeap, A(0), 12) { mem_init_allocator_for_exp_heap(GM_PASS); }
GM_HLE_INT (fn_801D5580, A(0), 12) { mem_init_allocator_for_frm_heap(GM_PASS); }
GM_HLE_INT (fn_801D55C0, A(0), 12) { mem_init_list(GM_PASS); }
GM_HLE_INT (fn_801D55E0, A(0), 12, A(1), 8) { mem_append_list_object(GM_PASS); }
GM_HLE_INT (fn_801D5650, A(0), 12, A(1), 8) { mem_remove_list_object(GM_PASS); }
GM_HLE_INT (fn_801D56C0, A(0), 4) { dvdmem_selftest(GM_PASS); mem_get_next_list_object(GM_PASS); }
GM_HLE_INT (fn_801D5800, A(0), 4) { dsp_check_init(GM_PASS); }
GM_HLE_INT (fn_801D5810, A(0), 64, 0x8042AA2Cu, 12) { dsp_add_task(GM_PASS); }
GM_HLE_INT (fn_801D5940, A(0), 4) { dsp_debug_printf(GM_PASS); }
GM_HLE_INT (__DSP_boot_task, A(0), 4) { dsp_boot_task(GM_PASS); }
GM_HLE_INT (fn_801D6100, A(0), 64, 0x8042AA2Cu, 12) { dsp_insert_task(GM_PASS); }
GM_HLE_INT (ESP_InitLib, A(0), 4) { esp_init_lib(GM_PASS); }
GM_HLE_INT (ESP_CloseLib, A(0), 4) { esp_close_lib(GM_PASS); }
GM_HLE_INT (ESP_DiGetTicketView, A(0), 4) { esp_di_get_ticket_view(GM_PASS); }
GM_HLE_INT (ESP_GetDataDir, A(0), 4) { esp_get_data_dir(GM_PASS); }
GM_HLE_INT (ESP_GetTitleId, A(0), 4) { esp_get_title_id(GM_PASS); }
GM_HLE_INT (fn_801D6780, A(0), 4) { esp_get_consumption(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=dvdmem)
   The MEM leaves that work on their arguments alone (the lists, the allocators' set-up, the block size, the
   unit heap's size) over a scratch area whose words are small numbers or pointers into it (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once, from the first
   MEMGetNextListObject. */
#define DM_SCRATCH          0x80380000u
#define DM_SCRATCH_LEN      0x2000
#define DM_S_PTR            (DM_SCRATCH + 0x1000)   /* (the object: its fields to + 0x1000 in the scratch) */
#define DM_S_PTRS           0x1000                  /* (the pointers lead into the first 0x1000 bytes) */
#define DM_LOWMEM           0x80000000u
#define DM_LOWMEM_LEN       0x20000
#define DM_ROUNDS           300
static const gm_test_t dm_tests[] = {
    GM_TEST(fn_801D55C0, 0, "!Pi"), GM_TEST(fn_801D55E0, 0, "!PQ"), GM_TEST(fn_801D5650, 0, "!PQ"),
    GM_TEST(fn_801D56C0, 0, "!PQ"), GM_TEST(fn_801D4A90, 0, "!Q"), GM_TEST(fn_801D54A0, 0, "!iii"),
    GM_TEST(MEMInitAllocatorForExpHeap, 0, "!PQi"), GM_TEST(fn_801D5580, 0, "!PQi"),
};
static void dm_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < DM_SCRATCH_LEN; a += 4)
        gm_set_u32(DM_SCRATCH + a, gm_rand() % 2 ? DM_SCRATCH + (gm_rand() % DM_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t dm_arg(char k) {
    if (k == 'P') return DM_S_PTR;
    if (k == 'Q') return DM_SCRATCH + 0x100 + (gm_rand() % 0x400 & ~3u);   /* (another object in the scratch) */
    if (k == 'i') return gm_rand() % 4 ? gm_rand() % 64 : gm_rand();
    return 0xDEADBEEFu;
}
static void dvdmem_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("dvdmem")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { DM_S_PTR, DM_SCRATCH_LEN - 0x1000, DM_SCRATCH, 0x1000, DM_LOWMEM, DM_LOWMEM_LEN };
    const gm_selftest_t t = { "dvdmem", dm_tests, (int)(sizeof dm_tests / sizeof *dm_tests), DM_ROUNDS, r, 3, dm_randomize, dm_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
