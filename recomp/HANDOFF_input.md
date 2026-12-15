# Handoff: feature/input - WORK IN PROGRESS, paused 2026-12-15

Branched from main_working 3ea28fb. **Not ready to merge.** Three commits: the measuring (Part 1), no
dropped presses + less delay (Parts 2 and 3), controllers (Part 4).

## State

| Part | Written | Checked |
|---|---|---|
| 1 trace, simulated keyboard (rt_input.c) | yes | used for the numbers below (Linux) |
| 2 presses queued, raw input thread, focus loss, Wii Remotes | yes | Linux keyboard path only. Windows code compiles, never run. Wii Remote path never run |
| 3 the field of delay in KPAD | yes | Linux, numbers below |
| 4 controllers (SDL2), bindings, Controls screen, tilt, rumble | first version | builds; two SDL virtual controllers connect and get slots. Buttons, screens, rebinding, tilt, rumble, unplugging: not tested |

## Measurements (Linux, null renderer, real time, 1-1, 300 taps of 5-60 ms, same seed)

| | main_working + trace | Parts 2 + 3 |
|---|---|---|
| presses the game never saw | 23 | 0 |
| key -> handed to the game | 8.4 ms (max 17.0) | 8.7 ms (max 16.6) |
| handed -> game | 23.9 ms (max 39.1) | 6.7 ms (max 22.9) |
| key -> game | 32.2 ms (max 48.1) | 15.3 ms (max 29.7) |
| game -> shown | 9.5 ms | 10.3 ms |

With every 3rd field 22 ms longer (RT_STALL=3:22:0) the new build had 200 of 200 when the run ended.
There is no "before" number for that: the old build's run ended before its summary. The stall
inside plat_pump (RT_STALL=n:1500:1) has not been run.

"game" is dGameKey_c::read, ~5-6 ms into the field; the game samples its pads (mPad::beginPad) at ~0.5 ms.

## What the coordinator's findings turned out to be

- Dropped presses: confirmed (down and up between two reads).
- "det_field takes the input before plat_pump": true in deterministic mode and online only. In local
  play plat_pump already came first. The extra field there was KPAD (KPADRead, fn_801ED3C0), which
  holds its newest report back until another follows: a changed report is now sent twice
  (rt_wiimote.c flush_report) and before the retrace (rt_hw.c, input_early).
- Focus loss: confirmed missing; handled now (not run on Windows).
- The render thread: in the user's log it is busy ~1 ms a frame and never waited for - nothing to gain.

## Determinism

- s_stock_quicksave: Parts 2 + 3 vs unchanged main_working, 23,759 fields compared, 0 different.
  That build was **before** the controllers commit.
- Not done: s_stock_1-1, d_no_input; all three on the final build; the two-instance online test with lag.
- input_early is off in RT_DETERMINISTIC=1 runs without a session, so recordings keep their timing.
  Online has the new timing; NET_REV is 2 (older builds refuse it).

## Controllers: the approach

SDL2 GameController, loaded at run time (SDL2.dll 2.32.10 beside the exe; the game runs without it).
For: Xbox, PlayStation, Switch Pro and generic pads, hot-plug, rumble, player lights, zlib licence,
Windows and Linux. Against: one 1.8 MB DLL to ship. XInput alone: Xbox pads only. Full comparison,
default layout and the path of a press: docs/CONTROLLERS.md. The first controller shares the
keyboard's slot (player 1); later ones take free slots. Tilt: right stick, or Q / W; its direction
(sign in rt_wiimote.c tilt_accel) still has to be checked in the game.

## Next

1. The remaining hash checks, the plat_pump stall, RT_KEY_SIM_WM with RT_FAKE_WM=1, then Parts 2 + 3 can be merged.
2. Online: docs/ONLINE.md's two instances with lag, the desync check.
3. Windows under Wine (the full exe, or a small harness round rt_plat_win.c): raw input, focus loss, SDL2.dll.
4. Controllers: RT_FAKE_PAD_SCRIPT through a course, RT_FAKE_PAD_GONE / _AT, RT_KEYS for rebinding,
   pictures of both Controls pages, tilt with RT_TEST_PEEK on the core's +142, rumble.
5. The boot's controller screen with "keyboard + controller" in slot 1: check which picture it picks.
6. Merge the latest main_working, gm_check_frames.py / check_jumptables.py, what the user should try, CHANGELOG draft.

## Files

New: runtime/rt_input.c, rt_bind.c, rt_pads.c, docs/CONTROLLERS.md, third_party/SDL2/. No gm_*.c,
VERSION or game data.
