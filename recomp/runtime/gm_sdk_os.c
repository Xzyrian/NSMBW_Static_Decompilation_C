/* gm_sdk_os.c - the Revolution SDK's OS library (0x801A9B20-0x801B8A30), register-exact natives
 * (STOCK.md stage 7; docs/DECOMP.md "Register-exact natives").
 *
 * What is here: the PowerPC special-register accessors (PPCMf* / PPCMt*), OSInit and the arenas'
 * clearing, the exception table set-up, the alarms' public side, the OS heap's free path, the
 * caches (DC / IC / locked cache), contexts, the error handlers' table, fonts, the interrupt
 * masks, the module linker's unlink side, message queues, mutexes and conditions, shutdown
 * functions, SRAM / the wireless id, the system call vector, threads and the scheduler, the IPC
 * buffer / STM / state events, the play record, NWC24's OS side, the play-time check and the C++
 * start-up (__init_user, __init_cpp, exit).
 *
 * What is NOT here:
 *  - the functions the port replaced at the SDK boundary (hle_funcs.txt "track A": rt_core.c's
 *    OSSaveContext / OSLoadContext / OSEnable- / OSRestoreInterrupts / OSPanic, rt_os.c,
 *    rt_osalarm.c, gm_os.c's arenas / time / small getters, rt_sdk_lib.c's cache ranges, ...):
 *    they stay as they are;
 *  - the code nothing reaches under the port (the exception vectors and the default / unhandled
 *    exception handlers, the debugger's hooks, the exec / boot-DOL / launch-menu paths, the fatal
 *    screen's drawing, the HOME Menu reset / power-off / return-to-menu paths, the play-time
 *    expiry): left recompiled, listed with the reason in the hand-off.
 *
 * Register-exact: r0-r12, CR, CTR and XER[CA] end as the PowerPC code leaves them; framed
 * functions replay their prologue (GM_FN), keep r14-r31 (GM_NV_KEEP) and end with r0 = LR; every
 * loop back-edge polls (GM_LOOP) as the PowerPC loop branches back, and every interrupt-disabled
 * section calls OSDisableInterrupts / OSRestoreInterrupts where the original does - the runtime
 * switches threads and takes interrupts at those calls, so the deterministic clock sees the same
 * polls. Names from the SDK where the symbol files have them, otherwise "(by use)".
 * USA rev 2 main.dol addresses. */
#include "gm_i2.h"

/* ---- small data: r13 + n (r13 = 0x8042F680) */
#define SDA_DB_DEBUG_FLAG       (-20504)    /* u32: the debugger flag kept when there is no BI2 */
#define SDA_BI2_DEBUG           (-20500)    /* u32 *: the debug-monitor word (BI2 + 12, or the above) */
#define SDA_BOOT_INFO           (-20496)    /* OSBootInfo * (0x80000000) */
#define SDA_START_TIME_LO       (-20484)    /* OSTime at OSInit (r3:r4) */
#define SDA_START_TIME_HI       (-20488)
#define SDA_OS_INITIALIZED      (-20540)    /* BOOL: OSInit has run */
#define SDA_EXC_TABLE           (-20536)    /* __OSExceptionHandler *: 0x80003000 */
#define SDA_IN_IPL              (-20552)    /* BOOL (by use: set when running as the system menu) */
#define SDA_IN_RESTART          (-20548)    /* BOOL (by use) */
#define SDA_DVD_INQUIRY_SKIP    (-20544)    /* BOOL (by use: the drive is a development one) */
#define SDA_NO_CLEAR            (-20436)    /* BOOL (by use: skip the arena clear and the STM / SC set-up) */
#define SDA_PAD_SPEC_DEBUG      (-19480)    /* u32 (by use: BI2's pad spec) */
#define SDA_BI2_PRESENT         (-24696)    /* BOOL (by use) */
#define SDA_VERSION_STRING      (-25016)    /* char *: the OS library's version banner */
#define SDA_FMT_S               (-24996)    /* "%s\n" */
#define SDA_FILE_OS_C           (-24992)    /* "OS.c" (for OSPanic) */
#define SDA_STR_RETAIL_MEM      (-25012)    /* (ReportOSInfo's strings in the small data) */
#define SDA_STR_UNKNOWN_CONSOLE (-25004)
#define SDA_APP_NAME            (-24976)    /* char *: the application name (system menu) */
#define SDA_GAME_CODE           (-20512)    /* char[5]: the game code as a string */
#define SDA_ALARM_QUEUE         (-20480)    /* OSAlarmQueue: head (+0), tail (+4) */
#define SDA2_FATAL_FG           (-20408)    /* r2 + n: GXColor (OSFatal's text) */
#define SDA2_FATAL_BG           (-20404)    /*          GXColor (OSFatal's background) */
#define SDA_FPR_INIT            (-20520)    /* r13 + n: the double __OSFPRInit puts in every FPR */
#define FPR_INIT_PS             0x8042A650u /* the paired single it puts in both halves */

/* ---- low memory: OSBootInfo, the OS globals (0x80000000 + n) and the uncached view (0xC0000000) */
#define LOWMEM                  0x80000000u
#define LOWMEM_UNCACHED         0xC0000000u
#define BOOT_ARENA_LO           52          /* (0x80000034, the boot info's arena; by use) */
#define BOOT_DEBUGGER_HOOK      96          /* 0x80000060: the debugger's integrator is copied here */
#define BOOT_BI2                244         /* 0x800000F4: BI2 * */
#define EXC_CTX_PHYS            192         /* 0x000000C0: the exception's OSContext (physical) */
#define CUR_CTX_PHYS            212         /* 0x000000D4: the current OSContext (physical) */
#define OS_CONSOLE_TYPE_REG     12518       /* 0x800030E6: u16 the console type (0x8000: set by OSInit) */
#define OS_DEBUG_FLAG_A         12520       /* 0x800030E8: u8 */
#define OS_DEBUG_FLAG_B         12521       /* 0x800030E9: u8 */
#define OS_MEM1_ARENA_LO        12556       /* 0x8000310C */
#define OS_MEM1_ARENA_HI        12560       /* 0x80003110 */
#define OS_MEM2_ARENA_LO        12580       /* 0x80003124 */
#define OS_MEM2_ARENA_HI        12584       /* 0x80003128 */
#define OS_HW_REV               12600       /* 0x80003138: the hollywood revision (by use) */
#define OS_IOS_VERSION          12608       /* 0x80003140: u32 IOS major.minor.rev */
#define OS_IOS_BUILD_DATE       12612       /* 0x80003144: BCD mm dd yy */
#define OS_MEMORY_FLAG_A        12636       /* 0x8000315C: u8 (by use: 0x81 = wrong) */
#define OS_MEMORY_FLAG_B        12637       /* 0x8000315D */
#define OS_APP_TYPE             12676       /* 0x80003184: u8 the application type */
#define OS_GAME_CODE_ALT        12672       /* 0x80003180: the game code (4 bytes) */
#define OS_REQUIRED_IOS         12680       /* 0x80003188: the IOS version the title wants */
#define OS_GAME_CODE            12692       /* 0x80003194 (by use) */
#define CONSOLE_DEV_FLAG        0x8000u     /* OS_CONSOLE_TYPE_REG: a development console */
#define REBOOT_PARAMS           0x8038E520u /* __OSRebootParams (by use) */
#define RP_SAVE_LO              12          /* the area kept over a restart */
#define RP_SAVE_HI              16
#define RP_DVD_ID               32          /* DVDDiskID (32 bytes) */
#define RP_INQUIRY_CMD          64          /* DVDCommandBlock for the inquiry */
#define RESET_RESTART_BIT       31          /* OSGetResetCode(): the top bit = a restart */
#define ARENA_FLUSH_TAIL        0x40000u    /* the top 256 KB of a cleared arena are flushed */
#define MEM_REGION_MASK         0x30000000u
#define MEM2_REGION             0x10000000u

/* ---- strings (OS.c's .data, 0x803322B8 + n) */
#define OS_STRINGS              0x803322B8u
#define STR_DB_INTEGRATOR       1036
#define STR_DB_EXC_MARKED       1064
#define STR_DB_EXC_INSTALLED    1112
#define STR_DB_EXC_DONE         1160
#define EXC_LOCATIONS           976         /* u32[15]: each exception's vector offset */

/* ---- the exception vectors (code copied into low memory) */
#define EXC_COUNT               15
#define EXC_TABLE               0x80003000u /* __OSExceptionHandler[15] */
#define F_OS_EXCEPTION_VECTOR   0x801AB050u
#define OS_EXCEPTION_VECTOR_END 0x801AB0E8u
#define EXC_VECTOR_PATCH        0x801AB0B8u /* the vector's "li r3, n" - patched with the number */
#define EXC_VECTOR_DB_SLOT      0x801AB0A8u /* where __OSDBJump goes in a debugged vector */
#define F_OS_DB_INTEGRATOR      0x801AAFE0u
#define OS_DB_INTEGRATOR_END    0x801AB004u
#define F_OS_DB_JUMP            0x801AB010u
#define OS_DB_JUMP_END          0x801AB014u
#define PPC_NOP                 0x60000000u

/* ---- special registers */
#define SPR_SPRG0  272
#define SPR_SRR0   26
#define SPR_SRR1   27
#define SPR_HID0   1008
#define SPR_HID2   920
#define SPR_HID4   1011
#define SPR_L2CR   1017
#define SPR_WPAR   921
#define SPR_MMCR0  952
#define SPR_MMCR1  956
#define SPR_PMC1   953
#define SPR_PMC2   954
#define SPR_PMC3   957
#define SPR_PMC4   958
#define HID0_SPECULATION_OFF    0x200u      /* HID0[SPD] */
#define HID2_LSQE_WPE_PSE       0xA0000000u /* HID2: paired singles and the write gather pipe on */
#define HID2_DCHERR_OFF         0xBFFFFFFFu /* (OSInit clears HID2 bit 1) */
#define HID4_H4A                0x80000000u
#define HID4_INIT               0x83900000u
#define FPSCR_NI                0x4u
#define MSR_FP                  0x2000u
#define MSR_IR_DR               0x30u
#define MSR_EE                  0x8000u
#define MSR_RI                  0x2u

/* ---- other libraries' functions this file calls */
#define F_MEMCPY                0x80004364u
#define F_MEMSET                0x800046B4u
#define F_MEMMOVE               0x802DEF74u
#define F_STRLEN                0x802DC69Cu
#define F_OS_REPORT             0x8015F730u
#define F_DB_PRINTF             0x801BB9E0u
#define F_DB_IS_EXC_MARKED      0x801BB9C0u
#define F_ENABLE_METROTRK_INTS  0x802E942Cu
#define F_EXI_INIT              0x801B9BA0u
#define F_SI_INIT               0x801BAEF0u
#define F_DVD_INIT              0x801CAD30u
#define F_DVD_INQUIRY_ASYNC     0x801CEDB0u
#define F_DVD_CHECK_DEVICE      0x801D0980u
#define F_IPC_CLT_INIT          0x802247D0u
#define F_SC_INIT               0x801DB840u
#define F_SC_CHECK_STATUS       0x801DB8E0u
#define F_DIV2I                 0x802DCEC4u
#define F_CVT_FP2UNSIGNED       0x802DCC4Cu
/* ---- this library's functions (calls go through ppc_call_indirect: the hooked ones reach their
        hle_ entry, the ones below this file's natives) */
#define F_PPC_MFMSR             0x801A9B20u
#define F_PPC_MTMSR             0x801A9B30u
#define F_PPC_MFHID0            0x801A9B40u
#define F_PPC_MTHID0            0x801A9B50u
#define F_PPC_MFL2CR            0x801A9B60u
#define F_PPC_MTL2CR            0x801A9B70u
#define F_PPC_MTDEC             0x801A9B80u
#define F_PPC_HALT              0x801A9BA0u
#define F_PPC_MTMMCR0           0x801A9BC0u
#define F_PPC_MTMMCR1           0x801A9BD0u
#define F_PPC_MTPMC1            0x801A9BE0u
#define F_PPC_MTPMC2            0x801A9BF0u
#define F_PPC_MTPMC3            0x801A9C00u
#define F_PPC_MTPMC4            0x801A9C10u
#define F_PPC_MFHID2            0x801A9C70u
#define F_PPC_MTHID2            0x801A9C80u
#define F_PPC_DISABLE_SPEC      0x801A9CB0u
#define F_PPC_SET_FP_NON_IEEE   0x801A9CE0u
#define F_PPC_MTHID4            0x801A9CF0u
#define F_OS_GET_CONSOLE_TYPE   0x801A9EE0u
#define F_CLEAR_ARENA           0x801AA140u
#define F_CLEAR_MEM2_ARENA      0x801AA320u
#define F_INQUIRY_CALLBACK      0x801AA510u
#define F_REPORT_OS_INFO        0x801AA550u
#define F_OS_EXCEPTION_INIT     0x801AAD60u
#define F_OS_SET_EXC_HANDLER    0x801AB020u
#define F_OS_GET_EXC_HANDLER    0x801AB040u
#define F_OS_DEFAULT_EXC_HANDLER 0x801AB0F0u
#define F_OS_INIT_ALARM         0x801AB280u
#define F_INSERT_ALARM          0x801AB2F0u
#define F_OS_SET_ALARM          0x801AB540u
#define F_OS_CANCEL_ALARM       0x801AB640u
#define F_DECREMENTER_HANDLER   0x801AB990u
#define F_OS_GET_MEM1_ARENA_HI  0x801ABE60u
#define F_OS_GET_MEM2_ARENA_HI  0x801ABE70u
#define F_OS_GET_ARENA_HI       0x801ABE80u
#define F_OS_GET_MEM1_ARENA_LO  0x801ABE90u
#define F_OS_GET_MEM2_ARENA_LO  0x801ABEA0u
#define F_OS_GET_ARENA_LO       0x801ABEB0u
#define F_OS_SET_MEM1_ARENA_HI  0x801ABEC0u
#define F_OS_SET_MEM2_ARENA_HI  0x801ABED0u
#define F_OS_SET_MEM1_ARENA_LO  0x801ABEF0u
#define F_OS_SET_MEM2_ARENA_LO  0x801ABF00u
#define F_OS_INIT_AUDIO_SYSTEM  0x801AC180u
#define F_DC_INVALIDATE_RANGE   0x801AC440u
#define F_DC_FLUSH_RANGE        0x801AC470u
#define F_DC_STORE_RANGE        0x801AC4A0u
#define F_DC_FLUSH_RANGE_NOSYNC 0x801AC4D0u
#define F_DC_ZERO_RANGE         0x801AC530u
#define F_IC_INVALIDATE_RANGE   0x801AC560u
#define F_IC_FLASH_INVALIDATE   0x801AC5A0u
#define F_OS_CACHE_INIT         0x801AC990u
#define F_OS_CONTEXT_INIT       0x801AD360u
#define F_OS_PANIC              0x801AD4E0u
#define F_OS_GET_EXEC_PARAMS    0x801AE0A0u
#define F_OS_FATAL              0x801AF5D0u
#define F_OS_DISABLE_INTERRUPTS 0x801B1140u
#define F_OS_ENABLE_INTERRUPTS  0x801B1160u
#define F_OS_RESTORE_INTERRUPTS 0x801B1180u
#define F_OS_INTERRUPT_INIT     0x801B11E0u
#define F_OS_MODULE_INIT        0x801B2370u
#define F_OS_GET_PHYS_MEM2_SIZE 0x801B25B0u
#define F_OS_GET_SIM_MEM1_SIZE  0x801B25C0u
#define F_OS_GET_SIM_MEM2_SIZE  0x801B25D0u
#define F_OS_INIT_MEM_PROTECT   0x801B2D50u
#define F_OS_REGISTER_SHUTDOWN  0x801B32D0u
#define F_OS_RETURN_TO_MENU     0x801B3B00u
#define F_OS_GET_RESET_CODE     0x801B3C90u
#define F_OS_INIT_SRAM          0x801B3E20u
#define F_OS_INIT_SYSTEM_CALL   0x801B47B0u
#define F_OS_THREAD_INIT        0x801B4890u
#define F_OS_GET_SYSTEM_TIME    0x801B5FB0u
#define F_OS_INIT_IPC_BUFFER    0x801B6620u
#define F_OS_INIT_STM           0x801B6820u
#define F_OS_START_PLAY_RECORD  0x801B7220u
#define F_OS_INIT_NET           0x801B7690u
#define F_OS_INIT_PLAY_TIME     0x801B84C0u

#define CALL(ra, fn)   GM_CALLV((ra), (fn), 0)
#define CRCLR6()       CR_SETBIT(ctx, 6, 0)                    /* crclr 6 (crxor): before a varargs call */
#define SDA(n)         (R(13) + (uint32_t)(n))
#define LSL2(v)        (i2_rotl((v), 2) & 0x3FCu)             /* rlwinm rD, rS, 2, 22, 29: an index * 4 */
/* cmpwi / cmplwi into another CR field than CR0 (-1 / 0 / 1) */
static inline int cmps_f(ppc_context *ctx, int fld, int32_t a, int32_t b) { cr_cmp_s(ctx, fld, a, b); return (a > b) - (a < b); }
static inline int cmpu_f(ppc_context *ctx, int fld, uint32_t a, uint32_t b) { cr_cmp_u(ctx, fld, a, b); return (a > b) - (a < b); }
#define CMPS_F(f, a, b) cmps_f(ctx, (f), (int32_t)(a), (int32_t)(b))
#define CMPU_F(f, a, b) cmpu_f(ctx, (f), (uint32_t)(a), (uint32_t)(b))
/* andi. / rlwinm. / or. : the result into CR0 */
static inline uint32_t rec(ppc_context *ctx, uint32_t v) { CR0(ctx, v); return v; }
#define REC(v) rec(ctx, (v))
#define EPILOGUE_R0() (R(0) = lr)                             /* (the epilogue's reload of LR into r0) */

/* ================================================================== the special registers
   (ppc_arch: one mfspr / mtspr each; the hardware ones the PC has no use for are kept in ctx->spr
   as the recompiled code keeps them) */
GM_HLE_INT(PPCMfmsr, 0, 0)    { R(3) = ctx->msr; }
GM_HLE_VOID(PPCMtmsr, 0, 0)   { ctx->msr = R(3); }
GM_HLE_INT(PPCMfhid0, 0, 0)   { R(3) = ctx->spr[SPR_HID0]; }
GM_HLE_VOID(fn_801A9B50, 0, 0) { ctx->spr[SPR_HID0] = R(3); }          /* PPCMthid0 */
GM_HLE_INT(PPCMfl2cr, 0, 0)   { R(3) = ctx->spr[SPR_L2CR]; }
GM_HLE_VOID(PPCMtl2cr, 0, 0)  { ctx->spr[SPR_L2CR] = R(3); }
/* PPCSync: sc (the system call vector does the sync) */
GM_HLE_VOID(PPCSync, 0, 0)    { ppc_syscall(ctx, base, 0x801A9B90u); }
GM_HLE_VOID(PPCMtmmcr0, 0, 0) { ctx->spr[SPR_MMCR0] = R(3); }
GM_HLE_VOID(PPCMtmmcr1, 0, 0) { ctx->spr[SPR_MMCR1] = R(3); }
GM_HLE_VOID(PPCMtpmc1, 0, 0)  { ctx->spr[SPR_PMC1] = R(3); }
GM_HLE_VOID(PPCMtpmc2, 0, 0)  { ctx->spr[SPR_PMC2] = R(3); }
GM_HLE_VOID(PPCMtpmc3, 0, 0)  { ctx->spr[SPR_PMC3] = R(3); }
GM_HLE_VOID(PPCMtpmc4, 0, 0)  { ctx->spr[SPR_PMC4] = R(3); }
GM_HLE_INT(PPCMfhid2, 0, 0)   { R(3) = ctx->spr[SPR_HID2]; }
GM_HLE_VOID(PPCMthid2, 0, 0)  { ctx->spr[SPR_HID2] = R(3); }
GM_HLE_INT(fn_801A9C90, 0, 0) { R(3) = ctx->spr[SPR_WPAR]; }           /* PPCMfwpar (after a sync) */
GM_HLE_VOID(PPCMtwpar, 0, 0)  { ctx->spr[SPR_WPAR] = R(3); }
GM_HLE_VOID(PPCSetFpNonIEEEMode, 0, 0) { ctx->fpscr |= FPSCR_NI; }       /* mtfsb1 29 */

/* PPCMffpscr(): mffs into f31 (saved around it), stored as a double, its low word returned */
GM_HLE_INT(PPCMffpscr, 0, 0) {
    GM_FRAME(32); gptr f = gm_frame_sp;
    st64(base, f + 24, ctx->f[31].u);
    ctx->f[31].u = 0xFFF8000000000000ull | ctx->fpscr;
    st64(base, f + 8, ctx->f[31].u);
    ctx->f[31].u = ld64(base, f + 24);
    R(3) = gm_u32(f + 12);
}
/* PPCMtfpscr(v): v as the low word of a double in f31 (saved around it), mtfsf 0xFF */
GM_HLE_VOID(PPCMtfpscr, 0, 0) {
    GM_FRAME(32); gptr f = gm_frame_sp;
    st64(base, f + 24, ctx->f[31].u);
    R(4) = 0;
    gm_set_u32(f + 8, R(4));
    gm_set_u32(f + 12, R(3));
    ctx->f[31].u = ld64(base, f + 8);
    ctx->fpscr = (uint32_t)ctx->f[31].u;
    ctx->f[31].u = ld64(base, f + 24);
}

/* PPCDisableSpeculation(): HID0 |= SPD */
GM_HLE_VOID(PPCDisableSpeculation, 0, 0) {
    I2_FN(0x801A9CB0); uint32_t lr = ctx->lr; (void)lr;
    CALL(0x801A9CC0u, F_PPC_MFHID0);
    R(3) |= HID0_SPECULATION_OFF;
    CALL(0x801A9CC8u, F_PPC_MTHID0);
}

/* PPCMthid4(v): HID4 = v; without H4A set it says so and sets it */
#define STR_HID4_H4A 0x80332280u                      /* "H4A should not be cleared ..." (by use) */
GM_HLE_VOID(PPCMthid4, 0, 0) {
    I2_FN(0x801A9CF0); uint32_t lr = ctx->lr; (void)lr;
    R(0) = REC(R(3) & HID4_H4A);
    R(31) = R(3);
    if (R(0) != 0) {
        ctx->spr[SPR_HID4] = R(3);
    } else {
        R(3) = STR_HID4_H4A;
        CRCLR6();
        CALL(0x801A9D24u, F_OS_REPORT);
        R(31) |= HID4_H4A;
        ctx->spr[SPR_HID4] = R(31);
    }
}

/* __OSFPRInit(): FP on; with paired singles on (HID2[PSE]), every register's both halves from
   the paired single at FPR_INIT_PS (psq_l, ps_mr); then every FPR's ps0 the double at r13 - 20520,
   and the FPSCR from it (mtfsf) */
GM_HLE_VOID(__OSFPRInit, 0, 0) {
    R(3) = ctx->msr;
    R(3) |= MSR_FP;
    ctx->msr = R(3);
    R(3) = ctx->spr[SPR_HID2];
    R(3) = REC(i2_rotl(R(3), 3) & 1u);
    if (R(3) != 0) {
        R(3) = FPR_INIT_PS;
        psq_l(ctx, base, 0, R(3), 0, 0);
        for (int i = 1; i < 32; i++) { ctx->f[i].d = ctx->f[0].d; ctx->ps1[i] = ctx->ps1[0]; }
    }
    ctx->f[0].u = ld64(base, SDA(SDA_FPR_INIT));
    for (int i = 1; i < 32; i++) ctx->f[i].u = ctx->f[0].u;
    ctx->fpscr = (uint32_t)ctx->f[0].u;
}

/* ================================================================== the console
   __OSGetIOSRev(OSIOSRev *rev): the IOS version word and its build date (BCD) into the record:
   +0 .. +3 the version word's bytes (reserved, major, minor, micro), +4 month, +5 day, +6 the year
   (u16, 2000 + yy) */
#define IOSREV_SIZE 8
GM_HLE_VOID(__OSGetIOSRev, GM_ARG(0), IOSREV_SIZE) {
    R(4) = LOWMEM_UNCACHED;
    R(10) = gm_u32(R(4) + OS_IOS_BUILD_DATE);
    R(9) = gm_u32(R(4) + OS_IOS_VERSION);
    R(0) = i2_rotl(R(10), 28) & 0xFu;
    R(6) = i2_rotl(R(10), 12) & 0xFu;
    R(4) = (uint32_t)((int32_t)R(0) * 10);
    R(7) = i2_rotl(R(9), 8) & 0xFFu;
    R(0) = R(10) & 0xFu;
    gm_set_u8(R(3) + 0, (uint8_t)R(7));
    R(8) = i2_rotl(R(9), 16) & 0xFFu;
    R(4) = R(0) + R(4);
    R(0) = R(4) + 2000;
    R(5) = i2_rotl(R(10), 20) & 0xFu;
    R(4) = (uint32_t)((int32_t)R(5) * 10);
    gm_set_u8(R(3) + 1, (uint8_t)R(8));
    R(5) = i2_rotl(R(10), 24) & 0xFu;
    R(8) = i2_rotl(R(9), 24) & 0xFFu;
    gm_set_u8(R(3) + 2, (uint8_t)R(8));
    R(4) = R(5) + R(4);
    R(6) = (uint32_t)((int32_t)R(6) * 10);
    R(7) = i2_rotl(R(10), 16) & 0xFu;
    gm_set_u8(R(3) + 3, (uint8_t)R(9));
    R(6) = R(7) + R(6);
    gm_set_u8(R(3) + 4, (uint8_t)R(6));
    gm_set_u8(R(3) + 5, (uint8_t)R(4));
    gm_set_u16(R(3) + 6, (uint16_t)R(0));
}

/* OSGetConsoleType(): from the boot info's console type when there is one, else from the
   hollywood revision (0 1 2 16 17: the retail kinds 0x10000010 ..., development kinds without the
   0x10000000) and the console-type register's flags (2-3 / 513-514 / 515 / 768); a development
   console with 64 MB of MEM2 has the development code (16 .. 33), a retail one the 0x10000000 one */
#define CT_RETAIL               0x10000000u
#define CT_RETAIL_DEFAULT       2
#define BI_CONSOLE_TYPE         44          /* OSBootInfo + 44 */
#define CT_NDEV                 256
#define MEM2_64MB_NEG           0xFC000000u /* (- 64 MB: addis r0, r3, -0x400) */
static const uint32_t ct_hw[5]  = { 0, 1, 2, 16, 17 };
static const uint32_t ct_code[5] = { 16, 17, 18, 32, 33 };
static int ct_pick(GM_CTX) {                                 /* the chain of compares on the revision */
    if (CMPS(R(31), 0) == 0) return 0;
    for (int i = 1; i < 5; i++) if (CMPU(R(31), ct_hw[i]) == 0) return i;
    return -1;
}
GM_HLE_INT(OSGetConsoleType, 0, 0) {
    I2_FN(0x801A9EE0); uint32_t lr = ctx->lr; (void)lr;
    R(3) = gm_u32(SDA(SDA_BOOT_INFO));
    if (CMPS(R(3), 0) == 0 || (R(0) = gm_u32(R(3) + BI_CONSOLE_TYPE), CMPS(R(0), 0) == 0)) {
        R(3) = CT_RETAIL + CT_RETAIL_DEFAULT;
        return;
    }
    R(3) = LOWMEM;
    R(0) = gm_u16(R(3) + OS_CONSOLE_TYPE_REG);
    R(31) = gm_u32(R(3) + OS_HW_REV);
    R(0) = REC(R(0) & CONSOLE_DEV_FLAG);
    int kind = 3;                                            /* 0 development, 1 retail, 2 NDEV, 3 by MEM2 */
    if (R(0) != 0) {
        R(0) = gm_u16(R(3) + OS_CONSOLE_TYPE_REG);
        R(3) = R(0) & ~CONSOLE_DEV_FLAG & 0xFFFFu;
        R(0) = R(3) - 2;
        if (CMPU(R(0), 1) <= 0) kind = 0;
        else if ((R(0) = R(3) - 513, CMPU(R(0), 1) <= 0)) kind = 1;
        else if (CMPS(R(3), 515) == 0) kind = 0;
        else if (CMPS(R(3), 768) == 0) kind = 2;
    }
    if (kind == 0) {
        int i = ct_pick(GM_PASS);
        if (i >= 0) { R(3) = ct_code[i]; return; }
        if (CR_BIT(ctx, 1)) { R(3) = ct_code[4]; return; }   /* (ble of the last compare: above 17) */
        kind = 1;
    }
    if (kind == 1) {
        int i = ct_pick(GM_PASS);
        if (i >= 0) { R(3) = CT_RETAIL + ct_code[i]; return; }
        if (CR_BIT(ctx, 1)) { R(3) = CT_RETAIL + ct_code[4]; return; }
        kind = 2;
    }
    if (kind == 2) { R(3) = CT_NDEV; return; }
    CALL(0x801AA040u, F_OS_GET_PHYS_MEM2_SIZE);
    int i = ct_pick(GM_PASS);
    if (i < 0 && !CR_BIT(ctx, 1)) {
        R(3) = gm_u32(SDA(SDA_BOOT_INFO));
        R(3) = gm_u32(R(3) + BI_CONSOLE_TYPE);
        return;
    }
    if (i < 0) i = 4;
    R(0) = R(3) + MEM2_64MB_NEG;
    R(3) = CT_RETAIL;
    CMPU(R(0), 0);
    R(3) += ct_code[i];
    if (R(0) == 0) R(3) = ct_code[i];
}

/* ================================================================== the arenas, cleared at boot
   ClearArena() / ClearMEM2Arena(): a cold boot zeroes the whole arena (DCZeroRange) and flushes
   its top 256 KB; a restart keeps the area __OSRebootParams names (the part of it in this arena:
   below it, then above it). arena_clear does one "zero [lo, hi), flush the top" step as compiled:
   r31 = the size, r30 = where the flushed tail starts. */
static void arena_zero_flush(GM_CTX, uint32_t ra) {        /* r3 = lo, r31 = size */
    R(0) = ARENA_FLUSH_TAIL;
    if (CMPU(R(31), R(0)) > 0) { R(30) = R(31) + (0u - ARENA_FLUSH_TAIL); R(30) = R(3) + R(30); }
    else R(30) = R(3);
    R(4) = R(31);
    CALL(ra + 0x24, F_DC_ZERO_RANGE);
    R(3) = R(30);
    R(4) = ARENA_FLUSH_TAIL;
    CALL(ra + 0x30, F_DC_FLUSH_RANGE);
}
/* hi - lo of the arena (the getters as the original calls them: hi, lo, lo again) */
static void arena_whole(GM_CTX, uint32_t ra, uint32_t get_hi, uint32_t get_lo) {
    CALL(ra, get_hi);
    R(31) = R(3);
    CALL(ra + 8, get_lo);
    R(31) = R(31) - R(3);
    CALL(ra + 0x10, get_lo);
    arena_zero_flush(GM_PASS, ra + 0x10);
}
static void arena_clear(GM_CTX, uint32_t ra0, uint32_t get_hi, uint32_t get_lo, int mem2) {
    CALL(ra0, F_OS_GET_RESET_CODE);
    R(0) = REC(i2_rotl(R(3), 1) & 1u);
    if (R(0) == 0) { arena_whole(GM_PASS, ra0 + 0x0C, get_hi, get_lo); return; }
    R(31) = REBOOT_PARAMS;
    R(0) = gm_u32(R(31) + RP_SAVE_LO);
    int whole;
    if (!mem2) {
        whole = CMPS(R(0), 0) == 0 || (R(0) = REC(R(0) & MEM_REGION_MASK), R(0) != 0);
    } else {
        whole = CMPS(R(0), 0) == 0;
        if (!whole) { R(3) = R(0) & MEM_REGION_MASK; R(0) = R(3) + (0u - MEM2_REGION); whole = CMPU(R(0), 0) != 0; }
    }
    uint32_t rb = ra0 + (mem2 ? 8u : 0u);                    /* (MEM2's test is an instruction longer) */
    if (whole) { arena_whole(GM_PASS, rb + 0x70, get_hi, get_lo); return; }
    CALL(rb + 0xB8, get_lo);
    R(0) = gm_u32(R(31) + RP_SAVE_LO);
    if (CMPU(R(3), R(0)) >= 0) return;                       /* the kept area is below the arena */
    CALL(rb + 0xC8, get_hi);
    R(0) = gm_u32(R(31) + RP_SAVE_LO);
    if (CMPU(R(3), R(0)) <= 0) { arena_whole(GM_PASS, rb + 0xD8, get_hi, get_lo); return; }
    /* below the kept area, then above it */
    CALL(rb + 0x120, get_lo);
    R(0) = gm_u32(R(31) + RP_SAVE_LO);
    R(31) = R(0) - R(3);
    CALL(rb + 0x12C, get_lo);
    arena_zero_flush(GM_PASS, rb + 0x12C);
    R(3) = REBOOT_PARAMS;
    R(31) = gm_u32(R(3) + RP_SAVE_HI);
    CALL(rb + 0x16C, get_hi);
    if (CMPU(R(3), R(31)) <= 0) return;
    CALL(rb + 0x178, get_hi);
    R(4) = R(3) - R(31);
    R(0) = ARENA_FLUSH_TAIL;
    if (CMPU(R(4), R(0)) > 0) { R(30) = R(4) + (0u - ARENA_FLUSH_TAIL); R(30) = R(31) + R(30); }
    else R(30) = R(31);
    R(3) = R(31);
    CALL(rb + 0x1A0, F_DC_ZERO_RANGE);
    R(3) = R(30);
    R(4) = ARENA_FLUSH_TAIL;
    CALL(rb + 0x1AC, F_DC_FLUSH_RANGE);
}
GM_HLE_VOID(ClearArena, 0, 0) {
    I2_FN(0x801AA140); uint32_t lr = ctx->lr; (void)lr;
    arena_clear(GM_PASS, 0x801AA158u, F_OS_GET_ARENA_HI, F_OS_GET_ARENA_LO, 0);
}
GM_HLE_VOID(ClearMEM2Arena, 0, 0) {
    I2_FN(0x801AA320); uint32_t lr = ctx->lr; (void)lr;
    arena_clear(GM_PASS, 0x801AA338u, F_OS_GET_MEM2_ARENA_HI, F_OS_GET_MEM2_ARENA_LO, 1);
}

/* ================================================================== OSInit's report
   ReportOSInfo(): the banner, the console type, the IOS version and build date, the memory size
   and the arenas, through OSReport */
#define STR_BANNER              72
#define STR_KERNEL_BUILT        88
#define STR_DATE                112
#define STR_TIME                124
#define STR_CONSOLE_TYPE        136
#define STR_IOS_VERSION         384
#define STR_IOS_BUILT           412
#define STR_MEMORY              424
#define STR_MEM1_ARENA          440
#define STR_MEM2_ARENA          468
#define CT_KIND_MASK            0xF0000000u
#define CT_KIND_RETAIL          0x10000000u
#define CT_KIND_NDEV            0x20000000u
static const uint32_t ri_dev_val[4] = { 0x11, 0x12, 0x20, 0x100 };
static const int32_t  ri_dev_str[4] = { 152, 176, 204, -1 };          /* (-1: the string in the small data) */
static const uint32_t ri_ret_val[6] = { 0x21, 0x20, 0x12, 0x11, 0x10, 0x8 };
static const int32_t  ri_ret_str[6] = { 244, 256, 268, 280, 292, 304 };
static const uint32_t ri_dev_ra[4]  = { 0x801AA5F0u, 0x801AA600u, 0x801AA610u, 0x801AA620u };
static const uint32_t ri_ret_ra[6]  = { 0x801AA67Cu, 0x801AA68Cu, 0x801AA69Cu, 0x801AA6ACu, 0x801AA6BCu, 0x801AA6CCu };
GM_HLE_VOID(ReportOSInfo, 0, 0) {
    I2_FN(0x801AA550); uint32_t lr = ctx->lr; (void)lr;
    R(31) = OS_STRINGS;
    R(3) = R(31) + STR_BANNER;
    CRCLR6(); CALL(0x801AA578u, F_OS_REPORT);
    R(3) = R(31) + STR_KERNEL_BUILT;
    R(4) = R(31) + STR_DATE;
    R(5) = R(31) + STR_TIME;
    CRCLR6(); CALL(0x801AA58Cu, F_OS_REPORT);
    R(3) = R(31) + STR_CONSOLE_TYPE;
    CRCLR6(); CALL(0x801AA598u, F_OS_REPORT);
    CALL(0x801AA59Cu, F_OS_GET_CONSOLE_TYPE);
    R(4) = REC(R(3) & CT_KIND_MASK);
    if (R(4) == 0) {                                         /* a development console */
        int i;
        for (i = 0; i < 4; i++) if (CMPU(R(3), ri_dev_val[i]) == 0) break;
        if (i < 4) {
            R(3) = ri_dev_str[i] < 0 ? SDA(SDA_STR_RETAIL_MEM) : R(31) + (uint32_t)ri_dev_str[i];
            CRCLR6(); CALL(ri_dev_ra[i], F_OS_REPORT);
        } else {
            R(4) = R(3);
            R(3) = R(31) + 232;
            CRCLR6(); CALL(0x801AA634u, F_OS_REPORT);
        }
    } else if ((R(0) = R(4) + (0u - CT_KIND_RETAIL), CMPU(R(0), 0) == 0)) {
        R(0) = R(3) + (0u - CT_KIND_RETAIL);
        int i;
        for (i = 0; i < 6; i++) if (CMPU(R(0), ri_ret_val[i]) == 0) break;
        if (i < 6) {
            R(3) = R(31) + (uint32_t)ri_ret_str[i];
            CRCLR6(); CALL(ri_ret_ra[i], F_OS_REPORT);
        } else {
            R(4) = R(3);
            R(3) = R(31) + 328;
            CRCLR6(); CALL(0x801AA6E0u, F_OS_REPORT);
        }
    } else if ((R(0) = R(4) + (0u - CT_KIND_NDEV), CMPU(R(0), 0) == 0)) {
        R(4) = R(3) & 0x0FFFFFFFu;
        R(3) = R(31) + 356;
        R(4) = R(4) - 3;
        CRCLR6(); CALL(0x801AA6F8u, F_OS_REPORT);
    } else {
        R(4) = R(3);
        R(3) = SDA(SDA_STR_UNKNOWN_CONSOLE);
        CRCLR6(); CALL(0x801AA70Cu, F_OS_REPORT);
    }
    /* the IOS version and its build date */
    R(4) = LOWMEM_UNCACHED;
    R(3) = R(31) + STR_IOS_VERSION;
    R(0) = gm_u32(R(4) + OS_IOS_VERSION);
    R(30) = gm_u32(R(4) + OS_IOS_BUILD_DATE);
    R(4) = i2_rotl(R(0), 16) & 0xFFu;
    R(5) = i2_rotl(R(0), 24) & 0xFFu;
    R(6) = R(0) & 0xFFu;
    CRCLR6(); CALL(0x801AA730u, F_OS_REPORT);
    R(3) = i2_rotl(R(30), 28) & 0xFu;
    R(6) = i2_rotl(R(30), 12) & 0xFu;
    R(4) = (uint32_t)((int32_t)R(3) * 10);
    R(5) = i2_rotl(R(30), 20) & 0xFu;
    R(0) = R(30) & 0xFu;
    R(8) = i2_rotl(R(30), 16) & 0xFu;
    R(4) = R(0) + R(4);
    R(7) = i2_rotl(R(30), 24) & 0xFu;
    R(6) = (uint32_t)((int32_t)R(6) * 10);
    R(3) = R(31) + STR_IOS_BUILT;
    R(0) = R(4) + 2000;
    R(4) = R(8) + R(6);
    R(5) = (uint32_t)((int32_t)R(5) * 10);
    R(6) = R(0) & 0xFFFFu;
    R(4) = R(4) & 0xFFu;
    R(0) = R(7) + R(5);
    R(5) = R(0) & 0xFFu;
    CRCLR6(); CALL(0x801AA77Cu, F_OS_REPORT);
    /* the memory and the arenas */
    CALL(0x801AA780u, F_OS_GET_SIM_MEM2_SIZE);
    R(30) = R(3);
    CALL(0x801AA788u, F_OS_GET_SIM_MEM1_SIZE);
    R(0) = R(3) + R(30);
    R(3) = R(31) + STR_MEMORY;
    R(4) = i2_rotl(R(0), 12) & 0xFFFu;
    CRCLR6(); CALL(0x801AA79Cu, F_OS_REPORT);
    CALL(0x801AA7A0u, F_OS_GET_MEM1_ARENA_HI);
    R(30) = R(3);
    CALL(0x801AA7A8u, F_OS_GET_MEM1_ARENA_LO);
    R(4) = R(3);
    R(5) = R(30);
    R(3) = R(31) + STR_MEM1_ARENA;
    CRCLR6(); CALL(0x801AA7BCu, F_OS_REPORT);
    CALL(0x801AA7C0u, F_OS_GET_MEM2_ARENA_HI);
    R(30) = R(3);
    CALL(0x801AA7C8u, F_OS_GET_MEM2_ARENA_LO);
    R(4) = R(3);
    R(5) = R(30);
    R(3) = R(31) + STR_MEM2_ARENA;
    CRCLR6(); CALL(0x801AA7DCu, F_OS_REPORT);
}

/* ================================================================== OSInit
   OSInit(): once. The start time; interrupts off; the exec parameters; the performance counters
   cleared, HID4, no speculation, non-IEEE mode; the boot info and the debugger words (from BI2 when
   there is one); the MEM1 / MEM2 arenas from the OS globals (or the linker's arena start, rounded
   up to 32 when a debugger is there); then every OS part's init in turn, the report, the arenas
   cleared, interrupts on, the IPC client, STM / SC (waiting until SC has read the settings) and the
   network's OS side; the memory and IOS version checks (OSFatal when the IOS is older than the
   title wants), DVD (with the inquiry when no console type is known), the disc check for the
   system menu's own type, the play time and the play record. */
#define LINK_ARENA_LO           0x80441C40u /* (lis 0x8044, addi 7232: the linker's arena start) */
#define LINK_ARENA_LO_DEBUG     0x8043FC40u /* (lis 0x8044, addi -960: with a debugger, by use) */
#define MEM1_ARENA_HI_DEFAULT   0x81700000u
#define MEM2_ARENA_LO_MIN       0x90000000u
#define MEM2_ARENA_LO_SKIP      0x90000800u /* (an arena low end in the first 2 KB of MEM2 starts past it) */
#define BI2_DEBUG_MONITOR       12          /* BI2 + 12: the debug monitor size word */
#define BI2_PAD_SPEC            36
#define BOOT_ARENA_LO_W         48          /* OSBootInfo + 48 / + 52: the arena bounds */
#define BOOT_ARENA_HI_W         52
#define DEBUGGER_PRESENT_MIN    2           /* *SDA_BI2_DEBUG >= 2: a debugger is attached */
#define STR_MEM_FLAG_A          496
#define STR_PANIC_FMT           576
#define STR_MEM_FLAG_B          600
#define STR_IOS_TOO_OLD         688
#define STR_IOS_FATAL           784
#define PANIC_LINE_MEM_A        1153
#define PANIC_LINE_MEM_B        1171
#define PANIC_LINE_IOS          1236
#define MEM_FLAG_BAD            129         /* (0x81) */
#define CONSOLE_TYPE_DEV_DRIVE  0x9000u     /* (lis 1, addi -28672) */
#define APP_TYPE_IPL_DEFAULT    64
#define APP_TYPE_CHANNEL        0x80
#define DVD_ID_SIZE             32
static uint32_t osinit_bi2_debug(GM_CTX) {                  /* *SDA_BI2_DEBUG < 2 (no debugger) as compiled: 1 = below */
    R(4) = gm_u32(SDA(SDA_BI2_DEBUG));
    if (CMPS(R(4), 0) == 0) return 0;
    R(0) = gm_u32(R(4));
    return CMPU(R(0), DEBUGGER_PRESENT_MIN) < 0;
}
static void osinit_debug_arena(GM_CTX) {                   /* the arena start, rounded up to 32 */
    R(3) = LINK_ARENA_LO_DEBUG;
    R(0) = R(3) + 31;
    R(3) = R(0) & ~31u;
}
GM_HLE_VOID(OSInit, 0, 0) {
    I2_FN(0x801AA800); uint32_t lr = ctx->lr; gptr f = gm_frame_sp;
    R(31) = OS_STRINGS;
    R(30) = REBOOT_PARAMS;
    R(0) = gm_u32(SDA(SDA_OS_INITIALIZED));
    if (CMPS(R(0), 0) != 0) return;
    R(0) = 1;
    gm_set_u32(SDA(SDA_OS_INITIALIZED), R(0));
    CALL(0x801AA844u, F_OS_GET_SYSTEM_TIME);
    gm_set_u32(SDA(SDA_START_TIME_LO), R(4));
    gm_set_u32(SDA(SDA_START_TIME_HI), R(3));
    CALL(0x801AA850u, F_OS_DISABLE_INTERRUPTS);
    R(3) = R(30);
    CALL(0x801AA858u, F_OS_GET_EXEC_PARAMS);
    static const uint32_t perf[6] = { F_PPC_MTMMCR0, F_PPC_MTMMCR1, F_PPC_MTPMC1, F_PPC_MTPMC2, F_PPC_MTPMC3, F_PPC_MTPMC4 };
    for (int i = 0; i < 6; i++) { R(3) = 0; CALL(0x801AA860u + 8u * (uint32_t)i, perf[i]); }
    R(3) = HID4_INIT;
    CALL(0x801AA890u, F_PPC_MTHID4);
    CALL(0x801AA894u, F_PPC_DISABLE_SPEC);
    CALL(0x801AA898u, F_PPC_SET_FP_NON_IEEE);
    /* the boot info and the debugger's words */
    R(0) = 0;
    R(4) = LOWMEM;
    gm_set_u32(SDA(SDA_BOOT_INFO), R(4));
    gm_set_u32(SDA(SDA_BI2_DEBUG), R(0));
    gm_set_u32(SDA(SDA_BI2_PRESENT), R(0));
    R(5) = gm_u32(R(4) + BOOT_BI2);
    if (CMPS(R(5), 0) != 0) {
        R(3) = R(5) + BI2_DEBUG_MONITOR;
        gm_set_u32(SDA(SDA_BI2_DEBUG), R(3));
        R(0) = gm_u32(R(5) + BI2_PAD_SPEC);
        gm_set_u32(SDA(SDA_PAD_SPEC_DEBUG), R(0));
        R(0) = gm_u32(R(5) + BI2_DEBUG_MONITOR);
        gm_set_u8(R(4) + OS_DEBUG_FLAG_A, (uint8_t)R(0));
        R(0) = gm_u32(SDA(SDA_PAD_SPEC_DEBUG));
        gm_set_u8(R(4) + OS_DEBUG_FLAG_B, (uint8_t)R(0));
    } else {
        R(0) = gm_u32(R(4) + BOOT_ARENA_HI_W);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u8(R(4) + OS_DEBUG_FLAG_A);
            R(0) = SDA(SDA_DB_DEBUG_FLAG);
            gm_set_u32(SDA(SDA_DB_DEBUG_FLAG), R(3));
            gm_set_u32(SDA(SDA_BI2_DEBUG), R(0));
            R(0) = gm_u8(R(4) + OS_DEBUG_FLAG_B);
            gm_set_u32(SDA(SDA_PAD_SPEC_DEBUG), R(0));
        }
    }
    R(0) = 1;
    gm_set_u32(SDA(SDA_BI2_PRESENT), R(0));
    /* MEM1's arena */
    R(4) = LOWMEM;
    R(3) = gm_u32(R(4) + OS_MEM1_ARENA_LO);
    if (CMPS(R(3), 0) == 0) {
        R(3) = LINK_ARENA_LO;
        R(0) = REC(R(3) & MEM_REGION_MASK);
        if (R(0) != 0) {
            R(3) = R(4) + 16384;
        } else {
            R(4) = gm_u32(SDA(SDA_BOOT_INFO));
            R(0) = gm_u32(R(4) + BOOT_ARENA_LO_W);
            if (CMPS(R(0), 0) != 0) R(3) = R(0);
            R(4) = gm_u32(SDA(SDA_BOOT_INFO));
            R(0) = gm_u32(R(4) + BOOT_ARENA_LO_W);
            if (CMPS(R(0), 0) == 0 && osinit_bi2_debug(GM_PASS)) osinit_debug_arena(GM_PASS);
        }
    }
    CALL(0x801AA984u, F_OS_SET_MEM1_ARENA_LO);
    R(3) = LOWMEM;
    R(3) = gm_u32(R(3) + OS_MEM1_ARENA_HI);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(SDA(SDA_BOOT_INFO));
        R(3) = gm_u32(R(3) + BOOT_ARENA_HI_W);
        if (CMPS(R(3), 0) == 0) R(3) = MEM1_ARENA_HI_DEFAULT;
    }
    CALL(0x801AA9B0u, F_OS_SET_MEM1_ARENA_HI);
    /* MEM2's arena */
    R(3) = LOWMEM;
    R(3) = gm_u32(R(3) + OS_MEM2_ARENA_LO);
    if (CMPS(R(3), 0) != 0) {
        R(5) = LINK_ARENA_LO;
        R(4) = R(5) & MEM_REGION_MASK;
        R(0) = R(4) + (0u - MEM2_REGION);
        if (CMPU(R(0), 0) == 0) {
            R(3) = R(5);
            if (osinit_bi2_debug(GM_PASS)) osinit_debug_arena(GM_PASS);
        } else {
            R(4) = MEM2_ARENA_LO_MIN;
            if (CMPU(R(3), R(4)) >= 0) {
                R(0) = R(4) + 2048;
                if (CMPU(R(3), R(0)) < 0) R(3) = R(0);
            }
        }
        CALL(0x801AAA28u, F_OS_SET_MEM2_ARENA_LO);
    }
    R(3) = LOWMEM;
    R(3) = gm_u32(R(3) + OS_MEM2_ARENA_HI);
    if (CMPS(R(3), 0) != 0) CALL(0x801AAA3Cu, F_OS_SET_MEM2_ARENA_HI);
    /* the OS's parts */
    static const uint32_t parts[13] = { F_OS_INIT_IPC_BUFFER, F_OS_EXCEPTION_INIT, F_OS_INIT_SYSTEM_CALL, F_OS_INIT_ALARM,
        F_OS_MODULE_INIT, F_OS_INTERRUPT_INIT, F_OS_CONTEXT_INIT, F_OS_CACHE_INIT, F_EXI_INIT, F_SI_INIT,
        F_OS_INIT_SRAM, F_OS_THREAD_INIT, F_OS_INIT_AUDIO_SYSTEM };
    for (int i = 0; i < 13; i++) CALL(0x801AAA40u + 4u * (uint32_t)i, parts[i]);
    CALL(0x801AAA74u, F_PPC_MFHID2);
    R(3) &= HID2_DCHERR_OFF;
    CALL(0x801AAA7Cu, F_PPC_MTHID2);
    R(0) = gm_u32(SDA(SDA_IN_IPL));
    if (CMPS(R(0), 0) == 0) CALL(0x801AAA8Cu, F_OS_INIT_MEM_PROTECT);
    CALL(0x801AAA90u, F_REPORT_OS_INFO);
    R(4) = gm_u32(SDA(SDA_VERSION_STRING));
    R(3) = SDA(SDA_FMT_S);
    CRCLR6(); CALL(0x801AAAA0u, F_OS_REPORT);
    R(3) = gm_u32(SDA(SDA_BI2_DEBUG));
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(3));
        if (CMPU(R(0), DEBUGGER_PRESENT_MIN) >= 0) CALL(0x801AAABCu, F_ENABLE_METROTRK_INTS);
    }
    R(0) = gm_u32(SDA(SDA_IN_RESTART));
    if (CMPS(R(0), 0) == 0 && (R(0) = gm_u32(SDA(SDA_NO_CLEAR)), CMPS(R(0), 0) == 0)) {
        CALL(0x801AAAD8u, F_CLEAR_ARENA);
        CALL(0x801AAADCu, F_CLEAR_MEM2_ARENA);
    }
    CALL(0x801AAAE0u, F_OS_ENABLE_INTERRUPTS);
    CALL(0x801AAAE4u, F_IPC_CLT_INIT);
    R(0) = gm_u32(SDA(SDA_IN_RESTART));
    if (CMPS(R(0), 0) == 0 && (R(0) = gm_u32(SDA(SDA_NO_CLEAR)), CMPS(R(0), 0) == 0)) {
        CALL(0x801AAB00u, F_OS_INIT_STM);
        CALL(0x801AAB04u, F_SC_INIT);
        for (;;) {                                           /* until SC has read the settings */
            CALL(0x801AAB08u, F_SC_CHECK_STATUS);
            if (CMPU(R(3), 1) != 0) break;
            GM_LOOP();
        }
        CALL(0x801AAB14u, F_OS_INIT_NET);
    }
    R(0) = gm_u32(SDA(SDA_IN_IPL));
    if (CMPS(R(0), 0) == 0) {
        /* the memory flags */
        R(3) = LOWMEM;
        R(0) = gm_u8(R(3) + OS_MEMORY_FLAG_A);
        if (CMPS(R(0), MEM_FLAG_BAD) == 0) {
            R(3) = R(31) + STR_MEM_FLAG_A;
            CRCLR6(); CALL(0x801AAB44u, F_OS_REPORT);
            R(5) = R(31) + STR_PANIC_FMT; R(3) = SDA(SDA_FILE_OS_C); R(4) = PANIC_LINE_MEM_A;
            CRCLR6(); CALL(0x801AAB58u, F_OS_PANIC);
        }
        R(3) = LOWMEM;
        R(0) = gm_u8(R(3) + OS_MEMORY_FLAG_B);
        if (CMPS(R(0), MEM_FLAG_BAD) == 0) {
            R(3) = R(31) + STR_MEM_FLAG_B;
            CRCLR6(); CALL(0x801AAB7Cu, F_OS_REPORT);
            R(5) = R(31) + STR_PANIC_FMT; R(3) = SDA(SDA_FILE_OS_C); R(4) = PANIC_LINE_MEM_B;
            CRCLR6(); CALL(0x801AAB90u, F_OS_PANIC);
        }
        /* the IOS version against the one the title wants: an __OSGetIOSRev record at f + 16 */
        R(4) = LOWMEM_UNCACHED;
        R(3) = LOWMEM;
        R(12) = gm_u32(R(4) + OS_IOS_BUILD_DATE);
        R(11) = gm_u32(R(4) + OS_IOS_VERSION);
        R(0) = i2_rotl(R(12), 28) & 0xFu;
        R(7) = i2_rotl(R(12), 12) & 0xFu;
        R(5) = (uint32_t)((int32_t)R(0) * 10);
        R(3) = gm_u32(R(3) + OS_REQUIRED_IOS);
        R(4) = R(12) & 0xFu;
        R(29) = gm_u32(R(2) + (uint32_t)SDA2_FATAL_FG);
        R(8) = i2_rotl(R(11), 16) & 0xFFu;
        gm_set_u8(f + 17, (uint8_t)R(8));
        R(0) = i2_rotl(R(3), 16) & 0xFFFFu;
        R(4) = R(4) + R(5);
        int major = CMPU(R(8), R(0));
        R(6) = i2_rotl(R(12), 20) & 0xFu;
        R(0) = R(4) + 2000;
        R(8) = i2_rotl(R(12), 16) & 0xFu;
        R(10) = i2_rotl(R(11), 8) & 0xFFu;
        R(9) = i2_rotl(R(11), 24) & 0xFFu;
        gm_set_u8(f + 16, (uint8_t)R(10));
        R(7) = (uint32_t)((int32_t)R(7) * 10);
        R(5) = i2_rotl(R(12), 24) & 0xFu;
        R(28) = gm_u32(R(2) + (uint32_t)SDA2_FATAL_BG);
        gm_set_u8(f + 18, (uint8_t)R(9));
        R(10) = R(11) & 0xFFFFFFu;
        R(4) = (uint32_t)((int32_t)R(6) * 10);
        R(6) = R(8) + R(7);
        gm_set_u8(f + 19, (uint8_t)R(11));
        R(4) = R(5) + R(4);
        gm_set_u8(f + 20, (uint8_t)R(6));
        gm_set_u8(f + 21, (uint8_t)R(4));
        gm_set_u16(f + 22, (uint16_t)R(0));
        if (major != 0 || CMPU(R(10), R(3)) < 0) {
            R(3) = R(31) + STR_IOS_TOO_OLD;
            CRCLR6(); CALL(0x801AAC30u, F_OS_REPORT);
            gm_set_u32(f + 12, R(29));
            R(4) = f + 12;
            R(3) = f + 8;
            R(5) = R(31) + STR_IOS_FATAL;
            gm_set_u32(f + 8, R(28));
            CALL(0x801AAC48u, F_OS_FATAL);
            R(5) = R(31) + STR_PANIC_FMT; R(3) = SDA(SDA_FILE_OS_C); R(4) = PANIC_LINE_IOS;
            CRCLR6(); CALL(0x801AAC5Cu, F_OS_PANIC);
        }
        /* the disc */
        CALL(0x801AAC60u, F_DVD_INIT);
        R(0) = gm_u32(SDA(SDA_DVD_INQUIRY_SKIP));
        if (CMPS(R(0), 0) != 0) {
            R(4) = 0x10000u;
            R(3) = LOWMEM;
            R(0) = R(4) - 28672;
            gm_set_u16(R(3) + OS_CONSOLE_TYPE_REG, (uint16_t)R(0));
        } else {
            R(3) = LOWMEM;
            R(0) = gm_u16(R(3) + OS_CONSOLE_TYPE_REG);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(30) + RP_DVD_ID;
                R(4) = DVD_ID_SIZE;
                CALL(0x801AAC9Cu, F_DC_INVALIDATE_RANGE);
                R(5) = F_INQUIRY_CALLBACK;
                R(3) = R(30) + RP_INQUIRY_CMD;
                R(4) = R(30) + RP_DVD_ID;
                CALL(0x801AACB0u, F_DVD_INQUIRY_ASYNC);
            }
        }
        R(0) = gm_u32(SDA(SDA_IN_IPL));
        if (CMPS(R(0), 0) != 0) R(0) = APP_TYPE_IPL_DEFAULT;
        else { R(3) = LOWMEM; R(0) = gm_u8(R(3) + OS_APP_TYPE); }
        if (CMPU(R(0), APP_TYPE_CHANNEL) == 0 && (R(0) = gm_u32(SDA(SDA_NO_CLEAR)), CMPS(R(0), 0) == 0)) {
            CALL(0x801AACE4u, F_DVD_CHECK_DEVICE);
            if (CMPS(R(3), 0) == 0) CALL(0x801AACF0u, F_OS_RETURN_TO_MENU);
        }
    }
    R(0) = gm_u32(SDA(SDA_IN_IPL));
    if (CMPS(R(0), 0) == 0 && (R(0) = gm_u32(SDA(SDA_IN_RESTART)), CMPS(R(0), 0) == 0))
        CALL(0x801AAD0Cu, F_OS_INIT_PLAY_TIME);
    R(0) = gm_u32(SDA(SDA_IN_IPL));
    if (CMPS(R(0), 0) == 0 && (R(0) = gm_u32(SDA(SDA_IN_RESTART)), CMPS(R(0), 0) == 0)
        && (R(0) = gm_u32(SDA(SDA_NO_CLEAR)), CMPS(R(0), 0) == 0))
        CALL(0x801AAD34u, F_OS_START_PLAY_RECORD);
    (void)lr;
}

/* InquiryCallback(result, DVDCommandBlock *block): the drive's inquiry answered - a development
   drive's id with the flag, or 1 (a retail drive) - into the console-type register */
#define DVD_BLOCK_STATE         12
#define DRIVE_INFO              0x8038E540u /* (__OSRebootParams + 32: the inquiry's answer) */
GM_HLE_VOID(InquiryCallback, LOWMEM + OS_CONSOLE_TYPE_REG, 2) {
    R(0) = gm_u32(R(4) + DVD_BLOCK_STATE);
    if (CMPS(R(0), 0) == 0) {
        R(4) = DRIVE_INFO;
        R(3) = LOWMEM;
        R(0) = gm_u16(R(4) + 2);
        R(0) |= CONSOLE_DEV_FLAG;
        gm_set_u16(R(3) + OS_CONSOLE_TYPE_REG, (uint16_t)R(0));
    } else {
        R(3) = LOWMEM;
        R(0) = 1;
        gm_set_u16(R(3) + OS_CONSOLE_TYPE_REG, (uint16_t)R(0));
    }
}

/* ================================================================== the exceptions
   OSExceptionInit(): the debugger's integrator into 0x60 the first time; then each of the 15
   exception vectors: OSExceptionVector's code copied to the exception's address with its number
   patched in (and __OSDBJump at its debugger slot when the debugger marked the exception, or a nop
   there), flushed to memory and out of the instruction cache; then every handler is
   OSDefaultExceptionHandler, in the table at 0x80003000 */
#define EXC_NUM_MASK            0xFFu
GM_HLE_VOID(OSExceptionInit, 0, 0) {
    I2_FN(0x801AAD60); uint32_t lr = ctx->lr; gptr f = gm_frame_sp;
    R(11) = f + 64;
    R(22) = LOWMEM;
    R(26) = F_OS_EXCEPTION_VECTOR;
    R(0) = gm_u32(R(22) + BOOT_DEBUGGER_HOOK);
    R(3) = OS_EXCEPTION_VECTOR_END;
    R(28) = EXC_VECTOR_PATCH;                                /* (lwzu: the patched instruction's address) */
    R(30) = OS_STRINGS;
    int first = CMPS(R(0), 0) == 0;
    R(27) = gm_u32(R(28));
    R(25) = R(3) - R(26);                                    /* the vector's size */
    if (first) {
        R(3) = R(30) + STR_DB_INTEGRATOR;
        CRCLR6(); CALL(0x801AADB4u, F_DB_PRINTF);
        R(4) = F_OS_DB_INTEGRATOR;
        R(3) = R(22) + BOOT_DEBUGGER_HOOK;
        R(5) = OS_DB_INTEGRATOR_END;
        R(21) = R(5) - R(4);
        R(5) = R(21);
        CALL(0x801AADD4u, F_MEMCPY);
        R(4) = R(21);
        R(3) = R(22) + BOOT_DEBUGGER_HOOK;
        CALL(0x801AADE0u, F_DC_FLUSH_RANGE_NOSYNC);
        R(4) = R(21);
        R(3) = R(22) + BOOT_DEBUGGER_HOOK;
        CALL(0x801AADF0u, F_IC_INVALIDATE_RANGE);
    }
    R(31) = F_OS_DB_JUMP;
    R(3) = OS_DB_JUMP_END;
    R(0) = R(31);
    R(24) = R(30) + EXC_LOCATIONS;
    R(29) = 0;
    R(21) = R(3) - R(0);                                     /* __OSDBJump's size */
    R(23) = PPC_NOP;
    R(22) = EXC_VECTOR_DB_SLOT;
    for (;;) {
        int skip = 0;
        R(3) = gm_u32(SDA(SDA_BI2_DEBUG));
        if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(R(3)), CMPU(R(0), DEBUGGER_PRESENT_MIN) >= 0)) {
            R(3) = R(29) & EXC_NUM_MASK;
            CALL(0x801AAE34u, F_DB_IS_EXC_MARKED);
            if (CMPS(R(3), 0) != 0) {                        /* the debugger keeps this one */
                R(3) = R(30) + STR_DB_EXC_MARKED;
                R(4) = R(29) & EXC_NUM_MASK;
                CRCLR6(); CALL(0x801AAE4Cu, F_DB_PRINTF);
                skip = 1;
            }
        }
        if (!skip) {
            R(3) = R(29) & EXC_NUM_MASK;
            R(0) = R(27) | R(3);
            gm_set_u32(R(28), R(0));                         /* li r3, <number> */
            CALL(0x801AAE60u, F_DB_IS_EXC_MARKED);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30) + STR_DB_EXC_INSTALLED;
                R(4) = R(29) & EXC_NUM_MASK;
                CRCLR6(); CALL(0x801AAE78u, F_DB_PRINTF);
                R(5) = R(21);
                R(3) = R(22);
                R(4) = R(31);
                CALL(0x801AAE88u, F_MEMCPY);
            } else {                                         /* the debugger slot: nops, 8 a pass then 1 */
                int pos = CMPU(R(21), 0);
                R(3) = R(21) + 3;
                R(4) = R(22);
                R(3) = i2_rotl(R(3), 30) & 0x3FFFFFFFu;
                if (pos > 0) {
                    R(0) = REC(i2_rotl(R(3), 29) & 0x1FFFFFFFu);
                    ctx->ctr = R(0);
                    int rest = 1;
                    if (R(0) != 0) {
                        for (;;) {
                            for (uint32_t k = 0; k < 32; k += 4) gm_set_u32(R(4) + k, R(23));
                            R(4) += 32;
                            if (--ctx->ctr == 0) break;
                            GM_LOOP();
                        }
                        R(3) = REC(R(3) & 7u);
                        rest = R(3) != 0;
                    }
                    if (rest) {
                        ctx->ctr = R(3);
                        for (;;) {
                            gm_set_u32(R(4), R(23));
                            R(4) += 4;
                            if (--ctx->ctr == 0) break;
                            GM_LOOP();
                        }
                    }
                }
            }
            /* the vector into place */
            R(0) = LSL2(R(29));
            R(4) = R(26);
            R(3) = gm_u32(R(24) + R(0));
            R(5) = R(25);
            R(20) = R(3) + LOWMEM;
            R(3) = R(20);
            CALL(0x801AAF08u, F_MEMCPY);
            R(3) = R(20);
            R(4) = R(25);
            CALL(0x801AAF14u, F_DC_FLUSH_RANGE_NOSYNC);
            R(3) = R(20);
            R(4) = R(25);
            CALL(0x801AAF24u, F_IC_INVALIDATE_RANGE);
        }
        R(29) += 1;
        if (CMPU(R(29), EXC_COUNT) >= 0) break;
        GM_LOOP();
    }
    R(3) = LOWMEM;
    R(5) = F_OS_DEFAULT_EXC_HANDLER;
    R(4) = R(3) + (EXC_TABLE - LOWMEM);
    gm_set_u32(SDA(SDA_EXC_TABLE), R(4));
    R(3) = R(30) + STR_DB_EXC_DONE;
    for (uint32_t k = 0; k < 4u * EXC_COUNT; k += 4) {
        if (k) R(4) = gm_u32(SDA(SDA_EXC_TABLE));
        gm_set_u32(R(4) + k, R(5));
    }
    gm_set_u32(R(28), R(27));                                /* the vector's instruction as it was */
    CRCLR6(); CALL(0x801AAFC8u, F_DB_PRINTF);
    R(11) = f + 64;
    (void)lr;
}

/* __OSSetExceptionHandler(n, handler): the table's entry n, the old one returned;
   __OSGetExceptionHandler(n) */
GM_HLE_INT(__OSSetExceptionHandler, gm_u32(SDA(SDA_EXC_TABLE)), 4 * EXC_COUNT) {
    R(5) = gm_u32(SDA(SDA_EXC_TABLE));
    R(0) = LSL2(R(3));
    R(3) = gm_u32(R(5) + R(0));
    gm_set_u32(R(5) + R(0), R(4));
}
GM_HLE_INT(__OSGetExceptionHandler, 0, 0) {
    R(4) = gm_u32(SDA(SDA_EXC_TABLE));
    R(0) = LSL2(R(3));
    R(3) = gm_u32(R(4) + R(0));
}

/* __OSPSInit(): paired singles on (HID2), the instruction cache flash-invalidated, every GQR 0 */
GM_HLE_VOID(__OSPSInit, 0, 0) {
    I2_FN(0x801AB150); uint32_t lr = ctx->lr; (void)lr;
    CALL(0x801AB160u, F_PPC_MFHID2);
    R(3) |= HID2_LSQE_WPE_PSE;
    CALL(0x801AB168u, F_PPC_MTHID2);
    CALL(0x801AB16Cu, F_IC_FLASH_INVALIDATE);
    R(3) = 0;
    for (int i = 0; i < 8; i++) ctx->gqr[i] = R(3);
}

/* OSRegisterVersion(id): OSReport("%s\n", id) (b OSReport) */
GM_HLE_VOID(OSRegisterVersion, 0, 0) {
    R(4) = R(3);
    R(3) = SDA(SDA_FMT_S);
    CRCLR6();
    GM_TAIL(F_OS_REPORT, 0);
}

/* fn_801AB1D0 (by use: the game code as a string): the system menu's name, else the disc's game
   code at 0x80003194 when its first letter is a digit or A-Z, else the one at 0x80003180 - its four
   letters and a terminator into r13 - 20512, returned */
#define GAME_CODE_LEN           4
GM_HLE_INT(fn_801AB1D0, SDA(SDA_GAME_CODE), GAME_CODE_LEN + 1) {
    R(0) = gm_u32(SDA(SDA_IN_IPL));
    R(3) = LOWMEM;
    R(6) = R(3) + OS_GAME_CODE;
    if (CMPS(R(0), 0) != 0) {
        R(6) = gm_u32(SDA(SDA_APP_NAME));
    } else {
        R(3) = gm_u8(R(3) + OS_GAME_CODE);
        R(0) = (uint32_t)(int8_t)R(3);
        int alt;
        if (CMPS(R(0), '0') < 0) alt = 1;
        else if (CMPS(R(0), '9') > 0 && CMPS(R(0), 'A') < 0) alt = 1;
        else { R(0) = (uint32_t)(int8_t)R(3); alt = CMPS(R(0), 'Z') > 0; }   /* (a digit is compared with 'Z' too) */
        if (alt) { R(3) = LOWMEM; R(6) = R(3) + OS_GAME_CODE_ALT; }
    }
    R(0) = gm_u8(R(6) + 0);
    R(5) = SDA(SDA_GAME_CODE);
    gm_set_u8(SDA(SDA_GAME_CODE), (uint8_t)R(0));
    R(0) = 0;
    R(3) = gm_u8(R(6) + 1);
    gm_set_u8(R(5) + 1, (uint8_t)R(3));
    R(3) = SDA(SDA_GAME_CODE);
    R(4) = gm_u8(R(6) + 2);
    gm_set_u8(R(5) + 2, (uint8_t)R(4));
    R(4) = gm_u8(R(6) + 3);
    gm_set_u8(R(5) + 3, (uint8_t)R(4));
    gm_set_u8(R(5) + 4, (uint8_t)R(0));
}

/* OSGetAppType(): 64 for the system menu, else the OS global's */
GM_HLE_INT(OSGetAppType, 0, 0) {
    R(0) = gm_u32(SDA(SDA_IN_IPL));
    if (CMPS(R(0), 0) != 0) { R(3) = APP_TYPE_IPL_DEFAULT; return; }
    R(3) = LOWMEM;
    R(3) = gm_u8(R(3) + OS_APP_TYPE);
}

/* ================================================================== the alarms (the public side;
   the queue's insert and the cancel are rt_osalarm.c's)
   OSAlarm: handler +0, tag +4, fire time +8 (hi) / +12 (lo), prev +16, next +20, period +24 / +28,
   start +32 / +36, user data +40. The queue: r13 - 20480 (head, tail). */
#define ALARM_HANDLER           0
#define ALARM_TAG               4
#define ALARM_FIRE_HI           8
#define ALARM_FIRE_LO           12
#define ALARM_PREV              16
#define ALARM_NEXT              20
#define ALARM_PERIOD_HI         24
#define ALARM_PERIOD_LO         28
#define ALARM_START_HI          32
#define ALARM_START_LO          36
#define ALARM_USER_DATA         40
#define ALARM_SIZE              48
#define SIGN                    0x80000000u
#define F_OS_TIME_TO_SYSTEM     0x801B6020u
#define F_DECREMENTER_CALLBACK  0x801AB760u
#define F_OS_REGISTER_SHUTDOWN_FN 0x801B32D0u
#define ALARM_RESET_INFO        0x80332760u /* OnReset's OSShutdownFunctionInfo */
#define F_OS_LOAD_CONTEXT       0x801ACE30u
#define F_OS_CLEAR_CONTEXT      0x801ACF80u
#define F_OS_SET_CURRENT_CONTEXT 0x801ACD40u
#define F_OS_DISABLE_SCHEDULER  0x801B4B70u
#define F_OS_ENABLE_SCHEDULER   0x801B4BB0u
#define F_OS_RESCHEDULE         0x801B50D0u
#define EXC_DECREMENTER         8

/* the carry forms: addc / adde / subfc (b - a) / subfe */
static inline uint32_t addc_(ppc_context *ctx, uint32_t a, uint32_t b) { uint64_t t = (uint64_t)a + b; ctx->xer_ca = (uint32_t)(t >> 32); return (uint32_t)t; }
static inline uint32_t adde_(ppc_context *ctx, uint32_t a, uint32_t b) { uint64_t t = (uint64_t)a + b + ctx->xer_ca; ctx->xer_ca = (uint32_t)(t >> 32); return (uint32_t)t; }
static inline uint32_t subfc_(ppc_context *ctx, uint32_t a, uint32_t b) { uint64_t t = (uint64_t)(uint32_t)~a + b + 1; ctx->xer_ca = (uint32_t)(t >> 32); return (uint32_t)t; }
static inline uint32_t subfe_(ppc_context *ctx, uint32_t a, uint32_t b) { uint64_t t = (uint64_t)(uint32_t)~a + b + ctx->xer_ca; ctx->xer_ca = (uint32_t)(t >> 32); return (uint32_t)t; }
#define ADDC(a, b)  addc_(ctx, (a), (b))
#define ADDE(a, b)  adde_(ctx, (a), (b))
#define SUBFC(a, b) subfc_(ctx, (a), (b))
#define SUBFE(a, b) subfe_(ctx, (a), (b))
/* the compiler's signed 64-bit "a < b" over (hi ^ SIGN, lo) pairs: subfc / subfe / subfe / neg.,
   the result in rd (1: less) and CR0 */
static uint32_t lt64(GM_CTX, int rd, int rlo, uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2) {
    R(rlo) = SUBFC(x1, y1);                                  /* subfc rlo, x1, y1 */
    R(rd) = SUBFE(x2, y2);                                   /* subfe rd, x2, y2 */
    R(rd) = SUBFE(y2, y2);                                   /* subfe rd, y2, y2 */
    R(rd) = (uint32_t)-(int32_t)R(rd);
    CR0(ctx, R(rd));
    return R(rd);
}

/* OSSetAlarm(alarm, tick (r5:r6), handler): interrupts off, no period, fire at now + tick, into the
   queue (InsertAlarm), interrupts back */
GM_HLE_VOID(OSSetAlarm, GM_ARG(0), ALARM_SIZE, SDA(SDA_ALARM_QUEUE), 8) {
    I2_FN(0x801AB540); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(11) = f + 32;
    R(27) = R(3);
    R(29) = R(5);
    R(28) = R(6);
    R(30) = R(7);
    CALL(0x801AB568u, F_OS_DISABLE_INTERRUPTS);
    R(0) = 0;
    gm_set_u32(R(27) + ALARM_PERIOD_LO, R(0));
    R(31) = R(3);
    gm_set_u32(R(27) + ALARM_PERIOD_HI, R(0));
    CALL(0x801AB57Cu, F_OS_GET_SYSTEM_TIME);
    R(6) = ADDC(R(28), R(4));
    R(7) = R(30);
    R(5) = ADDE(R(29), R(3));
    R(3) = R(27);
    CALL(0x801AB590u, F_INSERT_ALARM);
    R(3) = R(31);
    CALL(0x801AB598u, F_OS_RESTORE_INTERRUPTS);
    R(11) = f + 32;
}

/* OSSetPeriodicAlarm(alarm, start (r5:r6), period (r7:r8), handler (r9)): the period and the start
   (as system time) into the alarm, inserted with no fire time of its own */
GM_HLE_VOID(OSSetPeriodicAlarm, GM_ARG(0), ALARM_SIZE, SDA(SDA_ALARM_QUEUE), 8) {
    I2_FN(0x801AB5B0); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(11) = f + 32;
    R(26) = R(3);
    R(28) = R(5);
    R(27) = R(6);
    R(29) = R(7);
    R(31) = R(8);
    R(30) = R(9);
    CALL(0x801AB5E0u, F_OS_DISABLE_INTERRUPTS);
    gm_set_u32(R(26) + ALARM_PERIOD_LO, R(31));
    R(31) = R(3);
    R(4) = R(27);
    R(3) = R(28);
    gm_set_u32(R(26) + ALARM_PERIOD_HI, R(29));
    CALL(0x801AB5F8u, F_OS_TIME_TO_SYSTEM);
    gm_set_u32(R(26) + ALARM_START_HI, R(3));
    R(3) = R(26);
    R(7) = R(30);
    R(6) = 0;
    gm_set_u32(R(26) + ALARM_START_LO, R(4));
    R(5) = 0;
    CALL(0x801AB614u, F_INSERT_ALARM);
    R(3) = R(31);
    CALL(0x801AB61Cu, F_OS_RESTORE_INTERRUPTS);
    R(11) = f + 32;
}

/* the decrementer for the alarm at the queue's head (SetTimer): fire - now, 0 when past,
   0x7FFFFFFF at most; ra = the __OSGetSystemTime call's return address */
static void dec_set_timer(GM_CTX, uint32_t alarm, uint32_t ra) {
    CALL(ra, F_OS_GET_SYSTEM_TIME);
    R(5) = gm_u32(alarm + ALARM_FIRE_LO);
    R(7) = 0;
    R(0) = gm_u32(alarm + ALARM_FIRE_HI);
    R(6) = R(7) ^ SIGN;
    R(8) = SUBFC(R(4), R(5));                                /* delta = fire - now */
    R(0) = SUBFE(R(3), R(0));
    R(5) = R(0) ^ SIGN;
    if (lt64(GM_PASS, 6, 0, R(7), R(8), R(6), R(5))) {       /* delta < 0 */
        R(3) = 0;
        CALL(ra + 0x38, F_PPC_MTDEC);
        return;
    }
    R(4) = SIGN;
    R(3) = R(7) ^ SIGN;
    if (lt64(GM_PASS, 3, 0, R(4), R(8), R(3), R(5))) {       /* delta < 0x80000000 */
        R(3) = R(8);
        CALL(ra + 0x60, F_PPC_MTDEC);
        return;
    }
    R(3) = R(4) - 1;
    CALL(ra + 0x6C, F_PPC_MTDEC);
}

/* DecrementerExceptionCallback(exception, context): the head alarm. Not due yet (the decrementer
   fired early): the timer again and back. Due: off the queue; a periodic one back in at its next
   time; the timer for the new head; then its handler in a context of its own with the scheduler
   off, and back to the interrupted context (rescheduling first) */
GM_HLE_VOID(DecrementerExceptionCallback, 0, 0) {
    I2_FN(0x801AB760); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(29) = R(4);
    CALL(0x801AB784u, F_OS_GET_SYSTEM_TIME);
    R(31) = gm_u32(SDA(SDA_ALARM_QUEUE));
    R(28) = R(4);
    R(30) = R(3);
    if (CMPS(R(31), 0) == 0) { R(3) = R(29); CALL(0x801AB7A0u, F_OS_LOAD_CONTEXT); }   /* (no alarm) */
    R(3) = gm_u32(R(31) + ALARM_FIRE_HI);
    R(0) = R(30) ^ SIGN;
    R(5) = gm_u32(R(31) + ALARM_FIRE_LO);
    R(4) = R(3) ^ SIGN;
    if (lt64(GM_PASS, 4, 3, R(5), R(28), R(4), R(0))) {     /* now < fire */
        dec_set_timer(GM_PASS, R(31), 0x801AB7C8u);
        R(3) = R(29);
        CALL(0x801AB83Cu, F_OS_LOAD_CONTEXT);
    }
    /* off the queue */
    R(3) = gm_u32(R(31) + ALARM_NEXT);
    gm_set_u32(SDA(SDA_ALARM_QUEUE), R(3));
    if (CMPS(R(3), 0) == 0) { R(3) = SDA(SDA_ALARM_QUEUE); R(0) = 0; gm_set_u32(R(3) + 4, R(0)); }
    else { R(0) = 0; gm_set_u32(R(3) + ALARM_PREV, R(0)); }
    R(30) = gm_u32(R(31) + ALARM_HANDLER);
    R(6) = 0;
    R(0) = R(6) ^ SIGN;
    gm_set_u32(R(31) + ALARM_HANDLER, R(6));
    R(3) = gm_u32(R(31) + ALARM_PERIOD_HI);
    R(5) = gm_u32(R(31) + ALARM_PERIOD_LO);
    R(4) = R(3) ^ SIGN;
    if (lt64(GM_PASS, 4, 3, R(5), R(6), R(4), R(0))) {      /* 0 < period: periodic */
        R(3) = R(31);
        R(7) = R(30);
        R(6) = 0;
        R(5) = 0;
        CALL(0x801AB8A8u, F_INSERT_ALARM);
    }
    R(28) = gm_u32(SDA(SDA_ALARM_QUEUE));
    if (CMPS(R(28), 0) != 0) dec_set_timer(GM_PASS, R(28), 0x801AB8B8u);
    /* the handler */
    CALL(0x801AB928u, F_OS_DISABLE_SCHEDULER);
    R(3) = f + 8;
    CALL(0x801AB930u, F_OS_CLEAR_CONTEXT);
    R(3) = f + 8;
    CALL(0x801AB938u, F_OS_SET_CURRENT_CONTEXT);
    R(12) = R(30);
    R(3) = R(31);
    R(4) = R(29);
    ctx->ctr = R(12);
    GM_CALLV(0x801AB94Cu, ctx->ctr, 0);
    R(3) = f + 8;
    CALL(0x801AB954u, F_OS_CLEAR_CONTEXT);
    R(3) = R(29);
    CALL(0x801AB95Cu, F_OS_SET_CURRENT_CONTEXT);
    CALL(0x801AB960u, F_OS_ENABLE_SCHEDULER);
    CALL(0x801AB964u, F_OS_RESCHEDULE);
    R(3) = R(29);
    CALL(0x801AB96Cu, F_OS_LOAD_CONTEXT);
}

/* DecrementerExceptionHandler(exception, context): r0-r2, r6-r31 and GQR1-7 into the context
   (r3-r5 the exception code saved already), a frame of 8 that is never popped, and on to the
   callback (b) */
#define CTX_GQR1                424
GM_HLE_VOID(DecrementerExceptionHandler, GM_ARG(1), 452) {
    gm_set_u32(R(4) + 0, R(0));
    gm_set_u32(R(4) + 4, R(1));
    gm_set_u32(R(4) + 8, R(2));
    for (int i = 6; i < 32; i++) gm_set_u32(R(4) + 4u * (uint32_t)i, R(i));
    for (int i = 1; i < 8; i++) { R(0) = ctx->gqr[i]; gm_set_u32(R(4) + CTX_GQR1 + 4u * (uint32_t)(i - 1), R(0)); }
    { uint32_t sp = R(1) - 8; gm_set_u32(sp, R(1)); R(1) = sp; }
    GM_TAIL(F_DECREMENTER_CALLBACK, 0);
}

/* __OSInitAlarm(): the decrementer's handler and the reset function, once */
GM_HLE_VOID(__OSInitAlarm, SDA(SDA_ALARM_QUEUE), 8) {
    I2_FN(0x801AB280); uint32_t lr = ctx->lr; (void)lr;
    R(3) = EXC_DECREMENTER;
    CALL(0x801AB294u, F_OS_GET_EXC_HANDLER);
    R(4) = F_DECREMENTER_HANDLER;
    if (CMPU(R(3), R(4)) == 0) return;
    R(3) = SDA(SDA_ALARM_QUEUE);
    R(0) = 0;
    gm_set_u32(R(3) + 4, R(0));
    R(3) = EXC_DECREMENTER;
    gm_set_u32(SDA(SDA_ALARM_QUEUE), R(0));
    CALL(0x801AB2BCu, F_OS_SET_EXC_HANDLER);
    R(3) = ALARM_RESET_INFO;
    CALL(0x801AB2C8u, F_OS_REGISTER_SHUTDOWN_FN);
}

/* fn_801ABA90 (OSCancelAlarms of a thread, by use: OSCancelThread's): every alarm in the queue
   whose tag is -1 and whose user data is the thread is cancelled */
#define ALARM_TAG_THREAD        0xFFFFFFFFu /* (addis r0, tag, 1; cmplwi r0, 0xFFFF) */
GM_HLE_VOID(fn_801ABA90, 0, 0) {
    I2_FN(0x801ABA90); uint32_t lr = ctx->lr; (void)lr;
    R(29) = R(3);
    CALL(0x801ABAB0u, F_OS_DISABLE_INTERRUPTS);
    R(4) = gm_u32(SDA(SDA_ALARM_QUEUE));
    R(31) = R(3);
    R(30) = CMPS(R(4), 0) != 0 ? gm_u32(R(4) + ALARM_NEXT) : 0;
    while (CMPS(R(4), 0) != 0) {                             /* (entered at the test: a poll before each pass) */
        GM_LOOP();
        R(3) = gm_u32(R(4) + ALARM_TAG);
        R(0) = R(3) + 0x10000u;
        if (CMPU(R(0), 0xFFFFu) == 0 && (R(0) = gm_u32(R(4) + ALARM_USER_DATA), CMPU(R(0), R(29)) == 0)) {
            R(3) = R(4);
            CALL(0x801ABAF4u, F_OS_CANCEL_ALARM);
        }
        int more = CMPS(R(30), 0) != 0;
        R(4) = R(30);
        R(30) = more ? gm_u32(R(30) + ALARM_NEXT) : 0;
    }
    R(3) = R(31);
    CALL(0x801ABB1Cu, F_OS_RESTORE_INTERRUPTS);
}

/* ================================================================== the OS heap (OSAlloc)
   A heap's descriptor (12 bytes, in the array at r13 - 20460, r13 - 20464 of them): size +0,
   free list +4, allocated list +8. A cell: prev +0, next +4, size +8, the block at +32. */
#define SDA_HEAP_ARRAY          (-20460)
#define SDA_HEAP_COUNT          (-20464)
#define SDA_HEAP_LO             (-20468)
#define SDA_HEAP_HI             (-20472)
#define SDA_CURRENT_HEAP        (-24968)
#define HEAP_DESC_SIZE          12
#define HD_SIZE                 0
#define HD_FREE                 4
#define HD_ALLOCATED            8
#define CELL_PREV               0
#define CELL_NEXT               4
#define CELL_SIZE               8
#define CELL_HEADER             32
#define CELL_MIN_SPLIT          64
#define F_DL_INSERT             0x801ABB40u

/* fn_801ABB40 (DLInsert(list, cell), by use): into the free list by address, merged with the
   neighbours it touches; the list's head returned */
GM_HLE_INT(fn_801ABB40, 0, 0) {
    R(7) = R(3);
    R(6) = 0;
    while (CMPS(R(7), 0) != 0) {
        GM_LOOP();
        if (CMPU(R(4), R(7)) <= 0) break;
        R(6) = R(7);
        R(7) = gm_u32(R(7) + CELL_NEXT);
    }
    int nonext = CMPS(R(7), 0) == 0;
    gm_set_u32(R(4) + CELL_NEXT, R(7));
    gm_set_u32(R(4) + CELL_PREV, R(6));
    if (!nonext) {
        gm_set_u32(R(7) + CELL_PREV, R(4));
        R(5) = gm_u32(R(4) + CELL_SIZE);
        R(0) = R(4) + R(5);
        if (CMPU(R(0), R(7)) == 0) {                         /* touches the next one */
            R(0) = gm_u32(R(7) + CELL_SIZE);
            R(0) = R(5) + R(0);
            gm_set_u32(R(4) + CELL_SIZE, R(0));
            R(7) = gm_u32(R(7) + CELL_NEXT);
            gm_set_u32(R(4) + CELL_NEXT, R(7));
            if (CMPS(R(7), 0) != 0) gm_set_u32(R(7) + CELL_PREV, R(4));
        }
    }
    if (CMPS(R(6), 0) == 0) { R(3) = R(4); return; }
    gm_set_u32(R(6) + CELL_NEXT, R(4));
    R(5) = gm_u32(R(6) + CELL_SIZE);
    R(0) = R(6) + R(5);
    if (CMPU(R(0), R(4)) != 0) return;                       /* (r3 = the list as it came) */
    R(0) = gm_u32(R(4) + CELL_SIZE);
    int end = CMPS(R(7), 0) == 0;
    R(0) = R(5) + R(0);
    gm_set_u32(R(6) + CELL_SIZE, R(0));
    gm_set_u32(R(6) + CELL_NEXT, R(7));
    if (end) return;
    gm_set_u32(R(7) + CELL_PREV, R(6));
}

/* fn_801ABBF0 (OSAllocFromHeap(heap, size), by use): the first free cell big enough (size + the
   header, rounded to 32); split when 64 bytes or more are left; into the allocated list */
GM_HLE_INT(fn_801ABBF0, 0, 0) {
    R(3) = (uint32_t)((int32_t)R(3) * HEAP_DESC_SIZE);
    R(5) = gm_u32(SDA(SDA_HEAP_ARRAY));
    R(0) = R(4) + 63;
    R(5) = R(5) + R(3);
    R(4) = R(0) & ~31u;
    R(3) = gm_u32(R(5) + HD_FREE);
    R(6) = R(3);
    while (CMPS(R(6), 0) != 0) {
        GM_LOOP();
        R(0) = gm_u32(R(6) + CELL_SIZE);
        if (CMPS(R(4), R(0)) <= 0) break;
        R(6) = gm_u32(R(6) + CELL_NEXT);
    }
    if (CMPS(R(6), 0) == 0) { R(3) = 0; return; }
    R(0) = gm_u32(R(6) + CELL_SIZE);
    R(0) = R(0) - R(4);
    if (CMPU(R(0), CELL_MIN_SPLIT) < 0) {                    /* the whole cell: out of the free list */
        R(4) = gm_u32(R(6) + CELL_NEXT);
        if (CMPS(R(4), 0) != 0) { R(0) = gm_u32(R(6) + CELL_PREV); gm_set_u32(R(4) + CELL_PREV, R(0)); }
        R(4) = gm_u32(R(6) + CELL_PREV);
        if (CMPS(R(4), 0) == 0) R(3) = gm_u32(R(6) + CELL_NEXT);
        else { R(0) = gm_u32(R(6) + CELL_NEXT); gm_set_u32(R(4) + CELL_NEXT, R(0)); }
        gm_set_u32(R(5) + HD_FREE, R(3));
    } else {                                                 /* split: the rest stays free */
        gm_set_u32(R(6) + CELL_SIZE, R(4));
        R(4) = R(6) + R(4);
        gm_set_u32(R(4) + CELL_SIZE, R(0));
        R(0) = gm_u32(R(6) + CELL_PREV);
        gm_set_u32(R(4) + CELL_PREV, R(0));
        R(3) = gm_u32(R(6) + CELL_NEXT);
        gm_set_u32(R(4) + CELL_NEXT, R(3));
        if (CMPS(R(3), 0) != 0) gm_set_u32(R(3) + CELL_PREV, R(4));
        R(3) = gm_u32(R(4) + CELL_PREV);
        if (CMPS(R(3), 0) != 0) gm_set_u32(R(3) + CELL_NEXT, R(4));
        else gm_set_u32(R(5) + HD_FREE, R(4));
    }
    R(3) = gm_u32(R(5) + HD_ALLOCATED);
    R(0) = 0;
    gm_set_u32(R(6) + CELL_NEXT, R(3));
    int empty = CMPS(R(3), 0) == 0;
    gm_set_u32(R(6) + CELL_PREV, R(0));
    if (!empty) gm_set_u32(R(3) + CELL_PREV, R(6));
    gm_set_u32(R(5) + HD_ALLOCATED, R(6));
    R(3) = R(6) + CELL_HEADER;
}

/* OSFreeToHeap(heap, block): the cell out of the allocated list and into the free one */
GM_HLE_VOID(OSFreeToHeap, 0, 0) {
    I2_FN(0x801ABCF0); uint32_t lr = ctx->lr; (void)lr;
    R(4) = R(4) - CELL_HEADER;
    R(0) = (uint32_t)((int32_t)R(3) * HEAP_DESC_SIZE);
    R(5) = gm_u32(SDA(SDA_HEAP_ARRAY));
    R(6) = gm_u32(R(4) + CELL_NEXT);
    R(31) = R(5) + R(0);
    int nonext = CMPS(R(6), 0) == 0;
    R(3) = gm_u32(R(31) + HD_ALLOCATED);
    if (!nonext) { R(0) = gm_u32(R(4) + CELL_PREV); gm_set_u32(R(6) + CELL_PREV, R(0)); }
    R(5) = gm_u32(R(4) + CELL_PREV);
    if (CMPS(R(5), 0) == 0) R(3) = gm_u32(R(4) + CELL_NEXT);
    else { R(0) = gm_u32(R(4) + CELL_NEXT); gm_set_u32(R(5) + CELL_NEXT, R(0)); }
    gm_set_u32(R(31) + HD_ALLOCATED, R(3));
    R(3) = gm_u32(R(31) + HD_FREE);
    CALL(0x801ABD50u, F_DL_INSERT);
    gm_set_u32(R(31) + HD_FREE, R(3));
}

/* fn_801ABD70 (OSSetCurrentHeap(heap), by use): the old one returned */
GM_HLE_INT(fn_801ABD70, SDA(SDA_CURRENT_HEAP), 4) {
    R(0) = gm_u32(SDA(SDA_CURRENT_HEAP));
    gm_set_u32(SDA(SDA_CURRENT_HEAP), R(3));
    R(3) = R(0);
}

/* fn_801ABD80 (OSInitAlloc(lo, hi, count), by use): the descriptor array at lo, every heap empty
   (size -1), the arena after it rounded to 32, no current heap; the new low end returned */
GM_HLE_INT(fn_801ABD80, 0, 0) {
    R(7) = (uint32_t)((int32_t)R(5) * HEAP_DESC_SIZE);
    gm_set_u32(SDA(SDA_HEAP_ARRAY), R(3));
    R(8) = 0;
    gm_set_u32(SDA(SDA_HEAP_COUNT), R(5));
    R(6) = 0;
    R(5) = (uint32_t)-1;
    R(3) = 0;
    for (;;) {
        R(0) = gm_u32(SDA(SDA_HEAP_COUNT));
        if (CMPS(R(8), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(SDA(SDA_HEAP_ARRAY));
        R(8) += 1;
        gm_set_u32(R(6) + R(0), R(5));
        R(9) = R(0) + R(6);
        R(6) += HEAP_DESC_SIZE;
        gm_set_u32(R(9) + HD_ALLOCATED, R(3));
        gm_set_u32(R(9) + HD_FREE, R(3));
    }
    R(3) = gm_u32(SDA(SDA_HEAP_ARRAY));
    R(0) = R(4) & ~31u;
    R(4) = (uint32_t)-1;
    gm_set_u32(SDA(SDA_CURRENT_HEAP), R(4));
    R(3) = R(3) + R(7);
    R(3) = R(3) + 31;
    gm_set_u32(SDA(SDA_HEAP_HI), R(0));
    R(3) &= ~31u;
    gm_set_u32(SDA(SDA_HEAP_LO), R(3));
}

/* fn_801ABDF0 (OSCreateHeap(lo, hi), by use): the first unused descriptor gets [lo, hi) as one
   free cell; its index returned, -1 when none is left */
GM_HLE_INT(fn_801ABDF0, 0, 0) {
    R(6) = gm_u32(SDA(SDA_HEAP_COUNT));
    R(0) = R(3) + 31;
    R(7) = R(0) & ~31u;
    R(4) &= ~31u;
    R(5) = gm_u32(SDA(SDA_HEAP_ARRAY));
    R(3) = 0;
    ctx->ctr = R(6);
    if (CMPS(R(6), 0) > 0) {
        for (;;) {
            R(0) = gm_u32(R(5) + HD_SIZE);
            if (CMPS(R(0), 0) < 0) {
                R(0) = R(4) - R(7);
                gm_set_u32(R(5) + HD_SIZE, R(0));
                R(4) = 0;
                gm_set_u32(R(7) + CELL_PREV, R(4));
                gm_set_u32(R(7) + CELL_NEXT, R(4));
                R(0) = gm_u32(R(5) + HD_SIZE);
                gm_set_u32(R(7) + CELL_SIZE, R(0));
                gm_set_u32(R(5) + HD_FREE, R(7));
                gm_set_u32(R(5) + HD_ALLOCATED, R(4));
                return;
            }
            R(5) += HEAP_DESC_SIZE;
            R(3) += 1;
            if (--ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    R(3) = (uint32_t)-1;
}

/* ================================================================== the caches
   (the cache instructions are no-ops on the PC: what is left is their registers, the special
   registers and the polls of their loops; the data cache ranges are rt_sdk_lib.c's / rt_gx.c's) */
#define HID0_ICE                0x8000u
#define HID0_DCE                0x4000u
#define HID0_ICFI               0x800u
#define HID2_LCE                0x10000000u
#define HID2_LC_INIT            0x100F0000u /* LCE and the DMA error enables */
#define HID2_DMAQL_SHIFT        8           /* (rlwinm 8, 28, 31: the DMA queue length) */
#define MSR_ME                  0x1000u
#define SPR_DBAT3U              542
#define SPR_DBAT3L              543
#define SPR_DMA_U               922
#define LC_BASE                 0xE0000000u /* the locked cache's address */
#define LC_DBAT3L               0x2u        /* | LC_BASE */
#define LC_DBAT3U               0x1FEu      /* | the DBAT3L value */
#define LC_LINES                512         /* 16 KB of 32-byte lines */
#define L1_LINES                1024
#define CACHE_LINE              32
#define LC_MAX_BLOCKS           128         /* lines one DMA moves (4 KB) */
#define LC_DMA_STORE            0x2u        /* DMA_L: store, trigger */
#define LC_DMA_LOAD             0x12u       /* DMA_L: load, trigger */
#define L2CR_L2E                0x80000000u
#define L2CR_L2I                0x200000u
#define L2CR_L2IP               0x1u
#define STR_CACHE               0x803327F0u /* (lis 0x8033, addi 10224: the cache strings, by use) */
#define STR_L2_INVALIDATING     0
#define STR_IC_ENABLED          436
#define STR_DC_ENABLED          464
#define STR_L2_ENABLED          492
#define STR_LC_HANDLER          516
#define OS_ERROR_PROTECTION     1           /* __OSSetErrorHandler's error for the DMA errors */
#define F_DMA_ERROR_HANDLER     0x801AC840u
#define F_OS_SET_ERROR_HANDLER  0x801AD610u
#define F_IC_ENABLE             0x801AC5B0u
#define F_DC_ENABLE             0x801AC420u
#define F_LC_ENABLE_LOW         0x801AC5D0u
#define F_LC_DMA_STORE          0x801AC740u

GM_HLE_VOID(DCEnable, 0, 0)          { R(3) = ctx->spr[SPR_HID0]; R(3) |= HID0_DCE; ctx->spr[SPR_HID0] = R(3); }
GM_HLE_VOID(ICFlashInvalidate, 0, 0) { R(3) = ctx->spr[SPR_HID0]; R(3) |= HID0_ICFI; ctx->spr[SPR_HID0] = R(3); }
GM_HLE_VOID(ICEnable, 0, 0)          { R(3) = ctx->spr[SPR_HID0]; R(3) |= HID0_ICE; ctx->spr[SPR_HID0] = R(3); }

/* ICInvalidateRange(addr, n): icbi a line a pass (the lines the range touches) */
GM_HLE_VOID(ICInvalidateRange, 0, 0) {
    if (CMPU(R(4), 0) <= 0) return;
    R(5) = R(3) & 31u;
    R(4) = R(4) + R(5);
    R(4) = R(4) + 31;
    R(4) = i2_rotl(R(4), 27) & 0x7FFFFFFu;
    ctx->ctr = R(4);
    for (;;) {
        R(3) += CACHE_LINE;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
}

/* __LCEnable(): machine checks on, the L1 flushed (1,024 lines), the locked cache on (HID2) and
   mapped at 0xE0000000 (DBAT3), its 512 lines zeroed (dcbz_l) */
GM_HLE_VOID(__LCEnable, 0, 0) {
    R(5) = ctx->msr;
    R(5) |= MSR_ME;
    ctx->msr = R(5);
    R(3) = LOWMEM;
    R(4) = L1_LINES;
    ctx->ctr = R(4);
    for (;;) {
        R(3) += CACHE_LINE;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(4) = ctx->spr[SPR_HID2];
    R(4) |= HID2_LC_INIT;
    ctx->spr[SPR_HID2] = R(4);
    R(3) = LC_BASE;
    R(3) |= LC_DBAT3L;
    ctx->spr[SPR_DBAT3L] = R(3);
    R(3) |= LC_DBAT3U;
    ctx->spr[SPR_DBAT3U] = R(3);
    R(3) = LC_BASE;
    R(6) = LC_LINES;
    ctx->ctr = R(6);
    R(6) = 0;
    for (;;) {
        ppc_dcbz(base, R(6) + R(3));
        R(3) += CACHE_LINE;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
}
/* LCEnable(): __LCEnable with interrupts off */
GM_HLE_VOID(LCEnable, 0, 0) {
    I2_FN(0x801AC6A0); uint32_t lr = ctx->lr; (void)lr;
    CALL(0x801AC6B4u, F_OS_DISABLE_INTERRUPTS);
    R(31) = R(3);
    CALL(0x801AC6BCu, F_LC_ENABLE_LOW);
    R(3) = R(31);
    CALL(0x801AC6C4u, F_OS_RESTORE_INTERRUPTS);
}
/* LCDisable(): the locked cache's lines invalidated, LCE off */
GM_HLE_VOID(LCDisable, 0, 0) {
    R(3) = LC_BASE;
    R(4) = LC_LINES;
    ctx->ctr = R(4);
    for (;;) {
        R(3) += CACHE_LINE;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(4) = ctx->spr[SPR_HID2];
    R(4) &= ~HID2_LCE;
    ctx->spr[SPR_HID2] = R(4);
}

/* LCStoreBlocks(dest, src, blocks) / fn_801AC740 (LCStoreBlocks' other direction, by use:
   LCStoreData's - (src, dest, blocks)): DMA_U = memory address | the count's high bits, DMA_L =
   the cache address | the count's low bits | the direction and trigger */
GM_HLE_VOID(LCStoreBlocks, 0, 0) {
    R(6) = i2_rotl(R(5), 30) & 0x1Fu;
    R(4) &= 0x1FFFFFFFu;
    R(6) |= R(4);
    ctx->spr[SPR_DMA_U] = R(6);
    R(6) = i2_rotl(R(5), 2) & 0xCu;
    R(6) |= R(3);
    R(6) |= LC_DMA_LOAD;
    ppc_set_dma_l(ctx, base, R(6));
}
GM_HLE_VOID(fn_801AC740, 0, 0) {
    R(6) = i2_rotl(R(5), 30) & 0x1Fu;
    R(3) &= 0x1FFFFFFFu;
    R(6) |= R(3);
    ctx->spr[SPR_DMA_U] = R(6);
    R(6) = i2_rotl(R(5), 2) & 0xCu;
    R(6) |= R(4);
    R(6) |= LC_DMA_STORE;
    ppc_set_dma_l(ctx, base, R(6));
}

/* LCStoreData(dest, src, n): out of the locked cache in DMAs of at most 128 lines; the number of
   DMAs returned */
GM_HLE_INT(LCStoreData, 0, 0) {
    I2_FN(0x801AC770); uint32_t lr = ctx->lr; (void)lr;
    R(0) = R(5) + 31;
    R(31) = i2_rotl(R(0), 27) & 0x7FFFFFFu;                  /* lines */
    R(0) = R(31) + 127;
    R(30) = i2_rotl(R(0), 25) & 0x1FFFFFFu;                  /* DMAs */
    R(29) = R(4);
    R(28) = R(3);
    while (CMPS(R(31), 0) != 0) {
        GM_LOOP();
        if (CMPU(R(31), LC_MAX_BLOCKS) < 0) {
            R(3) = R(28); R(4) = R(29); R(5) = R(31);
            CALL(0x801AC7C0u, F_LC_DMA_STORE);
            R(31) = 0;
        } else {
            R(3) = R(28); R(4) = R(29); R(5) = 0;            /* (0: 128 lines) */
            CALL(0x801AC7D8u, F_LC_DMA_STORE);
            R(31) -= LC_MAX_BLOCKS;
            R(28) += LC_MAX_BLOCKS * CACHE_LINE;
            R(29) += LC_MAX_BLOCKS * CACHE_LINE;
        }
    }
    R(3) = R(30);
}

/* fn_801AC810 (LCQueueLength, by use) / LCQueueWait(len): the DMA queue's length from HID2;
   waiting while it is longer */
GM_HLE_INT(fn_801AC810, 0, 0) { R(4) = ctx->spr[SPR_HID2]; R(3) = i2_rotl(R(4), HID2_DMAQL_SHIFT) & 0xFu; }
GM_HLE_VOID(LCQueueWait, 0, 0) {
    for (;;) {
        R(4) = ctx->spr[SPR_HID2];
        R(4) = i2_rotl(R(4), HID2_DMAQL_SHIFT) & 0xFu;
        if (CMPS(R(4), R(3)) <= 0) break;
        GM_LOOP();
    }
}

/* __OSCacheInit(): the instruction and data caches on (said through DBPrintf), the L2 invalidated
   and on unless it is on already (interrupts and translation off around it, polling L2CR's
   invalidate-in-progress bit), and the DMA error handler */
GM_HLE_VOID(__OSCacheInit, 0, 0) {
    I2_FN(0x801AC990); uint32_t lr = ctx->lr; (void)lr;
    R(31) = STR_CACHE;
    CALL(0x801AC9B0u, F_PPC_MFHID0);
    if (REC(R(0) = R(3) & HID0_ICE) == 0) {
        CALL(0x801AC9BCu, F_IC_ENABLE);
        R(3) = R(31) + STR_IC_ENABLED;
        CRCLR6(); CALL(0x801AC9C8u, F_DB_PRINTF);
    }
    CALL(0x801AC9CCu, F_PPC_MFHID0);
    if (REC(R(0) = R(3) & HID0_DCE) == 0) {
        CALL(0x801AC9D8u, F_DC_ENABLE);
        R(3) = R(31) + STR_DC_ENABLED;
        CRCLR6(); CALL(0x801AC9E4u, F_DB_PRINTF);
    }
    CALL(0x801AC9E8u, F_PPC_MFL2CR);
    if (REC(R(0) = R(3) & L2CR_L2E) == 0) {
        CALL(0x801AC9F4u, F_PPC_MFMSR);
        R(30) = R(3);
        R(3) = MSR_IR_DR;
        CALL(0x801ACA04u, F_PPC_MTMSR);
        CALL(0x801ACA10u, F_PPC_MFL2CR);
        R(3) &= ~L2CR_L2E;
        CALL(0x801ACA18u, F_PPC_MTL2CR);
        CALL(0x801ACA24u, F_PPC_MFL2CR);
        R(3) &= ~L2CR_L2E;
        CALL(0x801ACA2Cu, F_PPC_MTL2CR);
        CALL(0x801ACA34u, F_PPC_MFL2CR);
        R(3) |= L2CR_L2I;
        CALL(0x801ACA3Cu, F_PPC_MTL2CR);
        for (;;) {
            CALL(0x801ACA40u, F_PPC_MFL2CR);
            if (REC(R(0) = R(3) & L2CR_L2IP) == 0) break;
            GM_LOOP();
        }
        CALL(0x801ACA4Cu, F_PPC_MFL2CR);
        R(3) &= ~L2CR_L2I;
        CALL(0x801ACA54u, F_PPC_MTL2CR);
        for (;;) {
            CALL(0x801ACA68u, F_PPC_MFL2CR);
            if (REC(R(0) = R(3) & L2CR_L2IP) == 0) break;
            GM_LOOP();
            R(3) = R(31) + STR_L2_INVALIDATING;
            CRCLR6(); CALL(0x801ACA64u, F_DB_PRINTF);
        }
        R(3) = R(30);
        CALL(0x801ACA78u, F_PPC_MTMSR);
        CALL(0x801ACA7Cu, F_PPC_MFL2CR);
        R(0) = R(3) | L2CR_L2E;
        R(3) = R(0) & ~L2CR_L2I;
        CALL(0x801ACA88u, F_PPC_MTL2CR);
        R(3) = R(31) + STR_L2_ENABLED;
        CRCLR6(); CALL(0x801ACA94u, F_DB_PRINTF);
    }
    R(4) = F_DMA_ERROR_HANDLER;
    R(3) = OS_ERROR_PROTECTION;
    CALL(0x801ACAA4u, F_OS_SET_ERROR_HANDLER);
    R(3) = R(31) + STR_LC_HANDLER;
    CRCLR6(); CALL(0x801ACAB0u, F_DB_PRINTF);
}

/* ================================================================== contexts
   OSContext: gpr[32] +0, cr +128, lr +132, ctr +136, xer +140, fpr[32] +144, fpscr +400 (the
   double at +400, the word at +404), srr0 +408, srr1 +412, mode +416 (u16), state +418 (u16),
   gqr[8] +420, psf[32] +456. The current context: 0x800000D4 (and its physical address at 0xC0);
   the FPU's owner: 0x800000D8. */
#define CTX_CR                  128
#define CTX_LR                  132
#define CTX_CTR                 136
#define CTX_XER                 140
#define CTX_FPR                 144
#define CTX_FPSCR_D             400
#define CTX_FPSCR               404
#define CTX_SRR0                408
#define CTX_SRR1                412
#define CTX_MODE                416
#define CTX_STATE               418
#define CTX_GQR                 420
#define CTX_PSF                 456
#define CTX_SIZE                712
#define CTX_STATE_FPSAVED       1u
#define OS_CURRENT_CONTEXT      0x800000D4u
#define OS_CURRENT_CONTEXT_PHYS 0x800000C0u
#define OS_FPU_CONTEXT          0x800000D8u
#define OS_THREAD_ACTIVE_HEAD   0x800000DCu
#define CTX_SRR1_INIT           0x9032u     /* EE, ME, IR, DR, RI */
#define PHYS_MASK               0x3FFFFFFFu
#define EXC_FP_UNAVAILABLE      7
#define F_OS_SWITCH_FPU_CONTEXT 0x801AD2D0u
#define STR_FPU_INSTALLED       0x80332BE0u /* (lis 0x8033, addi 11232) */

/* OSSetCurrentContext(context): current (and physical); the FPU's owner keeps FP on in its saved
   MSR and the running MSR, another loses it; RI on */
GM_HLE_VOID(OSSetCurrentContext, GM_ARG(0) + CTX_SRR1, 4, OS_CURRENT_CONTEXT_PHYS, 24) {
    R(4) = LOWMEM;
    gm_set_u32(OS_CURRENT_CONTEXT, R(3));
    R(5) = R(3) & PHYS_MASK;
    gm_set_u32(OS_CURRENT_CONTEXT_PHYS, R(5));
    R(5) = gm_u32(OS_FPU_CONTEXT);
    if (CMPS(R(5), R(3)) == 0) {
        R(6) = gm_u32(R(3) + CTX_SRR1);
        R(6) |= MSR_FP;
        gm_set_u32(R(3) + CTX_SRR1, R(6));
        R(6) = ctx->msr;
        R(6) |= MSR_RI;
        ctx->msr = R(6);
        return;
    }
    R(6) = gm_u32(R(3) + CTX_SRR1);
    R(6) &= ~MSR_FP;
    gm_set_u32(R(3) + CTX_SRR1, R(6));
    R(6) = ctx->msr;
    R(6) &= ~MSR_FP;
    R(6) |= MSR_RI;
    ctx->msr = R(6);
}
/* fn_801ACDA0 (OSGetCurrentContext, by use) */
GM_HLE_INT(fn_801ACDA0, 0, 0) { R(3) = LOWMEM; R(3) = gm_u32(OS_CURRENT_CONTEXT); }

/* OSClearContext(context): mode and state 0; no longer the FPU's owner */
GM_HLE_VOID(OSClearContext, GM_ARG(0) + CTX_MODE, 4, OS_FPU_CONTEXT, 4) {
    R(5) = 0;
    gm_set_u16(R(3) + CTX_MODE, (uint16_t)R(5));
    R(4) = LOWMEM;
    gm_set_u16(R(3) + CTX_STATE, (uint16_t)R(5));
    R(0) = gm_u32(OS_FPU_CONTEXT);
    if (CMPU(R(3), R(0)) != 0) return;
    gm_set_u32(OS_FPU_CONTEXT, R(5));
}

/* fn_801ACFB0 (OSInitContext(context, pc, sp), by use): srr0 / sp / srr1, every other register 0
   but r2 and r13 (the small data), the GQRs 0; then OSClearContext (b) */
GM_HLE_VOID(fn_801ACFB0, GM_ARG(0), CTX_SIZE, OS_FPU_CONTEXT, 4) {
    gm_set_u32(R(3) + CTX_SRR0, R(4));
    gm_set_u32(R(3) + 4, R(5));
    R(11) = 0;
    R(11) |= CTX_SRR1_INIT;
    gm_set_u32(R(3) + CTX_SRR1, R(11));
    R(0) = 0;
    gm_set_u32(R(3) + CTX_CR, R(0));
    gm_set_u32(R(3) + CTX_XER, R(0));
    gm_set_u32(R(3) + 8, R(2));
    gm_set_u32(R(3) + 52, R(13));
    for (uint32_t r = 3; r < 32; r++) if (r != 13) gm_set_u32(R(3) + 4 * r, R(0));
    for (uint32_t g = 0; g < 8; g++) gm_set_u32(R(3) + CTX_GQR + 4 * g, R(0));
    GM_TAIL(F_OS_CLEAR_CONTEXT, 0);
}

/* OSSwitchFiber(pc, newsp): a frame of 8 on the new stack holding the old one, LR saved in the
   caller's frame, pc called on the new stack (blrl), then the old stack and LR back.
   OSSwitchFiberEx(arg0-arg5, pc (r7), newsp (r8)): the same with the arguments passed through */
static void switch_fiber(GM_CTX, int rsp, int rnew, int rpc, uint32_t ra) {
    R(0) = ctx->lr;
    R(rsp) = R(1);
    { uint32_t sp = R(rnew) - 8; gm_set_u32(sp, R(rsp)); R(rnew) = sp; }
    R(1) = R(rnew);
    gm_set_u32(R(rsp) + 4, R(0));
    ctx->lr = R(rpc);
    { uint32_t t = ctx->lr; ctx->lr = ra; ppc_call_indirect(ctx, base, t); }
    R(5) = gm_u32(R(1));
    R(0) = gm_u32(R(5) + 4);
    ctx->lr = R(0);
    R(1) = R(5);
}
GM_HLE_VOID(OSSwitchFiber, 0, 0)   { switch_fiber(GM_PASS, 5, 4, 3, 0x801ACF3Cu); }
GM_HLE_VOID(OSSwitchFiberEx, 0, 0) { switch_fiber(GM_PASS, 9, 8, 7, 0x801ACF6Cu); }

/* __OSContextInit(): the FP-unavailable exception's handler (OSSwitchFPUContext); no FPU owner */
GM_HLE_VOID(__OSContextInit, OS_FPU_CONTEXT, 4) {
    I2_FN(0x801AD360); uint32_t lr = ctx->lr; (void)lr;
    R(4) = F_OS_SWITCH_FPU_CONTEXT;
    R(3) = EXC_FP_UNAVAILABLE;
    CALL(0x801AD37Cu, F_OS_SET_EXC_HANDLER);
    R(4) = LOWMEM;
    R(0) = 0;
    R(3) = STR_FPU_INSTALLED;
    gm_set_u32(OS_FPU_CONTEXT, R(0));
    CRCLR6(); CALL(0x801AD398u, F_DB_PRINTF);
}

/* OSFillFPUContext(context): FP on; f0-f31 and the FPSCR (as a double) into it, f0 back from it;
   the paired singles' halves too when paired singles are on (HID2) */
GM_HLE_VOID(OSFillFPUContext, GM_ARG(0) + CTX_FPR, CTX_SIZE - CTX_FPR) {
    R(5) = ctx->msr;
    R(5) |= MSR_FP;
    ctx->msr = R(5);
    for (uint32_t i = 0; i < 32; i++) st64(base, R(3) + CTX_FPR + 8 * i, ctx->f[i].u);
    ctx->f[0].u = 0xFFF8000000000000ull | ctx->fpscr;
    st64(base, R(3) + CTX_FPSCR_D, ctx->f[0].u);
    ctx->f[0].u = ld64(base, R(3) + CTX_FPR);
    R(5) = ctx->spr[SPR_HID2];
    R(5) = REC(i2_rotl(R(5), 3) & 1u);
    if (R(5) == 0) return;
    for (int i = 0; i < 32; i++) psq_st(ctx, base, i, R(3) + CTX_PSF + 8u * (uint32_t)i, 0, 0);
}

/* ================================================================== the error handlers
   OSSetErrorHandler(error, handler): interrupts off; the table's entry (the old one returned).
   For the FP exception (16): FP on, and every thread's context gets the FPSCR's enable bits (and
   FE0 / FE1 in its MSR) - its FPRs set to NaNs the first time - or, with no handler, loses them;
   then the running FPSCR and MSR the same way */
#define OS_ERROR_TABLE          0x8038E590u /* __OSErrorTable (by use) */
#define OS_ERROR_FPE            16
#define SDA_FPSCR_ENABLE        (-24952)    /* __OSFpscrEnableBits */
#define FPSCR_ENABLE_MASK       0xF8u
#define FPSCR_KEEP              0x6005F8FFu /* (lis 0x6006, addi -1793) */
#define MSR_FE01                0x900u
#define THREAD_CTX_LINK         764         /* OSThread's link in the active list (by use) */
#define FPR_NAN_WORD            0xFFFFFFFFu
#define FPSCR_INIT_NI           4
#define F_PPC_MFFPSCR           0x801A9C20u
#define F_PPC_MTFPSCR           0x801A9C40u
GM_HLE_INT(OSSetErrorHandler, OS_ERROR_TABLE, 4 * 17) {
    I2_FN(0x801AD610); uint32_t lr = ctx->lr; (void)lr;
    R(29) = R(3);
    R(28) = R(4);
    CALL(0x801AD638u, F_OS_DISABLE_INTERRUPTS);
    R(4) = OS_ERROR_TABLE;
    R(0) = i2_rotl(R(29), 2) & 0x3FFFCu;
    int fpe = CMPU(R(29), OS_ERROR_FPE) == 0;
    R(30) = gm_u32(R(4) + R(0));
    R(29) = R(3);
    gm_set_u32(R(4) + R(0), R(28));
    if (fpe) {
        CALL(0x801AD65Cu, F_PPC_MFMSR);
        R(31) = R(3);
        R(3) |= MSR_FP;
        CALL(0x801AD668u, F_PPC_MTMSR);
        CALL(0x801AD66Cu, F_PPC_MFFPSCR);
        if (CMPS(R(28), 0) != 0) {
            R(5) = LOWMEM;
            R(4) = 0x60060000u;
            R(9) = gm_u32(OS_THREAD_ACTIVE_HEAD);
            R(5) = R(4) - 1793;
            R(8) = FPR_NAN_WORD;
            R(7) = FPSCR_INIT_NI;
            R(0) = 2;
            while (CMPS(R(9), 0) != 0) {
                GM_LOOP();
                R(4) = gm_u32(R(9) + CTX_SRR1);
                R(4) |= MSR_FE01;
                gm_set_u32(R(9) + CTX_SRR1, R(4));
                R(6) = gm_u16(R(9) + CTX_STATE);
                R(4) = REC(R(6) & CTX_STATE_FPSAVED);
                if (R(4) == 0) {                             /* the FPRs and PSFs to NaNs, 16 a pass */
                    R(4) = R(6) | CTX_STATE_FPSAVED;
                    gm_set_u16(R(9) + CTX_STATE, (uint16_t)R(4));
                    R(4) = R(9) + CTX_FPR;
                    R(6) = R(9) + CTX_PSF;
                    ctx->ctr = R(0);
                    for (;;) {
                        for (uint32_t k = 0; k < 16; k++) {
                            uint32_t o = 8 * k;
                            gm_set_u32(R(4) + o + 4, R(8));
                            gm_set_u32(R(4) + o, R(8));
                            if (k == 15) R(4) += 128;
                            gm_set_u32(R(6) + o + 4, R(8));
                            gm_set_u32(R(6) + o, R(8));
                        }
                        R(6) += 128;
                        if (--ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                    gm_set_u32(R(9) + CTX_FPSCR, R(7));
                }
                R(4) = gm_u32(SDA(SDA_FPSCR_ENABLE));
                R(6) = gm_u32(R(9) + CTX_FPSCR);
                R(4) &= FPSCR_ENABLE_MASK;
                R(4) = R(6) | R(4);
                R(4) &= R(5);
                gm_set_u32(R(9) + CTX_FPSCR, R(4));
                R(9) = gm_u32(R(9) + THREAD_CTX_LINK);
            }
            R(0) = gm_u32(SDA(SDA_FPSCR_ENABLE));
            R(31) |= MSR_FE01;
            R(0) &= FPSCR_ENABLE_MASK;
            R(4) = R(3) | R(0);
        } else {
            R(5) = LOWMEM;
            R(4) = 0x60060000u;
            R(6) = gm_u32(OS_THREAD_ACTIVE_HEAD);
            R(4) = R(4) - 1793;
            R(5) = ~MSR_FE01;
            while (CMPS(R(6), 0) != 0) {
                GM_LOOP();
                R(0) = gm_u32(R(6) + CTX_SRR1);
                R(0) &= R(5);
                gm_set_u32(R(6) + CTX_SRR1, R(0));
                R(0) = gm_u32(R(6) + CTX_FPSCR);
                R(0) &= ~FPSCR_ENABLE_MASK;
                R(0) &= R(4);
                gm_set_u32(R(6) + CTX_FPSCR, R(0));
                R(6) = gm_u32(R(6) + THREAD_CTX_LINK);
            }
            R(0) = ~MSR_FE01;
            R(4) = R(3) & ~FPSCR_ENABLE_MASK;
            R(31) &= R(0);
        }
        R(3) = 0x60060000u;
        R(0) = R(3) - 1793;
        R(3) = R(4) & R(0);
        CALL(0x801AD868u, F_PPC_MTFPSCR);
        R(3) = R(31);
        CALL(0x801AD870u, F_PPC_MTMSR);
    }
    R(3) = R(29);
    CALL(0x801AD878u, F_OS_RESTORE_INTERRUPTS);
    R(3) = R(30);
}

/* ================================================================== the IPL fonts
   (OSFont: the ROM's ANSI and Shift-JIS fonts, Yay0 in the ROM, expanded to I4 / I8 sheets.
   OSFontHeader by use: +16 cell width (u16), +18 cell height, +20 sheet size, +24 sheet format,
   +26 sheet columns, +28 sheet rows, +30 sheet width, +34 width table offset, +36 sheet offset,
   +40 sheet bytes, +44 the 4-entry palette) */
#define SDA_FONT_ENCODE         (-24920)    /* u16: the encoding (0xFFFF: not decided yet) */
#define SDA_FONT_PARSE          (-20424)    /* the string parser for the encoding */
#define SDA_FONT_ANSI           (-20412)    /* OSFontHeader *: the ANSI font */
#define SDA_FONT_SJIS           (-20416)    /* OSFontHeader *: the Shift-JIS font */
#define SDA_FONT_FIXED_ANSI     (-20420)    /* BOOL (by use: a UTF string's ASCII from the Shift-JIS font) */
#define SDA2_FONT_BLANK         (-20336)    /* r2 + n: 4 x u16, the blank cell's pixels */
#define FONT_ENCODE_ANSI        0
#define FONT_ENCODE_SJIS        1
#define FONT_ENCODE_UTF8        3
#define FONT_ENCODE_UTF16       4
#define FONT_ENCODE_UTF32       5
#define FONT_ENCODE_UNSET       0xFFFFu
#define OS_TV_MODE              204         /* 0x800000CC (by use: 0 = NTSC; then VI_DTV decides) */
#define VI_DTV_STATUS           0xCC00206Eu
#define FH_CELL_W               16
#define FH_CELL_H               18
#define FH_SHEET_SIZE           20
#define FH_SHEET_FORMAT         24
#define FH_SHEET_COLS           26
#define FH_SHEET_ROWS           28
#define FH_SHEET_W              30
#define FH_WIDTH_TABLE          34
#define FH_SHEET_IMAGE          36
#define FH_SHEET_BYTES          40
#define FH_PALETTE              44
#define FONT_SHEET_I4           0
#define FONT_SHEET_I8           2
#define FONT_ROM_SJIS           0x1AFF00u   /* (lis 0x1B, addi -256: the ROM's Shift-JIS font) */
#define FONT_ROM_SJIS_SIZE      0x4D000u    /* (lis 5, addi -12288) */
#define FONT_ROM_ANSI           0x1FCF00u   /* (lis 0x20, addi -12544: the ANSI font) */
#define FONT_ROM_ANSI_SIZE      12288
#define FONT_ROM_CHUNK          256
#define FONT_ANSI_TEMP          0x1D120u    /* the ANSI font's Yay0 above its sheet (by use) */
#define FONT_SJIS_TEMP          0xD3F00u
#define FONT_UTF_TEMP           0xF4020u
#define FONT_UTF_SJIS           0x20120u    /* the Shift-JIS font after the ANSI one */
#define FONT_BLANK_CODE         84
#define SJIS_HALF_TABLE         0x80332F58u /* (lis 0x8033, addi 12120): ANSI 0x20-0xDF in the SJIS font */
#define SJIS_ZEN_TABLE          0x803330D8u /* (addi 12504): 0x8140-0x879E */
#define SJIS_KANJI_BASE         702
#define F_OS_READ_ROM           0x801B4310u
#define F_FONT_GET_CODE         0x801AFDB0u
#define F_FONT_DECODE           0x801AFEF0u
#define F_FONT_READ             0x801B0170u
#define F_FONT_PARSE_S          0x801B05A0u
#define F_FONT_PARSE_UTF        0x801B06A0u
#define F_FONT_EXPAND           0x801B0AF0u
#define F_UTF8_TO_UTF32         0x801B63B0u
#define F_UTF16_TO_UTF32        0x801B64D0u
#define F_UTF32_TO_ANSI         0x801B6540u
#define F_UTF32_TO_SJIS         0x801B65C0u

/* srawi with its CA (a negative value that loses 1 bits), addze */
static inline uint32_t srawi_(ppc_context *ctx, uint32_t v, int s) {
    int32_t x = (int32_t)v; ctx->xer_ca = x < 0 && (v & ((1u << s) - 1)) != 0; return (uint32_t)(x >> s);
}
#define SRAWI(v, s) srawi_(ctx, (v), (s))
#define ADDZE(v)    ADDE((v), 0)

/* OSGetFontEncode, as every font function has it inline: decided the first time (NTSC: VI_DTV's
   bit 1 - Shift-JIS on a Japanese console -, else ANSI) along with the ANSI / SJIS parser;
   r0 = the encoding */
static void font_encode(GM_CTX) {
    R(0) = gm_u16(SDA(SDA_FONT_ENCODE));
    if (CMPU(R(0), FONT_ENCODE_UNSET) != 0) return;
    R(4) = LOWMEM;
    R(0) = gm_u32(LOWMEM + OS_TV_MODE);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0xCC000000u;
        R(0) = i2_rotl(gm_u16(VI_DTV_STATUS), 31) & 1u;
    } else
        R(0) = 0;
    gm_set_u16(SDA(SDA_FONT_ENCODE), (uint16_t)R(0));
    R(4) = F_FONT_PARSE_S;
    R(0) &= 0xFFFFu;
    gm_set_u32(SDA(SDA_FONT_PARSE), R(4));
}

/* the row of a two-byte Shift-JIS code (lead - lead_base) * 188 in r3, its trail byte in r4,
   r0 = 1 when the trail byte is one (0x40-0xFC but 0x7F) */
static void sjis_trail(GM_CTX, uint32_t lead_base) {
    R(3) = i2_rotl(R(4), 24) & 0xFFu;
    R(4) &= 0xFFu;
    R(3) -= lead_base;
    R(0) = 0;
    int lt = CMPU(R(4), 0x40) < 0;
    R(3) = (uint32_t)((int32_t)R(3) * 188);
    if (!lt && CMPU(R(4), 0xFC) <= 0 && CMPU(R(4), 0x7F) != 0) R(0) = 1;
}

/* fn_801AFDB0 (GetFontCode(encode, code), by use): the cell of a character in its font */
GM_HLE_INT(fn_801AFDB0, 0, 0) {
    if (CMPU(R(3), FONT_ENCODE_SJIS) == 0) {
        if (CMPU(R(4), 0x20) >= 0 && CMPU(R(4), 0xDF) <= 0) {       /* half-width */
            R(0) = R(4) - 32;
            R(3) = SJIS_HALF_TABLE;
            R(0) = i2_rotl(R(0), 1) & ~1u;
            R(3) = gm_u16(R(3) + R(0));
            return;
        }
        if (CMPU(R(4), 0x889E) > 0 && CMPU(R(4), 0x9872) <= 0) {    /* kanji */
            sjis_trail(GM_PASS, 136);
            if (CMPS(R(0), 0) == 0) { R(3) = 0; return; }
            R(4) -= 64;
            if (CMPS(R(4), 64) >= 0) R(4) -= 1;
            R(3) = R(3) + R(4);
            R(3) += SJIS_KANJI_BASE;
            return;
        }
        if (CMPU(R(4), 0x8140) >= 0 && CMPU(R(4), 0x879E) < 0) {    /* the symbols */
            sjis_trail(GM_PASS, 129);
            if (CMPS(R(0), 0) == 0) { R(3) = 0; return; }
            R(4) -= 64;
            if (CMPS(R(4), 64) >= 0) R(4) -= 1;
            R(0) = R(3) + R(4);
            R(3) = SJIS_ZEN_TABLE;
            R(0) = i2_rotl(R(0), 1) & ~1u;
            R(3) = gm_u16(R(3) + R(0));
            return;
        }
    } else {
        R(3) = R(4) + 0x10000u;
        R(0) = R(3) - 33;
        R(0) &= 0xFFFFu;
        if (CMPU(R(0), 0xDE) <= 0) { R(3) = R(4) - 32; return; }
    }
    R(3) = 0;
}

/* fn_801AFEF0 (Decode(src, dst), by use): Yay0 - a flag word a 32 codes, literal bytes from the
   data part, back references (12-bit distance, 4-bit count or a count byte + 18) from the link
   part, copied 8 at a time while more than 8 are left */
GM_HLE_VOID(fn_801AFEF0, 0, 0) {
    I2_FN(0x801AFEF0); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(11) = f + 32;
    R(5) = gm_u32(R(3) + 12);
    R(30) = R(3) + 16;
    R(0) = gm_u32(R(3) + 4);                                  /* the decoded size */
    R(8) = 0;
    R(29) = R(3) + R(5);                                      /* the data part */
    R(9) = gm_u32(R(3) + 8);                                  /* the link part (offset) */
    R(11) = 0;
    R(5) = 0x80000000u;
    for (;;) {
        if (CMPS(R(11), 0) == 0) { R(12) = gm_u32(R(30)); R(11) = 32; R(30) += 4; }
        if (REC(R(6) = R(12) & 0x80000000u) != 0) {
            R(6) = gm_u8(R(29));
            R(29) += 1;
            gm_set_u8(R(4) + R(8), (uint8_t)R(6));
            R(8) += 1;
        } else {
            R(7) = R(3) + R(9);
            R(6) = gm_u8(R(3) + R(9));
            R(7) = gm_u8(R(7) + 1);
            R(9) += 2;
            R(7) = (i2_rotl(R(6), 8) & 0xFF00u) | (R(7) & ~0xFF00u);
            R(10) = REC(SRAWI(R(7), 12));
            R(6) = R(7) & 0xFFFu;
            R(7) = R(8) - R(6);
            if (R(10) == 0) { R(6) = gm_u8(R(29)); R(29) += 1; R(10) = R(6) + 18; }
            else R(10) += 2;
            int pos = CMPS_F(1, R(10), 0) > 0;
            R(6) = 0;
            if (pos) {
                int gt8 = CMPS(R(10), 8) > 0;
                R(27) = R(10) - 8;
                if (gt8) {
                    R(28) = 0;
                    R(26) = R(5) - 2;
                    if (CMPS(R(10), R(26)) <= 0) R(28) = 1;
                    if (CMPS(R(28), 0) != 0) {
                        R(31) = R(27) + 7;
                        R(28) = R(4) + R(8);
                        R(31) = i2_rotl(R(31), 29) & 0x1FFFFFFFu;
                        ctx->ctr = R(31);
                        if (CMPS(R(27), 0) > 0) {
                            for (;;) {
                                R(26) = R(4) + R(7);
                                R(27) = R(8) + R(4);
                                R(31) = gm_u8(R(26) - 1);
                                R(8) += 8;
                                gm_set_u8(R(28), (uint8_t)R(31));
                                R(28) += 8;
                                R(6) += 8;
                                R(31) = gm_u8(R(4) + R(7));
                                R(7) += 8;
                                gm_set_u8(R(27) + 1, (uint8_t)R(31));
                                for (uint32_t k = 1; k < 7; k++) {
                                    R(31) = gm_u8(R(26) + k);
                                    gm_set_u8(R(27) + k + 1, (uint8_t)R(31));
                                }
                                if (--ctx->ctr == 0) break;
                                GM_LOOP();
                            }
                        }
                    }
                }
                R(31) = R(10) - R(6);
                R(28) = R(4) + R(8);
                ctx->ctr = R(31);
                if (CMPS(R(6), R(10)) < 0) {
                    for (;;) {
                        R(10) = R(4) + R(7);
                        R(7) += 1;
                        R(10) = gm_u8(R(10) - 1);
                        R(6) += 1;
                        gm_set_u8(R(28), (uint8_t)R(10));
                        R(28) += 1;
                        R(8) += 1;
                        if (--ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
        int more = CMPS(R(8), R(0)) < 0;
        R(12) = i2_rotl(R(12), 1) & ~1u;
        R(11) -= 1;
        if (!more) break;
        GM_LOOP();
    }
    R(11) = f + 32;
}

/* OSSetFontEncode(encode): the old one returned; 0-5 taken (3-5, the UTF ones, with their own
   parser) */
GM_HLE_INT(OSSetFontEncode, SDA(SDA_FONT_ENCODE), 2, SDA(SDA_FONT_PARSE), 4) {
    font_encode(GM_PASS);
    if (CMPU_F(1, R(3), FONT_ENCODE_UTF32) <= 0) {
        int lt = CMPU(R(3), FONT_ENCODE_UTF8) < 0;
        gm_set_u16(SDA(SDA_FONT_ENCODE), (uint16_t)R(3));
        if (!lt) {
            R(3) = F_FONT_PARSE_UTF;
            gm_set_u32(SDA(SDA_FONT_PARSE), R(3));
        }
    }
    R(3) = R(0);
}

/* fn_801B0170 (ReadFont(img, encode, fontData), by use): the font out of the ROM, 256 bytes a
   read (each retried until it works), into img; Yay0 there decoded into fontData (else 0
   returned); for Shift-JIS, the blank cell (code 84) painted with the blank pixels; the decoded
   size returned */
static void font_read_rom(GM_CTX, int rbuf, int rofs, uint32_t ra) {
    while (CMPS(R(27), 0) > 0) {
        GM_LOOP();
        R(25) = FONT_ROM_CHUNK;
        if (CMPS(R(27), FONT_ROM_CHUNK) <= 0) R(25) = R(27);
        R(27) -= R(25);
        for (;;) {
            R(3) = R(rbuf);
            R(4) = R(25);
            R(5) = R(rofs);
            CALL(ra, F_OS_READ_ROM);
            if (CMPS(R(3), 0) != 0) break;
            GM_LOOP();
        }
        R(rofs) += R(25);
        R(rbuf) += R(25);
    }
}
GM_HLE_INT(fn_801B0170, 0, 0) {
    I2_FN(0x801B0170); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(11) = f + 48;
    int sjis = CMPU(R(4), FONT_ENCODE_SJIS) == 0;
    R(28) = R(3);
    R(29) = R(4);
    R(30) = R(5);
    if (sjis) {
        R(4) = 0x1B0000u;
        R(3) = 0x50000u;
        R(31) = R(28);
        R(26) = FONT_ROM_SJIS;
        R(27) = FONT_ROM_SJIS_SIZE;
        font_read_rom(GM_PASS, 31, 26, 0x801B01D4u);
    } else {
        R(3) = 0x200000u;
        R(26) = R(28);
        R(31) = FONT_ROM_ANSI;
        R(27) = FONT_ROM_ANSI_SIZE;
        font_read_rom(GM_PASS, 26, 31, 0x801B0228u);
    }
    if (CMPU(R(0) = gm_u8(R(28)), 'Y') == 0 && CMPU(R(0) = gm_u8(R(28) + 1), 'a') == 0
        && CMPU(R(0) = gm_u8(R(28) + 2), 'y') == 0)
        R(31) = gm_u32(R(28) + 4);
    else
        R(31) = 0;
    if (CMPS(R(31), 0) == 0) { R(3) = 0; R(11) = f + 48; return; }
    R(3) = R(28);
    R(4) = R(30);
    CALL(0x801B028Cu, F_FONT_DECODE);
    if (CMPU(R(29), FONT_ENCODE_SJIS) == 0) {
        /* the blank cell: its sheet, row and column from the code, then its rows 4-7's first
           four pixels (I4 tiles of 8 x 8 within the sheet) */
        R(5) = gm_u32(R(2) + SDA2_FONT_BLANK);
        R(3) = R(29);
        R(0) = gm_u32(R(2) + SDA2_FONT_BLANK + 4);
        R(4) = FONT_BLANK_CODE;
        gm_set_u32(f + 8, R(5));
        gm_set_u32(f + 12, R(0));
        CALL(0x801B02B0u, F_FONT_GET_CODE);
        R(11) = gm_u16(R(30) + FH_SHEET_COLS);
        R(4) = gm_u16(R(30) + FH_SHEET_ROWS);
        R(0) = gm_u16(R(30) + FH_SHEET_W);
        R(9) = (uint32_t)((int32_t)R(11) * (int32_t)R(4));
        R(5) = gm_u32(R(30) + FH_SHEET_IMAGE);
        R(4) = i2_rotl(R(0), 2) & 0xFFFFFFE0u;
        R(6) = gm_u16(R(30) + FH_CELL_H);
        R(0) = i2_rotl(R(0), 3) & 1u;
        R(7) = gm_u16(R(30) + FH_CELL_W);
        R(25) = divw((int32_t)R(3), (int32_t)R(9));
        R(0) = R(0) + R(4);
        R(10) = gm_u32(R(30) + FH_SHEET_SIZE);
        R(4) = R(30) + R(5);
        R(28) = SRAWI(R(0), 1);
        R(8) = gm_u16(f + 8);
        R(0) = (uint32_t)((int32_t)R(25) * (int32_t)R(9));
        R(9) = gm_u16(f + 10);
        R(3) = R(3) - R(0);
        R(5) = divw((int32_t)R(3), (int32_t)R(11));
        R(0) = (uint32_t)((int32_t)R(5) * (int32_t)R(11));
        R(5) = (uint32_t)((int32_t)R(5) * (int32_t)R(6));
        R(26) = R(3) - R(0);
        R(6) = R(5) + 4;
        R(26) = (uint32_t)((int32_t)R(26) * (int32_t)R(7));
        R(11) = R(5) + 5;
        R(3) = SRAWI(R(6), 3);
        R(0) = i2_rotl(R(6), 29) & 0xE0000000u;
        R(12) = ADDZE(R(3));
        R(7) = i2_rotl(R(6), 1) & 1u;
        R(29) = (uint32_t)((int32_t)R(25) * (int32_t)R(10));
        R(3) = SRAWI(R(26), 3);
        R(0) = R(0) - R(7);
        R(10) = ADDZE(R(3));
        R(3) = i2_rotl(R(0), 3);
        R(0) = i2_rotl(R(26), 29) & 0xE0000000u;
        R(6) = i2_rotl(R(26), 1) & 1u;
        R(29) = i2_rotl(R(29), 31) & 0x7FFFFFFFu;
        R(12) = (uint32_t)((int32_t)R(28) * (int32_t)R(12));
        R(7) = R(3) + R(7);
        R(0) = R(0) - R(6);
        R(4) = R(4) + R(29);
        R(3) = i2_rotl(R(0), 3);
        R(0) = i2_rotl(R(10), 4) & 0xFFFFFFF0u;
        R(3) = R(3) + R(6);
        R(12) = R(4) + R(12);
        R(10) = i2_rotl(R(7), 1) & ~1u;
        R(6) = i2_rotl(R(11), 29) & 0xE0000000u;
        R(3) = SRAWI(R(3), 2);
        R(12) = R(12) + R(0);
        R(7) = i2_rotl(R(11), 1) & 1u;
        R(6) = R(6) - R(7);
        R(3) = ADDZE(R(3));
        R(12) = R(12) + R(10);
        gm_set_u16(R(12) + R(3), (uint16_t)R(8));
        R(6) = i2_rotl(R(6), 3);
        R(6) = R(6) + R(7);
        R(8) = R(5) + 6;
        R(12) = gm_u16(R(30) + FH_SHEET_W);
        R(10) = i2_rotl(R(6), 1) & ~1u;
        R(6) = i2_rotl(R(8), 29) & 0xE0000000u;
        R(7) = i2_rotl(R(8), 1) & 1u;
        R(28) = i2_rotl(R(12), 2) & 0xFFFFFFE0u;
        R(12) = i2_rotl(R(12), 3) & 1u;
        R(12) = R(12) + R(28);
        R(6) = R(6) - R(7);
        R(12) = SRAWI(R(12), 1);
        R(11) = SRAWI(R(11), 3);
        R(6) = i2_rotl(R(6), 3);
        R(11) = ADDZE(R(11));
        R(6) = R(6) + R(7);
        R(11) = (uint32_t)((int32_t)R(12) * (int32_t)R(11));
        R(6) = i2_rotl(R(6), 1) & ~1u;
        R(7) = R(4) + R(11);
        R(7) = R(7) + R(0);
        R(7) = R(7) + R(10);
        gm_set_u16(R(7) + R(3), (uint16_t)R(9));
        R(7) = gm_u16(R(30) + FH_SHEET_W);
        R(9) = i2_rotl(R(7), 2) & 0xFFFFFFE0u;
        R(7) = i2_rotl(R(7), 3) & 1u;
        R(7) = R(7) + R(9);
        R(9) = SRAWI(R(7), 1);
        R(7) = SRAWI(R(8), 3);
        R(7) = ADDZE(R(7));
        R(7) = (uint32_t)((int32_t)R(9) * (int32_t)R(7));
        R(7) = R(4) + R(7);
        R(7) = R(7) + R(0);
        R(7) = R(7) + R(6);
        R(6) = gm_u16(f + 12);
        R(8) = R(5) + 7;
        gm_set_u16(R(7) + R(3), (uint16_t)R(6));
        R(6) = i2_rotl(R(8), 29) & 0xE0000000u;
        R(7) = i2_rotl(R(8), 1) & 1u;
        R(5) = gm_u16(f + 14);
        R(9) = gm_u16(R(30) + FH_SHEET_W);
        R(6) = R(6) - R(7);
        R(6) = i2_rotl(R(6), 3);
        R(10) = i2_rotl(R(9), 2) & 0xFFFFFFE0u;
        R(9) = i2_rotl(R(9), 3) & 1u;
        R(9) = R(9) + R(10);
        R(6) = R(6) + R(7);
        R(9) = SRAWI(R(9), 1);
        R(7) = SRAWI(R(8), 3);
        R(6) = i2_rotl(R(6), 1) & ~1u;
        R(7) = ADDZE(R(7));
        R(7) = (uint32_t)((int32_t)R(9) * (int32_t)R(7));
        R(4) = R(4) + R(7);
        R(4) = R(4) + R(0);
        R(4) = R(4) + R(6);
        gm_set_u16(R(4) + R(3), (uint16_t)R(5));
    }
    R(3) = R(31);
    R(11) = f + 48;
}

/* a Shift-JIS lead byte (0x81-0x9F, 0xE0-0xFC) in r(rc) at string r(rs) - 1: with a trail byte
   (in r(rt)) the two put together, the string past it */
static void sjis_pair(GM_CTX, int rc, int rs, int rt) {
    int lt = CMPU(R(rc), 0x81) < 0;
    R(0) = 0;
    if ((!lt && CMPU(R(rc), 0x9F) <= 0) || (CMPU(R(rc), 0xE0) >= 0 && CMPU(R(rc), 0xFC) <= 0)) R(0) = 1;
    if (CMPS(R(0), 0) == 0) return;
    R(rt) = gm_u8(R(rs));
    R(0) = 0;
    if (CMPU(R(rt), 0x40) >= 0 && CMPU(R(rt), 0xFC) <= 0 && CMPU(R(rt), 0x7F) != 0) R(0) = 1;
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u8(R(rs));
    R(0) = (i2_rotl(R(rc), 8) & 0xFFFF00u) | (R(0) & ~0xFFFF00u);
    R(rs) += 1;
    R(rc) = R(0) & 0xFFFFu;
}

/* fn_801B05A0 (ParseStringS(encode, string, &font, &code), by use): the next character of an
   ANSI / Shift-JIS string, its font and cell; the string past it returned */
GM_HLE_INT(fn_801B05A0, GM_ARG(2), 4, GM_ARG(3), 4) {
    I2_FN(0x801B05A0); uint32_t lr = ctx->lr; (void)lr;
    int c = CMPS(R(3), FONT_ENCODE_ANSI);
    R(7) = 0;
    R(31) = R(6);
    R(30) = R(4);
    if (c == 0) {
        R(7) = gm_u8(R(4));
        R(6) = gm_u32(SDA(SDA_FONT_ANSI));
        if (CMPS(R(7), 0) != 0) R(30) = R(4) + 1;
    } else if (CMPS(R(3), FONT_ENCODE_SJIS) == 0) {
        R(7) = gm_u8(R(4));
        R(6) = gm_u32(SDA(SDA_FONT_SJIS));
        if (CMPS(R(7), 0) != 0) {
            R(30) = R(4) + 1;
            sjis_pair(GM_PASS, 7, 30, 4);
        }
    }
    gm_set_u32(R(5), R(6));
    R(4) = R(7);
    CALL(0x801B0678u, F_FONT_GET_CODE);
    gm_set_u32(R(31), R(3));
    R(3) = R(30);
}

/* fn_801B06A0 (ParseStringW(encode, string, &font, &code), by use): the same for every encoding:
   UTF-8 / UTF-16 / UTF-32 to UTF-32, which goes to the Shift-JIS font when the ANSI font lacks it
   (or, with the flag at -20420 set, when it is ASCII) and the Shift-JIS font has it, else to
   the ANSI font */
GM_HLE_INT(fn_801B06A0, GM_ARG(2), 4, GM_ARG(3), 4) {
    I2_FN(0x801B06A0); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(11) = f + 48;
    int c = CMPS(R(3), FONT_ENCODE_ANSI);
    R(30) = 0;
    gm_set_u32(f + 8, R(30));
    R(26) = R(3);
    R(27) = R(4);
    R(28) = R(5);
    R(29) = R(6);
    if (c == 0) {
        R(30) = gm_u8(R(4));
        R(31) = gm_u32(SDA(SDA_FONT_ANSI));
        if (CMPS(R(30), 0) != 0) R(27) = R(4) + 1;
    } else if (CMPS(R(3), FONT_ENCODE_SJIS) == 0) {
        R(30) = gm_u8(R(4));
        R(31) = gm_u32(SDA(SDA_FONT_SJIS));
        if (CMPS(R(30), 0) != 0) {
            R(27) = R(4) + 1;
            sjis_pair(GM_PASS, 30, 27, 3);
        }
    } else if (CMPS(R(3), FONT_ENCODE_UTF8) == 0) {
        R(3) = R(27); R(4) = f + 8;
        CALL(0x801B07A0u, F_UTF8_TO_UTF32);
        R(27) = R(3);
    } else if (CMPS(R(3), FONT_ENCODE_UTF16) == 0) {
        R(3) = R(27); R(4) = f + 8;
        CALL(0x801B07B4u, F_UTF16_TO_UTF32);
        R(27) = R(3);
    } else if (CMPS(R(3), FONT_ENCODE_UTF32) == 0) {
        R(0) = gm_u32(R(4));
        gm_set_u32(f + 8, R(0));
        if (CMPS(R(0), 0) != 0) R(27) = R(4) + 4;
    }
    R(3) = gm_u32(f + 8);
    if (CMPS(R(3), 0) != 0) {
        R(31) = gm_u32(SDA(SDA_FONT_ANSI));
        R(26) = FONT_ENCODE_ANSI;
        CALL(0x801B07E8u, F_UTF32_TO_ANSI);
        int sjis = 0;
        if (REC(R(30) = R(3) & 0xFFu) == 0) sjis = 1;
        else if (CMPS(R(0) = gm_u32(SDA(SDA_FONT_FIXED_ANSI)), 0) != 0
                 && CMPU(R(0) = gm_u32(f + 8), 0x7F) <= 0) sjis = 1;
        if (sjis) {
            R(3) = gm_u32(f + 8);
            CALL(0x801B0810u, F_UTF32_TO_SJIS);
            int none = REC(R(0) = R(3) & 0xFFFFu) == 0;
            R(30) = R(3);
            if (!none) {
                R(26) = FONT_ENCODE_SJIS;
                R(31) = gm_u32(SDA(SDA_FONT_SJIS));
            }
        }
    }
    gm_set_u32(R(28), R(31));
    R(3) = R(26);
    R(4) = R(30) & 0xFFFFu;
    CALL(0x801B0834u, F_FONT_GET_CODE);
    gm_set_u32(R(29), R(3));
    R(11) = f + 48;
    R(3) = R(27);
}

/* fn_801B0AF0 (ExpandFontSheet(font, src, dst), by use): a 2-bit sheet to I4 (two pixels a byte)
   or I8 through the font's palette, from the end backwards (dst may be src), two source bytes a
   pass; then the sheet stored out of the cache (b DCStoreRange) */
static void fx_i4(GM_CTX, uint32_t s, uint32_t d, int hi) {
    R(0) = gm_u8(s);
    if (hi) { R(8) = i2_rotl(R(0), 26) & 3u; R(0) = i2_rotl(R(0), 28) & 3u; }
    else    { R(8) = i2_rotl(R(0), 30) & 3u; R(0) &= 3u; }
    R(0) = gm_u8(R(6) + R(0));
    R(8) = gm_u8(R(6) + R(8));
    R(0) &= 0xFu;
    R(0) = (R(8) & 0xF0u) | (R(0) & ~0xF0u);
    gm_set_u8(d, (uint8_t)R(0));
}
static void fx_i8(GM_CTX, uint32_t s, uint32_t d, int rot) {
    R(0) = gm_u8(s);
    R(0) = rot ? i2_rotl(R(0), (uint32_t)rot) & 3u : R(0) & 3u;
    R(0) = gm_u8(R(6) + R(0));
    gm_set_u8(d, (uint8_t)R(0));
}
static void fx_i8_head(GM_CTX, uint32_t s) {          /* a source byte's first three pixels */
    R(9) = R(5) + R(8);
    fx_i8(GM_PASS, s, R(5) + R(8), 26);
    R(8) -= 4;
    fx_i8(GM_PASS, s, R(9) + 1, 28);
    fx_i8(GM_PASS, s, R(9) + 2, 30);
}
GM_HLE_VOID(fn_801B0AF0, 0, 0) {
    R(0) = gm_u16(R(3) + FH_SHEET_FORMAT);
    R(6) = R(3) + FH_PALETTE;
    if (CMPS(R(0), FONT_SHEET_I4) == 0) {
        R(7) = gm_u32(R(3) + FH_SHEET_BYTES);
        R(0) = i2_rotl(R(7), 1) & 1u;
        R(0) = R(0) + R(7);
        R(7) = SRAWI(R(0), 1);
        R(8) = REC(ADDC(R(7), 0xFFFFFFFFu));
        R(7) = R(4) + R(8);
        R(9) = i2_rotl(R(8), 1) & ~1u;
        R(4) = R(8) + 1;
        if ((int32_t)R(8) >= 0) {
            R(0) = REC(i2_rotl(R(4), 31) & 0x7FFFFFFFu);
            ctx->ctr = R(0);
            int single = 1;
            if (R(0) != 0) {
                for (;;) {
                    R(10) = R(5) + R(9);
                    fx_i4(GM_PASS, R(7), R(5) + R(9), 1);
                    R(9) -= 2;
                    fx_i4(GM_PASS, R(7), R(10) + 1, 0);
                    R(10) = R(5) + R(9);
                    fx_i4(GM_PASS, R(7) - 1, R(5) + R(9), 1);
                    R(9) -= 2;
                    { uint32_t s = R(7) - 1; R(7) -= 2; fx_i4(GM_PASS, s, R(10) + 1, 0); }
                    if (--ctx->ctr == 0) break;
                    GM_LOOP();
                }
                single = REC(R(4) = R(4) & 1u) != 0;
            }
            if (single) {
                ctx->ctr = R(4);
                for (;;) {
                    R(10) = R(5) + R(9);
                    fx_i4(GM_PASS, R(7), R(5) + R(9), 1);
                    R(9) -= 2;
                    { uint32_t s = R(7); R(7) -= 1; fx_i4(GM_PASS, s, R(10) + 1, 0); }
                    if (--ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
        }
    } else if (CMPU(R(0), FONT_SHEET_I8) == 0) {
        R(0) = gm_u32(R(3) + FH_SHEET_BYTES);
        R(0) = SRAWI(R(0), 2);
        R(7) = ADDZE(R(0));
        R(9) = REC(ADDC(R(7), 0xFFFFFFFFu));
        R(7) = R(4) + R(9);
        R(8) = i2_rotl(R(9), 2) & ~3u;
        R(4) = R(9) + 1;
        if ((int32_t)R(9) >= 0) {
            R(0) = REC(i2_rotl(R(4), 31) & 0x7FFFFFFFu);
            ctx->ctr = R(0);
            int single = 1;
            if (R(0) != 0) {
                for (;;) {
                    fx_i8_head(GM_PASS, R(7));
                    fx_i8(GM_PASS, R(7), R(9) + 3, 0);
                    fx_i8_head(GM_PASS, R(7) - 1);
                    { uint32_t s = R(7) - 1; R(7) -= 2; fx_i8(GM_PASS, s, R(9) + 3, 0); }
                    if (--ctx->ctr == 0) break;
                    GM_LOOP();
                }
                single = REC(R(4) = R(4) & 1u) != 0;
            }
            if (single) {
                ctx->ctr = R(4);
                for (;;) {
                    fx_i8_head(GM_PASS, R(7));
                    { uint32_t s = R(7); R(7) -= 1; fx_i8(GM_PASS, s, R(9) + 3, 0); }
                    if (--ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
        }
    }
    R(4) = gm_u32(R(3) + FH_SHEET_BYTES);
    R(3) = R(5);
    GM_TAIL(F_DC_STORE_RANGE, 0);
}

/* fn_801B0D60 (OSInitFont(fontData), by use): the encoding's fonts read and expanded (UTF: both,
   the Yay0 of each read above the ANSI font's end); FALSE when a font is not in the ROM */
static int font_load(GM_CTX, int sda, uint32_t ra_read, uint32_t ra_expand) {
    CALL(ra_read, F_FONT_READ);
    if (CMPS(R(3), 0) == 0) { R(3) = 0; return 0; }
    R(5) = gm_u32(SDA(sda));
    R(3) = gm_u32(R(5) + FH_SHEET_IMAGE);
    R(0) = R(3) + 31;
    R(4) = R(5) + R(3);
    R(0) &= ~31u;
    gm_set_u32(R(5) + FH_SHEET_IMAGE, R(0));
    R(3) = gm_u32(SDA(sda));
    R(0) = gm_u32(R(3) + FH_SHEET_IMAGE);
    R(5) = R(3) + R(0);
    CALL(ra_expand, F_FONT_EXPAND);
    return 1;
}
GM_HLE_INT(fn_801B0D60, 0, 0) {
    I2_FN(0x801B0D60); uint32_t lr = ctx->lr; (void)lr;
    R(5) = R(3);
    font_encode(GM_PASS);
    R(4) = R(0) & 0xFFFFu;
    R(0) = R(4) - FONT_ENCODE_UTF8;
    if (CMPU(R(0), FONT_ENCODE_UTF32 - FONT_ENCODE_UTF8) > 0) {
        if (CMPS(R(4), FONT_ENCODE_ANSI) == 0) {
            gm_set_u32(SDA(SDA_FONT_ANSI), R(3));
            R(3) += FONT_ANSI_TEMP;
            R(4) = FONT_ENCODE_ANSI;
            if (!font_load(GM_PASS, SDA_FONT_ANSI, 0x801B0DF8u, 0x801B0E30u)) return;
        } else if (CMPS(R(4), FONT_ENCODE_SJIS) == 0) {
            gm_set_u32(SDA(SDA_FONT_SJIS), R(3));
            R(3) += FONT_SJIS_TEMP;
            R(4) = FONT_ENCODE_SJIS;
            if (!font_load(GM_PASS, SDA_FONT_SJIS, 0x801B0E48u, 0x801B0E80u)) return;
        }
    } else {
        R(31) = R(3) + FONT_UTF_TEMP;
        gm_set_u32(SDA(SDA_FONT_ANSI), R(3));
        R(4) = FONT_ENCODE_ANSI;
        R(3) = R(31);
        if (!font_load(GM_PASS, SDA_FONT_ANSI, 0x801B0E9Cu, 0x801B0ED4u)) return;
        R(5) = gm_u32(SDA(SDA_FONT_ANSI));
        R(3) = R(31);
        R(4) = FONT_ENCODE_SJIS;
        R(5) += FONT_UTF_SJIS;
        gm_set_u32(SDA(SDA_FONT_SJIS), R(5));
        if (!font_load(GM_PASS, SDA_FONT_SJIS, 0x801B0EF0u, 0x801B0F28u)) return;
    }
    R(3) = 1;
}

/* fn_801B0F40 (OSGetFontTexture(string, &image, &x, &y, &width), by use): the next character's
   sheet, its cell's place on it and (if asked) its width; the string past it returned.
   hle_fn_801B1090 (OSGetFontWidth(string, &width)): the width only */
static void font_parse(GM_CTX, gptr f, uint32_t ra) {
    font_encode(GM_PASS);
    R(12) = gm_u32(SDA(SDA_FONT_PARSE));
    R(4) = R(3);
    R(3) = R(0) & 0xFFFFu;
    R(5) = f + 12;
    R(6) = f + 8;
    ctx->ctr = R(12);
    GM_CALLV(ra, ctx->ctr, 0);
}
static void font_width(GM_CTX, gptr f) {
    R(5) = gm_u32(f + 12);
    R(4) = gm_u32(f + 8);
    R(0) = gm_u16(R(5) + FH_WIDTH_TABLE);
    R(0) = R(5) + R(0);
    R(0) = gm_u8(R(4) + R(0));
    gm_set_u32(R(31), R(0));
}
GM_HLE_INT(fn_801B0F40, GM_ARG(1), 4, GM_ARG(2), 4, GM_ARG(3), 4, GM_ARG(4), 4) {
    I2_FN(0x801B0F40); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(31) = R(7);
    R(30) = R(6);
    R(29) = R(5);
    R(28) = R(4);
    font_parse(GM_PASS, f, 0x801B0FD4u);
    R(7) = gm_u32(f + 12);
    int nowidth = CMPS(R(31), 0) == 0;
    R(6) = gm_u32(f + 8);
    R(5) = gm_u16(R(7) + FH_SHEET_COLS);
    R(4) = gm_u16(R(7) + FH_SHEET_ROWS);
    R(0) = gm_u32(R(7) + FH_SHEET_IMAGE);
    R(5) = (uint32_t)((int32_t)R(5) * (int32_t)R(4));
    R(4) = gm_u32(R(7) + FH_SHEET_SIZE);
    R(0) = R(7) + R(0);
    R(6) = divw((int32_t)R(6), (int32_t)R(5));
    R(4) = (uint32_t)((int32_t)R(4) * (int32_t)R(6));
    R(0) = R(4) + R(0);
    gm_set_u32(R(28), R(0));
    R(8) = gm_u32(f + 12);
    R(4) = gm_u32(f + 8);
    R(7) = gm_u16(R(8) + FH_SHEET_COLS);
    R(5) = gm_u16(R(8) + FH_SHEET_ROWS);
    R(6) = (uint32_t)((int32_t)R(6) * (int32_t)R(7));
    R(0) = gm_u16(R(8) + FH_CELL_W);
    R(5) = (uint32_t)((int32_t)R(6) * (int32_t)R(5));
    R(5) = R(4) - R(5);
    R(6) = divw((int32_t)R(5), (int32_t)R(7));
    R(4) = (uint32_t)((int32_t)R(6) * (int32_t)R(7));
    R(4) = R(5) - R(4);
    R(0) = (uint32_t)((int32_t)R(4) * (int32_t)R(0));
    gm_set_u32(R(29), R(0));
    R(4) = gm_u32(f + 12);
    R(0) = gm_u16(R(4) + FH_CELL_H);
    R(0) = (uint32_t)((int32_t)R(6) * (int32_t)R(0));
    gm_set_u32(R(30), R(0));
    if (!nowidth) font_width(GM_PASS, f);
}
GM_HLE_INT(fn_801B1090, GM_ARG(1), 4) {
    I2_FN(0x801B1090); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(31) = R(4);
    font_parse(GM_PASS, f, 0x801B110Cu);
    if (CMPS(R(31), 0) != 0) font_width(GM_PASS, f);
}

/* ================================================================== interrupts
   (OSEnableInterrupts / OSRestoreInterrupts and SetInterruptMask are the port's; the masks:
   0x800000C4 the OS mask, 0x800000C8 the user mask) */
#define SDA_INT_HANDLER_TABLE   (-20392)    /* __OSInterruptHandler * */
#define OS_INT_MASK             0x800000C4u
#define OS_USER_INT_MASK        0x800000C8u
#define F_SET_INTERRUPT_MASK    0x801B12B0u

/* OSDisableInterrupts(): EE off, the old EE returned */
GM_HLE_INT(OSDisableInterrupts, 0, 0) {
    R(3) = ctx->msr;
    R(4) = R(3) & ~MSR_EE;
    ctx->msr = R(4);
    R(3) = i2_rotl(R(3), 17) & 1u;
}
/* __OSSetInterruptHandler(interrupt, handler): the old one returned / fn_801B11D0
   (__OSGetInterruptHandler) */
GM_HLE_INT(__OSSetInterruptHandler, gm_u32(SDA(SDA_INT_HANDLER_TABLE)) + 4 * GM_ARG(0), 4) {
    R(5) = gm_u32(SDA(SDA_INT_HANDLER_TABLE));
    R(0) = i2_rotl(R(3), 2) & ~3u;
    R(3) = gm_u32(R(5) + R(0));
    gm_set_u32(R(5) + R(0), R(4));
}
GM_HLE_INT(fn_801B11D0, 0, 0) {
    R(4) = gm_u32(SDA(SDA_INT_HANDLER_TABLE));
    R(0) = i2_rotl(R(3), 2) & ~3u;
    R(3) = gm_u32(R(4) + R(0));
}

/* __OSMaskInterrupts(mask) / __OSUnmaskInterrupts(mask): the OS mask changed with interrupts off,
   and the hardware masks set (SetInterruptMask, a group a call, until it returns 0); the old OS
   mask returned */
static void mask_ints(GM_CTX, int unmask, uint32_t ra_dis, uint32_t ra_set, uint32_t ra_res) {
    R(31) = R(3);
    CALL(ra_dis, F_OS_DISABLE_INTERRUPTS);
    R(4) = LOWMEM;
    R(30) = R(3);
    R(29) = gm_u32(OS_INT_MASK);
    R(5) = gm_u32(OS_USER_INT_MASK);
    R(0) = R(29) | R(5);
    if (!unmask) {
        R(3) = R(31) & ~R(0);
        R(31) = R(31) | R(29);
    } else {
        R(3) = R(31) & R(0);
        R(31) = R(29) & ~R(31);
    }
    gm_set_u32(OS_INT_MASK, R(31));
    R(31) = R(31) | R(5);
    while (CMPS(R(3), 0) != 0) {
        GM_LOOP();
        R(4) = R(31);
        CALL(ra_set, F_SET_INTERRUPT_MASK);
    }
    R(3) = R(30);
    CALL(ra_res, F_OS_RESTORE_INTERRUPTS);
    R(3) = R(29);
}
GM_HLE_INT(__OSMaskInterrupts, OS_INT_MASK, 4) {
    I2_FN(0x801B1510); uint32_t lr = ctx->lr; (void)lr;
    mask_ints(GM_PASS, 0, 0x801B1530u, 0x801B1560u, 0x801B1570u);
}
GM_HLE_INT(__OSUnmaskInterrupts, OS_INT_MASK, 4) {
    I2_FN(0x801B1590); uint32_t lr = ctx->lr; (void)lr;
    mask_ints(GM_PASS, 1, 0x801B15B0u, 0x801B15E0u, 0x801B15F0u);
}

/* ================================================================== modules (OSLink)
   OSModuleHeader: id +0, next +4, prev +8, numSections +12, sectionInfo +16, name +20,
   version +28, bssSize +32, rel +36, imp +40, impSize +44, prolog / epilog / unresolved
   sections +48 / +49 / +50, bssSection +51, prolog +52, epilog +56, unresolved +60, align +64,
   bssAlign +68, fixSize +72. The loaded modules: 0x800030C8 (head), 0x800030CC (tail); the
   name table: 0x800030D0. Relocations: offset (u16), type (u8), section (u8), addend (u32). */
#define OS_MODULE_HEAD          0x800030C8u
#define OS_MODULE_TAIL          0x800030CCu
#define OS_STRING_TABLE         0x800030D0u
#define MH_ID                   0
#define MH_NEXT                 4
#define MH_PREV                 8
#define MH_NUM_SECTIONS         12
#define MH_SECTION_INFO         16
#define MH_NAME                 20
#define MH_VERSION              28
#define MH_BSS_SIZE             32
#define MH_REL                  36
#define MH_IMP                  40
#define MH_IMP_SIZE             44
#define MH_PROLOG_SECTION       48
#define MH_EPILOG_SECTION       49
#define MH_UNRESOLVED_SECTION   50
#define MH_BSS_SECTION          51
#define MH_PROLOG               52
#define MH_EPILOG               56
#define MH_UNRESOLVED           60
#define MH_ALIGN                64
#define MH_BSS_ALIGN            68
#define MH_FIX_SIZE             72
#define SECTION_EXEC            1u
#define R_PPC_NONE              0
#define R_PPC_ADDR32            1
#define R_PPC_ADDR24            2
#define R_PPC_ADDR16            3
#define R_PPC_ADDR16_LO         4
#define R_PPC_ADDR16_HI         5
#define R_PPC_ADDR16_HA         6
#define R_PPC_REL24             10
#define R_PPC_REL14             11  /* (11-13: the REL14s) */
#define R_DOLPHIN_NOP           201
#define R_DOLPHIN_SECTION       202
#define R_DOLPHIN_END           203
#define STR_LINK                0x80330000u
#define STR_RELOCATE_UNKNOWN    15000
#define STR_UNDO_UNKNOWN        15040
#define F_MODULE_NOTIFY_LINK    0x801B1910u /* (the debugger's notifications: empty) */
#define F_MODULE_NOTIFY_UNLINK  0x801B1920u
#define F_MODULE_NOTIFY_PRE     0x801B1930u
#define F_MODULE_NOTIFY_POST    0x801B1940u
#define F_RELOCATE              0x801B1960u
#define F_UNDO                  0x801B1F50u

/* the debugger's notifications (blr) and OSSetStringTable(table) */
GM_HLE_VOID(fn_801B1910, 0, 0) { }
GM_HLE_VOID(fn_801B1920, 0, 0) { }
GM_HLE_VOID(fn_801B1930, 0, 0) { }
GM_HLE_VOID(fn_801B1940, 0, 0) { }
GM_HLE_VOID(OSSetStringTable, OS_STRING_TABLE, 4) { R(4) = LOWMEM; gm_set_u32(OS_STRING_TABLE, R(3)); }

/* the module's imp entry for id (r(rid)), 8 bytes a pass from imp (r(rp)); r(rp) at it, 0 when
   there is none */
static int find_imp(GM_CTX, int rp, int rid) {
    R(3) = R(rp) + R(0);
    R(0) = R(3) + 7;
    R(0) = R(0) - R(rp);
    R(0) = i2_rotl(R(0), 29) & 0x1FFFFFFFu;
    ctx->ctr = R(0);
    if (CMPU(R(rp), R(3)) < 0) {
        for (;;) {
            R(0) = gm_u32(R(rp));
            if (CMPU(R(0), R(rid)) == 0) return 1;
            R(rp) += 8;
            if (--ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    return 0;
}
/* a section relocated by R_DOLPHIN_SECTION is flushed and the instruction cache made to see it,
   when the section before it was executable */
static void reloc_flush(GM_CTX, int rs, uint32_t ra_flush, uint32_t ra_ic) {
    R(0) = gm_u32(R(29));
    R(4) = gm_u32(R(29) + 4);
    R(rs) = R(0) & ~1u;
    R(3) = R(rs);
    CALL(ra_flush, F_DC_FLUSH_RANGE);
    R(4) = gm_u32(R(29) + 4);
    R(3) = R(rs);
    CALL(ra_ic, F_IC_INVALIDATE_RANGE);
}

/* fn_801B1960 (Relocate(newModule, module), by use): module's relocations against newModule
   (0: the main program) applied */
GM_HLE_INT(fn_801B1960, 0, 0) {
    I2_FN(0x801B1960); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(11) = f + 48;
    int nomod = CMPS(R(3), 0) == 0;
    R(26) = R(3);
    R(27) = R(4);
    R(31) = nomod ? 0 : gm_u32(R(3) + MH_ID);
    R(24) = gm_u32(R(4) + MH_IMP);
    R(0) = gm_u32(R(4) + MH_IMP_SIZE);
    if (!find_imp(GM_PASS, 24, 31)) { R(3) = 0; R(11) = f + 48; return; }
    R(3) = R(26);
    R(4) = R(27);
    CALL(0x801B19E0u, F_MODULE_NOTIFY_PRE);
    R(30) = gm_u32(R(24) + 4);
    R(29) = 0;
    R(25) = STR_LINK;
    while (CMPU(R(4) = gm_u8(R(30) + 2), R_DOLPHIN_END) != 0) {
        GM_LOOP();
        R(0) = gm_u16(R(30));
        int dol = CMPS(R(31), 0) == 0;
        R(28) = R(28) + R(0);
        if (!dol) {
            R(0) = gm_u8(R(30) + 3);
            R(3) = gm_u32(R(26) + MH_SECTION_INFO);
            R(0) = i2_rotl(R(0), 3) & ~7u;
            R(0) = gm_u32(R(3) + R(0));
            R(3) = R(0) & ~SECTION_EXEC;
        } else
            R(3) = 0;
        switch ((int32_t)R(4)) {
        case R_PPC_NONE: case R_DOLPHIN_NOP:
            break;
        case R_PPC_ADDR32:
            R(0) = gm_u32(R(30) + 4);
            R(0) = R(3) + R(0);
            gm_set_u32(R(28), R(0));
            break;
        case R_PPC_ADDR24:
            R(0) = gm_u32(R(30) + 4);
            R(4) = gm_u32(R(28));
            R(3) = R(3) + R(0);
            R(0) = R(4) & 0xFC000003u;
            R(0) = (R(3) & 0x3FFFFFCu) | (R(0) & ~0x3FFFFFCu);
            gm_set_u32(R(28), R(0));
            break;
        case R_PPC_ADDR16: case R_PPC_ADDR16_LO:
            R(0) = gm_u32(R(30) + 4);
            R(0) = R(3) + R(0);
            gm_set_u16(R(28), (uint16_t)R(0));
            break;
        case R_PPC_ADDR16_HI:
            R(0) = gm_u32(R(30) + 4);
            R(0) = R(3) + R(0);
            R(0) = i2_rotl(R(0), 16) & 0xFFFFu;
            gm_set_u16(R(28), (uint16_t)R(0));
            break;
        case R_PPC_ADDR16_HA:
            R(0) = gm_u32(R(30) + 4);
            R(0) = R(3) + R(0);
            R(3) = i2_rotl(R(0), 16) & 0xFFFFu;
            R(0) = i2_rotl(R(0), 17) & 1u;
            R(0) = R(3) + R(0);
            gm_set_u16(R(28), (uint16_t)R(0));
            break;
        case 7: case 8: case 9:                                      /* ADDR14 */
            R(0) = gm_u32(R(30) + 4);
            R(4) = gm_u32(R(28));
            R(3) = R(3) + R(0);
            R(0) = R(4) & 0xFFFF0003u;
            R(0) = (R(3) & 0xFFFCu) | (R(0) & ~0xFFFCu);
            gm_set_u32(R(28), R(0));
            break;
        case R_PPC_REL24:
            R(0) = gm_u32(R(30) + 4);
            R(4) = gm_u32(R(28));
            R(0) = R(3) + R(0);
            R(3) = R(0) - R(28);
            R(0) = R(4) & 0xFC000003u;
            R(0) = (R(3) & 0x3FFFFFCu) | (R(0) & ~0x3FFFFFCu);
            gm_set_u32(R(28), R(0));
            break;
        case 11: case 12: case 13:                                   /* REL14 */
            R(0) = gm_u32(R(30) + 4);
            R(4) = gm_u32(R(28));
            R(0) = R(3) + R(0);
            R(3) = R(0) - R(28);
            R(0) = R(4) & 0xFFFF0003u;
            R(0) = (R(3) & 0xFFFCu) | (R(0) & ~0xFFFCu);
            gm_set_u32(R(28), R(0));
            break;
        case R_DOLPHIN_SECTION: {
            R(0) = gm_u8(R(30) + 3);
            int prev = CMPS(R(29), 0) != 0;
            R(3) = gm_u32(R(27) + MH_SECTION_INFO);
            R(0) = i2_rotl(R(0), 3) & ~7u;
            R(23) = R(3) + R(0);
            R(0) = gm_u32(R(3) + R(0));
            R(28) = R(0) & ~SECTION_EXEC;
            if (prev) reloc_flush(GM_PASS, 24, 0x801B1B90u, 0x801B1B9Cu);
            R(0) = gm_u32(R(23));
            R(29) = REC(R(0) &= SECTION_EXEC) != 0 ? R(23) : 0;
            break;
        }
        default:
            R(3) = R(25) + STR_RELOCATE_UNKNOWN;
            CRCLR6(); CALL(0x801B1BC4u, F_OS_REPORT);
            break;
        }
        R(30) += 8;
    }
    if (CMPS(R(29), 0) != 0) reloc_flush(GM_PASS, 25, 0x801B1BF0u, 0x801B1BFCu);
    R(3) = R(26);
    R(4) = R(27);
    CALL(0x801B1C08u, F_MODULE_NOTIFY_POST);
    R(3) = 1;
    R(11) = f + 48;
}

/* fn_801B1C30 (Link(module, bss, fixed), by use): a module of version 1-3 (and, from 2, its
   alignments) put at the end of the loaded list, its offsets made addresses, the bss section
   given bss, its relocations against the main program and every loaded module done (and theirs
   against it); fixed: the imp table cut after its own and the main program's entries (fixSize);
   bss cleared */
GM_HLE_INT(fn_801B1C30, 0, 0) {
    I2_FN(0x801B1C30); uint32_t lr = ctx->lr; (void)lr;
    R(0) = 0;
    R(31) = R(5);
    R(30) = R(4);
    R(29) = R(3);
    R(6) = gm_u32(R(3) + MH_VERSION);
    gm_set_u8(R(3) + MH_BSS_SECTION, (uint8_t)R(0));
    int bad = CMPU(R(6), 3) > 0;
    if (!bad && CMPU(R(6), 2) >= 0) {
        R(5) = gm_u32(R(3) + MH_ALIGN);
        if (CMPS(R(5), 0) != 0) {
            R(0) = divwu(R(3), R(5));
            R(0) = (uint32_t)((int32_t)R(0) * (int32_t)R(5));
            R(0) = REC(R(3) - R(0));
            if (R(0) != 0) bad = 1;
        }
        if (!bad) {
            R(5) = gm_u32(R(3) + MH_BSS_ALIGN);
            if (CMPS(R(5), 0) != 0) {
                R(0) = divwu(R(4), R(5));
                R(0) = (uint32_t)((int32_t)R(0) * (int32_t)R(5));
                R(0) = REC(R(4) - R(0));
                if (R(0) != 0) bad = 1;
            }
        }
    }
    if (bad) { R(3) = 0; return; }
    R(5) = LOWMEM;
    R(6) = gm_u32(OS_MODULE_TAIL);
    if (CMPS(R(6), 0) == 0) gm_set_u32(OS_MODULE_HEAD, R(3));
    else gm_set_u32(R(6) + MH_NEXT, R(3));
    R(0) = 0;
    gm_set_u32(R(3) + MH_PREV, R(6));
    R(5) = LOWMEM;
    gm_set_u32(R(3) + MH_NEXT, R(0));
    gm_set_u32(OS_MODULE_TAIL, R(3));
    R(0) = gm_u32(R(3) + MH_VERSION);
    R(6) = gm_u32(R(3) + MH_SECTION_INFO);
    R(5) = gm_u32(R(3) + MH_REL);
    int v3 = CMPU(R(0), 3) >= 0;
    R(0) = gm_u32(R(3) + MH_IMP);
    R(6) += R(3);
    R(5) += R(3);
    gm_set_u32(R(3) + MH_SECTION_INFO, R(6));
    R(0) += R(3);
    gm_set_u32(R(3) + MH_REL, R(5));
    gm_set_u32(R(3) + MH_IMP, R(0));
    if (v3) {
        R(0) = gm_u32(R(3) + MH_FIX_SIZE);
        R(0) += R(3);
        gm_set_u32(R(3) + MH_FIX_SIZE, R(0));
    }
    R(6) = 1;
    R(5) = 8;
    while (CMPU(R(6), R(0) = gm_u32(R(3) + MH_NUM_SECTIONS)) < 0) {   /* the sections */
        GM_LOOP();
        R(0) = gm_u32(R(3) + MH_SECTION_INFO);
        R(7) = R(0) + R(5);
        R(0) = gm_u32(R(5) + R(0));
        if (CMPS(R(0), 0) != 0) {
            R(0) += R(3);
            gm_set_u32(R(7), R(0));
        } else if (CMPS(R(0) = gm_u32(R(7) + 4), 0) != 0) {
            gm_set_u8(R(3) + MH_BSS_SECTION, (uint8_t)R(6));
            gm_set_u32(R(7), R(4));
        }
        R(5) += 8;
        R(6) += 1;
    }
    R(5) = gm_u32(R(3) + MH_IMP);
    for (;;) {                                                       /* the imp offsets */
        R(4) = gm_u32(R(3) + MH_IMP);
        R(0) = gm_u32(R(3) + MH_IMP_SIZE);
        R(0) = R(4) + R(0);
        if (CMPU(R(5), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(5) + 4);
        R(0) += R(3);
        gm_set_u32(R(5) + 4, R(0));
        R(5) += 8;
    }
    static const int sect[3] = { MH_PROLOG_SECTION, MH_EPILOG_SECTION, MH_UNRESOLVED_SECTION };
    static const int addr[3] = { MH_PROLOG, MH_EPILOG, MH_UNRESOLVED };
    for (int i = 0; i < 3; i++) {
        R(0) = gm_u8(R(3) + sect[i]);
        if (CMPS(R(0), 0) == 0) continue;
        R(4) = gm_u32(R(3) + MH_SECTION_INFO);
        R(0) = i2_rotl(R(0), 3) & 0x7F8u;
        R(5) = gm_u32(R(3) + addr[i]);
        R(0) = gm_u32(R(4) + R(0));
        R(0) &= ~SECTION_EXEC;
        R(0) = R(5) + R(0);
        gm_set_u32(R(3) + addr[i], R(0));
    }
    R(4) = LOWMEM;
    R(4) = gm_u32(OS_STRING_TABLE);
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u32(R(3) + MH_NAME);
        R(0) += R(4);
        gm_set_u32(R(3) + MH_NAME, R(0));
    }
    R(4) = R(29);
    R(3) = 0;
    CALL(0x801B1E44u, F_RELOCATE);
    R(3) = LOWMEM;
    R(28) = gm_u32(OS_MODULE_HEAD);
    while (CMPS(R(28), 0) != 0) {
        GM_LOOP();
        R(3) = R(29);
        R(4) = R(28);
        CALL(0x801B1E5Cu, F_RELOCATE);
        if (CMPU(R(28), R(29)) != 0) {
            R(3) = R(28);
            R(4) = R(29);
            CALL(0x801B1E70u, F_RELOCATE);
        }
        R(28) = gm_u32(R(28) + MH_NEXT);
    }
    if (CMPS(R(31), 0) != 0) {
        R(4) = gm_u32(R(29) + MH_IMP);
        R(0) = gm_u32(R(29) + MH_IMP_SIZE);
        R(5) = R(4);
        R(3) = R(4) + R(0);
        R(0) = R(3) + 7;
        R(0) = R(0) - R(4);
        R(0) = i2_rotl(R(0), 29) & 0x1FFFFFFFu;
        ctx->ctr = R(0);
        if (CMPU(R(4), R(3)) < 0) {
            for (;;) {
                R(3) = gm_u32(R(5));
                if (CMPS(R(3), 0) == 0 || CMPU(R(3), R(0) = gm_u32(R(29) + MH_ID)) == 0) {
                    R(0) = R(5) - R(4);
                    gm_set_u32(R(29) + MH_IMP_SIZE, R(0));
                    break;
                }
                R(5) += 8;
                if (--ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    R(5) = gm_u32(R(29) + MH_BSS_SIZE);
    R(3) = R(30);
    R(4) = 0;
    CALL(0x801B1EECu, F_MEMSET);
    R(3) = R(29);
    CALL(0x801B1EF4u, F_MODULE_NOTIFY_LINK);
    R(3) = 1;
}

/* fn_801B1F50 (Undo(newModule, module), by use): module's relocations against newModule taken
   back out (0, or the unresolved stub for a branch) */
GM_HLE_INT(fn_801B1F50, 0, 0) {
    I2_FN(0x801B1F50); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(11) = f + 48;
    R(25) = gm_u32(R(4) + MH_IMP);
    R(26) = R(3);
    R(0) = gm_u32(R(4) + MH_IMP_SIZE);
    R(27) = R(4);
    R(4) = gm_u32(R(3) + MH_ID);
    if (!find_imp(GM_PASS, 25, 4)) { R(3) = 0; R(11) = f + 48; return; }
    R(3) = R(26);
    R(4) = R(27);
    CALL(0x801B1FC0u, F_MODULE_NOTIFY_PRE);
    R(30) = gm_u32(R(25) + 4);
    R(29) = 0;
    R(25) = STR_LINK;
    R(31) = 0;
    while (CMPU(R(4) = gm_u8(R(30) + 2), R_DOLPHIN_END) != 0) {
        GM_LOOP();
        R(3) = gm_u16(R(30));
        R(0) = gm_u8(R(30) + 3);
        R(5) = 0;
        R(28) = R(28) + R(3);
        R(3) = i2_rotl(R(0), 3) & ~7u;
        switch ((int32_t)R(4)) {
        case R_PPC_NONE: case R_DOLPHIN_NOP:
            break;
        case R_PPC_ADDR32:
            gm_set_u32(R(28), R(31));
            break;
        case R_PPC_ADDR24:
            R(0) = gm_u32(R(28));
            R(0) &= 0xFC000003u;
            gm_set_u32(R(28), R(0));
            break;
        case R_PPC_ADDR16: case R_PPC_ADDR16_LO: case R_PPC_ADDR16_HI: case R_PPC_ADDR16_HA:
            gm_set_u16(R(28), (uint16_t)R(31));
            break;
        case 7: case 8: case 9: case 11: case 12: case 13:
            R(0) = gm_u32(R(28));
            R(0) &= 0xFFFF0003u;
            gm_set_u32(R(28), R(0));
            break;
        case R_PPC_REL24:
            R(0) = gm_u8(R(27) + MH_UNRESOLVED_SECTION);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u32(R(27) + MH_UNRESOLVED);
                R(5) = R(0) - R(28);
            }
            R(0) = gm_u32(R(28));
            R(0) &= 0xFC000003u;
            R(0) = (R(5) & 0x3FFFFFCu) | (R(0) & ~0x3FFFFFCu);
            gm_set_u32(R(28), R(0));
            break;
        case R_DOLPHIN_SECTION: {
            R(0) = gm_u32(R(27) + MH_SECTION_INFO);
            int prev = CMPS(R(29), 0) != 0;
            R(24) = R(0) + R(3);
            R(0) = gm_u32(R(3) + R(0));
            R(28) = R(0) & ~SECTION_EXEC;
            if (prev) reloc_flush(GM_PASS, 23, 0x801B20FCu, 0x801B2108u);
            R(0) = gm_u32(R(24));
            R(29) = REC(R(0) &= SECTION_EXEC) != 0 ? R(24) : 0;
            break;
        }
        default:
            R(3) = R(25) + STR_UNDO_UNKNOWN;
            CRCLR6(); CALL(0x801B2130u, F_OS_REPORT);
            break;
        }
        R(30) += 8;
    }
    if (CMPS(R(29), 0) != 0) reloc_flush(GM_PASS, 25, 0x801B215Cu, 0x801B2168u);
    R(3) = R(26);
    R(4) = R(27);
    CALL(0x801B2174u, F_MODULE_NOTIFY_POST);
    R(3) = 1;
    R(11) = f + 48;
}

/* OSUnlink(module): out of the loaded list, every loaded module's relocations against it taken
   back, its addresses made offsets again (its bss section's emptied) */
GM_HLE_INT(OSUnlink, OS_MODULE_HEAD, 8) {
    I2_FN(0x801B2190); uint32_t lr = ctx->lr; (void)lr;
    R(31) = R(3);
    R(4) = gm_u32(R(3) + MH_NEXT);
    R(5) = gm_u32(R(3) + MH_PREV);
    if (CMPS(R(4), 0) == 0) { R(3) = LOWMEM; gm_set_u32(OS_MODULE_TAIL, R(5)); }
    else gm_set_u32(R(4) + MH_PREV, R(5));
    if (CMPS(R(5), 0) == 0) { R(3) = LOWMEM; gm_set_u32(OS_MODULE_HEAD, R(4)); }
    else gm_set_u32(R(5) + MH_NEXT, R(4));
    R(3) = LOWMEM;
    R(30) = gm_u32(OS_MODULE_HEAD);
    while (CMPS(R(30), 0) != 0) {
        GM_LOOP();
        R(3) = R(31);
        R(4) = R(30);
        CALL(0x801B21F8u, F_UNDO);
        R(30) = gm_u32(R(30) + MH_NEXT);
    }
    R(3) = R(31);
    CALL(0x801B220Cu, F_MODULE_NOTIFY_UNLINK);
    R(3) = LOWMEM;
    R(3) = gm_u32(OS_STRING_TABLE);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + MH_NAME);
        R(0) -= R(3);
        gm_set_u32(R(31) + MH_NAME, R(0));
    }
    static const int sect[3] = { MH_PROLOG_SECTION, MH_EPILOG_SECTION, MH_UNRESOLVED_SECTION };
    static const int addr[3] = { MH_PROLOG, MH_EPILOG, MH_UNRESOLVED };
    for (int i = 0; i < 3; i++) {
        R(0) = gm_u8(R(31) + sect[i]);
        if (CMPS(R(0), 0) == 0) continue;
        R(4) = gm_u32(R(31) + MH_SECTION_INFO);
        R(3) = i2_rotl(R(0), 3) & 0x7F8u;
        R(0) = gm_u32(R(31) + addr[i]);
        R(3) = gm_u32(R(4) + R(3));
        R(3) &= ~SECTION_EXEC;
        R(0) = R(0) - R(3);
        gm_set_u32(R(31) + addr[i], R(0));
    }
    R(4) = gm_u32(R(31) + MH_IMP);
    for (;;) {
        R(3) = gm_u32(R(31) + MH_IMP);
        R(0) = gm_u32(R(31) + MH_IMP_SIZE);
        R(0) = R(3) + R(0);
        if (CMPU(R(4), R(0)) >= 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(4) + 4);
        R(0) -= R(31);
        gm_set_u32(R(4) + 4, R(0));
        R(4) += 8;
    }
    R(6) = 1;
    R(5) = 8;
    R(3) = 0;
    while (CMPU(R(6), R(0) = gm_u32(R(31) + MH_NUM_SECTIONS)) < 0) {
        GM_LOOP();
        R(0) = gm_u8(R(31) + MH_BSS_SECTION);
        R(4) = gm_u32(R(31) + MH_SECTION_INFO);
        if (CMPU(R(6), R(0)) == 0) {
            gm_set_u8(R(31) + MH_BSS_SECTION, (uint8_t)R(3));
            gm_set_u32(R(4) + R(5), R(3));
        } else if (CMPS(R(0) = gm_u32(R(4) + R(5)), 0) != 0) {
            R(0) -= R(31);
            gm_set_u32(R(4) + R(5), R(0));
        }
        R(5) += 8;
        R(6) += 1;
    }
    R(5) = gm_u32(R(31) + MH_REL);
    R(3) = 1;
    R(4) = gm_u32(R(31) + MH_IMP);
    R(0) = gm_u32(R(31) + MH_SECTION_INFO);
    R(5) -= R(31);
    R(4) -= R(31);
    gm_set_u32(R(31) + MH_REL, R(5));
    R(0) -= R(31);
    gm_set_u32(R(31) + MH_IMP, R(4));
    gm_set_u32(R(31) + MH_SECTION_INFO, R(0));
}

/* __OSModuleInit(): no modules, no name table */
GM_HLE_VOID(__OSModuleInit, OS_MODULE_HEAD, 12) {
    R(3) = LOWMEM;
    R(0) = 0;
    gm_set_u32(OS_MODULE_TAIL, R(0));
    gm_set_u32(OS_MODULE_HEAD, R(0));
    gm_set_u32(OS_STRING_TABLE, R(0));
}

/* ================================================================== message queues
   OSMessageQueue: queueSend +0, queueReceive +8, msgArray +16, msgCount +20, firstIndex +24,
   usedCount +28 */
#define MQ_SEND                 0
#define MQ_RECEIVE              8
#define MQ_ARRAY                16
#define MQ_COUNT                20
#define MQ_FIRST                24
#define MQ_USED                 28
#define MQ_SIZE                 32
#define OS_MESSAGE_BLOCK        1u
#define F_OS_INIT_THREAD_QUEUE  0x801B4B20u
#define F_OS_GET_CUR_THREAD     0x801B4B30u
#define F_OS_SLEEP_THREAD       0x801B5C90u
#define F_OS_WAKEUP_THREAD      0x801B5D80u
#define F_OS_PROMOTE_THREAD     0x801B4E50u
#define F_OS_EFFECTIVE_PRIORITY 0x801B4C60u
#define F_OS_LOCK_MUTEX         0x801B2E60u

/* OSInitMessageQueue(mq, msgArray, msgCount) */
GM_HLE_VOID(OSInitMessageQueue, GM_ARG(0), MQ_SIZE) {
    I2_FN(0x801B2390); uint32_t lr = ctx->lr; (void)lr;
    R(31) = R(5);
    R(30) = R(4);
    R(29) = R(3);
    CALL(0x801B23B8u, F_OS_INIT_THREAD_QUEUE);
    R(3) = R(29) + MQ_RECEIVE;
    CALL(0x801B23C0u, F_OS_INIT_THREAD_QUEUE);
    R(0) = 0;
    gm_set_u32(R(29) + MQ_ARRAY, R(30));
    gm_set_u32(R(29) + MQ_COUNT, R(31));
    gm_set_u32(R(29) + MQ_FIRST, R(0));
    gm_set_u32(R(29) + MQ_USED, R(0));
}

/* OSSendMessage(mq, msg, flags): with the queue full, FALSE (no OS_MESSAGE_BLOCK) or sleep on
   its send queue; the message put after the last, a receiver woken */
GM_HLE_INT(OSSendMessage, GM_ARG(0) + MQ_USED, 4) {
    I2_FN(0x801B23F0); uint32_t lr = ctx->lr; (void)lr;
    R(31) = R(5);
    R(29) = R(4);
    R(28) = R(3);
    CALL(0x801B241Cu, F_OS_DISABLE_INTERRUPTS);
    R(30) = R(3);
    R(31) &= OS_MESSAGE_BLOCK;
    for (;;) {
        R(4) = gm_u32(R(28) + MQ_USED);
        R(6) = gm_u32(R(28) + MQ_COUNT);
        if (CMPS(R(6), R(4)) > 0) break;
        GM_LOOP();
        if (CMPS(R(31), 0) == 0) {
            R(3) = R(30);
            CALL(0x801B2438u, F_OS_RESTORE_INTERRUPTS);
            R(3) = 0;
            return;
        }
        R(3) = R(28);
        CALL(0x801B2448u, F_OS_SLEEP_THREAD);
    }
    R(0) = gm_u32(R(28) + MQ_FIRST);
    R(3) = R(28) + MQ_RECEIVE;
    R(5) = gm_u32(R(28) + MQ_ARRAY);
    R(4) = R(0) + R(4);
    R(0) = divw((int32_t)R(4), (int32_t)R(6));
    R(0) = (uint32_t)((int32_t)R(0) * (int32_t)R(6));
    R(0) = R(4) - R(0);
    R(0) = i2_rotl(R(0), 2) & ~3u;
    gm_set_u32(R(5) + R(0), R(29));
    R(4) = gm_u32(R(28) + MQ_USED);
    R(0) = R(4) + 1;
    gm_set_u32(R(28) + MQ_USED, R(0));
    CALL(0x801B248Cu, F_OS_WAKEUP_THREAD);
    R(3) = R(30);
    CALL(0x801B2494u, F_OS_RESTORE_INTERRUPTS);
    R(3) = 1;
}

/* OSReceiveMessage(mq, &msg, flags): with the queue empty, FALSE or sleep on its receive queue;
   the first message taken (into msg if given), a sender woken */
GM_HLE_INT(OSReceiveMessage, GM_ARG(0) + MQ_FIRST, 8, GM_ARG(1), 4) {
    I2_FN(0x801B24C0); uint32_t lr = ctx->lr; (void)lr;
    R(31) = R(3);
    R(30) = R(5);
    R(28) = R(4);
    CALL(0x801B24ECu, F_OS_DISABLE_INTERRUPTS);
    R(29) = R(3);
    R(30) &= OS_MESSAGE_BLOCK;
    while (CMPS(R(0) = gm_u32(R(31) + MQ_USED), 0) == 0) {
        GM_LOOP();
        if (CMPS(R(30), 0) == 0) {
            R(3) = R(29);
            CALL(0x801B2508u, F_OS_RESTORE_INTERRUPTS);
            R(3) = 0;
            return;
        }
        R(3) = R(31) + MQ_RECEIVE;
        CALL(0x801B2518u, F_OS_SLEEP_THREAD);
    }
    if (CMPS(R(28), 0) != 0) {
        R(0) = gm_u32(R(31) + MQ_FIRST);
        R(3) = gm_u32(R(31) + MQ_ARRAY);
        R(0) = i2_rotl(R(0), 2) & ~3u;
        R(0) = gm_u32(R(3) + R(0));
        gm_set_u32(R(28), R(0));
    }
    R(4) = gm_u32(R(31) + MQ_FIRST);
    R(3) = R(31);
    R(6) = gm_u32(R(31) + MQ_COUNT);
    R(7) = R(4) + 1;
    R(4) = gm_u32(R(31) + MQ_USED);
    R(5) = divw((int32_t)R(7), (int32_t)R(6));
    R(0) = R(4) - 1;
    gm_set_u32(R(31) + MQ_USED, R(0));
    R(0) = (uint32_t)((int32_t)R(5) * (int32_t)R(6));
    R(0) = R(7) - R(0);
    gm_set_u32(R(31) + MQ_FIRST, R(0));
    CALL(0x801B2570u, F_OS_WAKEUP_THREAD);
    R(3) = R(29);
    CALL(0x801B2578u, F_OS_RESTORE_INTERRUPTS);
    R(3) = 1;
}

/* ================================================================== memory
   (0x80003100: the physical MEM1 size; MI at 0xCC004000: the protected ranges, their types at
   +0x10, the interrupt mask at +0x1C) */
#define OS_PHYS_MEM1_SIZE       0x80003100u
#define OS_SIM_MEM1_SIZE        0x80003104u
#define OS_PHYS_MEM2_SIZE       0x8000311Cu
#define OS_MEM2_SIM_END         0x80003120u
#define MI_BASE                 0xCC004000u
#define MI_PROT_TYPE            0xCC004010u
#define MI_INT_MASK             0xCC004028u
#define MI_BAT_MODE_2           2
#define OS_PROTECT_CHAN_MAX     4
#define OS_PROTECT_CONTROL      3u
#define F_OS_MASK_INTERRUPTS    0x801B1510u
#define F_OS_UNMASK_INTERRUPTS  0x801B1590u
#define F_REAL_MODE             0x801B2BC0u
#define F_CONFIG_24MB           0x801B2740u
#define F_CONFIG_MEM2_64MB      0x801B27C0u
#define F_CONFIG_MEM2_52MB      0x801B28A0u
#define F_CONFIG_MEM2_56MB      0x801B2980u
#define F_CONFIG_MEM2_128MB_A   0x801B2A30u
#define F_CONFIG_MEM2_128MB_B   0x801B2B10u
#define BAT_CONFIG_MAGIC        0x000BA2CFu /* BATConfig's caller's argument; anything else hangs it */

/* fn_801B25A0 (OSGetPhysicalMem1Size, by use) */
GM_HLE_INT(fn_801B25A0, 0, 0) { R(3) = LOWMEM; R(3) = gm_u32(OS_PHYS_MEM1_SIZE); }

/* fn_801B2670 (OSProtectRange(chan, addr, nBytes, control), by use): channels 0-3 - the range
   flushed and set in MI, the channel's interrupt masked while it is changed and unmasked when it
   protects anything */
GM_HLE_VOID(fn_801B2670, 0, 0) {
    I2_FN(0x801B2670); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(11) = f + 32;
    int ok = CMPU(R(3), OS_PROTECT_CHAN_MAX) < 0;
    R(26) = R(3);
    if (ok) {
        R(3) = R(4) + R(5);
        R(28) = R(4) & 0xFFFFFC00u;
        R(0) = R(3) + 1023;
        R(27) = R(6) & OS_PROTECT_CONTROL;
        R(30) = R(0) & 0xFFFFFC00u;
        R(3) = R(28);
        R(4) = R(30) - R(28);
        CALL(0x801B26B0u, F_DC_FLUSH_RANGE);
        CALL(0x801B26B4u, F_OS_DISABLE_INTERRUPTS);
        R(0) = 0x80000000u;
        R(29) = R(3);
        { uint32_t s = R(26) & 63; R(31) = s > 31 ? 0 : R(0) >> s; }
        R(3) = R(31);
        CALL(0x801B26C8u, F_OS_MASK_INTERRUPTS);
        R(5) = 0xCC000000u;
        R(0) = i2_rotl(R(26), 2) & ~3u;
        R(4) = R(5) + R(0);
        R(3) = i2_rotl(R(30), 22) & 0xFFFFu;
        R(0) = i2_rotl(R(28), 22) & 0xFFFFu;
        gm_set_u16(R(4) + 0x4000, (uint16_t)R(0));
        R(6) = i2_rotl(R(26), 1) & ~1u;
        int all = CMPU(R(27), OS_PROTECT_CONTROL) == 0;
        gm_set_u16(R(4) + 0x4002, (uint16_t)R(3));
        R(0) = 3;
        { uint32_t s = R(6) & 63; R(3) = s > 31 ? 0 : R(0) << s; }
        R(4) = gm_u16(MI_PROT_TYPE);
        { uint32_t s = R(6) & 63; R(0) = s > 31 ? 0 : R(27) << s; }
        R(3) = R(4) & ~R(3);
        R(3) &= 0xFFFFu;
        R(0) = R(3) | R(0);
        gm_set_u16(MI_PROT_TYPE, (uint16_t)R(0));
        if (!all) {
            R(3) = R(31);
            CALL(0x801B2718u, F_OS_UNMASK_INTERRUPTS);
        }
        R(3) = R(29);
        CALL(0x801B2720u, F_OS_RESTORE_INTERRUPTS);
    }
    R(11) = f + 32;
}

/* the BAT set-ups, run in real mode through RealMode: each pair upper / lower written with the
   upper cleared first, then translation back on and back to the caller (rfi to LR) */
static inline void bat_set(GM_CTX, int spr_u, uint32_t u, uint32_t l) {
    ctx->spr[spr_u] = R(7);
    ctx->spr[spr_u + 1] = l;
    ctx->spr[spr_u] = u;
}
static inline void bat_off(GM_CTX, int spr_u) { ctx->spr[spr_u] = R(7); ctx->spr[spr_u + 1] = R(7); }
static void bat_return(GM_CTX, uint32_t pc) {
    R(3) = ctx->msr;
    R(3) |= MSR_IR_DR;
    ctx->spr[SPR_SRR1] = R(3);
    R(3) = ctx->lr;
    ctx->spr[SPR_SRR0] = R(3);
    ppc_rfi(ctx, base, pc);
}
/* fn_801B2740 (Config24MB, by use): BAT0 = MEM1's first 16 MB, BAT2 = its next 8 MB (data and
   instruction) */
GM_HLE_VOID(fn_801B2740, 0, 0) {
    R(7) = 0;
    R(4) = 0x00000002u;
    R(3) = 0x800001FFu;
    R(6) = 0x01000002u;
    R(5) = 0x810000FFu;
    bat_set(GM_PASS, 536, R(3), R(4));
    bat_set(GM_PASS, 528, R(3), R(4));
    bat_set(GM_PASS, 540, R(5), R(6));
    bat_set(GM_PASS, 532, R(5), R(6));
    bat_return(GM_PASS, 0x801B27BCu);
}
/* the MEM2 set-ups (BAT4-7: 4 / 5 the first 256 MB of MEM2 cached / uncached, 6 / 7 what is
   left of it, or nothing) */
static void bat_mem2(GM_CTX, uint32_t u4, uint32_t u5) {
    R(7) = 0;
    R(4) = 0x10000002u;
    R(3) = u4;
    R(6) = 0x1000002Au;
    R(5) = u5;
    bat_set(GM_PASS, 568, R(3), R(4));
    bat_off(GM_PASS, 560);
    bat_set(GM_PASS, 570, R(5), R(6));
    bat_off(GM_PASS, 562);
}
static void bat_mem2_hi(GM_CTX, uint32_t l6, uint32_t u6, uint32_t l7, uint32_t u7) {
    R(4) = l6; R(3) = u6; R(6) = l7; R(5) = u7;
    bat_set(GM_PASS, 572, R(3), R(4));
    bat_off(GM_PASS, 564);
    bat_set(GM_PASS, 574, R(5), R(6));
    bat_off(GM_PASS, 566);
}
static void bat_mem2_none(GM_CTX) {
    bat_off(GM_PASS, 564);
    bat_off(GM_PASS, 566);
    bat_off(GM_PASS, 572);
    bat_off(GM_PASS, 574);
}
GM_HLE_VOID(fn_801B27C0, 0, 0) {
    bat_mem2(GM_PASS, 0x900003FFu, 0xD00007FFu);
    bat_mem2_hi(GM_PASS, 0x12000002u, 0x920001FFu, 0x13000002u, 0x9300007Fu);
    bat_return(GM_PASS, 0x801B2890u);
}
GM_HLE_VOID(fn_801B28A0, 0, 0) {
    bat_mem2(GM_PASS, 0x900003FFu, 0xD00007FFu);
    bat_mem2_hi(GM_PASS, 0x12000002u, 0x920001FFu, 0x13000002u, 0x930000FFu);
    bat_return(GM_PASS, 0x801B2970u);
}
GM_HLE_VOID(fn_801B2980, 0, 0) {
    bat_mem2(GM_PASS, 0x900007FFu, 0xD00007FFu);
    bat_mem2_none(GM_PASS);
    bat_return(GM_PASS, 0x801B2A24u);
}
GM_HLE_VOID(fn_801B2A30, 0, 0) {
    bat_mem2(GM_PASS, 0x900007FFu, 0xD0000FFFu);
    bat_mem2_hi(GM_PASS, 0x14000002u, 0x940003FFu, 0x16000002u, 0x960001FFu);
    bat_return(GM_PASS, 0x801B2B00u);
}
GM_HLE_VOID(fn_801B2B10, 0, 0) {
    bat_mem2(GM_PASS, 0x90000FFFu, 0xD0000FFFu);
    bat_mem2_none(GM_PASS);
    bat_return(GM_PASS, 0x801B2BB4u);
}
/* fn_801B2BC0 (RealMode(fn), by use): to fn with translation off (rfi) */
GM_HLE_VOID(fn_801B2BC0, 0, 0) {
    R(3) &= 0x3FFFFFFFu;
    ctx->spr[SPR_SRR0] = R(3);
    R(3) = ctx->msr;
    R(3) &= ~MSR_IR_DR;
    ctx->spr[SPR_SRR1] = R(3);
    ppc_rfi(ctx, base, 0x801B2BD4u);
}

/* BATConfig(magic): MEM1 over 24 MB cut back to 24 MB when the simulated size is 24 MB (its top
   invalidated, MI told), the 24 MB BATs when it is no larger; the MEM2 BATs for its size and
   simulated end; then a wait for the magic that never ends without it */
GM_HLE_VOID(BATConfig, 0, 0) {
    I2_FN(0x801B2BE0); uint32_t lr = ctx->lr; (void)lr;
    R(4) = LOWMEM;
    R(30) = R(3);
    R(31) = gm_u32(OS_SIM_MEM1_SIZE);
    R(0) = gm_u32(OS_PHYS_MEM1_SIZE);
    if (CMPU(R(31), R(0)) < 0) {
        R(0) = R(31) + 0xFE800000u;
        if (CMPU(R(0), 0) == 0) {
            R(3) = 0x81800000u;
            R(4) = 0x01800000u;
            CALL(0x801B2C24u, F_DC_INVALIDATE_RANGE);
            R(3) = 0xCC000000u;
            R(0) = MI_BAT_MODE_2;
            gm_set_u16(MI_INT_MASK, (uint16_t)R(0));
        }
    }
    R(0) = 0x01800000u;
    if (CMPU(R(31), R(0)) <= 0) {
        R(3) = F_CONFIG_24MB;
        CALL(0x801B2C48u, F_REAL_MODE);
    }
    R(3) = LOWMEM;
    R(0) = 0x04000000u;
    R(4) = gm_u32(OS_PHYS_MEM2_SIZE);
    R(3) = gm_u32(OS_MEM2_SIM_END);
    if (CMPU(R(4), R(0)) <= 0) {
        R(0) = 0x93400000u;
        if (CMPU(R(3), R(0)) <= 0) {
            R(3) = F_CONFIG_MEM2_64MB;
            CALL(0x801B2C78u, F_REAL_MODE);
        } else if (R(0) = 0x93800000u, CMPU(R(3), R(0)) <= 0) {
            R(3) = F_CONFIG_MEM2_52MB;
            CALL(0x801B2C94u, F_REAL_MODE);
        } else {
            R(3) = F_CONFIG_MEM2_56MB;
            CALL(0x801B2CA4u, F_REAL_MODE);
        }
    } else {
        R(0) = 0x08000000u;
        if (CMPU(R(4), R(0)) <= 0) {
            R(0) = 0x97000000u;
            if (CMPU(R(3), R(0)) <= 0) {
                R(3) = F_CONFIG_MEM2_128MB_A;
                CALL(0x801B2CCCu, F_REAL_MODE);
            } else {
                R(3) = F_CONFIG_MEM2_128MB_B;
                CALL(0x801B2CDCu, F_REAL_MODE);
            }
        }
    }
    R(0) = R(30) + 0xFFF50000u;
    while (CMPU(R(0), BAT_CONFIG_MAGIC & 0xFFFFu) != 0) GM_LOOP();
}

/* ================================================================== mutexes and conditions
   OSMutex: queue +0, thread +8, count +12, link next +16 / prev +20; OSThread: priority +720,
   base +724, mutex +752, mutexQueue head +756 / tail +760 */
#define MX_THREAD               8
#define MX_COUNT                12
#define MX_NEXT                 16
#define MX_PREV                 20
#define MX_SIZE                 24
#define TH_PRIORITY             720
#define TH_BASE                 724
#define TH_MUTEX                752
#define TH_MUTEX_HEAD           756
#define TH_MUTEX_TAIL           760

/* OSInitMutex(mutex) */
GM_HLE_VOID(OSInitMutex, GM_ARG(0), MX_SIZE) {
    I2_FN(0x801B2E20); uint32_t lr = ctx->lr; (void)lr;
    R(31) = R(3);
    CALL(0x801B2E38u, F_OS_INIT_THREAD_QUEUE);
    R(0) = 0;
    gm_set_u32(R(31) + MX_THREAD, R(0));
    gm_set_u32(R(31) + MX_COUNT, R(0));
}

/* the mutex (r(rm)) at the end of the thread's (r(rt)) held list */
static void mutex_push(GM_CTX, int rm, int rt, int rtail) {
    R(rtail) = gm_u32(R(rt) + TH_MUTEX_TAIL);
    if (CMPS(R(rtail), 0) == 0) gm_set_u32(R(rt) + TH_MUTEX_HEAD, R(rm));
    else gm_set_u32(R(rtail) + MX_NEXT, R(rm));
}
/* the mutex (r(rm)) out of the thread's (r3) held list, the thread's priority back to what its
   other mutexes leave it */
static void mutex_pop(GM_CTX, int rm, int rt, uint32_t ra) {
    R(4) = gm_u32(R(rm) + MX_NEXT);
    R(5) = gm_u32(R(rm) + MX_PREV);
    if (CMPS(R(4), 0) == 0) gm_set_u32(R(3) + TH_MUTEX_TAIL, R(5));
    else gm_set_u32(R(4) + MX_PREV, R(5));
    if (CMPS(R(5), 0) == 0) gm_set_u32(R(3) + TH_MUTEX_HEAD, R(4));
    else gm_set_u32(R(5) + MX_NEXT, R(4));
    R(0) = 0;
    gm_set_u32(R(rm) + MX_THREAD, R(0));
    R(4) = gm_u32(R(3) + TH_PRIORITY);
    R(0) = gm_u32(R(3) + TH_BASE);
    if (CMPS(R(4), R(0)) < 0) {
        R(3) = R(rt);
        CALL(ra, F_OS_EFFECTIVE_PRIORITY);
        gm_set_u32(R(rt) + TH_PRIORITY, R(3));
    }
}

/* OSLockMutex(mutex): taken when free (or again by its owner); else the owner promoted to the
   waiter's priority and the waiter asleep on it until it is free */
GM_HLE_VOID(OSLockMutex, GM_ARG(0), MX_SIZE) {
    I2_FN(0x801B2E60); uint32_t lr = ctx->lr; (void)lr;
    R(28) = R(3);
    CALL(0x801B2E84u, F_OS_DISABLE_INTERRUPTS);
    R(29) = R(3);
    CALL(0x801B2E8Cu, F_OS_GET_CUR_THREAD);
    R(30) = R(3);
    R(31) = 0;
    for (;;) {
        R(0) = gm_u32(R(28) + MX_THREAD);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(28) + MX_COUNT);
            gm_set_u32(R(28) + MX_THREAD, R(30));
            R(0) = R(3) + 1;
            gm_set_u32(R(28) + MX_COUNT, R(0));
            mutex_push(GM_PASS, 28, 30, 3);
            R(0) = 0;
            gm_set_u32(R(28) + MX_PREV, R(3));
            gm_set_u32(R(28) + MX_NEXT, R(0));
            gm_set_u32(R(30) + TH_MUTEX_TAIL, R(28));
            break;
        }
        if (CMPU(R(0), R(30)) == 0) {
            R(3) = gm_u32(R(28) + MX_COUNT);
            R(0) = R(3) + 1;
            gm_set_u32(R(28) + MX_COUNT, R(0));
            break;
        }
        gm_set_u32(R(30) + TH_MUTEX, R(28));
        R(3) = gm_u32(R(28) + MX_THREAD);
        R(4) = gm_u32(R(30) + TH_PRIORITY);
        CALL(0x801B2F04u, F_OS_PROMOTE_THREAD);
        R(3) = R(28);
        CALL(0x801B2F0Cu, F_OS_SLEEP_THREAD);
        gm_set_u32(R(30) + TH_MUTEX, R(31));
        GM_LOOP();
    }
    R(3) = R(29);
    CALL(0x801B2F1Cu, F_OS_RESTORE_INTERRUPTS);
}

/* OSUnlockMutex(mutex): by its owner only; at count 0 released and its waiters woken */
GM_HLE_VOID(OSUnlockMutex, GM_ARG(0), MX_SIZE) {
    I2_FN(0x801B2F40); uint32_t lr = ctx->lr; (void)lr;
    R(29) = R(3);
    CALL(0x801B2F60u, F_OS_DISABLE_INTERRUPTS);
    R(31) = R(3);
    CALL(0x801B2F68u, F_OS_GET_CUR_THREAD);
    R(0) = gm_u32(R(29) + MX_THREAD);
    R(30) = R(3);
    if (CMPU(R(0), R(3)) == 0) {
        R(0) = gm_u32(R(29) + MX_COUNT);
        R(0) = REC(ADDC(R(0), 0xFFFFFFFFu));
        gm_set_u32(R(29) + MX_COUNT, R(0));
        if (R(0) == 0) {
            mutex_pop(GM_PASS, 29, 30, 0x801B2FD8u);
            R(3) = R(29);
            CALL(0x801B2FE4u, F_OS_WAKEUP_THREAD);
        }
    }
    R(3) = R(31);
    CALL(0x801B2FECu, F_OS_RESTORE_INTERRUPTS);
}

/* __OSUnlockAllMutex(thread): every mutex it holds released, their waiters woken */
GM_HLE_VOID(__OSUnlockAllMutex, GM_ARG(0) + TH_MUTEX_HEAD, 8) {
    I2_FN(0x801B3010); uint32_t lr = ctx->lr; (void)lr;
    R(31) = 0;
    R(30) = R(3);
    while (CMPS(R(3) = gm_u32(R(30) + TH_MUTEX_HEAD), 0) != 0) {
        GM_LOOP();
        R(4) = gm_u32(R(3) + MX_NEXT);
        if (CMPS(R(4), 0) == 0) gm_set_u32(R(30) + TH_MUTEX_TAIL, R(31));
        else gm_set_u32(R(4) + MX_PREV, R(31));
        gm_set_u32(R(30) + TH_MUTEX_HEAD, R(4));
        gm_set_u32(R(3) + MX_COUNT, R(31));
        gm_set_u32(R(3) + MX_THREAD, R(31));
        CALL(0x801B3058u, F_OS_WAKEUP_THREAD);
    }
}

/* OSTryLockMutex(mutex): OSLockMutex without the wait; TRUE when taken */
GM_HLE_INT(OSTryLockMutex, GM_ARG(0), MX_SIZE) {
    I2_FN(0x801B3080); uint32_t lr = ctx->lr; (void)lr;
    R(29) = R(3);
    CALL(0x801B30A0u, F_OS_DISABLE_INTERRUPTS);
    R(31) = R(3);
    CALL(0x801B30A8u, F_OS_GET_CUR_THREAD);
    R(0) = gm_u32(R(29) + MX_THREAD);
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(29) + MX_COUNT);
        gm_set_u32(R(29) + MX_THREAD, R(3));
        R(0) = R(4) + 1;
        gm_set_u32(R(29) + MX_COUNT, R(0));
        mutex_push(GM_PASS, 29, 3, 4);
        R(0) = 0;
        gm_set_u32(R(29) + MX_PREV, R(4));
        R(30) = 1;
        gm_set_u32(R(29) + MX_NEXT, R(0));
        gm_set_u32(R(3) + TH_MUTEX_TAIL, R(29));
    } else if (CMPU(R(0), R(3)) == 0) {
        R(3) = gm_u32(R(29) + MX_COUNT);
        R(30) = 1;
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + MX_COUNT, R(0));
    } else
        R(30) = 0;
    R(3) = R(31);
    CALL(0x801B311Cu, F_OS_RESTORE_INTERRUPTS);
    R(3) = R(30);
}

/* fn_801B3140 (OSInitCond, by use: b OSInitThreadQueue) / fn_801B3230 (OSSignalCond: b
   OSWakeupThread) */
GM_HLE_VOID(fn_801B3140, 0, 0) { GM_TAIL(F_OS_INIT_THREAD_QUEUE, 0); }
GM_HLE_VOID(fn_801B3230, 0, 0) { GM_TAIL(F_OS_WAKEUP_THREAD, 0); }

/* OSWaitCond(cond, mutex): by the mutex's owner - the mutex released (its count kept), asleep
   on cond, then the mutex taken back with the count */
GM_HLE_VOID(OSWaitCond, GM_ARG(1), MX_SIZE) {
    I2_FN(0x801B3150); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(11) = f + 32;
    R(27) = R(3);
    R(28) = R(4);
    CALL(0x801B3170u, F_OS_DISABLE_INTERRUPTS);
    R(31) = R(3);
    CALL(0x801B3178u, F_OS_GET_CUR_THREAD);
    R(0) = gm_u32(R(28) + MX_THREAD);
    R(30) = R(3);
    if (CMPU(R(0), R(3)) == 0) {
        R(29) = gm_u32(R(28) + MX_COUNT);
        R(0) = 0;
        gm_set_u32(R(28) + MX_COUNT, R(0));
        mutex_pop(GM_PASS, 28, 30, 0x801B31E4u);
        CALL(0x801B31ECu, F_OS_DISABLE_SCHEDULER);
        R(3) = R(28);
        CALL(0x801B31F4u, F_OS_WAKEUP_THREAD);
        CALL(0x801B31F8u, F_OS_ENABLE_SCHEDULER);
        R(3) = R(27);
        CALL(0x801B3200u, F_OS_SLEEP_THREAD);
        R(3) = R(28);
        CALL(0x801B3208u, F_OS_LOCK_MUTEX);
        gm_set_u32(R(28) + MX_COUNT, R(29));
    }
    R(3) = R(31);
    CALL(0x801B3214u, F_OS_RESTORE_INTERRUPTS);
    R(11) = f + 32;
}

/* ================================================================== shutdown functions
   OSShutdownFunctionInfo: func +0, priority +4, next +8, prev +12; the queue at r13 - 20360
   (head, tail), in priority order */
#define SDA_SHUTDOWN_QUEUE      (-20360)
#define SF_PRIORITY             4
#define SF_NEXT                 8
#define SF_PREV                 12
GM_HLE_VOID(OSRegisterShutdownFunction, GM_ARG(0), 16, SDA(SDA_SHUTDOWN_QUEUE), 8) {
    R(5) = gm_u32(SDA(SDA_SHUTDOWN_QUEUE));
    for (;;) {
        if (CMPS(R(5), 0) == 0) break;
        R(4) = gm_u32(R(5) + SF_PRIORITY);
        R(0) = gm_u32(R(3) + SF_PRIORITY);
        if (CMPU(R(4), R(0)) > 0) break;
        GM_LOOP();
        R(5) = gm_u32(R(5) + SF_NEXT);
    }
    if (CMPS(R(5), 0) == 0) {                                 /* at the end */
        R(4) = SDA(SDA_SHUTDOWN_QUEUE);
        R(4) = gm_u32(R(4) + 4);
        if (CMPS(R(4), 0) == 0) gm_set_u32(SDA(SDA_SHUTDOWN_QUEUE), R(3));
        else gm_set_u32(R(4) + SF_NEXT, R(3));
        R(0) = 0;
        gm_set_u32(R(3) + SF_PREV, R(4));
        R(4) = SDA(SDA_SHUTDOWN_QUEUE);
        gm_set_u32(R(3) + SF_NEXT, R(0));
        gm_set_u32(R(4) + 4, R(3));
        return;
    }
    gm_set_u32(R(3) + SF_NEXT, R(5));                         /* before the first with a larger one */
    R(4) = gm_u32(R(5) + SF_PREV);
    gm_set_u32(R(5) + SF_PREV, R(3));
    int first = CMPS(R(4), 0) == 0;
    gm_set_u32(R(3) + SF_PREV, R(4));
    if (first) { gm_set_u32(SDA(SDA_SHUTDOWN_QUEUE), R(3)); return; }
    gm_set_u32(R(4) + SF_NEXT, R(3));
}

/* ================================================================== SRAM and the ROM (EXI 0, device 1)
   The SRAM control block (by use) at 0x8038E8E0: the 64-byte image (OSSram +0, OSSramEx +20),
   the next offset to write back +64, the interrupt state +68, locked +72, the write's result +76.
   A command word goes first (0x20000100: read SRAM, 0xA0000100 | offset << 6: write SRAM,
   offset << 6: read the ROM), at 32 MHz (3) */
#define SRAM_SCB                0x8038E8E0u
#define SCB_CHECKSUM            0
#define SCB_CHECKSUM_INV        2
#define SCB_CHECKSUM_START      12
#define SCB_FLAGS               19
#define SCB_SRAM_EX             20
#define SCB_GBS                 60          /* OSSramEx + 40 (by use) */
#define SCB_WIRELESS_ID         48          /* OSSramEx + 28: u16[2] */
#define SCB_OFFSET              64
#define SCB_ENABLED             68
#define SCB_LOCKED              72
#define SCB_SYNC                76
#define SRAM_SIZE               64
#define SRAM_EX_OFFSET          20
#define SRAM_READ_CMD           0x20000100u
#define SRAM_WRITE_CMD          0xA0000100u
#define EXI_CHAN0               0
#define EXI_DEV1                1
#define EXI_FREQ_32MHZ          3
#define EXI_READ                0
#define EXI_WRITE               1
#define F_EXI_IMM               0x801B8B20u
#define F_EXI_IMM_EX            0x801B8DA0u
#define F_EXI_DMA               0x801B8E50u
#define F_EXI_SYNC              0x801B8F50u
#define F_EXI_SELECT            0x801B95C0u
#define F_EXI_DESELECT          0x801B96F0u
#define F_EXI_LOCK              0x801B9D70u
#define F_EXI_UNLOCK            0x801B9E70u
#define F_WRITE_SRAM_CALLBACK   0x801B3CE0u
#define F_UNLOCK_SRAM           0x801B4020u

/* !v (cntlzw; srwi 5): r0 = cntlzw(v) */
static inline uint32_t lnot_(ppc_context *ctx, uint32_t v) { R(0) = cntlzw(v); return i2_rotl(R(0), 27) & 0x7FFFFFFu; }
#define LNOT(v) lnot_(ctx, (v))
/* the same with r0 = !v too (rlwinm r0, r0, 27, 5, 31; or rA, rA, r0) */
static inline uint32_t lnot0_(ppc_context *ctx, uint32_t v) { R(0) = cntlzw(v); R(0) = i2_rotl(R(0), 27) & 0x7FFFFFFu; return R(0); }
#define LNOT0(v) lnot0_(ctx, (v))

/* WriteSram(scb + offset, offset, 64 - offset), inline in fn_801B3CE0 and UnlockSram (their
   return addresses d apart): the SRAM written back from the offset; the result in +76, the
   offset back at 64 when it worked */
static void sram_write(GM_CTX, gptr f, uint32_t d) {
    R(6) = SRAM_SCB;
    R(5) = F_WRITE_SRAM_CALLBACK;
    R(3) = EXI_CHAN0;
    R(4) = EXI_DEV1;
    R(31) = gm_u32(R(6) + SCB_OFFSET);
    R(29) = SUBFC(R(31), SRAM_SIZE);
    R(30) = R(6) + R(31);
    CALL(0x801B3D20u + d, F_EXI_LOCK);
    if (CMPS(R(3), 0) == 0) R(0) = 0;
    else {
        R(3) = EXI_CHAN0; R(4) = EXI_DEV1; R(5) = EXI_FREQ_32MHZ;
        CALL(0x801B3D40u + d, F_EXI_SELECT);
        if (CMPS(R(3), 0) == 0) {
            R(3) = EXI_CHAN0;
            CALL(0x801B3D50u + d, F_EXI_UNLOCK);
            R(0) = 0;
        } else {
            R(3) = i2_rotl(R(31), 6) & 0xFFFFFFC0u;
            R(4) = f + 8;
            R(0) = R(3) + 256;
            R(5) = 4;
            R(0) |= 0xA0000000u;
            gm_set_u32(f + 8, R(0));
            R(3) = EXI_CHAN0; R(6) = EXI_WRITE; R(7) = 0;
            CALL(0x801B3D80u + d, F_EXI_IMM);
            R(31) = LNOT(R(3));
            R(3) = EXI_CHAN0;
            CALL(0x801B3D90u + d, F_EXI_SYNC);
            R(0) = cntlzw(R(3));
            R(4) = R(30);
            R(0) = i2_rotl(R(0), 27) & 0x7FFFFFFu;
            R(5) = R(29);
            R(29) = R(31) | R(0);
            R(3) = EXI_CHAN0; R(6) = EXI_WRITE;
            CALL(0x801B3DB0u + d, F_EXI_IMM_EX);
            R(29) |= LNOT0(R(3)); R(3) = EXI_CHAN0;
            CALL(0x801B3DC4u + d, F_EXI_DESELECT);
            R(29) |= LNOT0(R(3)); R(3) = EXI_CHAN0;
            CALL(0x801B3DD8u + d, F_EXI_UNLOCK);
            R(0) = LNOT(R(29));
        }
    }
    R(3) = SRAM_SCB;
    int failed = CMPS(R(0), 0) == 0;
    gm_set_u32(R(3) + SCB_SYNC, R(0));
    if (!failed) {
        R(0) = SRAM_SIZE;
        gm_set_u32(R(3) + SCB_OFFSET, R(0));
    }
}

/* fn_801B3CE0 (WriteSramCallback, by use): the write retried when EXI 0 is free again */
GM_HLE_VOID(fn_801B3CE0, SRAM_SCB + SCB_OFFSET, 16) {
    I2_FN(0x801B3CE0); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    sram_write(GM_PASS, f, 0);
}

/* the inline __OSLockSramEx: interrupts off; NULL (interrupts back) when it is locked, else
   locked and the interrupt state kept; r(rd) = the OSSramEx */
static void sram_lock(GM_CTX, uint32_t ra_dis, uint32_t ra_res, int rd, int rs) {
    CALL(ra_dis, F_OS_DISABLE_INTERRUPTS);
    R(rs) = SRAM_SCB;
    R(0) = gm_u32(R(rs) + SCB_LOCKED);
    if (CMPS(R(0), 0) != 0) {
        CALL(ra_res, F_OS_RESTORE_INTERRUPTS);
        R(rd) = 0;
        return;
    }
    R(0) = 1;
    gm_set_u32(R(rs) + SCB_ENABLED, R(3));
    R(rd) = R(rs) + SCB_SRAM_EX;
    gm_set_u32(R(rs) + SCB_LOCKED, R(0));
}

/* __OSInitSram(): the SRAM read into the block (32 MHz, DMA), then the GBS word checked (and
   cleared when it is not valid), written back when that changed it */
GM_HLE_VOID(__OSInitSram, SRAM_SCB, 80) {
    I2_FN(0x801B3E20); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(4) = SRAM_SIZE;
    R(0) = 0;
    R(30) = SRAM_SCB;
    gm_set_u32(R(30) + SCB_ENABLED, R(0));
    R(3) = R(30);
    gm_set_u32(R(30) + SCB_LOCKED, R(0));
    CALL(0x801B3E54u, F_DC_INVALIDATE_RANGE);
    R(3) = EXI_CHAN0; R(4) = EXI_DEV1; R(5) = 0;
    CALL(0x801B3E64u, F_EXI_LOCK);
    if (CMPS(R(3), 0) == 0) R(3) = 0;
    else {
        R(3) = EXI_CHAN0; R(4) = EXI_DEV1; R(5) = EXI_FREQ_32MHZ;
        CALL(0x801B3E84u, F_EXI_SELECT);
        if (CMPS(R(3), 0) == 0) {
            R(3) = EXI_CHAN0;
            CALL(0x801B3E94u, F_EXI_UNLOCK);
            R(3) = 0;
        } else {
            R(3) = 0x20000000u;
            R(4) = f + 8;
            R(0) = R(3) + 256;
            gm_set_u32(f + 8, R(0));
            R(3) = EXI_CHAN0; R(5) = 4; R(6) = EXI_WRITE; R(7) = 0;
            CALL(0x801B3EC0u, F_EXI_IMM);
            R(31) = LNOT(R(3));
            R(3) = EXI_CHAN0;
            CALL(0x801B3ED0u, F_EXI_SYNC);
            R(0) = cntlzw(R(3));
            R(4) = R(30);
            R(0) = i2_rotl(R(0), 27) & 0x7FFFFFFu;
            R(3) = EXI_CHAN0;
            R(30) = R(31) | R(0);
            R(5) = SRAM_SIZE; R(6) = EXI_READ; R(7) = 0;
            CALL(0x801B3EF4u, F_EXI_DMA);
            R(30) |= LNOT0(R(3)); R(3) = EXI_CHAN0;
            CALL(0x801B3F08u, F_EXI_SYNC);
            R(30) |= LNOT0(R(3)); R(3) = EXI_CHAN0;
            CALL(0x801B3F1Cu, F_EXI_DESELECT);
            R(30) |= LNOT0(R(3)); R(3) = EXI_CHAN0;
            CALL(0x801B3F30u, F_EXI_UNLOCK);
            R(3) = LNOT(R(30));
        }
    }
    R(31) = SRAM_SCB;
    R(0) = SRAM_SIZE;
    gm_set_u32(R(31) + SCB_SYNC, R(3));
    gm_set_u32(R(31) + SCB_OFFSET, R(0));
    sram_lock(GM_PASS, 0x801B3F50u, 0x801B3F60u, 3, 31);
    R(30) = gm_u16(R(3) + 40);
    R(3) = 0;
    R(4) = SRAM_EX_OFFSET;
    CALL(0x801B3F88u, F_UNLOCK_SRAM);
    if (CMPU(R(0) = R(30) & 0x7C00u, 0x5000u) == 0 || CMPU(R(0) = R(30) & 0xC0u, 0xC0u) == 0) R(30) = 0;
    sram_lock(GM_PASS, 0x801B3FA8u, 0x801B3FC0u, 5, 4);
    R(0) = gm_u16(R(5) + 40);
    R(3) = R(30) & 0xFFFFu;
    if (CMPU(R(3), R(0)) == 0) {
        R(3) = 0;
        R(4) = SRAM_EX_OFFSET;
        CALL(0x801B3FF4u, F_UNLOCK_SRAM);
    } else {
        gm_set_u16(R(5) + 40, (uint16_t)R(30));
        R(3) = 1;
        R(4) = SRAM_EX_OFFSET;
        CALL(0x801B4008u, F_UNLOCK_SRAM);
    }
}

/* UnlockSram(commit, offset): committing - at offset 0 the flags' video mode kept to 0-2 and the
   checksums (sum and sum of complements of the u16s from +12 to +20) redone; the write-back
   offset lowered to offset, the GBS word checked when it is in the range, and the SRAM written;
   then unlocked (interrupts back) and the last write's result returned */
GM_HLE_INT(UnlockSram, SRAM_SCB, 80) {
    I2_FN(0x801B4020); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(4), 0) == 0) {
            R(8) = SRAM_SCB;
            R(3) = gm_u8(R(8) + SCB_FLAGS);
            R(0) = R(3) & 3u;
            if (CMPU(R(0), 2) > 0) {
                R(0) = R(3) & 0xFCu;
                gm_set_u8(R(8) + SCB_FLAGS, (uint8_t)R(0));
            }
            R(3) = SRAM_SCB;
            R(0) = 0;
            R(7) = R(8) + SCB_CHECKSUM_START;
            R(5) = R(3) + SCB_SRAM_EX;
            gm_set_u16(R(8) + SCB_CHECKSUM_INV, (uint16_t)R(0));
            R(3) = R(5) + 1;
            R(3) = R(3) - R(7);
            int lt = CMPU(R(7), R(5)) < 0;
            gm_set_u16(R(8) + SCB_CHECKSUM, (uint16_t)R(0));
            R(3) = i2_rotl(R(3), 31) & 0x7FFFFFFFu;               /* the u16s */
            if (lt) {
                R(0) = REC(i2_rotl(R(3), 30) & 0x3FFFFFFFu);
                ctx->ctr = R(0);
                int rest = 1;
                if (R(0) != 0) {
                    for (;;) {                                         /* 4 a pass */
                        for (uint32_t k = 0; k < 8; k += 2) {
                            if (k == 0) { R(6) = gm_u16(R(8) + SCB_CHECKSUM); R(0) = gm_u16(R(7)); R(5) = gm_u16(R(8) + SCB_CHECKSUM_INV); }
                            else R(0) = gm_u16(R(7) + k);
                            R(0) = R(6) + R(0);
                            gm_set_u16(R(8) + SCB_CHECKSUM, (uint16_t)R(0));
                            if (k < 6) R(6) = R(0) & 0xFFFFu;
                            R(0) = gm_u16(R(7) + k);
                            if (k == 6) R(7) += 8;
                            R(0) = ~R(0);
                            R(0) = R(5) + R(0);
                            gm_set_u16(R(8) + SCB_CHECKSUM_INV, (uint16_t)R(0));
                            if (k < 6) R(5) = R(0) & 0xFFFFu;
                        }
                        if (--ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                    rest = REC(R(3) &= 3u) != 0;
                }
                if (rest) {
                    ctx->ctr = R(3);
                    for (;;) {
                        R(6) = gm_u16(R(8) + SCB_CHECKSUM);
                        R(0) = gm_u16(R(7));
                        R(5) = gm_u16(R(8) + SCB_CHECKSUM_INV);
                        R(0) = R(6) + R(0);
                        gm_set_u16(R(8) + SCB_CHECKSUM, (uint16_t)R(0));
                        R(0) = gm_u16(R(7));
                        R(7) += 2;
                        R(0) = ~R(0);
                        R(0) = R(5) + R(0);
                        gm_set_u16(R(8) + SCB_CHECKSUM_INV, (uint16_t)R(0));
                        if (--ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(3) = SRAM_SCB;
        R(0) = gm_u32(R(3) + SCB_OFFSET);
        if (CMPU(R(4), R(0)) < 0) gm_set_u32(R(3) + SCB_OFFSET, R(4));
        R(4) = SRAM_SCB;
        R(0) = gm_u32(R(4) + SCB_OFFSET);
        if (CMPU(R(0), SRAM_EX_OFFSET) <= 0) {
            R(3) = gm_u16(R(4) + SCB_GBS);
            if (CMPU(R(0) = R(3) & 0x7C00u, 0x5000u) == 0 || CMPU(R(0) = R(3) & 0xC0u, 0xC0u) == 0) {
                R(0) = 0;
                gm_set_u16(R(4) + SCB_GBS, (uint16_t)R(0));
            }
        }
        sram_write(GM_PASS, f, 0x801B41ECu - 0x801B3D20u);
    }
    R(31) = SRAM_SCB;
    R(0) = 0;
    gm_set_u32(R(31) + SCB_LOCKED, R(0));
    R(3) = gm_u32(R(31) + SCB_ENABLED);
    CALL(0x801B42E0u, F_OS_RESTORE_INTERRUPTS);
    R(3) = gm_u32(R(31) + SCB_SYNC);
}

/* fn_801B4310 (__OSReadROM(buffer, length, offset), by use): out of the ROM by DMA; TRUE when it
   worked */
GM_HLE_INT(fn_801B4310, GM_ARG(0), GM_ARG(1)) {
    I2_FN(0x801B4310); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(31) = R(5);
    R(30) = R(4);
    R(29) = R(3);
    CALL(0x801B4338u, F_DC_INVALIDATE_RANGE);
    R(3) = EXI_CHAN0; R(4) = EXI_DEV1; R(5) = 0;
    CALL(0x801B4348u, F_EXI_LOCK);
    if (CMPS(R(3), 0) == 0) { R(3) = 0; return; }
    R(3) = EXI_CHAN0; R(4) = EXI_DEV1; R(5) = EXI_FREQ_32MHZ;
    CALL(0x801B4368u, F_EXI_SELECT);
    if (CMPS(R(3), 0) == 0) {
        R(3) = EXI_CHAN0;
        CALL(0x801B4378u, F_EXI_UNLOCK);
        R(3) = 0;
        return;
    }
    R(0) = i2_rotl(R(31), 6) & 0xFFFFFFC0u;
    gm_set_u32(f + 8, R(0));
    R(4) = f + 8;
    R(3) = EXI_CHAN0; R(5) = 4; R(6) = EXI_WRITE; R(7) = 0;
    CALL(0x801B43A0u, F_EXI_IMM);
    R(31) = LNOT(R(3));
    R(3) = EXI_CHAN0;
    CALL(0x801B43B0u, F_EXI_SYNC);
    R(0) = cntlzw(R(3));
    R(4) = R(29);
    R(0) = i2_rotl(R(0), 27) & 0x7FFFFFFu;
    R(5) = R(30);
    R(31) = R(31) | R(0);
    R(3) = EXI_CHAN0; R(6) = EXI_READ; R(7) = 0;
    CALL(0x801B43D4u, F_EXI_DMA);
    R(31) |= LNOT0(R(3)); R(3) = EXI_CHAN0;
    CALL(0x801B43E8u, F_EXI_SYNC);
    R(31) |= LNOT0(R(3)); R(3) = EXI_CHAN0;
    CALL(0x801B43FCu, F_EXI_DESELECT);
    R(31) |= LNOT0(R(3)); R(3) = EXI_CHAN0;
    CALL(0x801B4410u, F_EXI_UNLOCK);
    R(3) = LNOT(R(31));
}

/* OSGetWirelessID(chan) / OSSetWirelessID(chan, id): the SRAM's u16 per controller channel
   (written back only when it changes) */
GM_HLE_INT(OSGetWirelessID, 0, 0) {
    I2_FN(0x801B4440); uint32_t lr = ctx->lr; (void)lr;
    R(31) = R(3);
    sram_lock(GM_PASS, 0x801B4458u, 0x801B4470u, 5, 4);
    R(0) = i2_rotl(R(31), 1) & ~1u;
    R(3) = 0;
    R(5) = R(5) + R(0);
    R(4) = SRAM_EX_OFFSET;
    R(31) = gm_u16(R(5) + 28);
    CALL(0x801B44A0u, F_UNLOCK_SRAM);
    R(3) = R(31);
}
GM_HLE_VOID(OSSetWirelessID, SRAM_SCB, 80) {
    I2_FN(0x801B44C0); uint32_t lr = ctx->lr; (void)lr;
    R(31) = R(4);
    R(30) = R(3);
    sram_lock(GM_PASS, 0x801B44E0u, 0x801B44F8u, 3, 4);
    R(0) = i2_rotl(R(30), 1) & ~1u;
    R(3) = R(3) + R(0);
    R(0) = gm_u16(R(3) + 28);
    if (CMPU(R(31), R(0)) != 0) {
        gm_set_u16(R(3) + 28, (uint16_t)R(31));
        R(3) = 1;
        R(4) = SRAM_EX_OFFSET;
        CALL(0x801B4534u, F_UNLOCK_SRAM);
    } else {
        R(3) = 0;
        R(4) = SRAM_EX_OFFSET;
        CALL(0x801B4544u, F_UNLOCK_SRAM);
    }
}

/* ================================================================== system calls
   __OSInitSystemCall(): the system call vector's code (fn_801B4790: HID0's ABE around a sync,
   rfi) copied to 0x80000C00, flushed, made visible to the instruction cache */
#define F_SYSCALL_CODE          0x801B4790u
#define SYSCALL_CODE_END        0x801B47ACu
#define SYSCALL_VECTOR          0x80000C00u

GM_HLE_VOID(__OSInitSystemCall, SYSCALL_VECTOR, 256) {
    I2_FN(0x801B47B0); uint32_t lr = ctx->lr; (void)lr;
    R(4) = F_SYSCALL_CODE;
    R(5) = SYSCALL_CODE_END;
    R(31) = LOWMEM;
    R(3) = R(31) + 0xC00;
    R(5) = R(5) - R(4);
    CALL(0x801B47E0u, F_MEMCPY);
    R(3) = R(31) + 0xC00;
    R(4) = 256;
    CALL(0x801B47ECu, F_DC_FLUSH_RANGE_NOSYNC);
    R(3) = R(31) + 0xC00;
    R(4) = 256;
    CALL(0x801B47FCu, F_IC_INVALIDATE_RANGE);
}

/* ================================================================== threads */
/* fn_801B4810 (DefaultSwitchThreadCallback, by use: blr) and OSSetSwitchThreadCallback(cb): the
   callback (NULL: the default), the old one returned (NULL for the default) */
#define SDA_SWITCH_THREAD_CB    (-24912)
#define F_DEFAULT_SWITCH_CB     0x801B4810u
GM_HLE_VOID(fn_801B4810, 0, 0) { }
GM_HLE_INT(OSSetSwitchThreadCallback, SDA(SDA_SWITCH_THREAD_CB), 4) {
    I2_FN(0x801B4820); uint32_t lr = ctx->lr; (void)lr;
    R(30) = R(3);
    CALL(0x801B483Cu, F_OS_DISABLE_INTERRUPTS);
    int none = CMPS(R(30), 0) == 0;
    R(31) = gm_u32(SDA(SDA_SWITCH_THREAD_CB));
    if (none) R(30) = F_DEFAULT_SWITCH_CB;
    gm_set_u32(SDA(SDA_SWITCH_THREAD_CB), R(30));
    CALL(0x801B485Cu, F_OS_RESTORE_INTERRUPTS);
    R(3) = F_DEFAULT_SWITCH_CB;
    R(3) = CMPU(R(31), R(3)) == 0 ? 0 : R(31);
}

/* the OSThread (by use): its OSContext at +0, the state +712 (u16: 1 ready, 2 running, 4 waiting,
   8 moribund), the attributes +714 (u16: 1 detached), the suspend count +716, the effective
   priority +720, the base priority +724, the exit value +728, the queue it is on +732 and its links
   there +736/+740, the threads joining it +744/+748, the mutex it waits for +752, the mutexes it
   holds +756/+760, the active list's links +764/+768, the stack +772 (top) / +776 (end, holding
   0xDEADBABE), the thread-specific words +780..+788.
   The scheduler: 32 run queues (head, tail) at 0x8038EC50 by priority, a bit per non-empty queue
   (bit 31 - priority) in RunQueueBits, RunQueueHint (a reschedule wanted), Reschedule (the
   scheduler's disable count); the default thread at 0x8038E938, the idle context at 0x8038ED50 */
#define TH_STATE                712
#define TH_ATTR                 714
#define TH_SUSPEND              716
#define TH_VAL                  728
#define TH_QUEUE                732
#define TH_LINK_NEXT            736
#define TH_LINK_PREV            740
#define TH_JOIN_QUEUE           744
#define TH_JOIN_TAIL            748
#define TH_ACTIVE_NEXT          764
#define TH_ACTIVE_PREV          768
#define TH_STACK_BASE           772
#define TH_STACK_END            776
#define TH_SPECIFIC             780
#define TH_SIZE                 792
#define TH_READY                1
#define TH_RUNNING              2
#define TH_WAITING              4
#define TH_MORIBUND             8
#define TH_DETACHED             1
#define TH_PRIO_MAX             31
#define TH_PRIO_IDLE            32
#define STACK_MAGIC             0xDEADBABEu
#define RUN_QUEUE               0x8038EC50u
#define DEFAULT_THREAD          0x8038E938u
#define DEFAULT_THREAD_TO_RUNQ  792         /* (RUN_QUEUE - DEFAULT_THREAD) */
#define DEFAULT_THREAD_TO_IDLE  1048        /* the idle context (0x8038ED50) */
#define IDLE_CONTEXT            0x8038ED50u
#define DEFAULT_STACK_TOP       0x8043FC40u
#define DEFAULT_STACK_END       0x8042FC3Cu
#define OS_CURRENT_THREAD_OFF   228         /* 0x800000E4 */
#define OS_ACTIVE_HEAD_OFF      220         /* 0x800000DC */
#define OS_ACTIVE_TAIL_OFF      224         /* 0x800000E0 */
#define OS_FPU_CONTEXT_OFF      216         /* 0x800000D8 */
#define OS_CURRENT_THREAD       0x800000E4u
#define SDA_RUN_QUEUE_BITS      (-20344)
#define SDA_RUN_QUEUE_HINT      (-20348)
#define SDA_RESCHEDULE          (-20352)
#define F_OS_GET_CURRENT_CONTEXT 0x801ACDA0u
#define F_OS_SAVE_CONTEXT       0x801ACDB0u
#define F_OS_GET_STACK_POINTER  0x801ACF10u
#define F_OS_INIT_CONTEXT       0x801ACFB0u
#define F_OS_UNLOCK_ALL_MUTEX   0x801B3010u
#define F_OS_CANCEL_THREAD_ALARMS 0x801ABA90u
#define F_UNSET_RUN             0x801B4BF0u
#define F_SET_EFFECTIVE_PRIORITY 0x801B4CA0u
#define F_SELECT_THREAD         0x801B4EA0u
#define F_OS_EXIT_THREAD        0x801B53A0u
#define CTX_SRR0_LR             132         /* the context's LR (by use: the thread's return) */
#define CTX_GPR3                12
#define CTX_FPSCR_OFF           404
#define CTX_SRR1_OFF            412
#define CTX_STATE_OFF           418
#define CTX_PSF_OFF             456
#define CTX_FPR_OFF             144
#define OS_ERROR_FPE_OFF        64          /* __OSErrorTable[16] */

/* slw: by the low 6 bits, 0 from 32 on */
static inline uint32_t slw_(uint32_t v, uint32_t s) { s &= 63; return s > 31 ? 0 : v << s; }
#define SLW(v, s) slw_((v), (s))

/* the inline SetRun's tail: the thread (r(t)) at the end of the run queue r3 points at, its bit
   set and a reschedule wanted (r3 = 1) */
static void set_run(GM_CTX, int t) {
    gm_set_u32(R(t) + TH_QUEUE, R(3));
    R(4) = gm_u32(R(3) + 4);
    if (CMPS(R(4), 0) == 0) gm_set_u32(R(3), R(t));
    else gm_set_u32(R(4) + TH_LINK_NEXT, R(t));
    R(0) = 0;
    gm_set_u32(R(t) + TH_LINK_PREV, R(4));
    R(4) = gm_u32(R(t) + TH_QUEUE);
    R(3) = 1;
    gm_set_u32(R(t) + TH_LINK_NEXT, R(0));
    gm_set_u32(R(4) + 4, R(t));
    R(0) = gm_u32(R(t) + TH_PRIORITY);
    R(4) = gm_u32(SDA(SDA_RUN_QUEUE_BITS));
    R(0) = SUBFC(R(0), TH_PRIO_MAX);
    R(0) = SLW(R(3), R(0));
    R(0) = R(4) | R(0);
    gm_set_u32(SDA(SDA_RUN_QUEUE_BITS), R(0));
    gm_set_u32(SDA(SDA_RUN_QUEUE_HINT), R(3));
}

/* the thread (r(t)) out of the queue it is on (next r(rn), prev r(rp), r(rq) the queue) */
static void queue_remove(GM_CTX, int t, int rn, int rp, int rq) {
    R(rn) = gm_u32(R(t) + TH_LINK_NEXT);
    R(rp) = gm_u32(R(t) + TH_LINK_PREV);
    if (CMPS(R(rn), 0) == 0) { R(rq) = gm_u32(R(t) + TH_QUEUE); gm_set_u32(R(rq) + 4, R(rp)); }
    else gm_set_u32(R(rn) + TH_LINK_PREV, R(rp));
    if (CMPS(R(rp), 0) == 0) { R(rq) = gm_u32(R(t) + TH_QUEUE); gm_set_u32(R(rq), R(rn)); }
    else gm_set_u32(R(rp) + TH_LINK_NEXT, R(rn));
}

/* the thread (r(t)) into the queue r(rq) by priority, after the ones of its priority (r(ri) the
   walk, r(ra) the scratch); reload: the queue taken from the thread again for the last store */
static void sorted_insert(GM_CTX, int t, int rq, int ri, int ra, int reload) {
    R(ri) = gm_u32(R(rq));
    for (;;) {
        if (CMPS(R(ri), 0) == 0) break;
        R(ra) = gm_u32(R(ri) + TH_PRIORITY);
        R(0) = gm_u32(R(t) + TH_PRIORITY);
        if (CMPS(R(ra), R(0)) > 0) break;
        GM_LOOP();
        R(ri) = gm_u32(R(ri) + TH_LINK_NEXT);
    }
    if (CMPS(R(ri), 0) == 0) {
        R(ra) = gm_u32(R(rq) + 4);
        if (CMPS(R(ra), 0) == 0) gm_set_u32(R(rq), R(t));
        else gm_set_u32(R(ra) + TH_LINK_NEXT, R(t));
        R(0) = 0;
        gm_set_u32(R(t) + TH_LINK_PREV, R(ra));
        gm_set_u32(R(t) + TH_LINK_NEXT, R(0));
        if (reload) { R(ra) = gm_u32(R(t) + TH_QUEUE); gm_set_u32(R(ra) + 4, R(t)); }
        else gm_set_u32(R(rq) + 4, R(t));
    } else {
        gm_set_u32(R(t) + TH_LINK_NEXT, R(ri));
        R(ra) = gm_u32(R(ri) + TH_LINK_PREV);
        gm_set_u32(R(ri) + TH_LINK_PREV, R(t));
        int z = CMPS(R(ra), 0) == 0;
        gm_set_u32(R(t) + TH_LINK_PREV, R(ra));
        if (!z) gm_set_u32(R(ra) + TH_LINK_NEXT, R(t));
        else if (reload) { R(ra) = gm_u32(R(t) + TH_QUEUE); gm_set_u32(R(ra), R(t)); }
        else gm_set_u32(R(rq), R(t));
    }
}

/* the inline __OSGetEffectivePriority: r(rp) = the base priority, raised to the best waiter's on
   each held mutex (r(rm) the walk, r(rw) the waiter, r(rv) its priority) */
static void eff_prio(GM_CTX, int t, int rp, int rm, int rw, int rv) {
    R(rp) = gm_u32(R(t) + TH_BASE);
    R(rm) = gm_u32(R(t) + TH_MUTEX_HEAD);
    while (CMPS(R(rm), 0) != 0) {
        GM_LOOP();
        R(rw) = gm_u32(R(rm));
        if (CMPS(R(rw), 0) != 0) {
            R(rv) = gm_u32(R(rw) + TH_PRIORITY);
            if (CMPS(R(rv), R(rp)) < 0) R(rp) = R(rv);
        }
        R(rm) = gm_u32(R(rm) + MX_NEXT);
    }
}

/* the inline UpdatePriority chain from the thread r3 (the owner of a mutex a thread waits for) */
static void chain_update(GM_CTX, uint32_t ra) {
    for (;;) {
        R(0) = gm_u32(R(3) + TH_SUSPEND);
        if (CMPS(R(0), 0) > 0) break;
        eff_prio(GM_PASS, 3, 4, 5, 6, 0);
        R(0) = gm_u32(R(3) + TH_PRIORITY);
        if (CMPS(R(0), R(4)) == 0) break;
        CALL(ra, F_SET_EFFECTIVE_PRIORITY);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
    }
}

/* the thread (r(t)) out of the active list (next r4, prev r5) */
static void active_remove(GM_CTX, int t) {
    R(4) = gm_u32(R(t) + TH_ACTIVE_NEXT);
    R(5) = gm_u32(R(t) + TH_ACTIVE_PREV);
    if (CMPS(R(4), 0) == 0) { R(3) = LOWMEM; gm_set_u32(R(3) + OS_ACTIVE_TAIL_OFF, R(5)); }
    else gm_set_u32(R(4) + TH_ACTIVE_PREV, R(5));
    if (CMPS(R(5), 0) == 0) { R(3) = LOWMEM; gm_set_u32(R(3) + OS_ACTIVE_HEAD_OFF, R(4)); }
    else gm_set_u32(R(5) + TH_ACTIVE_NEXT, R(4));
}

/* a reschedule when one is wanted (the inline __OSReschedule) */
static void resched_if(GM_CTX, uint32_t ra) {
    R(0) = gm_u32(SDA(SDA_RUN_QUEUE_HINT));
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        CALL(ra, F_SELECT_THREAD);
    }
}

/* __OSThreadInit(): the default thread (running, priority 16) made current on the boot stack, the
   switch callback told, the stack below the current one cleared, the run queues emptied, the
   active list holding the default thread, the idle context cleared */
GM_HLE_VOID(__OSThreadInit, DEFAULT_THREAD, 2048, LOWMEM + 0xD8, 16) {
    I2_FN(0x801B4890); uint32_t lr = ctx->lr; (void)lr;
    R(3) = TH_RUNNING;
    R(6) = 1;
    R(4) = 0;
    R(5) = 16;
    R(0) = 0xFFFFFFFFu;
    R(31) = DEFAULT_THREAD;
    R(30) = R(31);
    R(29) = LOWMEM;
    gm_set_u16(R(30) + TH_STATE, (uint16_t)R(3));
    R(3) = R(30);
    gm_set_u16(R(30) + TH_ATTR, (uint16_t)R(6));
    gm_set_u32(R(30) + TH_BASE, R(5));
    gm_set_u32(R(30) + TH_PRIORITY, R(5));
    gm_set_u32(R(30) + TH_SUSPEND, R(4));
    gm_set_u32(R(30) + TH_VAL, R(0));
    gm_set_u32(R(30) + TH_MUTEX, R(4));
    gm_set_u32(R(30) + TH_JOIN_TAIL, R(4));
    gm_set_u32(R(30) + TH_JOIN_QUEUE, R(4));
    gm_set_u32(R(30) + TH_MUTEX_TAIL, R(4));
    gm_set_u32(R(30) + TH_MUTEX_HEAD, R(4));
    gm_set_u32(R(29) + OS_FPU_CONTEXT_OFF, R(30));
    CALL(0x801B4904u, F_OS_CLEAR_CONTEXT);
    R(3) = R(30);
    CALL(0x801B490Cu, F_OS_SET_CURRENT_CONTEXT);
    R(3) = DEFAULT_STACK_TOP;
    R(5) = DEFAULT_STACK_END;
    gm_set_u32(R(30) + TH_STACK_BASE, R(3));
    R(4) = R(30);
    R(3) = 0xDEAE0000u;
    gm_set_u32(R(30) + TH_STACK_END, R(5));
    R(0) = STACK_MAGIC;
    gm_set_u32(R(5), R(0));
    R(12) = gm_u32(SDA(SDA_SWITCH_THREAD_CB));
    R(3) = gm_u32(R(29) + OS_CURRENT_THREAD_OFF);
    ctx->ctr = R(12);
    CALL(0x801B4944u, ctx->ctr);
    gm_set_u32(R(29) + OS_CURRENT_THREAD_OFF, R(30));
    CALL(0x801B494Cu, F_OS_GET_STACK_POINTER);
    /* the inline memset(stackEnd + 4, 0, sp - (stackEnd + 4)) */
    R(4) = gm_u32(R(29) + OS_CURRENT_THREAD_OFF);
    R(4) = gm_u32(R(4) + TH_STACK_END);
    R(8) = R(4) + 4;
    if (CMPU_F(1, R(8), R(3)) < 0) {
        R(5) = R(3) - R(8);
        R(6) = R(3) - 32;
        R(4) = R(5) + 3;
        R(0) = SRAWI(R(4), 2);
        R(0) = ADDZE(R(0));
        if (CMPS(R(0), 8) > 0) {
            R(7) = 0;
            R(0) = REC(R(5) & 0x80000000u);
            R(5) = 1;
            if (R(0) == 0) {
                R(0) = REC(R(4) & 0x80000000u);
                if (R(0) != 0) R(5) = 0;
            }
            if (CMPS(R(5), 0) != 0) R(7) = 1;
            if (CMPS(R(7), 0) != 0) {
                R(0) = R(6) + 31;
                R(4) = 0;
                R(0) = R(0) - R(8);
                R(0) = i2_rotl(R(0), 27) & 0x7FFFFFFu;
                ctx->ctr = R(0);
                if (CMPU(R(8), R(6)) < 0) {
                    for (;;) {
                        for (uint32_t k = 0; k < 32; k += 4) gm_set_u32(R(8) + k, R(4));
                        R(8) += 32;
                        if (--ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(0) = R(3) + 3;
        R(4) = 0;
        R(0) = R(0) - R(8);
        R(0) = i2_rotl(R(0), 30) & 0x3FFFFFFFu;
        ctx->ctr = R(0);
        if (CMPU(R(8), R(3)) < 0) {
            for (;;) {
                gm_set_u32(R(8), R(4));
                R(8) += 4;
                if (--ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    R(0) = 2;
    R(3) = 0;
    gm_set_u32(SDA(SDA_RUN_QUEUE_BITS), R(3));
    R(4) = R(31) + DEFAULT_THREAD_TO_RUNQ;
    gm_set_u32(SDA(SDA_RUN_QUEUE_HINT), R(3));
    ctx->ctr = R(0);
    for (;;) {                                                   /* the 32 queues, 16 a pass */
        for (uint32_t k = 0; k < 128; k += 4) gm_set_u32(R(4) + k, R(3));
        R(4) += 128;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    R(3) = LOWMEM;
    R(4) = 0;
    gm_set_u32(R(3) + OS_ACTIVE_TAIL_OFF, R(4));
    gm_set_u32(R(3) + OS_ACTIVE_HEAD_OFF, R(4));
    gm_set_u32(R(3) + OS_ACTIVE_HEAD_OFF, R(30));
    R(29) = 0;
    gm_set_u32(R(30) + TH_ACTIVE_PREV, R(4));
    R(4) = LOWMEM;
    R(3) = R(31) + DEFAULT_THREAD_TO_IDLE;
    gm_set_u32(R(30) + TH_ACTIVE_NEXT, R(29));
    gm_set_u32(R(4) + OS_ACTIVE_TAIL_OFF, R(30));
    CALL(0x801B4AF4u, F_OS_CLEAR_CONTEXT);
    gm_set_u32(SDA(SDA_RESCHEDULE), R(29));
}

/* OSDisableScheduler() / OSEnableScheduler(): the disable count up / down, the old one returned */
GM_HLE_INT(OSDisableScheduler, SDA(SDA_RESCHEDULE), 4) {
    I2_FN(0x801B4B70); uint32_t lr = ctx->lr; (void)lr;
    CALL(0x801B4B84u, F_OS_DISABLE_INTERRUPTS);
    R(31) = gm_u32(SDA(SDA_RESCHEDULE));
    R(0) = R(31) + 1;
    gm_set_u32(SDA(SDA_RESCHEDULE), R(0));
    CALL(0x801B4B94u, F_OS_RESTORE_INTERRUPTS);
    R(3) = R(31);
}
GM_HLE_INT(OSEnableScheduler, SDA(SDA_RESCHEDULE), 4) {
    I2_FN(0x801B4BB0); uint32_t lr = ctx->lr; (void)lr;
    CALL(0x801B4BC4u, F_OS_DISABLE_INTERRUPTS);
    R(31) = gm_u32(SDA(SDA_RESCHEDULE));
    R(0) = R(31) - 1;
    gm_set_u32(SDA(SDA_RESCHEDULE), R(0));
    CALL(0x801B4BD4u, F_OS_RESTORE_INTERRUPTS);
    R(3) = R(31);
}

/* UnsetRun(thread): out of its run queue, the queue's bit cleared when it is empty */
GM_HLE_VOID(UnsetRun, GM_ARG(0), TH_SIZE, RUN_QUEUE, 256, SDA(SDA_RUN_QUEUE_BITS), 4) {
    R(5) = gm_u32(R(3) + TH_LINK_NEXT);
    R(4) = gm_u32(R(3) + TH_QUEUE);
    int z = CMPS(R(5), 0) == 0;
    R(6) = gm_u32(R(3) + TH_LINK_PREV);
    if (z) gm_set_u32(R(4) + 4, R(6));
    else gm_set_u32(R(5) + TH_LINK_PREV, R(6));
    if (CMPS(R(6), 0) == 0) gm_set_u32(R(4), R(5));
    else gm_set_u32(R(6) + TH_LINK_NEXT, R(5));
    R(0) = gm_u32(R(4));
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + TH_PRIORITY);
        R(4) = 1;
        R(5) = gm_u32(SDA(SDA_RUN_QUEUE_BITS));
        R(0) = SUBFC(R(0), TH_PRIO_MAX);
        R(0) = SLW(R(4), R(0));
        R(0) = R(5) & ~R(0);
        gm_set_u32(SDA(SDA_RUN_QUEUE_BITS), R(0));
    }
    R(0) = 0;
    gm_set_u32(R(3) + TH_QUEUE, R(0));
}

/* fn_801B4C60 (__OSGetEffectivePriority(thread), by use) */
GM_HLE_INT(fn_801B4C60, 0, 0) {
    eff_prio(GM_PASS, 3, 4, 3, 5, 0);
    R(3) = R(4);
}

/* fn_801B4CA0 (SetEffectivePriority(thread, priority), by use): a ready thread moved to its new
   run queue, a waiting one re-sorted in its queue (the owner of the mutex it waits for returned,
   to be promoted in turn), a running one just given it (a reschedule wanted); else NULL */
GM_HLE_INT(fn_801B4CA0, GM_ARG(0), TH_SIZE, RUN_QUEUE, 256, SDA(SDA_RUN_QUEUE_HINT), 8) {
    I2_FN(0x801B4CA0); uint32_t lr = ctx->lr; (void)lr;
    R(31) = R(4);
    R(30) = R(3);
    R(0) = gm_u16(R(3) + TH_STATE);
    if (CMPS(R(0), TH_READY) == 0) {
        CALL(0x801B4CE0u, F_UNSET_RUN);
        R(3) = RUN_QUEUE;
        R(0) = i2_rotl(R(31), 3) & 0xFFFFFFF8u;
        gm_set_u32(R(30) + TH_PRIORITY, R(31));
        R(3) = R(3) + R(0);
        set_run(GM_PASS, 30);
    } else if (CMPS(R(0), TH_WAITING) == 0) {
        queue_remove(GM_PASS, 3, 6, 7, 5);
        gm_set_u32(R(3) + TH_PRIORITY, R(4));
        R(5) = gm_u32(R(3) + TH_QUEUE);
        sorted_insert(GM_PASS, 3, 5, 6, 4, 1);
        R(3) = gm_u32(R(3) + TH_MUTEX);
        if (CMPS(R(3), 0) != 0) { R(3) = gm_u32(R(3) + MX_THREAD); return; }
    } else if (CMPS(R(0), TH_RUNNING) == 0) {
        R(0) = 1;
        gm_set_u32(SDA(SDA_RUN_QUEUE_HINT), R(0));
        gm_set_u32(R(3) + TH_PRIORITY, R(4));
    }
    R(3) = 0;
}

/* __OSPromoteThread(thread, priority): the thread, and the owners up the chain, raised to the
   priority (not a suspended one) */
GM_HLE_VOID(__OSPromoteThread, 0, 0) {
    I2_FN(0x801B4E50); uint32_t lr = ctx->lr; (void)lr;
    R(31) = R(4);
    for (;;) {
        R(0) = gm_u32(R(3) + TH_SUSPEND);
        if (CMPS(R(0), 0) > 0) break;
        R(0) = gm_u32(R(3) + TH_PRIORITY);
        if (CMPS(R(0), R(31)) <= 0) break;
        R(4) = R(31);
        CALL(0x801B4E84u, F_SET_EFFECTIVE_PRIORITY);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
    }
}

/* SelectThread(yield): nothing while the scheduler is off or in an interrupt's context; the
   running thread back on its run queue (unless a yield finds nothing better) and its context
   saved; with no thread ready the idle context, interrupts on, until one is; the best ready
   thread taken off its queue, made current, and its context loaded */
GM_HLE_INT(SelectThread, 0, 0) {
    I2_FN(0x801B4EA0); uint32_t lr = ctx->lr; (void)lr;
    R(30) = R(3);
    R(0) = gm_u32(SDA(SDA_RESCHEDULE));
    if (CMPS(R(0), 0) > 0) { R(3) = 0; return; }
    CALL(0x801B4ED0u, F_OS_GET_CURRENT_CONTEXT);
    R(4) = LOWMEM;
    R(5) = gm_u32(R(4) + OS_CURRENT_THREAD_OFF);
    if (CMPU(R(3), R(5)) != 0) { R(3) = 0; return; }
    if (CMPS(R(5), 0) != 0) {
        R(0) = gm_u16(R(5) + TH_STATE);
        if (CMPU(R(0), TH_RUNNING) == 0) {
            if (CMPS(R(30), 0) == 0) {
                R(3) = gm_u32(SDA(SDA_RUN_QUEUE_BITS));
                R(0) = gm_u32(R(5) + TH_PRIORITY);
                R(3) = cntlzw(R(3));
                if (CMPS(R(0), R(3)) <= 0) { R(3) = 0; return; }
            }
            R(0) = TH_READY;
            gm_set_u16(R(5) + TH_STATE, (uint16_t)R(0));
            R(3) = RUN_QUEUE;
            R(0) = gm_u32(R(5) + TH_PRIORITY);
            R(0) = i2_rotl(R(0), 3) & 0xFFFFFFF8u;
            R(3) = R(3) + R(0);
            set_run(GM_PASS, 5);
        }
        R(0) = REC(gm_u16(R(5) + CTX_STATE_OFF) & 2u);
        if (R(0) == 0) {
            R(3) = R(5);
            CALL(0x801B4FA0u, F_OS_SAVE_CONTEXT);
            if (CMPS(R(3), 0) != 0) { R(3) = 0; return; }
        }
    }
    R(0) = gm_u32(SDA(SDA_RUN_QUEUE_BITS));
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(SDA(SDA_SWITCH_THREAD_CB));
        R(31) = LOWMEM;
        R(3) = gm_u32(R(31) + OS_CURRENT_THREAD_OFF);
        R(4) = 0;
        ctx->ctr = R(12);
        CALL(0x801B4FD4u, ctx->ctr);
        R(0) = 0;
        R(3) = IDLE_CONTEXT;
        gm_set_u32(R(31) + OS_CURRENT_THREAD_OFF, R(0));
        CALL(0x801B4FE8u, F_OS_SET_CURRENT_CONTEXT);
        for (;;) {
            CALL(0x801B4FECu, F_OS_ENABLE_INTERRUPTS);
            for (;;) {
                R(0) = gm_u32(SDA(SDA_RUN_QUEUE_BITS));
                if (CMPS(R(0), 0) != 0) break;
                GM_LOOP();
            }
            CALL(0x801B5000u, F_OS_DISABLE_INTERRUPTS);
            R(0) = gm_u32(SDA(SDA_RUN_QUEUE_BITS));
            if (CMPS(R(0), 0) != 0) break;
            GM_LOOP();
        }
        R(3) = IDLE_CONTEXT;
        CALL(0x801B5018u, F_OS_CLEAR_CONTEXT);
    }
    R(4) = 0;
    gm_set_u32(SDA(SDA_RUN_QUEUE_HINT), R(4));
    R(0) = gm_u32(SDA(SDA_RUN_QUEUE_BITS));
    R(3) = RUN_QUEUE;
    R(5) = cntlzw(R(0));
    R(0) = i2_rotl(R(5), 3) & 0xFFFFFFF8u;
    R(3) = R(3) + R(0);
    R(30) = gm_u32(R(3));
    R(6) = gm_u32(R(30) + TH_LINK_NEXT);
    if (CMPS(R(6), 0) == 0) gm_set_u32(R(3) + 4, R(4));
    else gm_set_u32(R(6) + TH_LINK_PREV, R(4));
    int z = CMPS(R(6), 0) == 0;
    gm_set_u32(R(3), R(6));
    if (z) {
        R(0) = SUBFC(R(5), TH_PRIO_MAX);
        R(3) = 1;
        R(4) = gm_u32(SDA(SDA_RUN_QUEUE_BITS));
        R(0) = SLW(R(3), R(0));
        R(0) = R(4) & ~R(0);
        gm_set_u32(SDA(SDA_RUN_QUEUE_BITS), R(0));
    }
    R(0) = 0;
    gm_set_u32(R(30) + TH_QUEUE, R(0));
    R(0) = TH_RUNNING;
    R(31) = LOWMEM;
    gm_set_u16(R(30) + TH_STATE, (uint16_t)R(0));
    R(4) = R(30);
    R(12) = gm_u32(SDA(SDA_SWITCH_THREAD_CB));
    R(3) = gm_u32(R(31) + OS_CURRENT_THREAD_OFF);
    ctx->ctr = R(12);
    CALL(0x801B509Cu, ctx->ctr);
    gm_set_u32(R(31) + OS_CURRENT_THREAD_OFF, R(30));
    R(3) = R(30);
    CALL(0x801B50A8u, F_OS_SET_CURRENT_CONTEXT);
    R(3) = R(30);
    CALL(0x801B50B0u, F_OS_LOAD_CONTEXT);
    R(3) = R(30);
}

/* __OSReschedule(): SelectThread(FALSE) when a reschedule is wanted */
GM_HLE_VOID(__OSReschedule, 0, 0) {
    R(0) = gm_u32(SDA(SDA_RUN_QUEUE_HINT));
    if (CMPS(R(0), 0) == 0) return;
    R(3) = 0;
    GM_TAIL(F_SELECT_THREAD, 0);
}

/* OSYieldThread(): SelectThread(TRUE), interrupts off around it */
GM_HLE_VOID(OSYieldThread, 0, 0) {
    I2_FN(0x801B50F0); uint32_t lr = ctx->lr; (void)lr;
    CALL(0x801B5104u, F_OS_DISABLE_INTERRUPTS);
    R(31) = R(3);
    R(3) = 1;
    CALL(0x801B5110u, F_SELECT_THREAD);
    R(3) = R(31);
    CALL(0x801B5118u, F_OS_RESTORE_INTERRUPTS);
}

/* OSCreateThread(thread, func, param, stack, size, priority, attr): FALSE for a priority outside
   0-31; the thread suspended once, its context set to start func(param) on the stack (8-aligned,
   returning to OSExitThread), the stack's end marked; with an FPE handler set, its FP exceptions
   enabled and its FPRs and PS registers filled with NaNs; on the active list */
GM_HLE_INT(OSCreateThread, GM_ARG(0), TH_SIZE, LOWMEM + OS_ACTIVE_HEAD_OFF, 8) {
    I2_FN(0x801B5130); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(11) = f + 32;
    int c = CMPS(R(8), 0);
    R(31) = R(3);
    R(26) = R(5);
    R(27) = R(6);
    R(28) = R(7);
    if (c < 0 || CMPS(R(8), TH_PRIO_MAX) > 0) {
        R(3) = 0;
        R(11) = f + 32;
        return;
    }
    R(7) = 1;
    R(0) = R(9) & 1u;
    R(30) = 0;
    R(29) = 0xFFFFFFFFu;
    R(6) = R(6) & 0xFFFFFFF8u;
    gm_set_u16(R(3) + TH_STATE, (uint16_t)R(7));
    R(5) = R(6) - 8;
    gm_set_u16(R(3) + TH_ATTR, (uint16_t)R(0));
    gm_set_u32(R(3) + TH_BASE, R(8));
    gm_set_u32(R(3) + TH_PRIORITY, R(8));
    gm_set_u32(R(3) + TH_SUSPEND, R(7));
    gm_set_u32(R(3) + TH_VAL, R(29));
    gm_set_u32(R(3) + TH_MUTEX, R(30));
    gm_set_u32(R(3) + TH_JOIN_TAIL, R(30));
    gm_set_u32(R(3) + TH_JOIN_QUEUE, R(30));
    gm_set_u32(R(3) + TH_MUTEX_TAIL, R(30));
    gm_set_u32(R(3) + TH_MUTEX_HEAD, R(30));
    gm_set_u32(R(6) - 8, R(30));
    gm_set_u32(R(6) - 4, R(30));
    CALL(0x801B51BCu, F_OS_INIT_CONTEXT);
    R(3) = F_OS_EXIT_THREAD;
    R(4) = R(27) - R(28);
    gm_set_u32(R(31) + CTX_SRR0_LR, R(3));
    R(3) = 0xDEAE0000u;
    gm_set_u32(R(31) + CTX_GPR3, R(26));
    R(0) = STACK_MAGIC;
    gm_set_u32(R(31) + TH_STACK_BASE, R(27));
    gm_set_u32(R(31) + TH_STACK_END, R(4));
    gm_set_u32(R(4), R(0));
    gm_set_u32(R(31) + TH_SPECIFIC, R(30));
    gm_set_u32(R(31) + TH_SPECIFIC + 4, R(30));
    gm_set_u32(R(31) + TH_SPECIFIC + 8, R(30));
    CALL(0x801B51F4u, F_OS_DISABLE_INTERRUPTS);
    R(4) = OS_ERROR_TABLE;
    R(0) = gm_u32(R(4) + OS_ERROR_FPE_OFF);
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(31) + CTX_SRR1_OFF);
        R(0) = 2;
        R(4) = gm_u16(R(31) + CTX_STATE_OFF);
        R(6) = R(31) + CTX_FPR_OFF;
        R(5) |= 0x900u;
        gm_set_u32(R(31) + CTX_SRR1_OFF, R(5));
        R(4) |= 1u;
        gm_set_u16(R(31) + CTX_STATE_OFF, (uint16_t)R(4));
        R(5) = R(31) + CTX_PSF_OFF;
        R(4) = gm_u32(SDA(SDA_FPSCR_ENABLE));
        R(4) &= 0xF8u;
        R(4) |= 4u;
        gm_set_u32(R(31) + CTX_FPSCR_OFF, R(4));
        ctx->ctr = R(0);
        for (;;) {                                               /* 32 FPRs and PS1s, 16 a pass */
            for (uint32_t k = 0; k < 128; k += 4) { gm_set_u32(R(6) + k, R(29)); gm_set_u32(R(5) + k, R(29)); }
            R(6) += 128;
            R(5) += 128;
            if (--ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    R(4) = LOWMEM;
    R(5) = gm_u32(R(4) + OS_ACTIVE_TAIL_OFF);
    if (CMPS(R(5), 0) == 0) gm_set_u32(R(4) + OS_ACTIVE_HEAD_OFF, R(31));
    else gm_set_u32(R(5) + TH_ACTIVE_NEXT, R(31));
    R(0) = 0;
    gm_set_u32(R(31) + TH_ACTIVE_PREV, R(5));
    R(4) = LOWMEM;
    gm_set_u32(R(31) + TH_ACTIVE_NEXT, R(0));
    gm_set_u32(R(4) + OS_ACTIVE_TAIL_OFF, R(31));
    CALL(0x801B5380u, F_OS_RESTORE_INTERRUPTS);
    R(3) = 1;
    R(11) = f + 32;
}

/* OSExitThread(val): the current thread's context cleared; a detached one off the active list
   (state 0), else moribund holding val; its mutexes released, its joiners woken, rescheduled */
GM_HLE_VOID(OSExitThread, gm_u32(OS_CURRENT_THREAD), TH_SIZE, LOWMEM + OS_ACTIVE_HEAD_OFF, 8) {
    I2_FN(0x801B53A0); uint32_t lr = ctx->lr; (void)lr;
    R(28) = R(3);
    CALL(0x801B53C4u, F_OS_DISABLE_INTERRUPTS);
    R(31) = LOWMEM;
    R(29) = R(3);
    R(30) = gm_u32(R(31) + OS_CURRENT_THREAD_OFF);
    R(3) = R(30);
    CALL(0x801B53D8u, F_OS_CLEAR_CONTEXT);
    R(0) = REC(gm_u16(R(30) + TH_ATTR) & TH_DETACHED);
    if (R(0) != 0) {
        R(4) = gm_u32(R(30) + TH_ACTIVE_NEXT);
        R(3) = gm_u32(R(30) + TH_ACTIVE_PREV);
        if (CMPS(R(4), 0) == 0) gm_set_u32(R(31) + OS_ACTIVE_TAIL_OFF, R(3));
        else gm_set_u32(R(4) + TH_ACTIVE_PREV, R(3));
        if (CMPS(R(3), 0) == 0) { R(3) = LOWMEM; gm_set_u32(R(3) + OS_ACTIVE_HEAD_OFF, R(4)); }
        else gm_set_u32(R(3) + TH_ACTIVE_NEXT, R(4));
        R(0) = 0;
        gm_set_u16(R(30) + TH_STATE, (uint16_t)R(0));
    } else {
        R(0) = TH_MORIBUND;
        gm_set_u16(R(30) + TH_STATE, (uint16_t)R(0));
        gm_set_u32(R(30) + TH_VAL, R(28));
    }
    R(3) = R(30);
    CALL(0x801B5438u, F_OS_UNLOCK_ALL_MUTEX);
    R(3) = R(30) + TH_JOIN_QUEUE;
    CALL(0x801B5440u, F_OS_WAKEUP_THREAD);
    R(0) = 1;
    gm_set_u32(SDA(SDA_RUN_QUEUE_HINT), R(0));
    resched_if(GM_PASS, 0x801B545Cu);
    R(3) = R(29);
    CALL(0x801B5464u, F_OS_RESTORE_INTERRUPTS);
}

/* OSCancelThread(thread): its alarms cancelled; taken off whatever it is on (a waiting one's
   mutex owner re-prioritised), its context cleared; detached: off the active list, else moribund;
   its mutexes released, its joiners woken, rescheduled */
GM_HLE_VOID(OSCancelThread, GM_ARG(0), TH_SIZE, LOWMEM + OS_ACTIVE_HEAD_OFF, 8) {
    I2_FN(0x801B5490); uint32_t lr = ctx->lr; (void)lr;
    R(30) = R(3);
    CALL(0x801B54ACu, F_OS_DISABLE_INTERRUPTS);
    R(31) = R(3);
    R(3) = R(30);
    CALL(0x801B54B8u, F_OS_CANCEL_THREAD_ALARMS);
    R(0) = gm_u16(R(30) + TH_STATE);
    if (CMPS(R(0), TH_READY) == 0) {
        R(0) = gm_u32(R(30) + TH_SUSPEND);
        if (CMPS(R(0), 0) <= 0) {
            R(3) = R(30);
            CALL(0x801B54ECu, F_UNSET_RUN);
        }
    } else if (CMPS(R(0), TH_RUNNING) == 0) {
        R(0) = 1;
        gm_set_u32(SDA(SDA_RUN_QUEUE_HINT), R(0));
    } else if (CMPS(R(0), TH_WAITING) == 0) {
        queue_remove(GM_PASS, 30, 4, 5, 3);
        R(0) = gm_u32(R(30) + TH_SUSPEND);
        R(3) = 0;
        gm_set_u32(R(30) + TH_QUEUE, R(3));
        if (CMPS(R(0), 0) <= 0) {
            R(3) = gm_u32(R(30) + TH_MUTEX);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(3) + MX_THREAD);
                chain_update(GM_PASS, 0x801B55A8u);
            }
        }
    } else {
        R(3) = R(31);
        CALL(0x801B55BCu, F_OS_RESTORE_INTERRUPTS);
        return;
    }
    R(3) = R(30);
    CALL(0x801B55C8u, F_OS_CLEAR_CONTEXT);
    R(0) = REC(gm_u16(R(30) + TH_ATTR) & TH_DETACHED);
    if (R(0) != 0) {
        active_remove(GM_PASS, 30);
        R(0) = 0;
        gm_set_u16(R(30) + TH_STATE, (uint16_t)R(0));
    } else {
        R(0) = TH_MORIBUND;
        gm_set_u16(R(30) + TH_STATE, (uint16_t)R(0));
    }
    R(3) = R(30);
    CALL(0x801B5628u, F_OS_UNLOCK_ALL_MUTEX);
    R(3) = R(30) + TH_JOIN_QUEUE;
    CALL(0x801B5630u, F_OS_WAKEUP_THREAD);
    resched_if(GM_PASS, 0x801B5644u);
    R(3) = R(31);
    CALL(0x801B564Cu, F_OS_RESTORE_INTERRUPTS);
}

/* fn_801B5670 (OSJoinThread(thread, val *), by use): a joinable thread waited for (once nobody
   else is) until it ends; FALSE when it is gone by then; a moribund one's value taken, it off the
   active list, TRUE */
GM_HLE_INT(fn_801B5670, GM_ARG(0), TH_SIZE, GM_ARG(1), 4, LOWMEM + OS_ACTIVE_HEAD_OFF, 8) {
    I2_FN(0x801B5670); uint32_t lr = ctx->lr; (void)lr;
    R(31) = R(3);
    R(29) = R(4);
    CALL(0x801B5694u, F_OS_DISABLE_INTERRUPTS);
    R(0) = gm_u16(R(31) + TH_ATTR);
    R(30) = R(3);
    R(0) = REC(R(0) & TH_DETACHED);
    if (R(0) == 0) {
        R(0) = gm_u16(R(31) + TH_STATE);
        if (CMPU(R(0), TH_MORIBUND) != 0) {
            R(0) = gm_u32(R(31) + TH_JOIN_QUEUE);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31) + TH_JOIN_QUEUE;
                CALL(0x801B56C4u, F_OS_SLEEP_THREAD);
                R(0) = gm_u16(R(31) + TH_STATE);
                if (CMPS(R(0), 0) == 0) R(0) = 0;
                else {
                    R(3) = LOWMEM;
                    R(3) = gm_u32(R(3) + OS_ACTIVE_HEAD_OFF);
                    for (;;) {
                        if (CMPS(R(3), 0) == 0) { R(0) = 0; break; }
                        GM_LOOP();
                        if (CMPU(R(31), R(3)) == 0) { R(0) = 1; break; }
                        R(3) = gm_u32(R(3) + TH_ACTIVE_NEXT);
                    }
                }
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(30);
                    CALL(0x801B5718u, F_OS_RESTORE_INTERRUPTS);
                    R(3) = 0;
                    return;
                }
            }
        }
    }
    R(0) = gm_u16(R(31) + TH_STATE);
    if (CMPU(R(0), TH_MORIBUND) != 0) {
        R(3) = R(30);
        CALL(0x801B5794u, F_OS_RESTORE_INTERRUPTS);
        R(3) = 0;
        return;
    }
    if (CMPS(R(29), 0) != 0) {
        R(0) = gm_u32(R(31) + TH_VAL);
        gm_set_u32(R(29), R(0));
    }
    active_remove(GM_PASS, 31);
    R(0) = 0;
    gm_set_u16(R(31) + TH_STATE, (uint16_t)R(0));
    R(3) = R(30);
    CALL(0x801B5784u, F_OS_RESTORE_INTERRUPTS);
    R(3) = 1;
}

/* fn_801B57C0 (OSDetachThread(thread), by use): detached; a moribund one off the active list;
   its joiners woken */
GM_HLE_VOID(fn_801B57C0, GM_ARG(0), TH_SIZE, LOWMEM + OS_ACTIVE_HEAD_OFF, 8) {
    I2_FN(0x801B57C0); uint32_t lr = ctx->lr; (void)lr;
    R(30) = R(3);
    CALL(0x801B57DCu, F_OS_DISABLE_INTERRUPTS);
    R(0) = gm_u16(R(30) + TH_STATE);
    R(31) = R(3);
    R(3) = gm_u16(R(30) + TH_ATTR);
    int moribund = CMPU(R(0), TH_MORIBUND) == 0;
    R(0) = R(3) | TH_DETACHED;
    gm_set_u16(R(30) + TH_ATTR, (uint16_t)R(0));
    if (moribund) {
        active_remove(GM_PASS, 30);
        R(0) = 0;
        gm_set_u16(R(30) + TH_STATE, (uint16_t)R(0));
    }
    R(3) = R(30) + TH_JOIN_QUEUE;
    CALL(0x801B5840u, F_OS_WAKEUP_THREAD);
    R(3) = R(31);
    CALL(0x801B5848u, F_OS_RESTORE_INTERRUPTS);
}

/* OSResumeThread(thread): the suspend count down (not below 0); at 0 a ready thread put on its
   run queue at its effective priority, a waiting one re-sorted (and its mutex owner promoted),
   rescheduled; the old count returned */
GM_HLE_INT(OSResumeThread, GM_ARG(0), TH_SIZE, RUN_QUEUE, 256, SDA(SDA_RUN_QUEUE_HINT), 8) {
    I2_FN(0x801B5860); uint32_t lr = ctx->lr; (void)lr;
    R(29) = R(3);
    CALL(0x801B5880u, F_OS_DISABLE_INTERRUPTS);
    R(30) = gm_u32(R(29) + TH_SUSPEND);
    R(31) = R(3);
    R(0) = REC(ADDC(R(30), 0xFFFFFFFFu));
    int c = CMPS(R(0), 0);                                       /* (the record form's own CR0) */
    gm_set_u32(R(29) + TH_SUSPEND, R(0));
    if (c < 0) {
        R(0) = 0;
        gm_set_u32(R(29) + TH_SUSPEND, R(0));
    } else if (c == 0) {
        R(0) = gm_u16(R(29) + TH_STATE);
        if (CMPS(R(0), TH_READY) == 0) {
            eff_prio(GM_PASS, 29, 5, 4, 3, 0);
            R(3) = RUN_QUEUE;
            R(0) = i2_rotl(R(5), 3) & 0xFFFFFFF8u;
            gm_set_u32(R(29) + TH_PRIORITY, R(5));
            R(3) = R(3) + R(0);
            set_run(GM_PASS, 29);
        } else if (CMPS(R(0), TH_WAITING) == 0) {
            queue_remove(GM_PASS, 29, 4, 5, 3);
            eff_prio(GM_PASS, 29, 0, 4, 3, 3);
            gm_set_u32(R(29) + TH_PRIORITY, R(0));
            R(4) = gm_u32(R(29) + TH_QUEUE);
            sorted_insert(GM_PASS, 29, 4, 5, 3, 1);
            R(3) = gm_u32(R(29) + TH_MUTEX);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(3) + MX_THREAD);
                chain_update(GM_PASS, 0x801B5AB8u);
            }
        }
        resched_if(GM_PASS, 0x801B5AD4u);
    }
    R(3) = R(31);
    CALL(0x801B5ADCu, F_OS_RESTORE_INTERRUPTS);
    R(3) = R(30);
}

/* OSSuspendThread(thread): the suspend count up; from 0: a running thread made ready (a
   reschedule wanted), a ready one off its run queue, a waiting one moved to its queue's end at
   priority 32 (its mutex owner re-prioritised); rescheduled; the old count returned */
GM_HLE_INT(OSSuspendThread, GM_ARG(0), TH_SIZE, RUN_QUEUE, 256, SDA(SDA_RUN_QUEUE_HINT), 8) {
    I2_FN(0x801B5B00); uint32_t lr = ctx->lr; (void)lr;
    R(29) = R(3);
    CALL(0x801B5B20u, F_OS_DISABLE_INTERRUPTS);
    R(30) = gm_u32(R(29) + TH_SUSPEND);
    R(31) = R(3);
    int was0 = CMPS(R(30), 0) == 0;
    R(0) = R(30) + 1;
    gm_set_u32(R(29) + TH_SUSPEND, R(0));
    if (was0) {
        R(0) = gm_u16(R(29) + TH_STATE);
        if (CMPS(R(0), TH_RUNNING) == 0) {
            R(0) = 1;
            gm_set_u32(SDA(SDA_RUN_QUEUE_HINT), R(0));
            gm_set_u16(R(29) + TH_STATE, (uint16_t)R(0));
        } else if (CMPS(R(0), TH_READY) == 0) {
            R(3) = R(29);
            CALL(0x801B5B70u, F_UNSET_RUN);
        } else if (CMPS(R(0), TH_WAITING) == 0) {
            queue_remove(GM_PASS, 29, 4, 5, 3);
            R(0) = TH_PRIO_IDLE;
            gm_set_u32(R(29) + TH_PRIORITY, R(0));
            R(3) = gm_u32(R(29) + TH_QUEUE);
            R(4) = gm_u32(R(3) + 4);
            if (CMPS(R(4), 0) == 0) gm_set_u32(R(3), R(29));
            else gm_set_u32(R(4) + TH_LINK_NEXT, R(29));
            R(0) = 0;
            gm_set_u32(R(29) + TH_LINK_PREV, R(4));
            R(3) = gm_u32(R(29) + TH_QUEUE);
            gm_set_u32(R(29) + TH_LINK_NEXT, R(0));
            gm_set_u32(R(3) + 4, R(29));
            R(3) = gm_u32(R(29) + TH_MUTEX);
            if (CMPS(R(3), 0) != 0) {
                R(3) = gm_u32(R(3) + MX_THREAD);
                chain_update(GM_PASS, 0x801B5C48u);
            }
        }
        resched_if(GM_PASS, 0x801B5C64u);
    }
    R(3) = R(31);
    CALL(0x801B5C6Cu, F_OS_RESTORE_INTERRUPTS);
    R(3) = R(30);
}

/* OSSleepThread(queue): the current thread waiting, sorted into the queue, rescheduled */
GM_HLE_VOID(OSSleepThread, GM_ARG(0), 8, gm_u32(OS_CURRENT_THREAD), TH_SIZE, SDA(SDA_RUN_QUEUE_HINT), 4) {
    I2_FN(0x801B5C90); uint32_t lr = ctx->lr; (void)lr;
    R(30) = R(3);
    CALL(0x801B5CACu, F_OS_DISABLE_INTERRUPTS);
    R(4) = LOWMEM;
    R(0) = TH_WAITING;
    R(4) = gm_u32(R(4) + OS_CURRENT_THREAD_OFF);
    R(31) = R(3);
    gm_set_u16(R(4) + TH_STATE, (uint16_t)R(0));
    gm_set_u32(R(4) + TH_QUEUE, R(30));
    sorted_insert(GM_PASS, 4, 30, 5, 3, 0);
    R(0) = 1;
    gm_set_u32(SDA(SDA_RUN_QUEUE_HINT), R(0));
    resched_if(GM_PASS, 0x801B5D60u);
    R(3) = R(31);
    CALL(0x801B5D68u, F_OS_RESTORE_INTERRUPTS);
}

/* fn_801B5D80 (OSWakeupThread(queue), by use): every thread on the queue made ready (an
   unsuspended one onto its run queue), rescheduled */
GM_HLE_VOID(fn_801B5D80, GM_ARG(0), 8, RUN_QUEUE, 256, SDA(SDA_RUN_QUEUE_HINT), 8) {
    I2_FN(0x801B5D80); uint32_t lr = ctx->lr; (void)lr;
    R(30) = R(3);
    CALL(0x801B5D9Cu, F_OS_DISABLE_INTERRUPTS);
    R(5) = RUN_QUEUE;
    R(31) = R(3);
    R(6) = 0;
    R(3) = 1;
    for (;;) {
        R(8) = gm_u32(R(30));
        if (CMPS(R(8), 0) == 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(8) + TH_LINK_NEXT);
        if (CMPS(R(4), 0) == 0) gm_set_u32(R(30) + 4, R(6));
        else gm_set_u32(R(4) + TH_LINK_PREV, R(6));
        gm_set_u32(R(30), R(4));
        gm_set_u16(R(8) + TH_STATE, (uint16_t)R(3));
        R(0) = gm_u32(R(8) + TH_SUSPEND);
        if (CMPS(R(0), 0) > 0) continue;
        R(0) = gm_u32(R(8) + TH_PRIORITY);
        R(0) = i2_rotl(R(0), 3) & 0xFFFFFFF8u;
        R(4) = R(5) + R(0);
        gm_set_u32(R(8) + TH_QUEUE, R(4));
        R(7) = gm_u32(R(4) + 4);
        if (CMPS(R(7), 0) == 0) gm_set_u32(R(4), R(8));
        else gm_set_u32(R(7) + TH_LINK_NEXT, R(8));
        gm_set_u32(R(8) + TH_LINK_PREV, R(7));
        gm_set_u32(R(8) + TH_LINK_NEXT, R(6));
        R(4) = gm_u32(R(8) + TH_QUEUE);
        gm_set_u32(R(4) + 4, R(8));
        R(0) = gm_u32(R(8) + TH_PRIORITY);
        R(4) = gm_u32(SDA(SDA_RUN_QUEUE_BITS));
        R(0) = SUBFC(R(0), TH_PRIO_MAX);
        R(0) = SLW(R(3), R(0));
        R(0) = R(4) | R(0);
        gm_set_u32(SDA(SDA_RUN_QUEUE_BITS), R(0));
        gm_set_u32(SDA(SDA_RUN_QUEUE_HINT), R(3));
    }
    resched_if(GM_PASS, 0x801B5E58u);
    R(3) = R(31);
    CALL(0x801B5E60u, F_OS_RESTORE_INTERRUPTS);
}

/* OSSetThreadPriority(thread, priority): FALSE outside 0-31; a new base priority carried up the
   chain of mutex owners, rescheduled; TRUE */
GM_HLE_INT(OSSetThreadPriority, GM_ARG(0), TH_SIZE, RUN_QUEUE, 256, SDA(SDA_RUN_QUEUE_HINT), 8) {
    I2_FN(0x801B5E80); uint32_t lr = ctx->lr; (void)lr;
    int c = CMPS(R(4), 0);
    R(30) = R(4);
    R(29) = R(3);
    if (c < 0 || CMPS(R(4), TH_PRIO_MAX) > 0) { R(3) = 0; return; }
    CALL(0x801B5EBCu, F_OS_DISABLE_INTERRUPTS);
    R(0) = gm_u32(R(29) + TH_BASE);
    R(31) = R(3);
    if (CMPS(R(0), R(30)) != 0) {
        gm_set_u32(R(29) + TH_BASE, R(30));
        for (;;) {
            R(0) = gm_u32(R(29) + TH_SUSPEND);
            if (CMPS(R(0), 0) > 0) break;
            eff_prio(GM_PASS, 29, 4, 3, 5, 0);
            R(0) = gm_u32(R(29) + TH_PRIORITY);
            if (CMPS(R(0), R(4)) == 0) break;
            R(3) = R(29);
            CALL(0x801B5F24u, F_SET_EFFECTIVE_PRIORITY);
            int z = CMPS(R(3), 0) == 0;
            R(29) = R(3);
            if (z) break;
            GM_LOOP();
        }
        resched_if(GM_PASS, 0x801B5F44u);
    }
    R(3) = R(31);
    CALL(0x801B5F4Cu, F_OS_RESTORE_INTERRUPTS);
    R(3) = 1;
}

/* ================================================================== UTF (the font's text) */
#define UTF_ANSI_TABLE          0x80333DC0u /* u16[32]: the code points of ANSI 0x80..0x9F */
#define UTF_SJIS_PAGES          0x8033F800u /* u16 *[256]: SJIS by code point, a page per 256 */

/* fn_801B63B0 (OSUTF8to32(utf8, *utf32), by use): one UTF-8 sequence decoded (overlong forms,
   bad continuation bytes and surrogates refused: NULL); the next byte returned */
GM_HLE_INT(fn_801B63B0, GM_ARG(1), 4) {
    R(6) = gm_u8(R(3));
    if (CMPS(R(6), 0) != 0) R(3) += 1;
    R(0) = REC(R(6) & 0x80u);
    if (R(0) == 0) R(7) = 0;
    else if (CMPU(R(0) = R(6) & 0xE0u, 0xC0u) == 0) { R(6) &= 0x1Fu; R(7) = 1; }
    else if (CMPU(R(0) = R(6) & 0xF0u, 0xE0u) == 0) { R(6) &= 0xFu; R(7) = 2; }
    else if (CMPU(R(0) = R(6) & 0xF8u, 0xF0u) == 0) { R(6) &= 0x7u; R(7) = 3; }
    else { R(3) = 0; return; }
    ctx->ctr = R(7);
    if (CMPU(R(7), 0) > 0) {
        for (;;) {
            R(5) = gm_u8(R(3));
            R(6) = i2_rotl(R(6), 6) & 0xFFFFFFC0u;
            R(3) += 1;
            R(0) = R(5) & 0xC0u;
            if (CMPU(R(0), 0x80u) != 0) { R(3) = 0; return; }
            R(0) = R(5) & 0x3Fu;
            R(6) |= R(0);
            if (--ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    if (CMPU(R(6), 0x7Fu) <= 0) { if (CMPS(R(7), 0) != 0) { R(3) = 0; return; } }
    else if (CMPU(R(6), 0x7FFu) <= 0) { if (CMPU(R(7), 1) != 0) { R(3) = 0; return; } }
    else if (CMPU(R(6), 0xFFFFu) <= 0) { if (CMPU(R(7), 2) != 0) { R(3) = 0; return; } }
    if (CMPU(R(6), 0xD800u) >= 0 && CMPU(R(6), 0xDFFFu) <= 0) { R(3) = 0; return; }
    gm_set_u32(R(4), R(6));
}

/* fn_801B64D0 (OSUTF16to32(utf16, *utf32), by use): a unit or a surrogate pair (a lone or
   reversed one: NULL); the next unit returned */
GM_HLE_INT(fn_801B64D0, GM_ARG(1), 4) {
    R(5) = gm_u16(R(3));
    if (CMPS(R(5), 0) != 0) R(3) += 2;
    if (CMPU(R(5), 0xD800u) < 0 || CMPU(R(5), 0xDFFFu) > 0) R(6) = R(5);
    else if (CMPU(R(5), 0xDBFFu) > 0) { R(3) = 0; return; }
    else {
        R(0) = gm_u16(R(3));
        R(3) += 2;
        if (CMPU(R(0), 0xDC00u) < 0 || CMPU(R(0), 0xDFFFu) > 0) { R(3) = 0; return; }
        R(6) = R(0) & 0x3FFu;
        R(6) = (i2_rotl(R(5), 10) & 0xFFC00u) | (R(6) & ~0xFFC00u);
        R(6) += 0x10000u;
    }
    gm_set_u32(R(4), R(6));
}

/* fn_801B6540 (OSUTF32toANSI(c), by use): Latin-1 as itself, 0x80-0x9F looked up in the ANSI
   table by code point; else 0 */
GM_HLE_INT(fn_801B6540, 0, 0) {
    if (CMPU(R(3), 0xFFu) > 0) { R(3) = 0; return; }
    if (CMPU(R(3), 0x80u) < 0 || CMPU(R(3), 0x9Fu) > 0) { R(3) &= 0xFFu; return; }
    if (CMPU(R(3), 0x152u) >= 0 && CMPU(R(3), 0x2122u) <= 0) {
        R(4) = UTF_ANSI_TABLE;
        R(0) = 32;
        R(5) = 0;
        ctx->ctr = R(0);
        for (;;) {
            R(0) = gm_u16(R(4));
            if (CMPU(R(3), R(0)) == 0) { R(0) = R(5) + 128; R(3) = R(0) & 0xFFu; return; }
            R(4) += 2;
            R(5) += 1;
            if (--ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    R(3) = 0;
}

/* OSUTF32toSJIS(c): the BMP's SJIS through the page table; else 0 */
GM_HLE_INT(OSUTF32toSJIS, 0, 0) {
    R(0) = 0x10000u;
    if (CMPU(R(3), R(0)) >= 0) { R(3) = 0; return; }
    R(4) = UTF_SJIS_PAGES;
    R(0) = i2_rotl(R(3), 26) & 0x3FCu;
    R(4) = gm_u32(R(4) + R(0));
    if (CMPS(R(4), 0) == 0) { R(3) = 0; return; }
    R(0) = i2_rotl(R(3), 1) & 0x1FEu;
    R(3) = gm_u16(R(4) + R(0));
}

/* ================================================================== IPC buffer and STM
   The IPC heap's bounds from the low memory (0x80003130/34), kept in the SDA. STM: the
   /dev/stm/immediate and /dev/stm/eventhook descriptors, the event hook (ioctl 0x1000 with its
   32-byte in/out buffers, __OSStateEventHandler on its reply), the reset and power callbacks
   (defaults __OSDefaultReset/PowerCallback), the dimming request (ioctl 0x5001) in use */
#define OS_IPC_BUFFER_LO        12592       /* 0x80003130 */
#define OS_IPC_BUFFER_HI        12596       /* 0x80003134 */
#define SDA_IPC_BUFFER_LO       (-24904)
#define SDA_IPC_BUFFER_HI       (-20336)
#define SDA_STM_RESET_CB        (-20300)
#define SDA_STM_POWER_CB        (-20304)
#define SDA_STM_VD_IN_USE       (-20308)
#define SDA_STM_EH_REGISTERED   (-20312)
#define SDA_STM_EH_FD           (-20316)
#define SDA_STM_IM_FD           (-20320)
#define SDA_STM_READY           (-20324)
#define SDA_STM_RESET_DOWN      (-20328)
#define F_OS_DEFAULT_RESET_CB   0x801B6BD0u
#define F_OS_DEFAULT_POWER_CB   0x801B6BE0u
#define F_OS_STATE_EVENT_HANDLER 0x801B6BF0u
#define F_STM_VD_REPLY          0x801B6BC0u
#define F_IOS_OPEN              0x80224C70u
#define F_IOS_IOCTL_ASYNC       0x80225500u
#define STM_EH_IN               0x8038F340u
#define STM_EH_OUT              0x8038F360u
#define STM_VD_IN               0x8038F3C0u
#define STM_VD_OUT              0x8038F3E0u
#define STM_PATH_IMMEDIATE      0x8033FC00u
#define STM_PATH_EVENTHOOK      0x8033FC14u
#define STM_IOCTL_EVENTHOOK     0x1000u
#define STM_IOCTL_VI_DIM        0x5001u

GM_HLE_INT(fn_801B6600, 0, 0) { R(3) = gm_u32(SDA(SDA_IPC_BUFFER_HI)); }   /* __OSGetIPCBufferHi */
GM_HLE_INT(fn_801B6610, 0, 0) { R(3) = gm_u32(SDA(SDA_IPC_BUFFER_LO)); }   /* __OSGetIPCBufferLo */
GM_HLE_VOID(__OSInitIPCBuffer, SDA(SDA_IPC_BUFFER_LO), 4, SDA(SDA_IPC_BUFFER_HI), 4) {
    R(3) = LOWMEM;
    R(0) = gm_u32(R(3) + OS_IPC_BUFFER_LO);
    gm_set_u32(SDA(SDA_IPC_BUFFER_LO), R(0));
    R(0) = gm_u32(R(3) + OS_IPC_BUFFER_HI);
    gm_set_u32(SDA(SDA_IPC_BUFFER_HI), R(0));
}

/* the event hook registered (once): ioctl 0x1000 on the eventhook descriptor, its reply to
   __OSStateEventHandler; registered = it was sent */
static void stm_register(GM_CTX, uint32_t ra_dis, uint32_t ra_ioctl, uint32_t ra_res, int rsave) {
    CALL(ra_dis, F_OS_DISABLE_INTERRUPTS);
    R(rsave) = R(3);
    R(5) = STM_EH_IN;
    R(7) = STM_EH_OUT;
    R(9) = F_OS_STATE_EVENT_HANDLER;
    R(3) = gm_u32(SDA(SDA_STM_EH_FD));
    R(4) = STM_IOCTL_EVENTHOOK;
    R(6) = 32;
    R(8) = 32;
    R(10) = 0;
    CALL(ra_ioctl, F_IOS_IOCTL_ASYNC);
    R(0) = CMPS(R(3), 0) == 0 ? 1 : 0;
    gm_set_u32(SDA(SDA_STM_EH_REGISTERED), R(0));
    R(3) = R(rsave);
    CALL(ra_res, F_OS_RESTORE_INTERRUPTS);
}

/* fn_801B6640 / fn_801B6730 (OSSetResetCallback / OSSetPowerCallback(cb), by use): the callback
   (NULL: the default) set, the event hook registered if it is not; the old one returned (NULL for
   the default) */
static void stm_set_cb(GM_CTX, uint32_t fn, int sda, uint32_t dflt) {
    uint32_t lr = ctx->lr; (void)lr;
    R(31) = R(3);
    CALL(fn + 0x20, F_OS_DISABLE_INTERRUPTS);
    int none = CMPS(R(31), 0) == 0;
    R(29) = gm_u32(SDA(sda));
    R(30) = R(3);
    if (!none) gm_set_u32(SDA(sda), R(31));
    else { R(3) = dflt; gm_set_u32(SDA(sda), R(3)); }
    R(0) = gm_u32(SDA(SDA_STM_EH_REGISTERED));
    if (CMPS(R(0), 0) == 0) stm_register(GM_PASS, fn + 0x54, fn + 0x88, fn + 0xAC, 31);
    R(3) = R(30);
    CALL(fn + 0xB4, F_OS_RESTORE_INTERRUPTS);
    R(3) = dflt;
    R(3) = CMPU(R(29), R(3)) == 0 ? 0 : R(29);
}
GM_HLE_INT(fn_801B6640, SDA(SDA_STM_RESET_DOWN), 32) {
    I2_FN(0x801B6640);
    stm_set_cb(GM_PASS, 0x801B6640u, SDA_STM_RESET_CB, F_OS_DEFAULT_RESET_CB);
}
GM_HLE_INT(fn_801B6730, SDA(SDA_STM_RESET_DOWN), 32) {
    I2_FN(0x801B6730);
    stm_set_cb(GM_PASS, 0x801B6730u, SDA_STM_POWER_CB, F_OS_DEFAULT_POWER_CB);
}

/* __OSInitSTM(): the default callbacks; once: both STM devices opened (FALSE when either fails)
   and the event hook registered; TRUE */
GM_HLE_INT(__OSInitSTM, SDA(SDA_STM_RESET_DOWN), 32) {
    I2_FN(0x801B6820); uint32_t lr = ctx->lr; (void)lr;
    R(4) = F_OS_DEFAULT_POWER_CB;
    R(3) = F_OS_DEFAULT_RESET_CB;
    R(31) = 0;
    R(0) = gm_u32(SDA(SDA_STM_READY));
    gm_set_u32(SDA(SDA_STM_POWER_CB), R(4));
    int ready = CMPS(R(0), 0) != 0;
    gm_set_u32(SDA(SDA_STM_RESET_CB), R(3));
    gm_set_u32(SDA(SDA_STM_RESET_DOWN), R(31));
    if (ready) { R(3) = 1; return; }
    R(3) = STM_PATH_IMMEDIATE;
    gm_set_u32(SDA(SDA_STM_VD_IN_USE), R(31));
    R(4) = 0;
    CALL(0x801B687Cu, F_IOS_OPEN);
    int c = CMPS(R(3), 0);
    gm_set_u32(SDA(SDA_STM_IM_FD), R(3));
    if (c < 0) { gm_set_u32(SDA(SDA_STM_READY), R(31)); R(3) = 0; return; }
    R(3) = STM_PATH_EVENTHOOK;
    R(4) = 0;
    CALL(0x801B68A4u, F_IOS_OPEN);
    c = CMPS(R(3), 0);
    gm_set_u32(SDA(SDA_STM_EH_FD), R(3));
    if (c < 0) { gm_set_u32(SDA(SDA_STM_READY), R(31)); R(3) = 0; return; }
    stm_register(GM_PASS, 0x801B68C0u, 0x801B68F4u, 0x801B6914u, 30);
    R(0) = 1;
    gm_set_u32(SDA(SDA_STM_READY), R(0));
    R(3) = 1;
}

/* fn_801B6A40 (__OSSetVIForceDimming(a, b, c), by use): -10 before STM is up, FALSE while a
   request is out; else the word a << 7 | b << 3 | c (then 0, 0, 0, 0, -1, 0xFFFF0000, 0) sent
   with ioctl 0x5001 on the immediate descriptor, its reply clearing the in-use flag; TRUE once
   sent, else the error */
GM_HLE_INT(fn_801B6A40, STM_VD_IN, 32, SDA(SDA_STM_VD_IN_USE), 4) {
    I2_FN(0x801B6A40); uint32_t lr = ctx->lr; (void)lr;
    R(31) = R(5);
    R(30) = R(4);
    R(29) = R(3);
    R(0) = gm_u32(SDA(SDA_STM_READY));
    if (CMPS(R(0), 0) == 0) { R(3) = 0xFFFFFFF6u; return; }
    CALL(0x801B6A7Cu, F_OS_DISABLE_INTERRUPTS);
    R(0) = gm_u32(SDA(SDA_STM_VD_IN_USE));
    if (CMPS(R(0), 0) != 0) {
        CALL(0x801B6A8Cu, F_OS_RESTORE_INTERRUPTS);
        R(3) = 0;
        return;
    }
    R(0) = 1;
    gm_set_u32(SDA(SDA_STM_VD_IN_USE), R(0));
    CALL(0x801B6AA0u, F_OS_RESTORE_INTERRUPTS);
    R(4) = i2_rotl(R(29), 7) & 0xFFFFFF80u;
    R(3) = 0x80390000u;
    R(5) = STM_VD_IN;
    R(0) = i2_rotl(R(30), 3) & 0xFFFFFFF8u;
    R(12) = 0;
    R(4) |= R(31);
    R(4) |= R(0);
    gm_set_u32(R(5), R(4));
    R(11) = 0xFFFFFFFFu;
    R(0) = 0xFFFF0000u;
    R(7) = STM_VD_OUT;
    R(9) = F_STM_VD_REPLY;
    R(3) = gm_u32(SDA(SDA_STM_IM_FD));
    gm_set_u32(R(5) + 4, R(12));
    R(4) = STM_IOCTL_VI_DIM;
    R(6) = 32;
    gm_set_u32(R(5) + 8, R(12));
    R(8) = 32;
    R(10) = 0;
    gm_set_u32(R(5) + 12, R(12));
    gm_set_u32(R(5) + 16, R(12));
    gm_set_u32(R(5) + 20, R(11));
    gm_set_u32(R(5) + 24, R(0));
    gm_set_u32(R(5) + 28, R(12));
    CALL(0x801B6B0Cu, F_IOS_IOCTL_ASYNC);
    if (CMPS(R(3), 0) == 0) R(3) = 1;
}

/* fn_801B6BC0 (the dimming request's reply, by use): no longer in use */
GM_HLE_INT(fn_801B6BC0, SDA(SDA_STM_VD_IN_USE), 4) {
    R(0) = 0;
    gm_set_u32(SDA(SDA_STM_VD_IN_USE), R(0));
    R(3) = 0;
}

/* ================================================================== the play record
   play_rec.dat kept up to date through NAND, one asynchronous step a callback: the record at
   0x8038F400 (a checksum, 31 words, the start time +96/+100), its alarm +128, the NAND file
   +176 and command block +316. The state (SDA -24896): 1 open, 2 read, 3 seek, 4 wait a
   minute, 5 write, 6 close, 7 done */
#define PR_RECORD               0x8038F400u
#define PR_TIME_HI              96
#define PR_TIME_LO              100
#define PR_ALARM                128
#define PR_FILE                 176
#define PR_BLOCK                316
#define PR_SIZE                 128
#define PR_PATH                 0x8033FCC8u
#define PR_JUMP_TABLE           0x8033FCF4u
#define SDA_PR_STATE            (-24896)
#define SDA_PR_GOT_TIME         (-20288)
#define SDA_PR_FAILED           (-20284)
#define SDA_PR_STOP             (-20280)
#define SDA_PR_STOPPED          (-20276)
#define SDA_PR_RETRY            (-20272)
#define SDA_PR_RESULT           (-20268)
#define SDA_PR_START_HI         (-20264)
#define SDA_PR_START_LO         (-20260)
#define OS_BUS_CLOCK            248         /* 0x800000F8 */
#define NAND_BUSY               (-3)
#define NAND_ECC_CRIT           (-10)       /* (by use: retried after a second) */
#define F_PLAY_RECORD_CB        0x801B6D60u
#define F_PLAY_RECORD_ALARM     0x801B6D50u
#define F_OS_CREATE_ALARM       0x801AB2E0u
#define F_OS_GET_TIME           0x801B5F80u
#define F_NAND_OPEN_ASYNC       0x801D96D0u
#define F_NAND_READ_ASYNC       0x801D8A60u
#define F_NAND_WRITE_ASYNC      0x801D8B50u
#define F_NAND_SEEK_ASYNC       0x801D8C70u
#define F_NAND_CLOSE_ASYNC      0x801D98C0u
#define F_NAND_CHECK_INIT       0x801DA860u /* (by use: 0 = NAND ready) */

/* fn_801B6D50 (the play record's alarm handler, by use): PlayRecordCallback(0, NULL) */
GM_HLE_VOID(fn_801B6D50, 0, 0) {
    R(3) = 0;
    R(4) = 0;
    GM_TAIL(F_PLAY_RECORD_CB, 0);
}

/* the retry: the alarm (re)made to call fn_801B6D50 in a second */
static void pr_retry(GM_CTX, uint32_t ra_create, uint32_t ra_set) {
    R(3) = R(31) + PR_ALARM;
    CALL(ra_create, F_OS_CREATE_ALARM);
    R(3) = LOWMEM;
    R(7) = F_PLAY_RECORD_ALARM;
    R(0) = gm_u32(R(3) + OS_BUS_CLOCK);
    R(3) = R(31) + PR_ALARM;
    R(5) = 0;
    R(6) = i2_rotl(R(0), 30) & 0x3FFFFFFFu;
    CALL(ra_set, F_OS_SET_ALARM);
}
static inline uint32_t mulhwu_(uint32_t a, uint32_t b) { return (uint32_t)(((uint64_t)a * b) >> 32); }

/* PlayRecordCallback(result, block): stopped: just noted; else the last step's result moves the
   state on (failures to 6 close or 7 done, NAND_ECC_CRIT retried in a second), then the next step
   is started (a busy NAND retried in a second, another failure closing the file) */
GM_HLE_VOID(PlayRecordCallback, PR_RECORD, 0x200, SDA(SDA_PR_GOT_TIME), 0x20, SDA(SDA_PR_STATE), 4) {
    I2_FN(0x801B6D60); uint32_t lr = ctx->lr; (void)lr;
    R(31) = PR_RECORD;
    R(30) = 0;
    R(0) = gm_u32(SDA(SDA_PR_STOP));
    gm_set_u32(SDA(SDA_PR_RESULT), R(3));
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1;
        gm_set_u32(SDA(SDA_PR_STOPPED), R(0));
        return;
    }
    R(0) = gm_u32(SDA(SDA_PR_RETRY));
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(SDA(SDA_PR_STATE));
        if (CMPU(R(0), 6) > 0) {
            R(3) = 7;
            R(0) = 1;
            gm_set_u32(SDA(SDA_PR_STATE), R(3));
            gm_set_u32(SDA(SDA_PR_FAILED), R(0));
            return;
        }
        R(4) = PR_JUMP_TABLE;
        R(0) = i2_rotl(R(0), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(4) + R(0));
        ctx->ctr = R(4);
        switch (ctx->ctr) {
        case 0x801B6DD0u:                                        /* 0: start */
            R(0) = 1;
            gm_set_u32(SDA(SDA_PR_STATE), R(0));
            break;
        case 0x801B6DDCu:                                        /* 1: opened */
            if (CMPS(R(3), NAND_ECC_CRIT) == 0) {
                R(0) = 1;
                gm_set_u32(SDA(SDA_PR_RETRY), R(0));
                pr_retry(GM_PASS, 0x801B6DF4u, 0x801B6E14u);
                return;
            }
            if (CMPS(R(3), 0) == 0) {
                R(0) = gm_u32(SDA(SDA_PR_GOT_TIME));
                R(0) = CMPS(R(0), 0) != 0 ? 4 : 2;
                gm_set_u32(SDA(SDA_PR_STATE), R(0));
                break;
            }
            R(3) = 1;
            R(0) = 7;
            gm_set_u32(SDA(SDA_PR_FAILED), R(3));
            gm_set_u32(SDA(SDA_PR_STATE), R(0));
            return;
        case 0x801B6E58u:                                        /* 2: read */
            if (CMPU(R(3), PR_SIZE) == 0) {
                R(4) = R(31);
                R(5) = 1;
                R(3) = gm_u32(R(4) + PR_TIME_HI);
                R(0) = 3;
                R(4) = gm_u32(R(4) + PR_TIME_LO);
                gm_set_u32(SDA(SDA_PR_GOT_TIME), R(5));
                gm_set_u32(SDA(SDA_PR_START_LO), R(4));
                gm_set_u32(SDA(SDA_PR_START_HI), R(3));
                gm_set_u32(SDA(SDA_PR_STATE), R(0));
            } else {
                R(3) = 1;
                R(0) = 6;
                gm_set_u32(SDA(SDA_PR_FAILED), R(3));
                gm_set_u32(SDA(SDA_PR_STATE), R(0));
            }
            break;
        case 0x801B6E9Cu:                                        /* 3: sought */
            if (CMPS(R(3), 0) == 0) {
                R(0) = 4;
                gm_set_u32(SDA(SDA_PR_STATE), R(0));
            } else {
                R(3) = 1;
                R(0) = 6;
                gm_set_u32(SDA(SDA_PR_FAILED), R(3));
                gm_set_u32(SDA(SDA_PR_STATE), R(0));
            }
            break;
        case 0x801B6EC4u:                                        /* 4: a minute passed */
            R(0) = 5;
            gm_set_u32(SDA(SDA_PR_STATE), R(0));
            break;
        case 0x801B6ED0u:                                        /* 5: written */
            if (CMPU(R(3), PR_SIZE) == 0) {
                /* closed once 300 seconds have passed since the start, else written again */
                CALL(0x801B6EDCu, F_OS_GET_TIME);
                R(5) = LOWMEM;
                R(8) = gm_u32(SDA(SDA_PR_START_LO));
                R(0) = gm_u32(R(5) + OS_BUS_CLOCK);
                R(5) = 300;
                R(9) = gm_u32(SDA(SDA_PR_START_HI));
                R(8) = SUBFC(R(8), R(4));
                R(7) = i2_rotl(R(0), 30) & 0x3FFFFFFFu;
                R(6) = 0;
                R(3) = SUBFE(R(9), R(3));
                R(4) = R(3) ^ 0x80000000u;
                R(0) = mulhwu_(R(7), R(5));
                R(3) = (uint32_t)((int32_t)R(6) * (int32_t)R(5));
                R(0) = R(0) + R(3);
                R(5) = (uint32_t)((int32_t)R(7) * 300);
                R(0) = R(0) ^ 0x80000000u;
                lt64(GM_PASS, 4, 3, R(8), R(5), R(4), R(0));
                R(0) = R(4) == 0 ? 3 : 6;
                gm_set_u32(SDA(SDA_PR_STATE), R(0));
            } else {
                R(3) = 1;
                R(0) = 6;
                gm_set_u32(SDA(SDA_PR_FAILED), R(3));
                gm_set_u32(SDA(SDA_PR_STATE), R(0));
            }
            break;
        case 0x801B6F58u:                                        /* 6: closed */
            R(0) = gm_u32(SDA(SDA_PR_FAILED));
            if (CMPS(R(0), 0) != 0) {
                R(0) = 7;
                gm_set_u32(SDA(SDA_PR_STATE), R(0));
                return;
            }
            if (CMPS(R(3), 0) == 0) {
                R(4) = R(31);
                R(0) = 1;
                R(3) = gm_u32(R(4) + PR_TIME_HI);
                R(4) = gm_u32(R(4) + PR_TIME_LO);
                gm_set_u32(SDA(SDA_PR_START_LO), R(4));
                gm_set_u32(SDA(SDA_PR_START_HI), R(3));
                gm_set_u32(SDA(SDA_PR_STATE), R(0));
                break;
            }
            R(3) = 7;
            R(0) = 1;
            gm_set_u32(SDA(SDA_PR_STATE), R(3));
            gm_set_u32(SDA(SDA_PR_FAILED), R(0));
            return;
        default: rt_fatal("801B6D60: jump table target %08X", ctx->ctr); return;
        }
    }
    /* the next step */
    R(0) = gm_u32(SDA(SDA_PR_STATE));
    R(29) = 0;
    gm_set_u32(SDA(SDA_PR_RETRY), R(29));
    int c = CMPS(R(0), 4), step;
    if (c == 0) step = 4;
    else if (c > 0) { c = CMPS(R(0), 6); step = c == 0 ? 6 : c > 0 ? 0 : 5; }
    else {
        c = CMPS(R(0), 2);
        if (c == 0) step = 2;
        else if (c > 0) step = 3;
        else step = CMPS(R(0), 1) >= 0 ? 1 : 0;
    }
    switch (step) {
    case 1:
        R(3) = PR_PATH;
        R(6) = F_PLAY_RECORD_CB;
        R(4) = R(31) + PR_FILE;
        R(7) = R(31) + PR_BLOCK;
        R(5) = 3;
        CALL(0x801B7020u, F_NAND_OPEN_ASYNC);
        R(30) = R(3);
        break;
    case 2:
        R(6) = F_PLAY_RECORD_CB;
        R(3) = R(31) + PR_FILE;
        R(4) = R(31);
        R(7) = R(31) + PR_BLOCK;
        R(5) = PR_SIZE;
        CALL(0x801B7044u, F_NAND_READ_ASYNC);
        R(30) = R(3);
        break;
    case 3:
        R(6) = F_PLAY_RECORD_CB;
        R(3) = R(31) + PR_FILE;
        R(7) = R(31) + PR_BLOCK;
        R(4) = 0;
        R(5) = 0;
        CALL(0x801B7068u, F_NAND_SEEK_ASYNC);
        R(30) = R(3);
        break;
    case 4:                                                      /* the alarm in 60 seconds */
        R(3) = R(31) + PR_ALARM;
        CALL(0x801B7078u, F_OS_CREATE_ALARM);
        R(3) = LOWMEM;
        R(0) = 60;
        R(3) = gm_u32(R(3) + OS_BUS_CLOCK);
        R(7) = F_PLAY_RECORD_ALARM;
        R(4) = (uint32_t)((int32_t)R(29) * (int32_t)R(0));
        R(5) = i2_rotl(R(3), 30) & 0x3FFFFFFFu;
        R(3) = R(31) + PR_ALARM;
        R(0) = mulhwu_(R(5), R(0));
        R(6) = (uint32_t)((int32_t)R(5) * 60);
        R(5) = R(0) + R(4);
        CALL(0x801B70A8u, F_OS_SET_ALARM);
        break;
    case 5:                                                      /* the time and the checksum, written */
        CALL(0x801B70B0u, F_OS_GET_TIME);
        R(5) = R(31);
        R(0) = 31;
        gm_set_u32(R(5) + PR_TIME_LO, R(4));
        R(6) = R(5) + 4;
        R(4) = 0;
        gm_set_u32(R(5) + PR_TIME_HI, R(3));
        ctx->ctr = R(0);
        for (;;) {
            R(0) = gm_u32(R(6));
            R(6) += 4;
            R(4) = R(4) + R(0);
            if (--ctx->ctr == 0) break;
            GM_LOOP();
        }
        R(6) = F_PLAY_RECORD_CB;
        gm_set_u32(R(31), R(4));
        R(3) = R(31) + PR_FILE;
        R(4) = R(31);
        R(7) = R(31) + PR_BLOCK;
        R(5) = PR_SIZE;
        CALL(0x801B7100u, F_NAND_WRITE_ASYNC);
        R(30) = R(3);
        break;
    case 6:
        R(4) = F_PLAY_RECORD_CB;
        R(3) = R(31) + PR_FILE;
        R(5) = R(31) + PR_BLOCK;
        CALL(0x801B711Cu, F_NAND_CLOSE_ASYNC);
        R(30) = R(3);
        break;
    }
    if (CMPS(R(30), 0) != 0) {
        if (CMPS(R(30), NAND_BUSY) == 0) {
            pr_retry(GM_PASS, 0x801B7138u, 0x801B7158u);
            R(0) = 1;
            gm_set_u32(SDA(SDA_PR_RETRY), R(0));
        } else {
            R(0) = gm_u32(SDA(SDA_PR_STATE));
            R(3) = 1;
            gm_set_u32(SDA(SDA_PR_FAILED), R(3));
            int close;
            c = CMPS(R(0), 4);
            if (c == 0) close = 0;
            else if (c > 0) close = CMPS(R(0), 6) < 0;
            else close = CMPS(R(0), 2) >= 0;
            if (close) {                                         /* the file open: closed */
                R(0) = 6;
                R(4) = F_PLAY_RECORD_CB;
                gm_set_u32(SDA(SDA_PR_STATE), R(0));
                R(3) = R(31) + PR_FILE;
                R(5) = R(31) + PR_BLOCK;
                CALL(0x801B71ACu, F_NAND_CLOSE_ASYNC);
                int busy = CMPS(R(3), NAND_BUSY) == 0;
                R(30) = R(3);
                if (busy) {
                    R(0) = 1;
                    gm_set_u32(SDA(SDA_PR_RETRY), R(0));
                    pr_retry(GM_PASS, 0x801B71C8u, 0x801B71E8u);
                }
            } else {
                R(0) = 7;
                gm_set_u32(SDA(SDA_PR_STATE), R(0));
            }
        }
    }
    gm_set_u32(SDA(SDA_PR_RESULT), R(30));
}

/* __OSStartPlayRecord(): with NAND ready, the state reset and the first step started */
GM_HLE_VOID(__OSStartPlayRecord, SDA(SDA_PR_GOT_TIME), 0x20, SDA(SDA_PR_STATE), 4) {
    I2_FN(0x801B7220); uint32_t lr = ctx->lr; (void)lr;
    CALL(0x801B7230u, F_NAND_CHECK_INIT);
    if (CMPS(R(3), 0) != 0) return;
    R(0) = 0;
    gm_set_u32(SDA(SDA_PR_STOP), R(0));
    R(3) = 0;
    R(4) = 0;
    gm_set_u32(SDA(SDA_PR_GOT_TIME), R(0));
    gm_set_u32(SDA(SDA_PR_STATE), R(0));
    gm_set_u32(SDA(SDA_PR_FAILED), R(0));
    gm_set_u32(SDA(SDA_PR_RETRY), R(0));
    gm_set_u32(SDA(SDA_PR_STOPPED), R(0));
    gm_set_u32(SDA(SDA_PR_RESULT), R(0));
    CALL(0x801B7264u, F_PLAY_RECORD_CB);
}

/* ================================================================== NWC24 (WiiConnect24) at boot
   __OSInitNet(): with an IOS above 4 other than 9: the shutdown hook registered and, when that
   worked, the scheduler suspended (failures reported); the RTC counter synchronised when nobody
   did yet */
#define F_OS_GET_IOS_REV        0x801A9E70u
#define F_NWC24_PREPARE_SHUTDOWN 0x801B7750u
#define F_NWC24_SUSPEND_SCHED   0x801B78B0u
#define F_NWC24_SYNC_RTC        0x801B7810u
#define F_NWC24_SET_RTC_COUNTER 0x801B7AE0u
#define F_NWC24_SHUTDOWN_FN     0x801B7A20u
#define F_IOS_CLOSE             0x80224E60u
#define F_IOS_IOCTL             0x80225640u
#define F_SC_GET_COUNTER_BIAS   0x801DD4B0u
#define F_DIV64U                0x802DCEC4u /* __div2u (by use) */
#define NET_STRINGS             0x8033FD38u
#define NWC24_PATH_KD_REQUEST   0x8033FDF8u /* the KD request device (by use) */
#define NWC24_PATH_KD_TIME      0x8033FE88u /* the KD time device (by use) */
#define NWC24_SHUTDOWN_INFO     0x8038F620u
#define NWC24_SUSPEND_OUT       0x8038F640u
#define NWC24_RTC_IN            0x8038F6A0u
#define NWC24_RTC_OUT           0x8038F6C0u
#define SDA_NWC24_KD_FD         (-24888)
#define SDA_NWC24_SHUTDOWN_STATE (-20256)
#define SDA_NWC24_RTC_SYNCED    (-20552)
#define NWC24_ERR_NOT_READY     (-42)
#define NWC24_ERR_NOMEM         (-29)
#define IOS_ENOMEM              (-6)

GM_HLE_VOID(__OSInitNet, 0, 0) {
    I2_FN(0x801B7690); uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr;
    R(3) = f + 8;
    R(31) = NET_STRINGS;
    CALL(0x801B76B0u, F_OS_GET_IOS_REV);
    R(0) = gm_u8(f + 9);
    if (CMPU(R(0), 4) <= 0) return;
    if (CMPU(R(0), 9) == 0) return;
    CALL(0x801B76CCu, F_NWC24_PREPARE_SHUTDOWN);
    int c = CMPS(R(3), 0);
    if (c != 0) {
        if (c < 0) {
            R(4) = R(3);
            R(3) = R(31);
            CRCLR6();
            CALL(0x801B76E8u, F_OS_REPORT);
        }
        CALL(0x801B76ECu, F_NWC24_SUSPEND_SCHED);
        if (CMPS(R(3), 0) < 0) {
            R(4) = R(3);
            R(3) = R(31) + 52;
            CRCLR6();
            CALL(0x801B7704u, F_OS_REPORT);
        }
    }
    R(0) = gm_u32(SDA(SDA_NWC24_RTC_SYNCED));
    if (CMPS(R(0), 0) != 0) return;
    R(3) = 0;
    CALL(0x801B7718u, F_NWC24_SYNC_RTC);
    if (CMPS(R(3), 0) == 0) return;
    R(4) = R(3);
    R(3) = R(31) + 104;
    CRCLR6();
    CALL(0x801B7730u, F_OS_REPORT);
}

/* the inline NWC24 IOS result: -6 (out of memory) as -29, another failure as -42, else 0 */
static uint32_t nwc24_open_err(GM_CTX) {
    if (CMPS(R(3), 0) >= 0) return 0;
    return CMPS(R(3), IOS_ENOMEM) == 0 ? (uint32_t)NWC24_ERR_NOMEM : (uint32_t)NWC24_ERR_NOT_READY;
}

/* NWC24iPrepareShutdown(): the shutdown function (fn_801B7A20, priority 110) registered, the KD
   request device opened when it is not; TRUE when it is, else the error */
GM_HLE_INT(NWC24iPrepareShutdown, NWC24_SHUTDOWN_INFO, 16, SDA(SDA_NWC24_KD_FD), 4, SDA(SDA_NWC24_SHUTDOWN_STATE), 4) {
    I2_FN(0x801B7750); uint32_t lr = ctx->lr; (void)lr;
    R(4) = 0x80390000u;
    R(5) = F_NWC24_SHUTDOWN_FN;
    R(3) = NWC24_SHUTDOWN_INFO;
    R(0) = 110;
    R(31) = 0;
    gm_set_u32(R(3), R(5));
    gm_set_u32(R(3) + 4, R(0));
    CALL(0x801B7784u, F_OS_REGISTER_SHUTDOWN);
    R(0) = gm_u32(SDA(SDA_NWC24_KD_FD));
    if (CMPS(R(0), 0) < 0) {
        R(0) = SDA(SDA_NWC24_KD_FD);
        R(3) = NWC24_PATH_KD_REQUEST;
        if (CMPS(R(0), 0) == 0) R(31) = 0xFFFFFFFDu;       /* (the descriptor's address: never 0) */
        else {
            R(4) = 1;
            CALL(0x801B77B4u, F_IOS_OPEN);
            R(31) = nwc24_open_err(GM_PASS);
            gm_set_u32(SDA(SDA_NWC24_KD_FD), R(3));
        }
    }
    int z = CMPS(R(31), 0) == 0;
    R(0) = 5;
    gm_set_u32(SDA(SDA_NWC24_SHUTDOWN_STATE), R(0));
    if (z) R(31) = 1;
    R(3) = R(31);
}

/* NWC24iSynchronizeRtcCounter(force): once the system config is read (-1 when it failed), the
   RTC counter set to the seconds since boot less the config's counter bias */
GM_HLE_INT(NWC24iSynchronizeRtcCounter, 0, 0) {
    I2_FN(0x801B7810); uint32_t lr = ctx->lr; (void)lr;
    R(30) = R(3);
    for (;;) {
        CALL(0x801B782Cu, F_SC_CHECK_STATUS);
        if (CMPU(R(3), 2) == 0) { R(3) = 0xFFFFFFFFu; break; }
        if (CMPS(R(3), 0) == 0) {
            CALL(0x801B7848u, F_SC_GET_COUNTER_BIAS);
            R(31) = R(3);
            CALL(0x801B7850u, F_OS_GET_TIME);
            R(6) = LOWMEM;
            R(5) = 0;
            R(0) = gm_u32(R(6) + OS_BUS_CLOCK);
            R(6) = i2_rotl(R(0), 30) & 0x3FFFFFFFu;
            CALL(0x801B7864u, F_DIV64U);
            R(31) = SUBFC(R(31), R(4));
            R(3) = 0;
            break;
        }
        GM_LOOP();
    }
    if (CMPS(R(3), 0) != 0) return;
    R(0) = (uint32_t)-(int32_t)R(30);
    R(3) = R(31);
    R(0) = R(0) | R(30);
    R(4) = i2_rotl(R(0), 1) & 1u;
    CALL(0x801B788Cu, F_NWC24_SET_RTC_COUNTER);
}

/* the inline NWC24 ioctl on a descriptor opened for it, then closed (the close's failure kept
   only when there was none): r31 the result */
static void nwc24_ioctl(GM_CTX, uint32_t ra_ioctl, uint32_t ra_close, uint32_t out) {
    CALL(ra_ioctl, F_IOS_IOCTL);
    R(31) = CMPS(R(3), 0) < 0 ? (uint32_t)NWC24_ERR_NOT_READY : 0;
    if (CMPS(R(31), 0) >= 0) { R(3) = 0x80390000u; R(31) = gm_u32(out); }
    R(3) = R(30);
    CALL(ra_close, F_IOS_CLOSE);
    R(0) = CMPS(R(3), 0) < 0 ? (uint32_t)NWC24_ERR_NOT_READY : 0;
}

/* NWC24SuspendScheduler(): from a thread only (-1); KD request ioctl 1 (suspend); the
   scheduler's old count or the error */
GM_HLE_INT(NWC24SuspendScheduler, NWC24_SUSPEND_OUT, 32) {
    I2_FN(0x801B78B0); uint32_t lr = ctx->lr; (void)lr;
    CALL(0x801B78C8u, F_OS_GET_CUR_THREAD);
    R(3) = CMPS(R(3), 0) == 0 ? 0xFFFFFFFFu : 0;
    if (CMPS(R(3), 0) < 0) return;
    R(3) = NWC24_PATH_KD_REQUEST;
    R(4) = 0;
    CALL(0x801B78F8u, F_IOS_OPEN);
    int c = CMPS(R(3), 0);
    R(30) = R(3);
    R(31) = c >= 0 ? 0 : CMPS(R(3), IOS_ENOMEM) == 0 ? (uint32_t)NWC24_ERR_NOMEM : (uint32_t)NWC24_ERR_NOT_READY;
    if (CMPS(R(31), 0) >= 0) {
        R(7) = NWC24_SUSPEND_OUT;
        R(3) = R(30);
        R(4) = 1;
        R(5) = 0;
        R(6) = 0;
        R(8) = 32;
        nwc24_ioctl(GM_PASS, 0x801B7948u, 0x801B7974u, NWC24_SUSPEND_OUT);
        if (CMPS(R(0), 0) < 0) R(31) = R(0);
    }
    R(3) = R(31);
}

/* fn_801B7AE0 (NWC24iSetRtcCounter(counter, flag), by use): from a thread only (-1); KD time
   ioctl 23 with the two words; its result or the error */
GM_HLE_INT(fn_801B7AE0, NWC24_RTC_IN, 64) {
    I2_FN(0x801B7AE0); uint32_t lr = ctx->lr; (void)lr;
    R(29) = R(4);
    R(28) = R(3);
    CALL(0x801B7B08u, F_OS_GET_CUR_THREAD);
    R(3) = CMPS(R(3), 0) == 0 ? 0xFFFFFFFFu : 0;
    if (CMPS(R(3), 0) < 0) return;
    R(3) = NWC24_PATH_KD_TIME;
    R(4) = 0;
    CALL(0x801B7B38u, F_IOS_OPEN);
    int c = CMPS(R(3), 0);
    R(30) = R(3);
    R(31) = c >= 0 ? 0 : CMPS(R(3), IOS_ENOMEM) == 0 ? (uint32_t)NWC24_ERR_NOMEM : (uint32_t)NWC24_ERR_NOT_READY;
    if (CMPS(R(31), 0) >= 0) {
        R(3) = 0x80390000u;
        R(7) = 0x80390000u;
        R(5) = NWC24_RTC_IN;
        gm_set_u32(R(5), R(28));
        R(3) = R(30);
        R(7) = NWC24_RTC_OUT;
        gm_set_u32(R(5) + 4, R(29));
        R(4) = 23;
        R(6) = 32;
        R(8) = 32;
        CALL(0x801B7B94u, F_IOS_IOCTL);
        R(31) = CMPS(R(3), 0) < 0 ? (uint32_t)NWC24_ERR_NOT_READY : 0;
        if (CMPS(R(31), 0) >= 0) { R(3) = 0x80390000u; R(31) = gm_u32(NWC24_RTC_OUT); }
        R(3) = R(30);
        CALL(0x801B7BC0u, F_IOS_CLOSE);
        R(0) = CMPS(R(3), 0) < 0 ? (uint32_t)NWC24_ERR_NOT_READY : 0;
        if (CMPS(R(31), 0) >= 0) R(31) = R(0);
    }
    R(3) = R(31);
}

/* ================================================================== start-up and exit */
#define CTORS                   0x802ED9E0u /* _ctors (by use) */
#define DTORS                   0x802EDCC0u /* _dtors (by use) */

/* __init_user(): __init_cpp */
GM_HLE_VOID(__init_user, 0, 0) {
    I2_FN(0x801B8970); uint32_t lr = ctx->lr; (void)lr;
    CALL(0x801B8980u, 0x801B8990u);
}
/* __init_cpp(): the static constructors, in order, to the NULL */
GM_HLE_VOID(__init_cpp, 0, 0) {
    I2_FN(0x801B8990); uint32_t lr = ctx->lr; (void)lr;
    R(31) = CTORS;
    for (;;) {
        R(12) = gm_u32(R(31));
        if (CMPS(R(12), 0) == 0) break;
        GM_LOOP();
        ctx->ctr = R(12);
        CALL(0x801B89B4u, ctx->ctr);
        R(31) += 4;
    }
}
/* exit(): the destructors, then PPCHalt */
GM_HLE_VOID(exit, 0, 0) {
    I2_FN(0x801B89E0); uint32_t lr = ctx->lr; (void)lr;
    R(31) = DTORS;
    for (;;) {
        R(12) = gm_u32(R(31));
        if (CMPS(R(12), 0) == 0) break;
        GM_LOOP();
        ctx->ctr = R(12);
        CALL(0x801B8A04u, ctx->ctr);
        R(31) += 4;
    }
    CALL(0x801B8A18u, F_PPC_HALT);
}

/* ================================================================== play time (the ticket's limits)
   Both make a 32-byte aligned frame (stwux: its size computed at run time), so they keep the
   PowerPC code's own frame, saves and restores instead of GM_FN / GM_NV_KEEP */
#define F_ES_GET_TIME_LIMITS    0x801D6780u /* (by use: the ticket's limits, or their count) */
#define F_ESP_INIT_LIB          0x801D6230u
#define F_ESP_CLOSE_LIB         0x801D6290u
#define F_ESP_GET_TICKET_VIEW   0x801D64A0u
#define F_OS_PLAY_TIME_EXPIRED  0x801B8250u
#define F_OS_GET_PLAY_TIME      0x801B82F0u
#define ES_NO_TICKET            (-1017)
#define TV_LIMITS               152         /* the ticket view's limits: 8 (type, value) pairs */
#define TV_SIZE                 216
#define LIMIT_TIME              1           /* minutes */
#define LIMIT_LAUNCHES          4
#define PT_ALARM                0x8038F6E0u
#define PT_PANIC_FILE           0x8033FED4u
#define PT_PANIC_LINE           737
#define PT_REPORT               0x8033FEE4u
#define SDA_PT_PANIC_FMT        (-24880)
#define SDA_PT_START_LO         (-20220)
#define SDA_PT_START_HI         (-20224)
#define SDA_PT_EXPIRED          (-20232)
#define SDA_PT_ENABLED          (-20236)

/* the aligned frame: r12 the caller's sp, r1 = (sp & ~31) + size (subfic: CA), the back chain;
   r0 = LR */
static void pt_frame(GM_CTX, uint32_t neg) {
    R(11) = R(1) & 0x1Fu;
    R(12) = R(1);
    R(11) = SUBFC(R(11), neg);
    uint32_t ea = R(1) + R(11);
    gm_set_u32(ea, R(1));
    R(1) = ea;
    R(0) = ctx->lr;
}

/* __OSGetPlayTime(ticket view, *type, *remaining): the view copied when it is not 32-aligned;
   the ticket's limits read (with their used amounts when there are any); a time limit: type 1,
   the minutes left (0 when used up); else the last limit: 4 launches (the count left as above),
   another type 9, none 0 with -1 left */
GM_HLE_INT(__OSGetPlayTime, GM_ARG(1), 4, GM_ARG(2), 4) {
    pt_frame(GM_PASS, 0xFFFFFE80u);
    gm_set_u32(R(12) + 4, R(0));
    R(0) = REC(R(3) & 0x1Fu);
    int aligned = R(0) == 0;
    R(0) = 0;
    gm_set_u32(R(12) - 4, R(31));
    R(31) = R(5);
    gm_set_u32(R(12) - 8, R(30));
    R(30) = 0;
    gm_set_u32(R(12) - 12, R(29));
    R(29) = R(4);
    gm_set_u32(R(12) - 16, R(28));
    R(28) = R(3);
    gm_set_u32(R(1) + 32, R(0));
    if (!aligned) {
        R(4) = R(28);
        R(3) = R(1) + 128;
        R(5) = TV_SIZE;
        CALL(0x801B8348u, F_MEMCPY);
        R(28) = R(1) + 128;
    }
    R(3) = gm_u32(R(28) + 4);
    R(6) = R(1) + 32;
    R(4) = gm_u32(R(28) + 8);
    R(5) = 0;
    CALL(0x801B8360u, F_ES_GET_TIME_LIMITS);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(1) + 32);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(28) + 4);
            R(5) = R(1) + 64;
            R(4) = gm_u32(R(28) + 8);
            R(6) = R(1) + 32;
            CALL(0x801B8390u, F_ES_GET_TIME_LIMITS);
            CMPS(R(3), 0);
        }
    }
    if (CMPS(R(3), 0) != 0) goto done;
    R(0) = 8;
    R(5) = 0;
    R(4) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(6) = R(28) + R(4);
        R(0) = gm_u32(R(6) + TV_LIMITS);
        if (CMPU(R(0), LIMIT_TIME) == 0) {
            R(0) = 1;
            gm_set_u32(R(29), R(0));
            R(0) = gm_u32(R(1) + 32);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u32(R(6) + TV_LIMITS + 4);
                gm_set_u32(R(31), R(0));
                goto done;
            }
            R(5) = R(1) + 64;
            R(0) = gm_u32(R(6) + TV_LIMITS + 4);
            R(4) = R(5) + R(4);
            R(4) = gm_u32(R(4) + 4);
            if (CMPU(R(4), R(0)) < 0) R(0) = R(0) - R(4);
            else R(0) = 0;
            gm_set_u32(R(31), R(0));
            goto done;
        }
        if (CMPS(R(0), 0) != 0) R(30) = R(5) + 1;
        R(5) += 1;
        R(4) += 8;
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
    if (CMPS(R(30), 0) == 0) {
        R(0) = 0;
        gm_set_u32(R(29), R(0));
        R(0) = 0xFFFFFFFFu;
        gm_set_u32(R(31), R(0));
        goto done;
    }
    R(30) -= 1;
    R(6) = i2_rotl(R(30), 3) & 0xFFFFFFF8u;
    R(4) = R(28) + R(6);
    R(0) = gm_u32(R(4) + TV_LIMITS);
    if (CMPU(R(0), LIMIT_LAUNCHES) == 0) {
        R(0) = 4;
        gm_set_u32(R(29), R(0));
        R(5) = gm_u32(R(4) + TV_LIMITS + 4);
        gm_set_u32(R(31), R(5));
        R(0) = gm_u32(R(1) + 32);
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(1) + 64;
            R(4) = R(0) + R(6);
            R(0) = gm_u32(R(4) + 4);
            R(0) = R(5) - R(0);
            gm_set_u32(R(31), R(0));
        }
    } else {
        R(0) = 9;
        gm_set_u32(R(29), R(0));
    }
done:
    R(10) = gm_u32(R(1));
    R(0) = gm_u32(R(10) + 4);
    R(31) = gm_u32(R(10) - 4);
    R(30) = gm_u32(R(10) - 8);
    R(29) = gm_u32(R(10) - 12);
    R(28) = gm_u32(R(10) - 16);
    ctx->lr = R(0);
    R(1) = R(10);
}

/* __OSInitPlayTime(): the play-time state cleared (enabled); with ES up and the title's ticket
   read: a time limit (a panic when none is left) sets the expiry alarm (__OSPlayTimeAlarmExpired)
   to fire in (left + 20) seconds, its start time kept, reported; ES closed */
GM_HLE_VOID(__OSInitPlayTime, SDA(SDA_PT_ENABLED), 20, PT_ALARM, 48) {
    pt_frame(GM_PASS, 0xFFFFFEC0u);
    R(3) = 0;
    gm_set_u32(R(12) + 4, R(0));
    R(0) = 1;
    gm_set_u32(R(12) - 4, R(31));
    gm_set_u32(SDA(SDA_PT_START_LO), R(3));
    gm_set_u32(SDA(SDA_PT_START_HI), R(3));
    gm_set_u32(SDA(SDA_PT_EXPIRED), R(3));
    gm_set_u32(SDA(SDA_PT_ENABLED), R(0));
    CALL(0x801B84F8u, F_ESP_INIT_LIB);
    if (CMPS(R(3), 0) == 0) {
        R(4) = R(1) + 64;
        R(3) = 0;
        CALL(0x801B8510u, F_ESP_GET_TICKET_VIEW);
        if (CMPS(R(3), ES_NO_TICKET) != 0 && CMPS(R(3), 0) == 0) {
            R(3) = R(1) + 64;
            R(4) = R(1) + 32;
            R(5) = R(1) + 36;
            CALL(0x801B8534u, F_OS_GET_PLAY_TIME);
        }
        if (CMPS(R(3), 0) != 0) CMPS(R(3), ES_NO_TICKET);
        else {
            R(0) = gm_u32(R(1) + 32);
            if (CMPS(R(0), 0) != 0 && CMPS(R(0), LIMIT_TIME) == 0) {
                R(0) = gm_u32(R(1) + 36);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = PT_PANIC_FILE;
                    R(4) = PT_PANIC_LINE;
                    R(5) = SDA(SDA_PT_PANIC_FMT);
                    CRCLR6();
                    CALL(0x801B8580u, F_OS_PANIC);
                }
                R(31) = 0x80390000u;
                R(3) = PT_ALARM;
                CALL(0x801B858Cu, F_OS_CREATE_ALARM);
                R(3) = LOWMEM;
                R(7) = 0x801C0000u;
                R(0) = gm_u32(R(3) + OS_BUS_CLOCK);
                R(4) = 20;
                R(5) = gm_u32(R(1) + 36);
                R(9) = 0;
                R(6) = i2_rotl(R(0), 30) & 0x3FFFFFFFu;
                R(3) = PT_ALARM;
                R(8) = ADDC(R(5), R(4));
                R(7) = F_OS_PLAY_TIME_EXPIRED;
                R(0) = ADDE(R(9), R(9));
                R(5) = (uint32_t)((int32_t)R(0) * (int32_t)R(6));
                R(4) = mulhwu_(R(8), R(6));
                R(0) = (uint32_t)((int32_t)R(8) * (int32_t)R(9));
                R(4) = R(4) + R(5);
                R(6) = (uint32_t)((int32_t)R(8) * (int32_t)R(6));
                R(5) = R(4) + R(0);
                CALL(0x801B85D4u, F_OS_SET_ALARM);
                R(4) = PT_ALARM;
                R(3) = 0x80340000u;
                R(0) = gm_u32(R(4) + 8);
                R(3) = PT_REPORT;
                R(4) = gm_u32(R(4) + 12);
                gm_set_u32(SDA(SDA_PT_START_LO), R(4));
                R(4) = gm_u32(R(1) + 36);
                gm_set_u32(SDA(SDA_PT_START_HI), R(0));
                CRCLR6();
                CALL(0x801B85FCu, F_OS_REPORT);
            }
        }
    }
    CALL(0x801B8600u, F_ESP_CLOSE_LIB);
    R(10) = gm_u32(R(1));
    R(0) = gm_u32(R(10) + 4);
    R(31) = gm_u32(R(10) - 4);
    ctx->lr = R(0);
    R(1) = R(10);
}

/* ================================================================== exec parameters
   __OSGetExecParams(params): the 28 bytes the loader left (0x800030F0 points at them) copied, or
   a 0 first word when there are none (a pointer below 0x80000000) */
#define OS_EXEC_PARAMS          12528       /* 0x800030F0 */
#define EXEC_PARAMS_SIZE        28
GM_HLE_VOID(__OSGetExecParams, GM_ARG(0), EXEC_PARAMS_SIZE) {
    R(5) = LOWMEM;
    R(4) = gm_u32(R(5) + OS_EXEC_PARAMS);
    if (CMPU(R(4), R(5)) >= 0) {
        R(5) = EXEC_PARAMS_SIZE;
        GM_TAIL(F_MEMCPY, 0);
        return;
    }
    R(0) = 0;
    gm_set_u32(R(3), R(0));
}
