/* rt_hw.c - what is left of the Wii hardware: nothing but the clock and the write-gather pipe.
 *
 * Track A (docs/NATIVE_ROADMAP.md) replaced every SDK device library with native code: GX's
 * registers (rt_gx.c), IOS/disc (rt_ios.c, rt_dvd.c), VI (rt_vi.c), SI (rt_si.c), EXI (rt_exi.c),
 * audio (rt_audio.c), the OS interrupt controller (rt_os.c) and the Wii Remotes' WUD layer
 * (rt_wiimote.c). No hardware register is read or written by the game any more, and no
 * interrupt is raised: completions are native events (rt_core.c rt_post_callback).
 *
 * What remains here:
 *   - the field clock (60 Hz NTSC fields): the VI retrace event, SI polling, per-field checks
 *     (deterministic mode), and the per-poll audio / remote updates;
 *   - the write-gather pipe (0xCC008000): the GX command stream the game writes with stores -
 *     the SDK's GXPosition/GXColor/... are inline stores compiled into every caller (rt_gx.c);
 *   - anything else is unexpected: logged (RT_MMIO_STRICT=1: fatal) and reads give 0.
 *   - RT_MMIO_INVENTORY=file lists every (guest function, register) that reaches this file. */
#include "rt.h"
#include "rt_mods.h"
#include "rt_perf.h"
RT_STATE_FILE                                   /* (this file's variables are part of a save state: rt_state.c) */

/* ------------------------------------------------------------------ the field clock */
static uint64_t vi_t0, vi_field;
#define VI_FIELD_NS 16683333ull                 /* NTSC field */
uint32_t hw_vi_line(void) {                     /* the line the "beam" is on in this field (1-based): VIGetCurrentLine */
    uint64_t t = (rt_emu_ns() - vi_t0) % VI_FIELD_NS;
    return 1 + (uint32_t)(t * 263 / VI_FIELD_NS);
}
void vi_field_start(void);                      /* rt_vi.c */
void audio_tick(void);                          /* rt_audio.c */
uint64_t audio_next_event_ns(uint64_t next);
uint64_t g_vi_fields;
/* The remotes (ios_update: real Wii Remotes, the keyboard, our menus' input filter)
   are looked at no more often than this. hw_update runs at every poll point - tens of thousands
   of times a second - and doing all of that each time was ~10% of the game thread in a laptop
   profile (0.1.93). WPAD itself only looks every 1 ms (its manage alarm) and sends a report every
   10 ms or on a change, so 0.5 ms is well within what it can tell. (On the emulated clock, so a
   deterministic session still does it at the same virtual times on every PC.) */
#define IOS_UPDATE_NS 500000ull
static uint64_t ios_next_ns;
static void remotes_look(void) { uint64_t t0 = perf_now(); perf_count(PC_REMOTES); ios_update(); perf_span_done(PS_REMOTES, t0, NULL); }
/* Between two of these events a poll point has one clock read and one comparison to do: nothing
   here is due before hw_due (a field, an audio block, a DSP mail, the next look at the remotes).
   Whoever makes something due sooner sets it to 0 (hw_look). On the emulated clock: a
   deterministic session does everything at the same poll points as if each of them looked. */
static uint64_t hw_due;
uint64_t audio_due_ns(void);                    /* rt_audio.c: when audio_tick has something to do (0: now) */
void hw_look(void) { hw_due = 0; }
void hw_update(void) {                          /* every poll point */
    uint64_t now = rt_emu_ns();
    if (now < hw_due && hw_due - now <= VI_FIELD_NS) { gxt_poll_events(); return; }   /* (the second: a save state from another clock) */
    uint64_t f = (now - vi_t0) / VI_FIELD_NS;
    if (f != vi_field) {
        vi_field = f; g_vi_fields++;
        perf_retrace(now - (vi_t0 + f * VI_FIELD_NS));
        input_test_stall(0); input_trace_field();   /* (testing: rt_input.c) */
        uint64_t t0 = perf_now();
        plat_pump();                            /* (the window's messages: the key presses up to now ...) */
        perf_span_done(PS_PUMP, t0, NULL);
        input_field();                          /* (... decide this field's buttons: rt_input.c) */
        session_step();                         /* (a mod's session: this field's state kept, everyone's buttons - rt_session.c. Before all that changes the game) */
        mods_field();                           /* (the mods' code: rt_mods.c) */
        menu_pause_field();                     /* (F1: the Options menu - the game stands still here while it is up: rt_menu.c) */
        if (g_det) det_field();                 /* (latch them; recordings; checks) */
        { extern void rt_funcstat_tick(void); rt_funcstat_tick(); }
        if (input_early()) {                    /* the remotes' reports with this field's buttons, before the retrace: the */
            ios_next_ns = now + IOS_UPDATE_NS;  /* game samples its pads right after it (mPad::beginPad), and sees a report */
            remotes_look();                     /* that comes behind that a whole field later */
        }
        vi_field_start();                       /* the retrace (rt_vi.c) */
        si_tick();                              /* GameCube controller polling (rt_si.c) */
    }
    perf_count(PC_HW);
    audio_tick();
    if (now >= ios_next_ns || ios_next_ns - now > IOS_UPDATE_NS) {   /* (the second: a save state from another clock) */
        ios_next_ns = now + IOS_UPDATE_NS;
        remotes_look();                         /* (the remotes: rt_wiimote.c) */
    }
    gxt_poll_events();                          /* PE interrupts from the render thread (rt_gxthread.c) */
    uint64_t due = vi_t0 + (vi_field + 1) * VI_FIELD_NS, a = audio_due_ns();
    if (ios_next_ns < due) due = ios_next_ns;
    hw_due = a < due ? a : due;
}
/* when the next timed event is due (field, audio block, DSP mail): the idle loop sleeps until then */
uint64_t hw_next_vi_ns(void) { return vi_t0 + (vi_field + 1) * VI_FIELD_NS; }   /* the next retrace (rt_core.c: the only event waited for exactly) */
uint64_t hw_next_event_ns(void) {
    uint64_t next = hw_next_vi_ns();
    return audio_next_event_ns(next);
}
void hw_init(void) { vi_t0 = rt_emu_ns(); }

/* ------------------------------------------------------------------ registers: none */
/* RT_MMIO_INVENTORY=file (testing, track A of docs/NATIVE_ROADMAP.md): every distinct
   (guest function, hardware block, read/write) that touches a hardware register is written to
   the file when the game exits - the list of what still talks to the emulated hardware. The
   guest function is found from the host return address (the recompiled function's code). */
static int inv_on = -1; static FILE *inv_f;
static struct { const void *fn; uint32_t addr; } *inv_fns; static int inv_nfns;
static uint32_t inv_seen[4096]; static int inv_nseen;
static int inv_cmp(const void *a, const void *b) { const char *x = *(const char *const *)a, *y = *(const char *const *)b; return x < y ? -1 : x > y; }
static void inv_init(void) {
    const char *f = getenv("RT_MMIO_INVENTORY"); inv_on = f != NULL;
    if (!inv_on) return;
    inv_f = fopen(f, "w");
    inv_fns = malloc(sizeof *inv_fns * ppc_func_count);
    for (uint32_t i = 0; i < ppc_func_count; i++) { inv_fns[i].fn = (const void *)ppc_func_table[i].fn; inv_fns[i].addr = ppc_func_table[i].addr; }
    inv_nfns = (int)ppc_func_count;
    qsort(inv_fns, inv_nfns, sizeof *inv_fns, inv_cmp);
}
static void inv_note(uint32_t p, int write, const void *ra) {
    if (inv_on < 0) inv_init();
    if (!inv_on || !inv_f) return;
    int lo = 0, hi = inv_nfns;
    while (lo < hi) { int m = (lo + hi) / 2; if ((const char *)inv_fns[m].fn <= (const char *)ra) lo = m + 1; else hi = m; }
    uint32_t g = lo ? inv_fns[lo - 1].addr : 0;
    uint32_t blk = (p & 0x0FFFFC00u) | (uint32_t)write;
    uint32_t key = g ^ (blk * 2654435761u);
    for (int i = 0; i < inv_nseen; i++) if (inv_seen[i] == key) return;
    if (inv_nseen < 4096) inv_seen[inv_nseen++] = key;
    fprintf(inv_f, "%08X %s %s %08X\n", g, rt_func_name(g, NULL), write ? "W" : "R", p);
    fflush(inv_f);
}

static void unexpected(const char *what, uint32_t p, uint32_t v, int size) {
    static int strict = -1, n; if (strict < 0) strict = getenv("RT_MMIO_STRICT") != NULL;
    if (strict) rt_fatal("hardware register %s %08X (%d bytes) - track A: nothing should touch hardware", what, p, size);
    if (n++ < 20) rt_log("hw", "unexpected hardware register %s %08X (%d bytes) %08X (lr: see RT_MMIO_INVENTORY)", what, p, size, v);
}
uint32_t mmio_read(uint32_t p, int size) {
    if (inv_on) inv_note(p, 0, __builtin_return_address(0));
    if (g_det) g_vt_ns += 50;                   /* (a loop reading a counter with interrupts off still gets there) */
    unexpected("read", p, 0, size);
    return 0;
}
void mmio_write(uint32_t p, uint32_t v, int size) {
    if (inv_on) inv_note(p, 1, __builtin_return_address(0));
    if (p < 0x0D000000 && (p & 0xF000) == 0x8000) { gx_fifo_write(v, size); return; }   /* write-gather pipe */
    unexpected("write", p, v, size);
}
