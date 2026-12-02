/* gm_os.c - the Revolution SDK's OS functions that stay as they are under the native platform
 * (track A, docs/NATIVE_ROADMAP.md: the layers being replaced - alarms, the idle loop, the
 * scheduler - are not decompiled; these small ones are kept and made readable):
 *   - the arenas: OSGet/SetMEM1ArenaHi/Lo, MEM2, the default (MEM1) arena, OSAllocFromMEM1ArenaLo
 *   - the time base: OSGetTime, OSGetTick
 *   - small getters: OSGetCurrentThread, OSGetStackPointer, OSGetThreadPriority,
 *     OSIsThreadTerminated, OSGetPhysicalMem2Size, OSGetConsoleSimulatedMem1/2Size
 *   - initialisers: OSInitThreadQueue, OSCreateAlarm, OSSet/GetAlarmUserData
 *   - OSCalcCRC32
 *   - __OSGetSystemTime, __OSTimeToSystemTime, OSTicksToCalendarTime (by the converter)
 * Register-exact (RT_GM_VERIFY=<names> RT_GM_VERIFY_REGS=1): every register, CR0 and CTR are
 * left as the PowerPC code leaves them - the registers are the variables (R(n)), loops poll as
 * the PowerPC loops branch back (GM_LOOP), and OSGetTime reads the time base as often.
 * USA rev 2 main.dol addresses. */
#include "gm.h"
#include "gm_nv.h"
#define R(n) ctx->r[n]

/* ---- small data (r13 + n) */
#define SDA_ARENA_LO_MEM1  (-24960)       /* __OSArenaLo (the default arena is MEM1's) */
#define SDA_ARENA_LO_MEM2  (-24956)       /* s_mem2ArenaLo */
#define SDA_ARENA_HI_MEM1  (-20456)       /* __OSArenaHi */
#define SDA_ARENA_HI_MEM2  (-20452)       /* s_mem2ArenaHi */
/* ---- OS globals (lowmem) */
#define OS_CURRENT_THREAD          0x800000E4u   /* OSThread * running */
#define OS_SIMULATED_MEM1_SIZE     0x80003104u
#define OS_PHYSICAL_MEM2_SIZE      0x80003118u
#define OS_SIMULATED_MEM2_SIZE     0x8000311Cu
#define OS_LOWMEM_BASE             0x80000000u   /* (the code forms these as base + offset) */
/* ---- OSThread */
#define THREAD_STATE     0x2C8            /* u16 */
#define THREAD_PRIORITY  0x2D4            /* s32 effective priority */
#define THREAD_STATE_NONE      0          /* (never created) */
#define THREAD_STATE_MORIBUND  8          /* (exited, waiting to be joined) */
/* ---- OSThreadQueue */
#define TQUEUE_HEAD      0x0
#define TQUEUE_TAIL      0x4
/* ---- OSAlarm (rt_osalarm.c has the rest) */
#define ALARM_HANDLER    0x00
#define ALARM_TAG        0x04
#define ALARM_USER_DATA  0x28
/* ---- OSCalcCRC32: the reflected CRC-32 (0xEDB88320) a nibble at a time, from a 16-word table */
#define CRC_NIBBLE_TABLE 0x802F6A90u      /* (lis 0x802F, addi 27280) */
#define CRC_INIT         0xFFFFFFFFu

/* ================================================================== the arenas
   OSGet/Set...ArenaHi/Lo: one load / store each; the plain OSGetArenaHi/Lo are MEM1's. */
static void arena_get(GM_CTX, int32_t sda) { R(3) = gm_u32(R(13) + (uint32_t)sda); }
static void arena_set(GM_CTX, int32_t sda) { gm_set_u32(R(13) + (uint32_t)sda, R(3)); }

/* OSAllocFromMEM1ArenaLo(size, align): the low end of MEM1's arena rounded up to align is the
   block; the new low end is (block + size) rounded up to align. As compiled: mask = ~(align - 1)
   (nor), block = (arenaLo + align - 1) & mask, new low end = (block + size + align - 1) & mask. */
static void OSAllocFromMEM1ArenaLo(GM_CTX) {
    uint32_t size = R(3), align = R(4);
    R(0) = gm_u32(R(13) + (uint32_t)SDA_ARENA_LO_MEM1);
    R(5) = align - 1;
    R(6) = ~(R(5) | R(5));                                 /* mask */
    R(5) = align + R(0);
    R(0) = R(5) - 1;
    R(0) = R(6) & R(0);                                    /* the block */
    R(3) = R(0) + size;
    R(4) = R(3) + align;
    R(3) = R(0);
    R(0) = R(4) - 1;
    R(0) = R(6) & R(0);                                    /* the new low end */
    gm_set_u32(R(13) + (uint32_t)SDA_ARENA_LO_MEM1, R(0));
}

/* ================================================================== the time base
   OSGetTime(): the 64-bit time base read as upper, lower, upper again until both uppers agree
   (r3:r4; r5 the second upper read); OSGetTick(): its lower word. */
static void OSGetTime(GM_CTX) {
    for (;;) {
        R(3) = (uint32_t)(ppc_timebase() >> 32);
        R(4) = (uint32_t)ppc_timebase();
        R(5) = (uint32_t)(ppc_timebase() >> 32);
        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(5));
        if (R(3) == R(5)) return;
        GM_LOOP();
    }
}
static void OSGetTick(GM_CTX) { R(3) = (uint32_t)ppc_timebase(); }

/* ================================================================== small getters */
static void OSGetCurrentThread(GM_CTX) { R(3) = OS_LOWMEM_BASE; R(3) = gm_u32(OS_CURRENT_THREAD); }
static void OSGetStackPointer(GM_CTX) { R(3) = R(1); }
static void OSGetThreadPriority(GM_CTX) { R(3) = gm_u32(R(3) + THREAD_PRIORITY); }
static void lowmem_get(GM_CTX, uint32_t addr) { R(3) = OS_LOWMEM_BASE; R(3) = gm_u32(addr); }

/* OSIsThreadTerminated(thread): moribund or never created. As compiled: r3 = 1, the two
   compares (cmplwi state, 8; cmpwi state, 0), r3 = 0 if neither, then r3 = (r3 | -r3) >> 31 */
static void OSIsThreadTerminated(GM_CTX) {
    R(0) = gm_u16(R(3) + THREAD_STATE);
    R(3) = 1;
    cr_cmp_u(ctx, 0, R(0), THREAD_STATE_MORIBUND);
    if (R(0) != THREAD_STATE_MORIBUND) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), THREAD_STATE_NONE);
        if (R(0) != THREAD_STATE_NONE) R(3) = 0;
    }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = R(0) >> 31;
}

/* ================================================================== initialisers */
static void OSInitThreadQueue(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + TQUEUE_TAIL, R(0));
    gm_set_u32(R(3) + TQUEUE_HEAD, R(0));
}
static void OSCreateAlarm(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + ALARM_HANDLER, R(0));
    gm_set_u32(R(3) + ALARM_TAG, R(0));
}
static void OSSetAlarmUserData(GM_CTX) { gm_set_u32(R(3) + ALARM_USER_DATA, R(4)); }
static void OSGetAlarmUserData(GM_CTX) { R(3) = gm_u32(R(3) + ALARM_USER_DATA); }

/* ================================================================== OSCalcCRC32(data, length)
   One byte, as the compiled steps leave the registers: r9 the byte, r5 its high nibble, r6 the
   crc's shifted partial, r0 the last table word, r8 the crc. */
static void crc_byte(GM_CTX, uint32_t byte) {
    R(9) = byte;
    R(6) = R(8) >> 4;
    R(0) = R(8) ^ R(9);
    R(5) = R(9) >> 4;
    R(0) = (R(0) & 0xF) << 2;
    R(0) = gm_u32(R(7) + R(0));
    R(6) = R(6) ^ R(0);
    R(0) = R(6) ^ R(5);
    R(0) = (R(0) & 0xF) << 2;
    R(6) = R(6) >> 4;
    R(0) = gm_u32(R(7) + R(0));
    R(8) = R(6) ^ R(0);
}
static void OSCalcCRC32(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(7) = CRC_NIBBLE_TABLE;
    R(8) = CRC_INIT;
    if (R(4) != 0) {
        R(0) = R(4) >> 2;                                  /* whole words (unrolled four bytes a pass) */
        CR0(ctx, R(0));
        ctx->ctr = R(0);
        int bytes = 1;
        if (R(0) != 0) {
            for (;;) {
                for (int i = 0; i < 4; i++) crc_byte(GM_PASS, gm_u8(R(3) + (uint32_t)i));
                R(3) += 4;
                if (--ctx->ctr == 0) break;
                GM_LOOP();
            }
            R(4) = R(4) & 3;
            CR0(ctx, R(4));
            bytes = R(4) != 0;
        }
        if (bytes) {                                       /* the rest, a byte a pass */
            ctx->ctr = R(4);
            for (;;) {
                crc_byte(GM_PASS, gm_u8(R(3)));
                R(3) += 1;
                if (--ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    R(3) = ~(R(8) | R(8));
}

static void os_selftest(GM_CTX);       /* (below: the self-test) */


/* ================================================================== system time and the calendar
   (by the converter, tools/gm_conv.py: the PowerPC registers as variables, the prologue replayed
   by GM_FN, guest calls as GM_CALLV with their return addresses; named here)

   __OSGetSystemTime(): interrupts off, OSGetTime() + the OS_SYSTEM_TIME offset (r3:r4),
   interrupts restored. __OSTimeToSystemTime(t): t + OS_SYSTEM_TIME, the same way.

   OSTicksToCalendarTime(ticks (r3:r4), OSCalendarTime *td (r5)): the timer clock is the bus
   clock / 4 (OS_BUS_CLOCK); ticks within the second -> msec (td+0x20) and usec (td+0x24)
   through 64-bit __div2i / __mod2i; whole seconds -> days and the second of the day (86400 =
   0x10000 + 20864; a negative remainder is moved up a day); the day -> weekday ((days + 6) % 7,
   a multiply by 0x92492493), year (a guess at days / 365, stepped back while the year's first
   day is past it), month and day of month from the year's cumulative-days table (leap years:
   % 4, % 100 by 0x51EB851F, % 400), the second of the day -> hour / min / sec (3600, 60).
   OSCalendarTime: sec 0x00, min 0x04, hour 0x08, mday 0x0C, mon 0x10, year 0x14, wday 0x18,
   yday 0x1C, msec 0x20, usec 0x24. */
#define F_OS_DISABLE_INTERRUPTS 0x801B1140u
#define F_OS_RESTORE_INTERRUPTS 0x801B1180u
#define F_OS_GET_TIME           0x801B5F80u
#define F_DIV2I                 0x802DCEC4u     /* __div2i: signed 64-bit divide (r3:r4 / r5:r6) */
#define F_MOD2I                 0x802DD0E0u     /* __mod2i: signed 64-bit remainder */
#define OS_SYSTEM_TIME          0x800030D8u     /* OSTime: added to the time base for system time */
#define OS_BUS_CLOCK            0x800000F8u     /* the bus clock (Hz); the timer runs at a quarter of it */
#define CALENDAR_TIME_SIZE      0x28
static void OSGetSystemTime_sys(GM_CTX) {
    GM_FN(0x801B5FB0); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    GM_CALLV(0x801B5FCCu, F_OS_DISABLE_INTERRUPTS, 0);
    R(31) = R(3) |R(3);
    GM_CALLV(0x801B5FD4u, F_OS_GET_TIME, 0);
    R(6) = (0 + 0x80000000u);
    R(5) = ld32(base, (OS_SYSTEM_TIME + 4));
    R(0) = ld32(base, (OS_SYSTEM_TIME));
    { uint64_t t_ = (uint64_t)(R(5)) + (R(4)) + 0; R(29) = t_; ctx->xer_ca = (t_ >> 32); }
    { uint64_t t_ = (uint64_t)(R(0)) + (R(3)) + ctx->xer_ca; R(30) = t_; ctx->xer_ca = (t_ >> 32); }
    R(3) = R(31) |R(31);
    GM_CALLV(0x801B5FF0u, F_OS_RESTORE_INTERRUPTS, 0);
    R(4) = R(29) |R(29);
    R(3) = R(30) |R(30);
    R(0) = lr;
}
static void OSTimeToSystemTime_sys(GM_CTX) {
    GM_FN(0x801B6020); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(31) = R(3) |R(3);
    R(30) = R(4) |R(4);
    GM_CALLV(0x801B6040u, F_OS_DISABLE_INTERRUPTS, 0);
    R(5) = (0 + 0x80000000u);
    R(4) = ld32(base, (OS_SYSTEM_TIME + 4));
    R(0) = ld32(base, (OS_SYSTEM_TIME));
    { uint64_t t_ = (uint64_t)(R(4)) + (R(30)) + 0; R(30) = t_; ctx->xer_ca = (t_ >> 32); }
    { uint64_t t_ = (uint64_t)(R(0)) + (R(31)) + ctx->xer_ca; R(31) = t_; ctx->xer_ca = (t_ >> 32); }
    GM_CALLV(0x801B6058u, F_OS_RESTORE_INTERRUPTS, 0);
    R(3) = R(31) |R(31);
    R(4) = R(30) |R(30);
    R(0) = lr;
}
static void OSTicksToCalendarTime_cal(GM_CTX) {
    GM_FN(0x801B6080); GM_NV_KEEP; GM_LR_KEEP;
    uint32_t lr = ctx->lr; gptr f = gm_frame_sp; (void)lr; (void)f;
    R(0) = ctx->lr;
    R(11) = (f + 32);
    R(6) = (0 + 0x80000000u);
    R(29) = R(5) |R(5);
    R(0) = ld32(base, (OS_BUS_CLOCK));
    R(28) = R(3) |R(3);
    R(27) = R(4) |R(4);
    R(5) = (0 + 0);
    R(26) = rotl32(R(0), 30) & 0x3FFFFFFFu;
    R(6) = R(26) |R(26);
    GM_CALLV(0x801B60B8u, F_MOD2I, 0);
    R(7) = (0 + 0);
    R(0) = R(3) ^ 0x80000000u;
    R(6) = R(7) ^ 0x80000000u;
    R(30) = R(4) |R(4);
    { uint64_t t_ = (uint64_t)(~R(7)) + (R(4)) + 1; R(5) = t_; ctx->xer_ca = (t_ >> 32); }
    R(31) = R(3) |R(3);
    { uint64_t t_ = (uint64_t)(~R(6)) + (R(0)) + ctx->xer_ca; R(6) = t_; ctx->xer_ca = (t_ >> 32); }
    { uint64_t t_ = (uint64_t)(~R(0)) + (R(0)) + ctx->xer_ca; R(6) = t_; ctx->xer_ca = (t_ >> 32); }
    R(6) = -(int32_t)R(6);
    CR0(ctx, R(6));
    if ((CR_BIT(ctx, 2))) { goto L_801B60E8; }
    { uint64_t t_ = (uint64_t)(R(4)) + (R(26)) + 0; R(30) = t_; ctx->xer_ca = (t_ >> 32); }
    { uint64_t t_ = (uint64_t)(R(3)) + (R(7)) + ctx->xer_ca; R(31) = t_; ctx->xer_ca = (t_ >> 32); }
L_801B60E8:;
    R(4) = (0 + 0x431C0000u);
    R(3) = rotl32(R(31), 3) & 0xFFFFFFF8u;
    R(0) = (R(4) + -8573);
    R(5) = (0 + 0);
    R(0) = (((uint64_t)R(0) * R(26)) >> 32);
    R(4) = rotl32(R(30), 3) & 0xFFFFFFF8u;
    R(3) = (rotl32(R(30), 3) & 0x7u) | (R(3) & ~0x7u);
    R(6) = rotl32(R(0), 17) & 0x1FFFFu;
    GM_CALLV(0x801B610Cu, F_DIV2I, 0);
    R(6) = (0 + 1000);
    R(5) = (0 + 0);
    GM_CALLV(0x801B6118u, F_MOD2I, 0);
    st32(base, (R(29) + 36), R(4));
    R(26) = (0 + 0x80000000u);
    R(4) = (0 + 0x10620000u);
    R(3) = R(31) |R(31);
    R(0) = ld32(base, (OS_BUS_CLOCK));
    R(6) = (R(4) + 19923);
    R(4) = R(30) |R(30);
    R(5) = (0 + 0);
    R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
    R(0) = (((uint64_t)R(6) * R(0)) >> 32);
    R(6) = rotl32(R(0), 26) & 0x3FFFFFFu;
    GM_CALLV(0x801B6148u, F_DIV2I, 0);
    R(6) = (0 + 1000);
    R(5) = (0 + 0);
    GM_CALLV(0x801B6154u, F_MOD2I, 0);
    st32(base, (R(29) + 32), R(4));
    { uint64_t t_ = (uint64_t)(~R(30)) + (R(27)) + 1; R(4) = t_; ctx->xer_ca = (t_ >> 32); }
    { uint64_t t_ = (uint64_t)(~R(31)) + (R(28)) + ctx->xer_ca; R(3) = t_; ctx->xer_ca = (t_ >> 32); }
    R(5) = (0 + 0);
    R(0) = ld32(base, (OS_BUS_CLOCK));
    R(6) = rotl32(R(0), 30) & 0x3FFFFFFFu;
    GM_CALLV(0x801B6170u, F_DIV2I, 0);
    R(27) = (0 + 0x10000u);
    R(28) = R(4) |R(4);
    R(26) = R(3) |R(3);
    R(5) = (0 + 0);
    R(6) = (R(27) + 20864);
    GM_CALLV(0x801B6188u, F_DIV2I, 0);
    R(3) = (0 + 0xB0000u);
    R(6) = (R(27) + 20864);
    R(0) = (R(3) + 9589);
    R(5) = (0 + 0);
    { uint64_t t_ = (uint64_t)(R(4)) + (R(0)) + 0; R(31) = t_; ctx->xer_ca = (t_ >> 32); }
    R(3) = R(26) |R(26);
    R(4) = R(28) |R(28);
    GM_CALLV(0x801B61A8u, F_MOD2I, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if ((!CR_BIT(ctx, 0))) { goto L_801B61BC; }
    R(4) = (R(4) + 0x10000u);
    R(31) = (R(31) + -1);
    R(4) = (R(4) + 20864);
L_801B61BC:;
    R(6) = (0 + 0x92490000u);
    R(5) = (0 + 0xB38D0000u);
    R(7) = (R(31) + 6);
    R(3) = (0 + 0x51EC0000u);
    R(0) = (R(5) + -1615);
    R(6) = (R(6) + 9363);
    R(5) = (((int64_t)(int32_t)R(6) * (int32_t)R(7)) >> 32);
    R(9) = (R(3) + -31457);
    R(0) = (((int64_t)(int32_t)R(0) * (int32_t)R(31)) >> 32);
    R(3) = R(5) + R(7);
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && (v_ & 0x3u) != 0; R(3) = (v_ >> 2); }
    R(5) = rotl32(R(3), 1) & 0x1u;
    R(0) = R(0) + R(31);
    R(3) = R(3) + R(5);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0xFFu) != 0; R(0) = (v_ >> 8); }
    R(5) = ((int32_t)R(3) * 7);
    R(3) = rotl32(R(0), 1) & 0x1u;
    R(3) = R(0) + R(3);
    R(0) = R(7) - R(5);
    st32(base, (R(29) + 24), R(0));
    R(10) = ((int32_t)R(3) * 365);
    goto L_801B6220;
    R(0) = R(0) | 0x0u;
L_801B6218:;
    R(10) = (R(10) + -365);
    R(3) = (R(3) + -1);
L_801B6220:;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if ((CR_BIT(ctx, 0))) { goto L_801B6260; }
    R(5) = (R(3) + -1);
    R(0) = (R(3) + 3);
    R(5) = (((int64_t)(int32_t)R(9) * (int32_t)R(5)) >> 32);
    { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && (v_ & 0x7Fu) != 0; R(7) = (v_ >> 7); }
    { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && (v_ & 0x1Fu) != 0; R(5) = (v_ >> 5); }
    R(6) = rotl32(R(5), 1) & 0x1u;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x3u) != 0; R(0) = (v_ >> 2); }
    R(8) = rotl32(R(7), 1) & 0x1u;
    R(5) = R(5) + R(6);
    { uint64_t t_ = (uint64_t)(R(0)) + (0) + ctx->xer_ca; R(0) = t_; ctx->xer_ca = (t_ >> 32); }
    R(6) = R(7) + R(8);
    R(0) = R(0) - R(5);
    R(0) = R(6) + R(0);
    goto L_801B6264;
L_801B6260:;
    R(0) = (0 + 0);
L_801B6264:;
    R(7) = R(10) + R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(7));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_801B6218; }
    R(0) = rotl32(R(3), 30) & 0xC0000000u;
    R(6) = rotl32(R(3), 1) & 0x1u;
    R(5) = R(0) - R(6);
    st32(base, (R(29) + 20), R(3));
    R(5) = rotl32(R(5), 2) & 0xFFFFFFFFu;
    R(0) = R(31) - R(7);
    R(5) = R(5) + R(6);
    CR0(ctx, R(5));
    st32(base, (R(29) + 28), R(0));
    R(7) = (0 + 0);
    if ((!CR_BIT(ctx, 2))) { goto L_801B62BC; }
    R(5) = (0 + 0x51EC0000u);
    R(5) = (R(5) + -31457);
    R(5) = (((int64_t)(int32_t)R(5) * (int32_t)R(3)) >> 32);
    { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && (v_ & 0x1Fu) != 0; R(5) = (v_ >> 5); }
    R(6) = rotl32(R(5), 1) & 0x1u;
    R(5) = R(5) + R(6);
    R(5) = ((int32_t)R(5) * 100);
    R(5) = R(3) - R(5);
    CR0(ctx, R(5));
    if ((!CR_BIT(ctx, 2))) { goto L_801B62E0; }
L_801B62BC:;
    R(5) = (0 + 0x51EC0000u);
    R(5) = (R(5) + -31457);
    R(5) = (((int64_t)(int32_t)R(5) * (int32_t)R(3)) >> 32);
    { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && (v_ & 0x7Fu) != 0; R(5) = (v_ >> 7); }
    R(6) = rotl32(R(5), 1) & 0x1u;
    R(5) = R(5) + R(6);
    R(5) = ((int32_t)R(5) * 400);
    R(3) = R(3) - R(5);
    CR0(ctx, R(3));
    if ((!CR_BIT(ctx, 2))) { goto L_801B62E4; }
L_801B62E0:;
    R(7) = (0 + 1);
L_801B62E4:;
    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
    R(7) = (0 + 0x80330000u);
    R(7) = (R(7) + 15712);
    if ((CR_BIT(ctx, 2))) { goto L_801B62FC; }
    R(7) = (0 + 0x80330000u);
    R(7) = (R(7) + 15760);
L_801B62FC:;
    R(6) = (0 + 12);
    R(3) = (0 + 48);
    R(0) = R(0) | 0x0u;
L_801B6308:;
    R(3) = (R(3) + -4);
    R(6) = (R(6) + -1);
    R(5) = ld32(base, (R(7) + R(3)));
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(5));
    if ((CR_BIT(ctx, 0))) { GM_LOOP(); goto L_801B6308; }
    R(5) = (0 + 0x88890000u);
    st32(base, (R(29) + 16), R(6));
    R(6) = (R(5) + -30583);
    R(11) = (f + 32);
    R(5) = (((int64_t)(int32_t)R(6) * (int32_t)R(4)) >> 32);
    R(3) = ld32(base, (R(7) + R(3)));
    R(3) = R(0) - R(3);
    R(0) = (R(3) + 1);
    st32(base, (R(29) + 12), R(0));
    R(3) = R(5) + R(4);
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && (v_ & 0x1Fu) != 0; R(0) = (v_ >> 5); }
    R(5) = rotl32(R(0), 1) & 0x1u;
    R(9) = R(0) + R(5);
    R(0) = (((int64_t)(int32_t)R(6) * (int32_t)R(9)) >> 32);
    R(0) = R(0) + R(9);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x1Fu) != 0; R(7) = (v_ >> 5); }
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && (v_ & 0x1Fu) != 0; R(5) = (v_ >> 5); }
    { int32_t v_ = (int32_t)R(3); ctx->xer_ca = v_ < 0 && (v_ & 0x1Fu) != 0; R(0) = (v_ >> 5); }
    R(8) = rotl32(R(7), 1) & 0x1u;
    R(6) = rotl32(R(5), 1) & 0x1u;
    R(3) = rotl32(R(0), 1) & 0x1u;
    R(7) = R(7) + R(8);
    R(0) = R(0) + R(3);
    R(5) = R(5) + R(6);
    R(3) = ((int32_t)R(5) * 60);
    st32(base, (R(29) + 8), R(7));
    R(0) = ((int32_t)R(0) * 60);
    R(3) = R(9) - R(3);
    st32(base, (R(29) + 4), R(3));
    R(0) = R(4) - R(0);
    st32(base, (R(29) + 0), R(0));
    R(0) = lr;
}

/* ================================================================== entry points
   (memory each may change: the stores only) */
GM_HLE_INT(OSGetMEM1ArenaHi, 0, 0) { arena_get(GM_PASS, SDA_ARENA_HI_MEM1); }
GM_HLE_INT(OSGetMEM2ArenaHi, 0, 0) { arena_get(GM_PASS, SDA_ARENA_HI_MEM2); }
GM_HLE_INT(OSGetArenaHi, 0, 0)     { arena_get(GM_PASS, SDA_ARENA_HI_MEM1); }
GM_HLE_INT(OSGetMEM1ArenaLo, 0, 0) { arena_get(GM_PASS, SDA_ARENA_LO_MEM1); }
GM_HLE_INT(OSGetMEM2ArenaLo, 0, 0) { arena_get(GM_PASS, SDA_ARENA_LO_MEM2); }
GM_HLE_INT(OSGetArenaLo, 0, 0)     { arena_get(GM_PASS, SDA_ARENA_LO_MEM1); }
GM_HLE_VOID(OSSetMEM1ArenaHi, R(13) + (uint32_t)SDA_ARENA_HI_MEM1, 4) { arena_set(GM_PASS, SDA_ARENA_HI_MEM1); }
GM_HLE_VOID(OSSetMEM2ArenaHi, R(13) + (uint32_t)SDA_ARENA_HI_MEM2, 4) { arena_set(GM_PASS, SDA_ARENA_HI_MEM2); }
GM_HLE_VOID(OSSetArenaHi, R(13) + (uint32_t)SDA_ARENA_HI_MEM1, 4)     { arena_set(GM_PASS, SDA_ARENA_HI_MEM1); }
GM_HLE_VOID(OSSetMEM1ArenaLo, R(13) + (uint32_t)SDA_ARENA_LO_MEM1, 4) { arena_set(GM_PASS, SDA_ARENA_LO_MEM1); }
GM_HLE_VOID(OSSetMEM2ArenaLo, R(13) + (uint32_t)SDA_ARENA_LO_MEM2, 4) { arena_set(GM_PASS, SDA_ARENA_LO_MEM2); }
GM_HLE_VOID(OSSetArenaLo, R(13) + (uint32_t)SDA_ARENA_LO_MEM1, 4)     { arena_set(GM_PASS, SDA_ARENA_LO_MEM1); }
GM_HLE_INT(OSAllocFromMEM1ArenaLo, R(13) + (uint32_t)SDA_ARENA_LO_MEM1, 4) { OSAllocFromMEM1ArenaLo(GM_PASS); }
GM_HLE_INT(OSGetTime, 0, 0)          { OSGetTime(GM_PASS); }
GM_HLE_INT(OSGetTick, 0, 0)          { OSGetTick(GM_PASS); }
GM_HLE_INT(OSGetCurrentThread, 0, 0) { os_selftest(GM_PASS); OSGetCurrentThread(GM_PASS); }
GM_HLE_INT(OSGetStackPointer, 0, 0)  { OSGetStackPointer(GM_PASS); }
GM_HLE_INT(OSGetThreadPriority, 0, 0) { OSGetThreadPriority(GM_PASS); }
GM_HLE_INT(OSIsThreadTerminated, 0, 0) { OSIsThreadTerminated(GM_PASS); }
GM_HLE_INT(OSGetPhysicalMem2Size, 0, 0)         { lowmem_get(GM_PASS, OS_PHYSICAL_MEM2_SIZE); }
GM_HLE_INT(OSGetConsoleSimulatedMem1Size, 0, 0) { lowmem_get(GM_PASS, OS_SIMULATED_MEM1_SIZE); }
GM_HLE_INT(OSGetConsoleSimulatedMem2Size, 0, 0) { lowmem_get(GM_PASS, OS_SIMULATED_MEM2_SIZE); }
GM_HLE_VOID(OSInitThreadQueue, GM_ARG(0), 8) { OSInitThreadQueue(GM_PASS); }
GM_HLE_VOID(OSCreateAlarm, GM_ARG(0), 8)     { OSCreateAlarm(GM_PASS); }
GM_HLE_VOID(fn_801ABA70, GM_ARG(0) + ALARM_USER_DATA, 4) { OSSetAlarmUserData(GM_PASS); }
GM_HLE_INT(fn_801ABA80, 0, 0)                { OSGetAlarmUserData(GM_PASS); }
GM_HLE_INT(OSCalcCRC32, 0, 0)                { OSCalcCRC32(GM_PASS); }
GM_HLE_INT(__OSGetSystemTime, 0, 0)          { OSGetSystemTime_sys(GM_PASS); }
GM_HLE_INT(__OSTimeToSystemTime, 0, 0)       { OSTimeToSystemTime_sys(GM_PASS); }
GM_HLE_VOID(OSTicksToCalendarTime, GM_ARG(2), CALENDAR_TIME_SIZE) { OSTicksToCalendarTime_cal(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=os)
   Each function against its PowerPC version with random inputs, on a scratch object in the free
   top of MEM2 (an OSThread / OSAlarm / queue / CRC data; its state field mostly a real state),
   plus MEM1's arena words (OSAllocFromMEM1ArenaLo, OSSetArenaLo / Hi) - all put back afterwards. */
#define T_SCRATCH        0x93700000u      /* (0x93620000-0x93800000: free, see rt_charmdl.c) */
#define T_SCRATCH_LEN    0x400
static void os_t_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t i = 0; i < T_SCRATCH_LEN; i += 4) gm_set_u32(T_SCRATCH + i, gm_rand());
    uint32_t r = gm_rand() % 12;
    gm_set_u16(T_SCRATCH + THREAD_STATE, (uint16_t)(r < 10 ? r : gm_rand()));
    gm_set_u32(R(13) + (uint32_t)SDA_ARENA_LO_MEM1, 0x80000000u | (gm_rand() & 0x017FFFFFu));
    gm_set_u32(R(13) + (uint32_t)SDA_ARENA_HI_MEM1, 0x80000000u | (gm_rand() & 0x017FFFFFu));
}
static uint32_t os_t_arg(char k) {
    if (k == 'L') return gm_rand() % 2 ? gm_rand() % 9 : gm_rand() % (T_SCRATCH_LEN + 1);   /* a CRC length */
    if (k == 'Z') return gm_rand() % 0x10000;                                               /* a size */
    if (k == 'A') return 1u << (gm_rand() % 7);                                             /* an alignment */
    if (k == 'T') return T_SCRATCH + 0x100;                                                  /* an OSCalendarTime */
    if (k == 'Q') return gm_rand() % 4 ? gm_rand() & 0x0FFFFFFF : gm_rand();                 /* a tick count's high word */
    return 0xDEADBEEFu;
}
static const gm_test_t os_tests[] = {
    GM_TEST(OSCalcCRC32, GMV_RET, "L"),
    GM_TEST(OSIsThreadTerminated, GMV_RET, ""),
    GM_TEST(OSGetThreadPriority, GMV_RET, ""),
    GM_TEST(OSInitThreadQueue, 0, ""),
    GM_TEST(OSCreateAlarm, 0, ""),
    GM_TEST(fn_801ABA70, 0, "h"),
    GM_TEST(fn_801ABA80, GMV_RET, ""),
    GM_TEST(OSAllocFromMEM1ArenaLo, GMV_RET, "!ZA"),
    GM_TEST(OSGetTime, GMV_RET, "!"),
    GM_TEST(OSGetTick, GMV_RET, "!"),
    GM_TEST(OSGetCurrentThread, GMV_RET, "!"),
    GM_TEST(OSGetPhysicalMem2Size, GMV_RET, "!"),
    GM_TEST(OSGetMEM1ArenaLo, GMV_RET, "!"),
    GM_TEST(OSSetArenaLo, 0, "!h"),
    GM_TEST(OSSetArenaHi, 0, "!h"),
    GM_TEST(__OSGetSystemTime, GMV_RET, "!"),
    GM_TEST(__OSTimeToSystemTime, GMV_RET, "!Qh"),
    GM_TEST(OSTicksToCalendarTime, 0, "!QhT"),
};
static void os_selftest(GM_CTX) {
    static int done; if (done) return; done = 1;
    if (!gm_selftest_wanted("os")) return;
    const gptr ranges[] = { T_SCRATCH, T_SCRATCH_LEN, R(13) + (uint32_t)SDA_ARENA_LO_MEM1, 4, R(13) + (uint32_t)SDA_ARENA_HI_MEM1, 4 };
    ppc_context c = *ctx; c.r[3] = T_SCRATCH;
    const gm_selftest_t t = { "os", os_tests, (int)(sizeof os_tests / sizeof *os_tests), 400, ranges, 3, os_t_randomize, os_t_arg };
    gm_selftest(&c, base, &t);
}
