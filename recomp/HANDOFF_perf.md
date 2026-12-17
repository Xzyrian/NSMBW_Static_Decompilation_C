# Handoff: feature/perf - steadier, cheaper frames

Branched from main_working d2b6a78 (still the latest at the hand-off). Everything is in the port's own code;
no gm_*.c, no out/. **What only the user's PC can tell - real GPU, real driver, Windows' scheduler - is not
measured yet:** the numbers below are from Linux (the VM on the user's i5-13600K, 4 cores, OpenGL through
Mesa's llvmpipe with the rasterizing switched off: RT_GL_NODRAW). Read them as CPU costs and ratios. The
"before" slow frames are also this setup's: its software driver stalls more than a real one, and each stall
cost a frame because of causes 1-3, which are the port's own and the same on Windows.

## Before -> after (real time, two threads, frames 300+; before = d2b6a78 + the measuring code)

| run | frames over 20 ms | 99.9 % under (ms) | worst | game thread CPU (ms) | its busy time, 99 % under | render thread CPU (ms) | its busy time, 99 % under | GXDrawDone to its answer (ms a frame) | sleeps a frame | render thread woken |
|---|---|---|---|---|---|---|---|---|---|---|
| roy (map, castle) | 1.11% -> 0.03% | 33.4 -> 16.9 | 50 -> 33 | 3.04 -> 2.58 | 4.2 -> 3.5 | 3.34 -> 1.84 | 14.3 -> 3.0 | 4.6 -> 1.0 | 19 -> 10 | 63 -> 9 |
| s1 (map, 1-1) | 1.80% -> 0.03% | 33.4 -> 16.9 | 50 -> 33 | 3.06 -> 2.53 | 4.3 -> 3.8 | 3.40 -> 1.84 | 14.5 -> 3.5 | 4.9 -> 0.9 | 24 -> 10 | 63 -> 9 |
| d (title, demos) | 4.25% -> 0.02% | 33.4 -> 17.1 | 34 -> 33 | 2.47 -> 1.83 | 3.7 -> 3.8 | 2.78 -> 1.61 | 14.6 -> 4.1 | 5.3 -> 1.7 | 25 -> 10 | 57 -> 10 |
| goal (1-1, clear, map) | 1.62% -> 0.02% | 33.4 -> 16.9 | 33 -> 33 | 2.98 -> 2.45 | 4.6 -> 3.3 | 3.61 -> 1.88 | 14.5 -> 2.8 | 5.2 -> 1.0 | 20 -> 10 | 65 -> 9 |
| tower | 2.32% -> 0.05% | 33.4 -> 16.8 | 33 -> 33 | 3.02 -> 2.37 | 4.7 -> 3.2 | 3.53 -> 1.82 | 14.3 -> 2.8 | 5.1 -> 0.9 | 19 -> 10 | 65 -> 9 |
| s1, 4 players | 5.99% -> 0.02% | 33.4 -> 16.9 | 33 -> 33 | 3.37 -> 2.62 | 5.7 -> 5.0 | 4.04 -> 2.30 | 14.7 -> 4.9 | 5.7 -> 1.4 | 24 -> 10 | 67 -> 9 |

Most runs shared the machine with one other run. Not measured: the GPU, render_scale 1 against 2+, a full
boss fight, a course chosen for many enemies - they need the user's PC (below). On one thread (deterministic
mode: online play, the A/B runner; null renderer) a frame costs 10-13 % less.

## What the measurements said

- **The profile's top list was wrong.** The sampler slept 1 ms at a time; Windows ends all timer waits on the
  same tick, so it looked right when the game thread had just woken too. What runs then (the remotes, audio,
  the clock, net_update - which does nothing offline) was counted several times over: that profile says 58 %
  idle where the clock says 84 %. Measured directly the remotes are 0.03 ms a frame, audio 0.06 ms, polling
  ~0.04 ms. They were **not** worth changing. The sampler now samples at random moments.
- **The game's lost frames** take two whole fields (33.4 ms in the user's log of 2026-12-16, with draws 0.4,
  shaders 0, disc 0): it misses a retrace waiting. What it waits for is the render thread's answer to
  GXDrawDone, twice a frame.

## What changed (biggest first)

1. **GXDrawDone is handed over at once** (rt_gx.c gx_fifo_write, gx_fifo_going_idle). Its command stayed in the
   8 KB batch until something else flushed it - as a rule the audio library's cache flushes, every 3 ms. The game
   slept ~3-4 ms of each frame for nothing; now it waits for the drawing only.
2. **The window's swap comes after the game's answer** (rt_gxrender.c gx_render_swap). The frame's copy to the
   screen comes right before the second GXDrawDone, so a SwapBuffers held up by the driver or Windows cost the
   game a retrace. The old [slow] lines never counted that time - **the likely cause of the user's lost frames;
   their perf log will say** (event "SwapBuffers"). Nothing is drawn in between: shown as early as before.
3. **The vertex / index rings are reused behind fences** (rt_gxgl.inc ring_write) instead of getting a new 32 MB
   buffer when full, every ~5 frames in busy scenes (15 ms each with llvmpipe).
4. **Shaders are loaded ahead** (gx_render_warm_up): known TEV configurations' programs, one at a time, while the
   render thread has nothing to do. Until now each was loaded from shadercache.bin by the first frame that drew
   with it, every session, 10-20 at once at a scene's start. Configurations with the same shader source share one
   program (the user's 1,446 are 452 programs). New shaders are written to disk by a background thread.
5. **FIFO writes** (gx_fifo_write 176 -> 32 us a frame): a store is a compare and a copy. Without the render
   thread the parser no longer looks at an incomplete draw again at every vertex component; commands run at exactly
   the same stores as before.
6. **Fewer wake-ups.** The render thread is woken per 32 KB, frame, draw-done or when the game goes idle (63 ->
   9 a frame). The idle game thread no longer wakes for WPAD's 1 ms alarm alone (up to 4 ms late, local play
   only) nor spins out the DSP's pretended 50 us.
7. **The clock is no longer read around every draw** (10 % of the render thread); hw_update does one comparison
   until something is due.
8. **The worker pool** wakes as many workers as a job can use (3 for vertex work, not 15) and hands out steps
   without a lock. Vertex setup once per draw; identity texture matrices skipped.
9. **ppc_call_indirect**: a two-way cache with 8-byte entries (300 binary searches a frame -> next to none).
10. **Windows** (game_thread_first; compiled, **not yet run**): the game thread runs above normal priority like the
    render thread, and Windows is told not to throttle the process or coarsen its timers when the window is
    covered. A log line is one write, not four.

Switches to compare: RT_IDLE_EXACT=1 (every event waited for exactly), RT_THREAD_PRIO=0, RT_NOPRECOMPILE=1 (also
no loading ahead), RT_THREADS=1, RT_GXTHREAD=0.

## The tools (kept in the repo)

- **settings.ini `perf_log = 1`** (RT_PERF=1; rt_perf.c): nsmbw_perf.csv, a line per frame - the game and render
  threads' time by kind, CPU time, GPU time (timer query), retrace lateness, oversleep, counters - and
  nsmbw_perf_slow.txt, every frame over 20 ms with what both threads did around it. Off: one test per hook.
- **tools/frame_perf.py** sums a csv up, or sets several side by side (percentiles, histogram, parts, worst).
- **`profile = 1`**: the game, render, audio and keyboard threads, each on its own, and each slow frame listed with
  what ran in it. It keeps about half a core busy: don't judge frame times with it on.
- Linux: tools/profile_report.py (functions per thread, us per frame); RT_GL_NODRAW=1, RT_GL_PRESENT=1 (the
  Windows presenting path), RT_PE_TRACE=1 (order of copies and draw-dones).

## Checks

- **Same game:** against d2b6a78 on Linux, every 10th field hashed: qs 32,000, s1 20,000, d 20,000, goal 12,000,
  roy 12,000, tower 9,000 fields - all identical. **On the user's PC: job `perf-1`, result to be filled in.**
- **Same picture:** OpenGL (llvmpipe), title -> map -> castle (the Roy recipe), 25 frames: pixel-identical on one
  thread. With the render thread: looked at, boot to the map, right.
- **Save states:** 1,500 fields run again from a state: identical.
- **Online:** two copies, ~120 ms round trip with jitter, ~10 rollbacks per 600 fields: 50 state checks, 0 differ
  (34 / 0 on the final code); a forced desync caught at 3120, the game sent again, in sync after it. The client's
  own input was light; a busy two-player session was not tried.
- **Input delay** (RT_KEY_SIM, 150 presses, the same seed, before items 3, 4): key -> game 11.0 -> 9.4 ms; the game reads
  its pads 0.8 ms into the field, not 2.9 (it used to wait there for item 1). From the buttons being handed over to
  the frame being shown 17.1 -> 16.8 ms. Missed presses the same in both (6 of 134: the title and menus).
- The whole Windows program compiles and links (zig, x86_64-windows-gnu). It has not been run.

## Shared files

build.py, build_linux_clang.sh (rt_perf in the lists); **rt_osalarm.c** - feature/sdk-hot's area: one function
added, osalarm_ticks_until_lax, nothing changed; rt_core.c (idle loop, function lookup, rt_log, the perf_log setting);
rt_hw.c, rt_audio.c (hw_look / audio_due_ns: whoever makes something due sooner than hw_update knows must call
hw_look - **matters if sdk-hot moves audio or timer events**). New: rt_perf.c / .h, rt_threads.h. A save state's layout
changed (fifo_look, hw_due): both sides of an online game need the same build, as always.

## Open

1. **The user's numbers**, see the reply. First questions: "SwapBuffers" / "GXDrawDone" in nsmbw_perf_slow.txt, oversleeps, the
   GPU column, render_scale 1 against 4.
2. **The course start**: one frame of ~25 ms on the game thread, the game's own loading (all runs, frame ~1530).
3. **gm_prologue_replay_**: 75-95 us a frame, now the game thread's largest item after the retrace spin. It is
   gm_prologue.c (off limits here): its stores go through the MMIO check although a stack never is one, and it
   decodes an entry per register; runs of registers as one entry would about halve it (tools/gm_prologues.py).
4. The spin up to the retrace (0.2 ms) is deliberate: it makes the retrace exact.
5. The A/B runner spends about half its time in write_tex_texel (the null renderer filling EFB copies). Whether
   it can be skipped depends on the game never reading them: would have to be tried against the baselines.
6. For sdk-hot: hle_fn_801A3880 (the reverb, gm_ax.c) is 6-7 % of a null-renderer run; fn_801DEB70, fn_801D6B60,
   DCZeroRange are the SDK's largest.

## CHANGELOG entry (draft)

**Steadier and cheaper frames (feature/perf).** The game no longer waits ~3 ms a frame for its own "draw done"
command to be handed to the render thread, nor for the window's swap; the vertex buffers are reused instead of
re-created every few frames; known shaders are loaded in idle time instead of by the frame that needs them. Measured
on Linux in six scenarios: frames over 20 ms from 1-6 % to 0.05 % or less, the game thread's CPU time -15 to -26 %,
the render thread's -42 to -48 %, key to game 11.0 -> 9.4 ms. New: `perf_log = 1` (a line per frame, and what
happened in the slow ones), tools/frame_perf.py; the profiler covers all threads and no longer samples in step
with the game's own timers (its old top list was wrong). HANDOFF_perf.md.
