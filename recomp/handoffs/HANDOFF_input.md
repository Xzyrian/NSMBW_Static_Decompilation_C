# Handoff: feature/input - no dropped or late presses, controllers, rebinding

Branched from 3ea28fb, merged with main_working da1103c (+ the A/B runner's commits). All four parts are
done and tested as far as a machine without the hardware can; what needs the user is at the end. How a
press travels, the layouts and the test switches: docs/CONTROLLERS.md.

## Measurements

Linux, null renderer, real time, 1-1, 300 taps of 5-60 ms at random moments, the same seed on both
builds ("before" = 3ea28fb + the trace). "game" is dGameKey_c::read, ~5 ms into the field.

| | before: lost | after: lost | before: key -> game | after: key -> game |
|---|---|---|---|---|
| keyboard | 23 | **0** | 32.2 ms (max 48.1) | **14.2 ms** (max 24.9) |
| every 3rd field 22 ms longer (RT_STALL=3:22:0) | 69 | **0** | 38.6 ms (max 89.0) | **24.2 ms** (max 59.1) |
| a 1.5 s stall in plat_pump every 5 s (RT_STALL=300:1500:1) | 84 | 64 (see below) | 32.0 ms | 19.3 ms |
| Wii Remote (simulated, short reports) | 27 | **0** | 31.2 ms | 5.8 ms (*) |

Key -> screen for the first row: ~42 ms -> ~25 ms. (*) counted from when the report was read, not the press:
add ~8 ms to compare.

The stall: one key was tapped 7-8 times inside each 1.5 s. Before, all of those were lost; now the game
gets the last two per button (INPUT_PEND_MAX) - every button pressed arrives, but not a second and a half
of mashing played back afterwards. Change the constant if more is wanted.

Windows code (the real rt_plat_win.c / rt_input.c / rt_bind.c / rt_pads.c in a 60 Hz loop, under Wine 9): 24 of 24
taps arrived, several 1-3 ms long; taps made inside a 1.5 s stall arrived after it; losing the focus let go of
held keys; raw_input = 0 works; the official SDL2.dll loads, connects, reads and unplugs virtual controllers.

## What changed, per part

1. **Measuring** (rt_input.c, second half): RT_INPUT_TRACE, RT_KEY_SIM, RT_STALL.
2. **No dropped presses.** Every device's button changes are queued when they happen and decided once
   per field (`input_field`, after plat_pump, before det_field); a press stays down until the game has
   sampled its pads with it (mPad's own counter). Windows: the keyboard is read by raw input on its own
   thread, so a stall of the game thread or of the message handling can't eat or delay a key. Focus loss
   lets go of everything. Wii Remotes: their reader threads feed the same queue.
3. **A field less delay.** In local play the extra field was not det_field's order (that applies to
   deterministic runs only) but KPAD: KPADRead (fn_801ED3C0) holds its newest report back until another
   follows. A changed report is sent twice, and before the retrace. Left: half a field on average until
   the next field starts, and the field in which the game plays, draws and waits for the retrace. The
   render thread adds nothing measurable (the user's log: never waited for).
4. **Controllers** (rt_pads.c, rt_bind.c): SDL2's GameController API on its own thread; slots, Controls
   screen, "Change Buttons" (rebinding for keyboard and controllers, settings.ini), hot-plug, tilt on
   the right stick or Q / W, rumble, player lights.

**Why SDL2:** Xbox, PlayStation, Switch Pro and generic pads, hot-plug and rumble in one library, zlib
licence, Windows and Linux; cost: a DLL. XInput alone covers Xbox pads only. Comparison in
docs/CONTROLLERS.md. The DLL is **not in the repository** (the coordinator's request): build.py's deploy
step runs tools/fetch_sdl.py, which downloads SDL 2.32.10's official zip and checks the SHA-256 of the zip and
the DLL. No network: the build goes on, without controllers. An earlier commit of this branch (803f812) had
the DLL in it: **squash when merging** to keep the 1.8 MB out of main_working's history.

## Determinism

- s_stock_1-1, final code vs unchanged main_working (Linux): 12,000 fields, run.hash byte-identical.
- The full set at full length on the user's PC against its main_working baselines: job `input-1`
  (native runs; qs, s1, d, goal, roy, tower). **Result to be filled in.**
- Online, two copies, RT_NET_LAG=60:10 each (~120 ms round trip), the busy client with a controller (stick,
  tilt, shake, 3-frame taps) on top: 94 state checks in both, 0 differ, rollbacks as usual (~65 per 600
  fields on the host). RT_NET_TEST_DESYNC=3000: caught at 3120, the game sent again, in sync after it.
- Recordings and the A/B inputs keep the old timing (`input_early` is 0 in RT_DETERMINISTIC=1 without a
  session). Online has the new one: NET_REV 2, older builds refuse it.
- RT_HIDDEN runs (tools/ab_local) read no keyboard and no controllers.

## Other checks

- A virtual controller on the host of an online game in 1-1: walks, jumps, ducks, spins; plugged in and pulled
  out mid-course. Tilt as the game has it (dGameKeyCore_c +8E): right stick full right -0x4000 (-90 degrees),
  left +0x4000, let go: back to level. The sign follows the Wii Remote's accelerometer (its IR end up = +Y).
- Boot screens, Controls and Change Buttons driven by controller and keys, pictures looked at (llvmpipe
  needs RT_GXTHREAD=0: with the render thread our menus' text is black boxes there, also on main_working).
- Reassigning between players (swap, none, keyboard + controller), saved in wiimotes.ini.
- gm_check_frames.py and check_jumptables.py clean. No gm_*.c changed, VERSION untouched.

## What the user should try on Windows

1. **Keyboard:** play as usual; quick taps of X, and jumps while running. It should feel a little quicker.
   Alt+Tab away with a key held: Mario must stop.
2. **A controller:** plug it in before or during the game. It plays player 1 at once. Options > Controls
   shows "Keyboard + <its name>"; give it its own player there with Left / Right. Pull it out, plug it in.
3. **Change Buttons:** put Jump on another button, play, "Default buttons" to undo.
4. **Tilt:** a platform that follows the remote: right stick right must tilt it right.
5. **Rumble** (not testable here), with the Wii Remote rumble on in the HOME Menu's settings.
6. **Two Wii Remotes**, as before - and with a controller plugged in at the same time: SDL must leave
   them alone (its Wii driver is off).
7. If a press ever seems lost: `RT_INPUT_TRACE = input_trace.txt` in settings.ini, and send that file.

## CHANGELOG entry draft

> **Input: no dropped presses, a field less delay, controllers (feature/input)**
> - A key or button that goes down and up between two fields, or during a slow frame or a stall, now reaches the
>   game (300 short taps: 23 lost before, 0 now; with slow frames 69 -> 0; Wii Remote 27 -> 0). The keyboard is
>   read on its own thread on Windows; losing the window's focus lets go of every key.
> - A press reaches the game a whole field sooner (32 -> 14 ms on average): the SDK's pad library holds
>   its newest report back, so changed reports are sent twice.
> - Xbox, PlayStation, Switch Pro and other controllers (SDL2, downloaded by the build): the first one plays
>   together with the keyboard, more take free slots; hot-plug, rumble, tilt on the right stick.
> - Options > Controls > Change Buttons: every key and controller button can be changed.
> - Online needs this build on every PC (NET_REV 2). docs/CONTROLLERS.md.

## Open

- Real hardware: everything in the list above; rumble and player lights have not been seen working at all.
- The emulated remote has no Nunchuk, so there is no Nunchuk layout (docs/CONTROLLERS.md says why).
- A real Wii Remote's tilt still isn't sent online (buttons and shake only), as before.
- RT_REC recordings hold the keyboard's buttons only: controllers are ignored in RT_DETERMINISTIC=1 runs.
- Sampling the pads later in the field would save up to ~8 ms more on a fast PC, but then a field's input is no
  longer decided before the field runs; not done.

## Files

New: runtime/rt_input.c, rt_bind.c, rt_pads.c, docs/CONTROLLERS.md, tools/fetch_sdl.py,
third_party/SDL2/ (licence, readme).
Changed: rt.h, rt_core.c (settings), rt_gx.c, rt_gxrender.c (one trace line each), rt_hw.c, rt_menu.c, rt_net.c
(NET_REV, one accessor), rt_plat_linux.c, rt_plat_win.c, rt_profiles.c, rt_remotes.c, rt_wiimote.c, build.py,
build_linux_clang.sh, THIRD_PARTY_NOTICES.md.
