/* rt_osalarm.c - OS alarms without the decrementer (track A2, docs/NATIVE_ROADMAP.md).
 *
 * The SDK's alarms (OSSetAlarm, OSSetPeriodicAlarm, OSCancelAlarm) keep a queue sorted by fire
 * time and program the PowerPC decrementer (PPCMtdec, "SetTimer") for its head; the decrementer
 * exception (DecrementerExceptionHandler -> Callback) then pops the head, calls its handler in
 * an exception context and programs the timer for the next one.
 *
 * Here there is no timer to program:
 *   - InsertAlarm and OSCancelAlarm are native and only edit the queue; PPCMtdec does nothing
 *     (the alarm code is its only caller);
 *   - the queue stays where the SDK keeps it (guest memory: save states and rollback see it,
 *     the game's own code can still walk it - OnReset, OSCancelAlarms);
 *   - the runtime looks at the queue's head at its interrupt points (ppc_poll, rt_core.c) and,
 *     when it is due, raises the decrementer exception there itself: the SDK's handler runs as
 *     before (saves the interrupted registers, pops the head, one alarm per exception, a
 *     one-shot alarm's handler cleared, a periodic one re-inserted for its next period, the
 *     handler called with the scheduler off in a fresh exception context);
 *   - idle waits (no thread can run) sleep until the head is due (osalarm_ticks_until).
 * RT_NATIVE_ALARMS=0 keeps the SDK's decrementer path (the old behaviour, for comparisons).
 *
 * Times are the SDK's "system time": the time base plus the offset at OS_SYSTEM_TIME (the
 * fire / start fields are in it). RT_ALARM_LOG=n logs the first n inserts (testing). */
#include "rt.h"
RT_STATE_FILE                                   /* (this file's variables are part of a save state: rt_state.c) */

/* OSAlarm (0x30 bytes) */
#define ALARM_HANDLER    0x00          /* OSAlarmHandler (0: not queued) */
#define ALARM_TAG        0x04
#define ALARM_FIRE       0x08          /* OSTime (system time) */
#define ALARM_PREV       0x10
#define ALARM_NEXT       0x14
#define ALARM_PERIOD     0x18          /* OSTime, 0: one-shot */
#define ALARM_START      0x20          /* OSTime (system time) */
/* the queue (small data: r13 + n) */
#define SDA_ALARM_HEAD   (-20480)
#define SDA_ALARM_TAIL   (-20476)
/* OS globals */
#define OS_SYSTEM_TIME   0x800030D8u   /* OSTime added to the time base for system time */
/* the SDK's decrementer exception handler (USA rev 2): raised by the runtime when the head is due */
#define F_DECREMENTER_EXCEPTION_HANDLER 0x801AB990u

static int on = -1;                    /* RT_NATIVE_ALARMS (default on) */
static int alog = -1;
static uint32_t g_sda;                 /* r13 of the game (the queue's base); 0 until the first alarm */
int osalarm_native(void) {
    if (on < 0) { const char *e = getenv("RT_NATIVE_ALARMS"); on = !(e && *e == '0'); if (!on) rt_log("os", "alarms: the SDK's decrementer path (RT_NATIVE_ALARMS=0)"); }
    return on;
}
static int alog_ok(void) { if (alog < 0) { const char *e = getenv("RT_ALARM_LOG"); alog = e ? atoi(e) : 0; } return alog > 0 && alog--; }

static uint64_t ld64g(uint32_t a) { return ((uint64_t)R32(a) << 32) | R32(a + 4); }
static void st64g(uint32_t a, uint64_t v) { W32(a, (uint32_t)(v >> 32)); W32(a + 4, (uint32_t)v); }
static int64_t system_time(void) { return (int64_t)(rt_tb_now() + ld64g(OS_SYSTEM_TIME)); }

/* InsertAlarm(alarm, fire (r5:r6), handler (r7)) - static in the SDK, called with interrupts off
   by OSSetAlarm, OSSetPeriodicAlarm and the decrementer callback (a periodic alarm's next
   period). The queue is sorted by fire time; equal times keep insertion order. */
void hle_InsertAlarm(ppc_context *ctx, uint8_t *base) {
    if (!osalarm_native()) { orig_InsertAlarm(ctx, base); return; }
    g_sda = ctx->r[13];
    uint32_t alarm = ctx->r[3], handler = ctx->r[7];
    int64_t fire = (int64_t)(((uint64_t)ctx->r[5] << 32) | ctx->r[6]);
    int64_t period = (int64_t)ld64g(alarm + ALARM_PERIOD);
    if (period) {                                          /* periodic: the next period after now */
        int64_t now = system_time(), start = (int64_t)ld64g(alarm + ALARM_START);
        fire = start;
        if (start < now) fire = start + period * ((now - start) / period + 1);
    }
    W32(alarm + ALARM_HANDLER, handler);
    st64g(alarm + ALARM_FIRE, (uint64_t)fire);
    if (alog_ok()) rt_log("alarm", "insert %08X handler %08X (%s) fire in %lld ticks, period %lld", alarm, handler,
                          rt_func_name(handler, NULL), (long long)(fire - system_time()), (long long)period);
    for (uint32_t next = R32(g_sda + SDA_ALARM_HEAD); next; next = R32(next + ALARM_NEXT)) {
        if (fire < (int64_t)ld64g(next + ALARM_FIRE)) {
            uint32_t prev = R32(next + ALARM_PREV);
            W32(alarm + ALARM_PREV, prev);
            W32(next + ALARM_PREV, alarm);
            W32(alarm + ALARM_NEXT, next);
            if (prev) W32(prev + ALARM_NEXT, alarm); else W32(g_sda + SDA_ALARM_HEAD, alarm);
            return;
        }
    }
    uint32_t tail = R32(g_sda + SDA_ALARM_TAIL);
    W32(alarm + ALARM_NEXT, 0);
    W32(alarm + ALARM_PREV, tail);
    W32(g_sda + SDA_ALARM_TAIL, alarm);
    if (tail) W32(tail + ALARM_NEXT, alarm); else W32(g_sda + SDA_ALARM_HEAD, alarm);
}

/* OSCancelAlarm(alarm): out of the queue, handler cleared */
void hle_fn_801AB640(ppc_context *ctx, uint8_t *base) {
    if (!osalarm_native()) { orig_fn_801AB640(ctx, base); return; }
    uint32_t alarm = ctx->r[3];
    if (!R32(alarm + ALARM_HANDLER)) return;
    g_sda = ctx->r[13];
    uint32_t next = R32(alarm + ALARM_NEXT), prev = R32(alarm + ALARM_PREV);
    if (next) W32(next + ALARM_PREV, prev); else W32(g_sda + SDA_ALARM_TAIL, prev);
    if (prev) W32(prev + ALARM_NEXT, next); else W32(g_sda + SDA_ALARM_HEAD, next);
    W32(alarm + ALARM_HANDLER, 0);
}

/* PPCMtdec(ticks): no decrementer to program (the alarm code is the only caller) */
void hle_PPCMtdec(ppc_context *ctx, uint8_t *base) {
    if (!osalarm_native()) orig_PPCMtdec(ctx, base);
}

/* for ppc_poll (rt_core.c): the decrementer exception's handler when the head alarm is due, else 0 */
uint32_t osalarm_due(void) {
    if (!g_sda || !osalarm_native()) return 0;
    uint32_t alarm = R32(g_sda + SDA_ALARM_HEAD);
    if (!alarm || system_time() < (int64_t)ld64g(alarm + ALARM_FIRE)) return 0;
    return F_DECREMENTER_EXCEPTION_HANDLER;
}
/* (the same, but the alarms of one handler may come up to late ticks late: rt_core.c's idle loop) */
int64_t osalarm_ticks_until_lax(uint32_t handler, int64_t late) {
    if (!g_sda || !osalarm_native()) return INT64_MAX;
    int64_t now = system_time(), best = INT64_MAX;
    for (uint32_t a = R32(g_sda + SDA_ALARM_HEAD); a; a = R32(a + ALARM_NEXT)) {
        int64_t t = (int64_t)ld64g(a + ALARM_FIRE) - now;
        if (t >= best) break;                              /* (sorted by fire time) */
        if (R32(a + ALARM_HANDLER) == handler) t += late;
        if (t < best) best = t;
    }
    return best;
}
/* for the idle waits: time-base ticks until the head alarm is due (INT64_MAX: none) */
int64_t osalarm_ticks_until(void) {
    if (!g_sda || !osalarm_native()) return INT64_MAX;
    uint32_t alarm = R32(g_sda + SDA_ALARM_HEAD);
    if (!alarm) return INT64_MAX;
    return (int64_t)ld64g(alarm + ALARM_FIRE) - system_time();
}
