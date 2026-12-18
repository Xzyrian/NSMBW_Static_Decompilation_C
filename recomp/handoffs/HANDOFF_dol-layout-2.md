# HANDOFF: stage 6, dol-layout-2 (the warnings, the wipes' loaders, dSmallScoreManager_c, WII_STRAP, CURSOR)

Branch `stage6/dol-layout-2`, from main_working c52123d, with main_working 3ea28fb (the renderer fix) merged in.

## Extents

DOL 0x80015D60-0x8001CBB0 and 0x8010C020-0x8010F860: the row's **319** recompiled-only functions, all in
the new **runtime/gm_d_layout_2.c** (register-exact, structured: no gotos). The rest of the two ranges was
already native (gm_d_wipe.c, gm_d_smallscore.c, gm_state_ids.c's templates) and stays where it is.

| class (unit) | range | size | vtable | states | functions |
|---|---|---|---|---|---|
| dWarningBattery_c | 0x80015D60-0x80016E80 | 676 | 0x802FFADC | 5 | 41 (with a copy of mVec3_c's empty constructor) |
| dWarningErrorInfo_c | 0x80016E80-0x80018BB0 | 560 | 0x803000FC | 11 | 58 |
| dWarningNunchuk_c | 0x80018BB0-0x800198A0 | 492 | 0x80300760 | 4 | 39 |
| dWarningOther_c | 0x800198A0-0x8001A5C0 | 492 | 0x80300B30 | 4 | 39 |
| dWarningYoKo_c | 0x8001A5C0-0x8001B3A0 | 492 | 0x80300F1C | 4 | 39 |
| dWipeCircle_c / dWipeDokan_c / dWipeKuppa_c / dWipeMario_c (the constructor, destructor and createLayout; CenterPosSet, MuKiDecision) | 0x8001B3A0-0x8001CBB0 | 452 / 444 | 0x8030123C / 0x8030134C / 0x80301404 / 0x803014BC | - | 4 + 4 + 3 + 3 |
| dSmallScoreManager_c (SMALL_SCORE_MANAGER: create, doDelete, the score creators, the goal score, the static sizes) | 0x8010C9D0-0x8010D160 | 18,968 | 0x80322830 | - | 8 |
| dWarningManager_c (WARNING_MANAGER) | 0x8010D160-0x8010EF70 | 2,964 | 0x803228B8 | 8 | 62 |
| dWiiStrap_c (WII_STRAP) | 0x8010EF70-0x8010F3F0 | 524 | 0x80322DD0 | - | 9 |
| CURSOR (an m2d::Simple_c with eight cursor layouts) | 0x8010F3F0-0x8010F860 | 1,548 | 0x80322EF0 | - | 9 |

The manager holds the five windows: Other at + 116, Nunchuk + 608, YoKo + 1100, Battery + 1592,
ErrorInfo + 2268, and its state wrapper at + 2828. Every warning class has the same parts: an
m2d::EmbedLayout_c at + 8 (+ 4 for the 492-byte ones), a dStateWrapper_c at + 416 (+ 412), and its unit's
state wrapper templates (the manager, the executor, the method, the factory thunks).

**Functions moved:** none (all 319 were recompiled only).

Names: NSMBW-Decomp's where it has them (dWiiStrap_c, dSmallScoreManager_c, the wipes, dWarningManager_c's
statics and fields m_b00 / m_b09 / mErrorID / m_b8f); the states from the game's own StateID strings (108
state functions: initializeState_ / executeState_ / finalizeState_<state>); the virtuals by their vtable
slots; otherwise "(by use)", with a comment. Nothing copied from NSMBW-Decomp (reference for names only).

## Shared-file changes

- runtime/hle_funcs.txt: a section at the end, "track B (stage 6): dol-layout-2 ...", with the 319 names.
- build.py (RUNTIME, before 'rt_plat_win') and build_linux_clang.sh (before rt_plat_linux): gm_d_layout_2.
- tools/gm_prologues.py: RANGES gains (0x80015D60, 0x8001B3A0) and (0x8010CE00, 0x8010F860) (the rest
  of the row was covered); runtime/gm_prologue.c regenerated (292 new entries).
- runtime/gm_boss_05.c, runtime/gm_menu_multi.c: three calls by plain symbol to functions this row lists
  now use their `hle_` entries (fn_8010E600 twice, AllWarningEnd__17dWarningManager_cFb once).

## How it was made

A converter (recompiled body -> register-exact native): the frame as I2_FN / GM_FN (+ GM_NV_KEEP), the
non-volatile registers through NV_R, the calls through BL / the vtables as the game makes them, the
small-data bases folded into the addresses (r13 0x8042F680, r2 0x80433080), the compares folded into the
branches that read them (in the PowerPC order: a compare runs only where the original's would), then
structured (dominators, loops with GM_LOOP() on every back edge, if / else from the post-dominators;
return tails copied where two paths share one). One function is by hand: dWarningManager_c's
save-error check (0x8010DB90), which switches on the error ID through a jump table. The named constants
come last (the data addresses, the state IDs, the sdata2 floats by value, the manager's fields).
Checks: no stack load or store the original makes is missing (each function's r1-relative accesses,
the frame's own saves left out, against the native's), gm_check_frames.py and check_jumptables.py
report nothing.

## Directed test: RT_TEST_WARN

The PC never raises a warning by itself. `RT_TEST_WARN="frame:kind[:a[:b]][;...]"` raises them at
those frames, from dWarningManager_c::execute's entry (in the native and the PowerPC runs alike), the
registers put back. Inert without the variable. Kinds:
- `b[:mask]` the battery check: the players' remotes in mask report level 1, the manager's battery
  request (+ 2957) set;
- `e[:id]` setError(id) (+ 2959, + 2896): the ErrorInfo window for that save error;
- `p[:player]` a player queued for the ErrorInfo window (the manager's own queue function);
- `s:player:style` the player's controller style and the manager's last-seen style (what the check
  compares);
- `n` / `y` / `c[:player]` the manager's own openers: the Nunchuk, sideways (YoKo) or other-controller
  window;
- `x` AllWarningEnd(true).

The recipe used (d_no_input.txt): `RT_TEST_WARN="2400:n:0;3200:y:0;4000:c:0;4800:s:0:0;5600:b:1;6400:e:1;7200:p:0;8000:e:2;8030:x;8800:b:15;9600:e:5"` (the three openers, a style change, the battery for player 1, two save errors, a player error, AllWarningEnd while one is up, the battery for all four, a third save error), and a second, `RT_TEST_WARN="2400:s:0:0;3300:b:1;4200:e:1;5100:p:0;6000:x"` (the style check itself, then the battery, a save error and a player error in a row, AllWarningEnd).

## Verification

The user's orig/ + disc, the common environment (tools/ab_inputs/README.md), a fresh nand/ per run, the
committed build.

**Strict A/B** - native vs `RT_GM_VERIFY=orig:@<the 319>` (the same binary), on the merged build
(main_working 3ea28fb):

| input | fields compared | different |
|---|---|---|
| s_stock_quicksave (800 s) | 35,025 | 0 |
| s_stock_1-1 (700 s) | 32,407 | 0 |
| d_no_input (600 s) | 31,706 | 0 |
| the goal recipe (s_stock_1-1 to 88 s, `90:004:200000`, a jump every 0.8 s from 92 s, `RT_TEST_POS=5500,4600,-480`: the goal, the world map, 1-2 started; 600 s) | 28,579 | 0 |
| d_no_input + the first warning recipe (450 s) | 24,370 | 0 |
| d_no_input + the second warning recipe (400 s) | 22,172 | 0 |

Before the merge (the same code): s_stock_quicksave 38,556, s_stock_1-1 36,058, d_no_input 34,172, the
goal 27,064 and the first warning recipe 26,643 fields, all identical. No isolated single-field
differences (no hash noise) in any pair. No "GM_FN: no prologue" in any log.

**Reach** (`RT_GM_VERIFY=count:@<the 319>`):

| class | stock inputs (the 4) | + the warning recipes | + the self-test | functions |
|---|---|---|---|---|
| dWarningBattery_c (+ mVec3_c's copy) | 4 | 29 | 29 | 42 |
| dWarningErrorInfo_c | 4 | 25 | 31 | 58 |
| dWarningNunchuk_c | 3 | 10 | 15 | 39 |
| dWarningOther_c | 3 | 26 | 26 | 39 |
| dWarningYoKo_c | 3 | 22 | 24 | 39 |
| the wipes (circle, dokan, kuppa, mario) | 9 | 9 | 9 | 14 |
| dSmallScoreManager_c | 6 | 6 | 6 | 8 |
| dWarningManager_c | 19 | 46 | 48 | 62 |
| dWiiStrap_c | 9 | 9 | 9 | 9 |
| CURSOR | 1 | 1 | 2 | 9 |
| **all** | **61** | **183** | **199** | **319** |

(s_stock_quicksave 59, s_stock_1-1 59, d_no_input 58, the goal 61; the warning recipes 158 and 141.)

**Register verify** (`RT_GM_VERIFY=@<the 319 without the builds, constructors, destructors, creates,
createLayouts, static inits, doDeletes, the score creators and the draws> RT_GM_VERIFY_REGS=1`, 218
functions):

| run | functions reached | calls | with differences |
|---|---|---|---|
| s_stock_quicksave (500 s) | 16 | 529,829 | 0 |
| d_no_input + the first warning recipe (500 s) | 106 | 682,373 | 10 |
| d_no_input + the second warning recipe (400 s) | 90 | 602,962 | 10 |

Every difference is the second run's (the PowerPC version runs first, then the native, on the same
state):
- wmgr_execute, wmgr_sw_v16 (the state wrapper's execute), wmgr_sx_v44 (the executor),
  wmgr_executeState_WarningCheck / WarningCaution / WarningYoKo / WarningBattery / WarningSaveError /
  WarningExitAnimeEndWait, err_execute: poll counts (their callees - the layouts' animations, the
  windows' executes - step what the first run already stepped, and some run as natives with native
  loops), f0 (a volatile register the animation callees leave, from frames the first run already
  advanced), r3 0 vs 1 in the executeState_ thunks (the animation-end test: the first run saw the end
  and changed state), one byte at the manager's + 0x8CB (the battery window's + 659, inside its
  m2d::EmbedLayout_c at + 8: an animation's state, which the window's code does not write itself and
  the first run already stepped);
- wmgr_toNunchuk: r10 (left by the state change it calls, which the first run already made, so the
  second finalizes another state);
- strap_execute: r7 (a counter the animation callee leaves, already stepped) and poll counts;
- wcir_CenterPosSet: r5 in 1 of 14 / 11 calls (most likely the first call: the first run fills the
  function's static table behind its guard byte and the second skips it, so the two reach
  getGlbPosToLyt, whose leftover r5 this is, with different registers).
Left out of the list, as in the other rows: the constructors / destructors / builds / creates /
createLayouts / static inits / doDeletes and the score creators (they allocate, load or register:
a second run can't repeat them), and the draws (with strap_draw in the list, the verify run stopped
advancing frames right after its first double run).

**Self-test** (`RT_GM_SELFTEST=layout2`, d_no_input, 150 s): 64 functions x 300 rounds, 19,200 calls,
0 different (the states' initializes and finalizes, the factories' dispose, bat_setPlayers,
nun / oth / yoko_setPlayer, err_isTrig, cur_select ...).

**Checks:** tools/gm_check_frames.py and tools/check_jumptables.py report nothing; the dropped-access
check (every r1-relative load / store of each recompiled body, the frame's own saves left out,
against the native's) reports nothing for the 319.

Run it again: the common environment of tools/ab_inputs/README.md, `RT_GM_VERIFY=orig:@<list>` with
the list = the 319 names of the hle_funcs.txt section (one per line).

## CHANGELOG entry (draft)

## 2026-12-15 - Claude: stage 6 - the warnings, the wipes' loaders, dSmallScoreManager_c, WII_STRAP and CURSOR decompiled (`gm_d_layout_2.c`)

DOL 0x80015D60-0x8001CBB0 and 0x8010C020-0x8010F860 (row dol-layout-2): the 319 functions that were
recompiled only, all native, register-exact and structured. None moved (the rest of the ranges was
native already: gm_d_wipe.c, gm_d_smallscore.c, the state-ID templates).

- **runtime/gm_d_layout_2.c** (new): dWarningManager_c (WARNING_MANAGER, 2,964 bytes: the check of
  each player's controller style, the low-battery check, the save-error and player-error windows,
  AllWarningEnd, its 8 states) and the five windows it holds - dWarningOther_c, dWarningNunchuk_c,
  dWarningYoKo_c, dWarningBattery_c (the players' batteries) and dWarningErrorInfo_c (the error
  window: yes / no, the player buttons, 11 states) - each a layout and a state machine, with their
  state wrappers' parts and static inits; the wipes' constructors, destructors and layout loaders
  (dWipeCircle_c's CenterPosSet, dWipeDokan_c's MuKiDecision); dSmallScoreManager_c (create,
  doDelete, the score creators, the goal score, the static sizes); dWiiStrap_c (WII_STRAP) and
  CURSOR (an m2d::Simple_c with eight cursor layouts). The states are named from the game's own
  StateID strings; NSMBW-Decomp's names where it has them; otherwise "(by use)".
- **RT_TEST_WARN**=`frame:kind[:a[:b]][;...]` (new, a directed test: the PC raises no warning by
  itself): the battery check, setError, a player error, a controller style, the manager's
  Nunchuk / sideways / other openers and AllWarningEnd, at those frames, from the manager's
  execute, in the native and the PowerPC runs alike. Inert without the variable.
- **RT_GM_SELFTEST=layout2** (new): 64 functions x 300 rounds.

**Verified** (strict A/B against `RT_GM_VERIFY=orig:<the 319>`; register verify; self-test):
s_stock_quicksave (35,025 fields), s_stock_1-1 (32,407), d_no_input (31,706), the goal recipe
(28,579) and two RT_TEST_WARN recipes (24,370, 22,172): identical. Reach 61 / 319 on the stock
inputs, 183 with RT_TEST_WARN, 199 with the self-test. Register verify: 0 differences on
s_stock_quicksave; on the warning recipes only the second run's (poll counts, f0, the animation-end
tests the first run already passed). HANDOFF_dol-layout-2.md has the details.

## docs/DECOMP.md row (draft)

| dol-layout-2: the warnings (dWarningManager_c and its five windows), the wipes' loaders, dSmallScoreManager_c (rest), WII_STRAP, CURSOR (DOL 0x80015D60-0x8001CBB0, 0x8010C020-0x8010F860) | gm_d_layout_2.c | 319 | track B, register-exact, structured; strict A/B identical (4 inputs + 2 RT_TEST_WARN recipes), register verify, count reach, self-test layout2 | **on** | 2026-12-15 (dol-layout-2) |

## Open items

- **Not reached (120 of 319, 199 with the self-test):** the destructors and doDeletes of the
  manager and its windows (it lives as long as the game), their state wrappers' unused virtual
  thunks (v12 / v20 / v28 ... v44), CURSOR's create / execute / draw (no input creates CURSOR;
  which scene does was not looked for), dSmallScoreManager_c's blue / red number creators, dWipeDokan_c's MuKiDecision (the pipe wipe's direction: no pipe exit with that
  wipe in these runs), the ErrorInfo window's button states (ButtonSelect / ButtonChange / HitAnime
  ...: by use, they need the yes / no buttons pressed while it is up), the Nunchuk window's executes
  (its opener runs and the window is built, but its states' executes never run: not found why), the
  player-error path (wmgr_playerErrorCheck, WarningError: it opens the window only when the queued
  player's remote check - the remote's + 92 object, virtual slot 16 - returns 0; `p` only queues the
  player). A recipe with presses while a window is up, or a hook on the remote's extension
  check, would reach most of them.
- The converter's output is structured but still reads as register code (R(n), the compares in
  PowerPC order). The data addresses, state IDs, constants and the manager's main fields are named;
  most of the windows' own fields are still numeric offsets.
- RT_TEST_WARN's `s` (a controller style) works only once the check is running (from about frame
  2,400 of d_no_input: before it, the check is gated off).
